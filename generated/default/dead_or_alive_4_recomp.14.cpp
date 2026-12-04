#include "dead_or_alive_4_funcs.14.h"

DEFINE_REX_FUNC(sub_822F24C8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stfd f29,-48(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f29.u64);
	// stfd f30,-40(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -40, ctx.f30.u64);
	// stfd f31,-32(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -32, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// extsw r11,r5
	ctx.r11.s64 = ctx.r5.s32;
	// fmr f31,f1
	ctx.f31.f64 = ctx.f1.f64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// lfd f0,88(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f29,-14124(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14124);
	ctx.f29.f64 = f64(temp.f32);
	// frsp f30,f13
	ctx.f30.f64 = f64(f32(ctx.f13.f64));
	// fmuls f1,f30,f29
	ctx.f1.f64 = f64(f32(ctx.f30.f64 * ctx.f29.f64));
	// bl 0x82a00208
	ctx.lr = 0x822F2514;
	sub_82A00208(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mulli r31,r31,156
	ctx.r31.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(156));
	// fmuls f1,f30,f29
	ctx.f1.f64 = f64(f32(ctx.f30.f64 * ctx.f29.f64));
	// addi r30,r11,15168
	ctx.r30.s64 = ctx.r11.s64 + 15168;
	// frsp f12,f0
	ctx.f12.f64 = f64(f32(ctx.f0.f64));
	// addi r10,r30,4
	ctx.r10.s64 = ctx.r30.s64 + 4;
	// lfsx f11,r31,r10
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r10.u32);
	ctx.f11.f64 = f64(temp.f32);
	// fmadds f30,f12,f31,f11
	ctx.f30.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f31.f64, ctx.f11.f64)));
	// bl 0x82a00130
	ctx.lr = 0x822F253C;
	sub_82A00130(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r9,r30,12
	ctx.r9.s64 = ctx.r30.s64 + 12;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// addi r4,r11,25984
	ctx.r4.s64 = ctx.r11.s64 + 25984;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// addi r3,r11,25856
	ctx.r3.s64 = ctx.r11.s64 + 25856;
	// lfsx f10,r31,r9
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r9.u32);
	ctx.f10.f64 = f64(temp.f32);
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// frsp f9,f0
	ctx.f9.f64 = f64(f32(ctx.f0.f64));
	// fnmsubs f2,f9,f31,f10
	ctx.f2.f64 = f64(f32(-std::fma(ctx.f9.f64, ctx.f31.f64, -ctx.f10.f64)));
	// bl 0x82557a30
	ctx.lr = 0x822F2570;
	sub_82557A30(ctx, base);
	// cmpwi cr6,r3,14
	ctx.cr6.Compare<i32>(ctx.r3.s32, 14, ctx.xer);
	// li r3,1
	ctx.r3.s64 = 1;
	// bge cr6,0x822f2580
	if (!ctx.cr6.lt) goto loc_822F2580;
	// li r3,0
	ctx.r3.s64 = 0;
loc_822F2580:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f29,-48(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f29.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// lfd f30,-40(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -40);
	// lfd f31,-32(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -32);
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8230B778) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r11,r11,28776
	ctx.r11.s64 = ctx.r11.s64 + 28776;
	// lwz r11,1588(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 1588);
	// cmpwi cr6,r11,5
	ctx.cr6.Compare<i32>(ctx.r11.s32, 5, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8230C540) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r30,0
	ctx.r30.s64 = 0;
	// bl 0x82b5dfdc
	ctx.lr = 0x8230C55C;
	__imp__XGetLanguage(ctx, base);
	// lis r11,-32224
	ctx.r11.s64 = -2111832064;
	// cmplwi cr6,r3,1
	ctx.cr6.Compare<u32>(ctx.r3.u32, 1, ctx.xer);
	// addi r31,r11,-2416
	ctx.r31.s64 = ctx.r11.s64 + -2416;
	// bne cr6,0x8230c578
	if (!ctx.cr6.eq) goto loc_8230C578;
	// lis r11,-32224
	ctx.r11.s64 = -2111832064;
	// addi r31,r11,-2344
	ctx.r31.s64 = ctx.r11.s64 + -2344;
	// bl 0x82b5dffc
	ctx.lr = 0x8230C578;
	__imp__XGetGameRegion(ctx, base);
loc_8230C578:
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmpwi cr6,r11,-1
	ctx.cr6.Compare<i32>(ctx.r11.s32, -1, ctx.xer);
	// beq cr6,0x8230c5a4
	if (ctx.cr6.eq) goto loc_8230C5A4;
loc_8230C584:
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplw cr6,r3,r10
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x8230c594
	if (!ctx.cr6.eq) goto loc_8230C594;
	// clrlwi r30,r11,24
	ctx.r30.u64 = ctx.r11.u32 & 0xFF;
loc_8230C594:
	// addi r31,r31,8
	ctx.r31.s64 = ctx.r31.s64 + 8;
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmpwi cr6,r11,-1
	ctx.cr6.Compare<i32>(ctx.r11.s32, -1, ctx.xer);
	// bne cr6,0x8230c584
	if (!ctx.cr6.eq) goto loc_8230C584;
loc_8230C5A4:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8231A3D8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8231A3E0;
	__savegprlr_29(ctx, base);
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03a78
	ctx.lr = 0x8231A3E8;
	__savefpr_28(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// fmr f28,f2
	ctx.fpscr.DisableFlushMode();
	ctx.f28.f64 = ctx.f2.f64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// fmr f31,f3
	ctx.f31.f64 = ctx.f3.f64;
	// fmr f30,f4
	ctx.f30.f64 = ctx.f4.f64;
	// mr r29,r8
	ctx.r29.u64 = ctx.r8.u64;
	// mr r30,r9
	ctx.r30.u64 = ctx.r9.u64;
	// lfs f0,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f29,f1,f0
	ctx.f29.f64 = f64(f32(ctx.f1.f64 * ctx.f0.f64));
	// fmr f1,f29
	ctx.f1.f64 = ctx.f29.f64;
	// bl 0x829ffed8
	ctx.lr = 0x8231A418;
	sub_829FFED8(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// fmr f1,f29
	ctx.f1.f64 = ctx.f29.f64;
	// frsp f29,f0
	ctx.f29.f64 = f64(f32(ctx.f0.f64));
	// bl 0x829ffed8
	ctx.lr = 0x8231A428;
	sub_829FFED8(ctx, base);
	// fsubs f10,f30,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f10.f64 = f64(f32(ctx.f30.f64 - ctx.f31.f64));
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// fmuls f9,f29,f28
	ctx.f9.f64 = f64(f32(ctx.f29.f64 * ctx.f28.f64));
	// lfs f11,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,4(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// stfs f0,8(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// stfs f0,12(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 12, temp.u32);
	// stfs f0,16(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// fdivs f12,f30,f10
	ctx.f12.f64 = f64(f32(ctx.f30.f64 / ctx.f10.f64));
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// frsp f10,f1
	ctx.f10.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// fdivs f8,f13,f9
	ctx.f8.f64 = f64(f32(ctx.f13.f64 / ctx.f9.f64));
	// fmuls f5,f12,f31
	ctx.f5.f64 = f64(f32(ctx.f12.f64 * ctx.f31.f64));
	// fdivs f3,f13,f10
	ctx.f3.f64 = f64(f32(ctx.f13.f64 / ctx.f10.f64));
	// fmuls f7,f8,f11
	ctx.f7.f64 = f64(f32(ctx.f8.f64 * ctx.f11.f64));
	// stfs f7,0(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lfs f6,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f0,24(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// stfs f0,28(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 28, temp.u32);
	// lfs f11,29316(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29316);
	ctx.f11.f64 = f64(temp.f32);
	// fmuls f4,f5,f11
	ctx.f4.f64 = f64(f32(ctx.f5.f64 * ctx.f11.f64));
	// fmuls f2,f3,f6
	ctx.f2.f64 = f64(f32(ctx.f3.f64 * ctx.f6.f64));
	// stfs f2,20(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// lfs f1,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// stfs f1,32(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 32, temp.u32);
	// lfs f10,4(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 4);
	ctx.f10.f64 = f64(temp.f32);
	// fmuls f9,f10,f11
	ctx.f9.f64 = f64(f32(ctx.f10.f64 * ctx.f11.f64));
	// stfs f9,36(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// lfs f8,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f8.f64 = f64(temp.f32);
	// fmuls f7,f8,f12
	ctx.f7.f64 = f64(f32(ctx.f8.f64 * ctx.f12.f64));
	// stfs f13,44(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// stfs f7,40(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 40, temp.u32);
	// stfs f0,48(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// stfs f0,52(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// stfs f4,56(r31)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r31.u32 + 56, temp.u32);
	// stfs f0,60(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 60, temp.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03ac4
	ctx.lr = 0x8231A4D0;
	__restfpr_28(ctx, base);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8232EBE0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r7,2
	ctx.r7.s64 = 2;
	// addi r5,r11,92
	ctx.r5.s64 = ctx.r11.s64 + 92;
	// li r4,1
	ctx.r4.s64 = 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// lwz r10,116(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 116);
	// stw r7,84(r11)
	REX_STORE_U32(ctx.r11.u32 + 84, ctx.r7.u32);
	// lwz r8,48(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// lwz r6,124(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 124);
	// lwz r9,4(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r4,96(r11)
	REX_STORE_U32(ctx.r11.u32 + 96, ctx.r4.u32);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// stw r3,100(r11)
	REX_STORE_U32(ctx.r11.u32 + 100, ctx.r3.u32);
	// extsw r7,r9
	ctx.r7.s64 = ctx.r9.s32;
	// lis r9,-32225
	ctx.r9.s64 = -2111897600;
	// std r7,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r7.u64);
	// lfd f0,-16(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// lfs f0,-32604(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// fadds f11,f12,f0
	ctx.f11.f64 = f64(f32(ctx.f12.f64 + ctx.f0.f64));
	// fctiwz f10,f11
	ctx.f10.s64 = std::isnan(ctx.f11.f64) ? i64(INT_MIN) : (ctx.f11.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f11.f64));
	// stfiwx f10,0,r5
	REX_STORE_U32(ctx.r5.u32, ctx.f10.u32);
	// lwz r5,8(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// stw r11,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r11.u32);
	// stw r5,88(r11)
	REX_STORE_U32(ctx.r11.u32 + 88, ctx.r5.u32);
	// lfs f0,0(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,0(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// lbz r4,2098(r6)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r6.u32 + 2098);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x8232ec70
	if (ctx.cr6.eq) goto loc_8232EC70;
	// lwz r3,140(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 140);
	// cmpwi cr6,r3,2
	ctx.cr6.Compare<i32>(ctx.r3.s32, 2, ctx.xer);
	// bne cr6,0x8232ec70
	if (!ctx.cr6.eq) goto loc_8232EC70;
	// fneg f9,f0
	ctx.f9.u64 = ctx.f0.u64 ^ 0x8000000000000000;
	// stfs f9,0(r11)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
loc_8232EC70:
	// addi r9,r10,12
	ctx.r9.s64 = ctx.r10.s64 + 12;
	// li r3,1
	ctx.r3.s64 = 1;
	// stw r9,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r9.u32);
	// lhz r8,2(r10)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r10.u32 + 2);
	// extsh r7,r8
	ctx.r7.s64 = ctx.r8.s16;
	// rlwinm r9,r7,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// add r6,r9,r10
	ctx.r6.u64 = ctx.r9.u64 + ctx.r10.u64;
	// stw r6,116(r11)
	REX_STORE_U32(ctx.r11.u32 + 116, ctx.r6.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8233C598) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x8233C5A0;
	__savegprlr_14(ctx, base);
	// addi r12,r1,-152
	ctx.r12.s64 = ctx.r1.s64 + -152;
	// bl 0x82a03a60
	ctx.lr = 0x8233C5A8;
	__savefpr_22(ctx, base);
	// addi r12,r1,-240
	ctx.r12.s64 = ctx.r1.s64 + -240;
	// bl 0x82a03f64
	ctx.lr = 0x8233C5B0;
	__savevmx_124(ctx, base);
	// ld r12,-4096(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -4096);
	// stwu r1,-6848(r1)
	ea = -6848 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32002
	ctx.r11.s64 = -2097283072;
	// stw r4,6876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6876, ctx.r4.u32);
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// addi r24,r11,2912
	ctx.r24.s64 = ctx.r11.s64 + 2912;
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// addi r11,r24,1440
	ctx.r11.s64 = ctx.r24.s64 + 1440;
	// li r17,0
	ctx.r17.s64 = 0;
	// mr r15,r17
	ctx.r15.u64 = ctx.r17.u64;
	// stw r24,5640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5640, ctx.r24.u32);
	// stw r27,6868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6868, ctx.r27.u32);
	// stw r11,-29856(r10)
	REX_STORE_U32(ctx.r10.u32 + -29856, ctx.r11.u32);
	// addi r11,r24,480
	ctx.r11.s64 = ctx.r24.s64 + 480;
	// addi r10,r24,960
	ctx.r10.s64 = ctx.r24.s64 + 960;
	// stb r15,5648(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 5648, ctx.r15.u8);
	// stw r11,5640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5640, ctx.r11.u32);
	// stw r10,5640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5640, ctx.r10.u32);
	// lbz r10,2(r27)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r27.u32 + 2);
	// cmplwi cr6,r10,128
	ctx.cr6.Compare<u32>(ctx.r10.u32, 128, ctx.xer);
	// bne cr6,0x8233c61c
	if (!ctx.cr6.eq) goto loc_8233C61C;
	// lis r8,3
	ctx.r8.s64 = 196608;
	// lwz r9,124(r27)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r27.u32 + 124);
	// ori r7,r8,34620
	ctx.r7.u64 = ctx.r8.u64 | 34620;
	// lbzx r6,r9,r7
	ctx.r6.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r7.u32);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x8233d630
	if (ctx.cr6.eq) goto loc_8233D630;
loc_8233C61C:
	// lwz r5,12(r27)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// lis r11,-32002
	ctx.r11.s64 = -2097283072;
	// mr r9,r17
	ctx.r9.u64 = ctx.r17.u64;
	// rlwinm r4,r5,0,27,27
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0x10;
	// li r16,1
	ctx.r16.s64 = 1;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// stw r9,1364(r11)
	REX_STORE_U32(ctx.r11.u32 + 1364, ctx.r9.u32);
	// beq cr6,0x8233c644
	if (ctx.cr6.eq) goto loc_8233C644;
	// mr r9,r16
	ctx.r9.u64 = ctx.r16.u64;
	// stw r9,1364(r11)
	REX_STORE_U32(ctx.r11.u32 + 1364, ctx.r9.u32);
loc_8233C644:
	// lwz r3,128(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 128);
	// lis r11,3
	ctx.r11.s64 = 196608;
	// lwz r8,124(r27)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r27.u32 + 124);
	// cmpwi cr6,r10,128
	ctx.cr6.Compare<i32>(ctx.r10.s32, 128, ctx.xer);
	// addis r9,r3,1
	ctx.r9.s64 = ctx.r3.s64 + 65536;
	// ori r19,r11,29104
	ctx.r19.u64 = ctx.r11.u64 | 29104;
	// addi r9,r9,-7742
	ctx.r9.s64 = ctx.r9.s64 + -7742;
	// add r7,r8,r19
	ctx.r7.u64 = ctx.r8.u64 + ctx.r19.u64;
	// rlwinm r6,r9,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r5,r6,r8
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r8.u32);
	// stw r5,5728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5728, ctx.r5.u32);
	// blt cr6,0x8233c684
	if (ctx.cr6.lt) goto loc_8233C684;
	// addi r4,r10,-64
	ctx.r4.s64 = ctx.r10.s64 + -64;
	// rlwinm r11,r4,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 6) & 0xFFFFFFC0;
	// add r31,r11,r7
	ctx.r31.u64 = ctx.r11.u64 + ctx.r7.u64;
	// b 0x8233c690
	goto loc_8233C690;
loc_8233C684:
	// lwz r11,5456(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 5456);
	// rlwinm r9,r10,6,0,25
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 6) & 0xFFFFFFC0;
	// add r31,r11,r9
	ctx.r31.u64 = ctx.r11.u64 + ctx.r9.u64;
loc_8233C690:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f0,40(r27)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 40);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,20(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 20);
	ctx.f13.f64 = f64(temp.f32);
	// lis r3,3
	ctx.r3.s64 = 196608;
	// lis r6,3
	ctx.r6.s64 = 196608;
	// lfs f10,28(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 28);
	ctx.f10.f64 = f64(temp.f32);
	// ori r9,r3,34608
	ctx.r9.u64 = ctx.r3.u64 | 34608;
	// lfs f9,44(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 44);
	ctx.f9.f64 = f64(temp.f32);
	// mr r14,r31
	ctx.r14.u64 = ctx.r31.u64;
	// lfs f26,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f26.f64 = f64(temp.f32);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// fsubs f12,f26,f0
	ctx.f12.f64 = f64(f32(ctx.f26.f64 - ctx.f0.f64));
	// ori r5,r6,34616
	ctx.r5.u64 = ctx.r6.u64 | 34616;
	// stw r14,5640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5640, ctx.r14.u32);
	// lfs f0,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f11,f13,f0
	ctx.f11.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// lfsx f0,r8,r9
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + ctx.r9.u32);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f27,f10,f0
	ctx.f27.f64 = f64(f32(ctx.f10.f64 * ctx.f0.f64));
	// lwzx r4,r8,r5
	ctx.r4.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r5.u32);
	// stfs f27,5640(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5640, temp.u32);
	// fmuls f23,f9,f0
	ctx.f23.f64 = f64(f32(ctx.f9.f64 * ctx.f0.f64));
	// stfs f23,5640(r1)
	temp.f32 = f32(ctx.f23.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5640, temp.u32);
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// fnmsubs f24,f12,f0,f26
	ctx.f24.f64 = f64(f32(-std::fma(ctx.f12.f64, ctx.f0.f64, -ctx.f26.f64)));
	// fmuls f22,f11,f0
	ctx.f22.f64 = f64(f32(ctx.f11.f64 * ctx.f0.f64));
	// stfs f22,5640(r1)
	temp.f32 = f32(ctx.f22.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5640, temp.u32);
	// stfs f24,5640(r1)
	temp.f32 = f32(ctx.f24.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5640, temp.u32);
	// bne cr6,0x8233d588
	if (!ctx.cr6.eq) goto loc_8233D588;
	// lwz r20,100(r27)
	ctx.r20.u64 = REX_LOAD_U32(ctx.r27.u32 + 100);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lbz r9,7(r27)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r27.u32 + 7);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// lfs f30,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f30.f64 = f64(temp.f32);
	// stw r20,5640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5640, ctx.r20.u32);
	// beq cr6,0x8233ccac
	if (ctx.cr6.eq) goto loc_8233CCAC;
	// cmplwi cr6,r20,0
	ctx.cr6.Compare<u32>(ctx.r20.u32, 0, ctx.xer);
	// stb r17,9(r27)
	REX_STORE_U8(ctx.r27.u32 + 9, ctx.r17.u8);
	// stb r17,10(r27)
	REX_STORE_U8(ctx.r27.u32 + 10, ctx.r17.u8);
	// beq cr6,0x8233c9f4
	if (ctx.cr6.eq) goto loc_8233C9F4;
	// extsw r3,r9
	ctx.r3.s64 = ctx.r9.s32;
	// lfs f8,40(r20)
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 40);
	ctx.f8.f64 = f64(temp.f32);
	// std r3,5640(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 5640, ctx.r3.u64);
	// lfd f7,5640(r1)
	ctx.f7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 5640);
	// fcfid f6,f7
	ctx.f6.f64 = f64(ctx.f7.s64);
	// frsp f5,f6
	ctx.f5.f64 = f64(f32(ctx.f6.f64));
	// fmuls f0,f5,f8
	ctx.f0.f64 = f64(f32(ctx.f5.f64 * ctx.f8.f64));
	// fcmpu cr6,f0,f30
	ctx.cr6.Compare(ctx.f0.f64, ctx.f30.f64);
	// bgt cr6,0x8233c754
	if (ctx.cr6.gt) goto loc_8233C754;
	// fneg f0,f0
	ctx.f0.u64 = ctx.f0.u64 ^ 0x8000000000000000;
loc_8233C754:
	// lfs f4,32(r20)
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 32);
	ctx.f4.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f4
	ctx.cr6.Compare(ctx.f0.f64, ctx.f4.f64);
	// ble cr6,0x8233c774
	if (!ctx.cr6.gt) goto loc_8233C774;
	// stb r16,9(r27)
	REX_STORE_U8(ctx.r27.u32 + 9, ctx.r16.u8);
	// lfs f3,48(r20)
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 48);
	ctx.f3.f64 = f64(temp.f32);
	// fcmpu cr6,f3,f30
	ctx.cr6.Compare(ctx.f3.f64, ctx.f30.f64);
	// beq cr6,0x8233c774
	if (ctx.cr6.eq) goto loc_8233C774;
	// stb r16,10(r27)
	REX_STORE_U8(ctx.r27.u32 + 10, ctx.r16.u8);
loc_8233C774:
	// cmpwi cr6,r10,128
	ctx.cr6.Compare<i32>(ctx.r10.s32, 128, ctx.xer);
	// blt cr6,0x8233c78c
	if (ctx.cr6.lt) goto loc_8233C78C;
	// addi r11,r10,-54
	ctx.r11.s64 = ctx.r10.s64 + -54;
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// add r5,r11,r7
	ctx.r5.u64 = ctx.r11.u64 + ctx.r7.u64;
	// b 0x8233c798
	goto loc_8233C798;
loc_8233C78C:
	// lwz r11,5460(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 5460);
	// rlwinm r10,r10,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 6) & 0xFFFFFFC0;
	// add r5,r11,r10
	ctx.r5.u64 = ctx.r11.u64 + ctx.r10.u64;
loc_8233C798:
	// lis r10,3
	ctx.r10.s64 = 196608;
	// lbz r4,25(r20)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r20.u32 + 25);
	// ori r9,r10,34623
	ctx.r9.u64 = ctx.r10.u64 | 34623;
	// lbzx r6,r8,r9
	ctx.r6.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r9.u32);
	// mr r3,r6
	ctx.r3.u64 = ctx.r6.u64;
	// bl 0x82344c70
	ctx.lr = 0x8233C7B0;
	sub_82344C70(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,5760
	ctx.r10.s64 = ctx.r1.s64 + 5760;
	// lbz r4,24(r20)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r20.u32 + 24);
	// mr r3,r6
	ctx.r3.u64 = ctx.r6.u64;
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r6,8(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// stw r7,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r7.u32);
	// stw r6,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r6.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// bl 0x82344c70
	ctx.lr = 0x8233C7E4;
	sub_82344C70(ctx, base);
	// lwz r28,0(r3)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r11,r1,5616
	ctx.r11.s64 = ctx.r1.s64 + 5616;
	// lwz r26,4(r3)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// lwz r25,8(r3)
	ctx.r25.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// addi r10,r1,5604
	ctx.r10.s64 = ctx.r1.s64 + 5604;
	// lwz r3,12(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// addi r9,r1,5632
	ctx.r9.s64 = ctx.r1.s64 + 5632;
	// addi r8,r1,5608
	ctx.r8.s64 = ctx.r1.s64 + 5608;
	// stfs f30,5600(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5600, temp.u32);
	// addi r7,r1,5600
	ctx.r7.s64 = ctx.r1.s64 + 5600;
	// lfs f13,5768(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5768);
	ctx.f13.f64 = f64(temp.f32);
	// stw r28,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r28.u32);
	// addi r6,r1,5600
	ctx.r6.s64 = ctx.r1.s64 + 5600;
	// stw r26,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r26.u32);
	// addi r4,r1,5608
	ctx.r4.s64 = ctx.r1.s64 + 5608;
	// stw r25,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r25.u32);
	// addi r30,r1,5632
	ctx.r30.s64 = ctx.r1.s64 + 5632;
	// stw r3,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r3.u32);
	// addi r29,r1,5604
	ctx.r29.s64 = ctx.r1.s64 + 5604;
	// lfs f2,5624(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5624);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,5620(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5620);
	ctx.f1.f64 = f64(temp.f32);
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
	// lfs f0,5616(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5616);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f2,5608(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5608, temp.u32);
	// stfs f1,5632(r1)
	temp.f32 = f32(ctx.f1.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5632, temp.u32);
	// stfs f0,5604(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,5664
	ctx.r10.s64 = ctx.r1.s64 + 5664;
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r9,8
	ctx.r9.s64 = 8;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lfs f12,5764(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5764);
	ctx.f12.f64 = f64(temp.f32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lfs f11,5760(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5760);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f30,5604(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, temp.u32);
	// stfs f13,5632(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5632, temp.u32);
	// stfs f12,5608(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5608, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f11,5600(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5600, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v8,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// vsubfp v0,v12,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8233C8AC:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8233c8ac
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8233C8AC;
	// addi r8,r1,5696
	ctx.r8.s64 = ctx.r1.s64 + 5696;
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// addi r7,r1,5680
	ctx.r7.s64 = ctx.r1.s64 + 5680;
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// addi r6,r1,5664
	ctx.r6.s64 = ctx.r1.s64 + 5664;
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// addi r5,r1,5616
	ctx.r5.s64 = ctx.r1.s64 + 5616;
	// lvx128 v11,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v13,v13,v11
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)));
	// lvx128 v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v9,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v13,v12,v10,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v8,v0,v9,v13
	simde_mm_store_ps(ctx.v8.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v8,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f2,5624(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5624);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,5616(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5616);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x829ffda8
	ctx.lr = 0x8233C904;
	sub_829FFDA8(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r4,r1,5600
	ctx.r4.s64 = ctx.r1.s64 + 5600;
	// lis r3,0
	ctx.r3.s64 = 0;
	// lis r9,1
	ctx.r9.s64 = 65536;
	// ori r11,r3,32768
	ctx.r11.u64 = ctx.r3.u64 | 32768;
	// lfs f13,-14120(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14120);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f10,f0,f13
	ctx.f10.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// fctiwz f9,f10
	ctx.f9.s64 = std::isnan(ctx.f10.f64) ? i64(INT_MIN) : (ctx.f10.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f10.f64));
	// stfiwx f9,0,r4
	REX_STORE_U32(ctx.r4.u32, ctx.f9.u32);
	// lwz r10,5600(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5600);
	// clrlwi r10,r10,16
	ctx.r10.u64 = ctx.r10.u32 & 0xFFFF;
	// cmpw cr6,r10,r11
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
	// subf r18,r9,r10
	ctx.r18.u64 = ctx.r10.u64 - ctx.r9.u64;
	// bgt cr6,0x8233c944
	if (ctx.cr6.gt) goto loc_8233C944;
	// mr r18,r10
	ctx.r18.u64 = ctx.r10.u64;
loc_8233C944:
	// lfs f8,40(r20)
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 40);
	ctx.f8.f64 = f64(temp.f32);
	// stw r18,5600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5600, ctx.r18.u32);
	// fcmpu cr6,f8,f30
	ctx.cr6.Compare(ctx.f8.f64, ctx.f30.f64);
	// bge cr6,0x8233c974
	if (!ctx.cr6.lt) goto loc_8233C974;
	// subf r7,r11,r18
	ctx.r7.u64 = ctx.r18.u64 - ctx.r11.u64;
	// mr r8,r11
	ctx.r8.u64 = ctx.r11.u64;
	// clrlwi r11,r7,16
	ctx.r11.u64 = ctx.r7.u32 & 0xFFFF;
	// cmpw cr6,r11,r8
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r8.s32, ctx.xer);
	// subf r18,r9,r11
	ctx.r18.u64 = ctx.r11.u64 - ctx.r9.u64;
	// bgt cr6,0x8233c970
	if (ctx.cr6.gt) goto loc_8233C970;
	// mr r18,r11
	ctx.r18.u64 = ctx.r11.u64;
loc_8233C970:
	// stw r18,5600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5600, ctx.r18.u32);
loc_8233C974:
	// lwz r10,80(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 80);
	// addi r11,r1,5776
	ctx.r11.s64 = ctx.r1.s64 + 5776;
	// lbz r6,6(r27)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// stw r10,5604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, ctx.r10.u32);
	// stw r11,5604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, ctx.r11.u32);
	// stw r17,5604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, ctx.r17.u32);
	// beq cr6,0x8233c9f8
	if (ctx.cr6.eq) goto loc_8233C9F8;
	// clrlwi r9,r6,24
	ctx.r9.u64 = ctx.r6.u32 & 0xFF;
	// lwz r8,0(r20)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r20.u32 + 0);
	// stw r9,5604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, ctx.r9.u32);
loc_8233C9A0:
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// blt cr6,0x8233c9cc
	if (ctx.cr6.lt) goto loc_8233C9CC;
	// beq cr6,0x8233c9c0
	if (ctx.cr6.eq) goto loc_8233C9C0;
	// cmplwi cr6,r8,3
	ctx.cr6.Compare<u32>(ctx.r8.u32, 3, ctx.xer);
	// bge cr6,0x8233c9d4
	if (!ctx.cr6.lt) goto loc_8233C9D4;
	// lfs f7,8(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 8);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,0(r11)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// b 0x8233c9d4
	goto loc_8233C9D4;
loc_8233C9C0:
	// lfs f6,4(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 4);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f6,0(r11)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// b 0x8233c9d4
	goto loc_8233C9D4;
loc_8233C9CC:
	// lfs f5,0(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f5.f64 = f64(temp.f32);
	// stfs f5,0(r11)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
loc_8233C9D4:
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// addi r10,r10,16
	ctx.r10.s64 = ctx.r10.s64 + 16;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8233c9a0
	if (!ctx.cr6.eq) goto loc_8233C9A0;
	// stw r10,5604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, ctx.r10.u32);
	// stw r11,5604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, ctx.r11.u32);
	// b 0x8233c9f8
	goto loc_8233C9F8;
loc_8233C9F4:
	// lwz r18,5600(r1)
	ctx.r18.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5600);
loc_8233C9F8:
	// addi r10,r1,5664
	ctx.r10.s64 = ctx.r1.s64 + 5664;
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8233CA08:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8233ca08
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8233CA08;
	// addi r3,r1,5712
	ctx.r3.s64 = ctx.r1.s64 + 5712;
	// lwz r4,12(r27)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// addi r11,r1,5616
	ctx.r11.s64 = ctx.r1.s64 + 5616;
	// lwz r30,80(r27)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r27.u32 + 80);
	// rlwinm r9,r4,0,28,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x8;
	// lwz r29,72(r27)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r27.u32 + 72);
	// mr r31,r24
	ctx.r31.u64 = ctx.r24.u64;
	// addi r10,r24,960
	ctx.r10.s64 = ctx.r24.s64 + 960;
	// lvx128 v127,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// stvx128 v127,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// beq cr6,0x8233cbe4
	if (ctx.cr6.eq) goto loc_8233CBE4;
	// lis r7,3
	ctx.r7.s64 = 196608;
	// lwz r8,124(r27)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r27.u32 + 124);
	// lhz r11,4(r27)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r27.u32 + 4);
	// addi r3,r1,5904
	ctx.r3.s64 = ctx.r1.s64 + 5904;
	// ori r6,r7,34576
	ctx.r6.u64 = ctx.r7.u64 | 34576;
	// lwz r4,5728(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5728);
	// li r7,1
	ctx.r7.s64 = 1;
	// clrlwi r5,r11,21
	ctx.r5.u64 = ctx.r11.u32 & 0x7FF;
	// lwzx r6,r8,r6
	ctx.r6.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r6.u32);
	// bl 0x82377b18
	ctx.lr = 0x8233CA74;
	sub_82377B18(ctx, base);
	// lbz r8,6(r27)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// lwz r7,96(r27)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r27.u32 + 96);
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// ble cr6,0x8233cbd8
	if (!ctx.cr6.gt) goto loc_8233CBD8;
	// addi r5,r1,5696
	ctx.r5.s64 = ctx.r1.s64 + 5696;
	// addi r3,r1,5680
	ctx.r3.s64 = ctx.r1.s64 + 5680;
	// addi r11,r1,5664
	ctx.r11.s64 = ctx.r1.s64 + 5664;
	// lvx128 v12,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v11,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8233CAA0:
	// lwz r10,0(r7)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// cmpwi cr6,r10,-1
	ctx.cr6.Compare<i32>(ctx.r10.s32, -1, ctx.xer);
	// bne cr6,0x8233cb14
	if (!ctx.cr6.eq) goto loc_8233CB14;
	// addi r10,r1,5608
	ctx.r10.s64 = ctx.r1.s64 + 5608;
	// lfs f4,8(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f4.f64 = f64(temp.f32);
	// addi r9,r1,5632
	ctx.r9.s64 = ctx.r1.s64 + 5632;
	// lfs f3,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f3.f64 = f64(temp.f32);
	// addi r6,r1,5604
	ctx.r6.s64 = ctx.r1.s64 + 5604;
	// lfs f2,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f2.f64 = f64(temp.f32);
	// addi r5,r1,5600
	ctx.r5.s64 = ctx.r1.s64 + 5600;
	// stfs f4,5604(r1)
	temp.f32 = f32(ctx.f4.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, temp.u32);
	// stfs f3,5632(r1)
	temp.f32 = f32(ctx.f3.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5632, temp.u32);
	// stfs f2,5608(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5608, temp.u32);
	// stfs f30,5600(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5600, temp.u32);
	// lvlx v9,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v9,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lvlx v8,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v8,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v9,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmaddcfp128 v13,v12,v13,v127
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v127.f32)));
	// vmaddfp v13,v9,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v7,v0,v10,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v7,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x8233cb98
	goto loc_8233CB98;
loc_8233CB14:
	// rlwinm r11,r10,8,25,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 8) & 0x7F;
	// stfs f30,5604(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, temp.u32);
	// addi r3,r1,5908
	ctx.r3.s64 = ctx.r1.s64 + 5908;
	// rlwinm r9,r11,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// clrlwi r10,r10,8
	ctx.r10.u64 = ctx.r10.u32 & 0xFFFFFF;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// addi r6,r1,5600
	ctx.r6.s64 = ctx.r1.s64 + 5600;
	// rlwinm r9,r11,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r5,r1,5608
	ctx.r5.s64 = ctx.r1.s64 + 5608;
	// addi r28,r1,5632
	ctx.r28.s64 = ctx.r1.s64 + 5632;
	// addi r26,r1,5604
	ctx.r26.s64 = ctx.r1.s64 + 5604;
	// lwzx r11,r9,r3
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r3.u32);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lfs f1,8(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f0,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f1,5632(r1)
	temp.f32 = f32(ctx.f1.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5632, temp.u32);
	// stfs f0,5608(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5608, temp.u32);
	// stfs f13,5600(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5600, temp.u32);
	// lvlx v9,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v9,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lvlx v8,0,r26
	temp.u32 = ctx.r26.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v8,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v9,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmaddcfp128 v13,v12,v13,v127
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v127.f32)));
	// vmaddfp v13,v9,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v6,v0,v10,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v6,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8233CB98:
	// lvx128 v0,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r31,960
	ctx.r6.s64 = ctx.r31.s64 + 960;
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// addi r8,r8,-1
	ctx.r8.s64 = ctx.r8.s64 + -1;
	// vspltw v9,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// addi r30,r30,16
	ctx.r30.s64 = ctx.r30.s64 + 16;
	// addi r29,r29,32
	ctx.r29.s64 = ctx.r29.s64 + 32;
	// vmulfp128 v13,v13,v12
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v12.f32)));
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// vmaddfp v13,v9,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v5,v0,v10,v13
	simde_mm_store_ps(ctx.v5.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v5,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bgt cr6,0x8233caa0
	if (ctx.cr6.gt) goto loc_8233CAA0;
loc_8233CBD8:
	// addi r3,r1,5904
	ctx.r3.s64 = ctx.r1.s64 + 5904;
	// bl 0x82377ee0
	ctx.lr = 0x8233CBE0;
	sub_82377EE0(ctx, base);
	// b 0x8233ccb0
	goto loc_8233CCB0;
loc_8233CBE4:
	// lbz r11,6(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x8233ccb0
	if (!ctx.cr6.gt) goto loc_8233CCB0;
	// addi r5,r1,5696
	ctx.r5.s64 = ctx.r1.s64 + 5696;
	// stfs f30,5600(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5600, temp.u32);
	// addi r4,r1,5680
	ctx.r4.s64 = ctx.r1.s64 + 5680;
	// addi r3,r1,5664
	ctx.r3.s64 = ctx.r1.s64 + 5664;
	// lvx128 v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v9,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v8,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8233CC0C:
	// addi r9,r1,5608
	ctx.r9.s64 = ctx.r1.s64 + 5608;
	// lfs f12,8(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f12.f64 = f64(temp.f32);
	// addi r8,r1,5604
	ctx.r8.s64 = ctx.r1.s64 + 5604;
	// lfs f11,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f11.f64 = f64(temp.f32);
	// addi r7,r1,5632
	ctx.r7.s64 = ctx.r1.s64 + 5632;
	// lfs f10,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f10.f64 = f64(temp.f32);
	// addi r6,r1,5600
	ctx.r6.s64 = ctx.r1.s64 + 5600;
	// stfs f12,5632(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5632, temp.u32);
	// stfs f11,5604(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, temp.u32);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stfs f10,5608(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5608, temp.u32);
	// addi r30,r30,16
	ctx.r30.s64 = ctx.r30.s64 + 16;
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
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
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmaddcfp128 v13,v10,v13,v127
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v127.f32)));
	// vmaddfp v13,v12,v9,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v4,v0,v8,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v4,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// lvx128 v0,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r29,r29,32
	ctx.r29.s64 = ctx.r29.s64 + 32;
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmulfp128 v13,v13,v10
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vmaddfp v13,v12,v9,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v3,v0,v8,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v3,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r10,16
	ctx.r10.s64 = ctx.r10.s64 + 16;
	// bgt cr6,0x8233cc0c
	if (ctx.cr6.gt) goto loc_8233CC0C;
	// b 0x8233ccb0
	goto loc_8233CCB0;
loc_8233CCAC:
	// lwz r18,5600(r1)
	ctx.r18.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5600);
loc_8233CCB0:
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lfs f2,5624(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5624);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,5616(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5616);
	ctx.f1.f64 = f64(temp.f32);
	// addi r3,r11,25856
	ctx.r3.s64 = ctx.r11.s64 + 25856;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,48(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f3,1116(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1116);
	ctx.f3.f64 = f64(temp.f32);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x8233CCD8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lbz r4,7(r27)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r27.u32 + 7);
	// mr r23,r17
	ctx.r23.u64 = ctx.r17.u64;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// lfs f0,18928(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 18928);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f25,f1,f0
	ctx.f25.f64 = f64(f32(ctx.f1.f64 + ctx.f0.f64));
	// beq cr6,0x8233d54c
	if (ctx.cr6.eq) goto loc_8233D54C;
	// lfs f28,5640(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5640);
	ctx.f28.f64 = f64(temp.f32);
	// lwz r22,5600(r1)
	ctx.r22.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5600);
	// lfs f29,5640(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5640);
	ctx.f29.f64 = f64(temp.f32);
	// lwz r21,5640(r1)
	ctx.r21.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5640);
loc_8233CD04:
	// lwz r11,12(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// lwz r10,72(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 72);
	// rlwinm r3,r11,0,30,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x8233cd4c
	if (ctx.cr6.eq) goto loc_8233CD4C;
	// cmpwi cr6,r23,0
	ctx.cr6.Compare<i32>(ctx.r23.s32, 0, ctx.xer);
	// bne cr6,0x8233cd34
	if (!ctx.cr6.eq) goto loc_8233CD34;
	// lbz r15,6(r27)
	ctx.r15.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// stb r17,0(r27)
	REX_STORE_U8(ctx.r27.u32 + 0, ctx.r17.u8);
	// addi r11,r15,255
	ctx.r11.s64 = ctx.r15.s64 + 255;
	// stb r11,6(r27)
	REX_STORE_U8(ctx.r27.u32 + 6, ctx.r11.u8);
	// b 0x8233cd4c
	goto loc_8233CD4C;
loc_8233CD34:
	// rlwinm r11,r11,4,28,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xF;
	// addi r8,r11,1
	ctx.r8.s64 = ctx.r11.s64 + 1;
	// cmplw cr6,r23,r8
	ctx.cr6.Compare<u32>(ctx.r23.u32, ctx.r8.u32, ctx.xer);
	// bne cr6,0x8233cd4c
	if (!ctx.cr6.eq) goto loc_8233CD4C;
	// stb r15,6(r27)
	REX_STORE_U8(ctx.r27.u32 + 6, ctx.r15.u8);
	// stb r16,0(r27)
	REX_STORE_U8(ctx.r27.u32 + 0, ctx.r16.u8);
loc_8233CD4C:
	// lbz r29,6(r27)
	ctx.r29.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// ble cr6,0x8233cf4c
	if (!ctx.cr6.gt) goto loc_8233CF4C;
	// vspltisw v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x1)));
	// fneg f9,f24
	ctx.fpscr.DisableFlushMode();
	ctx.f9.u64 = ctx.f24.u64 ^ 0x8000000000000000;
	// stfs f23,5604(r1)
	temp.f32 = f32(ctx.f23.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, temp.u32);
	// vspltisw128 v127,0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_set1_epi32(int(0x0)));
	// stfs f24,5632(r1)
	temp.f32 = f32(ctx.f24.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5632, temp.u32);
	// rlwinm r28,r23,6,0,25
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 6) & 0xFFFFFFC0;
	// stfs f30,5600(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5600, temp.u32);
	// fneg f31,f22
	ctx.f31.u64 = ctx.f22.u64 ^ 0x8000000000000000;
	// stfs f30,5744(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5744, temp.u32);
	// addi r31,r24,480
	ctx.r31.s64 = ctx.r24.s64 + 480;
	// stfs f30,5732(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5732, temp.u32);
	// addi r30,r10,24
	ctx.r30.s64 = ctx.r10.s64 + 24;
	// stfs f9,5748(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5748, temp.u32);
	// vcsxwfp128 v126,v0,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v126.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v0.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// stfs f30,5736(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5736, temp.u32);
loc_8233CD94:
	// lwz r11,-4(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -4);
	// lfs f28,0(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f28.f64 = f64(temp.f32);
	// fcmpu cr6,f27,f30
	ctx.cr6.Compare(ctx.f27.f64, ctx.f30.f64);
	// add r11,r11,r28
	ctx.r11.u64 = ctx.r11.u64 + ctx.r28.u64;
	// addi r9,r11,32
	ctx.r9.s64 = ctx.r11.s64 + 32;
	// stfs f31,36(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 36, temp.u32);
	// stfs f30,0(r9)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r9.u32 + 0, temp.u32);
	// blt cr6,0x8233cdcc
	if (ctx.cr6.lt) goto loc_8233CDCC;
	// bso cr6,0x8233cdcc
	if (ctx.cr6.so) goto loc_8233CDCC;
	// fcmpu cr6,f27,f26
	ctx.cr6.Compare(ctx.f27.f64, ctx.f26.f64);
	// bge cr6,0x8233cdcc
	if (!ctx.cr6.lt) goto loc_8233CDCC;
	// fsubs f8,f26,f27
	ctx.f8.f64 = f64(f32(ctx.f26.f64 - ctx.f27.f64));
	// fdivs f7,f31,f8
	ctx.f7.f64 = f64(f32(ctx.f31.f64 / ctx.f8.f64));
	// stfs f7,36(r11)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r11.u32 + 36, temp.u32);
loc_8233CDCC:
	// addi r10,r31,480
	ctx.r10.s64 = ctx.r31.s64 + 480;
	// stfs f30,40(r11)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r11.u32 + 40, temp.u32);
	// lvx128 v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// cmpwi cr6,r23,0
	ctx.cr6.Compare<i32>(ctx.r23.s32, 0, ctx.xer);
	// lvx128 v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vaddfp v0,v0,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v0,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bne cr6,0x8233cdf4
	if (!ctx.cr6.eq) goto loc_8233CDF4;
	// lvx128 v12,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x8233cdfc
	goto loc_8233CDFC;
loc_8233CDF4:
	// addi r7,r11,-48
	ctx.r7.s64 = ctx.r11.s64 + -48;
	// lvx128 v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8233CDFC:
	// vsubfp v12,v12,v0
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r6,r1,5604
	ctx.r6.s64 = ctx.r1.s64 + 5604;
	// addi r5,r11,48
	ctx.r5.s64 = ctx.r11.s64 + 48;
	// vor128 v10,v126,v126
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_load_si128((simde__m128i*)ctx.v126.u8));
	// addi r4,r1,5608
	ctx.r4.s64 = ctx.r1.s64 + 5608;
	// fmr f3,f28
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.f3.f64 = ctx.f28.f64;
	// addi r3,r1,5632
	ctx.r3.s64 = ctx.r1.s64 + 5632;
	// fmr f2,f25
	ctx.f2.f64 = ctx.f25.f64;
	// addi r11,r31,484
	ctx.r11.s64 = ctx.r31.s64 + 484;
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,5608
	ctx.r9.s64 = ctx.r1.s64 + 5608;
	// vspltw v13,v13,0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0xFF));
	// stfs f28,5608(r1)
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5608, temp.u32);
	// addi r8,r1,5740
	ctx.r8.s64 = ctx.r1.s64 + 5740;
	// addi r7,r1,5640
	ctx.r7.s64 = ctx.r1.s64 + 5640;
	// addi r6,r1,5600
	ctx.r6.s64 = ctx.r1.s64 + 5600;
	// addi r26,r1,5732
	ctx.r26.s64 = ctx.r1.s64 + 5732;
	// addi r25,r1,5744
	ctx.r25.s64 = ctx.r1.s64 + 5744;
	// vmulfp128 v13,v12,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vaddfp v2,v0,v13
	simde_mm_store_ps(ctx.v2.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v2,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v2.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v127,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,5736
	ctx.r5.s64 = ctx.r1.s64 + 5736;
	// lvx128 v12,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v0,v12,v12
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32), 0xEF));
	// lvlx v13,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v9,v13,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0xFF));
	// addi r4,r1,5748
	ctx.r4.s64 = ctx.r1.s64 + 5748;
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v8,v0,v126
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v126.f32)));
	// vcmpeqfp128 v11,v0,v127
	simde_mm_store_ps(ctx.v11.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vmulfp128 v7,v13,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v10,v8,v7,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v7.f32)), simde_mm_load_ps(ctx.v10.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v13,v13,v10,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v13,v12,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v11,v13,v0,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// vmulfp128 v1,v11,v9
	simde_mm_store_ps(ctx.v1.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32)));
	// stvx v1,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lvx128 v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v31,v13,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v31,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f6,0(r10)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f5,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f4,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f4.f64 = f64(temp.f32);
	// stfs f6,5608(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5608, temp.u32);
	// stfs f5,5740(r1)
	temp.f32 = f32(ctx.f5.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5740, temp.u32);
	// stfs f4,5640(r1)
	temp.f32 = f32(ctx.f4.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 5640, temp.u32);
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,5616
	ctx.r9.s64 = ctx.r1.s64 + 5616;
	// lvlx v10,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v9,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v8,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r26
	temp.u32 = ctx.r26.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r25
	temp.u32 = ctx.r25.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vcmpeqfp v13,v0,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// addi r8,r1,5616
	ctx.r8.s64 = ctx.r1.s64 + 5616;
	// vnor v13,v13,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_xor_si128(simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_set1_epi32(-1)));
	// vsel v13,v0,v12,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8))));
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f1,5616(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5616);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f0,5620(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5620);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,5624(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5624);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f1,0(r10)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r10.u32 + 0, temp.u32);
	// stfs f0,0(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// stfs f13,4(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// lfs f1,-960(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -960);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82338208
	ctx.lr = 0x8233CF38;
	sub_82338208(ctx, base);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r30,r30,32
	ctx.r30.s64 = ctx.r30.s64 + 32;
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// bgt cr6,0x8233cd94
	if (ctx.cr6.gt) goto loc_8233CD94;
loc_8233CF4C:
	// lwz r7,76(r27)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r27.u32 + 76);
	// rlwinm r6,r23,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 2) & 0xFFFFFFFC;
	// lbz r5,0(r27)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// lfsx f31,r6,r7
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + ctx.r7.u32);
	ctx.f31.f64 = f64(temp.f32);
	// bne cr6,0x8233cfbc
	if (!ctx.cr6.eq) goto loc_8233CFBC;
	// lbz r31,6(r27)
	ctx.r31.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// addi r9,r24,464
	ctx.r9.s64 = ctx.r24.s64 + 464;
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
	// rotlwi r11,r31,4
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r31.u32, 4);
	// addi r29,r24,480
	ctx.r29.s64 = ctx.r24.s64 + 480;
	// add r10,r11,r24
	ctx.r10.u64 = ctx.r11.u64 + ctx.r24.u64;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// add r6,r11,r9
	ctx.r6.u64 = ctx.r11.u64 + ctx.r9.u64;
	// addi r4,r10,-16
	ctx.r4.s64 = ctx.r10.s64 + -16;
	// ble cr6,0x8233d04c
	if (!ctx.cr6.gt) goto loc_8233D04C;
loc_8233CF8C:
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82335fe0
	ctx.lr = 0x8233CF9C;
	sub_82335FE0(ctx, base);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// addi r30,r30,16
	ctx.r30.s64 = ctx.r30.s64 + 16;
	// addi r29,r29,16
	ctx.r29.s64 = ctx.r29.s64 + 16;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// bgt cr6,0x8233cf8c
	if (ctx.cr6.gt) goto loc_8233CF8C;
	// b 0x8233d04c
	goto loc_8233D04C;
loc_8233CFBC:
	// lbz r29,8(r27)
	ctx.r29.u64 = REX_LOAD_U8(ctx.r27.u32 + 8);
	// mr r31,r29
	ctx.r31.u64 = ctx.r29.u64;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// ble cr6,0x8233cff8
	if (!ctx.cr6.gt) goto loc_8233CFF8;
	// addi r5,r24,480
	ctx.r5.s64 = ctx.r24.s64 + 480;
loc_8233CFD0:
	// addi r30,r5,16
	ctx.r30.s64 = ctx.r5.s64 + 16;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r5,-464
	ctx.r4.s64 = ctx.r5.s64 + -464;
	// addi r3,r5,-480
	ctx.r3.s64 = ctx.r5.s64 + -480;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// bl 0x82335fe0
	ctx.lr = 0x8233CFE8;
	sub_82335FE0(ctx, base);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// bgt cr6,0x8233cfd0
	if (ctx.cr6.gt) goto loc_8233CFD0;
loc_8233CFF8:
	// lbz r11,6(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// addi r9,r24,464
	ctx.r9.s64 = ctx.r24.s64 + 464;
	// rotlwi r10,r11,4
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 4);
	// subf r11,r29,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r29.u64;
	// add r5,r10,r9
	ctx.r5.u64 = ctx.r10.u64 + ctx.r9.u64;
	// addi r31,r11,-1
	ctx.r31.s64 = ctx.r11.s64 + -1;
	// add r11,r10,r24
	ctx.r11.u64 = ctx.r10.u64 + ctx.r24.u64;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// addi r3,r11,-16
	ctx.r3.s64 = ctx.r11.s64 + -16;
	// ble cr6,0x8233d04c
	if (!ctx.cr6.gt) goto loc_8233D04C;
loc_8233D020:
	// addi r30,r5,-16
	ctx.r30.s64 = ctx.r5.s64 + -16;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// addi r29,r3,-16
	ctx.r29.s64 = ctx.r3.s64 + -16;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x82335fe0
	ctx.lr = 0x8233D038;
	sub_82335FE0(ctx, base);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// bgt cr6,0x8233d020
	if (ctx.cr6.gt) goto loc_8233D020;
loc_8233D04C:
	// cmplwi cr6,r20,0
	ctx.cr6.Compare<u32>(ctx.r20.u32, 0, ctx.xer);
	// beq cr6,0x8233d3b0
	if (ctx.cr6.eq) goto loc_8233D3B0;
	// lbz r11,2(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 2);
	// addi r26,r1,5776
	ctx.r26.s64 = ctx.r1.s64 + 5776;
	// lwz r4,124(r27)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r27.u32 + 124);
	// lwz r8,72(r27)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r27.u32 + 72);
	// cmpwi cr6,r11,128
	ctx.cr6.Compare<i32>(ctx.r11.s32, 128, ctx.xer);
	// add r10,r4,r19
	ctx.r10.u64 = ctx.r4.u64 + ctx.r19.u64;
	// blt cr6,0x8233d080
	if (ctx.cr6.lt) goto loc_8233D080;
	// addi r3,r11,-54
	ctx.r3.s64 = ctx.r11.s64 + -54;
	// rlwinm r11,r3,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 6) & 0xFFFFFFC0;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// b 0x8233d08c
	goto loc_8233D08C;
loc_8233D080:
	// lwz r10,5460(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 5460);
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
loc_8233D08C:
	// addi r10,r1,5664
	ctx.r10.s64 = ctx.r1.s64 + 5664;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8233D098:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8233d098
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8233D098;
	// lbz r25,6(r27)
	ctx.r25.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// cmpwi cr6,r25,0
	ctx.cr6.Compare<i32>(ctx.r25.s32, 0, ctx.xer);
	// ble cr6,0x8233d2e0
	if (!ctx.cr6.gt) goto loc_8233D2E0;
	// addi r28,r8,16
	ctx.r28.s64 = ctx.r8.s64 + 16;
	// addi r8,r1,5712
	ctx.r8.s64 = ctx.r1.s64 + 5712;
	// addi r7,r1,5696
	ctx.r7.s64 = ctx.r1.s64 + 5696;
	// addi r6,r1,5680
	ctx.r6.s64 = ctx.r1.s64 + 5680;
	// addi r5,r1,5664
	ctx.r5.s64 = ctx.r1.s64 + 5664;
	// mr r31,r24
	ctx.r31.u64 = ctx.r24.u64;
	// lvx128 v124,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v124.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v127,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v126,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v125,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v125.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8233D0E0:
	// lvx128 v0,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r29,r31,480
	ctx.r29.s64 = ctx.r31.s64 + 480;
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// mr r30,r17
	ctx.r30.u64 = ctx.r17.u64;
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmaddcfp128 v13,v127,v13,v124
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v124.f32)));
	// vmaddfp128 v13,v12,v126,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v126.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp128 v13,v0,v125,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v125.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v13,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmulfp128 v13,v13,v127
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vmaddfp128 v13,v12,v126,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v126.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp128 v13,v0,v125,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v125.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v13,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lbz r4,9(r27)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r27.u32 + 9);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x8233d204
	if (ctx.cr6.eq) goto loc_8233D204;
	// lfs f0,0(r26)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f11,32(r20)
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 32);
	ctx.f11.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f30
	ctx.cr6.Compare(ctx.f0.f64, ctx.f30.f64);
	// lfs f12,36(r20)
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 36);
	ctx.f12.f64 = f64(temp.f32);
	// ble cr6,0x8233d150
	if (!ctx.cr6.gt) goto loc_8233D150;
	// fmr f13,f0
	ctx.f13.f64 = ctx.f0.f64;
	// b 0x8233d154
	goto loc_8233D154;
loc_8233D150:
	// fneg f13,f0
	ctx.f13.u64 = ctx.f0.u64 ^ 0x8000000000000000;
loc_8233D154:
	// fcmpu cr6,f13,f11
	ctx.cr6.Compare(ctx.f13.f64, ctx.f11.f64);
	// ble cr6,0x8233d204
	if (!ctx.cr6.gt) goto loc_8233D204;
	// fcmpu cr6,f0,f30
	ctx.cr6.Compare(ctx.f0.f64, ctx.f30.f64);
	// ble cr6,0x8233d16c
	if (!ctx.cr6.gt) goto loc_8233D16C;
	// fmr f29,f0
	ctx.f29.f64 = ctx.f0.f64;
	// b 0x8233d170
	goto loc_8233D170;
loc_8233D16C:
	// fneg f29,f0
	ctx.f29.u64 = ctx.f0.u64 ^ 0x8000000000000000;
loc_8233D170:
	// fcmpu cr6,f29,f12
	ctx.cr6.Compare(ctx.f29.f64, ctx.f12.f64);
	// ble cr6,0x8233d17c
	if (!ctx.cr6.gt) goto loc_8233D17C;
	// fmr f29,f12
	ctx.f29.f64 = ctx.f12.f64;
loc_8233D17C:
	// lfs f10,40(r20)
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 40);
	ctx.f10.f64 = f64(temp.f32);
	// fcmpu cr6,f10,f30
	ctx.cr6.Compare(ctx.f10.f64, ctx.f30.f64);
	// bge cr6,0x8233d18c
	if (!ctx.cr6.lt) goto loc_8233D18C;
	// fneg f29,f29
	ctx.f29.u64 = ctx.f29.u64 ^ 0x8000000000000000;
loc_8233D18C:
	// fabs f13,f0
	ctx.f13.u64 = ctx.f0.u64 & ~0x8000000000000000;
	// mr r22,r18
	ctx.r22.u64 = ctx.r18.u64;
	// stw r22,5600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5600, ctx.r22.u32);
	// fcmpu cr6,f13,f12
	ctx.cr6.Compare(ctx.f13.f64, ctx.f12.f64);
	// bge cr6,0x8233d1d8
	if (!ctx.cr6.lt) goto loc_8233D1D8;
	// fabs f0,f0
	ctx.f0.u64 = ctx.f0.u64 & ~0x8000000000000000;
	// extsw r3,r18
	ctx.r3.s64 = ctx.r18.s32;
	// fsubs f9,f12,f11
	ctx.f9.f64 = f64(f32(ctx.f12.f64 - ctx.f11.f64));
	// addi r11,r1,5600
	ctx.r11.s64 = ctx.r1.s64 + 5600;
	// std r3,5760(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 5760, ctx.r3.u64);
	// lfd f8,5760(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 5760);
	// fcfid f7,f8
	ctx.f7.f64 = f64(ctx.f8.s64);
	// fsubs f6,f0,f11
	ctx.f6.f64 = f64(f32(ctx.f0.f64 - ctx.f11.f64));
	// frsp f5,f7
	ctx.f5.f64 = f64(f32(ctx.f7.f64));
	// fdivs f4,f6,f9
	ctx.f4.f64 = f64(f32(ctx.f6.f64 / ctx.f9.f64));
	// fmuls f3,f4,f5
	ctx.f3.f64 = f64(f32(ctx.f4.f64 * ctx.f5.f64));
	// fctiwz f2,f3
	ctx.f2.s64 = std::isnan(ctx.f3.f64) ? i64(INT_MIN) : (ctx.f3.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f3.f64));
	// stfiwx f2,0,r11
	REX_STORE_U32(ctx.r11.u32, ctx.f2.u32);
	// lwz r22,5600(r1)
	ctx.r22.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5600);
loc_8233D1D8:
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
	// fmr f2,f29
	ctx.f2.f64 = ctx.f29.f64;
	// addi r4,r31,8
	ctx.r4.s64 = ctx.r31.s64 + 8;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82338470
	ctx.lr = 0x8233D1F0;
	sub_82338470(ctx, base);
	// mr r5,r22
	ctx.r5.u64 = ctx.r22.u64;
	// addi r4,r31,488
	ctx.r4.s64 = ctx.r31.s64 + 488;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x823383b0
	ctx.lr = 0x8233D200;
	sub_823383B0(ctx, base);
	// mr r30,r16
	ctx.r30.u64 = ctx.r16.u64;
loc_8233D204:
	// lwz r11,0(r20)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r20.u32 + 0);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// blt cr6,0x8233d22c
	if (ctx.cr6.lt) goto loc_8233D22C;
	// beq cr6,0x8233d224
	if (ctx.cr6.eq) goto loc_8233D224;
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// bge cr6,0x8233d230
	if (!ctx.cr6.lt) goto loc_8233D230;
	// addi r21,r31,488
	ctx.r21.s64 = ctx.r31.s64 + 488;
	// b 0x8233d230
	goto loc_8233D230;
loc_8233D224:
	// addi r21,r31,484
	ctx.r21.s64 = ctx.r31.s64 + 484;
	// b 0x8233d230
	goto loc_8233D230;
loc_8233D22C:
	// mr r21,r29
	ctx.r21.u64 = ctx.r29.u64;
loc_8233D230:
	// lfs f0,0(r26)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f11,0(r21)
	temp.u32 = REX_LOAD_U32(ctx.r21.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f13,40(r20)
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 40);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f12,f11,f0
	ctx.f12.f64 = f64(f32(ctx.f11.f64 + ctx.f0.f64));
	// stfs f12,0(r26)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r26.u32 + 0, temp.u32);
	// fadds f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 + ctx.f0.f64));
	// fcmpu cr6,f13,f30
	ctx.cr6.Compare(ctx.f13.f64, ctx.f30.f64);
	// blt cr6,0x8233d25c
	if (ctx.cr6.lt) goto loc_8233D25C;
	// bso cr6,0x8233d25c
	if (ctx.cr6.so) goto loc_8233D25C;
	// fcmpu cr6,f0,f12
	ctx.cr6.Compare(ctx.f0.f64, ctx.f12.f64);
	// bgt cr6,0x8233d270
	if (ctx.cr6.gt) goto loc_8233D270;
loc_8233D25C:
	// lfs f1,40(r20)
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 40);
	ctx.f1.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f30
	ctx.cr6.Compare(ctx.f1.f64, ctx.f30.f64);
	// bge cr6,0x8233d280
	if (!ctx.cr6.lt) goto loc_8233D280;
	// fcmpu cr6,f0,f12
	ctx.cr6.Compare(ctx.f0.f64, ctx.f12.f64);
	// bge cr6,0x8233d280
	if (!ctx.cr6.lt) goto loc_8233D280;
loc_8233D270:
	// fsubs f13,f0,f12
	ctx.f13.f64 = f64(f32(ctx.f0.f64 - ctx.f12.f64));
	// stfs f0,0(r26)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r26.u32 + 0, temp.u32);
	// fadds f12,f13,f11
	ctx.f12.f64 = f64(f32(ctx.f13.f64 + ctx.f11.f64));
	// stfs f12,0(r21)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r21.u32 + 0, temp.u32);
loc_8233D280:
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// lwz r4,0(r28)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x823433f0
	ctx.lr = 0x8233D294;
	sub_823433F0(ctx, base);
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// beq cr6,0x8233d2c8
	if (ctx.cr6.eq) goto loc_8233D2C8;
	// neg r30,r22
	ctx.r30.s64 = static_cast<i64>(-ctx.r22.u64);
	// fmr f2,f29
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f29.f64;
	// addi r4,r31,8
	ctx.r4.s64 = ctx.r31.s64 + 8;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r7,r30
	ctx.r7.u64 = ctx.r30.u64;
	// bl 0x82338470
	ctx.lr = 0x8233D2B8;
	sub_82338470(ctx, base);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// addi r4,r31,488
	ctx.r4.s64 = ctx.r31.s64 + 488;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x823383b0
	ctx.lr = 0x8233D2C8;
	sub_823383B0(ctx, base);
loc_8233D2C8:
	// addi r25,r25,-1
	ctx.r25.s64 = ctx.r25.s64 + -1;
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// addi r28,r28,32
	ctx.r28.s64 = ctx.r28.s64 + 32;
	// cmpwi cr6,r25,0
	ctx.cr6.Compare<i32>(ctx.r25.s32, 0, ctx.xer);
	// bgt cr6,0x8233d0e0
	if (ctx.cr6.gt) goto loc_8233D0E0;
loc_8233D2E0:
	// lbz r11,2(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 2);
	// mr r9,r24
	ctx.r9.u64 = ctx.r24.u64;
	// lwz r10,124(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 124);
	// cmpwi cr6,r11,128
	ctx.cr6.Compare<i32>(ctx.r11.s32, 128, ctx.xer);
	// add r10,r10,r19
	ctx.r10.u64 = ctx.r10.u64 + ctx.r19.u64;
	// blt cr6,0x8233d304
	if (ctx.cr6.lt) goto loc_8233D304;
	// addi r8,r11,-64
	ctx.r8.s64 = ctx.r11.s64 + -64;
	// rlwinm r11,r8,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 6) & 0xFFFFFFC0;
	// b 0x8233d30c
	goto loc_8233D30C;
loc_8233D304:
	// lwz r10,5456(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 5456);
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
loc_8233D30C:
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r10,r1,5664
	ctx.r10.s64 = ctx.r1.s64 + 5664;
	// li r8,8
	ctx.r8.s64 = 8;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_8233D31C:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8233d31c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8233D31C;
	// lbz r11,6(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x8233d3b0
	if (!ctx.cr6.gt) goto loc_8233D3B0;
	// addi r6,r1,5712
	ctx.r6.s64 = ctx.r1.s64 + 5712;
	// addi r5,r1,5696
	ctx.r5.s64 = ctx.r1.s64 + 5696;
	// addi r4,r1,5680
	ctx.r4.s64 = ctx.r1.s64 + 5680;
	// addi r3,r1,5664
	ctx.r3.s64 = ctx.r1.s64 + 5664;
	// lvx128 v8,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8233D35C:
	// lvx128 v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r9,480
	ctx.r10.s64 = ctx.r9.s64 + 480;
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// vmaddfp v13,v11,v13,v8
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v8.f32)));
	// vmaddfp v13,v12,v10,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v30,v0,v9,v13
	simde_mm_store_ps(ctx.v30.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v30,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmulfp128 v13,v13,v11
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vmaddfp v13,v12,v10,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v29,v0,v9,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v29,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bgt cr6,0x8233d35c
	if (ctx.cr6.gt) goto loc_8233D35C;
loc_8233D3B0:
	// lbz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x8233d454
	if (!ctx.cr6.eq) goto loc_8233D454;
	// lwz r10,12(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// rlwinm r9,r10,0,29,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x4;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8233d454
	if (ctx.cr6.eq) goto loc_8233D454;
	// lwz r8,124(r27)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r27.u32 + 124);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// li r5,5520
	ctx.r5.s64 = 5520;
	// add r31,r8,r19
	ctx.r31.u64 = ctx.r8.u64 + ctx.r19.u64;
	// addi r4,r31,32
	ctx.r4.s64 = ctx.r31.s64 + 32;
	// bl 0x82a02e70
	ctx.lr = 0x8233D3E4;
	sub_82A02E70(ctx, base);
	// mr r5,r24
	ctx.r5.u64 = ctx.r24.u64;
	// addi r6,r24,480
	ctx.r6.s64 = ctx.r24.s64 + 480;
	// ld r7,0(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// ld r8,8(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 8);
	// fmr f1,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f28.f64;
	// ld r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 16);
	// ld r10,24(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 24);
	// lwz r3,88(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 88);
	// bl 0x82339498
	ctx.lr = 0x8233D408;
	sub_82339498(ctx, base);
	// lwz r7,124(r27)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r27.u32 + 124);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lbz r6,6(r27)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// li r5,5520
	ctx.r5.s64 = 5520;
	// add r31,r7,r19
	ctx.r31.u64 = ctx.r7.u64 + ctx.r19.u64;
	// rotlwi r30,r6,4
	ctx.r30.u64 = __builtin_rotateleft32(ctx.r6.u32, 4);
	// addi r4,r31,32
	ctx.r4.s64 = ctx.r31.s64 + 32;
	// bl 0x82a02e70
	ctx.lr = 0x8233D428;
	sub_82A02E70(ctx, base);
	// add r11,r30,r24
	ctx.r11.u64 = ctx.r30.u64 + ctx.r24.u64;
	// addi r6,r24,464
	ctx.r6.s64 = ctx.r24.s64 + 464;
	// ld r7,0(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// addi r5,r11,-16
	ctx.r5.s64 = ctx.r11.s64 + -16;
	// ld r8,8(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 8);
	// add r6,r30,r6
	ctx.r6.u64 = ctx.r30.u64 + ctx.r6.u64;
	// ld r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 16);
	// ld r10,24(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 24);
	// fmr f1,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f28.f64;
	// lwz r3,88(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 88);
	// bl 0x82339498
	ctx.lr = 0x8233D454;
	sub_82339498(ctx, base);
loc_8233D454:
	// mr r4,r24
	ctx.r4.u64 = ctx.r24.u64;
	// addi r5,r24,480
	ctx.r5.s64 = ctx.r24.s64 + 480;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x8233eb38
	ctx.lr = 0x8233D464;
	sub_8233EB38(ctx, base);
	// lbz r9,6(r27)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// lwz r10,72(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 72);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// ble cr6,0x8233d4c8
	if (!ctx.cr6.gt) goto loc_8233D4C8;
	// rlwinm r7,r23,6,0,25
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 6) & 0xFFFFFFC0;
	// addi r10,r10,20
	ctx.r10.s64 = ctx.r10.s64 + 20;
loc_8233D480:
	// lwz r5,0(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r11,480
	ctx.r8.s64 = ctx.r11.s64 + 480;
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// stvx128 v0,r5,r7
	ea = (ctx.r5.u32 + ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r6,0(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// add r6,r6,r7
	ctx.r6.u64 = ctx.r6.u64 + ctx.r7.u64;
	// addi r4,r6,16
	ctx.r4.s64 = ctx.r6.s64 + 16;
	// stvx v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vaddfp v28,v0,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v28.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v28,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v28.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// bgt cr6,0x8233d480
	if (ctx.cr6.gt) goto loc_8233D480;
loc_8233D4C8:
	// lwz r3,12(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// rlwinm r11,r3,0,30,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8233d53c
	if (ctx.cr6.eq) goto loc_8233D53C;
	// lbz r10,0(r27)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x8233d53c
	if (!ctx.cr6.eq) goto loc_8233D53C;
	// lbz r9,6(r27)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// rlwinm r10,r23,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 6) & 0xFFFFFFC0;
	// lwz r11,72(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 72);
	// li r3,480
	ctx.r3.s64 = 480;
	// rotlwi r8,r9,4
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r9.u32, 4);
	// rotlwi r9,r9,5
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r9.u32, 5);
	// addi r7,r24,480
	ctx.r7.s64 = ctx.r24.s64 + 480;
	// add r6,r9,r11
	ctx.r6.u64 = ctx.r9.u64 + ctx.r11.u64;
	// lwz r11,20(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r5,r11,16
	ctx.r5.s64 = ctx.r11.s64 + 16;
	// lvx128 v27,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v27.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r11,20(r6)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + 20);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r4,r11,16
	ctx.r4.s64 = ctx.r11.s64 + 16;
	// stvx v27,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v27.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v26,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v26.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v26,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v26.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r24
	ea = (ctx.r24.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v0,r8,r24
	ea = (ctx.r8.u32 + ctx.r24.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r3,r24
	ea = (ctx.r3.u32 + ctx.r24.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v0,r8,r7
	ea = (ctx.r8.u32 + ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8233D53C:
	// lbz r11,7(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 7);
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// cmpw cr6,r23,r11
	ctx.cr6.Compare<i32>(ctx.r23.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x8233cd04
	if (ctx.cr6.lt) goto loc_8233CD04;
loc_8233D54C:
	// lbz r11,6(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 6);
	// mr r9,r24
	ctx.r9.u64 = ctx.r24.u64;
	// lwz r10,72(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 72);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x8233d588
	if (!ctx.cr6.gt) goto loc_8233D588;
	// rlwinm r8,r23,6,0,25
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 6) & 0xFFFFFFC0;
	// addi r10,r10,20
	ctx.r10.s64 = ctx.r10.s64 + 20;
loc_8233D568:
	// lwz r7,0(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// lvx128 v25,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v25.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// stvx128 v25,r7,r8
	ea = (ctx.r7.u32 + ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bgt cr6,0x8233d568
	if (ctx.cr6.gt) goto loc_8233D568;
loc_8233D588:
	// lwz r6,6876(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 6876);
	// cmpwi cr6,r6,0
	ctx.cr6.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// beq cr6,0x8233d5cc
	if (ctx.cr6.eq) goto loc_8233D5CC;
	// lwz r5,12(r27)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// rlwinm r4,r5,0,23,24
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0x180;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x8233d5c0
	if (ctx.cr6.eq) goto loc_8233D5C0;
	// lwz r3,104(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 104);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x8233d5c0
	if (ctx.cr6.eq) goto loc_8233D5C0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x8233b8b8
	ctx.lr = 0x8233D5BC;
	sub_8233B8B8(ctx, base);
	// b 0x8233d5cc
	goto loc_8233D5CC;
loc_8233D5C0:
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x8233b680
	ctx.lr = 0x8233D5CC;
	sub_8233B680(ctx, base);
loc_8233D5CC:
	// lbz r11,3(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 3);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8233d630
	if (ctx.cr6.eq) goto loc_8233D630;
	// lis r10,3
	ctx.r10.s64 = 196608;
	// lwz r11,124(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 124);
	// lis r8,3
	ctx.r8.s64 = 196608;
	// ori r9,r10,34624
	ctx.r9.u64 = ctx.r10.u64 | 34624;
	// ori r7,r8,34604
	ctx.r7.u64 = ctx.r8.u64 | 34604;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r4,r14,48
	ctx.r4.s64 = ctx.r14.s64 + 48;
	// li r5,16
	ctx.r5.s64 = 16;
	// lbzx r6,r11,r9
	ctx.r6.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r9.u32);
	// lwzx r11,r11,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
	// stw r6,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r6.u32);
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// bl 0x82a02e70
	ctx.lr = 0x8233D60C;
	sub_82A02E70(ctx, base);
	// lwz r3,5728(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 5728);
	// ld r5,0(r14)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r14.u32 + 0);
	// ld r6,8(r14)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r14.u32 + 8);
	// ld r7,16(r14)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r14.u32 + 16);
	// ld r8,24(r14)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r14.u32 + 24);
	// ld r9,32(r14)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r14.u32 + 32);
	// ld r10,40(r14)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r14.u32 + 40);
	// lhz r4,4(r27)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r27.u32 + 4);
	// bl 0x82334fe8
	ctx.lr = 0x8233D630;
	sub_82334FE8(ctx, base);
loc_8233D630:
	// addi r1,r1,6848
	ctx.r1.s64 = ctx.r1.s64 + 6848;
	// addi r12,r1,-240
	ctx.r12.s64 = ctx.r1.s64 + -240;
	// bl 0x82a041fc
	ctx.lr = 0x8233D63C;
	__restvmx_124(ctx, base);
	// addi r12,r1,-152
	ctx.r12.s64 = ctx.r1.s64 + -152;
	// bl 0x82a03aac
	ctx.lr = 0x8233D644;
	__restfpr_22(ctx, base);
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8241AB18) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// addi r12,r1,-24
	ctx.r12.s64 = ctx.r1.s64 + -24;
	// bl 0x82a03a78
	ctx.lr = 0x8241AB30;
	__savefpr_28(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// fmr f29,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f29.f64 = ctx.f1.f64;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// lfs f28,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f28.f64 = f64(temp.f32);
	// fcmpu cr6,f29,f28
	ctx.cr6.Compare(ctx.f29.f64, ctx.f28.f64);
	// ble cr6,0x8241abbc
	if (!ctx.cr6.gt) goto loc_8241ABBC;
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// bl 0x824fa580
	ctx.lr = 0x8241AB58;
	sub_824FA580(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8241abbc
	if (!ctx.cr6.eq) goto loc_8241ABBC;
	// extsw r10,r30
	ctx.r10.s64 = ctx.r30.s32;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfs f30,-14124(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14124);
	ctx.f30.f64 = f64(temp.f32);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f31,f13
	ctx.f31.f64 = f64(f32(ctx.f13.f64));
	// fmuls f1,f31,f30
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f30.f64));
	// bl 0x82a00130
	ctx.lr = 0x8241AB88;
	sub_82A00130(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// stfs f28,4(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// fmuls f1,f31,f30
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f30.f64));
	// frsp f12,f0
	ctx.f12.f64 = f64(f32(ctx.f0.f64));
	// fmuls f11,f12,f29
	ctx.f11.f64 = f64(f32(ctx.f12.f64 * ctx.f29.f64));
	// fneg f10,f11
	ctx.f10.u64 = ctx.f11.u64 ^ 0x8000000000000000;
	// stfs f10,0(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// bl 0x82a00208
	ctx.lr = 0x8241ABA8;
	sub_82A00208(ctx, base);
	// frsp f9,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = f64(f32(ctx.f1.f64));
	// fmuls f8,f9,f29
	ctx.f8.f64 = f64(f32(ctx.f9.f64 * ctx.f29.f64));
	// fneg f7,f8
	ctx.f7.u64 = ctx.f8.u64 ^ 0x8000000000000000;
	// stfs f7,8(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// b 0x8241abc8
	goto loc_8241ABC8;
loc_8241ABBC:
	// stfs f28,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// stfs f28,4(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// stfs f28,8(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
loc_8241ABC8:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// addi r12,r1,-24
	ctx.r12.s64 = ctx.r1.s64 + -24;
	// bl 0x82a03ac4
	ctx.lr = 0x8241ABD4;
	__restfpr_28(ctx, base);
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82423BF8) {
	REX_FUNC_PROLOGUE();
	// rlwinm r11,r4,0,4,7
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0xF000000;
	// lis r10,1792
	ctx.r10.s64 = 117440512;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bgt cr6,0x82423cf4
	if (ctx.cr6.gt) goto loc_82423CF4;
	// beq cr6,0x82423ce4
	if (ctx.cr6.eq) goto loc_82423CE4;
	// lis r10,768
	ctx.r10.s64 = 50331648;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bgt cr6,0x82423c8c
	if (ctx.cr6.gt) goto loc_82423C8C;
	// beq cr6,0x82423c74
	if (ctx.cr6.eq) goto loc_82423C74;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82423c68
	if (ctx.cr6.eq) goto loc_82423C68;
	// lis r10,256
	ctx.r10.s64 = 16777216;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x82423c50
	if (ctx.cr6.eq) goto loc_82423C50;
	// lis r9,512
	ctx.r9.s64 = 33554432;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x82423c68
	if (!ctx.cr6.eq) goto loc_82423C68;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// rlwinm r10,r3,11,0,20
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 11) & 0xFFFFF800;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// blr 
	return;
loc_82423C50:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// rlwinm r10,r3,11,0,20
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 11) & 0xFFFFF800;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r11,r11,960
	ctx.r11.s64 = ctx.r11.s64 + 960;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// blr 
	return;
loc_82423C68:
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r3,r11,-9616
	ctx.r3.s64 = ctx.r11.s64 + -9616;
	// blr 
	return;
loc_82423C74:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// rlwinm r10,r3,11,0,20
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 11) & 0xFFFFF800;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r11,r11,64
	ctx.r11.s64 = ctx.r11.s64 + 64;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// blr 
	return;
loc_82423C8C:
	// lis r8,1024
	ctx.r8.s64 = 67108864;
	// cmplw cr6,r11,r8
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
	// beq cr6,0x82423ccc
	if (ctx.cr6.eq) goto loc_82423CCC;
	// lis r7,1280
	ctx.r7.s64 = 83886080;
	// cmplw cr6,r11,r7
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r7.u32, ctx.xer);
	// beq cr6,0x82423cc0
	if (ctx.cr6.eq) goto loc_82423CC0;
	// lis r6,1536
	ctx.r6.s64 = 100663296;
	// cmplw cr6,r11,r6
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r6.u32, ctx.xer);
	// bne cr6,0x82423c68
	if (!ctx.cr6.eq) goto loc_82423C68;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r3,r11,960
	ctx.r3.s64 = ctx.r11.s64 + 960;
	// blr 
	return;
loc_82423CC0:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r3,r11,12640
	ctx.r3.s64 = ctx.r11.s64 + 12640;
	// blr 
	return;
loc_82423CCC:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// rlwinm r10,r3,11,0,20
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 11) & 0xFFFFF800;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r11,r11,128
	ctx.r11.s64 = ctx.r11.s64 + 128;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// blr 
	return;
loc_82423CE4:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r3,r11,3008
	ctx.r3.s64 = ctx.r11.s64 + 3008;
	// blr 
	return;
loc_82423CF4:
	// lis r10,2816
	ctx.r10.s64 = 184549376;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bgt cr6,0x82423d68
	if (ctx.cr6.gt) goto loc_82423D68;
	// beq cr6,0x82423d58
	if (ctx.cr6.eq) goto loc_82423D58;
	// lis r5,2048
	ctx.r5.s64 = 134217728;
	// cmplw cr6,r11,r5
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r5.u32, ctx.xer);
	// beq cr6,0x82423d48
	if (ctx.cr6.eq) goto loc_82423D48;
	// lis r4,2304
	ctx.r4.s64 = 150994944;
	// cmplw cr6,r11,r4
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r4.u32, ctx.xer);
	// beq cr6,0x82423d38
	if (ctx.cr6.eq) goto loc_82423D38;
	// lis r3,2560
	ctx.r3.s64 = 167772160;
	// cmplw cr6,r11,r3
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r3.u32, ctx.xer);
	// bne cr6,0x82423c68
	if (!ctx.cr6.eq) goto loc_82423C68;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r3,r11,64
	ctx.r3.s64 = ctx.r11.s64 + 64;
	// blr 
	return;
loc_82423D38:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r3,r11,7104
	ctx.r3.s64 = ctx.r11.s64 + 7104;
	// blr 
	return;
loc_82423D48:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r3,r11,5056
	ctx.r3.s64 = ctx.r11.s64 + 5056;
	// blr 
	return;
loc_82423D58:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r3,r11,2112
	ctx.r3.s64 = ctx.r11.s64 + 2112;
	// blr 
	return;
loc_82423D68:
	// lis r10,3072
	ctx.r10.s64 = 201326592;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x82423d90
	if (ctx.cr6.eq) goto loc_82423D90;
	// lis r9,3328
	ctx.r9.s64 = 218103808;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x82423c68
	if (!ctx.cr6.eq) goto loc_82423C68;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r3,r11,6208
	ctx.r3.s64 = ctx.r11.s64 + 6208;
	// blr 
	return;
loc_82423D90:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r3,r11,4160
	ctx.r3.s64 = ctx.r11.s64 + 4160;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_824302F8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-288(r1)
	ea = -288 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8243053c
	if (!ctx.cr6.eq) goto loc_8243053C;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// lwz r11,7024(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 7024);
	// rlwinm r11,r11,0,31,0
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFF80000001;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x824305ec
	if (!ctx.cr6.eq) goto loc_824305EC;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r31,r11,7344
	ctx.r31.s64 = ctx.r11.s64 + 7344;
	// lwz r11,14608(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 14608);
	// stw r11,14604(r31)
	REX_STORE_U32(ctx.r31.u32 + 14604, ctx.r11.u32);
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r11,14616(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 14616);
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// ble cr6,0x82430374
	if (!ctx.cr6.gt) goto loc_82430374;
	// addi r8,r10,-1
	ctx.r8.s64 = ctx.r10.s64 + -1;
	// addi r9,r31,14584
	ctx.r9.s64 = ctx.r31.s64 + 14584;
loc_82430354:
	// lwz r10,0(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// ble cr6,0x82430364
	if (!ctx.cr6.gt) goto loc_82430364;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_82430364:
	// addi r8,r8,-1
	ctx.r8.s64 = ctx.r8.s64 + -1;
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x82430354
	if (!ctx.cr6.eq) goto loc_82430354;
loc_82430374:
	// stw r11,14612(r31)
	REX_STORE_U32(ctx.r31.u32 + 14612, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// li r5,14336
	ctx.r5.s64 = 14336;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r31,76
	ctx.r3.s64 = ctx.r31.s64 + 76;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,64(r31)
	REX_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r11,56(r31)
	REX_STORE_U32(ctx.r31.u32 + 56, ctx.r11.u32);
	// stw r11,60(r31)
	REX_STORE_U32(ctx.r31.u32 + 60, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,14524(r31)
	REX_STORE_U32(ctx.r31.u32 + 14524, ctx.r11.u32);
	// stw r11,14528(r31)
	REX_STORE_U32(ctx.r31.u32 + 14528, ctx.r11.u32);
	// bl 0x82a03370
	ctx.lr = 0x824303B0;
	sub_82A03370(ctx, base);
	// li r9,0
	ctx.r9.s64 = 0;
	// li r11,28
	ctx.r11.s64 = 28;
	// addi r10,r31,14412
	ctx.r10.s64 = ctx.r31.s64 + 14412;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_824303C0:
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x824303c0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_824303C0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r4,14612(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 14612);
	// bl 0x8242ba90
	ctx.lr = 0x824303D8;
	sub_8242BA90(ctx, base);
	// addi r3,r31,8
	ctx.r3.s64 = ctx.r31.s64 + 8;
	// bl 0x82790130
	ctx.lr = 0x824303E0;
	sub_82790130(ctx, base);
	// lwz r11,14604(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 14604);
	// li r4,0
	ctx.r4.s64 = 0;
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// addi r10,r11,25
	ctx.r10.s64 = ctx.r11.s64 + 25;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// clrlwi r30,r10,16
	ctx.r30.u64 = ctx.r10.u32 & 0xFFFF;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// stw r11,14544(r31)
	REX_STORE_U32(ctx.r31.u32 + 14544, ctx.r11.u32);
	// stw r11,14540(r31)
	REX_STORE_U32(ctx.r31.u32 + 14540, ctx.r11.u32);
	// bl 0x82a03370
	ctx.lr = 0x8243040C;
	sub_82A03370(ctx, base);
	// lis r11,-32227
	ctx.r11.s64 = -2112028672;
	// li r8,9
	ctx.r8.s64 = 9;
	// lwz r7,22500(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 22500);
	// stb r8,114(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 114, ctx.r8.u8);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x82430424;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r6,14604(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 14604);
	// lwz r5,14612(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 14612);
	// rldicl r11,r3,24,40
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u64, 24) & 0xFFFFFF;
	// addis r9,r30,1
	ctx.r9.s64 = ctx.r30.s64 + 65536;
	// stb r3,132(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 132, ctx.r3.u8);
	// rldicl r10,r3,56,8
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u64, 56) & 0xFFFFFFFFFFFFFF;
	// addi r9,r9,-2
	ctx.r9.s64 = ctx.r9.s64 + -2;
	// std r6,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r6.u64);
	// li r7,0
	ctx.r7.s64 = 0;
	// std r5,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r5.u64);
	// li r8,-1
	ctx.r8.s64 = -1;
	// sth r11,126(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 126, ctx.r11.u16);
	// rlwinm r6,r7,24,24,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 24) & 0xFF;
	// ld r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r31.u32 + 8);
	// rldicl r4,r3,8,56
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r3.u64, 8) & 0xFF;
	// stw r10,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r10.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// sth r9,112(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 112, ctx.r9.u16);
	// rldicl r5,r11,8,56
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u64, 8) & 0xFF;
	// rldicl r10,r11,40,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u64, 40) & 0xFFFFFFFFFF;
	// stb r7,124(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 124, ctx.r7.u8);
	// rldicl r9,r11,56,8
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u64, 56) & 0xFFFFFFFFFFFFFF;
	// stb r6,123(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 123, ctx.r6.u8);
	// stb r11,122(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 122, ctx.r11.u8);
	// rlwinm r7,r8,8,24,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 8) & 0xFF;
	// rldicl r6,r8,56,8
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r8.u64, 56) & 0xFFFFFFFFFFFFFF;
	// stb r8,136(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 136, ctx.r8.u8);
	// stb r5,115(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 115, ctx.r5.u8);
	// li r5,0
	ctx.r5.s64 = 0;
	// stw r10,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r10.u32);
	// sth r9,120(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 120, ctx.r9.u16);
	// stb r7,133(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 133, ctx.r7.u8);
	// sth r6,134(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 134, ctx.r6.u16);
	// stb r4,125(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 125, ctx.r4.u8);
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// stw r5,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r5.u32);
	// lfd f0,80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f12,f0
	ctx.f12.f64 = f64(ctx.f0.s64);
	// lfd f13,88(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f11,f13
	ctx.f11.f64 = f64(ctx.f13.s64);
	// frsp f10,f12
	ctx.f10.f64 = f64(f32(ctx.f12.f64));
	// stfs f10,80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// frsp f9,f11
	ctx.f9.f64 = f64(f32(ctx.f11.f64));
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// stfs f9,80(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// rlwinm r10,r11,8,24,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xFF;
	// rldicl r9,r11,56,8
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u64, 56) & 0xFFFFFFFFFFFFFF;
	// stb r11,152(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 152, ctx.r11.u8);
	// stb r10,149(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 149, ctx.r10.u8);
	// sth r9,150(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 150, ctx.r9.u16);
	// lwz r8,80(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// rlwinm r7,r8,8,24,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 8) & 0xFF;
	// rldicl r6,r8,56,8
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r8.u64, 56) & 0xFFFFFFFFFFFFFF;
	// stb r8,156(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 156, ctx.r8.u8);
	// stb r7,153(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 153, ctx.r7.u8);
	// sth r6,154(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 154, ctx.r6.u16);
	// bl 0x82430978
	ctx.lr = 0x82430508;
	sub_82430978(ctx, base);
	// li r7,1000
	ctx.r7.s64 = 1000;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// lwz r4,108(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// bl 0x8244af80
	ctx.lr = 0x82430520;
	sub_8244AF80(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// li r4,15
	ctx.r4.s64 = 15;
	// subfic r5,r11,4
	ctx.xer.ca = ctx.r11.u32 <= 4;
	ctx.r5.u64 = static_cast<u64>(4) - ctx.r11.u64;
	// sraw r3,r4,r5
	temp.u32 = ctx.r5.u32 & 0x3F;
	if (temp.u32 > 0x1F) temp.u32 = 0x1F;
	ctx.xer.ca = (ctx.r4.s32 < 0) & (((ctx.r4.s32 >> temp.u32) << temp.u32) != ctx.r4.s32);
	if (ctx.r5.u8 & 0x20) ctx.xer.ca = ctx.r4.s32 < 0;
	ctx.r3.s64 = ctx.r4.s32 >> temp.u32;
	// rlwinm r11,r3,0,28,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0xE;
	// stw r11,14600(r31)
	REX_STORE_U32(ctx.r31.u32 + 14600, ctx.r11.u32);
	// b 0x824305ec
	goto loc_824305EC;
loc_8243053C:
	// lis r10,-31988
	ctx.r10.s64 = -2096365568;
	// addi r9,r11,3
	ctx.r9.s64 = ctx.r11.s64 + 3;
	// addi r31,r10,7344
	ctx.r31.s64 = ctx.r10.s64 + 7344;
	// li r10,3
	ctx.r10.s64 = 3;
	// addi r7,r31,14604
	ctx.r7.s64 = ctx.r31.s64 + 14604;
	// addi r6,r31,14612
	ctx.r6.s64 = ctx.r31.s64 + 14612;
	// li r5,14336
	ctx.r5.s64 = 14336;
	// li r4,0
	ctx.r4.s64 = 0;
	// stw r10,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r3,r31,76
	ctx.r3.s64 = ctx.r31.s64 + 76;
	// stw r10,64(r31)
	REX_STORE_U32(ctx.r31.u32 + 64, ctx.r10.u32);
	// li r10,4
	ctx.r10.s64 = 4;
	// stw r10,68(r31)
	REX_STORE_U32(ctx.r31.u32 + 68, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,56(r31)
	REX_STORE_U32(ctx.r31.u32 + 56, ctx.r10.u32);
	// stw r10,14524(r31)
	REX_STORE_U32(ctx.r31.u32 + 14524, ctx.r10.u32);
	// stw r10,14528(r31)
	REX_STORE_U32(ctx.r31.u32 + 14528, ctx.r10.u32);
	// ld r10,0(r9)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r9.u32 + 0);
	// std r10,8(r31)
	REX_STORE_U64(ctx.r31.u32 + 8, ctx.r10.u64);
	// lwz r8,37(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 37);
	// stw r8,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r8.u32);
	// lfs f8,80(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f8.f64 = f64(temp.f32);
	// fctidz f7,f8
	ctx.f7.s64 = std::isnan(ctx.f8.f64) ? i64(0x8000000000000000ULL) : (ctx.f8.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f8.f64));
	// stfiwx f7,0,r7
	REX_STORE_U32(ctx.r7.u32, ctx.f7.u32);
	// lwz r11,41(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 41);
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// lfs f6,80(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f6.f64 = f64(temp.f32);
	// fctidz f5,f6
	ctx.f5.s64 = std::isnan(ctx.f6.f64) ? i64(0x8000000000000000ULL) : (ctx.f6.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f6.f64));
	// stfiwx f5,0,r6
	REX_STORE_U32(ctx.r6.u32, ctx.f5.u32);
	// bl 0x82a03370
	ctx.lr = 0x824305B8;
	sub_82A03370(ctx, base);
	// li r9,0
	ctx.r9.s64 = 0;
	// li r11,28
	ctx.r11.s64 = 28;
	// addi r10,r31,14412
	ctx.r10.s64 = ctx.r31.s64 + 14412;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_824305C8:
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x824305c8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_824305C8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r4,14612(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 14612);
	// bl 0x8242ba90
	ctx.lr = 0x824305E0;
	sub_8242BA90(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,14544(r31)
	REX_STORE_U32(ctx.r31.u32 + 14544, ctx.r11.u32);
	// stw r11,14540(r31)
	REX_STORE_U32(ctx.r31.u32 + 14540, ctx.r11.u32);
loc_824305EC:
	// addi r1,r1,288
	ctx.r1.s64 = ctx.r1.s64 + 288;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8244BD90) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x8244BD98;
	__savegprlr_26(ctx, base);
	// stwu r1,-208(r1)
	ea = -208 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// std r4,232(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 232, ctx.r4.u64);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// li r3,40
	ctx.r3.s64 = 40;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// lwz r26,236(r1)
	ctx.r26.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 236);
	// lwz r31,4(r26)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r26.u32 + 4);
	// bl 0x8299d178
	ctx.lr = 0x8244BDB8;
	sub_8299D178(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x8244bdc8
	if (ctx.cr6.eq) goto loc_8244BDC8;
	// stw r26,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r26.u32);
loc_8244BDC8:
	// addi r28,r30,4
	ctx.r28.s64 = ctx.r30.s64 + 4;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// beq cr6,0x8244bdd8
	if (ctx.cr6.eq) goto loc_8244BDD8;
	// stw r31,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r31.u32);
loc_8244BDD8:
	// addi r10,r30,8
	ctx.r10.s64 = ctx.r30.s64 + 8;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8244be04
	if (ctx.cr6.eq) goto loc_8244BE04;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8244BDF0:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x8244bdf0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8244BDF0;
loc_8244BE04:
	// lis r8,2047
	ctx.r8.s64 = 134152192;
	// lwz r6,8(r27)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r27.u32 + 8);
	// ori r7,r8,65535
	ctx.r7.u64 = ctx.r8.u64 | 65535;
	// subf r5,r6,r7
	ctx.r5.u64 = ctx.r7.u64 - ctx.r6.u64;
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// bge cr6,0x8244be60
	if (!ctx.cr6.lt) goto loc_8244BE60;
	// lis r11,-32215
	ctx.r11.s64 = -2111242240;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,29408
	ctx.r4.s64 = ctx.r11.s64 + 29408;
	// bl 0x824067a8
	ctx.lr = 0x8244BE2C;
	sub_824067A8(ctx, base);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// bl 0x82406590
	ctx.lr = 0x8244BE38;
	sub_82406590(ctx, base);
	// lis r11,-32215
	ctx.r11.s64 = -2111242240;
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// addi r31,r11,29396
	ctx.r31.s64 = ctx.r11.s64 + 29396;
	// stw r31,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r31.u32);
	// bl 0x82406530
	ctx.lr = 0x8244BE4C;
	sub_82406530(ctx, base);
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// stw r31,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r31.u32);
	// bl 0x824065f8
	ctx.lr = 0x8244BE58;
	sub_824065F8(ctx, base);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82406818
	ctx.lr = 0x8244BE60;
	sub_82406818(ctx, base);
loc_8244BE60:
	// lwz r11,8(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 8);
	// addi r4,r11,1
	ctx.r4.s64 = ctx.r11.s64 + 1;
	// stw r4,8(r27)
	REX_STORE_U32(ctx.r27.u32 + 8, ctx.r4.u32);
	// stw r30,4(r26)
	REX_STORE_U32(ctx.r26.u32 + 4, ctx.r30.u32);
	// lwz r3,0(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// stw r30,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r30.u32);
	// addi r1,r1,208
	ctx.r1.s64 = ctx.r1.s64 + 208;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82457260) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82457290
	if (!ctx.cr6.eq) goto loc_82457290;
loc_82457288:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x824572e4
	goto loc_824572E4;
loc_82457290:
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// stw r10,340(r4)
	REX_STORE_U32(ctx.r4.u32 + 340, ctx.r10.u32);
	// lwz r9,8(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x824572AC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// clrlwi r8,r3,24
	ctx.r8.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x82457288
	if (ctx.cr6.eq) goto loc_82457288;
	// lwz r7,4(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x824572e0
	if (ctx.cr6.eq) goto loc_824572E0;
	// rotlwi r3,r7,0
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r7.u32, 0);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r6,0(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,16(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 16);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x824572DC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x824572e4
	goto loc_824572E4;
loc_824572E0:
	// li r3,1
	ctx.r3.s64 = 1;
loc_824572E4:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8245FE30) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r10,25248(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 25248);
	// ori r10,r10,16
	ctx.r10.u64 = ctx.r10.u64 | 16;
	// stw r10,25248(r11)
	REX_STORE_U32(ctx.r11.u32 + 25248, ctx.r10.u32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r11,25428(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 25428);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r11,r11,-25560
	ctx.r11.s64 = ctx.r11.s64 + -25560;
	// stw r10,1312(r11)
	REX_STORE_U32(ctx.r11.u32 + 1312, ctx.r10.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82471F90) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// cmplwi cr6,r4,4
	ctx.cr6.Compare<u32>(ctx.r4.u32, 4, ctx.xer);
	// bge cr6,0x82472008
	if (!ctx.cr6.lt) goto loc_82472008;
	// rlwinm r11,r4,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 1) & 0xFFFFFFFE;
	// li r31,1
	ctx.r31.s64 = 1;
	// add r11,r4,r11
	ctx.r11.u64 = ctx.r4.u64 + ctx.r11.u64;
	// rlwinm r11,r11,5,0,26
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 5) & 0xFFFFFFE0;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r10,r11,48
	ctx.r10.s64 = ctx.r11.s64 + 48;
	// lwz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r9,r11,-1
	ctx.r9.s64 = ctx.r11.s64 + -1;
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// ble cr6,0x82471fd8
	if (!ctx.cr6.gt) goto loc_82471FD8;
	// li r31,0
	ctx.r31.s64 = 0;
loc_82471FD8:
	// clrlwi r8,r31,24
	ctx.r8.u64 = ctx.r31.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x82471ff0
	if (ctx.cr6.eq) goto loc_82471FF0;
	// addi r4,r10,4
	ctx.r4.s64 = ctx.r10.s64 + 4;
	// mr r3,r5
	ctx.r3.u64 = ctx.r5.u64;
	// bl 0x8278ef90
	ctx.lr = 0x82471FF0;
	sub_8278EF90(ctx, base);
loc_82471FF0:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
loc_82472008:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82480560) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x82480568;
	__savegprlr_24(ctx, base);
	// addi r12,r1,-72
	ctx.r12.s64 = ctx.r1.s64 + -72;
	// bl 0x82a03a74
	ctx.lr = 0x82480570;
	__savefpr_27(ctx, base);
	// stwu r1,-992(r1)
	ea = -992 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// mr r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// mr r29,r6
	ctx.r29.u64 = ctx.r6.u64;
	// cmplwi cr6,r27,32
	ctx.cr6.Compare<u32>(ctx.r27.u32, 32, ctx.xer);
	// ble cr6,0x824805a0
	if (!ctx.cr6.gt) goto loc_824805A0;
	// bl 0x82790420
	ctx.lr = 0x82480590;
	sub_82790420(ctx, base);
	// addi r1,r1,992
	ctx.r1.s64 = ctx.r1.s64 + 992;
	// addi r12,r1,-72
	ctx.r12.s64 = ctx.r1.s64 + -72;
	// bl 0x82a03ac0
	ctx.lr = 0x8248059C;
	__restfpr_27(ctx, base);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
loc_824805A0:
	// bl 0x82472020
	ctx.lr = 0x824805A4;
	sub_82472020(ctx, base);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r31,r11,25204
	ctx.r31.s64 = ctx.r11.s64 + 25204;
	// lwz r28,4(r31)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// bl 0x82472020
	ctx.lr = 0x824805B4;
	sub_82472020(ctx, base);
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// addi r3,r11,-22160
	ctx.r3.s64 = ctx.r11.s64 + -22160;
	// bl 0x827686a0
	ctx.lr = 0x824805C8;
	sub_827686A0(ctx, base);
	// rlwinm r10,r29,16,24,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 16) & 0xFF;
	// rlwinm r9,r29,24,24,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 24) & 0xFF;
	// rlwinm r7,r29,8,24,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 8) & 0xFF;
	// clrldi r5,r9,32
	ctx.r5.u64 = ctx.r9.u64 & 0xFFFFFFFF;
	// clrldi r6,r10,32
	ctx.r6.u64 = ctx.r10.u64 & 0xFFFFFFFF;
	// clrldi r4,r29,56
	ctx.r4.u64 = ctx.r29.u64 & 0xFF;
	// clrldi r3,r7,32
	ctx.r3.u64 = ctx.r7.u64 & 0xFFFFFFFF;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// std r5,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r5.u64);
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// std r6,104(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 104, ctx.r6.u64);
	// addi r25,r11,-25560
	ctx.r25.s64 = ctx.r11.s64 + -25560;
	// std r4,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r4.u64);
	// li r12,1
	ctx.r12.s64 = 1;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// li r8,0
	ctx.r8.s64 = 0;
	// rldicr r12,r12,56,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 56) & 0xFFFFFFFFFFFFFFFF;
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// lwz r11,60(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 60);
	// addi r10,r11,16
	ctx.r10.s64 = ctx.r11.s64 + 16;
	// lfd f13,96(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// lfd f0,104(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 104);
	// fcfid f10,f13
	ctx.f10.f64 = f64(ctx.f13.s64);
	// lfd f11,88(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f12,f0
	ctx.f12.f64 = f64(ctx.f0.s64);
	// lfd f9,80(r1)
	ctx.f9.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f8,f11
	ctx.f8.f64 = f64(ctx.f11.s64);
	// fcfid f7,f9
	ctx.f7.f64 = f64(ctx.f9.s64);
	// lfs f0,12464(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 12464);
	ctx.f0.f64 = f64(temp.f32);
	// frsp f5,f10
	ctx.f5.f64 = f64(f32(ctx.f10.f64));
	// frsp f6,f12
	ctx.f6.f64 = f64(f32(ctx.f12.f64));
	// frsp f4,f8
	ctx.f4.f64 = f64(f32(ctx.f8.f64));
	// frsp f3,f7
	ctx.f3.f64 = f64(f32(ctx.f7.f64));
	// fmuls f12,f5,f0
	ctx.f12.f64 = f64(f32(ctx.f5.f64 * ctx.f0.f64));
	// stfs f12,6500(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 6500, temp.u32);
	// fmuls f13,f6,f0
	ctx.f13.f64 = f64(f32(ctx.f6.f64 * ctx.f0.f64));
	// stfs f13,6496(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 6496, temp.u32);
	// fmuls f11,f4,f0
	ctx.f11.f64 = f64(f32(ctx.f4.f64 * ctx.f0.f64));
	// stfs f11,6504(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 6504, temp.u32);
	// fmuls f0,f3,f0
	ctx.f0.f64 = f64(f32(ctx.f3.f64 * ctx.f0.f64));
	// stfs f0,6508(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 6508, temp.u32);
	// ld r11,8(r10)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r10.u32 + 8);
	// or r9,r11,r12
	ctx.r9.u64 = ctx.r11.u64 | ctx.r12.u64;
	// std r9,8(r10)
	REX_STORE_U64(ctx.r10.u32 + 8, ctx.r9.u64);
	// beq cr6,0x824806d4
	if (ctx.cr6.eq) goto loc_824806D4;
	// addi r7,r1,176
	ctx.r7.s64 = ctx.r1.s64 + 176;
	// lis r11,-31992
	ctx.r11.s64 = -2096627712;
	// subf r6,r24,r7
	ctx.r6.u64 = ctx.r7.u64 - ctx.r24.u64;
	// addi r7,r11,-24632
	ctx.r7.s64 = ctx.r11.s64 + -24632;
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// mr r10,r24
	ctx.r10.u64 = ctx.r24.u64;
	// addi r5,r11,-29344
	ctx.r5.s64 = ctx.r11.s64 + -29344;
loc_82480698:
	// lhz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + 0);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x824806d4
	if (ctx.cr6.eq) goto loc_824806D4;
	// clrlwi r9,r11,16
	ctx.r9.u64 = ctx.r11.u32 & 0xFFFF;
	// cmplwi cr6,r9,128
	ctx.cr6.Compare<u32>(ctx.r9.u32, 128, ctx.xer);
	// bge cr6,0x824806b8
	if (!ctx.cr6.lt) goto loc_824806B8;
	// rlwinm r3,r9,1,0,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r11,r3,r5
	ctx.r11.u64 = REX_LOAD_U16(ctx.r3.u32 + ctx.r5.u32);
loc_824806B8:
	// rlwinm r11,r11,1,15,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1FFFE;
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// cmplw cr6,r8,r27
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r27.u32, ctx.xer);
	// lhzx r9,r11,r7
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + ctx.r7.u32);
	// sthx r9,r6,r10
	REX_STORE_U16(ctx.r6.u32 + ctx.r10.u32, ctx.r9.u16);
	// addi r10,r10,2
	ctx.r10.s64 = ctx.r10.s64 + 2;
	// blt cr6,0x82480698
	if (ctx.cr6.lt) goto loc_82480698;
loc_824806D4:
	// lwz r8,8(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// clrldi r7,r27,32
	ctx.r7.u64 = ctx.r27.u64 & 0xFFFFFFFF;
	// lwz r6,0(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r28,0
	ctx.r28.s64 = 0;
	// lhz r5,0(r24)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r24.u32 + 0);
	// subf r4,r6,r8
	ctx.r4.u64 = ctx.r8.u64 - ctx.r6.u64;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// extsw r3,r4
	ctx.r3.s64 = ctx.r4.s32;
	// std r7,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r7.u64);
	// std r3,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r3.u64);
	// lfd f2,80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f1,f2
	ctx.f1.f64 = f64(ctx.f2.s64);
	// lfd f0,88(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f12,f1
	ctx.f12.f64 = f64(f32(ctx.f1.f64));
	// frsp f11,f13
	ctx.f11.f64 = f64(f32(ctx.f13.f64));
	// fdivs f27,f11,f12
	ctx.f27.f64 = f64(f32(ctx.f11.f64 / ctx.f12.f64));
	// beq cr6,0x82480998
	if (ctx.cr6.eq) goto loc_82480998;
	// lis r11,-32060
	ctx.r11.s64 = -2101084160;
	// lis r7,-32232
	ctx.r7.s64 = -2112356352;
	// addi r26,r11,14708
	ctx.r26.s64 = ctx.r11.s64 + 14708;
	// lis r8,-32009
	ctx.r8.s64 = -2097741824;
	// lis r9,-32251
	ctx.r9.s64 = -2113601536;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lfs f29,-11580(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -11580);
	ctx.f29.f64 = f64(temp.f32);
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r31,r1,368
	ctx.r31.s64 = ctx.r1.s64 + 368;
	// lfs f28,-20304(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -20304);
	ctx.f28.f64 = f64(temp.f32);
	// addi r27,r1,240
	ctx.r27.s64 = ctx.r1.s64 + 240;
	// lfs f30,-400(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -400);
	ctx.f30.f64 = f64(temp.f32);
	// lfs f31,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f31.f64 = f64(temp.f32);
loc_82480750:
	// addi r11,r1,176
	ctx.r11.s64 = ctx.r1.s64 + 176;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lhzx r4,r10,r11
	ctx.r4.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r11.u32);
	// bl 0x823beea8
	ctx.lr = 0x82480760;
	sub_823BEEA8(ctx, base);
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// lwz r3,60(r25)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r25.u32 + 60);
	// li r4,0
	ctx.r4.s64 = 0;
	// stw r5,0(r27)
	REX_STORE_U32(ctx.r27.u32 + 0, ctx.r5.u32);
	// bl 0x8274eb20
	ctx.lr = 0x82480774;
	sub_8274EB20(ctx, base);
	// li r6,24
	ctx.r6.s64 = 24;
	// lwz r3,60(r25)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r25.u32 + 60);
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,13
	ctx.r4.s64 = 13;
	// bl 0x82750ac8
	ctx.lr = 0x82480788;
	sub_82750AC8(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82480998
	if (ctx.cr6.eq) goto loc_82480998;
	// clrldi r10,r28,32
	ctx.r10.u64 = ctx.r28.u64 & 0xFFFFFFFF;
	// lwz r8,0(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r9,-4(r26)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r26.u32 + -4);
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// extsw r7,r8
	ctx.r7.s64 = ctx.r8.s32;
	// lwz r6,0(r26)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// clrldi r5,r28,32
	ctx.r5.u64 = ctx.r28.u64 & 0xFFFFFFFF;
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// std r9,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r9.u64);
	// std r7,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r7.u64);
	// std r6,104(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 104, ctx.r6.u64);
	// std r5,160(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 160, ctx.r5.u64);
	// lfd f10,80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f9,f10
	ctx.f9.f64 = f64(ctx.f10.s64);
	// lfd f8,88(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// lfd f6,96(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f7,f8
	ctx.f7.f64 = f64(ctx.f8.s64);
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// lfd f4,104(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 104);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// lfd f11,160(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 160);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f2,f9
	ctx.f2.f64 = f64(f32(ctx.f9.f64));
	// frsp f0,f7
	ctx.f0.f64 = f64(f32(ctx.f7.f64));
	// frsp f1,f5
	ctx.f1.f64 = f64(f32(ctx.f5.f64));
	// frsp f13,f3
	ctx.f13.f64 = f64(f32(ctx.f3.f64));
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// fmuls f12,f2,f27
	ctx.f12.f64 = f64(f32(ctx.f2.f64 * ctx.f27.f64));
	// fmuls f11,f9,f27
	ctx.f11.f64 = f64(f32(ctx.f9.f64 * ctx.f27.f64));
	// fadds f8,f1,f12
	ctx.f8.f64 = f64(f32(ctx.f1.f64 + ctx.f12.f64));
	// fdivs f7,f8,f0
	ctx.f7.f64 = f64(f32(ctx.f8.f64 / ctx.f0.f64));
	// fmsubs f6,f7,f31,f30
	ctx.f6.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f31.f64, -ctx.f30.f64)));
	// stfs f6,0(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 0, temp.u32);
	// lwz r4,0(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// extsw r11,r4
	ctx.r11.s64 = ctx.r4.s32;
	// std r11,168(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 168, ctx.r11.u64);
	// lfd f5,168(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 168);
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// frsp f3,f4
	ctx.f3.f64 = f64(f32(ctx.f4.f64));
	// fadds f2,f3,f12
	ctx.f2.f64 = f64(f32(ctx.f3.f64 + ctx.f12.f64));
	// fdivs f1,f2,f0
	ctx.f1.f64 = f64(f32(ctx.f2.f64 / ctx.f0.f64));
	// fmsubs f12,f1,f31,f30
	ctx.f12.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f31.f64, -ctx.f30.f64)));
	// stfs f12,24(r3)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r3.u32 + 24, temp.u32);
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// extsw r9,r10
	ctx.r9.s64 = ctx.r10.s32;
	// std r9,136(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 136, ctx.r9.u64);
	// lfd f10,136(r1)
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 136);
	// fcfid f9,f10
	ctx.f9.f64 = f64(ctx.f10.s64);
	// frsp f8,f9
	ctx.f8.f64 = f64(f32(ctx.f9.f64));
	// fadds f7,f8,f11
	ctx.f7.f64 = f64(f32(ctx.f8.f64 + ctx.f11.f64));
	// fdivs f6,f7,f0
	ctx.f6.f64 = f64(f32(ctx.f7.f64 / ctx.f0.f64));
	// fmsubs f5,f6,f31,f30
	ctx.f5.f64 = f64(f32(std::fma(ctx.f6.f64, ctx.f31.f64, -ctx.f30.f64)));
	// stfs f5,48(r3)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r3.u32 + 48, temp.u32);
	// lwz r8,0(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lfs f6,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f5,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f5.f64 = f64(temp.f32);
	// extsw r7,r8
	ctx.r7.s64 = ctx.r8.s32;
	// std r7,112(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 112, ctx.r7.u64);
	// lfd f4,112(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 112);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// frsp f2,f3
	ctx.f2.f64 = f64(f32(ctx.f3.f64));
	// fadds f1,f2,f11
	ctx.f1.f64 = f64(f32(ctx.f2.f64 + ctx.f11.f64));
	// fdivs f0,f1,f0
	ctx.f0.f64 = f64(f32(ctx.f1.f64 / ctx.f0.f64));
	// fmsubs f12,f0,f31,f30
	ctx.f12.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f31.f64, -ctx.f30.f64)));
	// stfs f12,72(r3)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r3.u32 + 72, temp.u32);
	// lwz r6,4(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// lfs f12,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f12.f64 = f64(temp.f32);
	// fadds f0,f6,f28
	ctx.f0.f64 = f64(f32(ctx.f6.f64 + ctx.f28.f64));
	// extsw r5,r6
	ctx.r5.s64 = ctx.r6.s32;
	// std r5,152(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 152, ctx.r5.u64);
	// lfd f11,152(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 152);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// fsubs f11,f5,f28
	ctx.f11.f64 = f64(f32(ctx.f5.f64 - ctx.f28.f64));
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// lfs f10,12(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f10.f64 = f64(temp.f32);
	// fdivs f8,f9,f13
	ctx.f8.f64 = f64(f32(ctx.f9.f64 / ctx.f13.f64));
	// fnmsubs f7,f8,f31,f30
	ctx.f7.f64 = f64(f32(-std::fma(ctx.f8.f64, ctx.f31.f64, -ctx.f30.f64)));
	// stfs f7,4(r3)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r3.u32 + 4, temp.u32);
	// lwz r4,12(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// extsw r11,r4
	ctx.r11.s64 = ctx.r4.s32;
	// std r11,120(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 120, ctx.r11.u64);
	// lfd f4,120(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 120);
	// rlwinm r10,r28,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 1) & 0xFFFFFFFE;
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// addi r27,r27,4
	ctx.r27.s64 = ctx.r27.s64 + 4;
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// frsp f2,f3
	ctx.f2.f64 = f64(f32(ctx.f3.f64));
	// fdivs f1,f2,f13
	ctx.f1.f64 = f64(f32(ctx.f2.f64 / ctx.f13.f64));
	// fnmsubs f9,f1,f31,f30
	ctx.f9.f64 = f64(f32(-std::fma(ctx.f1.f64, ctx.f31.f64, -ctx.f30.f64)));
	// stfs f9,28(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 28, temp.u32);
	// lwz r9,12(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// extsw r8,r9
	ctx.r8.s64 = ctx.r9.s32;
	// std r8,128(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 128, ctx.r8.u64);
	// lfd f8,128(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 128);
	// fcfid f7,f8
	ctx.f7.f64 = f64(ctx.f8.s64);
	// frsp f6,f7
	ctx.f6.f64 = f64(f32(ctx.f7.f64));
	// fdivs f5,f6,f13
	ctx.f5.f64 = f64(f32(ctx.f6.f64 / ctx.f13.f64));
	// fnmsubs f4,f5,f31,f30
	ctx.f4.f64 = f64(f32(-std::fma(ctx.f5.f64, ctx.f31.f64, -ctx.f30.f64)));
	// stfs f4,52(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 52, temp.u32);
	// lwz r7,4(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// stfs f0,40(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 40, temp.u32);
	// stfs f0,16(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 16, temp.u32);
	// stw r29,84(r3)
	REX_STORE_U32(ctx.r3.u32 + 84, ctx.r29.u32);
	// extsw r6,r7
	ctx.r6.s64 = ctx.r7.s32;
	// stfs f29,80(r3)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r3.u32 + 80, temp.u32);
	// stfs f29,56(r3)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r3.u32 + 56, temp.u32);
	// stw r29,60(r3)
	REX_STORE_U32(ctx.r3.u32 + 60, ctx.r29.u32);
	// stfs f29,32(r3)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r3.u32 + 32, temp.u32);
	// stw r29,36(r3)
	REX_STORE_U32(ctx.r3.u32 + 36, ctx.r29.u32);
	// stfs f29,8(r3)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r3.u32 + 8, temp.u32);
	// stw r29,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r29.u32);
	// stfs f11,88(r3)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r3.u32 + 88, temp.u32);
	// std r6,144(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 144, ctx.r6.u64);
	// stfs f11,64(r3)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r3.u32 + 64, temp.u32);
	// stfs f12,92(r3)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r3.u32 + 92, temp.u32);
	// stfs f12,20(r3)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r3.u32 + 20, temp.u32);
	// stfs f10,68(r3)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r3.u32 + 68, temp.u32);
	// stfs f10,44(r3)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r3.u32 + 44, temp.u32);
	// lfd f3,144(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 144);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// frsp f1,f2
	ctx.f1.f64 = f64(f32(ctx.f2.f64));
	// fdivs f0,f1,f13
	ctx.f0.f64 = f64(f32(ctx.f1.f64 / ctx.f13.f64));
	// fnmsubs f13,f0,f31,f30
	ctx.f13.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f31.f64, -ctx.f30.f64)));
	// stfs f13,76(r3)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r3.u32 + 76, temp.u32);
	// lwz r11,60(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 60);
	// lwz r5,13636(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 13636);
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// lhzx r4,r10,r24
	ctx.r4.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r24.u32);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// bne cr6,0x82480750
	if (!ctx.cr6.eq) goto loc_82480750;
loc_82480998:
	// addi r1,r1,992
	ctx.r1.s64 = ctx.r1.s64 + 992;
	// addi r12,r1,-72
	ctx.r12.s64 = ctx.r1.s64 + -72;
	// bl 0x82a03ac0
	ctx.lr = 0x824809A4;
	__restfpr_27(ctx, base);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824AAB48) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r4,r11,18528
	ctx.r4.s64 = ctx.r11.s64 + 18528;
	// b 0x824a61a8
	REX_MUSTTAIL return sub_824A61A8(ctx, base);
}

DEFINE_REX_FUNC(sub_824AAF18) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r4,r11,18068
	ctx.r4.s64 = ctx.r11.s64 + 18068;
	// b 0x824a61a8
	REX_MUSTTAIL return sub_824A61A8(ctx, base);
}

DEFINE_REX_FUNC(sub_824AB3D0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmpwi cr6,r11,8
	ctx.cr6.Compare<i32>(ctx.r11.s32, 8, ctx.xer);
	// beq cr6,0x824ab3fc
	if (ctx.cr6.eq) goto loc_824AB3FC;
	// cmpwi cr6,r11,10
	ctx.cr6.Compare<i32>(ctx.r11.s32, 10, ctx.xer);
	// beq cr6,0x824ab3f4
	if (ctx.cr6.eq) goto loc_824AB3F4;
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_824AB3F4:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
loc_824AB3FC:
	// li r3,2
	ctx.r3.s64 = 2;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_824AD8C0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x824AD8C8;
	__savegprlr_24(ctx, base);
	// stwu r1,-256(r1)
	ea = -256 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x824a6638
	ctx.lr = 0x824AD8D4;
	sub_824A6638(ctx, base);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// clrlwi r11,r29,24
	ctx.r11.u64 = ctx.r29.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x824ada08
	if (ctx.cr6.eq) goto loc_824ADA08;
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r11,4(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// add r9,r11,r31
	ctx.r9.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lwz r30,8(r9)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// addi r31,r30,80
	ctx.r31.s64 = ctx.r30.s64 + 80;
	// lbz r3,38(r31)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r31.u32 + 38);
	// bl 0x8243e180
	ctx.lr = 0x824AD900;
	sub_8243E180(ctx, base);
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// lbz r3,39(r31)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r31.u32 + 39);
	// bl 0x8243e108
	ctx.lr = 0x824AD90C;
	sub_8243E108(ctx, base);
	// lbz r4,42(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 42);
	// lbz r28,41(r31)
	ctx.r28.u64 = REX_LOAD_U8(ctx.r31.u32 + 41);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lbz r27,40(r31)
	ctx.r27.u64 = REX_LOAD_U8(ctx.r31.u32 + 40);
	// clrlwi r5,r10,24
	ctx.r5.u64 = ctx.r10.u32 & 0xFF;
	// lbz r26,37(r31)
	ctx.r26.u64 = REX_LOAD_U8(ctx.r31.u32 + 37);
	// mr r7,r31
	ctx.r7.u64 = ctx.r31.u64;
	// lbz r25,36(r31)
	ctx.r25.u64 = REX_LOAD_U8(ctx.r31.u32 + 36);
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// lbz r24,35(r31)
	ctx.r24.u64 = REX_LOAD_U8(ctx.r31.u32 + 35);
	// stb r4,127(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 127, ctx.r4.u8);
	// clrlwi r4,r11,24
	ctx.r4.u64 = ctx.r11.u32 & 0xFF;
	// lbz r10,34(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 34);
	// lbz r9,33(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 33);
	// lbz r8,32(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 32);
	// lbz r6,43(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 43);
	// stb r28,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r28.u8);
	// stb r27,111(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 111, ctx.r27.u8);
	// stb r26,103(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 103, ctx.r26.u8);
	// stb r25,95(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 95, ctx.r25.u8);
	// stb r24,87(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 87, ctx.r24.u8);
	// bl 0x82306d40
	ctx.lr = 0x824AD964;
	sub_82306D40(ctx, base);
	// bl 0x8243c240
	ctx.lr = 0x824AD968;
	sub_8243C240(ctx, base);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// addi r3,r11,24
	ctx.r3.s64 = ctx.r11.s64 + 24;
	// bl 0x824476f0
	ctx.lr = 0x824AD97C;
	sub_824476F0(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r11,23752(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// addi r10,r11,16484
	ctx.r10.s64 = ctx.r11.s64 + 16484;
	// li r11,24
	ctx.r11.s64 = 24;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_824AD990:
	// lhz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// sth r3,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r3.u16);
	// addi r10,r10,2
	ctx.r10.s64 = ctx.r10.s64 + 2;
	// bdnz 0x824ad990
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_824AD990;
	// lis r11,-31985
	ctx.r11.s64 = -2096168960;
	// lbz r9,126(r30)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r30.u32 + 126);
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lwz r11,21032(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 21032);
	// lwz r7,29764(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 29764);
	// sth r9,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r9.u16);
	// lbz r8,125(r30)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r30.u32 + 125);
	// stb r8,3064(r11)
	REX_STORE_U8(ctx.r11.u32 + 3064, ctx.r8.u8);
	// lbz r6,124(r30)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r30.u32 + 124);
	// stb r6,3076(r11)
	REX_STORE_U8(ctx.r11.u32 + 3076, ctx.r6.u8);
	// lbz r5,127(r30)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r30.u32 + 127);
	// stb r5,3077(r11)
	REX_STORE_U8(ctx.r11.u32 + 3077, ctx.r5.u8);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x824AD9DC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-31973
	ctx.r11.s64 = -2095382528;
	// lis r4,1
	ctx.r4.s64 = 65536;
	// addi r11,r11,-28456
	ctx.r11.s64 = ctx.r11.s64 + -28456;
	// ori r10,r4,2304
	ctx.r10.u64 = ctx.r4.u64 | 2304;
	// addis r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 65536;
	// mullw r8,r3,r10
	ctx.r8.s64 = static_cast<i64>(ctx.r3.s32) * static_cast<i64>(ctx.r10.s32);
	// addi r9,r11,2300
	ctx.r9.s64 = ctx.r11.s64 + 2300;
	// lbzx r7,r8,r9
	ctx.r7.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r9.u32);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x824ada08
	if (ctx.cr6.eq) goto loc_824ADA08;
	// bl 0x8230e930
	ctx.lr = 0x824ADA08;
	sub_8230E930(ctx, base);
loc_824ADA08:
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824BEB88) {
	REX_FUNC_PROLOGUE();
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x824BEB90;
	__savegprlr_29(ctx, base);
	// std r5,40(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 40, ctx.r5.u64);
	// std r6,48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 48, ctx.r6.u64);
	// std r7,56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 56, ctx.r7.u64);
	// std r4,32(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 32, ctx.r4.u64);
	// std r8,64(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 64, ctx.r8.u64);
	// std r9,72(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 72, ctx.r9.u64);
	// lwz r6,76(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 76);
	// lwz r5,68(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 68);
	// lwz r8,72(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 72);
	// lwz r31,44(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 44);
	// lwz r29,52(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 52);
	// lwz r30,56(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 56);
	// lwz r4,36(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 36);
	// lwz r7,40(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 40);
loc_824BEBC8:
	// cmplw cr6,r4,r29
	ctx.cr6.Compare<u32>(ctx.r4.u32, ctx.r29.u32, ctx.xer);
	// beq cr6,0x824bebd4
	if (ctx.cr6.eq) goto loc_824BEBD4;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_824BEBD4:
	// cmplw cr6,r7,r30
	ctx.cr6.Compare<u32>(ctx.r7.u32, ctx.r30.u32, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// beq cr6,0x824bebe4
	if (ctx.cr6.eq) goto loc_824BEBE4;
	// li r11,0
	ctx.r11.s64 = 0;
loc_824BEBE4:
	// clrlwi r10,r11,24
	ctx.r10.u64 = ctx.r11.u32 & 0xFF;
	// cntlzw r9,r10
	ctx.r9.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm r9,r9,27,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 27) & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x824bec70
	if (ctx.cr6.eq) goto loc_824BEC70;
	// cmplw cr6,r7,r31
	ctx.cr6.Compare<u32>(ctx.r7.u32, ctx.r31.u32, ctx.xer);
	// blt cr6,0x824bec04
	if (ctx.cr6.lt) goto loc_824BEC04;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_824BEC04:
	// rlwinm r11,r7,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 1) & 0xFFFFFFFE;
	// cmplw cr6,r8,r6
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r6.u32, ctx.xer);
	// add r11,r7,r11
	ctx.r11.u64 = ctx.r7.u64 + ctx.r11.u64;
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// add r11,r11,r4
	ctx.r11.u64 = ctx.r11.u64 + ctx.r4.u64;
	// blt cr6,0x824bec20
	if (ctx.cr6.lt) goto loc_824BEC20;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_824BEC20:
	// rlwinm r10,r8,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 1) & 0xFFFFFFFE;
	// li r9,6
	ctx.r9.s64 = 6;
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r10,r10,r5
	ctx.r10.u64 = ctx.r10.u64 + ctx.r5.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_824BEC38:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x824bec38
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_824BEC38;
	// cmplw cr6,r8,r6
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r6.u32, ctx.xer);
	// blt cr6,0x824bec58
	if (ctx.cr6.lt) goto loc_824BEC58;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_824BEC58:
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// cmplw cr6,r7,r31
	ctx.cr6.Compare<u32>(ctx.r7.u32, ctx.r31.u32, ctx.xer);
	// blt cr6,0x824bec68
	if (ctx.cr6.lt) goto loc_824BEC68;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_824BEC68:
	// addi r7,r7,1
	ctx.r7.s64 = ctx.r7.s64 + 1;
	// b 0x824bebc8
	goto loc_824BEBC8;
loc_824BEC70:
	// addi r11,r1,64
	ctx.r11.s64 = ctx.r1.s64 + 64;
	// stw r8,72(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 72, ctx.r8.u32);
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r6,8(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r5,12(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r8,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r8.u32);
	// stw r7,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r7.u32);
	// stw r6,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r6.u32);
	// stw r5,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r5.u32);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824C9F48) {
	REX_FUNC_PROLOGUE();
	// b 0x824ca8a0
	REX_MUSTTAIL return sub_824CA8A0(ctx, base);
}

DEFINE_REX_FUNC(sub_824CA2F8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x824CA300;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// li r31,0
	ctx.r31.s64 = 0;
	// lwz r3,16(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x824ca330
	if (ctx.cr6.eq) goto loc_824CA330;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x824CA32C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r31,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r31.u32);
loc_824CA330:
	// cmplwi cr6,r29,1
	ctx.cr6.Compare<u32>(ctx.r29.u32, 1, ctx.xer);
	// blt cr6,0x824ca3c4
	if (ctx.cr6.lt) goto loc_824CA3C4;
	// beq cr6,0x824ca384
	if (ctx.cr6.eq) goto loc_824CA384;
	// cmplwi cr6,r29,3
	ctx.cr6.Compare<u32>(ctx.r29.u32, 3, ctx.xer);
	// bge cr6,0x824ca40c
	if (!ctx.cr6.lt) goto loc_824CA40C;
	// addi r11,r30,20
	ctx.r11.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x824ca404
	if (ctx.cr6.eq) goto loc_824CA404;
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stw r31,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r31.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r31,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r31.u32);
	// addi r10,r10,-24820
	ctx.r10.s64 = ctx.r10.s64 + -24820;
	// li r8,-1
	ctx.r8.s64 = -1;
	// stb r9,4(r11)
	REX_STORE_U8(ctx.r11.u32 + 4, ctx.r9.u8);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r8,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r8.u32);
	// stw r11,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r11.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CA384:
	// addi r11,r30,20
	ctx.r11.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x824ca404
	if (ctx.cr6.eq) goto loc_824CA404;
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stw r31,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r31.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r31,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r31.u32);
	// addi r10,r10,-24844
	ctx.r10.s64 = ctx.r10.s64 + -24844;
	// li r6,-1
	ctx.r6.s64 = -1;
	// stb r7,4(r11)
	REX_STORE_U8(ctx.r11.u32 + 4, ctx.r7.u8);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r6,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r6.u32);
	// stw r11,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r11.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CA3C4:
	// addi r11,r30,20
	ctx.r11.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x824ca404
	if (ctx.cr6.eq) goto loc_824CA404;
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stw r31,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r31.u32);
	// li r5,1
	ctx.r5.s64 = 1;
	// stw r31,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r31.u32);
	// addi r10,r10,-24868
	ctx.r10.s64 = ctx.r10.s64 + -24868;
	// li r4,-1
	ctx.r4.s64 = -1;
	// stb r5,4(r11)
	REX_STORE_U8(ctx.r11.u32 + 4, ctx.r5.u8);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r4,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r4.u32);
	// stw r11,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r11.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CA404:
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// stw r11,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r11.u32);
loc_824CA40C:
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824D4D00) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stfd f31,-16(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r7,r3
	ctx.r7.u64 = ctx.r3.u64;
	// fmr f31,f2
	ctx.f31.f64 = ctx.f2.f64;
	// li r4,480
	ctx.r4.s64 = 480;
	// li r3,720
	ctx.r3.s64 = 720;
	// bl 0x823bf868
	ctx.lr = 0x824D4D24;
	sub_823BF868(ctx, base);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// addi r8,r11,28188
	ctx.r8.s64 = ctx.r11.s64 + 28188;
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// addi r9,r8,4
	ctx.r9.s64 = ctx.r8.s64 + 4;
	// addi r11,r11,11724
	ctx.r11.s64 = ctx.r11.s64 + 11724;
	// lbz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// rlwinm r10,r7,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 1) & 0xFFFFFFFE;
	// add r7,r7,r10
	ctx.r7.u64 = ctx.r7.u64 + ctx.r10.u64;
	// rlwinm r10,r7,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// beq cr6,0x824d4d68
	if (ctx.cr6.eq) goto loc_824D4D68;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r9,31428(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 31428);
	// subf r9,r11,r9
	ctx.r9.u64 = ctx.r9.u64 - ctx.r11.u64;
	// b 0x824d4d6c
	goto loc_824D4D6C;
loc_824D4D68:
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
loc_824D4D6C:
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r6,0(r6)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// lwz r11,8(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// lfs f0,0(r8)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lwz r4,4(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// twllei r11,0
	if (ctx.r11.s32 == 0 || ctx.r11.u32 < 0u) ppc_trap(ctx, base, 0);
	// lwz r10,0(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// twllei r11,0
	if (ctx.r11.s32 == 0 || ctx.r11.u32 < 0u) ppc_trap(ctx, base, 0);
	// stfs f1,92(r1)
	temp.f32 = f32(ctx.f1.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// stw r5,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r5.u32);
	// li r5,36
	ctx.r5.s64 = 36;
	// stw r6,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r6.u32);
	// li r6,257
	ctx.r6.s64 = 257;
	// lbz r7,103(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 103);
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stfs f0,104(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// ori r7,r7,12
	ctx.r7.u64 = ctx.r7.u64 | 12;
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// sth r5,80(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 80, ctx.r5.u16);
	// li r5,18
	ctx.r5.s64 = 18;
	// sth r6,82(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 82, ctx.r6.u16);
	// li r6,80
	ctx.r6.s64 = 80;
	// stb r7,103(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 103, ctx.r7.u8);
	// stb r5,100(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 100, ctx.r5.u8);
	// divwu r5,r9,r11
	ctx.r5.u64 = static_cast<u32>(ctx.r11.u32 ? ctx.r9.u32 / ctx.r11.u32 : 0);
	// stb r6,101(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 101, ctx.r6.u8);
	// mullw r8,r5,r11
	ctx.r8.s64 = static_cast<i64>(ctx.r5.s32) * static_cast<i64>(ctx.r11.s32);
	// subf r7,r8,r9
	ctx.r7.u64 = ctx.r9.u64 - ctx.r8.u64;
	// mullw r6,r7,r4
	ctx.r6.s64 = static_cast<i64>(ctx.r7.s32) * static_cast<i64>(ctx.r4.s32);
	// divwu r11,r6,r11
	ctx.r11.u64 = static_cast<u32>(ctx.r11.u32 ? ctx.r6.u32 / ctx.r11.u32 : 0);
	// add r5,r11,r10
	ctx.r5.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r5,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r5.u32);
	// bl 0x823bb340
	ctx.lr = 0x824D4DF4;
	sub_823BB340(ctx, base);
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r11,r11,-12080
	ctx.r11.s64 = ctx.r11.s64 + -12080;
	// lwz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// bl 0x823bf868
	ctx.lr = 0x824D4E08;
	sub_823BF868(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f31,-16(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_824E13A8) {
	REX_FUNC_PROLOGUE();
	// addi r9,r1,-208
	ctx.r9.s64 = ctx.r1.s64 + -208;
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// addi r7,r1,-48
	ctx.r7.s64 = ctx.r1.s64 + -48;
	// rlwinm r8,r11,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r6,r1,-80
	ctx.r6.s64 = ctx.r1.s64 + -80;
	// addi r4,r1,-176
	ctx.r4.s64 = ctx.r1.s64 + -176;
	// stw r9,-208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -208, ctx.r9.u32);
	// addi r11,r1,-144
	ctx.r11.s64 = ctx.r1.s64 + -144;
	// addi r9,r1,-112
	ctx.r9.s64 = ctx.r1.s64 + -112;
	// stw r7,-204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -204, ctx.r7.u32);
	// addi r10,r1,-208
	ctx.r10.s64 = ctx.r1.s64 + -208;
	// stw r6,-200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -200, ctx.r6.u32);
	// li r7,2
	ctx.r7.s64 = 2;
	// stw r4,-196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -196, ctx.r4.u32);
	// li r6,3
	ctx.r6.s64 = 3;
	// stw r11,-192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -192, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r9,-188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -188, ctx.r9.u32);
	// rlwinm r9,r5,3,0,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 3) & 0xFFFFFFF8;
	// lwzx r10,r8,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r10.u32);
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,5
	ctx.r4.s64 = 5;
	// stw r7,-36(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, ctx.r7.u32);
	// add r8,r10,r9
	ctx.r8.u64 = ctx.r10.u64 + ctx.r9.u64;
	// stw r7,-28(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, ctx.r7.u32);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r11,-208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -208, ctx.r11.u32);
	// li r9,-1
	ctx.r9.s64 = -1;
	// stw r11,-200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -200, ctx.r11.u32);
	// stw r11,-192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -192, ctx.r11.u32);
	// stw r11,-48(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, ctx.r11.u32);
	// stw r11,-40(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, ctx.r11.u32);
	// stw r10,-196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -196, ctx.r10.u32);
	// stw r9,-204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -204, ctx.r9.u32);
	// stw r10,-188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -188, ctx.r10.u32);
	// stw r9,-44(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, ctx.r9.u32);
	// stw r11,-32(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, ctx.r11.u32);
	// stw r11,-24(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, ctx.r11.u32);
	// stw r6,-20(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, ctx.r6.u32);
	// stw r11,-16(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -16, ctx.r11.u32);
	// stw r5,-12(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -12, ctx.r5.u32);
	// stw r11,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r4,-4(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -4, ctx.r4.u32);
	// stw r11,-80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, ctx.r11.u32);
	// stw r9,-76(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, ctx.r9.u32);
	// stw r11,-72(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, ctx.r11.u32);
	// stw r10,-68(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, ctx.r10.u32);
	// stw r7,-64(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, ctx.r7.u32);
	// stw r9,-60(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, ctx.r9.u32);
	// stw r11,-176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -176, ctx.r11.u32);
	// stw r9,-172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -172, ctx.r9.u32);
	// stw r11,-168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -168, ctx.r11.u32);
	// stw r10,-164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -164, ctx.r10.u32);
	// stw r11,-160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -160, ctx.r11.u32);
	// stw r10,-156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -156, ctx.r10.u32);
	// stw r11,-144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -144, ctx.r11.u32);
	// stw r9,-140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -140, ctx.r9.u32);
	// stw r11,-136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -136, ctx.r11.u32);
	// stw r10,-132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -132, ctx.r10.u32);
	// stw r11,-128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -128, ctx.r11.u32);
	// stw r10,-124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -124, ctx.r10.u32);
	// stw r11,-112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -112, ctx.r11.u32);
	// stw r9,-108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -108, ctx.r9.u32);
	// stw r11,-104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -104, ctx.r11.u32);
	// stw r10,-100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -100, ctx.r10.u32);
	// stw r11,-96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -96, ctx.r11.u32);
	// stw r10,-92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -92, ctx.r10.u32);
	// lwz r11,4(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// stw r11,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r11.u32);
	// lwz r3,0(r8)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_824E7380) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x824e73b0
	ctx.lr = 0x824E7398;
	sub_824E73B0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_824E8298) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lfs f0,20(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 20);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// fadds f0,f1,f0
	ctx.f0.f64 = f64(f32(ctx.f1.f64 + ctx.f0.f64));
	// stfs f0,20(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 20, temp.u32);
	// lfs f13,24100(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24100);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bge cr6,0x824e82bc
	if (!ctx.cr6.lt) goto loc_824E82BC;
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_824E82BC:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r11,r11,-7248
	ctx.r11.s64 = ctx.r11.s64 + -7248;
	// li r3,2
	ctx.r3.s64 = 2;
	// stb r10,5(r11)
	REX_STORE_U8(ctx.r11.u32 + 5, ctx.r10.u8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_824E9BC0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x824E9BC8;
	__savegprlr_28(ctx, base);
	// stwu r1,-416(r1)
	ea = -416 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// addi r11,r11,-2232
	ctx.r11.s64 = ctx.r11.s64 + -2232;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// ble cr6,0x824e9bf0
	if (!ctx.cr6.gt) goto loc_824E9BF0;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
loc_824E9BF0:
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r3,r11,-2316
	ctx.r3.s64 = ctx.r11.s64 + -2316;
	// bl 0x824f06d0
	ctx.lr = 0x824E9BFC;
	sub_824F06D0(ctx, base);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r3,r11,-1600
	ctx.r3.s64 = ctx.r11.s64 + -1600;
	// bl 0x824f00c0
	ctx.lr = 0x824E9C08;
	sub_824F00C0(ctx, base);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// addi r11,r11,-2216
	ctx.r11.s64 = ctx.r11.s64 + -2216;
	// lfs f13,-11580(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,36(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 36);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x824e9c34
	if (!ctx.cr6.gt) goto loc_824E9C34;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lfs f13,-400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// stfs f0,36(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 36, temp.u32);
loc_824E9C34:
	// lwz r10,572(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 572);
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bgt cr6,0x824e9c4c
	if (ctx.cr6.gt) goto loc_824E9C4C;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
loc_824E9C4C:
	// lbz r9,588(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 588);
	// stw r10,572(r11)
	REX_STORE_U32(ctx.r11.u32 + 572, ctx.r10.u32);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x824e9c74
	if (!ctx.cr6.eq) goto loc_824E9C74;
	// lwz r10,580(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 580);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bgt cr6,0x824e9c70
	if (ctx.cr6.gt) goto loc_824E9C70;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
loc_824E9C70:
	// stw r10,580(r11)
	REX_STORE_U32(ctx.r11.u32 + 580, ctx.r10.u32);
loc_824E9C74:
	// lwz r10,576(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 576);
	// addi r9,r10,-1
	ctx.r9.s64 = ctx.r10.s64 + -1;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bgt cr6,0x824e9c88
	if (ctx.cr6.gt) goto loc_824E9C88;
	// mr r9,r31
	ctx.r9.u64 = ctx.r31.u64;
loc_824E9C88:
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// stw r9,576(r11)
	REX_STORE_U32(ctx.r11.u32 + 576, ctx.r9.u32);
	// addi r30,r10,-7228
	ctx.r30.s64 = ctx.r10.s64 + -7228;
	// addi r3,r30,24
	ctx.r3.s64 = ctx.r30.s64 + 24;
	// bl 0x824d96d0
	ctx.lr = 0x824E9C9C;
	sub_824D96D0(ctx, base);
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// addi r5,r1,320
	ctx.r5.s64 = ctx.r1.s64 + 320;
	// stw r31,288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 288, ctx.r31.u32);
	// addi r4,r1,192
	ctx.r4.s64 = ctx.r1.s64 + 192;
	// stw r31,304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 304, ctx.r31.u32);
	// addi r3,r1,160
	ctx.r3.s64 = ctx.r1.s64 + 160;
	// stw r31,312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 312, ctx.r31.u32);
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// stw r31,320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 320, ctx.r31.u32);
	// stb r11,1(r30)
	REX_STORE_U8(ctx.r30.u32 + 1, ctx.r11.u8);
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// stb r11,2(r30)
	REX_STORE_U8(ctx.r30.u32 + 2, ctx.r11.u8);
	// addi r6,r1,288
	ctx.r6.s64 = ctx.r1.s64 + 288;
	// stb r11,3(r30)
	REX_STORE_U8(ctx.r30.u32 + 3, ctx.r11.u8);
	// addi r7,r1,256
	ctx.r7.s64 = ctx.r1.s64 + 256;
	// stb r11,4(r30)
	REX_STORE_U8(ctx.r30.u32 + 4, ctx.r11.u8);
	// addi r11,r1,224
	ctx.r11.s64 = ctx.r1.s64 + 224;
	// stw r5,260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 260, ctx.r5.u32);
	// li r5,6
	ctx.r5.s64 = 6;
	// stw r4,264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 264, ctx.r4.u32);
	// li r4,3
	ctx.r4.s64 = 3;
	// stw r3,268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 268, ctx.r3.u32);
	// li r3,4
	ctx.r3.s64 = 4;
	// stw r10,276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 276, ctx.r10.u32);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r11,272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 272, ctx.r11.u32);
	// li r11,-1
	ctx.r11.s64 = -1;
	// stw r9,280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 280, ctx.r9.u32);
	// li r9,2
	ctx.r9.s64 = 2;
	// stw r5,316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 316, ctx.r5.u32);
	// li r5,5
	ctx.r5.s64 = 5;
	// stw r6,256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 256, ctx.r6.u32);
	// rlwinm r6,r29,3,0,28
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 3) & 0xFFFFFFF8;
	// lwz r8,8(r28)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
	// stw r11,292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 292, ctx.r11.u32);
	// stw r10,296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 296, ctx.r10.u32);
	// stw r11,300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 300, ctx.r11.u32);
	// stw r10,308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 308, ctx.r10.u32);
	// stw r11,324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 324, ctx.r11.u32);
	// stw r31,328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 328, ctx.r31.u32);
	// stw r9,332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 332, ctx.r9.u32);
	// stw r31,336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 336, ctx.r31.u32);
	// stw r9,340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 340, ctx.r9.u32);
	// stw r31,344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 344, ctx.r31.u32);
	// stw r4,348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 348, ctx.r4.u32);
	// stw r31,352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 352, ctx.r31.u32);
	// stw r3,356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 356, ctx.r3.u32);
	// stw r31,360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 360, ctx.r31.u32);
	// stw r5,364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 364, ctx.r5.u32);
	// stw r31,192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 192, ctx.r31.u32);
	// stw r11,196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, ctx.r11.u32);
	// stw r31,200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 200, ctx.r31.u32);
	// stw r10,204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 204, ctx.r10.u32);
	// stw r9,208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 208, ctx.r9.u32);
	// stw r11,212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 212, ctx.r11.u32);
	// stw r31,160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 160, ctx.r31.u32);
	// stw r11,164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 164, ctx.r11.u32);
	// stw r31,168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 168, ctx.r31.u32);
	// stw r10,172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 172, ctx.r10.u32);
	// stw r31,176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, ctx.r31.u32);
	// stw r10,180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, ctx.r10.u32);
	// stw r31,224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 224, ctx.r31.u32);
	// stw r11,228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 228, ctx.r11.u32);
	// stw r31,232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 232, ctx.r31.u32);
	// stw r10,236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 236, ctx.r10.u32);
	// stw r31,240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 240, ctx.r31.u32);
	// stw r10,244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 244, ctx.r10.u32);
	// stw r31,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r31.u32);
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// stw r31,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r31.u32);
	// stw r10,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r10.u32);
	// stw r31,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r31.u32);
	// stw r10,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r10.u32);
	// stw r31,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r31.u32);
	// stw r11,132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, ctx.r11.u32);
	// stw r31,136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 136, ctx.r31.u32);
	// rlwinm r4,r8,2,0,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r11,12(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// stw r9,140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, ctx.r9.u32);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// stw r31,144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, ctx.r31.u32);
	// stw r9,148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 148, ctx.r9.u32);
	// lwzx r3,r4,r7
	ctx.r3.u64 = REX_LOAD_U32(ctx.r4.u32 + ctx.r7.u32);
	// ldx r11,r3,r6
	ctx.r11.u64 = REX_LOAD_U64(ctx.r3.u32 + ctx.r6.u32);
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// beq cr6,0x824e9dfc
	if (ctx.cr6.eq) goto loc_824E9DFC;
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
loc_824E9DFC:
	// clrlwi r7,r11,24
	ctx.r7.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x824e9e20
	if (ctx.cr6.eq) goto loc_824E9E20;
	// cmpwi cr6,r8,5
	ctx.cr6.Compare<i32>(ctx.r8.s32, 5, ctx.xer);
	// bne cr6,0x824e9e20
	if (!ctx.cr6.eq) goto loc_824E9E20;
	// cmpwi cr6,r29,2
	ctx.cr6.Compare<i32>(ctx.r29.s32, 2, ctx.xer);
	// bne cr6,0x824e9e20
	if (!ctx.cr6.eq) goto loc_824E9E20;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// b 0x824e9e28
	goto loc_824E9E28;
loc_824E9E20:
	// lwz r9,84(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// lwz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
loc_824E9E28:
	// cmpwi cr6,r3,2
	ctx.cr6.Compare<i32>(ctx.r3.s32, 2, ctx.xer);
	// stw r9,12(r28)
	REX_STORE_U32(ctx.r28.u32 + 12, ctx.r9.u32);
	// beq cr6,0x824e9e3c
	if (ctx.cr6.eq) goto loc_824E9E3C;
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// bne cr6,0x824e9e40
	if (!ctx.cr6.eq) goto loc_824E9E40;
loc_824E9E3C:
	// stb r10,23(r30)
	REX_STORE_U8(ctx.r30.u32 + 23, ctx.r10.u8);
loc_824E9E40:
	// addi r1,r1,416
	ctx.r1.s64 = ctx.r1.s64 + 416;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82506420) {
	REX_FUNC_PROLOGUE();
	// rlwinm r10,r3,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 4) & 0xFFFFFFF0;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// subf r10,r3,r10
	ctx.r10.u64 = ctx.r10.u64 - ctx.r3.u64;
	// addi r11,r11,26512
	ctx.r11.s64 = ctx.r11.s64 + 26512;
	// add r9,r10,r4
	ctx.r9.u64 = ctx.r10.u64 + ctx.r4.u64;
	// add r8,r10,r5
	ctx.r8.u64 = ctx.r10.u64 + ctx.r5.u64;
	// rlwinm r7,r9,1,0,30
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// rlwinm r6,r8,1,0,30
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 1) & 0xFFFFFFFE;
	// lbzx r10,r7,r11
	ctx.r10.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r11.u32);
	// lbzx r9,r6,r11
	ctx.r9.u64 = REX_LOAD_U8(ctx.r6.u32 + ctx.r11.u32);
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82506474
	if (ctx.cr6.eq) goto loc_82506474;
	// clrlwi r5,r9,24
	ctx.r5.u64 = ctx.r9.u32 & 0xFF;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x8250646c
	if (!ctx.cr6.eq) goto loc_8250646C;
	// li r11,0
	ctx.r11.s64 = 0;
	// extsb r3,r11
	ctx.r3.s64 = ctx.r11.s8;
	// blr 
	return;
loc_8250646C:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82506484
	if (!ctx.cr6.eq) goto loc_82506484;
loc_82506474:
	// clrlwi r4,r9,24
	ctx.r4.u64 = ctx.r9.u32 & 0xFF;
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// bne cr6,0x82506488
	if (!ctx.cr6.eq) goto loc_82506488;
loc_82506484:
	// li r11,2
	ctx.r11.s64 = 2;
loc_82506488:
	// extsb r3,r11
	ctx.r3.s64 = ctx.r11.s8;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_825097D0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x825097D8;
	__savegprlr_29(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r29,0
	ctx.r29.s64 = 0;
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r8,8(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// lwz r7,12(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r9,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r9.u32);
	// stw r8,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r8.u32);
	// stw r7,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r7.u32);
	// bl 0x82509678
	ctx.lr = 0x82509814;
	sub_82509678(ctx, base);
	// clrlwi r6,r3,24
	ctx.r6.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r6,1
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1, ctx.xer);
	// bne cr6,0x8250985c
	if (!ctx.cr6.eq) goto loc_8250985C;
	// lfs f0,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// li r3,1
	ctx.r3.s64 = 1;
	// lfs f13,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,80(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f10,88(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	ctx.f10.f64 = f64(temp.f32);
	// fsubs f11,f0,f12
	ctx.f11.f64 = f64(f32(ctx.f0.f64 - ctx.f12.f64));
	// fsubs f9,f13,f10
	ctx.f9.f64 = f64(f32(ctx.f13.f64 - ctx.f10.f64));
	// lfs f8,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// lfs f6,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f6.f64 = f64(temp.f32);
	// fadds f7,f11,f8
	ctx.f7.f64 = f64(f32(ctx.f11.f64 + ctx.f8.f64));
	// stfs f7,0(r30)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r30.u32 + 0, temp.u32);
	// fadds f5,f9,f6
	ctx.f5.f64 = f64(f32(ctx.f9.f64 + ctx.f6.f64));
	// stfs f5,8(r30)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r30.u32 + 8, temp.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_8250985C:
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8250D068) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// li r11,0
	ctx.r11.s64 = 0;
	// li r10,-1
	ctx.r10.s64 = -1;
	// clrlwi r9,r11,24
	ctx.r9.u64 = ctx.r11.u32 & 0xFF;
	// clrlwi r5,r11,24
	ctx.r5.u64 = ctx.r11.u32 & 0xFF;
	// clrlwi r4,r11,24
	ctx.r4.u64 = ctx.r11.u32 & 0xFF;
	// stb r11,0(r3)
	REX_STORE_U8(ctx.r3.u32 + 0, ctx.r11.u8);
	// li r6,0
	ctx.r6.s64 = 0;
	// sth r10,4(r3)
	REX_STORE_U16(ctx.r3.u32 + 4, ctx.r10.u16);
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// stb r11,1(r3)
	REX_STORE_U8(ctx.r3.u32 + 1, ctx.r11.u8);
	// li r8,-1
	ctx.r8.s64 = -1;
	// sth r11,2(r3)
	REX_STORE_U16(ctx.r3.u32 + 2, ctx.r11.u16);
	// addi r10,r10,31352
	ctx.r10.s64 = ctx.r10.s64 + 31352;
	// stb r11,6(r3)
	REX_STORE_U8(ctx.r3.u32 + 6, ctx.r11.u8);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stb r11,7(r3)
	REX_STORE_U8(ctx.r3.u32 + 7, ctx.r11.u8);
	// stb r11,8(r3)
	REX_STORE_U8(ctx.r3.u32 + 8, ctx.r11.u8);
	// stb r11,9(r3)
	REX_STORE_U8(ctx.r3.u32 + 9, ctx.r11.u8);
	// stb r11,10(r3)
	REX_STORE_U8(ctx.r3.u32 + 10, ctx.r11.u8);
	// stb r11,11(r3)
	REX_STORE_U8(ctx.r3.u32 + 11, ctx.r11.u8);
	// stb r11,12(r3)
	REX_STORE_U8(ctx.r3.u32 + 12, ctx.r11.u8);
	// stb r11,13(r3)
	REX_STORE_U8(ctx.r3.u32 + 13, ctx.r11.u8);
	// stw r11,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r11.u32);
	// stb r11,20(r3)
	REX_STORE_U8(ctx.r3.u32 + 20, ctx.r11.u8);
	// stb r11,22(r3)
	REX_STORE_U8(ctx.r3.u32 + 22, ctx.r11.u8);
	// stb r11,23(r3)
	REX_STORE_U8(ctx.r3.u32 + 23, ctx.r11.u8);
	// stb r11,24(r3)
	REX_STORE_U8(ctx.r3.u32 + 24, ctx.r11.u8);
	// stb r11,25(r3)
	REX_STORE_U8(ctx.r3.u32 + 25, ctx.r11.u8);
	// stb r11,26(r3)
	REX_STORE_U8(ctx.r3.u32 + 26, ctx.r11.u8);
	// stb r11,27(r3)
	REX_STORE_U8(ctx.r3.u32 + 27, ctx.r11.u8);
	// stb r11,28(r3)
	REX_STORE_U8(ctx.r3.u32 + 28, ctx.r11.u8);
	// stb r11,29(r3)
	REX_STORE_U8(ctx.r3.u32 + 29, ctx.r11.u8);
	// stb r9,21(r3)
	REX_STORE_U8(ctx.r3.u32 + 21, ctx.r9.u8);
	// lis r9,-32232
	ctx.r9.s64 = -2112356352;
	// stb r11,-16(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + -16, ctx.r11.u8);
	// sth r11,30(r3)
	REX_STORE_U16(ctx.r3.u32 + 30, ctx.r11.u16);
	// stb r11,32(r3)
	REX_STORE_U8(ctx.r3.u32 + 32, ctx.r11.u8);
	// stb r11,33(r3)
	REX_STORE_U8(ctx.r3.u32 + 33, ctx.r11.u8);
	// stb r11,34(r3)
	REX_STORE_U8(ctx.r3.u32 + 34, ctx.r11.u8);
	// lfs f0,-11580(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// stb r11,35(r3)
	REX_STORE_U8(ctx.r3.u32 + 35, ctx.r11.u8);
	// stb r11,36(r3)
	REX_STORE_U8(ctx.r3.u32 + 36, ctx.r11.u8);
	// sth r11,38(r3)
	REX_STORE_U16(ctx.r3.u32 + 38, ctx.r11.u16);
	// sth r11,40(r3)
	REX_STORE_U16(ctx.r3.u32 + 40, ctx.r11.u16);
	// stb r11,42(r3)
	REX_STORE_U8(ctx.r3.u32 + 42, ctx.r11.u8);
	// stb r11,43(r3)
	REX_STORE_U8(ctx.r3.u32 + 43, ctx.r11.u8);
	// stb r11,44(r3)
	REX_STORE_U8(ctx.r3.u32 + 44, ctx.r11.u8);
	// stb r11,45(r3)
	REX_STORE_U8(ctx.r3.u32 + 45, ctx.r11.u8);
	// sth r11,46(r3)
	REX_STORE_U16(ctx.r3.u32 + 46, ctx.r11.u16);
	// sth r11,48(r3)
	REX_STORE_U16(ctx.r3.u32 + 48, ctx.r11.u16);
	// stb r11,50(r3)
	REX_STORE_U8(ctx.r3.u32 + 50, ctx.r11.u8);
	// stb r11,51(r3)
	REX_STORE_U8(ctx.r3.u32 + 51, ctx.r11.u8);
	// stb r11,52(r3)
	REX_STORE_U8(ctx.r3.u32 + 52, ctx.r11.u8);
	// stb r11,53(r3)
	REX_STORE_U8(ctx.r3.u32 + 53, ctx.r11.u8);
	// stfs f0,64(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 64, temp.u32);
	// stb r11,-16(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + -16, ctx.r11.u8);
	// stb r11,-15(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + -15, ctx.r11.u8);
	// stb r11,-14(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + -14, ctx.r11.u8);
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// stw r10,-12(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -12, ctx.r10.u32);
	// li r10,255
	ctx.r10.s64 = 255;
	// stb r6,56(r3)
	REX_STORE_U8(ctx.r3.u32 + 56, ctx.r6.u8);
	// stb r5,57(r3)
	REX_STORE_U8(ctx.r3.u32 + 57, ctx.r5.u8);
	// stb r4,58(r3)
	REX_STORE_U8(ctx.r3.u32 + 58, ctx.r4.u8);
	// stb r11,59(r3)
	REX_STORE_U8(ctx.r3.u32 + 59, ctx.r11.u8);
	// li r11,0
	ctx.r11.s64 = 0;
	// stb r11,60(r3)
	REX_STORE_U8(ctx.r3.u32 + 60, ctx.r11.u8);
	// stb r11,61(r3)
	REX_STORE_U8(ctx.r3.u32 + 61, ctx.r11.u8);
	// stb r11,68(r3)
	REX_STORE_U8(ctx.r3.u32 + 68, ctx.r11.u8);
	// stb r11,69(r3)
	REX_STORE_U8(ctx.r3.u32 + 69, ctx.r11.u8);
	// stb r11,72(r3)
	REX_STORE_U8(ctx.r3.u32 + 72, ctx.r11.u8);
	// stb r11,73(r3)
	REX_STORE_U8(ctx.r3.u32 + 73, ctx.r11.u8);
	// sth r11,74(r3)
	REX_STORE_U16(ctx.r3.u32 + 74, ctx.r11.u16);
	// sth r11,76(r3)
	REX_STORE_U16(ctx.r3.u32 + 76, ctx.r11.u16);
	// sth r11,78(r3)
	REX_STORE_U16(ctx.r3.u32 + 78, ctx.r11.u16);
	// stb r10,80(r3)
	REX_STORE_U8(ctx.r3.u32 + 80, ctx.r10.u8);
	// stb r11,81(r3)
	REX_STORE_U8(ctx.r3.u32 + 81, ctx.r11.u8);
	// stb r11,82(r3)
	REX_STORE_U8(ctx.r3.u32 + 82, ctx.r11.u8);
	// stb r11,83(r3)
	REX_STORE_U8(ctx.r3.u32 + 83, ctx.r11.u8);
	// stb r11,84(r3)
	REX_STORE_U8(ctx.r3.u32 + 84, ctx.r11.u8);
	// stb r10,85(r3)
	REX_STORE_U8(ctx.r3.u32 + 85, ctx.r10.u8);
	// sth r11,86(r3)
	REX_STORE_U16(ctx.r3.u32 + 86, ctx.r11.u16);
	// stb r11,88(r3)
	REX_STORE_U8(ctx.r3.u32 + 88, ctx.r11.u8);
	// stb r10,91(r3)
	REX_STORE_U8(ctx.r3.u32 + 91, ctx.r10.u8);
	// lwz r10,-12(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -12);
	// stb r11,90(r3)
	REX_STORE_U8(ctx.r3.u32 + 90, ctx.r11.u8);
	// stb r11,92(r3)
	REX_STORE_U8(ctx.r3.u32 + 92, ctx.r11.u8);
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r9,96(r3)
	REX_STORE_U32(ctx.r3.u32 + 96, ctx.r9.u32);
	// lwz r6,4(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r6,100(r3)
	REX_STORE_U32(ctx.r3.u32 + 100, ctx.r6.u32);
	// lwz r5,8(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// stw r5,104(r3)
	REX_STORE_U32(ctx.r3.u32 + 104, ctx.r5.u32);
	// lwz r4,12(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// stw r4,108(r3)
	REX_STORE_U32(ctx.r3.u32 + 108, ctx.r4.u32);
	// stw r8,112(r3)
	REX_STORE_U32(ctx.r3.u32 + 112, ctx.r8.u32);
	// sth r7,116(r3)
	REX_STORE_U16(ctx.r3.u32 + 116, ctx.r7.u16);
	// stb r11,118(r3)
	REX_STORE_U8(ctx.r3.u32 + 118, ctx.r11.u8);
	// stb r11,119(r3)
	REX_STORE_U8(ctx.r3.u32 + 119, ctx.r11.u8);
	// stb r11,120(r3)
	REX_STORE_U8(ctx.r3.u32 + 120, ctx.r11.u8);
	// stb r11,121(r3)
	REX_STORE_U8(ctx.r3.u32 + 121, ctx.r11.u8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8251CC48) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// addi r11,r11,-18920
	ctx.r11.s64 = ctx.r11.s64 + -18920;
	// lwz r11,40(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 40);
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// beq cr6,0x8251cd34
	if (ctx.cr6.eq) goto loc_8251CD34;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r11,22896(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 22896);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x8251cd34
	if (!ctx.cr6.eq) goto loc_8251CD34;
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// lwz r11,-25828(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -25828);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// beq cr6,0x8251cd34
	if (ctx.cr6.eq) goto loc_8251CD34;
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// beq cr6,0x8251cd34
	if (ctx.cr6.eq) goto loc_8251CD34;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r11,25760(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 25760);
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// beq cr6,0x8251ccb0
	if (ctx.cr6.eq) goto loc_8251CCB0;
	// cmpwi cr6,r11,15
	ctx.cr6.Compare<i32>(ctx.r11.s32, 15, ctx.xer);
	// beq cr6,0x8251ccb0
	if (ctx.cr6.eq) goto loc_8251CCB0;
	// cmpwi cr6,r11,16
	ctx.cr6.Compare<i32>(ctx.r11.s32, 16, ctx.xer);
	// bne cr6,0x8251cd00
	if (!ctx.cr6.eq) goto loc_8251CD00;
loc_8251CCB0:
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,26336
	ctx.r11.s64 = ctx.r11.s64 + 26336;
	// lhz r10,25764(r10)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r10.u32 + 25764);
	// addi r8,r11,8
	ctx.r8.s64 = ctx.r11.s64 + 8;
	// extsh r10,r10
	ctx.r10.s64 = ctx.r10.s16;
	// mulli r9,r10,44
	ctx.r9.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(44));
	// lwzx r7,r9,r8
	ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r8.u32);
	// rlwinm r6,r7,0,25,25
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 0) & 0x40;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x8251cd34
	if (ctx.cr6.eq) goto loc_8251CD34;
loc_8251CCDC:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// li r3,60
	ctx.r3.s64 = 60;
	// lfs f1,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82543010
	ctx.lr = 0x8251CCEC;
	sub_82543010(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_8251CD00:
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,26336
	ctx.r10.s64 = ctx.r10.s64 + 26336;
loc_8251CD0C:
	// mulli r5,r11,44
	ctx.r5.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(44));
	// addi r4,r10,8
	ctx.r4.s64 = ctx.r10.s64 + 8;
	// lwzx r3,r5,r4
	ctx.r3.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r4.u32);
	// rlwinm r9,r3,0,25,25
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x40;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8251ccdc
	if (!ctx.cr6.eq) goto loc_8251CCDC;
	// addi r8,r11,1
	ctx.r8.s64 = ctx.r11.s64 + 1;
	// extsh r11,r8
	ctx.r11.s64 = ctx.r8.s16;
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// blt cr6,0x8251cd0c
	if (ctx.cr6.lt) goto loc_8251CD0C;
loc_8251CD34:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82526B78) {
	REX_FUNC_PROLOGUE();
	// li r8,0
	ctx.r8.s64 = 0;
	// cmplwi cr6,r3,24
	ctx.cr6.Compare<u32>(ctx.r3.u32, 24, ctx.xer);
	// bgt cr6,0x82526c0c
	if (ctx.cr6.gt) goto loc_82526C0C;
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// rlwinm r7,r3,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,18728
	ctx.r11.s64 = ctx.r11.s64 + 18728;
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// lwzx r9,r7,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r11.u32);
	// lbzx r11,r9,r4
	ctx.r11.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r4.u32);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// bge cr6,0x82526ba8
	if (!ctx.cr6.lt) goto loc_82526BA8;
	// li r5,0
	ctx.r5.s64 = 0;
loc_82526BA8:
	// cmpw cr6,r11,r5
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r5.s32, ctx.xer);
	// bge cr6,0x82526bb4
	if (!ctx.cr6.lt) goto loc_82526BB4;
	// mr r5,r11
	ctx.r5.u64 = ctx.r11.u64;
loc_82526BB4:
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// ble cr6,0x82526bd4
	if (!ctx.cr6.gt) goto loc_82526BD4;
loc_82526BC0:
	// lbzx r10,r9,r11
	ctx.r10.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r11.u32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// add r8,r10,r8
	ctx.r8.u64 = ctx.r10.u64 + ctx.r8.u64;
	// cmpw cr6,r11,r4
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r4.s32, ctx.xer);
	// blt cr6,0x82526bc0
	if (ctx.cr6.lt) goto loc_82526BC0;
loc_82526BD4:
	// add r11,r8,r5
	ctx.r11.u64 = ctx.r8.u64 + ctx.r5.u64;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x82526c0c
	if (ctx.cr6.lt) goto loc_82526C0C;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r10,r10,18596
	ctx.r10.s64 = ctx.r10.s64 + 18596;
	// lbzx r10,r3,r10
	ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + ctx.r10.u32);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// cmpw cr6,r11,r10
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
	// bgt cr6,0x82526c0c
	if (ctx.cr6.gt) goto loc_82526C0C;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r10,r10,18624
	ctx.r10.s64 = ctx.r10.s64 + 18624;
	// lwzx r9,r7,r10
	ctx.r9.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r10.u32);
	// lbzx r3,r9,r11
	ctx.r3.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r11.u32);
	// blr 
	return;
loc_82526C0C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8252C7A8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8252C7B0;
	__savegprlr_28(ctx, base);
	// stfd f31,-48(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,40(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 40);
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// bgt cr6,0x8252c880
	if (ctx.cr6.gt) goto loc_8252C880;
	// lis r12,-32173
	ctx.r12.s64 = -2108489728;
	// addi r12,r12,-14372
	ctx.r12.s64 = ctx.r12.s64 + -14372;
	// rlwinm r0,r11,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r11.u32) {
	case 0:
		goto loc_8252C880;
	case 1:
		goto loc_8252C880;
	case 2:
		goto loc_8252C7EC;
	case 3:
		goto loc_8252C870;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_8252C7EC:
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// addi r28,r11,25428
	ctx.r28.s64 = ctx.r11.s64 + 25428;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mr r31,r28
	ctx.r31.u64 = ctx.r28.u64;
	// addi r30,r11,26336
	ctx.r30.s64 = ctx.r11.s64 + 26336;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// lfs f31,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// addi r29,r11,-29564
	ctx.r29.s64 = ctx.r11.s64 + -29564;
loc_8252C810:
	// lbz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// lbzx r10,r11,r29
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r29.u32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8252c860
	if (ctx.cr6.eq) goto loc_8252C860;
	// lbz r9,1(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8252c860
	if (ctx.cr6.eq) goto loc_8252C860;
	// mulli r8,r11,44
	ctx.r8.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(44));
	// addi r7,r30,8
	ctx.r7.s64 = ctx.r30.s64 + 8;
	// lwzx r11,r8,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r7.u32);
	// andi. r6,r11,544
	ctx.r6.u64 = ctx.r11.u64 & 544;
	ctx.cr0.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x8252c850
	if (!ctx.cr6.eq) goto loc_8252C850;
	// rlwinm r5,r11,0,22,22
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x200;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x8252c860
	if (ctx.cr6.eq) goto loc_8252C860;
loc_8252C850:
	// bl 0x82536bb0
	ctx.lr = 0x8252C854;
	sub_82536BB0(ctx, base);
	// li r3,5
	ctx.r3.s64 = 5;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82543010
	ctx.lr = 0x8252C860;
	sub_82543010(ctx, base);
loc_8252C860:
	// addi r31,r31,8
	ctx.r31.s64 = ctx.r31.s64 + 8;
	// addi r4,r28,32
	ctx.r4.s64 = ctx.r28.s64 + 32;
	// cmpw cr6,r31,r4
	ctx.cr6.Compare<i32>(ctx.r31.s32, ctx.r4.s32, ctx.xer);
	// blt cr6,0x8252c810
	if (ctx.cr6.lt) goto loc_8252C810;
loc_8252C870:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lfd f31,-48(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_8252C880:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lfd f31,-48(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_825333D0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x825333D8;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// beq cr6,0x82533474
	if (ctx.cr6.eq) goto loc_82533474;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// li r5,640
	ctx.r5.s64 = 640;
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r31,-12160(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + -12160);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82a03370
	ctx.lr = 0x82533400;
	sub_82A03370(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823f0c80
	ctx.lr = 0x82533408;
	sub_823F0C80(ctx, base);
	// li r11,640
	ctx.r11.s64 = 640;
	// li r30,0
	ctx.r30.s64 = 0;
	// addi r3,r31,560
	ctx.r3.s64 = ctx.r31.s64 + 560;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// stw r30,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
	// stw r30,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r30.u32);
	// bl 0x8278eff0
	ctx.lr = 0x82533424;
	sub_8278EFF0(ctx, base);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lbz r11,20226(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 20226);
	// lbz r10,6410(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 6410);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// stb r11,582(r31)
	REX_STORE_U8(ctx.r31.u32 + 582, ctx.r11.u8);
	// beq cr6,0x82533448
	if (ctx.cr6.eq) goto loc_82533448;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lwz r30,-10188(r11)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + -10188);
loc_82533448:
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// stw r30,604(r31)
	REX_STORE_U32(ctx.r31.u32 + 604, ctx.r30.u32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r11,-10180(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -10180);
	// stw r11,608(r31)
	REX_STORE_U32(ctx.r31.u32 + 608, ctx.r11.u32);
	// bl 0x823071f8
	ctx.lr = 0x82533460;
	sub_823071F8(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82309cf8
	ctx.lr = 0x8253346C;
	sub_82309CF8(ctx, base);
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// bne cr6,0x82533480
	if (!ctx.cr6.eq) goto loc_82533480;
loc_82533474:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_82533480:
	// li r3,2
	ctx.r3.s64 = 2;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8253AD38) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r4,-1
	ctx.r4.s64 = -1;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x823878a8
	ctx.lr = 0x8253AD50;
	sub_823878A8(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8253B738) {
	REX_FUNC_PROLOGUE();
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// mulli r11,r3,44
	ctx.r11.s64 = static_cast<i64>(ctx.r3.u64 * static_cast<u64>(44));
	// addi r10,r10,4576
	ctx.r10.s64 = ctx.r10.s64 + 4576;
	// lwzx r9,r11,r10
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// rlwinm r8,r9,0,12,15
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xF0000;
	// lis r9,2
	ctx.r9.s64 = 131072;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x8253b75c
	if (!ctx.cr6.eq) goto loc_8253B75C;
	// li r9,2
	ctx.r9.s64 = 2;
loc_8253B75C:
	// addi r7,r10,16
	ctx.r7.s64 = ctx.r10.s64 + 16;
	// lwzx r11,r11,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
	// and r6,r11,r9
	ctx.r6.u64 = ctx.r11.u64 & ctx.r9.u64;
	// li r9,1
	ctx.r9.s64 = 1;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x8253b778
	if (!ctx.cr6.eq) goto loc_8253B778;
	// li r9,0
	ctx.r9.s64 = 0;
loc_8253B778:
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// lis r10,1
	ctx.r10.s64 = 65536;
	// bne cr6,0x8253b788
	if (!ctx.cr6.eq) goto loc_8253B788;
	// li r10,1
	ctx.r10.s64 = 1;
loc_8253B788:
	// and r5,r11,r10
	ctx.r5.u64 = ctx.r11.u64 & ctx.r10.u64;
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x8253b79c
	if (!ctx.cr6.eq) goto loc_8253B79C;
	// li r11,0
	ctx.r11.s64 = 0;
loc_8253B79C:
	// subf r3,r11,r9
	ctx.r3.u64 = ctx.r9.u64 - ctx.r11.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8253EB40) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// lwz r11,-18556(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -18556);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x8253eb58
	if (!ctx.cr6.eq) goto loc_8253EB58;
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_8253EB58:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// li r8,2
	ctx.r8.s64 = 2;
	// mr r10,r8
	ctx.r10.u64 = ctx.r8.u64;
	// lbz r11,26682(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 26682);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,6384
	ctx.r11.s64 = ctx.r11.s64 + 6384;
	// lbz r9,1(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 1);
	// beq cr6,0x8253eb9c
	if (ctx.cr6.eq) goto loc_8253EB9C;
	// lbz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// clrlwi r10,r9,31
	ctx.r10.u64 = ctx.r9.u32 & 0x1;
	// clrlwi r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r10,r11,2
	ctx.r10.s64 = ctx.r11.s64 + 2;
	// cmpwi cr6,r10,4
	ctx.cr6.Compare<i32>(ctx.r10.s32, 4, ctx.xer);
	// ble cr6,0x8253eb9c
	if (!ctx.cr6.gt) goto loc_8253EB9C;
	// li r10,4
	ctx.r10.s64 = 4;
loc_8253EB9C:
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// cmpwi cr6,r10,4
	ctx.cr6.Compare<i32>(ctx.r10.s32, 4, ctx.xer);
	// addi r11,r11,-16536
	ctx.r11.s64 = ctx.r11.s64 + -16536;
	// lbz r11,53(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 53);
	// clrlwi r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	// bne cr6,0x8253ebf8
	if (!ctx.cr6.eq) goto loc_8253EBF8;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r8,-60(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, ctx.r8.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r8,-48(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, ctx.r8.u32);
	// add r6,r11,r3
	ctx.r6.u64 = ctx.r11.u64 + ctx.r3.u64;
	// li r11,1
	ctx.r11.s64 = 1;
	// li r9,3
	ctx.r9.s64 = 3;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// rlwinm r5,r6,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r10,-64(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, ctx.r10.u32);
	// stw r10,-44(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, ctx.r10.u32);
	// stw r11,-56(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, ctx.r11.u32);
	// stw r9,-52(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, ctx.r9.u32);
	// stw r9,-40(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, ctx.r9.u32);
	// stw r11,-36(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, ctx.r11.u32);
	// lwzx r3,r5,r7
	ctx.r3.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r7.u32);
	// b 0x8253ecac
	goto loc_8253ECAC;
loc_8253EBF8:
	// cmpwi cr6,r10,3
	ctx.cr6.Compare<i32>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x8253ec70
	if (!ctx.cr6.eq) goto loc_8253EC70;
	// clrlwi r10,r9,31
	ctx.r10.u64 = ctx.r9.u32 & 0x1;
	// stw r8,-60(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, ctx.r8.u32);
	// rlwinm r11,r11,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// stw r8,-36(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, ctx.r8.u32);
	// addi r4,r1,-64
	ctx.r4.s64 = ctx.r1.s64 + -64;
	// stw r8,-24(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, ctx.r8.u32);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r8,-16(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -16, ctx.r8.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r9,r11,r3
	ctx.r9.u64 = ctx.r11.u64 + ctx.r3.u64;
	// li r11,1
	ctx.r11.s64 = 1;
	// rlwinm r7,r9,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r10,-64(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, ctx.r10.u32);
	// li r9,3
	ctx.r9.s64 = 3;
	// stw r10,-48(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, ctx.r10.u32);
	// stw r10,-28(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, ctx.r10.u32);
	// stw r10,-12(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -12, ctx.r10.u32);
	// stw r11,-56(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, ctx.r11.u32);
	// stw r11,-44(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, ctx.r11.u32);
	// stw r9,-52(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, ctx.r9.u32);
	// stw r9,-40(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, ctx.r9.u32);
	// stw r11,-32(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, ctx.r11.u32);
	// stw r9,-20(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, ctx.r9.u32);
	// stw r9,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r9.u32);
	// stw r11,-4(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -4, ctx.r11.u32);
	// lwzx r3,r7,r4
	ctx.r3.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r4.u32);
	// b 0x8253ecac
	goto loc_8253ECAC;
loc_8253EC70:
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// li r10,0
	ctx.r10.s64 = 0;
	// add r5,r11,r3
	ctx.r5.u64 = ctx.r11.u64 + ctx.r3.u64;
	// li r11,1
	ctx.r11.s64 = 1;
	// addi r6,r1,-64
	ctx.r6.s64 = ctx.r1.s64 + -64;
	// rlwinm r4,r5,2,0,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r10,-64(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, ctx.r10.u32);
	// stw r10,-56(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, ctx.r10.u32);
	// stw r11,-60(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, ctx.r11.u32);
	// stw r11,-52(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, ctx.r11.u32);
	// stw r11,-48(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, ctx.r11.u32);
	// stw r10,-44(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, ctx.r10.u32);
	// stw r11,-40(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, ctx.r11.u32);
	// stw r10,-36(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, ctx.r10.u32);
	// lwzx r3,r4,r6
	ctx.r3.u64 = REX_LOAD_U32(ctx.r4.u32 + ctx.r6.u32);
loc_8253ECAC:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x8253ecbc
	if (ctx.cr6.lt) goto loc_8253ECBC;
	// cmpwi cr6,r3,3
	ctx.cr6.Compare<i32>(ctx.r3.s32, 3, ctx.xer);
	// blelr cr6
	if (!ctx.cr6.gt) return;
loc_8253ECBC:
	// mr r3,r10
	ctx.r3.u64 = ctx.r10.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8254DE10) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8254DE34;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lhz r9,30(r31)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r31.u32 + 30);
	// extsh r10,r9
	ctx.r10.s64 = ctx.r9.s16;
	// lwz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// lwz r9,52(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 52);
	// add r11,r9,r11
	ctx.r11.u64 = ctx.r9.u64 + ctx.r11.u64;
	// lwz r7,32(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmplw cr6,r10,r7
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r7.u32, ctx.xer);
	// blt cr6,0x8254de60
	if (ctx.cr6.lt) goto loc_8254DE60;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x8254de6c
	goto loc_8254DE6C;
loc_8254DE60:
	// lwz r6,44(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// rlwinm r5,r10,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r6,r5
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r5.u32);
loc_8254DE6C:
	// addi r3,r11,96
	ctx.r3.s64 = ctx.r11.s64 + 96;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82554120) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x82554128;
	__savegprlr_24(ctx, base);
	// addi r12,r1,-72
	ctx.r12.s64 = ctx.r1.s64 + -72;
	// bl 0x82a03a6c
	ctx.lr = 0x82554130;
	__savefpr_25(ctx, base);
	// addi r12,r1,-128
	ctx.r12.s64 = ctx.r1.s64 + -128;
	// bl 0x82a03f2c
	ctx.lr = 0x82554138;
	__savevmx_117(ctx, base);
	// stwu r1,-2528(r1)
	ea = -2528 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// fmr f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f1.f64;
	// addi r3,r1,1040
	ctx.r3.s64 = ctx.r1.s64 + 1040;
	// fmr f30,f2
	ctx.f30.f64 = ctx.f2.f64;
	// mr r25,r4
	ctx.r25.u64 = ctx.r4.u64;
	// fmr f26,f3
	ctx.f26.f64 = ctx.f3.f64;
	// mr r27,r5
	ctx.r27.u64 = ctx.r5.u64;
	// mr r26,r6
	ctx.r26.u64 = ctx.r6.u64;
	// mr r28,r7
	ctx.r28.u64 = ctx.r7.u64;
	// bl 0x82310078
	ctx.lr = 0x82554164;
	sub_82310078(ctx, base);
	// li r11,-1
	ctx.r11.s64 = -1;
	// stfs f31,128(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, temp.u32);
	// stfs f30,136(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 136, temp.u32);
	// li r24,0
	ctx.r24.s64 = 0;
	// stw r11,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r11.u32);
	// stw r11,4(r28)
	REX_STORE_U32(ctx.r28.u32 + 4, ctx.r11.u32);
	// stw r11,8(r28)
	REX_STORE_U32(ctx.r28.u32 + 8, ctx.r11.u32);
	// stw r11,12(r28)
	REX_STORE_U32(ctx.r28.u32 + 12, ctx.r11.u32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f31,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f31,132(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, temp.u32);
	// stfs f31,112(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// stfs f31,120(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// lfs f30,-13872(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13872);
	ctx.f30.f64 = f64(temp.f32);
	// lfs f29,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f29.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f29,116(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, temp.u32);
	// lfs f25,-14316(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14316);
	ctx.f25.f64 = f64(temp.f32);
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// addi r8,r1,112
	ctx.r8.s64 = ctx.r1.s64 + 112;
	// lvx128 v127,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v126,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// beq cr6,0x82554bcc
	if (ctx.cr6.eq) goto loc_82554BCC;
	// lwz r7,24(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x82554bcc
	if (ctx.cr6.eq) goto loc_82554BCC;
	// lwz r6,44(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// li r29,0
	ctx.r29.s64 = 0;
	// cmpwi cr6,r6,0
	ctx.cr6.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// ble cr6,0x82554bcc
	if (!ctx.cr6.gt) goto loc_82554BCC;
	// vaddfp128 v120,v127,v126
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v120.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v126.f32)));
	// vspltisw v0,13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0xD)));
	// vspltisw v13,-6
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_set1_epi32(int(0xFFFFFFFA)));
	// vspltisw128 v119,-9
	simde_mm_store_si128((simde__m128i*)ctx.v119.u32, simde_mm_set1_epi32(int(0xFFFFFFF7)));
	// vspltisw128 v125,-1
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_set1_epi32(int(0xFFFFFFFF)));
	// vspltisw128 v124,0
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_set1_epi32(int(0x0)));
	// vspltisw128 v123,1
	simde_mm_store_si128((simde__m128i*)ctx.v123.u32, simde_mm_set1_epi32(int(0x1)));
	// vslw128 v118,v0,v13
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v0.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v13.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v118.u8, simde_mm_sllv_epi32(a, shift));
	}
	// vsubfp128 v117,v120,v127
	simde_mm_store_ps(ctx.v117.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v120.f32), simde_mm_load_ps(ctx.v127.f32)));
loc_82554210:
	// lwz r10,24(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// rlwinm r11,r29,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 3) & 0xFFFFFFF8;
	// addi r6,r1,192
	ctx.r6.s64 = ctx.r1.s64 + 192;
	// add r30,r11,r10
	ctx.r30.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// addi r4,r1,176
	ctx.r4.s64 = ctx.r1.s64 + 176;
	// addi r3,r1,1040
	ctx.r3.s64 = ctx.r1.s64 + 1040;
	// lhz r5,0(r30)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r30.u32 + 0);
	// rotlwi r11,r5,4
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r5.u32, 4);
	// addi r5,r1,368
	ctx.r5.s64 = ctx.r1.s64 + 368;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lfs f0,0(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,176(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, temp.u32);
	// lfs f13,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,180(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// lfs f12,8(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,184(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, temp.u32);
	// lhz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// rotlwi r11,r11,4
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 4);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lfs f11,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,368(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 368, temp.u32);
	// lfs f10,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f10,372(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 372, temp.u32);
	// lfs f9,8(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f9.f64 = f64(temp.f32);
	// stfs f9,376(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 376, temp.u32);
	// lhz r9,4(r30)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// rotlwi r11,r9,4
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r9.u32, 4);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lfs f8,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f8,192(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 192, temp.u32);
	// lfs f7,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,196(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, temp.u32);
	// lfs f6,8(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f6,200(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 200, temp.u32);
	// bl 0x82550880
	ctx.lr = 0x825542A8;
	sub_82550880(ctx, base);
	// addi r8,r1,1200
	ctx.r8.s64 = ctx.r1.s64 + 1200;
	// vupkd3d128 v11,v124,4
	vTemp.s32[3] = ctx.v124.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v124.s16[1];
	vTemp.s32[2] = ctx.v124.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v124.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v11 = vTemp;
	// addi r7,r1,1152
	ctx.r7.s64 = ctx.r1.s64 + 1152;
	// vslw128 v6,v125,v119
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v119.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_sllv_epi32(a, shift));
	}
	// addi r5,r1,2048
	ctx.r5.s64 = ctx.r1.s64 + 2048;
	// addi r6,r1,2192
	ctx.r6.s64 = ctx.r1.s64 + 2192;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// lvx128 v12,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v13,v0,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32), 0xEF));
	// stvx v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vslw128 v0,v125,v125
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_sllv_epi32(a, shift));
	}
	// stvx v12,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vxor v13,v13,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_xor_si128(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// vspltw v0,v11,3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), 0x0));
	// vrlimi128 v13,v12,14,0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 228), 14));
	// vor v8,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vor v10,v13,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_load_si128((simde__m128i*)ctx.v13.u8));
	// vor v13,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vrlimi128 v0,v127,14,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v127.f32), 228), 14));
	// vmsum3fp128 v11,v10,v120
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v120.f32), 0xEF));
	// vmsum3fp128 v12,v10,v127
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v127.f32), 0xEF));
	// vmsum4fp128 v10,v10,v0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vsrw128 v0,v6,v123
	ctx.v0.u32[0] = ctx.v6.u32[0] >> (ctx.v123.u8[0] & 0x1F);
	ctx.v0.u32[1] = ctx.v6.u32[1] >> (ctx.v123.u8[4] & 0x1F);
	ctx.v0.u32[2] = ctx.v6.u32[2] >> (ctx.v123.u8[8] & 0x1F);
	ctx.v0.u32[3] = ctx.v6.u32[3] >> (ctx.v123.u8[12] & 0x1F);
	// vsubfp v12,v12,v11
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vrefp v11,v12
	simde_mm_store_ps(ctx.v11.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_load_ps(ctx.v12.f32)));
	// vcmpbfp128 v7,v12,v118
	simde_mm_store_ps(vTemp.f32, simde_mm_andnot_ps(simde_mm_cmple_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v118.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	simde_mm_store_ps(ctx.v7.f32, simde_mm_andnot_ps(simde_mm_cmpge_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_xor_ps(simde_mm_load_ps(ctx.v118.f32), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000))))), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x40000000)))));
	simde_mm_store_ps(ctx.v7.f32, simde_mm_or_ps(simde_mm_load_ps(vTemp.f32), simde_mm_load_ps(ctx.v7.f32)));
	// vnmsubfp v13,v12,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v13.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v13,v11,v13,v11
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v11.f32)));
	// vnmsubfp v8,v12,v13,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v8.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vcmpequw128 v12,v7,v124
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_cmpeq_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// vcmpeqfp v9,v13,v13
	simde_mm_store_ps(ctx.v9.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v13,v13,v8,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v9,v11,v13,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8))));
	// vmulfp128 v13,v10,v9
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vmaddcfp128 v13,v117,v13,v127
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v117.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v127.f32)));
	// vsel v12,v13,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// vpermwi128 v0,v12,24
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0xE7));
	// stvx v12,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vcmpeqfp. v0,v0,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32)));
	ctx.cr6.SetFromMask(simde_mm_load_ps(ctx.v0.f32), 0xF);
	// mfocrf r11,2
	ctx.r11.u64 = (ctx.cr6.lt << 7) | (ctx.cr6.gt << 6) | (ctx.cr6.eq << 5) | (ctx.cr6.so << 4);
	// stw r11,1424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1424, ctx.r11.u32);
	// rlwinm r3,r11,0,24,24
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80;
	// cmplwi cr6,r3,128
	ctx.cr6.Compare<u32>(ctx.r3.u32, 128, ctx.xer);
	// beq cr6,0x8255436c
	if (ctx.cr6.eq) goto loc_8255436C;
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// fmr f0,f25
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.f0.f64 = ctx.f25.f64;
	// stvx128 v127,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82554b3c
	goto loc_82554B3C;
loc_8255436C:
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// addi r3,r1,1040
	ctx.r3.s64 = ctx.r1.s64 + 1040;
	// bl 0x82549ff8
	ctx.lr = 0x82554378;
	sub_82549FF8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82554388
	if (ctx.cr6.eq) goto loc_82554388;
	// fmr f0,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f31.f64;
	// b 0x82554b3c
	goto loc_82554B3C;
loc_82554388:
	// addi r10,r1,1152
	ctx.r10.s64 = ctx.r1.s64 + 1152;
	// vslw128 v9,v125,v125
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_sllv_epi32(a, shift));
	}
	// addi r8,r1,1168
	ctx.r8.s64 = ctx.r1.s64 + 1168;
	// vcsxwfp128 v8,v123,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// stfs f31,348(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 348, temp.u32);
	// addi r5,r1,2208
	ctx.r5.s64 = ctx.r1.s64 + 2208;
	// stfs f31,332(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 332, temp.u32);
	// addi r4,r1,1600
	ctx.r4.s64 = ctx.r1.s64 + 1600;
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,416
	ctx.r10.s64 = ctx.r1.s64 + 416;
	// lvx128 v11,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp128 v12,v0,v127
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vsubfp v10,v11,v0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r8,r1,448
	ctx.r8.s64 = ctx.r1.s64 + 448;
	// addi r3,r1,1648
	ctx.r3.s64 = ctx.r1.s64 + 1648;
	// stvx v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,216
	ctx.r7.s64 = ctx.r1.s64 + 216;
	// stvx v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,332
	ctx.r6.s64 = ctx.r1.s64 + 332;
	// addi r9,r1,316
	ctx.r9.s64 = ctx.r1.s64 + 316;
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v7,v12,v126
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v126.f32), 0xEF));
	// stvx v12,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v13,v10,v10
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v10.f32), 0xEF));
	// stvx v7,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vxor v7,v12,v9
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_xor_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v9.u8)));
	// vrsqrtefp v12,v13
	simde_mm_store_ps(ctx.v12.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v13.f32))));
	// vmulfp128 v6,v13,v8
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32)));
	// vcmpeqfp128 v9,v13,v124
	simde_mm_store_ps(ctx.v9.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v124.f32)));
	// vmulfp128 v5,v12,v12
	simde_mm_store_ps(ctx.v5.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vnmsubfp v8,v6,v5,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v5.f32)), simde_mm_load_ps(ctx.v8.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// vmaddfp v12,v12,v8,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v12.f32)));
	// lfs f5,416(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 416);
	ctx.f5.f64 = f64(temp.f32);
	// vmulfp128 v12,v10,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32)));
	// stfs f5,316(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f5.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 316, temp.u32);
	// vsel v13,v12,v13,v9
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8))));
	// vmsum3fp128 v6,v7,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vmsum3fp128 v5,v126,v13
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// stvx v6,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f4,448(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 448);
	ctx.f4.f64 = f64(temp.f32);
	// stfs f4,216(r1)
	temp.f32 = f32(ctx.f4.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 216, temp.u32);
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,348
	ctx.r7.s64 = ctx.r1.s64 + 348;
	// lvlx v10,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,480
	ctx.r6.s64 = ctx.r1.s64 + 480;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v9,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lvlx v8,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stvx v5,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v10,v8,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// vrlimi128 v12,v10,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 78), 3));
	// stvx v12,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f13,480(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 480);
	ctx.f13.f64 = f64(temp.f32);
	// fnmsubs f0,f13,f13,f29
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f13.f64, ctx.f13.f64, -ctx.f29.f64)));
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// bne cr6,0x825544b8
	if (!ctx.cr6.eq) goto loc_825544B8;
	// vsubfp128 v0,v127,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r4,r1,512
	ctx.r4.s64 = ctx.r1.s64 + 512;
	// addi r3,r1,544
	ctx.r3.s64 = ctx.r1.s64 + 544;
	// vmsum3fp128 v4,v0,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vmsum3fp128 v3,v0,v0
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stvx v4,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v3,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,512(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 512);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f3,544(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 544);
	ctx.f3.f64 = f64(temp.f32);
	// stfs f0,1300(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 1300, temp.u32);
	// fnmsubs f1,f0,f0,f3
	ctx.f1.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f0.f64, -ctx.f3.f64)));
	// bl 0x82a00128
	ctx.lr = 0x825544A0;
	sub_82A00128(ctx, base);
	// addi r11,r1,1168
	ctx.r11.s64 = ctx.r1.s64 + 1168;
	// addi r10,r1,1152
	ctx.r10.s64 = ctx.r1.s64 + 1152;
	// vor128 v10,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// lvx128 v11,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x8255457c
	goto loc_8255457C;
loc_825544B8:
	// fdivs f0,f29,f0
	ctx.f0.f64 = f64(f32(ctx.f29.f64 / ctx.f0.f64));
	// lfs f11,148(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 148);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f12,144(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	ctx.f12.f64 = f64(temp.f32);
	// addi r9,r1,324
	ctx.r9.s64 = ctx.r1.s64 + 324;
	// addi r8,r1,340
	ctx.r8.s64 = ctx.r1.s64 + 340;
	// addi r7,r1,396
	ctx.r7.s64 = ctx.r1.s64 + 396;
	// addi r6,r1,388
	ctx.r6.s64 = ctx.r1.s64 + 388;
	// addi r5,r1,208
	ctx.r5.s64 = ctx.r1.s64 + 208;
	// addi r4,r1,404
	ctx.r4.s64 = ctx.r1.s64 + 404;
	// fmuls f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// fmuls f2,f11,f13
	ctx.f2.f64 = f64(f32(ctx.f11.f64 * ctx.f13.f64));
	// fmuls f1,f12,f13
	ctx.f1.f64 = f64(f32(ctx.f12.f64 * ctx.f13.f64));
	// fmadds f13,f12,f0,f2
	ctx.f13.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f0.f64, ctx.f2.f64)));
	// stfs f13,324(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 324, temp.u32);
	// lvlx v9,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fmadds f0,f11,f0,f1
	ctx.f0.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f0.f64, ctx.f1.f64)));
	// stfs f0,340(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 340, temp.u32);
	// vspltw v9,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// lvlx v8,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v8,v8,0
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), 0xFF));
	// stfs f31,404(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 404, temp.u32);
	// stfs f30,208(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 208, temp.u32);
	// vmulfp128 v9,v126,v9
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v9.f32)));
	// stfs f30,388(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 388, temp.u32);
	// stfs f30,396(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 396, temp.u32);
	// vmulfp128 v13,v13,v8
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32)));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v7,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v7,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// lvlx v6,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v6,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// vrlimi128 v12,v10,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 78), 3));
	// vaddfp128 v10,v127,v9
	simde_mm_store_ps(ctx.v10.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vaddfp v9,v0,v13
	simde_mm_store_ps(ctx.v9.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsubfp v13,v10,v9
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vrlimi128 v13,v12,1,0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 228), 1));
	// vcmpbfp. v2,v13,v12
	simde_mm_store_ps(vTemp.f32, simde_mm_andnot_ps(simde_mm_cmple_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	simde_mm_store_ps(ctx.v2.f32, simde_mm_andnot_ps(simde_mm_cmpge_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_xor_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000))))), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x40000000)))));
	simde_mm_store_ps(ctx.v2.f32, simde_mm_or_ps(simde_mm_load_ps(vTemp.f32), simde_mm_load_ps(ctx.v2.f32)));
	ctx.cr6.SetFromMask(simde_mm_castsi128_ps(simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v2.f32), simde_mm_slli_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.f32), 1))), 0xF);
	ctx.cr6.lt = 0;
	// mfocrf r11,2
	ctx.r11.u64 = (ctx.cr6.lt << 7) | (ctx.cr6.gt << 6) | (ctx.cr6.eq << 5) | (ctx.cr6.so << 4);
	// rlwinm r3,r11,0,26,26
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x20;
	// stw r11,1520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1520, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r3,32
	ctx.cr6.Compare<u32>(ctx.r3.u32, 32, ctx.xer);
	// beq cr6,0x8255456c
	if (ctx.cr6.eq) goto loc_8255456C;
	// li r11,0
	ctx.r11.s64 = 0;
loc_8255456C:
	// clrlwi r10,r11,24
	ctx.r10.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8255457c
	if (ctx.cr6.eq) goto loc_8255457C;
	// vor v10,v9,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_load_si128((simde__m128i*)ctx.v9.u8));
loc_8255457C:
	// addi r7,r1,1584
	ctx.r7.s64 = ctx.r1.s64 + 1584;
	// addi r6,r1,1280
	ctx.r6.s64 = ctx.r1.s64 + 1280;
	// addi r11,r1,944
	ctx.r11.s64 = ctx.r1.s64 + 944;
	// addi r9,r1,1904
	ctx.r9.s64 = ctx.r1.s64 + 1904;
	// addi r8,r1,1680
	ctx.r8.s64 = ctx.r1.s64 + 1680;
	// addi r5,r1,944
	ctx.r5.s64 = ctx.r1.s64 + 944;
	// stvx v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1584
	ctx.r4.s64 = ctx.r1.s64 + 1584;
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,1280
	ctx.r3.s64 = ctx.r1.s64 + 1280;
	// stvx v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v11,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82771d60
	ctx.lr = 0x825545B4;
	sub_82771D60(ctx, base);
	// addi r10,r1,944
	ctx.r10.s64 = ctx.r1.s64 + 944;
	// vor128 v121,v1,v1
	simde_mm_store_si128((simde__m128i*)ctx.v121.u8, simde_mm_load_si128((simde__m128i*)ctx.v1.u8));
	// vcsxwfp128 v6,v123,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r8,r1,1152
	ctx.r8.s64 = ctx.r1.s64 + 1152;
	// addi r7,r1,1184
	ctx.r7.s64 = ctx.r1.s64 + 1184;
	// vcsxwfp128 v12,v123,1
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r4,r1,576
	ctx.r4.s64 = ctx.r1.s64 + 576;
	// stfs f31,392(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 392, temp.u32);
	// addi r6,r1,2032
	ctx.r6.s64 = ctx.r1.s64 + 2032;
	// stfs f31,224(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 224, temp.u32);
	// lvx128 v31,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v31.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,1712
	ctx.r5.s64 = ctx.r1.s64 + 1712;
	// vsubfp128 v13,v121,v31
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v121.f32), simde_mm_load_ps(ctx.v31.f32)));
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v5,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// vsubfp v8,v5,v0
	simde_mm_store_ps(ctx.v8.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r9,r1,2080
	ctx.r9.s64 = ctx.r1.s64 + 2080;
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,608
	ctx.r6.s64 = ctx.r1.s64 + 608;
	// stvx v5,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,640
	ctx.r5.s64 = ctx.r1.s64 + 640;
	// addi r8,r1,1936
	ctx.r8.s64 = ctx.r1.s64 + 1936;
	// addi r3,r1,784
	ctx.r3.s64 = ctx.r1.s64 + 784;
	// addi r11,r1,232
	ctx.r11.s64 = ctx.r1.s64 + 232;
	// stvx128 v121,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v121.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,224
	ctx.r10.s64 = ctx.r1.s64 + 224;
	// addi r9,r1,392
	ctx.r9.s64 = ctx.r1.s64 + 392;
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v13,v13,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vmsum3fp128 v11,v8,v8
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v8.f32), 0xEF));
	// vrsqrtefp v10,v13
	simde_mm_store_ps(ctx.v10.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v13.f32))));
	// vmulfp128 v4,v13,v6
	simde_mm_store_ps(ctx.v4.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v6.f32)));
	// vcmpeqfp128 v7,v13,v124
	simde_mm_store_ps(ctx.v7.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v124.f32)));
	// vrsqrtefp v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v11.f32))));
	// vmulfp128 v3,v11,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vmulfp128 v2,v10,v10
	simde_mm_store_ps(ctx.v2.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vnmsubfp v6,v4,v2,v6
	simde_mm_store_ps(ctx.v6.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v2.f32)), simde_mm_load_ps(ctx.v6.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v10,v10,v6,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v6.f32)), simde_mm_load_ps(ctx.v10.f32)));
	// vslw128 v6,v125,v125
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_sllv_epi32(a, shift));
	}
	// vmulfp128 v10,v13,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vsel v7,v10,v13,v7
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)ctx.v10.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8))));
	// vsubfp128 v10,v0,v127
	simde_mm_store_ps(ctx.v10.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vcmpeqfp128 v13,v11,v124
	simde_mm_store_ps(ctx.v13.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v124.f32)));
	// stvx v7,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v7,v9,v9
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v9.f32)));
	// addi r4,r1,672
	ctx.r4.s64 = ctx.r1.s64 + 672;
	// stvx v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v30,v10,v126
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v126.f32), 0xEF));
	// vxor v10,v10,v6
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_xor_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v6.u8)));
	// vnmsubfp v12,v3,v7,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v7.f32)), simde_mm_load_ps(ctx.v12.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// stvx v30,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v12,v9,v12,v9
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_load_ps(ctx.v9.f32)));
	// vmulfp128 v12,v8,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vsel v13,v12,v11,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8))));
	// lfs f27,576(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 576);
	ctx.f27.f64 = f64(temp.f32);
	// vmsum3fp128 v29,v10,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vmsum3fp128 v28,v126,v13
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// stvx v29,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v28,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v28.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,608(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 608);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,784(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 784, temp.u32);
	// lfs f13,640(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 640);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,232(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 232, temp.u32);
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lfs f13,672(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 672);
	ctx.f13.f64 = f64(temp.f32);
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fnmsubs f0,f13,f13,f29
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f13.f64, ctx.f13.f64, -ctx.f29.f64)));
	// lvlx v9,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v10,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// vrlimi128 v11,v9,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// stvx v12,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// bne cr6,0x82554730
	if (!ctx.cr6.eq) goto loc_82554730;
	// vsubfp128 v0,v127,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r11,r1,704
	ctx.r11.s64 = ctx.r1.s64 + 704;
	// addi r10,r1,736
	ctx.r10.s64 = ctx.r1.s64 + 736;
	// vmsum3fp128 v27,v0,v13
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vmsum3fp128 v26,v0,v0
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stvx v27,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v27.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v26,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v26.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,704(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 704);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f12,736(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 736);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f0,1308(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 1308, temp.u32);
	// fnmsubs f1,f0,f0,f12
	ctx.f1.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f0.f64, -ctx.f12.f64)));
	// bl 0x82a00128
	ctx.lr = 0x82554718;
	sub_82A00128(ctx, base);
	// addi r9,r1,1184
	ctx.r9.s64 = ctx.r1.s64 + 1184;
	// addi r8,r1,1152
	ctx.r8.s64 = ctx.r1.s64 + 1152;
	// vor128 v11,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// lvx128 v5,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x825547f4
	goto loc_825547F4;
loc_82554730:
	// fdivs f0,f29,f0
	ctx.f0.f64 = f64(f32(ctx.f29.f64 / ctx.f0.f64));
	// lfs f11,116(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f12,112(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f12.f64 = f64(temp.f32);
	// addi r7,r1,400
	ctx.r7.s64 = ctx.r1.s64 + 400;
	// addi r6,r1,240
	ctx.r6.s64 = ctx.r1.s64 + 240;
	// addi r11,r1,656
	ctx.r11.s64 = ctx.r1.s64 + 656;
	// addi r5,r1,256
	ctx.r5.s64 = ctx.r1.s64 + 256;
	// addi r4,r1,408
	ctx.r4.s64 = ctx.r1.s64 + 408;
	// addi r3,r1,248
	ctx.r3.s64 = ctx.r1.s64 + 248;
	// fmuls f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// fmuls f10,f11,f13
	ctx.f10.f64 = f64(f32(ctx.f11.f64 * ctx.f13.f64));
	// fmuls f9,f12,f13
	ctx.f9.f64 = f64(f32(ctx.f12.f64 * ctx.f13.f64));
	// fmadds f13,f12,f0,f10
	ctx.f13.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f0.f64, ctx.f10.f64)));
	// stfs f13,400(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 400, temp.u32);
	// lvlx v10,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fmadds f0,f11,f0,f9
	ctx.f0.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f0.f64, ctx.f9.f64)));
	// stfs f0,240(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 240, temp.u32);
	// vspltw v10,v10,0
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0xFF));
	// lvlx v9,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v9,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// stfs f31,656(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 656, temp.u32);
	// stfs f30,248(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 248, temp.u32);
	// vmulfp128 v10,v126,v10
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v10.f32)));
	// stfs f30,408(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 408, temp.u32);
	// stfs f30,256(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 256, temp.u32);
	// vmulfp128 v13,v13,v9
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32)));
	// lvlx v7,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v8,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// vaddfp128 v11,v127,v10
	simde_mm_store_ps(ctx.v11.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vaddfp v10,v0,v13
	simde_mm_store_ps(ctx.v10.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsubfp v13,v11,v10
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vrlimi128 v13,v12,1,0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 228), 1));
	// vcmpbfp. v25,v13,v12
	simde_mm_store_ps(vTemp.f32, simde_mm_andnot_ps(simde_mm_cmple_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	simde_mm_store_ps(ctx.v25.f32, simde_mm_andnot_ps(simde_mm_cmpge_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_xor_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000))))), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x40000000)))));
	simde_mm_store_ps(ctx.v25.f32, simde_mm_or_ps(simde_mm_load_ps(vTemp.f32), simde_mm_load_ps(ctx.v25.f32)));
	ctx.cr6.SetFromMask(simde_mm_castsi128_ps(simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v25.f32), simde_mm_slli_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.f32), 1))), 0xF);
	ctx.cr6.lt = 0;
	// mfocrf r11,2
	ctx.r11.u64 = (ctx.cr6.lt << 7) | (ctx.cr6.gt << 6) | (ctx.cr6.eq << 5) | (ctx.cr6.so << 4);
	// rlwinm r10,r11,0,26,26
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x20;
	// stw r11,1456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1456, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r10,32
	ctx.cr6.Compare<u32>(ctx.r10.u32, 32, ctx.xer);
	// beq cr6,0x825547e4
	if (ctx.cr6.eq) goto loc_825547E4;
	// li r11,0
	ctx.r11.s64 = 0;
loc_825547E4:
	// clrlwi r8,r11,24
	ctx.r8.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x825547f4
	if (ctx.cr6.eq) goto loc_825547F4;
	// vor v11,v10,v10
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v10.u8));
loc_825547F4:
	// addi r11,r1,1568
	ctx.r11.s64 = ctx.r1.s64 + 1568;
	// addi r10,r1,1248
	ctx.r10.s64 = ctx.r1.s64 + 1248;
	// addi r9,r1,960
	ctx.r9.s64 = ctx.r1.s64 + 960;
	// addi r7,r1,1744
	ctx.r7.s64 = ctx.r1.s64 + 1744;
	// addi r6,r1,2128
	ctx.r6.s64 = ctx.r1.s64 + 2128;
	// addi r5,r1,960
	ctx.r5.s64 = ctx.r1.s64 + 960;
	// stvx v5,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1568
	ctx.r4.s64 = ctx.r1.s64 + 1568;
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,1248
	ctx.r3.s64 = ctx.r1.s64 + 1248;
	// stvx v11,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v5,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82771d60
	ctx.lr = 0x8255482C;
	sub_82771D60(ctx, base);
	// addi r8,r1,960
	ctx.r8.s64 = ctx.r1.s64 + 960;
	// vor128 v122,v1,v1
	simde_mm_store_si128((simde__m128i*)ctx.v122.u8, simde_mm_load_si128((simde__m128i*)ctx.v1.u8));
	// vcsxwfp128 v6,v123,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r6,r1,1168
	ctx.r6.s64 = ctx.r1.s64 + 1168;
	// addi r5,r1,1184
	ctx.r5.s64 = ctx.r1.s64 + 1184;
	// vcsxwfp128 v12,v123,1
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r11,r1,768
	ctx.r11.s64 = ctx.r1.s64 + 768;
	// stfs f31,912(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 912, temp.u32);
	// addi r4,r1,1776
	ctx.r4.s64 = ctx.r1.s64 + 1776;
	// stfs f31,264(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 264, temp.u32);
	// lvx128 v24,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v24.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,1968
	ctx.r3.s64 = ctx.r1.s64 + 1968;
	// vsubfp128 v0,v122,v24
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v122.f32), simde_mm_load_ps(ctx.v24.f32)));
	// lvx128 v13,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v5,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,128
	ctx.r5.s64 = ctx.r1.s64 + 128;
	// vsubfp v8,v5,v13
	simde_mm_store_ps(ctx.v8.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v13.f32)));
	// addi r7,r1,2096
	ctx.r7.s64 = ctx.r1.s64 + 2096;
	// stvx v13,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,800
	ctx.r4.s64 = ctx.r1.s64 + 800;
	// stvx v5,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,832
	ctx.r3.s64 = ctx.r1.s64 + 832;
	// addi r6,r1,1808
	ctx.r6.s64 = ctx.r1.s64 + 1808;
	// addi r10,r1,432
	ctx.r10.s64 = ctx.r1.s64 + 432;
	// addi r9,r1,272
	ctx.r9.s64 = ctx.r1.s64 + 272;
	// stvx128 v122,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v122.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,264
	ctx.r8.s64 = ctx.r1.s64 + 264;
	// addi r7,r1,912
	ctx.r7.s64 = ctx.r1.s64 + 912;
	// stvx v13,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v0,v0,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// vmsum3fp128 v11,v8,v8
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v8.f32), 0xEF));
	// vrsqrtefp v10,v0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v4,v0,v6
	simde_mm_store_ps(ctx.v4.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v6.f32)));
	// vcmpeqfp128 v7,v0,v124
	simde_mm_store_ps(ctx.v7.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v124.f32)));
	// vrsqrtefp v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v11.f32))));
	// vmulfp128 v3,v11,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vmulfp128 v2,v10,v10
	simde_mm_store_ps(ctx.v2.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vnmsubfp v6,v4,v2,v6
	simde_mm_store_ps(ctx.v6.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v2.f32)), simde_mm_load_ps(ctx.v6.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v10,v10,v6,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v6.f32)), simde_mm_load_ps(ctx.v10.f32)));
	// vslw128 v6,v125,v125
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_sllv_epi32(a, shift));
	}
	// vmulfp128 v10,v0,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vsel v7,v10,v0,v7
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)ctx.v10.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// vsubfp128 v10,v13,v127
	simde_mm_store_ps(ctx.v10.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vcmpeqfp128 v0,v11,v124
	simde_mm_store_ps(ctx.v0.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v124.f32)));
	// stvx v7,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v7,v9,v9
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v9.f32)));
	// addi r11,r1,864
	ctx.r11.s64 = ctx.r1.s64 + 864;
	// stvx v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v23,v10,v126
	simde_mm_store_ps(ctx.v23.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v126.f32), 0xEF));
	// vxor v10,v10,v6
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_xor_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v6.u8)));
	// vnmsubfp v12,v3,v7,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v7.f32)), simde_mm_load_ps(ctx.v12.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// stvx v23,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v23.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v12,v9,v12,v9
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_load_ps(ctx.v9.f32)));
	// vmulfp128 v12,v8,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vsel v0,v12,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8))));
	// lfs f28,768(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 768);
	ctx.f28.f64 = f64(temp.f32);
	// vmsum3fp128 v22,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v22.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// vmsum3fp128 v21,v126,v0
	simde_mm_store_ps(ctx.v21.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stvx v22,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v22.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v21,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v21.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f8,800(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 800);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f8,432(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 432, temp.u32);
	// lfs f7,832(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 832);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,272(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 272, temp.u32);
	// lvlx v12,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lfs f13,864(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 864);
	ctx.f13.f64 = f64(temp.f32);
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fnmsubs f0,f13,f13,f29
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f13.f64, ctx.f13.f64, -ctx.f29.f64)));
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v10,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// vrlimi128 v11,v9,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// stvx v12,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// bne cr6,0x825549a8
	if (!ctx.cr6.eq) goto loc_825549A8;
	// vsubfp128 v13,v127,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v13.f32)));
	// addi r9,r1,896
	ctx.r9.s64 = ctx.r1.s64 + 896;
	// addi r8,r1,928
	ctx.r8.s64 = ctx.r1.s64 + 928;
	// vmsum3fp128 v20,v13,v0
	simde_mm_store_ps(ctx.v20.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// vmsum3fp128 v19,v13,v13
	simde_mm_store_ps(ctx.v19.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// stvx v20,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v20.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v19,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v19.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,896(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 896);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f6,928(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 928);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f0,1328(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 1328, temp.u32);
	// fnmsubs f1,f0,f0,f6
	ctx.f1.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f0.f64, -ctx.f6.f64)));
	// bl 0x82a00128
	ctx.lr = 0x82554990;
	sub_82A00128(ctx, base);
	// addi r7,r1,1184
	ctx.r7.s64 = ctx.r1.s64 + 1184;
	// addi r6,r1,1168
	ctx.r6.s64 = ctx.r1.s64 + 1168;
	// vor128 v11,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// lvx128 v5,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82554a70
	goto loc_82554A70;
loc_825549A8:
	// fdivs f0,f29,f0
	ctx.f0.f64 = f64(f32(ctx.f29.f64 / ctx.f0.f64));
	// lfs f11,132(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 132);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f12,128(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	ctx.f12.f64 = f64(temp.f32);
	// addi r5,r1,688
	ctx.r5.s64 = ctx.r1.s64 + 688;
	// addi r4,r1,280
	ctx.r4.s64 = ctx.r1.s64 + 280;
	// addi r11,r1,816
	ctx.r11.s64 = ctx.r1.s64 + 816;
	// addi r3,r1,296
	ctx.r3.s64 = ctx.r1.s64 + 296;
	// addi r10,r1,288
	ctx.r10.s64 = ctx.r1.s64 + 288;
	// addi r9,r1,464
	ctx.r9.s64 = ctx.r1.s64 + 464;
	// fmuls f13,f0,f13
	ctx.f13.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// fmuls f5,f11,f13
	ctx.f5.f64 = f64(f32(ctx.f11.f64 * ctx.f13.f64));
	// fmuls f4,f12,f13
	ctx.f4.f64 = f64(f32(ctx.f12.f64 * ctx.f13.f64));
	// fmadds f13,f12,f0,f5
	ctx.f13.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f0.f64, ctx.f5.f64)));
	// stfs f13,688(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 688, temp.u32);
	// lvlx v10,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fmadds f0,f11,f0,f4
	ctx.f0.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f0.f64, ctx.f4.f64)));
	// stfs f0,280(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 280, temp.u32);
	// vspltw v10,v10,0
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0xFF));
	// lvlx v9,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v9,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// stfs f31,464(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 464, temp.u32);
	// stfs f30,288(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 288, temp.u32);
	// vmulfp128 v10,v126,v10
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v10.f32)));
	// stfs f30,816(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 816, temp.u32);
	// stfs f30,296(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 296, temp.u32);
	// vmulfp128 v9,v0,v9
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32)));
	// lvlx v8,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// vaddfp128 v0,v127,v10
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vaddfp v10,v13,v9
	simde_mm_store_ps(ctx.v10.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vor v11,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vsubfp v0,v0,v10
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vrlimi128 v0,v12,1,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 228), 1));
	// vcmpbfp. v18,v0,v12
	simde_mm_store_ps(vTemp.f32, simde_mm_andnot_ps(simde_mm_cmple_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	simde_mm_store_ps(ctx.v18.f32, simde_mm_andnot_ps(simde_mm_cmpge_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_xor_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000))))), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x40000000)))));
	simde_mm_store_ps(ctx.v18.f32, simde_mm_or_ps(simde_mm_load_ps(vTemp.f32), simde_mm_load_ps(ctx.v18.f32)));
	ctx.cr6.SetFromMask(simde_mm_castsi128_ps(simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v18.f32), simde_mm_slli_epi32(simde_mm_load_si128((simde__m128i*)ctx.v18.f32), 1))), 0xF);
	ctx.cr6.lt = 0;
	// mfocrf r11,2
	ctx.r11.u64 = (ctx.cr6.lt << 7) | (ctx.cr6.gt << 6) | (ctx.cr6.eq << 5) | (ctx.cr6.so << 4);
	// rlwinm r8,r11,0,26,26
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x20;
	// stw r11,1488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1488, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r8,32
	ctx.cr6.Compare<u32>(ctx.r8.u32, 32, ctx.xer);
	// beq cr6,0x82554a60
	if (ctx.cr6.eq) goto loc_82554A60;
	// li r11,0
	ctx.r11.s64 = 0;
loc_82554A60:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82554a70
	if (ctx.cr6.eq) goto loc_82554A70;
	// vor v11,v10,v10
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v10.u8));
loc_82554A70:
	// addi r4,r1,2064
	ctx.r4.s64 = ctx.r1.s64 + 2064;
	// addi r3,r1,1840
	ctx.r3.s64 = ctx.r1.s64 + 1840;
	// addi r11,r1,1312
	ctx.r11.s64 = ctx.r1.s64 + 1312;
	// addi r10,r1,1344
	ctx.r10.s64 = ctx.r1.s64 + 1344;
	// addi r9,r1,976
	ctx.r9.s64 = ctx.r1.s64 + 976;
	// stvx v5,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,976
	ctx.r5.s64 = ctx.r1.s64 + 976;
	// stvx v13,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1312
	ctx.r4.s64 = ctx.r1.s64 + 1312;
	// addi r3,r1,1344
	ctx.r3.s64 = ctx.r1.s64 + 1344;
	// stvx v5,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v11,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82771d60
	ctx.lr = 0x82554AA8;
	sub_82771D60(ctx, base);
	// addi r8,r1,976
	ctx.r8.s64 = ctx.r1.s64 + 976;
	// vcsxwfp128 v11,v123,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v11.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r6,r1,160
	ctx.r6.s64 = ctx.r1.s64 + 160;
	// fcmpu cr6,f27,f28
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.cr6.Compare(ctx.f27.f64, ctx.f28.f64);
	// addi r7,r1,2112
	ctx.r7.s64 = ctx.r1.s64 + 2112;
	// lvx128 v17,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v17.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v0,v1,v17
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v1.f32), simde_mm_load_ps(ctx.v17.f32)));
	// stvx v1,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v0,v0,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v10,v0,v11
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vcmpeqfp128 v12,v0,v124
	simde_mm_store_ps(ctx.v12.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v124.f32)));
	// vmulfp128 v9,v13,v13
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v11,v10,v9,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v11.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v13,v13,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v13,v0,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v12,v13,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v12,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,160(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 160);
	ctx.f0.f64 = f64(temp.f32);
	// bge cr6,0x82554b1c
	if (!ctx.cr6.lt) goto loc_82554B1C;
	// fcmpu cr6,f27,f0
	ctx.cr6.Compare(ctx.f27.f64, ctx.f0.f64);
	// bge cr6,0x82554b10
	if (!ctx.cr6.lt) goto loc_82554B10;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// fmr f0,f27
	ctx.f0.f64 = ctx.f27.f64;
	// stvx128 v121,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v121.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82554b3c
	goto loc_82554B3C;
loc_82554B10:
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// stvx v1,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82554b3c
	goto loc_82554B3C;
loc_82554B1C:
	// fcmpu cr6,f28,f0
	ctx.cr6.Compare(ctx.f28.f64, ctx.f0.f64);
	// bge cr6,0x82554b34
	if (!ctx.cr6.lt) goto loc_82554B34;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
	// stvx128 v122,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v122.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82554b3c
	goto loc_82554B3C;
loc_82554B34:
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// stvx v1,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82554B3C:
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// beq cr6,0x82554d8c
	if (ctx.cr6.eq) goto loc_82554D8C;
	// fcmpu cr6,f26,f0
	ctx.cr6.Compare(ctx.f26.f64, ctx.f0.f64);
	// blt cr6,0x82554bbc
	if (ctx.cr6.lt) goto loc_82554BBC;
	// bso cr6,0x82554bbc
	if (ctx.cr6.so) goto loc_82554BBC;
	// lwz r10,12(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 12);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// blt cr6,0x82554b68
	if (ctx.cr6.lt) goto loc_82554B68;
	// lfs f3,12(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 12);
	ctx.f3.f64 = f64(temp.f32);
	// fcmpu cr6,f3,f0
	ctx.cr6.Compare(ctx.f3.f64, ctx.f0.f64);
	// ble cr6,0x82554b84
	if (!ctx.cr6.gt) goto loc_82554B84;
loc_82554B68:
	// stw r29,12(r28)
	REX_STORE_U32(ctx.r28.u32 + 12, ctx.r29.u32);
	// addi r9,r27,48
	ctx.r9.s64 = ctx.r27.s64 + 48;
	// stw r30,12(r25)
	REX_STORE_U32(ctx.r25.u32 + 12, ctx.r30.u32);
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// lvx128 v16,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v16.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v16,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v16.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,12(r26)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r26.u32 + 12, temp.u32);
loc_82554B84:
	// lwz r7,0(r28)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// blt cr6,0x82554ba0
	if (ctx.cr6.lt) goto loc_82554BA0;
	// lfs f2,4(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 4);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,100(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	ctx.f1.f64 = f64(temp.f32);
	// fcmpu cr6,f2,f1
	ctx.cr6.Compare(ctx.f2.f64, ctx.f1.f64);
	// bge cr6,0x82554bb8
	if (!ctx.cr6.lt) goto loc_82554BB8;
loc_82554BA0:
	// stw r29,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r29.u32);
	// stw r30,0(r25)
	REX_STORE_U32(ctx.r25.u32 + 0, ctx.r30.u32);
	// addi r6,r1,96
	ctx.r6.s64 = ctx.r1.s64 + 96;
	// lvx128 v15,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v15.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v15,r0,r27
	ea = (ctx.r27.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v15.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,0(r26)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r26.u32 + 0, temp.u32);
loc_82554BB8:
	// addi r24,r24,1
	ctx.r24.s64 = ctx.r24.s64 + 1;
loc_82554BBC:
	// lwz r5,44(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// cmpw cr6,r29,r5
	ctx.cr6.Compare<i32>(ctx.r29.s32, ctx.r5.s32, ctx.xer);
	// blt cr6,0x82554210
	if (ctx.cr6.lt) goto loc_82554210;
loc_82554BCC:
	// lwz r10,96(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 96);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82555610
	if (ctx.cr6.eq) goto loc_82555610;
	// lwz r9,104(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x82555610
	if (ctx.cr6.eq) goto loc_82555610;
	// lwz r8,100(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 100);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x82555610
	if (ctx.cr6.eq) goto loc_82555610;
	// lwz r7,108(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 108);
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// beq cr6,0x82555610
	if (ctx.cr6.eq) goto loc_82555610;
	// rotlwi r6,r7,0
	ctx.r6.u64 = __builtin_rotateleft32(ctx.r7.u32, 0);
	// li r29,0
	ctx.r29.s64 = 0;
	// cmpwi cr6,r6,0
	ctx.cr6.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// ble cr6,0x82555610
	if (!ctx.cr6.gt) goto loc_82555610;
	// vaddfp128 v120,v127,v126
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v120.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v126.f32)));
	// vspltisw v0,13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0xD)));
	// vspltisw v13,-6
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_set1_epi32(int(0xFFFFFFFA)));
	// vspltisw128 v119,-9
	simde_mm_store_si128((simde__m128i*)ctx.v119.u32, simde_mm_set1_epi32(int(0xFFFFFFF7)));
	// vspltisw128 v125,-1
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_set1_epi32(int(0xFFFFFFFF)));
	// vspltisw128 v124,0
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_set1_epi32(int(0x0)));
	// vspltisw128 v123,1
	simde_mm_store_si128((simde__m128i*)ctx.v123.u32, simde_mm_set1_epi32(int(0x1)));
	// vslw128 v118,v0,v13
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v0.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v13.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v118.u8, simde_mm_sllv_epi32(a, shift));
	}
	// vsubfp128 v117,v120,v127
	simde_mm_store_ps(ctx.v117.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v120.f32), simde_mm_load_ps(ctx.v127.f32)));
loc_82554C30:
	// lwz r10,100(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 100);
	// rlwinm r11,r29,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 3) & 0xFFFFFFF8;
	// addi r6,r1,192
	ctx.r6.s64 = ctx.r1.s64 + 192;
	// add r30,r11,r10
	ctx.r30.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,96(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 96);
	// addi r4,r1,176
	ctx.r4.s64 = ctx.r1.s64 + 176;
	// addi r3,r1,1040
	ctx.r3.s64 = ctx.r1.s64 + 1040;
	// lhz r5,0(r30)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r30.u32 + 0);
	// rotlwi r11,r5,4
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r5.u32, 4);
	// addi r5,r1,368
	ctx.r5.s64 = ctx.r1.s64 + 368;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lfs f0,0(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,176(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, temp.u32);
	// lfs f13,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,180(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// lfs f12,8(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,184(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, temp.u32);
	// lhz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// lwz r10,96(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 96);
	// rotlwi r11,r11,4
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 4);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lfs f11,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,368(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 368, temp.u32);
	// lfs f10,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f10,372(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 372, temp.u32);
	// lfs f9,8(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f9.f64 = f64(temp.f32);
	// stfs f9,376(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 376, temp.u32);
	// lhz r9,4(r30)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// lwz r10,96(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 96);
	// rotlwi r11,r9,4
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r9.u32, 4);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lfs f8,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f8,192(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 192, temp.u32);
	// lfs f7,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,196(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, temp.u32);
	// lfs f6,8(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f6,200(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 200, temp.u32);
	// bl 0x82550880
	ctx.lr = 0x82554CC8;
	sub_82550880(ctx, base);
	// addi r8,r1,1200
	ctx.r8.s64 = ctx.r1.s64 + 1200;
	// vupkd3d128 v11,v124,4
	vTemp.s32[3] = ctx.v124.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v124.s16[1];
	vTemp.s32[2] = ctx.v124.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v124.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v11 = vTemp;
	// addi r7,r1,1152
	ctx.r7.s64 = ctx.r1.s64 + 1152;
	// vslw128 v6,v125,v119
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v119.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_sllv_epi32(a, shift));
	}
	// addi r5,r1,1872
	ctx.r5.s64 = ctx.r1.s64 + 1872;
	// addi r6,r1,2000
	ctx.r6.s64 = ctx.r1.s64 + 2000;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// lvx128 v12,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v13,v0,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32), 0xEF));
	// stvx v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vslw128 v0,v125,v125
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_sllv_epi32(a, shift));
	}
	// stvx v12,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vxor v13,v13,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_xor_si128(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// vspltw v0,v11,3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), 0x0));
	// vrlimi128 v13,v12,14,0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 228), 14));
	// vor v8,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vor v10,v13,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_load_si128((simde__m128i*)ctx.v13.u8));
	// vor v13,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vrlimi128 v0,v127,14,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v127.f32), 228), 14));
	// vmsum3fp128 v11,v10,v120
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v120.f32), 0xEF));
	// vmsum3fp128 v12,v10,v127
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v127.f32), 0xEF));
	// vmsum4fp128 v10,v10,v0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vsrw128 v0,v6,v123
	ctx.v0.u32[0] = ctx.v6.u32[0] >> (ctx.v123.u8[0] & 0x1F);
	ctx.v0.u32[1] = ctx.v6.u32[1] >> (ctx.v123.u8[4] & 0x1F);
	ctx.v0.u32[2] = ctx.v6.u32[2] >> (ctx.v123.u8[8] & 0x1F);
	ctx.v0.u32[3] = ctx.v6.u32[3] >> (ctx.v123.u8[12] & 0x1F);
	// vsubfp v12,v12,v11
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vrefp v11,v12
	simde_mm_store_ps(ctx.v11.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_load_ps(ctx.v12.f32)));
	// vcmpbfp128 v7,v12,v118
	simde_mm_store_ps(vTemp.f32, simde_mm_andnot_ps(simde_mm_cmple_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v118.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	simde_mm_store_ps(ctx.v7.f32, simde_mm_andnot_ps(simde_mm_cmpge_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_xor_ps(simde_mm_load_ps(ctx.v118.f32), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000))))), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x40000000)))));
	simde_mm_store_ps(ctx.v7.f32, simde_mm_or_ps(simde_mm_load_ps(vTemp.f32), simde_mm_load_ps(ctx.v7.f32)));
	// vnmsubfp v13,v12,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v13.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v13,v11,v13,v11
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v11.f32)));
	// vnmsubfp v8,v12,v13,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v8.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vcmpequw128 v12,v7,v124
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_cmpeq_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// vcmpeqfp v9,v13,v13
	simde_mm_store_ps(ctx.v9.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v13,v13,v8,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v9,v11,v13,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8))));
	// vmulfp128 v13,v10,v9
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vmaddcfp128 v13,v117,v13,v127
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v117.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v127.f32)));
	// vsel v12,v13,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// vpermwi128 v0,v12,24
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0xE7));
	// stvx v12,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vcmpeqfp128. v63,v0,v0
	simde_mm_store_ps(ctx.v63.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32)));
	ctx.cr6.SetFromMask(simde_mm_load_ps(ctx.v63.f32), 0xF);
	// mfocrf r11,2
	ctx.r11.u64 = (ctx.cr6.lt << 7) | (ctx.cr6.gt << 6) | (ctx.cr6.eq << 5) | (ctx.cr6.so << 4);
	// stw r11,1392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1392, ctx.r11.u32);
	// rlwinm r3,r11,0,24,24
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80;
	// cmplwi cr6,r3,128
	ctx.cr6.Compare<u32>(ctx.r3.u32, 128, ctx.xer);
	// beq cr6,0x82554db0
	if (ctx.cr6.eq) goto loc_82554DB0;
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// fmr f0,f25
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.f0.f64 = ctx.f25.f64;
	// stvx128 v127,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82555580
	goto loc_82555580;
loc_82554D8C:
	// stw r29,12(r28)
	REX_STORE_U32(ctx.r28.u32 + 12, ctx.r29.u32);
	// addi r4,r27,48
	ctx.r4.s64 = ctx.r27.s64 + 48;
	// stw r30,12(r25)
	REX_STORE_U32(ctx.r25.u32 + 12, ctx.r30.u32);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// li r3,1
	ctx.r3.s64 = 1;
	// lvx128 v14,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v14.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v14,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v14.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f31,12(r26)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r26.u32 + 12, temp.u32);
	// b 0x82555614
	goto loc_82555614;
loc_82554DB0:
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// addi r3,r1,1040
	ctx.r3.s64 = ctx.r1.s64 + 1040;
	// bl 0x82549ff8
	ctx.lr = 0x82554DBC;
	sub_82549FF8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82554dcc
	if (ctx.cr6.eq) goto loc_82554DCC;
	// fmr f0,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f31.f64;
	// b 0x82555580
	goto loc_82555580;
loc_82554DCC:
	// addi r10,r1,1152
	ctx.r10.s64 = ctx.r1.s64 + 1152;
	// vslw128 v9,v125,v125
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_sllv_epi32(a, shift));
	}
	// addi r8,r1,1168
	ctx.r8.s64 = ctx.r1.s64 + 1168;
	// vcsxwfp128 v8,v123,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// stfs f31,312(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 312, temp.u32);
	// addi r5,r1,1616
	ctx.r5.s64 = ctx.r1.s64 + 1616;
	// stfs f31,496(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 496, temp.u32);
	// addi r4,r1,1632
	ctx.r4.s64 = ctx.r1.s64 + 1632;
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,928
	ctx.r10.s64 = ctx.r1.s64 + 928;
	// lvx128 v11,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp128 v12,v0,v127
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vsubfp v10,v11,v0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r8,r1,896
	ctx.r8.s64 = ctx.r1.s64 + 896;
	// addi r3,r1,1664
	ctx.r3.s64 = ctx.r1.s64 + 1664;
	// stvx v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,720
	ctx.r7.s64 = ctx.r1.s64 + 720;
	// stvx v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,496
	ctx.r6.s64 = ctx.r1.s64 + 496;
	// addi r9,r1,304
	ctx.r9.s64 = ctx.r1.s64 + 304;
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v12,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vxor v7,v12,v9
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_xor_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v9.u8)));
	// vmsum3fp128 v13,v10,v10
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v10.f32), 0xEF));
	// vmsum3fp128 v62,v12,v126
	simde_mm_store_ps(ctx.v62.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v126.f32), 0xEF));
	// stvx128 v62,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrsqrtefp v12,v13
	simde_mm_store_ps(ctx.v12.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v13.f32))));
	// vmulfp128 v6,v13,v8
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32)));
	// vcmpeqfp128 v9,v13,v124
	simde_mm_store_ps(ctx.v9.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v124.f32)));
	// vmulfp128 v5,v12,v12
	simde_mm_store_ps(ctx.v5.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vnmsubfp v8,v6,v5,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v5.f32)), simde_mm_load_ps(ctx.v8.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// addi r5,r1,128
	ctx.r5.s64 = ctx.r1.s64 + 128;
	// vmaddfp v12,v12,v8,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v12.f32)));
	// vmulfp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32)));
	// lfs f5,928(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 928);
	ctx.f5.f64 = f64(temp.f32);
	// stfs f5,304(r1)
	temp.f32 = f32(ctx.f5.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 304, temp.u32);
	// vsel v13,v12,v13,v9
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8))));
	// vmsum3fp128 v61,v7,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v61.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vmsum3fp128 v60,v126,v13
	simde_mm_store_ps(ctx.v60.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// stvx128 v61,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f4,896(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 896);
	ctx.f4.f64 = f64(temp.f32);
	// stfs f4,720(r1)
	temp.f32 = f32(ctx.f4.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 720, temp.u32);
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,312
	ctx.r7.s64 = ctx.r1.s64 + 312;
	// lvlx v10,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,864
	ctx.r6.s64 = ctx.r1.s64 + 864;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v9,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lvlx v8,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stvx128 v60,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v10,v8,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// vrlimi128 v12,v10,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 78), 3));
	// stvx v12,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f13,864(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 864);
	ctx.f13.f64 = f64(temp.f32);
	// fnmsubs f0,f13,f13,f29
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f13.f64, ctx.f13.f64, -ctx.f29.f64)));
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// bne cr6,0x82554efc
	if (!ctx.cr6.eq) goto loc_82554EFC;
	// vsubfp128 v0,v127,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r4,r1,832
	ctx.r4.s64 = ctx.r1.s64 + 832;
	// addi r3,r1,800
	ctx.r3.s64 = ctx.r1.s64 + 800;
	// vmsum3fp128 v59,v0,v13
	simde_mm_store_ps(ctx.v59.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vmsum3fp128 v58,v0,v0
	simde_mm_store_ps(ctx.v58.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stvx128 v59,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v58,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v58.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,832(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 832);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f3,800(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 800);
	ctx.f3.f64 = f64(temp.f32);
	// stfs f0,1556(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 1556, temp.u32);
	// fnmsubs f1,f0,f0,f3
	ctx.f1.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f0.f64, -ctx.f3.f64)));
	// bl 0x82a00128
	ctx.lr = 0x82554EE4;
	sub_82A00128(ctx, base);
	// addi r11,r1,1168
	ctx.r11.s64 = ctx.r1.s64 + 1168;
	// addi r10,r1,1152
	ctx.r10.s64 = ctx.r1.s64 + 1152;
	// vor128 v10,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// lvx128 v11,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82554fc0
	goto loc_82554FC0;
loc_82554EFC:
	// fdivs f0,f29,f0
	ctx.f0.f64 = f64(f32(ctx.f29.f64 / ctx.f0.f64));
	// lfs f11,132(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 132);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f12,128(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	ctx.f12.f64 = f64(temp.f32);
	// addi r9,r1,528
	ctx.r9.s64 = ctx.r1.s64 + 528;
	// addi r8,r1,320
	ctx.r8.s64 = ctx.r1.s64 + 320;
	// addi r7,r1,336
	ctx.r7.s64 = ctx.r1.s64 + 336;
	// addi r6,r1,560
	ctx.r6.s64 = ctx.r1.s64 + 560;
	// addi r5,r1,328
	ctx.r5.s64 = ctx.r1.s64 + 328;
	// addi r4,r1,880
	ctx.r4.s64 = ctx.r1.s64 + 880;
	// fmuls f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// fmuls f2,f11,f13
	ctx.f2.f64 = f64(f32(ctx.f11.f64 * ctx.f13.f64));
	// fmuls f1,f12,f13
	ctx.f1.f64 = f64(f32(ctx.f12.f64 * ctx.f13.f64));
	// fmadds f13,f12,f0,f2
	ctx.f13.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f0.f64, ctx.f2.f64)));
	// stfs f13,528(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 528, temp.u32);
	// lvlx v9,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fmadds f0,f11,f0,f1
	ctx.f0.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f0.f64, ctx.f1.f64)));
	// stfs f0,320(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 320, temp.u32);
	// vspltw v9,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// lvlx v8,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v8,v8,0
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), 0xFF));
	// stfs f31,880(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 880, temp.u32);
	// stfs f30,328(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 328, temp.u32);
	// vmulfp128 v9,v126,v9
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v9.f32)));
	// stfs f30,560(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 560, temp.u32);
	// stfs f30,336(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 336, temp.u32);
	// vmulfp128 v13,v13,v8
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32)));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v7,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v7,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// lvlx v6,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v6,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// vrlimi128 v12,v10,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 78), 3));
	// vaddfp128 v10,v127,v9
	simde_mm_store_ps(ctx.v10.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vaddfp v9,v0,v13
	simde_mm_store_ps(ctx.v9.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsubfp v13,v10,v9
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vrlimi128 v13,v12,1,0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 228), 1));
	// vcmpbfp128. v57,v13,v12
	simde_mm_store_ps(vTemp.f32, simde_mm_andnot_ps(simde_mm_cmple_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	simde_mm_store_ps(ctx.v57.f32, simde_mm_andnot_ps(simde_mm_cmpge_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_xor_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000))))), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x40000000)))));
	simde_mm_store_ps(ctx.v57.f32, simde_mm_or_ps(simde_mm_load_ps(vTemp.f32), simde_mm_load_ps(ctx.v57.f32)));
	ctx.cr6.SetFromMask(simde_mm_castsi128_ps(simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v57.f32), simde_mm_slli_epi32(simde_mm_load_si128((simde__m128i*)ctx.v57.f32), 1))), 0xF);
	ctx.cr6.lt = 0;
	// mfocrf r11,2
	ctx.r11.u64 = (ctx.cr6.lt << 7) | (ctx.cr6.gt << 6) | (ctx.cr6.eq << 5) | (ctx.cr6.so << 4);
	// rlwinm r3,r11,0,26,26
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x20;
	// stw r11,1360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1360, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r3,32
	ctx.cr6.Compare<u32>(ctx.r3.u32, 32, ctx.xer);
	// beq cr6,0x82554fb0
	if (ctx.cr6.eq) goto loc_82554FB0;
	// li r11,0
	ctx.r11.s64 = 0;
loc_82554FB0:
	// clrlwi r10,r11,24
	ctx.r10.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82554fc0
	if (ctx.cr6.eq) goto loc_82554FC0;
	// vor v10,v9,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_load_si128((simde__m128i*)ctx.v9.u8));
loc_82554FC0:
	// addi r7,r1,1376
	ctx.r7.s64 = ctx.r1.s64 + 1376;
	// addi r6,r1,1408
	ctx.r6.s64 = ctx.r1.s64 + 1408;
	// addi r11,r1,1024
	ctx.r11.s64 = ctx.r1.s64 + 1024;
	// addi r9,r1,1696
	ctx.r9.s64 = ctx.r1.s64 + 1696;
	// addi r8,r1,1728
	ctx.r8.s64 = ctx.r1.s64 + 1728;
	// addi r5,r1,1024
	ctx.r5.s64 = ctx.r1.s64 + 1024;
	// stvx v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1376
	ctx.r4.s64 = ctx.r1.s64 + 1376;
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,1408
	ctx.r3.s64 = ctx.r1.s64 + 1408;
	// stvx v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v11,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82771d60
	ctx.lr = 0x82554FF8;
	sub_82771D60(ctx, base);
	// addi r10,r1,1024
	ctx.r10.s64 = ctx.r1.s64 + 1024;
	// vor128 v121,v1,v1
	simde_mm_store_si128((simde__m128i*)ctx.v121.u8, simde_mm_load_si128((simde__m128i*)ctx.v1.u8));
	// vcsxwfp128 v6,v123,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r8,r1,1152
	ctx.r8.s64 = ctx.r1.s64 + 1152;
	// addi r7,r1,1184
	ctx.r7.s64 = ctx.r1.s64 + 1184;
	// vcsxwfp128 v12,v123,1
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r4,r1,768
	ctx.r4.s64 = ctx.r1.s64 + 768;
	// stfs f31,752(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 752, temp.u32);
	// addi r6,r1,1760
	ctx.r6.s64 = ctx.r1.s64 + 1760;
	// stfs f31,344(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 344, temp.u32);
	// lvx128 v56,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v56.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,1792
	ctx.r5.s64 = ctx.r1.s64 + 1792;
	// vsubfp128 v13,v121,v56
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v121.f32), simde_mm_load_ps(ctx.v56.f32)));
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v5,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// vsubfp v8,v5,v0
	simde_mm_store_ps(ctx.v8.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r9,r1,2144
	ctx.r9.s64 = ctx.r1.s64 + 2144;
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,736
	ctx.r6.s64 = ctx.r1.s64 + 736;
	// stvx v5,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,704
	ctx.r5.s64 = ctx.r1.s64 + 704;
	// addi r8,r1,1824
	ctx.r8.s64 = ctx.r1.s64 + 1824;
	// addi r3,r1,592
	ctx.r3.s64 = ctx.r1.s64 + 592;
	// addi r11,r1,352
	ctx.r11.s64 = ctx.r1.s64 + 352;
	// stvx128 v121,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v121.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,344
	ctx.r10.s64 = ctx.r1.s64 + 344;
	// addi r9,r1,752
	ctx.r9.s64 = ctx.r1.s64 + 752;
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v13,v13,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vmsum3fp128 v11,v8,v8
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v8.f32), 0xEF));
	// vrsqrtefp v10,v13
	simde_mm_store_ps(ctx.v10.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v13.f32))));
	// vmulfp128 v4,v13,v6
	simde_mm_store_ps(ctx.v4.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v6.f32)));
	// vcmpeqfp128 v7,v13,v124
	simde_mm_store_ps(ctx.v7.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v124.f32)));
	// vrsqrtefp v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v11.f32))));
	// vmulfp128 v3,v11,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vmulfp128 v2,v10,v10
	simde_mm_store_ps(ctx.v2.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vnmsubfp v6,v4,v2,v6
	simde_mm_store_ps(ctx.v6.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v2.f32)), simde_mm_load_ps(ctx.v6.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v10,v10,v6,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v6.f32)), simde_mm_load_ps(ctx.v10.f32)));
	// vslw128 v6,v125,v125
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_sllv_epi32(a, shift));
	}
	// vmulfp128 v10,v13,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vsel v7,v10,v13,v7
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)ctx.v10.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8))));
	// vsubfp128 v10,v0,v127
	simde_mm_store_ps(ctx.v10.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vcmpeqfp128 v13,v11,v124
	simde_mm_store_ps(ctx.v13.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v124.f32)));
	// stvx v7,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v7,v9,v9
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v9.f32)));
	// addi r4,r1,672
	ctx.r4.s64 = ctx.r1.s64 + 672;
	// stvx v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v55,v10,v126
	simde_mm_store_ps(ctx.v55.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v126.f32), 0xEF));
	// vxor v10,v10,v6
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_xor_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v6.u8)));
	// vnmsubfp v12,v3,v7,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v7.f32)), simde_mm_load_ps(ctx.v12.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// stvx128 v55,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v55.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v12,v9,v12,v9
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_load_ps(ctx.v9.f32)));
	// vmulfp128 v12,v8,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vsel v13,v12,v11,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8))));
	// lfs f27,768(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 768);
	ctx.f27.f64 = f64(temp.f32);
	// vmsum3fp128 v54,v10,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v54.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vmsum3fp128 v53,v126,v13
	simde_mm_store_ps(ctx.v53.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// stvx128 v54,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v54.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v53,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v53.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,736(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 736);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,592(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 592, temp.u32);
	// lfs f13,704(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 704);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,352(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 352, temp.u32);
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lfs f13,672(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 672);
	ctx.f13.f64 = f64(temp.f32);
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fnmsubs f0,f13,f13,f29
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f13.f64, ctx.f13.f64, -ctx.f29.f64)));
	// lvlx v9,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v10,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// vrlimi128 v11,v9,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// stvx v12,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// bne cr6,0x82555174
	if (!ctx.cr6.eq) goto loc_82555174;
	// vsubfp128 v0,v127,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r11,r1,640
	ctx.r11.s64 = ctx.r1.s64 + 640;
	// addi r10,r1,608
	ctx.r10.s64 = ctx.r1.s64 + 608;
	// vmsum3fp128 v52,v0,v13
	simde_mm_store_ps(ctx.v52.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vmsum3fp128 v51,v0,v0
	simde_mm_store_ps(ctx.v51.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stvx128 v52,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v52.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v51,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v51.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,640(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 640);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f12,608(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 608);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f0,1552(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 1552, temp.u32);
	// fnmsubs f1,f0,f0,f12
	ctx.f1.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f0.f64, -ctx.f12.f64)));
	// bl 0x82a00128
	ctx.lr = 0x8255515C;
	sub_82A00128(ctx, base);
	// addi r9,r1,1184
	ctx.r9.s64 = ctx.r1.s64 + 1184;
	// addi r8,r1,1152
	ctx.r8.s64 = ctx.r1.s64 + 1152;
	// vor128 v11,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// lvx128 v5,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82555238
	goto loc_82555238;
loc_82555174:
	// fdivs f0,f29,f0
	ctx.f0.f64 = f64(f32(ctx.f29.f64 / ctx.f0.f64));
	// lfs f11,116(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f12,112(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f12.f64 = f64(temp.f32);
	// addi r7,r1,848
	ctx.r7.s64 = ctx.r1.s64 + 848;
	// addi r6,r1,384
	ctx.r6.s64 = ctx.r1.s64 + 384;
	// addi r11,r1,624
	ctx.r11.s64 = ctx.r1.s64 + 624;
	// addi r5,r1,228
	ctx.r5.s64 = ctx.r1.s64 + 228;
	// addi r4,r1,220
	ctx.r4.s64 = ctx.r1.s64 + 220;
	// addi r3,r1,212
	ctx.r3.s64 = ctx.r1.s64 + 212;
	// fmuls f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// fmuls f10,f11,f13
	ctx.f10.f64 = f64(f32(ctx.f11.f64 * ctx.f13.f64));
	// fmuls f9,f12,f13
	ctx.f9.f64 = f64(f32(ctx.f12.f64 * ctx.f13.f64));
	// fmadds f13,f12,f0,f10
	ctx.f13.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f0.f64, ctx.f10.f64)));
	// stfs f13,848(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 848, temp.u32);
	// lvlx v10,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fmadds f0,f11,f0,f9
	ctx.f0.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f0.f64, ctx.f9.f64)));
	// stfs f0,384(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 384, temp.u32);
	// vspltw v10,v10,0
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0xFF));
	// lvlx v9,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v9,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// stfs f31,624(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 624, temp.u32);
	// stfs f30,212(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 212, temp.u32);
	// vmulfp128 v10,v126,v10
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v10.f32)));
	// stfs f30,220(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 220, temp.u32);
	// stfs f30,228(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 228, temp.u32);
	// vmulfp128 v13,v13,v9
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32)));
	// lvlx v7,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v8,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// vaddfp128 v11,v127,v10
	simde_mm_store_ps(ctx.v11.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vaddfp v10,v0,v13
	simde_mm_store_ps(ctx.v10.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsubfp v13,v11,v10
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vrlimi128 v13,v12,1,0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 228), 1));
	// vcmpbfp128. v50,v13,v12
	simde_mm_store_ps(vTemp.f32, simde_mm_andnot_ps(simde_mm_cmple_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	simde_mm_store_ps(ctx.v50.f32, simde_mm_andnot_ps(simde_mm_cmpge_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_xor_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000))))), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x40000000)))));
	simde_mm_store_ps(ctx.v50.f32, simde_mm_or_ps(simde_mm_load_ps(vTemp.f32), simde_mm_load_ps(ctx.v50.f32)));
	ctx.cr6.SetFromMask(simde_mm_castsi128_ps(simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v50.f32), simde_mm_slli_epi32(simde_mm_load_si128((simde__m128i*)ctx.v50.f32), 1))), 0xF);
	ctx.cr6.lt = 0;
	// mfocrf r11,2
	ctx.r11.u64 = (ctx.cr6.lt << 7) | (ctx.cr6.gt << 6) | (ctx.cr6.eq << 5) | (ctx.cr6.so << 4);
	// rlwinm r10,r11,0,26,26
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x20;
	// stw r11,1264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1264, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r10,32
	ctx.cr6.Compare<u32>(ctx.r10.u32, 32, ctx.xer);
	// beq cr6,0x82555228
	if (ctx.cr6.eq) goto loc_82555228;
	// li r11,0
	ctx.r11.s64 = 0;
loc_82555228:
	// clrlwi r8,r11,24
	ctx.r8.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x82555238
	if (ctx.cr6.eq) goto loc_82555238;
	// vor v11,v10,v10
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v10.u8));
loc_82555238:
	// addi r11,r1,1440
	ctx.r11.s64 = ctx.r1.s64 + 1440;
	// addi r10,r1,1472
	ctx.r10.s64 = ctx.r1.s64 + 1472;
	// addi r9,r1,1008
	ctx.r9.s64 = ctx.r1.s64 + 1008;
	// addi r7,r1,1856
	ctx.r7.s64 = ctx.r1.s64 + 1856;
	// addi r6,r1,1888
	ctx.r6.s64 = ctx.r1.s64 + 1888;
	// addi r5,r1,1008
	ctx.r5.s64 = ctx.r1.s64 + 1008;
	// stvx v5,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1440
	ctx.r4.s64 = ctx.r1.s64 + 1440;
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,1472
	ctx.r3.s64 = ctx.r1.s64 + 1472;
	// stvx v11,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v5,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82771d60
	ctx.lr = 0x82555270;
	sub_82771D60(ctx, base);
	// addi r8,r1,1008
	ctx.r8.s64 = ctx.r1.s64 + 1008;
	// vor128 v122,v1,v1
	simde_mm_store_si128((simde__m128i*)ctx.v122.u8, simde_mm_load_si128((simde__m128i*)ctx.v1.u8));
	// vcsxwfp128 v6,v123,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r6,r1,1168
	ctx.r6.s64 = ctx.r1.s64 + 1168;
	// addi r5,r1,1184
	ctx.r5.s64 = ctx.r1.s64 + 1184;
	// vcsxwfp128 v12,v123,1
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r11,r1,576
	ctx.r11.s64 = ctx.r1.s64 + 576;
	// stfs f31,236(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 236, temp.u32);
	// addi r4,r1,1920
	ctx.r4.s64 = ctx.r1.s64 + 1920;
	// stfs f31,244(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 244, temp.u32);
	// lvx128 v49,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v49.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,1952
	ctx.r3.s64 = ctx.r1.s64 + 1952;
	// vsubfp128 v0,v122,v49
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v122.f32), simde_mm_load_ps(ctx.v49.f32)));
	// lvx128 v13,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v5,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// vsubfp v8,v5,v13
	simde_mm_store_ps(ctx.v8.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v13.f32)));
	// addi r7,r1,2160
	ctx.r7.s64 = ctx.r1.s64 + 2160;
	// stvx v13,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,544
	ctx.r4.s64 = ctx.r1.s64 + 544;
	// stvx v5,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,512
	ctx.r3.s64 = ctx.r1.s64 + 512;
	// addi r6,r1,1984
	ctx.r6.s64 = ctx.r1.s64 + 1984;
	// addi r10,r1,252
	ctx.r10.s64 = ctx.r1.s64 + 252;
	// addi r9,r1,260
	ctx.r9.s64 = ctx.r1.s64 + 260;
	// stvx128 v122,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v122.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,244
	ctx.r8.s64 = ctx.r1.s64 + 244;
	// addi r7,r1,236
	ctx.r7.s64 = ctx.r1.s64 + 236;
	// stvx v13,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v0,v0,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// vmsum3fp128 v11,v8,v8
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v8.f32), 0xEF));
	// vrsqrtefp v10,v0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v4,v0,v6
	simde_mm_store_ps(ctx.v4.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v6.f32)));
	// vcmpeqfp128 v7,v0,v124
	simde_mm_store_ps(ctx.v7.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v124.f32)));
	// vrsqrtefp v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v11.f32))));
	// vmulfp128 v3,v11,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vmulfp128 v2,v10,v10
	simde_mm_store_ps(ctx.v2.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vnmsubfp v6,v4,v2,v6
	simde_mm_store_ps(ctx.v6.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v2.f32)), simde_mm_load_ps(ctx.v6.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v10,v10,v6,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v6.f32)), simde_mm_load_ps(ctx.v10.f32)));
	// vslw128 v6,v125,v125
	{
		simde__m128i a = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i b = simde_mm_load_si128((simde__m128i*)ctx.v125.u8);
		simde__m128i shift = simde_mm_and_si128(b, simde_mm_set1_epi32(0x1F));
		simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_sllv_epi32(a, shift));
	}
	// vmulfp128 v10,v0,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vsel v7,v10,v0,v7
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)ctx.v10.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// vsubfp128 v10,v13,v127
	simde_mm_store_ps(ctx.v10.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vcmpeqfp128 v0,v11,v124
	simde_mm_store_ps(ctx.v0.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v124.f32)));
	// stvx v7,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v7,v9,v9
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v9.f32)));
	// addi r11,r1,480
	ctx.r11.s64 = ctx.r1.s64 + 480;
	// stvx v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v48,v10,v126
	simde_mm_store_ps(ctx.v48.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v126.f32), 0xEF));
	// vxor v10,v10,v6
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_xor_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v6.u8)));
	// vnmsubfp v12,v3,v7,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v7.f32)), simde_mm_load_ps(ctx.v12.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// stvx128 v48,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v48.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v12,v9,v12,v9
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_load_ps(ctx.v9.f32)));
	// vmulfp128 v12,v8,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vsel v0,v12,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8))));
	// lfs f28,576(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 576);
	ctx.f28.f64 = f64(temp.f32);
	// vmsum3fp128 v47,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v47.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// vmsum3fp128 v46,v126,v0
	simde_mm_store_ps(ctx.v46.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stvx128 v47,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v47.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v46,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v46.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f8,544(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 544);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f8,252(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 252, temp.u32);
	// lfs f7,512(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 512);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,260(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 260, temp.u32);
	// lvlx v12,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lfs f13,480(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 480);
	ctx.f13.f64 = f64(temp.f32);
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fnmsubs f0,f13,f13,f29
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f13.f64, ctx.f13.f64, -ctx.f29.f64)));
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v10,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// vrlimi128 v11,v9,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// stvx v12,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// bne cr6,0x825553ec
	if (!ctx.cr6.eq) goto loc_825553EC;
	// vsubfp128 v13,v127,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v13.f32)));
	// addi r9,r1,448
	ctx.r9.s64 = ctx.r1.s64 + 448;
	// addi r8,r1,416
	ctx.r8.s64 = ctx.r1.s64 + 416;
	// vmsum3fp128 v45,v13,v0
	simde_mm_store_ps(ctx.v45.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// vmsum3fp128 v44,v13,v13
	simde_mm_store_ps(ctx.v44.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// stvx128 v45,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v45.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v44,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v44.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,448(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 448);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f6,416(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 416);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f0,1296(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 1296, temp.u32);
	// fnmsubs f1,f0,f0,f6
	ctx.f1.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f0.f64, -ctx.f6.f64)));
	// bl 0x82a00128
	ctx.lr = 0x825553D4;
	sub_82A00128(ctx, base);
	// addi r7,r1,1184
	ctx.r7.s64 = ctx.r1.s64 + 1184;
	// addi r6,r1,1168
	ctx.r6.s64 = ctx.r1.s64 + 1168;
	// vor128 v11,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// lvx128 v5,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x825554b4
	goto loc_825554B4;
loc_825553EC:
	// fdivs f0,f29,f0
	ctx.f0.f64 = f64(f32(ctx.f29.f64 / ctx.f0.f64));
	// lfs f11,148(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 148);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f12,144(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	ctx.f12.f64 = f64(temp.f32);
	// addi r5,r1,268
	ctx.r5.s64 = ctx.r1.s64 + 268;
	// addi r4,r1,276
	ctx.r4.s64 = ctx.r1.s64 + 276;
	// addi r11,r1,300
	ctx.r11.s64 = ctx.r1.s64 + 300;
	// addi r3,r1,308
	ctx.r3.s64 = ctx.r1.s64 + 308;
	// addi r10,r1,292
	ctx.r10.s64 = ctx.r1.s64 + 292;
	// addi r9,r1,284
	ctx.r9.s64 = ctx.r1.s64 + 284;
	// fmuls f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// fmuls f5,f11,f13
	ctx.f5.f64 = f64(f32(ctx.f11.f64 * ctx.f13.f64));
	// fmuls f4,f12,f13
	ctx.f4.f64 = f64(f32(ctx.f12.f64 * ctx.f13.f64));
	// fmadds f13,f12,f0,f5
	ctx.f13.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f0.f64, ctx.f5.f64)));
	// stfs f13,268(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 268, temp.u32);
	// lvlx v10,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fmadds f0,f11,f0,f4
	ctx.f0.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f0.f64, ctx.f4.f64)));
	// stfs f0,276(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 276, temp.u32);
	// vspltw v10,v10,0
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0xFF));
	// lvlx v9,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v9,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// stfs f31,284(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 284, temp.u32);
	// stfs f30,292(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 292, temp.u32);
	// vmulfp128 v10,v126,v10
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v10.f32)));
	// stfs f30,300(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 300, temp.u32);
	// stfs f30,308(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 308, temp.u32);
	// vmulfp128 v9,v0,v9
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32)));
	// lvlx v8,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// vaddfp128 v0,v127,v10
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vaddfp v10,v13,v9
	simde_mm_store_ps(ctx.v10.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vor v11,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vsubfp v0,v0,v10
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vrlimi128 v0,v12,1,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 228), 1));
	// vcmpbfp128. v43,v0,v12
	simde_mm_store_ps(vTemp.f32, simde_mm_andnot_ps(simde_mm_cmple_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	simde_mm_store_ps(ctx.v43.f32, simde_mm_andnot_ps(simde_mm_cmpge_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_xor_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000))))), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x40000000)))));
	simde_mm_store_ps(ctx.v43.f32, simde_mm_or_ps(simde_mm_load_ps(vTemp.f32), simde_mm_load_ps(ctx.v43.f32)));
	ctx.cr6.SetFromMask(simde_mm_castsi128_ps(simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v43.f32), simde_mm_slli_epi32(simde_mm_load_si128((simde__m128i*)ctx.v43.f32), 1))), 0xF);
	ctx.cr6.lt = 0;
	// mfocrf r11,2
	ctx.r11.u64 = (ctx.cr6.lt << 7) | (ctx.cr6.gt << 6) | (ctx.cr6.eq << 5) | (ctx.cr6.so << 4);
	// rlwinm r8,r11,0,26,26
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x20;
	// stw r11,1304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1304, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r8,32
	ctx.cr6.Compare<u32>(ctx.r8.u32, 32, ctx.xer);
	// beq cr6,0x825554a4
	if (ctx.cr6.eq) goto loc_825554A4;
	// li r11,0
	ctx.r11.s64 = 0;
loc_825554A4:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x825554b4
	if (ctx.cr6.eq) goto loc_825554B4;
	// vor v11,v10,v10
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v10.u8));
loc_825554B4:
	// addi r4,r1,2016
	ctx.r4.s64 = ctx.r1.s64 + 2016;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r11,r1,1504
	ctx.r11.s64 = ctx.r1.s64 + 1504;
	// addi r10,r1,1536
	ctx.r10.s64 = ctx.r1.s64 + 1536;
	// addi r9,r1,992
	ctx.r9.s64 = ctx.r1.s64 + 992;
	// stvx v5,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,992
	ctx.r5.s64 = ctx.r1.s64 + 992;
	// stvx v13,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1504
	ctx.r4.s64 = ctx.r1.s64 + 1504;
	// addi r3,r1,1536
	ctx.r3.s64 = ctx.r1.s64 + 1536;
	// stvx v5,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v11,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82771d60
	ctx.lr = 0x825554EC;
	sub_82771D60(ctx, base);
	// addi r8,r1,992
	ctx.r8.s64 = ctx.r1.s64 + 992;
	// vcsxwfp128 v11,v123,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v11.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v123.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r6,r1,160
	ctx.r6.s64 = ctx.r1.s64 + 160;
	// fcmpu cr6,f27,f28
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.cr6.Compare(ctx.f27.f64, ctx.f28.f64);
	// addi r7,r1,2176
	ctx.r7.s64 = ctx.r1.s64 + 2176;
	// lvx128 v42,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v42.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp128 v0,v1,v42
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v1.f32), simde_mm_load_ps(ctx.v42.f32)));
	// stvx v1,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v0,v0,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v10,v0,v11
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vcmpeqfp128 v12,v0,v124
	simde_mm_store_ps(ctx.v12.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v124.f32)));
	// vmulfp128 v9,v13,v13
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v11,v10,v9,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v11.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v13,v13,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v13,v0,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v12,v13,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v12,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,160(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 160);
	ctx.f0.f64 = f64(temp.f32);
	// bge cr6,0x82555560
	if (!ctx.cr6.lt) goto loc_82555560;
	// fcmpu cr6,f27,f0
	ctx.cr6.Compare(ctx.f27.f64, ctx.f0.f64);
	// bge cr6,0x82555554
	if (!ctx.cr6.lt) goto loc_82555554;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// fmr f0,f27
	ctx.f0.f64 = ctx.f27.f64;
	// stvx128 v121,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v121.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82555580
	goto loc_82555580;
loc_82555554:
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// stvx v1,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82555580
	goto loc_82555580;
loc_82555560:
	// fcmpu cr6,f28,f0
	ctx.cr6.Compare(ctx.f28.f64, ctx.f0.f64);
	// bge cr6,0x82555578
	if (!ctx.cr6.lt) goto loc_82555578;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
	// stvx128 v122,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v122.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82555580
	goto loc_82555580;
loc_82555578:
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// stvx v1,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82555580:
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// beq cr6,0x8255562c
	if (ctx.cr6.eq) goto loc_8255562C;
	// fcmpu cr6,f26,f0
	ctx.cr6.Compare(ctx.f26.f64, ctx.f0.f64);
	// blt cr6,0x82555600
	if (ctx.cr6.lt) goto loc_82555600;
	// bso cr6,0x82555600
	if (ctx.cr6.so) goto loc_82555600;
	// lwz r10,12(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 12);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// blt cr6,0x825555ac
	if (ctx.cr6.lt) goto loc_825555AC;
	// lfs f3,12(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 12);
	ctx.f3.f64 = f64(temp.f32);
	// fcmpu cr6,f3,f0
	ctx.cr6.Compare(ctx.f3.f64, ctx.f0.f64);
	// ble cr6,0x825555c8
	if (!ctx.cr6.gt) goto loc_825555C8;
loc_825555AC:
	// stw r29,12(r28)
	REX_STORE_U32(ctx.r28.u32 + 12, ctx.r29.u32);
	// addi r9,r27,48
	ctx.r9.s64 = ctx.r27.s64 + 48;
	// stw r30,12(r25)
	REX_STORE_U32(ctx.r25.u32 + 12, ctx.r30.u32);
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// lvx128 v41,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v41.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v41,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v41.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,12(r26)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r26.u32 + 12, temp.u32);
loc_825555C8:
	// lwz r7,0(r28)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// blt cr6,0x825555e4
	if (ctx.cr6.lt) goto loc_825555E4;
	// lfs f2,4(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 4);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,100(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	ctx.f1.f64 = f64(temp.f32);
	// fcmpu cr6,f2,f1
	ctx.cr6.Compare(ctx.f2.f64, ctx.f1.f64);
	// bge cr6,0x825555fc
	if (!ctx.cr6.lt) goto loc_825555FC;
loc_825555E4:
	// stw r29,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r29.u32);
	// stw r30,0(r25)
	REX_STORE_U32(ctx.r25.u32 + 0, ctx.r30.u32);
	// addi r6,r1,96
	ctx.r6.s64 = ctx.r1.s64 + 96;
	// lvx128 v40,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v40.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v40,r0,r27
	ea = (ctx.r27.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v40.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,0(r26)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r26.u32 + 0, temp.u32);
loc_825555FC:
	// addi r24,r24,1
	ctx.r24.s64 = ctx.r24.s64 + 1;
loc_82555600:
	// lwz r5,108(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 108);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// cmpw cr6,r29,r5
	ctx.cr6.Compare<i32>(ctx.r29.s32, ctx.r5.s32, ctx.xer);
	// blt cr6,0x82554c30
	if (ctx.cr6.lt) goto loc_82554C30;
loc_82555610:
	// mr r3,r24
	ctx.r3.u64 = ctx.r24.u64;
loc_82555614:
	// addi r1,r1,2528
	ctx.r1.s64 = ctx.r1.s64 + 2528;
	// addi r12,r1,-128
	ctx.r12.s64 = ctx.r1.s64 + -128;
	// bl 0x82a041c4
	ctx.lr = 0x82555620;
	__restvmx_117(ctx, base);
	// addi r12,r1,-72
	ctx.r12.s64 = ctx.r1.s64 + -72;
	// bl 0x82a03ab8
	ctx.lr = 0x82555628;
	__restfpr_25(ctx, base);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
loc_8255562C:
	// stw r29,12(r28)
	REX_STORE_U32(ctx.r28.u32 + 12, ctx.r29.u32);
	// addi r4,r27,48
	ctx.r4.s64 = ctx.r27.s64 + 48;
	// stw r30,12(r25)
	REX_STORE_U32(ctx.r25.u32 + 12, ctx.r30.u32);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// li r3,1
	ctx.r3.s64 = 1;
	// lvx128 v39,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v39.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v39,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v39.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f31,12(r26)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r26.u32 + 12, temp.u32);
	// b 0x82555614
	goto loc_82555614;
}

DEFINE_REX_FUNC(sub_826AC580) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x826AC588;
	__savegprlr_25(ctx, base);
	// stfd f31,-72(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -72, ctx.f31.u64);
	// stwu r1,-224(r1)
	ea = -224 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// mr r25,r3
	ctx.r25.u64 = ctx.r3.u64;
	// addi r3,r11,-12256
	ctx.r3.s64 = ctx.r11.s64 + -12256;
	// bl 0x827799e8
	ctx.lr = 0x826AC5A0;
	sub_827799E8(ctx, base);
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// li r31,0
	ctx.r31.s64 = 0;
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// vupkd3d128 v0,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// addi r29,r11,336
	ctx.r29.s64 = ctx.r11.s64 + 336;
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// li r26,216
	ctx.r26.s64 = 216;
	// vpermwi128 v13,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// addi r28,r11,21648
	ctx.r28.s64 = ctx.r11.s64 + 21648;
	// stw r10,28984(r9)
	REX_STORE_U32(ctx.r9.u32 + 28984, ctx.r10.u32);
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// vpermwi128 v12,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v11,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// stw r29,4(r25)
	REX_STORE_U32(ctx.r25.u32 + 4, ctx.r29.u32);
	// vpermwi128 v10,v0,171
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x54));
	// stw r26,8(r25)
	REX_STORE_U32(ctx.r25.u32 + 8, ctx.r26.u32);
	// li r27,16
	ctx.r27.s64 = 16;
	// stvx v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r10,28988(r9)
	REX_STORE_U32(ctx.r9.u32 + 28988, ctx.r10.u32);
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// stvx v12,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// stvx v11,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,128
	ctx.r8.s64 = ctx.r1.s64 + 128;
	// stvx v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_826AC610:
	// lhz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r28.u32 + 0);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r30,r11,r29
	ctx.r30.u64 = ctx.r11.u64 + ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r6,0(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r5,4(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 4);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x826AC638;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r4,30(r30)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r30.u32 + 30);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// extsh r4,r4
	ctx.r4.s64 = ctx.r4.s16;
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x826AC64C;
	sub_8277F4C0(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8277f988
	ctx.lr = 0x826AC654;
	sub_8277F988(ctx, base);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// stb r31,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r31.u8);
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_826AC668:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x826ac668
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826AC668;
	// lhz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r28.u32 + 0);
	// cmplwi cr6,r11,143
	ctx.cr6.Compare<u32>(ctx.r11.u32, 143, ctx.xer);
	// beq cr6,0x826ac6c8
	if (ctx.cr6.eq) goto loc_826AC6C8;
	// cmplwi cr6,r11,144
	ctx.cr6.Compare<u32>(ctx.r11.u32, 144, ctx.xer);
	// beq cr6,0x826ac6c8
	if (ctx.cr6.eq) goto loc_826AC6C8;
	// cmplwi cr6,r11,145
	ctx.cr6.Compare<u32>(ctx.r11.u32, 145, ctx.xer);
	// beq cr6,0x826ac6c8
	if (ctx.cr6.eq) goto loc_826AC6C8;
	// cmplwi cr6,r11,146
	ctx.cr6.Compare<u32>(ctx.r11.u32, 146, ctx.xer);
	// beq cr6,0x826ac6c8
	if (ctx.cr6.eq) goto loc_826AC6C8;
	// cmplwi cr6,r11,147
	ctx.cr6.Compare<u32>(ctx.r11.u32, 147, ctx.xer);
	// beq cr6,0x826ac6c8
	if (ctx.cr6.eq) goto loc_826AC6C8;
	// cmplwi cr6,r11,148
	ctx.cr6.Compare<u32>(ctx.r11.u32, 148, ctx.xer);
	// beq cr6,0x826ac6c8
	if (ctx.cr6.eq) goto loc_826AC6C8;
	// cmplwi cr6,r11,149
	ctx.cr6.Compare<u32>(ctx.r11.u32, 149, ctx.xer);
	// beq cr6,0x826ac6c8
	if (ctx.cr6.eq) goto loc_826AC6C8;
	// cmplwi cr6,r11,140
	ctx.cr6.Compare<u32>(ctx.r11.u32, 140, ctx.xer);
	// beq cr6,0x826ac6c8
	if (ctx.cr6.eq) goto loc_826AC6C8;
	// cmplwi cr6,r11,142
	ctx.cr6.Compare<u32>(ctx.r11.u32, 142, ctx.xer);
	// bne cr6,0x826ac6e0
	if (!ctx.cr6.eq) goto loc_826AC6E0;
loc_826AC6C8:
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r29
	ctx.r11.u64 = ctx.r11.u64 + ctx.r29.u64;
	// sth r27,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r27.u16);
	// stw r31,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r31.u32);
loc_826AC6E0:
	// addi r26,r26,-1
	ctx.r26.s64 = ctx.r26.s64 + -1;
	// addi r28,r28,2
	ctx.r28.s64 = ctx.r28.s64 + 2;
	// cmplwi cr6,r26,0
	ctx.cr6.Compare<u32>(ctx.r26.u32, 0, ctx.xer);
	// bne cr6,0x826ac610
	if (!ctx.cr6.eq) goto loc_826AC610;
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// lis r9,32767
	ctx.r9.s64 = 2147418112;
	// addi r10,r11,22080
	ctx.r10.s64 = ctx.r11.s64 + 22080;
	// li r11,1
	ctx.r11.s64 = 1;
	// ori r7,r9,65535
	ctx.r7.u64 = ctx.r9.u64 | 65535;
	// sth r11,7452(r29)
	REX_STORE_U16(ctx.r29.u32 + 7452, ctx.r11.u16);
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// stw r11,7456(r29)
	REX_STORE_U32(ctx.r29.u32 + 7456, ctx.r11.u32);
	// li r11,13
	ctx.r11.s64 = 13;
loc_826AC714:
	// lhz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r10.u32 + 0);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// addi r10,r10,2
	ctx.r10.s64 = ctx.r10.s64 + 2;
	// rotlwi r8,r9,2
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r9.u32, 2);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// add r8,r9,r8
	ctx.r8.u64 = ctx.r9.u64 + ctx.r8.u64;
	// rlwinm r9,r8,3,0,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// add r9,r9,r29
	ctx.r9.u64 = ctx.r9.u64 + ctx.r29.u64;
	// sth r27,12(r9)
	REX_STORE_U16(ctx.r9.u32 + 12, ctx.r27.u16);
	// stw r7,16(r9)
	REX_STORE_U32(ctx.r9.u32 + 16, ctx.r7.u32);
	// bne cr6,0x826ac714
	if (!ctx.cr6.eq) goto loc_826AC714;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x826afca8
	ctx.lr = 0x826AC748;
	sub_826AFCA8(ctx, base);
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// li r30,6
	ctx.r30.s64 = 6;
	// addi r28,r11,22016
	ctx.r28.s64 = ctx.r11.s64 + 22016;
loc_826AC754:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x826a4100
	ctx.lr = 0x826AC75C;
	sub_826A4100(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r28,r28,208
	ctx.r28.s64 = ctx.r28.s64 + 208;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x826ac754
	if (!ctx.cr6.eq) goto loc_826AC754;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x826b0d60
	ctx.lr = 0x826AC774;
	sub_826B0D60(ctx, base);
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x826b1fd8
	ctx.lr = 0x826AC77C;
	sub_826B1FD8(ctx, base);
	// lis r11,-31975
	ctx.r11.s64 = -2095513600;
	// lis r5,-32233
	ctx.r5.s64 = -2112421888;
	// addi r10,r11,-4380
	ctx.r10.s64 = ctx.r11.s64 + -4380;
	// lis r11,-31975
	ctx.r11.s64 = -2095513600;
	// lis r6,-31975
	ctx.r6.s64 = -2095513600;
	// addi r9,r11,-1752
	ctx.r9.s64 = ctx.r11.s64 + -1752;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f0,20924(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 20924);
	ctx.f0.f64 = f64(temp.f32);
	// lis r5,-32229
	ctx.r5.s64 = -2112159744;
	// stw r31,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r31.u32);
	// addi r6,r6,-1716
	ctx.r6.s64 = ctx.r6.s64 + -1716;
	// stw r31,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r31.u32);
	// addi r30,r5,28188
	ctx.r30.s64 = ctx.r5.s64 + 28188;
	// stw r31,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r31.u32);
	// stw r31,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r31.u32);
	// li r5,3
	ctx.r5.s64 = 3;
	// lfs f31,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stw r31,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r31.u32);
	// stw r31,0(r6)
	REX_STORE_U32(ctx.r6.u32 + 0, ctx.r31.u32);
	// lfs f13,712(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 712);
	ctx.f13.f64 = f64(temp.f32);
	// stw r31,4(r6)
	REX_STORE_U32(ctx.r6.u32 + 4, ctx.r31.u32);
	// stw r31,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r31.u32);
	// stfs f31,29092(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 29092, temp.u32);
	// lis r11,-31975
	ctx.r11.s64 = -2095513600;
	// addi r8,r11,-1728
	ctx.r8.s64 = ctx.r11.s64 + -1728;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stw r31,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r31.u32);
	// stfs f31,29096(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 29096, temp.u32);
	// lis r11,-31975
	ctx.r11.s64 = -2095513600;
	// stw r31,4(r8)
	REX_STORE_U32(ctx.r8.u32 + 4, ctx.r31.u32);
	// addi r7,r11,-1480
	ctx.r7.s64 = ctx.r11.s64 + -1480;
	// stw r31,8(r8)
	REX_STORE_U32(ctx.r8.u32 + 8, ctx.r31.u32);
	// lis r11,-31975
	ctx.r11.s64 = -2095513600;
	// addi r11,r11,-1648
	ctx.r11.s64 = ctx.r11.s64 + -1648;
	// stw r31,0(r7)
	REX_STORE_U32(ctx.r7.u32 + 0, ctx.r31.u32);
	// stw r31,4(r7)
	REX_STORE_U32(ctx.r7.u32 + 4, ctx.r31.u32);
	// stw r31,8(r7)
	REX_STORE_U32(ctx.r7.u32 + 8, ctx.r31.u32);
	// stfs f31,0(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// stfs f0,4(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// lfs f0,720(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 720);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,8(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 8, temp.u32);
	// stfs f13,12(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 12, temp.u32);
	// stfs f0,16(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// stfs f31,20(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// stfs f0,24(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
	// stfs f31,28(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 28, temp.u32);
	// lis r11,-31975
	ctx.r11.s64 = -2095513600;
	// addi r11,r11,-1708
	ctx.r11.s64 = ctx.r11.s64 + -1708;
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
loc_826AC844:
	// addi r5,r5,-1
	ctx.r5.s64 = ctx.r5.s64 + -1;
	// stw r31,-8(r11)
	REX_STORE_U32(ctx.r11.u32 + -8, ctx.r31.u32);
	// stw r31,-4(r11)
	REX_STORE_U32(ctx.r11.u32 + -4, ctx.r31.u32);
	// stw r31,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r31.u32);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// stw r31,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r31.u32);
	// stw r31,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r31.u32);
	// addi r11,r11,20
	ctx.r11.s64 = ctx.r11.s64 + 20;
	// bne cr6,0x826ac844
	if (!ctx.cr6.eq) goto loc_826AC844;
	// lis r11,-31975
	ctx.r11.s64 = -2095513600;
	// li r28,26
	ctx.r28.s64 = 26;
	// addi r26,r11,-1616
	ctx.r26.s64 = ctx.r11.s64 + -1616;
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// addi r27,r11,25604
	ctx.r27.s64 = ctx.r11.s64 + 25604;
	// li r11,2
	ctx.r11.s64 = 2;
	// sth r11,1932(r29)
	REX_STORE_U16(ctx.r29.u32 + 1932, ctx.r11.u16);
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// stw r11,1936(r29)
	REX_STORE_U32(ctx.r29.u32 + 1936, ctx.r11.u32);
loc_826AC88C:
	// lhz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r27.u32 + 0);
	// li r5,-1
	ctx.r5.s64 = -1;
	// li r4,0
	ctx.r4.s64 = 0;
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r29
	ctx.r3.u64 = ctx.r11.u64 + ctx.r29.u64;
	// bl 0x8254da28
	ctx.lr = 0x826AC8AC;
	sub_8254DA28(ctx, base);
	// addi r28,r28,-1
	ctx.r28.s64 = ctx.r28.s64 + -1;
	// stw r31,0(r26)
	REX_STORE_U32(ctx.r26.u32 + 0, ctx.r31.u32);
	// addi r27,r27,2
	ctx.r27.s64 = ctx.r27.s64 + 2;
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x826ac88c
	if (!ctx.cr6.eq) goto loc_826AC88C;
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// lfs f0,-4088(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + -4088);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r11,26816
	ctx.r3.s64 = ctx.r11.s64 + 26816;
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// addi r11,r11,19872
	ctx.r11.s64 = ctx.r11.s64 + 19872;
	// stfs f31,112(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 112, temp.u32);
	// stfs f0,240(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 240, temp.u32);
	// lfs f0,-3548(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + -3548);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,368(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 368, temp.u32);
	// bl 0x826a5aa8
	ctx.lr = 0x826AC8EC;
	sub_826A5AA8(ctx, base);
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// lfs f0,0(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// addi r10,r11,24472
	ctx.r10.s64 = ctx.r11.s64 + 24472;
	// lis r11,-31975
	ctx.r11.s64 = -2095513600;
	// addi r9,r11,-1984
	ctx.r9.s64 = ctx.r11.s64 + -1984;
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// addi r11,r11,26880
	ctx.r11.s64 = ctx.r11.s64 + 26880;
	// stfs f31,16(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// stfs f0,20(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// li r11,29
	ctx.r11.s64 = 29;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_826AC918:
	// ld r6,0(r10)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r6,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r6.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x826ac918
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826AC918;
	// lwz r11,3540(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 3540);
	// lis r10,-31975
	ctx.r10.s64 = -2095513600;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// stw r11,-2020(r10)
	REX_STORE_U32(ctx.r10.u32 + -2020, ctx.r11.u32);
	// bl 0x826b3cf0
	ctx.lr = 0x826AC940;
	sub_826B3CF0(ctx, base);
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// addi r3,r11,26928
	ctx.r3.s64 = ctx.r11.s64 + 26928;
	// bl 0x826a7888
	ctx.lr = 0x826AC94C;
	sub_826A7888(ctx, base);
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// addi r3,r11,26480
	ctx.r3.s64 = ctx.r11.s64 + 26480;
	// bl 0x826a45b0
	ctx.lr = 0x826AC958;
	sub_826A45B0(ctx, base);
	// lis r11,-31919
	ctx.r11.s64 = -2091843584;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// addi r9,r11,11724
	ctx.r9.s64 = ctx.r11.s64 + 11724;
	// addi r11,r9,12
	ctx.r11.s64 = ctx.r9.s64 + 12;
loc_826AC968:
	// addi r5,r9,24
	ctx.r5.s64 = ctx.r9.s64 + 24;
	// stw r31,-12(r11)
	REX_STORE_U32(ctx.r11.u32 + -12, ctx.r31.u32);
	// stw r31,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r31.u32);
	// stbx r31,r10,r5
	REX_STORE_U8(ctx.r10.u32 + ctx.r5.u32, ctx.r31.u8);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// stw r31,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r31.u32);
	// stw r31,28(r11)
	REX_STORE_U32(ctx.r11.u32 + 28, ctx.r31.u32);
	// cmpwi cr6,r10,3
	ctx.cr6.Compare<i32>(ctx.r10.s32, 3, ctx.xer);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// blt cr6,0x826ac968
	if (ctx.cr6.lt) goto loc_826AC968;
	// lis r11,-31919
	ctx.r11.s64 = -2091843584;
	// lis r10,-31975
	ctx.r10.s64 = -2095513600;
	// addi r27,r11,13568
	ctx.r27.s64 = ctx.r11.s64 + 13568;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lis r9,-31975
	ctx.r9.s64 = -2095513600;
	// addi r30,r11,26592
	ctx.r30.s64 = ctx.r11.s64 + 26592;
	// addi r10,r10,-2028
	ctx.r10.s64 = ctx.r10.s64 + -2028;
	// addi r9,r9,-2036
	ctx.r9.s64 = ctx.r9.s64 + -2036;
	// lis r29,-31974
	ctx.r29.s64 = -2095448064;
	// lis r28,-31974
	ctx.r28.s64 = -2095448064;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// addi r4,r27,64
	ctx.r4.s64 = ctx.r27.s64 + 64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r31,29120(r29)
	REX_STORE_U32(ctx.r29.u32 + 29120, ctx.r31.u32);
	// lwz r8,8(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// li r11,-1
	ctx.r11.s64 = -1;
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// stw r11,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// stw r11,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r11.u32);
	// stw r11,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r11,29116(r28)
	REX_STORE_U32(ctx.r28.u32 + 29116, ctx.r11.u32);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x826AC9F0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-31919
	ctx.r11.s64 = -2091843584;
	// addi r26,r11,13712
	ctx.r26.s64 = ctx.r11.s64 + 13712;
	// lwz r11,29116(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 29116);
	// rlwinm r10,r11,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// add r4,r10,r26
	ctx.r4.u64 = ctx.r10.u64 + ctx.r26.u64;
	// addi r31,r11,26512
	ctx.r31.s64 = ctx.r11.s64 + 26512;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r7,8(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x826ACA20;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,29120(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 29120);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// rlwinm r10,r11,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// add r4,r10,r27
	ctx.r4.u64 = ctx.r10.u64 + ctx.r27.u64;
	// lwz r6,8(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x826ACA40;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,29120(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 29120);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// rlwinm r10,r11,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// add r4,r10,r26
	ctx.r4.u64 = ctx.r10.u64 + ctx.r26.u64;
	// lwz r5,8(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x826ACA60;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r9,29116(r28)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32 + 29116);
	// lis r10,-31975
	ctx.r10.s64 = -2095513600;
	// addi r11,r11,15152
	ctx.r11.s64 = ctx.r11.s64 + 15152;
	// rlwinm r4,r9,4,0,27
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 4) & 0xFFFFFFF0;
	// rlwinm r3,r9,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r9,29120(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 29120);
	// addi r10,r10,-1468
	ctx.r10.s64 = ctx.r10.s64 + -1468;
	// rlwinm r8,r9,4,0,27
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 4) & 0xFFFFFFF0;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// rlwinm r7,r9,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,26256
	ctx.r11.s64 = ctx.r11.s64 + 26256;
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// vsubfp v0,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// lfs f0,6444(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 6444);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-13840(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13840);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-31975
	ctx.r11.s64 = -2095513600;
	// fmuls f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// stfsx f0,r3,r10
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + ctx.r10.u32, temp.u32);
	// addi r11,r11,-1456
	ctx.r11.s64 = ctx.r11.s64 + -1456;
	// stfsx f0,r7,r10
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r7.u32 + ctx.r10.u32, temp.u32);
	// stvx128 v0,r4,r11
	ea = (ctx.r4.u32 + ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v0,r8,r11
	ea = (ctx.r8.u32 + ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// lfd f31,-72(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -72);
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826DACA0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02ddc
	ctx.lr = 0x826DACA8;
	__savegprlr_21(ctx, base);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-31917
	ctx.r9.s64 = -2091712512;
	// mr r22,r3
	ctx.r22.u64 = ctx.r3.u64;
	// addi r30,r9,10288
	ctx.r30.s64 = ctx.r9.s64 + 10288;
	// lis r9,-31917
	ctx.r9.s64 = -2091712512;
	// lis r11,-32017
	ctx.r11.s64 = -2098266112;
	// addi r29,r9,-21616
	ctx.r29.s64 = ctx.r9.s64 + -21616;
	// lis r9,-31918
	ctx.r9.s64 = -2091778048;
	// addi r11,r11,16560
	ctx.r11.s64 = ctx.r11.s64 + 16560;
	// addi r28,r9,31968
	ctx.r28.s64 = ctx.r9.s64 + 31968;
	// lis r9,-31918
	ctx.r9.s64 = -2091778048;
	// addi r21,r11,336
	ctx.r21.s64 = ctx.r11.s64 + 336;
	// addi r27,r9,25552
	ctx.r27.s64 = ctx.r9.s64 + 25552;
	// lis r9,-31917
	ctx.r9.s64 = -2091712512;
	// lis r10,-32017
	ctx.r10.s64 = -2098266112;
	// addi r26,r9,-2672
	ctx.r26.s64 = ctx.r9.s64 + -2672;
	// lis r9,-31917
	ctx.r9.s64 = -2091712512;
	// addi r10,r10,17904
	ctx.r10.s64 = ctx.r10.s64 + 17904;
	// addi r25,r9,-20320
	ctx.r25.s64 = ctx.r9.s64 + -20320;
	// lis r9,-31917
	ctx.r9.s64 = -2091712512;
	// addi r24,r9,-26272
	ctx.r24.s64 = ctx.r9.s64 + -26272;
	// lis r9,-31917
	ctx.r9.s64 = -2091712512;
	// addi r23,r9,-25952
	ctx.r23.s64 = ctx.r9.s64 + -25952;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// addi r8,r9,-23840
	ctx.r8.s64 = ctx.r9.s64 + -23840;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// addi r7,r9,-24252
	ctx.r7.s64 = ctx.r9.s64 + -24252;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// stw r30,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r30.u32);
	// addi r6,r9,-23864
	ctx.r6.s64 = ctx.r9.s64 + -23864;
	// stw r8,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r8.u32);
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// stw r28,0(r7)
	REX_STORE_U32(ctx.r7.u32 + 0, ctx.r28.u32);
	// addi r5,r9,-24032
	ctx.r5.s64 = ctx.r9.s64 + -24032;
	// stw r7,132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, ctx.r7.u32);
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// stw r26,0(r6)
	REX_STORE_U32(ctx.r6.u32 + 0, ctx.r26.u32);
	// addi r4,r9,-24824
	ctx.r4.s64 = ctx.r9.s64 + -24824;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// stw r24,0(r5)
	REX_STORE_U32(ctx.r5.u32 + 0, ctx.r24.u32);
	// addi r3,r9,-22944
	ctx.r3.s64 = ctx.r9.s64 + -22944;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// stw r29,0(r4)
	REX_STORE_U32(ctx.r4.u32 + 0, ctx.r29.u32);
	// addi r31,r9,-24024
	ctx.r31.s64 = ctx.r9.s64 + -24024;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// stw r27,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r27.u32);
	// addi r9,r9,-24016
	ctx.r9.s64 = ctx.r9.s64 + -24016;
	// stw r25,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r25.u32);
	// stw r11,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// stw r21,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r21.u32);
	// addi r21,r11,672
	ctx.r21.s64 = ctx.r11.s64 + 672;
	// addi r11,r11,1008
	ctx.r11.s64 = ctx.r11.s64 + 1008;
	// stw r21,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r21.u32);
	// stw r11,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r11.u32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r9,r10,336
	ctx.r9.s64 = ctx.r10.s64 + 336;
	// addi r11,r11,-22880
	ctx.r11.s64 = ctx.r11.s64 + -22880;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r9,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r9.u32);
	// addi r9,r10,672
	ctx.r9.s64 = ctx.r10.s64 + 672;
	// addi r10,r10,1008
	ctx.r10.s64 = ctx.r10.s64 + 1008;
	// stw r9,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r9.u32);
	// stw r10,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// addi r11,r30,160
	ctx.r11.s64 = ctx.r30.s64 + 160;
	// stw r11,4(r8)
	REX_STORE_U32(ctx.r8.u32 + 4, ctx.r11.u32);
	// addi r11,r29,160
	ctx.r11.s64 = ctx.r29.s64 + 160;
	// stw r11,4(r4)
	REX_STORE_U32(ctx.r4.u32 + 4, ctx.r11.u32);
	// addi r11,r28,160
	ctx.r11.s64 = ctx.r28.s64 + 160;
	// stw r11,4(r7)
	REX_STORE_U32(ctx.r7.u32 + 4, ctx.r11.u32);
	// addi r11,r27,160
	ctx.r11.s64 = ctx.r27.s64 + 160;
	// stw r11,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r11.u32);
	// addi r11,r26,160
	ctx.r11.s64 = ctx.r26.s64 + 160;
	// stw r11,4(r6)
	REX_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// addi r11,r25,160
	ctx.r11.s64 = ctx.r25.s64 + 160;
	// stw r11,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r11.u32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r10,r11,-24656
	ctx.r10.s64 = ctx.r11.s64 + -24656;
	// addi r11,r24,160
	ctx.r11.s64 = ctx.r24.s64 + 160;
	// stw r23,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r23.u32);
	// stw r11,4(r5)
	REX_STORE_U32(ctx.r5.u32 + 4, ctx.r11.u32);
	// addi r11,r23,160
	ctx.r11.s64 = ctx.r23.s64 + 160;
	// stw r11,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r11.u32);
	// li r11,2
	ctx.r11.s64 = 2;
	// stw r31,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r31.u32);
	// lis r9,-31917
	ctx.r9.s64 = -2091712512;
	// stw r6,136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 136, ctx.r6.u32);
	// stw r5,140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, ctx.r5.u32);
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r9,r9,-17600
	ctx.r9.s64 = ctx.r9.s64 + -17600;
	// stw r4,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r4.u32);
	// stw r3,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r3.u32);
	// li r29,4
	ctx.r29.s64 = 4;
	// stw r11,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r11.u32);
	// addi r30,r9,176
	ctx.r30.s64 = ctx.r9.s64 + 176;
	// stw r11,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r11.u32);
	// stw r11,120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, ctx.r11.u32);
	// stw r11,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r11.u32);
	// stw r10,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r10.u32);
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// stw r11,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r11.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
loc_826DAE40:
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// lwz r5,16(r22)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r22.u32 + 16);
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// lwz r4,36(r22)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r22.u32 + 36);
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r3,r30,-176
	ctx.r3.s64 = ctx.r30.s64 + -176;
	// lwzx r7,r31,r11
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r11.u32);
	// lwzx r6,r31,r10
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r10.u32);
	// bl 0x825456f0
	ctx.lr = 0x826DAE64;
	sub_825456F0(ctx, base);
	// lwz r9,0(r22)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r22.u32 + 0);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// lwz r8,4(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x826DAE7C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// lwz r5,16(r22)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r22.u32 + 16);
	// li r8,1
	ctx.r8.s64 = 1;
	// lwz r4,36(r22)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r22.u32 + 36);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwzx r7,r31,r7
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r7.u32);
	// lwzx r6,r31,r6
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r6.u32);
	// bl 0x825456f0
	ctx.lr = 0x826DAEA0;
	sub_825456F0(ctx, base);
	// lwz r5,0(r22)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r22.u32 + 0);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// lwz r11,4(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 4);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x826DAEB8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// addi r30,r30,352
	ctx.r30.s64 = ctx.r30.s64 + 352;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x826dae40
	if (!ctx.cr6.eq) goto loc_826DAE40;
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// b 0x82a02e2c
	__restgprlr_21(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826F2DF8) {
	REX_FUNC_PROLOGUE();
	// lwz r10,12(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// lwz r11,16(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x826f2e1c
	if (ctx.cr6.eq) goto loc_826F2E1C;
	// addi r9,r11,-1
	ctx.r9.s64 = ctx.r11.s64 + -1;
	// stw r9,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r9.u32);
	// blr 
	return;
loc_826F2E1C:
	// lwz r8,8(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// stw r8,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r8.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826F35A8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x826F35B0;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r10,551
	ctx.r10.s64 = 36110336;
	// ori r4,r10,47120
	ctx.r4.u64 = ctx.r10.u64 | 47120;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r9,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r9.u32);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x826F35D8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r6,33
	ctx.r6.s64 = 2162688;
	// lwz r7,0(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// ori r4,r6,31984
	ctx.r4.u64 = ctx.r6.u64 | 31984;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// lwz r11,4(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// stw r5,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r5.u32);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x826F35FC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-31916
	ctx.r11.s64 = -2091646976;
	// lwz r28,16(r31)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// li r27,0
	ctx.r27.s64 = 0;
	// addi r11,r11,10736
	ctx.r11.s64 = ctx.r11.s64 + 10736;
	// li r29,4
	ctx.r29.s64 = 4;
	// addi r30,r11,16
	ctx.r30.s64 = ctx.r11.s64 + 16;
loc_826F3614:
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// lwz r5,36(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x826F3630;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r30,r30,128
	ctx.r30.s64 = ctx.r30.s64 + 128;
	// add r28,r3,r28
	ctx.r28.u64 = ctx.r3.u64 + ctx.r28.u64;
	// add r27,r3,r27
	ctx.r27.u64 = ctx.r3.u64 + ctx.r27.u64;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x826f3614
	if (!ctx.cr6.eq) goto loc_826F3614;
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r7,4(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x826F3660;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// li r8,1
	ctx.r8.s64 = 1;
	// lwz r5,16(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r6,r11,-18700
	ctx.r6.s64 = ctx.r11.s64 + -18700;
	// lwz r4,36(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// li r7,3
	ctx.r7.s64 = 3;
	// addi r3,r11,-14224
	ctx.r3.s64 = ctx.r11.s64 + -14224;
	// bl 0x825456f0
	ctx.lr = 0x826F3684;
	sub_825456F0(ctx, base);
	// lwz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,4(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 4);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x826F369C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// li r29,8
	ctx.r29.s64 = 8;
	// addi r30,r11,-17744
	ctx.r30.s64 = ctx.r11.s64 + -17744;
loc_826F36A8:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r8,1
	ctx.r8.s64 = 1;
	// lwz r5,16(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,36(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// lwz r7,308(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 308);
	// lwz r6,304(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 304);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x826F36D0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r8,4(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x826F36E8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r30,r30,384
	ctx.r30.s64 = ctx.r30.s64 + 384;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x826f36a8
	if (!ctx.cr6.eq) goto loc_826F36A8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826f7710
	ctx.lr = 0x826F3700;
	sub_826F7710(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826f7388
	ctx.lr = 0x826F3708;
	sub_826F7388(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826F7A48) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x826F7A50;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r11,24504(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24504);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// beq cr6,0x826f7c58
	if (ctx.cr6.eq) goto loc_826F7C58;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lbz r11,20227(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 20227);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// lis r11,-31916
	ctx.r11.s64 = -2091646976;
	// addi r27,r11,-16384
	ctx.r27.s64 = ctx.r11.s64 + -16384;
	// bne cr6,0x826f7a8c
	if (!ctx.cr6.eq) goto loc_826F7A8C;
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// addi r4,r11,9968
	ctx.r4.s64 = ctx.r11.s64 + 9968;
	// bl 0x82723580
	ctx.lr = 0x826F7A8C;
	sub_82723580(ctx, base);
loc_826F7A8C:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r28,r11,27184
	ctx.r28.s64 = ctx.r11.s64 + 27184;
	// lbz r10,0(r28)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r28.u32 + 0);
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// bne cr6,0x826f7b24
	if (!ctx.cr6.eq) goto loc_826F7B24;
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// li r29,26
	ctx.r29.s64 = 26;
	// addi r11,r11,-17640
	ctx.r11.s64 = ctx.r11.s64 + -17640;
	// addi r31,r11,12
	ctx.r31.s64 = ctx.r11.s64 + 12;
loc_826F7AB0:
	// lwz r9,-12(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + -12);
	// lhz r7,6(r28)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r28.u32 + 6);
	// cmpw cr6,r9,r7
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r7.s32, ctx.xer);
	// bne cr6,0x826f7b14
	if (!ctx.cr6.eq) goto loc_826F7B14;
	// lwz r6,-8(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + -8);
	// lwz r5,16(r28)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
	// cmpw cr6,r6,r5
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r5.s32, ctx.xer);
	// bne cr6,0x826f7b14
	if (!ctx.cr6.eq) goto loc_826F7B14;
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r30,-4(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x826f7af4
	if (ctx.cr6.eq) goto loc_826F7AF4;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r10,100(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 100);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x826F7AF4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_826F7AF4:
	// lwz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x826f7b14
	if (ctx.cr6.eq) goto loc_826F7B14;
	// lwz r9,0(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r8,112(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 112);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x826F7B14;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_826F7B14:
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r31,r31,20
	ctx.r31.s64 = ctx.r31.s64 + 20;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x826f7ab0
	if (!ctx.cr6.eq) goto loc_826F7AB0;
loc_826F7B24:
	// bl 0x826f57d8
	ctx.lr = 0x826F7B28;
	sub_826F57D8(ctx, base);
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// li r31,99
	ctx.r31.s64 = 99;
	// addi r30,r11,-17120
	ctx.r30.s64 = ctx.r11.s64 + -17120;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stw r3,30432(r11)
	REX_STORE_U32(ctx.r11.u32 + 30432, ctx.r3.u32);
loc_826F7B3C:
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,32(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 32);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x826F7B50;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x826f7b3c
	if (!ctx.cr6.eq) goto loc_826F7B3C;
	// lbz r5,0(r28)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r28.u32 + 0);
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// bne cr6,0x826f7c38
	if (!ctx.cr6.eq) goto loc_826F7C38;
	// lhz r4,6(r28)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r28.u32 + 6);
	// cmplwi cr6,r4,55
	ctx.cr6.Compare<u32>(ctx.r4.u32, 55, ctx.xer);
	// bne cr6,0x826f7c38
	if (!ctx.cr6.eq) goto loc_826F7C38;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r3,7995(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 7995);
	// lis r11,-31915
	ctx.r11.s64 = -2091581440;
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// addi r31,r11,-31920
	ctx.r31.s64 = ctx.r11.s64 + -31920;
	// bne cr6,0x826f7b9c
	if (!ctx.cr6.eq) goto loc_826F7B9C;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827220a8
	ctx.lr = 0x826F7B9C;
	sub_827220A8(ctx, base);
loc_826F7B9C:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,48(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// lwz r11,300(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 300);
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// stw r11,300(r31)
	REX_STORE_U32(ctx.r31.u32 + 300, ctx.r11.u32);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x826F7BBC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-31917
	ctx.r11.s64 = -2091712512;
	// lis r28,-31974
	ctx.r28.s64 = -2095448064;
	// addi r30,r11,24720
	ctx.r30.s64 = ctx.r11.s64 + 24720;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// addi r29,r11,-19040
	ctx.r29.s64 = ctx.r11.s64 + -19040;
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r5,-19684(r28)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32 + -19684);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lvx128 v1,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82722440
	ctx.lr = 0x826F7BE8;
	sub_82722440(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827227b8
	ctx.lr = 0x826F7BF4;
	sub_827227B8(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r9,48(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// lwz r11,300(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 300);
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// stw r11,300(r31)
	REX_STORE_U32(ctx.r31.u32 + 300, ctx.r11.u32);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x826F7C14;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// lvx128 v1,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,-19684(r28)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32 + -19684);
	// bl 0x82722440
	ctx.lr = 0x826F7C2C;
	sub_82722440(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827227b8
	ctx.lr = 0x826F7C38;
	sub_827227B8(ctx, base);
loc_826F7C38:
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// lwz r8,48(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// lwz r11,300(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 300);
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// stw r11,300(r27)
	REX_STORE_U32(ctx.r27.u32 + 300, ctx.r11.u32);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x826F7C58;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_826F7C58:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827054B8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x827054C0;
	__savegprlr_28(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// lbz r11,27184(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 27184);
	// lfs f5,-11580(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f5.f64 = f64(temp.f32);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// addi r29,r11,19748
	ctx.r29.s64 = ctx.r11.s64 + 19748;
	// beq cr6,0x827056a8
	if (ctx.cr6.eq) goto loc_827056A8;
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// addi r30,r11,-12016
	ctx.r30.s64 = ctx.r11.s64 + -12016;
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r7,r11,-30952
	ctx.r7.s64 = ctx.r11.s64 + -30952;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r4,-13977(r10)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r10.u32 + -13977);
	// addi r6,r30,3868
	ctx.r6.s64 = ctx.r30.s64 + 3868;
	// addi r5,r11,23748
	ctx.r5.s64 = ctx.r11.s64 + 23748;
loc_82705508:
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// blt cr6,0x82705578
	if (ctx.cr6.lt) goto loc_82705578;
	// cmpwi cr6,r31,5
	ctx.cr6.Compare<i32>(ctx.r31.s32, 5, ctx.xer);
	// bge cr6,0x82705578
	if (!ctx.cr6.lt) goto loc_82705578;
	// lbz r10,-32(r6)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r6.u32 + -32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82705578
	if (ctx.cr6.eq) goto loc_82705578;
	// lbz r9,-29(r6)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r6.u32 + -29);
	// cmplwi cr6,r9,3
	ctx.cr6.Compare<u32>(ctx.r9.u32, 3, ctx.xer);
	// bne cr6,0x82705578
	if (!ctx.cr6.eq) goto loc_82705578;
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
	// ble cr6,0x82705578
	if (!ctx.cr6.gt) goto loc_82705578;
	// lwz r8,0(r6)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// lwzx r11,r11,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
loc_82705558:
	// lhz r28,0(r11)
	ctx.r28.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// extsh r28,r28
	ctx.r28.s64 = ctx.r28.s16;
	// cmpw cr6,r8,r28
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r28.s32, ctx.xer);
	// beq cr6,0x827056a8
	if (ctx.cr6.eq) goto loc_827056A8;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// cmpw cr6,r10,r9
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x82705558
	if (ctx.cr6.lt) goto loc_82705558;
loc_82705578:
	// addi r6,r6,4336
	ctx.r6.s64 = ctx.r6.s64 + 4336;
	// addi r8,r30,25548
	ctx.r8.s64 = ctx.r30.s64 + 25548;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpw cr6,r6,r8
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r8.s32, ctx.xer);
	// blt cr6,0x82705508
	if (ctx.cr6.lt) goto loc_82705508;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lfs f13,-14960(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + -14960);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// addi r6,r11,-12560
	ctx.r6.s64 = ctx.r11.s64 + -12560;
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// addi r7,r6,48
	ctx.r7.s64 = ctx.r6.s64 + 48;
	// lfs f12,-32604(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -32604);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f11,-25000(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -25000);
	ctx.f11.f64 = f64(temp.f32);
loc_827055AC:
	// lwz r8,-4(r7)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r7.u32 + -4);
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// ble cr6,0x82705698
	if (!ctx.cr6.gt) goto loc_82705698;
	// lwz r5,68(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 68);
	// cmpw cr6,r8,r5
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r5.s32, ctx.xer);
	// bge cr6,0x82705698
	if (!ctx.cr6.lt) goto loc_82705698;
	// lfs f0,0(r7)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f5
	ctx.cr6.Compare(ctx.f0.f64, ctx.f5.f64);
	// ble cr6,0x827055d8
	if (!ctx.cr6.gt) goto loc_827055D8;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
	// b 0x827055dc
	goto loc_827055DC;
loc_827055D8:
	// fmr f0,f5
	ctx.f0.f64 = ctx.f5.f64;
loc_827055DC:
	// addic. r11,r8,-3
	ctx.xer.ca = ctx.r8.u32 > 2;
	ctx.r11.s64 = ctx.r8.s64 + -3;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble 0x827055f8
	if (!ctx.cr0.gt) goto loc_827055F8;
	// lwz r10,112(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f10,r11,r10
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	ctx.f10.f64 = f64(temp.f32);
	// fnmsubs f9,f0,f13,f10
	ctx.f9.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f13.f64, -ctx.f10.f64)));
	// stfsx f9,r11,r10
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, temp.u32);
loc_827055F8:
	// addic. r11,r8,-2
	ctx.xer.ca = ctx.r8.u32 > 1;
	ctx.r11.s64 = ctx.r8.s64 + -2;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble 0x82705614
	if (!ctx.cr0.gt) goto loc_82705614;
	// lwz r10,112(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f8,r11,r10
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	ctx.f8.f64 = f64(temp.f32);
	// fnmsubs f7,f0,f12,f8
	ctx.f7.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f12.f64, -ctx.f8.f64)));
	// stfsx f7,r11,r10
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, temp.u32);
loc_82705614:
	// lwz r10,112(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// rlwinm r11,r8,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r8,2
	ctx.r9.s64 = ctx.r8.s64 + 2;
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lfs f6,-4(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -4);
	ctx.f6.f64 = f64(temp.f32);
	// fsubs f4,f6,f0
	ctx.f4.f64 = f64(f32(ctx.f6.f64 - ctx.f0.f64));
	// stfs f4,-4(r10)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r10.u32 + -4, temp.u32);
	// lwz r10,112(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// lfsx f3,r11,r10
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	ctx.f3.f64 = f64(temp.f32);
	// fsubs f2,f3,f0
	ctx.f2.f64 = f64(f32(ctx.f3.f64 - ctx.f0.f64));
	// stfsx f2,r11,r10
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, temp.u32);
	// lwz r10,112(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lfs f1,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// fsubs f10,f1,f0
	ctx.f10.f64 = f64(f32(ctx.f1.f64 - ctx.f0.f64));
	// stfs f10,4(r11)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// lwz r4,68(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 68);
	// cmpw cr6,r9,r4
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r4.s32, ctx.xer);
	// bgt cr6,0x82705674
	if (ctx.cr6.gt) goto loc_82705674;
	// lwz r10,112(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// rlwinm r11,r9,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f9,r11,r10
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	ctx.f9.f64 = f64(temp.f32);
	// fnmsubs f8,f0,f12,f9
	ctx.f8.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f12.f64, -ctx.f9.f64)));
	// stfsx f8,r11,r10
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, temp.u32);
loc_82705674:
	// lwz r10,68(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 68);
	// addi r11,r8,3
	ctx.r11.s64 = ctx.r8.s64 + 3;
	// cmpw cr6,r11,r10
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
	// bgt cr6,0x82705698
	if (ctx.cr6.gt) goto loc_82705698;
	// lwz r10,112(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f7,r11,r10
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	ctx.f7.f64 = f64(temp.f32);
	// fnmsubs f6,f0,f13,f7
	ctx.f6.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f13.f64, -ctx.f7.f64)));
	// stfsx f6,r11,r10
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, temp.u32);
loc_82705698:
	// addi r7,r7,64
	ctx.r7.s64 = ctx.r7.s64 + 64;
	// addi r9,r6,176
	ctx.r9.s64 = ctx.r6.s64 + 176;
	// cmpw cr6,r7,r9
	ctx.cr6.Compare<i32>(ctx.r7.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x827055ac
	if (ctx.cr6.lt) goto loc_827055AC;
loc_827056A8:
	// lwz r7,68(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 68);
	// li r8,1
	ctx.r8.s64 = 1;
	// lwz r10,112(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// cmpwi cr6,r7,1
	ctx.cr6.Compare<i32>(ctx.r7.s32, 1, ctx.xer);
	// ble cr6,0x8270575c
	if (!ctx.cr6.gt) goto loc_8270575C;
	// lis r30,-32233
	ctx.r30.s64 = -2112421888;
	// lis r31,-32212
	ctx.r31.s64 = -2111045632;
	// lis r4,-32251
	ctx.r4.s64 = -2113601536;
	// lis r5,-32212
	ctx.r5.s64 = -2111045632;
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lfs f12,-3428(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + -3428);
	ctx.f12.f64 = f64(temp.f32);
	// lis r9,-32214
	ctx.r9.s64 = -2111176704;
	// lfd f7,-14096(r31)
	ctx.f7.u64 = REX_LOAD_U64(ctx.r31.u32 + -14096);
	// lfs f8,1116(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 1116);
	ctx.f8.f64 = f64(temp.f32);
	// li r11,4
	ctx.r11.s64 = 4;
	// lfd f9,-14088(r5)
	ctx.f9.u64 = REX_LOAD_U64(ctx.r5.u32 + -14088);
	// lfs f10,-14260(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + -14260);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f11,-14772(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -14772);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f13,-19184(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -19184);
	ctx.f13.f64 = f64(temp.f32);
loc_827056F8:
	// lfs f4,8(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 8);
	ctx.f4.f64 = f64(temp.f32);
	// lwz r9,116(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 116);
	// lfs f3,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f3.f64 = f64(temp.f32);
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// fadds f2,f4,f3
	ctx.f2.f64 = f64(f32(ctx.f4.f64 + ctx.f3.f64));
	// lfs f1,4(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// lfsx f0,r11,r9
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f4,f0,f11
	ctx.f4.f64 = f64(f32(ctx.f0.f64 * ctx.f11.f64));
	// fnmsubs f6,f1,f13,f2
	ctx.f6.f64 = f64(f32(-std::fma(ctx.f1.f64, ctx.f13.f64, -ctx.f2.f64)));
	// fmsubs f3,f6,f12,f4
	ctx.f3.f64 = f64(f32(std::fma(ctx.f6.f64, ctx.f12.f64, -ctx.f4.f64)));
	// fadds f2,f3,f0
	ctx.f2.f64 = f64(f32(ctx.f3.f64 + ctx.f0.f64));
	// stfsx f2,r11,r9
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r11.u32 + ctx.r9.u32, temp.u32);
	// lwz r6,116(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 116);
	// mr r5,r6
	ctx.r5.u64 = ctx.r6.u64;
	// lfsx f0,r11,r6
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r6.u32);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f1,f0,f10
	ctx.f1.f64 = f64(f32(ctx.f0.f64 - ctx.f10.f64));
	// fsel f0,f1,f0,f9
	ctx.f0.f64 = ctx.f1.f64 >= 0.0 ? ctx.f0.f64 : ctx.f9.f64;
	// fsubs f6,f0,f8
	ctx.f6.f64 = f64(f32(ctx.f0.f64 - ctx.f8.f64));
	// fsel f0,f6,f7,f0
	ctx.f0.f64 = ctx.f6.f64 >= 0.0 ? ctx.f7.f64 : ctx.f0.f64;
	// stfsx f0,r11,r5
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + ctx.r5.u32, temp.u32);
	// lwz r4,68(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 68);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmpw cr6,r8,r4
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r4.s32, ctx.xer);
	// blt cr6,0x827056f8
	if (ctx.cr6.lt) goto loc_827056F8;
loc_8270575C:
	// lwz r11,68(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 68);
	// li r9,1
	ctx.r9.s64 = 1;
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// ble cr6,0x82705808
	if (!ctx.cr6.gt) goto loc_82705808;
	// lis r31,-32212
	ctx.r31.s64 = -2111045632;
	// lfs f11,0(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// lis r4,-32212
	ctx.r4.s64 = -2111045632;
	// lis r5,-32212
	ctx.r5.s64 = -2111045632;
	// lis r6,-32067
	ctx.r6.s64 = -2101542912;
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// lfd f6,-13424(r31)
	ctx.f6.u64 = REX_LOAD_U64(ctx.r31.u32 + -13424);
	// lis r10,-32067
	ctx.r10.s64 = -2101542912;
	// lfs f7,-14768(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + -14768);
	ctx.f7.f64 = f64(temp.f32);
	// lfd f8,-13432(r5)
	ctx.f8.u64 = REX_LOAD_U64(ctx.r5.u32 + -13432);
	// li r11,4
	ctx.r11.s64 = 4;
	// lfs f9,-28320(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + -28320);
	ctx.f9.f64 = f64(temp.f32);
	// lfd f10,-13440(r7)
	ctx.f10.u64 = REX_LOAD_U64(ctx.r7.u32 + -13440);
	// lfd f12,-13448(r8)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r8.u32 + -13448);
	// lfs f13,-19372(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -19372);
	ctx.f13.f64 = f64(temp.f32);
loc_827057AC:
	// lwz r8,116(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 116);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// lwz r10,112(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// lfsx f0,r8,r11
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + ctx.r11.u32);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f3,f0,f13
	ctx.f3.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// lfsx f4,r10,r11
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	ctx.f4.f64 = f64(temp.f32);
	// fsel f0,f3,f0,f12
	ctx.f0.f64 = ctx.f3.f64 >= 0.0 ? ctx.f0.f64 : ctx.f12.f64;
	// fsubs f2,f0,f11
	ctx.f2.f64 = f64(f32(ctx.f0.f64 - ctx.f11.f64));
	// fsel f0,f2,f10,f0
	ctx.f0.f64 = ctx.f2.f64 >= 0.0 ? ctx.f10.f64 : ctx.f0.f64;
	// fadds f1,f4,f0
	ctx.f1.f64 = f64(f32(ctx.f4.f64 + ctx.f0.f64));
	// stfsx f1,r10,r11
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r10.u32 + ctx.r11.u32, temp.u32);
	// lwz r7,112(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// mr r6,r7
	ctx.r6.u64 = ctx.r7.u64;
	// lfsx f0,r7,r11
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + ctx.r11.u32);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f4,f0,f9
	ctx.f4.f64 = f64(f32(ctx.f0.f64 - ctx.f9.f64));
	// fsel f0,f4,f0,f8
	ctx.f0.f64 = ctx.f4.f64 >= 0.0 ? ctx.f0.f64 : ctx.f8.f64;
	// fsubs f3,f0,f7
	ctx.f3.f64 = f64(f32(ctx.f0.f64 - ctx.f7.f64));
	// fsel f0,f3,f6,f0
	ctx.f0.f64 = ctx.f3.f64 >= 0.0 ? ctx.f6.f64 : ctx.f0.f64;
	// stfsx f0,r6,r11
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r6.u32 + ctx.r11.u32, temp.u32);
	// lwz r5,68(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 68);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmpw cr6,r9,r5
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r5.s32, ctx.xer);
	// blt cr6,0x827057ac
	if (ctx.cr6.lt) goto loc_827057AC;
loc_82705808:
	// lwz r4,112(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// stfs f5,0(r4)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r4.u32 + 0, temp.u32);
	// lwz r11,116(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 116);
	// stfs f5,0(r11)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// lwz r10,68(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 68);
	// lwz r9,112(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 112);
	// rlwinm r8,r10,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// stfsx f5,r8,r9
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r8.u32 + ctx.r9.u32, temp.u32);
	// lwz r7,68(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 68);
	// lwz r6,116(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 116);
	// rlwinm r5,r7,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// stfsx f5,r5,r6
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r5.u32 + ctx.r6.u32, temp.u32);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82722830) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lwz r11,300(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 300);
	// addi r11,r11,76
	ctx.r11.s64 = ctx.r11.s64 + 76;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfsx f0,r10,r3
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r3.u32);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r11,16(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// fmuls f1,f0,f1
	ctx.f1.f64 = f64(f32(ctx.f0.f64 * ctx.f1.f64));
	// li r7,0
	ctx.r7.s64 = 0;
	// lwz r9,32(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x82722884
	if (!ctx.cr6.eq) goto loc_82722884;
	// lwz r8,24(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r3,r3,32
	ctx.r3.s64 = ctx.r3.s64 + 32;
	// lwz r5,0(r8)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// lhz r4,30(r5)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r5.u32 + 30);
	// extsh r4,r4
	ctx.r4.s64 = ctx.r4.s16;
	// b 0x82574268
	REX_MUSTTAIL return sub_82574268(ctx, base);
loc_82722884:
	// lwz r11,16(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// addi r3,r3,32
	ctx.r3.s64 = ctx.r3.s64 + 32;
	// lwz r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// lwz r6,32(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lhz r8,30(r9)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r9.u32 + 30);
	// extsh r4,r8
	ctx.r4.s64 = ctx.r8.s16;
	// b 0x82574268
	REX_MUSTTAIL return sub_82574268(ctx, base);
}

DEFINE_REX_FUNC(sub_82725978) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lis r9,255
	ctx.r9.s64 = 16711680;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// li r7,30
	ctx.r7.s64 = 30;
	// lwz r31,3864(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 3864);
	// li r6,1100
	ctx.r6.s64 = 1100;
	// li r5,160
	ctx.r5.s64 = 160;
	// addi r11,r31,-1100
	ctx.r11.s64 = ctx.r31.s64 + -1100;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// srawi r10,r11,1
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1) != 0);
	ctx.r10.s64 = ctx.r11.s32 >> 1;
	// ori r11,r9,65535
	ctx.r11.u64 = ctx.r9.u64 | 65535;
	// addze r4,r10
	temp.s64 = ctx.r10.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r10.u32;
	ctx.r4.s64 = temp.s64;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// lis r11,-32513
	ctx.r11.s64 = -2130771968;
	// ori r11,r11,65535
	ctx.r11.u64 = ctx.r11.u64 | 65535;
	// stw r11,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r11.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// bl 0x8238b240
	ctx.lr = 0x827259DC;
	sub_8238B240(ctx, base);
	// li r10,5
	ctx.r10.s64 = 5;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stb r10,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r10.u8);
	// bl 0x823b9288
	ctx.lr = 0x827259EC;
	sub_823B9288(ctx, base);
	// extsb r9,r30
	ctx.r9.s64 = ctx.r30.s8;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,-11628
	ctx.r11.s64 = ctx.r11.s64 + -11628;
	// li r4,255
	ctx.r4.s64 = 255;
	// lwzx r3,r8,r11
	ctx.r3.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r11.u32);
	// bl 0x82388170
	ctx.lr = 0x82725A08;
	sub_82388170(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// srawi r7,r31,1
	ctx.xer.ca = (ctx.r31.s32 < 0) & ((ctx.r31.u32 & 0x1) != 0);
	ctx.r7.s64 = ctx.r31.s32 >> 1;
	// addi r31,r11,21068
	ctx.r31.s64 = ctx.r11.s64 + 21068;
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// stw r5,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r5.u32);
	// addze r6,r7
	temp.s64 = ctx.r7.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r7.u32;
	ctx.r6.s64 = temp.s64;
	// lbz r9,118(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 118);
	// li r5,36
	ctx.r5.s64 = 36;
	// extsw r4,r6
	ctx.r4.s64 = ctx.r6.s32;
	// clrlwi r8,r9,27
	ctx.r8.u64 = ctx.r9.u32 & 0x1F;
	// lfs f0,5216(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 5216);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lfs f0,-11580(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// ori r9,r8,32
	ctx.r9.u64 = ctx.r8.u64 | 32;
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// stfs f0,120(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// lfs f0,1876(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 1876);
	ctx.f0.f64 = f64(temp.f32);
	// std r4,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r4.u64);
	// stfs f0,124(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// sth r5,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r5.u16);
	// lis r5,-24544
	ctx.r5.s64 = -1608515584;
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// li r4,0
	ctx.r4.s64 = 0;
	// lfs f0,-31816(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -31816);
	ctx.f0.f64 = f64(temp.f32);
	// lbz r10,119(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// stfs f0,128(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// ori r10,r10,16
	ctx.r10.u64 = ctx.r10.u64 | 16;
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// clrlwi r7,r10,24
	ctx.r7.u64 = ctx.r10.u32 & 0xFF;
	// li r10,264
	ctx.r10.s64 = 264;
	// ori r8,r7,32
	ctx.r8.u64 = ctx.r7.u64 | 32;
	// sth r10,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r10.u16);
	// ori r10,r5,8224
	ctx.r10.u64 = ctx.r5.u64 | 8224;
	// andi. r6,r9,230
	ctx.r6.u64 = ctx.r9.u64 & 230;
	ctx.cr0.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// stb r8,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r8.u8);
	// li r9,2
	ctx.r9.s64 = 2;
	// ori r7,r6,1
	ctx.r7.u64 = ctx.r6.u64 | 1;
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// li r6,64
	ctx.r6.s64 = 64;
	// stfs f12,104(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// stw r10,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r10.u32);
	// stb r9,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r9.u8);
	// stb r7,118(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 118, ctx.r7.u8);
	// stb r6,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r6.u8);
	// bl 0x823bb568
	ctx.lr = 0x82725ACC;
	sub_823BB568(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// li r9,-1
	ctx.r9.s64 = -1;
	// lfs f0,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lfs f0,1876(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 1876);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,128(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, temp.u32);
	// stw r9,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r9.u32);
	// bl 0x823bb568
	ctx.lr = 0x82725AF0;
	sub_823BB568(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82731BB8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// cmplw cr6,r3,r4
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r4.u32, ctx.xer);
	// beq cr6,0x82731bd0
	if (ctx.cr6.eq) goto loc_82731BD0;
	// cmplw cr6,r3,r5
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r5.u32, ctx.xer);
	// beq cr6,0x82731bd0
	if (ctx.cr6.eq) goto loc_82731BD0;
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// b 0x82731bd8
	goto loc_82731BD8;
loc_82731BD0:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r9,r11,-4416
	ctx.r9.s64 = ctx.r11.s64 + -4416;
loc_82731BD8:
	// li r11,3
	ctx.r11.s64 = 3;
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// addi r11,r5,4
	ctx.r11.s64 = ctx.r5.s64 + 4;
loc_82731BE8:
	// lfs f0,0(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,16(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 16);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f12,f13,f0
	ctx.f12.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// lfs f9,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f11,32(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 32);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f7,-4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f10,0(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 0);
	ctx.f10.f64 = f64(temp.f32);
	// fmadds f8,f9,f11,f12
	ctx.f8.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f11.f64, ctx.f12.f64)));
	// fmadds f6,f7,f10,f8
	ctx.f6.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f10.f64, ctx.f8.f64)));
	// stfs f6,0(r10)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r10.u32 + 0, temp.u32);
	// lfs f5,-4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f4,4(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 4);
	ctx.f4.f64 = f64(temp.f32);
	// fmuls f3,f5,f4
	ctx.f3.f64 = f64(f32(ctx.f5.f64 * ctx.f4.f64));
	// lfs f2,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,36(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 36);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f0,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,20(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 20);
	ctx.f13.f64 = f64(temp.f32);
	// fmadds f12,f2,f1,f3
	ctx.f12.f64 = f64(f32(std::fma(ctx.f2.f64, ctx.f1.f64, ctx.f3.f64)));
	// fmadds f11,f0,f13,f12
	ctx.f11.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f13.f64, ctx.f12.f64)));
	// stfs f11,4(r10)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r10.u32 + 4, temp.u32);
	// lfs f10,-4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f9,8(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 8);
	ctx.f9.f64 = f64(temp.f32);
	// fmuls f8,f10,f9
	ctx.f8.f64 = f64(f32(ctx.f10.f64 * ctx.f9.f64));
	// lfs f7,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f6,40(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 40);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f5,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f5.f64 = f64(temp.f32);
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// lfs f4,24(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 24);
	ctx.f4.f64 = f64(temp.f32);
	// fmadds f3,f7,f6,f8
	ctx.f3.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f6.f64, ctx.f8.f64)));
	// fmadds f2,f5,f4,f3
	ctx.f2.f64 = f64(f32(std::fma(ctx.f5.f64, ctx.f4.f64, ctx.f3.f64)));
	// stfs f2,8(r10)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r10.u32 + 8, temp.u32);
	// addi r10,r10,12
	ctx.r10.s64 = ctx.r10.s64 + 12;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82731be8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82731BE8;
	// cmplw cr6,r3,r9
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r9.u32, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r6,0(r9)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// addi r11,r9,16
	ctx.r11.s64 = ctx.r9.s64 + 16;
	// addi r8,r9,32
	ctx.r8.s64 = ctx.r9.s64 + 32;
	// addi r10,r3,16
	ctx.r10.s64 = ctx.r3.s64 + 16;
	// addi r7,r3,32
	ctx.r7.s64 = ctx.r3.s64 + 32;
	// stw r6,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r6.u32);
	// lwz r5,4(r9)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// stw r5,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r5.u32);
	// lwz r4,8(r9)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// stw r4,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r4.u32);
	// lwz r9,12(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
	// stw r9,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r9.u32);
	// lwz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r6,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r6.u32);
	// lwz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r5,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r5.u32);
	// lwz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r4,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r4.u32);
	// lwz r3,12(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r3,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r3.u32);
	// lwz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// stw r11,0(r7)
	REX_STORE_U32(ctx.r7.u32 + 0, ctx.r11.u32);
	// lwz r10,4(r8)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// stw r10,4(r7)
	REX_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// lwz r9,8(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 8);
	// stw r9,8(r7)
	REX_STORE_U32(ctx.r7.u32 + 8, ctx.r9.u32);
	// lwz r8,12(r8)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// stw r8,12(r7)
	REX_STORE_U32(ctx.r7.u32 + 12, ctx.r8.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82739650) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r10,r10,-24432
	ctx.r10.s64 = ctx.r10.s64 + -24432;
	// lwz r11,196(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 196);
	// stw r10,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// addic. r10,r10,-1
	ctx.xer.ca = ctx.r10.u32 > 0;
	ctx.r10.s64 = ctx.r10.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// bne 0x8273968c
	if (!ctx.cr0.eq) goto loc_8273968C;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r9,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r9.u32);
loc_8273968C:
	// lis r11,-32224
	ctx.r11.s64 = -2111832064;
	// clrlwi r8,r4,31
	ctx.r8.u64 = ctx.r4.u32 & 0x1;
	// addi r11,r11,-1616
	ctx.r11.s64 = ctx.r11.s64 + -1616;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// beq cr6,0x827396b0
	if (ctx.cr6.eq) goto loc_827396B0;
	// bl 0x82a005d0
	ctx.lr = 0x827396AC;
	sub_82A005D0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_827396B0:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8273FCA8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x8273FCB0;
	__savegprlr_26(ctx, base);
	// addi r12,r1,-56
	ctx.r12.s64 = ctx.r1.s64 + -56;
	// bl 0x82a03a78
	ctx.lr = 0x8273FCB8;
	__savefpr_28(ctx, base);
	// stwu r1,-320(r1)
	ea = -320 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// fmr f30,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f30.f64 = ctx.f1.f64;
	// li r31,0
	ctx.r31.s64 = 0;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lwz r11,30500(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 30500);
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
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r9,r10,r11
	ctx.r9.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,2532(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 2532);
	// stw r31,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r8,r11,12
	ctx.r8.s64 = ctx.r11.s64 + 12;
	// stw r8,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r8.u32);
	// bl 0x826a23c8
	ctx.lr = 0x8273FD0C;
	sub_826A23C8(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r7,2
	ctx.r7.s64 = 2;
	// li r27,1
	ctx.r27.s64 = 1;
	// li r26,6
	ctx.r26.s64 = 6;
	// lfs f0,-11984(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11984);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// li r6,22
	ctx.r6.s64 = 22;
	// addi r29,r11,-28180
	ctx.r29.s64 = ctx.r11.s64 + -28180;
	// stw r7,116(r4)
	REX_STORE_U32(ctx.r4.u32 + 116, ctx.r7.u32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// stw r27,28(r4)
	REX_STORE_U32(ctx.r4.u32 + 28, ctx.r27.u32);
	// li r5,26
	ctx.r5.s64 = 26;
	// stfs f0,44(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 44, temp.u32);
	// addi r28,r11,4788
	ctx.r28.s64 = ctx.r11.s64 + 4788;
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lfs f31,16600(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 16600);
	ctx.f31.f64 = f64(temp.f32);
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// stfs f31,84(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 84, temp.u32);
	// stw r26,36(r4)
	REX_STORE_U32(ctx.r4.u32 + 36, ctx.r26.u32);
	// stw r31,76(r4)
	REX_STORE_U32(ctx.r4.u32 + 76, ctx.r31.u32);
	// stw r6,40(r4)
	REX_STORE_U32(ctx.r4.u32 + 40, ctx.r6.u32);
	// lfs f13,-7224(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + -7224);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r31,80(r4)
	REX_STORE_U32(ctx.r4.u32 + 80, ctx.r31.u32);
	// stfs f13,48(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 48, temp.u32);
	// stfs f31,88(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 88, temp.u32);
	// stw r27,68(r4)
	REX_STORE_U32(ctx.r4.u32 + 68, ctx.r27.u32);
	// stw r31,108(r4)
	REX_STORE_U32(ctx.r4.u32 + 108, ctx.r31.u32);
	// fmuls f10,f30,f12
	ctx.f10.f64 = f64(f32(ctx.f30.f64 * ctx.f12.f64));
	// stw r5,72(r4)
	REX_STORE_U32(ctx.r4.u32 + 72, ctx.r5.u32);
	// lfs f12,22280(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 22280);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f29,-14760(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14760);
	ctx.f29.f64 = f64(temp.f32);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// stw r31,112(r4)
	REX_STORE_U32(ctx.r4.u32 + 112, ctx.r31.u32);
	// stfs f10,64(r4)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r4.u32 + 64, temp.u32);
	// stfs f31,104(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 104, temp.u32);
	// stfs f12,60(r4)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r4.u32 + 60, temp.u32);
	// stfs f31,100(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 100, temp.u32);
	// lfs f28,-25028(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -25028);
	ctx.f28.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f29,52(r4)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r4.u32 + 52, temp.u32);
	// stfs f28,92(r4)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r4.u32 + 92, temp.u32);
	// stfs f31,12(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 12, temp.u32);
	// stfs f31,20(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 20, temp.u32);
	// lfs f11,-9016(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9016);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,16(r4)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r4.u32 + 16, temp.u32);
	// lfs f0,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f9,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f9.f64 = f64(temp.f32);
	// stfs f9,0(r4)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r4.u32 + 0, temp.u32);
	// stfs f0,8(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 8, temp.u32);
	// stfs f13,4(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 4, temp.u32);
	// bl 0x826a2468
	ctx.lr = 0x8273FDE8;
	sub_826A2468(ctx, base);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x826a23c8
	ctx.lr = 0x8273FDF4;
	sub_826A23C8(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r3,3
	ctx.r3.s64 = 3;
	// stw r3,116(r4)
	REX_STORE_U32(ctx.r4.u32 + 116, ctx.r3.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r27,28(r4)
	REX_STORE_U32(ctx.r4.u32 + 28, ctx.r27.u32);
	// lis r10,-32067
	ctx.r10.s64 = -2101542912;
	// li r9,35
	ctx.r9.s64 = 35;
	// li r8,18
	ctx.r8.s64 = 18;
	// li r7,100
	ctx.r7.s64 = 100;
	// lfs f13,-10924(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10924);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f11,18928(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 18928);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r11,r11,28188
	ctx.r11.s64 = ctx.r11.s64 + 28188;
	// stfs f13,44(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 44, temp.u32);
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// lfs f0,-14732(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14732);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f12,1160(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1160);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f13,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f12,84(r4)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r4.u32 + 84, temp.u32);
	// stw r26,36(r4)
	REX_STORE_U32(ctx.r4.u32 + 36, ctx.r26.u32);
	// stw r31,76(r4)
	REX_STORE_U32(ctx.r4.u32 + 76, ctx.r31.u32);
	// stw r9,40(r4)
	REX_STORE_U32(ctx.r4.u32 + 40, ctx.r9.u32);
	// stw r31,80(r4)
	REX_STORE_U32(ctx.r4.u32 + 80, ctx.r31.u32);
	// stfs f11,48(r4)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r4.u32 + 48, temp.u32);
	// stfs f0,88(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 88, temp.u32);
	// stw r8,68(r4)
	REX_STORE_U32(ctx.r4.u32 + 68, ctx.r8.u32);
	// stw r31,108(r4)
	REX_STORE_U32(ctx.r4.u32 + 108, ctx.r31.u32);
	// lfs f12,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f12.f64 = f64(temp.f32);
	// stw r7,72(r4)
	REX_STORE_U32(ctx.r4.u32 + 72, ctx.r7.u32);
	// lfs f11,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// stw r31,112(r4)
	REX_STORE_U32(ctx.r4.u32 + 112, ctx.r31.u32);
	// stfs f30,64(r4)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r4.u32 + 64, temp.u32);
	// stfs f31,104(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 104, temp.u32);
	// stfs f13,56(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 56, temp.u32);
	// stfs f12,96(r4)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r4.u32 + 96, temp.u32);
	// stfs f11,60(r4)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r4.u32 + 60, temp.u32);
	// stfs f31,100(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 100, temp.u32);
	// stfs f29,52(r4)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r4.u32 + 52, temp.u32);
	// stfs f28,92(r4)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r4.u32 + 92, temp.u32);
	// stfs f31,12(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 12, temp.u32);
	// stfs f0,16(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 16, temp.u32);
	// stfs f31,20(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 20, temp.u32);
	// lfs f8,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f8.f64 = f64(temp.f32);
	// lfs f13,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f13,f8,f13
	ctx.f13.f64 = f64(f32(ctx.f8.f64 + ctx.f13.f64));
	// lfs f7,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,0(r4)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r4.u32 + 0, temp.u32);
	// stfs f13,4(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 4, temp.u32);
	// stfs f0,8(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 8, temp.u32);
	// bl 0x826a2468
	ctx.lr = 0x8273FEC8;
	sub_826A2468(ctx, base);
	// addi r1,r1,320
	ctx.r1.s64 = ctx.r1.s64 + 320;
	// addi r12,r1,-56
	ctx.r12.s64 = ctx.r1.s64 + -56;
	// bl 0x82a03ac4
	ctx.lr = 0x8273FED4;
	__restfpr_28(ctx, base);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8274C280) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8274C288;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// rlwinm r30,r11,0,13,15
	ctx.r30.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x70000;
	// rlwinm. r10,r11,0,6,6
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2000000;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne 0x8274c540
	if (!ctx.cr0.eq) goto loc_8274C540;
	// bl 0x82b5e72c
	ctx.lr = 0x8274C2A4;
	__imp__KeGetCurrentProcessType(ctx, base);
	// cmpwi cr6,r3,2
	ctx.cr6.Compare<i32>(ctx.r3.s32, 2, ctx.xer);
	// beq cr6,0x8274c2b8
	if (ctx.cr6.eq) goto loc_8274C2B8;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lwz r11,1464(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 1464);
	// b 0x8274c2c0
	goto loc_8274C2C0;
loc_8274C2B8:
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lwz r11,1460(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 1460);
loc_8274C2C0:
	// lwz r31,0(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lis r11,1
	ctx.r11.s64 = 65536;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// bne cr6,0x8274c36c
	if (!ctx.cr6.eq) goto loc_8274C36C;
	// lwz r11,4(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x8274c35c
	if (ctx.cr0.eq) goto loc_8274C35C;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x8274c35c
	if (ctx.cr6.eq) goto loc_8274C35C;
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
	// stw r30,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// bl 0x829fd950
	ctx.lr = 0x8274C2F0;
	sub_829FD950(ctx, base);
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// lwz r10,10376(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 10376);
	// rlwinm r11,r11,0,8,12
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xF80000;
	// subf r10,r10,r3
	ctx.r10.u64 = ctx.r3.u64 - ctx.r10.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// cntlzw r10,r10
	ctx.r10.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// rlwinm r9,r10,27,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8274c324
	if (ctx.cr0.eq) goto loc_8274C324;
	// lwz r10,10396(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 10396);
	// b 0x8274c328
	goto loc_8274C328;
loc_8274C324:
	// mr r10,r30
	ctx.r10.u64 = ctx.r30.u64;
loc_8274C328:
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8274c348
	if (ctx.cr6.eq) goto loc_8274C348;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8274c348
	if (ctx.cr6.eq) goto loc_8274C348;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x8274c348
	if (ctx.cr6.eq) goto loc_8274C348;
	// lwz r30,10396(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 10396);
	// stw r30,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
loc_8274C348:
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x8274c35c
	if (ctx.cr6.eq) goto loc_8274C35C;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8275a0b8
	ctx.lr = 0x8274C35C;
	sub_8275A0B8(ctx, base);
loc_8274C35C:
	// lwz r11,12(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 12);
	// lis r4,-20096
	ctx.r4.s64 = -1317011456;
	// rlwinm r3,r11,0,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFC;
	// b 0x8274c4cc
	goto loc_8274C4CC;
loc_8274C36C:
	// lis r11,2
	ctx.r11.s64 = 131072;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// bne cr6,0x8274c410
	if (!ctx.cr6.eq) goto loc_8274C410;
	// lwz r11,4(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x8274c404
	if (ctx.cr0.eq) goto loc_8274C404;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x8274c404
	if (ctx.cr6.eq) goto loc_8274C404;
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
	// stw r30,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// bl 0x829fd950
	ctx.lr = 0x8274C398;
	sub_829FD950(ctx, base);
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// lwz r10,10376(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 10376);
	// rlwinm r11,r11,0,8,12
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xF80000;
	// subf r10,r10,r3
	ctx.r10.u64 = ctx.r3.u64 - ctx.r10.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// cntlzw r10,r10
	ctx.r10.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// rlwinm r9,r10,27,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8274c3cc
	if (ctx.cr0.eq) goto loc_8274C3CC;
	// lwz r10,10396(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 10396);
	// b 0x8274c3d0
	goto loc_8274C3D0;
loc_8274C3CC:
	// mr r10,r30
	ctx.r10.u64 = ctx.r30.u64;
loc_8274C3D0:
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8274c3f0
	if (ctx.cr6.eq) goto loc_8274C3F0;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8274c3f0
	if (ctx.cr6.eq) goto loc_8274C3F0;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x8274c3f0
	if (ctx.cr6.eq) goto loc_8274C3F0;
	// lwz r30,10396(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 10396);
	// stw r30,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
loc_8274C3F0:
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x8274c404
	if (ctx.cr6.eq) goto loc_8274C404;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8275a0b8
	ctx.lr = 0x8274C404;
	sub_8275A0B8(ctx, base);
loc_8274C404:
	// lwz r3,12(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 12);
	// lis r4,-20096
	ctx.r4.s64 = -1317011456;
	// b 0x8274c4cc
	goto loc_8274C4CC;
loc_8274C410:
	// lis r11,3
	ctx.r11.s64 = 196608;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// bne cr6,0x8274c4d4
	if (!ctx.cr6.eq) goto loc_8274C4D4;
	// lwz r11,4(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x8274c4a8
	if (ctx.cr0.eq) goto loc_8274C4A8;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x8274c4a8
	if (ctx.cr6.eq) goto loc_8274C4A8;
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
	// stw r30,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// bl 0x829fd950
	ctx.lr = 0x8274C43C;
	sub_829FD950(ctx, base);
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// lwz r10,10376(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 10376);
	// rlwinm r11,r11,0,8,12
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xF80000;
	// subf r10,r10,r3
	ctx.r10.u64 = ctx.r3.u64 - ctx.r10.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// cntlzw r10,r10
	ctx.r10.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// rlwinm r9,r10,27,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8274c470
	if (ctx.cr0.eq) goto loc_8274C470;
	// lwz r10,10396(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 10396);
	// b 0x8274c474
	goto loc_8274C474;
loc_8274C470:
	// mr r10,r30
	ctx.r10.u64 = ctx.r30.u64;
loc_8274C474:
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8274c494
	if (ctx.cr6.eq) goto loc_8274C494;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8274c494
	if (ctx.cr6.eq) goto loc_8274C494;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x8274c494
	if (ctx.cr6.eq) goto loc_8274C494;
	// lwz r30,10396(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 10396);
	// stw r30,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
loc_8274C494:
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x8274c4a8
	if (ctx.cr6.eq) goto loc_8274C4A8;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8275a0b8
	ctx.lr = 0x8274C4A8;
	sub_8275A0B8(ctx, base);
loc_8274C4A8:
	// lwz r11,20(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 20);
	// lis r30,-20096
	ctx.r30.s64 = -1317011456;
	// lwz r10,36(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 36);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// rlwinm r3,r11,0,0,19
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFF000;
	// rlwinm r31,r10,0,0,19
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFF000;
	// bl 0x82793178
	ctx.lr = 0x8274C4C4;
	sub_82793178(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_8274C4CC:
	// bl 0x82793178
	ctx.lr = 0x8274C4D0;
	sub_82793178(ctx, base);
	// b 0x8274c540
	goto loc_8274C540;
loc_8274C4D4:
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// rlwinm. r11,r11,0,0,0
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80000000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8274c528
	if (ctx.cr0.eq) goto loc_8274C528;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r9,52(r28)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32 + 52);
	// li r10,5120
	ctx.r10.s64 = 5120;
	// clrlwi r29,r9,20
	ctx.r29.u64 = ctx.r9.u32 & 0xFFF;
	// lwz r31,-2888(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + -2888);
	// lwz r11,40(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 40);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// divwu r30,r11,r10
	ctx.r30.u64 = static_cast<u32>(ctx.r10.u32 ? ctx.r11.u32 / ctx.r10.u32 : 0);
	// bl 0x82b5e25c
	ctx.lr = 0x8274C504;
	__imp__RtlEnterCriticalSection(ctx, base);
	// lwz r11,28(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// li r6,0
	ctx.r6.s64 = 0;
	// add r11,r30,r11
	ctx.r11.u64 = ctx.r30.u64 + ctx.r11.u64;
	// add r5,r29,r30
	ctx.r5.u64 = ctx.r29.u64 + ctx.r30.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r11.u32);
	// bl 0x8275c360
	ctx.lr = 0x8274C524;
	sub_8275C360(ctx, base);
	// bl 0x82b5e26c
	ctx.lr = 0x8274C528;
	__imp__RtlLeaveCriticalSection(ctx, base);
loc_8274C528:
	// lwz r11,56(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 56);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8274c540
	if (ctx.cr0.eq) goto loc_8274C540;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,-2892(r10)
	REX_STORE_U32(ctx.r10.u32 + -2892, ctx.r11.u32);
loc_8274C540:
	// lis r4,9344
	ctx.r4.s64 = 612368384;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82793178
	ctx.lr = 0x8274C54C;
	sub_82793178(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82758528) {
	REX_FUNC_PROLOGUE();
	// li r8,1
	ctx.r8.s64 = 1;
	// clrldi r9,r4,32
	ctx.r9.u64 = ctx.r4.u64 & 0xFFFFFFFF;
	// rldicr r8,r8,63,63
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u64, 63) & 0xFFFFFFFFFFFFFFFF;
	// addi r10,r4,48
	ctx.r10.s64 = ctx.r4.s64 + 48;
	// addi r11,r3,16
	ctx.r11.s64 = ctx.r3.s64 + 16;
	// mulli r10,r10,24
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(24));
	// srd r9,r8,r9
	ctx.r9.u64 = ctx.r9.u8 & 0x40 ? 0 : (ctx.r8.u64 >> (ctx.r9.u8 & 0x7F));
	// lwzx r8,r10,r3
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r3.u32);
	// rlwimi r8,r5,16,13,15
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 16) & 0x70000) | (ctx.r8.u64 & 0xFFFFFFFFFFF8FFFF);
	// stwx r8,r10,r3
	REX_STORE_U32(ctx.r10.u32 + ctx.r3.u32, ctx.r8.u32);
	// ld r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r11.u32 + 16);
	// or r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 | ctx.r10.u64;
	// std r10,16(r11)
	REX_STORE_U64(ctx.r11.u32 + 16, ctx.r10.u64);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8275B948) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x8275B950;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// addi r29,r31,60
	ctx.r29.s64 = ctx.r31.s64 + 60;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82b5e77c
	ctx.lr = 0x8275B968;
	__imp__KfAcquireSpinLock(ctx, base);
	// lwz r30,0(r27)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// lis r11,-16384
	ctx.r11.s64 = -1073741824;
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// bne cr6,0x8275b9f0
	if (!ctx.cr6.eq) goto loc_8275B9F0;
	// lwz r11,48(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// addi r30,r31,64
	ctx.r30.s64 = ctx.r31.s64 + 64;
	// li r28,0
	ctx.r28.s64 = 0;
	// addic. r11,r11,-1
	ctx.xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r11,48(r31)
	REX_STORE_U32(ctx.r31.u32 + 48, ctx.r11.u32);
	// bne 0x8275b9b8
	if (!ctx.cr0.eq) goto loc_8275B9B8;
	// lwz r11,56(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 56);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,56(r31)
	REX_STORE_U32(ctx.r31.u32 + 56, ctx.r11.u32);
	// bl 0x82b5e3ec
	ctx.lr = 0x8275B9B0;
	__imp__KeSetEvent(ctx, base);
	// stw r28,52(r31)
	REX_STORE_U32(ctx.r31.u32 + 52, ctx.r28.u32);
	// b 0x8275b9bc
	goto loc_8275B9BC;
loc_8275B9B8:
	// bl 0x82b5e3cc
	ctx.lr = 0x8275B9BC;
	__imp__KeResetEvent(ctx, base);
loc_8275B9BC:
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// stw r27,36(r31)
	REX_STORE_U32(ctx.r31.u32 + 36, ctx.r27.u32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82b5e79c
	ctx.lr = 0x8275B9CC;
	__imp__KfReleaseSpinLock(ctx, base);
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// stw r28,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r28.u32);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82b5e3dc
	ctx.lr = 0x8275B9E8;
	__imp__KeWaitForSingleObject(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x8275ba00
	goto loc_8275BA00;
loc_8275B9F0:
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82b5e79c
	ctx.lr = 0x8275B9FC;
	__imp__KfReleaseSpinLock(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
loc_8275BA00:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82762CB8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82762CC0;
	__savegprlr_27(ctx, base);
	// stwu r1,-800(r1)
	ea = -800 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r27,r8
	ctx.r27.u64 = ctx.r8.u64;
	// li r29,1
	ctx.r29.s64 = 1;
	// li r10,0
	ctx.r10.s64 = 0;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x82762cec
	if (!ctx.cr6.eq) goto loc_82762CEC;
	// addi r11,r1,88
	ctx.r11.s64 = ctx.r1.s64 + 88;
	// addi r6,r1,88
	ctx.r6.s64 = ctx.r1.s64 + 88;
	// std r10,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r10.u64);
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
loc_82762CEC:
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f0,0(r6)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// addi r30,r11,24660
	ctx.r30.s64 = ctx.r11.s64 + 24660;
	// lfs f9,4656(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4656);
	ctx.f9.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f9
	ctx.cr6.Compare(ctx.f0.f64, ctx.f9.f64);
	// bge cr6,0x82762d08
	if (!ctx.cr6.lt) goto loc_82762D08;
	// fmr f0,f9
	ctx.f0.f64 = ctx.f9.f64;
loc_82762D08:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r28,r11,-400
	ctx.r28.s64 = ctx.r11.s64 + -400;
	// lfs f11,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f11
	ctx.cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// ble cr6,0x82762d20
	if (!ctx.cr6.gt) goto loc_82762D20;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_82762D20:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,3528(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 3528);
	ctx.f13.f64 = f64(temp.f32);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// lfs f12,-11148(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11148);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// fnmsubs f13,f0,f12,f13
	ctx.f13.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f12.f64, -ctx.f13.f64)));
	// addi r7,r11,-11580
	ctx.r7.s64 = ctx.r11.s64 + -11580;
	// fmadds f10,f13,f0,f11
	ctx.f10.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f0.f64, ctx.f11.f64)));
	// beq cr6,0x82762de4
	if (ctx.cr6.eq) goto loc_82762DE4;
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// beq cr6,0x82762de4
	if (ctx.cr6.eq) goto loc_82762DE4;
	// lfs f0,4(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f9
	ctx.cr6.Compare(ctx.f0.f64, ctx.f9.f64);
	// bge cr6,0x82762d5c
	if (!ctx.cr6.lt) goto loc_82762D5C;
	// fmr f0,f9
	ctx.f0.f64 = ctx.f9.f64;
loc_82762D5C:
	// fcmpu cr6,f0,f11
	ctx.cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// ble cr6,0x82762d68
	if (!ctx.cr6.gt) goto loc_82762D68;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_82762D68:
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// addi r8,r11,-7524
	ctx.r8.s64 = ctx.r11.s64 + -7524;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,31640(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 31640);
	ctx.f13.f64 = f64(temp.f32);
	// fmadds f12,f0,f12,f13
	ctx.f12.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f12.f64, ctx.f13.f64)));
	// lfd f13,-9984(r11)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r11.u32 + -9984);
	// fcmpu cr6,f1,f13
	ctx.cr6.Compare(ctx.f1.f64, ctx.f13.f64);
	// lfs f13,19308(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 19308);
	ctx.f13.f64 = f64(temp.f32);
	// fnmsubs f13,f12,f0,f13
	ctx.f13.f64 = f64(f32(-std::fma(ctx.f12.f64, ctx.f0.f64, -ctx.f13.f64)));
	// bso cr6,0x82762d94
	if (ctx.cr6.so) goto loc_82762D94;
	// ble cr6,0x82762da8
	if (!ctx.cr6.gt) goto loc_82762DA8;
loc_82762D94:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f0,-9992(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -9992);
	// fcmpu cr6,f1,f0
	ctx.cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// blt cr6,0x82762dac
	if (ctx.cr6.lt) goto loc_82762DAC;
	// bso cr6,0x82762dac
	if (ctx.cr6.so) goto loc_82762DAC;
loc_82762DA8:
	// mr r29,r10
	ctx.r29.u64 = ctx.r10.u64;
loc_82762DAC:
	// fcmpu cr6,f10,f11
	ctx.cr6.Compare(ctx.f10.f64, ctx.f11.f64);
	// bge cr6,0x82762db8
	if (!ctx.cr6.lt) goto loc_82762DB8;
	// mr r29,r10
	ctx.r29.u64 = ctx.r10.u64;
loc_82762DB8:
	// fcmpu cr6,f13,f11
	ctx.cr6.Compare(ctx.f13.f64, ctx.f11.f64);
	// bge cr6,0x82762dc4
	if (!ctx.cr6.lt) goto loc_82762DC4;
	// mr r29,r10
	ctx.r29.u64 = ctx.r10.u64;
loc_82762DC4:
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lfs f0,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f0.f64 = f64(temp.f32);
	// fdivs f0,f0,f1
	ctx.f0.f64 = f64(f32(ctx.f0.f64 / ctx.f1.f64));
	// fcmpu cr6,f0,f11
	ctx.cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// blt cr6,0x82762ddc
	if (ctx.cr6.lt) goto loc_82762DDC;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_82762DDC:
	// fmuls f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// b 0x82762e34
	goto loc_82762E34;
loc_82762DE4:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f0,-10000(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -10000);
	// fcmpu cr6,f1,f0
	ctx.cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// bso cr6,0x82762df8
	if (ctx.cr6.so) goto loc_82762DF8;
	// ble cr6,0x82762e0c
	if (!ctx.cr6.gt) goto loc_82762E0C;
loc_82762DF8:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f0,-10008(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -10008);
	// fcmpu cr6,f1,f0
	ctx.cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// blt cr6,0x82762e10
	if (ctx.cr6.lt) goto loc_82762E10;
	// bso cr6,0x82762e10
	if (ctx.cr6.so) goto loc_82762E10;
loc_82762E0C:
	// mr r29,r10
	ctx.r29.u64 = ctx.r10.u64;
loc_82762E10:
	// fcmpu cr6,f10,f11
	ctx.cr6.Compare(ctx.f10.f64, ctx.f11.f64);
	// bge cr6,0x82762e1c
	if (!ctx.cr6.lt) goto loc_82762E1C;
	// mr r29,r10
	ctx.r29.u64 = ctx.r10.u64;
loc_82762E1C:
	// fdivs f0,f11,f1
	ctx.f0.f64 = f64(f32(ctx.f11.f64 / ctx.f1.f64));
	// fcmpu cr6,f0,f11
	ctx.cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// blt cr6,0x82762e2c
	if (ctx.cr6.lt) goto loc_82762E2C;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_82762E2C:
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// addi r8,r11,-7524
	ctx.r8.s64 = ctx.r11.s64 + -7524;
loc_82762E34:
	// fmuls f13,f0,f10
	ctx.f13.f64 = f64(f32(ctx.f0.f64 * ctx.f10.f64));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,3160(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 3160);
	ctx.f0.f64 = f64(temp.f32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// fmuls f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// stfs f0,4(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// lfs f0,-10012(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10012);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,31
	ctx.r11.s64 = 2031616;
	// ori r10,r11,65535
	ctx.r10.u64 = ctx.r11.u64 | 65535;
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// addi r9,r11,-32480
	ctx.r9.s64 = ctx.r11.s64 + -32480;
	// lfs f10,-124(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -124);
	ctx.f10.f64 = f64(temp.f32);
	// fmadds f0,f1,f0,f10
	ctx.f0.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f0.f64, ctx.f10.f64)));
	// fctidz f0,f0
	ctx.f0.s64 = std::isnan(ctx.f0.f64) ? i64(0x8000000000000000ULL) : (ctx.f0.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f0,0,r4
	REX_STORE_U32(ctx.r4.u32, ctx.f0.u32);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// stw r11,648(r31)
	REX_STORE_U32(ctx.r31.u32 + 648, ctx.r11.u32);
	// ble cr6,0x82762e84
	if (!ctx.cr6.gt) goto loc_82762E84;
	// stw r10,648(r31)
	REX_STORE_U32(ctx.r31.u32 + 648, ctx.r10.u32);
loc_82762E84:
	// lfs f1,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// cmpwi cr6,r5,2
	ctx.cr6.Compare<i32>(ctx.r5.s32, 2, ctx.xer);
	// stw r27,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r27.u32);
	// bne cr6,0x82762ec4
	if (!ctx.cr6.eq) goto loc_82762EC4;
	// lfs f0,8(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f9
	ctx.cr6.Compare(ctx.f0.f64, ctx.f9.f64);
	// bge cr6,0x82762ea4
	if (!ctx.cr6.lt) goto loc_82762EA4;
	// fmr f0,f9
	ctx.f0.f64 = ctx.f9.f64;
loc_82762EA4:
	// fcmpu cr6,f0,f11
	ctx.cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// ble cr6,0x82762eb0
	if (!ctx.cr6.gt) goto loc_82762EB0;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_82762EB0:
	// lfs f13,164(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 164);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,0(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// fmadds f12,f0,f13,f12
	ctx.f12.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f13.f64, ctx.f12.f64)));
	// lfs f13,4804(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4804);
	ctx.f13.f64 = f64(temp.f32);
	// b 0x82762f34
	goto loc_82762F34;
loc_82762EC4:
	// cmpwi cr6,r5,3
	ctx.cr6.Compare<i32>(ctx.r5.s32, 3, ctx.xer);
	// bne cr6,0x82762efc
	if (!ctx.cr6.eq) goto loc_82762EFC;
	// lfs f0,8(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f9
	ctx.cr6.Compare(ctx.f0.f64, ctx.f9.f64);
	// bge cr6,0x82762edc
	if (!ctx.cr6.lt) goto loc_82762EDC;
	// fmr f0,f9
	ctx.f0.f64 = ctx.f9.f64;
loc_82762EDC:
	// fcmpu cr6,f0,f11
	ctx.cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// ble cr6,0x82762ee8
	if (!ctx.cr6.gt) goto loc_82762EE8;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_82762EE8:
	// lfs f13,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,656(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 656);
	ctx.f12.f64 = f64(temp.f32);
	// fmadds f13,f0,f13,f12
	ctx.f13.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f13.f64, ctx.f12.f64)));
	// fmadds f2,f13,f0,f10
	ctx.f2.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f0.f64, ctx.f10.f64)));
	// b 0x82762f40
	goto loc_82762F40;
loc_82762EFC:
	// cmpwi cr6,r5,5
	ctx.cr6.Compare<i32>(ctx.r5.s32, 5, ctx.xer);
	// bne cr6,0x82762f3c
	if (!ctx.cr6.eq) goto loc_82762F3C;
	// lfs f0,8(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f9
	ctx.cr6.Compare(ctx.f0.f64, ctx.f9.f64);
	// bge cr6,0x82762f14
	if (!ctx.cr6.lt) goto loc_82762F14;
	// fmr f0,f9
	ctx.f0.f64 = ctx.f9.f64;
loc_82762F14:
	// fcmpu cr6,f0,f11
	ctx.cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// ble cr6,0x82762f20
	if (!ctx.cr6.gt) goto loc_82762F20;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_82762F20:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,0(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,-14384(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14384);
	ctx.f12.f64 = f64(temp.f32);
	// fmadds f12,f0,f13,f12
	ctx.f12.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f13.f64, ctx.f12.f64)));
	// lfs f13,160(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 160);
	ctx.f13.f64 = f64(temp.f32);
loc_82762F34:
	// fmadds f2,f12,f0,f13
	ctx.f2.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f0.f64, ctx.f13.f64)));
	// b 0x82762f40
	goto loc_82762F40;
loc_82762F3C:
	// lfs f2,0(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 0);
	ctx.f2.f64 = f64(temp.f32);
loc_82762F40:
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// li r3,7
	ctx.r3.s64 = 7;
	// bne cr6,0x82762f50
	if (!ctx.cr6.eq) goto loc_82762F50;
	// mr r3,r5
	ctx.r3.u64 = ctx.r5.u64;
loc_82762F50:
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// li r6,1
	ctx.r6.s64 = 1;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x827626d0
	ctx.lr = 0x82762F64;
	sub_827626D0(ctx, base);
	// li r6,16
	ctx.r6.s64 = 16;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// addi r4,r31,8
	ctx.r4.s64 = ctx.r31.s64 + 8;
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// bl 0x82761fd8
	ctx.lr = 0x82762F78;
	sub_82761FD8(ctx, base);
	// addi r1,r1,800
	ctx.r1.s64 = ctx.r1.s64 + 800;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8277A670) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r11,r11,-20464
	ctx.r11.s64 = ctx.r11.s64 + -20464;
	// clrlwi r10,r4,31
	ctx.r10.u64 = ctx.r4.u32 & 0x1;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// stw r11,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// beq cr6,0x8277a6a8
	if (ctx.cr6.eq) goto loc_8277A6A8;
	// bl 0x82a005d0
	ctx.lr = 0x8277A6A4;
	sub_82A005D0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_8277A6A8:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8277C3E0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// addi r10,r11,-12080
	ctx.r10.s64 = ctx.r11.s64 + -12080;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// lis r8,42
	ctx.r8.s64 = 2752512;
	// addi r3,r11,-25560
	ctx.r3.s64 = ctx.r11.s64 + -25560;
	// li r11,0
	ctx.r11.s64 = 0;
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// ori r7,r8,9145
	ctx.r7.u64 = ctx.r8.u64 | 9145;
	// li r6,12
	ctx.r6.s64 = 12;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// sth r11,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r11.u16);
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lis r9,24
	ctx.r9.s64 = 1572864;
	// sth r11,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r11.u16);
	// stb r11,104(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 104, ctx.r11.u8);
	// ori r8,r9,10374
	ctx.r8.u64 = ctx.r9.u64 | 10374;
	// stb r11,105(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 105, ctx.r11.u8);
	// li r9,-1
	ctx.r9.s64 = -1;
	// stb r11,106(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 106, ctx.r11.u8);
	// sth r11,108(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 108, ctx.r11.u16);
	// stb r11,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r11.u8);
	// stb r11,118(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 118, ctx.r11.u8);
	// sth r11,122(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 122, ctx.r11.u16);
	// stb r11,128(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 128, ctx.r11.u8);
	// stb r11,129(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 129, ctx.r11.u8);
	// stb r11,130(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 130, ctx.r11.u8);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// stw r8,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r8.u32);
	// stw r7,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r7.u32);
	// li r7,10
	ctx.r7.s64 = 10;
	// sth r6,110(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 110, ctx.r6.u16);
	// li r6,255
	ctx.r6.s64 = 255;
	// stw r9,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r9.u32);
	// stb r7,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r7.u8);
	// sth r6,120(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 120, ctx.r6.u16);
	// lfd f0,80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// lfs f0,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// fmuls f11,f12,f0
	ctx.f11.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// stfs f11,4(r5)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r5.u32 + 4, temp.u32);
	// lwz r8,4(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// std r8,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r8.u64);
	// lfd f10,80(r1)
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f9,f10
	ctx.f9.f64 = f64(ctx.f10.s64);
	// frsp f8,f9
	ctx.f8.f64 = f64(f32(ctx.f9.f64));
	// fmuls f7,f8,f0
	ctx.f7.f64 = f64(f32(ctx.f8.f64 * ctx.f0.f64));
	// stfs f7,8(r5)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r5.u32 + 8, temp.u32);
	// bl 0x823074e0
	ctx.lr = 0x8277C4B4;
	sub_823074E0(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82781EF8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// lwz r10,0(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r9,20(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// blt cr6,0x82781f20
	if (ctx.cr6.lt) goto loc_82781F20;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x82781f2c
	goto loc_82781F2C;
loc_82781F20:
	// lwz r8,32(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// rlwinm r7,r10,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r8,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r7.u32);
loc_82781F2C:
	// lwz r6,16(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x82781f4c
	if (!ctx.cr6.eq) goto loc_82781F4C;
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_82781F4C:
	// lwz r5,4(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x82781f7c
	if (ctx.cr6.eq) goto loc_82781F7C;
	// rotlwi r3,r5,0
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r5.u32, 0);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,12(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82781F6C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_82781F7C:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82785FB8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-372
	ctx.r3.s64 = ctx.r11.s64 + -372;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82786158) {
	REX_FUNC_PROLOGUE();
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// bne cr6,0x82786168
	if (!ctx.cr6.eq) goto loc_82786168;
loc_82786160:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_82786168:
	// lwz r11,20(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 20);
	// cmplw cr6,r5,r11
	ctx.cr6.Compare<u32>(ctx.r5.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x82786160
	if (!ctx.cr6.lt) goto loc_82786160;
	// lwz r10,32(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 32);
	// rlwinm r9,r5,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r10,r9
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82787418) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x82787420;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// bl 0x82787528
	ctx.lr = 0x82787430;
	sub_82787528(ctx, base);
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x8278744c
	if (!ctx.cr6.eq) goto loc_8278744C;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r3,1
	ctx.r3.s64 = 1;
	// stw r11,12(r29)
	REX_STORE_U32(ctx.r29.u32 + 12, ctx.r11.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
loc_8278744C:
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// rlwinm r31,r27,2,0,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r26,r11,11984
	ctx.r26.s64 = ctx.r11.s64 + 11984;
	// li r5,2
	ctx.r5.s64 = 2;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x8277c718
	ctx.lr = 0x82787468;
	sub_8277C718(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// stw r3,8(r29)
	REX_STORE_U32(ctx.r29.u32 + 8, ctx.r3.u32);
	// bne cr6,0x82787488
	if (!ctx.cr6.eq) goto loc_82787488;
	// li r10,0
	ctx.r10.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r10,12(r29)
	REX_STORE_U32(ctx.r29.u32 + 12, ctx.r10.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
loc_82787488:
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82a03370
	ctx.lr = 0x82787494;
	sub_82A03370(ctx, base);
	// li r30,0
	ctx.r30.s64 = 0;
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// mr r28,r30
	ctx.r28.u64 = ctx.r30.u64;
	// beq cr6,0x82787500
	if (ctx.cr6.eq) goto loc_82787500;
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
loc_827874A8:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,12
	ctx.r4.s64 = 12;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x8277c718
	ctx.lr = 0x827874B8;
	sub_8277C718(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x827874d4
	if (ctx.cr6.eq) goto loc_827874D4;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// stw r30,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r30.u32);
	// stw r30,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r30.u32);
	// stw r30,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r30.u32);
	// b 0x827874d8
	goto loc_827874D8;
loc_827874D4:
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
loc_827874D8:
	// lwz r9,8(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// stwx r11,r31,r9
	REX_STORE_U32(ctx.r31.u32 + ctx.r9.u32, ctx.r11.u32);
	// lwz r8,8(r29)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// lwzx r7,r31,r8
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r8.u32);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x82787510
	if (ctx.cr6.eq) goto loc_82787510;
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// cmplw cr6,r28,r27
	ctx.cr6.Compare<u32>(ctx.r28.u32, ctx.r27.u32, ctx.xer);
	// blt cr6,0x827874a8
	if (ctx.cr6.lt) goto loc_827874A8;
loc_82787500:
	// stw r27,12(r29)
	REX_STORE_U32(ctx.r29.u32 + 12, ctx.r27.u32);
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
loc_82787510:
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82787528
	ctx.lr = 0x82787518;
	sub_82787528(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r30,12(r29)
	REX_STORE_U32(ctx.r29.u32 + 12, ctx.r30.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8278E6A0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// stw r4,12960(r31)
	REX_STORE_U32(ctx.r31.u32 + 12960, ctx.r4.u32);
	// bne cr6,0x8278e75c
	if (!ctx.cr6.eq) goto loc_8278E75C;
	// lbz r11,10432(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 10432);
	// rlwinm. r11,r11,0,27,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x10;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8278e74c
	if (ctx.cr0.eq) goto loc_8278E74C;
	// lwz r11,12536(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12536);
	// lwz r10,12972(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12972);
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x8278e6e4
	if (ctx.cr6.eq) goto loc_8278E6E4;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8278e74c
	if (!ctx.cr6.eq) goto loc_8278E74C;
loc_8278E6E4:
	// lwz r11,12540(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12540);
	// lwz r10,12976(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12976);
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x8278e6fc
	if (ctx.cr6.eq) goto loc_8278E6FC;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8278e74c
	if (!ctx.cr6.eq) goto loc_8278E74C;
loc_8278E6FC:
	// lwz r11,12544(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12544);
	// lwz r10,12980(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12980);
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x8278e714
	if (ctx.cr6.eq) goto loc_8278E714;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8278e74c
	if (!ctx.cr6.eq) goto loc_8278E74C;
loc_8278E714:
	// lwz r11,12548(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12548);
	// lwz r10,12984(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12984);
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x8278e72c
	if (ctx.cr6.eq) goto loc_8278E72C;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8278e74c
	if (!ctx.cr6.eq) goto loc_8278E74C;
loc_8278E72C:
	// lwz r11,12552(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12552);
	// lwz r10,12988(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12988);
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x8278e744
	if (ctx.cr6.eq) goto loc_8278E744;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8278e74c
	if (!ctx.cr6.eq) goto loc_8278E74C;
loc_8278E744:
	// li r11,1
	ctx.r11.s64 = 1;
	// b 0x8278e750
	goto loc_8278E750;
loc_8278E74C:
	// li r11,0
	ctx.r11.s64 = 0;
loc_8278E750:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bne 0x8278e760
	if (!ctx.cr0.eq) goto loc_8278E760;
loc_8278E75C:
	// li r11,0
	ctx.r11.s64 = 0;
loc_8278E760:
	// lbz r9,10432(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 10432);
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rlwimi r9,r11,2,29,29
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0x4) | (ctx.r9.u64 & 0xFFFFFFFFFFFFFFFB);
	// lwz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmplw cr6,r3,r10
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r10.u32, ctx.xer);
	// stb r9,10432(r31)
	REX_STORE_U8(ctx.r31.u32 + 10432, ctx.r9.u8);
	// ble cr6,0x8278e784
	if (!ctx.cr6.gt) goto loc_8278E784;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82759fc0
	ctx.lr = 0x8278E784;
	sub_82759FC0(ctx, base);
loc_8278E784:
	// lis r11,-16383
	ctx.r11.s64 = -1073676288;
	// ori r11,r11,20480
	ctx.r11.u64 = ctx.r11.u64 | 20480;
	// stwu r11,4(r3)
	ea = 4 + ctx.r3.u32;
	REX_STORE_U32(ea, ctx.r11.u32);
	ctx.r3.u32 = ea;
	// lwz r10,12960(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12960);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne 0x8278e7a4
	if (!ctx.cr0.eq) goto loc_8278E7A4;
	// li r10,-1
	ctx.r10.s64 = -1;
loc_8278E7A4:
	// stwu r10,4(r11)
	ea = 4 + ctx.r11.u32;
	REX_STORE_U32(ea, ctx.r10.u32);
	ctx.r11.u32 = ea;
	// li r9,0
	ctx.r9.s64 = 0;
	// stwu r9,4(r11)
	ea = 4 + ctx.r11.u32;
	REX_STORE_U32(ea, ctx.r9.u32);
	ctx.r11.u32 = ea;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8279CA40) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8279CA48;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,32767
	ctx.r11.s64 = 2147418112;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// ori r11,r11,65535
	ctx.r11.u64 = ctx.r11.u64 | 65535;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// cmplw cr6,r31,r11
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
	// ble cr6,0x8279ca74
	if (!ctx.cr6.gt) goto loc_8279CA74;
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,87
	ctx.r3.u64 = ctx.r3.u64 | 87;
	// b 0x8279cacc
	goto loc_8279CACC;
loc_8279CA74:
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829ff8f0
	ctx.lr = 0x8279CA84;
	sub_829FF8F0(ctx, base);
	// add r10,r30,r31
	ctx.r10.u64 = ctx.r30.u64 + ctx.r31.u64;
	// li r9,0
	ctx.r9.s64 = 0;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// stb r9,-1(r10)
	REX_STORE_U8(ctx.r10.u32 + -1, ctx.r9.u8);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
loc_8279CA98:
	// lbz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8279ca98
	if (!ctx.cr6.eq) goto loc_8279CA98;
	// subf r11,r10,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r10.u64;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// rotlwi r11,r11,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// cmplw cr6,r11,r31
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r31.u32, ctx.xer);
	// blt cr6,0x8279cac8
	if (ctx.cr6.lt) goto loc_8279CAC8;
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,122
	ctx.r3.u64 = ctx.r3.u64 | 122;
	// b 0x8279cacc
	goto loc_8279CACC;
loc_8279CAC8:
	// li r3,0
	ctx.r3.s64 = 0;
loc_8279CACC:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827A4010) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x827A4018;
	__savegprlr_24(ctx, base);
	// stfd f31,-80(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -80, ctx.f31.u64);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lbz r11,11(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 11);
	// cmplwi cr6,r11,5
	ctx.cr6.Compare<u32>(ctx.r11.u32, 5, ctx.xer);
	// bne cr6,0x827a44ac
	if (!ctx.cr6.eq) goto loc_827A44AC;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r7,104(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// lwz r9,104(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 104);
	// rlwinm r8,r7,31,1,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 31) & 0x7FFFFFFF;
	// cmplw cr6,r9,r8
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
	// beq cr6,0x827a405c
	if (ctx.cr6.eq) goto loc_827A405C;
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// bne cr6,0x827a44ac
	if (!ctx.cr6.eq) goto loc_827A44AC;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// bne cr6,0x827a44ac
	if (!ctx.cr6.eq) goto loc_827A44AC;
loc_827A405C:
	// lwz r8,108(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// lwz r9,108(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 108);
	// rlwinm r6,r8,31,1,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 31) & 0x7FFFFFFF;
	// cmplw cr6,r9,r6
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r6.u32, ctx.xer);
	// beq cr6,0x827a4080
	if (ctx.cr6.eq) goto loc_827A4080;
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// bne cr6,0x827a44ac
	if (!ctx.cr6.eq) goto loc_827A44AC;
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// bne cr6,0x827a44ac
	if (!ctx.cr6.eq) goto loc_827A44AC;
loc_827A4080:
	// lwz r10,112(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 112);
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// bne cr6,0x827a44ac
	if (!ctx.cr6.eq) goto loc_827A44AC;
	// lwz r10,112(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 112);
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// bne cr6,0x827a44ac
	if (!ctx.cr6.eq) goto loc_827A44AC;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// ble cr6,0x827a40c8
	if (!ctx.cr6.gt) goto loc_827A40C8;
	// clrlwi. r10,r7,31
	ctx.r10.u64 = ctx.r7.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x827a40c8
	if (ctx.cr0.eq) goto loc_827A40C8;
	// lwz r10,104(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// rlwinm r10,r10,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r10,104(r11)
	REX_STORE_U32(ctx.r11.u32 + 104, ctx.r10.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,120(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 120);
	// lwz r9,116(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 116);
	// subf r10,r10,r9
	ctx.r10.u64 = ctx.r9.u64 - ctx.r10.u64;
	// stw r10,116(r11)
	REX_STORE_U32(ctx.r11.u32 + 116, ctx.r10.u32);
loc_827A40C8:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,108(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// ble cr6,0x827a40e4
	if (!ctx.cr6.gt) goto loc_827A40E4;
	// rotlwi r10,r10,0
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r10.u32, 0);
	// rlwinm r10,r10,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r10,108(r11)
	REX_STORE_U32(ctx.r11.u32 + 108, ctx.r10.u32);
loc_827A40E4:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm. r11,r11,0,12,12
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x827a4270
	if (!ctx.cr0.eq) goto loc_827A4270;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r8,4(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// rlwinm r10,r10,0,26,22
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFFFFFFFE3F;
	// rlwinm r8,r8,0,26,22
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0xFFFFFFFFFFFFFE3F;
	// cmpw cr6,r10,r8
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r8.s32, ctx.xer);
	// bne cr6,0x827a4270
	if (!ctx.cr6.eq) goto loc_827A4270;
	// lwz r5,104(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// cmplwi cr6,r5,2
	ctx.cr6.Compare<u32>(ctx.r5.u32, 2, ctx.xer);
	// blt cr6,0x827a4270
	if (ctx.cr6.lt) goto loc_827A4270;
	// lwz r6,108(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// cmplwi cr6,r6,2
	ctx.cr6.Compare<u32>(ctx.r6.u32, 2, ctx.xer);
	// blt cr6,0x827a4270
	if (ctx.cr6.lt) goto loc_827A4270;
	// lwz r9,16(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 16);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x827a4270
	if (!ctx.cr6.eq) goto loc_827A4270;
	// lwz r9,16(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x827a4270
	if (!ctx.cr6.eq) goto loc_827A4270;
	// lis r9,10240
	ctx.r9.s64 = 671088640;
	// ori r9,r9,2
	ctx.r9.u64 = ctx.r9.u64 | 2;
	// cmpw cr6,r10,r9
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
	// bgt cr6,0x827a41f8
	if (ctx.cr6.gt) goto loc_827A41F8;
	// beq cr6,0x827a41ec
	if (ctx.cr6.eq) goto loc_827A41EC;
	// lis r9,1168
	ctx.r9.s64 = 76546048;
	// ori r9,r9,2
	ctx.r9.u64 = ctx.r9.u64 | 2;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// beq cr6,0x827a41ec
	if (ctx.cr6.eq) goto loc_827A41EC;
	// lis r9,2048
	ctx.r9.s64 = 134217728;
	// ori r9,r9,10
	ctx.r9.u64 = ctx.r9.u64 | 10;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// beq cr6,0x827a41e0
	if (ctx.cr6.eq) goto loc_827A41E0;
	// addis r10,r10,-6184
	ctx.r10.s64 = ctx.r10.s64 + -405274624;
	// addic. r10,r10,-3
	ctx.xer.ca = ctx.r10.u32 > 2;
	ctx.r10.s64 = ctx.r10.s64 + -3;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x827a41d4
	if (ctx.cr0.eq) goto loc_827A41D4;
	// cmplwi cr6,r10,3
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3, ctx.xer);
	// beq cr6,0x827a41a0
	if (ctx.cr6.eq) goto loc_827A41A0;
	// cmplwi cr6,r10,12
	ctx.cr6.Compare<u32>(ctx.r10.u32, 12, ctx.xer);
	// beq cr6,0x827a41c8
	if (ctx.cr6.eq) goto loc_827A41C8;
	// lis r9,504
	ctx.r9.s64 = 33030144;
	// ori r9,r9,3
	ctx.r9.u64 = ctx.r9.u64 | 3;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x827a4270
	if (!ctx.cr6.eq) goto loc_827A4270;
loc_827A41A0:
	// lis r9,-32073
	ctx.r9.s64 = -2101936128;
	// lwz r4,32(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// lwz r7,96(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// lwz r11,21536(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 21536);
loc_827A41B0:
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r3,32(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 32);
	// lwz r8,96(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 96);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827A41C4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x827a4260
	goto loc_827A4260;
loc_827A41C8:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827a3588
	ctx.lr = 0x827A41D0;
	sub_827A3588(ctx, base);
	// b 0x827a4260
	goto loc_827A4260;
loc_827A41D4:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828f6028
	ctx.lr = 0x827A41DC;
	sub_828F6028(ctx, base);
	// b 0x827a4260
	goto loc_827A4260;
loc_827A41E0:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827a3778
	ctx.lr = 0x827A41E8;
	sub_827A3778(ctx, base);
	// b 0x827a4260
	goto loc_827A4260;
loc_827A41EC:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828f6128
	ctx.lr = 0x827A41F4;
	sub_828F6128(ctx, base);
	// b 0x827a4260
	goto loc_827A4260;
loc_827A41F8:
	// addis r10,r10,-10280
	ctx.r10.s64 = ctx.r10.s64 + -673710080;
	// addic. r10,r10,-3
	ctx.xer.ca = ctx.r10.u32 > 2;
	ctx.r10.s64 = ctx.r10.s64 + -3;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x827a4258
	if (ctx.cr0.eq) goto loc_827A4258;
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// beq cr6,0x827a424c
	if (ctx.cr6.eq) goto loc_827A424C;
	// cmplwi cr6,r10,3
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3, ctx.xer);
	// beq cr6,0x827a422c
	if (ctx.cr6.eq) goto loc_827A422C;
	// cmplwi cr6,r10,12
	ctx.cr6.Compare<u32>(ctx.r10.u32, 12, ctx.xer);
	// beq cr6,0x827a4240
	if (ctx.cr6.eq) goto loc_827A4240;
	// lis r9,504
	ctx.r9.s64 = 33030144;
	// ori r9,r9,3
	ctx.r9.u64 = ctx.r9.u64 | 3;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x827a4270
	if (!ctx.cr6.eq) goto loc_827A4270;
loc_827A422C:
	// lis r9,-32073
	ctx.r9.s64 = -2101936128;
	// lwz r4,32(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// lwz r7,96(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// lwz r11,21540(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 21540);
	// b 0x827a41b0
	goto loc_827A41B0;
loc_827A4240:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827a3680
	ctx.lr = 0x827A4248;
	sub_827A3680(ctx, base);
	// b 0x827a4260
	goto loc_827A4260;
loc_827A424C:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828f5e38
	ctx.lr = 0x827A4254;
	sub_828F5E38(ctx, base);
	// b 0x827a4260
	goto loc_827A4260;
loc_827A4258:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828f5f30
	ctx.lr = 0x827A4260;
	sub_828F5F30(ctx, base);
loc_827A4260:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x827a4270
	if (ctx.cr6.lt) goto loc_827A4270;
loc_827A4268:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x827a44b4
	goto loc_827A44B4;
loc_827A4270:
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// lwz r11,104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// rlwinm r3,r11,4,0,27
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// bl 0x827930e0
	ctx.lr = 0x827A4284;
	sub_827930E0(ctx, base);
	// mr. r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r24.s32, 0, ctx.xer);
	// bne 0x827a4298
	if (!ctx.cr0.eq) goto loc_827A4298;
loc_827A428C:
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,14
	ctx.r3.u64 = ctx.r3.u64 | 14;
	// b 0x827a44b4
	goto loc_827A44B4;
loc_827A4298:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// lwz r10,108(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// lwz r11,104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// bne cr6,0x827a42c4
	if (!ctx.cr6.eq) goto loc_827A42C4;
	// rlwinm r3,r11,4,0,27
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// bl 0x827930e0
	ctx.lr = 0x827A42B8;
	sub_827930E0(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r29,r30
	ctx.r29.u64 = ctx.r30.u64;
	// b 0x827a42e0
	goto loc_827A42E0;
loc_827A42C4:
	// rlwinm r3,r11,5,0,26
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 5) & 0xFFFFFFE0;
	// bl 0x827930e0
	ctx.lr = 0x827A42CC;
	sub_827930E0(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lwz r11,104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// add r29,r11,r30
	ctx.r29.u64 = ctx.r11.u64 + ctx.r30.u64;
loc_827A42E0:
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x827a42f8
	if (!ctx.cr6.eq) goto loc_827A42F8;
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// mr r3,r24
	ctx.r3.u64 = ctx.r24.u64;
	// bl 0x82793178
	ctx.lr = 0x827A42F4;
	sub_82793178(ctx, base);
	// b 0x827a428c
	goto loc_827A428C;
loc_827A42F8:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r11,104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x827a4314
	if (!ctx.cr6.eq) goto loc_827A4314;
	// mr r26,r30
	ctx.r26.u64 = ctx.r30.u64;
	// mr r25,r29
	ctx.r25.u64 = ctx.r29.u64;
	// b 0x827a431c
	goto loc_827A431C;
loc_827A4314:
	// addi r26,r30,16
	ctx.r26.s64 = ctx.r30.s64 + 16;
	// addi r25,r29,16
	ctx.r25.s64 = ctx.r29.s64 + 16;
loc_827A431C:
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// li r27,0
	ctx.r27.s64 = 0;
	// lwz r11,108(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x827a4490
	if (!ctx.cr6.gt) goto loc_827A4490;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f31,10408(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10408);
	ctx.f31.f64 = f64(temp.f32);
loc_827A4338:
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rlwinm r28,r27,1,0,30
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 1) & 0xFFFFFFFE;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827A435C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmplw cr6,r29,r30
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r30.u32, ctx.xer);
	// beq cr6,0x827a4384
	if (ctx.cr6.eq) goto loc_827A4384;
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r28,1
	ctx.r4.s64 = ctx.r28.s64 + 1;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827A4384;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_827A4384:
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// li r6,0
	ctx.r6.s64 = 0;
	// lwz r11,104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x827a445c
	if (!ctx.cr6.gt) goto loc_827A445C;
	// addi r11,r24,8
	ctx.r11.s64 = ctx.r24.s64 + 8;
loc_827A439C:
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// addi r6,r6,1
	ctx.r6.s64 = ctx.r6.s64 + 1;
	// rlwinm r10,r10,5,0,26
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 5) & 0xFFFFFFE0;
	// add r9,r10,r26
	ctx.r9.u64 = ctx.r10.u64 + ctx.r26.u64;
	// add r8,r10,r30
	ctx.r8.u64 = ctx.r10.u64 + ctx.r30.u64;
	// add r7,r10,r29
	ctx.r7.u64 = ctx.r10.u64 + ctx.r29.u64;
	// add r10,r10,r25
	ctx.r10.u64 = ctx.r10.u64 + ctx.r25.u64;
	// lfs f0,0(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,0(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 + ctx.f0.f64));
	// lfs f12,4(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 4);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f13,4(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f13,f12,f13
	ctx.f13.f64 = f64(f32(ctx.f12.f64 + ctx.f13.f64));
	// lfs f11,8(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 8);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f12,8(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 8);
	ctx.f12.f64 = f64(temp.f32);
	// fadds f12,f11,f12
	ctx.f12.f64 = f64(f32(ctx.f11.f64 + ctx.f12.f64));
	// lfs f10,12(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 12);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f11,12(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 12);
	ctx.f11.f64 = f64(temp.f32);
	// fadds f11,f10,f11
	ctx.f11.f64 = f64(f32(ctx.f10.f64 + ctx.f11.f64));
	// lfs f9,0(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 0);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f10,4(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4);
	ctx.f10.f64 = f64(temp.f32);
	// fadds f0,f9,f0
	ctx.f0.f64 = f64(f32(ctx.f9.f64 + ctx.f0.f64));
	// lfs f9,8(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 8);
	ctx.f9.f64 = f64(temp.f32);
	// fadds f13,f10,f13
	ctx.f13.f64 = f64(f32(ctx.f10.f64 + ctx.f13.f64));
	// lfs f10,12(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 12);
	ctx.f10.f64 = f64(temp.f32);
	// fadds f12,f9,f12
	ctx.f12.f64 = f64(f32(ctx.f9.f64 + ctx.f12.f64));
	// lfs f9,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f9.f64 = f64(temp.f32);
	// fadds f11,f10,f11
	ctx.f11.f64 = f64(f32(ctx.f10.f64 + ctx.f11.f64));
	// lfs f10,4(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 4);
	ctx.f10.f64 = f64(temp.f32);
	// fadds f0,f0,f9
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f9.f64));
	// lfs f9,8(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 8);
	ctx.f9.f64 = f64(temp.f32);
	// fadds f13,f10,f13
	ctx.f13.f64 = f64(f32(ctx.f10.f64 + ctx.f13.f64));
	// lfs f10,12(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 12);
	ctx.f10.f64 = f64(temp.f32);
	// fadds f12,f9,f12
	ctx.f12.f64 = f64(f32(ctx.f9.f64 + ctx.f12.f64));
	// fadds f11,f10,f11
	ctx.f11.f64 = f64(f32(ctx.f10.f64 + ctx.f11.f64));
	// fmuls f0,f0,f31
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f31.f64));
	// stfs f0,-8(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -8, temp.u32);
	// fmuls f13,f13,f31
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f31.f64));
	// stfs f13,-4(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + -4, temp.u32);
	// fmuls f12,f12,f31
	ctx.f12.f64 = f64(f32(ctx.f12.f64 * ctx.f31.f64));
	// stfs f12,0(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// fmuls f11,f11,f31
	ctx.f11.f64 = f64(f32(ctx.f11.f64 * ctx.f31.f64));
	// stfs f11,4(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// lwz r10,104(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 104);
	// cmplw cr6,r6,r10
	ctx.cr6.Compare<u32>(ctx.r6.u32, ctx.r10.u32, ctx.xer);
	// blt cr6,0x827a439c
	if (ctx.cr6.lt) goto loc_827A439C;
loc_827A445C:
	// lwz r3,4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// mr r6,r24
	ctx.r6.u64 = ctx.r24.u64;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827A447C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// lwz r11,108(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// cmplw cr6,r27,r11
	ctx.cr6.Compare<u32>(ctx.r27.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827a4338
	if (ctx.cr6.lt) goto loc_827A4338;
loc_827A4490:
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82793178
	ctx.lr = 0x827A449C;
	sub_82793178(ctx, base);
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// mr r3,r24
	ctx.r3.u64 = ctx.r24.u64;
	// bl 0x82793178
	ctx.lr = 0x827A44A8;
	sub_82793178(ctx, base);
	// b 0x827a4268
	goto loc_827A4268;
loc_827A44AC:
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// ori r3,r3,16389
	ctx.r3.u64 = ctx.r3.u64 | 16389;
loc_827A44B4:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// lfd f31,-80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827DE448) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x827DE450;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r30,0
	ctx.r30.s64 = 0;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// cmpwi cr6,r4,62
	ctx.cr6.Compare<i32>(ctx.r4.s32, 62, ctx.xer);
	// stw r30,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
	// beq cr6,0x827de49c
	if (ctx.cr6.eq) goto loc_827DE49C;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r10,12
	ctx.r10.s64 = 12;
	// li r9,62
	ctx.r9.s64 = 62;
	// stw r10,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r10.u32);
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r9,24(r8)
	REX_STORE_U32(ctx.r8.u32 + 24, ctx.r9.u32);
	// lwz r7,0(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r4,28(r7)
	REX_STORE_U32(ctx.r7.u32 + 28, ctx.r4.u32);
	// lwz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r5,0(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x827DE49C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_827DE49C:
	// cmplwi cr6,r29,384
	ctx.cr6.Compare<u32>(ctx.r29.u32, 384, ctx.xer);
	// beq cr6,0x827de4d8
	if (ctx.cr6.eq) goto loc_827DE4D8;
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r11,21
	ctx.r11.s64 = 21;
	// li r10,384
	ctx.r10.s64 = 384;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,20(r4)
	REX_STORE_U32(ctx.r4.u32 + 20, ctx.r11.u32);
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r10,24(r9)
	REX_STORE_U32(ctx.r9.u32 + 24, ctx.r10.u32);
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r29,28(r8)
	REX_STORE_U32(ctx.r8.u32 + 28, ctx.r29.u32);
	// lwz r7,0(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r6,0(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x827DE4D8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_827DE4D8:
	// li r5,384
	ctx.r5.s64 = 384;
	// lwz r29,0(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r28,12(r31)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82a03370
	ctx.lr = 0x827DE4F0;
	sub_82A03370(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r29,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r29.u32);
	// stw r28,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r28.u32);
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// bl 0x8285d9f8
	ctx.lr = 0x827DE504;
	sub_8285D9F8(ctx, base);
	// stw r30,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r30.u32);
	// addi r11,r31,104
	ctx.r11.s64 = ctx.r31.s64 + 104;
	// stw r30,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r30.u32);
	// li r10,4
	ctx.r10.s64 = 4;
	// stw r30,68(r31)
	REX_STORE_U32(ctx.r31.u32 + 68, ctx.r30.u32);
	// stw r30,72(r31)
	REX_STORE_U32(ctx.r31.u32 + 72, ctx.r30.u32);
	// stw r30,76(r31)
	REX_STORE_U32(ctx.r31.u32 + 76, ctx.r30.u32);
	// stw r30,80(r31)
	REX_STORE_U32(ctx.r31.u32 + 80, ctx.r30.u32);
	// stw r30,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r30.u32);
loc_827DE528:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stw r30,-16(r11)
	REX_STORE_U32(ctx.r11.u32 + -16, ctx.r30.u32);
	// stw r30,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r30.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x827de528
	if (!ctx.cr6.eq) goto loc_827DE528;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r30,376(r31)
	REX_STORE_U32(ctx.r31.u32 + 376, ctx.r30.u32);
	// li r5,100
	ctx.r5.s64 = 100;
	// lfd f0,-14904(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// stfd f0,48(r31)
	REX_STORE_U64(ctx.r31.u32 + 48, ctx.f0.u64);
	// stw r5,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r5.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827E6160) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x827E6168;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x827e636c
	if (ctx.cr6.eq) goto loc_827E636C;
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r10,4(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// cmpw cr6,r11,r10
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
	// bne cr6,0x827e636c
	if (!ctx.cr6.eq) goto loc_827E636C;
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// lwz r10,16(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x827e636c
	if (!ctx.cr6.eq) goto loc_827E636C;
	// lwz r11,20(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x827e636c
	if (!ctx.cr6.eq) goto loc_827E636C;
	// lwz r11,24(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// lwz r10,24(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x827e636c
	if (!ctx.cr6.eq) goto loc_827E636C;
	// lwz r11,56(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 56);
	// lwz r10,56(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 56);
	// cmpw cr6,r11,r10
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
	// bne cr6,0x827e636c
	if (!ctx.cr6.eq) goto loc_827E636C;
	// lwz r11,60(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 60);
	// lwz r10,60(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// cmpw cr6,r11,r10
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
	// bne cr6,0x827e636c
	if (!ctx.cr6.eq) goto loc_827E636C;
	// lwz r3,28(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
	// li r29,0
	ctx.r29.s64 = 0;
	// lwz r4,28(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x827e6204
	if (ctx.cr0.eq) goto loc_827E6204;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827E6200;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x827e6210
	goto loc_827E6210;
loc_827E6204:
	// subf r11,r29,r4
	ctx.r11.u64 = ctx.r4.u64 - ctx.r29.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r11,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
loc_827E6210:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x827e636c
	if (ctx.cr6.eq) goto loc_827E636C;
	// lwz r3,32(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 32);
	// lwz r4,32(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x827e623c
	if (ctx.cr0.eq) goto loc_827E623C;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827E6238;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x827e6248
	goto loc_827E6248;
loc_827E623C:
	// subf r11,r29,r4
	ctx.r11.u64 = ctx.r4.u64 - ctx.r29.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r11,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
loc_827E6248:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x827e636c
	if (ctx.cr6.eq) goto loc_827E636C;
	// lwz r3,36(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 36);
	// lwz r4,36(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x827e6274
	if (ctx.cr0.eq) goto loc_827E6274;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827E6270;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x827e6280
	goto loc_827E6280;
loc_827E6274:
	// subf r11,r29,r4
	ctx.r11.u64 = ctx.r4.u64 - ctx.r29.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r11,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
loc_827E6280:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x827e636c
	if (ctx.cr6.eq) goto loc_827E636C;
	// lwz r3,40(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 40);
	// lwz r4,40(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x827e62ac
	if (ctx.cr0.eq) goto loc_827E62AC;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827E62A8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x827e62b8
	goto loc_827E62B8;
loc_827E62AC:
	// subf r11,r29,r4
	ctx.r11.u64 = ctx.r4.u64 - ctx.r29.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r11,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
loc_827E62B8:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x827e636c
	if (ctx.cr6.eq) goto loc_827E636C;
	// lwz r3,44(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 44);
	// lwz r4,44(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x827e62e4
	if (ctx.cr0.eq) goto loc_827E62E4;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827E62E0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x827e62f0
	goto loc_827E62F0;
loc_827E62E4:
	// subf r11,r29,r4
	ctx.r11.u64 = ctx.r4.u64 - ctx.r29.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r11,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
loc_827E62F0:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x827e636c
	if (ctx.cr6.eq) goto loc_827E636C;
	// lwz r3,48(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 48);
	// lwz r4,48(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x827e631c
	if (ctx.cr0.eq) goto loc_827E631C;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827E6318;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x827e6328
	goto loc_827E6328;
loc_827E631C:
	// subf r11,r29,r4
	ctx.r11.u64 = ctx.r4.u64 - ctx.r29.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r11,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
loc_827E6328:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x827e636c
	if (ctx.cr6.eq) goto loc_827E636C;
	// lwz r3,52(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 52);
	// lwz r4,52(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x827e6354
	if (ctx.cr0.eq) goto loc_827E6354;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827E6350;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x827e6360
	goto loc_827E6360;
loc_827E6354:
	// subf r11,r29,r4
	ctx.r11.u64 = ctx.r4.u64 - ctx.r29.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r11,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
loc_827E6360:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// li r3,1
	ctx.r3.s64 = 1;
	// bne cr6,0x827e6370
	if (!ctx.cr6.eq) goto loc_827E6370;
loc_827E636C:
	// li r3,0
	ctx.r3.s64 = 0;
loc_827E6370:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827F9610) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// mr r6,r5
	ctx.r6.u64 = ctx.r5.u64;
	// addi r4,r10,6612
	ctx.r4.s64 = ctx.r10.s64 + 6612;
	// mr r5,r11
	ctx.r5.u64 = ctx.r11.u64;
	// bl 0x827f4850
	ctx.lr = 0x827F9634;
	sub_827F4850(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_827FD628) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r11,10332
	ctx.r5.s64 = ctx.r11.s64 + 10332;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x827fd328
	ctx.lr = 0x827FD654;
	sub_827FD328(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82813970
	ctx.lr = 0x827FD65C;
	sub_82813970(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_827FDF98) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r11,17812
	ctx.r5.s64 = ctx.r11.s64 + 17812;
	// lis r11,-32129
	ctx.r11.s64 = -2105606144;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r4,r11,18016
	ctx.r4.s64 = ctx.r11.s64 + 18016;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x827fd328
	ctx.lr = 0x827FDFC8;
	sub_827FD328(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828129b0
	ctx.lr = 0x827FDFD0;
	sub_828129B0(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82804850) {
	REX_FUNC_PROLOGUE();
	// std r30,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r30.u64);
	// std r31,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
	// lwz r10,20(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// rlwinm r11,r4,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r10,84(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// lwz r9,72(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 72);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// cmplw cr6,r8,r10
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x828049bc
	if (!ctx.cr6.eq) goto loc_828049BC;
	// lwz r11,88(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 88);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x828049bc
	if (!ctx.cr6.eq) goto loc_828049BC;
	// cmpwi cr6,r9,-1
	ctx.cr6.Compare<i32>(ctx.r9.s32, -1, ctx.xer);
	// beq cr6,0x828049bc
	if (ctx.cr6.eq) goto loc_828049BC;
	// lwz r11,24(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 24);
	// rlwinm r10,r9,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lis r9,8256
	ctx.r9.s64 = 541065216;
	// lwzx r31,r10,r11
	ctx.r31.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rlwinm r10,r11,0,0,11
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFF00000;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x828049bc
	if (!ctx.cr6.eq) goto loc_828049BC;
	// lwz r9,12(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// clrlwi r7,r11,12
	ctx.r7.u64 = ctx.r11.u32 & 0xFFFFF;
	// li r10,-1
	ctx.r10.s64 = -1;
	// li r11,0
	ctx.r11.s64 = 0;
	// cmplwi r9,0
	ctx.cr0.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq 0x828049bc
	if (ctx.cr0.eq) goto loc_828049BC;
	// lwz r8,16(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
loc_828048C8:
	// lwz r30,0(r8)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// cmplw cr6,r30,r4
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r4.u32, ctx.xer);
	// bne cr6,0x828048d8
	if (!ctx.cr6.eq) goto loc_828048D8;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
loc_828048D8:
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// blt cr6,0x828048c8
	if (ctx.cr6.lt) goto loc_828048C8;
	// cmpwi cr6,r10,-1
	ctx.cr6.Compare<i32>(ctx.r10.s32, -1, ctx.xer);
	// beq cr6,0x828049bc
	if (ctx.cr6.eq) goto loc_828049BC;
	// add r8,r10,r7
	ctx.r8.u64 = ctx.r10.u64 + ctx.r7.u64;
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm r7,r10,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r9,20(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// rlwinm r10,r8,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r8,16(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// add r11,r7,r11
	ctx.r11.u64 = ctx.r7.u64 + ctx.r11.u64;
	// lwz r7,0(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// rlwinm r7,r7,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r7,r7,r9
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r9.u32);
	// lwz r7,4(r7)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// rlwinm r7,r7,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r7,r7,r8
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r8.u32);
	// lwz r7,4(r7)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// rlwinm. r7,r7,0,23,23
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 0) & 0x100;
	ctx.cr0.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// beq 0x82804940
	if (ctx.cr0.eq) goto loc_82804940;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// b 0x82804968
	goto loc_82804968;
loc_82804940:
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r7,r7,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r7,r9
	ctx.r9.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r9.u32);
	// lwz r9,4(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r9,r8
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r8.u32);
	// lwz r9,4(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// rlwinm. r9,r9,0,23,23
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x100;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq 0x828049bc
	if (ctx.cr0.eq) goto loc_828049BC;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
loc_82804968:
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,20(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lfd f13,32(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f13.u64 = REX_LOAD_U64(ctx.r11.u32 + 32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f0,-14904(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// fcmpu cr6,f13,f0
	ctx.cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// bne cr6,0x828049bc
	if (!ctx.cr6.eq) goto loc_828049BC;
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// lis r9,8
	ctx.r9.s64 = 524288;
	// rlwinm r8,r11,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r8,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r10.u32);
	// lwz r10,60(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 60);
	// rlwinm r10,r10,0,11,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x1F0000;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x828049bc
	if (!ctx.cr6.eq) goto loc_828049BC;
	// stw r11,0(r6)
	REX_STORE_U32(ctx.r6.u32 + 0, ctx.r11.u32);
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r31,0(r5)
	REX_STORE_U32(ctx.r5.u32 + 0, ctx.r31.u32);
	// b 0x828049c0
	goto loc_828049C0;
loc_828049BC:
	// li r3,1
	ctx.r3.s64 = 1;
loc_828049C0:
	// ld r30,-16(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// ld r31,-8(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82813948) {
	REX_FUNC_PROLOGUE();
	// lwz r11,256(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 256);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r4,14
	ctx.r4.s64 = 14;
	// lwz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r7,12(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r6,8(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r5,16(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// b 0x82813240
	REX_MUSTTAIL return sub_82813240(ctx, base);
}

DEFINE_REX_FUNC(sub_82814430) {
	REX_FUNC_PROLOGUE();
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82814438;
	__savegprlr_29(ctx, base);
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// li r30,-1
	ctx.r30.s64 = -1;
	// li r31,-1
	ctx.r31.s64 = -1;
	// li r4,0
	ctx.r4.s64 = 0;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x828145c8
	if (!ctx.cr6.gt) goto loc_828145C8;
	// li r6,0
	ctx.r6.s64 = 0;
loc_82814454:
	// lwz r11,20(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// lwz r10,16(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// lwzx r11,r6,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r11.u32);
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r9,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
	// lwz r10,4(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// rlwinm. r10,r10,0,27,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x10;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828145b4
	if (ctx.cr0.eq) goto loc_828145B4;
	// lwz r11,108(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// cmplwi cr6,r11,17
	ctx.cr6.Compare<u32>(ctx.r11.u32, 17, ctx.xer);
	// beq cr6,0x8281448c
	if (ctx.cr6.eq) goto loc_8281448C;
	// cmplwi cr6,r11,18
	ctx.cr6.Compare<u32>(ctx.r11.u32, 18, ctx.xer);
	// bne cr6,0x828145b4
	if (!ctx.cr6.eq) goto loc_828145B4;
loc_8281448C:
	// lwz r11,20(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// lwzx r11,r6,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r11.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r10,r10,0,1,1
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x40000000;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lwz r11,20(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// lwzx r11,r6,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r11.u32);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x828145b4
	if (!ctx.cr6.eq) goto loc_828145B4;
	// lwz r11,20(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// lwzx r11,r6,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r11.u32);
	// lwz r10,108(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// cmplwi cr6,r10,17
	ctx.cr6.Compare<u32>(ctx.r10.u32, 17, ctx.xer);
	// bne cr6,0x828144d4
	if (!ctx.cr6.eq) goto loc_828144D4;
	// cmpwi cr6,r30,-1
	ctx.cr6.Compare<i32>(ctx.r30.s32, -1, ctx.xer);
	// bne cr6,0x828145b4
	if (!ctx.cr6.eq) goto loc_828145B4;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
loc_828144D4:
	// cmplwi cr6,r10,18
	ctx.cr6.Compare<u32>(ctx.r10.u32, 18, ctx.xer);
	// bne cr6,0x82814504
	if (!ctx.cr6.eq) goto loc_82814504;
	// cmpwi cr6,r31,-1
	ctx.cr6.Compare<i32>(ctx.r31.s32, -1, ctx.xer);
	// beq cr6,0x82814500
	if (ctx.cr6.eq) goto loc_82814500;
	// lwz r11,20(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// rlwinm r10,r31,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r10,r11
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// lwzx r11,r6,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r11.u32);
	// lwz r10,12(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// stw r10,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// b 0x828145b4
	goto loc_828145B4;
loc_82814500:
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
loc_82814504:
	// lwz r10,8(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// li r7,-1
	ctx.r7.s64 = -1;
	// lwz r5,12(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// li r8,0
	ctx.r8.s64 = 0;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// ble cr6,0x828145b4
	if (!ctx.cr6.gt) goto loc_828145B4;
	// li r11,0
	ctx.r11.s64 = 0;
loc_82814520:
	// lwz r10,20(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// lwzx r9,r6,r10
	ctx.r9.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r10.u32);
	// lwzx r10,r11,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r9,4(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// lwz r10,4(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// cmplw cr6,r9,r10
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x8281458c
	if (!ctx.cr6.eq) goto loc_8281458C;
	// lwz r10,20(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// lwz r9,16(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// lwzx r10,r11,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r29,4(r10)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// rlwinm r29,r29,2,0,29
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r29,r9
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r9.u32);
	// lwz r9,4(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// rlwinm. r9,r9,0,27,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x10;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq 0x8281458c
	if (ctx.cr0.eq) goto loc_8281458C;
	// lwz r10,12(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// cmplw cr6,r10,r5
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r5.u32, ctx.xer);
	// ble cr6,0x8281458c
	if (!ctx.cr6.gt) goto loc_8281458C;
	// cmpw cr6,r7,r10
	ctx.cr6.Compare<i32>(ctx.r7.s32, ctx.r10.s32, ctx.xer);
	// bgt cr6,0x82814578
	if (ctx.cr6.gt) goto loc_82814578;
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
loc_82814578:
	// lwz r10,20(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// lwzx r10,r11,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r9,12(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
	// stw r9,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r9.u32);
loc_8281458C:
	// lwz r10,8(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r8,r10
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r10.u32, ctx.xer);
	// blt cr6,0x82814520
	if (ctx.cr6.lt) goto loc_82814520;
	// cmpwi cr6,r7,-1
	ctx.cr6.Compare<i32>(ctx.r7.s32, -1, ctx.xer);
	// beq cr6,0x828145b4
	if (ctx.cr6.eq) goto loc_828145B4;
	// lwz r11,20(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// lwzx r11,r6,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r11.u32);
	// stw r7,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r7.u32);
loc_828145B4:
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// addi r4,r4,1
	ctx.r4.s64 = ctx.r4.s64 + 1;
	// addi r6,r6,4
	ctx.r6.s64 = ctx.r6.s64 + 4;
	// cmplw cr6,r4,r11
	ctx.cr6.Compare<u32>(ctx.r4.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x82814454
	if (ctx.cr6.lt) goto loc_82814454;
loc_828145C8:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8282A498) {
	REX_FUNC_PROLOGUE();
	// lwz r11,224(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 224);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8282a4ac
	if (!ctx.cr6.eq) goto loc_8282A4AC;
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
loc_8282A4AC:
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// li r10,0
	ctx.r10.s64 = 0;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x8282a51c
	if (!ctx.cr6.gt) goto loc_8282A51C;
	// li r9,0
	ctx.r9.s64 = 0;
loc_8282A4C0:
	// lwz r11,20(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// lwzx r11,r11,r9
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// lwz r8,68(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
	// cmpwi cr6,r8,-1
	ctx.cr6.Compare<i32>(ctx.r8.s32, -1, ctx.xer);
	// beq cr6,0x8282a508
	if (ctx.cr6.eq) goto loc_8282A508;
	// lwz r8,224(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 224);
	// lwz r7,68(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
	// lwz r6,12(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// rlwinm r7,r7,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r8,20(r8)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + 20);
	// lwzx r8,r7,r8
	ctx.r8.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r8.u32);
	// stw r6,12(r8)
	REX_STORE_U32(ctx.r8.u32 + 12, ctx.r6.u32);
	// lwz r8,224(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 224);
	// lwz r11,68(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r8,20(r8)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + 20);
	// lwzx r11,r11,r8
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r8.u32);
	// stw r10,68(r11)
	REX_STORE_U32(ctx.r11.u32 + 68, ctx.r10.u32);
loc_8282A508:
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x8282a4c0
	if (ctx.cr6.lt) goto loc_8282A4C0;
loc_8282A51C:
	// lwz r3,224(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 224);
	// b 0x82821ab8
	REX_MUSTTAIL return sub_82821AB8(ctx, base);
}

DEFINE_REX_FUNC(sub_828344E0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x828344E8;
	__savegprlr_29(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne 0x8283451c
	if (!ctx.cr0.eq) goto loc_8283451C;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r6,r11,-5668
	ctx.r6.s64 = ctx.r11.s64 + -5668;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82834348
	ctx.lr = 0x82834510;
	sub_82834348(ctx, base);
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// ori r3,r3,16389
	ctx.r3.u64 = ctx.r3.u64 | 16389;
	// b 0x828345c8
	goto loc_828345C8;
loc_8283451C:
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// li r29,0
	ctx.r29.s64 = 0;
	// cmpwi cr6,r10,4
	ctx.cr6.Compare<i32>(ctx.r10.s32, 4, ctx.xer);
	// bne cr6,0x828345b4
	if (!ctx.cr6.eq) goto loc_828345B4;
	// lwz r10,32(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq 0x828345b4
	if (ctx.cr0.eq) goto loc_828345B4;
	// lwz r10,16(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// cmpwi cr6,r10,4
	ctx.cr6.Compare<i32>(ctx.r10.s32, 4, ctx.xer);
	// beq cr6,0x828345b4
	if (ctx.cr6.eq) goto loc_828345B4;
	// addi r31,r11,24
	ctx.r31.s64 = ctx.r11.s64 + 24;
	// b 0x82834580
	goto loc_82834580;
loc_8283454C:
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// li r10,1
	ctx.r10.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r10,44(r11)
	REX_STORE_U32(ctx.r11.u32 + 44, ctx.r10.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,16(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// lwz r5,8(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r4,32(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 32);
	// bl 0x82833840
	ctx.lr = 0x82834570;
	sub_82833840(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x828345c8
	if (ctx.cr0.lt) goto loc_828345C8;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r31,r11,12
	ctx.r31.s64 = ctx.r11.s64 + 12;
loc_82834580:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne 0x8283454c
	if (!ctx.cr0.eq) goto loc_8283454C;
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// lwz r11,32(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// lwz r11,24(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// lwz r10,32(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// lwz r11,24(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// stw r11,24(r10)
	REX_STORE_U32(ctx.r10.u32 + 24, ctx.r11.u32);
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// stw r29,24(r11)
	REX_STORE_U32(ctx.r11.u32 + 24, ctx.r29.u32);
loc_828345B4:
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// li r3,0
	ctx.r3.s64 = 0;
	// lwz r10,32(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r29.u32);
loc_828345C8:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82842B60) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x82842B68;
	__savegprlr_23(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r25,0
	ctx.r25.s64 = 0;
	// addi r11,r31,1032
	ctx.r11.s64 = ctx.r31.s64 + 1032;
	// addi r24,r31,32
	ctx.r24.s64 = ctx.r31.s64 + 32;
	// li r26,-1
	ctx.r26.s64 = -1;
	// mr r30,r25
	ctx.r30.u64 = ctx.r25.u64;
	// stw r25,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r25.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// stw r25,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r25.u32);
	// addi r27,r11,-23936
	ctx.r27.s64 = ctx.r11.s64 + -23936;
	// stw r26,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r26.u32);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// stw r24,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r24.u32);
	// sth r25,0(r24)
	REX_STORE_U16(ctx.r24.u32 + 0, ctx.r25.u16);
	// addi r23,r11,16164
	ctx.r23.s64 = ctx.r11.s64 + 16164;
loc_82842BAC:
	// rlwinm r29,r30,1,0,30
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r11,r27,-992
	ctx.r11.s64 = ctx.r27.s64 + -992;
	// lhax r11,r29,r11
	ctx.r11.s64 = i16(REX_LOAD_U16(ctx.r29.u32 + ctx.r11.u32));
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x82842ca8
	if (!ctx.cr0.eq) goto loc_82842CA8;
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bge cr6,0x82842be4
	if (!ctx.cr6.lt) goto loc_82842BE4;
	// lwz r3,3032(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 3032);
	// bl 0x8283c668
	ctx.lr = 0x82842BD4;
	sub_8283C668(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// stw r3,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r3.u32);
	// bge 0x82842be4
	if (!ctx.cr0.lt) goto loc_82842BE4;
	// stw r25,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r25.u32);
loc_82842BE4:
	// addi r11,r27,232
	ctx.r11.s64 = ctx.r27.s64 + 232;
	// lhax r10,r29,r11
	ctx.r10.s64 = i16(REX_LOAD_U16(ctx.r29.u32 + ctx.r11.u32));
	// cmpwi r10,0
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82842c6c
	if (ctx.cr0.eq) goto loc_82842C6C;
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// cmplwi cr6,r10,3475
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3475, ctx.xer);
	// bgt cr6,0x82842c6c
	if (ctx.cr6.gt) goto loc_82842C6C;
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r9,r27,9400
	ctx.r9.s64 = ctx.r27.s64 + 9400;
	// lhax r9,r10,r9
	ctx.r9.s64 = i16(REX_LOAD_U16(ctx.r10.u32 + ctx.r9.u32));
	// cmpw cr6,r9,r11
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r11.s32, ctx.xer);
	// bne cr6,0x82842c6c
	if (!ctx.cr6.eq) goto loc_82842C6C;
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r9,r31,1030
	ctx.r9.s64 = ctx.r31.s64 + 1030;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// bge cr6,0x82843b80
	if (!ctx.cr6.lt) goto loc_82843B80;
	// addi r9,r27,2448
	ctx.r9.s64 = ctx.r27.s64 + 2448;
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// lhax r30,r10,r9
	ctx.r30.s64 = i16(REX_LOAD_U16(ctx.r10.u32 + ctx.r9.u32));
	// stw r11,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// sth r30,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r30.u16);
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r10,28(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// stw r26,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r26.u32);
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble 0x82842bac
	if (!ctx.cr0.gt) goto loc_82842BAC;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// b 0x82842bac
	goto loc_82842BAC;
loc_82842C6C:
	// addi r11,r27,1224
	ctx.r11.s64 = ctx.r27.s64 + 1224;
	// lhax r10,r29,r11
	ctx.r10.s64 = i16(REX_LOAD_U16(ctx.r29.u32 + ctx.r11.u32));
	// cmpwi r10,0
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82843aa8
	if (ctx.cr0.eq) goto loc_82843AA8;
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// cmplwi cr6,r10,3475
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3475, ctx.xer);
	// bgt cr6,0x82843aa8
	if (ctx.cr6.gt) goto loc_82843AA8;
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r9,r27,9400
	ctx.r9.s64 = ctx.r27.s64 + 9400;
	// lhax r9,r10,r9
	ctx.r9.s64 = i16(REX_LOAD_U16(ctx.r10.u32 + ctx.r9.u32));
	// cmpw cr6,r9,r11
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r11.s32, ctx.xer);
	// bne cr6,0x82843aa8
	if (!ctx.cr6.eq) goto loc_82843AA8;
	// addi r11,r27,2448
	ctx.r11.s64 = ctx.r27.s64 + 2448;
	// lhax r11,r10,r11
	ctx.r11.s64 = i16(REX_LOAD_U16(ctx.r10.u32 + ctx.r11.u32));
loc_82842CA8:
	// rlwinm r30,r11,1,0,30
	ctx.r30.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// addi r9,r27,-1592
	ctx.r9.s64 = ctx.r27.s64 + -1592;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// cmplwi cr6,r11,295
	ctx.cr6.Compare<u32>(ctx.r11.u32, 295, ctx.xer);
	// lhax r29,r30,r9
	ctx.r29.s64 = i16(REX_LOAD_U16(ctx.r30.u32 + ctx.r9.u32));
	// rlwinm r28,r29,2,0,29
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// subf r10,r28,r10
	ctx.r10.u64 = ctx.r10.u64 - ctx.r28.u64;
	// lwz r10,4(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r10,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r10.u32);
	// bgt cr6,0x82843994
	if (ctx.cr6.gt) goto loc_82843994;
	// lis r12,-32254
	ctx.r12.s64 = -2113798144;
	// addi r12,r12,-6608
	ctx.r12.s64 = ctx.r12.s64 + -6608;
	// rlwinm r0,r11,1,0,30
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U16(ctx.r12.u32 + ctx.r0.u32);
	// lis r12,-32124
	ctx.r12.s64 = -2105278464;
	// addi r12,r12,11516
	ctx.r12.s64 = ctx.r12.s64 + 11516;
	// add r12,r12,r0
	ctx.r12.u64 = ctx.r12.u64 + ctx.r0.u64;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// nop 
	// bctr 
	switch (ctx.r11.u32) {
	case 0:
		goto loc_82842CFC;
	case 1:
		goto loc_82842D04;
	case 2:
		goto loc_82842D10;
	case 3:
		goto loc_82842D1C;
	case 4:
		goto loc_82842D28;
	case 5:
		goto loc_82842D30;
	case 6:
		goto loc_82842D3C;
	case 7:
		goto loc_82842D48;
	case 8:
		goto loc_82842D54;
	case 9:
		goto loc_82842D60;
	case 10:
		goto loc_82842D6C;
	case 11:
		goto loc_82842D78;
	case 12:
		goto loc_82842D84;
	case 13:
		goto loc_82842D8C;
	case 14:
		goto loc_82842D94;
	case 15:
		goto loc_82842D9C;
	case 16:
		goto loc_82842DA4;
	case 17:
		goto loc_82842DAC;
	case 18:
		goto loc_82842DB4;
	case 19:
		goto loc_82842DC0;
	case 20:
		goto loc_82842DCC;
	case 21:
		goto loc_82842DD8;
	case 22:
		goto loc_82842DE4;
	case 23:
		goto loc_82842DEC;
	case 24:
		goto loc_82842DF4;
	case 25:
		goto loc_82842DFC;
	case 26:
		goto loc_82842E08;
	case 27:
		goto loc_82842E14;
	case 28:
		goto loc_82842E20;
	case 29:
		goto loc_82842E2C;
	case 30:
		goto loc_82842E38;
	case 31:
		goto loc_82842E44;
	case 32:
		goto loc_82842E50;
	case 33:
		goto loc_82842E5C;
	case 34:
		goto loc_82842E68;
	case 35:
		goto loc_82842E74;
	case 36:
		goto loc_82842E80;
	case 37:
		goto loc_82842E8C;
	case 38:
		goto loc_82842E98;
	case 39:
		goto loc_82842EA4;
	case 40:
		goto loc_82842EB0;
	case 41:
		goto loc_82842EBC;
	case 42:
		goto loc_82842EC8;
	case 43:
		goto loc_82842ED0;
	case 44:
		goto loc_82842EDC;
	case 45:
		goto loc_82842EE8;
	case 46:
		goto loc_82842EF4;
	case 47:
		goto loc_82842F00;
	case 48:
		goto loc_82842F08;
	case 49:
		goto loc_82842F10;
	case 50:
		goto loc_82842F18;
	case 51:
		goto loc_82842F20;
	case 52:
		goto loc_82842F28;
	case 53:
		goto loc_82842F30;
	case 54:
		goto loc_82842F3C;
	case 55:
		goto loc_82842F44;
	case 56:
		goto loc_82842F50;
	case 57:
		goto loc_82842F58;
	case 58:
		goto loc_82842F60;
	case 59:
		goto loc_82842F68;
	case 60:
		goto loc_82842F70;
	case 61:
		goto loc_82842F78;
	case 62:
		goto loc_82842F80;
	case 63:
		goto loc_82842F88;
	case 64:
		goto loc_82842F90;
	case 65:
		goto loc_82842F98;
	case 66:
		goto loc_82842FA0;
	case 67:
		goto loc_82842FA8;
	case 68:
		goto loc_82842FB0;
	case 69:
		goto loc_82842FB8;
	case 70:
		goto loc_82842FC0;
	case 71:
		goto loc_82842FC8;
	case 72:
		goto loc_82842FD0;
	case 73:
		goto loc_82842FDC;
	case 74:
		goto loc_82842FE8;
	case 75:
		goto loc_82842FF4;
	case 76:
		goto loc_82843000;
	case 77:
		goto loc_8284300C;
	case 78:
		goto loc_82843018;
	case 79:
		goto loc_82843020;
	case 80:
		goto loc_8284302C;
	case 81:
		goto loc_82843038;
	case 82:
		goto loc_82843040;
	case 83:
		goto loc_8284304C;
	case 84:
		goto loc_82843058;
	case 85:
		goto loc_82843064;
	case 86:
		goto loc_82843070;
	case 87:
		goto loc_8284307C;
	case 88:
		goto loc_82843084;
	case 89:
		goto loc_82843090;
	case 90:
		goto loc_8284309C;
	case 91:
		goto loc_828430A8;
	case 92:
		goto loc_828430B4;
	case 93:
		goto loc_828430C0;
	case 94:
		goto loc_828430CC;
	case 95:
		goto loc_828430D8;
	case 96:
		goto loc_828430E0;
	case 97:
		goto loc_828430EC;
	case 98:
		goto loc_828430F4;
	case 99:
		goto loc_82843100;
	case 100:
		goto loc_8284310C;
	case 101:
		goto loc_82843114;
	case 102:
		goto loc_82843120;
	case 103:
		goto loc_8284312C;
	case 104:
		goto loc_82843138;
	case 105:
		goto loc_82843140;
	case 106:
		goto loc_8284314C;
	case 107:
		goto loc_82843158;
	case 108:
		goto loc_82843164;
	case 109:
		goto loc_82843170;
	case 110:
		goto loc_8284317C;
	case 111:
		goto loc_82843188;
	case 112:
		goto loc_82843194;
	case 113:
		goto loc_828431A0;
	case 114:
		goto loc_828431AC;
	case 115:
		goto loc_828431B8;
	case 116:
		goto loc_828431C4;
	case 117:
		goto loc_828431D0;
	case 118:
		goto loc_828431DC;
	case 119:
		goto loc_828431E8;
	case 120:
		goto loc_828431F4;
	case 121:
		goto loc_828431FC;
	case 122:
		goto loc_82843204;
	case 123:
		goto loc_82843210;
	case 124:
		goto loc_8284321C;
	case 125:
		goto loc_82843228;
	case 126:
		goto loc_82843234;
	case 127:
		goto loc_82843240;
	case 128:
		goto loc_8284324C;
	case 129:
		goto loc_82843258;
	case 130:
		goto loc_82843260;
	case 131:
		goto loc_82843268;
	case 132:
		goto loc_82843270;
	case 133:
		goto loc_82843278;
	case 134:
		goto loc_82843284;
	case 135:
		goto loc_82843290;
	case 136:
		goto loc_8284329C;
	case 137:
		goto loc_828432A8;
	case 138:
		goto loc_828432B0;
	case 139:
		goto loc_828432B8;
	case 140:
		goto loc_828432C4;
	case 141:
		goto loc_828432D0;
	case 142:
		goto loc_828432DC;
	case 143:
		goto loc_828432E8;
	case 144:
		goto loc_828432F4;
	case 145:
		goto loc_828432FC;
	case 146:
		goto loc_82843304;
	case 147:
		goto loc_82843310;
	case 148:
		goto loc_8284331C;
	case 149:
		goto loc_82843328;
	case 150:
		goto loc_82843330;
	case 151:
		goto loc_8284333C;
	case 152:
		goto loc_82843344;
	case 153:
		goto loc_8284334C;
	case 154:
		goto loc_82843358;
	case 155:
		goto loc_82843364;
	case 156:
		goto loc_8284336C;
	case 157:
		goto loc_82843374;
	case 158:
		goto loc_82843380;
	case 159:
		goto loc_8284338C;
	case 160:
		goto loc_82843394;
	case 161:
		goto loc_828433A0;
	case 162:
		goto loc_828433A8;
	case 163:
		goto loc_828433B4;
	case 164:
		goto loc_828433C0;
	case 165:
		goto loc_828433CC;
	case 166:
		goto loc_828433D4;
	case 167:
		goto loc_828433E0;
	case 168:
		goto loc_828433EC;
	case 169:
		goto loc_828433F8;
	case 170:
		goto loc_82843404;
	case 171:
		goto loc_82843410;
	case 172:
		goto loc_8284341C;
	case 173:
		goto loc_82843428;
	case 174:
		goto loc_82843434;
	case 175:
		goto loc_82843440;
	case 176:
		goto loc_8284344C;
	case 177:
		goto loc_82843458;
	case 178:
		goto loc_82843460;
	case 179:
		goto loc_82843468;
	case 180:
		goto loc_82843474;
	case 181:
		goto loc_82843480;
	case 182:
		goto loc_82843488;
	case 183:
		goto loc_82843494;
	case 184:
		goto loc_8284349C;
	case 185:
		goto loc_828434A8;
	case 186:
		goto loc_828434B4;
	case 187:
		goto loc_828434C0;
	case 188:
		goto loc_828434CC;
	case 189:
		goto loc_828434D8;
	case 190:
		goto loc_828434E4;
	case 191:
		goto loc_828434F0;
	case 192:
		goto loc_828434FC;
	case 193:
		goto loc_82843504;
	case 194:
		goto loc_8284350C;
	case 195:
		goto loc_82843518;
	case 196:
		goto loc_82843524;
	case 197:
		goto loc_82843530;
	case 198:
		goto loc_8284353C;
	case 199:
		goto loc_82843548;
	case 200:
		goto loc_82843554;
	case 201:
		goto loc_82843560;
	case 202:
		goto loc_8284356C;
	case 203:
		goto loc_82843578;
	case 204:
		goto loc_82843584;
	case 205:
		goto loc_82843590;
	case 206:
		goto loc_8284359C;
	case 207:
		goto loc_828435A8;
	case 208:
		goto loc_828435B4;
	case 209:
		goto loc_828435C0;
	case 210:
		goto loc_828435CC;
	case 211:
		goto loc_828435D8;
	case 212:
		goto loc_828435E4;
	case 213:
		goto loc_828435F0;
	case 214:
		goto loc_828435FC;
	case 215:
		goto loc_82843608;
	case 216:
		goto loc_82843614;
	case 217:
		goto loc_82843620;
	case 218:
		goto loc_8284362C;
	case 219:
		goto loc_82843638;
	case 220:
		goto loc_82843644;
	case 221:
		goto loc_82843650;
	case 222:
		goto loc_8284365C;
	case 223:
		goto loc_82843668;
	case 224:
		goto loc_82843674;
	case 225:
		goto loc_82843680;
	case 226:
		goto loc_8284368C;
	case 227:
		goto loc_82843698;
	case 228:
		goto loc_828436A4;
	case 229:
		goto loc_828436B0;
	case 230:
		goto loc_828436BC;
	case 231:
		goto loc_828436C8;
	case 232:
		goto loc_828436D4;
	case 233:
		goto loc_828436E0;
	case 234:
		goto loc_828436EC;
	case 235:
		goto loc_828436F8;
	case 236:
		goto loc_82843704;
	case 237:
		goto loc_82843710;
	case 238:
		goto loc_8284371C;
	case 239:
		goto loc_82843728;
	case 240:
		goto loc_82843734;
	case 241:
		goto loc_82843740;
	case 242:
		goto loc_8284374C;
	case 243:
		goto loc_82843758;
	case 244:
		goto loc_82843764;
	case 245:
		goto loc_82843770;
	case 246:
		goto loc_8284377C;
	case 247:
		goto loc_82843788;
	case 248:
		goto loc_82843794;
	case 249:
		goto loc_828437A0;
	case 250:
		goto loc_828437AC;
	case 251:
		goto loc_828437B8;
	case 252:
		goto loc_828437C4;
	case 253:
		goto loc_828437D0;
	case 254:
		goto loc_828437DC;
	case 255:
		goto loc_828437E8;
	case 256:
		goto loc_828437F4;
	case 257:
		goto loc_828437FC;
	case 258:
		goto loc_82843808;
	case 259:
		goto loc_82843814;
	case 260:
		goto loc_82843820;
	case 261:
		goto loc_8284382C;
	case 262:
		goto loc_82843838;
	case 263:
		goto loc_82843844;
	case 264:
		goto loc_82843850;
	case 265:
		goto loc_8284385C;
	case 266:
		goto loc_82843868;
	case 267:
		goto loc_82843874;
	case 268:
		goto loc_82843880;
	case 269:
		goto loc_8284388C;
	case 270:
		goto loc_82843898;
	case 271:
		goto loc_828438A4;
	case 272:
		goto loc_828438B0;
	case 273:
		goto loc_828438BC;
	case 274:
		goto loc_828438C4;
	case 275:
		goto loc_828438CC;
	case 276:
		goto loc_828438D4;
	case 277:
		goto loc_828438E0;
	case 278:
		goto loc_828438EC;
	case 279:
		goto loc_828438F4;
	case 280:
		goto loc_82843900;
	case 281:
		goto loc_8284390C;
	case 282:
		goto loc_82843914;
	case 283:
		goto loc_8284391C;
	case 284:
		goto loc_82843924;
	case 285:
		goto loc_8284392C;
	case 286:
		goto loc_82843934;
	case 287:
		goto loc_8284393C;
	case 288:
		goto loc_82843944;
	case 289:
		goto loc_82843950;
	case 290:
		goto loc_8284395C;
	case 291:
		goto loc_82843964;
	case 292:
		goto loc_8284396C;
	case 293:
		goto loc_82843974;
	case 294:
		goto loc_8284397C;
	case 295:
		goto loc_82843984;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_82842CFC:
	// li r4,0
	ctx.r4.s64 = 0;
	// b 0x82843988
	goto loc_82843988;
loc_82842D04:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,1
	ctx.r4.s64 = 1;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842D10:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,2
	ctx.r4.s64 = 2;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842D1C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,3
	ctx.r4.s64 = 3;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842D28:
	// li r4,4
	ctx.r4.s64 = 4;
	// b 0x82843988
	goto loc_82843988;
loc_82842D30:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,5
	ctx.r4.s64 = 5;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842D3C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,6
	ctx.r4.s64 = 6;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842D48:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,7
	ctx.r4.s64 = 7;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842D54:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,8
	ctx.r4.s64 = 8;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842D60:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,9
	ctx.r4.s64 = 9;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842D6C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,10
	ctx.r4.s64 = 10;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842D78:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,11
	ctx.r4.s64 = 11;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842D84:
	// li r4,12
	ctx.r4.s64 = 12;
	// b 0x82843988
	goto loc_82843988;
loc_82842D8C:
	// li r4,13
	ctx.r4.s64 = 13;
	// b 0x82843988
	goto loc_82843988;
loc_82842D94:
	// li r4,14
	ctx.r4.s64 = 14;
	// b 0x82843988
	goto loc_82843988;
loc_82842D9C:
	// li r4,15
	ctx.r4.s64 = 15;
	// b 0x82843988
	goto loc_82843988;
loc_82842DA4:
	// li r4,16
	ctx.r4.s64 = 16;
	// b 0x82843988
	goto loc_82843988;
loc_82842DAC:
	// li r4,17
	ctx.r4.s64 = 17;
	// b 0x82843988
	goto loc_82843988;
loc_82842DB4:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,18
	ctx.r4.s64 = 18;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842DC0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,19
	ctx.r4.s64 = 19;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842DCC:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,20
	ctx.r4.s64 = 20;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842DD8:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,21
	ctx.r4.s64 = 21;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842DE4:
	// li r4,22
	ctx.r4.s64 = 22;
	// b 0x82843988
	goto loc_82843988;
loc_82842DEC:
	// li r4,23
	ctx.r4.s64 = 23;
	// b 0x82843988
	goto loc_82843988;
loc_82842DF4:
	// li r4,24
	ctx.r4.s64 = 24;
	// b 0x82843988
	goto loc_82843988;
loc_82842DFC:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,25
	ctx.r4.s64 = 25;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E08:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,26
	ctx.r4.s64 = 26;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E14:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,29
	ctx.r4.s64 = 29;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E20:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,30
	ctx.r4.s64 = 30;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E2C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,31
	ctx.r4.s64 = 31;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E38:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,32
	ctx.r4.s64 = 32;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E44:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,33
	ctx.r4.s64 = 33;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E50:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,34
	ctx.r4.s64 = 34;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E5C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,35
	ctx.r4.s64 = 35;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E68:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,36
	ctx.r4.s64 = 36;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E74:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,37
	ctx.r4.s64 = 37;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E80:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,38
	ctx.r4.s64 = 38;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E8C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,39
	ctx.r4.s64 = 39;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842E98:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,40
	ctx.r4.s64 = 40;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842EA4:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,41
	ctx.r4.s64 = 41;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842EB0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,42
	ctx.r4.s64 = 42;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842EBC:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,43
	ctx.r4.s64 = 43;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842EC8:
	// li r4,44
	ctx.r4.s64 = 44;
	// b 0x82843988
	goto loc_82843988;
loc_82842ED0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,45
	ctx.r4.s64 = 45;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842EDC:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,46
	ctx.r4.s64 = 46;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842EE8:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,47
	ctx.r4.s64 = 47;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842EF4:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,48
	ctx.r4.s64 = 48;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842F00:
	// li r4,49
	ctx.r4.s64 = 49;
	// b 0x82843988
	goto loc_82843988;
loc_82842F08:
	// li r4,50
	ctx.r4.s64 = 50;
	// b 0x82843988
	goto loc_82843988;
loc_82842F10:
	// li r4,51
	ctx.r4.s64 = 51;
	// b 0x82843988
	goto loc_82843988;
loc_82842F18:
	// li r4,52
	ctx.r4.s64 = 52;
	// b 0x82843988
	goto loc_82843988;
loc_82842F20:
	// li r4,53
	ctx.r4.s64 = 53;
	// b 0x82843988
	goto loc_82843988;
loc_82842F28:
	// li r4,54
	ctx.r4.s64 = 54;
	// b 0x82843988
	goto loc_82843988;
loc_82842F30:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,55
	ctx.r4.s64 = 55;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842F3C:
	// li r4,56
	ctx.r4.s64 = 56;
	// b 0x82843988
	goto loc_82843988;
loc_82842F44:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,57
	ctx.r4.s64 = 57;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842F50:
	// li r4,58
	ctx.r4.s64 = 58;
	// b 0x82843988
	goto loc_82843988;
loc_82842F58:
	// li r4,59
	ctx.r4.s64 = 59;
	// b 0x82843988
	goto loc_82843988;
loc_82842F60:
	// li r4,60
	ctx.r4.s64 = 60;
	// b 0x82843988
	goto loc_82843988;
loc_82842F68:
	// li r4,61
	ctx.r4.s64 = 61;
	// b 0x82843988
	goto loc_82843988;
loc_82842F70:
	// li r4,62
	ctx.r4.s64 = 62;
	// b 0x82843988
	goto loc_82843988;
loc_82842F78:
	// li r4,63
	ctx.r4.s64 = 63;
	// b 0x82843988
	goto loc_82843988;
loc_82842F80:
	// li r4,64
	ctx.r4.s64 = 64;
	// b 0x82843988
	goto loc_82843988;
loc_82842F88:
	// li r4,65
	ctx.r4.s64 = 65;
	// b 0x82843988
	goto loc_82843988;
loc_82842F90:
	// li r4,66
	ctx.r4.s64 = 66;
	// b 0x82843988
	goto loc_82843988;
loc_82842F98:
	// li r4,67
	ctx.r4.s64 = 67;
	// b 0x82843988
	goto loc_82843988;
loc_82842FA0:
	// li r4,68
	ctx.r4.s64 = 68;
	// b 0x82843988
	goto loc_82843988;
loc_82842FA8:
	// li r4,69
	ctx.r4.s64 = 69;
	// b 0x82843988
	goto loc_82843988;
loc_82842FB0:
	// li r4,70
	ctx.r4.s64 = 70;
	// b 0x82843988
	goto loc_82843988;
loc_82842FB8:
	// li r4,71
	ctx.r4.s64 = 71;
	// b 0x82843988
	goto loc_82843988;
loc_82842FC0:
	// li r4,72
	ctx.r4.s64 = 72;
	// b 0x82843988
	goto loc_82843988;
loc_82842FC8:
	// li r4,73
	ctx.r4.s64 = 73;
	// b 0x82843988
	goto loc_82843988;
loc_82842FD0:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,74
	ctx.r4.s64 = 74;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842FDC:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,75
	ctx.r4.s64 = 75;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842FE8:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,76
	ctx.r4.s64 = 76;
	// b 0x8284398c
	goto loc_8284398C;
loc_82842FF4:
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,77
	ctx.r4.s64 = 77;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843000:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,78
	ctx.r4.s64 = 78;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284300C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,79
	ctx.r4.s64 = 79;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843018:
	// li r4,80
	ctx.r4.s64 = 80;
	// b 0x82843988
	goto loc_82843988;
loc_82843020:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,81
	ctx.r4.s64 = 81;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284302C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,82
	ctx.r4.s64 = 82;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843038:
	// li r4,83
	ctx.r4.s64 = 83;
	// b 0x82843988
	goto loc_82843988;
loc_82843040:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,84
	ctx.r4.s64 = 84;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284304C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,85
	ctx.r4.s64 = 85;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843058:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,86
	ctx.r4.s64 = 86;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843064:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,87
	ctx.r4.s64 = 87;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843070:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,88
	ctx.r4.s64 = 88;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284307C:
	// li r4,89
	ctx.r4.s64 = 89;
	// b 0x82843988
	goto loc_82843988;
loc_82843084:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,90
	ctx.r4.s64 = 90;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843090:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,91
	ctx.r4.s64 = 91;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284309C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,92
	ctx.r4.s64 = 92;
	// b 0x8284398c
	goto loc_8284398C;
loc_828430A8:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,93
	ctx.r4.s64 = 93;
	// b 0x8284398c
	goto loc_8284398C;
loc_828430B4:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,94
	ctx.r4.s64 = 94;
	// b 0x8284398c
	goto loc_8284398C;
loc_828430C0:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,95
	ctx.r4.s64 = 95;
	// b 0x8284398c
	goto loc_8284398C;
loc_828430CC:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,96
	ctx.r4.s64 = 96;
	// b 0x8284398c
	goto loc_8284398C;
loc_828430D8:
	// li r4,97
	ctx.r4.s64 = 97;
	// b 0x82843988
	goto loc_82843988;
loc_828430E0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,98
	ctx.r4.s64 = 98;
	// b 0x8284398c
	goto loc_8284398C;
loc_828430EC:
	// li r4,99
	ctx.r4.s64 = 99;
	// b 0x82843988
	goto loc_82843988;
loc_828430F4:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,100
	ctx.r4.s64 = 100;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843100:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,101
	ctx.r4.s64 = 101;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284310C:
	// li r4,102
	ctx.r4.s64 = 102;
	// b 0x82843988
	goto loc_82843988;
loc_82843114:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,103
	ctx.r4.s64 = 103;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843120:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,104
	ctx.r4.s64 = 104;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284312C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,105
	ctx.r4.s64 = 105;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843138:
	// li r4,106
	ctx.r4.s64 = 106;
	// b 0x82843988
	goto loc_82843988;
loc_82843140:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,107
	ctx.r4.s64 = 107;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284314C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,108
	ctx.r4.s64 = 108;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843158:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,109
	ctx.r4.s64 = 109;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843164:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,110
	ctx.r4.s64 = 110;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843170:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,111
	ctx.r4.s64 = 111;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284317C:
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,112
	ctx.r4.s64 = 112;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843188:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,113
	ctx.r4.s64 = 113;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843194:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,114
	ctx.r4.s64 = 114;
	// b 0x8284398c
	goto loc_8284398C;
loc_828431A0:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,115
	ctx.r4.s64 = 115;
	// b 0x8284398c
	goto loc_8284398C;
loc_828431AC:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,116
	ctx.r4.s64 = 116;
	// b 0x8284398c
	goto loc_8284398C;
loc_828431B8:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,117
	ctx.r4.s64 = 117;
	// b 0x8284398c
	goto loc_8284398C;
loc_828431C4:
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,118
	ctx.r4.s64 = 118;
	// b 0x8284398c
	goto loc_8284398C;
loc_828431D0:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,119
	ctx.r4.s64 = 119;
	// b 0x8284398c
	goto loc_8284398C;
loc_828431DC:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,120
	ctx.r4.s64 = 120;
	// b 0x8284398c
	goto loc_8284398C;
loc_828431E8:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,121
	ctx.r4.s64 = 121;
	// b 0x8284398c
	goto loc_8284398C;
loc_828431F4:
	// li r4,122
	ctx.r4.s64 = 122;
	// b 0x82843988
	goto loc_82843988;
loc_828431FC:
	// li r4,123
	ctx.r4.s64 = 123;
	// b 0x82843988
	goto loc_82843988;
loc_82843204:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,124
	ctx.r4.s64 = 124;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843210:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,125
	ctx.r4.s64 = 125;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284321C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,126
	ctx.r4.s64 = 126;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843228:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,127
	ctx.r4.s64 = 127;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843234:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,128
	ctx.r4.s64 = 128;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843240:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,131
	ctx.r4.s64 = 131;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284324C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,132
	ctx.r4.s64 = 132;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843258:
	// li r4,133
	ctx.r4.s64 = 133;
	// b 0x82843988
	goto loc_82843988;
loc_82843260:
	// li r4,134
	ctx.r4.s64 = 134;
	// b 0x82843988
	goto loc_82843988;
loc_82843268:
	// li r4,135
	ctx.r4.s64 = 135;
	// b 0x82843988
	goto loc_82843988;
loc_82843270:
	// li r4,136
	ctx.r4.s64 = 136;
	// b 0x82843988
	goto loc_82843988;
loc_82843278:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,137
	ctx.r4.s64 = 137;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843284:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,138
	ctx.r4.s64 = 138;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843290:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,139
	ctx.r4.s64 = 139;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284329C:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,140
	ctx.r4.s64 = 140;
	// b 0x8284398c
	goto loc_8284398C;
loc_828432A8:
	// li r4,141
	ctx.r4.s64 = 141;
	// b 0x82843988
	goto loc_82843988;
loc_828432B0:
	// li r4,142
	ctx.r4.s64 = 142;
	// b 0x82843988
	goto loc_82843988;
loc_828432B8:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,143
	ctx.r4.s64 = 143;
	// b 0x8284398c
	goto loc_8284398C;
loc_828432C4:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,144
	ctx.r4.s64 = 144;
	// b 0x8284398c
	goto loc_8284398C;
loc_828432D0:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,145
	ctx.r4.s64 = 145;
	// b 0x8284398c
	goto loc_8284398C;
loc_828432DC:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,146
	ctx.r4.s64 = 146;
	// b 0x8284398c
	goto loc_8284398C;
loc_828432E8:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,147
	ctx.r4.s64 = 147;
	// b 0x8284398c
	goto loc_8284398C;
loc_828432F4:
	// li r4,148
	ctx.r4.s64 = 148;
	// b 0x82843988
	goto loc_82843988;
loc_828432FC:
	// li r4,149
	ctx.r4.s64 = 149;
	// b 0x82843988
	goto loc_82843988;
loc_82843304:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,150
	ctx.r4.s64 = 150;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843310:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,151
	ctx.r4.s64 = 151;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284331C:
	// li r5,5
	ctx.r5.s64 = 5;
	// li r4,152
	ctx.r4.s64 = 152;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843328:
	// li r4,153
	ctx.r4.s64 = 153;
	// b 0x82843988
	goto loc_82843988;
loc_82843330:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,154
	ctx.r4.s64 = 154;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284333C:
	// li r4,155
	ctx.r4.s64 = 155;
	// b 0x82843988
	goto loc_82843988;
loc_82843344:
	// li r4,156
	ctx.r4.s64 = 156;
	// b 0x82843988
	goto loc_82843988;
loc_8284334C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,157
	ctx.r4.s64 = 157;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843358:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,158
	ctx.r4.s64 = 158;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843364:
	// li r4,159
	ctx.r4.s64 = 159;
	// b 0x82843988
	goto loc_82843988;
loc_8284336C:
	// li r4,160
	ctx.r4.s64 = 160;
	// b 0x82843988
	goto loc_82843988;
loc_82843374:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,161
	ctx.r4.s64 = 161;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843380:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,162
	ctx.r4.s64 = 162;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284338C:
	// li r4,163
	ctx.r4.s64 = 163;
	// b 0x82843988
	goto loc_82843988;
loc_82843394:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,164
	ctx.r4.s64 = 164;
	// b 0x8284398c
	goto loc_8284398C;
loc_828433A0:
	// li r4,165
	ctx.r4.s64 = 165;
	// b 0x82843988
	goto loc_82843988;
loc_828433A8:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,166
	ctx.r4.s64 = 166;
	// b 0x8284398c
	goto loc_8284398C;
loc_828433B4:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,167
	ctx.r4.s64 = 167;
	// b 0x8284398c
	goto loc_8284398C;
loc_828433C0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,168
	ctx.r4.s64 = 168;
	// b 0x8284398c
	goto loc_8284398C;
loc_828433CC:
	// li r4,169
	ctx.r4.s64 = 169;
	// b 0x82843988
	goto loc_82843988;
loc_828433D4:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,170
	ctx.r4.s64 = 170;
	// b 0x8284398c
	goto loc_8284398C;
loc_828433E0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,171
	ctx.r4.s64 = 171;
	// b 0x8284398c
	goto loc_8284398C;
loc_828433EC:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,172
	ctx.r4.s64 = 172;
	// b 0x8284398c
	goto loc_8284398C;
loc_828433F8:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,173
	ctx.r4.s64 = 173;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843404:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,174
	ctx.r4.s64 = 174;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843410:
	// li r5,5
	ctx.r5.s64 = 5;
	// li r4,175
	ctx.r4.s64 = 175;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284341C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,176
	ctx.r4.s64 = 176;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843428:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,177
	ctx.r4.s64 = 177;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843434:
	// li r5,5
	ctx.r5.s64 = 5;
	// li r4,178
	ctx.r4.s64 = 178;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843440:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,179
	ctx.r4.s64 = 179;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284344C:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,180
	ctx.r4.s64 = 180;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843458:
	// li r4,181
	ctx.r4.s64 = 181;
	// b 0x82843988
	goto loc_82843988;
loc_82843460:
	// li r4,182
	ctx.r4.s64 = 182;
	// b 0x82843988
	goto loc_82843988;
loc_82843468:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,183
	ctx.r4.s64 = 183;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843474:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,184
	ctx.r4.s64 = 184;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843480:
	// li r4,185
	ctx.r4.s64 = 185;
	// b 0x82843988
	goto loc_82843988;
loc_82843488:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,186
	ctx.r4.s64 = 186;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843494:
	// li r4,187
	ctx.r4.s64 = 187;
	// b 0x82843988
	goto loc_82843988;
loc_8284349C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,188
	ctx.r4.s64 = 188;
	// b 0x8284398c
	goto loc_8284398C;
loc_828434A8:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,189
	ctx.r4.s64 = 189;
	// b 0x8284398c
	goto loc_8284398C;
loc_828434B4:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,190
	ctx.r4.s64 = 190;
	// b 0x8284398c
	goto loc_8284398C;
loc_828434C0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,191
	ctx.r4.s64 = 191;
	// b 0x8284398c
	goto loc_8284398C;
loc_828434CC:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,192
	ctx.r4.s64 = 192;
	// b 0x8284398c
	goto loc_8284398C;
loc_828434D8:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,193
	ctx.r4.s64 = 193;
	// b 0x8284398c
	goto loc_8284398C;
loc_828434E4:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,194
	ctx.r4.s64 = 194;
	// b 0x8284398c
	goto loc_8284398C;
loc_828434F0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,195
	ctx.r4.s64 = 195;
	// b 0x8284398c
	goto loc_8284398C;
loc_828434FC:
	// li r4,196
	ctx.r4.s64 = 196;
	// b 0x82843988
	goto loc_82843988;
loc_82843504:
	// li r4,197
	ctx.r4.s64 = 197;
	// b 0x82843988
	goto loc_82843988;
loc_8284350C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,198
	ctx.r4.s64 = 198;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843518:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,199
	ctx.r4.s64 = 199;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843524:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,200
	ctx.r4.s64 = 200;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843530:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,201
	ctx.r4.s64 = 201;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284353C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,202
	ctx.r4.s64 = 202;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843548:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,203
	ctx.r4.s64 = 203;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843554:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,204
	ctx.r4.s64 = 204;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843560:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,205
	ctx.r4.s64 = 205;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284356C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,206
	ctx.r4.s64 = 206;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843578:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,207
	ctx.r4.s64 = 207;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843584:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,208
	ctx.r4.s64 = 208;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843590:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,209
	ctx.r4.s64 = 209;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284359C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,210
	ctx.r4.s64 = 210;
	// b 0x8284398c
	goto loc_8284398C;
loc_828435A8:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,211
	ctx.r4.s64 = 211;
	// b 0x8284398c
	goto loc_8284398C;
loc_828435B4:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,212
	ctx.r4.s64 = 212;
	// b 0x8284398c
	goto loc_8284398C;
loc_828435C0:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,213
	ctx.r4.s64 = 213;
	// b 0x8284398c
	goto loc_8284398C;
loc_828435CC:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,214
	ctx.r4.s64 = 214;
	// b 0x8284398c
	goto loc_8284398C;
loc_828435D8:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,215
	ctx.r4.s64 = 215;
	// b 0x8284398c
	goto loc_8284398C;
loc_828435E4:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,216
	ctx.r4.s64 = 216;
	// b 0x8284398c
	goto loc_8284398C;
loc_828435F0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,217
	ctx.r4.s64 = 217;
	// b 0x8284398c
	goto loc_8284398C;
loc_828435FC:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,218
	ctx.r4.s64 = 218;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843608:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,219
	ctx.r4.s64 = 219;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843614:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,220
	ctx.r4.s64 = 220;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843620:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,221
	ctx.r4.s64 = 221;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284362C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,222
	ctx.r4.s64 = 222;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843638:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,223
	ctx.r4.s64 = 223;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843644:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,224
	ctx.r4.s64 = 224;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843650:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,225
	ctx.r4.s64 = 225;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284365C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,226
	ctx.r4.s64 = 226;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843668:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,227
	ctx.r4.s64 = 227;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843674:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,228
	ctx.r4.s64 = 228;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843680:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,229
	ctx.r4.s64 = 229;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284368C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,230
	ctx.r4.s64 = 230;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843698:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,231
	ctx.r4.s64 = 231;
	// b 0x8284398c
	goto loc_8284398C;
loc_828436A4:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,232
	ctx.r4.s64 = 232;
	// b 0x8284398c
	goto loc_8284398C;
loc_828436B0:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,233
	ctx.r4.s64 = 233;
	// b 0x8284398c
	goto loc_8284398C;
loc_828436BC:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,234
	ctx.r4.s64 = 234;
	// b 0x8284398c
	goto loc_8284398C;
loc_828436C8:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,235
	ctx.r4.s64 = 235;
	// b 0x8284398c
	goto loc_8284398C;
loc_828436D4:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,236
	ctx.r4.s64 = 236;
	// b 0x8284398c
	goto loc_8284398C;
loc_828436E0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,237
	ctx.r4.s64 = 237;
	// b 0x8284398c
	goto loc_8284398C;
loc_828436EC:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,238
	ctx.r4.s64 = 238;
	// b 0x8284398c
	goto loc_8284398C;
loc_828436F8:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,239
	ctx.r4.s64 = 239;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843704:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,240
	ctx.r4.s64 = 240;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843710:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,241
	ctx.r4.s64 = 241;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284371C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,242
	ctx.r4.s64 = 242;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843728:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,243
	ctx.r4.s64 = 243;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843734:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,244
	ctx.r4.s64 = 244;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843740:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,245
	ctx.r4.s64 = 245;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284374C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,246
	ctx.r4.s64 = 246;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843758:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,247
	ctx.r4.s64 = 247;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843764:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,248
	ctx.r4.s64 = 248;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843770:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,256
	ctx.r4.s64 = 256;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284377C:
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,257
	ctx.r4.s64 = 257;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843788:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,249
	ctx.r4.s64 = 249;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843794:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,250
	ctx.r4.s64 = 250;
	// b 0x8284398c
	goto loc_8284398C;
loc_828437A0:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,251
	ctx.r4.s64 = 251;
	// b 0x8284398c
	goto loc_8284398C;
loc_828437AC:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,252
	ctx.r4.s64 = 252;
	// b 0x8284398c
	goto loc_8284398C;
loc_828437B8:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,253
	ctx.r4.s64 = 253;
	// b 0x8284398c
	goto loc_8284398C;
loc_828437C4:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,254
	ctx.r4.s64 = 254;
	// b 0x8284398c
	goto loc_8284398C;
loc_828437D0:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,255
	ctx.r4.s64 = 255;
	// b 0x8284398c
	goto loc_8284398C;
loc_828437DC:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,258
	ctx.r4.s64 = 258;
	// b 0x8284398c
	goto loc_8284398C;
loc_828437E8:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,259
	ctx.r4.s64 = 259;
	// b 0x8284398c
	goto loc_8284398C;
loc_828437F4:
	// li r4,260
	ctx.r4.s64 = 260;
	// b 0x82843988
	goto loc_82843988;
loc_828437FC:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,261
	ctx.r4.s64 = 261;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843808:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,262
	ctx.r4.s64 = 262;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843814:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,263
	ctx.r4.s64 = 263;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843820:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,264
	ctx.r4.s64 = 264;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284382C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,265
	ctx.r4.s64 = 265;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843838:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,266
	ctx.r4.s64 = 266;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843844:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,267
	ctx.r4.s64 = 267;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843850:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,268
	ctx.r4.s64 = 268;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284385C:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,269
	ctx.r4.s64 = 269;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843868:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,270
	ctx.r4.s64 = 270;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843874:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,271
	ctx.r4.s64 = 271;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843880:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,272
	ctx.r4.s64 = 272;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284388C:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,273
	ctx.r4.s64 = 273;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843898:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,274
	ctx.r4.s64 = 274;
	// b 0x8284398c
	goto loc_8284398C;
loc_828438A4:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,275
	ctx.r4.s64 = 275;
	// b 0x8284398c
	goto loc_8284398C;
loc_828438B0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,276
	ctx.r4.s64 = 276;
	// b 0x8284398c
	goto loc_8284398C;
loc_828438BC:
	// li r4,277
	ctx.r4.s64 = 277;
	// b 0x82843988
	goto loc_82843988;
loc_828438C4:
	// li r4,278
	ctx.r4.s64 = 278;
	// b 0x82843988
	goto loc_82843988;
loc_828438CC:
	// li r4,279
	ctx.r4.s64 = 279;
	// b 0x82843988
	goto loc_82843988;
loc_828438D4:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,280
	ctx.r4.s64 = 280;
	// b 0x8284398c
	goto loc_8284398C;
loc_828438E0:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,281
	ctx.r4.s64 = 281;
	// b 0x8284398c
	goto loc_8284398C;
loc_828438EC:
	// li r4,282
	ctx.r4.s64 = 282;
	// b 0x82843988
	goto loc_82843988;
loc_828438F4:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,283
	ctx.r4.s64 = 283;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843900:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,284
	ctx.r4.s64 = 284;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284390C:
	// li r4,285
	ctx.r4.s64 = 285;
	// b 0x82843988
	goto loc_82843988;
loc_82843914:
	// li r4,286
	ctx.r4.s64 = 286;
	// b 0x82843988
	goto loc_82843988;
loc_8284391C:
	// li r4,287
	ctx.r4.s64 = 287;
	// b 0x82843988
	goto loc_82843988;
loc_82843924:
	// li r4,288
	ctx.r4.s64 = 288;
	// b 0x82843988
	goto loc_82843988;
loc_8284392C:
	// li r4,289
	ctx.r4.s64 = 289;
	// b 0x82843988
	goto loc_82843988;
loc_82843934:
	// li r4,290
	ctx.r4.s64 = 290;
	// b 0x82843988
	goto loc_82843988;
loc_8284393C:
	// li r4,291
	ctx.r4.s64 = 291;
	// b 0x82843988
	goto loc_82843988;
loc_82843944:
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,292
	ctx.r4.s64 = 292;
	// b 0x8284398c
	goto loc_8284398C;
loc_82843950:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,293
	ctx.r4.s64 = 293;
	// b 0x8284398c
	goto loc_8284398C;
loc_8284395C:
	// li r4,294
	ctx.r4.s64 = 294;
	// b 0x82843988
	goto loc_82843988;
loc_82843964:
	// li r4,295
	ctx.r4.s64 = 295;
	// b 0x82843988
	goto loc_82843988;
loc_8284396C:
	// li r4,296
	ctx.r4.s64 = 296;
	// b 0x82843988
	goto loc_82843988;
loc_82843974:
	// li r4,297
	ctx.r4.s64 = 297;
	// b 0x82843988
	goto loc_82843988;
loc_8284397C:
	// li r4,298
	ctx.r4.s64 = 298;
	// b 0x82843988
	goto loc_82843988;
loc_82843984:
	// li r4,299
	ctx.r4.s64 = 299;
loc_82843988:
	// li r5,0
	ctx.r5.s64 = 0;
loc_8284398C:
	// lwz r3,3032(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 3032);
	// bl 0x828416f8
	ctx.lr = 0x82843994;
	sub_828416F8(ctx, base);
loc_82843994:
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// rlwinm r10,r29,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r8,r27,-2192
	ctx.r8.s64 = ctx.r27.s64 + -2192;
	// lwz r9,20(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// subf r11,r10,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r10.u64;
	// subf r10,r28,r9
	ctx.r10.u64 = ctx.r9.u64 - ctx.r28.u64;
	// stw r11,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// lha r11,0(r11)
	ctx.r11.s64 = i16(REX_LOAD_U16(ctx.r11.u32 + 0));
	// stw r10,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r10.u32);
	// lhax r10,r30,r8
	ctx.r10.s64 = i16(REX_LOAD_U16(ctx.r30.u32 + ctx.r8.u32));
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x82843a30
	if (!ctx.cr0.eq) goto loc_82843A30;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x82843a30
	if (!ctx.cr6.eq) goto loc_82843A30;
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// li r10,40
	ctx.r10.s64 = 40;
	// li r30,40
	ctx.r30.s64 = 40;
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// stw r11,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// sth r10,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r10.u16);
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r10,24(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bge cr6,0x82843a1c
	if (!ctx.cr6.lt) goto loc_82843A1C;
	// lwz r3,3032(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 3032);
	// bl 0x8283c668
	ctx.lr = 0x82843A0C;
	sub_8283C668(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// stw r3,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r3.u32);
	// bge 0x82843a1c
	if (!ctx.cr0.lt) goto loc_82843A1C;
	// stw r25,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r25.u32);
loc_82843A1C:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x82842bac
	if (!ctx.cr6.eq) goto loc_82842BAC;
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x82843b94
	goto loc_82843B94;
loc_82843A30:
	// rlwinm r9,r10,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r10,r27,2216
	ctx.r10.s64 = ctx.r27.s64 + 2216;
	// lhax r10,r9,r10
	ctx.r10.s64 = i16(REX_LOAD_U16(ctx.r9.u32 + ctx.r10.u32));
	// cmpwi r10,0
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82843a70
	if (ctx.cr0.eq) goto loc_82843A70;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// cmplwi cr6,r10,3475
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3475, ctx.xer);
	// bgt cr6,0x82843a70
	if (ctx.cr6.gt) goto loc_82843A70;
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r8,r27,9400
	ctx.r8.s64 = ctx.r27.s64 + 9400;
	// lhax r8,r10,r8
	ctx.r8.s64 = i16(REX_LOAD_U16(ctx.r10.u32 + ctx.r8.u32));
	// cmpw cr6,r8,r11
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r11.s32, ctx.xer);
	// bne cr6,0x82843a70
	if (!ctx.cr6.eq) goto loc_82843A70;
	// addi r11,r27,2448
	ctx.r11.s64 = ctx.r27.s64 + 2448;
	// lhax r30,r10,r11
	ctx.r30.s64 = i16(REX_LOAD_U16(ctx.r10.u32 + ctx.r11.u32));
	// b 0x82843a74
	goto loc_82843A74;
loc_82843A70:
	// lhax r30,r9,r27
	ctx.r30.s64 = i16(REX_LOAD_U16(ctx.r9.u32 + ctx.r27.u32));
loc_82843A74:
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r10,r31,1030
	ctx.r10.s64 = ctx.r31.s64 + 1030;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bge cr6,0x82843b80
	if (!ctx.cr6.lt) goto loc_82843B80;
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// stw r11,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// sth r30,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r30.u16);
	// lwz r10,24(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
loc_82843A94:
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// b 0x82842bac
	goto loc_82842BAC;
loc_82843AA8:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x82843acc
	if (!ctx.cr6.eq) goto loc_82843ACC;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r23
	ctx.r4.u64 = ctx.r23.u64;
	// bl 0x82836c28
	ctx.lr = 0x82843AC0;
	sub_82836C28(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r11.u32);
loc_82843ACC:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// bge cr6,0x82843b6c
	if (!ctx.cr6.lt) goto loc_82843B6C;
	// li r11,3
	ctx.r11.s64 = 3;
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
loc_82843AE0:
	// lwz r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r11,r27,232
	ctx.r11.s64 = ctx.r27.s64 + 232;
	// lha r10,0(r9)
	ctx.r10.s64 = i16(REX_LOAD_U16(ctx.r9.u32 + 0));
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lhax r11,r10,r11
	ctx.r11.s64 = i16(REX_LOAD_U16(ctx.r10.u32 + ctx.r11.u32));
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82843b1c
	if (ctx.cr0.eq) goto loc_82843B1C;
	// addi r10,r11,256
	ctx.r10.s64 = ctx.r11.s64 + 256;
	// cmplwi cr6,r10,3475
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3475, ctx.xer);
	// bgt cr6,0x82843b1c
	if (ctx.cr6.gt) goto loc_82843B1C;
	// addi r11,r27,9400
	ctx.r11.s64 = ctx.r27.s64 + 9400;
	// rlwinm r8,r10,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r11,r8,r11
	ctx.r11.u64 = REX_LOAD_U16(ctx.r8.u32 + ctx.r11.u32);
	// cmplwi cr6,r11,256
	ctx.cr6.Compare<u32>(ctx.r11.u32, 256, ctx.xer);
	// beq cr6,0x82843b3c
	if (ctx.cr6.eq) goto loc_82843B3C;
loc_82843B1C:
	// cmplw cr6,r9,r24
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r24.u32, ctx.xer);
	// ble cr6,0x82843b90
	if (!ctx.cr6.gt) goto loc_82843B90;
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// addi r10,r9,-2
	ctx.r10.s64 = ctx.r9.s64 + -2;
	// addi r11,r11,-4
	ctx.r11.s64 = ctx.r11.s64 + -4;
	// stw r10,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r10.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// b 0x82843ae0
	goto loc_82843AE0;
loc_82843B3C:
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r9,r31,1030
	ctx.r9.s64 = ctx.r31.s64 + 1030;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// bge cr6,0x82843b80
	if (!ctx.cr6.lt) goto loc_82843B80;
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r9,r27,2448
	ctx.r9.s64 = ctx.r27.s64 + 2448;
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// lhax r30,r10,r9
	ctx.r30.s64 = i16(REX_LOAD_U16(ctx.r10.u32 + ctx.r9.u32));
	// stw r11,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// sth r30,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r30.u16);
	// lwz r10,28(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// b 0x82843a94
	goto loc_82843A94;
loc_82843B6C:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x82843b90
	if (ctx.cr6.eq) goto loc_82843B90;
	// stw r26,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r26.u32);
	// b 0x82842bac
	goto loc_82842BAC;
loc_82843B80:
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,16532
	ctx.r4.s64 = ctx.r11.s64 + 16532;
	// bl 0x82836c28
	ctx.lr = 0x82843B90;
	sub_82836C28(ctx, base);
loc_82843B90:
	// li r3,1
	ctx.r3.s64 = 1;
loc_82843B94:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828C7C90) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r4,10
	ctx.cr6.Compare<u32>(ctx.r4.u32, 10, ctx.xer);
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bgt cr6,0x828c7cb8
	if (ctx.cr6.gt) goto loc_828C7CB8;
	// li r30,10
	ctx.r30.s64 = 10;
loc_828C7CB8:
	// mulli r11,r30,12
	ctx.r11.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(12));
	// addi r4,r11,16
	ctx.r4.s64 = ctx.r11.s64 + 16;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828b1d60
	ctx.lr = 0x828C7CC8;
	sub_828B1D60(ctx, base);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r30,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r30.u32);
	// rlwinm r11,r3,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0xFFFFFFFE;
	// ori r9,r31,1
	ctx.r9.u64 = ctx.r31.u64 | 1;
	// stw r10,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r10.u32);
	// addi r10,r11,4
	ctx.r10.s64 = ctx.r11.s64 + 4;
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rlwinm r8,r8,0,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r11,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r11.u32);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r10,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_828D9718) {
	REX_FUNC_PROLOGUE();
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// rlwinm r11,r11,25,25,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r11,82
	ctx.cr6.Compare<u32>(ctx.r11.u32, 82, ctx.xer);
	// blt cr6,0x828d9734
	if (ctx.cr6.lt) goto loc_828D9734;
	// cmplwi cr6,r11,95
	ctx.cr6.Compare<u32>(ctx.r11.u32, 95, ctx.xer);
	// li r10,1
	ctx.r10.s64 = 1;
	// ble cr6,0x828d9738
	if (!ctx.cr6.gt) goto loc_828D9738;
loc_828D9734:
	// li r10,0
	ctx.r10.s64 = 0;
loc_828D9738:
	// clrlwi. r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828d975c
	if (ctx.cr0.eq) goto loc_828D975C;
	// cmplwi cr6,r11,87
	ctx.cr6.Compare<u32>(ctx.r11.u32, 87, ctx.xer);
	// beq cr6,0x828d975c
	if (ctx.cr6.eq) goto loc_828D975C;
	// cmplwi cr6,r11,90
	ctx.cr6.Compare<u32>(ctx.r11.u32, 90, ctx.xer);
	// beq cr6,0x828d975c
	if (ctx.cr6.eq) goto loc_828D975C;
	// cmplwi cr6,r11,85
	ctx.cr6.Compare<u32>(ctx.r11.u32, 85, ctx.xer);
	// li r11,0
	ctx.r11.s64 = 0;
	// bne cr6,0x828d9760
	if (!ctx.cr6.eq) goto loc_828D9760;
loc_828D975C:
	// li r11,1
	ctx.r11.s64 = 1;
loc_828D9760:
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_828DAEF0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x828DAEF8;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// li r8,4
	ctx.r8.s64 = 4;
	// li r7,2
	ctx.r7.s64 = 2;
	// li r6,8
	ctx.r6.s64 = 8;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// lwz r4,20(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// bl 0x82913580
	ctx.lr = 0x828DAF20;
	sub_82913580(ctx, base);
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// li r27,0
	ctx.r27.s64 = 0;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// subf r11,r27,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r27.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x828daf58
	if (ctx.cr0.eq) goto loc_828DAF58;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r5,12(r29)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// bl 0x828a9ac0
	ctx.lr = 0x828DAF54;
	sub_828A9AC0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
loc_828DAF58:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a9b38
	ctx.lr = 0x828DAF60;
	sub_828A9B38(ctx, base);
	// stw r3,36(r31)
	REX_STORE_U32(ctx.r31.u32 + 36, ctx.r3.u32);
	// lwz r11,16(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// subf r11,r27,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r27.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x828daf94
	if (ctx.cr0.eq) goto loc_828DAF94;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r5,12(r28)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32 + 12);
	// bl 0x828a9ac0
	ctx.lr = 0x828DAF90;
	sub_828A9AC0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
loc_828DAF94:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a9b38
	ctx.lr = 0x828DAF9C;
	sub_828A9B38(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lwz r8,36(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// rlwinm r10,r31,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r7,8(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r10,r10,28
	ctx.r10.s64 = ctx.r10.s64 + 28;
	// stw r11,40(r31)
	REX_STORE_U32(ctx.r31.u32 + 40, ctx.r11.u32);
	// addi r9,r10,4
	ctx.r9.s64 = ctx.r10.s64 + 4;
	// lwz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// addi r6,r10,-28
	ctx.r6.s64 = ctx.r10.s64 + -28;
	// rlwinm r11,r11,7,29,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 7) & 0x7;
	// rlwimi r7,r11,14,15,17
	ctx.r7.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 14) & 0x1C000) | (ctx.r7.u64 & 0xFFFFFFFFFFFE3FFF);
	// stw r7,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r7.u32);
	// lwz r11,20(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// addi r7,r11,-28
	ctx.r7.s64 = ctx.r11.s64 + -28;
	// ori r7,r7,1
	ctx.r7.u64 = ctx.r7.u64 | 1;
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r10,r10,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r6,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r6.u32);
	// stw r7,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r7.u32);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828DE6F8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// bl 0x828c2978
	ctx.lr = 0x828DE718;
	sub_828C2978(ctx, base);
	// lwz r10,4(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r31,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r31.u32);
	// rlwimi r10,r30,2,28,29
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xC) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFFF3);
	// rlwimi r10,r11,1,30,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x3) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFFFC);
	// rlwimi r10,r11,1,26,26
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x20) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFFDF);
	// stw r10,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r10.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_828E0B50) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x828E0B58;
	__savegprlr_27(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// mr r31,r5
	ctx.r31.u64 = ctx.r5.u64;
	// li r7,4
	ctx.r7.s64 = 4;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// lwz r11,20(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// bl 0x828e4e48
	ctx.lr = 0x828E0B7C;
	sub_828E4E48(ctx, base);
	// lwz r11,20(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// lwz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// cmplw cr6,r3,r11
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x828e0b98
	if (ctx.cr6.eq) goto loc_828E0B98;
	// li r4,4801
	ctx.r4.s64 = 4801;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82885d08
	ctx.lr = 0x828E0B98;
	sub_82885D08(ctx, base);
loc_828E0B98:
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x828dd2c0
	ctx.lr = 0x828E0BA4;
	sub_828DD2C0(ctx, base);
	// lwz r9,12(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// mulli r27,r31,28
	ctx.r27.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(28));
	// lwz r11,4(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
	// lwzx r9,r9,r27
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r27.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// rlwinm r9,r9,29,18,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 29) & 0x3FFF;
	// b 0x828e0bd0
	goto loc_828E0BD0;
loc_828E0BC0:
	// rlwinm r8,r11,0,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r11,4(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
loc_828E0BD0:
	// clrlwi. r8,r11,31
	ctx.r8.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// beq 0x828e0bdc
	if (ctx.cr0.eq) goto loc_828E0BDC;
	// li r11,0
	ctx.r11.s64 = 0;
loc_828E0BDC:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x828e0bc0
	if (!ctx.cr6.eq) goto loc_828E0BC0;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// beq cr6,0x828e0bf8
	if (ctx.cr6.eq) goto loc_828E0BF8;
	// li r4,4801
	ctx.r4.s64 = 4801;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82885d08
	ctx.lr = 0x828E0BF8;
	sub_82885D08(ctx, base);
loc_828E0BF8:
	// addic. r31,r9,-1
	ctx.xer.ca = ctx.r9.u32 > 0;
	ctx.r31.s64 = ctx.r9.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// blt 0x828e0c30
	if (ctx.cr0.lt) goto loc_828E0C30;
	// rlwinm r11,r31,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 3) & 0xFFFFFFF8;
	// add r30,r11,r3
	ctx.r30.u64 = ctx.r11.u64 + ctx.r3.u64;
loc_828E0C08:
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// bl 0x828e08c8
	ctx.lr = 0x828E0C14;
	sub_828E08C8(ctx, base);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addic. r31,r31,-1
	ctx.xer.ca = ctx.r31.u32 > 0;
	ctx.r31.s64 = ctx.r31.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// stw r11,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r11.u32);
	// addi r30,r30,-8
	ctx.r30.s64 = ctx.r30.s64 + -8;
	// bge 0x828e0c08
	if (!ctx.cr0.lt) goto loc_828E0C08;
loc_828E0C30:
	// lwz r11,12(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// add r11,r11,r27
	ctx.r11.u64 = ctx.r11.u64 + ctx.r27.u64;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// ori r10,r10,1
	ctx.r10.u64 = ctx.r10.u64 | 1;
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828F9ED8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x828F9EE0;
	__savegprlr_14(ctx, base);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r18,r3
	ctx.r18.u64 = ctx.r3.u64;
	// addi r15,r11,20808
	ctx.r15.s64 = ctx.r11.s64 + 20808;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// mr r19,r4
	ctx.r19.u64 = ctx.r4.u64;
	// mr r31,r5
	ctx.r31.u64 = ctx.r5.u64;
	// mr r30,r6
	ctx.r30.u64 = ctx.r6.u64;
	// cmplwi cr6,r18,0
	ctx.cr6.Compare<u32>(ctx.r18.u32, 0, ctx.xer);
	// addi r14,r11,-30064
	ctx.r14.s64 = ctx.r11.s64 + -30064;
	// bne cr6,0x828f9f28
	if (!ctx.cr6.eq) goto loc_828F9F28;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,1562
	ctx.r7.s64 = 1562;
	// addi r5,r11,-29940
	ctx.r5.s64 = ctx.r11.s64 + -29940;
	// mr r6,r14
	ctx.r6.u64 = ctx.r14.u64;
	// mr r4,r15
	ctx.r4.u64 = ctx.r15.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x828F9F28;
	sub_82892670(ctx, base);
loc_828F9F28:
	// cmplwi cr6,r19,0
	ctx.cr6.Compare<u32>(ctx.r19.u32, 0, ctx.xer);
	// bne cr6,0x828f9f4c
	if (!ctx.cr6.eq) goto loc_828F9F4C;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,1563
	ctx.r7.s64 = 1563;
	// addi r5,r11,-29952
	ctx.r5.s64 = ctx.r11.s64 + -29952;
	// mr r6,r14
	ctx.r6.u64 = ctx.r14.u64;
	// mr r4,r15
	ctx.r4.u64 = ctx.r15.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x828F9F4C;
	sub_82892670(ctx, base);
loc_828F9F4C:
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x828f9f70
	if (!ctx.cr6.eq) goto loc_828F9F70;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,1564
	ctx.r7.s64 = 1564;
	// addi r5,r11,-29968
	ctx.r5.s64 = ctx.r11.s64 + -29968;
	// mr r6,r14
	ctx.r6.u64 = ctx.r14.u64;
	// mr r4,r15
	ctx.r4.u64 = ctx.r15.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x828F9F70;
	sub_82892670(ctx, base);
loc_828F9F70:
	// addic. r16,r31,236
	ctx.xer.ca = ctx.r31.u32 > 4294967059;
	ctx.r16.s64 = ctx.r31.s64 + 236;
	ctx.cr0.Compare<i32>(ctx.r16.s32, 0, ctx.xer);
	// bne 0x828f9f94
	if (!ctx.cr0.eq) goto loc_828F9F94;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,1567
	ctx.r7.s64 = 1567;
	// addi r5,r11,-31004
	ctx.r5.s64 = ctx.r11.s64 + -31004;
	// mr r6,r14
	ctx.r6.u64 = ctx.r14.u64;
	// mr r4,r15
	ctx.r4.u64 = ctx.r15.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x828F9F94;
	sub_82892670(ctx, base);
loc_828F9F94:
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r3,12(r18)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r18.u32 + 12);
	// bl 0x828fadf0
	ctx.lr = 0x828F9FA0;
	sub_828FADF0(ctx, base);
	// mr r22,r3
	ctx.r22.u64 = ctx.r3.u64;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x828f9fb0
	if (ctx.cr6.eq) goto loc_828F9FB0;
	// li r22,4092
	ctx.r22.s64 = 4092;
loc_828F9FB0:
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// bl 0x825aa0a0
	ctx.lr = 0x828F9FB8;
	sub_825AA0A0(ctx, base);
	// bl 0x828994f0
	ctx.lr = 0x828F9FBC;
	sub_828994F0(ctx, base);
	// mr r21,r3
	ctx.r21.u64 = ctx.r3.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x828f9ac8
	ctx.lr = 0x828F9FC8;
	sub_828F9AC8(ctx, base);
	// mr r23,r3
	ctx.r23.u64 = ctx.r3.u64;
	// lwz r3,0(r18)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r18.u32 + 0);
	// lwz r11,4(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 4);
	// rlwinm r4,r23,2,0,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 2) & 0xFFFFFFFC;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x828F9FE0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lwz r11,8(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 8);
	// lwz r3,4(r16)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r16.u32 + 4);
	// mr r4,r23
	ctx.r4.u64 = ctx.r23.u64;
	// mr r20,r30
	ctx.r20.u64 = ctx.r30.u64;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x828F9FFC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-16373
	ctx.r11.s64 = -1073020928;
	// li r24,0
	ctx.r24.s64 = 0;
	// ori r11,r11,9472
	ctx.r11.u64 = ctx.r11.u64 | 9472;
	// mr r27,r24
	ctx.r27.u64 = ctx.r24.u64;
	// mr r17,r3
	ctx.r17.u64 = ctx.r3.u64;
	// addi r29,r3,4
	ctx.r29.s64 = ctx.r3.s64 + 4;
	// li r26,16
	ctx.r26.s64 = 16;
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// addi r25,r11,-30976
	ctx.r25.s64 = ctx.r11.s64 + -30976;
loc_828FA024:
	// addi r11,r27,1
	ctx.r11.s64 = ctx.r27.s64 + 1;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// rlwinm r28,r11,2,0,29
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r28,r19
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + ctx.r19.u32);
	// lwz r31,32(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// bl 0x828fae70
	ctx.lr = 0x828FA03C;
	sub_828FAE70(ctx, base);
	// and. r11,r3,r22
	ctx.r11.u64 = ctx.r3.u64 & ctx.r22.u64;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828fa094
	if (ctx.cr0.eq) goto loc_828FA094;
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r11,r31,8
	ctx.r11.s64 = ctx.r31.s64 + 8;
	// cmplwi r9,0
	ctx.cr0.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq 0x828fa08c
	if (ctx.cr0.eq) goto loc_828FA08C;
	// mulli r10,r27,152
	ctx.r10.s64 = static_cast<i64>(ctx.r27.u64 * static_cast<u64>(152));
	// add r8,r10,r25
	ctx.r8.u64 = ctx.r10.u64 + ctx.r25.u64;
loc_828FA05C:
	// lwz r6,0(r8)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// cmplwi r6,0
	ctx.cr0.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq 0x828fa07c
	if (ctx.cr0.eq) goto loc_828FA07C;
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r10,r30,4
	ctx.r10.s64 = ctx.r30.s64 + 4;
	// stw r6,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r6.u32);
	// addi r30,r10,4
	ctx.r30.s64 = ctx.r10.s64 + 4;
	// stw r7,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r7.u32);
loc_828FA07C:
	// addic. r9,r9,-1
	ctx.xer.ca = ctx.r9.u32 > 0;
	ctx.r9.s64 = ctx.r9.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// bne 0x828fa05c
	if (!ctx.cr0.eq) goto loc_828FA05C;
loc_828FA08C:
	// stw r26,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r26.u32);
	// b 0x828fa0a8
	goto loc_828FA0A8;
loc_828FA094:
	// lwzx r11,r28,r19
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + ctx.r19.u32);
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// or r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 | ctx.r11.u64;
	// stw r11,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r11.u32);
loc_828FA0A8:
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x828fa0c4
	if (!ctx.cr6.eq) goto loc_828FA0C4;
	// addi r11,r29,4
	ctx.r11.s64 = ctx.r29.s64 + 4;
	// stw r26,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r26.u32);
	// addi r29,r11,4
	ctx.r29.s64 = ctx.r11.s64 + 4;
	// stw r26,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r26.u32);
loc_828FA0C4:
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// cmplwi cr6,r27,6
	ctx.cr6.Compare<u32>(ctx.r27.u32, 6, ctx.xer);
	// blt cr6,0x828fa024
	if (ctx.cr6.lt) goto loc_828FA024;
	// lwz r10,32(r19)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r19.u32 + 32);
	// rlwinm. r11,r22,0,29,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r22.u32 | (ctx.r22.u64 << 32), 0) & 0x4;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// lwz r11,32(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 32);
	// beq 0x828fa13c
	if (ctx.cr0.eq) goto loc_828FA13C;
	// lwz r31,0(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-16384
	ctx.r9.s64 = -1073741824;
	// addi r10,r30,4
	ctx.r10.s64 = ctx.r30.s64 + 4;
	// ori r9,r9,11008
	ctx.r9.u64 = ctx.r9.u64 | 11008;
	// addi r8,r31,1
	ctx.r8.s64 = ctx.r31.s64 + 1;
	// addi r4,r11,8
	ctx.r4.s64 = ctx.r11.s64 + 8;
	// rlwimi r9,r8,16,2,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 16) & 0x3FFF0000) | (ctx.r9.u64 & 0xFFFFFFFFC000FFFF);
	// stw r9,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r9.u32);
	// stw r24,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r24.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// addi r30,r10,4
	ctx.r30.s64 = ctx.r10.s64 + 4;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r31,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r31.u32);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r5,r11,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a02e70
	ctx.lr = 0x828FA120;
	sub_82A02E70(ctx, base);
	// rlwinm r11,r31,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r26,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r26.u32);
	// add r30,r11,r30
	ctx.r30.u64 = ctx.r11.u64 + ctx.r30.u64;
	// addi r11,r29,4
	ctx.r11.s64 = ctx.r29.s64 + 4;
	// addi r31,r11,4
	ctx.r31.s64 = ctx.r11.s64 + 4;
	// stw r24,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r24.u32);
	// b 0x828fa168
	goto loc_828FA168;
loc_828FA13C:
	// cmplwi cr6,r21,0
	ctx.cr6.Compare<u32>(ctx.r21.u32, 0, ctx.xer);
	// beq cr6,0x828fa150
	if (ctx.cr6.eq) goto loc_828FA150;
	// stw r26,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r26.u32);
	// addi r31,r29,4
	ctx.r31.s64 = ctx.r29.s64 + 4;
	// b 0x828fa168
	goto loc_828FA168;
loc_828FA150:
	// lwz r10,16(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// stw r10,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r10.u32);
	// addi r10,r29,4
	ctx.r10.s64 = ctx.r29.s64 + 4;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// addi r31,r10,4
	ctx.r31.s64 = ctx.r10.s64 + 4;
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
loc_828FA168:
	// lwz r9,28(r19)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r19.u32 + 28);
	// rlwinm. r11,r22,0,28,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r22.u32 | (ctx.r22.u64 << 32), 0) & 0x8;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// lwz r11,32(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 32);
	// beq 0x828fa1d8
	if (ctx.cr0.eq) goto loc_828FA1D8;
	// lwz r29,0(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-16384
	ctx.r9.s64 = -1073741824;
	// addi r10,r30,4
	ctx.r10.s64 = ctx.r30.s64 + 4;
	// ori r9,r9,11008
	ctx.r9.u64 = ctx.r9.u64 | 11008;
	// addi r7,r29,1
	ctx.r7.s64 = ctx.r29.s64 + 1;
	// li r8,1
	ctx.r8.s64 = 1;
	// rlwimi r9,r7,16,2,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 16) & 0x3FFF0000) | (ctx.r9.u64 & 0xFFFFFFFFC000FFFF);
	// addi r4,r11,8
	ctx.r4.s64 = ctx.r11.s64 + 8;
	// stw r9,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r9.u32);
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// addi r30,r10,4
	ctx.r30.s64 = ctx.r10.s64 + 4;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r29,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r29.u32);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r5,r11,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a02e70
	ctx.lr = 0x828FA1BC;
	sub_82A02E70(ctx, base);
	// rlwinm r11,r29,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r26,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r26.u32);
	// add r30,r11,r30
	ctx.r30.u64 = ctx.r11.u64 + ctx.r30.u64;
	// addi r11,r31,4
	ctx.r11.s64 = ctx.r31.s64 + 4;
	// addi r31,r11,4
	ctx.r31.s64 = ctx.r11.s64 + 4;
	// stw r24,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r24.u32);
	// b 0x828fa224
	goto loc_828FA224;
loc_828FA1D8:
	// cmplwi cr6,r21,0
	ctx.cr6.Compare<u32>(ctx.r21.u32, 0, ctx.xer);
	// beq cr6,0x828fa20c
	if (ctx.cr6.eq) goto loc_828FA20C;
	// lis r10,-16383
	ctx.r10.s64 = -1073676288;
	// stw r26,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r26.u32);
	// ori r8,r10,9984
	ctx.r8.u64 = ctx.r10.u64 | 9984;
	// addi r10,r31,4
	ctx.r10.s64 = ctx.r31.s64 + 4;
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// lwz r9,16(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 16);
	// ori r9,r9,2
	ctx.r9.u64 = ctx.r9.u64 | 2;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// b 0x828fa218
	goto loc_828FA218;
loc_828FA20C:
	// lwz r10,16(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 16);
	// stw r10,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
	// addi r10,r31,4
	ctx.r10.s64 = ctx.r31.s64 + 4;
loc_828FA218:
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// addi r31,r10,4
	ctx.r31.s64 = ctx.r10.s64 + 4;
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
loc_828FA224:
	// subf r11,r20,r30
	ctx.r11.u64 = ctx.r30.u64 - ctx.r20.u64;
	// mr r4,r20
	ctx.r4.u64 = ctx.r20.u64;
	// srawi r30,r11,2
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x3) != 0);
	ctx.r30.s64 = ctx.r11.s32 >> 2;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// rlwinm r5,r30,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a02e70
	ctx.lr = 0x828FA23C;
	sub_82A02E70(ctx, base);
	// subf r11,r17,r31
	ctx.r11.u64 = ctx.r31.u64 - ctx.r17.u64;
	// srawi r11,r11,2
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r11.s32 >> 2;
	// add r31,r11,r30
	ctx.r31.u64 = ctx.r11.u64 + ctx.r30.u64;
	// cmplw cr6,r23,r31
	ctx.cr6.Compare<u32>(ctx.r23.u32, ctx.r31.u32, ctx.xer);
	// bge cr6,0x828fa26c
	if (!ctx.cr6.lt) goto loc_828FA26C;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,1702
	ctx.r7.s64 = 1702;
	// addi r5,r11,-29856
	ctx.r5.s64 = ctx.r11.s64 + -29856;
	// mr r6,r14
	ctx.r6.u64 = ctx.r14.u64;
	// mr r4,r15
	ctx.r4.u64 = ctx.r15.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x828FA26C;
	sub_82892670(ctx, base);
loc_828FA26C:
	// lwz r3,4(r16)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r16.u32 + 4);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lwz r11,20(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 20);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x828FA284;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x828fd810
	ctx.lr = 0x828FA290;
	sub_828FD810(ctx, base);
	// lwz r3,0(r18)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r18.u32 + 0);
	// lwz r11,8(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
	// mr r4,r20
	ctx.r4.u64 = ctx.r20.u64;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x828FA2A4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8291A298) {
	REX_FUNC_PROLOGUE();
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
loc_8291A29C:
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8291a2e8
	if (ctx.cr6.eq) goto loc_8291A2E8;
	// lwz r10,0(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// rlwinm. r11,r10,0,1,1
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x40000000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x8291a2bc
	if (!ctx.cr0.eq) goto loc_8291A2BC;
	// rlwinm. r11,r10,0,4,6
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xE000000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// beq 0x8291a2c0
	if (ctx.cr0.eq) goto loc_8291A2C0;
loc_8291A2BC:
	// li r11,0
	ctx.r11.s64 = 0;
loc_8291A2C0:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8291a2d4
	if (ctx.cr0.eq) goto loc_8291A2D4;
	// rlwinm. r11,r10,0,7,18
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x1FFE000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bne 0x8291a2d8
	if (!ctx.cr0.eq) goto loc_8291A2D8;
loc_8291A2D4:
	// li r11,0
	ctx.r11.s64 = 0;
loc_8291A2D8:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bnelr 
	if (!ctx.cr0.eq) return;
	// lwz r9,4(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// b 0x8291a29c
	goto loc_8291A29C;
loc_8291A2E8:
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// rlwinm r11,r11,0,7,5
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFDFFFFFF;
	// stw r11,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829207C8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x829207D0;
	__savegprlr_23(ctx, base);
	// stfd f29,-104(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -104, ctx.f29.u64);
	// stfd f30,-96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -96, ctx.f30.u64);
	// stfd f31,-88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -88, ctx.f31.u64);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// mr r28,r6
	ctx.r28.u64 = ctx.r6.u64;
	// lwz r11,84(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82920808
	if (ctx.cr6.eq) goto loc_82920808;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x827a72b0
	ctx.lr = 0x82920804;
	sub_827A72B0(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
loc_82920808:
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x82920824
	if (ctx.cr6.eq) goto loc_82920824;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8291fad8
	ctx.lr = 0x82920820;
	sub_8291FAD8(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
loc_82920824:
	// lwz r10,96(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 96);
	// clrlwi r5,r29,30
	ctx.r5.u64 = ctx.r29.u32 & 0x3;
	// lwz r6,52(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
	// clrlwi. r11,r30,31
	ctx.r11.u64 = ctx.r30.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// mullw r7,r10,r30
	ctx.r7.s64 = static_cast<i64>(ctx.r10.s32) * static_cast<i64>(ctx.r30.s32);
	// lwz r8,100(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 100);
	// lwz r9,32(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// mullw r8,r8,r29
	ctx.r8.s64 = static_cast<i64>(ctx.r8.s32) * static_cast<i64>(ctx.r29.s32);
	// lfs f31,-24772(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -24772);
	ctx.f31.f64 = f64(temp.f32);
	// fmr f30,f31
	ctx.f30.f64 = ctx.f31.f64;
	// fmr f29,f31
	ctx.f29.f64 = ctx.f31.f64;
	// rlwinm r10,r30,3,27,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 3) & 0x18;
	// add r10,r10,r5
	ctx.r10.u64 = ctx.r10.u64 + ctx.r5.u64;
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r23,r10,r6
	ctx.r23.u64 = ctx.r10.u64 + ctx.r6.u64;
	// lwz r10,104(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// addi r6,r10,-1
	ctx.r6.s64 = ctx.r10.s64 + -1;
	// mullw r11,r6,r11
	ctx.r11.s64 = static_cast<i64>(ctx.r6.s32) * static_cast<i64>(ctx.r11.s32);
	// rlwinm r11,r11,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// add r25,r11,r9
	ctx.r25.u64 = ctx.r11.u64 + ctx.r9.u64;
	// bne 0x82920890
	if (!ctx.cr0.eq) goto loc_82920890;
	// li r29,0
	ctx.r29.s64 = 0;
	// li r30,1
	ctx.r30.s64 = 1;
	// b 0x82920898
	goto loc_82920898;
loc_82920890:
	// addi r29,r10,-1
	ctx.r29.s64 = ctx.r10.s64 + -1;
	// li r30,-1
	ctx.r30.s64 = -1;
loc_82920898:
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x829208b0
	if (ctx.cr6.eq) goto loc_829208B0;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827a8508
	ctx.lr = 0x829208B0;
	sub_827A8508(ctx, base);
loc_829208B0:
	// lwz r11,104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// li r26,0
	ctx.r26.s64 = 0;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x82920b80
	if (!ctx.cr6.gt) goto loc_82920B80;
	// add r11,r30,r29
	ctx.r11.u64 = ctx.r30.u64 + ctx.r29.u64;
	// rlwinm r10,r29,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 4) & 0xFFFFFFF0;
	// rlwinm r8,r11,4,0,27
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// add r11,r10,r28
	ctx.r11.u64 = ctx.r10.u64 + ctx.r28.u64;
	// subf r9,r30,r29
	ctx.r9.u64 = ctx.r29.u64 - ctx.r30.u64;
	// rlwinm r24,r30,1,0,30
	ctx.r24.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 1) & 0xFFFFFFFE;
	// rlwinm r27,r30,4,0,27
	ctx.r27.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r28,r11,8
	ctx.r28.s64 = ctx.r11.s64 + 8;
	// lis r29,-32256
	ctx.r29.s64 = -2113929216;
	// lis r30,-32256
	ctx.r30.s64 = -2113929216;
	// lis r3,-32256
	ctx.r3.s64 = -2113929216;
	// lis r4,-32256
	ctx.r4.s64 = -2113929216;
	// lis r5,-32256
	ctx.r5.s64 = -2113929216;
	// lis r6,-32256
	ctx.r6.s64 = -2113929216;
	// lfs f5,12520(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 12520);
	ctx.f5.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lfd f8,12504(r30)
	ctx.f8.u64 = REX_LOAD_U64(ctx.r30.u32 + 12504);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f9,12496(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 12496);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f10,12492(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 12492);
	ctx.f10.f64 = f64(temp.f32);
	// rlwinm r9,r9,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 4) & 0xFFFFFFF0;
	// lfs f11,12488(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 12488);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f6,12516(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 12516);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f3,-14560(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -14560);
	ctx.f3.f64 = f64(temp.f32);
	// lfs f4,12512(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 12512);
	ctx.f4.f64 = f64(temp.f32);
loc_82920924:
	// lfs f0,-8(r28)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + -8);
	ctx.f0.f64 = f64(temp.f32);
	// rlwinm r11,r26,2,28,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r26.u32 | (ctx.r26.u64 << 32), 2) & 0xC;
	// lfs f13,-4(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + -4);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f12,f0,f31
	ctx.f12.f64 = f64(f32(ctx.f0.f64 + ctx.f31.f64));
	// lfs f0,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f7,f13,f30
	ctx.f7.f64 = f64(f32(ctx.f13.f64 + ctx.f30.f64));
	// fadds f2,f0,f29
	ctx.f2.f64 = f64(f32(ctx.f0.f64 + ctx.f29.f64));
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// addi r6,r1,116
	ctx.r6.s64 = ctx.r1.s64 + 116;
	// lwz r5,92(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// lfsx f0,r11,r23
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r23.u32);
	ctx.f0.f64 = f64(temp.f32);
	// addi r11,r1,120
	ctx.r11.s64 = ctx.r1.s64 + 120;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// fmuls f13,f12,f4
	ctx.f13.f64 = f64(f32(ctx.f12.f64 * ctx.f4.f64));
	// fmuls f12,f7,f3
	ctx.f12.f64 = f64(f32(ctx.f7.f64 * ctx.f3.f64));
	// fmuls f7,f2,f4
	ctx.f7.f64 = f64(f32(ctx.f2.f64 * ctx.f4.f64));
	// fadds f2,f13,f0
	ctx.f2.f64 = f64(f32(ctx.f13.f64 + ctx.f0.f64));
	// fadds f1,f12,f0
	ctx.f1.f64 = f64(f32(ctx.f12.f64 + ctx.f0.f64));
	// fadds f0,f7,f0
	ctx.f0.f64 = f64(f32(ctx.f7.f64 + ctx.f0.f64));
	// fctiwz f2,f2
	ctx.f2.s64 = std::isnan(ctx.f2.f64) ? i64(INT_MIN) : (ctx.f2.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f2.f64));
	// stfiwx f2,0,r7
	REX_STORE_U32(ctx.r7.u32, ctx.f2.u32);
	// fctiwz f2,f1
	ctx.f2.s64 = std::isnan(ctx.f1.f64) ? i64(INT_MIN) : (ctx.f1.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f1.f64));
	// stfiwx f2,0,r6
	REX_STORE_U32(ctx.r6.u32, ctx.f2.u32);
	// fctiwz f0,f0
	ctx.f0.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f0,0,r11
	REX_STORE_U32(ctx.r11.u32, ctx.f0.u32);
	// lwz r7,120(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	// lwz r6,116(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	// lwz r5,112(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	// beq cr6,0x82920ab8
	if (ctx.cr6.eq) goto loc_82920AB8;
	// extsw r4,r5
	ctx.r4.s64 = ctx.r5.s32;
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// extsw r3,r6
	ctx.r3.s64 = ctx.r6.s32;
	// extsw r30,r7
	ctx.r30.s64 = ctx.r7.s32;
	// add r11,r9,r11
	ctx.r11.u64 = ctx.r9.u64 + ctx.r11.u64;
	// std r4,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r4.u64);
	// std r3,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r3.u64);
	// std r30,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r30.u64);
	// lfs f2,16(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 16);
	ctx.f2.f64 = f64(temp.f32);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f0,f0
	ctx.f0.f64 = f64(ctx.f0.s64);
	// lfd f1,88(r1)
	ctx.f1.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// lfd f31,96(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f1,f1
	ctx.f1.f64 = f64(ctx.f1.s64);
	// fcfid f31,f31
	ctx.f31.f64 = f64(ctx.f31.s64);
	// frsp f0,f0
	ctx.f0.f64 = f64(f32(ctx.f0.f64));
	// frsp f1,f1
	ctx.f1.f64 = f64(f32(ctx.f1.f64));
	// frsp f31,f31
	ctx.f31.f64 = f64(f32(ctx.f31.f64));
	// fsubs f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// fsubs f13,f12,f1
	ctx.f13.f64 = f64(f32(ctx.f12.f64 - ctx.f1.f64));
	// fsubs f12,f7,f31
	ctx.f12.f64 = f64(f32(ctx.f7.f64 - ctx.f31.f64));
	// fmuls f0,f0,f6
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f6.f64));
	// fmuls f13,f13,f5
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f5.f64));
	// fmuls f12,f12,f6
	ctx.f12.f64 = f64(f32(ctx.f12.f64 * ctx.f6.f64));
	// fmadds f7,f0,f11,f2
	ctx.f7.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f11.f64, ctx.f2.f64)));
	// stfs f7,16(r11)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// fmul f7,f0,f8
	ctx.f7.f64 = ctx.f0.f64 * ctx.f8.f64;
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// fmul f2,f13,f8
	ctx.f2.f64 = ctx.f13.f64 * ctx.f8.f64;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// frsp f31,f7
	ctx.f31.f64 = f64(f32(ctx.f7.f64));
	// lfs f7,16(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 16);
	ctx.f7.f64 = f64(temp.f32);
	// fmadds f7,f0,f10,f7
	ctx.f7.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f10.f64, ctx.f7.f64)));
	// stfs f7,16(r11)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// frsp f30,f2
	ctx.f30.f64 = f64(f32(ctx.f2.f64));
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
	// lfs f7,16(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 16);
	ctx.f7.f64 = f64(temp.f32);
	// fmadds f0,f0,f9,f7
	ctx.f0.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f9.f64, ctx.f7.f64)));
	// stfs f0,16(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// add r11,r9,r11
	ctx.r11.u64 = ctx.r9.u64 + ctx.r11.u64;
	// lfs f0,20(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20);
	ctx.f0.f64 = f64(temp.f32);
	// fmadds f0,f13,f11,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f11.f64, ctx.f0.f64)));
	// stfs f0,20(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lfs f0,20(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20);
	ctx.f0.f64 = f64(temp.f32);
	// fmadds f0,f13,f10,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f10.f64, ctx.f0.f64)));
	// stfs f0,20(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
	// lfs f0,20(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20);
	ctx.f0.f64 = f64(temp.f32);
	// fmadds f0,f13,f9,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f9.f64, ctx.f0.f64)));
	// stfs f0,20(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// add r11,r9,r11
	ctx.r11.u64 = ctx.r9.u64 + ctx.r11.u64;
	// lfs f0,24(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24);
	ctx.f0.f64 = f64(temp.f32);
	// fmadds f0,f12,f11,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f11.f64, ctx.f0.f64)));
	// stfs f0,24(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
	// fmul f0,f12,f8
	ctx.f0.f64 = ctx.f12.f64 * ctx.f8.f64;
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// frsp f29,f0
	ctx.f29.f64 = f64(f32(ctx.f0.f64));
	// lfs f0,24(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24);
	ctx.f0.f64 = f64(temp.f32);
	// fmadds f0,f12,f10,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f10.f64, ctx.f0.f64)));
	// stfs f0,24(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
	// lfs f0,24(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24);
	ctx.f0.f64 = f64(temp.f32);
	// fmadds f0,f12,f9,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f9.f64, ctx.f0.f64)));
	// stfs f0,24(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
loc_82920AB8:
	// cmpwi cr6,r5,31
	ctx.cr6.Compare<i32>(ctx.r5.s32, 31, ctx.xer);
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
	// blt cr6,0x82920ac8
	if (ctx.cr6.lt) goto loc_82920AC8;
	// li r11,31
	ctx.r11.s64 = 31;
loc_82920AC8:
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x82920ae0
	if (!ctx.cr6.gt) goto loc_82920AE0;
	// cmpwi cr6,r5,31
	ctx.cr6.Compare<i32>(ctx.r5.s32, 31, ctx.xer);
	// blt cr6,0x82920ae8
	if (ctx.cr6.lt) goto loc_82920AE8;
	// li r5,31
	ctx.r5.s64 = 31;
	// b 0x82920ae4
	goto loc_82920AE4;
loc_82920AE0:
	// li r5,0
	ctx.r5.s64 = 0;
loc_82920AE4:
	// stw r5,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r5.u32);
loc_82920AE8:
	// cmpwi cr6,r6,63
	ctx.cr6.Compare<i32>(ctx.r6.s32, 63, ctx.xer);
	// mr r11,r6
	ctx.r11.u64 = ctx.r6.u64;
	// blt cr6,0x82920af8
	if (ctx.cr6.lt) goto loc_82920AF8;
	// li r11,63
	ctx.r11.s64 = 63;
loc_82920AF8:
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x82920b10
	if (!ctx.cr6.gt) goto loc_82920B10;
	// cmpwi cr6,r6,63
	ctx.cr6.Compare<i32>(ctx.r6.s32, 63, ctx.xer);
	// blt cr6,0x82920b18
	if (ctx.cr6.lt) goto loc_82920B18;
	// li r6,63
	ctx.r6.s64 = 63;
	// b 0x82920b14
	goto loc_82920B14;
loc_82920B10:
	// li r6,0
	ctx.r6.s64 = 0;
loc_82920B14:
	// stw r6,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r6.u32);
loc_82920B18:
	// cmpwi cr6,r7,31
	ctx.cr6.Compare<i32>(ctx.r7.s32, 31, ctx.xer);
	// mr r11,r7
	ctx.r11.u64 = ctx.r7.u64;
	// blt cr6,0x82920b28
	if (ctx.cr6.lt) goto loc_82920B28;
	// li r11,31
	ctx.r11.s64 = 31;
loc_82920B28:
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x82920b40
	if (!ctx.cr6.gt) goto loc_82920B40;
	// cmpwi cr6,r7,31
	ctx.cr6.Compare<i32>(ctx.r7.s32, 31, ctx.xer);
	// blt cr6,0x82920b48
	if (ctx.cr6.lt) goto loc_82920B48;
	// li r7,31
	ctx.r7.s64 = 31;
	// b 0x82920b44
	goto loc_82920B44;
loc_82920B40:
	// li r7,0
	ctx.r7.s64 = 0;
loc_82920B44:
	// stw r7,120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, ctx.r7.u32);
loc_82920B48:
	// rlwinm r11,r5,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 6) & 0xFFFFFFC0;
	// addi r26,r26,1
	ctx.r26.s64 = ctx.r26.s64 + 1;
	// or r11,r11,r6
	ctx.r11.u64 = ctx.r11.u64 | ctx.r6.u64;
	// add r10,r27,r10
	ctx.r10.u64 = ctx.r27.u64 + ctx.r10.u64;
	// rlwinm r11,r11,5,0,26
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 5) & 0xFFFFFFE0;
	// add r28,r27,r28
	ctx.r28.u64 = ctx.r27.u64 + ctx.r28.u64;
	// or r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 | ctx.r7.u64;
	// add r9,r27,r9
	ctx.r9.u64 = ctx.r27.u64 + ctx.r9.u64;
	// add r8,r27,r8
	ctx.r8.u64 = ctx.r27.u64 + ctx.r8.u64;
	// sth r11,0(r25)
	REX_STORE_U16(ctx.r25.u32 + 0, ctx.r11.u16);
	// add r25,r24,r25
	ctx.r25.u64 = ctx.r24.u64 + ctx.r25.u64;
	// lwz r11,104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// cmplw cr6,r26,r11
	ctx.cr6.Compare<u32>(ctx.r26.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x82920924
	if (ctx.cr6.lt) goto loc_82920924;
loc_82920B80:
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// lfd f29,-104(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f29.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -104);
	// lfd f30,-96(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -96);
	// lfd f31,-88(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -88);
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82945800) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82945808;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r31,0
	ctx.r31.s64 = 0;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// mr r29,r31
	ctx.r29.u64 = ctx.r31.u64;
	// lwz r3,20(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x82945878
	if (ctx.cr0.eq) goto loc_82945878;
	// mr r28,r31
	ctx.r28.u64 = ctx.r31.u64;
loc_82945830:
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// cmplw cr6,r29,r11
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x82945848
	if (!ctx.cr6.lt) goto loc_82945848;
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// add r3,r11,r28
	ctx.r3.u64 = ctx.r11.u64 + ctx.r28.u64;
	// b 0x82945850
	goto loc_82945850;
loc_82945848:
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x8294fdd8
	ctx.lr = 0x82945850;
	sub_8294FDD8(ctx, base);
loc_82945850:
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r3,20(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// lwz r11,40(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 40);
	// cmplw cr6,r11,r27
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// beq cr6,0x82945900
	if (ctx.cr6.eq) goto loc_82945900;
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r28,r28,4
	ctx.r28.s64 = ctx.r28.s64 + 4;
	// cmplw cr6,r29,r11
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x82945830
	if (ctx.cr6.lt) goto loc_82945830;
loc_82945878:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r4,72
	ctx.r4.s64 = 72;
	// lwz r29,432(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 432);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8290c040
	ctx.lr = 0x8294588C;
	sub_8290C040(ctx, base);
	// addic. r11,r3,4
	ctx.xer.ca = ctx.r3.u32 > 4294967291;
	ctx.r11.s64 = ctx.r3.s64 + 4;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// stw r29,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r29.u32);
	// beq 0x82945928
	if (ctx.cr0.eq) goto loc_82945928;
	// lis r9,-32214
	ctx.r9.s64 = -2111176704;
	// lwz r8,20(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// lis r10,-32253
	ctx.r10.s64 = -2113732608;
	// mr r29,r11
	ctx.r29.u64 = ctx.r11.u64;
	// addi r10,r10,-7416
	ctx.r10.s64 = ctx.r10.s64 + -7416;
	// lfs f0,-24772(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -24772);
	ctx.f0.f64 = f64(temp.f32);
	// lwz r9,4(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// li r8,-1
	ctx.r8.s64 = -1;
	// stfs f0,16(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// stw r31,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r31.u32);
	// stw r31,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r31.u32);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r31,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r31.u32);
	// stw r8,28(r11)
	REX_STORE_U32(ctx.r11.u32 + 28, ctx.r8.u32);
	// stw r31,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r31.u32);
	// stw r27,40(r11)
	REX_STORE_U32(ctx.r11.u32 + 40, ctx.r27.u32);
	// stw r31,48(r11)
	REX_STORE_U32(ctx.r11.u32 + 48, ctx.r31.u32);
	// stw r31,52(r11)
	REX_STORE_U32(ctx.r11.u32 + 52, ctx.r31.u32);
	// stb r31,56(r11)
	REX_STORE_U8(ctx.r11.u32 + 56, ctx.r31.u8);
	// stw r31,60(r11)
	REX_STORE_U32(ctx.r11.u32 + 60, ctx.r31.u32);
	// stw r31,64(r11)
	REX_STORE_U32(ctx.r11.u32 + 64, ctx.r31.u32);
	// stw r31,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r31.u32);
	// stw r31,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r31.u32);
	// stw r31,24(r11)
	REX_STORE_U32(ctx.r11.u32 + 24, ctx.r31.u32);
	// stw r9,44(r11)
	REX_STORE_U32(ctx.r11.u32 + 44, ctx.r9.u32);
	// b 0x8294592c
	goto loc_8294592C;
loc_82945900:
	// cmplw cr6,r29,r11
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x82945918
	if (!ctx.cr6.lt) goto loc_82945918;
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// rlwinm r10,r29,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// b 0x82945920
	goto loc_82945920;
loc_82945918:
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x8294fdd8
	ctx.lr = 0x82945920;
	sub_8294FDD8(ctx, base);
loc_82945920:
	// lwz r3,0(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x829459bc
	goto loc_829459BC;
loc_82945928:
	// mr r29,r31
	ctx.r29.u64 = ctx.r31.u64;
loc_8294592C:
	// stb r31,56(r29)
	REX_STORE_U8(ctx.r29.u32 + 56, ctx.r31.u8);
	// li r4,20
	ctx.r4.s64 = 20;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r28,432(r11)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r11.u32 + 432);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x8290c040
	ctx.lr = 0x82945944;
	sub_8290C040(ctx, base);
	// addic. r27,r3,4
	ctx.xer.ca = ctx.r3.u32 > 4294967291;
	ctx.r27.s64 = ctx.r3.s64 + 4;
	ctx.cr0.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// stw r28,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r28.u32);
	// beq 0x82945964
	if (ctx.cr0.eq) goto loc_82945964;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// lwz r4,432(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 432);
	// bl 0x8292fda8
	ctx.lr = 0x82945960;
	sub_8292FDA8(ctx, base);
	// b 0x82945968
	goto loc_82945968;
loc_82945964:
	// mr r27,r31
	ctx.r27.u64 = ctx.r31.u64;
loc_82945968:
	// stw r27,52(r29)
	REX_STORE_U32(ctx.r29.u32 + 52, ctx.r27.u32);
	// li r4,20
	ctx.r4.s64 = 20;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r28,432(r11)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r11.u32 + 432);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x8290c040
	ctx.lr = 0x82945980;
	sub_8290C040(ctx, base);
	// addic. r27,r3,4
	ctx.xer.ca = ctx.r3.u32 > 4294967291;
	ctx.r27.s64 = ctx.r3.s64 + 4;
	ctx.cr0.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// stw r28,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r28.u32);
	// beq 0x829459a0
	if (ctx.cr0.eq) goto loc_829459A0;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// lwz r4,432(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 432);
	// bl 0x8292fda8
	ctx.lr = 0x8294599C;
	sub_8292FDA8(ctx, base);
	// mr r31,r27
	ctx.r31.u64 = ctx.r27.u64;
loc_829459A0:
	// stw r31,48(r29)
	REX_STORE_U32(ctx.r29.u32 + 48, ctx.r31.u32);
	// lwz r3,20(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// lwz r4,4(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// bl 0x8294fdd8
	ctx.lr = 0x829459B0;
	sub_8294FDD8(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stw r29,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r29.u32);
loc_829459BC:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829534F0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// addi r3,r11,13824
	ctx.r3.s64 = ctx.r11.s64 + 13824;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829535F8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// addi r3,r11,14176
	ctx.r3.s64 = ctx.r11.s64 + 14176;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829537E0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// li r4,137
	ctx.r4.s64 = 137;
	// bl 0x82953170
	ctx.lr = 0x829537F8;
	sub_82953170(ctx, base);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r11,r11,14552
	ctx.r11.s64 = ctx.r11.s64 + 14552;
	// stw r10,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r10.u32);
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82954580) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// li r4,964
	ctx.r4.s64 = 964;
	// lwz r30,428(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 428);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8290c040
	ctx.lr = 0x829545A8;
	sub_8290C040(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addic. r3,r11,4
	ctx.xer.ca = ctx.r11.u32 > 4294967291;
	ctx.r3.s64 = ctx.r11.s64 + 4;
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// stw r30,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r30.u32);
	// beq 0x829545e8
	if (ctx.cr0.eq) goto loc_829545E8;
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// li r4,145
	ctx.r4.s64 = 145;
	// bl 0x82953170
	ctx.lr = 0x829545C4;
	sub_82953170(ctx, base);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r11,14896
	ctx.r11.s64 = ctx.r11.s64 + 14896;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r10,168(r3)
	REX_STORE_U32(ctx.r3.u32 + 168, ctx.r10.u32);
	// stw r10,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r10.u32);
	// stw r9,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r9.u32);
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// b 0x829545ec
	goto loc_829545EC;
loc_829545E8:
	// li r3,0
	ctx.r3.s64 = 0;
loc_829545EC:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8295FF48) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8295FF50;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// li r4,56
	ctx.r4.s64 = 56;
	// lwz r31,428(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 428);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8290c040
	ctx.lr = 0x8295FF70;
	sub_8290C040(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addic. r3,r11,4
	ctx.xer.ca = ctx.r11.u32 > 4294967291;
	ctx.r3.s64 = ctx.r11.s64 + 4;
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// stw r31,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r31.u32);
	// beq 0x8295ff94
	if (ctx.cr0.eq) goto loc_8295FF94;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x82951448
	ctx.lr = 0x8295FF90;
	sub_82951448(ctx, base);
	// b 0x8295ff98
	goto loc_8295FF98;
loc_8295FF94:
	// li r3,0
	ctx.r3.s64 = 0;
loc_8295FF98:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82961AE8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x82961AF0;
	__savegprlr_24(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r27,r5
	ctx.r27.u64 = ctx.r5.u64;
	// mr r28,r6
	ctx.r28.u64 = ctx.r6.u64;
	// mr r24,r4
	ctx.r24.u64 = ctx.r4.u64;
	// li r25,0
	ctx.r25.s64 = 0;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r26,r25
	ctx.r26.u64 = ctx.r25.u64;
	// bl 0x82961838
	ctx.lr = 0x82961B18;
	sub_82961838(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x82961bf0
	if (!ctx.cr0.eq) goto loc_82961BF0;
loc_82961B20:
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829619b8
	ctx.lr = 0x82961B2C;
	sub_829619B8(ctx, base);
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// li r4,40
	ctx.r4.s64 = 40;
	// lwz r30,432(r11)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + 432);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8290c040
	ctx.lr = 0x82961B44;
	sub_8290C040(ctx, base);
	// addic. r11,r3,4
	ctx.xer.ca = ctx.r3.u32 > 4294967291;
	ctx.r11.s64 = ctx.r3.s64 + 4;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// stw r30,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r30.u32);
	// beq 0x82961b68
	if (ctx.cr0.eq) goto loc_82961B68;
	// lis r10,16384
	ctx.r10.s64 = 1073741824;
	// stw r25,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r25.u32);
	// stw r25,24(r11)
	REX_STORE_U32(ctx.r11.u32 + 24, ctx.r25.u32);
	// stw r25,28(r11)
	REX_STORE_U32(ctx.r11.u32 + 28, ctx.r25.u32);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// b 0x82961b6c
	goto loc_82961B6C;
loc_82961B68:
	// mr r11,r25
	ctx.r11.u64 = ctx.r25.u64;
loc_82961B6C:
	// stw r25,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r25.u32);
	// cmplwi cr6,r26,0
	ctx.cr6.Compare<u32>(ctx.r26.u32, 0, ctx.xer);
	// stw r27,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r27.u32);
	// lwz r10,20(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// stw r25,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r25.u32);
	// stw r10,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r10.u32);
	// stw r11,20(r29)
	REX_STORE_U32(ctx.r29.u32 + 20, ctx.r11.u32);
	// beq cr6,0x82961b90
	if (ctx.cr6.eq) goto loc_82961B90;
	// stw r29,32(r26)
	REX_STORE_U32(ctx.r26.u32 + 32, ctx.r29.u32);
loc_82961B90:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r26,r29
	ctx.r26.u64 = ctx.r29.u64;
	// lwz r11,32(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// bne 0x82961bc4
	if (!ctx.cr0.eq) goto loc_82961BC4;
	// lwz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmpw cr6,r11,r10
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
	// bgt cr6,0x82961bc4
	if (ctx.cr6.gt) goto loc_82961BC4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r24,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r24.u32);
	// stw r11,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r11.u32);
loc_82961BC4:
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82961910
	ctx.lr = 0x82961BD0;
	sub_82961910(ctx, base);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82961838
	ctx.lr = 0x82961BE0;
	sub_82961838(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq 0x82961b20
	if (ctx.cr0.eq) goto loc_82961B20;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r11,32(r29)
	REX_STORE_U32(ctx.r29.u32 + 32, ctx.r11.u32);
loc_82961BF0:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82969750) {
	REX_FUNC_PROLOGUE();
	// lbz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + 0);
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// bne cr6,0x82969798
	if (!ctx.cr6.eq) goto loc_82969798;
	// lbz r8,4(r3)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r3.u32 + 4);
	// li r10,0
	ctx.r10.s64 = 0;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x82969790
	if (ctx.cr6.eq) goto loc_82969790;
	// li r11,0
	ctx.r11.s64 = 0;
loc_82969770:
	// rlwinm r9,r11,3,0,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// addi r7,r11,1
	ctx.r7.s64 = ctx.r11.s64 + 1;
	// add r6,r9,r3
	ctx.r6.u64 = ctx.r9.u64 + ctx.r3.u64;
	// clrlwi r11,r7,24
	ctx.r11.u64 = ctx.r7.u32 & 0xFF;
	// cmplw cr6,r11,r8
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
	// lbz r9,12(r6)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r6.u32 + 12);
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// blt cr6,0x82969770
	if (ctx.cr6.lt) goto loc_82969770;
loc_82969790:
	// stb r10,1(r4)
	REX_STORE_U8(ctx.r4.u32 + 1, ctx.r10.u8);
	// b 0x829697a0
	goto loc_829697A0;
loc_82969798:
	// lbz r3,4(r3)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r3.u32 + 4);
	// stb r3,1(r4)
	REX_STORE_U8(ctx.r4.u32 + 1, ctx.r3.u8);
loc_829697A0:
	// lis r11,0
	ctx.r11.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// ori r10,r11,48000
	ctx.r10.u64 = ctx.r11.u64 | 48000;
	// stb r9,0(r4)
	REX_STORE_U8(ctx.r4.u32 + 0, ctx.r9.u8);
	// stw r10,4(r4)
	REX_STORE_U32(ctx.r4.u32 + 4, ctx.r10.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8296EC80) {
	REX_FUNC_PROLOGUE();
	// lbz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + 8);
	// cmplwi cr6,r11,2
	ctx.cr6.Compare<u32>(ctx.r11.u32, 2, ctx.xer);
	// bgt cr6,0x8296ec90
	if (ctx.cr6.gt) goto loc_8296EC90;
	// b 0x829784e0
	REX_MUSTTAIL return sub_829784E0(ctx, base);
loc_8296EC90:
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// bne cr6,0x8296ec9c
	if (!ctx.cr6.eq) goto loc_8296EC9C;
	// b 0x82977548
	REX_MUSTTAIL return sub_82977548(ctx, base);
loc_8296EC9C:
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// ori r3,r3,16385
	ctx.r3.u64 = ctx.r3.u64 | 16385;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8296FC68) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x82971348
	ctx.lr = 0x8296FC84;
	sub_82971348(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// blt cr6,0x8296fca0
	if (ctx.cr6.lt) goto loc_8296FCA0;
	// li r5,3
	ctx.r5.s64 = 3;
	// lwz r3,32(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 32);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8296f8a0
	ctx.lr = 0x8296FCA0;
	sub_8296F8A0(ctx, base);
loc_8296FCA0:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82972190) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r3,12
	ctx.r11.s64 = ctx.r3.s64 + 12;
	// li r10,16
	ctx.r10.s64 = 16;
loc_82972198:
	// lfs f0,4(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stfs f0,-4(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -4, temp.u32);
	// lfs f13,4(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// stfs f13,0(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// lfs f12,4(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,4(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// lfs f11,4(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,8(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 8, temp.u32);
	// lfs f10,4(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f10,12(r11)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r11.u32 + 12, temp.u32);
	// lfs f9,4(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f9.f64 = f64(temp.f32);
	// stfs f9,16(r11)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// lfs f8,4(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f8,20(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// lfs f7,4(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,24(r11)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
	// addi r11,r11,32
	ctx.r11.s64 = ctx.r11.s64 + 32;
	// bne cr6,0x82972198
	if (!ctx.cr6.eq) goto loc_82972198;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829779E8) {
	REX_FUNC_PROLOGUE();
	// addi r3,r3,-16
	ctx.r3.s64 = ctx.r3.s64 + -16;
	// b 0x82975670
	REX_MUSTTAIL return sub_82975670(ctx, base);
}

DEFINE_REX_FUNC(sub_82979868) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x82979870;
	__savegprlr_26(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r7
	ctx.r31.u64 = ctx.r7.u64;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lfs f11,44(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 44);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f10,48(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 48);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f0,36(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 36);
	ctx.f0.f64 = f64(temp.f32);
	// dcbt r0,r11
	// extsw r10,r6
	ctx.r10.s64 = ctx.r6.s32;
	// lfs f13,40(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 40);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,36(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// fsubs f6,f13,f0
	ctx.f6.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// vspltisw v6,1
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_set1_epi32(int(0x1)));
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// std r10,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r10.u64);
	// lis r10,-32252
	ctx.r10.s64 = -2113667072;
	// lfd f5,88(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// addi r30,r1,80
	ctx.r30.s64 = ctx.r1.s64 + 80;
	// addi r29,r1,80
	ctx.r29.s64 = ctx.r1.s64 + 80;
	// lfd f12,-22680(r10)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r10.u32 + -22680);
	// lis r10,-32252
	ctx.r10.s64 = -2113667072;
	// fmul f10,f10,f12
	ctx.f10.f64 = ctx.f10.f64 * ctx.f12.f64;
	// li r28,4
	ctx.r28.s64 = 4;
	// addi r10,r10,-22624
	ctx.r10.s64 = ctx.r10.s64 + -22624;
	// fmul f9,f11,f12
	ctx.f9.f64 = ctx.f11.f64 * ctx.f12.f64;
	// addi r27,r1,88
	ctx.r27.s64 = ctx.r1.s64 + 88;
	// li r26,4
	ctx.r26.s64 = 4;
	// li r7,0
	ctx.r7.s64 = 0;
	// lvx128 v12,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// frsp f3,f4
	ctx.f3.f64 = f64(f32(ctx.f4.f64));
	// fctidz f8,f10
	ctx.f8.s64 = std::isnan(ctx.f10.f64) ? i64(0x8000000000000000ULL) : (ctx.f10.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f10.f64));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fctidz f7,f9
	ctx.f7.s64 = std::isnan(ctx.f9.f64) ? i64(0x8000000000000000ULL) : (ctx.f9.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f9.f64));
	// vspltw v7,v13,0
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0xFF));
	// lfs f13,8528(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 8528);
	ctx.f13.f64 = f64(temp.f32);
	// fdivs f0,f6,f3
	ctx.f0.f64 = f64(f32(ctx.f6.f64 / ctx.f3.f64));
	// fmuls f2,f0,f13
	ctx.f2.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// stfs f2,80(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// vspltw v5,v11,0
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), 0xFF));
	// lvlx v10,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfd f8,0(r3)
	REX_STORE_U64(ctx.r3.u32 + 0, ctx.f8.u64);
	// vspltw v11,v10,0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0xFF));
	// stfd f7,0(r30)
	REX_STORE_U64(ctx.r30.u32 + 0, ctx.f7.u64);
	// ld r3,88(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// lvlx v9,r29,r28
	temp.u32 = ctx.r29.u32 + ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v13,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// lvlx v8,r27,r26
	temp.u32 = ctx.r27.u32 + ctx.r26.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vmulfp128 v9,v11,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vspltw v10,v8,0
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), 0xFF));
	// vsldoi v11,v0,v13,4
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8), 12));
	// vadduwm v12,v13,v13
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_add_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vadduwm v8,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_add_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vsldoi v13,v11,v12,4
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8), 12));
	// vadduwm v4,v12,v12
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_add_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vaddfp v7,v7,v9
	simde_mm_store_ps(ctx.v7.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v9.f32)));
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// stvx v11,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vor v11,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsldoi v13,v13,v8,4
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v8.u8), 12));
	// ld r8,80(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// vadduwm v9,v13,v10
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_add_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// stvx v13,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8297999C:
	// li r10,4
	ctx.r10.s64 = 4;
loc_829799A0:
	// rldicl r9,r3,32,32
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r3.u64, 32) & 0xFFFFFFFF;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// add r3,r8,r3
	ctx.r3.u64 = ctx.r8.u64 + ctx.r3.u64;
	// add r9,r9,r11
	ctx.r9.u64 = ctx.r9.u64 + ctx.r11.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// addi r4,r9,4
	ctx.r4.s64 = ctx.r9.s64 + 4;
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vsldoi v13,v11,v13,4
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8), 12));
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vsldoi v0,v0,v12,4
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8), 12));
	// vor v11,v13,v13
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v13.u8));
	// bne cr6,0x829799a0
	if (!ctx.cr6.eq) goto loc_829799A0;
	// vsrw v12,v9,v6
	ctx.v12.u32[0] = ctx.v9.u32[0] >> (ctx.v6.u8[0] & 0x1F);
	ctx.v12.u32[1] = ctx.v9.u32[1] >> (ctx.v6.u8[4] & 0x1F);
	ctx.v12.u32[2] = ctx.v9.u32[2] >> (ctx.v6.u8[8] & 0x1F);
	ctx.v12.u32[3] = ctx.v9.u32[3] >> (ctx.v6.u8[12] & 0x1F);
	// vsubfp v10,v0,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v10.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// rldicl r10,r3,32,32
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u64, 32) & 0xFFFFFFFF;
	// clrldi r3,r3,32
	ctx.r3.u64 = ctx.r3.u64 & 0xFFFFFFFF;
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// vcfux v12,v12,31
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(rex::ppc::simd::Convert<f32, u32>(simde_mm_load_si128((simde__m128i*)ctx.v12.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x30000000)))));
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// xor r9,r7,r11
	ctx.r9.u64 = ctx.r7.u64 ^ ctx.r11.u64;
	// rlwinm r7,r9,0,0,24
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFF80;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// vmulfp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vaddfp v13,v12,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v13,v13,v7
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32)));
	// stvx v13,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// beq cr6,0x82979a18
	if (ctx.cr6.eq) goto loc_82979A18;
	// li r4,128
	ctx.r4.s64 = 128;
	// dcbt r4,r11
loc_82979A18:
	// addi r6,r6,-4
	ctx.r6.s64 = ctx.r6.s64 + -4;
	// vaddfp v7,v7,v5
	simde_mm_store_ps(ctx.v7.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v5.f32)));
	// mr r7,r11
	ctx.r7.u64 = ctx.r11.u64;
	// vadduwm v9,v9,v4
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_add_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// addi r5,r5,16
	ctx.r5.s64 = ctx.r5.s64 + 16;
	// cmpwi cr6,r6,0
	ctx.cr6.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// bgt cr6,0x8297999c
	if (ctx.cr6.gt) goto loc_8297999C;
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lbz r8,13(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 13);
	// subf r7,r9,r11
	ctx.r7.u64 = ctx.r11.u64 - ctx.r9.u64;
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rotlwi r6,r8,2
	ctx.r6.u64 = __builtin_rotateleft32(ctx.r8.u32, 2);
	// divwu r11,r7,r6
	ctx.r11.u64 = static_cast<u32>(ctx.r6.u32 ? ctx.r7.u32 / ctx.r6.u32 : 0);
	// twllei r6,0
	if (ctx.r6.s32 == 0 || ctx.r6.u32 < 0u) ppc_trap(ctx, base, 0);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// blt cr6,0x82979a60
	if (ctx.cr6.lt) goto loc_82979A60;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
loc_82979A60:
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// subf r5,r10,r5
	ctx.r5.u64 = ctx.r5.u64 - ctx.r10.u64;
	// stw r9,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r9.u32);
	// rlwinm r10,r5,30,2,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 30) & 0x3FFFFFFF;
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x82979a80
	if (!ctx.cr6.lt) goto loc_82979A80;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_82979A80:
	// stw r11,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r11.u32);
	// bl 0x82a05e00
	ctx.lr = 0x82979A88;
	sub_82A05E00(ctx, base);
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lfd f0,-22688(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -22688);
	// fmul f0,f1,f0
	ctx.f0.f64 = ctx.f1.f64 * ctx.f0.f64;
	// frsp f1,f0
	ctx.f1.f64 = f64(f32(ctx.f0.f64));
	// stfs f1,48(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82995758) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02ddc
	ctx.lr = 0x82995760;
	__savegprlr_21(ctx, base);
	// stwu r1,-208(r1)
	ea = -208 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// li r24,0
	ctx.r24.s64 = 0;
	// addi r22,r29,292
	ctx.r22.s64 = ctx.r29.s64 + 292;
	// mr r25,r4
	ctx.r25.u64 = ctx.r4.u64;
	// mr r21,r5
	ctx.r21.u64 = ctx.r5.u64;
	// lwz r11,296(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 296);
	// mr r28,r24
	ctx.r28.u64 = ctx.r24.u64;
	// cmplw cr6,r11,r22
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r22.u32, ctx.xer);
	// beq cr6,0x829957a4
	if (ctx.cr6.eq) goto loc_829957A4;
	// clrlwi r10,r25,16
	ctx.r10.u64 = ctx.r25.u32 & 0xFFFF;
loc_8299578C:
	// lhz r9,20(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 20);
	// cmplw cr6,r9,r10
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x82995838
	if (ctx.cr6.eq) goto loc_82995838;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplw cr6,r11,r22
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r22.u32, ctx.xer);
	// bne cr6,0x8299578c
	if (!ctx.cr6.eq) goto loc_8299578C;
loc_829957A4:
	// mr r31,r24
	ctx.r31.u64 = ctx.r24.u64;
loc_829957A8:
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// mr r23,r31
	ctx.r23.u64 = ctx.r31.u64;
	// bl 0x8298fc18
	ctx.lr = 0x829957B4;
	sub_8298FC18(ctx, base);
	// addi r11,r1,104
	ctx.r11.s64 = ctx.r1.s64 + 104;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stw r24,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r24.u32);
	// stw r24,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r24.u32);
	// bl 0x82992f08
	ctx.lr = 0x829957D0;
	sub_82992F08(ctx, base);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x8298fd78
	ctx.lr = 0x829957D8;
	sub_8298FD78(ctx, base);
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x8298fdc8
	ctx.lr = 0x829957E4;
	sub_8298FDC8(ctx, base);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x8298fc88
	ctx.lr = 0x829957F0;
	sub_8298FC88(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82995808
	if (!ctx.cr6.eq) goto loc_82995808;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// mr r26,r24
	ctx.r26.u64 = ctx.r24.u64;
	// bl 0x82752708
	ctx.lr = 0x82995804;
	sub_82752708(ctx, base);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
loc_82995808:
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x82995840
	if (ctx.cr6.eq) goto loc_82995840;
	// addi r3,r31,12
	ctx.r3.s64 = ctx.r31.s64 + 12;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,4(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x82995824;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r30,24(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// stw r30,0(r21)
	REX_STORE_U32(ctx.r21.u32 + 0, ctx.r30.u32);
	// addi r1,r1,208
	ctx.r1.s64 = ctx.r1.s64 + 208;
	// b 0x82a02e2c
	__restgprlr_21(ctx, base);
	return;
loc_82995838:
	// mr r31,r11
	ctx.r31.u64 = ctx.r11.u64;
	// b 0x829957a8
	goto loc_829957A8;
loc_82995840:
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x8298fc60
	ctx.lr = 0x82995848;
	sub_8298FC60(ctx, base);
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// bne cr6,0x829958f8
	if (!ctx.cr6.eq) goto loc_829958F8;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x8298fd68
	ctx.lr = 0x82995858;
	sub_8298FD68(ctx, base);
	// cmplwi cr6,r3,6
	ctx.cr6.Compare<u32>(ctx.r3.u32, 6, ctx.xer);
	// bne cr6,0x829958f8
	if (!ctx.cr6.eq) goto loc_829958F8;
	// lis r6,10922
	ctx.r6.s64 = 715784192;
	// lhz r11,268(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 268);
	// ori r31,r6,43691
	ctx.r31.u64 = ctx.r6.u64 | 43691;
	// mulhw r5,r11,r31
	ctx.r5.s64 = (static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r31.s32)) >> 32;
	// srawi r10,r5,1
	ctx.xer.ca = (ctx.r5.s32 < 0) & ((ctx.r5.u32 & 0x1) != 0);
	ctx.r10.s64 = ctx.r5.s32 >> 1;
	// rlwinm r9,r10,1,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0x1;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r9,r10,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// add r4,r10,r9
	ctx.r4.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r3,r4,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// subf. r10,r3,r11
	ctx.r10.u64 = ctx.r11.u64 - ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x829958f8
	if (ctx.cr0.eq) goto loc_829958F8;
	// cmplwi cr6,r11,12
	ctx.cr6.Compare<u32>(ctx.r11.u32, 12, ctx.xer);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bge cr6,0x829958bc
	if (!ctx.cr6.lt) goto loc_829958BC;
	// lwz r9,0(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lwz r8,64(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 64);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x829958AC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// rlwinm r11,r3,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 1) & 0xFFFFFFFE;
	// add r7,r3,r11
	ctx.r7.u64 = ctx.r3.u64 + ctx.r11.u64;
	// rlwinm r31,r7,2,0,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// b 0x82995914
	goto loc_82995914;
loc_829958BC:
	// lwz r6,0(r29)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lwz r5,64(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 64);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x829958CC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r11,268(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 268);
	// mulhw r4,r11,r31
	ctx.r4.s64 = (static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r31.s32)) >> 32;
	// srawi r11,r4,1
	ctx.xer.ca = (ctx.r4.s32 < 0) & ((ctx.r4.u32 & 0x1) != 0);
	ctx.r11.s64 = ctx.r4.s32 >> 1;
	// rlwinm r10,r11,1,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// mullw r11,r11,r3
	ctx.r11.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r3.s32);
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r31,r10,2,0,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// b 0x82995914
	goto loc_82995914;
loc_829958F8:
	// lwz r9,0(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r8,64(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 64);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x8299590C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r7,268(r29)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r29.u32 + 268);
	// mullw r31,r7,r3
	ctx.r31.s64 = static_cast<i64>(ctx.r7.s32) * static_cast<i64>(ctx.r3.s32);
loc_82995914:
	// cmplw cr6,r27,r31
	ctx.cr6.Compare<u32>(ctx.r27.u32, ctx.r31.u32, ctx.xer);
	// bge cr6,0x82995930
	if (!ctx.cr6.lt) goto loc_82995930;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82994f70
	ctx.lr = 0x82995928;
	sub_82994F70(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// b 0x82995934
	goto loc_82995934;
loc_82995930:
	// mr r27,r31
	ctx.r27.u64 = ctx.r31.u64;
loc_82995934:
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// li r3,140
	ctx.r3.s64 = 140;
	// ori r4,r4,32804
	ctx.r4.u64 = ctx.r4.u64 | 32804;
	// bl 0x827930e0
	ctx.lr = 0x82995944;
	sub_827930E0(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x8299599c
	if (ctx.cr6.eq) goto loc_8299599C;
	// bl 0x829995e8
	ctx.lr = 0x82995950;
	sub_829995E8(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x829959a4
	if (!ctx.cr6.eq) goto loc_829959A4;
loc_8299595C:
	// lis r28,-32761
	ctx.r28.s64 = -2147024896;
	// ori r28,r28,14
	ctx.r28.u64 = ctx.r28.u64 | 14;
loc_82995964:
	// cmplwi cr6,r23,0
	ctx.cr6.Compare<u32>(ctx.r23.u32, 0, ctx.xer);
	// beq cr6,0x82995984
	if (ctx.cr6.eq) goto loc_82995984;
	// lwz r8,0(r23)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r23.u32 + 0);
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r23
	ctx.r3.u64 = ctx.r23.u64;
	// lwz r7,0(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x82995984;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_82995984:
	// cmpwi cr6,r28,0
	ctx.cr6.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// blt cr6,0x82995990
	if (ctx.cr6.lt) goto loc_82995990;
	// stw r30,0(r21)
	REX_STORE_U32(ctx.r21.u32 + 0, ctx.r30.u32);
loc_82995990:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// addi r1,r1,208
	ctx.r1.s64 = ctx.r1.s64 + 208;
	// b 0x82a02e2c
	__restgprlr_21(ctx, base);
	return;
loc_8299599C:
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
	// b 0x8299595c
	goto loc_8299595C;
loc_829959A4:
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82999668
	ctx.lr = 0x829959B4;
	sub_82999668(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// cmpwi cr6,r28,0
	ctx.cr6.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// blt cr6,0x82995964
	if (ctx.cr6.lt) goto loc_82995964;
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// li r3,28
	ctx.r3.s64 = 28;
	// ori r4,r4,32805
	ctx.r4.u64 = ctx.r4.u64 | 32805;
	// bl 0x827930e0
	ctx.lr = 0x829959D0;
	sub_827930E0(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x82995a90
	if (ctx.cr6.eq) goto loc_82995A90;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// stw r31,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r31.u32);
	// lis r10,-32252
	ctx.r10.s64 = -2113667072;
	// stw r31,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r31.u32);
	// lis r9,-32252
	ctx.r9.s64 = -2113667072;
	// addi r11,r11,32180
	ctx.r11.s64 = ctx.r11.s64 + 32180;
	// li r28,1
	ctx.r28.s64 = 1;
	// addi r10,r10,-15764
	ctx.r10.s64 = ctx.r10.s64 + -15764;
	// addi r9,r9,-15784
	ctx.r9.s64 = ctx.r9.s64 + -15784;
	// mr r23,r31
	ctx.r23.u64 = ctx.r31.u64;
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stw r28,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r28.u32);
	// stw r10,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
	// stw r9,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r9.u32);
	// sth r25,20(r31)
	REX_STORE_U16(ctx.r31.u32 + 20, ctx.r25.u16);
	// stw r30,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r30.u32);
	// lwz r6,0(r29)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lwz r5,64(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 64);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x82995A30;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// stw r27,116(r30)
	REX_STORE_U32(ctx.r30.u32 + 116, ctx.r27.u32);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// divwu r10,r26,r11
	ctx.r10.u64 = static_cast<u32>(ctx.r11.u32 ? ctx.r26.u32 / ctx.r11.u32 : 0);
	// stw r28,108(r30)
	REX_STORE_U32(ctx.r30.u32 + 108, ctx.r28.u32);
	// twllei r11,0
	if (ctx.r11.s32 == 0 || ctx.r11.u32 < 0u) ppc_trap(ctx, base, 0);
	// mullw r9,r10,r11
	ctx.r9.s64 = static_cast<i64>(ctx.r10.s32) * static_cast<i64>(ctx.r11.s32);
	// subf r8,r9,r26
	ctx.r8.u64 = ctx.r26.u64 - ctx.r9.u64;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// subf r11,r8,r26
	ctx.r11.u64 = ctx.r26.u64 - ctx.r8.u64;
	// subf r7,r11,r26
	ctx.r7.u64 = ctx.r26.u64 - ctx.r11.u64;
	// stw r11,96(r30)
	REX_STORE_U32(ctx.r30.u32 + 96, ctx.r11.u32);
	// stw r24,100(r30)
	REX_STORE_U32(ctx.r30.u32 + 100, ctx.r24.u32);
	// stw r7,124(r30)
	REX_STORE_U32(ctx.r30.u32 + 124, ctx.r7.u32);
	// lwz r6,0(r29)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lwz r11,56(r6)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + 56);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82995A7C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// cmpwi cr6,r28,0
	ctx.cr6.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// bge cr6,0x82995ab8
	if (!ctx.cr6.lt) goto loc_82995AB8;
	// stw r24,108(r30)
	REX_STORE_U32(ctx.r30.u32 + 108, ctx.r24.u32);
	// b 0x82995964
	goto loc_82995964;
loc_82995A90:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82999648
	ctx.lr = 0x82995A98;
	sub_82999648(ctx, base);
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// ori r4,r4,32804
	ctx.r4.u64 = ctx.r4.u64 | 32804;
	// bl 0x82793178
	ctx.lr = 0x82995AA8;
	sub_82793178(ctx, base);
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,14
	ctx.r3.u64 = ctx.r3.u64 | 14;
	// addi r1,r1,208
	ctx.r1.s64 = ctx.r1.s64 + 208;
	// b 0x82a02e2c
	__restgprlr_21(ctx, base);
	return;
loc_82995AB8:
	// stw r22,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r22.u32);
	// lwz r10,8(r22)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r22.u32 + 8);
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// lwz r9,8(r22)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r22.u32 + 8);
	// stw r31,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r31.u32);
	// stw r31,8(r22)
	REX_STORE_U32(ctx.r22.u32 + 8, ctx.r31.u32);
	// b 0x82995984
	goto loc_82995984;
}

DEFINE_REX_FUNC(sub_829B0898) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x829B08A0;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r31,-32009
	ctx.r31.s64 = -2097741824;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// lwz r11,-14068(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -14068);
	// lwz r10,72(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 72);
	// addi r30,r10,660
	ctx.r30.s64 = ctx.r10.s64 + 660;
	// lwz r10,8(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x829b08d4
	if (!ctx.cr6.eq) goto loc_829B08D4;
	// li r4,21
	ctx.r4.s64 = 21;
	// lwz r3,64(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
	// bl 0x829b0c30
	ctx.lr = 0x829B08D0;
	sub_829B0C30(ctx, base);
	// b 0x829b0914
	goto loc_829B0914;
loc_829B08D4:
	// li r29,0
	ctx.r29.s64 = 0;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// stw r29,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r29.u32);
	// lwz r11,-14068(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -14068);
	// stw r29,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r29.u32);
	// lwz r11,-14068(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -14068);
	// lwz r5,0(r28)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// lwz r3,56(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// bl 0x829b4dc0
	ctx.lr = 0x829B08F8;
	sub_829B4DC0(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq 0x829b0914
	if (ctx.cr0.eq) goto loc_829B0914;
	// lwz r11,4(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
	// lwz r10,8(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lwz r11,-14068(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -14068);
	// stw r29,52(r11)
	REX_STORE_U32(ctx.r11.u32 + 52, ctx.r29.u32);
loc_829B0914:
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// lwz r3,-14036(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + -14036);
	// bl 0x82792140
	ctx.lr = 0x829B0920;
	sub_82792140(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829B49F8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x829B4A00;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// li r28,0
	ctx.r28.s64 = 0;
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x829b4aa8
	if (!ctx.cr6.gt) goto loc_829B4AA8;
	// li r29,0
	ctx.r29.s64 = 0;
	// lis r27,-32009
	ctx.r27.s64 = -2097741824;
loc_829B4A24:
	// lwz r11,36(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 36);
	// add r31,r11,r29
	ctx.r31.u64 = ctx.r11.u64 + ctx.r29.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// bne cr6,0x829b4a8c
	if (!ctx.cr6.eq) goto loc_829B4A8C;
	// li r11,-2
	ctx.r11.s64 = -2;
	// lwz r10,68(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 68);
	// lwz r9,32(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// stw r11,40(r31)
	REX_STORE_U32(ctx.r31.u32 + 40, ctx.r11.u32);
	// lwz r11,48(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// stw r10,44(r31)
	REX_STORE_U32(ctx.r31.u32 + 44, ctx.r10.u32);
	// cmpw cr6,r9,r11
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r11.s32, ctx.xer);
	// bgt cr6,0x829b4a74
	if (ctx.cr6.gt) goto loc_829B4A74;
	// addi r5,r11,1
	ctx.r5.s64 = ctx.r11.s64 + 1;
	// lwz r11,-14068(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + -14068);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r3,72(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 72);
	// bl 0x829b24f0
	ctx.lr = 0x829B4A6C;
	sub_829B24F0(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq 0x829b4aa4
	if (ctx.cr0.eq) goto loc_829B4AA4;
loc_829B4A74:
	// lwz r4,56(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 56);
	// lwz r3,36(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// bl 0x8278ef90
	ctx.lr = 0x829B4A80;
	sub_8278EF90(ctx, base);
	// lwz r11,48(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// li r3,1
	ctx.r3.s64 = 1;
	// stw r11,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r11.u32);
loc_829B4A8C:
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// addi r29,r29,72
	ctx.r29.s64 = ctx.r29.s64 + 72;
	// cmpw cr6,r28,r11
	ctx.cr6.Compare<i32>(ctx.r28.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x829b4a24
	if (ctx.cr6.lt) goto loc_829B4A24;
	// b 0x829b4aa8
	goto loc_829B4AA8;
loc_829B4AA4:
	// li r3,0
	ctx.r3.s64 = 0;
loc_829B4AA8:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829BA8A8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x829bd8a8
	ctx.lr = 0x829BA8C0;
	sub_829BD8A8(ctx, base);
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x829ba8e4
	if (!ctx.cr6.eq) goto loc_829BA8E4;
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// addi r4,r11,29472
	ctx.r4.s64 = ctx.r11.s64 + 29472;
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// addi r3,r11,29776
	ctx.r3.s64 = ctx.r11.s64 + 29776;
loc_829BA8D8:
	// bl 0x829c8370
	ctx.lr = 0x829BA8DC;
	sub_829C8370(ctx, base);
	// li r31,0
	ctx.r31.s64 = 0;
	// b 0x829ba908
	goto loc_829BA908;
loc_829BA8E4:
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x829ba904
	if (!ctx.cr6.eq) goto loc_829BA904;
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// addi r4,r11,29428
	ctx.r4.s64 = ctx.r11.s64 + 29428;
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// addi r3,r11,29764
	ctx.r3.s64 = ctx.r11.s64 + 29764;
	// b 0x829ba8d8
	goto loc_829BA8D8;
loc_829BA904:
	// lwz r31,32(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
loc_829BA908:
	// bl 0x829bd8b8
	ctx.lr = 0x829BA90C;
	sub_829BD8B8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829BCEF0) {
	REX_FUNC_PROLOGUE();
	// b 0x829c3308
	REX_MUSTTAIL return sub_829C3308(ctx, base);
}

DEFINE_REX_FUNC(sub_829BD228) {
	REX_FUNC_PROLOGUE();
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829BDA88) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31911
	ctx.r11.s64 = -2091319296;
	// li r5,256
	ctx.r5.s64 = 256;
	// addi r3,r11,29216
	ctx.r3.s64 = ctx.r11.s64 + 29216;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82a03370
	ctx.lr = 0x829BDAA8;
	sub_82A03370(ctx, base);
	// lis r10,-32009
	ctx.r10.s64 = -2097741824;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,-13644(r10)
	REX_STORE_U32(ctx.r10.u32 + -13644, ctx.r11.u32);
	// lis r10,-32009
	ctx.r10.s64 = -2097741824;
	// stw r11,-13640(r10)
	REX_STORE_U32(ctx.r10.u32 + -13640, ctx.r11.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829BF2D8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// lwz r10,-13568(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + -13568);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x829bf2f0
	if (ctx.cr6.eq) goto loc_829BF2F0;
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_829BF2F0:
	// stw r3,-13568(r11)
	REX_STORE_U32(ctx.r11.u32 + -13568, ctx.r3.u32);
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829C0308) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x829C0310;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// li r28,0
	ctx.r28.s64 = 0;
	// addi r10,r11,-12008
	ctx.r10.s64 = ctx.r11.s64 + -12008;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// mr r9,r28
	ctx.r9.u64 = ctx.r28.u64;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_829C032C:
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mr r31,r11
	ctx.r31.u64 = ctx.r11.u64;
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// beq cr6,0x829c0354
	if (ctx.cr6.eq) goto loc_829C0354;
	// addis r8,r10,1
	ctx.r8.s64 = ctx.r10.s64 + 65536;
	// addi r11,r11,432
	ctx.r11.s64 = ctx.r11.s64 + 432;
	// addi r8,r8,-30976
	ctx.r8.s64 = ctx.r8.s64 + -30976;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// cmpw cr6,r11,r8
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r8.s32, ctx.xer);
	// blt cr6,0x829c032c
	if (ctx.cr6.lt) goto loc_829C032C;
loc_829C0354:
	// cmpwi cr6,r9,80
	ctx.cr6.Compare<i32>(ctx.r9.s32, 80, ctx.xer);
	// bne cr6,0x829c036c
	if (!ctx.cr6.eq) goto loc_829C036C;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-31172
	ctx.r3.s64 = ctx.r11.s64 + -31172;
loc_829C0364:
	// bl 0x829bd760
	ctx.lr = 0x829C0368;
	sub_829BD760(ctx, base);
	// b 0x829c0374
	goto loc_829C0374;
loc_829C036C:
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x829c037c
	if (!ctx.cr6.eq) goto loc_829C037C;
loc_829C0374:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x829c0414
	goto loc_829C0414;
loc_829C037C:
	// li r5,432
	ctx.r5.s64 = 432;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82a03370
	ctx.lr = 0x829C038C;
	sub_82A03370(ctx, base);
	// addi r30,r31,16
	ctx.r30.s64 = ctx.r31.s64 + 16;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829c93a8
	ctx.lr = 0x829C039C;
	sub_829C93A8(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829c94a0
	ctx.lr = 0x829C03A4;
	sub_829C94A0(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x829c03b8
	if (!ctx.cr0.eq) goto loc_829C03B8;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-31052
	ctx.r3.s64 = ctx.r11.s64 + -31052;
	// b 0x829c0364
	goto loc_829C0364;
loc_829C03B8:
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,1
	ctx.r4.s64 = 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// lwz r11,22568(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 22568);
	// stw r11,424(r31)
	REX_STORE_U32(ctx.r31.u32 + 424, ctx.r11.u32);
	// bl 0x827922e8
	ctx.lr = 0x829C03D8;
	sub_827922E8(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// stw r3,372(r31)
	REX_STORE_U32(ctx.r31.u32 + 372, ctx.r3.u32);
	// bne 0x829c03f0
	if (!ctx.cr0.eq) goto loc_829C03F0;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-31088
	ctx.r3.s64 = ctx.r11.s64 + -31088;
	// b 0x829c0364
	goto loc_829C0364;
loc_829C03F0:
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r30,320(r31)
	REX_STORE_U32(ctx.r31.u32 + 320, ctx.r30.u32);
	// li r10,2
	ctx.r10.s64 = 2;
	// stw r28,344(r31)
	REX_STORE_U32(ctx.r31.u32 + 344, ctx.r28.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r28,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r28.u32);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
loc_829C0414:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829C7248) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// bl 0x829cc2e8
	ctx.lr = 0x829C7264;
	sub_829CC2E8(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// ble 0x829c7290
	if (!ctx.cr0.gt) goto loc_829C7290;
	// lbz r11,1(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// beq cr6,0x829c7284
	if (ctx.cr6.eq) goto loc_829C7284;
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// bne cr6,0x829c7290
	if (!ctx.cr6.eq) goto loc_829C7290;
loc_829C7284:
	// lwz r3,4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// bl 0x829cc2f0
	ctx.lr = 0x829C728C;
	sub_829CC2F0(ctx, base);
	// b 0x829c7294
	goto loc_829C7294;
loc_829C7290:
	// li r3,0
	ctx.r3.s64 = 0;
loc_829C7294:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829CAB68) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x829cbed8
	ctx.lr = 0x829CAB80;
	sub_829CBED8(ctx, base);
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x829cab98
	if (!ctx.cr6.eq) goto loc_829CAB98;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-23600
	ctx.r3.s64 = ctx.r11.s64 + -23600;
	// bl 0x829c6898
	ctx.lr = 0x829CAB94;
	sub_829C6898(ctx, base);
	// b 0x829cabc4
	goto loc_829CABC4;
loc_829CAB98:
	// lbz r11,1(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x829cabac
	if (ctx.cr6.eq) goto loc_829CABAC;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829caa78
	ctx.lr = 0x829CABAC;
	sub_829CAA78(ctx, base);
loc_829CABAC:
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// li r11,2
	ctx.r11.s64 = 2;
	// bgt cr6,0x829cabc0
	if (ctx.cr6.gt) goto loc_829CABC0;
	// li r11,1
	ctx.r11.s64 = 1;
loc_829CABC0:
	// stb r11,1(r31)
	REX_STORE_U8(ctx.r31.u32 + 1, ctx.r11.u8);
loc_829CABC4:
	// bl 0x829cbee0
	ctx.lr = 0x829CABC8;
	sub_829CBEE0(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829CFBD8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// addi r11,r3,-1
	ctx.r11.s64 = ctx.r3.s64 + -1;
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// bgt cr6,0x829cfc54
	if (ctx.cr6.gt) goto loc_829CFC54;
	// lis r12,-32099
	ctx.r12.s64 = -2103640064;
	// addi r12,r12,-1016
	ctx.r12.s64 = ctx.r12.s64 + -1016;
	// rlwinm r0,r11,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r11.u32) {
	case 0:
		goto loc_829CFC60;
	case 1:
		goto loc_829CFC18;
	case 2:
		goto loc_829CFC2C;
	case 3:
		goto loc_829CFC40;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_829CFC18:
	// li r3,2
	ctx.r3.s64 = 2;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_829CFC2C:
	// li r3,3
	ctx.r3.s64 = 3;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_829CFC40:
	// li r3,4
	ctx.r3.s64 = 4;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_829CFC54:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-18612
	ctx.r3.s64 = ctx.r11.s64 + -18612;
	// bl 0x829d46e0
	ctx.lr = 0x829CFC60;
	sub_829D46E0(ctx, base);
loc_829CFC60:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829D2DB0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x829D2DB8;
	__savegprlr_28(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32005
	ctx.r11.s64 = -2097479680;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// lwz r11,26556(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 26556);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x829d2dec
	if (ctx.cr6.eq) goto loc_829D2DEC;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r11.u32);
	// stw r11,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r11.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_829D2DEC:
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// lwz r30,16(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r6,r1,92
	ctx.r6.s64 = ctx.r1.s64 + 92;
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829d2680
	ctx.lr = 0x829D2E08;
	sub_829D2680(ctx, base);
	// lwz r3,36(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// bl 0x829d26c0
	ctx.lr = 0x829D2E10;
	sub_829D26C0(ctx, base);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lwz r9,84(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// addi r10,r11,15
	ctx.r10.s64 = ctx.r11.s64 + 15;
	// addi r8,r9,15
	ctx.r8.s64 = ctx.r9.s64 + 15;
	// srawi r7,r10,4
	ctx.xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0xF) != 0);
	ctx.r7.s64 = ctx.r10.s32 >> 4;
	// addze r6,r7
	temp.s64 = ctx.r7.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r7.u32;
	ctx.r6.s64 = temp.s64;
	// srawi r5,r8,4
	ctx.xer.ca = (ctx.r8.s32 < 0) & ((ctx.r8.u32 & 0xF) != 0);
	ctx.r5.s64 = ctx.r8.s32 >> 4;
	// rlwinm r11,r6,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 4) & 0xFFFFFFF0;
	// addze r10,r5
	temp.s64 = ctx.r5.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r5.u32;
	ctx.r10.s64 = temp.s64;
	// srawi r4,r11,1
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1) != 0);
	ctx.r4.s64 = ctx.r11.s32 >> 1;
	// rlwinm r3,r10,4,0,27
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// addze r9,r4
	temp.s64 = ctx.r4.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r4.u32;
	ctx.r9.s64 = temp.s64;
	// addi r11,r11,127
	ctx.r11.s64 = ctx.r11.s64 + 127;
	// addi r9,r9,127
	ctx.r9.s64 = ctx.r9.s64 + 127;
	// srawi r8,r9,7
	ctx.xer.ca = (ctx.r9.s32 < 0) & ((ctx.r9.u32 & 0x7F) != 0);
	ctx.r8.s64 = ctx.r9.s32 >> 7;
	// addze r7,r8
	temp.s64 = ctx.r8.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r8.u32;
	ctx.r7.s64 = temp.s64;
	// srawi r6,r3,1
	ctx.xer.ca = (ctx.r3.s32 < 0) & ((ctx.r3.u32 & 0x1) != 0);
	ctx.r6.s64 = ctx.r3.s32 >> 1;
	// addze r5,r6
	temp.s64 = ctx.r6.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r6.u32;
	ctx.r5.s64 = temp.s64;
	// srawi r4,r11,7
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x7F) != 0);
	ctx.r4.s64 = ctx.r11.s32 >> 7;
	// mullw r11,r7,r5
	ctx.r11.s64 = static_cast<i64>(ctx.r7.s32) * static_cast<i64>(ctx.r5.s32);
	// addze r3,r4
	temp.s64 = ctx.r4.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r4.u32;
	ctx.r3.s64 = temp.s64;
	// mullw r10,r3,r10
	ctx.r10.s64 = static_cast<i64>(ctx.r3.s32) * static_cast<i64>(ctx.r10.s32);
	// rlwinm r10,r10,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r10,r11,8,0,23
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xFFFFFF00;
	// rlwinm r11,r11,9,0,22
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 9) & 0xFFFFFE00;
	// addi r9,r10,128
	ctx.r9.s64 = ctx.r10.s64 + 128;
	// addi r8,r11,256
	ctx.r8.s64 = ctx.r11.s64 + 256;
	// mullw r7,r9,r30
	ctx.r7.s64 = static_cast<i64>(ctx.r9.s32) * static_cast<i64>(ctx.r30.s32);
	// stw r8,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r8.u32);
	// stw r7,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r7.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829DDE98) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x829DDEA0;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r29,8228(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 8228);
	// lwz r30,8224(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8224);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x829e5d28
	ctx.lr = 0x829DDEB8;
	sub_829E5D28(ctx, base);
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// beq cr6,0x829ddefc
	if (ctx.cr6.eq) goto loc_829DDEFC;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829e5d28
	ctx.lr = 0x829DDECC;
	sub_829E5D28(ctx, base);
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// bne cr6,0x829ddefc
	if (!ctx.cr6.eq) goto loc_829DDEFC;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829dd1d8
	ctx.lr = 0x829DDEDC;
	sub_829DD1D8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x829ddefc
	if (ctx.cr6.eq) goto loc_829DDEFC;
	// li r5,1
	ctx.r5.s64 = 1;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829e5d10
	ctx.lr = 0x829DDEF4;
	sub_829E5D10(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829da468
	ctx.lr = 0x829DDEFC;
	sub_829DA468(ctx, base);
loc_829DDEFC:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829E1330) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x829E1338;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,60(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// bl 0x829de860
	ctx.lr = 0x829E1348;
	sub_829DE860(ctx, base);
	// cmpwi cr6,r3,3
	ctx.cr6.Compare<i32>(ctx.r3.s32, 3, ctx.xer);
	// bne cr6,0x829e143c
	if (!ctx.cr6.eq) goto loc_829E143C;
	// addi r29,r31,1160
	ctx.r29.s64 = ctx.r31.s64 + 1160;
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// bne cr6,0x829e1390
	if (!ctx.cr6.eq) goto loc_829E1390;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x829d19a0
	ctx.lr = 0x829E1368;
	sub_829D19A0(ctx, base);
	// cmpwi cr6,r3,2
	ctx.cr6.Compare<i32>(ctx.r3.s32, 2, ctx.xer);
	// beq cr6,0x829e1390
	if (ctx.cr6.eq) goto loc_829E1390;
	// lwz r3,20(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,36(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 36);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x829E1388;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x829e143c
	if (!ctx.cr6.eq) goto loc_829E143C;
loc_829E1390:
	// addi r30,r31,1192
	ctx.r30.s64 = ctx.r31.s64 + 1192;
	// lwz r8,0(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmpwi cr6,r8,1
	ctx.cr6.Compare<i32>(ctx.r8.s32, 1, ctx.xer);
	// bne cr6,0x829e13d0
	if (!ctx.cr6.eq) goto loc_829E13D0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829d19a0
	ctx.lr = 0x829E13A8;
	sub_829D19A0(ctx, base);
	// cmpwi cr6,r3,2
	ctx.cr6.Compare<i32>(ctx.r3.s32, 2, ctx.xer);
	// beq cr6,0x829e13d0
	if (ctx.cr6.eq) goto loc_829E13D0;
	// lwz r3,20(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,36(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 36);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x829E13C8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x829e143c
	if (!ctx.cr6.eq) goto loc_829E143C;
loc_829E13D0:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829d1d70
	ctx.lr = 0x829E13D8;
	sub_829D1D70(ctx, base);
	// lbz r5,114(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 114);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x829e13f0
	if (!ctx.cr6.eq) goto loc_829E13F0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829d1f20
	ctx.lr = 0x829E13F0;
	sub_829D1F20(ctx, base);
loc_829E13F0:
	// lbz r4,112(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 112);
	// cmplwi cr6,r4,1
	ctx.cr6.Compare<u32>(ctx.r4.u32, 1, ctx.xer);
	// bne cr6,0x829e1418
	if (!ctx.cr6.eq) goto loc_829E1418;
	// lwz r3,60(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// bl 0x829ea578
	ctx.lr = 0x829E1404;
	sub_829EA578(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x829e1418
	if (ctx.cr6.eq) goto loc_829E1418;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-13164
	ctx.r3.s64 = ctx.r11.s64 + -13164;
	// bl 0x829d46e0
	ctx.lr = 0x829E1418;
	sub_829D46E0(ctx, base);
loc_829E1418:
	// lbz r3,114(r31)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r31.u32 + 114);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x829e143c
	if (!ctx.cr6.eq) goto loc_829E143C;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x829d1a10
	ctx.lr = 0x829E1430;
	sub_829D1A10(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829d1a10
	ctx.lr = 0x829E143C;
	sub_829D1A10(ctx, base);
loc_829E143C:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829EB9F8) {
	REX_FUNC_PROLOGUE();
	// std r30,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r30.u64);
	// std r31,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
	// addi r11,r4,4
	ctx.r11.s64 = ctx.r4.s64 + 4;
	// rlwinm r11,r11,0,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFC;
	// subf r10,r11,r4
	ctx.r10.u64 = ctx.r4.u64 - ctx.r11.u64;
	// addi r9,r11,4
	ctx.r9.s64 = ctx.r11.s64 + 4;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r7,r9,4
	ctx.r7.s64 = ctx.r9.s64 + 4;
	// rlwinm r10,r10,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// cmpwi cr6,r10,30
	ctx.cr6.Compare<i32>(ctx.r10.s32, 30, ctx.xer);
	// slw r9,r8,r10
	ctx.r9.u64 = ctx.r10.u8 & 0x20 ? 0 : (ctx.r8.u32 << (ctx.r10.u8 & 0x3F));
	// blt cr6,0x829eba6c
	if (ctx.cr6.lt) goto loc_829EBA6C;
	// addi r8,r10,-30
	ctx.r8.s64 = ctx.r10.s64 + -30;
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// beq cr6,0x829eba58
	if (ctx.cr6.eq) goto loc_829EBA58;
	// rlwinm r6,r11,31,1,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 31) & 0x7FFFFFFF;
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// or r4,r6,r9
	ctx.r4.u64 = ctx.r6.u64 | ctx.r9.u64;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// rlwinm r30,r4,2,30,31
	ctx.r30.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0x3;
	// b 0x829eba78
	goto loc_829EBA78;
loc_829EBA58:
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// rlwinm r30,r9,2,30,31
	ctx.r30.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0x3;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// b 0x829eba78
	goto loc_829EBA78;
loc_829EBA6C:
	// addi r8,r10,2
	ctx.r8.s64 = ctx.r10.s64 + 2;
	// rlwinm r30,r9,2,30,31
	ctx.r30.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0x3;
	// rlwinm r10,r9,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
loc_829EBA78:
	// addi r9,r8,2
	ctx.r9.s64 = ctx.r8.s64 + 2;
	// cmpwi cr6,r9,32
	ctx.cr6.Compare<i32>(ctx.r9.s32, 32, ctx.xer);
	// blt cr6,0x829eba98
	if (ctx.cr6.lt) goto loc_829EBA98;
	// addi r9,r9,-32
	ctx.r9.s64 = ctx.r9.s64 + -32;
	// slw r10,r11,r9
	ctx.r10.u64 = ctx.r9.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r9.u8 & 0x3F));
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// b 0x829eba9c
	goto loc_829EBA9C;
loc_829EBA98:
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
loc_829EBA9C:
	// cmpwi cr6,r9,29
	ctx.cr6.Compare<i32>(ctx.r9.s32, 29, ctx.xer);
	// blt cr6,0x829ebae4
	if (ctx.cr6.lt) goto loc_829EBAE4;
	// addi r9,r9,-29
	ctx.r9.s64 = ctx.r9.s64 + -29;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x829ebad0
	if (ctx.cr6.eq) goto loc_829EBAD0;
	// subfic r8,r9,3
	ctx.xer.ca = ctx.r9.u32 <= 3;
	ctx.r8.u64 = static_cast<u64>(3) - ctx.r9.u64;
	// srw r6,r11,r8
	ctx.r6.u64 = ctx.r8.u8 & 0x20 ? 0 : (ctx.r11.u32 >> (ctx.r8.u8 & 0x3F));
	// or r4,r6,r10
	ctx.r4.u64 = ctx.r6.u64 | ctx.r10.u64;
	// slw r10,r11,r9
	ctx.r10.u64 = ctx.r9.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r9.u8 & 0x3F));
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// rlwinm r31,r4,3,29,31
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 3) & 0x7;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// b 0x829ebaf0
	goto loc_829EBAF0;
loc_829EBAD0:
	// rlwinm r31,r10,3,29,31
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0x7;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// b 0x829ebaf0
	goto loc_829EBAF0;
loc_829EBAE4:
	// rlwinm r31,r10,3,29,31
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0x7;
	// addi r9,r9,3
	ctx.r9.s64 = ctx.r9.s64 + 3;
	// rlwinm r10,r10,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
loc_829EBAF0:
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// cmpwi cr6,r9,32
	ctx.cr6.Compare<i32>(ctx.r9.s32, 32, ctx.xer);
	// blt cr6,0x829ebb10
	if (ctx.cr6.lt) goto loc_829EBB10;
	// addi r9,r9,-32
	ctx.r9.s64 = ctx.r9.s64 + -32;
	// slw r10,r11,r9
	ctx.r10.u64 = ctx.r9.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r9.u8 & 0x3F));
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// b 0x829ebb14
	goto loc_829EBB14;
loc_829EBB10:
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
loc_829EBB14:
	// cmpwi cr6,r9,17
	ctx.cr6.Compare<i32>(ctx.r9.s32, 17, ctx.xer);
	// blt cr6,0x829ebb5c
	if (ctx.cr6.lt) goto loc_829EBB5C;
	// addi r9,r9,-17
	ctx.r9.s64 = ctx.r9.s64 + -17;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x829ebb48
	if (ctx.cr6.eq) goto loc_829EBB48;
	// subfic r8,r9,15
	ctx.xer.ca = ctx.r9.u32 <= 15;
	ctx.r8.u64 = static_cast<u64>(15) - ctx.r9.u64;
	// srw r6,r11,r8
	ctx.r6.u64 = ctx.r8.u8 & 0x20 ? 0 : (ctx.r11.u32 >> (ctx.r8.u8 & 0x3F));
	// or r4,r6,r10
	ctx.r4.u64 = ctx.r6.u64 | ctx.r10.u64;
	// slw r10,r11,r9
	ctx.r10.u64 = ctx.r9.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r9.u8 & 0x3F));
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// rlwinm r4,r4,15,17,31
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 15) & 0x7FFF;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// b 0x829ebb68
	goto loc_829EBB68;
loc_829EBB48:
	// rlwinm r4,r10,15,17,31
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 15) & 0x7FFF;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// b 0x829ebb68
	goto loc_829EBB68;
loc_829EBB5C:
	// rlwinm r4,r10,15,17,31
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 15) & 0x7FFF;
	// addi r9,r9,15
	ctx.r9.s64 = ctx.r9.s64 + 15;
	// rlwinm r10,r10,15,0,16
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 15) & 0xFFFF8000;
loc_829EBB68:
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// cmpwi cr6,r9,32
	ctx.cr6.Compare<i32>(ctx.r9.s32, 32, ctx.xer);
	// blt cr6,0x829ebb88
	if (ctx.cr6.lt) goto loc_829EBB88;
	// addi r9,r9,-32
	ctx.r9.s64 = ctx.r9.s64 + -32;
	// slw r10,r11,r9
	ctx.r10.u64 = ctx.r9.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r9.u8 & 0x3F));
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// b 0x829ebb8c
	goto loc_829EBB8C;
loc_829EBB88:
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
loc_829EBB8C:
	// cmpwi cr6,r9,17
	ctx.cr6.Compare<i32>(ctx.r9.s32, 17, ctx.xer);
	// blt cr6,0x829ebbcc
	if (ctx.cr6.lt) goto loc_829EBBCC;
	// addi r9,r9,-17
	ctx.r9.s64 = ctx.r9.s64 + -17;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x829ebbbc
	if (ctx.cr6.eq) goto loc_829EBBBC;
	// subfic r8,r9,15
	ctx.xer.ca = ctx.r9.u32 <= 15;
	ctx.r8.u64 = static_cast<u64>(15) - ctx.r9.u64;
	// srw r6,r11,r8
	ctx.r6.u64 = ctx.r8.u8 & 0x20 ? 0 : (ctx.r11.u32 >> (ctx.r8.u8 & 0x3F));
	// slw r8,r11,r9
	ctx.r8.u64 = ctx.r9.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r9.u8 & 0x3F));
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// or r10,r6,r10
	ctx.r10.u64 = ctx.r6.u64 | ctx.r10.u64;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// b 0x829ebbd4
	goto loc_829EBBD4;
loc_829EBBBC:
	// mr r8,r11
	ctx.r8.u64 = ctx.r11.u64;
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// b 0x829ebbd4
	goto loc_829EBBD4;
loc_829EBBCC:
	// addi r9,r9,15
	ctx.r9.s64 = ctx.r9.s64 + 15;
	// rlwinm r8,r10,15,0,16
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 15) & 0xFFFF8000;
loc_829EBBD4:
	// rlwinm r6,r10,15,17,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 15) & 0x7FFF;
	// addi r10,r9,1
	ctx.r10.s64 = ctx.r9.s64 + 1;
	// cmpwi cr6,r10,32
	ctx.cr6.Compare<i32>(ctx.r10.s32, 32, ctx.xer);
	// blt cr6,0x829ebbf8
	if (ctx.cr6.lt) goto loc_829EBBF8;
	// addi r10,r10,-32
	ctx.r10.s64 = ctx.r10.s64 + -32;
	// slw r9,r11,r10
	ctx.r9.u64 = ctx.r10.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r10.u8 & 0x3F));
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// b 0x829ebbfc
	goto loc_829EBBFC;
loc_829EBBF8:
	// rlwinm r9,r8,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 1) & 0xFFFFFFFE;
loc_829EBBFC:
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmpwi cr6,r10,32
	ctx.cr6.Compare<i32>(ctx.r10.s32, 32, ctx.xer);
	// blt cr6,0x829ebc18
	if (ctx.cr6.lt) goto loc_829EBC18;
	// addi r10,r10,-32
	ctx.r10.s64 = ctx.r10.s64 + -32;
	// slw r9,r11,r10
	ctx.r9.u64 = ctx.r10.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r10.u8 & 0x3F));
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// b 0x829ebc1c
	goto loc_829EBC1C;
loc_829EBC18:
	// rlwinm r9,r9,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
loc_829EBC1C:
	// cmpwi cr6,r10,10
	ctx.cr6.Compare<i32>(ctx.r10.s32, 10, ctx.xer);
	// blt cr6,0x829ebc44
	if (ctx.cr6.lt) goto loc_829EBC44;
	// addi r10,r10,-10
	ctx.r10.s64 = ctx.r10.s64 + -10;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq cr6,0x829ebc44
	if (ctx.cr6.eq) goto loc_829EBC44;
	// subfic r8,r10,22
	ctx.xer.ca = ctx.r10.u32 <= 22;
	ctx.r8.u64 = static_cast<u64>(22) - ctx.r10.u64;
	// srw r7,r11,r8
	ctx.r7.u64 = ctx.r8.u8 & 0x20 ? 0 : (ctx.r11.u32 >> (ctx.r8.u8 & 0x3F));
	// or r11,r7,r9
	ctx.r11.u64 = ctx.r7.u64 | ctx.r9.u64;
	// rlwinm r11,r11,22,10,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 22) & 0x3FFFFF;
	// b 0x829ebc48
	goto loc_829EBC48;
loc_829EBC44:
	// rlwinm r11,r9,22,10,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 22) & 0x3FFFFF;
loc_829EBC48:
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r11,36(r3)
	REX_STORE_U32(ctx.r3.u32 + 36, ctx.r11.u32);
	// clrldi r9,r4,32
	ctx.r9.u64 = ctx.r4.u64 & 0xFFFFFFFF;
	// rldimi r10,r31,15,17
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r31.u64, 15) & 0x7FFFFFFF8000) | (ctx.r10.u64 & 0xFFFF800000007FFF);
	// clrldi r8,r6,32
	ctx.r8.u64 = ctx.r6.u64 & 0xFFFFFFFF;
	// or r7,r10,r9
	ctx.r7.u64 = ctx.r10.u64 | ctx.r9.u64;
	// cntlzw r6,r30
	ctx.r6.u64 = ctx.r30.u32 == 0 ? 32 : __builtin_clz(ctx.r30.u32);
	// rldicr r4,r7,15,48
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r7.u64, 15) & 0xFFFFFFFFFFFF8000;
	// rlwinm r10,r6,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 27) & 0x1;
	// or r9,r4,r8
	ctx.r9.u64 = ctx.r4.u64 | ctx.r8.u64;
	// li r8,12
	ctx.r8.s64 = 12;
	// stw r10,32(r3)
	REX_STORE_U32(ctx.r3.u32 + 32, ctx.r10.u32);
	// std r9,24(r3)
	REX_STORE_U64(ctx.r3.u32 + 24, ctx.r9.u64);
	// stw r8,0(r5)
	REX_STORE_U32(ctx.r5.u32 + 0, ctx.r8.u32);
	// ld r30,-16(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// ld r31,-8(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A05E00) {
	REX_FUNC_PROLOGUE();
	// cntlzd r5,r3
	ctx.r5.u64 = ctx.r3.u64 == 0 ? 64 : __builtin_clzll(ctx.r3.u64);
	// sld r3,r3,r5
	ctx.r3.u64 = ctx.r5.u8 & 0x40 ? 0 : (ctx.r3.u64 << (ctx.r5.u8 & 0x7F));
	// cmpdi r3,0
	ctx.cr0.Compare<i64>(ctx.r3.s64, 0, ctx.xer);
	// beq 0x82a05e1c
	if (ctx.cr0.eq) goto loc_82A05E1C;
	// subfic r5,r5,1086
	ctx.xer.ca = ctx.r5.u32 <= 1086;
	ctx.r5.u64 = static_cast<u64>(1086) - ctx.r5.u64;
	// rldicl r3,r3,53,12
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r3.u64, 53) & 0xFFFFFFFFFFFFF;
	// rldimi r3,r5,52,1
	ctx.r3.u64 = (__builtin_rotateleft64(ctx.r5.u64, 52) & 0x7FF0000000000000) | (ctx.r3.u64 & 0x800FFFFFFFFFFFFF);
loc_82A05E1C:
	// std r3,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r3.u64);
	// lfd f1,-8(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f1.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A06778) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82A06780;
	__savegprlr_27(ctx, base);
	// addi r31,r1,-144
	ctx.r31.s64 = ctx.r1.s64 + -144;
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// stw r27,164(r31)
	REX_STORE_U32(ctx.r31.u32 + 164, ctx.r27.u32);
	// li r3,1
	ctx.r3.s64 = 1;
	// li r28,0
	ctx.r28.s64 = 0;
	// stw r28,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r28.u32);
	// stw r28,88(r31)
	REX_STORE_U32(ctx.r31.u32 + 88, ctx.r28.u32);
	// bl 0x82a0a0a0
	ctx.lr = 0x82A067A4;
	sub_82A0A0A0(ctx, base);
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// lis r11,-31910
	ctx.r11.s64 = -2091253760;
	// addi r29,r11,20480
	ctx.r29.s64 = ctx.r11.s64 + 20480;
	// lis r11,-31910
	ctx.r11.s64 = -2091253760;
	// addi r10,r11,20484
	ctx.r10.s64 = ctx.r11.s64 + 20484;
loc_82A067B8:
	// stw r28,80(r31)
	REX_STORE_U32(ctx.r31.u32 + 80, ctx.r28.u32);
	// lwz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// cmpw cr6,r28,r11
	ctx.cr6.Compare<i32>(ctx.r28.s32, ctx.r11.s32, ctx.xer);
	// bge cr6,0x82a06874
	if (!ctx.cr6.lt) goto loc_82A06874;
	// rlwinm r30,r28,2,0,29
	ctx.r30.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lwzx r9,r30,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r11.u32);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x82a06868
	if (ctx.cr6.eq) goto loc_82A06868;
	// rotlwi r4,r9,0
	ctx.r4.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// lwz r11,12(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 12);
	// andi. r11,r11,131
	ctx.r11.u64 = ctx.r11.u64 & 131;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82a06868
	if (ctx.cr0.eq) goto loc_82A06868;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82a065f8
	ctx.lr = 0x82A067F8;
	sub_82A065F8(ctx, base);
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lwzx r3,r30,r11
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r11.u32);
	// lwz r11,12(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// andi. r10,r11,131
	ctx.r10.u64 = ctx.r11.u64 & 131;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// cmpwi r10,0
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82a0685c
	if (ctx.cr0.eq) goto loc_82A0685C;
	// cmpwi cr6,r27,1
	ctx.cr6.Compare<i32>(ctx.r27.s32, 1, ctx.xer);
	// bne cr6,0x82a06838
	if (!ctx.cr6.eq) goto loc_82A06838;
	// bl 0x82a066f8
	ctx.lr = 0x82A06820;
	sub_82A066F8(ctx, base);
	// cmpwi cr6,r3,-1
	ctx.cr6.Compare<i32>(ctx.r3.s32, -1, ctx.xer);
	// beq cr6,0x82a0685c
	if (ctx.cr6.eq) goto loc_82A0685C;
	// lwz r11,84(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// b 0x82a0685c
	goto loc_82A0685C;
loc_82A06838:
	// cmpwi cr6,r27,0
	ctx.cr6.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// bne cr6,0x82a0685c
	if (!ctx.cr6.eq) goto loc_82A0685C;
	// rlwinm. r11,r11,0,30,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82a0685c
	if (ctx.cr0.eq) goto loc_82A0685C;
	// bl 0x82a066f8
	ctx.lr = 0x82A0684C;
	sub_82A066F8(ctx, base);
	// cmpwi cr6,r3,-1
	ctx.cr6.Compare<i32>(ctx.r3.s32, -1, ctx.xer);
	// bne cr6,0x82a0685c
	if (!ctx.cr6.eq) goto loc_82A0685C;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stw r11,88(r31)
	REX_STORE_U32(ctx.r31.u32 + 88, ctx.r11.u32);
loc_82A0685C:
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// addi r12,r31,144
	ctx.r12.s64 = ctx.r31.s64 + 144;
	// bl 0x82a068ec
	ctx.lr = 0x82A06868;
	sub_82A068EC(ctx, base);
loc_82A06868:
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// b 0x82a067b8
	goto loc_82A067B8;
loc_82A06874:
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// addi r12,r31,144
	ctx.r12.s64 = ctx.r31.s64 + 144;
	// bl 0x82a0689c
	ctx.lr = 0x82A06880;
	sub_82A0689C(ctx, base);
	// lwz r11,164(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 164);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// lwz r3,84(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// beq cr6,0x82a06894
	if (ctx.cr6.eq) goto loc_82A06894;
	// lwz r3,88(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 88);
loc_82A06894:
	// addi r1,r31,144
	ctx.r1.s64 = ctx.r31.s64 + 144;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82A114A8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82A114B0;
	__savegprlr_28(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r28,-32071
	ctx.r28.s64 = -2101805056;
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lwz r11,13904(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 13904);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82a114d4
	if (ctx.cr6.eq) goto loc_82A114D4;
	// cmplwi cr6,r11,47936
	ctx.cr6.Compare<u32>(ctx.r11.u32, 47936, ctx.xer);
	// bne cr6,0x82a1152c
	if (!ctx.cr6.eq) goto loc_82A1152C;
loc_82A114D4:
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82790130
	ctx.lr = 0x82A114DC;
	sub_82790130(ctx, base);
	// lwz r11,84(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// lwz r10,80(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// xor r31,r10,r11
	ctx.r31.u64 = ctx.r10.u64 ^ ctx.r11.u64;
	// bl 0x829fd950
	ctx.lr = 0x82A114EC;
	sub_829FD950(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x82790138
	ctx.lr = 0x82A114F4;
	sub_82790138(ctx, base);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// bl 0x82792660
	ctx.lr = 0x82A11500;
	sub_82792660(ctx, base);
	// lwz r10,88(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// xor r11,r29,r30
	ctx.r11.u64 = ctx.r29.u64 ^ ctx.r30.u64;
	// xor r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 ^ ctx.r10.u64;
	// lwz r10,92(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// xor r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 ^ ctx.r10.u64;
	// xor r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 ^ ctx.r31.u64;
	// clrlwi. r11,r11,16
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x82a11528
	if (!ctx.cr0.eq) goto loc_82A11528;
	// lis r11,0
	ctx.r11.s64 = 0;
	// ori r11,r11,47936
	ctx.r11.u64 = ctx.r11.u64 | 47936;
loc_82A11528:
	// stw r11,13904(r28)
	REX_STORE_U32(ctx.r28.u32 + 13904, ctx.r11.u32);
loc_82A1152C:
	// lis r10,-32071
	ctx.r10.s64 = -2101805056;
	// not r11,r11
	ctx.r11.u64 = ~ctx.r11.u64;
	// stw r11,13908(r10)
	REX_STORE_U32(ctx.r10.u32 + 13908, ctx.r11.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82A17590) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// li r5,308
	ctx.r5.s64 = 308;
	// addi r31,r11,28776
	ctx.r31.s64 = ctx.r11.s64 + 28776;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r31,652
	ctx.r3.s64 = ctx.r31.s64 + 652;
	// bl 0x82a03370
	ctx.lr = 0x82A175B8;
	sub_82A03370(ctx, base);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,38
	ctx.r9.s64 = 38;
	// addi r11,r31,960
	ctx.r11.s64 = ctx.r31.s64 + 960;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82A175C8:
	// std r10,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r10.u64);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// bdnz 0x82a175c8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A175C8;
	// li r5,308
	ctx.r5.s64 = 308;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r31,1268
	ctx.r3.s64 = ctx.r31.s64 + 1268;
	// bl 0x82a03370
	ctx.lr = 0x82A175E8;
	sub_82A03370(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-27400
	ctx.r3.s64 = ctx.r11.s64 + -27400;
	// bl 0x829ffb20
	ctx.lr = 0x82A175F4;
	sub_829FFB20(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A19148) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// addi r9,r1,-24
	ctx.r9.s64 = ctx.r1.s64 + -24;
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// addi r7,r1,-28
	ctx.r7.s64 = ctx.r1.s64 + -28;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,31584
	ctx.r11.s64 = ctx.r11.s64 + 31584;
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A1C6B8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// addi r9,r1,-24
	ctx.r9.s64 = ctx.r1.s64 + -24;
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// addi r7,r1,-28
	ctx.r7.s64 = ctx.r1.s64 + -28;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32027
	ctx.r11.s64 = -2098921472;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,-17376
	ctx.r11.s64 = ctx.r11.s64 + -17376;
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A20080) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// addi r9,r1,-24
	ctx.r9.s64 = ctx.r1.s64 + -24;
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// addi r7,r1,-28
	ctx.r7.s64 = ctx.r1.s64 + -28;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32027
	ctx.r11.s64 = -2098921472;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,576
	ctx.r11.s64 = ctx.r11.s64 + 576;
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A23D00) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// addi r9,r1,-24
	ctx.r9.s64 = ctx.r1.s64 + -24;
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// addi r7,r1,-28
	ctx.r7.s64 = ctx.r1.s64 + -28;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32027
	ctx.r11.s64 = -2098921472;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,18976
	ctx.r11.s64 = ctx.r11.s64 + 18976;
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A27B38) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// addi r9,r1,-24
	ctx.r9.s64 = ctx.r1.s64 + -24;
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// addi r7,r1,-28
	ctx.r7.s64 = ctx.r1.s64 + -28;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32026
	ctx.r11.s64 = -2098855936;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,-27904
	ctx.r11.s64 = ctx.r11.s64 + -27904;
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A2BAB0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// addi r9,r1,-24
	ctx.r9.s64 = ctx.r1.s64 + -24;
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// addi r7,r1,-28
	ctx.r7.s64 = ctx.r1.s64 + -28;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32026
	ctx.r11.s64 = -2098855936;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,-7744
	ctx.r11.s64 = ctx.r11.s64 + -7744;
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A2FAA8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// addi r9,r1,-24
	ctx.r9.s64 = ctx.r1.s64 + -24;
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// addi r7,r1,-28
	ctx.r7.s64 = ctx.r1.s64 + -28;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32026
	ctx.r11.s64 = -2098855936;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,12128
	ctx.r11.s64 = ctx.r11.s64 + 12128;
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A33C08) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// addi r9,r1,-24
	ctx.r9.s64 = ctx.r1.s64 + -24;
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// addi r7,r1,-28
	ctx.r7.s64 = ctx.r1.s64 + -28;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32026
	ctx.r11.s64 = -2098855936;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,32320
	ctx.r11.s64 = ctx.r11.s64 + 32320;
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A37CD8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f1,-5680(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -5680);
	// bl 0x829ff4f0
	ctx.lr = 0x82A37CF0;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31937
	ctx.r11.s64 = -2093023232;
	// addi r11,r11,30060
	ctx.r11.s64 = ctx.r11.s64 + 30060;
	// lfs f0,27640(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 27640);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f12,f13,f0
	ctx.f12.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// fctiwz f11,f12
	ctx.f11.s64 = std::isnan(ctx.f12.f64) ? i64(INT_MIN) : (ctx.f12.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f12.f64));
	// stfiwx f11,0,r11
	REX_STORE_U32(ctx.r11.u32, ctx.f11.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A3B3B0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-23896
	ctx.r3.s64 = ctx.r11.s64 + -23896;
	// b 0x829ffb20
	REX_MUSTTAIL return sub_829FFB20(ctx, base);
}

DEFINE_REX_FUNC(sub_82A3BC48) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// lfs f0,-2860(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2860);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// lfs f13,-2960(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2960);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// fsubs f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// stfs f0,-2764(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -2764, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A3CA20) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f1,-5680(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -5680);
	// bl 0x829ff4f0
	ctx.lr = 0x82A3CA38;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r11,r11,-2468
	ctx.r11.s64 = ctx.r11.s64 + -2468;
	// lfs f0,27640(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 27640);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f12,f13,f0
	ctx.f12.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// fctiwz f11,f12
	ctx.f11.s64 = std::isnan(ctx.f12.f64) ? i64(INT_MIN) : (ctx.f12.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f12.f64));
	// stfiwx f11,0,r11
	REX_STORE_U32(ctx.r11.u32, ctx.f11.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A40440) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r9,r1,-20
	ctx.r9.s64 = ctx.r1.s64 + -20;
	// addi r8,r1,-24
	ctx.r8.s64 = ctx.r1.s64 + -24;
	// addi r7,r1,-32
	ctx.r7.s64 = ctx.r1.s64 + -32;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// addi r6,r1,-28
	ctx.r6.s64 = ctx.r1.s64 + -28;
	// lfs f0,-10884(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10884);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-5588(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5588);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,-32304
	ctx.r11.s64 = ctx.r11.s64 + -32304;
	// lfs f0,-5584(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -5584);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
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
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A44D70) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r9,r1,-20
	ctx.r9.s64 = ctx.r1.s64 + -20;
	// addi r8,r1,-24
	ctx.r8.s64 = ctx.r1.s64 + -24;
	// addi r7,r1,-32
	ctx.r7.s64 = ctx.r1.s64 + -32;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// addi r6,r1,-28
	ctx.r6.s64 = ctx.r1.s64 + -28;
	// lfs f0,-10884(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10884);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-5588(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5588);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,-13200
	ctx.r11.s64 = ctx.r11.s64 + -13200;
	// lfs f0,-5584(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -5584);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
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
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A49968) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r9,r1,-20
	ctx.r9.s64 = ctx.r1.s64 + -20;
	// addi r8,r1,-24
	ctx.r8.s64 = ctx.r1.s64 + -24;
	// addi r7,r1,-32
	ctx.r7.s64 = ctx.r1.s64 + -32;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// addi r6,r1,-28
	ctx.r6.s64 = ctx.r1.s64 + -28;
	// lfs f0,-10884(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10884);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-5588(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5588);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,6832
	ctx.r11.s64 = ctx.r11.s64 + 6832;
	// lfs f0,-4320(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -4320);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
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
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A4E748) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r9,r1,-20
	ctx.r9.s64 = ctx.r1.s64 + -20;
	// addi r8,r1,-24
	ctx.r8.s64 = ctx.r1.s64 + -24;
	// addi r7,r1,-32
	ctx.r7.s64 = ctx.r1.s64 + -32;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// addi r6,r1,-28
	ctx.r6.s64 = ctx.r1.s64 + -28;
	// lfs f0,-10884(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10884);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-5588(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5588);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,27632
	ctx.r11.s64 = ctx.r11.s64 + 27632;
	// lfs f0,-5584(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -5584);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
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
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A61400) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// lis r10,-32022
	ctx.r10.s64 = -2098593792;
	// addi r9,r11,-7488
	ctx.r9.s64 = ctx.r11.s64 + -7488;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r8,r10,-7712
	ctx.r8.s64 = ctx.r10.s64 + -7712;
	// addi r11,r11,-11580
	ctx.r11.s64 = ctx.r11.s64 + -11580;
	// li r6,1
	ctx.r6.s64 = 1;
	// addi r7,r11,18092
	ctx.r7.s64 = ctx.r11.s64 + 18092;
	// li r4,22
	ctx.r4.s64 = 22;
	// lfs f1,0(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// addi r5,r11,-7472
	ctx.r5.s64 = ctx.r11.s64 + -7472;
	// lis r11,-31931
	ctx.r11.s64 = -2092630016;
	// addi r3,r11,2800
	ctx.r3.s64 = ctx.r11.s64 + 2800;
	// bl 0x825d2340
	ctx.lr = 0x82A61448;
	sub_825D2340(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-22912
	ctx.r3.s64 = ctx.r11.s64 + -22912;
	// bl 0x829ffb20
	ctx.lr = 0x82A61454;
	sub_829FFB20(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A62EC8) {
	REX_FUNC_PROLOGUE();
	PPCVRegister vTemp{};
	u32 ea{};
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// addi r11,r11,6240
	ctx.r11.s64 = ctx.r11.s64 + 6240;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,112
	ctx.r9.s64 = ctx.r11.s64 + 112;
	// vpermwi128 v12,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v11,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v10,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v9,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v9,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A62F18:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a62f18
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A62F18;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,48
	ctx.r9.s64 = ctx.r11.s64 + 48;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A62F3C:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a62f3c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A62F3C;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,288
	ctx.r9.s64 = ctx.r11.s64 + 288;
	// vpermwi128 v8,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v7,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v6,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v5,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v8,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v7,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v6,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v5,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A62F94:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a62f94
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A62F94;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,224
	ctx.r9.s64 = ctx.r11.s64 + 224;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A62FB8:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a62fb8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A62FB8;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,464
	ctx.r9.s64 = ctx.r11.s64 + 464;
	// vpermwi128 v4,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v3,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v2,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v1,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v4,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v3,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v2,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v2.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v1,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63010:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63010
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63010;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,400
	ctx.r9.s64 = ctx.r11.s64 + 400;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63034:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63034
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63034;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,640
	ctx.r9.s64 = ctx.r11.s64 + 640;
	// vpermwi128 v31,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v30,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v30.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v29,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v29.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v28,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v28.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v31,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v30,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v29,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v28,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v28.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A6308C:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a6308c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A6308C;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,576
	ctx.r9.s64 = ctx.r11.s64 + 576;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A630B0:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a630b0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A630B0;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,816
	ctx.r9.s64 = ctx.r11.s64 + 816;
	// vpermwi128 v27,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v27.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v26,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v26.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v25,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v25.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v24,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v24.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v27,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v27.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v26,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v26.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v25,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v24,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v24.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63108:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63108
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63108;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,752
	ctx.r9.s64 = ctx.r11.s64 + 752;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A6312C:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a6312c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A6312C;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,992
	ctx.r9.s64 = ctx.r11.s64 + 992;
	// vpermwi128 v23,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v23.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v22,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v22.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v21,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v21.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v20,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v20.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v23,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v23.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v22,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v22.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v21,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v21.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v20,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v20.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63184:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63184
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63184;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,928
	ctx.r9.s64 = ctx.r11.s64 + 928;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A631A8:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a631a8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A631A8;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,1168
	ctx.r9.s64 = ctx.r11.s64 + 1168;
	// vpermwi128 v19,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v19.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v18,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v18.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v17,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v17.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v16,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v16.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v19,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v19.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v18,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v18.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v17,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v17.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v16,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v16.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63200:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63200
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63200;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,1104
	ctx.r9.s64 = ctx.r11.s64 + 1104;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63224:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63224
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63224;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,1344
	ctx.r9.s64 = ctx.r11.s64 + 1344;
	// vpermwi128 v15,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v15.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v14,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v14.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v63,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v62,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v62.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v15,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v15.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v14,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v14.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v63,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v62,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A6327C:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a6327c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A6327C;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,1280
	ctx.r9.s64 = ctx.r11.s64 + 1280;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A632A0:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a632a0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A632A0;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,1520
	ctx.r9.s64 = ctx.r11.s64 + 1520;
	// vpermwi128 v61,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v61.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v60,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v60.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v59,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v59.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v58,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v58.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v61,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v60,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v59,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v58,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v58.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A632F8:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a632f8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A632F8;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,1456
	ctx.r9.s64 = ctx.r11.s64 + 1456;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A6331C:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a6331c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A6331C;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,1696
	ctx.r9.s64 = ctx.r11.s64 + 1696;
	// vpermwi128 v57,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v57.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v56,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v56.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v55,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v55.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v54,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v54.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v57,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v57.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v56,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v56.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v55,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v55.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v54,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v54.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63374:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63374
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63374;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,1632
	ctx.r9.s64 = ctx.r11.s64 + 1632;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63398:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63398
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63398;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,1872
	ctx.r9.s64 = ctx.r11.s64 + 1872;
	// vpermwi128 v53,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v53.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v52,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v52.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v51,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v51.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v50,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v50.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v53,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v53.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v52,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v52.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v51,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v51.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v50,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v50.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A633F0:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a633f0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A633F0;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,1808
	ctx.r9.s64 = ctx.r11.s64 + 1808;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63414:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63414
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63414;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,2048
	ctx.r9.s64 = ctx.r11.s64 + 2048;
	// vpermwi128 v49,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v49.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v48,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v48.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v47,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v47.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v46,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v46.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v49,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v49.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v48,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v48.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v47,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v47.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v46,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v46.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A6346C:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a6346c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A6346C;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,1984
	ctx.r9.s64 = ctx.r11.s64 + 1984;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63490:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63490
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63490;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,2224
	ctx.r9.s64 = ctx.r11.s64 + 2224;
	// vpermwi128 v45,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v45.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v44,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v44.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v43,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v43.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v42,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v42.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v45,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v45.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v44,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v44.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v43,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v43.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v42,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v42.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A634E8:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a634e8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A634E8;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,2160
	ctx.r9.s64 = ctx.r11.s64 + 2160;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A6350C:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a6350c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A6350C;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,2400
	ctx.r9.s64 = ctx.r11.s64 + 2400;
	// vpermwi128 v41,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v41.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v40,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v40.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v39,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v39.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v38,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v38.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v41,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v41.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v40,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v40.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v39,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v39.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v38,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v38.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63564:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63564
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63564;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,2336
	ctx.r9.s64 = ctx.r11.s64 + 2336;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63588:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63588
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63588;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,2576
	ctx.r9.s64 = ctx.r11.s64 + 2576;
	// vpermwi128 v37,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v37.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v36,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v36.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v35,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v35.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v34,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v34.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v37,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v37.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v36,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v36.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v35,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v35.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v34,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v34.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A635E0:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a635e0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A635E0;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,2512
	ctx.r9.s64 = ctx.r11.s64 + 2512;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63604:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63604
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63604;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,2752
	ctx.r9.s64 = ctx.r11.s64 + 2752;
	// vpermwi128 v33,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v33.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v32,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v32.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v12,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v11,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v33,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v33.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v32,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v32.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v12,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A6365C:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a6365c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A6365C;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,2688
	ctx.r9.s64 = ctx.r11.s64 + 2688;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63680:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63680
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63680;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,2928
	ctx.r9.s64 = ctx.r11.s64 + 2928;
	// vpermwi128 v10,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v9,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v8,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v7,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v9,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v8,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v7,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A636D8:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a636d8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A636D8;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,2864
	ctx.r9.s64 = ctx.r11.s64 + 2864;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A636FC:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a636fc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A636FC;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3104
	ctx.r9.s64 = ctx.r11.s64 + 3104;
	// vpermwi128 v6,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v5,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v4,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v3,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v6,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v5,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v4,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v3,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63754:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63754
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63754;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3040
	ctx.r9.s64 = ctx.r11.s64 + 3040;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63778:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63778
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63778;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3280
	ctx.r9.s64 = ctx.r11.s64 + 3280;
	// vpermwi128 v2,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v1,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v31,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v30,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v30.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v2,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v2.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v1,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v31,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v30,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A637D0:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a637d0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A637D0;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3216
	ctx.r9.s64 = ctx.r11.s64 + 3216;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A637F4:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a637f4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A637F4;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3456
	ctx.r9.s64 = ctx.r11.s64 + 3456;
	// vpermwi128 v29,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v29.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v28,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v28.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v27,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v27.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v26,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v26.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v29,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v28,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v28.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v27,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v27.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v26,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v26.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A6384C:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a6384c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A6384C;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3392
	ctx.r9.s64 = ctx.r11.s64 + 3392;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63870:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63870
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63870;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3632
	ctx.r9.s64 = ctx.r11.s64 + 3632;
	// vpermwi128 v25,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v25.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v24,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v24.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v23,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v23.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v22,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v22.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v25,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v24,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v24.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v23,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v23.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v22,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v22.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A638C8:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a638c8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A638C8;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3568
	ctx.r9.s64 = ctx.r11.s64 + 3568;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A638EC:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a638ec
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A638EC;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3808
	ctx.r9.s64 = ctx.r11.s64 + 3808;
	// vpermwi128 v21,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v21.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v20,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v20.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v19,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v19.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v18,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v18.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v21,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v21.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v20,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v20.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v19,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v19.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v18,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v18.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63944:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63944
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63944;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3744
	ctx.r9.s64 = ctx.r11.s64 + 3744;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63968:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63968
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63968;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3984
	ctx.r9.s64 = ctx.r11.s64 + 3984;
	// vpermwi128 v17,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v17.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v16,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v16.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v15,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v15.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v14,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v14.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx v17,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v17.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx v16,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v16.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx v15,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v15.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx v14,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v14.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A639C0:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a639c0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A639C0;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,3920
	ctx.r9.s64 = ctx.r11.s64 + 3920;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A639E4:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a639e4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A639E4;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,4160
	ctx.r9.s64 = ctx.r11.s64 + 4160;
	// vpermwi128 v63,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v62,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v62.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v61,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v61.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v60,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v60.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v63,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v62,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v61,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v60,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63A3C:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63a3c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63A3C;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,4096
	ctx.r9.s64 = ctx.r11.s64 + 4096;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63A60:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63a60
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63A60;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,4336
	ctx.r9.s64 = ctx.r11.s64 + 4336;
	// vpermwi128 v59,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v59.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v58,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v58.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v57,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v57.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v56,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v56.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v59,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v58,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v58.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v57,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v57.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v56,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v56.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63AB8:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63ab8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63AB8;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,4272
	ctx.r9.s64 = ctx.r11.s64 + 4272;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63ADC:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63adc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63ADC;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,4512
	ctx.r9.s64 = ctx.r11.s64 + 4512;
	// vpermwi128 v55,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v55.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v54,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v54.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v53,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v53.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v52,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v52.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v55,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v55.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v54,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v54.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v53,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v53.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v52,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v52.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63B34:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63b34
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63B34;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,4448
	ctx.r9.s64 = ctx.r11.s64 + 4448;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63B58:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63b58
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63B58;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,4688
	ctx.r9.s64 = ctx.r11.s64 + 4688;
	// vpermwi128 v51,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v51.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v50,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v50.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v49,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v49.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v48,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v48.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v51,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v51.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v50,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v50.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v49,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v49.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v48,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v48.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63BB0:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63bb0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63BB0;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,4624
	ctx.r9.s64 = ctx.r11.s64 + 4624;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63BD4:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63bd4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63BD4;
	// vupkd3d128 v13,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,4864
	ctx.r9.s64 = ctx.r11.s64 + 4864;
	// vpermwi128 v47,v13,234
	simde_mm_store_si128((simde__m128i*)ctx.v47.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x15));
	// vpermwi128 v46,v13,186
	simde_mm_store_si128((simde__m128i*)ctx.v46.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x45));
	// vpermwi128 v45,v13,174
	simde_mm_store_si128((simde__m128i*)ctx.v45.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x51));
	// vpermwi128 v44,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v44.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// stvx128 v47,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v47.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v46,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v46.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v45,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v45.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v44,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v44.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63C2C:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63c2c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63C2C;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,4800
	ctx.r9.s64 = ctx.r11.s64 + 4800;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63C50:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63c50
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63C50;
	// vupkd3d128 v0,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r9,r11,5040
	ctx.r9.s64 = ctx.r11.s64 + 5040;
	// vpermwi128 v43,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v43.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v42,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v42.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v41,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v41.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// vpermwi128 v40,v0,171
	simde_mm_store_si128((simde__m128i*)ctx.v40.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x54));
	// stvx128 v43,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v43.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// stvx128 v42,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v42.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// stvx128 v41,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v41.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-16
	ctx.r4.s64 = ctx.r1.s64 + -16;
	// stvx128 v40,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v40.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82A63CA8:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82a63ca8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63CA8;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// li r9,8
	ctx.r9.s64 = 8;
	// addi r11,r11,4976
	ctx.r11.s64 = ctx.r11.s64 + 4976;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82A63CCC:
	// ld r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r9,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r9.u64);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// bdnz 0x82a63ccc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A63CCC;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B28460) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r10,r1,92
	ctx.r10.s64 = ctx.r1.s64 + 92;
	// addi r9,r1,84
	ctx.r9.s64 = ctx.r1.s64 + 84;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// addi r4,r1,88
	ctx.r4.s64 = ctx.r1.s64 + 88;
	// addi r31,r1,92
	ctx.r31.s64 = ctx.r1.s64 + 92;
	// lfs f13,21752(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21752);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f13,84(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lfs f0,21740(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21740);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,21748(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 21748);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r11,-17264
	ctx.r3.s64 = ctx.r11.s64 + -17264;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// lfs f0,21744(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 21744);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,-9360
	ctx.r11.s64 = ctx.r11.s64 + -9360;
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r9,-32234
	ctx.r9.s64 = -2112487424;
	// lvlx v8,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r10,3296
	ctx.r10.s64 = ctx.r10.s64 + 3296;
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r9,9444
	ctx.r9.s64 = ctx.r9.s64 + 9444;
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r9,64(r11)
	REX_STORE_U32(ctx.r11.u32 + 64, ctx.r9.u32);
	// bl 0x829ffb20
	ctx.lr = 0x82B28554;
	sub_829FFB20(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B2D858) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// li r6,1
	ctx.r6.s64 = 1;
	// addi r9,r11,-13232
	ctx.r9.s64 = ctx.r11.s64 + -13232;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// li r4,6
	ctx.r4.s64 = 6;
	// lfs f1,-23180(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -23180);
	ctx.f1.f64 = f64(temp.f32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r8,r11,-13904
	ctx.r8.s64 = ctx.r11.s64 + -13904;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// addi r7,r11,6284
	ctx.r7.s64 = ctx.r11.s64 + 6284;
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r5,r11,-13200
	ctx.r5.s64 = ctx.r11.s64 + -13200;
	// lis r11,-31916
	ctx.r11.s64 = -2091646976;
	// addi r3,r11,-8432
	ctx.r3.s64 = ctx.r11.s64 + -8432;
	// bl 0x825d21f8
	ctx.lr = 0x82B2D8A0;
	sub_825D21F8(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-15296
	ctx.r3.s64 = ctx.r11.s64 + -15296;
	// bl 0x829ffb20
	ctx.lr = 0x82B2D8AC;
	sub_829FFB20(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B2E7C8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// li r6,1
	ctx.r6.s64 = 1;
	// addi r9,r11,-13232
	ctx.r9.s64 = ctx.r11.s64 + -13232;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// li r4,42
	ctx.r4.s64 = 42;
	// lfs f1,-23180(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -23180);
	ctx.f1.f64 = f64(temp.f32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r8,r11,-13904
	ctx.r8.s64 = ctx.r11.s64 + -13904;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// addi r7,r11,6796
	ctx.r7.s64 = ctx.r11.s64 + 6796;
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r5,r11,-10160
	ctx.r5.s64 = ctx.r11.s64 + -10160;
	// lis r11,-31916
	ctx.r11.s64 = -2091646976;
	// addi r3,r11,-30848
	ctx.r3.s64 = ctx.r11.s64 + -30848;
	// bl 0x825d21f8
	ctx.lr = 0x82B2E810;
	sub_825D21F8(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-14384
	ctx.r3.s64 = ctx.r11.s64 + -14384;
	// bl 0x829ffb20
	ctx.lr = 0x82B2E81C;
	sub_829FFB20(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B30508) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// li r6,1
	ctx.r6.s64 = 1;
	// addi r9,r11,-13232
	ctx.r9.s64 = ctx.r11.s64 + -13232;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// li r4,196
	ctx.r4.s64 = 196;
	// lfs f1,-23180(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -23180);
	ctx.f1.f64 = f64(temp.f32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r8,r11,-13904
	ctx.r8.s64 = ctx.r11.s64 + -13904;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// addi r7,r11,6588
	ctx.r7.s64 = ctx.r11.s64 + 6588;
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r5,r11,-4400
	ctx.r5.s64 = ctx.r11.s64 + -4400;
	// lis r11,-31917
	ctx.r11.s64 = -2091712512;
	// addi r3,r11,25696
	ctx.r3.s64 = ctx.r11.s64 + 25696;
	// bl 0x825d21f8
	ctx.lr = 0x82B30550;
	sub_825D21F8(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-12656
	ctx.r3.s64 = ctx.r11.s64 + -12656;
	// bl 0x829ffb20
	ctx.lr = 0x82B3055C;
	sub_829FFB20(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B35810) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82B35818;
	__savegprlr_29(ctx, base);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r10,r1,-52
	ctx.r10.s64 = ctx.r1.s64 + -52;
	// addi r9,r1,-60
	ctx.r9.s64 = ctx.r1.s64 + -60;
	// addi r8,r1,-64
	ctx.r8.s64 = ctx.r1.s64 + -64;
	// addi r7,r1,-56
	ctx.r7.s64 = ctx.r1.s64 + -56;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// stfs f0,-56(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// addi r6,r1,-64
	ctx.r6.s64 = ctx.r1.s64 + -64;
	// stfs f0,-64(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// addi r11,r11,7008
	ctx.r11.s64 = ctx.r11.s64 + 7008;
	// stfs f0,-60(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// addi r5,r1,-60
	ctx.r5.s64 = ctx.r1.s64 + -60;
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// addi r4,r1,-56
	ctx.r4.s64 = ctx.r1.s64 + -56;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-52
	ctx.r3.s64 = ctx.r1.s64 + -52;
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-60
	ctx.r9.s64 = ctx.r1.s64 + -60;
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-52
	ctx.r7.s64 = ctx.r1.s64 + -52;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// stfs f0,-56(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// stfs f0,-60(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// addi r8,r1,-56
	ctx.r8.s64 = ctx.r1.s64 + -56;
	// stfs f0,-64(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// addi r31,r1,-60
	ctx.r31.s64 = ctx.r1.s64 + -60;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r30,r1,-56
	ctx.r30.s64 = ctx.r1.s64 + -56;
	// addi r29,r1,-52
	ctx.r29.s64 = ctx.r1.s64 + -52;
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-64
	ctx.r6.s64 = ctx.r1.s64 + -64;
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// stfs f0,-56(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// stfs f0,-60(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// stfs f0,-64(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,64
	ctx.r12.s64 = 64;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-64(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// stfs f0,-56(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// stfs f0,-60(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,112
	ctx.r12.s64 = 112;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r29
	temp.u32 = ctx.r29.u32;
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
	// li r12,144
	ctx.r12.s64 = 144;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82B3DC48) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// addi r9,r1,-28
	ctx.r9.s64 = ctx.r1.s64 + -28;
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// addi r7,r1,-24
	ctx.r7.s64 = ctx.r1.s64 + -24;
	// lfs f0,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r6,r1,-32
	ctx.r6.s64 = ctx.r1.s64 + -32;
	// addi r5,r1,-28
	ctx.r5.s64 = ctx.r1.s64 + -28;
	// addi r4,r1,-24
	ctx.r4.s64 = ctx.r1.s64 + -24;
	// addi r3,r1,-20
	ctx.r3.s64 = ctx.r1.s64 + -20;
	// lfs f13,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f13,-14688(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14688);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-28(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lfs f13,23536(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23536);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-20(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lfs f0,23796(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23796);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r10,r11,-32512
	ctx.r10.s64 = ctx.r11.s64 + -32512;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,24028(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24028);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lfs f0,23792(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23792);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,-23408
	ctx.r11.s64 = ctx.r11.s64 + -23408;
	// lvlx v8,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// li r12,256
	ctx.r12.s64 = 256;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,272
	ctx.r12.s64 = 272;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r10,288(r11)
	REX_STORE_U32(ctx.r11.u32 + 288, ctx.r10.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B42A08) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// addi r9,r1,-28
	ctx.r9.s64 = ctx.r1.s64 + -28;
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// addi r7,r1,-24
	ctx.r7.s64 = ctx.r1.s64 + -24;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r6,r1,-32
	ctx.r6.s64 = ctx.r1.s64 + -32;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r5,r1,-28
	ctx.r5.s64 = ctx.r1.s64 + -28;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// addi r4,r1,-24
	ctx.r4.s64 = ctx.r1.s64 + -24;
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// addi r3,r1,-20
	ctx.r3.s64 = ctx.r1.s64 + -20;
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lfs f0,23644(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23644);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r10,r11,4752
	ctx.r10.s64 = ctx.r11.s64 + 4752;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,23640(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23640);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lfs f0,23636(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23636);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,9296
	ctx.r11.s64 = ctx.r11.s64 + 9296;
	// lvlx v8,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// li r12,256
	ctx.r12.s64 = 256;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,272
	ctx.r12.s64 = 272;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r10,288(r11)
	REX_STORE_U32(ctx.r11.u32 + 288, ctx.r10.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B471D8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82B471E0;
	__savegprlr_28(ctx, base);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// addi r9,r1,-76
	ctx.r9.s64 = ctx.r1.s64 + -76;
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// lfs f13,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r6,r1,-80
	ctx.r6.s64 = ctx.r1.s64 + -80;
	// addi r5,r1,-76
	ctx.r5.s64 = ctx.r1.s64 + -76;
	// addi r4,r1,-72
	ctx.r4.s64 = ctx.r1.s64 + -72;
	// addi r3,r1,-68
	ctx.r3.s64 = ctx.r1.s64 + -68;
	// lfs f0,24304(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24304);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// lfs f0,24300(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24300);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,-31536
	ctx.r11.s64 = ctx.r11.s64 + -31536;
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f12,20500(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 20500);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lfs f11,24296(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24296);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-80
	ctx.r6.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f10,24292(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24292);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f10,-80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,64
	ctx.r12.s64 = 64;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f13,24288(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24288);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// li r12,80
	ctx.r12.s64 = 80;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,112
	ctx.r12.s64 = 112;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,128
	ctx.r12.s64 = 128;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82B5A398) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32023
	ctx.r10.s64 = -2098659328;
	// addi r11,r11,-16496
	ctx.r11.s64 = ctx.r11.s64 + -16496;
	// stw r11,-5200(r10)
	REX_STORE_U32(ctx.r10.u32 + -5200, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5A578) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31931
	ctx.r10.s64 = -2092630016;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,-8656(r10)
	REX_STORE_U32(ctx.r10.u32 + -8656, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5A878) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31932
	ctx.r10.s64 = -2092695552;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,27936(r10)
	REX_STORE_U32(ctx.r10.u32 + 27936, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5AC98) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5AD28) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// lis r9,-32214
	ctx.r9.s64 = -2111176704;
	// addi r11,r11,240
	ctx.r11.s64 = ctx.r11.s64 + 240;
	// lis r8,-32214
	ctx.r8.s64 = -2111176704;
	// lis r7,-32214
	ctx.r7.s64 = -2111176704;
	// li r10,23
	ctx.r10.s64 = 23;
	// addi r11,r11,3088
	ctx.r11.s64 = ctx.r11.s64 + 3088;
	// addi r9,r9,-18608
	ctx.r9.s64 = ctx.r9.s64 + -18608;
	// addi r8,r8,-18512
	ctx.r8.s64 = ctx.r8.s64 + -18512;
	// addi r7,r7,-3128
	ctx.r7.s64 = ctx.r7.s64 + -3128;
loc_82B5AD50:
	// addi r11,r11,-128
	ctx.r11.s64 = ctx.r11.s64 + -128;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// stw r7,-16(r11)
	REX_STORE_U32(ctx.r11.u32 + -16, ctx.r7.u32);
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// bge cr6,0x82b5ad50
	if (!ctx.cr6.lt) goto loc_82B5AD50;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5BC90) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-9360(r10)
	REX_STORE_U32(ctx.r10.u32 + -9360, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5C0B0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-5840(r10)
	REX_STORE_U32(ctx.r10.u32 + -5840, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5C518) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31917
	ctx.r10.s64 = -2091712512;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,31488(r10)
	REX_STORE_U32(ctx.r10.u32 + 31488, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5C998) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,-30368(r10)
	REX_STORE_U32(ctx.r10.u32 + -30368, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5CE60) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,-19088(r10)
	REX_STORE_U32(ctx.r10.u32 + -19088, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5D358) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,4352(r10)
	REX_STORE_U32(ctx.r10.u32 + 4352, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5D878) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32011
	ctx.r10.s64 = -2097872896;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,976(r10)
	REX_STORE_U32(ctx.r10.u32 + 976, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5DCD0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r31,r11,-10456
	ctx.r31.s64 = ctx.r11.s64 + -10456;
	// addi r3,r31,8
	ctx.r3.s64 = ctx.r31.s64 + 8;
	// bl 0x82738d58
	ctx.lr = 0x82B5DCF0;
	sub_82738D58(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82738cd0
	ctx.lr = 0x82B5DCF8;
	sub_82738CD0(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

