#include "dead_or_alive_4_funcs.117.h"

DEFINE_REX_FUNC(sub_82302188) {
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
	// bl 0x82302478
	ctx.lr = 0x82302198;
	sub_82302478(ctx, base);
	// lbz r11,7(r3)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + 7);
	// rotlwi r10,r11,1
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 1);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lwz r11,-14088(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -14088);
	// add r8,r10,r11
	ctx.r8.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lhz r10,0(r8)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r8.u32 + 0);
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// bne cr6,0x82302208
	if (!ctx.cr6.eq) goto loc_82302208;
	// lbz r10,7(r3)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + 7);
	// rotlwi r8,r10,1
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r10.u32, 1);
	// addi r9,r10,1
	ctx.r9.s64 = ctx.r10.s64 + 1;
	// add r8,r10,r8
	ctx.r8.u64 = ctx.r10.u64 + ctx.r8.u64;
	// clrlwi r9,r9,28
	ctx.r9.u64 = ctx.r9.u32 & 0xF;
	// rlwinm r10,r8,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 1) & 0xFFFFFFFE;
	// add r7,r10,r11
	ctx.r7.u64 = ctx.r10.u64 + ctx.r11.u64;
	// rlwinm r10,r9,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// add r5,r9,r10
	ctx.r5.u64 = ctx.r9.u64 + ctx.r10.u64;
	// rlwinm r10,r5,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 1) & 0xFFFFFFFE;
	// lhz r6,4(r7)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r7.u32 + 4);
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lhz r3,4(r4)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r4.u32 + 4);
	// or r3,r3,r6
	ctx.r3.u64 = ctx.r3.u64 | ctx.r6.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_82302208:
	// lbz r10,8(r3)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + 8);
	// rotlwi r9,r10,1
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r10.u32, 1);
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// add r9,r10,r11
	ctx.r9.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lhz r7,0(r9)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r9.u32 + 0);
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// bne cr6,0x82302244
	if (!ctx.cr6.eq) goto loc_82302244;
	// lhz r6,4(r9)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r9.u32 + 4);
	// lhz r5,4(r8)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r8.u32 + 4);
	// or r3,r6,r5
	ctx.r3.u64 = ctx.r6.u64 | ctx.r5.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_82302244:
	// lbz r10,7(r3)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + 7);
	// lhz r4,2(r9)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r9.u32 + 2);
	// rotlwi r9,r10,1
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r10.u32, 1);
	// add r3,r10,r9
	ctx.r3.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r10,r3,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 1) & 0xFFFFFFFE;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lhz r11,2(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + 2);
	// xor r10,r4,r11
	ctx.r10.u64 = ctx.r4.u64 ^ ctx.r11.u64;
	// and r9,r10,r11
	ctx.r9.u64 = ctx.r10.u64 & ctx.r11.u64;
	// clrlwi r3,r9,16
	ctx.r3.u64 = ctx.r9.u32 & 0xFFFF;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8230C340) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x8230C348;
	__savegprlr_26(ctx, base);
	// stwu r1,-672(r1)
	ea = -672 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// rlwinm r10,r5,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,2284
	ctx.r11.s64 = ctx.r11.s64 + 2284;
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// mr r26,r4
	ctx.r26.u64 = ctx.r4.u64;
	// mr r29,r6
	ctx.r29.u64 = ctx.r6.u64;
	// lwzx r31,r10,r11
	ctx.r31.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// bl 0x82b5dfdc
	ctx.lr = 0x8230C36C;
	__imp__XGetLanguage(ctx, base);
	// cmplwi cr6,r3,9
	ctx.cr6.Compare<u32>(ctx.r3.u32, 9, ctx.xer);
	// bne cr6,0x8230c378
	if (!ctx.cr6.eq) goto loc_8230C378;
	// li r3,1
	ctx.r3.s64 = 1;
loc_8230C378:
	// addi r30,r3,-1
	ctx.r30.s64 = ctx.r3.s64 + -1;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// beq cr6,0x8230c3e0
	if (ctx.cr6.eq) goto loc_8230C3E0;
	// addi r7,r30,8
	ctx.r7.s64 = ctx.r30.s64 + 8;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// rlwinm r6,r7,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// addi r28,r1,96
	ctx.r28.s64 = ctx.r1.s64 + 96;
	// lwzx r4,r6,r31
	ctx.r4.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r31.u32);
	// bl 0x8278fb80
	ctx.lr = 0x8230C3A0;
	sub_8278FB80(ctx, base);
loc_8230C3A0:
	// addi r5,r30,16
	ctx.r5.s64 = ctx.r30.s64 + 16;
	// rlwinm r11,r30,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r10,r5,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// li r7,1
	ctx.r7.s64 = 1;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// lwzx r5,r10,r31
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r31.u32);
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// stw r5,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r5.u32);
	// lwz r10,96(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 96);
	// lwzx r5,r11,r31
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	// bl 0x8230c1e8
	ctx.lr = 0x8230C3D8;
	sub_8230C1E8(ctx, base);
	// addi r1,r1,672
	ctx.r1.s64 = ctx.r1.s64 + 672;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
loc_8230C3E0:
	// addi r9,r30,8
	ctx.r9.s64 = ctx.r30.s64 + 8;
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r28,r8,r31
	ctx.r28.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r31.u32);
	// b 0x8230c3a0
	goto loc_8230C3A0;
}

DEFINE_REX_FUNC(sub_8231C2E0) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8231C348) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8231C350;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// li r3,-1
	ctx.r3.s64 = -1;
	// addi r31,r11,-12016
	ctx.r31.s64 = ctx.r11.s64 + -12016;
	// li r30,0
	ctx.r30.s64 = 0;
	// addi r11,r31,3836
	ctx.r11.s64 = ctx.r31.s64 + 3836;
loc_8231C368:
	// lbz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8231c38c
	if (ctx.cr6.eq) goto loc_8231C38C;
	// addi r11,r11,4336
	ctx.r11.s64 = ctx.r11.s64 + 4336;
	// addi r9,r31,25516
	ctx.r9.s64 = ctx.r31.s64 + 25516;
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmpw cr6,r11,r9
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x8231c368
	if (ctx.cr6.lt) goto loc_8231C368;
	// b 0x8231c3ac
	goto loc_8231C3AC;
loc_8231C38C:
	// mulli r11,r30,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(4336));
	// add r29,r11,r31
	ctx.r29.u64 = ctx.r11.u64 + ctx.r31.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8231bc00
	ctx.lr = 0x8231C3A0;
	sub_8231BC00(ctx, base);
	// li r8,1
	ctx.r8.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stb r8,3836(r29)
	REX_STORE_U8(ctx.r29.u32 + 3836, ctx.r8.u8);
loc_8231C3AC:
	// lis r7,0
	ctx.r7.s64 = 0;
	// ori r6,r7,56925
	ctx.r6.u64 = ctx.r7.u64 | 56925;
	// lbzx r11,r31,r6
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + ctx.r6.u32);
	// cmplwi cr6,r11,255
	ctx.cr6.Compare<u32>(ctx.r11.u32, 255, ctx.xer);
	// bne cr6,0x8231c3cc
	if (!ctx.cr6.eq) goto loc_8231C3CC;
	// lis r4,0
	ctx.r4.s64 = 0;
	// ori r10,r4,56925
	ctx.r10.u64 = ctx.r4.u64 | 56925;
	// stbx r3,r31,r10
	REX_STORE_U8(ctx.r31.u32 + ctx.r10.u32, ctx.r3.u8);
loc_8231C3CC:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82325F80) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x82325F88;
	__savegprlr_24(ctx, base);
	// stfd f29,-96(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -96, ctx.f29.u64);
	// stfd f30,-88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -88, ctx.f30.u64);
	// stfd f31,-80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -80, ctx.f31.u64);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r25,1
	ctx.r25.s64 = 1;
	// addi r27,r31,112
	ctx.r27.s64 = ctx.r31.s64 + 112;
	// li r28,0
	ctx.r28.s64 = 0;
	// mr r24,r25
	ctx.r24.u64 = ctx.r25.u64;
	// lbz r10,3864(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 3864);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82325fbc
	if (ctx.cr6.eq) goto loc_82325FBC;
	// mr r24,r28
	ctx.r24.u64 = ctx.r28.u64;
loc_82325FBC:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r9,3843(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 3843);
	// stb r28,3846(r31)
	REX_STORE_U8(ctx.r31.u32 + 3846, ctx.r28.u8);
	// lis r26,-32003
	ctx.r26.s64 = -2097348608;
	// addi r29,r11,15168
	ctx.r29.s64 = ctx.r11.s64 + 15168;
	// mulli r11,r10,156
	ctx.r11.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(156));
	// add r30,r11,r29
	ctx.r30.u64 = ctx.r11.u64 + ctx.r29.u64;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// lfs f29,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f29.f64 = f64(temp.f32);
	// beq cr6,0x82326080
	if (ctx.cr6.eq) goto loc_82326080;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8231c1c0
	ctx.lr = 0x82325FF0;
	sub_8231C1C0(ctx, base);
	// stb r25,3838(r31)
	REX_STORE_U8(ctx.r31.u32 + 3838, ctx.r25.u8);
	// stb r25,3837(r31)
	REX_STORE_U8(ctx.r31.u32 + 3837, ctx.r25.u8);
	// stb r28,3845(r31)
	REX_STORE_U8(ctx.r31.u32 + 3845, ctx.r28.u8);
	// stb r28,3628(r31)
	REX_STORE_U8(ctx.r31.u32 + 3628, ctx.r28.u8);
	// stb r25,3630(r31)
	REX_STORE_U8(ctx.r31.u32 + 3630, ctx.r25.u8);
	// lfs f2,4(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x829ffda8
	ctx.lr = 0x82326010;
	sub_829FFDA8(ctx, base);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lbz r11,-13998(r26)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r26.u32 + -13998);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// lfs f0,-14576(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14576);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,44(r27)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r27.u32 + 44, temp.u32);
	// frsp f0,f1
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// beq cr6,0x8232606c
	if (ctx.cr6.eq) goto loc_8232606C;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// cmpwi cr6,r24,0
	ctx.cr6.Compare<i32>(ctx.r24.s32, 0, ctx.xer);
	// li r9,5461
	ctx.r9.s64 = 5461;
	// lfs f13,-14120(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14120);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// fctiwz f13,f0
	ctx.f13.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f13,0,r7
	REX_STORE_U32(ctx.r7.u32, ctx.f13.u32);
	// lwz r6,80(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// subfic r10,r6,-32768
	ctx.xer.ca = ctx.r6.u32 <= 4294934528;
	ctx.r10.u64 = static_cast<u64>(-32768) - ctx.r6.u64;
	// stw r10,2388(r31)
	REX_STORE_U32(ctx.r31.u32 + 2388, ctx.r10.u32);
	// bne cr6,0x82326060
	if (!ctx.cr6.eq) goto loc_82326060;
	// li r9,-5461
	ctx.r9.s64 = -5461;
loc_82326060:
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// addi r5,r10,16384
	ctx.r5.s64 = ctx.r10.s64 + 16384;
	// stw r5,2388(r31)
	REX_STORE_U32(ctx.r31.u32 + 2388, ctx.r5.u32);
loc_8232606C:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f29,52(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// lfs f0,-14168(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14168);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,48(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// b 0x82326084
	goto loc_82326084;
loc_82326080:
	// lbz r11,-13998(r26)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r26.u32 + -13998);
loc_82326084:
	// lwz r4,2392(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 2392);
	// lfs f0,160(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 160);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,4(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// bne cr6,0x82326228
	if (!ctx.cr6.eq) goto loc_82326228;
	// fadds f12,f0,f13
	ctx.f12.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// cmplwi cr6,r3,4
	ctx.cr6.Compare<u32>(ctx.r3.u32, 4, ctx.xer);
	// lfs f0,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmuls f11,f12,f0
	ctx.f11.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// stfs f11,16(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lfs f13,168(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 168);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,12(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 12);
	ctx.f12.f64 = f64(temp.f32);
	// fadds f10,f13,f12
	ctx.f10.f64 = f64(f32(ctx.f13.f64 + ctx.f12.f64));
	// fmuls f9,f10,f0
	ctx.f9.f64 = f64(f32(ctx.f10.f64 * ctx.f0.f64));
	// stfs f9,24(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// lfs f8,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f8.f64 = f64(temp.f32);
	// lfs f0,-8608(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8608);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f7,f8,f0
	ctx.f7.f64 = f64(f32(ctx.f8.f64 + ctx.f0.f64));
	// stfs f7,20(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// beq cr6,0x823260fc
	if (ctx.cr6.eq) goto loc_823260FC;
	// cmpwi cr6,r24,0
	ctx.cr6.Compare<i32>(ctx.r24.s32, 0, ctx.xer);
	// li r10,-72
	ctx.r10.s64 = -72;
	// bne cr6,0x823260f0
	if (!ctx.cr6.eq) goto loc_823260F0;
	// li r10,72
	ctx.r10.s64 = 72;
loc_823260F0:
	// lwz r11,2388(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2388);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r11,2388(r31)
	REX_STORE_U32(ctx.r31.u32 + 2388, ctx.r11.u32);
loc_823260FC:
	// lfs f6,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f5,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f5.f64 = f64(temp.f32);
	// stfs f6,0(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// stfs f5,8(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// lwz r11,2388(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2388);
	// extsw r10,r11
	ctx.r10.s64 = ctx.r11.s32;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfs f31,-14124(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14124);
	ctx.f31.f64 = f64(temp.f32);
	// lfd f4,80(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// frsp f2,f3
	ctx.f2.f64 = f64(f32(ctx.f3.f64));
	// fmuls f1,f2,f31
	ctx.f1.f64 = f64(f32(ctx.f2.f64 * ctx.f31.f64));
	// bl 0x82a00130
	ctx.lr = 0x82326134;
	sub_82A00130(ctx, base);
	// lwz r11,2388(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2388);
	// frsp f1,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = f64(f32(ctx.f1.f64));
	// lfs f0,44(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 44);
	ctx.f0.f64 = f64(temp.f32);
	// extsw r9,r11
	ctx.r9.s64 = ctx.r11.s32;
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// fmuls f30,f1,f0
	ctx.f30.f64 = f64(f32(ctx.f1.f64 * ctx.f0.f64));
	// lfd f13,80(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f12,f13
	ctx.f12.f64 = f64(ctx.f13.s64);
	// frsp f11,f12
	ctx.f11.f64 = f64(f32(ctx.f12.f64));
	// fmuls f1,f11,f31
	ctx.f1.f64 = f64(f32(ctx.f11.f64 * ctx.f31.f64));
	// bl 0x82a00208
	ctx.lr = 0x82326160;
	sub_82A00208(ctx, base);
	// frsp f6,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = f64(f32(ctx.f1.f64));
	// lfs f10,44(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 44);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lfs f9,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f8,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f8.f64 = f64(temp.f32);
	// fadds f7,f9,f30
	ctx.f7.f64 = f64(f32(ctx.f9.f64 + ctx.f30.f64));
	// addi r29,r11,25856
	ctx.r29.s64 = ctx.r11.s64 + 25856;
	// stfs f7,0(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lfs f31,1116(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1116);
	ctx.f31.f64 = f64(temp.f32);
	// fmuls f0,f6,f10
	ctx.f0.f64 = f64(f32(ctx.f6.f64 * ctx.f10.f64));
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// fadds f5,f8,f0
	ctx.f5.f64 = f64(f32(ctx.f8.f64 + ctx.f0.f64));
	// stfs f5,8(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lfs f2,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// lwz r8,44(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x823261B4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lfs f4,8(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f4.f64 = f64(temp.f32);
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// lfs f0,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f30,f4,f1
	ctx.f30.f64 = f64(f32(ctx.f4.f64 - ctx.f1.f64));
	// lfs f2,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f2.f64 = f64(temp.f32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// fmr f1,f0
	ctx.f1.f64 = ctx.f0.f64;
	// lwz r7,44(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x823261E0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// fmr f3,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f3.f64 = ctx.f31.f64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lfs f0,4788(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4788);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// fmadds f2,f30,f0,f1
	ctx.f2.f64 = f64(f32(std::fma(ctx.f30.f64, ctx.f0.f64, ctx.f1.f64)));
	// lfs f0,-21264(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -21264);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f1,f2,f0
	ctx.f1.f64 = f64(f32(ctx.f2.f64 + ctx.f0.f64));
	// stfs f1,4(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lfs f2,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// lwz r6,44(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x8232621C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f0,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// b 0x82326474
	goto loc_82326474;
loc_82326228:
	// fadds f11,f0,f13
	ctx.f11.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// clrlwi r5,r11,24
	ctx.r5.u64 = ctx.r11.u32 & 0xFF;
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// cmplwi cr6,r5,4
	ctx.cr6.Compare<u32>(ctx.r5.u32, 4, ctx.xer);
	// lfs f0,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// addi r11,r11,-25104
	ctx.r11.s64 = ctx.r11.s64 + -25104;
	// fmuls f10,f11,f0
	ctx.f10.f64 = f64(f32(ctx.f11.f64 * ctx.f0.f64));
	// stfs f10,16(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lfs f13,168(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 168);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,12(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 12);
	ctx.f12.f64 = f64(temp.f32);
	// fadds f9,f13,f12
	ctx.f9.f64 = f64(f32(ctx.f13.f64 + ctx.f12.f64));
	// lfs f13,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fmr f8,f10
	ctx.f8.f64 = ctx.f10.f64;
	// fmuls f6,f9,f0
	ctx.f6.f64 = f64(f32(ctx.f9.f64 * ctx.f0.f64));
	// stfs f6,24(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// lfs f5,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f0,-8608(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -8608);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f4,f5,f0
	ctx.f4.f64 = f64(f32(ctx.f5.f64 + ctx.f0.f64));
	// lfs f0,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f4,20(r31)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// fadds f7,f8,f13
	ctx.f7.f64 = f64(f32(ctx.f8.f64 + ctx.f13.f64));
	// stfs f7,16(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// fmr f2,f6
	ctx.f2.f64 = ctx.f6.f64;
	// fmr f3,f4
	ctx.f3.f64 = ctx.f4.f64;
	// fadds f1,f3,f0
	ctx.f1.f64 = f64(f32(ctx.f3.f64 + ctx.f0.f64));
	// lfs f0,8(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f0,f2,f0
	ctx.f0.f64 = f64(f32(ctx.f2.f64 + ctx.f0.f64));
	// stfs f1,20(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// stfs f0,24(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// beq cr6,0x823262c4
	if (ctx.cr6.eq) goto loc_823262C4;
	// cmpwi cr6,r24,0
	ctx.cr6.Compare<i32>(ctx.r24.s32, 0, ctx.xer);
	// li r10,-72
	ctx.r10.s64 = -72;
	// bne cr6,0x823262b8
	if (!ctx.cr6.eq) goto loc_823262B8;
	// li r10,72
	ctx.r10.s64 = 72;
loc_823262B8:
	// lwz r11,2388(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2388);
	// add r4,r11,r10
	ctx.r4.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r4,2388(r31)
	REX_STORE_U32(ctx.r31.u32 + 2388, ctx.r4.u32);
loc_823262C4:
	// lfs f13,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f13,0(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// stfs f12,8(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// lwz r11,2388(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2388);
	// extsw r3,r11
	ctx.r3.s64 = ctx.r11.s32;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// lfs f31,-14124(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14124);
	ctx.f31.f64 = f64(temp.f32);
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// fmuls f1,f9,f31
	ctx.f1.f64 = f64(f32(ctx.f9.f64 * ctx.f31.f64));
	// bl 0x82a00130
	ctx.lr = 0x823262FC;
	sub_82A00130(ctx, base);
	// lwz r11,2388(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2388);
	// frsp f8,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f8.f64 = f64(f32(ctx.f1.f64));
	// lfs f7,44(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 44);
	ctx.f7.f64 = f64(temp.f32);
	// extsw r11,r11
	ctx.r11.s64 = ctx.r11.s32;
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// fmuls f30,f8,f7
	ctx.f30.f64 = f64(f32(ctx.f8.f64 * ctx.f7.f64));
	// lfd f6,80(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// frsp f4,f5
	ctx.f4.f64 = f64(f32(ctx.f5.f64));
	// fmuls f1,f4,f31
	ctx.f1.f64 = f64(f32(ctx.f4.f64 * ctx.f31.f64));
	// bl 0x82a00208
	ctx.lr = 0x82326328;
	sub_82A00208(ctx, base);
	// frsp f11,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f11.f64 = f64(f32(ctx.f1.f64));
	// lfs f0,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f2,44(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 44);
	ctx.f2.f64 = f64(temp.f32);
	// fadds f12,f0,f30
	ctx.f12.f64 = f64(f32(ctx.f0.f64 + ctx.f30.f64));
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lfs f13,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f12,0(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// addi r29,r11,25856
	ctx.r29.s64 = ctx.r11.s64 + 25856;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// fmuls f0,f11,f2
	ctx.f0.f64 = f64(f32(ctx.f11.f64 * ctx.f2.f64));
	// lfs f31,1116(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1116);
	ctx.f31.f64 = f64(temp.f32);
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// fadds f10,f13,f0
	ctx.f10.f64 = f64(f32(ctx.f13.f64 + ctx.f0.f64));
	// stfs f10,8(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lfs f2,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// lwz r10,44(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8232637C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lfs f9,8(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f9.f64 = f64(temp.f32);
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// lfs f0,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f30,f9,f1
	ctx.f30.f64 = f64(f32(ctx.f9.f64 - ctx.f1.f64));
	// lfs f2,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f2.f64 = f64(temp.f32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// fmr f1,f0
	ctx.f1.f64 = ctx.f0.f64;
	// lwz r9,44(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x823263A8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f8,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// lfs f7,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f7.f64 = f64(temp.f32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lfs f0,4788(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4788);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// fmadds f4,f30,f0,f1
	ctx.f4.f64 = f64(f32(std::fma(ctx.f30.f64, ctx.f0.f64, ctx.f1.f64)));
	// addi r11,r11,-25088
	ctx.r11.s64 = ctx.r11.s64 + -25088;
	// lfs f0,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f6,f8,f13
	ctx.f6.f64 = f64(f32(ctx.f8.f64 + ctx.f13.f64));
	// lfs f13,8(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// fadds f5,f7,f13
	ctx.f5.f64 = f64(f32(ctx.f7.f64 + ctx.f13.f64));
	// fadds f2,f4,f0
	ctx.f2.f64 = f64(f32(ctx.f4.f64 + ctx.f0.f64));
	// stfs f6,0(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// stfs f5,8(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// lfs f0,-21264(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -21264);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f1,f2,f0
	ctx.f1.f64 = f64(f32(ctx.f2.f64 + ctx.f0.f64));
	// stfs f1,4(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// lfs f2,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f2.f64 = f64(temp.f32);
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lfs f1,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// lwz r8,56(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x82326414;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi cr6,r3,15
	ctx.cr6.Compare<i32>(ctx.r3.s32, 15, ctx.xer);
	// blt cr6,0x8232644c
	if (ctx.cr6.lt) goto loc_8232644C;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lfs f2,12(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f2.f64 = f64(temp.f32);
	// li r9,0
	ctx.r9.s64 = 0;
	// lfs f1,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// addi r3,r11,25984
	ctx.r3.s64 = ctx.r11.s64 + 25984;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// addi r4,r1,92
	ctx.r4.s64 = ctx.r1.s64 + 92;
	// bl 0x82559c50
	ctx.lr = 0x82326440;
	sub_82559C50(ctx, base);
	// lfs f0,88(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f29
	ctx.cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x82326494
	if (!ctx.cr6.gt) goto loc_82326494;
loc_8232644C:
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lfs f2,12(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r7,44(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x8232646C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f0,29348(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29348);
	ctx.f0.f64 = f64(temp.f32);
loc_82326474:
	// fadds f12,f1,f0
	ctx.f12.f64 = f64(f32(ctx.f1.f64 + ctx.f0.f64));
	// lfs f13,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f13
	ctx.cr6.Compare(ctx.f12.f64, ctx.f13.f64);
	// ble cr6,0x82326494
	if (!ctx.cr6.gt) goto loc_82326494;
	// li r5,0
	ctx.r5.s64 = 0;
	// lbz r4,3840(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 3840);
	// lwz r3,3820(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// bl 0x8231d550
	ctx.lr = 0x82326494;
	sub_8231D550(ctx, base);
loc_82326494:
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f29,-96(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f29.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -96);
	// lfd f30,-88(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -88);
	// lfd f31,-80(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82371C58) {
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
	// stfd f31,-32(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -32, ctx.f31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82371b50
	ctx.lr = 0x82371C7C;
	sub_82371B50(ctx, base);
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// clrlwi r9,r30,24
	ctx.r9.u64 = ctx.r30.u32 & 0xFF;
	// addi r11,r11,-9240
	ctx.r11.s64 = ctx.r11.s64 + -9240;
	// mulli r10,r9,44
	ctx.r10.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(44));
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lbz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplwi cr6,r8,255
	ctx.cr6.Compare<u32>(ctx.r8.u32, 255, ctx.xer);
	// bne cr6,0x82371da0
	if (!ctx.cr6.eq) goto loc_82371DA0;
	// lbz r7,5(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 5);
	// cmplwi cr6,r7,255
	ctx.cr6.Compare<u32>(ctx.r7.u32, 255, ctx.xer);
	// beq cr6,0x82371da0
	if (ctx.cr6.eq) goto loc_82371DA0;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mulli r10,r30,352
	ctx.r10.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(352));
	// addi r11,r11,-6104
	ctx.r11.s64 = ctx.r11.s64 + -6104;
	// li r31,0
	ctx.r31.s64 = 0;
	// lis r9,-32232
	ctx.r9.s64 = -2112356352;
	// add r7,r10,r11
	ctx.r7.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r3,r7,20
	ctx.r3.s64 = ctx.r7.s64 + 20;
	// lfs f31,-11580(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// stw r31,8(r7)
	REX_STORE_U32(ctx.r7.u32 + 8, ctx.r31.u32);
	// stw r31,4(r7)
	REX_STORE_U32(ctx.r7.u32 + 4, ctx.r31.u32);
	// stw r31,12(r7)
	REX_STORE_U32(ctx.r7.u32 + 12, ctx.r31.u32);
	// stw r31,16(r7)
	REX_STORE_U32(ctx.r7.u32 + 16, ctx.r31.u32);
	// stfs f31,104(r7)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r7.u32 + 104, temp.u32);
	// stfs f31,108(r7)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r7.u32 + 108, temp.u32);
	// stw r31,116(r7)
	REX_STORE_U32(ctx.r7.u32 + 116, ctx.r31.u32);
	// stfs f31,112(r7)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r7.u32 + 112, temp.u32);
	// stw r31,120(r7)
	REX_STORE_U32(ctx.r7.u32 + 120, ctx.r31.u32);
	// stw r31,124(r7)
	REX_STORE_U32(ctx.r7.u32 + 124, ctx.r31.u32);
	// stw r31,128(r7)
	REX_STORE_U32(ctx.r7.u32 + 128, ctx.r31.u32);
	// stw r31,132(r7)
	REX_STORE_U32(ctx.r7.u32 + 132, ctx.r31.u32);
	// stb r31,159(r7)
	REX_STORE_U8(ctx.r7.u32 + 159, ctx.r31.u8);
	// stb r31,160(r7)
	REX_STORE_U8(ctx.r7.u32 + 160, ctx.r31.u8);
	// bl 0x82373d38
	ctx.lr = 0x82371D08;
	sub_82373D38(ctx, base);
	// addi r11,r7,176
	ctx.r11.s64 = ctx.r7.s64 + 176;
	// addi r3,r11,20
	ctx.r3.s64 = ctx.r11.s64 + 20;
	// stw r31,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r31.u32);
	// stw r31,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r31.u32);
	// stw r31,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r31.u32);
	// stw r31,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r31.u32);
	// stfs f31,104(r11)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 104, temp.u32);
	// stfs f31,108(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 108, temp.u32);
	// stw r31,116(r11)
	REX_STORE_U32(ctx.r11.u32 + 116, ctx.r31.u32);
	// stfs f31,112(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 112, temp.u32);
	// stw r31,120(r11)
	REX_STORE_U32(ctx.r11.u32 + 120, ctx.r31.u32);
	// stw r31,124(r11)
	REX_STORE_U32(ctx.r11.u32 + 124, ctx.r31.u32);
	// stw r31,128(r11)
	REX_STORE_U32(ctx.r11.u32 + 128, ctx.r31.u32);
	// stw r31,132(r11)
	REX_STORE_U32(ctx.r11.u32 + 132, ctx.r31.u32);
	// stb r31,159(r11)
	REX_STORE_U8(ctx.r11.u32 + 159, ctx.r31.u8);
	// stb r31,160(r11)
	REX_STORE_U8(ctx.r11.u32 + 160, ctx.r31.u8);
	// bl 0x82373d38
	ctx.lr = 0x82371D4C;
	sub_82373D38(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mulli r10,r30,580
	ctx.r10.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(580));
	// addi r11,r11,-17256
	ctx.r11.s64 = ctx.r11.s64 + -17256;
	// li r4,1
	ctx.r4.s64 = 1;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// bl 0x823740d0
	ctx.lr = 0x82371D64;
	sub_823740D0(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mulli r10,r30,116
	ctx.r10.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(116));
	// addi r11,r11,-6744
	ctx.r11.s64 = ctx.r11.s64 + -6744;
	// li r6,1
	ctx.r6.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stfs f31,84(r11)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 84, temp.u32);
	// stw r31,108(r11)
	REX_STORE_U32(ctx.r11.u32 + 108, ctx.r31.u32);
	// stfs f31,88(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 88, temp.u32);
	// stw r6,112(r11)
	REX_STORE_U32(ctx.r11.u32 + 112, ctx.r6.u32);
	// stfs f31,92(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 92, temp.u32);
	// stfs f31,96(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 96, temp.u32);
	// stfs f31,100(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 100, temp.u32);
	// stfs f31,104(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 104, temp.u32);
	// bl 0x8234a460
	ctx.lr = 0x82371DA0;
	sub_8234A460(ctx, base);
loc_82371DA0:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f31,-32(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -32);
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8237C580) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x8237C588;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// bl 0x82733980
	ctx.lr = 0x8237C598;
	sub_82733980(ctx, base);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// addi r4,r11,-14248
	ctx.r4.s64 = ctx.r11.s64 + -14248;
	// li r3,192
	ctx.r3.s64 = 192;
	// bl 0x82a01e40
	ctx.lr = 0x8237C5AC;
	sub_82A01E40(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r27,0
	ctx.r27.s64 = 0;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x8237c5d0
	if (!ctx.cr6.eq) goto loc_8237C5D0;
	// stw r27,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r27.u32);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r27,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r27.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_8237C5D0:
	// addi r3,r31,16
	ctx.r3.s64 = ctx.r31.s64 + 16;
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x8237c5ec
	if (ctx.cr6.eq) goto loc_8237C5EC;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x827449e8
	ctx.lr = 0x8237C5E4;
	sub_827449E8(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// b 0x8237c5f0
	goto loc_8237C5F0;
loc_8237C5EC:
	// mr r11,r27
	ctx.r11.u64 = ctx.r27.u64;
loc_8237C5F0:
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r27,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r27.u32);
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// stw r31,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r31.u32);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// stw r31,4(r29)
	REX_STORE_U32(ctx.r29.u32 + 4, ctx.r31.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8237DE40) {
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
	// bl 0x8237e3e8
	ctx.lr = 0x8237DE50;
	sub_8237E3E8(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// li r9,-1
	ctx.r9.s64 = -1;
	// addi r11,r11,27436
	ctx.r11.s64 = ctx.r11.s64 + 27436;
	// li r10,8
	ctx.r10.s64 = 8;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_8237DE64:
	// sth r9,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r9.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x8237de64
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8237DE64;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r3,3
	ctx.r3.s64 = 3;
	// sth r11,27380(r10)
	REX_STORE_U16(ctx.r10.u32 + 27380, ctx.r11.u16);
	// bl 0x824f3448
	ctx.lr = 0x8237DE84;
	sub_824F3448(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8237F898) {
	REX_FUNC_PROLOGUE();
	// lwz r10,28(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 28);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r8,-31989
	ctx.r8.s64 = -2096431104;
	// addi r11,r11,27184
	ctx.r11.s64 = ctx.r11.s64 + 27184;
	// addi r6,r8,-12024
	ctx.r6.s64 = ctx.r8.s64 + -12024;
	// addi r11,r11,114
	ctx.r11.s64 = ctx.r11.s64 + 114;
	// lhz r9,2(r10)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r10.u32 + 2);
	// clrlwi r7,r9,24
	ctx.r7.u64 = ctx.r9.u32 & 0xFF;
	// lbzx r10,r7,r11
	ctx.r10.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r11.u32);
	// rlwinm r11,r10,31,1,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 31) & 0x7FFFFFFF;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// cmplwi cr6,r11,255
	ctx.cr6.Compare<u32>(ctx.r11.u32, 255, ctx.xer);
	// clrlwi r10,r9,31
	ctx.r10.u64 = ctx.r9.u32 & 0x1;
	// bne cr6,0x8237f8e0
	if (!ctx.cr6.eq) goto loc_8237F8E0;
	// clrlwi r5,r10,24
	ctx.r5.u64 = ctx.r10.u32 & 0xFF;
	// addi r11,r6,75
	ctx.r11.s64 = ctx.r6.s64 + 75;
	// mulli r4,r5,77
	ctx.r4.s64 = static_cast<i64>(ctx.r5.u64 * static_cast<u64>(77));
	// lbzx r11,r4,r11
	ctx.r11.u64 = REX_LOAD_U8(ctx.r4.u32 + ctx.r11.u32);
loc_8237F8E0:
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// mulli r7,r10,77
	ctx.r7.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(77));
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r10,r10,-9240
	ctx.r10.s64 = ctx.r10.s64 + -9240;
	// addi r5,r10,6
	ctx.r5.s64 = ctx.r10.s64 + 6;
	// addi r4,r10,182
	ctx.r4.s64 = ctx.r10.s64 + 182;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// add r11,r7,r11
	ctx.r11.u64 = ctx.r7.u64 + ctx.r11.u64;
	// add r11,r11,r6
	ctx.r11.u64 = ctx.r11.u64 + ctx.r6.u64;
	// lbz r10,3(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 3);
	// lbz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 4);
	// mulli r7,r10,44
	ctx.r7.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(44));
	// stbx r8,r7,r5
	REX_STORE_U8(ctx.r7.u32 + ctx.r5.u32, ctx.r8.u8);
	// rotlwi r6,r9,4
	ctx.r6.u64 = __builtin_rotateleft32(ctx.r9.u32, 4);
	// stbx r8,r6,r4
	REX_STORE_U8(ctx.r6.u32 + ctx.r4.u32, ctx.r8.u8);
	// ble cr6,0x8237f95c
	if (!ctx.cr6.gt) goto loc_8237F95C;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r11,24516(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24516);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// bne cr6,0x8237f94c
	if (!ctx.cr6.eq) goto loc_8237F94C;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r11,r11,-14656
	ctx.r11.s64 = ctx.r11.s64 + -14656;
	// b 0x8237f954
	goto loc_8237F954;
loc_8237F94C:
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r11,r11,-12624
	ctx.r11.s64 = ctx.r11.s64 + -12624;
loc_8237F954:
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// stb r8,4(r11)
	REX_STORE_U8(ctx.r11.u32 + 4, ctx.r8.u8);
loc_8237F95C:
	// lwz r11,28(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 28);
	// lhz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// stw r8,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r8.u32);
	// rlwinm r10,r5,23,9,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 23) & 0x7FFFFE;
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r4,28(r3)
	REX_STORE_U32(ctx.r3.u32 + 28, ctx.r4.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82383670) {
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
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,27184
	ctx.r11.s64 = ctx.r11.s64 + 27184;
	// lwz r7,28(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// addi r8,r11,114
	ctx.r8.s64 = ctx.r11.s64 + 114;
	// lhz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r31.u32 + 8);
	// rlwinm r9,r10,0,29,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x4;
	// lhz r6,2(r7)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r7.u32 + 2);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// clrlwi r4,r6,24
	ctx.r4.u64 = ctx.r6.u32 & 0xFF;
	// lbzx r11,r4,r8
	ctx.r11.u64 = REX_LOAD_U8(ctx.r4.u32 + ctx.r8.u32);
	// beq cr6,0x823836cc
	if (ctx.cr6.eq) goto loc_823836CC;
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r11,r11,-29564
	ctx.r11.s64 = ctx.r11.s64 + -29564;
	// lbzx r11,r3,r11
	ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + ctx.r11.u32);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x823836cc
	if (ctx.cr6.eq) goto loc_823836CC;
	// bl 0x82733710
	ctx.lr = 0x823836CC;
	sub_82733710(ctx, base);
loc_823836CC:
	// lwz r11,28(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// li r10,0
	ctx.r10.s64 = 0;
	// lhz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// stw r10,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r10.u32);
	// rlwinm r10,r9,23,9,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 23) & 0x7FFFFE;
	// add r8,r10,r11
	ctx.r8.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r8,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r8.u32);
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

DEFINE_REX_FUNC(sub_823885C0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// extsw r11,r3
	ctx.r11.s64 = ctx.r3.s32;
	// extsw r9,r4
	ctx.r9.s64 = ctx.r4.s32;
	// clrlwi r10,r6,31
	ctx.r10.u64 = ctx.r6.u32 & 0x1;
	// std r11,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r11.u64);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// std r9,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r9.u64);
	// lfd f0,-16(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// lfd f13,-8(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// fcfid f12,f0
	ctx.f12.f64 = f64(ctx.f0.s64);
	// fcfid f11,f13
	ctx.f11.f64 = f64(ctx.f13.s64);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// frsp f10,f12
	ctx.f10.f64 = f64(f32(ctx.f12.f64));
	// frsp f9,f11
	ctx.f9.f64 = f64(f32(ctx.f11.f64));
	// fdivs f0,f10,f9
	ctx.f0.f64 = f64(f32(ctx.f10.f64 / ctx.f9.f64));
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bgt cr6,0x82388610
	if (ctx.cr6.gt) goto loc_82388610;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f13,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bge cr6,0x82388614
	if (!ctx.cr6.lt) goto loc_82388614;
loc_82388610:
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
loc_82388614:
	// rlwinm r11,r10,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// subf r8,r11,r5
	ctx.r8.u64 = ctx.r5.u64 - ctx.r11.u64;
	// lfsx f13,r11,r5
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r5.u32);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f8,4(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 4);
	ctx.f8.f64 = f64(temp.f32);
	// fsubs f7,f8,f13
	ctx.f7.f64 = f64(f32(ctx.f8.f64 - ctx.f13.f64));
	// fmadds f1,f7,f0,f13
	ctx.f1.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f0.f64, ctx.f13.f64)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8238ADB0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x8238ADB8;
	__savegprlr_26(ctx, base);
	// addi r12,r1,-56
	ctx.r12.s64 = ctx.r1.s64 + -56;
	// bl 0x82a03a74
	ctx.lr = 0x8238ADC0;
	__savefpr_27(ctx, base);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// fmr f30,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f30.f64 = ctx.f1.f64;
	// mr r26,r5
	ctx.r26.u64 = ctx.r5.u64;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// beq cr6,0x8238af0c
	if (ctx.cr6.eq) goto loc_8238AF0C;
	// bl 0x82a008a8
	ctx.lr = 0x8238ADDC;
	sub_82A008A8(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x8238af0c
	if (ctx.cr6.eq) goto loc_8238AF0C;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f27,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f27.f64 = f64(temp.f32);
	// fcmpu cr6,f30,f27
	ctx.cr6.Compare(ctx.f30.f64, ctx.f27.f64);
	// bso cr6,0x8238adf8
	if (ctx.cr6.so) goto loc_8238ADF8;
	// ble cr6,0x8238af0c
	if (!ctx.cr6.gt) goto loc_8238AF0C;
loc_8238ADF8:
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// li r4,720
	ctx.r4.s64 = 720;
	// addi r31,r11,-29460
	ctx.r31.s64 = ctx.r11.s64 + -29460;
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// li r3,1280
	ctx.r3.s64 = 1280;
	// lfs f29,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f29.f64 = f64(temp.f32);
	// lwz r28,-29500(r11)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r11.u32 + -29500);
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// lfs f28,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f28.f64 = f64(temp.f32);
	// lwz r27,-29496(r11)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r11.u32 + -29496);
	// bl 0x823bf868
	ctx.lr = 0x8238AE24;
	sub_823BF868(ctx, base);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// mr r8,r26
	ctx.r8.u64 = ctx.r26.u64;
	// addi r30,r11,-400
	ctx.r30.s64 = ctx.r11.s64 + -400;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r7,683
	ctx.r7.s64 = 683;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lfs f31,0(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f31.f64 = f64(temp.f32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lwz r11,-12080(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -12080);
	// stfs f31,0(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// stfs f31,4(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// rlwinm r6,r11,31,1,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 31) & 0x7FFFFFFF;
	// bl 0x823881d0
	ctx.lr = 0x8238AE5C;
	sub_823881D0(ctx, base);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// lbz r7,119(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r8,96
	ctx.r8.s64 = 96;
	// lfs f12,108(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	ctx.f12.f64 = f64(temp.f32);
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// fmr f4,f27
	ctx.f4.f64 = ctx.f27.f64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// lfs f0,-9508(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9508);
	ctx.f0.f64 = f64(temp.f32);
	// li r11,255
	ctx.r11.s64 = 255;
	// fmuls f13,f30,f0
	ctx.f13.f64 = f64(f32(ctx.f30.f64 * ctx.f0.f64));
	// lfs f2,-6244(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -6244);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f0,1460(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 1460);
	ctx.f0.f64 = f64(temp.f32);
	// lbz r10,118(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 118);
	// fmuls f5,f30,f0
	ctx.f5.f64 = f64(f32(ctx.f30.f64 * ctx.f0.f64));
	// stfs f2,120(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stb r8,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r8.u8);
	// stb r11,81(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 81, ctx.r11.u8);
	// stb r11,82(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 82, ctx.r11.u8);
	// stb r11,83(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 83, ctx.r11.u8);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// fctidz f11,f13
	ctx.f11.s64 = std::isnan(ctx.f13.f64) ? i64(0x8000000000000000ULL) : (ctx.f13.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f13.f64));
	// stfd f11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.f11.u64);
	// lfs f0,23784(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23784);
	ctx.f0.f64 = f64(temp.f32);
	// ori r11,r10,1
	ctx.r11.u64 = ctx.r10.u64 | 1;
	// andi. r6,r7,223
	ctx.r6.u64 = ctx.r7.u64 & 223;
	ctx.cr0.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// fsubs f3,f12,f0
	ctx.f3.f64 = f64(f32(ctx.f12.f64 - ctx.f0.f64));
	// rlwinm r4,r11,29,30,31
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 29) & 0x3;
	// stb r11,118(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 118, ctx.r11.u8);
	// stb r6,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r6.u8);
	// lbz r5,95(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 95);
	// stb r5,80(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 80, ctx.r5.u8);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// stw r11,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r11.u32);
	// bl 0x8238ac80
	ctx.lr = 0x8238AEEC;
	sub_8238AC80(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x823bb568
	ctx.lr = 0x8238AEF8;
	sub_823BB568(ctx, base);
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// stfs f29,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// stfs f28,4(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// bl 0x823bf868
	ctx.lr = 0x8238AF0C;
	sub_823BF868(ctx, base);
loc_8238AF0C:
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// addi r12,r1,-56
	ctx.r12.s64 = ctx.r1.s64 + -56;
	// bl 0x82a03ac0
	ctx.lr = 0x8238AF18;
	__restfpr_27(ctx, base);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823967C8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// std r31,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// lis r31,-32232
	ctx.r31.s64 = -2112356352;
	// lis r3,-32251
	ctx.r3.s64 = -2113601536;
	// lis r4,-32212
	ctx.r4.s64 = -2111045632;
	// lis r5,-32212
	ctx.r5.s64 = -2111045632;
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// addi r11,r11,-12080
	ctx.r11.s64 = ctx.r11.s64 + -12080;
	// lfs f0,-11580(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-31996
	ctx.r10.s64 = -2096889856;
	// lfs f10,1116(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 1116);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f11,-13104(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + -13104);
	ctx.f11.f64 = f64(temp.f32);
	// li r8,0
	ctx.r8.s64 = 0;
	// lfs f12,-12684(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + -12684);
	ctx.f12.f64 = f64(temp.f32);
	// addi r9,r10,-6192
	ctx.r9.s64 = ctx.r10.s64 + -6192;
	// lfs f13,-14560(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -14560);
	ctx.f13.f64 = f64(temp.f32);
	// lwz r6,4(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
loc_8239680C:
	// extsh r11,r8
	ctx.r11.s64 = ctx.r8.s16;
	// clrldi r10,r6,32
	ctx.r10.u64 = ctx.r6.u64 & 0xFFFFFFFF;
	// extsw r8,r11
	ctx.r8.s64 = ctx.r11.s32;
	// addi r5,r11,1
	ctx.r5.s64 = ctx.r11.s64 + 1;
	// addi r7,r9,64
	ctx.r7.s64 = ctx.r9.s64 + 64;
	// std r10,-32(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -32, ctx.r10.u64);
	// subfic r10,r11,7
	ctx.xer.ca = ctx.r11.u32 <= 7;
	ctx.r10.u64 = static_cast<u64>(7) - ctx.r11.u64;
	// std r8,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r8.u64);
	// mulli r11,r11,44
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(44));
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// rlwinm r7,r10,1,0,30
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// extsh r8,r5
	ctx.r8.s64 = ctx.r5.s16;
	// add r4,r10,r7
	ctx.r4.u64 = ctx.r10.u64 + ctx.r7.u64;
	// clrlwi r10,r8,16
	ctx.r10.u64 = ctx.r8.u32 & 0xFFFF;
	// stfs f10,12(r11)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r11.u32 + 12, temp.u32);
	// stfs f0,16(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// cmplwi cr6,r10,16
	ctx.cr6.Compare<u32>(ctx.r10.u32, 16, ctx.xer);
	// sth r4,32(r11)
	REX_STORE_U16(ctx.r11.u32 + 32, ctx.r4.u16);
	// lfd f9,-32(r1)
	ctx.f9.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -32);
	// lfd f5,-24(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// fcfid f8,f9
	ctx.f8.f64 = f64(ctx.f9.s64);
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// frsp f7,f8
	ctx.f7.f64 = f64(f32(ctx.f8.f64));
	// frsp f3,f4
	ctx.f3.f64 = f64(f32(ctx.f4.f64));
	// fadds f6,f7,f13
	ctx.f6.f64 = f64(f32(ctx.f7.f64 + ctx.f13.f64));
	// stfs f6,4(r11)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// fmadds f2,f3,f12,f11
	ctx.f2.f64 = f64(f32(std::fma(ctx.f3.f64, ctx.f12.f64, ctx.f11.f64)));
	// stfs f2,8(r11)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r11.u32 + 8, temp.u32);
	// blt cr6,0x8239680c
	if (ctx.cr6.lt) goto loc_8239680C;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-12020(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12020);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// stfs f13,772(r9)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r9.u32 + 772, temp.u32);
	// lfs f13,26460(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 26460);
	ctx.f13.f64 = f64(temp.f32);
	// li r11,15
	ctx.r11.s64 = 15;
	// stfs f13,776(r9)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r9.u32 + 776, temp.u32);
	// sth r11,800(r9)
	REX_STORE_U16(ctx.r9.u32 + 800, ctx.r11.u16);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f13,4788(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4788);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,780(r9)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r9.u32 + 780, temp.u32);
	// stfs f0,784(r9)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r9.u32 + 784, temp.u32);
	// ld r31,-8(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_823A2FB0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x823A2FB8;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// cmpwi cr6,r4,3
	ctx.cr6.Compare<i32>(ctx.r4.s32, 3, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// beq cr6,0x823a2fd0
	if (ctx.cr6.eq) goto loc_823A2FD0;
	// li r11,0
	ctx.r11.s64 = 0;
loc_823A2FD0:
	// clrlwi r31,r11,24
	ctx.r31.u64 = ctx.r11.u32 & 0xFF;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-32056
	ctx.r10.s64 = -2100822016;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r4,r10,-23156
	ctx.r4.s64 = ctx.r10.s64 + -23156;
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// lwz r11,23752(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// addi r30,r10,8068
	ctx.r30.s64 = ctx.r10.s64 + 8068;
	// lbz r10,12(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 12);
	// lbz r9,13(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 13);
	// lbz r8,14(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 14);
	// lhz r5,4(r30)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// sth r10,80(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 80, ctx.r10.u16);
	// sth r9,82(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 82, ctx.r9.u16);
	// sth r8,84(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 84, ctx.r8.u16);
	// bl 0x823a1388
	ctx.lr = 0x823A3014;
	sub_823A1388(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// lhz r4,4(r30)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// li r8,3
	ctx.r8.s64 = 3;
	// lfs f1,16(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// mr r7,r31
	ctx.r7.u64 = ctx.r31.u64;
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// li r3,10
	ctx.r3.s64 = 10;
	// bl 0x823a1738
	ctx.lr = 0x823A3034;
	sub_823A1738(ctx, base);
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// li r3,10
	ctx.r3.s64 = 10;
	// lfs f1,16(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// lhz r4,4(r30)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// bl 0x823a1548
	ctx.lr = 0x823A3048;
	sub_823A1548(ctx, base);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823A7920) {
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
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// addi r11,r11,20928
	ctx.r11.s64 = ctx.r11.s64 + 20928;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// extsh r5,r5
	ctx.r5.s64 = ctx.r5.s16;
	// lfs f0,-30436(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -30436);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f13,f2,f0
	ctx.f13.f64 = f64(f32(ctx.f2.f64 * ctx.f0.f64));
	// stw r6,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r6.u32);
	// fmuls f12,f1,f0
	ctx.f12.f64 = f64(f32(ctx.f1.f64 * ctx.f0.f64));
	// lfs f0,-13824(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -13824);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,104(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// lbz r4,118(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 118);
	// lfs f0,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// clrlwi r3,r4,27
	ctx.r3.u64 = ctx.r4.u32 & 0x1F;
	// stfs f0,128(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, temp.u32);
	// stfs f0,124(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// lbz r9,119(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// std r5,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r5.u64);
	// li r4,0
	ctx.r4.s64 = 0;
	// stw r10,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r10.u32);
	// lfs f0,-264(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -264);
	ctx.f0.f64 = f64(temp.f32);
	// ori r11,r3,32
	ctx.r11.u64 = ctx.r3.u64 | 32;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f0,120(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// fctidz f11,f13
	ctx.f11.s64 = std::isnan(ctx.f13.f64) ? i64(0x8000000000000000ULL) : (ctx.f13.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f13.f64));
	// stfiwx f11,0,r8
	REX_STORE_U32(ctx.r8.u32, ctx.f11.u32);
	// fctidz f10,f12
	ctx.f10.s64 = std::isnan(ctx.f12.f64) ? i64(0x8000000000000000ULL) : (ctx.f12.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f12.f64));
	// li r8,264
	ctx.r8.s64 = 264;
	// sth r8,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r8.u16);
	// andi. r7,r11,230
	ctx.r7.u64 = ctx.r11.u64 & 230;
	ctx.cr0.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// ori r11,r9,16
	ctx.r11.u64 = ctx.r9.u64 | 16;
	// ori r9,r7,1
	ctx.r9.u64 = ctx.r7.u64 | 1;
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// clrlwi r5,r9,24
	ctx.r5.u64 = ctx.r9.u32 & 0xFF;
	// ori r11,r6,32
	ctx.r11.u64 = ctx.r6.u64 | 32;
	// li r9,36
	ctx.r9.s64 = 36;
	// li r7,3
	ctx.r7.s64 = 3;
	// li r6,64
	ctx.r6.s64 = 64;
	// ori r10,r5,1
	ctx.r10.u64 = ctx.r5.u64 | 1;
	// sth r9,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r9.u16);
	// stb r7,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r7.u8);
	// stb r6,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r6.u8);
	// stb r10,118(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 118, ctx.r10.u8);
	// andi. r11,r11,223
	ctx.r11.u64 = ctx.r11.u64 & 223;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// stb r11,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r11.u8);
	// lfd f9,88(r1)
	ctx.f9.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f8,f9
	ctx.f8.f64 = f64(ctx.f9.s64);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// stfiwx f10,0,r9
	REX_STORE_U32(ctx.r9.u32, ctx.f10.u32);
	// frsp f7,f8
	ctx.f7.f64 = f64(f32(ctx.f8.f64));
	// stfs f7,108(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// lwz r8,80(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// rlwinm r7,r8,8,0,23
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 8) & 0xFFFFFF00;
	// or r6,r7,r11
	ctx.r6.u64 = ctx.r7.u64 | ctx.r11.u64;
	// rlwinm r5,r6,8,0,23
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 8) & 0xFFFFFF00;
	// or r10,r5,r11
	ctx.r10.u64 = ctx.r5.u64 | ctx.r11.u64;
	// rlwinm r9,r10,8,0,23
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 8) & 0xFFFFFF00;
	// or r8,r9,r11
	ctx.r8.u64 = ctx.r9.u64 | ctx.r11.u64;
	// stw r8,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r8.u32);
	// bl 0x823bb568
	ctx.lr = 0x823A7A2C;
	sub_823BB568(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_823B1898) {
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
	// lis r11,-31996
	ctx.r11.s64 = -2096889856;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r31,r11,17800
	ctx.r31.s64 = ctx.r11.s64 + 17800;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r31,1240
	ctx.r3.s64 = ctx.r31.s64 + 1240;
	// bl 0x823b0bc0
	ctx.lr = 0x823B18C4;
	sub_823B0BC0(ctx, base);
	// lis r11,-31996
	ctx.r11.s64 = -2096889856;
	// addi r11,r11,1204
	ctx.r11.s64 = ctx.r11.s64 + 1204;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x823b18e0
	if (ctx.cr6.eq) goto loc_823B18E0;
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// b 0x823b18e4
	goto loc_823B18E4;
loc_823B18E0:
	// li r11,0
	ctx.r11.s64 = 0;
loc_823B18E4:
	// extsh r5,r11
	ctx.r5.s64 = ctx.r11.s16;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r3,r31,1240
	ctx.r3.s64 = ctx.r31.s64 + 1240;
	// bl 0x823ae6e0
	ctx.lr = 0x823B18F4;
	sub_823AE6E0(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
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

DEFINE_REX_FUNC(sub_823B2EF0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dd0
	ctx.lr = 0x823B2EF8;
	__savegprlr_18(ctx, base);
	// addi r12,r1,-120
	ctx.r12.s64 = ctx.r1.s64 + -120;
	// bl 0x82a03a70
	ctx.lr = 0x823B2F00;
	__savefpr_26(ctx, base);
	// stwu r1,-880(r1)
	ea = -880 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r21,r3
	ctx.r21.u64 = ctx.r3.u64;
	// li r4,720
	ctx.r4.s64 = 720;
	// li r3,1280
	ctx.r3.s64 = 1280;
	// bl 0x823bf868
	ctx.lr = 0x823B2F14;
	sub_823BF868(ctx, base);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// addi r28,r10,-400
	ctx.r28.s64 = ctx.r10.s64 + -400;
	// lis r10,-32057
	ctx.r10.s64 = -2100887552;
	// lfs f0,22924(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22924);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r18,r10,-29460
	ctx.r18.s64 = ctx.r10.s64 + -29460;
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// lfs f30,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f30.f64 = f64(temp.f32);
	// lfs f13,22920(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22920);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f27,f0,f13
	ctx.f27.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f30,0(r18)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r18.u32 + 0, temp.u32);
	// lfs f26,-11580(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f26.f64 = f64(temp.f32);
	// stfs f27,22920(r11)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r11.u32 + 22920, temp.u32);
	// stfs f30,4(r18)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r18.u32 + 4, temp.u32);
	// fcmpu cr6,f27,f30
	ctx.cr6.Compare(ctx.f27.f64, ctx.f30.f64);
	// ble cr6,0x823b2f60
	if (!ctx.cr6.gt) goto loc_823B2F60;
	// fmr f27,f30
	ctx.f27.f64 = ctx.f30.f64;
	// b 0x823b2f6c
	goto loc_823B2F6C;
loc_823B2F60:
	// fcmpu cr6,f27,f26
	ctx.cr6.Compare(ctx.f27.f64, ctx.f26.f64);
	// bge cr6,0x823b2f70
	if (!ctx.cr6.lt) goto loc_823B2F70;
	// fmr f27,f26
	ctx.f27.f64 = ctx.f26.f64;
loc_823B2F6C:
	// stfs f27,22920(r11)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r11.u32 + 22920, temp.u32);
loc_823B2F70:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r3,r1,192
	ctx.r3.s64 = ctx.r1.s64 + 192;
	// addi r24,r11,23704
	ctx.r24.s64 = ctx.r11.s64 + 23704;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// mr r6,r24
	ctx.r6.u64 = ctx.r24.u64;
	// addi r23,r11,23448
	ctx.r23.s64 = ctx.r11.s64 + 23448;
	// lis r11,-32217
	ctx.r11.s64 = -2111373312;
	// mr r5,r23
	ctx.r5.u64 = ctx.r23.u64;
	// addi r4,r11,-21400
	ctx.r4.s64 = ctx.r11.s64 + -21400;
	// bl 0x8278fb80
	ctx.lr = 0x823B2F98;
	sub_8278FB80(ctx, base);
	// addi r11,r1,192
	ctx.r11.s64 = ctx.r1.s64 + 192;
	// li r29,0
	ctx.r29.s64 = 0;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// addi r3,r1,160
	ctx.r3.s64 = ctx.r1.s64 + 160;
	// stw r11,164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 164, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r29,160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 160, ctx.r29.u32);
	// stb r29,169(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 169, ctx.r29.u8);
	// stb r29,171(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 171, ctx.r29.u8);
	// stb r11,168(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 168, ctx.r11.u8);
	// stb r11,170(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 170, ctx.r11.u8);
	// bl 0x823be2c0
	ctx.lr = 0x823B2FC8;
	sub_823BE2C0(ctx, base);
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r31,r11,-12080
	ctx.r31.s64 = ctx.r11.s64 + -12080;
	// lis r11,-31996
	ctx.r11.s64 = -2096889856;
	// addi r25,r11,1244
	ctx.r25.s64 = ctx.r11.s64 + 1244;
	// lwz r30,0(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r10,r30,-132
	ctx.r10.s64 = ctx.r30.s64 + -132;
	// clrldi r9,r10,32
	ctx.r9.u64 = ctx.r10.u64 & 0xFFFFFFFF;
	// std r9,152(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 152, ctx.r9.u64);
	// lfd f0,152(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 152);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// fcmpu cr6,f1,f12
	ctx.cr6.Compare(ctx.f1.f64, ctx.f12.f64);
	// ble cr6,0x823b3020
	if (!ctx.cr6.gt) goto loc_823B3020;
	// addi r8,r30,-132
	ctx.r8.s64 = ctx.r30.s64 + -132;
	// clrldi r7,r8,32
	ctx.r7.u64 = ctx.r8.u64 & 0xFFFFFFFF;
	// std r7,152(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 152, ctx.r7.u64);
	// lfd f11,152(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 152);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// fdivs f0,f9,f1
	ctx.f0.f64 = f64(f32(ctx.f9.f64 / ctx.f1.f64));
	// stfs f0,0(r25)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r25.u32 + 0, temp.u32);
	// b 0x823b3024
	goto loc_823B3024;
loc_823B3020:
	// stfs f30,0(r25)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r25.u32 + 0, temp.u32);
loc_823B3024:
	// lis r19,-32056
	ctx.r19.s64 = -2100822016;
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lis r20,-32056
	ctx.r20.s64 = -2100822016;
	// addi r22,r11,-32604
	ctx.r22.s64 = ctx.r11.s64 + -32604;
	// lwz r10,-25828(r19)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r19.u32 + -25828);
	// cmpwi cr6,r10,1
	ctx.cr6.Compare<i32>(ctx.r10.s32, 1, ctx.xer);
	// lfs f31,0(r22)
	temp.u32 = REX_LOAD_U32(ctx.r22.u32 + 0);
	ctx.f31.f64 = f64(temp.f32);
	// beq cr6,0x823b319c
	if (ctx.cr6.eq) goto loc_823B319C;
	// cmpwi cr6,r10,3
	ctx.cr6.Compare<i32>(ctx.r10.s32, 3, ctx.xer);
	// beq cr6,0x823b319c
	if (ctx.cr6.eq) goto loc_823B319C;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq cr6,0x823b305c
	if (ctx.cr6.eq) goto loc_823B305C;
	// cmpwi cr6,r10,2
	ctx.cr6.Compare<i32>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x823b3508
	if (!ctx.cr6.eq) goto loc_823B3508;
loc_823B305C:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r11,23752(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x823b3074
	if (!ctx.cr6.eq) goto loc_823B3074;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// b 0x823b307c
	goto loc_823B307C;
loc_823B3074:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r11,-14417(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -14417);
loc_823B307C:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// lfs f29,1460(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 1460);
	ctx.f29.f64 = f64(temp.f32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// addi r26,r11,-6328
	ctx.r26.s64 = ctx.r11.s64 + -6328;
	// bne cr6,0x823b309c
	if (!ctx.cr6.eq) goto loc_823B309C;
	// fmr f30,f29
	ctx.f30.f64 = ctx.f29.f64;
	// b 0x823b30a0
	goto loc_823B30A0;
loc_823B309C:
	// lfs f30,11096(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 11096);
	ctx.f30.f64 = f64(temp.f32);
loc_823B30A0:
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x823b3184
	if (!ctx.cr6.eq) goto loc_823B3184;
	// lis r27,-31996
	ctx.r27.s64 = -2096889856;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r28,r11,22936
	ctx.r28.s64 = ctx.r11.s64 + 22936;
	// rlwinm r6,r30,31,1,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 31) & 0x7FFFFFFF;
	// lwz r11,1200(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 1200);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r7,r11,625
	ctx.r7.s64 = ctx.r11.s64 + 625;
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// bl 0x823881d0
	ctx.lr = 0x823B30D4;
	sub_823881D0(ctx, base);
	// addi r5,r30,-132
	ctx.r5.s64 = ctx.r30.s64 + -132;
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// lbz r4,135(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 135);
	// clrldi r10,r5,32
	ctx.r10.u64 = ctx.r5.u64 & 0xFFFFFFFF;
	// lbz r8,134(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 134);
	// rlwinm r3,r4,0,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0xFFFFFFFC;
	// stfs f30,140(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, temp.u32);
	// li r5,80
	ctx.r5.s64 = 80;
	// stfs f30,144(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, temp.u32);
	// lhz r11,-25832(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + -25832);
	// std r10,152(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 152, ctx.r10.u64);
	// ori r10,r8,1
	ctx.r10.u64 = ctx.r8.u64 | 1;
	// extsh r7,r11
	ctx.r7.s64 = ctx.r11.s16;
	// lhz r11,-25836(r20)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r20.u32 + -25836);
	// stb r5,132(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 132, ctx.r5.u8);
	// extsh r6,r11
	ctx.r6.s64 = ctx.r11.s16;
	// ori r11,r3,1
	ctx.r11.u64 = ctx.r3.u64 | 1;
	// stb r10,134(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 134, ctx.r10.u8);
	// cmpw cr6,r6,r7
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r7.s32, ctx.xer);
	// andi. r11,r11,223
	ctx.r11.u64 = ctx.r11.u64 & 223;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// stb r11,135(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 135, ctx.r11.u8);
	// lfd f8,152(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 152);
	// fcfid f7,f8
	ctx.f7.f64 = f64(ctx.f8.s64);
	// frsp f2,f7
	ctx.f2.f64 = f64(f32(ctx.f7.f64));
	// stfs f2,136(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 136, temp.u32);
	// bne cr6,0x823b3148
	if (!ctx.cr6.eq) goto loc_823B3148;
	// clrlwi r4,r11,24
	ctx.r4.u64 = ctx.r11.u32 & 0xFF;
	// ori r3,r4,8
	ctx.r3.u64 = ctx.r4.u64 | 8;
	// stb r3,135(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 135, ctx.r3.u8);
loc_823B3148:
	// lfs f0,-1196(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + -1196);
	ctx.f0.f64 = f64(temp.f32);
	// rlwinm r4,r10,29,30,31
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 29) & 0x3;
	// lfs f6,124(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 124);
	ctx.f6.f64 = f64(temp.f32);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// lbz r9,133(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 133);
	// lfs f4,-988(r22)
	temp.u32 = REX_LOAD_U32(ctx.r22.u32 + -988);
	ctx.f4.f64 = f64(temp.f32);
	// fmr f5,f29
	ctx.f5.f64 = ctx.f29.f64;
	// fsubs f3,f6,f0
	ctx.f3.f64 = f64(f32(ctx.f6.f64 - ctx.f0.f64));
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// bl 0x8238ac80
	ctx.lr = 0x823B3170;
	sub_8238AC80(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// bl 0x823bb568
	ctx.lr = 0x823B317C;
	sub_823BB568(ctx, base);
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// stw r11,1200(r27)
	REX_STORE_U32(ctx.r27.u32 + 1200, ctx.r11.u32);
loc_823B3184:
	// lis r11,-32197
	ctx.r11.s64 = -2110062592;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r21
	ctx.r4.u64 = ctx.r21.u64;
	// addi r3,r11,13720
	ctx.r3.s64 = ctx.r11.s64 + 13720;
	// bl 0x823bb3f8
	ctx.lr = 0x823B3198;
	sub_823BB3F8(ctx, base);
	// b 0x823b3504
	goto loc_823B3504;
loc_823B319C:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-6272(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6272);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmuls f5,f27,f0
	ctx.f5.f64 = f64(f32(ctx.f27.f64 * ctx.f0.f64));
	// lfs f0,-6276(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6276);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f4,f27,f0
	ctx.f4.f64 = f64(f32(ctx.f27.f64 * ctx.f0.f64));
	// fctiwz f3,f5
	ctx.f3.s64 = std::isnan(ctx.f5.f64) ? i64(INT_MIN) : (ctx.f5.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f5.f64));
	// stfd f3,152(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 152, ctx.f3.u64);
	// fctiwz f2,f4
	ctx.f2.s64 = std::isnan(ctx.f4.f64) ? i64(INT_MIN) : (ctx.f4.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f4.f64));
	// stfd f2,176(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 176, ctx.f2.u64);
	// lhz r11,158(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 158);
	// extsh r9,r11
	ctx.r9.s64 = ctx.r11.s16;
	// cmpwi cr6,r9,995
	ctx.cr6.Compare<i32>(ctx.r9.s32, 995, ctx.xer);
	// lhz r10,182(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 182);
	// ble cr6,0x823b31dc
	if (!ctx.cr6.gt) goto loc_823B31DC;
	// li r11,995
	ctx.r11.s64 = 995;
loc_823B31DC:
	// extsh r11,r11
	ctx.r11.s64 = ctx.r11.s16;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bge cr6,0x823b31ec
	if (!ctx.cr6.lt) goto loc_823B31EC;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
loc_823B31EC:
	// extsh r8,r10
	ctx.r8.s64 = ctx.r10.s16;
	// extsh r5,r11
	ctx.r5.s64 = ctx.r11.s16;
	// cmpwi cr6,r8,216
	ctx.cr6.Compare<i32>(ctx.r8.s32, 216, ctx.xer);
	// ble cr6,0x823b3200
	if (!ctx.cr6.gt) goto loc_823B3200;
	// li r10,216
	ctx.r10.s64 = 216;
loc_823B3200:
	// extsh r10,r10
	ctx.r10.s64 = ctx.r10.s16;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bge cr6,0x823b3210
	if (!ctx.cr6.lt) goto loc_823B3210;
	// mr r10,r29
	ctx.r10.u64 = ctx.r29.u64;
loc_823B3210:
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// extsh r3,r30
	ctx.r3.s64 = ctx.r30.s16;
	// lis r8,-32717
	ctx.r8.s64 = -2144141312;
	// fmr f2,f30
	ctx.f2.f64 = ctx.f30.f64;
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// li r9,-1
	ctx.r9.s64 = -1;
	// srawi r11,r4,1
	ctx.xer.ca = (ctx.r4.s32 < 0) & ((ctx.r4.u32 & 0x1) != 0);
	ctx.r11.s64 = ctx.r4.s32 >> 1;
	// ori r8,r8,13107
	ctx.r8.u64 = ctx.r8.u64 | 13107;
	// addze r4,r11
	temp.s64 = ctx.r11.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r11.u32;
	ctx.r4.s64 = temp.s64;
	// srawi r3,r3,1
	ctx.xer.ca = (ctx.r3.s32 < 0) & ((ctx.r3.u32 & 0x1) != 0);
	ctx.r3.s64 = ctx.r3.s32 >> 1;
	// li r7,0
	ctx.r7.s64 = 0;
	// addze r11,r3
	temp.s64 = ctx.r3.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r3.u32;
	ctx.r11.s64 = temp.s64;
	// extsh r6,r10
	ctx.r6.s64 = ctx.r10.s16;
	// extsh r4,r4
	ctx.r4.s64 = ctx.r4.s16;
	// extsh r3,r11
	ctx.r3.s64 = ctx.r11.s16;
	// bl 0x823df010
	ctx.lr = 0x823B3254;
	sub_823DF010(ctx, base);
	// fcmpu cr6,f27,f30
	ctx.fpscr.DisableFlushMode();
	ctx.cr6.Compare(ctx.f27.f64, ctx.f30.f64);
	// bne cr6,0x823b3504
	if (!ctx.cr6.eq) goto loc_823B3504;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r11,23752(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x823b3274
	if (!ctx.cr6.eq) goto loc_823B3274;
	// stb r29,96(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 96, ctx.r29.u8);
	// b 0x823b3280
	goto loc_823B3280;
loc_823B3274:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r11,-14417(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -14417);
	// stb r11,96(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 96, ctx.r11.u8);
loc_823B3280:
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r9,r1,152
	ctx.r9.s64 = ctx.r1.s64 + 152;
	// stw r29,132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, ctx.r29.u32);
	// lbz r4,134(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 134);
	// li r6,80
	ctx.r6.s64 = 80;
	// lwz r7,4(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// li r26,36
	ctx.r26.s64 = 36;
	// clrlwi r3,r4,27
	ctx.r3.u64 = ctx.r4.u32 & 0x1F;
	// lbz r5,135(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 135);
	// lfs f0,-9508(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9508);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// fmuls f1,f27,f0
	ctx.f1.f64 = f64(f32(ctx.f27.f64 * ctx.f0.f64));
	// std r8,176(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 176, ctx.r8.u64);
	// addi r30,r11,-6328
	ctx.r30.s64 = ctx.r11.s64 + -6328;
	// stb r29,133(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 133, ctx.r29.u8);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// std r7,160(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 160, ctx.r7.u64);
	// ori r10,r3,32
	ctx.r10.u64 = ctx.r3.u64 | 32;
	// lfd f12,160(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 160);
	// fcfid f10,f12
	ctx.f10.f64 = f64(ctx.f12.s64);
	// li r27,264
	ctx.r27.s64 = 264;
	// li r4,0
	ctx.r4.s64 = 0;
	// sth r26,112(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 112, ctx.r26.u16);
	// lfs f0,11096(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 11096);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// stfs f0,140(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, temp.u32);
	// stb r6,132(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 132, ctx.r6.u8);
	// stfs f0,144(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, temp.u32);
	// lfs f0,-6280(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6280);
	ctx.f0.f64 = f64(temp.f32);
	// ori r11,r5,16
	ctx.r11.u64 = ctx.r5.u64 | 16;
	// stfs f0,136(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 136, temp.u32);
	// fctidz f0,f1
	ctx.f0.s64 = std::isnan(ctx.f1.f64) ? i64(0x8000000000000000ULL) : (ctx.f1.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f1.f64));
	// stfiwx f0,0,r9
	REX_STORE_U32(ctx.r9.u32, ctx.f0.u32);
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// sth r27,114(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 114, ctx.r27.u16);
	// addi r9,r9,22936
	ctx.r9.s64 = ctx.r9.s64 + 22936;
	// ori r11,r11,32
	ctx.r11.u64 = ctx.r11.u64 | 32;
	// frsp f8,f10
	ctx.f8.f64 = f64(f32(ctx.f10.f64));
	// clrlwi r7,r11,24
	ctx.r7.u64 = ctx.r11.u32 & 0xFF;
	// stw r9,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r9.u32);
	// ori r11,r7,1
	ctx.r11.u64 = ctx.r7.u64 | 1;
	// andi. r10,r10,230
	ctx.r10.u64 = ctx.r10.u64 & 230;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// ori r10,r10,1
	ctx.r10.u64 = ctx.r10.u64 | 1;
	// stb r11,135(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 135, ctx.r11.u8);
	// clrlwi r8,r10,24
	ctx.r8.u64 = ctx.r10.u32 & 0xFF;
	// fmuls f6,f8,f31
	ctx.f6.f64 = f64(f32(ctx.f8.f64 * ctx.f31.f64));
	// stfs f6,124(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// ori r5,r8,1
	ctx.r5.u64 = ctx.r8.u64 | 1;
	// stb r5,134(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 134, ctx.r5.u8);
	// lfd f13,176(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 176);
	// fcfid f11,f13
	ctx.f11.f64 = f64(ctx.f13.s64);
	// lwz r10,152(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 152);
	// frsp f9,f11
	ctx.f9.f64 = f64(f32(ctx.f11.f64));
	// rlwinm r9,r10,24,0,7
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFF000000;
	// oris r28,r9,255
	ctx.r28.u64 = ctx.r9.u64 | 16711680;
	// ori r28,r28,65535
	ctx.r28.u64 = ctx.r28.u64 | 65535;
	// fmuls f7,f9,f31
	ctx.f7.f64 = f64(f32(ctx.f9.f64 * ctx.f31.f64));
	// stfs f7,120(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stw r28,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r28.u32);
	// bl 0x823bb568
	ctx.lr = 0x823B3378;
	sub_823BB568(ctx, base);
	// stw r29,132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, ctx.r29.u32);
	// lfs f0,0(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lbz r6,134(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 134);
	// lfs f13,11096(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 11096);
	ctx.f13.f64 = f64(temp.f32);
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// fmuls f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// clrlwi r5,r6,27
	ctx.r5.u64 = ctx.r6.u32 & 0x1F;
	// lwz r7,4(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lbz r3,135(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 135);
	// stfs f0,144(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, temp.u32);
	// ori r11,r5,32
	ctx.r11.u64 = ctx.r5.u64 | 32;
	// stfs f26,136(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 136, temp.u32);
	// ori r10,r3,16
	ctx.r10.u64 = ctx.r3.u64 | 16;
	// stfs f0,140(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, temp.u32);
	// std r8,160(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 160, ctx.r8.u64);
	// std r7,176(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 176, ctx.r7.u64);
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
	// andi. r11,r11,230
	ctx.r11.u64 = ctx.r11.u64 & 230;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lfd f5,160(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 160);
	// clrlwi r8,r11,24
	ctx.r8.u64 = ctx.r11.u32 & 0xFF;
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// lfd f3,176(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 176);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// ori r10,r10,32
	ctx.r10.u64 = ctx.r10.u64 | 32;
	// lfs f29,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f29.f64 = f64(temp.f32);
	// li r9,32
	ctx.r9.s64 = 32;
	// sth r26,112(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 112, ctx.r26.u16);
	// clrlwi r7,r10,24
	ctx.r7.u64 = ctx.r10.u32 & 0xFF;
	// sth r27,114(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 114, ctx.r27.u16);
	// ori r6,r8,1
	ctx.r6.u64 = ctx.r8.u64 | 1;
	// stw r23,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r23.u32);
	// lfs f30,-6284(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6284);
	ctx.f30.f64 = f64(temp.f32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// ori r5,r7,1
	ctx.r5.u64 = ctx.r7.u64 | 1;
	// stb r29,133(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 133, ctx.r29.u8);
	// li r4,0
	ctx.r4.s64 = 0;
	// stb r9,132(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 132, ctx.r9.u8);
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// stw r28,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r28.u32);
	// frsp f1,f4
	ctx.f1.f64 = f64(f32(ctx.f4.f64));
	// stb r6,134(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 134, ctx.r6.u8);
	// frsp f0,f2
	ctx.f0.f64 = f64(f32(ctx.f2.f64));
	// lfs f28,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f28.f64 = f64(temp.f32);
	// stb r5,135(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 135, ctx.r5.u8);
	// fmsubs f13,f1,f31,f30
	ctx.f13.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f31.f64, -ctx.f30.f64)));
	// fmadds f12,f0,f31,f29
	ctx.f12.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f31.f64, ctx.f29.f64)));
	// stfs f12,124(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// fadds f11,f13,f28
	ctx.f11.f64 = f64(f32(ctx.f13.f64 + ctx.f28.f64));
	// stfs f11,120(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// bl 0x823bb568
	ctx.lr = 0x823B3448;
	sub_823BB568(ctx, base);
	// lwz r3,4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lfs f0,0(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// stw r29,132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, ctx.r29.u32);
	// lfs f13,11096(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 11096);
	ctx.f13.f64 = f64(temp.f32);
	// lbz r9,134(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 134);
	// fmuls f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// lbz r10,135(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 135);
	// stfs f0,144(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, temp.u32);
	// std r3,176(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 176, ctx.r3.u64);
	// clrlwi r8,r9,27
	ctx.r8.u64 = ctx.r9.u32 & 0x1F;
	// std r4,160(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 160, ctx.r4.u64);
	// lfd f10,160(r1)
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 160);
	// ori r11,r10,16
	ctx.r11.u64 = ctx.r10.u64 | 16;
	// fcfid f9,f10
	ctx.f9.f64 = f64(ctx.f10.s64);
	// ori r10,r8,32
	ctx.r10.u64 = ctx.r8.u64 | 32;
	// stfs f26,136(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 136, temp.u32);
	// clrlwi r7,r11,24
	ctx.r7.u64 = ctx.r11.u32 & 0xFF;
	// stfs f0,140(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, temp.u32);
	// li r4,0
	ctx.r4.s64 = 0;
	// sth r26,112(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 112, ctx.r26.u16);
	// ori r11,r7,32
	ctx.r11.u64 = ctx.r7.u64 | 32;
	// sth r27,114(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 114, ctx.r27.u16);
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// stw r24,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r24.u32);
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// stb r29,133(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 133, ctx.r29.u8);
	// stw r28,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r28.u32);
	// ori r8,r11,1
	ctx.r8.u64 = ctx.r11.u64 | 1;
	// frsp f6,f9
	ctx.f6.f64 = f64(f32(ctx.f9.f64));
	// stb r8,135(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 135, ctx.r8.u8);
	// andi. r6,r10,230
	ctx.r6.u64 = ctx.r10.u64 & 230;
	ctx.cr0.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// ori r10,r6,1
	ctx.r10.u64 = ctx.r6.u64 | 1;
	// fmadds f4,f6,f31,f30
	ctx.f4.f64 = f64(f32(std::fma(ctx.f6.f64, ctx.f31.f64, ctx.f30.f64)));
	// clrlwi r5,r10,24
	ctx.r5.u64 = ctx.r10.u32 & 0xFF;
	// li r10,160
	ctx.r10.s64 = 160;
	// ori r9,r5,1
	ctx.r9.u64 = ctx.r5.u64 | 1;
	// stb r10,132(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 132, ctx.r10.u8);
	// stb r9,134(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 134, ctx.r9.u8);
	// fsubs f2,f4,f28
	ctx.f2.f64 = f64(f32(ctx.f4.f64 - ctx.f28.f64));
	// stfs f2,120(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// lfd f8,176(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 176);
	// fcfid f7,f8
	ctx.f7.f64 = f64(ctx.f8.s64);
	// frsp f5,f7
	ctx.f5.f64 = f64(f32(ctx.f7.f64));
	// fmadds f3,f5,f31,f29
	ctx.f3.f64 = f64(f32(std::fma(ctx.f5.f64, ctx.f31.f64, ctx.f29.f64)));
	// stfs f3,124(r1)
	temp.f32 = f32(ctx.f3.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// bl 0x823bb568
	ctx.lr = 0x823B3504;
	sub_823BB568(ctx, base);
loc_823B3504:
	// lwz r30,0(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
loc_823B3508:
	// fcmpu cr6,f27,f26
	ctx.fpscr.DisableFlushMode();
	ctx.cr6.Compare(ctx.f27.f64, ctx.f26.f64);
	// bne cr6,0x823b3544
	if (!ctx.cr6.eq) goto loc_823B3544;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// lwz r11,22932(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 22932);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x823b3544
	if (ctx.cr6.eq) goto loc_823B3544;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// stw r29,22932(r9)
	REX_STORE_U32(ctx.r9.u32 + 22932, ctx.r29.u32);
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// stw r11,22928(r10)
	REX_STORE_U32(ctx.r10.u32 + 22928, ctx.r11.u32);
	// lis r11,32767
	ctx.r11.s64 = 2147418112;
	// ori r11,r11,65535
	ctx.r11.u64 = ctx.r11.u64 | 65535;
	// stw r11,-25828(r19)
	REX_STORE_U32(ctx.r19.u32 + -25828, ctx.r11.u32);
	// li r11,-1
	ctx.r11.s64 = -1;
	// sth r11,-25836(r20)
	REX_STORE_U16(ctx.r20.u32 + -25836, ctx.r11.u16);
loc_823B3544:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stfs f31,0(r18)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r18.u32 + 0, temp.u32);
	// lwz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// stfs f31,4(r18)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r18.u32 + 4, temp.u32);
	// bl 0x823bf868
	ctx.lr = 0x823B3558;
	sub_823BF868(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,880
	ctx.r1.s64 = ctx.r1.s64 + 880;
	// addi r12,r1,-120
	ctx.r12.s64 = ctx.r1.s64 + -120;
	// bl 0x82a03abc
	ctx.lr = 0x823B3568;
	__restfpr_26(ctx, base);
	// b 0x82a02e20
	__restgprlr_18(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823F1800) {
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
	// bl 0x823e3460
	ctx.lr = 0x823F1810;
	sub_823E3460(ctx, base);
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// li r10,3
	ctx.r10.s64 = 3;
	// addi r11,r11,-12412
	ctx.r11.s64 = ctx.r11.s64 + -12412;
	// stb r10,1(r11)
	REX_STORE_U8(ctx.r11.u32 + 1, ctx.r10.u8);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_823F28D8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x823F28E0;
	__savegprlr_14(ctx, base);
	// stwu r1,-272(r1)
	ea = -272 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-31997
	ctx.r9.s64 = -2096955392;
	// lis r30,-32003
	ctx.r30.s64 = -2097348608;
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r10,r10,-11168
	ctx.r10.s64 = ctx.r10.s64 + -11168;
	// lbz r9,6395(r9)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r9.u32 + 6395);
	// lbz r11,-13245(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + -13245);
	// cmplwi cr6,r9,2
	ctx.cr6.Compare<u32>(ctx.r9.u32, 2, ctx.xer);
	// stw r30,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r30.u32);
	// rotlwi r9,r11,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r8,r11,r9
	ctx.r8.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r8,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// add r29,r11,r10
	ctx.r29.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r29,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r29.u32);
	// bne cr6,0x823f292c
	if (!ctx.cr6.eq) goto loc_823F292C;
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// addi r4,r11,23648
	ctx.r4.s64 = ctx.r11.s64 + 23648;
	// b 0x823f2934
	goto loc_823F2934;
loc_823F292C:
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// addi r4,r11,23576
	ctx.r4.s64 = ctx.r11.s64 + 23576;
loc_823F2934:
	// bl 0x82405750
	ctx.lr = 0x823F2938;
	sub_82405750(ctx, base);
	// li r11,1
	ctx.r11.s64 = 1;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lis r31,-31974
	ctx.r31.s64 = -2095448064;
	// li r4,1
	ctx.r4.s64 = 1;
	// stb r11,15150(r10)
	REX_STORE_U8(ctx.r10.u32 + 15150, ctx.r11.u8);
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// lwz r3,31432(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// stw r10,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r10.u32);
	// stb r11,-12173(r10)
	REX_STORE_U8(ctx.r10.u32 + -12173, ctx.r11.u8);
	// lis r10,-31996
	ctx.r10.s64 = -2096889856;
	// stw r10,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r10.u32);
	// stb r11,-19171(r10)
	REX_STORE_U8(ctx.r10.u32 + -19171, ctx.r11.u8);
	// bl 0x82771050
	ctx.lr = 0x823F296C;
	sub_82771050(ctx, base);
	// lwz r11,31432(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// lis r5,16383
	ctx.r5.s64 = 1073676288;
	// li r6,6
	ctx.r6.s64 = 6;
	// ori r5,r5,65535
	ctx.r5.u64 = ctx.r5.u64 | 65535;
	// lis r4,12288
	ctx.r4.s64 = 805306368;
	// lwz r3,96(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// bl 0x8277b888
	ctx.lr = 0x823F2988;
	sub_8277B888(ctx, base);
	// li r6,2
	ctx.r6.s64 = 2;
	// lwz r3,31432(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x827771d0
	ctx.lr = 0x823F299C;
	sub_827771D0(ctx, base);
	// lhz r3,0(r29)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r29.u32 + 0);
	// bl 0x823f2840
	ctx.lr = 0x823F29A4;
	sub_823F2840(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r11,r11,15168
	ctx.r11.s64 = ctx.r11.s64 + 15168;
	// lbz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// beq cr6,0x823f29c8
	if (ctx.cr6.eq) goto loc_823F29C8;
	// li r11,1
	ctx.r11.s64 = 1;
loc_823F29C8:
	// stb r11,80(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 80, ctx.r11.u8);
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// lis r16,-31996
	ctx.r16.s64 = -2096889856;
	// stw r31,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// mr r26,r31
	ctx.r26.u64 = ctx.r31.u64;
	// lis r17,-32003
	ctx.r17.s64 = -2097348608;
	// lis r20,-31997
	ctx.r20.s64 = -2096955392;
	// lis r23,-31984
	ctx.r23.s64 = -2096103424;
	// stb r11,-19170(r16)
	REX_STORE_U8(ctx.r16.u32 + -19170, ctx.r11.u8);
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// lis r24,-31984
	ctx.r24.s64 = -2096103424;
	// addi r19,r11,23712
	ctx.r19.s64 = ctx.r11.s64 + 23712;
	// lis r11,-31996
	ctx.r11.s64 = -2096889856;
	// lis r14,-32003
	ctx.r14.s64 = -2097348608;
	// addi r27,r11,30976
	ctx.r27.s64 = ctx.r11.s64 + 30976;
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// addi r25,r11,-12016
	ctx.r25.s64 = ctx.r11.s64 + -12016;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r21,r11,27436
	ctx.r21.s64 = ctx.r11.s64 + 27436;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r28,r11,27184
	ctx.r28.s64 = ctx.r11.s64 + 27184;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// addi r15,r11,3880
	ctx.r15.s64 = ctx.r11.s64 + 3880;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r18,r11,-12048
	ctx.r18.s64 = ctx.r11.s64 + -12048;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r22,r11,-12340
	ctx.r22.s64 = ctx.r11.s64 + -12340;
loc_823F2A34:
	// lwz r11,4556(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 4556);
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r3,4552(r23)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r23.u32 + 4552);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// add r11,r11,r15
	ctx.r11.u64 = ctx.r11.u64 + ctx.r15.u64;
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r4,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r4.u32);
	// rlwinm r10,r5,0,30,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0xFFFFFFFFFFFFFFFB;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// bl 0x827925e8
	ctx.lr = 0x823F2A5C;
	sub_827925E8(ctx, base);
	// lhz r29,118(r28)
	ctx.r29.u64 = REX_LOAD_U16(ctx.r28.u32 + 118);
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// beq cr6,0x823f2b0c
	if (ctx.cr6.eq) goto loc_823F2B0C;
	// clrlwi r9,r29,30
	ctx.r9.u64 = ctx.r29.u32 & 0x3;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x823f2ad0
	if (ctx.cr6.eq) goto loc_823F2AD0;
	// lbz r3,-13245(r30)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r30.u32 + -13245);
	// bl 0x823f37d8
	ctx.lr = 0x823F2A7C;
	sub_823F37D8(ctx, base);
	// lbz r31,1(r22)
	ctx.r31.u64 = REX_LOAD_U8(ctx.r22.u32 + 1);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r30,r31
	ctx.r30.u64 = ctx.r31.u64;
	// cmplwi cr6,r30,255
	ctx.cr6.Compare<u32>(ctx.r30.u32, 255, ctx.xer);
	// beq cr6,0x823f2ab0
	if (ctx.cr6.eq) goto loc_823F2AB0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823fef10
	ctx.lr = 0x823F2A98;
	sub_823FEF10(ctx, base);
	// cmplwi cr6,r30,255
	ctx.cr6.Compare<u32>(ctx.r30.u32, 255, ctx.xer);
	// beq cr6,0x823f2ab0
	if (ctx.cr6.eq) goto loc_823F2AB0;
	// li r5,255
	ctx.r5.s64 = 255;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823ffac8
	ctx.lr = 0x823F2AB0;
	sub_823FFAC8(ctx, base);
loc_823F2AB0:
	// lwz r8,92(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// lbz r3,-13245(r8)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r8.u32 + -13245);
	// bl 0x823e4010
	ctx.lr = 0x823F2ABC;
	sub_823E4010(ctx, base);
	// lhz r11,118(r28)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r28.u32 + 118);
	// li r31,0
	ctx.r31.s64 = 0;
	// lwz r30,92(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// rlwinm r11,r11,0,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFC;
	// sth r11,118(r28)
	REX_STORE_U16(ctx.r28.u32 + 118, ctx.r11.u16);
loc_823F2AD0:
	// rlwinm r7,r29,0,29,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 0) & 0x4;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x823f2af0
	if (ctx.cr6.eq) goto loc_823F2AF0;
	// lbz r3,-13245(r30)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r30.u32 + -13245);
	// bl 0x823e42f0
	ctx.lr = 0x823F2AE4;
	sub_823E42F0(ctx, base);
	// lhz r11,118(r28)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r28.u32 + 118);
	// andi. r11,r11,65531
	ctx.r11.u64 = ctx.r11.u64 & 65531;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// sth r11,118(r28)
	REX_STORE_U16(ctx.r28.u32 + 118, ctx.r11.u16);
loc_823F2AF0:
	// rlwinm r6,r29,0,28,28
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 0) & 0x8;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x823f2b0c
	if (ctx.cr6.eq) goto loc_823F2B0C;
	// lbz r5,-13245(r30)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r30.u32 + -13245);
	// lbz r3,1(r22)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r22.u32 + 1);
	// lbzx r4,r5,r18
	ctx.r4.u64 = REX_LOAD_U8(ctx.r5.u32 + ctx.r18.u32);
	// bl 0x82400fb8
	ctx.lr = 0x823F2B0C;
	sub_82400FB8(ctx, base);
loc_823F2B0C:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r4,26890(r11)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r11.u32 + 26890);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x823f2c00
	if (ctx.cr6.eq) goto loc_823F2C00;
	// bl 0x823fc170
	ctx.lr = 0x823F2B20;
	sub_823FC170(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x823f2bf0
	if (ctx.cr6.eq) goto loc_823F2BF0;
	// lbz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 80);
	// bl 0x823e3e40
	ctx.lr = 0x823F2B30;
	sub_823E3E40(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x823f2bf0
	if (ctx.cr6.eq) goto loc_823F2BF0;
	// lwz r3,84(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// cmplwi cr6,r3,120
	ctx.cr6.Compare<u32>(ctx.r3.u32, 120, ctx.xer);
	// blt cr6,0x823f2bf0
	if (ctx.cr6.lt) goto loc_823F2BF0;
	// li r3,30
	ctx.r3.s64 = 30;
	// bl 0x823e7a58
	ctx.lr = 0x823F2B4C;
	sub_823E7A58(ctx, base);
	// bl 0x8237e3e8
	ctx.lr = 0x823F2B50;
	sub_8237E3E8(ctx, base);
	// li r9,-1
	ctx.r9.s64 = -1;
	// mr r11,r21
	ctx.r11.u64 = ctx.r21.u64;
	// li r10,8
	ctx.r10.s64 = 8;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_823F2B60:
	// sth r9,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r9.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x823f2b60
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_823F2B60;
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// li r3,3
	ctx.r3.s64 = 3;
	// sth r11,27380(r20)
	REX_STORE_U16(ctx.r20.u32 + 27380, ctx.r11.u16);
	// bl 0x824f3448
	ctx.lr = 0x823F2B7C;
	sub_824F3448(ctx, base);
	// lis r11,0
	ctx.r11.s64 = 0;
	// ori r10,r11,56925
	ctx.r10.u64 = ctx.r11.u64 | 56925;
	// lbzx r11,r25,r10
	ctx.r11.u64 = REX_LOAD_U8(ctx.r25.u32 + ctx.r10.u32);
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x823f2bb8
	if (ctx.cr6.gt) goto loc_823F2BB8;
	// mulli r11,r11,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// addi r9,r25,3836
	ctx.r9.s64 = ctx.r25.s64 + 3836;
	// lbzx r8,r11,r9
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r9.u32);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x823f2bb8
	if (ctx.cr6.eq) goto loc_823F2BB8;
	// add r11,r11,r25
	ctx.r11.u64 = ctx.r11.u64 + ctx.r25.u64;
	// stw r31,3792(r11)
	REX_STORE_U32(ctx.r11.u32 + 3792, ctx.r31.u32);
	// stw r31,3804(r11)
	REX_STORE_U32(ctx.r11.u32 + 3804, ctx.r31.u32);
	// stw r31,3808(r11)
	REX_STORE_U32(ctx.r11.u32 + 3808, ctx.r31.u32);
loc_823F2BB8:
	// bl 0x823f1ee8
	ctx.lr = 0x823F2BBC;
	sub_823F1EE8(ctx, base);
	// li r11,4
	ctx.r11.s64 = 4;
	// li r3,1
	ctx.r3.s64 = 1;
	// mr r4,r19
	ctx.r4.u64 = ctx.r19.u64;
	// li r26,1
	ctx.r26.s64 = 1;
	// stw r11,120(r27)
	REX_STORE_U32(ctx.r27.u32 + 120, ctx.r11.u32);
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// stw r11,8(r27)
	REX_STORE_U32(ctx.r27.u32 + 8, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r11,-19170(r16)
	REX_STORE_U8(ctx.r16.u32 + -19170, ctx.r11.u8);
	// stb r11,-13254(r14)
	REX_STORE_U8(ctx.r14.u32 + -13254, ctx.r11.u8);
	// bl 0x824055c0
	ctx.lr = 0x823F2BE8;
	sub_824055C0(ctx, base);
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r11,-13249(r17)
	REX_STORE_U8(ctx.r17.u32 + -13249, ctx.r11.u8);
loc_823F2BF0:
	// lwz r7,84(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// addi r6,r7,1
	ctx.r6.s64 = ctx.r7.s64 + 1;
	// stw r6,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r6.u32);
	// b 0x823f2a34
	goto loc_823F2A34;
loc_823F2C00:
	// lwz r30,88(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lbz r5,5(r30)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r30.u32 + 5);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x823f2c1c
	if (!ctx.cr6.eq) goto loc_823F2C1C;
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,5
	ctx.r3.s64 = 5;
	// bl 0x823e78a8
	ctx.lr = 0x823F2C1C;
	sub_823E78A8(ctx, base);
loc_823F2C1C:
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// lis r28,-31996
	ctx.r28.s64 = -2096889856;
	// stb r11,-19106(r28)
	REX_STORE_U8(ctx.r28.u32 + -19106, ctx.r11.u8);
	// lbz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 4);
	// cmplwi cr6,r11,255
	ctx.cr6.Compare<u32>(ctx.r11.u32, 255, ctx.xer);
	// beq cr6,0x823f2c60
	if (ctx.cr6.eq) goto loc_823F2C60;
	// rlwinm r4,r11,0,25,25
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x40;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// bne cr6,0x823f2c60
	if (!ctx.cr6.eq) goto loc_823F2C60;
	// clrlwi r3,r26,24
	ctx.r3.u64 = ctx.r26.u32 & 0xFF;
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x823f2c60
	if (!ctx.cr6.eq) goto loc_823F2C60;
	// lbz r11,6(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 6);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x823f2c60
	if (!ctx.cr6.eq) goto loc_823F2C60;
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r11,-19106(r28)
	REX_STORE_U8(ctx.r28.u32 + -19106, ctx.r11.u8);
loc_823F2C60:
	// lis r31,-31974
	ctx.r31.s64 = -2095448064;
	// lis r5,16383
	ctx.r5.s64 = 1073676288;
	// li r7,15
	ctx.r7.s64 = 15;
	// li r6,6
	ctx.r6.s64 = 6;
	// ori r5,r5,65535
	ctx.r5.u64 = ctx.r5.u64 | 65535;
	// lwz r11,31432(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// lis r4,12288
	ctx.r4.s64 = 805306368;
	// lwz r3,96(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// bl 0x8277bb60
	ctx.lr = 0x823F2C84;
	sub_8277BB60(ctx, base);
	// li r7,15
	ctx.r7.s64 = 15;
	// lwz r3,31432(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// li r6,2
	ctx.r6.s64 = 2;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82777288
	ctx.lr = 0x823F2C9C;
	sub_82777288(ctx, base);
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// li r11,1
	ctx.r11.s64 = 1;
	// clrlwi r9,r26,24
	ctx.r9.u64 = ctx.r26.u32 & 0xFF;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// stb r11,-14784(r10)
	REX_STORE_U8(ctx.r10.u32 + -14784, ctx.r11.u8);
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// stb r11,-13998(r10)
	REX_STORE_U8(ctx.r10.u32 + -13998, ctx.r11.u8);
	// beq cr6,0x823f2cc4
	if (ctx.cr6.eq) goto loc_823F2CC4;
	// bl 0x823fc000
	ctx.lr = 0x823F2CC0;
	sub_823FC000(ctx, base);
	// bl 0x823e4378
	ctx.lr = 0x823F2CC4;
	sub_823E4378(ctx, base);
loc_823F2CC4:
	// li r3,1
	ctx.r3.s64 = 1;
	// mr r4,r19
	ctx.r4.u64 = ctx.r19.u64;
	// bl 0x824055c0
	ctx.lr = 0x823F2CD0;
	sub_824055C0(ctx, base);
	// lwz r11,308(r15)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r15.u32 + 308);
	// li r10,1
	ctx.r10.s64 = 1;
	// clrlwi r8,r11,31
	ctx.r8.u64 = ctx.r11.u32 & 0x1;
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// stb r10,-13249(r17)
	REX_STORE_U8(ctx.r17.u32 + -13249, ctx.r10.u8);
	// beq cr6,0x823f2cf0
	if (ctx.cr6.eq) goto loc_823F2CF0;
	// ori r11,r11,2
	ctx.r11.u64 = ctx.r11.u64 | 2;
	// stw r11,308(r15)
	REX_STORE_U32(ctx.r15.u32 + 308, ctx.r11.u32);
loc_823F2CF0:
	// bl 0x823f31d8
	ctx.lr = 0x823F2CF4;
	sub_823F31D8(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// addi r29,r11,23748
	ctx.r29.s64 = ctx.r11.s64 + 23748;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r31,-32003
	ctx.r31.s64 = -2097348608;
	// lbz r11,14970(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 14970);
	// lbz r30,-13977(r31)
	ctx.r30.u64 = REX_LOAD_U8(ctx.r31.u32 + -13977);
	// mr r7,r30
	ctx.r7.u64 = ctx.r30.u64;
	// stb r11,15114(r10)
	REX_STORE_U8(ctx.r10.u32 + 15114, ctx.r11.u8);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// stb r11,26330(r10)
	REX_STORE_U8(ctx.r10.u32 + 26330, ctx.r11.u8);
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// stb r11,23751(r10)
	REX_STORE_U8(ctx.r10.u32 + 23751, ctx.r11.u8);
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// lbzx r11,r7,r29
	ctx.r11.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r29.u32);
	// stb r11,-12313(r10)
	REX_STORE_U8(ctx.r10.u32 + -12313, ctx.r11.u8);
	// bl 0x8251a3c8
	ctx.lr = 0x823F2D3C;
	sub_8251A3C8(ctx, base);
	// lbz r6,-19106(r28)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r28.u32 + -19106);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x823f2d5c
	if (ctx.cr6.eq) goto loc_823F2D5C;
	// bl 0x823e2470
	ctx.lr = 0x823F2D4C;
	sub_823E2470(ctx, base);
	// lwz r31,88(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lbz r3,4(r31)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r31.u32 + 4);
	// bl 0x823f32b0
	ctx.lr = 0x823F2D58;
	sub_823F32B0(ctx, base);
	// b 0x823f2d88
	goto loc_823F2D88;
loc_823F2D5C:
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r11,-13254(r14)
	REX_STORE_U8(ctx.r14.u32 + -13254, ctx.r11.u8);
	// bl 0x823f1ee8
	ctx.lr = 0x823F2D68;
	sub_823F1EE8(ctx, base);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r11,r11,26672
	ctx.r11.s64 = ctx.r11.s64 + 26672;
	// li r3,2
	ctx.r3.s64 = 2;
	// stw r10,44(r11)
	REX_STORE_U32(ctx.r11.u32 + 44, ctx.r10.u32);
	// bl 0x823b6ab8
	ctx.lr = 0x823F2D80;
	sub_823B6AB8(ctx, base);
	// lbz r30,-13977(r31)
	ctx.r30.u64 = REX_LOAD_U8(ctx.r31.u32 + -13977);
	// lwz r31,88(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
loc_823F2D88:
	// lwz r5,96(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r3,1
	ctx.r3.s64 = 1;
	// mr r4,r19
	ctx.r4.u64 = ctx.r19.u64;
	// stb r11,-12173(r5)
	REX_STORE_U8(ctx.r5.u32 + -12173, ctx.r11.u8);
	// bl 0x824056a8
	ctx.lr = 0x823F2DA0;
	sub_824056A8(ctx, base);
	// lwz r11,308(r15)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r15.u32 + 308);
	// li r10,0
	ctx.r10.s64 = 0;
	// clrlwi r4,r11,31
	ctx.r4.u64 = ctx.r11.u32 & 0x1;
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// stb r10,-13249(r17)
	REX_STORE_U8(ctx.r17.u32 + -13249, ctx.r10.u8);
	// beq cr6,0x823f2dc0
	if (ctx.cr6.eq) goto loc_823F2DC0;
	// rlwinm r11,r11,0,31,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFFFFD;
	// stw r11,308(r15)
	REX_STORE_U32(ctx.r15.u32 + 308, ctx.r11.u32);
loc_823F2DC0:
	// lwz r3,92(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// lbz r3,-13245(r3)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r3.u32 + -13245);
	// bl 0x823f3690
	ctx.lr = 0x823F2DCC;
	sub_823F3690(ctx, base);
	// clrlwi r11,r30,24
	ctx.r11.u64 = ctx.r30.u32 & 0xFF;
	// lbzx r10,r11,r29
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r29.u32);
	// cmplwi cr6,r10,19
	ctx.cr6.Compare<u32>(ctx.r10.u32, 19, ctx.xer);
	// bne cr6,0x823f2e04
	if (!ctx.cr6.eq) goto loc_823F2E04;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r9,23744(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 23744);
	// cmplwi cr6,r9,9
	ctx.cr6.Compare<u32>(ctx.r9.u32, 9, ctx.xer);
	// beq cr6,0x823f2e04
	if (ctx.cr6.eq) goto loc_823F2E04;
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// addi r11,r11,23828
	ctx.r11.s64 = ctx.r11.s64 + 23828;
	// ori r3,r3,33
	ctx.r3.u64 = ctx.r3.u64 | 33;
	// stw r3,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r3.u32);
	// b 0x823f2e28
	goto loc_823F2E28;
loc_823F2E04:
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// cmpwi cr6,r3,-1
	ctx.cr6.Compare<i32>(ctx.r3.s32, -1, ctx.xer);
	// addi r11,r11,23828
	ctx.r11.s64 = ctx.r11.s64 + 23828;
	// beq cr6,0x823f2e1c
	if (ctx.cr6.eq) goto loc_823F2E1C;
	// stw r3,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r3.u32);
	// b 0x823f2e20
	goto loc_823F2E20;
loc_823F2E1C:
	// lwz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
loc_823F2E20:
	// cmpwi cr6,r3,-1
	ctx.cr6.Compare<i32>(ctx.r3.s32, -1, ctx.xer);
	// beq cr6,0x823f2e38
	if (ctx.cr6.eq) goto loc_823F2E38;
loc_823F2E28:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// li r4,0
	ctx.r4.s64 = 0;
	// lfs f1,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82542038
	ctx.lr = 0x823F2E38;
	sub_82542038(ctx, base);
loc_823F2E38:
	// lwz r10,100(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// li r11,1
	ctx.r11.s64 = 1;
	// lwz r8,104(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// lhz r7,2(r31)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r31.u32 + 2);
	// cmplwi cr6,r7,65535
	ctx.cr6.Compare<u32>(ctx.r7.u32, 65535, ctx.xer);
	// stb r11,32(r10)
	REX_STORE_U8(ctx.r10.u32 + 32, ctx.r11.u8);
	// stb r11,188(r10)
	REX_STORE_U8(ctx.r10.u32 + 188, ctx.r11.u8);
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// stb r11,14980(r10)
	REX_STORE_U8(ctx.r10.u32 + 14980, ctx.r11.u8);
	// li r11,0
	ctx.r11.s64 = 0;
	// stb r11,-19171(r8)
	REX_STORE_U8(ctx.r8.u32 + -19171, ctx.r11.u8);
	// bne cr6,0x823f2e70
	if (!ctx.cr6.eq) goto loc_823F2E70;
	// lhz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// sth r6,2(r31)
	REX_STORE_U16(ctx.r31.u32 + 2, ctx.r6.u16);
loc_823F2E70:
	// li r5,-1
	ctx.r5.s64 = -1;
	// lbz r4,6(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 6);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// sth r5,0(r31)
	REX_STORE_U16(ctx.r31.u32 + 0, ctx.r5.u16);
	// bne cr6,0x823f2e94
	if (!ctx.cr6.eq) goto loc_823F2E94;
	// li r3,1
	ctx.r3.s64 = 1;
	// stb r3,6(r31)
	REX_STORE_U8(ctx.r31.u32 + 6, ctx.r3.u8);
	// addi r1,r1,272
	ctx.r1.s64 = ctx.r1.s64 + 272;
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
loc_823F2E94:
	// bl 0x823e2e10
	ctx.lr = 0x823F2E98;
	sub_823E2E10(ctx, base);
	// addi r1,r1,272
	ctx.r1.s64 = ctx.r1.s64 + 272;
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8242C7F0) {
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
	// stwu r1,-1200(r1)
	ea = -1200 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32227
	ctx.r11.s64 = -2112028672;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lwz r11,22500(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 22500);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8242C818;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r31,r11,-32304
	ctx.r31.s64 = ctx.r11.s64 + -32304;
	// lwz r11,6336(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 6336);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8242c838
	if (ctx.cr6.eq) goto loc_8242C838;
	// addi r10,r31,18
	ctx.r10.s64 = ctx.r31.s64 + 18;
	// ld r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// b 0x8242c83c
	goto loc_8242C83C;
loc_8242C838:
	// li r11,0
	ctx.r11.s64 = 0;
loc_8242C83C:
	// cmpld cr6,r3,r11
	ctx.cr6.Compare<u64>(ctx.r3.u64, ctx.r11.u64, ctx.xer);
	// bne cr6,0x8242c8a4
	if (!ctx.cr6.eq) goto loc_8242C8A4;
	// addi r9,r30,13
	ctx.r9.s64 = ctx.r30.s64 + 13;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// ld r4,0(r9)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r9.u32 + 0);
	// bl 0x8242d1b0
	ctx.lr = 0x8242C854;
	sub_8242D1B0(ctx, base);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// addi r3,r11,24
	ctx.r3.s64 = ctx.r11.s64 + 24;
	// bl 0x82449bc8
	ctx.lr = 0x8242C864;
	sub_82449BC8(ctx, base);
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x8242cb10
	ctx.lr = 0x8242C86C;
	sub_8242CB10(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8242dc30
	ctx.lr = 0x8242C880;
	sub_8242DC30(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r7,1000
	ctx.r7.s64 = 1000;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x8244af80
	ctx.lr = 0x8242C898;
	sub_8244AF80(ctx, base);
	// bl 0x82790138
	ctx.lr = 0x8242C89C;
	sub_82790138(ctx, base);
	// stw r3,6344(r31)
	REX_STORE_U32(ctx.r31.u32 + 6344, ctx.r3.u32);
	// bl 0x8243d800
	ctx.lr = 0x8242C8A4;
	sub_8243D800(ctx, base);
loc_8242C8A4:
	// addi r1,r1,1200
	ctx.r1.s64 = ctx.r1.s64 + 1200;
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

DEFINE_REX_FUNC(sub_82431D30) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x82431D38;
	__savegprlr_23(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r25,r11,-16536
	ctx.r25.s64 = ctx.r11.s64 + -16536;
	// lhz r11,58(r25)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r25.u32 + 58);
	// lhz r9,60(r25)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r25.u32 + 60);
	// rotlwi r10,r11,16
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 16);
	// or r24,r9,r10
	ctx.r24.u64 = ctx.r9.u64 | ctx.r10.u64;
	// cmplwi cr6,r24,0
	ctx.cr6.Compare<u32>(ctx.r24.u32, 0, ctx.xer);
	// addi r11,r24,-1
	ctx.r11.s64 = ctx.r24.s64 + -1;
	// bne cr6,0x82431d68
	if (!ctx.cr6.eq) goto loc_82431D68;
	// li r11,0
	ctx.r11.s64 = 0;
loc_82431D68:
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// bl 0x82790138
	ctx.lr = 0x82431D70;
	sub_82790138(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r3,r30,8
	ctx.r3.s64 = ctx.r30.s64 + 8;
	// stw r11,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r11.u32);
	// bl 0x82790130
	ctx.lr = 0x82431D80;
	sub_82790130(ctx, base);
	// li r29,0
	ctx.r29.s64 = 0;
	// cmplwi cr6,r24,0
	ctx.cr6.Compare<u32>(ctx.r24.u32, 0, ctx.xer);
	// beq cr6,0x82431df8
	if (ctx.cr6.eq) goto loc_82431DF8;
	// addi r27,r30,80
	ctx.r27.s64 = ctx.r30.s64 + 80;
	// addi r28,r30,16
	ctx.r28.s64 = ctx.r30.s64 + 16;
	// addi r26,r25,62
	ctx.r26.s64 = ctx.r25.s64 + 62;
	// lis r23,-32227
	ctx.r23.s64 = -2112028672;
loc_82431D9C:
	// lhz r8,58(r25)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r25.u32 + 58);
	// lhz r6,60(r25)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r25.u32 + 60);
	// rotlwi r7,r8,16
	ctx.r7.u64 = __builtin_rotateleft32(ctx.r8.u32, 16);
	// or r11,r6,r7
	ctx.r11.u64 = ctx.r6.u64 | ctx.r7.u64;
	// cmplw cr6,r29,r11
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x82431dbc
	if (!ctx.cr6.lt) goto loc_82431DBC;
	// ld r31,0(r26)
	ctx.r31.u64 = REX_LOAD_U64(ctx.r26.u32 + 0);
	// b 0x82431dc0
	goto loc_82431DC0;
loc_82431DBC:
	// li r31,0
	ctx.r31.s64 = 0;
loc_82431DC0:
	// lwz r5,22500(r23)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r23.u32 + 22500);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x82431DCC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpld cr6,r31,r3
	ctx.cr6.Compare<u64>(ctx.r31.u64, ctx.r3.u64, ctx.xer);
	// beq cr6,0x82431de8
	if (ctx.cr6.eq) goto loc_82431DE8;
	// lwz r4,4(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// stw r4,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r4.u32);
	// addi r28,r28,4
	ctx.r28.s64 = ctx.r28.s64 + 4;
	// std r31,0(r27)
	REX_STORE_U64(ctx.r27.u32 + 0, ctx.r31.u64);
	// addi r27,r27,8
	ctx.r27.s64 = ctx.r27.s64 + 8;
loc_82431DE8:
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r26,r26,12
	ctx.r26.s64 = ctx.r26.s64 + 12;
	// cmplw cr6,r29,r24
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r24.u32, ctx.xer);
	// blt cr6,0x82431d9c
	if (ctx.cr6.lt) goto loc_82431D9C;
loc_82431DF8:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82437F48) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82437F50;
	__savegprlr_29(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// addi r31,r11,-16536
	ctx.r31.s64 = ctx.r11.s64 + -16536;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// stb r30,7112(r31)
	REX_STORE_U8(ctx.r31.u32 + 7112, ctx.r30.u8);
	// stb r29,7113(r31)
	REX_STORE_U8(ctx.r31.u32 + 7113, ctx.r29.u8);
	// bl 0x8243c3b0
	ctx.lr = 0x82437F70;
	sub_8243C3B0(ctx, base);
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// bne cr6,0x82437fc8
	if (!ctx.cr6.eq) goto loc_82437FC8;
	// lbz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 4);
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// beq cr6,0x82437f9c
	if (ctx.cr6.eq) goto loc_82437F9C;
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// bne cr6,0x82438064
	if (!ctx.cr6.eq) goto loc_82438064;
	// stb r30,70(r31)
	REX_STORE_U8(ctx.r31.u32 + 70, ctx.r30.u8);
	// stb r29,71(r31)
	REX_STORE_U8(ctx.r31.u32 + 71, ctx.r29.u8);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_82437F9C:
	// lis r11,-32227
	ctx.r11.s64 = -2112028672;
	// lwz r11,22500(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 22500);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82437FAC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// addi r3,r31,271
	ctx.r3.s64 = ctx.r31.s64 + 271;
	// bl 0x82432aa8
	ctx.lr = 0x82437FC0;
	sub_82432AA8(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_82437FC8:
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,30
	ctx.r5.s64 = 30;
	// li r4,8
	ctx.r4.s64 = 8;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x8242ba28
	ctx.lr = 0x82437FE0;
	sub_8242BA28(ctx, base);
	// lbz r11,7112(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 7112);
	// lbz r10,7113(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 7113);
	// li r9,15
	ctx.r9.s64 = 15;
	// lhz r5,58(r31)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r31.u32 + 58);
	// rlwimi r10,r11,8,16,23
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xFF00) | (ctx.r10.u64 & 0xFFFFFFFFFFFF00FF);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lhz r3,60(r31)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r31.u32 + 60);
	// rotlwi r4,r5,16
	ctx.r4.u64 = __builtin_rotateleft32(ctx.r5.u32, 16);
	// clrlwi r7,r10,16
	ctx.r7.u64 = ctx.r10.u32 & 0xFFFF;
	// rlwinm r8,r11,16,16,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF;
	// stb r9,101(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 101, ctx.r9.u8);
	// rlwinm r6,r7,16,16,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 16) & 0xFFFF;
	// sth r11,108(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 108, ctx.r11.u16);
	// or r11,r3,r4
	ctx.r11.u64 = ctx.r3.u64 | ctx.r4.u64;
	// sth r7,104(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 104, ctx.r7.u16);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// sth r8,106(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 106, ctx.r8.u16);
	// sth r6,102(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 102, ctx.r6.u16);
	// beq cr6,0x82438038
	if (ctx.cr6.eq) goto loc_82438038;
	// addi r11,r31,62
	ctx.r11.s64 = ctx.r31.s64 + 62;
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// b 0x8243803c
	goto loc_8243803C;
loc_82438038:
	// li r4,0
	ctx.r4.s64 = 0;
loc_8243803C:
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r3,r11,-32304
	ctx.r3.s64 = ctx.r11.s64 + -32304;
	// bl 0x8242bc58
	ctx.lr = 0x82438048;
	sub_8242BC58(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// addi r4,r3,380
	ctx.r4.s64 = ctx.r3.s64 + 380;
	// bne cr6,0x82438058
	if (!ctx.cr6.eq) goto loc_82438058;
	// li r4,0
	ctx.r4.s64 = 0;
loc_82438058:
	// li r5,1000
	ctx.r5.s64 = 1000;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x8244af20
	ctx.lr = 0x82438064;
	sub_8244AF20(ctx, base);
loc_82438064:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82440C70) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r10,r11,-9408
	ctx.r10.s64 = ctx.r11.s64 + -9408;
	// lwz r11,3044(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 3044);
	// lwz r9,3040(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 3040);
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// beq cr6,0x82440ca0
	if (ctx.cr6.eq) goto loc_82440CA0;
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r10,r10,3048
	ctx.r10.s64 = ctx.r10.s64 + 3048;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// blr 
	return;
loc_82440CA0:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82445E78) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82445E80;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,3404(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3404);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82445ea0
	if (ctx.cr6.eq) goto loc_82445EA0;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82445f40
	if (!ctx.cr6.eq) goto loc_82445F40;
loc_82445EA0:
	// lwz r11,3400(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3400);
	// mr r30,r31
	ctx.r30.u64 = ctx.r31.u64;
	// mulli r11,r11,136
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(136));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// cmplw cr6,r31,r11
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x82445f40
	if (ctx.cr6.eq) goto loc_82445F40;
	// lis r10,30840
	ctx.r10.s64 = 2021130240;
	// ori r29,r10,30841
	ctx.r29.u64 = ctx.r10.u64 | 30841;
loc_82445EC0:
	// addi r5,r30,136
	ctx.r5.s64 = ctx.r30.s64 + 136;
	// addi r3,r5,-4
	ctx.r3.s64 = ctx.r5.s64 + -4;
	// bl 0x8244a668
	ctx.lr = 0x82445ECC;
	sub_8244A668(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82445f28
	if (!ctx.cr6.eq) goto loc_82445F28;
	// cmplw cr6,r31,r30
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
	// bgt cr6,0x82445f2c
	if (ctx.cr6.gt) goto loc_82445F2C;
	// lwz r9,3400(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3400);
	// mulli r11,r9,136
	ctx.r11.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(136));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x82445f2c
	if (!ctx.cr6.lt) goto loc_82445F2C;
	// subf r11,r30,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r30.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// mulhw r8,r11,r29
	ctx.r8.s64 = (static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r29.s32)) >> 32;
	// srawi r11,r8,6
	ctx.xer.ca = (ctx.r8.s32 < 0) & ((ctx.r8.u32 & 0x3F) != 0);
	ctx.r11.s64 = ctx.r8.s32 >> 6;
	// rlwinm r10,r11,1,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r7,r11,-1
	ctx.r7.s64 = ctx.r11.s64 + -1;
	// mulli r6,r7,136
	ctx.r6.s64 = static_cast<i64>(ctx.r7.u64 * static_cast<u64>(136));
	// mr r4,r6
	ctx.r4.u64 = ctx.r6.u64;
	// bl 0x82a01a00
	ctx.lr = 0x82445F18;
	sub_82A01A00(ctx, base);
	// lwz r11,3400(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3400);
	// addi r6,r11,-1
	ctx.r6.s64 = ctx.r11.s64 + -1;
	// stw r6,3400(r31)
	REX_STORE_U32(ctx.r31.u32 + 3400, ctx.r6.u32);
	// b 0x82445f2c
	goto loc_82445F2C;
loc_82445F28:
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
loc_82445F2C:
	// lwz r5,3400(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 3400);
	// mulli r11,r5,136
	ctx.r11.s64 = static_cast<i64>(ctx.r5.u64 * static_cast<u64>(136));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// bne cr6,0x82445ec0
	if (!ctx.cr6.eq) goto loc_82445EC0;
loc_82445F40:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8244C4E0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x8244C4E8;
	__savegprlr_25(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r25,0(r6)
	ctx.r25.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// std r4,200(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 200, ctx.r4.u64);
	// li r26,0
	ctx.r26.s64 = 0;
	// stw r5,212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 212, ctx.r5.u32);
	// lwz r29,4(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// stw r25,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r25.u32);
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x8244c518
	if (!ctx.cr6.eq) goto loc_8244C518;
	// mr r10,r26
	ctx.r10.u64 = ctx.r26.u64;
	// b 0x8244c524
	goto loc_8244C524;
loc_8244C518:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// subf r10,r29,r11
	ctx.r10.u64 = ctx.r11.u64 - ctx.r29.u64;
	// srawi r10,r10,2
	ctx.xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0x3) != 0);
	ctx.r10.s64 = ctx.r10.s32 >> 2;
loc_8244C524:
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x8244c534
	if (!ctx.cr6.eq) goto loc_8244C534;
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// b 0x8244c540
	goto loc_8244C540;
loc_8244C534:
	// lwz r9,8(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// subf r8,r29,r9
	ctx.r8.u64 = ctx.r9.u64 - ctx.r29.u64;
	// srawi r11,r8,2
	ctx.xer.ca = (ctx.r8.s32 < 0) & ((ctx.r8.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r8.s32 >> 2;
loc_8244C540:
	// lis r7,16383
	ctx.r7.s64 = 1073676288;
	// ori r9,r7,65535
	ctx.r9.u64 = ctx.r7.u64 | 65535;
	// subf r6,r11,r9
	ctx.r6.u64 = ctx.r9.u64 - ctx.r11.u64;
	// cmplwi cr6,r6,1
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1, ctx.xer);
	// bge cr6,0x8244c560
	if (!ctx.cr6.lt) goto loc_8244C560;
	// bl 0x827805b0
	ctx.lr = 0x8244C558;
	sub_827805B0(ctx, base);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_8244C560:
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x8244c570
	if (!ctx.cr6.eq) goto loc_8244C570;
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// b 0x8244c57c
	goto loc_8244C57C;
loc_8244C570:
	// lwz r5,8(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// subf r4,r29,r5
	ctx.r4.u64 = ctx.r5.u64 - ctx.r29.u64;
	// srawi r11,r4,2
	ctx.xer.ca = (ctx.r4.s32 < 0) & ((ctx.r4.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r4.s32 >> 2;
loc_8244C57C:
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmplw cr6,r10,r3
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r3.u32, ctx.xer);
	// bge cr6,0x8244c6b8
	if (!ctx.cr6.lt) goto loc_8244C6B8;
	// rlwinm r11,r10,31,1,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 31) & 0x7FFFFFFF;
	// mr r28,r26
	ctx.r28.u64 = ctx.r26.u64;
	// subf r9,r11,r9
	ctx.r9.u64 = ctx.r9.u64 - ctx.r11.u64;
	// cmplw cr6,r9,r10
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
	// blt cr6,0x8244c5a0
	if (ctx.cr6.lt) goto loc_8244C5A0;
	// add r28,r11,r10
	ctx.r28.u64 = ctx.r11.u64 + ctx.r10.u64;
loc_8244C5A0:
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x8244c5b0
	if (!ctx.cr6.eq) goto loc_8244C5B0;
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// b 0x8244c5bc
	goto loc_8244C5BC;
loc_8244C5B0:
	// lwz r8,8(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// subf r7,r29,r8
	ctx.r7.u64 = ctx.r8.u64 - ctx.r29.u64;
	// srawi r11,r7,2
	ctx.xer.ca = (ctx.r7.s32 < 0) & ((ctx.r7.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r7.s32 >> 2;
loc_8244C5BC:
	// addi r6,r11,1
	ctx.r6.s64 = ctx.r11.s64 + 1;
	// cmplw cr6,r28,r6
	ctx.cr6.Compare<u32>(ctx.r28.u32, ctx.r6.u32, ctx.xer);
	// bge cr6,0x8244c5e8
	if (!ctx.cr6.lt) goto loc_8244C5E8;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x8244c5d8
	if (!ctx.cr6.eq) goto loc_8244C5D8;
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// b 0x8244c5e4
	goto loc_8244C5E4;
loc_8244C5D8:
	// lwz r5,8(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// subf r4,r29,r5
	ctx.r4.u64 = ctx.r5.u64 - ctx.r29.u64;
	// srawi r11,r4,2
	ctx.xer.ca = (ctx.r4.s32 < 0) & ((ctx.r4.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r4.s32 >> 2;
loc_8244C5E4:
	// addi r28,r11,1
	ctx.r28.s64 = ctx.r11.s64 + 1;
loc_8244C5E8:
	// rlwinm r27,r28,2,0,29
	ctx.r27.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x8299d178
	ctx.lr = 0x8244C5F4;
	sub_8299D178(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lwz r29,204(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 204);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stw r26,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r26.u32);
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// stw r28,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r28.u32);
	// stw r26,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r26.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// lwz r5,4(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// ld r8,104(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 104);
	// ld r7,96(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// bl 0x8244ca80
	ctx.lr = 0x8244C628;
	sub_8244CA80(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// li r7,1
	ctx.r7.s64 = 1;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// ld r6,8(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 8);
	// bl 0x8244c0b0
	ctx.lr = 0x8244C648;
	sub_8244C0B0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lwz r6,8(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// ld r8,8(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 8);
	// bl 0x8244ca80
	ctx.lr = 0x8244C668;
	sub_8244CA80(ctx, base);
	// lwz r3,4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x8244c67c
	if (!ctx.cr6.eq) goto loc_8244C67C;
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// b 0x8244c688
	goto loc_8244C688;
loc_8244C67C:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// subf r10,r3,r11
	ctx.r10.u64 = ctx.r11.u64 - ctx.r3.u64;
	// srawi r11,r10,2
	ctx.xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r10.s32 >> 2;
loc_8244C688:
	// addi r29,r11,1
	ctx.r29.s64 = ctx.r11.s64 + 1;
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x8244c698
	if (ctx.cr6.eq) goto loc_8244C698;
	// bl 0x82a005d0
	ctx.lr = 0x8244C698;
	sub_82A005D0(ctx, base);
loc_8244C698:
	// rlwinm r11,r29,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r30,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
	// add r9,r27,r30
	ctx.r9.u64 = ctx.r27.u64 + ctx.r30.u64;
	// add r8,r11,r30
	ctx.r8.u64 = ctx.r11.u64 + ctx.r30.u64;
	// stw r9,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r9.u32);
	// stw r8,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r8.u32);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_8244C6B8:
	// lwz r6,8(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// lwz r30,204(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 204);
	// subf r7,r30,r6
	ctx.r7.u64 = ctx.r6.u64 - ctx.r30.u64;
	// srawi r5,r7,2
	ctx.xer.ca = (ctx.r7.s32 < 0) & ((ctx.r7.u32 & 0x3) != 0);
	ctx.r5.s64 = ctx.r7.s32 >> 2;
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// bge cr6,0x8244c7d4
	if (!ctx.cr6.lt) goto loc_8244C7D4;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x8244c6e0
	if (!ctx.cr6.eq) goto loc_8244C6E0;
	// mr r10,r26
	ctx.r10.u64 = ctx.r26.u64;
	// b 0x8244c6ec
	goto loc_8244C6EC;
loc_8244C6E0:
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// subf r3,r29,r4
	ctx.r3.u64 = ctx.r4.u64 - ctx.r29.u64;
	// srawi r10,r3,2
	ctx.xer.ca = (ctx.r3.s32 < 0) & ((ctx.r3.u32 & 0x3) != 0);
	ctx.r10.s64 = ctx.r3.s32 >> 2;
loc_8244C6EC:
	// subf r11,r29,r30
	ctx.r11.u64 = ctx.r30.u64 - ctx.r29.u64;
	// stw r26,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r26.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// srawi r11,r11,2
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r11.s32 >> 2;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// ble cr6,0x8244c708
	if (!ctx.cr6.gt) goto loc_8244C708;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8244C708:
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// stw r29,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r29.u32);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// stw r10,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r10.u32);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// stw r11,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r11.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// ld r7,0(r9)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r9.u32 + 0);
	// ld r8,8(r9)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r9.u32 + 8);
	// bl 0x8244ca80
	ctx.lr = 0x8244C730;
	sub_8244CA80(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r8,8(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8244c748
	if (!ctx.cr6.eq) goto loc_8244C748;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// b 0x8244c754
	goto loc_8244C754;
loc_8244C748:
	// lwz r7,12(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// subf r6,r11,r7
	ctx.r6.u64 = ctx.r7.u64 - ctx.r11.u64;
	// srawi r9,r6,2
	ctx.xer.ca = (ctx.r6.s32 < 0) & ((ctx.r6.u32 & 0x3) != 0);
	ctx.r9.s64 = ctx.r6.s32 >> 2;
loc_8244C754:
	// subf r5,r11,r8
	ctx.r5.u64 = ctx.r8.u64 - ctx.r11.u64;
	// stw r26,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r26.u32);
	// srawi r10,r5,2
	ctx.xer.ca = (ctx.r5.s32 < 0) & ((ctx.r5.u32 & 0x3) != 0);
	ctx.r10.s64 = ctx.r5.s32 >> 2;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// ble cr6,0x8244c76c
	if (!ctx.cr6.gt) goto loc_8244C76C;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8244C76C:
	// subf r4,r30,r8
	ctx.r4.u64 = ctx.r8.u64 - ctx.r30.u64;
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// addi r6,r1,96
	ctx.r6.s64 = ctx.r1.s64 + 96;
	// stw r9,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r9.u32);
	// srawi r5,r4,2
	ctx.xer.ca = (ctx.r4.s32 < 0) & ((ctx.r4.u32 & 0x3) != 0);
	ctx.r5.s64 = ctx.r4.s32 >> 2;
	// stw r10,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r10.u32);
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// subfic r7,r5,1
	ctx.xer.ca = ctx.r5.u32 <= 1;
	ctx.r7.u64 = static_cast<u64>(1) - ctx.r5.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// ld r5,0(r6)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r6.u32 + 0);
	// ld r6,8(r6)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r6.u32 + 8);
	// bl 0x8244c0b0
	ctx.lr = 0x8244C7A0;
	sub_8244C0B0(ctx, base);
	// lwz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// addi r9,r10,-4
	ctx.r9.s64 = ctx.r10.s64 + -4;
	// cmplw cr6,r30,r9
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r9.u32, ctx.xer);
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// beq cr6,0x8244c894
	if (ctx.cr6.eq) goto loc_8244C894;
loc_8244C7BC:
	// stw r25,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r25.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x8244c7bc
	if (!ctx.cr6.eq) goto loc_8244C7BC;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_8244C7D4:
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x8244c7e4
	if (!ctx.cr6.eq) goto loc_8244C7E4;
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// b 0x8244c7f0
	goto loc_8244C7F0;
loc_8244C7E4:
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// subf r3,r29,r4
	ctx.r3.u64 = ctx.r4.u64 - ctx.r29.u64;
	// srawi r11,r3,2
	ctx.xer.ca = (ctx.r3.s32 < 0) & ((ctx.r3.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r3.s32 >> 2;
loc_8244C7F0:
	// subf r10,r29,r6
	ctx.r10.u64 = ctx.r6.u64 - ctx.r29.u64;
	// stw r26,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r26.u32);
	// srawi r28,r10,2
	ctx.xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0x3) != 0);
	ctx.r28.s64 = ctx.r10.s32 >> 2;
	// cmplw cr6,r28,r11
	ctx.cr6.Compare<u32>(ctx.r28.u32, ctx.r11.u32, ctx.xer);
	// ble cr6,0x8244c808
	if (!ctx.cr6.gt) goto loc_8244C808;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8244C808:
	// stw r29,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r29.u32);
	// addi r5,r6,-4
	ctx.r5.s64 = ctx.r6.s64 + -4;
	// stw r11,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r11.u32);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// stw r28,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r28.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// ld r27,96(r1)
	ctx.r27.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// ld r26,104(r1)
	ctx.r26.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 104);
	// mr r7,r27
	ctx.r7.u64 = ctx.r27.u64;
	// mr r8,r26
	ctx.r8.u64 = ctx.r26.u64;
	// bl 0x8244ca80
	ctx.lr = 0x8244C834;
	sub_8244CA80(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// rlwinm r10,r28,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 2) & 0xFFFFFFFC;
	// lbz r9,80(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 80);
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// lbz r8,80(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 80);
	// add r10,r10,r29
	ctx.r10.u64 = ctx.r10.u64 + ctx.r29.u64;
	// mr r7,r26
	ctx.r7.u64 = ctx.r26.u64;
	// lwz r29,8(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// addi r5,r10,-4
	ctx.r5.s64 = ctx.r10.s64 + -4;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// rlwinm r11,r29,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// bl 0x8244cce8
	ctx.lr = 0x8244C874;
	sub_8244CCE8(ctx, base);
	// addi r10,r30,4
	ctx.r10.s64 = ctx.r30.s64 + 4;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// cmplw cr6,r30,r10
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x8244c894
	if (ctx.cr6.eq) goto loc_8244C894;
loc_8244C884:
	// stw r25,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r25.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x8244c884
	if (!ctx.cr6.eq) goto loc_8244C884;
loc_8244C894:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824950C0) {
	REX_FUNC_PROLOGUE();
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x824950C8;
	__savegprlr_29(ctx, base);
	// std r5,40(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 40, ctx.r5.u64);
	// std r4,32(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 32, ctx.r4.u64);
	// std r6,48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 48, ctx.r6.u64);
	// std r7,56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 56, ctx.r7.u64);
	// std r8,64(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 64, ctx.r8.u64);
	// std r9,72(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 72, ctx.r9.u64);
	// lwz r7,76(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 76);
	// lwz r5,68(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 68);
	// lwz r9,72(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 72);
	// lwz r4,44(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 44);
	// lwz r6,36(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 36);
	// lwz r30,52(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 52);
	// lwz r31,56(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 56);
	// lwz r8,40(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 40);
loc_82495100:
	// cmplw cr6,r6,r30
	ctx.cr6.Compare<u32>(ctx.r6.u32, ctx.r30.u32, ctx.xer);
	// beq cr6,0x8249510c
	if (ctx.cr6.eq) goto loc_8249510C;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8249510C:
	// cmplw cr6,r8,r31
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r31.u32, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// beq cr6,0x8249511c
	if (ctx.cr6.eq) goto loc_8249511C;
	// li r11,0
	ctx.r11.s64 = 0;
loc_8249511C:
	// clrlwi r10,r11,24
	ctx.r10.u64 = ctx.r11.u32 & 0xFF;
	// cntlzw r11,r10
	ctx.r11.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm r10,r11,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8249518c
	if (ctx.cr6.eq) goto loc_8249518C;
	// cmplw cr6,r8,r4
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r4.u32, ctx.xer);
	// blt cr6,0x8249513c
	if (ctx.cr6.lt) goto loc_8249513C;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8249513C:
	// rlwinm r11,r8,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xFFFFFFF0;
	// cmplw cr6,r9,r7
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r7.u32, ctx.xer);
	// add r10,r11,r6
	ctx.r10.u64 = ctx.r11.u64 + ctx.r6.u64;
	// blt cr6,0x82495150
	if (ctx.cr6.lt) goto loc_82495150;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_82495150:
	// rlwinm r11,r9,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 4) & 0xFFFFFFF0;
	// ld r29,0(r10)
	ctx.r29.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// cmplw cr6,r9,r7
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r7.u32, ctx.xer);
	// add r11,r11,r5
	ctx.r11.u64 = ctx.r11.u64 + ctx.r5.u64;
	// std r29,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r29.u64);
	// ld r10,8(r10)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r10.u32 + 8);
	// std r10,8(r11)
	REX_STORE_U64(ctx.r11.u32 + 8, ctx.r10.u64);
	// blt cr6,0x82495174
	if (ctx.cr6.lt) goto loc_82495174;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_82495174:
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// cmplw cr6,r8,r4
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r4.u32, ctx.xer);
	// blt cr6,0x82495184
	if (ctx.cr6.lt) goto loc_82495184;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_82495184:
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// b 0x82495100
	goto loc_82495100;
loc_8249518C:
	// addi r11,r1,64
	ctx.r11.s64 = ctx.r1.s64 + 64;
	// stw r9,72(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 72, ctx.r9.u32);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r7,8(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r6,12(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r9,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r9.u32);
	// stw r8,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r8.u32);
	// stw r7,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r7.u32);
	// stw r6,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r6.u32);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8249B828) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x8249B830;
	__savegprlr_25(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x8249b848
	if (!ctx.cr6.eq) goto loc_8249B848;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_8249B848:
	// lbz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8249b954
	if (ctx.cr6.eq) goto loc_8249B954;
	// lhz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r30.u32 + 0);
	// extsh r9,r10
	ctx.r9.s64 = ctx.r10.s16;
	// cmpw cr6,r4,r9
	ctx.cr6.Compare<i32>(ctx.r4.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x8249b954
	if (ctx.cr6.lt) goto loc_8249B954;
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// beq cr6,0x8249b91c
	if (ctx.cr6.eq) goto loc_8249B91C;
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// beq cr6,0x8249b88c
	if (ctx.cr6.eq) goto loc_8249B88C;
	// lbz r8,3(r30)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r30.u32 + 3);
	// rotlwi r11,r8,2
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r8.u32, 2);
	// add r30,r11,r30
	ctx.r30.u64 = ctx.r11.u64 + ctx.r30.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_8249B88C:
	// lhz r26,4(r30)
	ctx.r26.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// lhz r25,6(r30)
	ctx.r25.u64 = REX_LOAD_U16(ctx.r30.u32 + 6);
	// cmplwi cr6,r26,255
	ctx.cr6.Compare<u32>(ctx.r26.u32, 255, ctx.xer);
	// bgt cr6,0x8249b904
	if (ctx.cr6.gt) goto loc_8249B904;
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// lis r29,-31974
	ctx.r29.s64 = -2095448064;
	// addi r27,r11,-24000
	ctx.r27.s64 = ctx.r11.s64 + -24000;
	// li r28,-1
	ctx.r28.s64 = -1;
	// mr r31,r27
	ctx.r31.u64 = ctx.r27.u64;
loc_8249B8B0:
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// blt cr6,0x8249b8f4
	if (ctx.cr6.lt) goto loc_8249B8F4;
	// lhz r7,6(r31)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r31.u32 + 6);
	// cmplw cr6,r7,r26
	ctx.cr6.Compare<u32>(ctx.r7.u32, ctx.r26.u32, ctx.xer);
	// bne cr6,0x8249b8f4
	if (!ctx.cr6.eq) goto loc_8249B8F4;
	// lhz r6,4(r31)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r31.u32 + 4);
	// extsh r5,r25
	ctx.r5.s64 = ctx.r25.s16;
	// extsh r3,r6
	ctx.r3.s64 = ctx.r6.s16;
	// cmpw cr6,r3,r5
	ctx.cr6.Compare<i32>(ctx.r3.s32, ctx.r5.s32, ctx.xer);
	// bne cr6,0x8249b8f4
	if (!ctx.cr6.eq) goto loc_8249B8F4;
	// lwz r11,31432(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 31432);
	// li r6,3
	ctx.r6.s64 = 3;
	// li r5,1
	ctx.r5.s64 = 1;
	// lwz r3,96(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// bl 0x8277b888
	ctx.lr = 0x8249B8F0;
	sub_8277B888(ctx, base);
	// stw r28,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r28.u32);
loc_8249B8F4:
	// addi r31,r31,8
	ctx.r31.s64 = ctx.r31.s64 + 8;
	// addi r11,r27,512
	ctx.r11.s64 = ctx.r27.s64 + 512;
	// cmpw cr6,r31,r11
	ctx.cr6.Compare<i32>(ctx.r31.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x8249b8b0
	if (ctx.cr6.lt) goto loc_8249B8B0;
loc_8249B904:
	// lbz r10,3(r30)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r30.u32 + 3);
	// rotlwi r11,r10,2
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r10.u32, 2);
	// add r30,r11,r30
	ctx.r30.u64 = ctx.r11.u64 + ctx.r30.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_8249B91C:
	// lhz r9,8(r30)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r30.u32 + 8);
	// li r5,1
	ctx.r5.s64 = 1;
	// lhz r3,4(r30)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// lhz r4,6(r30)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r30.u32 + 6);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8249b938
	if (!ctx.cr6.eq) goto loc_8249B938;
	// li r5,0
	ctx.r5.s64 = 0;
loc_8249B938:
	// clrlwi r8,r3,16
	ctx.r8.u64 = ctx.r3.u32 & 0xFFFF;
	// cmplwi cr6,r8,255
	ctx.cr6.Compare<u32>(ctx.r8.u32, 255, ctx.xer);
	// bgt cr6,0x8249b948
	if (ctx.cr6.gt) goto loc_8249B948;
	// bl 0x8249b960
	ctx.lr = 0x8249B948;
	sub_8249B960(ctx, base);
loc_8249B948:
	// lbz r7,3(r30)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r30.u32 + 3);
	// rotlwi r11,r7,2
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r7.u32, 2);
	// add r30,r11,r30
	ctx.r30.u64 = ctx.r11.u64 + ctx.r30.u64;
loc_8249B954:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824A69A8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// lwz r11,7340(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 7340);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x824a69c4
	if (ctx.cr6.eq) goto loc_824A69C4;
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r11,40(r3)
	REX_STORE_U8(ctx.r3.u32 + 40, ctx.r11.u8);
	// blr 
	return;
loc_824A69C4:
	// lbz r10,40(r3)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + 40);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// lwz r9,16(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x824a69f0
	if (!ctx.cr6.eq) goto loc_824A69F0;
	// b 0x824a6218
	REX_MUSTTAIL return sub_824A6218(ctx, base);
loc_824A69F0:
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r4,r11,-1196
	ctx.r4.s64 = ctx.r11.s64 + -1196;
	// b 0x824a61a8
	REX_MUSTTAIL return sub_824A61A8(ctx, base);
}

DEFINE_REX_FUNC(sub_824A87E0) {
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
	// bl 0x82496b78
	ctx.lr = 0x824A87FC;
	sub_82496B78(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// li r30,1
	ctx.r30.s64 = 1;
	// bne cr6,0x824a880c
	if (!ctx.cr6.eq) goto loc_824A880C;
	// li r30,0
	ctx.r30.s64 = 0;
loc_824A880C:
	// clrlwi r11,r30,24
	ctx.r11.u64 = ctx.r30.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// li r11,10
	ctx.r11.s64 = 10;
	// bne cr6,0x824a8820
	if (!ctx.cr6.eq) goto loc_824A8820;
	// li r11,9
	ctx.r11.s64 = 9;
loc_824A8820:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,48(r31)
	REX_STORE_U32(ctx.r31.u32 + 48, ctx.r11.u32);
	// bl 0x824a7fd8
	ctx.lr = 0x824A882C;
	sub_824A7FD8(ctx, base);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r3,r11,-1228
	ctx.r3.s64 = ctx.r11.s64 + -1228;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r11,r11,-3888
	ctx.r11.s64 = ctx.r11.s64 + -3888;
	// stw r11,28(r3)
	REX_STORE_U32(ctx.r3.u32 + 28, ctx.r11.u32);
	// bl 0x824a6090
	ctx.lr = 0x824A8844;
	sub_824A6090(ctx, base);
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r3,r31,64
	ctx.r3.s64 = ctx.r31.s64 + 64;
	// addi r11,r11,19776
	ctx.r11.s64 = ctx.r11.s64 + 19776;
	// addi r9,r11,20
	ctx.r9.s64 = ctx.r11.s64 + 20;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r10,4(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stbx r30,r10,r9
	REX_STORE_U8(ctx.r10.u32 + ctx.r9.u32, ctx.r30.u8);
	// bl 0x823c1e68
	ctx.lr = 0x824A8864;
	sub_823C1E68(ctx, base);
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

DEFINE_REX_FUNC(sub_824AD240) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x824AD248;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r31,52
	ctx.r3.s64 = ctx.r31.s64 + 52;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// cmplwi cr6,r11,997
	ctx.cr6.Compare<u32>(ctx.r11.u32, 997, ctx.xer);
	// beq cr6,0x824ad2e8
	if (ctx.cr6.eq) goto loc_824AD2E8;
	// li r10,0
	ctx.r10.s64 = 0;
	// stb r10,16(r31)
	REX_STORE_U8(ctx.r31.u32 + 16, ctx.r10.u8);
	// bl 0x8278fbc8
	ctx.lr = 0x824AD26C;
	sub_8278FBC8(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x824ad2d4
	if (!ctx.cr6.eq) goto loc_824AD2D4;
	// addi r29,r31,128
	ctx.r29.s64 = ctx.r31.s64 + 128;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x824b1158
	ctx.lr = 0x824AD280;
	sub_824B1158(ctx, base);
	// clrlwi r9,r3,24
	ctx.r9.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x824ad2c4
	if (ctx.cr6.eq) goto loc_824AD2C4;
	// addi r30,r31,188
	ctx.r30.s64 = ctx.r31.s64 + 188;
	// lwz r8,0(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x824ad2a4
	if (ctx.cr6.eq) goto loc_824AD2A4;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8244b398
	ctx.lr = 0x824AD2A4;
	sub_8244B398(ctx, base);
loc_824AD2A4:
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8244b338
	ctx.lr = 0x824AD2AC;
	sub_8244B338(ctx, base);
	// lis r11,-32181
	ctx.r11.s64 = -2109014016;
	// stw r3,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r3.u32);
	// addi r7,r11,-11048
	ctx.r7.s64 = ctx.r11.s64 + -11048;
	// stw r7,184(r31)
	REX_STORE_U32(ctx.r31.u32 + 184, ctx.r7.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824AD2C4:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x824ad5c0
	ctx.lr = 0x824AD2CC;
	sub_824AD5C0(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824AD2D4:
	// lis r11,-32181
	ctx.r11.s64 = -2109014016;
	// li r6,1
	ctx.r6.s64 = 1;
	// addi r5,r11,-13800
	ctx.r5.s64 = ctx.r11.s64 + -13800;
	// stb r6,16(r31)
	REX_STORE_U8(ctx.r31.u32 + 16, ctx.r6.u8);
	// stw r5,184(r31)
	REX_STORE_U32(ctx.r31.u32 + 184, ctx.r5.u32);
loc_824AD2E8:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824B32D8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x824B32E0;
	__savegprlr_24(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31985
	ctx.r11.s64 = -2096168960;
	// li r26,0
	ctx.r26.s64 = 0;
	// addi r24,r11,-21168
	ctx.r24.s64 = ctx.r11.s64 + -21168;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// mr r28,r26
	ctx.r28.u64 = ctx.r26.u64;
	// addi r31,r24,446
	ctx.r31.s64 = ctx.r24.s64 + 446;
	// addi r27,r11,-9240
	ctx.r27.s64 = ctx.r11.s64 + -9240;
	// li r25,1
	ctx.r25.s64 = 1;
loc_824B3304:
	// lbz r11,-2(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + -2);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x824b3400
	if (ctx.cr6.eq) goto loc_824B3400;
	// lbz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x824b3400
	if (!ctx.cr6.eq) goto loc_824B3400;
	// lbz r9,1(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x824b3350
	if (ctx.cr6.eq) goto loc_824B3350;
	// addi r30,r31,-446
	ctx.r30.s64 = ctx.r31.s64 + -446;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8248b0a8
	ctx.lr = 0x824B3334;
	sub_8248B0A8(ctx, base);
	// clrlwi r8,r3,24
	ctx.r8.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x824b3400
	if (!ctx.cr6.eq) goto loc_824B3400;
	// stb r26,1(r31)
	REX_STORE_U8(ctx.r31.u32 + 1, ctx.r26.u8);
	// stb r25,0(r31)
	REX_STORE_U8(ctx.r31.u32 + 0, ctx.r25.u8);
	// stb r26,0(r30)
	REX_STORE_U8(ctx.r30.u32 + 0, ctx.r26.u8);
	// b 0x824b3400
	goto loc_824B3400;
loc_824B3350:
	// lbz r7,-1(r31)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r31.u32 + -1);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// bne cr6,0x824b33c0
	if (!ctx.cr6.eq) goto loc_824B33C0;
	// clrlwi r3,r28,24
	ctx.r3.u64 = ctx.r28.u32 & 0xFF;
	// lbz r29,2(r31)
	ctx.r29.u64 = REX_LOAD_U8(ctx.r31.u32 + 2);
	// addi r8,r27,408
	ctx.r8.s64 = ctx.r27.s64 + 408;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r10,r29
	ctx.r10.u64 = ctx.r29.u64;
	// rlwinm r9,r11,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// cmplwi cr6,r10,255
	ctx.cr6.Compare<u32>(ctx.r10.u32, 255, ctx.xer);
	// add r30,r9,r8
	ctx.r30.u64 = ctx.r9.u64 + ctx.r8.u64;
	// beq cr6,0x824b3400
	if (ctx.cr6.eq) goto loc_824B3400;
	// cmplwi cr6,r11,17
	ctx.cr6.Compare<u32>(ctx.r11.u32, 17, ctx.xer);
	// bge cr6,0x824b3400
	if (!ctx.cr6.lt) goto loc_824B3400;
	// lbz r6,2(r30)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// cmplw cr6,r6,r10
	ctx.cr6.Compare<u32>(ctx.r6.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x824b33b8
	if (ctx.cr6.eq) goto loc_824B33B8;
	// lbz r5,0(r30)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// cmplwi cr6,r5,255
	ctx.cr6.Compare<u32>(ctx.r5.u32, 255, ctx.xer);
	// beq cr6,0x824b33a4
	if (ctx.cr6.eq) goto loc_824B33A4;
	// bl 0x823fd2f0
	ctx.lr = 0x824B33A4;
	sub_823FD2F0(ctx, base);
loc_824B33A4:
	// mr r11,r25
	ctx.r11.u64 = ctx.r25.u64;
	// stb r26,0(r30)
	REX_STORE_U8(ctx.r30.u32 + 0, ctx.r26.u8);
	// stb r26,1(r30)
	REX_STORE_U8(ctx.r30.u32 + 1, ctx.r26.u8);
	// stb r29,2(r30)
	REX_STORE_U8(ctx.r30.u32 + 2, ctx.r29.u8);
	// stb r11,0(r27)
	REX_STORE_U8(ctx.r27.u32 + 0, ctx.r11.u8);
loc_824B33B8:
	// stb r25,-1(r31)
	REX_STORE_U8(ctx.r31.u32 + -1, ctx.r25.u8);
	// b 0x824b3400
	goto loc_824B3400;
loc_824B33C0:
	// rlwinm r11,r28,4,20,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 4) & 0xFF0;
	// addi r10,r27,408
	ctx.r10.s64 = ctx.r27.s64 + 408;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lbz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplwi cr6,r3,255
	ctx.cr6.Compare<u32>(ctx.r3.u32, 255, ctx.xer);
	// bne cr6,0x824b3400
	if (!ctx.cr6.eq) goto loc_824B3400;
	// lbz r10,2(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 2);
	// lbz r9,3(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 3);
	// cmplw cr6,r9,r10
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x824b3400
	if (!ctx.cr6.eq) goto loc_824B3400;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82486fc0
	ctx.lr = 0x824B33F0;
	sub_82486FC0(ctx, base);
	// addi r3,r31,-446
	ctx.r3.s64 = ctx.r31.s64 + -446;
	// stb r25,1(r31)
	REX_STORE_U8(ctx.r31.u32 + 1, ctx.r25.u8);
	// stb r26,-1(r31)
	REX_STORE_U8(ctx.r31.u32 + -1, ctx.r26.u8);
	// bl 0x8248b0a8
	ctx.lr = 0x824B3400;
	sub_8248B0A8(ctx, base);
loc_824B3400:
	// addis r11,r24,1
	ctx.r11.s64 = ctx.r24.s64 + 65536;
	// addi r31,r31,2448
	ctx.r31.s64 = ctx.r31.s64 + 2448;
	// addi r8,r11,-23474
	ctx.r8.s64 = ctx.r11.s64 + -23474;
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// cmpw cr6,r31,r8
	ctx.cr6.Compare<i32>(ctx.r31.s32, ctx.r8.s32, ctx.xer);
	// blt cr6,0x824b3304
	if (ctx.cr6.lt) goto loc_824B3304;
	// addi r31,r24,446
	ctx.r31.s64 = ctx.r24.s64 + 446;
loc_824B341C:
	// lbz r7,-2(r31)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r31.u32 + -2);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x824b3454
	if (ctx.cr6.eq) goto loc_824B3454;
	// lbz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x824b3440
	if (!ctx.cr6.eq) goto loc_824B3440;
	// lbz r5,1(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x824b3454
	if (ctx.cr6.eq) goto loc_824B3454;
loc_824B3440:
	// addi r30,r31,-446
	ctx.r30.s64 = ctx.r31.s64 + -446;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8248be88
	ctx.lr = 0x824B344C;
	sub_8248BE88(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8248c468
	ctx.lr = 0x824B3454;
	sub_8248C468(ctx, base);
loc_824B3454:
	// addis r11,r24,1
	ctx.r11.s64 = ctx.r24.s64 + 65536;
	// addi r31,r31,2448
	ctx.r31.s64 = ctx.r31.s64 + 2448;
	// addi r4,r11,-23474
	ctx.r4.s64 = ctx.r11.s64 + -23474;
	// cmpw cr6,r31,r4
	ctx.cr6.Compare<i32>(ctx.r31.s32, ctx.r4.s32, ctx.xer);
	// blt cr6,0x824b341c
	if (ctx.cr6.lt) goto loc_824B341C;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824C7A20) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x824C7A28;
	__savegprlr_28(ctx, base);
	// stfd f31,-48(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f31.u64);
	// li r12,-96
	ctx.r12.s64 = -96;
	// stvx128 v125,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v125.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,-80
	ctx.r12.s64 = -80;
	// stvx128 v126,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,-64
	ctx.r12.s64 = -64;
	// stvx128 v127,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stwu r1,-608(r1)
	ea = -608 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// stw r31,628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 628, ctx.r31.u32);
	// beq cr6,0x824c7fb0
	if (ctx.cr6.eq) goto loc_824C7FB0;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw128 v125,1
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_set1_epi32(int(0x1)));
	// lis r10,-31912
	ctx.r10.s64 = -2091384832;
	// vspltisw128 v127,0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r9,r1,100
	ctx.r9.s64 = ctx.r1.s64 + 100;
	// addi r29,r10,-25560
	ctx.r29.s64 = ctx.r10.s64 + -25560;
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// lfs f31,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// addi r7,r1,108
	ctx.r7.s64 = ctx.r1.s64 + 108;
	// stfs f31,104(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// addi r11,r11,-12016
	ctx.r11.s64 = ctx.r11.s64 + -12016;
	// addi r6,r1,104
	ctx.r6.s64 = ctx.r1.s64 + 104;
	// stw r29,212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 212, ctx.r29.u32);
	// addi r5,r1,100
	ctx.r5.s64 = ctx.r1.s64 + 100;
	// addi r10,r1,108
	ctx.r10.s64 = ctx.r1.s64 + 108;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// lfs f0,8680(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8680);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r1,104
	ctx.r3.s64 = ctx.r1.s64 + 104;
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// lfs f0,8676(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8676);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lfs f0,8672(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8672);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// lvlx v10,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,144
	ctx.r8.s64 = ctx.r1.s64 + 144;
	// lvlx v9,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r9,8
	ctx.r9.s64 = 8;
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lfs f0,8696(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8696);
	ctx.f0.f64 = f64(temp.f32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f0,104(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// lfs f0,8692(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8692);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// vor v10,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// lfs f0,8688(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8688);
	ctx.f0.f64 = f64(temp.f32);
	// vcsxwfp128 v0,v125,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v125.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// stfs f31,108(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// lvlx v7,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v13,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,256
	ctx.r10.s64 = ctx.r1.s64 + 256;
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
	// vsubfp v10,v10,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v10.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vmsum3fp128 v13,v10,v10
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v10.f32), 0xEF));
	// vrsqrtefp v12,v13
	simde_mm_store_ps(ctx.v12.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v13.f32))));
	// vmulfp128 v11,v13,v0
	simde_mm_store_ps(ctx.v11.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vcmpeqfp128 v126,v13,v127
	simde_mm_store_ps(ctx.v126.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vmulfp128 v9,v12,v12
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vnmsubfp v0,v11,v9,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v0.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vupkd3d128 v11,v127,4
	vTemp.s32[3] = ctx.v127.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[1];
	vTemp.s32[2] = ctx.v127.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v11 = vTemp;
	// vpermwi128 v9,v11,186
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), 0x45));
	// vpermwi128 v8,v11,174
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), 0x51));
	// vpermwi128 v7,v11,171
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), 0x54));
	// vmaddfp v0,v12,v0,v12
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32)), simde_mm_load_ps(ctx.v12.f32)));
	// vpermwi128 v12,v11,234
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), 0x15));
	// stvx v12,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,160
	ctx.r7.s64 = ctx.r1.s64 + 160;
	// stvx v9,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,176
	ctx.r6.s64 = ctx.r1.s64 + 176;
	// vmulfp128 v0,v10,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v8,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,192
	ctx.r5.s64 = ctx.r1.s64 + 192;
	// stvx v7,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsel128 v126,v0,v13,v126
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8))));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_824C7B84:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x824c7b84
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_824C7B84;
	// addi r30,r1,256
	ctx.r30.s64 = ctx.r1.s64 + 256;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// li r5,16
	ctx.r5.s64 = 16;
	// addi r4,r30,48
	ctx.r4.s64 = ctx.r30.s64 + 48;
	// bl 0x82a02e70
	ctx.lr = 0x824C7BAC;
	sub_82A02E70(ctx, base);
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r4,2
	ctx.r4.s64 = 2;
	// ld r5,0(r30)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r30.u32 + 0);
	// addi r3,r11,-19520
	ctx.r3.s64 = ctx.r11.s64 + -19520;
	// ld r6,8(r30)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r30.u32 + 8);
	// ld r7,16(r30)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r30.u32 + 16);
	// ld r8,24(r30)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r30.u32 + 24);
	// ld r9,32(r30)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r30.u32 + 32);
	// ld r10,40(r30)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r30.u32 + 40);
	// bl 0x8276a6f0
	ctx.lr = 0x824C7BD4;
	sub_8276A6F0(ctx, base);
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r7,r11,-22160
	ctx.r7.s64 = ctx.r11.s64 + -22160;
	// lwz r11,2312(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 2312);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x824c7c14
	if (ctx.cr6.eq) goto loc_824C7C14;
	// li r11,1
	ctx.r11.s64 = 1;
	// lwz r3,60(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 60);
	// li r6,3
	ctx.r6.s64 = 3;
	// addi r5,r1,240
	ctx.r5.s64 = ctx.r1.s64 + 240;
	// li r4,16
	ctx.r4.s64 = 16;
	// stw r11,240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 240, ctx.r11.u32);
	// stw r11,244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 244, ctx.r11.u32);
	// stw r11,248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 248, ctx.r11.u32);
	// bl 0x827514d8
	ctx.lr = 0x824C7C0C;
	sub_827514D8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,2312(r7)
	REX_STORE_U32(ctx.r7.u32 + 2312, ctx.r11.u32);
loc_824C7C14:
	// li r6,24
	ctx.r6.s64 = 24;
	// lwz r3,60(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 60);
	// rlwinm r5,r28,3,0,28
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 3) & 0xFFFFFFF8;
	// li r4,6
	ctx.r4.s64 = 6;
	// bl 0x82750ac8
	ctx.lr = 0x824C7C28;
	sub_82750AC8(ctx, base);
	// stw r3,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r3.u32);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x824c7fb0
	if (ctx.cr6.eq) goto loc_824C7FB0;
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// stw r11,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r11.u32);
	// beq cr6,0x824c7fa0
	if (ctx.cr6.eq) goto loc_824C7FA0;
	// lis r7,-32233
	ctx.r7.s64 = -2112421888;
	// lis r8,-32225
	ctx.r8.s64 = -2111897600;
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lfs f8,-9508(r7)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -9508);
	ctx.f8.f64 = f64(temp.f32);
	// lfs f7,-32604(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -32604);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f9,-13040(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -13040);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f0,-400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
loc_824C7C64:
	// lwz r10,108(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// lfs f13,100(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 100);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f31
	ctx.cr6.Compare(ctx.f13.f64, ctx.f31.f64);
	// stw r10,208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 208, ctx.r10.u32);
	// bgt cr6,0x824c7f90
	if (ctx.cr6.gt) goto loc_824C7F90;
	// lfs f12,92(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 92);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f31
	ctx.cr6.Compare(ctx.f12.f64, ctx.f31.f64);
	// blt cr6,0x824c7f90
	if (ctx.cr6.lt) goto loc_824C7F90;
	// bso cr6,0x824c7f90
	if (ctx.cr6.so) goto loc_824C7F90;
	// addi r3,r11,16
	ctx.r3.s64 = ctx.r11.s64 + 16;
	// lvx128 v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vcsxwfp128 v11,v125,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v11.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v125.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// addi r8,r1,144
	ctx.r8.s64 = ctx.r1.s64 + 144;
	// lfs f13,44(r31)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 44);
	ctx.f13.f64 = f64(temp.f32);
	// addi r11,r1,256
	ctx.r11.s64 = ctx.r1.s64 + 256;
	// lfs f10,48(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 48);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f12,36(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 36);
	ctx.f12.f64 = f64(temp.f32);
	// addi r5,r1,116
	ctx.r5.s64 = ctx.r1.s64 + 116;
	// lvx128 v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v0,v9,v10
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v10.f32)));
	// lfs f11,40(r31)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 40);
	ctx.f11.f64 = f64(temp.f32);
	// stvx128 v127,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,368
	ctx.r9.s64 = ctx.r1.s64 + 368;
	// stfs f13,272(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 272, temp.u32);
	// stfs f13,304(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 304, temp.u32);
	// stfs f13,336(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 336, temp.u32);
	// stfs f31,280(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 280, temp.u32);
	// stfs f0,284(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 284, temp.u32);
	// stfs f31,296(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 296, temp.u32);
	// stfs f0,300(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 300, temp.u32);
	// stfs f31,312(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 312, temp.u32);
	// stfs f0,316(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 316, temp.u32);
	// vmsum3fp128 v0,v0,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stfs f31,328(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 328, temp.u32);
	// stfs f0,332(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 332, temp.u32);
	// stfs f31,344(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 344, temp.u32);
	// stfs f0,348(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 348, temp.u32);
	// stfs f12,288(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 288, temp.u32);
	// stfs f12,320(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 320, temp.u32);
	// stfs f11,340(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 340, temp.u32);
	// stfs f12,352(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 352, temp.u32);
	// stfs f11,356(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 356, temp.u32);
	// stfs f31,360(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 360, temp.u32);
	// stfs f0,364(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 364, temp.u32);
	// vrsqrtefp v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v8,v0,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vcmpeqfp128 v12,v0,v127
	simde_mm_store_ps(ctx.v12.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vmulfp128 v7,v13,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v11,v8,v7,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v7.f32)), simde_mm_load_ps(ctx.v11.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vpermwi128 v8,v126,135
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v126.u32), 0x78));
	// vpermwi128 v7,v126,99
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v126.u32), 0x9C));
	// vmaddfp v13,v13,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v13,v0,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v12,v13,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v12,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v12,v10,v9
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vcsxwfp128 v10,v125,1
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v125.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// vmsum3fp128 v0,v12,v12
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32), 0xEF));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v9,v0,v10
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vcmpeqfp128 v11,v0,v127
	simde_mm_store_ps(ctx.v11.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vmulfp128 v6,v13,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// lfs f13,128(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f10,f10,f13
	ctx.f10.f64 = f64(f32(ctx.f10.f64 + ctx.f13.f64));
	// stfs f13,308(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 308, temp.u32);
	// vnmsubfp v10,v9,v6,v10
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v10.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v6.f32)), simde_mm_load_ps(ctx.v10.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// stfs f13,324(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 324, temp.u32);
	// stfs f10,276(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 276, temp.u32);
	// stfs f10,292(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 292, temp.u32);
	// stvx128 v127,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v13,v13,v10,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v13,v12,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v11,v13,v0,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// vpermwi128 v0,v11,99
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), 0x9C));
	// vpermwi128 v13,v11,135
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), 0x78));
	// vmulfp128 v0,v0,v8
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32)));
	// vnmsubfp v0,v13,v7,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32)), simde_mm_load_ps(ctx.v0.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,160
	ctx.r7.s64 = ctx.r1.s64 + 160;
	// stvx v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vor128 v6,v126,v126
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_load_si128((simde__m128i*)ctx.v126.u8));
	// lwz r11,108(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	// addi r6,r1,176
	ctx.r6.s64 = ctx.r1.s64 + 176;
	// lfs f6,76(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 76);
	ctx.f6.f64 = f64(temp.f32);
	// stvx v6,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// fmuls f5,f6,f9
	ctx.f5.f64 = f64(f32(ctx.f6.f64 * ctx.f9.f64));
	// stfs f31,188(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 188, temp.u32);
	// stfs f31,172(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 172, temp.u32);
	// stfs f31,156(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 156, temp.u32);
	// fctidz f11,f5
	ctx.f11.s64 = std::isnan(ctx.f5.f64) ? i64(0x8000000000000000ULL) : (ctx.f5.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f5.f64));
	// stfiwx f11,0,r5
	REX_STORE_U32(ctx.r5.u32, ctx.f11.u32);
	// lfs f4,64(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 64);
	ctx.f4.f64 = f64(temp.f32);
	// addi r4,r11,16
	ctx.r4.s64 = ctx.r11.s64 + 16;
	// fmuls f3,f4,f9
	ctx.f3.f64 = f64(f32(ctx.f4.f64 * ctx.f9.f64));
	// lfs f2,68(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 68);
	ctx.f2.f64 = f64(temp.f32);
	// fmuls f1,f2,f9
	ctx.f1.f64 = f64(f32(ctx.f2.f64 * ctx.f9.f64));
	// lfs f13,72(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 72);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f12,f13,f8
	ctx.f12.f64 = f64(f32(ctx.f13.f64 * ctx.f8.f64));
	// addi r3,r1,192
	ctx.r3.s64 = ctx.r1.s64 + 192;
	// vupkd3d128 v0,v127,4
	vTemp.s32[3] = ctx.v127.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[1];
	vTemp.s32[2] = ctx.v127.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// lwz r11,104(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// lvx128 v5,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r9,16
	ctx.r9.s64 = 16;
	// addi r10,r11,32
	ctx.r10.s64 = ctx.r11.s64 + 32;
	// stvx v5,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v8,v0,3
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x0));
	// stfs f0,204(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 204, temp.u32);
	// fctidz f10,f3
	ctx.f10.s64 = std::isnan(ctx.f3.f64) ? i64(0x8000000000000000ULL) : (ctx.f3.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f3.f64));
	// fctidz f6,f1
	ctx.f6.s64 = std::isnan(ctx.f1.f64) ? i64(0x8000000000000000ULL) : (ctx.f1.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f1.f64));
	// fctidz f5,f12
	ctx.f5.s64 = std::isnan(ctx.f12.f64) ? i64(0x8000000000000000ULL) : (ctx.f12.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f12.f64));
	// lwz r8,116(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// rlwinm r8,r8,8,0,23
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 8) & 0xFFFFFF00;
	// stfiwx f10,0,r7
	REX_STORE_U32(ctx.r7.u32, ctx.f10.u32);
	// lwz r7,112(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	// addi r6,r1,100
	ctx.r6.s64 = ctx.r1.s64 + 100;
	// add r5,r8,r7
	ctx.r5.u64 = ctx.r8.u64 + ctx.r7.u64;
	// rlwinm r8,r5,8,0,23
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 8) & 0xFFFFFF00;
	// stfiwx f6,0,r6
	REX_STORE_U32(ctx.r6.u32, ctx.f6.u32);
	// lwz r7,100(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// add r3,r8,r7
	ctx.r3.u64 = ctx.r8.u64 + ctx.r7.u64;
	// addi r6,r1,192
	ctx.r6.s64 = ctx.r1.s64 + 192;
	// rlwinm r8,r3,8,0,23
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 8) & 0xFFFFFF00;
	// addi r5,r1,176
	ctx.r5.s64 = ctx.r1.s64 + 176;
	// stfiwx f5,0,r4
	REX_STORE_U32(ctx.r4.u32, ctx.f5.u32);
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// addi r4,r1,160
	ctx.r4.s64 = ctx.r1.s64 + 160;
	// lwz r7,96(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// lvx128 v7,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// subf r8,r8,r7
	ctx.r8.u64 = ctx.r7.u64 - ctx.r8.u64;
	// lvx128 v6,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v4,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v5,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_824C7E80:
	// addi r7,r1,256
	ctx.r7.s64 = ctx.r1.s64 + 256;
	// vor v10,v8,v8
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_load_si128((simde__m128i*)ctx.v8.u8));
	// vor v9,v8,v8
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_load_si128((simde__m128i*)ctx.v8.u8));
	// addi r5,r1,224
	ctx.r5.s64 = ctx.r1.s64 + 224;
	// addi r6,r1,384
	ctx.r6.s64 = ctx.r1.s64 + 384;
	// stw r8,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r8.u32);
	// lvx128 v0,r9,r7
	ea = (ctx.r9.u32 + ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmaddfp v13,v6,v13,v7
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v7.f32)));
	// vmaddfp v13,v12,v5,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v5.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v12,v0,v4,v13
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v4.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vspltw v11,v12,3
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x0));
	// stvx128 v12,r9,r6
	ea = (ctx.r9.u32 + ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// cmplwi cr6,r9,112
	ctx.cr6.Compare<u32>(ctx.r9.u32, 112, ctx.xer);
	// vrefp v13,v11
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_load_ps(ctx.v11.f32)));
	// vnmsubfp v10,v11,v13,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v10.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v0,v13,v10,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v9,v11,v0,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v0.f32)), simde_mm_load_ps(ctx.v9.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vcmpeqfp v11,v0,v0
	simde_mm_store_ps(ctx.v11.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vmaddfp v0,v0,v9,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v0.f32)));
	// vsel v11,v13,v0,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// vmulfp128 v3,v12,v11
	simde_mm_store_ps(ctx.v3.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v11.f32)));
	// stvx v3,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f4,224(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 224);
	ctx.f4.f64 = f64(temp.f32);
	// lfs f3,228(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 228);
	ctx.f3.f64 = f64(temp.f32);
	// lfs f2,232(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 232);
	ctx.f2.f64 = f64(temp.f32);
	// stfs f4,-8(r10)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r10.u32 + -8, temp.u32);
	// stfs f3,-4(r10)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r10.u32 + -4, temp.u32);
	// stfs f2,0(r10)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r10.u32 + 0, temp.u32);
	// addi r10,r10,24
	ctx.r10.s64 = ctx.r10.s64 + 24;
	// blt cr6,0x824c7e80
	if (ctx.cr6.lt) goto loc_824C7E80;
	// stfs f0,40(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 40, temp.u32);
	// addi r10,r11,24
	ctx.r10.s64 = ctx.r11.s64 + 24;
	// stfs f31,44(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 44, temp.u32);
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// stfs f31,64(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 64, temp.u32);
	// li r8,6
	ctx.r8.s64 = 6;
	// stfs f31,68(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 68, temp.u32);
	// stfs f0,88(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 88, temp.u32);
	// stfs f7,92(r11)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r11.u32 + 92, temp.u32);
	// stfs f31,112(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 112, temp.u32);
	// stfs f7,116(r11)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r11.u32 + 116, temp.u32);
	// stfs f0,136(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 136, temp.u32);
	// stfs f0,140(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 140, temp.u32);
	// stfs f31,160(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 160, temp.u32);
	// stfs f0,164(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 164, temp.u32);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_824C7F48:
	// lwz r4,0(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// stw r4,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r4.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bdnz 0x824c7f48
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_824C7F48;
	// addi r10,r11,144
	ctx.r10.s64 = ctx.r11.s64 + 144;
	// addi r9,r11,168
	ctx.r9.s64 = ctx.r11.s64 + 168;
	// li r8,6
	ctx.r8.s64 = 6;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_824C7F6C:
	// lwz r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// stw r3,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r3.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bdnz 0x824c7f6c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_824C7F6C;
	// addi r11,r11,192
	ctx.r11.s64 = ctx.r11.s64 + 192;
	// lwz r31,628(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 628);
	// lwz r10,208(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 208);
	// stw r11,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r11.u32);
loc_824C7F90:
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// stw r11,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r11.u32);
	// bne cr6,0x824c7c64
	if (!ctx.cr6.eq) goto loc_824C7C64;
loc_824C7FA0:
	// lwz r10,212(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// lwz r11,60(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 60);
	// lwz r9,13636(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 13636);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
loc_824C7FB0:
	// addi r1,r1,608
	ctx.r1.s64 = ctx.r1.s64 + 608;
	// li r0,-96
	ctx.r0.s64 = -96;
	// lvx128 v125,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v125.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r0,-80
	ctx.r0.s64 = -80;
	// lvx128 v126,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r0,-64
	ctx.r0.s64 = -64;
	// lvx128 v127,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfd f31,-48(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_825211D0) {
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
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r10,12(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x82521200
	if (ctx.cr6.lt) goto loc_82521200;
	// li r5,-1
	ctx.r5.s64 = -1;
	// lwz r4,16(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// bl 0x8252d9e8
	ctx.lr = 0x82521200;
	sub_8252D9E8(ctx, base);
loc_82521200:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rlwinm r8,r11,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r7,r11,1
	ctx.r7.s64 = ctx.r11.s64 + 1;
	// lwzx r3,r8,r9
	ctx.r3.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r9.u32);
	// stw r7,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r7.u32);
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

DEFINE_REX_FUNC(sub_82525E80) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x82525E88;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// bl 0x8253e3c8
	ctx.lr = 0x82525E94;
	sub_8253E3C8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82525eac
	if (!ctx.cr6.eq) goto loc_82525EAC;
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// li r30,18
	ctx.r30.s64 = 18;
	// addi r11,r11,17408
	ctx.r11.s64 = ctx.r11.s64 + 17408;
	// b 0x82525eb8
	goto loc_82525EB8;
loc_82525EAC:
	// lis r11,-32010
	ctx.r11.s64 = -2097807360;
	// li r30,24
	ctx.r30.s64 = 24;
	// addi r11,r11,-4304
	ctx.r11.s64 = ctx.r11.s64 + -4304;
loc_82525EB8:
	// li r28,0
	ctx.r28.s64 = 0;
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// ble cr6,0x82525f14
	if (!ctx.cr6.gt) goto loc_82525F14;
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// subf r7,r4,r11
	ctx.r7.u64 = ctx.r11.u64 - ctx.r4.u64;
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
loc_82525ED8:
	// add r11,r7,r9
	ctx.r11.u64 = ctx.r7.u64 + ctx.r9.u64;
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
	// li r8,10
	ctx.r8.s64 = 10;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82525EE8:
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82525ee8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82525EE8;
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r9,r9,40
	ctx.r9.s64 = ctx.r9.s64 + 40;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x82525ed8
	if (!ctx.cr6.eq) goto loc_82525ED8;
	// cmpwi cr6,r30,24
	ctx.cr6.Compare<i32>(ctx.r30.s32, 24, ctx.xer);
	// bge cr6,0x82525f64
	if (!ctx.cr6.lt) goto loc_82525F64;
loc_82525F14:
	// rlwinm r11,r5,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// subfic r31,r5,24
	ctx.xer.ca = ctx.r5.u32 <= 24;
	ctx.r31.u64 = static_cast<u64>(24) - ctx.r5.u64;
	// add r7,r5,r11
	ctx.r7.u64 = ctx.r5.u64 + ctx.r11.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r8,r11,r4
	ctx.r8.u64 = ctx.r11.u64 + ctx.r4.u64;
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// addi r7,r11,18128
	ctx.r7.s64 = ctx.r11.s64 + 18128;
loc_82525F30:
	// mr r10,r8
	ctx.r10.u64 = ctx.r8.u64;
	// mr r11,r7
	ctx.r11.u64 = ctx.r7.u64;
	// li r9,10
	ctx.r9.s64 = 10;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82525F40:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82525f40
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82525F40;
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r8,r8,40
	ctx.r8.s64 = ctx.r8.s64 + 40;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x82525f30
	if (!ctx.cr6.eq) goto loc_82525F30;
loc_82525F64:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// stw r4,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r4.u32);
	// mr r7,r4
	ctx.r7.u64 = ctx.r4.u64;
	// stw r30,4(r29)
	REX_STORE_U32(ctx.r29.u32 + 4, ctx.r30.u32);
	// mr r31,r28
	ctx.r31.u64 = ctx.r28.u64;
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// lwz r27,23752(r11)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// ble cr6,0x82526168
	if (!ctx.cr6.gt) goto loc_82526168;
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r30,r11,-24584
	ctx.r30.s64 = ctx.r11.s64 + -24584;
	// li r5,3
	ctx.r5.s64 = 3;
loc_82525F94:
	// lbz r8,0(r7)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r7.u32 + 0);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// mr r9,r28
	ctx.r9.u64 = ctx.r28.u64;
	// bne cr6,0x82526000
	if (!ctx.cr6.eq) goto loc_82526000;
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x82525fe0
	if (!ctx.cr6.gt) goto loc_82525FE0;
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
loc_82525FB4:
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lbz r26,0(r11)
	ctx.r26.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmpw cr6,r26,r8
	ctx.cr6.Compare<i32>(ctx.r26.s32, ctx.r8.s32, ctx.xer);
	// bne cr6,0x82525fcc
	if (!ctx.cr6.eq) goto loc_82525FCC;
	// stw r28,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r28.u32);
loc_82525FCC:
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// addi r10,r10,40
	ctx.r10.s64 = ctx.r10.s64 + 40;
	// cmpw cr6,r9,r11
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x82525fb4
	if (ctx.cr6.lt) goto loc_82525FB4;
loc_82525FE0:
	// lbz r10,1(r7)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r7.u32 + 1);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82526154
	if (ctx.cr6.eq) goto loc_82526154;
	// lbz r9,2(r7)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r7.u32 + 2);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x82526050
	if (ctx.cr6.eq) goto loc_82526050;
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// b 0x82526084
	goto loc_82526084;
loc_82526000:
	// lwz r10,4(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// ble cr6,0x8252603c
	if (!ctx.cr6.gt) goto loc_8252603C;
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
loc_82526010:
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lbz r26,0(r11)
	ctx.r26.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmpw cr6,r26,r8
	ctx.cr6.Compare<i32>(ctx.r26.s32, ctx.r8.s32, ctx.xer);
	// bne cr6,0x82526028
	if (!ctx.cr6.eq) goto loc_82526028;
	// stw r4,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r4.u32);
loc_82526028:
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// addi r10,r10,40
	ctx.r10.s64 = ctx.r10.s64 + 40;
	// cmpw cr6,r9,r11
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x82526010
	if (ctx.cr6.lt) goto loc_82526010;
loc_8252603C:
	// lbz r10,2(r7)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r7.u32 + 2);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825260d4
	if (ctx.cr6.eq) goto loc_825260D4;
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// b 0x82526108
	goto loc_82526108;
loc_82526050:
	// lbz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r7.u32 + 0);
	// cmplwi cr6,r11,24
	ctx.cr6.Compare<u32>(ctx.r11.u32, 24, ctx.xer);
	// bgt cr6,0x82526154
	if (ctx.cr6.gt) goto loc_82526154;
	// lbzx r11,r11,r30
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r30.u32);
	// cmpwi cr6,r11,23
	ctx.cr6.Compare<i32>(ctx.r11.s32, 23, ctx.xer);
	// bge cr6,0x8252607c
	if (!ctx.cr6.lt) goto loc_8252607C;
	// add r8,r27,r11
	ctx.r8.u64 = ctx.r27.u64 + ctx.r11.u64;
	// lbz r11,16345(r8)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r8.u32 + 16345);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// bne cr6,0x82526080
	if (!ctx.cr6.eq) goto loc_82526080;
loc_8252607C:
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
loc_82526080:
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
loc_82526084:
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x82526154
	if (ctx.cr6.eq) goto loc_82526154;
	// lwz r10,4(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// mr r9,r28
	ctx.r9.u64 = ctx.r28.u64;
	// lbz r8,0(r7)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r7.u32 + 0);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// ble cr6,0x82526154
	if (!ctx.cr6.gt) goto loc_82526154;
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
loc_825260A4:
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lbz r26,0(r11)
	ctx.r26.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmpw cr6,r26,r8
	ctx.cr6.Compare<i32>(ctx.r26.s32, ctx.r8.s32, ctx.xer);
	// bne cr6,0x825260bc
	if (!ctx.cr6.eq) goto loc_825260BC;
	// stw r5,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r5.u32);
loc_825260BC:
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// addi r10,r10,40
	ctx.r10.s64 = ctx.r10.s64 + 40;
	// cmpw cr6,r9,r11
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x825260a4
	if (ctx.cr6.lt) goto loc_825260A4;
	// b 0x82526154
	goto loc_82526154;
loc_825260D4:
	// lbz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r7.u32 + 0);
	// cmplwi cr6,r11,24
	ctx.cr6.Compare<u32>(ctx.r11.u32, 24, ctx.xer);
	// bgt cr6,0x82526154
	if (ctx.cr6.gt) goto loc_82526154;
	// lbzx r11,r11,r30
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r30.u32);
	// cmpwi cr6,r11,23
	ctx.cr6.Compare<i32>(ctx.r11.s32, 23, ctx.xer);
	// bge cr6,0x82526100
	if (!ctx.cr6.lt) goto loc_82526100;
	// add r9,r27,r11
	ctx.r9.u64 = ctx.r27.u64 + ctx.r11.u64;
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// lbz r8,16345(r9)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r9.u32 + 16345);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x82526104
	if (!ctx.cr6.eq) goto loc_82526104;
loc_82526100:
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
loc_82526104:
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
loc_82526108:
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x82526154
	if (ctx.cr6.eq) goto loc_82526154;
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// mr r9,r28
	ctx.r9.u64 = ctx.r28.u64;
	// lbz r8,0(r7)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r7.u32 + 0);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x82526154
	if (!ctx.cr6.gt) goto loc_82526154;
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
loc_82526128:
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lbz r26,0(r11)
	ctx.r26.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmpw cr6,r26,r8
	ctx.cr6.Compare<i32>(ctx.r26.s32, ctx.r8.s32, ctx.xer);
	// bne cr6,0x82526140
	if (!ctx.cr6.eq) goto loc_82526140;
	// stw r5,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r5.u32);
loc_82526140:
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// addi r10,r10,40
	ctx.r10.s64 = ctx.r10.s64 + 40;
	// cmpw cr6,r9,r11
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x82526128
	if (ctx.cr6.lt) goto loc_82526128;
loc_82526154:
	// lwz r10,4(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// addi r7,r7,40
	ctx.r7.s64 = ctx.r7.s64 + 40;
	// cmpw cr6,r31,r10
	ctx.cr6.Compare<i32>(ctx.r31.s32, ctx.r10.s32, ctx.xer);
	// blt cr6,0x82525f94
	if (ctx.cr6.lt) goto loc_82525F94;
loc_82526168:
	// mr r11,r6
	ctx.r11.u64 = ctx.r6.u64;
	// mr r9,r28
	ctx.r9.u64 = ctx.r28.u64;
	// li r10,25
	ctx.r10.s64 = 25;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_82526178:
	// stb r9,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r9.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// bdnz 0x82526178
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82526178;
	// lis r10,-32058
	ctx.r10.s64 = -2100953088;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// addi r9,r27,16322
	ctx.r9.s64 = ctx.r27.s64 + 16322;
	// addi r10,r10,-24556
	ctx.r10.s64 = ctx.r10.s64 + -24556;
loc_82526194:
	// lbzx r8,r9,r11
	ctx.r8.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r11.u32);
	// lbzx r7,r11,r10
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r11,23
	ctx.cr6.Compare<i32>(ctx.r11.s32, 23, ctx.xer);
	// stbx r8,r7,r6
	REX_STORE_U8(ctx.r7.u32 + ctx.r6.u32, ctx.r8.u8);
	// blt cr6,0x82526194
	if (ctx.cr6.lt) goto loc_82526194;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82541988) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82541990;
	__savegprlr_27(ctx, base);
	// stfd f31,-56(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -56, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// addi r30,r11,15168
	ctx.r30.s64 = ctx.r11.s64 + 15168;
	// lfs f31,-400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// lhz r11,36(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 36);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// addi r28,r11,19152
	ctx.r28.s64 = ctx.r11.s64 + 19152;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r31,r11,-10976
	ctx.r31.s64 = ctx.r11.s64 + -10976;
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// addi r27,r11,-18128
	ctx.r27.s64 = ctx.r11.s64 + -18128;
	// bne cr6,0x82541a20
	if (!ctx.cr6.eq) goto loc_82541A20;
	// lbz r11,1(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 1);
	// addi r9,r28,16
	ctx.r9.s64 = ctx.r28.s64 + 16;
	// li r4,1
	ctx.r4.s64 = 1;
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r7,r8,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r7,r9
	ctx.r3.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r9.u32);
	// bl 0x82540b80
	ctx.lr = 0x825419EC;
	sub_82540B80(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// bl 0x82543668
	ctx.lr = 0x82541A00;
	sub_82543668(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// bge cr6,0x82541a20
	if (!ctx.cr6.lt) goto loc_82541A20;
	// rlwinm r6,r11,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r5,r31,8
	ctx.r5.s64 = ctx.r31.s64 + 8;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stwx r29,r6,r5
	REX_STORE_U32(ctx.r6.u32 + ctx.r5.u32, ctx.r29.u32);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
loc_82541A20:
	// lhz r4,192(r30)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r30.u32 + 192);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// bne cr6,0x82541a80
	if (!ctx.cr6.eq) goto loc_82541A80;
	// lbz r11,157(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 157);
	// addi r3,r28,16
	ctx.r3.s64 = ctx.r28.s64 + 16;
	// li r4,1
	ctx.r4.s64 = 1;
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r10,r3
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r3.u32);
	// bl 0x82540b80
	ctx.lr = 0x82541A4C;
	sub_82540B80(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r27,16
	ctx.r4.s64 = ctx.r27.s64 + 16;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x82543668
	ctx.lr = 0x82541A60;
	sub_82543668(ctx, base);
	// lwz r11,40(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// bge cr6,0x82541a80
	if (!ctx.cr6.lt) goto loc_82541A80;
	// rlwinm r9,r11,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r8,r31,48
	ctx.r8.s64 = ctx.r31.s64 + 48;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stwx r30,r9,r8
	REX_STORE_U32(ctx.r9.u32 + ctx.r8.u32, ctx.r30.u32);
	// stw r11,40(r31)
	REX_STORE_U32(ctx.r31.u32 + 40, ctx.r11.u32);
loc_82541A80:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lfd f31,-56(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8254A518) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// mr r10,r4
	ctx.r10.u64 = ctx.r4.u64;
	// bgt cr6,0x8254a528
	if (ctx.cr6.gt) goto loc_8254A528;
	// neg r10,r4
	ctx.r10.s64 = static_cast<i64>(-ctx.r4.u64);
loc_8254A528:
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f0,4(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f12,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// fcmpu cr6,f0,f12
	ctx.cr6.Compare(ctx.f0.f64, ctx.f12.f64);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// beq cr6,0x8254a5a0
	if (ctx.cr6.eq) goto loc_8254A5A0;
	// fdivs f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 / ctx.f0.f64));
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// fctiwz f11,f0
	ctx.f11.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f11,0,r11
	REX_STORE_U32(ctx.r11.u32, ctx.f11.u32);
	// lwz r11,-16(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -16);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bgt cr6,0x8254a564
	if (ctx.cr6.gt) goto loc_8254A564;
loc_8254A560:
	// neg r11,r11
	ctx.r11.s64 = static_cast<i64>(-ctx.r11.u64);
loc_8254A564:
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// beq cr6,0x8254a584
	if (ctx.cr6.eq) goto loc_8254A584;
	// extsw r9,r4
	ctx.r9.s64 = ctx.r4.s32;
	// std r9,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r9.u64);
	// lfd f10,-16(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f9,f10
	ctx.f9.f64 = f64(ctx.f10.s64);
	// frsp f8,f9
	ctx.f8.f64 = f64(f32(ctx.f9.f64));
	// fdivs f12,f13,f8
	ctx.f12.f64 = f64(f32(ctx.f13.f64 / ctx.f8.f64));
loc_8254A584:
	// stfs f12,0(r3)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r3.u32 + 0, temp.u32);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x8254a5a8
	if (!ctx.cr6.eq) goto loc_8254A5A8;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x8254a5a8
	if (!ctx.cr6.eq) goto loc_8254A5A8;
loc_8254A598:
	// stw r11,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r11.u32);
	// blr 
	return;
loc_8254A5A0:
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x8254a560
	goto loc_8254A560;
loc_8254A5A8:
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// cmpw cr6,r10,r11
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x8254a598
	if (ctx.cr6.lt) goto loc_8254A598;
	// stw r10,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r10.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_825564C0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02ddc
	ctx.lr = 0x825564C8;
	__savegprlr_21(ctx, base);
	// stfd f30,-112(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -112, ctx.f30.u64);
	// stfd f31,-104(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -104, ctx.f31.u64);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// mr r23,r4
	ctx.r23.u64 = ctx.r4.u64;
	// mr r25,r7
	ctx.r25.u64 = ctx.r7.u64;
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// mr r22,r5
	ctx.r22.u64 = ctx.r5.u64;
	// lfs f30,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f30.f64 = f64(temp.f32);
	// mr r28,r6
	ctx.r28.u64 = ctx.r6.u64;
	// stfs f30,0(r23)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r23.u32 + 0, temp.u32);
	// mr r21,r8
	ctx.r21.u64 = ctx.r8.u64;
	// li r24,0
	ctx.r24.s64 = 0;
	// fmr f31,f30
	ctx.f31.f64 = ctx.f30.f64;
	// cmplwi cr6,r25,0
	ctx.cr6.Compare<u32>(ctx.r25.u32, 0, ctx.xer);
	// beq cr6,0x8255650c
	if (ctx.cr6.eq) goto loc_8255650C;
	// stfs f30,0(r25)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r25.u32 + 0, temp.u32);
loc_8255650C:
	// lwz r11,8(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 8);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82556654
	if (ctx.cr6.eq) goto loc_82556654;
	// lwz r31,12(r27)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x82556654
	if (ctx.cr6.eq) goto loc_82556654;
	// lwz r29,4(r27)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
	// li r26,0
	ctx.r26.s64 = 0;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// ble cr6,0x82556654
	if (!ctx.cr6.gt) goto loc_82556654;
loc_82556534:
	// lwz r30,20(r28)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r28.u32 + 20);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// bne cr6,0x82556558
	if (!ctx.cr6.eq) goto loc_82556558;
	// lbz r11,11(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 11);
	// cmpwi cr6,r11,15
	ctx.cr6.Compare<i32>(ctx.r11.s32, 15, ctx.xer);
	// blt cr6,0x825565e0
	if (ctx.cr6.lt) goto loc_825565E0;
	// cmpwi cr6,r11,254
	ctx.cr6.Compare<i32>(ctx.r11.s32, 254, ctx.xer);
	// beq cr6,0x825565e0
	if (ctx.cr6.eq) goto loc_825565E0;
loc_82556558:
	// cmpwi cr6,r30,1
	ctx.cr6.Compare<i32>(ctx.r30.s32, 1, ctx.xer);
	// bne cr6,0x82556570
	if (!ctx.cr6.eq) goto loc_82556570;
	// lbz r3,11(r31)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r31.u32 + 11);
	// bl 0x823127b0
	ctx.lr = 0x82556568;
	sub_823127B0(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x825565e0
	if (!ctx.cr6.eq) goto loc_825565E0;
loc_82556570:
	// cmpwi cr6,r30,2
	ctx.cr6.Compare<i32>(ctx.r30.s32, 2, ctx.xer);
	// bne cr6,0x82556584
	if (!ctx.cr6.eq) goto loc_82556584;
	// lbz r10,11(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 11);
	// cmplwi cr6,r10,10
	ctx.cr6.Compare<u32>(ctx.r10.u32, 10, ctx.xer);
	// beq cr6,0x825565e0
	if (ctx.cr6.eq) goto loc_825565E0;
loc_82556584:
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// stw r31,28(r28)
	REX_STORE_U32(ctx.r28.u32 + 28, ctx.r31.u32);
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x82556668
	ctx.lr = 0x825565A0;
	sub_82556668(ctx, base);
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// bne cr6,0x825565e0
	if (!ctx.cr6.eq) goto loc_825565E0;
	// lfs f0,80(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f30
	ctx.cr6.Compare(ctx.f0.f64, ctx.f30.f64);
	// ble cr6,0x825565e0
	if (!ctx.cr6.gt) goto loc_825565E0;
	// cmplwi cr6,r26,0
	ctx.cr6.Compare<u32>(ctx.r26.u32, 0, ctx.xer);
	// beq cr6,0x825565c4
	if (ctx.cr6.eq) goto loc_825565C4;
	// fcmpu cr6,f31,f0
	ctx.cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// ble cr6,0x825565e0
	if (!ctx.cr6.gt) goto loc_825565E0;
loc_825565C4:
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// lwz r24,84(r1)
	ctx.r24.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// fmr f31,f0
	ctx.f31.f64 = ctx.f0.f64;
	// mr r26,r31
	ctx.r26.u64 = ctx.r31.u64;
	// lvx128 v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_825565E0:
	// addi r31,r31,12
	ctx.r31.s64 = ctx.r31.s64 + 12;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// bne cr6,0x82556534
	if (!ctx.cr6.eq) goto loc_82556534;
	// cmplwi cr6,r26,0
	ctx.cr6.Compare<u32>(ctx.r26.u32, 0, ctx.xer);
	// beq cr6,0x82556654
	if (ctx.cr6.eq) goto loc_82556654;
	// stfs f31,0(r23)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r23.u32 + 0, temp.u32);
	// cmplwi cr6,r25,0
	ctx.cr6.Compare<u32>(ctx.r25.u32, 0, ctx.xer);
	// stw r24,0(r22)
	REX_STORE_U32(ctx.r22.u32 + 0, ctx.r24.u32);
	// beq cr6,0x82556634
	if (ctx.cr6.eq) goto loc_82556634;
	// lwz r3,16(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 16);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f2,104(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,96(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f1.f64 = f64(temp.f32);
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lfs f3,1116(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1116);
	ctx.f3.f64 = f64(temp.f32);
	// lwz r6,44(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 44);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x82556628;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f0,100(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f13,f0,f1
	ctx.f13.f64 = f64(f32(ctx.f0.f64 - ctx.f1.f64));
	// stfs f13,0(r25)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r25.u32 + 0, temp.u32);
loc_82556634:
	// cmplwi cr6,r21,0
	ctx.cr6.Compare<u32>(ctx.r21.u32, 0, ctx.xer);
	// beq cr6,0x82556640
	if (ctx.cr6.eq) goto loc_82556640;
	// stw r26,0(r21)
	REX_STORE_U32(ctx.r21.u32 + 0, ctx.r26.u32);
loc_82556640:
	// lbz r3,11(r26)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r26.u32 + 11);
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// lfd f30,-112(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -112);
	// lfd f31,-104(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -104);
	// b 0x82a02e2c
	__restgprlr_21(ctx, base);
	return;
loc_82556654:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// lfd f30,-112(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -112);
	// lfd f31,-104(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -104);
	// b 0x82a02e2c
	__restgprlr_21(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82567468) {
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
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r10,72(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 72);
	// lbz r11,-13977(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -13977);
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// bne cr6,0x825674b8
	if (!ctx.cr6.eq) goto loc_825674B8;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lbz r9,73(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 73);
	// addi r10,r10,23748
	ctx.r10.s64 = ctx.r10.s64 + 23748;
	// lbzx r8,r11,r10
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// cmplw cr6,r9,r8
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
	// bne cr6,0x825674b8
	if (!ctx.cr6.eq) goto loc_825674B8;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r7,6450(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 6450);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x825674c0
	if (ctx.cr6.eq) goto loc_825674C0;
loc_825674B8:
	// li r6,1
	ctx.r6.s64 = 1;
	// stw r6,44(r31)
	REX_STORE_U32(ctx.r31.u32 + 44, ctx.r6.u32);
loc_825674C0:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r5,68(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 68);
	// lwz r11,27120(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 27120);
	// cmplw cr6,r5,r11
	ctx.cr6.Compare<u32>(ctx.r5.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x825674dc
	if (ctx.cr6.eq) goto loc_825674DC;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82567518
	ctx.lr = 0x825674DC;
	sub_82567518(ctx, base);
loc_825674DC:
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// lis r3,0
	ctx.r3.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r11,r11,-12016
	ctx.r11.s64 = ctx.r11.s64 + -12016;
	// ori r10,r3,56925
	ctx.r10.u64 = ctx.r3.u64 | 56925;
	// stb r4,60(r31)
	REX_STORE_U8(ctx.r31.u32 + 60, ctx.r4.u8);
	// lbzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// extsb r9,r11
	ctx.r9.s64 = ctx.r11.s8;
	// stw r9,64(r31)
	REX_STORE_U32(ctx.r31.u32 + 64, ctx.r9.u32);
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

DEFINE_REX_FUNC(sub_82569E40) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02ddc
	ctx.lr = 0x82569E48;
	__savegprlr_21(ctx, base);
	// stfd f29,-120(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -120, ctx.f29.u64);
	// stfd f30,-112(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -112, ctx.f30.u64);
	// stfd f31,-104(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -104, ctx.f31.u64);
	// li r12,-160
	ctx.r12.s64 = -160;
	// stvx128 v126,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,-144
	ctx.r12.s64 = -144;
	// stvx128 v127,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stwu r1,-736(r1)
	ea = -736 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r31,-32025
	ctx.r31.s64 = -2098790400;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lwz r11,-5104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -5104);
	// stw r30,756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 756, ctx.r30.u32);
	// lwz r10,472(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 472);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq cr6,0x82569e94
	if (ctx.cr6.eq) goto loc_82569E94;
	// bl 0x823ec050
	ctx.lr = 0x82569E88;
	sub_823EC050(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x8256a4c0
	if (!ctx.cr6.eq) goto loc_8256A4C0;
	// lwz r11,-5104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -5104);
loc_82569E94:
	// lwz r9,472(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 472);
	// li r26,0
	ctx.r26.s64 = 0;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x82569ec0
	if (ctx.cr6.eq) goto loc_82569EC0;
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,-16536
	ctx.r11.s64 = ctx.r11.s64 + -16536;
	// lbz r8,53(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 53);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x82569ed4
	if (!ctx.cr6.eq) goto loc_82569ED4;
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// b 0x82569ed8
	goto loc_82569ED8;
loc_82569EC0:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r7,15168(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 15168);
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// beq cr6,0x82569ed8
	if (ctx.cr6.eq) goto loc_82569ED8;
loc_82569ED4:
	// li r11,1
	ctx.r11.s64 = 1;
loc_82569ED8:
	// lis r9,-32232
	ctx.r9.s64 = -2112356352;
	// rlwinm r10,r11,10,0,21
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 10) & 0xFFFFFC00;
	// subfic r11,r11,1
	ctx.xer.ca = ctx.r11.u32 <= 1;
	ctx.r11.u64 = static_cast<u64>(1) - ctx.r11.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r1,92
	ctx.r3.s64 = ctx.r1.s64 + 92;
	// lfs f31,-11580(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lis r9,-32229
	ctx.r9.s64 = -2112159744;
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// stfs f31,88(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// addi r29,r1,92
	ctx.r29.s64 = ctx.r1.s64 + 92;
	// addi r28,r1,88
	ctx.r28.s64 = ctx.r1.s64 + 88;
	// lfs f0,29348(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 29348);
	ctx.f0.f64 = f64(temp.f32);
	// rlwinm r9,r11,10,0,21
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 10) & 0xFFFFFC00;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// addi r27,r1,84
	ctx.r27.s64 = ctx.r1.s64 + 84;
	// addi r11,r11,6456
	ctx.r11.s64 = ctx.r11.s64 + 6456;
	// addi r25,r1,80
	ctx.r25.s64 = ctx.r1.s64 + 80;
	// addi r6,r11,24
	ctx.r6.s64 = ctx.r11.s64 + 24;
	// addi r5,r11,16
	ctx.r5.s64 = ctx.r11.s64 + 16;
	// addi r31,r11,24
	ctx.r31.s64 = ctx.r11.s64 + 24;
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// addi r24,r1,92
	ctx.r24.s64 = ctx.r1.s64 + 92;
	// lfsx f13,r10,r6
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r6.u32);
	ctx.f13.f64 = f64(temp.f32);
	// addi r23,r1,88
	ctx.r23.s64 = ctx.r1.s64 + 88;
	// lfsx f12,r10,r5
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r5.u32);
	ctx.f12.f64 = f64(temp.f32);
	// addi r22,r1,84
	ctx.r22.s64 = ctx.r1.s64 + 84;
	// stfs f13,84(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r21,r1,80
	ctx.r21.s64 = ctx.r1.s64 + 80;
	// stfs f12,80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// lvlx v8,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v7,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v8,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lfsx f10,r9,r11
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfsx f11,r9,r31
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + ctx.r31.u32);
	ctx.f11.f64 = f64(temp.f32);
	// vrlimi128 v13,v7,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f11,84(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f10,92(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lvlx v6,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltisw v13,1
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_set1_epi32(int(0x1)));
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v6,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// lvlx v5,0,r25
	temp.u32 = ctx.r25.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v5,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// lfs f30,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f30.f64 = f64(temp.f32);
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// vcfsx v13,v13,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v13.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// stfs f30,84(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f31,88(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// stfs f31,92(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v10,0,r24
	temp.u32 = ctx.r24.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v4,0,r23
	temp.u32 = ctx.r23.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v9,0,r22
	temp.u32 = ctx.r22.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v4,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// vor128 v126,v12,v12
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_load_si128((simde__m128i*)ctx.v12.u8));
	// lvlx v3,0,r21
	temp.u32 = ctx.r21.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v9,v3,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// vsubfp128 v0,v126,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// vor v11,v13,v13
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v13.u8));
	// vor128 v127,v10,v10
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v10.u8));
	// vmsum3fp128 v10,v127,v127
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v127.f32), 0xEF));
	// vmsum3fp128 v12,v0,v0
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v9,v127,v0
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// vrsqrtefp v0,v12
	simde_mm_store_ps(ctx.v0.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v12.f32))));
	// vmulfp128 v8,v12,v13
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vrsqrtefp v12,v10
	simde_mm_store_ps(ctx.v12.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v10.f32))));
	// vmulfp128 v10,v10,v13
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v7,v0,v0
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vmulfp128 v6,v12,v12
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vnmsubfp v13,v8,v7,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v7.f32)), simde_mm_load_ps(ctx.v13.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vnmsubfp v11,v10,v6,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v6.f32)), simde_mm_load_ps(ctx.v11.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v0,v0,v13,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v0.f32)));
	// vmaddfp v13,v12,v11,v12
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v12.f32)));
	// vmulfp128 v0,v13,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vmulfp128 v1,v9,v0
	simde_mm_store_ps(ctx.v1.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32)));
	// bl 0x82355718
	ctx.lr = 0x8256A038;
	sub_82355718(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lwz r9,28(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
	// lwz r8,20(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// li r12,-2
	ctx.r12.s64 = -2;
	// rlwinm r7,r9,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lfs f8,96(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f8.f64 = f64(temp.f32);
	// rldicr r12,r12,31,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 31) & 0xFFFFFFFFFFFFFFFF;
	// addi r6,r1,112
	ctx.r6.s64 = ctx.r1.s64 + 112;
	// lfd f0,-13880(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -13880);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fres f0,f0
	ctx.f0.f64 = f64(f32(1.0 / ctx.f0.f64));
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// stvx v1,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfd f13,-14936(r11)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r11.u32 + -14936);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f11,112(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f11.f64 = f64(temp.f32);
	// fneg f7,f11
	ctx.f7.u64 = ctx.f11.u64 ^ 0x8000000000000000;
	// lfd f12,-14904(r11)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// addi r31,r11,-3468
	ctx.r31.s64 = ctx.r11.s64 + -3468;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fsel f8,f8,f11,f7
	ctx.f8.f64 = ctx.f8.f64 >= 0.0 ? ctx.f11.f64 : ctx.f7.f64;
	// lfs f10,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f9,-9256(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9256);
	ctx.f9.f64 = f64(temp.f32);
	// lwzx r11,r7,r8
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r8.u32);
	// and r5,r11,r12
	ctx.r5.u64 = ctx.r11.u64 & ctx.r12.u64;
	// li r12,-2
	ctx.r12.s64 = -2;
	// rldicr r12,r12,31,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 31) & 0xFFFFFFFFFFFFFFFF;
	// and r4,r11,r12
	ctx.r4.u64 = ctx.r11.u64 & ctx.r12.u64;
	// std r5,112(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 112, ctx.r5.u64);
	// lfd f6,112(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 112);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fcfid f4,f6
	ctx.f4.f64 = f64(ctx.f6.s64);
	// std r4,128(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 128, ctx.r4.u64);
	// lfd f5,128(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 128);
	// fcfid f3,f5
	ctx.f3.f64 = f64(ctx.f5.s64);
	// frsp f2,f4
	ctx.f2.f64 = f64(f32(ctx.f4.f64));
	// frsp f1,f3
	ctx.f1.f64 = f64(f32(ctx.f3.f64));
	// fmuls f11,f2,f0
	ctx.f11.f64 = f64(f32(ctx.f2.f64 * ctx.f0.f64));
	// fmuls f0,f1,f0
	ctx.f0.f64 = f64(f32(ctx.f1.f64 * ctx.f0.f64));
	// fsel f11,f11,f11,f13
	ctx.f11.f64 = ctx.f11.f64 >= 0.0 ? ctx.f11.f64 : ctx.f13.f64;
	// fsel f0,f0,f0,f13
	ctx.f0.f64 = ctx.f0.f64 >= 0.0 ? ctx.f0.f64 : ctx.f13.f64;
	// fsubs f13,f11,f30
	ctx.f13.f64 = f64(f32(ctx.f11.f64 - ctx.f30.f64));
	// fsubs f7,f0,f30
	ctx.f7.f64 = f64(f32(ctx.f0.f64 - ctx.f30.f64));
	// fsel f13,f13,f12,f11
	ctx.f13.f64 = ctx.f13.f64 >= 0.0 ? ctx.f12.f64 : ctx.f11.f64;
	// fsel f0,f7,f12,f0
	ctx.f0.f64 = ctx.f7.f64 >= 0.0 ? ctx.f12.f64 : ctx.f0.f64;
	// lfs f12,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f12.f64 = f64(temp.f32);
	// fmsubs f6,f13,f10,f12
	ctx.f6.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f10.f64, -ctx.f12.f64)));
	// lfs f13,-9196(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9196);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmsubs f5,f0,f9,f13
	ctx.f5.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f9.f64, -ctx.f13.f64)));
	// lfs f0,-12448(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12448);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f1,f6,f8
	ctx.f1.f64 = f64(f32(ctx.f6.f64 + ctx.f8.f64));
	// fsubs f29,f5,f0
	ctx.f29.f64 = f64(f32(ctx.f5.f64 - ctx.f0.f64));
	// bl 0x82312358
	ctx.lr = 0x8256A114;
	sub_82312358(ctx, base);
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_8256A120:
	// ld r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r3.u32 + 0);
	// addi r3,r3,8
	ctx.r3.s64 = ctx.r3.s64 + 8;
	// std r11,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r11.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8256a120
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8256A120;
	// addi r3,r1,512
	ctx.r3.s64 = ctx.r1.s64 + 512;
	// fmr f1,f29
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f29.f64;
	// bl 0x82312288
	ctx.lr = 0x8256A140;
	sub_82312288(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8256A150:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8256a150
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8256A150;
	// addi r8,r1,240
	ctx.r8.s64 = ctx.r1.s64 + 240;
	// lfs f0,40(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 40);
	ctx.f0.f64 = f64(temp.f32);
	// addi r7,r1,208
	ctx.r7.s64 = ctx.r1.s64 + 208;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r6,r1,256
	ctx.r6.s64 = ctx.r1.s64 + 256;
	// addi r5,r1,224
	ctx.r5.s64 = ctx.r1.s64 + 224;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,160
	ctx.r3.s64 = ctx.r1.s64 + 160;
	// lvx128 v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,176
	ctx.r11.s64 = ctx.r1.s64 + 176;
	// lvx128 v9,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// addi r10,r1,192
	ctx.r10.s64 = ctx.r1.s64 + 192;
	// vmrglw v7,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// lvx128 v8,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r3,r11,31056
	ctx.r3.s64 = ctx.r11.s64 + 31056;
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// lvx128 v10,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v10,v10,v11
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vspltw128 v13,v127,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x55));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw v7,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v6,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v0,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v12,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v10,v27,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vspltw128 v5,v127,1
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0xAA));
	// vmrghw v0,v0,v8
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v12,v12,v10
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v9,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vspltw128 v4,v127,0
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0xFF));
	// vmaddfp v0,v0,v13,v12
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v12.f32)));
	// vmrghw v11,v11,v9
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v9,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmaddfp v13,v5,v11,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v0.f32)));
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmaddfp v13,v4,v9,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v0,v13,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f31,108(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// bl 0x8276b5f0
	ctx.lr = 0x8256A27C;
	sub_8276B5F0(ctx, base);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stfs f31,88(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r7,r1,84
	ctx.r7.s64 = ctx.r1.s64 + 84;
	// addi r6,r1,92
	ctx.r6.s64 = ctx.r1.s64 + 92;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r1,88
	ctx.r4.s64 = ctx.r1.s64 + 88;
	// lfs f0,7696(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 7696);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lfs f0,-24992(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24992);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f1,92(r1)
	temp.f32 = f32(ctx.f1.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lvlx v0,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vor128 v127,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// bl 0x82569cc0
	ctx.lr = 0x8256A2D4;
	sub_82569CC0(ctx, base);
	// lwz r9,0(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r8,-1
	ctx.r8.s64 = -1;
	// stw r3,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r3.u32);
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// addi r10,r9,228
	ctx.r10.s64 = ctx.r9.s64 + 228;
loc_8256A2E8:
	// lwz r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// cmplwi cr6,r3,4
	ctx.cr6.Compare<u32>(ctx.r3.u32, 4, ctx.xer);
	// beq cr6,0x8256a308
	if (ctx.cr6.eq) goto loc_8256A308;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,240
	ctx.r10.s64 = ctx.r10.s64 + 240;
	// cmplwi cr6,r11,5
	ctx.cr6.Compare<u32>(ctx.r11.u32, 5, ctx.xer);
	// blt cr6,0x8256a2e8
	if (ctx.cr6.lt) goto loc_8256A2E8;
	// b 0x8256a314
	goto loc_8256A314;
loc_8256A308:
	// mr r8,r11
	ctx.r8.u64 = ctx.r11.u64;
	// cmpwi cr6,r11,-1
	ctx.cr6.Compare<i32>(ctx.r11.s32, -1, ctx.xer);
	// bne cr6,0x8256a37c
	if (!ctx.cr6.eq) goto loc_8256A37C;
loc_8256A314:
	// lwz r10,216(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 216);
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8256a32c
	if (ctx.cr6.eq) goto loc_8256A32C;
	// mr r8,r26
	ctx.r8.u64 = ctx.r26.u64;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_8256A32C:
	// lwz r10,456(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 456);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bge cr6,0x8256a340
	if (!ctx.cr6.lt) goto loc_8256A340;
	// li r8,1
	ctx.r8.s64 = 1;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_8256A340:
	// lwz r10,696(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 696);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bge cr6,0x8256a354
	if (!ctx.cr6.lt) goto loc_8256A354;
	// li r8,2
	ctx.r8.s64 = 2;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_8256A354:
	// lwz r10,936(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 936);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bge cr6,0x8256a368
	if (!ctx.cr6.lt) goto loc_8256A368;
	// li r8,3
	ctx.r8.s64 = 3;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_8256A368:
	// lwz r10,1176(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 1176);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bge cr6,0x8256a378
	if (!ctx.cr6.lt) goto loc_8256A378;
	// li r8,4
	ctx.r8.s64 = 4;
loc_8256A378:
	// mr r11,r8
	ctx.r11.u64 = ctx.r8.u64;
loc_8256A37C:
	// addi r3,r1,272
	ctx.r3.s64 = ctx.r1.s64 + 272;
	// stw r11,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r11.u32);
	// bl 0x82568d70
	ctx.lr = 0x8256A388;
	sub_82568D70(ctx, base);
	// addi r9,r1,92
	ctx.r9.s64 = ctx.r1.s64 + 92;
	// addi r8,r1,88
	ctx.r8.s64 = ctx.r1.s64 + 88;
	// stfs f31,84(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// stfs f30,80(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r6,r1,84
	ctx.r6.s64 = ctx.r1.s64 + 84;
	// stfs f30,88(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r5,r1,272
	ctx.r5.s64 = ctx.r1.s64 + 272;
	// stfs f30,92(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lwz r29,756(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 756);
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lwz r9,128(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// stvx128 v126,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,304
	ctx.r4.s64 = ctx.r1.s64 + 304;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvx128 v10,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mulli r30,r9,240
	ctx.r30.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(240));
	// lwz r28,112(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	// stvx128 v127,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r11,r1,320
	ctx.r11.s64 = ctx.r1.s64 + 320;
	// li r8,960
	ctx.r8.s64 = 960;
	// stvx v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r10,r1,336
	ctx.r10.s64 = ctx.r1.s64 + 336;
	// add r31,r30,r11
	ctx.r31.u64 = ctx.r30.u64 + ctx.r11.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r8,484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 484, ctx.r8.u32);
	// stw r28,496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 496, ctx.r28.u32);
	// bl 0x82569380
	ctx.lr = 0x8256A418;
	sub_82569380(ctx, base);
	// addi r4,r1,272
	ctx.r4.s64 = ctx.r1.s64 + 272;
	// lwz r27,236(r31)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 236);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82569440
	ctx.lr = 0x8256A428;
	sub_82569440(ctx, base);
	// addi r7,r31,16
	ctx.r7.s64 = ctx.r31.s64 + 16;
	// lvx128 v9,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r27,236(r31)
	REX_STORE_U32(ctx.r31.u32 + 236, ctx.r27.u32);
	// stfs f30,208(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 208, temp.u32);
	// cmplwi cr6,r28,10
	ctx.cr6.Compare<u32>(ctx.r28.u32, 10, ctx.xer);
	// stfs f31,232(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 232, temp.u32);
	// stw r26,228(r31)
	REX_STORE_U32(ctx.r31.u32 + 228, ctx.r26.u32);
	// stw r26,216(r31)
	REX_STORE_U32(ctx.r31.u32 + 216, ctx.r26.u32);
	// stvx v9,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r26,220(r31)
	REX_STORE_U32(ctx.r31.u32 + 220, ctx.r26.u32);
	// bgt cr6,0x8256a4b0
	if (ctx.cr6.gt) goto loc_8256A4B0;
	// lis r12,-32169
	ctx.r12.s64 = -2108227584;
	// addi r12,r12,-23444
	ctx.r12.s64 = ctx.r12.s64 + -23444;
	// rlwinm r0,r28,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r28.u32) {
	case 0:
		goto loc_8256A498;
	case 1:
		goto loc_8256A498;
	case 2:
		goto loc_8256A498;
	case 3:
		goto loc_8256A4B0;
	case 4:
		goto loc_8256A4B0;
	case 5:
		goto loc_8256A4B0;
	case 6:
		goto loc_8256A4B0;
	case 7:
		goto loc_8256A4B0;
	case 8:
		goto loc_8256A4B0;
	case 9:
		goto loc_8256A4A0;
	case 10:
		goto loc_8256A4A8;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_8256A498:
	// li r4,322
	ctx.r4.s64 = 322;
	// b 0x8256a4b4
	goto loc_8256A4B4;
loc_8256A4A0:
	// li r4,326
	ctx.r4.s64 = 326;
	// b 0x8256a4b4
	goto loc_8256A4B4;
loc_8256A4A8:
	// li r4,327
	ctx.r4.s64 = 327;
	// b 0x8256a4b4
	goto loc_8256A4B4;
loc_8256A4B0:
	// li r4,320
	ctx.r4.s64 = 320;
loc_8256A4B4:
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// add r3,r30,r11
	ctx.r3.u64 = ctx.r30.u64 + ctx.r11.u64;
	// bl 0x825692f0
	ctx.lr = 0x8256A4C0;
	sub_825692F0(ctx, base);
loc_8256A4C0:
	// addi r1,r1,736
	ctx.r1.s64 = ctx.r1.s64 + 736;
	// li r0,-160
	ctx.r0.s64 = -160;
	// lvx128 v126,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r0,-144
	ctx.r0.s64 = -144;
	// lvx128 v127,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfd f29,-120(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f29.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -120);
	// lfd f30,-112(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -112);
	// lfd f31,-104(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -104);
	// b 0x82a02e2c
	__restgprlr_21(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_825DA540) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x825DA548;
	__savegprlr_26(ctx, base);
	// stfd f31,-64(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -64, ctx.f31.u64);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r10,r1,92
	ctx.r10.s64 = ctx.r1.s64 + 92;
	// addi r26,r11,-3364
	ctx.r26.s64 = ctx.r11.s64 + -3364;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r9,r1,84
	ctx.r9.s64 = ctx.r1.s64 + 84;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// lfs f7,-8216(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + -8216);
	ctx.f7.f64 = f64(temp.f32);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lfs f0,6452(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 6452);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// stfs f7,88(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// addi r4,r1,88
	ctx.r4.s64 = ctx.r1.s64 + 88;
	// addi r3,r1,92
	ctx.r3.s64 = ctx.r1.s64 + 92;
	// lfs f0,26896(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 26896);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lfs f0,14964(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 14964);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r9,-31997
	ctx.r9.s64 = -2096955392;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lfs f0,5144(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 5144);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r11,r11,13808
	ctx.r11.s64 = ctx.r11.s64 + 13808;
	// lfs f0,4240(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 4240);
	ctx.f0.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r10,-31930
	ctx.r10.s64 = -2092564480;
	// lfs f0,26572(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 26572);
	ctx.f0.f64 = f64(temp.f32);
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// stfs f7,92(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,1008
	ctx.r11.s64 = ctx.r11.s64 + 1008;
	// addi r8,r10,-5808
	ctx.r8.s64 = ctx.r10.s64 + -5808;
	// li r10,8
	ctx.r10.s64 = 8;
	// li r12,-12768
	ctx.r12.s64 = -12768;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_825DA638:
	// ld r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r9.u32 + 0);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// std r11,0(r8)
	REX_STORE_U64(ctx.r8.u32 + 0, ctx.r11.u64);
	// addi r8,r8,8
	ctx.r8.s64 = ctx.r8.s64 + 8;
	// bdnz 0x825da638
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_825DA638;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-31930
	ctx.r10.s64 = -2092564480;
	// addi r11,r11,26576
	ctx.r11.s64 = ctx.r11.s64 + 26576;
	// addi r10,r10,-9984
	ctx.r10.s64 = ctx.r10.s64 + -9984;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_825DA664:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x825da664
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_825DA664;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r11,24504(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24504);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x825da9f0
	if (!ctx.cr6.eq) goto loc_825DA9F0;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r28,7995(r11)
	ctx.r28.u64 = REX_LOAD_U8(ctx.r11.u32 + 7995);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// addi r30,r11,27012
	ctx.r30.s64 = ctx.r11.s64 + 27012;
	// bne cr6,0x825da728
	if (!ctx.cr6.eq) goto loc_825DA728;
	// lfs f0,428(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 428);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f13,-30520(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + -30520);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f13,f0,f13
	ctx.f13.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// lfs f0,432(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 432);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f12,-24816(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + -24816);
	ctx.f12.f64 = f64(temp.f32);
	// fsubs f12,f0,f12
	ctx.f12.f64 = f64(f32(ctx.f0.f64 - ctx.f12.f64));
	// lfs f0,440(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 440);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f11,-2536(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + -2536);
	ctx.f11.f64 = f64(temp.f32);
	// fsubs f11,f0,f11
	ctx.f11.f64 = f64(f32(ctx.f0.f64 - ctx.f11.f64));
	// lfs f0,444(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 444);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f10,0(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 0);
	ctx.f10.f64 = f64(temp.f32);
	// fsubs f10,f0,f10
	ctx.f10.f64 = f64(f32(ctx.f0.f64 - ctx.f10.f64));
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f9,436(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 436);
	ctx.f9.f64 = f64(temp.f32);
	// fadds f4,f9,f0
	ctx.f4.f64 = f64(f32(ctx.f9.f64 + ctx.f0.f64));
	// lfs f8,448(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 448);
	ctx.f8.f64 = f64(temp.f32);
	// fadds f1,f8,f0
	ctx.f1.f64 = f64(f32(ctx.f8.f64 + ctx.f0.f64));
	// fadds f6,f13,f0
	ctx.f6.f64 = f64(f32(ctx.f13.f64 + ctx.f0.f64));
	// fadds f5,f12,f0
	ctx.f5.f64 = f64(f32(ctx.f12.f64 + ctx.f0.f64));
	// fadds f3,f11,f0
	ctx.f3.f64 = f64(f32(ctx.f11.f64 + ctx.f0.f64));
	// fadds f2,f10,f0
	ctx.f2.f64 = f64(f32(ctx.f10.f64 + ctx.f0.f64));
	// fsel f0,f13,f13,f6
	ctx.f0.f64 = ctx.f13.f64 >= 0.0 ? ctx.f13.f64 : ctx.f6.f64;
	// stfs f0,428(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 428, temp.u32);
	// fsel f0,f12,f12,f5
	ctx.f0.f64 = ctx.f12.f64 >= 0.0 ? ctx.f12.f64 : ctx.f5.f64;
	// stfs f0,432(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 432, temp.u32);
	// fsel f0,f9,f9,f4
	ctx.f0.f64 = ctx.f9.f64 >= 0.0 ? ctx.f9.f64 : ctx.f4.f64;
	// stfs f0,436(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 436, temp.u32);
	// fsel f0,f11,f11,f3
	ctx.f0.f64 = ctx.f11.f64 >= 0.0 ? ctx.f11.f64 : ctx.f3.f64;
	// stfs f0,440(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 440, temp.u32);
	// fsel f0,f10,f10,f2
	ctx.f0.f64 = ctx.f10.f64 >= 0.0 ? ctx.f10.f64 : ctx.f2.f64;
	// stfs f0,444(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 444, temp.u32);
	// fsel f0,f8,f8,f1
	ctx.f0.f64 = ctx.f8.f64 >= 0.0 ? ctx.f8.f64 : ctx.f1.f64;
	// stfs f0,448(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 448, temp.u32);
loc_825DA728:
	// li r29,0
	ctx.r29.s64 = 0;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x825da7b0
	if (!ctx.cr6.eq) goto loc_825DA7B0;
	// lwz r11,472(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 472);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// stw r11,472(r30)
	REX_STORE_U32(ctx.r30.u32 + 472, ctx.r11.u32);
	// ble cr6,0x825da76c
	if (!ctx.cr6.gt) goto loc_825DA76C;
	// lwz r11,464(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 464);
	// mr r10,r29
	ctx.r10.u64 = ctx.r29.u64;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r11,18
	ctx.cr6.Compare<i32>(ctx.r11.s32, 18, ctx.xer);
	// stw r10,472(r30)
	REX_STORE_U32(ctx.r30.u32 + 472, ctx.r10.u32);
	// stw r11,464(r30)
	REX_STORE_U32(ctx.r30.u32 + 464, ctx.r11.u32);
	// blt cr6,0x825da76c
	if (ctx.cr6.lt) goto loc_825DA76C;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// stw r11,464(r30)
	REX_STORE_U32(ctx.r30.u32 + 464, ctx.r11.u32);
loc_825DA76C:
	// lwz r11,476(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 476);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// stw r11,476(r30)
	REX_STORE_U32(ctx.r30.u32 + 476, ctx.r11.u32);
	// ble cr6,0x825da7a4
	if (!ctx.cr6.gt) goto loc_825DA7A4;
	// lwz r11,468(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 468);
	// mr r10,r29
	ctx.r10.u64 = ctx.r29.u64;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r11,18
	ctx.cr6.Compare<i32>(ctx.r11.s32, 18, ctx.xer);
	// stw r10,476(r30)
	REX_STORE_U32(ctx.r30.u32 + 476, ctx.r10.u32);
	// stw r11,468(r30)
	REX_STORE_U32(ctx.r30.u32 + 468, ctx.r11.u32);
	// blt cr6,0x825da7a4
	if (ctx.cr6.lt) goto loc_825DA7A4;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// stw r11,468(r30)
	REX_STORE_U32(ctx.r30.u32 + 468, ctx.r11.u32);
loc_825DA7A4:
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x825da7b0
	if (!ctx.cr6.eq) goto loc_825DA7B0;
	// bl 0x825e91d0
	ctx.lr = 0x825DA7B0;
	sub_825E91D0(ctx, base);
loc_825DA7B0:
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// addi r10,r11,-16880
	ctx.r10.s64 = ctx.r11.s64 + -16880;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f31,27252(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 27252);
	ctx.f31.f64 = f64(temp.f32);
	// bne cr6,0x825da880
	if (!ctx.cr6.eq) goto loc_825DA880;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,484(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 484);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-14364(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14364);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,484(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 484, temp.u32);
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// ble cr6,0x825da7e8
	if (!ctx.cr6.gt) goto loc_825DA7E8;
	// stfs f7,484(r30)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r30.u32 + 484, temp.u32);
loc_825DA7E8:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,488(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 488);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-14368(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14368);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,488(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 488, temp.u32);
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// ble cr6,0x825da808
	if (!ctx.cr6.gt) goto loc_825DA808;
	// stfs f7,488(r30)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r30.u32 + 488, temp.u32);
loc_825DA808:
	// lwz r11,-188(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + -188);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x825da81c
	if (ctx.cr6.lt) goto loc_825DA81C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-188(r10)
	REX_STORE_U32(ctx.r10.u32 + -188, ctx.r11.u32);
loc_825DA81C:
	// cmplwi cr6,r11,100
	ctx.cr6.Compare<u32>(ctx.r11.u32, 100, ctx.xer);
	// blt cr6,0x825da82c
	if (ctx.cr6.lt) goto loc_825DA82C;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stw r11,-188(r10)
	REX_STORE_U32(ctx.r10.u32 + -188, ctx.r11.u32);
loc_825DA82C:
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x825da880
	if (!ctx.cr6.eq) goto loc_825DA880;
	// li r27,23
	ctx.r27.s64 = 23;
	// addi r28,r10,4
	ctx.r28.s64 = ctx.r10.s64 + 4;
	// b 0x825da844
	goto loc_825DA844;
loc_825DA840:
	// lfs f7,-8216(r26)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + -8216);
	ctx.f7.f64 = f64(temp.f32);
loc_825DA844:
	// lfs f0,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,4(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 + ctx.f0.f64));
	// stfs f0,0(r28)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r28.u32 + 0, temp.u32);
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// ble cr6,0x825da860
	if (!ctx.cr6.gt) goto loc_825DA860;
	// stfs f7,0(r28)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r28.u32 + 0, temp.u32);
loc_825DA860:
	// lfs f1,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82a00130
	ctx.lr = 0x825DA868;
	sub_82A00130(ctx, base);
	// addi r27,r27,-1
	ctx.r27.s64 = ctx.r27.s64 + -1;
	// frsp f12,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f12.f64 = f64(f32(ctx.f1.f64));
	// stfs f12,12(r28)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r28.u32 + 12, temp.u32);
	// addi r28,r28,48
	ctx.r28.s64 = ctx.r28.s64 + 48;
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x825da840
	if (!ctx.cr6.eq) goto loc_825DA840;
loc_825DA880:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x825ea290
	ctx.lr = 0x825DA888;
	sub_825EA290(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x825dff08
	ctx.lr = 0x825DA890;
	sub_825DFF08(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x825e6c90
	ctx.lr = 0x825DA898;
	sub_825E6C90(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x825dde08
	ctx.lr = 0x825DA8A0;
	sub_825DDE08(ctx, base);
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r8,-13249(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + -13249);
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// bne cr6,0x825da8bc
	if (!ctx.cr6.eq) goto loc_825DA8BC;
	// bl 0x825dcd20
	ctx.lr = 0x825DA8BC;
	sub_825DCD20(ctx, base);
loc_825DA8BC:
	// bl 0x823ebfd0
	ctx.lr = 0x825DA8C0;
	sub_823EBFD0(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825da93c
	if (ctx.cr6.eq) goto loc_825DA93C;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// mr r10,r29
	ctx.r10.u64 = ctx.r29.u64;
	// addi r11,r11,-11308
	ctx.r11.s64 = ctx.r11.s64 + -11308;
	// stw r29,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r29.u32);
	// stw r29,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r29.u32);
	// stw r29,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r29.u32);
	// stw r29,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r29.u32);
	// stb r10,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r10.u8);
	// lbz r10,748(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 748);
	// stb r10,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r10.u8);
	// lbz r10,749(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 749);
	// stb r29,748(r31)
	REX_STORE_U8(ctx.r31.u32 + 748, ctx.r29.u8);
	// stb r10,1(r11)
	REX_STORE_U8(ctx.r11.u32 + 1, ctx.r10.u8);
	// lbz r10,750(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 750);
	// stb r10,2(r11)
	REX_STORE_U8(ctx.r11.u32 + 2, ctx.r10.u8);
	// lbz r10,751(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 751);
	// stb r10,3(r11)
	REX_STORE_U8(ctx.r11.u32 + 3, ctx.r10.u8);
	// lbz r10,752(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 752);
	// stb r10,4(r11)
	REX_STORE_U8(ctx.r11.u32 + 4, ctx.r10.u8);
	// lbz r10,753(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 753);
	// stb r10,5(r11)
	REX_STORE_U8(ctx.r11.u32 + 5, ctx.r10.u8);
	// lbz r10,754(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 754);
	// stb r10,6(r11)
	REX_STORE_U8(ctx.r11.u32 + 6, ctx.r10.u8);
	// lbz r10,755(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 755);
	// stb r10,7(r11)
	REX_STORE_U8(ctx.r11.u32 + 7, ctx.r10.u8);
	// lbz r10,756(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 756);
	// stb r10,8(r11)
	REX_STORE_U8(ctx.r11.u32 + 8, ctx.r10.u8);
	// lbz r10,757(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 757);
	// stb r10,9(r11)
	REX_STORE_U8(ctx.r11.u32 + 9, ctx.r10.u8);
loc_825DA93C:
	// bl 0x82568598
	ctx.lr = 0x825DA940;
	sub_82568598(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825da9f0
	if (ctx.cr6.eq) goto loc_825DA9F0;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lwz r11,-10200(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -10200);
	// addi r11,r11,36
	ctx.r11.s64 = ctx.r11.s64 + 36;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825da9f0
	if (ctx.cr6.eq) goto loc_825DA9F0;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r8,r29
	ctx.r8.u64 = ctx.r29.u64;
	// li r9,32
	ctx.r9.s64 = 32;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_825DA96C:
	// stb r8,0(r10)
	REX_STORE_U8(ctx.r10.u32 + 0, ctx.r8.u8);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// bdnz 0x825da96c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_825DA96C;
	// stb r29,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r29.u8);
	// lbz r7,748(r31)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r31.u32 + 748);
	// stb r7,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r7.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lbz r6,749(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 749);
	// stb r29,748(r31)
	REX_STORE_U8(ctx.r31.u32 + 748, ctx.r29.u8);
	// stb r6,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r6.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lbz r5,750(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 750);
	// stb r5,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r5.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lbz r4,751(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 751);
	// stb r4,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r4.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lbz r3,752(r31)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r31.u32 + 752);
	// stb r3,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r3.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lbz r10,753(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 753);
	// stb r10,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r10.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lbz r9,754(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 754);
	// stb r9,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r9.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lbz r8,755(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 755);
	// stb r8,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r8.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lbz r7,756(r31)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r31.u32 + 756);
	// stb r7,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r7.u8);
	// lbz r6,757(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 757);
	// stb r6,1(r11)
	REX_STORE_U8(ctx.r11.u32 + 1, ctx.r6.u8);
loc_825DA9F0:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// lfd f31,-64(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_825FC950) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x825FC958;
	__savegprlr_27(ctx, base);
	// stfd f30,-64(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -64, ctx.f30.u64);
	// stfd f31,-56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -56, ctx.f31.u64);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// lfs f12,92(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 92);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f0,96(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 96);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	ctx.cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// bso cr6,0x825fc980
	if (ctx.cr6.so) goto loc_825FC980;
	// bge cr6,0x825fcb8c
	if (!ctx.cr6.lt) goto loc_825FCB8C;
loc_825FC980:
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f0,100(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 100);
	ctx.f0.f64 = f64(temp.f32);
	// addi r28,r11,-5900
	ctx.r28.s64 = ctx.r11.s64 + -5900;
	// lfs f13,-5680(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + -5680);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x825fc9bc
	if (!ctx.cr6.gt) goto loc_825FC9BC;
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// stfs f13,76(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 76, temp.u32);
	// lfs f12,-24724(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24724);
	ctx.f12.f64 = f64(temp.f32);
	// fsubs f12,f0,f12
	ctx.f12.f64 = f64(f32(ctx.f0.f64 - ctx.f12.f64));
	// stfs f12,100(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 100, temp.u32);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// lfd f30,-64(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// lfd f31,-56(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_825FC9BC:
	// lwz r11,104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// lis r29,-32061
	ctx.r29.s64 = -2101149696;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f0,-24724(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + -24724);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f30,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f30.f64 = f64(temp.f32);
	// beq cr6,0x825fc9e4
	if (ctx.cr6.eq) goto loc_825FC9E4;
	// fadds f11,f12,f0
	ctx.f11.f64 = f64(f32(ctx.f12.f64 + ctx.f0.f64));
	// stfs f11,92(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 92, temp.u32);
	// b 0x825fc9e8
	goto loc_825FC9E8;
loc_825FC9E4:
	// stfs f30,92(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 92, temp.u32);
loc_825FC9E8:
	// addi r10,r31,16
	ctx.r10.s64 = ctx.r31.s64 + 16;
	// vspltisw v13,1
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_set1_epi32(int(0x1)));
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// lvx128 v0,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r31,32
	ctx.r11.s64 = ctx.r31.s64 + 32;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// vspltisw v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_set1_epi32(int(0x0)));
	// vcfsx v11,v13,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v11.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v13.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r7,r31,48
	ctx.r7.s64 = ctx.r31.s64 + 48;
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,96
	ctx.r6.s64 = ctx.r1.s64 + 96;
	// lvlx v9,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32233
	ctx.r10.s64 = -2112421888;
	// vspltw v13,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// lvx128 v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,80(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// vor v6,v10,v10
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_load_si128((simde__m128i*)ctx.v10.u8));
	// lvx128 v8,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r30,r10,-3428
	ctx.r30.s64 = ctx.r10.s64 + -3428;
	// vmulfp128 v13,v10,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32)));
	// lfs f13,0(r30)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// vaddfp v7,v0,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v7,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmulfp128 v0,v8,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vaddfp v5,v6,v0
	simde_mm_store_ps(ctx.v5.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v5,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v0,v0,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v10,v0,v11
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vcmpeqfp v12,v0,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32)));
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
	// lfs f10,96(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f10.f64 = f64(temp.f32);
	// fcmpu cr6,f10,f13
	ctx.cr6.Compare(ctx.f10.f64, ctx.f13.f64);
	// ble cr6,0x825fcac8
	if (!ctx.cr6.gt) goto loc_825FCAC8;
	// lis r10,-32234
	ctx.r10.s64 = -2112487424;
	// fsubs f9,f30,f0
	ctx.f9.f64 = f64(f32(ctx.f30.f64 - ctx.f0.f64));
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lvx128 v4,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,19748(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 19748);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f13,-14136(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14136);
	ctx.f13.f64 = f64(temp.f32);
	// fmadds f8,f9,f0,f13
	ctx.f8.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f0.f64, ctx.f13.f64)));
	// stfs f8,80(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmulfp128 v3,v4,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v3.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v3,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_825FCAC8:
	// bl 0x8276b770
	ctx.lr = 0x825FCACC;
	sub_8276B770(ctx, base);
	// lwz r4,52(r27)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r27.u32 + 52);
	// lfs f0,-24724(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + -24724);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// divwu r11,r3,r4
	ctx.r11.u64 = static_cast<u32>(ctx.r4.u32 ? ctx.r3.u32 / ctx.r4.u32 : 0);
	// lfs f7,92(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 92);
	ctx.f7.f64 = f64(temp.f32);
	// fmuls f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// lfs f6,96(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 96);
	ctx.f6.f64 = f64(temp.f32);
	// mullw r10,r11,r4
	ctx.r10.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r4.s32);
	// fdivs f31,f7,f6
	ctx.f31.f64 = f64(f32(ctx.f7.f64 / ctx.f6.f64));
	// lfs f5,84(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 84);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f4,88(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 88);
	ctx.f4.f64 = f64(temp.f32);
	// lfs f13,-40(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + -40);
	ctx.f13.f64 = f64(temp.f32);
	// subf r9,r10,r3
	ctx.r9.u64 = ctx.r3.u64 - ctx.r10.u64;
	// fadds f3,f0,f5
	ctx.f3.f64 = f64(f32(ctx.f0.f64 + ctx.f5.f64));
	// fadds f2,f0,f4
	ctx.f2.f64 = f64(f32(ctx.f0.f64 + ctx.f4.f64));
	// stfs f3,84(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 84, temp.u32);
	// stfs f2,88(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 88, temp.u32);
	// fmuls f1,f31,f13
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f13.f64));
	// twllei r4,0
	if (ctx.r4.s32 == 0 || ctx.r4.u32 < 0u) ppc_trap(ctx, base, 0);
	// stw r9,116(r31)
	REX_STORE_U32(ctx.r31.u32 + 116, ctx.r9.u32);
	// bl 0x82a00208
	ctx.lr = 0x825FCB20;
	sub_82A00208(ctx, base);
	// frsp f11,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f11.f64 = f64(f32(ctx.f1.f64));
	// lfs f13,92(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 92);
	ctx.f13.f64 = f64(temp.f32);
	// fctidz f12,f13
	ctx.f12.s64 = std::isnan(ctx.f13.f64) ? i64(0x8000000000000000ULL) : (ctx.f13.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f13.f64));
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// lfs f0,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfiwx f12,0,r8
	REX_STORE_U32(ctx.r8.u32, ctx.f12.u32);
	// lwz r7,80(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// clrlwi r6,r7,31
	ctx.r6.u64 = ctx.r7.u32 & 0x1;
	// fsubs f13,f30,f11
	ctx.f13.f64 = f64(f32(ctx.f30.f64 - ctx.f11.f64));
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// fadds f10,f13,f31
	ctx.f10.f64 = f64(f32(ctx.f13.f64 + ctx.f31.f64));
	// lfs f13,-14740(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14740);
	ctx.f13.f64 = f64(temp.f32);
	// fnmsubs f0,f10,f0,f30
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f10.f64, ctx.f0.f64, -ctx.f30.f64)));
	// beq cr6,0x825fcb68
	if (ctx.cr6.eq) goto loc_825FCB68;
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// b 0x825fcb6c
	goto loc_825FCB6C;
loc_825FCB68:
	// fsubs f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
loc_825FCB6C:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f13,-14936(r11)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r11.u32 + -14936);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fsel f0,f0,f0,f13
	ctx.f0.f64 = ctx.f0.f64 >= 0.0 ? ctx.f0.f64 : ctx.f13.f64;
	// lfd f12,-14904(r11)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// fsubs f9,f0,f30
	ctx.f9.f64 = f64(f32(ctx.f0.f64 - ctx.f30.f64));
	// fsel f0,f9,f12,f0
	ctx.f0.f64 = ctx.f9.f64 >= 0.0 ? ctx.f12.f64 : ctx.f0.f64;
	// stfs f0,76(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 76, temp.u32);
loc_825FCB8C:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// lfd f30,-64(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// lfd f31,-56(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8261E2B0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8261E2B8;
	__savegprlr_28(ctx, base);
	// stwu r1,-256(r1)
	ea = -256 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r10,1
	ctx.r10.s64 = 65536;
	// ori r30,r10,24064
	ctx.r30.u64 = ctx.r10.u64 | 24064;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x8261E2DC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r4,3200
	ctx.r4.s64 = 3200;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r7,4(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// stw r11,1612(r31)
	REX_STORE_U32(ctx.r31.u32 + 1612, ctx.r11.u32);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x8261E2FC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r3,1636(r31)
	REX_STORE_U32(ctx.r31.u32 + 1636, ctx.r3.u32);
	// addi r11,r11,-10472
	ctx.r11.s64 = ctx.r11.s64 + -10472;
	// stw r11,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r11.u32);
loc_8261E310:
	// lwz r10,1612(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 1612);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// li r9,14
	ctx.r9.s64 = 14;
	// add r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 + ctx.r8.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8261E324:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8261e324
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8261E324;
	// addi r8,r8,112
	ctx.r8.s64 = ctx.r8.s64 + 112;
	// cmpw cr6,r8,r30
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r30.s32, ctx.xer);
	// blt cr6,0x8261e310
	if (ctx.cr6.lt) goto loc_8261E310;
	// lwz r30,1636(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 1636);
	// addi r11,r31,612
	ctx.r11.s64 = ctx.r31.s64 + 612;
	// lwz r29,1612(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 1612);
	// li r3,112
	ctx.r3.s64 = 112;
	// lwz r10,36(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// li r31,800
	ctx.r31.s64 = 800;
	// li r5,-1
	ctx.r5.s64 = -1;
	// li r4,13
	ctx.r4.s64 = 13;
	// lis r9,-32067
	ctx.r9.s64 = -2101542912;
	// stw r30,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r30.u32);
	// li r28,200
	ctx.r28.s64 = 200;
	// stw r3,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r3.u32);
	// stw r31,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r31.u32);
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r6,r9,19584
	ctx.r6.s64 = ctx.r9.s64 + 19584;
	// sth r5,94(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 94, ctx.r5.u16);
	// stw r4,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r4.u32);
	// li r9,200
	ctx.r9.s64 = 200;
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r29,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r29.u32);
	// li r7,0
	ctx.r7.s64 = 0;
	// stw r28,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r28.u32);
	// li r5,4
	ctx.r5.s64 = 4;
	// stw r31,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r31.u32);
	// li r4,20
	ctx.r4.s64 = 20;
	// addi r3,r11,24
	ctx.r3.s64 = ctx.r11.s64 + 24;
	// bl 0x825d8bb0
	ctx.lr = 0x8261E3B0;
	sub_825D8BB0(ctx, base);
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82627548) {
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
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r11,-14105(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -14105);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// beq cr6,0x82627594
	if (ctx.cr6.eq) goto loc_82627594;
	// bl 0x82612b68
	ctx.lr = 0x82627568;
	sub_82612B68(ctx, base);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r11,r11,25984
	ctx.r11.s64 = ctx.r11.s64 + 25984;
	// stw r10,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r10.u32);
	// stw r10,160(r11)
	REX_STORE_U32(ctx.r11.u32 + 160, ctx.r10.u32);
	// stw r10,168(r11)
	REX_STORE_U32(ctx.r11.u32 + 168, ctx.r10.u32);
	// stw r10,148(r11)
	REX_STORE_U32(ctx.r11.u32 + 148, ctx.r10.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_82627594:
	// bl 0x82612d20
	ctx.lr = 0x82627598;
	sub_82612D20(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82628DB0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stfd f31,-24(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// li r6,-1
	ctx.r6.s64 = -1;
	// addi r10,r1,92
	ctx.r10.s64 = ctx.r1.s64 + 92;
	// addi r9,r1,84
	ctx.r9.s64 = ctx.r1.s64 + 84;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// lfs f31,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r6,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r6.u32);
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// stfs f31,88(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r5,r31,16
	ctx.r5.s64 = ctx.r31.s64 + 16;
	// lfs f0,-10584(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10584);
	ctx.f0.f64 = f64(temp.f32);
	// li r11,0
	ctx.r11.s64 = 0;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v11,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stw r11,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r11.u32);
	// lvlx v10,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stw r11,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r11.u32);
	// vrlimi128 v13,v10,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// stw r11,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r11.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// lvx128 v12,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsel v12,v1,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v1.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v12,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x8276b6a8
	ctx.lr = 0x82628E48;
	sub_8276B6A8(ctx, base);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f31,88(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r3,r1,84
	ctx.r3.s64 = ctx.r1.s64 + 84;
	// stfs f31,92(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r9,r1,92
	ctx.r9.s64 = ctx.r1.s64 + 92;
	// addi r8,r1,88
	ctx.r8.s64 = ctx.r1.s64 + 88;
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// addi r7,r31,32
	ctx.r7.s64 = ctx.r31.s64 + 32;
	// lfs f13,-9788(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9788);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f12,22824(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22824);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmuls f11,f1,f12
	ctx.f11.f64 = f64(f32(ctx.f1.f64 * ctx.f12.f64));
	// lfs f12,-14832(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14832);
	ctx.f12.f64 = f64(temp.f32);
	// fmuls f10,f11,f12
	ctx.f10.f64 = f64(f32(ctx.f11.f64 * ctx.f12.f64));
	// stfs f10,80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvlx v0,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,48(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// stfs f13,52(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f31,-24(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82631B18) {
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
	// bl 0x82719a78
	ctx.lr = 0x82631B28;
	sub_82719A78(ctx, base);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r10,30500(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 30500);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x82631b40
	if (!ctx.cr6.eq) goto loc_82631B40;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x82631b68
	goto loc_82631B68;
loc_82631B40:
	// lwz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,20(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r9,r9,r11
	ctx.r9.u64 = ctx.r9.u64 + ctx.r11.u64;
	// lwz r9,24(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 24);
	// rlwinm r9,r9,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 4) & 0xFFFFFFF0;
	// add r8,r9,r11
	ctx.r8.u64 = ctx.r9.u64 + ctx.r11.u64;
	// lwz r9,1236(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 1236);
	// add r11,r9,r11
	ctx.r11.u64 = ctx.r9.u64 + ctx.r11.u64;
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
loc_82631B68:
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// addi r8,r9,31148
	ctx.r8.s64 = ctx.r9.s64 + 31148;
	// stw r11,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r11.u32);
	// bne cr6,0x82631b84
	if (!ctx.cr6.eq) goto loc_82631B84;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x82631bac
	goto loc_82631BAC;
loc_82631B84:
	// lwz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,20(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r7,r9,r11
	ctx.r7.u64 = ctx.r9.u64 + ctx.r11.u64;
	// lwz r9,24(r7)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r7.u32 + 24);
	// rlwinm r9,r9,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 4) & 0xFFFFFFF0;
	// add r6,r9,r11
	ctx.r6.u64 = ctx.r9.u64 + ctx.r11.u64;
	// lwz r9,1252(r6)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r6.u32 + 1252);
	// add r11,r9,r11
	ctx.r11.u64 = ctx.r9.u64 + ctx.r11.u64;
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
loc_82631BAC:
	// stw r11,4(r8)
	REX_STORE_U32(ctx.r8.u32 + 4, ctx.r11.u32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x82631bc0
	if (!ctx.cr6.eq) goto loc_82631BC0;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x82631be8
	goto loc_82631BE8;
loc_82631BC0:
	// lwz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r5,r10,r11
	ctx.r5.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,24(r5)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r5.u32 + 24);
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,1268(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 1268);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
loc_82631BE8:
	// lis r10,-32157
	ctx.r10.s64 = -2107441152;
	// stw r11,8(r8)
	REX_STORE_U32(ctx.r8.u32 + 8, ctx.r11.u32);
	// addi r3,r10,6912
	ctx.r3.s64 = ctx.r10.s64 + 6912;
	// lis r10,-32069
	ctx.r10.s64 = -2101673984;
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82631c0c
	if (ctx.cr6.eq) goto loc_82631C0C;
	// lis r11,-32157
	ctx.r11.s64 = -2107441152;
	// addi r11,r11,6912
	ctx.r11.s64 = ctx.r11.s64 + 6912;
	// b 0x82631c14
	goto loc_82631C14;
loc_82631C0C:
	// lis r11,-32142
	ctx.r11.s64 = -2106458112;
	// addi r11,r11,-26296
	ctx.r11.s64 = ctx.r11.s64 + -26296;
loc_82631C14:
	// stw r11,25228(r10)
	REX_STORE_U32(ctx.r10.u32 + 25228, ctx.r11.u32);
	// lis r11,-32142
	ctx.r11.s64 = -2106458112;
	// lis r10,-32069
	ctx.r10.s64 = -2101673984;
	// addi r11,r11,-26296
	ctx.r11.s64 = ctx.r11.s64 + -26296;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82631c48
	if (ctx.cr6.eq) goto loc_82631C48;
	// lis r11,-32142
	ctx.r11.s64 = -2106458112;
	// addi r11,r11,-26296
	ctx.r11.s64 = ctx.r11.s64 + -26296;
	// stw r11,25232(r10)
	REX_STORE_U32(ctx.r10.u32 + 25232, ctx.r11.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_82631C48:
	// lis r11,-32154
	ctx.r11.s64 = -2107244544;
	// addi r11,r11,-31080
	ctx.r11.s64 = ctx.r11.s64 + -31080;
	// stw r11,25232(r10)
	REX_STORE_U32(ctx.r10.u32 + 25232, ctx.r11.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8263B860) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8263B868;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// li r28,1
	ctx.r28.s64 = 1;
	// addi r11,r11,-11264
	ctx.r11.s64 = ctx.r11.s64 + -11264;
	// li r9,0
	ctx.r9.s64 = 0;
	// lwz r29,36(r30)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32 + 36);
	// addi r10,r11,24
	ctx.r10.s64 = ctx.r11.s64 + 24;
	// li r8,0
	ctx.r8.s64 = 0;
	// mulli r31,r29,168
	ctx.r31.s64 = static_cast<i64>(ctx.r29.u64 * static_cast<u64>(168));
	// stwx r28,r31,r10
	REX_STORE_U32(ctx.r31.u32 + ctx.r10.u32, ctx.r28.u32);
	// li r7,0
	ctx.r7.s64 = 0;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// li r4,440
	ctx.r4.s64 = 440;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// bl 0x8254ead0
	ctx.lr = 0x8263B8AC;
	sub_8254EAD0(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r11,r11,-10928
	ctx.r11.s64 = ctx.r11.s64 + -10928;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r5,r11,24
	ctx.r5.s64 = ctx.r11.s64 + 24;
	// li r7,0
	ctx.r7.s64 = 0;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// li r4,446
	ctx.r4.s64 = 446;
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// stwx r28,r31,r5
	REX_STORE_U32(ctx.r31.u32 + ctx.r5.u32, ctx.r28.u32);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// bl 0x8254ead0
	ctx.lr = 0x8263B8DC;
	sub_8254EAD0(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r11,r11,-10592
	ctx.r11.s64 = ctx.r11.s64 + -10592;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r4,r11,24
	ctx.r4.s64 = ctx.r11.s64 + 24;
	// li r7,0
	ctx.r7.s64 = 0;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// stwx r28,r31,r4
	REX_STORE_U32(ctx.r31.u32 + ctx.r4.u32, ctx.r28.u32);
	// li r4,453
	ctx.r4.s64 = 453;
	// bl 0x8254ead0
	ctx.lr = 0x8263B90C;
	sub_8254EAD0(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r11,r11,-10256
	ctx.r11.s64 = ctx.r11.s64 + -10256;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r3,r11,24
	ctx.r3.s64 = ctx.r11.s64 + 24;
	// li r7,0
	ctx.r7.s64 = 0;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// li r4,461
	ctx.r4.s64 = 461;
	// stwx r28,r31,r3
	REX_STORE_U32(ctx.r31.u32 + ctx.r3.u32, ctx.r28.u32);
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// bl 0x8254ead0
	ctx.lr = 0x8263B93C;
	sub_8254EAD0(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r11,r11,-9920
	ctx.r11.s64 = ctx.r11.s64 + -9920;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r10,r11,24
	ctx.r10.s64 = ctx.r11.s64 + 24;
	// li r7,0
	ctx.r7.s64 = 0;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// li r4,468
	ctx.r4.s64 = 468;
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// stwx r28,r31,r10
	REX_STORE_U32(ctx.r31.u32 + ctx.r10.u32, ctx.r28.u32);
	// bl 0x8254ead0
	ctx.lr = 0x8263B96C;
	sub_8254EAD0(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82641768) {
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
	// beq cr6,0x826417cc
	if (ctx.cr6.eq) goto loc_826417CC;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8263a060
	ctx.lr = 0x82641798;
	sub_8263A060(ctx, base);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// addi r10,r30,288
	ctx.r10.s64 = ctx.r30.s64 + 288;
	// addi r11,r11,-6160
	ctx.r11.s64 = ctx.r11.s64 + -6160;
	// addi r9,r31,288
	ctx.r9.s64 = ctx.r31.s64 + 288;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r8,304(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 304);
	// stw r8,304(r31)
	REX_STORE_U32(ctx.r31.u32 + 304, ctx.r8.u32);
	// lfs f0,308(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 308);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,308(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 308, temp.u32);
	// b 0x826417d0
	goto loc_826417D0;
loc_826417CC:
	// li r3,0
	ctx.r3.s64 = 0;
loc_826417D0:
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

DEFINE_REX_FUNC(sub_826450F8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x82645100;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r10,576
	ctx.r10.s64 = 37748736;
	// ori r4,r10,32784
	ctx.r4.u64 = ctx.r10.u64 | 32784;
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
	ctx.lr = 0x82645128;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r6,55
	ctx.r6.s64 = 3604480;
	// lwz r7,0(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// ori r4,r6,14656
	ctx.r4.u64 = ctx.r6.u64 | 14656;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// lwz r11,4(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// stw r5,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r5.u32);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8264514C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// lwz r6,16(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// li r29,1
	ctx.r29.s64 = 1;
	// addi r27,r11,-32024
	ctx.r27.s64 = ctx.r11.s64 + -32024;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// li r30,0
	ctx.r30.s64 = 0;
	// lwz r26,9448(r27)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r27.u32 + 9448);
	// beq cr6,0x826451cc
	if (ctx.cr6.eq) goto loc_826451CC;
	// lis r9,-31987
	ctx.r9.s64 = -2096300032;
	// lis r8,-32214
	ctx.r8.s64 = -2111176704;
	// li r10,479
	ctx.r10.s64 = 479;
	// addi r11,r6,36
	ctx.r11.s64 = ctx.r6.s64 + 36;
	// addi r9,r9,-28352
	ctx.r9.s64 = ctx.r9.s64 + -28352;
	// addi r8,r8,-19180
	ctx.r8.s64 = ctx.r8.s64 + -19180;
	// li r7,255
	ctx.r7.s64 = 255;
loc_82645188:
	// stw r8,-36(r11)
	REX_STORE_U32(ctx.r11.u32 + -36, ctx.r8.u32);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// sth r30,-6(r11)
	REX_STORE_U16(ctx.r11.u32 + -6, ctx.r30.u16);
	// stw r29,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r29.u32);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// stw r30,-32(r11)
	REX_STORE_U32(ctx.r11.u32 + -32, ctx.r30.u32);
	// stw r30,-28(r11)
	REX_STORE_U32(ctx.r11.u32 + -28, ctx.r30.u32);
	// stw r30,-12(r11)
	REX_STORE_U32(ctx.r11.u32 + -12, ctx.r30.u32);
	// sth r29,-24(r11)
	REX_STORE_U16(ctx.r11.u32 + -24, ctx.r29.u16);
	// stw r9,-16(r11)
	REX_STORE_U32(ctx.r11.u32 + -16, ctx.r9.u32);
	// stw r30,-20(r11)
	REX_STORE_U32(ctx.r11.u32 + -20, ctx.r30.u32);
	// stb r7,-4(r11)
	REX_STORE_U8(ctx.r11.u32 + -4, ctx.r7.u8);
	// stb r30,-3(r11)
	REX_STORE_U8(ctx.r11.u32 + -3, ctx.r30.u8);
	// addi r11,r11,40
	ctx.r11.s64 = ctx.r11.s64 + 40;
	// bge cr6,0x82645188
	if (!ctx.cr6.lt) goto loc_82645188;
	// mr r28,r6
	ctx.r28.u64 = ctx.r6.u64;
	// b 0x826451d0
	goto loc_826451D0;
loc_826451CC:
	// mr r28,r30
	ctx.r28.u64 = ctx.r30.u64;
loc_826451D0:
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// subf r11,r6,r28
	ctx.r11.u64 = ctx.r28.u64 - ctx.r6.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,19200
	ctx.r4.s64 = ctx.r11.s64 + 19200;
	// lwz r9,4(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x826451EC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r8,36(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// rlwinm r7,r8,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// stwx r28,r7,r27
	REX_STORE_U32(ctx.r7.u32 + ctx.r27.u32, ctx.r28.u32);
	// lwz r6,36(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// rlwinm r5,r6,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r4,r5,r27
	ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r27.u32);
	// addi r10,r4,30
	ctx.r10.s64 = ctx.r4.s64 + 30;
	// stw r4,9448(r27)
	REX_STORE_U32(ctx.r27.u32 + 9448, ctx.r4.u32);
loc_82645210:
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmplwi cr6,r11,480
	ctx.cr6.Compare<u32>(ctx.r11.u32, 480, ctx.xer);
	// sth r3,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r3.u16);
	// addi r10,r10,40
	ctx.r10.s64 = ctx.r10.s64 + 40;
	// blt cr6,0x82645210
	if (ctx.cr6.lt) goto loc_82645210;
	// lwz r3,36(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// bl 0x8254a888
	ctx.lr = 0x82645230;
	sub_8254A888(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8264f3f8
	ctx.lr = 0x82645238;
	sub_8264F3F8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82652af0
	ctx.lr = 0x82645240;
	sub_82652AF0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82650268
	ctx.lr = 0x82645248;
	sub_82650268(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8264b8e8
	ctx.lr = 0x82645250;
	sub_8264B8E8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82647278
	ctx.lr = 0x82645258;
	sub_82647278(ctx, base);
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,4240
	ctx.r4.s64 = ctx.r11.s64 + 4240;
	// bl 0x82645f40
	ctx.lr = 0x82645268;
	sub_82645F40(ctx, base);
	// li r4,300
	ctx.r4.s64 = 300;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82568c90
	ctx.lr = 0x82645274;
	sub_82568C90(ctx, base);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r10,36(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// mr r8,r3
	ctx.r8.u64 = ctx.r3.u64;
	// addi r7,r11,31056
	ctx.r7.s64 = ctx.r11.s64 + 31056;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r11,31064
	ctx.r9.s64 = ctx.r11.s64 + 31064;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// li r5,300
	ctx.r5.s64 = 300;
	// addi r6,r11,31092
	ctx.r6.s64 = ctx.r11.s64 + 31092;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stwx r8,r10,r7
	REX_STORE_U32(ctx.r10.u32 + ctx.r7.u32, ctx.r8.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r11,r11,31160
	ctx.r11.s64 = ctx.r11.s64 + 31160;
	// stwx r5,r10,r9
	REX_STORE_U32(ctx.r10.u32 + ctx.r9.u32, ctx.r5.u32);
	// stwx r29,r10,r6
	REX_STORE_U32(ctx.r10.u32 + ctx.r6.u32, ctx.r29.u32);
	// addi r4,r11,4
	ctx.r4.s64 = ctx.r11.s64 + 4;
	// lwz r10,36(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// addi r28,r11,4
	ctx.r28.s64 = ctx.r11.s64 + 4;
	// rlwinm r10,r10,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// stwx r30,r10,r11
	REX_STORE_U32(ctx.r10.u32 + ctx.r11.u32, ctx.r30.u32);
	// stwx r30,r10,r4
	REX_STORE_U32(ctx.r10.u32 + ctx.r4.u32, ctx.r30.u32);
	// lwz r10,36(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// lwz r8,16(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// rlwinm r7,r10,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r10,r10,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// lwzx r9,r7,r9
	ctx.r9.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r9.u32);
	// stwx r8,r10,r11
	REX_STORE_U32(ctx.r10.u32 + ctx.r11.u32, ctx.r8.u32);
	// rlwinm r11,r9,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// add r6,r9,r11
	ctx.r6.u64 = ctx.r9.u64 + ctx.r11.u64;
	// rlwinm r11,r6,5,0,26
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 5) & 0xFFFFFFE0;
	// add r5,r11,r8
	ctx.r5.u64 = ctx.r11.u64 + ctx.r8.u64;
	// rlwinm r4,r11,1,0,30
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// stwx r5,r10,r28
	REX_STORE_U32(ctx.r10.u32 + ctx.r28.u32, ctx.r5.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8264530C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82650060
	ctx.lr = 0x82645314;
	sub_82650060(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826544a8
	ctx.lr = 0x8264531C;
	sub_826544A8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8264c148
	ctx.lr = 0x82645324;
	sub_8264C148(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r11,9288
	ctx.r3.s64 = ctx.r11.s64 + 9288;
	// bl 0x825b69c0
	ctx.lr = 0x82645334;
	sub_825B69C0(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r11,9336
	ctx.r3.s64 = ctx.r11.s64 + 9336;
	// bl 0x825b69c0
	ctx.lr = 0x82645344;
	sub_825B69C0(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r11,9384
	ctx.r3.s64 = ctx.r11.s64 + 9384;
	// bl 0x825b69c0
	ctx.lr = 0x82645354;
	sub_825B69C0(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// li r30,12
	ctx.r30.s64 = 12;
	// addi r29,r11,9432
	ctx.r29.s64 = ctx.r11.s64 + 9432;
loc_82645360:
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x825b6a48
	ctx.lr = 0x8264536C;
	sub_825B6A48(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r29,r29,32
	ctx.r29.s64 = ctx.r29.s64 + 32;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x82645360
	if (!ctx.cr6.eq) goto loc_82645360;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82656a70
	ctx.lr = 0x82645388;
	sub_82656A70(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// li r5,20
	ctx.r5.s64 = 20;
	// lwz r4,36(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// addi r3,r11,16784
	ctx.r3.s64 = ctx.r11.s64 + 16784;
	// bl 0x82639708
	ctx.lr = 0x8264539C;
	sub_82639708(ctx, base);
	// stw r26,9448(r27)
	REX_STORE_U32(ctx.r27.u32 + 9448, ctx.r26.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82656A60) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lfs f1,10416(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10416);
	ctx.f1.f64 = f64(temp.f32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826574C8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x826574D0;
	__savegprlr_28(ctx, base);
	// stfd f31,-48(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f31.u64);
	// addi r12,r1,-48
	ctx.r12.s64 = ctx.r1.s64 + -48;
	// bl 0x82a03f64
	ctx.lr = 0x826574DC;
	__savevmx_124(ctx, base);
	// stwu r1,-384(r1)
	ea = -384 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r30,r11,27184
	ctx.r30.s64 = ctx.r11.s64 + 27184;
	// lhz r11,6(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 6);
	// addi r11,r11,-39
	ctx.r11.s64 = ctx.r11.s64 + -39;
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// bgt cr6,0x826579bc
	if (ctx.cr6.gt) goto loc_826579BC;
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,8
	ctx.r3.s64 = 8;
	// bl 0x8234ad68
	ctx.lr = 0x82657504;
	sub_8234AD68(ctx, base);
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// lfs f31,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// bne cr6,0x826576b0
	if (!ctx.cr6.eq) goto loc_826576B0;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// vspltisw v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// lfs f0,-10704(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10704);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// vupkd3d128 v12,v12,4
	vTemp.s32[3] = ctx.v12.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v12.s16[1];
	vTemp.s32[2] = ctx.v12.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v12.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v12 = vTemp;
	// addi r3,r1,208
	ctx.r3.s64 = ctx.r1.s64 + 208;
	// lfs f0,-10708(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10708);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,128(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, temp.u32);
	// vpermwi128 v127,v12,174
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x51));
	// vpermwi128 v126,v12,186
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x45));
	// vpermwi128 v124,v12,234
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x15));
	// lfs f0,-10712(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10712);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v11,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvlx v10,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v10,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lfs f1,-10716(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10716);
	ctx.f1.f64 = f64(temp.f32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vor128 v125,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v125.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// bl 0x82312358
	ctx.lr = 0x82657594;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826575A4:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826575a4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826575A4;
	// vmrghw128 v12,v126,v125
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// vmrghw128 v13,v124,v127
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// addi r4,r1,160
	ctx.r4.s64 = ctx.r1.s64 + 160;
	// vmrglw128 v7,v126,v125
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// vmrglw128 v11,v124,v127
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// addi r11,r1,192
	ctx.r11.s64 = ctx.r1.s64 + 192;
	// addi r8,r1,208
	ctx.r8.s64 = ctx.r1.s64 + 208;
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
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// lvx128 v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// addi r11,r1,208
	ctx.r11.s64 = ctx.r1.s64 + 208;
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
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
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,224
	ctx.r7.s64 = ctx.r1.s64 + 224;
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v11,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,240
	ctx.r6.s64 = ctx.r1.s64 + 240;
	// vmrghw v10,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,256
	ctx.r5.s64 = ctx.r1.s64 + 256;
	// stvx v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82657698:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82657698
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82657698;
	// b 0x826576d0
	goto loc_826576D0;
loc_826576B0:
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826576BC:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826576bc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826576BC;
loc_826576D0:
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lwz r29,12(r30)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// addi r7,r1,84
	ctx.r7.s64 = ctx.r1.s64 + 84;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r6,r1,192
	ctx.r6.s64 = ctx.r1.s64 + 192;
	// addi r4,r1,176
	ctx.r4.s64 = ctx.r1.s64 + 176;
	// addi r3,r1,160
	ctx.r3.s64 = ctx.r1.s64 + 160;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lfs f13,28152(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 28152);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,96(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lvx128 v9,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,96
	ctx.r6.s64 = ctx.r1.s64 + 96;
	// lvx128 v8,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v7,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f13,-14260(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14260);
	ctx.f13.f64 = f64(temp.f32);
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// stfs f13,128(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, temp.u32);
	// stfs f13,80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r9,-32020
	ctx.r9.s64 = -2098462720;
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r9,16784
	ctx.r31.s64 = ctx.r9.s64 + 16784;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvx128 v127,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r7,r1,128
	ctx.r7.s64 = ctx.r1.s64 + 128;
	// lwz r4,80(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// lfs f0,-10724(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10724);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,128(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, temp.u32);
	// rlwinm r3,r4,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lfs f0,-10728(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10728);
	ctx.f0.f64 = f64(temp.f32);
	// lhz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// vmaddfp v13,v8,v13,v9
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v9.f32)));
	// stfs f0,84(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lfs f0,-10720(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10720);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// cmpwi cr6,r11,41
	ctx.cr6.Compare<i32>(ctx.r11.s32, 41, ctx.xer);
	// addi r10,r10,-26936
	ctx.r10.s64 = ctx.r10.s64 + -26936;
	// vmaddfp v13,v12,v7,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddcfp128 v127,v0,v127,v13
	simde_mm_store_ps(ctx.v127.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx128 v127,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r8,0
	ctx.r8.s64 = 0;
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stwx r8,r3,r10
	REX_STORE_U32(ctx.r3.u32 + ctx.r10.u32, ctx.r8.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// beq cr6,0x82657808
	if (ctx.cr6.eq) goto loc_82657808;
	// cmpwi cr6,r11,42
	ctx.cr6.Compare<i32>(ctx.r11.s32, 42, ctx.xer);
	// beq cr6,0x82657800
	if (ctx.cr6.eq) goto loc_82657800;
	// li r11,3450
	ctx.r11.s64 = 3450;
	// b 0x8265780c
	goto loc_8265780C;
loc_82657800:
	// li r11,320
	ctx.r11.s64 = 320;
	// b 0x8265780c
	goto loc_8265780C;
loc_82657808:
	// li r11,2630
	ctx.r11.s64 = 2630;
loc_8265780C:
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// addi r28,r11,80
	ctx.r28.s64 = ctx.r11.s64 + 80;
	// lbz r6,-13249(r10)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r10.u32 + -13249);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x826579a0
	if (!ctx.cr6.eq) goto loc_826579A0;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// cmpw cr6,r11,r29
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r29.s32, ctx.xer);
	// lfs f0,-10732(r10)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10732);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32067
	ctx.r10.s64 = -2101542912;
	// stfs f0,10416(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + 10416, temp.u32);
	// ble cr6,0x82657858
	if (!ctx.cr6.gt) goto loc_82657858;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826396a0
	ctx.lr = 0x82657848;
	sub_826396A0(ctx, base);
	// lis r10,-31912
	ctx.r10.s64 = -2091384832;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,-9548(r10)
	REX_STORE_U32(ctx.r10.u32 + -9548, ctx.r11.u32);
	// b 0x82657978
	goto loc_82657978;
loc_82657858:
	// cmpw cr6,r28,r29
	ctx.cr6.Compare<i32>(ctx.r28.s32, ctx.r29.s32, ctx.xer);
	// ble cr6,0x82657948
	if (!ctx.cr6.gt) goto loc_82657948;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// li r30,1
	ctx.r30.s64 = 1;
	// addi r9,r11,-20256
	ctx.r9.s64 = ctx.r11.s64 + -20256;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// lwz r10,-9548(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + -9548);
	// addi r8,r10,1
	ctx.r8.s64 = ctx.r10.s64 + 1;
	// stw r8,-9548(r11)
	REX_STORE_U32(ctx.r11.u32 + -9548, ctx.r8.u32);
	// addi r11,r9,4
	ctx.r11.s64 = ctx.r9.s64 + 4;
loc_82657880:
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmpw cr6,r8,r5
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r5.s32, ctx.xer);
	// blt cr6,0x826578a0
	if (ctx.cr6.lt) goto loc_826578A0;
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmpwi cr6,r30,6
	ctx.cr6.Compare<i32>(ctx.r30.s32, 6, ctx.xer);
	// blt cr6,0x82657880
	if (ctx.cr6.lt) goto loc_82657880;
	// b 0x82657954
	goto loc_82657954;
loc_826578A0:
	// rlwinm r11,r30,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// lis r10,-32009
	ctx.r10.s64 = -2097741824;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// addi r10,r10,-20224
	ctx.r10.s64 = ctx.r10.s64 + -20224;
	// rlwinm r9,r30,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// lwz r9,-4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + -4);
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// lwz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r10,-16
	ctx.r11.s64 = ctx.r10.s64 + -16;
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lvx128 v6,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// subf r10,r9,r8
	ctx.r10.u64 = ctx.r8.u64 - ctx.r9.u64;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// subf r11,r9,r6
	ctx.r11.u64 = ctx.r6.u64 - ctx.r9.u64;
	// clrldi r10,r10,32
	ctx.r10.u64 = ctx.r10.u64 & 0xFFFFFFFF;
	// vsubfp v13,v6,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v0.f32)));
	// clrldi r9,r11,32
	ctx.r9.u64 = ctx.r11.u64 & 0xFFFFFFFF;
	// std r10,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r10.u64);
	// lfd f0,96(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// std r9,128(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 128, ctx.r9.u64);
	// lfd f13,128(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 128);
	// fcfid f12,f0
	ctx.f12.f64 = f64(ctx.f0.s64);
	// fcfid f11,f13
	ctx.f11.f64 = f64(ctx.f13.s64);
	// frsp f10,f12
	ctx.f10.f64 = f64(f32(ctx.f12.f64));
	// frsp f9,f11
	ctx.f9.f64 = f64(f32(ctx.f11.f64));
	// fdivs f0,f10,f9
	ctx.f0.f64 = f64(f32(ctx.f10.f64 / ctx.f9.f64));
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// vspltw v12,v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0xFF));
	// vmulfp128 v13,v13,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vaddfp v5,v13,v0
	simde_mm_store_ps(ctx.v5.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// stvx v5,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x826396a0
	ctx.lr = 0x8265793C;
	sub_826396A0(ctx, base);
	// cmplwi cr6,r30,6
	ctx.cr6.Compare<u32>(ctx.r30.u32, 6, ctx.xer);
	// blt cr6,0x82657978
	if (ctx.cr6.lt) goto loc_82657978;
	// b 0x82657954
	goto loc_82657954;
loc_82657948:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-10736(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10736);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,10416(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + 10416, temp.u32);
loc_82657954:
	// li r11,1
	ctx.r11.s64 = 1;
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx128 v127,r31,r12
	ea = (ctx.r31.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// stw r11,48(r31)
	REX_STORE_U32(ctx.r31.u32 + 48, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,52(r31)
	REX_STORE_U32(ctx.r31.u32 + 52, ctx.r11.u32);
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r31,r12
	ea = (ctx.r31.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82657978:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82648968
	ctx.lr = 0x82657980;
	sub_82648968(ctx, base);
	// cmpw cr6,r28,r29
	ctx.cr6.Compare<i32>(ctx.r28.s32, ctx.r29.s32, ctx.xer);
	// bne cr6,0x826579a0
	if (!ctx.cr6.eq) goto loc_826579A0;
	// li r30,30
	ctx.r30.s64 = 30;
loc_8265798C:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82648968
	ctx.lr = 0x82657994;
	sub_82648968(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x8265798c
	if (!ctx.cr6.eq) goto loc_8265798C;
loc_826579A0:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,80(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82656b90
	ctx.lr = 0x826579B0;
	sub_82656B90(ctx, base);
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// stw r11,80(r31)
	REX_STORE_U32(ctx.r31.u32 + 80, ctx.r11.u32);
loc_826579BC:
	// addi r1,r1,384
	ctx.r1.s64 = ctx.r1.s64 + 384;
	// addi r12,r1,-48
	ctx.r12.s64 = ctx.r1.s64 + -48;
	// bl 0x82a041fc
	ctx.lr = 0x826579C8;
	__restvmx_124(ctx, base);
	// lfd f31,-48(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826940E0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dd4
	ctx.lr = 0x826940E8;
	__savegprlr_19(ctx, base);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r11,7995(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 7995);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82694404
	if (!ctx.cr6.eq) goto loc_82694404;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// li r22,0
	ctx.r22.s64 = 0;
	// lwz r11,27988(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 27988);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x82694278
	if (ctx.cr6.eq) goto loc_82694278;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r5,-32232
	ctx.r5.s64 = -2112356352;
	// addi r11,r11,10552
	ctx.r11.s64 = ctx.r11.s64 + 10552;
	// lis r6,-31989
	ctx.r6.s64 = -2096431104;
	// addi r4,r11,4
	ctx.r4.s64 = ctx.r11.s64 + 4;
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// lis r7,-31989
	ctx.r7.s64 = -2096431104;
	// lfs f11,-11580(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + -11580);
	ctx.f11.f64 = f64(temp.f32);
	// addi r31,r11,-17352
	ctx.r31.s64 = ctx.r11.s64 + -17352;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// lbz r6,-12077(r6)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r6.u32 + -12077);
	// lis r8,-32003
	ctx.r8.s64 = -2097348608;
	// addi r11,r11,10288
	ctx.r11.s64 = ctx.r11.s64 + 10288;
	// lis r9,-32003
	ctx.r9.s64 = -2097348608;
	// lbz r7,-12169(r7)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r7.u32 + -12169);
	// lis r10,-32019
	ctx.r10.s64 = -2098397184;
	// mr r24,r22
	ctx.r24.u64 = ctx.r22.u64;
	// lbz r8,-14106(r8)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r8.u32 + -14106);
	// lis r26,-31974
	ctx.r26.s64 = -2095448064;
	// lfs f0,-20412(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -20412);
	ctx.f0.f64 = f64(temp.f32);
	// lis r27,-31974
	ctx.r27.s64 = -2095448064;
	// lfs f13,-20076(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -20076);
	ctx.f13.f64 = f64(temp.f32);
	// lbz r9,-13998(r9)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r9.u32 + -13998);
	// lfs f12,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// lis r28,-31974
	ctx.r28.s64 = -2095448064;
	// lis r29,-31974
	ctx.r29.s64 = -2095448064;
	// lis r30,-31974
	ctx.r30.s64 = -2095448064;
	// addi r25,r10,25664
	ctx.r25.s64 = ctx.r10.s64 + 25664;
loc_82694180:
	// addi r10,r25,8
	ctx.r10.s64 = ctx.r25.s64 + 8;
	// lbzx r5,r24,r10
	ctx.r5.u64 = REX_LOAD_U8(ctx.r24.u32 + ctx.r10.u32);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x82694260
	if (ctx.cr6.eq) goto loc_82694260;
	// li r11,1
	ctx.r11.s64 = 1;
	// stfs f0,27944(r30)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 27944, temp.u32);
	// li r3,315
	ctx.r3.s64 = 315;
	// stfs f12,27948(r29)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r29.u32 + 27948, temp.u32);
	// stfs f13,27940(r28)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r28.u32 + 27940, temp.u32);
	// stw r11,27952(r27)
	REX_STORE_U32(ctx.r27.u32 + 27952, ctx.r11.u32);
	// stw r11,27956(r26)
	REX_STORE_U32(ctx.r26.u32 + 27956, ctx.r11.u32);
	// bl 0x8257e038
	ctx.lr = 0x826941B0;
	sub_8257E038(ctx, base);
	// addi r11,r1,92
	ctx.r11.s64 = ctx.r1.s64 + 92;
	// lfs f10,4(r4)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 4);
	ctx.f10.f64 = f64(temp.f32);
	// addi r10,r1,84
	ctx.r10.s64 = ctx.r1.s64 + 84;
	// lfs f9,0(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 0);
	ctx.f9.f64 = f64(temp.f32);
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// lfs f8,-4(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + -4);
	ctx.f8.f64 = f64(temp.f32);
	// addi r23,r1,96
	ctx.r23.s64 = ctx.r1.s64 + 96;
	// stfs f10,88(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f9,84(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r3,r3,48
	ctx.r3.s64 = ctx.r3.s64 + 48;
	// stfs f8,92(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// stfs f11,96(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lvlx v0,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r23
	temp.u32 = ctx.r23.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r11,5640(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 5640);
	// cmpwi cr6,r11,67
	ctx.cr6.Compare<i32>(ctx.r11.s32, 67, ctx.xer);
	// bgt cr6,0x82694260
	if (ctx.cr6.gt) goto loc_82694260;
	// lwz r10,5644(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 5644);
	// cmpwi cr6,r10,67
	ctx.cr6.Compare<i32>(ctx.r10.s32, 67, ctx.xer);
	// blt cr6,0x82694260
	if (ctx.cr6.lt) goto loc_82694260;
	// clrlwi r10,r9,24
	ctx.r10.u64 = ctx.r9.u32 & 0xFF;
	// subfic r11,r11,67
	ctx.xer.ca = ctx.r11.u32 <= 67;
	ctx.r11.u64 = static_cast<u64>(67) - ctx.r11.u64;
	// cmplwi cr6,r10,4
	ctx.cr6.Compare<u32>(ctx.r10.u32, 4, ctx.xer);
	// beq cr6,0x8269423c
	if (ctx.cr6.eq) goto loc_8269423C;
	// cmplwi cr6,r10,6
	ctx.cr6.Compare<u32>(ctx.r10.u32, 6, ctx.xer);
	// bne cr6,0x82694254
	if (!ctx.cr6.eq) goto loc_82694254;
	// clrlwi r10,r8,24
	ctx.r10.u64 = ctx.r8.u32 & 0xFF;
	// cmplwi cr6,r10,4
	ctx.cr6.Compare<u32>(ctx.r10.u32, 4, ctx.xer);
	// bne cr6,0x82694254
	if (!ctx.cr6.eq) goto loc_82694254;
loc_8269423C:
	// extsb r5,r7
	ctx.r5.s64 = ctx.r7.s8;
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// bne cr6,0x82694260
	if (!ctx.cr6.eq) goto loc_82694260;
	// extsb r3,r6
	ctx.r3.s64 = ctx.r6.s8;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82694260
	if (!ctx.cr6.eq) goto loc_82694260;
loc_82694254:
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// addi r10,r31,2862
	ctx.r10.s64 = ctx.r31.s64 + 2862;
	// sthx r22,r11,r10
	REX_STORE_U16(ctx.r11.u32 + ctx.r10.u32, ctx.r22.u16);
loc_82694260:
	// addi r24,r24,1
	ctx.r24.s64 = ctx.r24.s64 + 1;
	// addi r4,r4,512
	ctx.r4.s64 = ctx.r4.s64 + 512;
	// cmpwi cr6,r24,2
	ctx.cr6.Compare<i32>(ctx.r24.s32, 2, ctx.xer);
	// blt cr6,0x82694180
	if (ctx.cr6.lt) goto loc_82694180;
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// b 0x82a02e24
	__restgprlr_19(ctx, base);
	return;
loc_82694278:
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// lis r10,-32067
	ctx.r10.s64 = -2101542912;
	// addi r31,r11,-17352
	ctx.r31.s64 = ctx.r11.s64 + -17352;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// addi r23,r10,-29696
	ctx.r23.s64 = ctx.r10.s64 + -29696;
	// lis r10,-32067
	ctx.r10.s64 = -2101542912;
	// addi r11,r11,10288
	ctx.r11.s64 = ctx.r11.s64 + 10288;
	// mr r30,r22
	ctx.r30.u64 = ctx.r22.u64;
	// lis r4,-32232
	ctx.r4.s64 = -2112356352;
	// lis r5,-31989
	ctx.r5.s64 = -2096431104;
	// lis r6,-31989
	ctx.r6.s64 = -2096431104;
	// lis r7,-32003
	ctx.r7.s64 = -2097348608;
	// lfs f0,-20412(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -20412);
	ctx.f0.f64 = f64(temp.f32);
	// lis r8,-32003
	ctx.r8.s64 = -2097348608;
	// lfs f13,-20076(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -20076);
	ctx.f13.f64 = f64(temp.f32);
	// addi r24,r10,-29728
	ctx.r24.s64 = ctx.r10.s64 + -29728;
	// lfs f12,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lbz r5,-12077(r5)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r5.u32 + -12077);
	// lbz r6,-12169(r6)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r6.u32 + -12169);
	// lfs f11,-11580(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + -11580);
	ctx.f11.f64 = f64(temp.f32);
	// lbz r7,-14106(r7)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r7.u32 + -14106);
	// lis r25,-31974
	ctx.r25.s64 = -2095448064;
	// lbz r8,-13998(r8)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r8.u32 + -13998);
	// lis r26,-31974
	ctx.r26.s64 = -2095448064;
	// stw r30,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r27,-31974
	ctx.r27.s64 = -2095448064;
	// lis r28,-31974
	ctx.r28.s64 = -2095448064;
	// lis r29,-31974
	ctx.r29.s64 = -2095448064;
	// addi r9,r10,10552
	ctx.r9.s64 = ctx.r10.s64 + 10552;
loc_826942F0:
	// rlwinm r11,r30,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r4,r24,8
	ctx.r4.s64 = ctx.r24.s64 + 8;
	// lwzx r3,r11,r4
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r4.u32);
	// cmplwi cr6,r3,37
	ctx.cr6.Compare<u32>(ctx.r3.u32, 37, ctx.xer);
	// bne cr6,0x826943f4
	if (!ctx.cr6.eq) goto loc_826943F4;
	// addi r10,r23,8
	ctx.r10.s64 = ctx.r23.s64 + 8;
	// lwzx r4,r11,r10
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x826943f4
	if (ctx.cr6.eq) goto loc_826943F4;
	// li r11,1
	ctx.r11.s64 = 1;
	// stfs f0,27944(r29)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r29.u32 + 27944, temp.u32);
	// li r3,315
	ctx.r3.s64 = 315;
	// stfs f12,27948(r28)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r28.u32 + 27948, temp.u32);
	// stfs f13,27940(r27)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r27.u32 + 27940, temp.u32);
	// stw r11,27952(r26)
	REX_STORE_U32(ctx.r26.u32 + 27952, ctx.r11.u32);
	// stw r11,27956(r25)
	REX_STORE_U32(ctx.r25.u32 + 27956, ctx.r11.u32);
	// bl 0x8257e038
	ctx.lr = 0x82694334;
	sub_8257E038(ctx, base);
	// rlwinm r11,r30,9,0,22
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 9) & 0xFFFFFE00;
	// stfs f11,96(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r10,r9,8
	ctx.r10.s64 = ctx.r9.s64 + 8;
	// addi r4,r9,4
	ctx.r4.s64 = ctx.r9.s64 + 4;
	// addi r30,r1,84
	ctx.r30.s64 = ctx.r1.s64 + 84;
	// addi r21,r1,88
	ctx.r21.s64 = ctx.r1.s64 + 88;
	// addi r20,r1,92
	ctx.r20.s64 = ctx.r1.s64 + 92;
	// lfsx f5,r11,r9
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	ctx.f5.f64 = f64(temp.f32);
	// addi r19,r1,96
	ctx.r19.s64 = ctx.r1.s64 + 96;
	// lfsx f7,r11,r10
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	ctx.f7.f64 = f64(temp.f32);
	// lfsx f6,r11,r4
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r4.u32);
	ctx.f6.f64 = f64(temp.f32);
	// addi r3,r3,48
	ctx.r3.s64 = ctx.r3.s64 + 48;
	// stfs f7,92(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// stfs f6,88(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f5,84(r1)
	temp.f32 = f32(ctx.f5.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r21
	temp.u32 = ctx.r21.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r20
	temp.u32 = ctx.r20.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r19
	temp.u32 = ctx.r19.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r11,5640(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 5640);
	// cmpwi cr6,r11,67
	ctx.cr6.Compare<i32>(ctx.r11.s32, 67, ctx.xer);
	// bgt cr6,0x826943f0
	if (ctx.cr6.gt) goto loc_826943F0;
	// lwz r10,5644(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 5644);
	// cmpwi cr6,r10,67
	ctx.cr6.Compare<i32>(ctx.r10.s32, 67, ctx.xer);
	// blt cr6,0x826943f0
	if (ctx.cr6.lt) goto loc_826943F0;
	// clrlwi r10,r8,24
	ctx.r10.u64 = ctx.r8.u32 & 0xFF;
	// subfic r11,r11,67
	ctx.xer.ca = ctx.r11.u32 <= 67;
	ctx.r11.u64 = static_cast<u64>(67) - ctx.r11.u64;
	// cmplwi cr6,r10,4
	ctx.cr6.Compare<u32>(ctx.r10.u32, 4, ctx.xer);
	// beq cr6,0x826943cc
	if (ctx.cr6.eq) goto loc_826943CC;
	// cmplwi cr6,r10,6
	ctx.cr6.Compare<u32>(ctx.r10.u32, 6, ctx.xer);
	// bne cr6,0x826943e4
	if (!ctx.cr6.eq) goto loc_826943E4;
	// clrlwi r10,r7,24
	ctx.r10.u64 = ctx.r7.u32 & 0xFF;
	// cmplwi cr6,r10,4
	ctx.cr6.Compare<u32>(ctx.r10.u32, 4, ctx.xer);
	// bne cr6,0x826943e4
	if (!ctx.cr6.eq) goto loc_826943E4;
loc_826943CC:
	// extsb r4,r6
	ctx.r4.s64 = ctx.r6.s8;
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// bne cr6,0x826943f0
	if (!ctx.cr6.eq) goto loc_826943F0;
	// extsb r3,r5
	ctx.r3.s64 = ctx.r5.s8;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826943f0
	if (!ctx.cr6.eq) goto loc_826943F0;
loc_826943E4:
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// addi r10,r31,2862
	ctx.r10.s64 = ctx.r31.s64 + 2862;
	// sthx r22,r11,r10
	REX_STORE_U16(ctx.r11.u32 + ctx.r10.u32, ctx.r22.u16);
loc_826943F0:
	// lwz r30,80(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
loc_826943F4:
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplwi cr6,r30,2
	ctx.cr6.Compare<u32>(ctx.r30.u32, 2, ctx.xer);
	// stw r30,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// blt cr6,0x826942f0
	if (ctx.cr6.lt) goto loc_826942F0;
loc_82694404:
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// b 0x82a02e24
	__restgprlr_19(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826AAE88) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x826AAE90;
	__savegprlr_24(ctx, base);
	// li r12,-96
	ctx.r12.s64 = -96;
	// stvx128 v127,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stwu r1,-272(r1)
	ea = -272 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// std r4,296(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 296, ctx.r4.u64);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lwz r11,296(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 296);
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// bl 0x8276b818
	ctx.lr = 0x826AAEB4;
	sub_8276B818(ctx, base);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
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
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// addi r4,r1,88
	ctx.r4.s64 = ctx.r1.s64 + 88;
	// addi r29,r1,96
	ctx.r29.s64 = ctx.r1.s64 + 96;
	// lfs f13,-9856(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9856);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r27,r1,80
	ctx.r27.s64 = ctx.r1.s64 + 80;
	// addi r26,r1,84
	ctx.r26.s64 = ctx.r1.s64 + 84;
	// addi r25,r1,88
	ctx.r25.s64 = ctx.r1.s64 + 88;
	// addi r24,r1,96
	ctx.r24.s64 = ctx.r1.s64 + 96;
	// lfs f13,-9860(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9860);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,84(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// li r30,0
	ctx.r30.s64 = 0;
	// lfs f12,-9864(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9864);
	ctx.f12.f64 = f64(temp.f32);
	// lwz r11,300(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 300);
	// stfs f12,96(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// add r28,r3,r11
	ctx.r28.u64 = ctx.r3.u64 + ctx.r11.u64;
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stfs f13,84(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lfs f12,-9868(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9868);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f12,88(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,-9872(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9872);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f12,80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lfs f12,-9876(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9876);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f12,88(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lfs f12,-9880(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9880);
	ctx.f12.f64 = f64(temp.f32);
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// stfs f13,84(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f12,80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v0,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// lvlx v12,0,r26
	temp.u32 = ctx.r26.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r25
	temp.u32 = ctx.r25.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r24
	temp.u32 = ctx.r24.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lfs f0,-9884(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9884);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f13,88(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// addi r8,r1,88
	ctx.r8.s64 = ctx.r1.s64 + 88;
	// addi r7,r1,84
	ctx.r7.s64 = ctx.r1.s64 + 84;
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// lfs f0,-9888(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9888);
	ctx.f0.f64 = f64(temp.f32);
	// addi r4,r1,160
	ctx.r4.s64 = ctx.r1.s64 + 160;
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// li r5,3
	ctx.r5.s64 = 3;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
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
	// stw r5,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r5.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x8276b818
	ctx.lr = 0x826AB030;
	sub_8276B818(ctx, base);
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// lwz r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// rlwinm r10,r3,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 4) & 0xFFFFFFF0;
	// li r27,0
	ctx.r27.s64 = 0;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// lvx128 v127,r10,r11
	ea = (ctx.r10.u32 + ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// ble cr6,0x826ab0d4
	if (!ctx.cr6.gt) goto loc_826AB0D4;
	// li r29,0
	ctx.r29.s64 = 0;
	// li r26,30
	ctx.r26.s64 = 30;
loc_826AB054:
	// lwz r11,48(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// add r3,r29,r11
	ctx.r3.u64 = ctx.r29.u64 + ctx.r11.u64;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,20(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 20);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x826AB06C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826ab0c0
	if (!ctx.cr6.eq) goto loc_826AB0C0;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stw r26,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r26.u32);
	// bl 0x8276b818
	ctx.lr = 0x826AB080;
	sub_8276B818(ctx, base);
	// clrldi r6,r3,32
	ctx.r6.u64 = ctx.r3.u64 & 0xFFFFFFFF;
	// lwz r11,48(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// vor128 v1,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// add r11,r29,r11
	ctx.r11.u64 = ctx.r29.u64 + ctx.r11.u64;
	// std r6,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r6.u64);
	// lfd f0,88(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r4,16(r5)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + 16);
	// frsp f1,f13
	ctx.f1.f64 = f64(f32(ctx.f13.f64));
	// mtctr r4
	ctx.ctr.u64 = ctx.r4.u64;
	// bctrl 
	ctx.lr = 0x826AB0B4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplw cr6,r30,r28
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r28.u32, ctx.xer);
	// bge cr6,0x826ab0d4
	if (!ctx.cr6.lt) goto loc_826AB0D4;
loc_826AB0C0:
	// lwz r3,16(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// addi r29,r29,224
	ctx.r29.s64 = ctx.r29.s64 + 224;
	// cmplw cr6,r27,r3
	ctx.cr6.Compare<u32>(ctx.r27.u32, ctx.r3.u32, ctx.xer);
	// blt cr6,0x826ab054
	if (ctx.cr6.lt) goto loc_826AB054;
loc_826AB0D4:
	// li r11,60
	ctx.r11.s64 = 60;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stw r11,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r11.u32);
	// bl 0x8276b818
	ctx.lr = 0x826AB0E4;
	sub_8276B818(ctx, base);
	// addi r10,r3,120
	ctx.r10.s64 = ctx.r3.s64 + 120;
	// clrldi r9,r10,32
	ctx.r9.u64 = ctx.r10.u64 & 0xFFFFFFFF;
	// std r9,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r9.u64);
	// lfd f12,96(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f11,f12
	ctx.f11.f64 = f64(ctx.f12.s64);
	// frsp f10,f11
	ctx.f10.f64 = f64(f32(ctx.f11.f64));
	// stfs f10,24(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// addi r1,r1,272
	ctx.r1.s64 = ctx.r1.s64 + 272;
	// li r0,-96
	ctx.r0.s64 = -96;
	// lvx128 v127,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826C6758) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// mulli r10,r4,28
	ctx.r10.s64 = static_cast<i64>(ctx.r4.u64 * static_cast<u64>(28));
	// addi r11,r11,6592
	ctx.r11.s64 = ctx.r11.s64 + 6592;
	// addi r9,r11,16
	ctx.r9.s64 = ctx.r11.s64 + 16;
	// lwzx r3,r10,r9
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826C7300) {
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
	// lis r10,127
	ctx.r10.s64 = 8323072;
	// ori r4,r10,6160
	ctx.r4.u64 = ctx.r10.u64 | 6160;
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
	ctx.lr = 0x826C7334;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r6,3
	ctx.r6.s64 = 196608;
	// lwz r7,0(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// ori r4,r6,28944
	ctx.r4.u64 = ctx.r6.u64 | 28944;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// lwz r11,4(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// stw r5,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r5.u32);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x826C7358;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// li r5,2
	ctx.r5.s64 = 2;
	// addi r3,r31,88
	ctx.r3.s64 = ctx.r31.s64 + 88;
	// lwz r4,36(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// bl 0x82715e68
	ctx.lr = 0x826C7368;
	sub_82715E68(ctx, base);
	// li r7,256
	ctx.r7.s64 = 256;
	// li r6,256
	ctx.r6.s64 = 256;
	// lwz r4,36(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// li r5,2
	ctx.r5.s64 = 2;
	// addi r3,r31,48
	ctx.r3.s64 = ctx.r31.s64 + 48;
	// bl 0x82714790
	ctx.lr = 0x826C7380;
	sub_82714790(ctx, base);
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

DEFINE_REX_FUNC(sub_826C9F08) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x826C9F10;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,72(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 72);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x826C9F2C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// rlwinm r29,r29,2,0,29
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r30,r11,-18200
	ctx.r30.s64 = ctx.r11.s64 + -18200;
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// add r9,r3,r11
	ctx.r9.u64 = ctx.r3.u64 + ctx.r11.u64;
	// lwzx r10,r29,r30
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r30.u32);
	// rlwinm r11,r9,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,16(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x826C9F5C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,72(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 72);
	// stw r11,288(r31)
	REX_STORE_U32(ctx.r31.u32 + 288, ctx.r11.u32);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x826C9F78;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r29,r30
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r30.u32);
	// add r4,r3,r11
	ctx.r4.u64 = ctx.r3.u64 + ctx.r11.u64;
	// rlwinm r11,r4,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x826C9F9C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826CD5C0) {
	REX_FUNC_PROLOGUE();
	// addi r11,r4,-1
	ctx.r11.s64 = ctx.r4.s64 + -1;
	// cmplwi cr6,r11,10
	ctx.cr6.Compare<u32>(ctx.r11.u32, 10, ctx.xer);
	// bgt cr6,0x826cd618
	if (ctx.cr6.gt) goto loc_826CD618;
	// lis r12,-32147
	ctx.r12.s64 = -2106785792;
	// addi r12,r12,-10780
	ctx.r12.s64 = ctx.r12.s64 + -10780;
	// rlwinm r0,r11,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r11.u32) {
	case 0:
		goto loc_826CD610;
	case 1:
		goto loc_826CD610;
	case 2:
		goto loc_826CD618;
	case 3:
		goto loc_826CD610;
	case 4:
		goto loc_826CD610;
	case 5:
		goto loc_826CD618;
	case 6:
		goto loc_826CD610;
	case 7:
		goto loc_826CD610;
	case 8:
		goto loc_826CD618;
	case 9:
		goto loc_826CD610;
	case 10:
		goto loc_826CD610;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_826CD610:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
loc_826CD618:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826D6378) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x826D6380;
	__savegprlr_29(ctx, base);
	// lis r9,-31984
	ctx.r9.s64 = -2096103424;
	// lis r7,-32061
	ctx.r7.s64 = -2101149696;
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// addi r31,r11,568
	ctx.r31.s64 = ctx.r11.s64 + 568;
	// lbz r29,7995(r9)
	ctx.r29.u64 = REX_LOAD_U8(ctx.r9.u32 + 7995);
	// lis r9,-32015
	ctx.r9.s64 = -2098135040;
	// lfs f11,-24724(r7)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -24724);
	ctx.f11.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r9,r9,-7008
	ctx.r9.s64 = ctx.r9.s64 + -7008;
	// li r7,64
	ctx.r7.s64 = 64;
	// addi r30,r10,10552
	ctx.r30.s64 = ctx.r10.s64 + 10552;
	// addi r10,r11,-24360
	ctx.r10.s64 = ctx.r11.s64 + -24360;
	// lis r11,-32015
	ctx.r11.s64 = -2098135040;
	// lis r5,-32232
	ctx.r5.s64 = -2112356352;
	// lvx128 v5,r7,r9
	ea = (ctx.r7.u32 + ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r6,-32229
	ctx.r6.s64 = -2112159744;
	// addi r11,r11,-6880
	ctx.r11.s64 = ctx.r11.s64 + -6880;
	// li r9,64
	ctx.r9.s64 = 64;
	// li r8,0
	ctx.r8.s64 = 0;
	// lfs f0,-11580(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// li r4,1
	ctx.r4.s64 = 1;
	// lfs f10,29316(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 29316);
	ctx.f10.f64 = f64(temp.f32);
	// lvx128 v4,r9,r11
	ea = (ctx.r9.u32 + ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_826D63E0:
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x826d6558
	if (!ctx.cr6.eq) goto loc_826D6558;
	// lfs f13,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// fcmpu cr6,f13,f0
	ctx.cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// bgt cr6,0x826d63fc
	if (ctx.cr6.gt) goto loc_826D63FC;
	// li r11,0
	ctx.r11.s64 = 0;
loc_826D63FC:
	// fcmpu cr6,f13,f0
	ctx.cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// ble cr6,0x826d640c
	if (!ctx.cr6.gt) goto loc_826D640C;
	// fsubs f13,f13,f11
	ctx.f13.f64 = f64(f32(ctx.f13.f64 - ctx.f11.f64));
	// stfs f13,0(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
loc_826D640C:
	// lfs f12,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	ctx.cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// bgt cr6,0x826d6558
	if (ctx.cr6.gt) goto loc_826D6558;
	// bso cr6,0x826d6558
	if (ctx.cr6.so) goto loc_826D6558;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x826d6558
	if (ctx.cr6.eq) goto loc_826D6558;
	// addi r9,r1,-96
	ctx.r9.s64 = ctx.r1.s64 + -96;
	// lfs f9,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f9.f64 = f64(temp.f32);
	// addi r7,r1,-108
	ctx.r7.s64 = ctx.r1.s64 + -108;
	// lfs f8,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f9,-112(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -112, temp.u32);
	// addi r6,r1,-100
	ctx.r6.s64 = ctx.r1.s64 + -100;
	// stfs f8,-108(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -108, temp.u32);
	// addi r5,r1,-112
	ctx.r5.s64 = ctx.r1.s64 + -112;
	// stfs f0,-104(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -104, temp.u32);
	// addi r11,r1,-104
	ctx.r11.s64 = ctx.r1.s64 + -104;
	// stvx v5,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltisw v10,1
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_set1_epi32(int(0x1)));
	// stfs f0,-92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -92, temp.u32);
	// vspltisw v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_set1_epi32(int(0x0)));
	// stfs f0,-100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -100, temp.u32);
	// addi r9,r1,-48
	ctx.r9.s64 = ctx.r1.s64 + -48;
	// lvlx v0,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-80
	ctx.r7.s64 = ctx.r1.s64 + -80;
	// lvlx v11,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r1,-64
	ctx.r11.s64 = ctx.r1.s64 + -64;
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vcfsx v11,v10,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v11.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v10.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// stvx v4,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,-76(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r6,r1,-96
	ctx.r6.s64 = ctx.r1.s64 + -96;
	// lvx128 v8,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v13,v0,v8
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32)));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvx128 v7,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v8,v0,v7
	simde_mm_store_ps(ctx.v8.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32)));
	// vmsum3fp128 v0,v13,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v7,v0,v11
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vcmpeqfp v12,v0,v9
	simde_mm_store_ps(ctx.v12.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vmulfp128 v6,v13,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v11,v7,v6,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v6.f32)), simde_mm_load_ps(ctx.v11.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v13,v13,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vcfsx v11,v10,1
	simde_mm_store_ps(ctx.v11.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v10.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// vmulfp128 v13,v0,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v12,v13,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// vmsum3fp128 v0,v8,v8
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v8.f32), 0xEF));
	// stvx v12,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r11,48(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 48);
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vcmpeqfp v12,v0,v9
	simde_mm_store_ps(ctx.v12.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vmulfp128 v10,v0,v11
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vmulfp128 v9,v13,v13
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v11,v10,v9,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v11.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v13,v13,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// lfs f7,-64(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + -64);
	ctx.f7.f64 = f64(temp.f32);
	// fabs f13,f7
	ctx.f13.u64 = ctx.f7.u64 & ~0x8000000000000000;
	// vmulfp128 v13,v0,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v12,v13,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v12,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r9,r11,3,0,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// lfs f6,-48(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + -48);
	ctx.f6.f64 = f64(temp.f32);
	// fabs f12,f6
	ctx.f12.u64 = ctx.f6.u64 & ~0x8000000000000000;
	// fcmpu cr6,f13,f12
	ctx.cr6.Compare(ctx.f13.f64, ctx.f12.f64);
	// ble cr6,0x826d6534
	if (!ctx.cr6.gt) goto loc_826D6534;
	// addi r7,r10,4
	ctx.r7.s64 = ctx.r10.s64 + 4;
	// addi r5,r10,8
	ctx.r5.s64 = ctx.r10.s64 + 8;
	// b 0x826d653c
	goto loc_826D653C;
loc_826D6534:
	// addi r7,r10,16
	ctx.r7.s64 = ctx.r10.s64 + 16;
	// addi r5,r10,20
	ctx.r5.s64 = ctx.r10.s64 + 20;
loc_826D653C:
	// stwx r4,r9,r7
	REX_STORE_U32(ctx.r9.u32 + ctx.r7.u32, ctx.r4.u32);
	// lwz r11,48(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 48);
	// stfs f10,0(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r7,r11,r9
	ctx.r7.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// sthx r8,r11,r5
	REX_STORE_U16(ctx.r11.u32 + ctx.r5.u32, ctx.r8.u16);
loc_826D6558:
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r30,r30,512
	ctx.r30.s64 = ctx.r30.s64 + 512;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// cmpwi cr6,r8,2
	ctx.cr6.Compare<i32>(ctx.r8.s32, 2, ctx.xer);
	// blt cr6,0x826d63e0
	if (ctx.cr6.lt) goto loc_826D63E0;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826F5498) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// addi r4,r11,30372
	ctx.r4.s64 = ctx.r11.s64 + 30372;
	// b 0x826f54b8
	REX_MUSTTAIL return sub_826F54B8(ctx, base);
}

DEFINE_REX_FUNC(sub_826F5B78) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lwz r11,36(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 36);
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lis r9,-32014
	ctx.r9.s64 = -2098069504;
	// rlwinm r6,r11,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r10,23888
	ctx.r10.s64 = ctx.r10.s64 + 23888;
	// add r4,r11,r6
	ctx.r4.u64 = ctx.r11.u64 + ctx.r6.u64;
	// addi r5,r10,252
	ctx.r5.s64 = ctx.r10.s64 + 252;
	// rlwinm r3,r4,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// lis r8,-32069
	ctx.r8.s64 = -2101673984;
	// addi r9,r9,31520
	ctx.r9.s64 = ctx.r9.s64 + 31520;
	// addi r7,r8,29148
	ctx.r7.s64 = ctx.r8.s64 + 29148;
	// li r8,0
	ctx.r8.s64 = 0;
	// lwzx r11,r3,r5
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r5.u32);
	// lis r5,-32013
	ctx.r5.s64 = -2098003968;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r31,r5,-26272
	ctx.r31.s64 = ctx.r5.s64 + -26272;
	// lwz r6,40(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 40);
	// stw r9,80(r31)
	REX_STORE_U32(ctx.r31.u32 + 80, ctx.r9.u32);
	// add r11,r6,r11
	ctx.r11.u64 = ctx.r6.u64 + ctx.r11.u64;
	// stw r7,88(r31)
	REX_STORE_U32(ctx.r31.u32 + 88, ctx.r7.u32);
	// li r7,44
	ctx.r7.s64 = 44;
	// stw r7,92(r31)
	REX_STORE_U32(ctx.r31.u32 + 92, ctx.r7.u32);
	// li r7,13
	ctx.r7.s64 = 13;
	// stw r7,100(r31)
	REX_STORE_U32(ctx.r31.u32 + 100, ctx.r7.u32);
	// li r7,0
	ctx.r7.s64 = 0;
	// stw r7,108(r31)
	REX_STORE_U32(ctx.r31.u32 + 108, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r7,112(r31)
	REX_STORE_U32(ctx.r31.u32 + 112, ctx.r7.u32);
	// stw r11,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f0,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// b 0x826f5c0c
	goto loc_826F5C0C;
loc_826F5C08:
	// lwz r9,80(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
loc_826F5C0C:
	// add r11,r10,r9
	ctx.r11.u64 = ctx.r10.u64 + ctx.r9.u64;
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// stfs f0,16(r11)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// add r9,r10,r11
	ctx.r9.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r10,r10,176
	ctx.r10.s64 = ctx.r10.s64 + 176;
	// stfs f0,12(r9)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r9.u32 + 12, temp.u32);
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// cmplw cr6,r8,r11
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x826f5c08
	if (ctx.cr6.lt) goto loc_826F5C08;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x826F5C48;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x826f5ce4
	if (ctx.cr6.eq) goto loc_826F5CE4;
	// lwz r10,84(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x826f5ce4
	if (ctx.cr6.eq) goto loc_826F5CE4;
	// lwz r7,92(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// cmplwi cr6,r7,17
	ctx.cr6.Compare<u32>(ctx.r7.u32, 17, ctx.xer);
	// ble cr6,0x826f5c80
	if (!ctx.cr6.gt) goto loc_826F5C80;
	// lis r10,-32145
	ctx.r10.s64 = -2106654720;
	// addi r6,r10,25040
	ctx.r6.s64 = ctx.r10.s64 + 25040;
	// stw r6,3016(r11)
	REX_STORE_U32(ctx.r11.u32 + 3016, ctx.r6.u32);
	// lwz r10,84(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
loc_826F5C80:
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x826f5ce4
	if (ctx.cr6.eq) goto loc_826F5CE4;
	// lwz r5,92(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// cmplwi cr6,r5,8
	ctx.cr6.Compare<u32>(ctx.r5.u32, 8, ctx.xer);
	// ble cr6,0x826f5ca8
	if (!ctx.cr6.gt) goto loc_826F5CA8;
	// lis r10,-32145
	ctx.r10.s64 = -2106654720;
	// addi r4,r10,25040
	ctx.r4.s64 = ctx.r10.s64 + 25040;
	// stw r4,1432(r11)
	REX_STORE_U32(ctx.r11.u32 + 1432, ctx.r4.u32);
	// lwz r10,84(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
loc_826F5CA8:
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x826f5ce4
	if (ctx.cr6.eq) goto loc_826F5CE4;
	// lwz r3,92(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// cmplwi cr6,r3,16
	ctx.cr6.Compare<u32>(ctx.r3.u32, 16, ctx.xer);
	// ble cr6,0x826f5ce4
	if (!ctx.cr6.gt) goto loc_826F5CE4;
	// lis r10,-32145
	ctx.r10.s64 = -2106654720;
	// addi r9,r10,25040
	ctx.r9.s64 = ctx.r10.s64 + 25040;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// stw r9,2840(r11)
	REX_STORE_U32(ctx.r11.u32 + 2840, ctx.r9.u32);
	// stw r31,25824(r10)
	REX_STORE_U32(ctx.r10.u32 + 25824, ctx.r31.u32);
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
loc_826F5CE4:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stw r31,25824(r11)
	REX_STORE_U32(ctx.r11.u32 + 25824, ctx.r31.u32);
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

DEFINE_REX_FUNC(sub_826FE430) {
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
	// li r12,-48
	ctx.r12.s64 = -48;
	// stvx128 v127,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stwu r1,-224(r1)
	ea = -224 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// vor128 v127,v1,v1
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v1.u8));
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// li r8,8
	ctx.r8.s64 = 8;
	// lwz r11,528(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 528);
	// lwz r10,16(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r11,r11,3
	ctx.r11.s64 = ctx.r11.s64 + 3;
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_826FE474:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x826fe474
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826FE474;
	// addi r7,r1,160
	ctx.r7.s64 = ctx.r1.s64 + 160;
	// vspltw128 v0,v127,2
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x55));
	// addi r6,r1,144
	ctx.r6.s64 = ctx.r1.s64 + 144;
	// vspltw128 v13,v127,1
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0xAA));
	// addi r5,r1,128
	ctx.r5.s64 = ctx.r1.s64 + 128;
	// vspltw128 v12,v127,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0xFF));
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// lfs f0,160(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 160);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// fadds f0,f0,f1
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f1.f64));
	// lvx128 v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v0,v10,v0,v11
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32)), simde_mm_load_ps(ctx.v11.f32)));
	// lvx128 v9,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v8,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// fmuls f13,f0,f0
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.f13.f64 = f64(f32(ctx.f0.f64 * ctx.f0.f64));
	// vmaddfp v0,v13,v9,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v0.f32)));
	// vmaddfp v13,v12,v8,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v0.f32)));
	// vmsum3fp128 v7,v13,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// stvx v7,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f12,96(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f13
	ctx.cr6.Compare(ctx.f12.f64, ctx.f13.f64);
	// ble cr6,0x826fe4ec
	if (!ctx.cr6.gt) goto loc_826FE4EC;
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x826fe680
	goto loc_826FE680;
loc_826FE4EC:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f11,160(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 160);
	ctx.f11.f64 = f64(temp.f32);
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// addi r8,r1,92
	ctx.r8.s64 = ctx.r1.s64 + 92;
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// addi r6,r1,84
	ctx.r6.s64 = ctx.r1.s64 + 84;
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fdivs f10,f0,f11
	ctx.f10.f64 = f64(f32(ctx.f0.f64 / ctx.f11.f64));
	// stfs f10,80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r31,560
	ctx.r9.s64 = ctx.r31.s64 + 560;
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r1,92
	ctx.r4.s64 = ctx.r1.s64 + 92;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lfd f12,-14896(r11)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r11.u32 + -14896);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r3,r1,92
	ctx.r3.s64 = ctx.r1.s64 + 92;
	// vmulfp128 v4,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v4.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// lvx128 v6,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// addi r10,r10,192
	ctx.r10.s64 = ctx.r10.s64 + 192;
	// lfs f13,14864(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 14864);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// addi r30,r1,92
	ctx.r30.s64 = ctx.r1.s64 + 92;
	// lfs f11,29316(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29316);
	ctx.f11.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fsubs f9,f13,f11
	ctx.f9.f64 = f64(f32(ctx.f13.f64 - ctx.f11.f64));
	// stvx v4,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfd f11,-14904(r11)
	ctx.f11.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f10,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f10.f64 = f64(temp.f32);
	// addi r11,r31,480
	ctx.r11.s64 = ctx.r31.s64 + 480;
	// fsel f13,f9,f13,f12
	ctx.f13.f64 = ctx.f9.f64 >= 0.0 ? ctx.f13.f64 : ctx.f12.f64;
	// stfs f10,80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvx128 v5,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// fsubs f8,f13,f0
	ctx.f8.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// fsel f0,f8,f11,f13
	ctx.f0.f64 = ctx.f8.f64 >= 0.0 ? ctx.f11.f64 : ctx.f13.f64;
	// lfs f7,96(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f6,100(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f6,92(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// stfs f7,88(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,92
	ctx.r8.s64 = ctx.r1.s64 + 92;
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f2,92(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvlx v10,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v12,v10,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0xFF));
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v9,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vspltw v11,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// stfs f2,92(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// vmulfp128 v13,v6,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vmulfp128 v13,v13,v11
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vaddfp v3,v5,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v3,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r31,512
	ctx.r11.s64 = ctx.r31.s64 + 512;
	// lvx128 v2,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v0,v2,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v2.f32), simde_mm_load_ps(ctx.v0.f32)));
	// lvlx v13,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v13,v13,0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0xFF));
	// stfs f0,92(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvx128 v1,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v0,v0,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vspltw v13,v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0xFF));
	// vmulfp128 v0,v0,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vaddfp v31,v1,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v1.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v31,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r7,928(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 928);
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// bne cr6,0x826fe67c
	if (!ctx.cr6.eq) goto loc_826FE67C;
	// li r6,1
	ctx.r6.s64 = 1;
	// lwz r11,576(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 576);
	// li r4,0
	ctx.r4.s64 = 0;
	// cmplwi cr6,r11,503
	ctx.cr6.Compare<u32>(ctx.r11.u32, 503, ctx.xer);
	// stw r6,928(r31)
	REX_STORE_U32(ctx.r31.u32 + 928, ctx.r6.u32);
	// stw r4,932(r31)
	REX_STORE_U32(ctx.r31.u32 + 932, ctx.r4.u32);
	// bgt cr6,0x826fe650
	if (ctx.cr6.gt) goto loc_826FE650;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// rlwinm r5,r11,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r10,-28096
	ctx.r10.s64 = ctx.r10.s64 + -28096;
	// lwzx r4,r5,r10
	ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r10.u32);
loc_826FE650:
	// addi r30,r31,800
	ctx.r30.s64 = ctx.r31.s64 + 800;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82549710
	ctx.lr = 0x826FE65C;
	sub_82549710(ctx, base);
	// addi r4,r31,848
	ctx.r4.s64 = ctx.r31.s64 + 848;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stvx128 v127,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x8257e398
	ctx.lr = 0x826FE66C;
	sub_8257E398(ctx, base);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x826FE67C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_826FE67C:
	// li r3,1
	ctx.r3.s64 = 1;
loc_826FE680:
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// li r0,-48
	ctx.r0.s64 = -48;
	// lvx128 v127,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8271BA40) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x8271BA48;
	__savegprlr_27(ctx, base);
	// stfd f30,-64(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -64, ctx.f30.u64);
	// stfd f31,-56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -56, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// lwz r31,4(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x8271bbac
	if (ctx.cr6.eq) goto loc_8271BBAC;
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// li r29,0
	ctx.r29.s64 = 0;
	// li r28,1
	ctx.r28.s64 = 1;
	// lfs f30,-11580(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f30.f64 = f64(temp.f32);
	// lfs f31,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
loc_8271BA80:
	// lwz r11,88(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 88);
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8271BA94;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,108(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 108);
	// lfs f0,92(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 92);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,96(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 96);
	ctx.f13.f64 = f64(temp.f32);
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// blt cr6,0x8271bba0
	if (ctx.cr6.lt) goto loc_8271BBA0;
	// bso cr6,0x8271bba0
	if (ctx.cr6.so) goto loc_8271BBA0;
	// lwz r10,4(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// cmplw cr6,r10,r31
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r31.u32, ctx.xer);
	// lwz r10,112(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 112);
	// bne cr6,0x8271baf8
	if (!ctx.cr6.eq) goto loc_8271BAF8;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8271bacc
	if (ctx.cr6.eq) goto loc_8271BACC;
	// stw r11,108(r10)
	REX_STORE_U32(ctx.r10.u32 + 108, ctx.r11.u32);
loc_8271BACC:
	// lwz r11,108(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 108);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8271bae0
	if (ctx.cr6.eq) goto loc_8271BAE0;
	// lwz r8,112(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 112);
	// stw r8,112(r11)
	REX_STORE_U32(ctx.r11.u32 + 112, ctx.r8.u32);
loc_8271BAE0:
	// lwz r7,108(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 108);
	// lfs f12,96(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 96);
	ctx.f12.f64 = f64(temp.f32);
	// fadds f11,f12,f31
	ctx.f11.f64 = f64(f32(ctx.f12.f64 + ctx.f31.f64));
	// stfs f11,92(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 92, temp.u32);
	// stw r7,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r7.u32);
	// b 0x8271bb24
	goto loc_8271BB24;
loc_8271BAF8:
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8271bb04
	if (ctx.cr6.eq) goto loc_8271BB04;
	// stw r11,108(r10)
	REX_STORE_U32(ctx.r10.u32 + 108, ctx.r11.u32);
loc_8271BB04:
	// lwz r11,108(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 108);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8271bb18
	if (ctx.cr6.eq) goto loc_8271BB18;
	// lwz r6,112(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 112);
	// stw r6,112(r11)
	REX_STORE_U32(ctx.r11.u32 + 112, ctx.r6.u32);
loc_8271BB18:
	// lfs f10,96(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 96);
	ctx.f10.f64 = f64(temp.f32);
	// fadds f9,f10,f31
	ctx.f9.f64 = f64(f32(ctx.f10.f64 + ctx.f31.f64));
	// stfs f9,92(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 92, temp.u32);
loc_8271BB24:
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r5,r31,64
	ctx.r5.s64 = ctx.r31.s64 + 64;
	// addi r4,r31,48
	ctx.r4.s64 = ctx.r31.s64 + 48;
	// stfs f30,100(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 100, temp.u32);
	// addi r3,r31,32
	ctx.r3.s64 = ctx.r31.s64 + 32;
	// stfs f30,92(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 92, temp.u32);
	// stfs f31,96(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 96, temp.u32);
	// stw r29,108(r31)
	REX_STORE_U32(ctx.r31.u32 + 108, ctx.r29.u32);
	// stfs f30,80(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 80, temp.u32);
	// stw r29,112(r31)
	REX_STORE_U32(ctx.r31.u32 + 112, ctx.r29.u32);
	// stfs f31,88(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 88, temp.u32);
	// stw r28,104(r31)
	REX_STORE_U32(ctx.r31.u32 + 104, ctx.r28.u32);
	// stfs f31,84(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 84, temp.u32);
	// stw r29,116(r31)
	REX_STORE_U32(ctx.r31.u32 + 116, ctx.r29.u32);
	// stvx v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8271bb9c
	if (ctx.cr6.eq) goto loc_8271BB9C;
	// lwz r10,108(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// stw r31,108(r11)
	REX_STORE_U32(ctx.r11.u32 + 108, ctx.r31.u32);
	// stw r11,112(r31)
	REX_STORE_U32(ctx.r31.u32 + 112, ctx.r11.u32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// lwz r11,108(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// stw r10,108(r11)
	REX_STORE_U32(ctx.r11.u32 + 108, ctx.r10.u32);
	// beq cr6,0x8271bba0
	if (ctx.cr6.eq) goto loc_8271BBA0;
	// stw r31,112(r10)
	REX_STORE_U32(ctx.r10.u32 + 112, ctx.r31.u32);
	// b 0x8271bba0
	goto loc_8271BBA0;
loc_8271BB9C:
	// stw r31,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r31.u32);
loc_8271BBA0:
	// mr r31,r9
	ctx.r31.u64 = ctx.r9.u64;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8271ba80
	if (!ctx.cr6.eq) goto loc_8271BA80;
loc_8271BBAC:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lfd f30,-64(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// lfd f31,-56(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827283F0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dcc
	ctx.lr = 0x827283F8;
	__savegprlr_17(ctx, base);
	// stfd f30,-144(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -144, ctx.f30.u64);
	// stfd f31,-136(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -136, ctx.f31.u64);
	// stwu r1,-288(r1)
	ea = -288 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r25,-31974
	ctx.r25.s64 = -2095448064;
	// mr r23,r3
	ctx.r23.u64 = ctx.r3.u64;
	// mulli r10,r23,156
	ctx.r10.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(156));
	// lbz r11,-4940(r25)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r25.u32 + -4940);
	// extsb r5,r11
	ctx.r5.s64 = ctx.r11.s8;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// cmpwi cr6,r5,-1
	ctx.cr6.Compare<i32>(ctx.r5.s32, -1, ctx.xer);
	// addi r22,r11,15168
	ctx.r22.s64 = ctx.r11.s64 + 15168;
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// addi r9,r22,1
	ctx.r9.s64 = ctx.r22.s64 + 1;
	// addi r21,r11,-24584
	ctx.r21.s64 = ctx.r11.s64 + -24584;
	// lbzx r8,r10,r9
	ctx.r8.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r9.u32);
	// lbzx r26,r8,r21
	ctx.r26.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r21.u32);
	// beq cr6,0x82728634
	if (ctx.cr6.eq) goto loc_82728634;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lhz r11,-4936(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + -4936);
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// beq cr6,0x82728634
	if (ctx.cr6.eq) goto loc_82728634;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// li r9,255
	ctx.r9.s64 = 255;
	// addi r10,r10,-5160
	ctx.r10.s64 = ctx.r10.s64 + -5160;
	// li r28,38
	ctx.r28.s64 = 38;
	// li r20,0
	ctx.r20.s64 = 0;
	// lis r18,-31912
	ctx.r18.s64 = -2091384832;
	// lis r24,-31974
	ctx.r24.s64 = -2095448064;
	// stb r9,32(r10)
	REX_STORE_U8(ctx.r10.u32 + 32, ctx.r9.u8);
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lis r9,-32229
	ctx.r9.s64 = -2112159744;
	// lis r19,-31974
	ctx.r19.s64 = -2095448064;
	// lfs f30,-400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f30.f64 = f64(temp.f32);
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// lfs f31,28900(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 28900);
	ctx.f31.f64 = f64(temp.f32);
	// stfs f30,-5500(r10)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r10.u32 + -5500, temp.u32);
	// lis r10,-32234
	ctx.r10.s64 = -2112487424;
	// addi r27,r10,-10512
	ctx.r27.s64 = ctx.r10.s64 + -10512;
	// lis r10,-32070
	ctx.r10.s64 = -2101739520;
	// addi r17,r10,-29656
	ctx.r17.s64 = ctx.r10.s64 + -29656;
loc_82728498:
	// extsh r29,r11
	ctx.r29.s64 = ctx.r11.s16;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// bl 0x82725468
	ctx.lr = 0x827284AC;
	sub_82725468(ctx, base);
	// cmpwi cr6,r20,0
	ctx.cr6.Compare<i32>(ctx.r20.s32, 0, ctx.xer);
	// beq cr6,0x827284c8
	if (ctx.cr6.eq) goto loc_827284C8;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x82725560
	ctx.lr = 0x827284BC;
	sub_82725560(ctx, base);
	// clrlwi r6,r3,24
	ctx.r6.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x82728634
	if (!ctx.cr6.eq) goto loc_82728634;
loc_827284C8:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x82725560
	ctx.lr = 0x827284D0;
	sub_82725560(ctx, base);
	// clrlwi r5,r3,24
	ctx.r5.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x827284e8
	if (!ctx.cr6.eq) goto loc_827284E8;
	// lwz r4,96(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// cmplw cr6,r4,r17
	ctx.cr6.Compare<u32>(ctx.r4.u32, ctx.r17.u32, ctx.xer);
	// bne cr6,0x82728634
	if (!ctx.cr6.eq) goto loc_82728634;
loc_827284E8:
	// lbz r11,-4940(r25)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r25.u32 + -4940);
	// addi r3,r27,96
	ctx.r3.s64 = ctx.r27.s64 + 96;
	// extsb r5,r11
	ctx.r5.s64 = ctx.r11.s8;
	// rlwinm r11,r26,2,22,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r26.u32 | (ctx.r26.u64 << 32), 2) & 0x3FC;
	// lwzx r10,r11,r3
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r3.u32);
	// lbzx r9,r10,r5
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r5.u32);
	// cmpw cr6,r29,r9
	ctx.cr6.Compare<i32>(ctx.r29.s32, ctx.r9.s32, ctx.xer);
	// bge cr6,0x82728634
	if (!ctx.cr6.lt) goto loc_82728634;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x827253e0
	ctx.lr = 0x82728510;
	sub_827253E0(ctx, base);
	// clrlwi r8,r3,24
	ctx.r8.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x82728528
	if (ctx.cr6.eq) goto loc_82728528;
	// addi r7,r29,1
	ctx.r7.s64 = ctx.r29.s64 + 1;
	// extsh r11,r7
	ctx.r11.s64 = ctx.r7.s16;
	// b 0x82728498
	goto loc_82728498;
loc_82728528:
	// cmpwi cr6,r20,0
	ctx.cr6.Compare<i32>(ctx.r20.s32, 0, ctx.xer);
	// beq cr6,0x8272853c
	if (ctx.cr6.eq) goto loc_8272853C;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,-5496(r19)
	REX_STORE_U32(ctx.r19.u32 + -5496, ctx.r11.u32);
	// b 0x8272855c
	goto loc_8272855C;
loc_8272853C:
	// li r11,2
	ctx.r11.s64 = 2;
	// extsh r31,r28
	ctx.r31.s64 = ctx.r28.s16;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// stw r11,-5496(r19)
	REX_STORE_U32(ctx.r19.u32 + -5496, ctx.r11.u32);
	// bl 0x82728140
	ctx.lr = 0x82728554;
	sub_82728140(ctx, base);
	// addi r6,r31,28
	ctx.r6.s64 = ctx.r31.s64 + 28;
	// extsh r28,r6
	ctx.r28.s64 = ctx.r6.s16;
loc_8272855C:
	// extsh r30,r28
	ctx.r30.s64 = ctx.r28.s16;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// clrlwi r31,r23,24
	ctx.r31.u64 = ctx.r23.u32 & 0xFF;
	// li r7,-1
	ctx.r7.s64 = -1;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82725c20
	ctx.lr = 0x8272857C;
	sub_82725C20(ctx, base);
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82725f38
	ctx.lr = 0x82728590;
	sub_82725F38(ctx, base);
	// lbz r11,-4940(r25)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r25.u32 + -4940);
	// lbz r4,-4934(r24)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r24.u32 + -4934);
	// extsb r5,r11
	ctx.r5.s64 = ctx.r11.s8;
	// mulli r3,r4,156
	ctx.r3.s64 = static_cast<i64>(ctx.r4.u64 * static_cast<u64>(156));
	// addi r11,r22,1
	ctx.r11.s64 = ctx.r22.s64 + 1;
	// lbzx r9,r3,r11
	ctx.r9.u64 = REX_LOAD_U8(ctx.r3.u32 + ctx.r11.u32);
	// rlwinm r11,r29,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 1) & 0xFFFFFFFE;
	// rlwinm r3,r5,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// add r8,r29,r11
	ctx.r8.u64 = ctx.r29.u64 + ctx.r11.u64;
	// rlwinm r10,r8,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xFFFFFFF0;
	// lbzx r7,r9,r21
	ctx.r7.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r21.u32);
	// rotlwi r6,r7,2
	ctx.r6.u64 = __builtin_rotateleft32(ctx.r7.u32, 2);
	// lwzx r4,r6,r27
	ctx.r4.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r27.u32);
	// lwzx r11,r4,r3
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + ctx.r3.u32);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r3,8(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// bl 0x82728d90
	ctx.lr = 0x827285D4;
	sub_82728D90(ctx, base);
	// clrlwi r10,r3,24
	ctx.r10.u64 = ctx.r3.u32 & 0xFF;
	// lfs f0,-11004(r18)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r18.u32 + -11004);
	ctx.f0.f64 = f64(temp.f32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82728610
	if (ctx.cr6.eq) goto loc_82728610;
	// fadds f0,f0,f31
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f31.f64));
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// addi r7,r29,1
	ctx.r7.s64 = ctx.r29.s64 + 1;
	// addi r20,r20,1
	ctx.r20.s64 = ctx.r20.s64 + 1;
	// fctiwz f13,f0
	ctx.f13.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f13,0,r9
	REX_STORE_U32(ctx.r9.u32, ctx.f13.u32);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// add r8,r11,r30
	ctx.r8.u64 = ctx.r11.u64 + ctx.r30.u64;
	// extsh r11,r7
	ctx.r11.s64 = ctx.r7.s16;
	// extsh r28,r8
	ctx.r28.s64 = ctx.r8.s16;
	// b 0x82728498
	goto loc_82728498;
loc_82728610:
	// fctiwz f12,f0
	ctx.f12.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfd f12,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.f12.u64);
	// addi r7,r29,1
	ctx.r7.s64 = ctx.r29.s64 + 1;
	// addi r20,r20,1
	ctx.r20.s64 = ctx.r20.s64 + 1;
	// lhz r11,94(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 94);
	// add r11,r11,r28
	ctx.r11.u64 = ctx.r11.u64 + ctx.r28.u64;
	// addi r28,r11,32
	ctx.r28.s64 = ctx.r11.s64 + 32;
	// extsh r11,r7
	ctx.r11.s64 = ctx.r7.s16;
	// b 0x82728498
	goto loc_82728498;
loc_82728634:
	// addi r1,r1,288
	ctx.r1.s64 = ctx.r1.s64 + 288;
	// lfd f30,-144(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// lfd f31,-136(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -136);
	// b 0x82a02e1c
	__restgprlr_17(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827381E8) {
	REX_FUNC_PROLOGUE();
	// addi r9,r3,32
	ctx.r9.s64 = ctx.r3.s64 + 32;
	// addi r11,r3,16
	ctx.r11.s64 = ctx.r3.s64 + 16;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r10,0
	ctx.r10.s64 = 0;
loc_827381FC:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x827381fc
	if (!ctx.cr6.eq) goto loc_827381FC;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82738D58) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lwz r10,4(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// addi r11,r11,-24396
	ctx.r11.s64 = ctx.r11.s64 + -24396;
	// cmplw cr6,r10,r3
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r3.u32, ctx.xer);
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// beq cr6,0x82738d78
	if (ctx.cr6.eq) goto loc_82738D78;
	// li r11,0
	ctx.r11.s64 = 0;
loc_82738D78:
	// clrlwi r8,r11,24
	ctx.r8.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
	// lis r10,-31912
	ctx.r10.s64 = -2091384832;
	// lwz r11,-10980(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + -10980);
	// cmplw cr6,r11,r3
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r3.u32, ctx.xer);
	// bne cr6,0x82738da4
	if (!ctx.cr6.eq) goto loc_82738DA4;
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r11,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r11.u32);
	// stw r9,-10980(r10)
	REX_STORE_U32(ctx.r10.u32 + -10980, ctx.r9.u32);
	// blr 
	return;
loc_82738DA4:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82738dd4
	if (ctx.cr6.eq) goto loc_82738DD4;
loc_82738DAC:
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplw cr6,r11,r3
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r3.u32, ctx.xer);
	// beq cr6,0x82738dcc
	if (ctx.cr6.eq) goto loc_82738DCC;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82738dac
	if (!ctx.cr6.eq) goto loc_82738DAC;
	// stw r11,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r11.u32);
	// blr 
	return;
loc_82738DCC:
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r7,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r7.u32);
loc_82738DD4:
	// stw r11,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8273F320) {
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
	// addi r10,r10,-24288
	ctx.r10.s64 = ctx.r10.s64 + -24288;
	// lwz r11,148(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 148);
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
	// bne 0x8273f35c
	if (!ctx.cr0.eq) goto loc_8273F35C;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r9,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r9.u32);
loc_8273F35C:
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
	// beq cr6,0x8273f380
	if (ctx.cr6.eq) goto loc_8273F380;
	// bl 0x82a005d0
	ctx.lr = 0x8273F37C;
	sub_82A005D0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_8273F380:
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

DEFINE_REX_FUNC(sub_82741DA8) {
	REX_FUNC_PROLOGUE();
	// lwz r11,64(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 64);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,64(r3)
	REX_STORE_U32(ctx.r3.u32 + 64, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_827426C0) {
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
	// li r12,-80
	ctx.r12.s64 = -80;
	// stvx128 v125,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v125.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,-64
	ctx.r12.s64 = -64;
	// stvx128 v126,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,-48
	ctx.r12.s64 = -48;
	// stvx128 v127,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// vspltisw128 v126,1
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_set1_epi32(int(0x1)));
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw128 v125,0
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r1,88
	ctx.r10.s64 = ctx.r1.s64 + 88;
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// addi r7,r1,92
	ctx.r7.s64 = ctx.r1.s64 + 92;
	// lfs f0,8(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f1,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f1.f64 = f64(temp.f32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lfs f13,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// addi r6,r1,92
	ctx.r6.s64 = ctx.r1.s64 + 92;
	// lfs f12,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// addi r30,r11,15152
	ctx.r30.s64 = ctx.r11.s64 + 15152;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f1,92(r1)
	temp.f32 = f32(ctx.f1.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// stfs f13,80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// stfs f12,88(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v11,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v13,v10,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvx128 v12,r0,r30
	ea = (ctx.r30.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vcsxwfp128 v10,v126,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v126.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// lfs f0,-10904(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10904);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v9,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vspltw v9,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// vor128 v127,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vsubfp128 v12,v12,v127
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vmsum3fp128 v0,v12,v12
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32), 0xEF));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v8,v0,v10
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vcmpeqfp128 v11,v0,v125
	simde_mm_store_ps(ctx.v11.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v125.f32)));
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
	// vmulfp128 v0,v11,v9
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vaddfp128 v0,v127,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82742880
	ctx.lr = 0x827427B8;
	sub_82742880(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lfs f1,-12800(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12800);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82742880
	ctx.lr = 0x827427CC;
	sub_82742880(ctx, base);
	// lvx128 v0,r0,r30
	ea = (ctx.r30.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// vsubfp128 v12,v0,v127
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)));
	// addi r10,r1,92
	ctx.r10.s64 = ctx.r1.s64 + 92;
	// vcsxwfp128 v10,v126,1
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v126.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lfs f0,-32604(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v9,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lfs f1,-10908(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10908);
	ctx.f1.f64 = f64(temp.f32);
	// vmsum3fp128 v0,v12,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32), 0xEF));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v8,v0,v10
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vcmpeqfp128 v11,v0,v125
	simde_mm_store_ps(ctx.v11.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v125.f32)));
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
	// vor128 v13,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// vmaddfp128 v13,v11,v9,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v13,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x827429b0
	ctx.lr = 0x82742838;
	sub_827429B0(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lfs f1,-10912(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10912);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x827429b0
	ctx.lr = 0x8274284C;
	sub_827429B0(ctx, base);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// li r0,-80
	ctx.r0.s64 = -80;
	// lvx128 v125,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v125.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r0,-64
	ctx.r0.s64 = -64;
	// lvx128 v126,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r0,-48
	ctx.r0.s64 = -48;
	// lvx128 v127,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82752678) {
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
	// bl 0x82754f50
	ctx.lr = 0x82752690;
	sub_82754F50(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// not r11,r11
	ctx.r11.u64 = ~ctx.r11.u64;
	// rlwinm. r11,r11,28,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 28) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x827526ec
	if (ctx.cr0.eq) goto loc_827526EC;
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x827526ec
	if (ctx.cr0.eq) goto loc_827526EC;
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addic. r11,r11,-8
	ctx.xer.ca = ctx.r11.u32 > 7;
	ctx.r11.s64 = ctx.r11.s64 + -8;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x827526ec
	if (ctx.cr0.eq) goto loc_827526EC;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// li r11,1
	ctx.r11.s64 = 1;
	// rlwinm r10,r10,20,28,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 20) & 0xF;
	// slw r10,r11,r10
	ctx.r10.u64 = ctx.r10.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r10.u8 & 0x3F));
	// andi. r10,r10,24702
	ctx.r10.u64 = ctx.r10.u64 & 24702;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// cntlzw r10,r10
	ctx.r10.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm r10,r10,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// xori r10,r10,1
	ctx.r10.u64 = ctx.r10.u64 ^ 1;
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq 0x827526ec
	if (ctx.cr0.eq) goto loc_827526EC;
	// stw r11,48(r31)
	REX_STORE_U32(ctx.r31.u32 + 48, ctx.r11.u32);
loc_827526EC:
	// lwz r3,24(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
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

DEFINE_REX_FUNC(sub_82756160) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lwz r8,48(r4)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r4.u32 + 48);
	// li r6,1
	ctx.r6.s64 = 1;
	// lwz r5,11772(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 11772);
	// addi r7,r10,-23624
	ctx.r7.s64 = ctx.r10.s64 + -23624;
	// rlwinm r5,r5,0,0,28
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0xFFFFFFF8;
	// mr r9,r7
	ctx.r9.u64 = ctx.r7.u64;
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stw r8,11456(r3)
	REX_STORE_U32(ctx.r3.u32 + 11456, ctx.r8.u32);
	// rlwinm r5,r5,0,19,14
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0xFFFFFFFFFFFE1FFF;
	// addi r4,r7,-23648
	ctx.r4.s64 = ctx.r7.s64 + -23648;
	// rlwinm r7,r8,16,30,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 16) & 0x3;
	// addi r11,r3,16
	ctx.r11.s64 = ctx.r3.s64 + 16;
	// subfic r31,r7,0
	ctx.xer.ca = ctx.r7.u32 <= 0;
	ctx.r31.u64 = static_cast<u64>(0) - ctx.r7.u64;
	// li r12,1
	ctx.r12.s64 = 1;
	// addi r10,r3,12832
	ctx.r10.s64 = ctx.r3.s64 + 12832;
	// rldicr r12,r12,62,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 62) & 0xFFFFFFFFFFFFFFFF;
	// slw r8,r6,r7
	ctx.r8.u64 = ctx.r7.u8 & 0x20 ? 0 : (ctx.r6.u32 << (ctx.r7.u8 & 0x3F));
	// subfe r7,r31,r31
	temp.u8 = (~ctx.r31.u32 + ctx.r31.u32 < ~ctx.r31.u32) | (~ctx.r31.u32 + ctx.r31.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r7.u64 = ~ctx.r31.u64 + ctx.r31.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r8,r8,-1
	ctx.r8.s64 = ctx.r8.s64 + -1;
	// rlwinm r7,r7,13,15,15
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 13) & 0x10000;
	// clrlwi r8,r8,29
	ctx.r8.u64 = ctx.r8.u32 & 0x7;
	// or r8,r7,r8
	ctx.r8.u64 = ctx.r7.u64 | ctx.r8.u64;
	// or r8,r8,r5
	ctx.r8.u64 = ctx.r8.u64 | ctx.r5.u64;
	// stw r8,11772(r3)
	REX_STORE_U32(ctx.r3.u32 + 11772, ctx.r8.u32);
	// ld r8,16(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 16);
	// oris r8,r8,8192
	ctx.r8.u64 = ctx.r8.u64 | 536870912;
	// std r8,16(r11)
	REX_STORE_U64(ctx.r11.u32 + 16, ctx.r8.u64);
	// ld r8,32(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 32);
	// or r8,r8,r12
	ctx.r8.u64 = ctx.r8.u64 | ctx.r12.u64;
	// std r8,32(r11)
	REX_STORE_U64(ctx.r11.u32 + 32, ctx.r8.u64);
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,4(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// stw r11,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r11.u32);
	// lwz r11,8(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// lwz r11,12(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// bl 0x82758800
	ctx.lr = 0x82756210;
	sub_82758800(ctx, base);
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

DEFINE_REX_FUNC(sub_82757858) {
	REX_FUNC_PROLOGUE();
	// lwz r7,12536(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 12536);
	// stw r4,12144(r3)
	REX_STORE_U32(ctx.r3.u32 + 12144, ctx.r4.u32);
	// cmplwi r7,0
	ctx.cr0.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beqlr 
	if (ctx.cr0.eq) return;
	// lhz r10,52(r7)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r7.u32 + 52);
	// clrlwi r11,r10,28
	ctx.r11.u64 = ctx.r10.u32 & 0xF;
	// cmplwi cr6,r11,2
	ctx.cr6.Compare<u32>(ctx.r11.u32, 2, ctx.xer);
	// beq cr6,0x82757890
	if (ctx.cr6.eq) goto loc_82757890;
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// beq cr6,0x82757890
	if (ctx.cr6.eq) goto loc_82757890;
	// cmplwi cr6,r11,10
	ctx.cr6.Compare<u32>(ctx.r11.u32, 10, ctx.xer);
	// beq cr6,0x82757890
	if (ctx.cr6.eq) goto loc_82757890;
	// cmplwi cr6,r11,12
	ctx.cr6.Compare<u32>(ctx.r11.u32, 12, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
loc_82757890:
	// rlwinm r11,r4,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 1) & 0xFFFFFFFE;
	// li r9,2
	ctx.r9.s64 = 2;
	// slw r11,r9,r11
	ctx.r11.u64 = ctx.r11.u8 & 0x20 ? 0 : (ctx.r9.u32 << (ctx.r11.u8 & 0x3F));
	// and r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 & ctx.r10.u64;
	// clrlwi. r11,r11,28
	ctx.r11.u64 = ctx.r11.u32 & 0xF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bnelr 
	if (!ctx.cr0.eq) return;
	// lwz r11,52(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 52);
	// addi r10,r4,-1
	ctx.r10.s64 = ctx.r4.s64 + -1;
	// addi r9,r3,16
	ctx.r9.s64 = ctx.r3.s64 + 16;
	// rlwinm r8,r11,16,28,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xF;
	// rlwinm r6,r11,0,16,11
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFF0FFFF;
	// rlwinm r11,r8,31,1,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 31) & 0x7FFFFFFF;
	// addi r5,r8,3
	ctx.r5.s64 = ctx.r8.s64 + 3;
	// addi r11,r11,-3
	ctx.r11.s64 = ctx.r11.s64 + -3;
	// rlwinm r8,r5,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 1) & 0xFFFFFFFE;
	// and r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 & ctx.r10.u64;
	// andc r8,r8,r10
	ctx.r8.u64 = ctx.r8.u64 & ~ctx.r10.u64;
	// or r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 | ctx.r11.u64;
	// rlwinm r11,r11,16,12,15
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xF0000;
	// or r10,r6,r11
	ctx.r10.u64 = ctx.r6.u64 | ctx.r11.u64;
	// stw r10,52(r7)
	REX_STORE_U32(ctx.r7.u32 + 52, ctx.r10.u32);
	// lwz r10,11460(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 11460);
	// rlwinm r10,r10,0,16,11
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFFFFF0FFFF;
	// or r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 | ctx.r11.u64;
	// stw r11,11460(r3)
	REX_STORE_U32(ctx.r3.u32 + 11460, ctx.r11.u32);
	// ld r11,16(r9)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r9.u32 + 16);
	// oris r11,r11,4096
	ctx.r11.u64 = ctx.r11.u64 | 268435456;
	// std r11,16(r9)
	REX_STORE_U64(ctx.r9.u32 + 16, ctx.r11.u64);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8275EB30) {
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
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x8275eb58
	if (!ctx.cr6.eq) goto loc_8275EB58;
	// lis r3,-32038
	ctx.r3.s64 = -2099642368;
	// ori r3,r3,23
	ctx.r3.u64 = ctx.r3.u64 | 23;
	// b 0x8275eb98
	goto loc_8275EB98;
loc_8275EB58:
	// lbz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 4);
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// cmpwi cr6,r11,97
	ctx.cr6.Compare<i32>(ctx.r11.s32, 97, ctx.xer);
	// beq cr6,0x8275ec0c
	if (ctx.cr6.eq) goto loc_8275EC0C;
	// cmpwi cr6,r11,99
	ctx.cr6.Compare<i32>(ctx.r11.s32, 99, ctx.xer);
	// beq cr6,0x8275ebe0
	if (ctx.cr6.eq) goto loc_8275EBE0;
	// cmpwi cr6,r11,102
	ctx.cr6.Compare<i32>(ctx.r11.s32, 102, ctx.xer);
	// beq cr6,0x8275ebd8
	if (ctx.cr6.eq) goto loc_8275EBD8;
	// cmpwi cr6,r11,103
	ctx.cr6.Compare<i32>(ctx.r11.s32, 103, ctx.xer);
	// beq cr6,0x8275eba8
	if (ctx.cr6.eq) goto loc_8275EBA8;
	// cmpwi cr6,r11,116
	ctx.cr6.Compare<i32>(ctx.r11.s32, 116, ctx.xer);
	// bne cr6,0x8275eb94
	if (!ctx.cr6.eq) goto loc_8275EB94;
loc_8275EB88:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r4,r11,-22956
	ctx.r4.s64 = ctx.r11.s64 + -22956;
loc_8275EB90:
	// bl 0x82b5e85c
	ctx.lr = 0x8275EB94;
	__imp__sprintf(ctx, base);
loc_8275EB94:
	// lis r3,730
	ctx.r3.s64 = 47841280;
loc_8275EB98:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_8275EBA8:
	// li r11,1
	ctx.r11.s64 = 1;
loc_8275EBAC:
	// lis r10,-32071
	ctx.r10.s64 = -2101805056;
	// stw r11,21796(r10)
	REX_STORE_U32(ctx.r10.u32 + 21796, ctx.r11.u32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r10,31404(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 31404);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x8275eb88
	if (!ctx.cr6.eq) goto loc_8275EB88;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r4,r10,-22964
	ctx.r4.s64 = ctx.r10.s64 + -22964;
	// li r10,13
	ctx.r10.s64 = 13;
loc_8275EBD0:
	// stw r10,31404(r11)
	REX_STORE_U32(ctx.r11.u32 + 31404, ctx.r10.u32);
	// b 0x8275eb90
	goto loc_8275EB90;
loc_8275EBD8:
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x8275ebac
	goto loc_8275EBAC;
loc_8275EBE0:
	// lis r10,-32071
	ctx.r10.s64 = -2101805056;
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r11,21796(r10)
	REX_STORE_U32(ctx.r10.u32 + 21796, ctx.r11.u32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r10,31404(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 31404);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x8275eb88
	if (!ctx.cr6.eq) goto loc_8275EB88;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r4,r10,-22964
	ctx.r4.s64 = ctx.r10.s64 + -22964;
	// li r10,7
	ctx.r10.s64 = 7;
	// b 0x8275ebd0
	goto loc_8275EBD0;
loc_8275EC0C:
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// lwz r11,31404(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 31404);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8275eb88
	if (!ctx.cr6.eq) goto loc_8275EB88;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r4,r11,-22964
	ctx.r4.s64 = ctx.r11.s64 + -22964;
	// li r11,3
	ctx.r11.s64 = 3;
	// stw r11,31404(r10)
	REX_STORE_U32(ctx.r10.u32 + 31404, ctx.r11.u32);
	// b 0x8275eb90
	goto loc_8275EB90;
}

DEFINE_REX_FUNC(sub_82767AA0) {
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
	// stwu r1,-208(r1)
	ea = -208 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r6,1280(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 1280);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82767b98
	if (ctx.cr6.eq) goto loc_82767B98;
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// addi r10,r31,1284
	ctx.r10.s64 = ctx.r31.s64 + 1284;
	// mr r11,r6
	ctx.r11.u64 = ctx.r6.u64;
loc_82767AD0:
	// lwz r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// addi r8,r8,89
	ctx.r8.s64 = ctx.r8.s64 + 89;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// rlwinm r7,r8,4,0,27
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xFFFFFFF0;
	// lvx128 v0,r7,r31
	ea = (ctx.r7.u32 + ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// bne cr6,0x82767ad0
	if (!ctx.cr6.eq) goto loc_82767AD0;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82767b98
	if (ctx.cr6.eq) goto loc_82767B98;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// cmplwi cr6,r6,1
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1, ctx.xer);
	// addi r30,r11,-25560
	ctx.r30.s64 = ctx.r11.s64 + -25560;
	// lwz r3,60(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 60);
	// bne cr6,0x82767b4c
	if (!ctx.cr6.eq) goto loc_82767B4C;
	// li r12,1
	ctx.r12.s64 = 1;
	// lfs f0,112(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,116(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,120(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	ctx.f12.f64 = f64(temp.f32);
	// rldicr r12,r12,45,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 45) & 0xFFFFFFFFFFFFFFFF;
	// lfs f11,124(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 124);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f0,3120(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 3120, temp.u32);
	// stfs f13,3124(r3)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r3.u32 + 3124, temp.u32);
	// stfs f12,3128(r3)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r3.u32 + 3128, temp.u32);
	// stfs f11,3132(r3)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r3.u32 + 3132, temp.u32);
	// ld r6,16(r3)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r3.u32 + 16);
	// or r5,r6,r12
	ctx.r5.u64 = ctx.r6.u64 | ctx.r12.u64;
	// std r5,16(r3)
	REX_STORE_U64(ctx.r3.u32 + 16, ctx.r5.u64);
	// b 0x82767b58
	goto loc_82767B58;
loc_82767B4C:
	// addi r5,r1,112
	ctx.r5.s64 = ctx.r1.s64 + 112;
	// li r4,75
	ctx.r4.s64 = 75;
	// bl 0x82751248
	ctx.lr = 0x82767B58;
	sub_82751248(ctx, base);
loc_82767B58:
	// lwz r11,60(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 60);
	// li r12,1
	ctx.r12.s64 = 1;
	// lfs f10,112(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f10.f64 = f64(temp.f32);
	// addi r10,r11,16
	ctx.r10.s64 = ctx.r11.s64 + 16;
	// lfs f9,116(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f8,120(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	ctx.f8.f64 = f64(temp.f32);
	// rldicr r12,r12,61,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 61) & 0xFFFFFFFFFFFFFFFF;
	// lfs f7,124(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 124);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f10,6176(r11)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r11.u32 + 6176, temp.u32);
	// stfs f9,6180(r11)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r11.u32 + 6180, temp.u32);
	// stfs f8,6184(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 6184, temp.u32);
	// stfs f7,6188(r11)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r11.u32 + 6188, temp.u32);
	// ld r4,8(r10)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r10.u32 + 8);
	// or r3,r4,r12
	ctx.r3.u64 = ctx.r4.u64 | ctx.r12.u64;
	// std r3,8(r10)
	REX_STORE_U64(ctx.r10.u32 + 8, ctx.r3.u64);
	// b 0x82767c28
	goto loc_82767C28;
loc_82767B98:
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// addi r7,r1,92
	ctx.r7.s64 = ctx.r1.s64 + 92;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// lfs f0,-11580(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// addi r10,r1,88
	ctx.r10.s64 = ctx.r1.s64 + 88;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// addi r30,r11,-25560
	ctx.r30.s64 = ctx.r11.s64 + -25560;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r6,r1,112
	ctx.r6.s64 = ctx.r1.s64 + 112;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// li r12,1
	ctx.r12.s64 = 1;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// rldicr r12,r12,61,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 61) & 0xFFFFFFFFFFFFFFFF;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lwz r11,60(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 60);
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r11,16
	ctx.r10.s64 = ctx.r11.s64 + 16;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f6,112(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f5,116(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f4,120(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	ctx.f4.f64 = f64(temp.f32);
	// lfs f3,124(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 124);
	ctx.f3.f64 = f64(temp.f32);
	// stfs f6,6176(r11)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r11.u32 + 6176, temp.u32);
	// stfs f5,6180(r11)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r11.u32 + 6180, temp.u32);
	// stfs f4,6184(r11)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r11.u32 + 6184, temp.u32);
	// stfs f3,6188(r11)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r11.u32 + 6188, temp.u32);
	// ld r5,8(r10)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r10.u32 + 8);
	// or r4,r5,r12
	ctx.r4.u64 = ctx.r5.u64 | ctx.r12.u64;
	// std r4,8(r10)
	REX_STORE_U64(ctx.r10.u32 + 8, ctx.r4.u64);
loc_82767C28:
	// lwz r6,1300(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 1300);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82767cc0
	if (ctx.cr6.eq) goto loc_82767CC0;
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// addi r10,r31,1304
	ctx.r10.s64 = ctx.r31.s64 + 1304;
	// mr r11,r6
	ctx.r11.u64 = ctx.r6.u64;
loc_82767C40:
	// lwz r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// addi r3,r8,97
	ctx.r3.s64 = ctx.r8.s64 + 97;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// rlwinm r8,r3,4,0,27
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 4) & 0xFFFFFFF0;
	// lvx128 v13,r8,r31
	ea = (ctx.r8.u32 + ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v13,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// bne cr6,0x82767c40
	if (!ctx.cr6.eq) goto loc_82767C40;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82767cc0
	if (ctx.cr6.eq) goto loc_82767CC0;
	// lwz r3,60(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 60);
	// cmplwi cr6,r6,1
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1, ctx.xer);
	// bne cr6,0x82767cb4
	if (!ctx.cr6.eq) goto loc_82767CB4;
	// li r12,1
	ctx.r12.s64 = 1;
	// lfs f2,112(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,116(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f0,120(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	ctx.f0.f64 = f64(temp.f32);
	// rldicr r12,r12,38,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 38) & 0xFFFFFFFFFFFFFFFF;
	// lfs f13,124(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 124);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f2,3520(r3)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r3.u32 + 3520, temp.u32);
	// stfs f1,3524(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 3524, temp.u32);
	// stfs f0,3528(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 3528, temp.u32);
	// stfs f13,3532(r3)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r3.u32 + 3532, temp.u32);
	// ld r7,16(r3)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r3.u32 + 16);
	// or r6,r7,r12
	ctx.r6.u64 = ctx.r7.u64 | ctx.r12.u64;
	// std r6,16(r3)
	REX_STORE_U64(ctx.r3.u32 + 16, ctx.r6.u64);
	// b 0x82767cc0
	goto loc_82767CC0;
loc_82767CB4:
	// addi r5,r1,112
	ctx.r5.s64 = ctx.r1.s64 + 112;
	// li r4,100
	ctx.r4.s64 = 100;
	// bl 0x82751248
	ctx.lr = 0x82767CC0;
	sub_82751248(ctx, base);
loc_82767CC0:
	// addi r1,r1,208
	ctx.r1.s64 = ctx.r1.s64 + 208;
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

DEFINE_REX_FUNC(sub_8277DA48) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8277DA50;
	__savegprlr_28(ctx, base);
	// stfd f31,-48(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// li r31,1
	ctx.r31.s64 = 1;
	// lfs f0,20(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 20);
	ctx.f0.f64 = f64(temp.f32);
	// lwz r8,36(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 36);
	// fctiwz f12,f0
	ctx.f12.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f12,0,r10
	REX_STORE_U32(ctx.r10.u32, ctx.f12.u32);
	// lwz r9,80(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lfs f13,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,-5900(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5900);
	ctx.f0.f64 = f64(temp.f32);
	// addi r28,r9,1
	ctx.r28.s64 = ctx.r9.s64 + 1;
	// fmuls f31,f13,f0
	ctx.f31.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// stfs f31,0(r8)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r8.u32 + 0, temp.u32);
	// cmpwi cr6,r28,1
	ctx.cr6.Compare<i32>(ctx.r28.s32, 1, ctx.xer);
	// ble cr6,0x8277dad4
	if (!ctx.cr6.gt) goto loc_8277DAD4;
	// li r29,4
	ctx.r29.s64 = 4;
loc_8277DA9C:
	// extsw r7,r31
	ctx.r7.s64 = ctx.r31.s32;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// std r7,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r7.u64);
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f2,f10
	ctx.f2.f64 = f64(f32(ctx.f10.f64));
	// bl 0x82a012b0
	ctx.lr = 0x8277DAB8;
	sub_82A012B0(ctx, base);
	// lwz r6,36(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 36);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// frsp f9,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = f64(f32(ctx.f1.f64));
	// cmpw cr6,r31,r28
	ctx.cr6.Compare<i32>(ctx.r31.s32, ctx.r28.s32, ctx.xer);
	// stfsx f9,r29,r6
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r29.u32 + ctx.r6.u32, temp.u32);
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// blt cr6,0x8277da9c
	if (ctx.cr6.lt) goto loc_8277DA9C;
loc_8277DAD4:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lfd f31,-48(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827832A0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x827832A8;
	__savegprlr_27(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// lwz r11,24(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 24);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// blt cr6,0x827833f4
	if (ctx.cr6.lt) goto loc_827833F4;
	// beq cr6,0x827833a8
	if (ctx.cr6.eq) goto loc_827833A8;
	// lwz r11,12(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 12);
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// bgt cr6,0x827832d8
	if (ctx.cr6.gt) goto loc_827832D8;
	// li r4,0
	ctx.r4.s64 = 0;
loc_827832D8:
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r27,r11,-22160
	ctx.r27.s64 = ctx.r11.s64 + -22160;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x82768800
	ctx.lr = 0x827832E8;
	sub_82768800(ctx, base);
	// lwz r11,24(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 24);
	// li r29,0
	ctx.r29.s64 = 0;
	// li r31,0
	ctx.r31.s64 = 0;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82783370
	if (ctx.cr6.eq) goto loc_82783370;
loc_827832FC:
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82783400
	ctx.lr = 0x82783308;
	sub_82783400(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r31,4
	ctx.cr6.Compare<u32>(ctx.r31.u32, 4, ctx.xer);
	// bge cr6,0x82783328
	if (!ctx.cr6.lt) goto loc_82783328;
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// lwz r5,20(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// lwz r4,16(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// bl 0x82768238
	ctx.lr = 0x82783328;
	sub_82768238(ctx, base);
loc_82783328:
	// lwz r9,56(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 56);
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8278333c
	if (!ctx.cr6.eq) goto loc_8278333C;
	// li r11,0
	ctx.r11.s64 = 0;
loc_8278333C:
	// clrlwi r8,r11,24
	ctx.r8.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x82783358
	if (ctx.cr6.eq) goto loc_82783358;
	// addi r11,r30,48
	ctx.r11.s64 = ctx.r30.s64 + 48;
	// li r10,1
	ctx.r10.s64 = 1;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8278335c
	if (!ctx.cr6.eq) goto loc_8278335C;
loc_82783358:
	// li r10,0
	ctx.r10.s64 = 0;
loc_8278335C:
	// lwz r11,24(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 24);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// or r29,r10,r29
	ctx.r29.u64 = ctx.r10.u64 | ctx.r29.u64;
	// cmplw cr6,r31,r11
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827832fc
	if (ctx.cr6.lt) goto loc_827832FC;
loc_82783370:
	// lwz r11,2632(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 2632);
	// stw r29,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r29.u32);
	// cmpw cr6,r11,r29
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r29.s32, ctx.xer);
	// beq cr6,0x827833f4
	if (ctx.cr6.eq) goto loc_827833F4;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r6,1
	ctx.r6.s64 = 1;
	// addi r11,r11,-25560
	ctx.r11.s64 = ctx.r11.s64 + -25560;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// li r4,2
	ctx.r4.s64 = 2;
	// lwz r3,60(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// bl 0x827514d8
	ctx.lr = 0x8278339C;
	sub_827514D8(ctx, base);
	// stw r29,2632(r27)
	REX_STORE_U32(ctx.r27.u32 + 2632, ctx.r29.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_827833A8:
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82783400
	ctx.lr = 0x827833B4;
	sub_82783400(ctx, base);
	// lwz r7,56(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 56);
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// bne cr6,0x827833c8
	if (!ctx.cr6.eq) goto loc_827833C8;
	// li r11,0
	ctx.r11.s64 = 0;
loc_827833C8:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x827833e4
	if (ctx.cr6.eq) goto loc_827833E4;
	// addi r11,r3,48
	ctx.r11.s64 = ctx.r3.s64 + 48;
	// li r4,1
	ctx.r4.s64 = 1;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x827833e8
	if (!ctx.cr6.eq) goto loc_827833E8;
loc_827833E4:
	// li r4,0
	ctx.r4.s64 = 0;
loc_827833E8:
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r3,r11,-22160
	ctx.r3.s64 = ctx.r11.s64 + -22160;
	// bl 0x82767f20
	ctx.lr = 0x827833F4;
	sub_82767F20(ctx, base);
loc_827833F4:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8278A078) {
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
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r10,32(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8278A0A4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmplw cr6,r31,r3
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r3.u32, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// blt cr6,0x8278a0b8
	if (ctx.cr6.lt) goto loc_8278A0B8;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r31,0
	ctx.r31.s64 = 0;
loc_8278A0B8:
	// clrlwi r9,r11,24
	ctx.r9.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8278a0dc
	if (ctx.cr6.eq) goto loc_8278A0DC;
	// lwz r8,24(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// rlwinm r7,r31,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// li r3,1
	ctx.r3.s64 = 1;
	// lwzx r6,r7,r8
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r8.u32);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x8278a0e0
	if (!ctx.cr6.eq) goto loc_8278A0E0;
loc_8278A0DC:
	// li r3,0
	ctx.r3.s64 = 0;
loc_8278A0E0:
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

DEFINE_REX_FUNC(sub_8278F258) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x82792c10
	ctx.lr = 0x8278F274;
	sub_82792C10(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq 0x8278f2a8
	if (ctx.cr0.eq) goto loc_8278F2A8;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x8278f28c
	if (ctx.cr6.eq) goto loc_8278F28C;
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
loc_8278F28C:
	// lwz r3,84(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// cmpwi cr6,r3,-1
	ctx.cr6.Compare<i32>(ctx.r3.s32, -1, ctx.xer);
	// bne cr6,0x8278f2ac
	if (!ctx.cr6.eq) goto loc_8278F2AC;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82792678
	ctx.lr = 0x8278F2A0;
	sub_82792678(ctx, base);
	// lwz r3,84(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// b 0x8278f2ac
	goto loc_8278F2AC;
loc_8278F2A8:
	// li r3,-1
	ctx.r3.s64 = -1;
loc_8278F2AC:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82791BF8) {
	REX_FUNC_PROLOGUE();
	// b 0x82b5e5bc
	REX_MUSTTAIL return __imp__MmQueryAddressProtect(ctx, base);
}

DEFINE_REX_FUNC(sub_82791FE0) {
	REX_FUNC_PROLOGUE();
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
loc_82791FE4:
	// lbz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + 0);
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x82791fe4
	if (!ctx.cr6.eq) goto loc_82791FE4;
	// subf r11,r11,r3
	ctx.r11.u64 = ctx.r3.u64 - ctx.r11.u64;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// rotlwi r3,r11,0
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82792800) {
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
	// stwu r1,-208(r1)
	ea = -208 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r3,10
	ctx.r3.s64 = 10;
	// li r31,0
	ctx.r31.s64 = 0;
	// bl 0x82b5e4cc
	ctx.lr = 0x82792820;
	__imp__XexCheckExecutablePrivilege(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x82792988
	if (ctx.cr0.eq) goto loc_82792988;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// li r6,4
	ctx.r6.s64 = 4;
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// li r4,2
	ctx.r4.s64 = 2;
	// li r3,2
	ctx.r3.s64 = 2;
	// bl 0x82b5e68c
	ctx.lr = 0x82792840;
	__imp__ExGetXConfigSetting(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x82792988
	if (!ctx.cr0.eq) goto loc_82792988;
	// lwz r11,84(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// rlwinm r11,r11,0,16,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFF00;
	// cmplwi cr6,r11,768
	ctx.cr6.Compare<u32>(ctx.r11.u32, 768, ctx.xer);
	// bne cr6,0x82792988
	if (!ctx.cr6.eq) goto loc_82792988;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// li r6,4
	ctx.r6.s64 = 4;
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// li r4,10
	ctx.r4.s64 = 10;
	// li r3,3
	ctx.r3.s64 = 3;
	// bl 0x82b5e68c
	ctx.lr = 0x82792870;
	__imp__ExGetXConfigSetting(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x82792988
	if (!ctx.cr0.eq) goto loc_82792988;
	// lwz r11,88(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// rlwinm. r10,r11,0,8,8
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x800000;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne 0x8279288c
	if (!ctx.cr0.eq) goto loc_8279288C;
	// rlwinm. r11,r11,0,9,9
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x400000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x82792988
	if (!ctx.cr0.eq) goto loc_82792988;
loc_8279288C:
	// bl 0x82b5dfdc
	ctx.lr = 0x82792890;
	__imp__XGetLanguage(ctx, base);
	// li r11,9
	ctx.r11.s64 = 9;
	// stw r31,144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, ctx.r31.u32);
	// cmplwi cr6,r3,10
	ctx.cr6.Compare<u32>(ctx.r3.u32, 10, ctx.xer);
	// stw r31,148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 148, ctx.r31.u32);
	// stw r11,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r11.u32);
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// li r11,13
	ctx.r11.s64 = 13;
	// stw r11,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r11.u32);
	// li r11,11
	ctx.r11.s64 = 11;
	// stw r11,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r11.u32);
	// li r11,10
	ctx.r11.s64 = 10;
	// stw r11,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r11.u32);
	// li r11,16
	ctx.r11.s64 = 16;
	// stw r11,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r11.u32);
	// li r11,12
	ctx.r11.s64 = 12;
	// stw r11,120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, ctx.r11.u32);
	// li r11,14
	ctx.r11.s64 = 14;
	// stw r11,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r11.u32);
	// li r11,17
	ctx.r11.s64 = 17;
	// stw r11,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r11.u32);
	// li r11,15
	ctx.r11.s64 = 15;
	// stw r11,132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, ctx.r11.u32);
	// li r11,4
	ctx.r11.s64 = 4;
	// stw r11,152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 152, ctx.r11.u32);
	// li r11,2
	ctx.r11.s64 = 2;
	// stw r11,156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 156, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r11,160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 160, ctx.r11.u32);
	// li r11,7
	ctx.r11.s64 = 7;
	// stw r11,164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 164, ctx.r11.u32);
	// li r11,3
	ctx.r11.s64 = 3;
	// stw r11,168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 168, ctx.r11.u32);
	// li r11,5
	ctx.r11.s64 = 5;
	// stw r11,172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 172, ctx.r11.u32);
	// li r11,8
	ctx.r11.s64 = 8;
	// stw r11,176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, ctx.r11.u32);
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, ctx.r11.u32);
	// blt cr6,0x82792930
	if (ctx.cr6.lt) goto loc_82792930;
	// li r3,1
	ctx.r3.s64 = 1;
loc_82792930:
	// rlwinm r31,r3,2,0,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// lwzx r3,r31,r11
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r11.u32);
	// bl 0x82792758
	ctx.lr = 0x82792940;
	sub_82792758(ctx, base);
	// mr. r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// beq 0x82792984
	if (ctx.cr0.eq) goto loc_82792984;
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// lwzx r3,r31,r11
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r11.u32);
	// bl 0x82792758
	ctx.lr = 0x82792954;
	sub_82792758(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// beq 0x82792978
	if (ctx.cr0.eq) goto loc_82792978;
	// li r5,1
	ctx.r5.s64 = 1;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82792680
	ctx.lr = 0x8279296C;
	sub_82792680(ctx, base);
	// lis r4,9347
	ctx.r4.s64 = 612564992;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82793178
	ctx.lr = 0x82792978;
	sub_82793178(ctx, base);
loc_82792978:
	// lis r4,9347
	ctx.r4.s64 = 612564992;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82793178
	ctx.lr = 0x82792984;
	sub_82793178(ctx, base);
loc_82792984:
	// li r31,1
	ctx.r31.s64 = 1;
loc_82792988:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,208
	ctx.r1.s64 = ctx.r1.s64 + 208;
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

DEFINE_REX_FUNC(sub_827AA068) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x827AA070;
	__savegprlr_24(ctx, base);
	// stfd f29,-96(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -96, ctx.f29.u64);
	// stfd f30,-88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -88, ctx.f30.u64);
	// stfd f31,-80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -80, ctx.f31.u64);
	// stwu r1,-224(r1)
	ea = -224 + ctx.r1.u32;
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
	// beq cr6,0x827aa0a8
	if (ctx.cr6.eq) goto loc_827AA0A8;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x827a72b0
	ctx.lr = 0x827AA0A4;
	sub_827A72B0(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
loc_827AA0A8:
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x827aa0c4
	if (ctx.cr6.eq) goto loc_827AA0C4;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827a8048
	ctx.lr = 0x827AA0C0;
	sub_827A8048(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
loc_827AA0C4:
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
	// add r24,r10,r6
	ctx.r24.u64 = ctx.r10.u64 + ctx.r6.u64;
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
	// add r26,r11,r9
	ctx.r26.u64 = ctx.r11.u64 + ctx.r9.u64;
	// bne 0x827aa130
	if (!ctx.cr0.eq) goto loc_827AA130;
	// li r29,0
	ctx.r29.s64 = 0;
	// li r30,1
	ctx.r30.s64 = 1;
	// b 0x827aa138
	goto loc_827AA138;
loc_827AA130:
	// addi r29,r10,-1
	ctx.r29.s64 = ctx.r10.s64 + -1;
	// li r30,-1
	ctx.r30.s64 = -1;
loc_827AA138:
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x827aa150
	if (ctx.cr6.eq) goto loc_827AA150;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827a8508
	ctx.lr = 0x827AA150;
	sub_827A8508(ctx, base);
loc_827AA150:
	// lwz r11,104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// li r27,0
	ctx.r27.s64 = 0;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x827aa410
	if (!ctx.cr6.gt) goto loc_827AA410;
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
	// rlwinm r25,r30,1,0,30
	ctx.r25.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 1) & 0xFFFFFFFE;
	// rlwinm r29,r30,4,0,27
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r30,r11,8
	ctx.r30.s64 = ctx.r11.s64 + 8;
	// lis r3,-32256
	ctx.r3.s64 = -2113929216;
	// lis r4,-32256
	ctx.r4.s64 = -2113929216;
	// lis r5,-32256
	ctx.r5.s64 = -2113929216;
	// lis r6,-32256
	ctx.r6.s64 = -2113929216;
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfd f7,12504(r3)
	ctx.fpscr.DisableFlushMode();
	ctx.f7.u64 = REX_LOAD_U64(ctx.r3.u32 + 12504);
	// lfs f8,12496(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 12496);
	ctx.f8.f64 = f64(temp.f32);
	// rlwinm r9,r9,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 4) & 0xFFFFFFF0;
	// lfs f9,12492(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 12492);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f10,12488(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 12488);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f11,-13904(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -13904);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f5,12524(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 12524);
	ctx.f5.f64 = f64(temp.f32);
loc_827AA1B4:
	// lfs f0,-8(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + -8);
	ctx.f0.f64 = f64(temp.f32);
	// rlwinm r11,r27,2,28,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 2) & 0xC;
	// lfs f13,-4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + -4);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f12,f0,f31
	ctx.f12.f64 = f64(f32(ctx.f0.f64 + ctx.f31.f64));
	// lfs f0,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f6,f13,f30
	ctx.f6.f64 = f64(f32(ctx.f13.f64 + ctx.f30.f64));
	// fadds f4,f0,f29
	ctx.f4.f64 = f64(f32(ctx.f0.f64 + ctx.f29.f64));
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// addi r6,r1,116
	ctx.r6.s64 = ctx.r1.s64 + 116;
	// lwz r5,92(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// lfsx f0,r11,r24
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r24.u32);
	ctx.f0.f64 = f64(temp.f32);
	// addi r11,r1,120
	ctx.r11.s64 = ctx.r1.s64 + 120;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// fmuls f13,f12,f5
	ctx.f13.f64 = f64(f32(ctx.f12.f64 * ctx.f5.f64));
	// fmuls f12,f6,f5
	ctx.f12.f64 = f64(f32(ctx.f6.f64 * ctx.f5.f64));
	// fmuls f6,f4,f5
	ctx.f6.f64 = f64(f32(ctx.f4.f64 * ctx.f5.f64));
	// fadds f4,f13,f0
	ctx.f4.f64 = f64(f32(ctx.f13.f64 + ctx.f0.f64));
	// fadds f3,f12,f0
	ctx.f3.f64 = f64(f32(ctx.f12.f64 + ctx.f0.f64));
	// fadds f0,f6,f0
	ctx.f0.f64 = f64(f32(ctx.f6.f64 + ctx.f0.f64));
	// fctiwz f4,f4
	ctx.f4.s64 = std::isnan(ctx.f4.f64) ? i64(INT_MIN) : (ctx.f4.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f4.f64));
	// stfiwx f4,0,r7
	REX_STORE_U32(ctx.r7.u32, ctx.f4.u32);
	// fctiwz f4,f3
	ctx.f4.s64 = std::isnan(ctx.f3.f64) ? i64(INT_MIN) : (ctx.f3.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f3.f64));
	// stfiwx f4,0,r6
	REX_STORE_U32(ctx.r6.u32, ctx.f4.u32);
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
	// beq cr6,0x827aa348
	if (ctx.cr6.eq) goto loc_827AA348;
	// extsw r4,r5
	ctx.r4.s64 = ctx.r5.s32;
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// extsw r3,r6
	ctx.r3.s64 = ctx.r6.s32;
	// extsw r28,r7
	ctx.r28.s64 = ctx.r7.s32;
	// add r11,r9,r11
	ctx.r11.u64 = ctx.r9.u64 + ctx.r11.u64;
	// std r4,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r4.u64);
	// std r3,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r3.u64);
	// std r28,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r28.u64);
	// lfs f4,16(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 16);
	ctx.f4.f64 = f64(temp.f32);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f0,f0
	ctx.f0.f64 = f64(ctx.f0.s64);
	// lfd f3,88(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// lfd f2,96(r1)
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f3,f3
	ctx.f3.f64 = f64(ctx.f3.s64);
	// fcfid f2,f2
	ctx.f2.f64 = f64(ctx.f2.s64);
	// frsp f0,f0
	ctx.f0.f64 = f64(f32(ctx.f0.f64));
	// frsp f3,f3
	ctx.f3.f64 = f64(f32(ctx.f3.f64));
	// frsp f2,f2
	ctx.f2.f64 = f64(f32(ctx.f2.f64));
	// fsubs f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// fsubs f13,f12,f3
	ctx.f13.f64 = f64(f32(ctx.f12.f64 - ctx.f3.f64));
	// fsubs f12,f6,f2
	ctx.f12.f64 = f64(f32(ctx.f6.f64 - ctx.f2.f64));
	// fmuls f0,f0,f11
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f11.f64));
	// fmuls f13,f13,f11
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f11.f64));
	// fmuls f12,f12,f11
	ctx.f12.f64 = f64(f32(ctx.f12.f64 * ctx.f11.f64));
	// fmadds f6,f0,f10,f4
	ctx.f6.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f10.f64, ctx.f4.f64)));
	// stfs f6,16(r11)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// fmul f6,f0,f7
	ctx.f6.f64 = ctx.f0.f64 * ctx.f7.f64;
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// fmul f4,f13,f7
	ctx.f4.f64 = ctx.f13.f64 * ctx.f7.f64;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// frsp f31,f6
	ctx.f31.f64 = f64(f32(ctx.f6.f64));
	// lfs f6,16(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 16);
	ctx.f6.f64 = f64(temp.f32);
	// fmadds f6,f0,f9,f6
	ctx.f6.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f9.f64, ctx.f6.f64)));
	// stfs f6,16(r11)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// frsp f30,f4
	ctx.f30.f64 = f64(f32(ctx.f4.f64));
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
	// lfs f6,16(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 16);
	ctx.f6.f64 = f64(temp.f32);
	// fmadds f0,f0,f8,f6
	ctx.f0.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f8.f64, ctx.f6.f64)));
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
	// fmadds f0,f13,f10,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f10.f64, ctx.f0.f64)));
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
	// fmadds f0,f13,f9,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f9.f64, ctx.f0.f64)));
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
	// fmadds f0,f13,f8,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f8.f64, ctx.f0.f64)));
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
	// fmadds f0,f12,f10,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f10.f64, ctx.f0.f64)));
	// stfs f0,24(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
	// fmul f0,f12,f7
	ctx.f0.f64 = ctx.f12.f64 * ctx.f7.f64;
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// frsp f29,f0
	ctx.f29.f64 = f64(f32(ctx.f0.f64));
	// lfs f0,24(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24);
	ctx.f0.f64 = f64(temp.f32);
	// fmadds f0,f12,f9,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f9.f64, ctx.f0.f64)));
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
	// fmadds f0,f12,f8,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f8.f64, ctx.f0.f64)));
	// stfs f0,24(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
loc_827AA348:
	// cmpwi cr6,r5,15
	ctx.cr6.Compare<i32>(ctx.r5.s32, 15, ctx.xer);
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
	// blt cr6,0x827aa358
	if (ctx.cr6.lt) goto loc_827AA358;
	// li r11,15
	ctx.r11.s64 = 15;
loc_827AA358:
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x827aa370
	if (!ctx.cr6.gt) goto loc_827AA370;
	// cmpwi cr6,r5,15
	ctx.cr6.Compare<i32>(ctx.r5.s32, 15, ctx.xer);
	// blt cr6,0x827aa378
	if (ctx.cr6.lt) goto loc_827AA378;
	// li r5,15
	ctx.r5.s64 = 15;
	// b 0x827aa374
	goto loc_827AA374;
loc_827AA370:
	// li r5,0
	ctx.r5.s64 = 0;
loc_827AA374:
	// stw r5,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r5.u32);
loc_827AA378:
	// cmpwi cr6,r6,15
	ctx.cr6.Compare<i32>(ctx.r6.s32, 15, ctx.xer);
	// mr r11,r6
	ctx.r11.u64 = ctx.r6.u64;
	// blt cr6,0x827aa388
	if (ctx.cr6.lt) goto loc_827AA388;
	// li r11,15
	ctx.r11.s64 = 15;
loc_827AA388:
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x827aa3a0
	if (!ctx.cr6.gt) goto loc_827AA3A0;
	// cmpwi cr6,r6,15
	ctx.cr6.Compare<i32>(ctx.r6.s32, 15, ctx.xer);
	// blt cr6,0x827aa3a8
	if (ctx.cr6.lt) goto loc_827AA3A8;
	// li r6,15
	ctx.r6.s64 = 15;
	// b 0x827aa3a4
	goto loc_827AA3A4;
loc_827AA3A0:
	// li r6,0
	ctx.r6.s64 = 0;
loc_827AA3A4:
	// stw r6,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r6.u32);
loc_827AA3A8:
	// cmpwi cr6,r7,15
	ctx.cr6.Compare<i32>(ctx.r7.s32, 15, ctx.xer);
	// mr r11,r7
	ctx.r11.u64 = ctx.r7.u64;
	// blt cr6,0x827aa3b8
	if (ctx.cr6.lt) goto loc_827AA3B8;
	// li r11,15
	ctx.r11.s64 = 15;
loc_827AA3B8:
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x827aa3d0
	if (!ctx.cr6.gt) goto loc_827AA3D0;
	// cmpwi cr6,r7,15
	ctx.cr6.Compare<i32>(ctx.r7.s32, 15, ctx.xer);
	// blt cr6,0x827aa3d8
	if (ctx.cr6.lt) goto loc_827AA3D8;
	// li r7,15
	ctx.r7.s64 = 15;
	// b 0x827aa3d4
	goto loc_827AA3D4;
loc_827AA3D0:
	// li r7,0
	ctx.r7.s64 = 0;
loc_827AA3D4:
	// stw r7,120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, ctx.r7.u32);
loc_827AA3D8:
	// rlwinm r11,r5,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// or r11,r11,r6
	ctx.r11.u64 = ctx.r11.u64 | ctx.r6.u64;
	// add r10,r29,r10
	ctx.r10.u64 = ctx.r29.u64 + ctx.r10.u64;
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// add r30,r29,r30
	ctx.r30.u64 = ctx.r29.u64 + ctx.r30.u64;
	// or r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 | ctx.r7.u64;
	// add r9,r29,r9
	ctx.r9.u64 = ctx.r29.u64 + ctx.r9.u64;
	// add r8,r29,r8
	ctx.r8.u64 = ctx.r29.u64 + ctx.r8.u64;
	// sth r11,0(r26)
	REX_STORE_U16(ctx.r26.u32 + 0, ctx.r11.u16);
	// add r26,r25,r26
	ctx.r26.u64 = ctx.r25.u64 + ctx.r26.u64;
	// lwz r11,104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// cmplw cr6,r27,r11
	ctx.cr6.Compare<u32>(ctx.r27.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827aa1b4
	if (ctx.cr6.lt) goto loc_827AA1B4;
loc_827AA410:
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// lfd f29,-96(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f29.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -96);
	// lfd f30,-88(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -88);
	// lfd f31,-80(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827DA380) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x827DA388;
	__savegprlr_29(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// lhz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + 8);
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827da3ac
	if (ctx.cr6.lt) goto loc_827DA3AC;
loc_827DA3A4:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x827da5a8
	goto loc_827DA5A8;
loc_827DA3AC:
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x827da3bc
	if (!ctx.cr6.eq) goto loc_827DA3BC;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// b 0x827da5a8
	goto loc_827DA5A8;
loc_827DA3BC:
	// lwz r10,60(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x827da3f4
	if (!ctx.cr6.eq) goto loc_827DA3F4;
	// rlwinm r3,r11,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// bl 0x827930e0
	ctx.lr = 0x827DA3D4;
	sub_827930E0(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// stw r3,60(r31)
	REX_STORE_U32(ctx.r31.u32 + 60, ctx.r3.u32);
	// beq 0x827da3a4
	if (ctx.cr0.eq) goto loc_827DA3A4;
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// li r4,0
	ctx.r4.s64 = 0;
	// lhz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + 8);
	// rotlwi r5,r11,2
	ctx.r5.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// bl 0x82a03370
	ctx.lr = 0x827DA3F4;
	sub_82A03370(ctx, base);
loc_827DA3F4:
	// lwz r11,60(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// rlwinm r29,r30,2,0,29
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r29,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r11.u32);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x827da5a0
	if (!ctx.cr6.eq) goto loc_827DA5A0;
	// lwz r11,64(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 64);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x827da45c
	if (!ctx.cr6.eq) goto loc_827DA45C;
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// li r3,16
	ctx.r3.s64 = 16;
	// bl 0x827930e0
	ctx.lr = 0x827DA420;
	sub_827930E0(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// stw r3,64(r31)
	REX_STORE_U32(ctx.r31.u32 + 64, ctx.r3.u32);
	// beq 0x827da3a4
	if (ctx.cr0.eq) goto loc_827DA3A4;
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r10,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r10.u32);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r10,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r10.u32);
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r10,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r10.u32);
	// li r10,1
	ctx.r10.s64 = 1;
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r11,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r11.u32);
	// lwz r11,64(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 64);
	// sth r10,8(r11)
	REX_STORE_U16(ctx.r11.u32 + 8, ctx.r10.u16);
loc_827DA45C:
	// addi r11,r31,4
	ctx.r11.s64 = ctx.r31.s64 + 4;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// li r9,5
	ctx.r9.s64 = 5;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_827DA46C:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x827da46c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_827DA46C;
	// lwz r11,44(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// lhz r10,10(r31)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r31.u32 + 10);
	// mullw r9,r11,r30
	ctx.r9.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r30.s32);
	// lhz r8,12(r31)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r31.u32 + 12);
	// add r7,r9,r10
	ctx.r7.u64 = ctx.r9.u64 + ctx.r10.u64;
	// clrlwi r9,r11,16
	ctx.r9.u64 = ctx.r11.u32 & 0xFFFF;
	// mr r6,r9
	ctx.r6.u64 = ctx.r9.u64;
	// sth r9,88(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 88, ctx.r9.u16);
	// clrlwi r9,r7,16
	ctx.r9.u64 = ctx.r7.u32 & 0xFFFF;
	// sth r9,86(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 86, ctx.r9.u16);
	// subf r9,r9,r8
	ctx.r9.u64 = ctx.r8.u64 - ctx.r9.u64;
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// cmpw cr6,r6,r10
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r10.s32, ctx.xer);
	// ble cr6,0x827da4c8
	if (!ctx.cr6.gt) goto loc_827DA4C8;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bge cr6,0x827da4c4
	if (!ctx.cr6.lt) goto loc_827DA4C4;
	// li r10,0
	ctx.r10.s64 = 0;
loc_827DA4C4:
	// sth r10,88(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 88, ctx.r10.u16);
loc_827DA4C8:
	// lhz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r31.u32 + 8);
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// li r10,1
	ctx.r10.s64 = 1;
	// beq 0x827da4dc
	if (ctx.cr0.eq) goto loc_827DA4DC;
	// li r10,4
	ctx.r10.s64 = 4;
loc_827DA4DC:
	// lwz r8,20(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// cmplwi r8,0
	ctx.cr0.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq 0x827da4fc
	if (ctx.cr0.eq) goto loc_827DA4FC;
	// mullw r9,r11,r10
	ctx.r9.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r10.s32);
	// mullw r9,r9,r30
	ctx.r9.s64 = static_cast<i64>(ctx.r9.s32) * static_cast<i64>(ctx.r30.s32);
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// add r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 + ctx.r8.u64;
	// stw r9,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r9.u32);
loc_827DA4FC:
	// mullw r11,r11,r10
	ctx.r11.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r10.s32);
	// lwz r10,32(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// mullw r11,r11,r30
	ctx.r11.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r30.s32);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// li r3,68
	ctx.r3.s64 = 68;
	// add r30,r11,r10
	ctx.r30.u64 = ctx.r11.u64 + ctx.r10.u64;
	// bl 0x827930e0
	ctx.lr = 0x827DA51C;
	sub_827930E0(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x827da540
	if (ctx.cr0.eq) goto loc_827DA540;
	// mr r8,r30
	ctx.r8.u64 = ctx.r30.u64;
	// lwz r7,28(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lwz r6,64(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 64);
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// bl 0x827d5d70
	ctx.lr = 0x827DA53C;
	sub_827D5D70(ctx, base);
	// b 0x827da544
	goto loc_827DA544;
loc_827DA540:
	// li r3,0
	ctx.r3.s64 = 0;
loc_827DA544:
	// lwz r11,60(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// stwx r3,r29,r11
	REX_STORE_U32(ctx.r29.u32 + ctx.r11.u32, ctx.r3.u32);
	// beq cr6,0x827da3a4
	if (ctx.cr6.eq) goto loc_827DA3A4;
	// lwz r11,60(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// lwzx r3,r29,r11
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r11.u32);
	// bl 0x827da158
	ctx.lr = 0x827DA560;
	sub_827DA158(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bge 0x827da5a0
	if (!ctx.cr0.lt) goto loc_827DA5A0;
	// lwz r11,60(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// lwzx r30,r29,r11
	ctx.r30.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r11.u32);
	// cmplwi r30,0
	ctx.cr0.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq 0x827da58c
	if (ctx.cr0.eq) goto loc_827DA58C;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x827d61f0
	ctx.lr = 0x827DA580;
	sub_827D61F0(ctx, base);
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82793178
	ctx.lr = 0x827DA58C;
	sub_82793178(ctx, base);
loc_827DA58C:
	// lwz r11,60(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// stwx r10,r29,r11
	REX_STORE_U32(ctx.r29.u32 + ctx.r11.u32, ctx.r10.u32);
	// b 0x827da5a8
	goto loc_827DA5A8;
loc_827DA5A0:
	// lwz r11,60(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// lwzx r3,r29,r11
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r11.u32);
loc_827DA5A8:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827EA510) {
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
	// li r30,0
	ctx.r30.s64 = 0;
	// addi r7,r31,16
	ctx.r7.s64 = ctx.r31.s64 + 16;
	// lhz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 8);
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// stb r30,16(r11)
	REX_STORE_U8(ctx.r11.u32 + 16, ctx.r30.u8);
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// lwz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r6,r11,-16532
	ctx.r6.s64 = ctx.r11.s64 + -16532;
	// beq cr6,0x827ea564
	if (ctx.cr6.eq) goto loc_827EA564;
	// li r5,7101
	ctx.r5.s64 = 7101;
	// bl 0x827b87b0
	ctx.lr = 0x827EA560;
	sub_827B87B0(ctx, base);
	// b 0x827ea56c
	goto loc_827EA56C;
loc_827EA564:
	// li r5,7102
	ctx.r5.s64 = 7102;
	// bl 0x827b89a8
	ctx.lr = 0x827EA56C;
	sub_827B89A8(ctx, base);
loc_827EA56C:
	// sth r30,8(r31)
	REX_STORE_U16(ctx.r31.u32 + 8, ctx.r30.u16);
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

DEFINE_REX_FUNC(sub_827F1190) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x827F1198;
	__savegprlr_28(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// lis r11,-32129
	ctx.r11.s64 = -2105606144;
	// mr r9,r31
	ctx.r9.u64 = ctx.r31.u64;
	// addi r8,r11,-17464
	ctx.r8.s64 = ctx.r11.s64 + -17464;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// addi r6,r1,100
	ctx.r6.s64 = ctx.r1.s64 + 100;
	// addi r5,r1,104
	ctx.r5.s64 = ctx.r1.s64 + 104;
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x827ea7b0
	ctx.lr = 0x827F11C8;
	sub_827EA7B0(ctx, base);
	// lwz r30,52(r29)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r29.u32 + 52);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// bl 0x827efe68
	ctx.lr = 0x827F11E0;
	sub_827EFE68(ctx, base);
	// cmplwi cr6,r30,2
	ctx.cr6.Compare<u32>(ctx.r30.u32, 2, ctx.xer);
	// bne cr6,0x827f1240
	if (!ctx.cr6.eq) goto loc_827F1240;
	// lwz r11,100(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 100);
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmpwi cr6,r10,-1003
	ctx.cr6.Compare<i32>(ctx.r10.s32, -1003, ctx.xer);
	// beq cr6,0x827f1214
	if (ctx.cr6.eq) goto loc_827F1214;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,3444
	ctx.r4.s64 = ctx.r11.s64 + 3444;
	// bl 0x827ebbc8
	ctx.lr = 0x827F1208;
	sub_827EBBC8(ctx, base);
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// ori r3,r3,16389
	ctx.r3.u64 = ctx.r3.u64 | 16389;
	// b 0x827f12c4
	goto loc_827F12C4;
loc_827F1214:
	// lwz r11,24(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// li r10,3
	ctx.r10.s64 = 3;
	// lwz r9,112(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	// subfic r11,r11,95
	ctx.xer.ca = ctx.r11.u32 <= 95;
	ctx.r11.u64 = static_cast<u64>(95) - ctx.r11.u64;
	// divwu r8,r11,r10
	ctx.r8.u64 = static_cast<u32>(ctx.r10.u32 ? ctx.r11.u32 / ctx.r10.u32 : 0);
	// divwu r10,r11,r10
	ctx.r10.u64 = static_cast<u32>(ctx.r10.u32 ? ctx.r11.u32 / ctx.r10.u32 : 0);
	// mulli r8,r8,3
	ctx.r8.s64 = static_cast<i64>(ctx.r8.u64 * static_cast<u64>(3));
	// subf r11,r8,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r8.u64;
	// rlwimi r10,r11,5,25,26
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 5) & 0x60) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFF9F);
	// rlwimi r9,r10,20,5,11
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 20) & 0x7F00000) | (ctx.r9.u64 & 0xFFFFFFFFF80FFFFF);
	// stw r9,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r9.u32);
loc_827F1240:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f0470
	ctx.lr = 0x827F1248;
	sub_827F0470(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x827f1288
	if (!ctx.cr6.eq) goto loc_827F1288;
	// lwz r5,104(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// cmpwi cr6,r5,-1
	ctx.cr6.Compare<i32>(ctx.r5.s32, -1, ctx.xer);
	// bne cr6,0x827f1274
	if (!ctx.cr6.eq) goto loc_827F1274;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,-4968
	ctx.r4.s64 = ctx.r11.s64 + -4968;
	// bl 0x827ebbc8
	ctx.lr = 0x827F1270;
	sub_827EBBC8(ctx, base);
	// b 0x827f12c0
	goto loc_827F12C0;
loc_827F1274:
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// lwz r6,100(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82752478
	ctx.lr = 0x827F1284;
	sub_82752478(ctx, base);
	// b 0x827f1298
	goto loc_827F1298;
loc_827F1288:
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// lwz r5,100(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82752420
	ctx.lr = 0x827F1298;
	sub_82752420(ctx, base);
loc_827F1298:
	// lwz r11,80(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 80);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x827f12c0
	if (ctx.cr6.eq) goto loc_827F12C0;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82752708
	ctx.lr = 0x827F12AC;
	sub_82752708(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r5,1
	ctx.r5.s64 = 1;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// addi r4,r11,-1
	ctx.r4.s64 = ctx.r11.s64 + -1;
	// bl 0x82752670
	ctx.lr = 0x827F12C0;
	sub_82752670(ctx, base);
loc_827F12C0:
	// li r3,0
	ctx.r3.s64 = 0;
loc_827F12C4:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827FD8D8) {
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
	// addi r5,r11,10404
	ctx.r5.s64 = ctx.r11.s64 + 10404;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x827fd328
	ctx.lr = 0x827FD904;
	sub_827FD328(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82813a30
	ctx.lr = 0x827FD90C;
	sub_82813A30(ctx, base);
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

DEFINE_REX_FUNC(sub_827FE4A8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x827FE4B0;
	__savegprlr_14(ctx, base);
	// stwu r1,-688(r1)
	ea = -688 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r18,r4
	ctx.r18.u64 = ctx.r4.u64;
	// lwz r14,772(r1)
	ctx.r14.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 772);
	// li r31,0
	ctx.r31.s64 = 0;
	// stw r7,740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 740, ctx.r7.u32);
	// mr r15,r10
	ctx.r15.u64 = ctx.r10.u64;
	// stw r8,748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 748, ctx.r8.u32);
	// mr r22,r3
	ctx.r22.u64 = ctx.r3.u64;
	// mr r21,r5
	ctx.r21.u64 = ctx.r5.u64;
	// lwz r11,0(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 0);
	// mr r16,r6
	ctx.r16.u64 = ctx.r6.u64;
	// mr r19,r9
	ctx.r19.u64 = ctx.r9.u64;
	// stw r31,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r31.u32);
	// clrlwi r20,r11,12
	ctx.r20.u64 = ctx.r11.u32 & 0xFFFFF;
	// li r3,0
	ctx.r3.s64 = 0;
	// cmplw cr6,r20,r15
	ctx.cr6.Compare<u32>(ctx.r20.u32, ctx.r15.u32, ctx.xer);
	// ble cr6,0x827fe504
	if (!ctx.cr6.gt) goto loc_827FE504;
	// cmpwi cr6,r14,0
	ctx.cr6.Compare<i32>(ctx.r14.s32, 0, ctx.xer);
	// bne cr6,0x827fe504
	if (!ctx.cr6.eq) goto loc_827FE504;
loc_827FE4FC:
	// li r3,1
	ctx.r3.s64 = 1;
	// b 0x827fea90
	goto loc_827FEA90;
loc_827FE504:
	// lwz r10,4(r21)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r21.u32 + 4);
	// rlwinm r11,r11,0,0,11
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFF00000;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x827fe4fc
	if (!ctx.cr6.eq) goto loc_827FE4FC;
	// li r8,1
	ctx.r8.s64 = 1;
	// lwz r11,0(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 0);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// stw r8,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r8.u32);
	// bne cr6,0x827fe574
	if (!ctx.cr6.eq) goto loc_827FE574;
	// cmpwi cr6,r14,0
	ctx.cr6.Compare<i32>(ctx.r14.s32, 0, ctx.xer);
	// beq cr6,0x827fe538
	if (ctx.cr6.eq) goto loc_827FE538;
	// li r8,2
	ctx.r8.s64 = 2;
	// stw r8,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r8.u32);
loc_827FE538:
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// subf r9,r9,r19
	ctx.r9.u64 = ctx.r19.u64 - ctx.r9.u64;
loc_827FE548:
	// cmplw cr6,r10,r15
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r15.u32, ctx.xer);
	// bge cr6,0x827fe558
	if (!ctx.cr6.lt) goto loc_827FE558;
	// lwzx r7,r9,r11
	ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	// b 0x827fe55c
	goto loc_827FE55C;
loc_827FE558:
	// li r7,255
	ctx.r7.s64 = 255;
loc_827FE55C:
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// stw r7,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplwi cr6,r10,4
	ctx.cr6.Compare<u32>(ctx.r10.u32, 4, ctx.xer);
	// blt cr6,0x827fe548
	if (ctx.cr6.lt) goto loc_827FE548;
	// addi r19,r1,112
	ctx.r19.s64 = ctx.r1.s64 + 112;
loc_827FE574:
	// li r10,0
	ctx.r10.s64 = 0;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// stw r10,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r10.u32);
	// beq cr6,0x827fea2c
	if (ctx.cr6.eq) goto loc_827FEA2C;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r11,r11,18136
	ctx.r11.s64 = ctx.r11.s64 + 18136;
	// stw r11,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r11.u32);
loc_827FE590:
	// lwz r11,28(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 28);
	// li r17,0
	ctx.r17.s64 = 0;
	// addic. r11,r11,1
	ctx.xer.ca = ctx.r11.u32 > 4294967294;
	ctx.r11.s64 = ctx.r11.s64 + 1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x827fea10
	if (ctx.cr0.eq) goto loc_827FEA10;
loc_827FE5A0:
	// lwz r11,740(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 740);
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// lwz r31,0(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r5,r31,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a02e70
	ctx.lr = 0x827FE5B8;
	sub_82A02E70(ctx, base);
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// li r9,-1
	ctx.r9.s64 = -1;
	// li r11,20
	ctx.r11.s64 = 20;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_827FE5C8:
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x827fe5c8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_827FE5C8;
	// addi r11,r1,368
	ctx.r11.s64 = ctx.r1.s64 + 368;
	// li r9,-1
	ctx.r9.s64 = -1;
	// li r10,20
	ctx.r10.s64 = 20;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_827FE5E4:
	// std r9,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r9.u64);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// bdnz 0x827fe5e4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_827FE5E4;
	// lwz r11,8(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 8);
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r31,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r31.u32);
	// li r24,0
	ctx.r24.s64 = 0;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x827fe774
	if (!ctx.cr6.gt) goto loc_827FE774;
	// li r25,0
	ctx.r25.s64 = 0;
	// li r26,0
	ctx.r26.s64 = 0;
	// rlwinm r23,r20,2,0,29
	ctx.r23.u64 = __builtin_rotateleft64(ctx.r20.u32 | (ctx.r20.u64 << 32), 2) & 0xFFFFFFFC;
loc_827FE614:
	// cmplwi cr6,r17,0
	ctx.cr6.Compare<u32>(ctx.r17.u32, 0, ctx.xer);
	// subfic r9,r24,1
	ctx.xer.ca = ctx.r24.u32 <= 1;
	ctx.r9.u64 = static_cast<u64>(1) - ctx.r24.u64;
	// bne cr6,0x827fe624
	if (!ctx.cr6.eq) goto loc_827FE624;
	// mr r9,r24
	ctx.r9.u64 = ctx.r24.u64;
loc_827FE624:
	// lwz r10,0(r19)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r19.u32 + 0);
	// cmplwi cr6,r10,4
	ctx.cr6.Compare<u32>(ctx.r10.u32, 4, ctx.xer);
	// bge cr6,0x827fe4fc
	if (!ctx.cr6.lt) goto loc_827FE4FC;
	// add r10,r10,r25
	ctx.r10.u64 = ctx.r10.u64 + ctx.r25.u64;
	// lwz r11,8(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
	// addi r9,r9,3
	ctx.r9.s64 = ctx.r9.s64 + 3;
	// lwz r8,20(r22)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r22.u32 + 20);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r10,r11
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// lwzx r31,r9,r21
	ctx.r31.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r21.u32);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// cmplwi cr6,r31,16
	ctx.cr6.Compare<u32>(ctx.r31.u32, 16, ctx.xer);
	// lwzx r27,r10,r8
	ctx.r27.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r8.u32);
	// bge cr6,0x827fe6ec
	if (!ctx.cr6.lt) goto loc_827FE6EC;
	// lwz r10,72(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 72);
	// cmpwi cr6,r10,-1
	ctx.cr6.Compare<i32>(ctx.r10.s32, -1, ctx.xer);
	// beq cr6,0x827fe76c
	if (ctx.cr6.eq) goto loc_827FE76C;
	// lwz r28,0(r21)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r21.u32 + 0);
	// add r5,r11,r26
	ctx.r5.u64 = ctx.r11.u64 + ctx.r26.u64;
	// lwz r30,24(r22)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r22.u32 + 24);
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// subf r11,r28,r31
	ctx.r11.u64 = ctx.r31.u64 - ctx.r28.u64;
	// mr r10,r14
	ctx.r10.u64 = ctx.r14.u64;
	// rlwinm r11,r11,5,0,26
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 5) & 0xFFFFFFE0;
	// addi r8,r1,128
	ctx.r8.s64 = ctx.r1.s64 + 128;
	// add r29,r11,r21
	ctx.r29.u64 = ctx.r11.u64 + ctx.r21.u64;
	// lwzx r4,r9,r30
	ctx.r4.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r30.u32);
	// mr r7,r19
	ctx.r7.u64 = ctx.r19.u64;
	// mr r6,r20
	ctx.r6.u64 = ctx.r20.u64;
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// lwz r9,24(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 24);
	// bl 0x827fe268
	ctx.lr = 0x827FE6A8;
	sub_827FE268(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x827fe76c
	if (!ctx.cr0.eq) goto loc_827FE76C;
	// cmplw cr6,r31,r28
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r28.u32, ctx.xer);
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// blt cr6,0x827fe75c
	if (ctx.cr6.lt) goto loc_827FE75C;
	// lwz r11,72(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 72);
	// mr r10,r15
	ctx.r10.u64 = ctx.r15.u64;
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// stw r14,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r14.u32);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r8,r1,368
	ctx.r8.s64 = ctx.r1.s64 + 368;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// addi r6,r1,144
	ctx.r6.s64 = ctx.r1.s64 + 144;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// lwzx r4,r11,r30
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r30.u32);
	// bl 0x827fe4a8
	ctx.lr = 0x827FE6E8;
	sub_827FE4A8(ctx, base);
	// b 0x827fe738
	goto loc_827FE738;
loc_827FE6EC:
	// addi r10,r31,-16
	ctx.r10.s64 = ctx.r31.s64 + -16;
	// addi r9,r1,208
	ctx.r9.s64 = ctx.r1.s64 + 208;
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// mr r8,r19
	ctx.r8.u64 = ctx.r19.u64;
	// li r7,4
	ctx.r7.s64 = 4;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
loc_827FE704:
	// lwz r9,0(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// cmplw cr6,r9,r20
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r20.u32, ctx.xer);
	// bge cr6,0x827fe720
	if (!ctx.cr6.lt) goto loc_827FE720;
	// add r9,r25,r9
	ctx.r9.u64 = ctx.r25.u64 + ctx.r9.u64;
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r9,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	// b 0x827fe724
	goto loc_827FE724;
loc_827FE720:
	// li r9,-1
	ctx.r9.s64 = -1;
loc_827FE724:
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addic. r7,r7,-1
	ctx.xer.ca = ctx.r7.u32 > 0;
	ctx.r7.s64 = ctx.r7.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bne 0x827fe704
	if (!ctx.cr0.eq) goto loc_827FE704;
loc_827FE738:
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// beq cr6,0x827fe770
	if (ctx.cr6.eq) goto loc_827FE770;
	// lwz r11,8(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 8);
	// addi r24,r24,1
	ctx.r24.s64 = ctx.r24.s64 + 1;
	// add r25,r25,r20
	ctx.r25.u64 = ctx.r25.u64 + ctx.r20.u64;
	// add r26,r23,r26
	ctx.r26.u64 = ctx.r23.u64 + ctx.r26.u64;
	// cmplw cr6,r24,r11
	ctx.cr6.Compare<u32>(ctx.r24.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827fe614
	if (ctx.cr6.lt) goto loc_827FE614;
	// b 0x827fe770
	goto loc_827FE770;
loc_827FE75C:
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r6,108(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82829748
	ctx.lr = 0x827FE76C;
	sub_82829748(ctx, base);
loc_827FE76C:
	// li r3,1
	ctx.r3.s64 = 1;
loc_827FE770:
	// lwz r31,96(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
loc_827FE774:
	// lwz r28,8(r21)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r21.u32 + 8);
	// li r4,0
	ctx.r4.s64 = 0;
	// cmplwi r28,0
	ctx.cr0.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// beq 0x827fe83c
	if (ctx.cr0.eq) goto loc_827FE83C;
	// li r30,0
	ctx.r30.s64 = 0;
loc_827FE788:
	// cmplwi cr6,r17,0
	ctx.cr6.Compare<u32>(ctx.r17.u32, 0, ctx.xer);
	// subfic r11,r4,1
	ctx.xer.ca = ctx.r4.u32 <= 1;
	ctx.r11.u64 = static_cast<u64>(1) - ctx.r4.u64;
	// bne cr6,0x827fe798
	if (!ctx.cr6.eq) goto loc_827FE798;
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
loc_827FE798:
	// addi r11,r11,3
	ctx.r11.s64 = ctx.r11.s64 + 3;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r21
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r21.u32);
	// cmplwi cr6,r11,16
	ctx.cr6.Compare<u32>(ctx.r11.u32, 16, ctx.xer);
	// blt cr6,0x827fe82c
	if (ctx.cr6.lt) goto loc_827FE82C;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x827fe82c
	if (ctx.cr6.eq) goto loc_827FE82C;
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// mr r29,r31
	ctx.r29.u64 = ctx.r31.u64;
loc_827FE7BC:
	// li r9,0
	ctx.r9.s64 = 0;
	// cmplwi cr6,r20,0
	ctx.cr6.Compare<u32>(ctx.r20.u32, 0, ctx.xer);
	// beq cr6,0x827fe820
	if (ctx.cr6.eq) goto loc_827FE820;
	// lwz r7,0(r5)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// lwz r6,12(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 12);
loc_827FE7D0:
	// li r8,0
	ctx.r8.s64 = 0;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x827fe80c
	if (ctx.cr6.eq) goto loc_827FE80C;
	// add r11,r30,r9
	ctx.r11.u64 = ctx.r30.u64 + ctx.r9.u64;
	// lwz r10,8(r18)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
	// rlwinm r27,r11,2,0,29
	ctx.r27.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r11,16(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 16);
	// lwzx r10,r27,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r10.u32);
loc_827FE7F0:
	// lwz r27,0(r11)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplw cr6,r10,r27
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r27.u32, ctx.xer);
	// beq cr6,0x827fe81c
	if (ctx.cr6.eq) goto loc_827FE81C;
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r8,r6
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r6.u32, ctx.xer);
	// blt cr6,0x827fe7f0
	if (ctx.cr6.lt) goto loc_827FE7F0;
loc_827FE80C:
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// cmplw cr6,r9,r20
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r20.u32, ctx.xer);
	// blt cr6,0x827fe7d0
	if (ctx.cr6.lt) goto loc_827FE7D0;
	// b 0x827fe820
	goto loc_827FE820;
loc_827FE81C:
	// li r3,1
	ctx.r3.s64 = 1;
loc_827FE820:
	// addic. r29,r29,-1
	ctx.xer.ca = ctx.r29.u32 > 0;
	ctx.r29.s64 = ctx.r29.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// addi r5,r5,4
	ctx.r5.s64 = ctx.r5.s64 + 4;
	// bne 0x827fe7bc
	if (!ctx.cr0.eq) goto loc_827FE7BC;
loc_827FE82C:
	// addi r4,r4,1
	ctx.r4.s64 = ctx.r4.s64 + 1;
	// add r30,r30,r20
	ctx.r30.u64 = ctx.r30.u64 + ctx.r20.u64;
	// cmplw cr6,r4,r28
	ctx.cr6.Compare<u32>(ctx.r4.u32, ctx.r28.u32, ctx.xer);
	// blt cr6,0x827fe788
	if (ctx.cr6.lt) goto loc_827FE788;
loc_827FE83C:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x827fe9f4
	if (!ctx.cr6.eq) goto loc_827FE9F4;
	// lwz r11,100(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x827fea2c
	if (!ctx.cr6.eq) goto loc_827FEA2C;
	// lwz r11,0(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 0);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x827fea2c
	if (!ctx.cr6.eq) goto loc_827FEA2C;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x827fe968
	if (ctx.cr6.eq) goto loc_827FE968;
	// addi r26,r1,144
	ctx.r26.s64 = ctx.r1.s64 + 144;
	// mr r25,r31
	ctx.r25.u64 = ctx.r31.u64;
loc_827FE86C:
	// lwz r27,0(r26)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// lwz r11,12(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x827fe95c
	if (ctx.cr0.eq) goto loc_827FE95C;
	// lwz r29,12(r22)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r22.u32 + 12);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r28,r11
	ctx.r28.u64 = ctx.r11.u64;
loc_827FE888:
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// beq cr6,0x827fe950
	if (ctx.cr6.eq) goto loc_827FE950;
	// lwz r4,24(r22)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r22.u32 + 24);
	// mr r30,r29
	ctx.r30.u64 = ctx.r29.u64;
loc_827FE898:
	// lwz r7,0(r4)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// cmplwi r7,0
	ctx.cr0.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq 0x827fe944
	if (ctx.cr0.eq) goto loc_827FE944;
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x827fe944
	if (ctx.cr6.eq) goto loc_827FE944;
	// lwz r11,4(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// li r6,0
	ctx.r6.s64 = 0;
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x827fe900
	if (ctx.cr0.eq) goto loc_827FE900;
	// lwz r9,16(r27)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r27.u32 + 16);
	// lwz r10,8(r7)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + 8);
	// lwzx r8,r9,r5
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r5.u32);
loc_827FE8CC:
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// cmplw cr6,r9,r8
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
	// beq cr6,0x827fe8f0
	if (ctx.cr6.eq) goto loc_827FE8F0;
	// lwz r24,20(r22)
	ctx.r24.u64 = REX_LOAD_U32(ctx.r22.u32 + 20);
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r9,r24
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r24.u32);
	// lwz r9,56(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 56);
	// cmplw cr6,r9,r8
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
	// bne cr6,0x827fe8f4
	if (!ctx.cr6.eq) goto loc_827FE8F4;
loc_827FE8F0:
	// li r6,1
	ctx.r6.s64 = 1;
loc_827FE8F4:
	// addic. r11,r11,-1
	ctx.xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bne 0x827fe8cc
	if (!ctx.cr0.eq) goto loc_827FE8CC;
loc_827FE900:
	// cmplw cr6,r7,r18
	ctx.cr6.Compare<u32>(ctx.r7.u32, ctx.r18.u32, ctx.xer);
	// bne cr6,0x827fe90c
	if (!ctx.cr6.eq) goto loc_827FE90C;
	// li r6,0
	ctx.r6.s64 = 0;
loc_827FE90C:
	// cmpwi cr6,r6,0
	ctx.cr6.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// beq cr6,0x827fe944
	if (ctx.cr6.eq) goto loc_827FE944;
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
loc_827FE91C:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplw cr6,r7,r9
	ctx.cr6.Compare<u32>(ctx.r7.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x827fe92c
	if (!ctx.cr6.eq) goto loc_827FE92C;
	// li r6,0
	ctx.r6.s64 = 0;
loc_827FE92C:
	// addic. r10,r10,-1
	ctx.xer.ca = ctx.r10.u32 > 0;
	ctx.r10.s64 = ctx.r10.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bne 0x827fe91c
	if (!ctx.cr0.eq) goto loc_827FE91C;
	// cmpwi cr6,r6,0
	ctx.cr6.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// beq cr6,0x827fe944
	if (ctx.cr6.eq) goto loc_827FE944;
	// li r3,1
	ctx.r3.s64 = 1;
loc_827FE944:
	// addic. r30,r30,-1
	ctx.xer.ca = ctx.r30.u32 > 0;
	ctx.r30.s64 = ctx.r30.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// addi r4,r4,4
	ctx.r4.s64 = ctx.r4.s64 + 4;
	// bne 0x827fe898
	if (!ctx.cr0.eq) goto loc_827FE898;
loc_827FE950:
	// addic. r28,r28,-1
	ctx.xer.ca = ctx.r28.u32 > 0;
	ctx.r28.s64 = ctx.r28.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// addi r5,r5,4
	ctx.r5.s64 = ctx.r5.s64 + 4;
	// bne 0x827fe888
	if (!ctx.cr0.eq) goto loc_827FE888;
loc_827FE95C:
	// addic. r25,r25,-1
	ctx.xer.ca = ctx.r25.u32 > 0;
	ctx.r25.s64 = ctx.r25.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r25.s32, 0, ctx.xer);
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// bne 0x827fe86c
	if (!ctx.cr0.eq) goto loc_827FE86C;
loc_827FE968:
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// li r30,40
	ctx.r30.s64 = 40;
loc_827FE970:
	// lwz r7,0(r4)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// cmpwi cr6,r7,-1
	ctx.cr6.Compare<i32>(ctx.r7.s32, -1, ctx.xer);
	// beq cr6,0x827fe9e0
	if (ctx.cr6.eq) goto loc_827FE9E0;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x827fe9e0
	if (ctx.cr6.eq) goto loc_827FE9E0;
	// lwz r11,20(r22)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r22.u32 + 20);
	// rlwinm r10,r7,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r8,r1,144
	ctx.r8.s64 = ctx.r1.s64 + 144;
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// lwzx r5,r10,r11
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
loc_827FE998:
	// lwz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// lwz r10,12(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq 0x827fe9d4
	if (ctx.cr0.eq) goto loc_827FE9D4;
	// lwz r9,16(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
loc_827FE9AC:
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// cmplw cr6,r7,r11
	ctx.cr6.Compare<u32>(ctx.r7.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x827fe9c4
	if (ctx.cr6.eq) goto loc_827FE9C4;
	// lwz r29,56(r5)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r5.u32 + 56);
	// cmplw cr6,r29,r11
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
	// bne cr6,0x827fe9c8
	if (!ctx.cr6.eq) goto loc_827FE9C8;
loc_827FE9C4:
	// li r3,1
	ctx.r3.s64 = 1;
loc_827FE9C8:
	// addic. r10,r10,-1
	ctx.xer.ca = ctx.r10.u32 > 0;
	ctx.r10.s64 = ctx.r10.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827fe9ac
	if (!ctx.cr0.eq) goto loc_827FE9AC;
loc_827FE9D4:
	// addic. r6,r6,-1
	ctx.xer.ca = ctx.r6.u32 > 0;
	ctx.r6.s64 = ctx.r6.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// bne 0x827fe998
	if (!ctx.cr0.eq) goto loc_827FE998;
loc_827FE9E0:
	// addic. r30,r30,-1
	ctx.xer.ca = ctx.r30.u32 > 0;
	ctx.r30.s64 = ctx.r30.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// addi r4,r4,4
	ctx.r4.s64 = ctx.r4.s64 + 4;
	// bne 0x827fe970
	if (!ctx.cr0.eq) goto loc_827FE970;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x827fea2c
	if (ctx.cr6.eq) goto loc_827FEA2C;
loc_827FE9F4:
	// lwz r11,28(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 28);
	// addi r17,r17,1
	ctx.r17.s64 = ctx.r17.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmplw cr6,r17,r11
	ctx.cr6.Compare<u32>(ctx.r17.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827fe5a0
	if (ctx.cr6.lt) goto loc_827FE5A0;
	// lwz r8,104(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// lwz r10,100(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
loc_827FEA10:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x827fea2c
	if (ctx.cr6.eq) goto loc_827FEA2C;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmplw cr6,r10,r8
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r8.u32, ctx.xer);
	// stw r10,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r10.u32);
	// blt cr6,0x827fe590
	if (ctx.cr6.lt) goto loc_827FE590;
	// b 0x827fea90
	goto loc_827FEA90;
loc_827FEA2C:
	// rlwinm r31,r31,2,0,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// bl 0x82a02e70
	ctx.lr = 0x827FEA40;
	sub_82A02E70(ctx, base);
	// stwx r18,r31,r16
	REX_STORE_U32(ctx.r31.u32 + ctx.r16.u32, ctx.r18.u32);
	// lwz r10,96(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// li r11,0
	ctx.r11.s64 = 0;
	// lwz r9,740(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 740);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// stw r10,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r10.u32);
	// lwz r9,748(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 748);
loc_827FEA5C:
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// lwzx r10,r11,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// cmpwi cr6,r10,-1
	ctx.cr6.Compare<i32>(ctx.r10.s32, -1, ctx.xer);
	// bne cr6,0x827fea7c
	if (!ctx.cr6.eq) goto loc_827FEA7C;
	// addi r10,r1,368
	ctx.r10.s64 = ctx.r1.s64 + 368;
	// lwzx r10,r11,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// cmpwi cr6,r10,-1
	ctx.cr6.Compare<i32>(ctx.r10.s32, -1, ctx.xer);
	// beq cr6,0x827fea80
	if (ctx.cr6.eq) goto loc_827FEA80;
loc_827FEA7C:
	// stwx r10,r11,r9
	REX_STORE_U32(ctx.r11.u32 + ctx.r9.u32, ctx.r10.u32);
loc_827FEA80:
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplwi cr6,r11,160
	ctx.cr6.Compare<u32>(ctx.r11.u32, 160, ctx.xer);
	// blt cr6,0x827fea5c
	if (ctx.cr6.lt) goto loc_827FEA5C;
	// li r3,0
	ctx.r3.s64 = 0;
loc_827FEA90:
	// addi r1,r1,688
	ctx.r1.s64 = ctx.r1.s64 + 688;
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8284C5E8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8284C5F0;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r29,0
	ctx.r29.s64 = 0;
	// lwz r11,704(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 704);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x8284c668
	if (!ctx.cr6.gt) goto loc_8284C668;
	// li r30,0
	ctx.r30.s64 = 0;
loc_8284C60C:
	// lwz r10,24(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// lwz r11,692(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 692);
	// lwzx r10,r10,r30
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r30.u32);
	// lwzx r11,r30,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r11.u32);
	// lwz r3,8(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// rlwinm r5,r10,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a02e70
	ctx.lr = 0x8284C630;
	sub_82A02E70(ctx, base);
	// lwz r10,24(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// lwz r11,692(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 692);
	// lwzx r10,r10,r30
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r30.u32);
	// lwzx r11,r30,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r11.u32);
	// lwz r3,16(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// lwz r10,12(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r4,16(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// rlwinm r5,r10,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a02e70
	ctx.lr = 0x8284C654;
	sub_82A02E70(ctx, base);
	// lwz r11,704(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 704);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// cmplw cr6,r29,r11
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x8284c60c
	if (ctx.cr6.lt) goto loc_8284C60C;
loc_8284C668:
	// lwz r11,700(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 700);
	// li r10,0
	ctx.r10.s64 = 0;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x8284c6a8
	if (!ctx.cr6.gt) goto loc_8284C6A8;
	// li r11,0
	ctx.r11.s64 = 0;
loc_8284C67C:
	// lwz r9,696(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// lwz r8,20(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwzx r9,r11,r9
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// lwzx r8,r11,r8
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r8.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r9,56(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 56);
	// stw r9,56(r8)
	REX_STORE_U32(ctx.r8.u32 + 56, ctx.r9.u32);
	// lwz r9,700(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 700);
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// blt cr6,0x8284c67c
	if (ctx.cr6.lt) goto loc_8284C67C;
loc_8284C6A8:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82853DE0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dcc
	ctx.lr = 0x82853DE8;
	__savegprlr_17(ctx, base);
	// stfd f30,-144(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -144, ctx.f30.u64);
	// stfd f31,-136(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -136, ctx.f31.u64);
	// stwu r1,-320(r1)
	ea = -320 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r18,0
	ctx.r18.s64 = 0;
	// lis r31,8272
	ctx.r31.s64 = 542113792;
	// mr r19,r18
	ctx.r19.u64 = ctx.r18.u64;
	// mr r4,r18
	ctx.r4.u64 = ctx.r18.u64;
	// lwz r11,256(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 256);
	// mr r28,r18
	ctx.r28.u64 = ctx.r18.u64;
	// lwz r10,20(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// lwz r7,136(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 136);
	// lwz r8,16(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// lwz r9,8(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// clrlwi r21,r11,12
	ctx.r21.u64 = ctx.r11.u32 & 0xFFFFF;
	// rlwinm r11,r21,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// add r6,r11,r9
	ctx.r6.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r3,0(r6)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// lwzx r5,r11,r10
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r11,r10
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r11,4(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 4);
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// cmplw cr6,r11,r7
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r7.u32, ctx.xer);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lwzx r10,r10,r8
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r8.u32);
	// lfs f13,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f13.f64 = f64(temp.f32);
	// bne cr6,0x82853eec
	if (!ctx.cr6.eq) goto loc_82853EEC;
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r8
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r8.u32);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm. r11,r11,0,23,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x100;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82853eec
	if (ctx.cr0.eq) goto loc_82853EEC;
	// lwz r11,256(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 256);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r11,r11,0,0,11
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFF00000;
	// cmplw cr6,r11,r31
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r31.u32, ctx.xer);
	// bne cr6,0x82853eec
	if (!ctx.cr6.eq) goto loc_82853EEC;
	// mr r22,r9
	ctx.r22.u64 = ctx.r9.u64;
	// mr r4,r6
	ctx.r4.u64 = ctx.r6.u64;
loc_82853E98:
	// lwz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r10,20(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lfd f0,32(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + 32);
	// frsp f31,f0
	ctx.f31.f64 = f64(f32(ctx.f0.f64));
loc_82853EB0:
	// mr r29,r18
	ctx.r29.u64 = ctx.r18.u64;
	// cmplwi cr6,r21,0
	ctx.cr6.Compare<u32>(ctx.r21.u32, 0, ctx.xer);
	// beq cr6,0x82854074
	if (ctx.cr6.eq) goto loc_82854074;
	// lwz r6,20(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lwz r31,252(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 252);
	// mr r7,r4
	ctx.r7.u64 = ctx.r4.u64;
	// subf r3,r4,r22
	ctx.r3.u64 = ctx.r22.u64 - ctx.r4.u64;
loc_82853ED0:
	// lwzx r11,r3,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r7.u32);
	// cmpwi cr6,r28,0
	ctx.cr6.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r8,r11,r6
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r6.u32);
	// beq cr6,0x82853fd4
	if (ctx.cr6.eq) goto loc_82853FD4;
	// mr r4,r18
	ctx.r4.u64 = ctx.r18.u64;
	// b 0x82853fe0
	goto loc_82853FE0;
loc_82853EEC:
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// cmplw cr6,r11,r7
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r7.u32, ctx.xer);
	// bne cr6,0x82853f24
	if (!ctx.cr6.eq) goto loc_82853F24;
	// lwz r10,4(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// rlwinm. r10,r10,0,23,23
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x100;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82853f24
	if (ctx.cr0.eq) goto loc_82853F24;
	// lwz r10,256(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 256);
	// lwz r10,0(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// rlwinm r10,r10,0,0,11
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFF00000;
	// cmplw cr6,r10,r31
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r31.u32, ctx.xer);
	// bne cr6,0x82853f24
	if (!ctx.cr6.eq) goto loc_82853F24;
	// mr r22,r6
	ctx.r22.u64 = ctx.r6.u64;
	// mr r4,r9
	ctx.r4.u64 = ctx.r9.u64;
	// b 0x82853e98
	goto loc_82853E98;
loc_82853F24:
	// lwz r10,4(r5)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r5.u32 + 4);
	// cmplw cr6,r10,r7
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r7.u32, ctx.xer);
	// bne cr6,0x828544d4
	if (!ctx.cr6.eq) goto loc_828544D4;
	// cmplw cr6,r11,r7
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r7.u32, ctx.xer);
	// bne cr6,0x828544d4
	if (!ctx.cr6.eq) goto loc_828544D4;
	// lwz r11,256(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 256);
	// lis r10,8256
	ctx.r10.s64 = 541065216;
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r11,r11,0,0,11
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFF00000;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x828544d4
	if (!ctx.cr6.eq) goto loc_828544D4;
	// li r28,1
	ctx.r28.s64 = 1;
	// cmplwi cr6,r21,0
	ctx.cr6.Compare<u32>(ctx.r21.u32, 0, ctx.xer);
	// beq cr6,0x82853f88
	if (ctx.cr6.eq) goto loc_82853F88;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// subf r8,r9,r6
	ctx.r8.u64 = ctx.r6.u64 - ctx.r9.u64;
	// mr r10,r21
	ctx.r10.u64 = ctx.r21.u64;
loc_82853F68:
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwzx r6,r8,r11
	ctx.r6.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r11.u32);
	// cmplw cr6,r7,r6
	ctx.cr6.Compare<u32>(ctx.r7.u32, ctx.r6.u32, ctx.xer);
	// beq cr6,0x82853f7c
	if (ctx.cr6.eq) goto loc_82853F7C;
	// mr r28,r18
	ctx.r28.u64 = ctx.r18.u64;
loc_82853F7C:
	// addic. r10,r10,-1
	ctx.xer.ca = ctx.r10.u32 > 0;
	ctx.r10.s64 = ctx.r10.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bne 0x82853f68
	if (!ctx.cr0.eq) goto loc_82853F68;
loc_82853F88:
	// lwz r11,60(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 60);
	// lwz r10,60(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 60);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x828544d4
	if (!ctx.cr6.eq) goto loc_828544D4;
	// lis r10,8
	ctx.r10.s64 = 524288;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x82853fb0
	if (!ctx.cr6.eq) goto loc_82853FB0;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f0,8492(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8492);
	ctx.f0.f64 = f64(temp.f32);
	// b 0x82853fc0
	goto loc_82853FC0;
loc_82853FB0:
	// rlwinm. r11,r11,0,12,12
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828544d4
	if (!ctx.cr0.eq) goto loc_828544D4;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f0,8488(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8488);
	ctx.f0.f64 = f64(temp.f32);
loc_82853FC0:
	// mr r22,r9
	ctx.r22.u64 = ctx.r9.u64;
	// cmpwi cr6,r28,0
	ctx.cr6.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// beq cr6,0x828544d4
	if (ctx.cr6.eq) goto loc_828544D4;
	// fmuls f31,f0,f13
	ctx.f31.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// b 0x82853eb0
	goto loc_82853EB0;
loc_82853FD4:
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r4,r11,r6
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r6.u32);
loc_82853FE0:
	// lwz r11,88(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 88);
	// cmplw cr6,r11,r31
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r31.u32, ctx.xer);
	// bne cr6,0x828544d4
	if (!ctx.cr6.eq) goto loc_828544D4;
	// lwz r11,84(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 84);
	// cmplw cr6,r11,r31
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r31.u32, ctx.xer);
	// bne cr6,0x828544d4
	if (!ctx.cr6.eq) goto loc_828544D4;
	// lwz r11,60(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 60);
	// rlwinm. r11,r11,0,11,22
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x1FFE00;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828544d4
	if (!ctx.cr0.eq) goto loc_828544D4;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// cmplwi cr6,r19,0
	ctx.cr6.Compare<u32>(ctx.r19.u32, 0, ctx.xer);
	// beq cr6,0x82854034
	if (ctx.cr6.eq) goto loc_82854034;
	// lwz r9,72(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 72);
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
loc_82854018:
	// lwz r27,0(r11)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplw cr6,r9,r27
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r27.u32, ctx.xer);
	// beq cr6,0x82854034
	if (ctx.cr6.eq) goto loc_82854034;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r10,r19
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r19.u32, ctx.xer);
	// blt cr6,0x82854018
	if (ctx.cr6.lt) goto loc_82854018;
loc_82854034:
	// cmplw cr6,r10,r19
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r19.u32, ctx.xer);
	// bne cr6,0x8285404c
	if (!ctx.cr6.eq) goto loc_8285404C;
	// lwz r11,72(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 72);
	// addi r19,r19,1
	ctx.r19.s64 = ctx.r19.s64 + 1;
	// stw r11,0(r5)
	REX_STORE_U32(ctx.r5.u32 + 0, ctx.r11.u32);
	// addi r5,r5,4
	ctx.r5.s64 = ctx.r5.s64 + 4;
loc_8285404C:
	// cmpwi cr6,r28,0
	ctx.cr6.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// bne cr6,0x82854064
	if (!ctx.cr6.eq) goto loc_82854064;
	// lfd f0,32(r4)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_LOAD_U64(ctx.r4.u32 + 32);
	// frsp f0,f0
	ctx.f0.f64 = f64(f32(ctx.f0.f64));
	// fcmpu cr6,f31,f0
	ctx.cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// bne cr6,0x828544d4
	if (!ctx.cr6.eq) goto loc_828544D4;
loc_82854064:
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// cmplw cr6,r29,r21
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r21.u32, ctx.xer);
	// blt cr6,0x82853ed0
	if (ctx.cr6.lt) goto loc_82853ED0;
loc_82854074:
	// fabs f0,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = ctx.f31.u64 & ~0x8000000000000000;
	// fabs f0,f0
	ctx.f0.u64 = ctx.f0.u64 & ~0x8000000000000000;
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x82854098
	if (!ctx.cr6.eq) goto loc_82854098;
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// rlwinm. r11,r11,0,11,11
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x100000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82854098
	if (ctx.cr0.eq) goto loc_82854098;
	// li r20,1024
	ctx.r20.s64 = 1024;
	// b 0x82854160
	goto loc_82854160;
loc_82854098:
	// fabs f0,f31
	ctx.f0.u64 = ctx.f31.u64 & ~0x8000000000000000;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f13,8528(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8528);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x828540c0
	if (!ctx.cr6.eq) goto loc_828540C0;
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// rlwinm. r11,r11,0,12,12
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828540c0
	if (ctx.cr0.eq) goto loc_828540C0;
	// li r20,2048
	ctx.r20.s64 = 2048;
	// b 0x82854160
	goto loc_82854160;
loc_828540C0:
	// fabs f0,f31
	ctx.f0.u64 = ctx.f31.u64 & ~0x8000000000000000;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// lfs f13,6420(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 6420);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x828540e8
	if (!ctx.cr6.eq) goto loc_828540E8;
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// rlwinm. r11,r11,0,13,13
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x40000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828540e8
	if (ctx.cr0.eq) goto loc_828540E8;
	// li r20,4096
	ctx.r20.s64 = 4096;
	// b 0x82854160
	goto loc_82854160;
loc_828540E8:
	// fabs f0,f31
	ctx.f0.u64 = ctx.f31.u64 & ~0x8000000000000000;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f13,8484(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8484);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x82854110
	if (!ctx.cr6.eq) goto loc_82854110;
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// rlwinm. r11,r11,0,14,14
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x20000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82854110
	if (ctx.cr0.eq) goto loc_82854110;
	// li r20,8192
	ctx.r20.s64 = 8192;
	// b 0x82854160
	goto loc_82854160;
loc_82854110:
	// fabs f0,f31
	ctx.f0.u64 = ctx.f31.u64 & ~0x8000000000000000;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f13,10408(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10408);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x82854138
	if (!ctx.cr6.eq) goto loc_82854138;
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// rlwinm. r11,r11,0,15,15
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x10000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82854138
	if (ctx.cr0.eq) goto loc_82854138;
	// li r20,16384
	ctx.r20.s64 = 16384;
	// b 0x82854160
	goto loc_82854160;
loc_82854138:
	// fabs f0,f31
	ctx.f0.u64 = ctx.f31.u64 & ~0x8000000000000000;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-14372(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14372);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x828544d4
	if (!ctx.cr6.eq) goto loc_828544D4;
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// rlwinm. r11,r11,0,16,16
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x8000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828544d4
	if (ctx.cr0.eq) goto loc_828544D4;
	// lis r20,0
	ctx.r20.s64 = 0;
	// ori r20,r20,32768
	ctx.r20.u64 = ctx.r20.u64 | 32768;
loc_82854160:
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lfs f30,-24772(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24772);
	ctx.f30.f64 = f64(temp.f32);
	// fcmpu cr6,f31,f30
	ctx.cr6.Compare(ctx.f31.f64, ctx.f30.f64);
	// bge cr6,0x82854174
	if (!ctx.cr6.lt) goto loc_82854174;
	// oris r20,r20,8
	ctx.r20.u64 = ctx.r20.u64 | 524288;
loc_82854174:
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// mr r24,r18
	ctx.r24.u64 = ctx.r18.u64;
	// cmplwi cr6,r19,0
	ctx.cr6.Compare<u32>(ctx.r19.u32, 0, ctx.xer);
	// std r18,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r18.u64);
	// std r18,8(r11)
	REX_STORE_U64(ctx.r11.u32 + 8, ctx.r18.u64);
	// beq cr6,0x828542ac
	if (ctx.cr6.eq) goto loc_828542AC;
	// lwz r23,24(r30)
	ctx.r23.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// mr r26,r18
	ctx.r26.u64 = ctx.r18.u64;
	// li r27,-1
	ctx.r27.s64 = -1;
loc_828541A0:
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// lis r10,24576
	ctx.r10.s64 = 1610612736;
	// lwzx r11,r3,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r11.u32);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r4,r11,r23
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r23.u32);
	// lwz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// rlwinm r9,r11,0,0,3
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xF0000000;
	// cmplw cr6,r9,r10
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x828544d4
	if (ctx.cr6.eq) goto loc_828544D4;
	// rlwinm r11,r11,0,0,7
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFF000000;
	// lis r10,29184
	ctx.r10.s64 = 1912602624;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x828544d4
	if (ctx.cr6.eq) goto loc_828544D4;
	// stw r27,0(r7)
	REX_STORE_U32(ctx.r7.u32 + 0, ctx.r27.u32);
	// mr r25,r18
	ctx.r25.u64 = ctx.r18.u64;
	// stw r27,4(r7)
	REX_STORE_U32(ctx.r7.u32 + 4, ctx.r27.u32);
	// mr r5,r18
	ctx.r5.u64 = ctx.r18.u64;
	// stw r27,8(r7)
	REX_STORE_U32(ctx.r7.u32 + 8, ctx.r27.u32);
	// cmplwi cr6,r21,0
	ctx.cr6.Compare<u32>(ctx.r21.u32, 0, ctx.xer);
	// lwz r28,12(r4)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r4.u32 + 12);
	// stw r27,12(r7)
	REX_STORE_U32(ctx.r7.u32 + 12, ctx.r27.u32);
	// beq cr6,0x8285428c
	if (ctx.cr6.eq) goto loc_8285428C;
	// mr r8,r18
	ctx.r8.u64 = ctx.r18.u64;
loc_828541FC:
	// mr r29,r18
	ctx.r29.u64 = ctx.r18.u64;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// beq cr6,0x8285427c
	if (ctx.cr6.eq) goto loc_8285427C;
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// lwzx r31,r8,r22
	ctx.r31.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r22.u32);
	// lwz r6,16(r4)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r4.u32 + 16);
	// add r10,r26,r11
	ctx.r10.u64 = ctx.r26.u64 + ctx.r11.u64;
loc_82854218:
	// lwz r11,0(r6)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// cmplw cr6,r11,r31
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r31.u32, ctx.xer);
	// bne cr6,0x82854268
	if (!ctx.cr6.eq) goto loc_82854268;
	// lwz r9,256(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 256);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// lwz r17,20(r30)
	ctx.r17.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// stw r5,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r5.u32);
	// lwz r9,16(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 16);
	// lwzx r9,r9,r8
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r8.u32);
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r9,r17
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r17.u32);
	// lwz r9,60(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 60);
	// rlwinm. r9,r9,0,22,22
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x200;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// lwzx r9,r3,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r11.u32);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// stwx r9,r3,r11
	REX_STORE_U32(ctx.r3.u32 + ctx.r11.u32, ctx.r9.u32);
	// beq 0x82854264
	if (ctx.cr0.eq) goto loc_82854264;
	// fcmpu cr6,f31,f30
	ctx.fpscr.DisableFlushMode();
	ctx.cr6.Compare(ctx.f31.f64, ctx.f30.f64);
	// blt cr6,0x828544d4
	if (ctx.cr6.lt) goto loc_828544D4;
loc_82854264:
	// addi r25,r25,1
	ctx.r25.s64 = ctx.r25.s64 + 1;
loc_82854268:
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r6,r6,4
	ctx.r6.s64 = ctx.r6.s64 + 4;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// cmplw cr6,r29,r28
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r28.u32, ctx.xer);
	// blt cr6,0x82854218
	if (ctx.cr6.lt) goto loc_82854218;
loc_8285427C:
	// addi r5,r5,1
	ctx.r5.s64 = ctx.r5.s64 + 1;
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// cmplw cr6,r5,r21
	ctx.cr6.Compare<u32>(ctx.r5.u32, ctx.r21.u32, ctx.xer);
	// blt cr6,0x828541fc
	if (ctx.cr6.lt) goto loc_828541FC;
loc_8285428C:
	// cmplw cr6,r25,r28
	ctx.cr6.Compare<u32>(ctx.r25.u32, ctx.r28.u32, ctx.xer);
	// bne cr6,0x828544d4
	if (!ctx.cr6.eq) goto loc_828544D4;
	// addi r24,r24,1
	ctx.r24.s64 = ctx.r24.s64 + 1;
	// addi r7,r7,16
	ctx.r7.s64 = ctx.r7.s64 + 16;
	// addi r3,r3,4
	ctx.r3.s64 = ctx.r3.s64 + 4;
	// addi r26,r26,16
	ctx.r26.s64 = ctx.r26.s64 + 16;
	// cmplw cr6,r24,r19
	ctx.cr6.Compare<u32>(ctx.r24.u32, ctx.r19.u32, ctx.xer);
	// blt cr6,0x828541a0
	if (ctx.cr6.lt) goto loc_828541A0;
loc_828542AC:
	// mr r23,r18
	ctx.r23.u64 = ctx.r18.u64;
	// cmplwi cr6,r19,0
	ctx.cr6.Compare<u32>(ctx.r19.u32, 0, ctx.xer);
	// beq cr6,0x828544a0
	if (ctx.cr6.eq) goto loc_828544A0;
	// mr r26,r18
	ctx.r26.u64 = ctx.r18.u64;
	// addi r24,r1,112
	ctx.r24.s64 = ctx.r1.s64 + 112;
loc_828542C0:
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// lwz r10,24(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// lwzx r11,r26,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + ctx.r11.u32);
	// lwzx r25,r26,r9
	ctx.r25.u64 = REX_LOAD_U32(ctx.r26.u32 + ctx.r9.u32);
	// rlwinm r27,r11,2,0,29
	ctx.r27.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r29,r27,r10
	ctx.r29.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r10.u32);
	// lwz r11,12(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// cmplw cr6,r25,r11
	ctx.cr6.Compare<u32>(ctx.r25.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x82854374
	if (ctx.cr6.eq) goto loc_82854374;
	// li r3,116
	ctx.r3.s64 = 116;
	// bl 0x828174f8
	ctx.lr = 0x828542F0;
	sub_828174F8(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x82854304
	if (ctx.cr0.eq) goto loc_82854304;
	// bl 0x82816e00
	ctx.lr = 0x828542FC;
	sub_82816E00(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// b 0x82854308
	goto loc_82854308;
loc_82854304:
	// mr r31,r18
	ctx.r31.u64 = ctx.r18.u64;
loc_82854308:
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x828544b0
	if (ctx.cr6.eq) goto loc_828544B0;
	// li r7,0
	ctx.r7.s64 = 0;
	// lwz r4,0(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// mr r6,r25
	ctx.r6.u64 = ctx.r25.u64;
	// lwz r5,4(r29)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82817590
	ctx.lr = 0x82854328;
	sub_82817590(ctx, base);
	// mr. r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// blt 0x828544c0
	if (ctx.cr0.lt) goto loc_828544C0;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x82816e50
	ctx.lr = 0x8285433C;
	sub_82816E50(ctx, base);
	// mr. r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// blt 0x828544bc
	if (ctx.cr0.lt) goto loc_828544BC;
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// lwz r4,8(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// rlwinm r5,r11,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// bl 0x82a02e70
	ctx.lr = 0x82854358;
	sub_82A02E70(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82553fb8
	ctx.lr = 0x82854360;
	sub_82553FB8(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82817550
	ctx.lr = 0x82854368;
	sub_82817550(ctx, base);
	// lwz r11,24(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// mr r29,r31
	ctx.r29.u64 = ctx.r31.u64;
	// stwx r31,r27,r11
	REX_STORE_U32(ctx.r27.u32 + ctx.r11.u32, ctx.r31.u32);
loc_82854374:
	// mr r5,r18
	ctx.r5.u64 = ctx.r18.u64;
	// cmplwi r25,0
	ctx.cr0.Compare<u32>(ctx.r25.u32, 0, ctx.xer);
	// beq 0x8285448c
	if (ctx.cr0.eq) goto loc_8285448C;
	// mr r6,r18
	ctx.r6.u64 = ctx.r18.u64;
	// mr r4,r24
	ctx.r4.u64 = ctx.r24.u64;
loc_82854388:
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
	// cmplwi cr6,r5,4
	ctx.cr6.Compare<u32>(ctx.r5.u32, 4, ctx.xer);
	// bge cr6,0x828543b4
	if (!ctx.cr6.lt) goto loc_828543B4;
	// mr r10,r4
	ctx.r10.u64 = ctx.r4.u64;
loc_82854398:
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// cmpwi cr6,r9,-1
	ctx.cr6.Compare<i32>(ctx.r9.s32, -1, ctx.xer);
	// bne cr6,0x828543b4
	if (!ctx.cr6.eq) goto loc_828543B4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// blt cr6,0x82854398
	if (ctx.cr6.lt) goto loc_82854398;
loc_828543B4:
	// add r11,r26,r11
	ctx.r11.u64 = ctx.r26.u64 + ctx.r11.u64;
	// lwz r10,256(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 256);
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// lwz r7,16(r29)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r8,r18
	ctx.r8.u64 = ctx.r18.u64;
	// lwz r3,16(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// lwzx r11,r11,r9
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r3,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r10.u32);
	// stwx r11,r6,r7
	REX_STORE_U32(ctx.r6.u32 + ctx.r7.u32, ctx.r11.u32);
	// lwz r11,256(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 256);
	// lwz r9,20(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r9
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// lwz r9,60(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// or r9,r9,r20
	ctx.r9.u64 = ctx.r9.u64 | ctx.r20.u64;
	// stw r9,60(r11)
	REX_STORE_U32(ctx.r11.u32 + 60, ctx.r9.u32);
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x82854478
	if (!ctx.cr6.gt) goto loc_82854478;
	// mr r7,r18
	ctx.r7.u64 = ctx.r18.u64;
loc_82854414:
	// lwz r11,20(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// lwz r9,256(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 256);
	// lwzx r11,r7,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r11.u32);
	// lwz r9,16(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 16);
	// lwz r3,56(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// lwzx r9,r9,r10
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
	// cmplw cr6,r3,r9
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x82854464
	if (!ctx.cr6.eq) goto loc_82854464;
	// lwz r3,60(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// rlwinm r9,r20,0,13,11
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r20.u32 | (ctx.r20.u64 << 32), 0) & 0xFFFFFFFFFFF7FFFF;
	// fcmpu cr6,f31,f30
	ctx.fpscr.DisableFlushMode();
	ctx.cr6.Compare(ctx.f31.f64, ctx.f30.f64);
	// or r9,r9,r3
	ctx.r9.u64 = ctx.r9.u64 | ctx.r3.u64;
	// stw r9,60(r11)
	REX_STORE_U32(ctx.r11.u32 + 60, ctx.r9.u32);
	// bge cr6,0x82854464
	if (!ctx.cr6.lt) goto loc_82854464;
	// rlwinm. r3,r9,0,12,12
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x80000;
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq 0x8285445c
	if (ctx.cr0.eq) goto loc_8285445C;
	// rlwinm r9,r9,0,13,11
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFFF7FFFF;
	// b 0x82854460
	goto loc_82854460;
loc_8285445C:
	// oris r9,r9,8
	ctx.r9.u64 = ctx.r9.u64 | 524288;
loc_82854460:
	// stw r9,60(r11)
	REX_STORE_U32(ctx.r11.u32 + 60, ctx.r9.u32);
loc_82854464:
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// cmplw cr6,r8,r11
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x82854414
	if (ctx.cr6.lt) goto loc_82854414;
loc_82854478:
	// addi r5,r5,1
	ctx.r5.s64 = ctx.r5.s64 + 1;
	// addi r6,r6,4
	ctx.r6.s64 = ctx.r6.s64 + 4;
	// addi r4,r4,4
	ctx.r4.s64 = ctx.r4.s64 + 4;
	// cmplw cr6,r5,r25
	ctx.cr6.Compare<u32>(ctx.r5.u32, ctx.r25.u32, ctx.xer);
	// blt cr6,0x82854388
	if (ctx.cr6.lt) goto loc_82854388;
loc_8285448C:
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// addi r24,r24,16
	ctx.r24.s64 = ctx.r24.s64 + 16;
	// cmplw cr6,r23,r19
	ctx.cr6.Compare<u32>(ctx.r23.u32, ctx.r19.u32, ctx.xer);
	// blt cr6,0x828542c0
	if (ctx.cr6.lt) goto loc_828542C0;
loc_828544A0:
	// lwz r11,256(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 256);
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r18,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r18.u32);
	// b 0x828544d8
	goto loc_828544D8;
loc_828544B0:
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,14
	ctx.r3.u64 = ctx.r3.u64 | 14;
	// b 0x828544d8
	goto loc_828544D8;
loc_828544BC:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_828544C0:
	// bl 0x82553fb8
	ctx.lr = 0x828544C4;
	sub_82553FB8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82817550
	ctx.lr = 0x828544CC;
	sub_82817550(ctx, base);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// b 0x828544d8
	goto loc_828544D8;
loc_828544D4:
	// li r3,1
	ctx.r3.s64 = 1;
loc_828544D8:
	// addi r1,r1,320
	ctx.r1.s64 = ctx.r1.s64 + 320;
	// lfd f30,-144(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// lfd f31,-136(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -136);
	// b 0x82a02e1c
	__restgprlr_17(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8288E9D0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x8288E9D8;
	__savegprlr_23(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-1
	ctx.r11.s64 = -65536;
	// mr r25,r4
	ctx.r25.u64 = ctx.r4.u64;
	// ori r11,r11,512
	ctx.r11.u64 = ctx.r11.u64 | 512;
	// mr r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// mr r29,r6
	ctx.r29.u64 = ctx.r6.u64;
	// mr r23,r7
	ctx.r23.u64 = ctx.r7.u64;
	// cmplw cr6,r25,r11
	ctx.cr6.Compare<u32>(ctx.r25.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x8288ea04
	if (!ctx.cr6.lt) goto loc_8288EA04;
	// bl 0x82790420
	ctx.lr = 0x8288EA04;
	sub_82790420(ctx, base);
loc_8288EA04:
	// lwz r11,0(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 0);
	// li r27,1
	ctx.r27.s64 = 1;
	// lwz r31,0(r23)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r23.u32 + 0);
	// addi r26,r11,4
	ctx.r26.s64 = ctx.r11.s64 + 4;
	// lhz r10,2(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 2);
	// stw r31,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// cmplwi cr6,r10,28
	ctx.cr6.Compare<u32>(ctx.r10.u32, 28, ctx.xer);
	// bne cr6,0x8288ea40
	if (!ctx.cr6.eq) goto loc_8288EA40;
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x8288ea3c
	if (!ctx.cr6.eq) goto loc_8288EA3C;
	// li r28,43
	ctx.r28.s64 = 43;
	// stw r27,8(r29)
	REX_STORE_U32(ctx.r29.u32 + 8, ctx.r27.u32);
	// b 0x8288ea4c
	goto loc_8288EA4C;
loc_8288EA3C:
	// li r28,83
	ctx.r28.s64 = 83;
loc_8288EA40:
	// cmplwi cr6,r10,96
	ctx.cr6.Compare<u32>(ctx.r10.u32, 96, ctx.xer);
	// bgt cr6,0x8288ee98
	if (ctx.cr6.gt) goto loc_8288EE98;
	// beq cr6,0x8288ee58
	if (ctx.cr6.eq) goto loc_8288EE58;
loc_8288EA4C:
	// addi r11,r10,-25
	ctx.r11.s64 = ctx.r10.s64 + -25;
	// cmplwi cr6,r11,19
	ctx.cr6.Compare<u32>(ctx.r11.u32, 19, ctx.xer);
	// bgt cr6,0x8288ee98
	if (ctx.cr6.gt) goto loc_8288EE98;
	// lis r12,-32254
	ctx.r12.s64 = -2113798144;
	// addi r12,r12,25336
	ctx.r12.s64 = ctx.r12.s64 + 25336;
	// rlwinm r0,r11,1,0,30
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U16(ctx.r12.u32 + ctx.r0.u32);
	// lis r12,-32119
	ctx.r12.s64 = -2104950784;
	// addi r12,r12,-5504
	ctx.r12.s64 = ctx.r12.s64 + -5504;
	// add r12,r12,r0
	ctx.r12.u64 = ctx.r12.u64 + ctx.r0.u64;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// nop 
	// bctr 
	switch (ctx.r11.u32) {
	case 0:
		goto loc_8288EA80;
	case 1:
		goto loc_8288EAE8;
	case 2:
		goto loc_8288ECC0;
	case 3:
		goto loc_8288ECB0;
	case 4:
		goto loc_8288ECB0;
	case 5:
		goto loc_8288ED4C;
	case 6:
		goto loc_8288EE98;
	case 7:
		goto loc_8288EE98;
	case 8:
		goto loc_8288EE98;
	case 9:
		goto loc_8288EE98;
	case 10:
		goto loc_8288EE98;
	case 11:
		goto loc_8288EE98;
	case 12:
		goto loc_8288EE98;
	case 13:
		goto loc_8288ECEC;
	case 14:
		goto loc_8288ECB0;
	case 15:
		goto loc_8288EDB0;
	case 16:
		goto loc_8288EE98;
	case 17:
		goto loc_8288EC18;
	case 18:
		goto loc_8288EC68;
	case 19:
		goto loc_8288ECB0;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_8288EA80:
	// clrlwi r11,r28,16
	ctx.r11.u64 = ctx.r28.u32 & 0xFFFF;
	// addi r30,r31,4
	ctx.r30.s64 = ctx.r31.s64 + 4;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// lwz r11,0(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// clrlwi r31,r11,21
	ctx.r31.u64 = ctx.r11.u32 & 0x7FF;
	// rlwimi r10,r11,12,21,23
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 12) & 0x700) | (ctx.r10.u64 & 0xFFFFFFFFFFFFF8FF);
	// rlwinm r11,r10,0,19,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x1F00;
	// cmplwi cr6,r11,4608
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4608, ctx.xer);
	// beq cr6,0x8288eab0
	if (ctx.cr6.eq) goto loc_8288EAB0;
	// bl 0x82790420
	ctx.lr = 0x8288EAB0;
	sub_82790420(ctx, base);
loc_8288EAB0:
	// cmplwi cr6,r31,2048
	ctx.cr6.Compare<u32>(ctx.r31.u32, 2048, ctx.xer);
	// blt cr6,0x8288eabc
	if (ctx.cr6.lt) goto loc_8288EABC;
	// bl 0x82790420
	ctx.lr = 0x8288EABC;
	sub_82790420(ctx, base);
loc_8288EABC:
	// cmplwi cr6,r31,16
	ctx.cr6.Compare<u32>(ctx.r31.u32, 16, ctx.xer);
	// blt cr6,0x8288ead8
	if (ctx.cr6.lt) goto loc_8288EAD8;
	// lis r11,-1
	ctx.r11.s64 = -65536;
	// ori r11,r11,768
	ctx.r11.u64 = ctx.r11.u64 | 768;
	// cmplw cr6,r25,r11
	ctx.cr6.Compare<u32>(ctx.r25.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x8288ead8
	if (!ctx.cr6.lt) goto loc_8288EAD8;
	// bl 0x82790420
	ctx.lr = 0x8288EAD8;
	sub_82790420(ctx, base);
loc_8288EAD8:
	// clrlwi r11,r31,16
	ctx.r11.u64 = ctx.r31.u32 & 0xFFFF;
	// addi r31,r30,4
	ctx.r31.s64 = ctx.r30.s64 + 4;
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// b 0x8288ee9c
	goto loc_8288EE9C;
loc_8288EAE8:
	// addi r11,r26,4
	ctx.r11.s64 = ctx.r26.s64 + 4;
	// lwz r28,0(r26)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// addi r26,r11,4
	ctx.r26.s64 = ctx.r11.s64 + 4;
	// lwz r29,0(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// rlwimi r11,r29,12,21,23
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 12) & 0x700) | (ctx.r11.u64 & 0xFFFFFFFFFFFFF8FF);
	// rlwinm r27,r11,24,27,31
	ctx.r27.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 24) & 0x1F;
	// cmplwi cr6,r27,14
	ctx.cr6.Compare<u32>(ctx.r27.u32, 14, ctx.xer);
	// beq cr6,0x8288eb18
	if (ctx.cr6.eq) goto loc_8288EB18;
	// cmplwi cr6,r27,19
	ctx.cr6.Compare<u32>(ctx.r27.u32, 19, ctx.xer);
	// beq cr6,0x8288eb18
	if (ctx.cr6.eq) goto loc_8288EB18;
	// bl 0x82790420
	ctx.lr = 0x8288EB18;
	sub_82790420(ctx, base);
loc_8288EB18:
	// rlwinm r11,r29,0,18,18
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 0) & 0x2000;
	// cmplwi cr6,r11,8192
	ctx.cr6.Compare<u32>(ctx.r11.u32, 8192, ctx.xer);
	// bne cr6,0x8288eb28
	if (!ctx.cr6.eq) goto loc_8288EB28;
	// bl 0x82790420
	ctx.lr = 0x8288EB28;
	sub_82790420(ctx, base);
loc_8288EB28:
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// clrlwi r30,r28,21
	ctx.r30.u64 = ctx.r28.u32 & 0x7FF;
	// rlwimi r11,r28,12,21,23
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 12) & 0x700) | (ctx.r11.u64 & 0xFFFFFFFFFFFFF8FF);
	// rlwinm r11,r11,0,19,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x1F00;
	// cmplwi cr6,r11,4608
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4608, ctx.xer);
	// beq cr6,0x8288eb44
	if (ctx.cr6.eq) goto loc_8288EB44;
	// bl 0x82790420
	ctx.lr = 0x8288EB44;
	sub_82790420(ctx, base);
loc_8288EB44:
	// cmplwi cr6,r30,2048
	ctx.cr6.Compare<u32>(ctx.r30.u32, 2048, ctx.xer);
	// blt cr6,0x8288eb50
	if (ctx.cr6.lt) goto loc_8288EB50;
	// bl 0x82790420
	ctx.lr = 0x8288EB50;
	sub_82790420(ctx, base);
loc_8288EB50:
	// cmplwi cr6,r30,16
	ctx.cr6.Compare<u32>(ctx.r30.u32, 16, ctx.xer);
	// blt cr6,0x8288eb6c
	if (ctx.cr6.lt) goto loc_8288EB6C;
	// lis r11,-1
	ctx.r11.s64 = -65536;
	// ori r11,r11,768
	ctx.r11.u64 = ctx.r11.u64 | 768;
	// cmplw cr6,r25,r11
	ctx.cr6.Compare<u32>(ctx.r25.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x8288eb6c
	if (!ctx.cr6.lt) goto loc_8288EB6C;
	// bl 0x82790420
	ctx.lr = 0x8288EB6C;
	sub_82790420(ctx, base);
loc_8288EB6C:
	// cmplwi cr6,r27,19
	ctx.cr6.Compare<u32>(ctx.r27.u32, 19, ctx.xer);
	// bne cr6,0x8288eba0
	if (!ctx.cr6.eq) goto loc_8288EBA0;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// li r4,52
	ctx.r4.s64 = 52;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8288d8e8
	ctx.lr = 0x8288EB84;
	sub_8288D8E8(ctx, base);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// li r10,8
	ctx.r10.s64 = 8;
	// clrlwi r9,r30,16
	ctx.r9.u64 = ctx.r30.u32 & 0xFFFF;
	// li r8,41
	ctx.r8.s64 = 41;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// b 0x8288ec04
	goto loc_8288EC04;
loc_8288EBA0:
	// lis r9,3328
	ctx.r9.s64 = 218103808;
	// rlwinm r10,r29,0,4,7
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 0) & 0xF000000;
	// clrlwi r11,r29,21
	ctx.r11.u64 = ctx.r29.u32 & 0x7FF;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// clrlwi r9,r11,16
	ctx.r9.u64 = ctx.r11.u32 & 0xFFFF;
	// addi r11,r31,4
	ctx.r11.s64 = ctx.r31.s64 + 4;
	// bne cr6,0x8288ebf8
	if (!ctx.cr6.eq) goto loc_8288EBF8;
	// li r10,53
	ctx.r10.s64 = 53;
	// li r8,39
	ctx.r8.s64 = 39;
	// li r7,8
	ctx.r7.s64 = 8;
	// clrlwi r6,r30,16
	ctx.r6.u64 = ctx.r30.u32 & 0xFFFF;
	// stw r10,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
	// li r10,41
	ctx.r10.s64 = 41;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r7,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r6,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r6.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// b 0x8288eda8
	goto loc_8288EDA8;
loc_8288EBF8:
	// li r10,9
	ctx.r10.s64 = 9;
	// clrlwi r8,r30,16
	ctx.r8.u64 = ctx.r30.u32 & 0xFFFF;
	// stw r10,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
loc_8288EC04:
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
loc_8288EC10:
	// addi r31,r11,4
	ctx.r31.s64 = ctx.r11.s64 + 4;
	// b 0x8288ee9c
	goto loc_8288EE9C;
loc_8288EC18:
	// lwz r11,24(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 24);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8288ec28
	if (!ctx.cr6.eq) goto loc_8288EC28;
	// bl 0x82790420
	ctx.lr = 0x8288EC28;
	sub_82790420(ctx, base);
loc_8288EC28:
	// addi r3,r29,12
	ctx.r3.s64 = ctx.r29.s64 + 12;
	// lwz r4,24(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 24);
	// bl 0x8288db00
	ctx.lr = 0x8288EC34;
	sub_8288DB00(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x8288ecb0
	if (ctx.cr0.eq) goto loc_8288ECB0;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8288ecb0
	if (ctx.cr6.eq) goto loc_8288ECB0;
	// li r11,41
	ctx.r11.s64 = 41;
	// li r10,53
	ctx.r10.s64 = 53;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// addi r11,r31,4
	ctx.r11.s64 = ctx.r31.s64 + 4;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lhz r10,6(r3)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r3.u32 + 6);
	// b 0x8288eda8
	goto loc_8288EDA8;
loc_8288EC68:
	// lwz r11,24(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 24);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8288ec78
	if (!ctx.cr6.eq) goto loc_8288EC78;
	// bl 0x82790420
	ctx.lr = 0x8288EC78;
	sub_82790420(ctx, base);
loc_8288EC78:
	// addi r3,r29,12
	ctx.r3.s64 = ctx.r29.s64 + 12;
	// lwz r4,24(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 24);
	// bl 0x8288db00
	ctx.lr = 0x8288EC84;
	sub_8288DB00(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x8288eca4
	if (ctx.cr0.eq) goto loc_8288ECA4;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8288eca4
	if (ctx.cr6.eq) goto loc_8288ECA4;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// stw r11,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r11.u32);
loc_8288ECA4:
	// lwz r11,24(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 24);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,24(r29)
	REX_STORE_U32(ctx.r29.u32 + 24, ctx.r11.u32);
loc_8288ECB0:
	// clrlwi r11,r28,16
	ctx.r11.u64 = ctx.r28.u32 & 0xFFFF;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// b 0x8288ee9c
	goto loc_8288EE9C;
loc_8288ECC0:
	// lwz r30,0(r26)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// rlwimi r11,r30,12,21,23
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 12) & 0x700) | (ctx.r11.u64 & 0xFFFFFFFFFFFFF8FF);
	// rlwinm r11,r11,0,19,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x1F00;
	// cmplwi cr6,r11,3840
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3840, ctx.xer);
	// beq cr6,0x8288ece0
	if (ctx.cr6.eq) goto loc_8288ECE0;
	// bl 0x82790420
	ctx.lr = 0x8288ECE0;
	sub_82790420(ctx, base);
loc_8288ECE0:
	// clrlwi. r11,r30,21
	ctx.r11.u64 = ctx.r30.u32 & 0x7FF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8288ecec
	if (ctx.cr0.eq) goto loc_8288ECEC;
	// bl 0x82790420
	ctx.lr = 0x8288ECEC;
	sub_82790420(ctx, base);
loc_8288ECEC:
	// lwz r30,0(r26)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// rlwimi r11,r30,12,21,23
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 12) & 0x700) | (ctx.r11.u64 & 0xFFFFFFFFFFFFF8FF);
	// rlwinm r11,r11,0,19,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x1F00;
	// cmplwi cr6,r11,1792
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1792, ctx.xer);
	// beq cr6,0x8288ed0c
	if (ctx.cr6.eq) goto loc_8288ED0C;
	// bl 0x82790420
	ctx.lr = 0x8288ED0C;
	sub_82790420(ctx, base);
loc_8288ED0C:
	// clrlwi r11,r30,21
	ctx.r11.u64 = ctx.r30.u32 & 0x7FF;
	// cmplwi cr6,r11,16
	ctx.cr6.Compare<u32>(ctx.r11.u32, 16, ctx.xer);
	// blt cr6,0x8288ed1c
	if (ctx.cr6.lt) goto loc_8288ED1C;
	// bl 0x82790420
	ctx.lr = 0x8288ED1C;
	sub_82790420(ctx, base);
loc_8288ED1C:
	// clrlwi r11,r28,16
	ctx.r11.u64 = ctx.r28.u32 & 0xFFFF;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// addi r11,r31,4
	ctx.r11.s64 = ctx.r31.s64 + 4;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// bl 0x8288dfb8
	ctx.lr = 0x8288ED44;
	sub_8288DFB8(ctx, base);
loc_8288ED44:
	// lwz r31,80(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// b 0x8288ee9c
	goto loc_8288EE9C;
loc_8288ED4C:
	// lwz r11,0(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// clrlwi r30,r11,21
	ctx.r30.u64 = ctx.r11.u32 & 0x7FF;
	// rlwimi r10,r11,12,21,23
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 12) & 0x700) | (ctx.r10.u64 & 0xFFFFFFFFFFFFF8FF);
	// rlwinm r11,r10,0,19,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x1F00;
	// cmplwi cr6,r11,4608
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4608, ctx.xer);
	// beq cr6,0x8288ed70
	if (ctx.cr6.eq) goto loc_8288ED70;
	// bl 0x82790420
	ctx.lr = 0x8288ED70;
	sub_82790420(ctx, base);
loc_8288ED70:
	// cmplwi cr6,r30,2048
	ctx.cr6.Compare<u32>(ctx.r30.u32, 2048, ctx.xer);
	// blt cr6,0x8288ed7c
	if (ctx.cr6.lt) goto loc_8288ED7C;
	// bl 0x82790420
	ctx.lr = 0x8288ED7C;
	sub_82790420(ctx, base);
loc_8288ED7C:
	// cmplwi cr6,r30,16
	ctx.cr6.Compare<u32>(ctx.r30.u32, 16, ctx.xer);
	// blt cr6,0x8288ed98
	if (ctx.cr6.lt) goto loc_8288ED98;
	// lis r11,-1
	ctx.r11.s64 = -65536;
	// ori r11,r11,768
	ctx.r11.u64 = ctx.r11.u64 | 768;
	// cmplw cr6,r25,r11
	ctx.cr6.Compare<u32>(ctx.r25.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x8288ed98
	if (!ctx.cr6.lt) goto loc_8288ED98;
	// bl 0x82790420
	ctx.lr = 0x8288ED98;
	sub_82790420(ctx, base);
loc_8288ED98:
	// clrlwi r11,r28,16
	ctx.r11.u64 = ctx.r28.u32 & 0xFFFF;
	// clrlwi r10,r30,16
	ctx.r10.u64 = ctx.r30.u32 & 0xFFFF;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// addi r11,r31,4
	ctx.r11.s64 = ctx.r31.s64 + 4;
loc_8288EDA8:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// b 0x8288ec10
	goto loc_8288EC10;
loc_8288EDB0:
	// lwz r11,24(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 24);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,24(r29)
	REX_STORE_U32(ctx.r29.u32 + 24, ctx.r11.u32);
	// lwz r30,0(r26)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// rlwinm r11,r30,0,18,18
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 0) & 0x2000;
	// cmplwi cr6,r11,8192
	ctx.cr6.Compare<u32>(ctx.r11.u32, 8192, ctx.xer);
	// bne cr6,0x8288edd4
	if (!ctx.cr6.eq) goto loc_8288EDD4;
	// bl 0x82790420
	ctx.lr = 0x8288EDD4;
	sub_82790420(ctx, base);
loc_8288EDD4:
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// rlwimi r11,r30,12,21,23
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 12) & 0x700) | (ctx.r11.u64 & 0xFFFFFFFFFFFFF8FF);
	// rlwinm r28,r11,24,27,31
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 24) & 0x1F;
	// cmplwi cr6,r28,14
	ctx.cr6.Compare<u32>(ctx.r28.u32, 14, ctx.xer);
	// beq cr6,0x8288edf4
	if (ctx.cr6.eq) goto loc_8288EDF4;
	// cmplwi cr6,r28,19
	ctx.cr6.Compare<u32>(ctx.r28.u32, 19, ctx.xer);
	// beq cr6,0x8288edfc
	if (ctx.cr6.eq) goto loc_8288EDFC;
	// bl 0x82790420
	ctx.lr = 0x8288EDF4;
	sub_82790420(ctx, base);
loc_8288EDF4:
	// cmplwi cr6,r28,19
	ctx.cr6.Compare<u32>(ctx.r28.u32, 19, ctx.xer);
	// bne cr6,0x8288ee08
	if (!ctx.cr6.eq) goto loc_8288EE08;
loc_8288EDFC:
	// li r4,52
	ctx.r4.s64 = 52;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// b 0x8288ee8c
	goto loc_8288EE8C;
loc_8288EE08:
	// li r11,53
	ctx.r11.s64 = 53;
	// rlwinm r10,r30,0,4,7
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 0) & 0xF000000;
	// lis r9,3328
	ctx.r9.s64 = 218103808;
	// clrlwi r28,r30,21
	ctx.r28.u64 = ctx.r30.u32 & 0x7FF;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// addi r11,r31,4
	ctx.r11.s64 = ctx.r31.s64 + 4;
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
	// addi r31,r11,4
	ctx.r31.s64 = ctx.r11.s64 + 4;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// bne cr6,0x8288ee9c
	if (!ctx.cr6.eq) goto loc_8288EE9C;
	// li r11,39
	ctx.r11.s64 = 39;
	// addi r3,r29,12
	ctx.r3.s64 = ctx.r29.s64 + 12;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// lwz r4,24(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 24);
	// bl 0x8288dca8
	ctx.lr = 0x8288EE4C;
	sub_8288DCA8(ctx, base);
	// stw r27,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r27.u32);
	// stw r28,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r28.u32);
	// b 0x8288ee9c
	goto loc_8288EE9C;
loc_8288EE58:
	// lwz r31,0(r26)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// rlwimi r11,r31,12,21,23
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 12) & 0x700) | (ctx.r11.u64 & 0xFFFFFFFFFFFFF8FF);
	// rlwinm r11,r11,0,19,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x1F00;
	// cmplwi cr6,r11,4864
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4864, ctx.xer);
	// beq cr6,0x8288ee78
	if (ctx.cr6.eq) goto loc_8288EE78;
	// bl 0x82790420
	ctx.lr = 0x8288EE78;
	sub_82790420(ctx, base);
loc_8288EE78:
	// clrlwi. r11,r31,21
	ctx.r11.u64 = ctx.r31.u32 & 0x7FF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8288ee84
	if (ctx.cr0.eq) goto loc_8288EE84;
	// bl 0x82790420
	ctx.lr = 0x8288EE84;
	sub_82790420(ctx, base);
loc_8288EE84:
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_8288EE8C:
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// bl 0x8288d8e8
	ctx.lr = 0x8288EE94;
	sub_8288D8E8(ctx, base);
	// b 0x8288ed44
	goto loc_8288ED44;
loc_8288EE98:
	// bl 0x82790420
	ctx.lr = 0x8288EE9C;
	sub_82790420(ctx, base);
loc_8288EE9C:
	// stw r26,0(r24)
	REX_STORE_U32(ctx.r24.u32 + 0, ctx.r26.u32);
	// stw r31,0(r23)
	REX_STORE_U32(ctx.r23.u32 + 0, ctx.r31.u32);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828D9868) {
	REX_FUNC_PROLOGUE();
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x828d9884
	if (ctx.cr6.eq) goto loc_828D9884;
	// lwz r11,4(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
	// cmpwi cr6,r11,13
	ctx.cr6.Compare<i32>(ctx.r11.s32, 13, ctx.xer);
	// bne cr6,0x828d9884
	if (!ctx.cr6.eq) goto loc_828D9884;
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// blr 
	return;
loc_828D9884:
	// li r4,4801
	ctx.r4.s64 = 4801;
	// b 0x82885d08
	REX_MUSTTAIL return sub_82885D08(ctx, base);
}

DEFINE_REX_FUNC(sub_828D9FC8) {
	REX_FUNC_PROLOGUE();
	// lwz r11,32(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 32);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r10,16(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// lwz r11,16(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 16);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// blt cr6,0x828d9fec
	if (ctx.cr6.lt) goto loc_828D9FEC;
	// li r4,4801
	ctx.r4.s64 = 4801;
	// b 0x82885d08
	REX_MUSTTAIL return sub_82885D08(ctx, base);
loc_828D9FEC:
	// lwz r10,12(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x828da00c
	if (ctx.cr6.eq) goto loc_828DA00C;
	// li r4,4801
	ctx.r4.s64 = 4801;
	// b 0x82885d08
	REX_MUSTTAIL return sub_82885D08(ctx, base);
loc_828DA00C:
	// lwz r9,20(r4)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r4.u32 + 20);
	// cmplwi cr6,r9,16383
	ctx.cr6.Compare<u32>(ctx.r9.u32, 16383, ctx.xer);
	// ble cr6,0x828da020
	if (!ctx.cr6.gt) goto loc_828DA020;
	// li r4,3518
	ctx.r4.s64 = 3518;
	// b 0x82885d08
	REX_MUSTTAIL return sub_82885D08(ctx, base);
loc_828DA020:
	// lwz r11,16(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 16);
	// li r8,0
	ctx.r8.s64 = 0;
	// lwz r10,12(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// lwzx r7,r11,r10
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// rlwimi r7,r9,3,15,28
	ctx.r7.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 3) & 0x1FFF8) | (ctx.r7.u64 & 0xFFFFFFFFFFFE0007);
	// stwx r7,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r7.u32);
	// lwz r11,16(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,12(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// lwzx r9,r11,r10
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// rlwimi r9,r5,0,29,31
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0x7) | (ctx.r9.u64 & 0xFFFFFFFFFFFFFFF8);
	// stwx r9,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r9.u32);
	// lwz r11,16(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,12(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// lwz r9,32(r4)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r4.u32 + 32);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r9,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r9.u32);
	// lwz r11,16(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,12(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r8,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r8.u32);
	// lwz r11,16(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,12(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r6,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r6.u32);
	// lwz r11,16(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,12(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// ori r10,r10,2
	ctx.r10.u64 = ctx.r10.u64 | 2;
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// lwz r11,16(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,12(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// lwzx r9,r11,r10
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// oris r9,r9,32768
	ctx.r9.u64 = ctx.r9.u64 | 2147483648;
	// stwx r9,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r9.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_828DDD18) {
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
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,88
	ctx.r6.s64 = 88;
	// addi r5,r31,32
	ctx.r5.s64 = ctx.r31.s64 + 32;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x82913580
	ctx.lr = 0x828DDD48;
	sub_82913580(ctx, base);
	// lwz r11,48(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// oris r11,r11,16
	ctx.r11.u64 = ctx.r11.u64 | 1048576;
	// stw r11,48(r31)
	REX_STORE_U32(ctx.r31.u32 + 48, ctx.r11.u32);
	// lwz r11,24(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x828ddd6c
	if (!ctx.cr6.eq) goto loc_828DDD6C;
	// stw r31,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r31.u32);
	// b 0x828ddd90
	goto loc_828DDD90;
loc_828DDD6C:
	// li r4,8
	ctx.r4.s64 = 8;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x828a7870
	ctx.lr = 0x828DDD78;
	sub_828A7870(ctx, base);
	// stw r31,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r31.u32);
	// lwz r11,24(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// lwz r11,20(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// stw r11,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r11.u32);
	// lwz r11,24(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// stw r3,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r3.u32);
loc_828DDD90:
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

DEFINE_REX_FUNC(sub_828E1AE8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x828E1AF0;
	__savegprlr_28(ctx, base);
	// stfd f30,-56(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -56, ctx.f30.u64);
	// stfd f31,-48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f31.u64);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x828da0d0
	ctx.lr = 0x828E1B10;
	sub_828DA0D0(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f30,-12556(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12556);
	ctx.f30.f64 = f64(temp.f32);
	// beq 0x828e1b3c
	if (ctx.cr0.eq) goto loc_828E1B3C;
	// lfs f13,80(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f30
	ctx.cr6.Compare(ctx.f13.f64, ctx.f30.f64);
	// blt cr6,0x828e1b3c
	if (ctx.cr6.lt) goto loc_828E1B3C;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// lfs f0,-32020(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32020);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	ctx.cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// ble cr6,0x828e1c38
	if (!ctx.cr6.gt) goto loc_828E1C38;
loc_828E1B3C:
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// li r5,1
	ctx.r5.s64 = 1;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lfs f31,-24772(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24772);
	ctx.f31.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f4,f31
	ctx.f4.f64 = ctx.f31.f64;
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// lfs f1,-14164(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14164);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x829142f8
	ctx.lr = 0x828E1B68;
	sub_829142F8(ctx, base);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// fmr f4,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f4.f64 = ctx.f31.f64;
	// li r5,1
	ctx.r5.s64 = 1;
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// lfs f1,8484(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8484);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x829142f8
	ctx.lr = 0x828E1B8C;
	sub_829142F8(ctx, base);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// fmr f4,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f4.f64 = ctx.f31.f64;
	// li r5,1
	ctx.r5.s64 = 1;
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lfs f1,8536(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8536);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x829142f8
	ctx.lr = 0x828E1BB0;
	sub_829142F8(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// fmr f4,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f4.f64 = ctx.f31.f64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// addi r3,r1,104
	ctx.r3.s64 = ctx.r1.s64 + 104;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// bl 0x829142f8
	ctx.lr = 0x828E1BD0;
	sub_829142F8(ctx, base);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828e0208
	ctx.lr = 0x828E1BE0;
	sub_828E0208(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828e0058
	ctx.lr = 0x828E1BF0;
	sub_828E0058(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828dc578
	ctx.lr = 0x828E1BFC;
	sub_828DC578(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828e0130
	ctx.lr = 0x828E1C0C;
	sub_828E0130(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r5,r1,104
	ctx.r5.s64 = ctx.r1.s64 + 104;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828e0058
	ctx.lr = 0x828E1C1C;
	sub_828E0058(ctx, base);
	// lwz r11,84(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// stw r3,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r3.u32);
	// addi r30,r1,80
	ctx.r30.s64 = ctx.r1.s64 + 80;
	// rlwinm r11,r11,0,31,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFFFF1;
	// rlwinm r11,r11,0,27,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFFFDF;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
loc_828E1C38:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828de8c8
	ctx.lr = 0x828E1C44;
	sub_828DE8C8(ctx, base);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// cmpwi cr6,r28,10
	ctx.cr6.Compare<i32>(ctx.r28.s32, 10, ctx.xer);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bne cr6,0x828e1c60
	if (!ctx.cr6.eq) goto loc_828E1C60;
	// bl 0x828dbd68
	ctx.lr = 0x828E1C5C;
	sub_828DBD68(ctx, base);
	// b 0x828e1c98
	goto loc_828E1C98;
loc_828E1C60:
	// bl 0x828dbcb0
	ctx.lr = 0x828E1C64;
	sub_828DBCB0(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmpwi cr6,r28,66
	ctx.cr6.Compare<i32>(ctx.r28.s32, 66, ctx.xer);
	// bne cr6,0x828e1c9c
	if (!ctx.cr6.eq) goto loc_828E1C9C;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828dbd68
	ctx.lr = 0x828E1C7C;
	sub_828DBD68(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828dc758
	ctx.lr = 0x828E1C88;
	sub_828DC758(ctx, base);
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828dcec8
	ctx.lr = 0x828E1C98;
	sub_828DCEC8(ctx, base);
loc_828E1C98:
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
loc_828E1C9C:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// lfd f30,-56(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// lfd f31,-48(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828FC598) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x828FC5A0;
	__savegprlr_23(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r30,r11,20808
	ctx.r30.s64 = ctx.r11.s64 + 20808;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// mr r24,r4
	ctx.r24.u64 = ctx.r4.u64;
	// mr r26,r5
	ctx.r26.u64 = ctx.r5.u64;
	// mr r25,r6
	ctx.r25.u64 = ctx.r6.u64;
	// mr r28,r7
	ctx.r28.u64 = ctx.r7.u64;
	// mr r27,r8
	ctx.r27.u64 = ctx.r8.u64;
	// li r23,0
	ctx.r23.s64 = 0;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// addi r29,r11,-28504
	ctx.r29.s64 = ctx.r11.s64 + -28504;
	// bne cr6,0x828fc5f4
	if (!ctx.cr6.eq) goto loc_828FC5F4;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,882
	ctx.r7.s64 = 882;
	// addi r5,r11,-28512
	ctx.r5.s64 = ctx.r11.s64 + -28512;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x828FC5F4;
	sub_82892670(ctx, base);
loc_828FC5F4:
	// cmplwi cr6,r24,0
	ctx.cr6.Compare<u32>(ctx.r24.u32, 0, ctx.xer);
	// bne cr6,0x828fc618
	if (!ctx.cr6.eq) goto loc_828FC618;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,883
	ctx.r7.s64 = 883;
	// addi r5,r11,27824
	ctx.r5.s64 = ctx.r11.s64 + 27824;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x828FC618;
	sub_82892670(ctx, base);
loc_828FC618:
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x828fc63c
	if (!ctx.cr6.eq) goto loc_828FC63C;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,884
	ctx.r7.s64 = 884;
	// addi r5,r11,-28212
	ctx.r5.s64 = ctx.r11.s64 + -28212;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x828FC63C;
	sub_82892670(ctx, base);
loc_828FC63C:
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x828fc660
	if (!ctx.cr6.eq) goto loc_828FC660;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,885
	ctx.r7.s64 = 885;
	// addi r5,r11,-28224
	ctx.r5.s64 = ctx.r11.s64 + -28224;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x828FC660;
	sub_82892670(ctx, base);
loc_828FC660:
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r7,r28
	ctx.r7.u64 = ctx.r28.u64;
	// mr r6,r25
	ctx.r6.u64 = ctx.r25.u64;
	// mr r5,r26
	ctx.r5.u64 = ctx.r26.u64;
	// mr r4,r24
	ctx.r4.u64 = ctx.r24.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828fc430
	ctx.lr = 0x828FC67C;
	sub_828FC430(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// bne 0x828fc6c0
	if (!ctx.cr0.eq) goto loc_828FC6C0;
	// mr r7,r27
	ctx.r7.u64 = ctx.r27.u64;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r5,r25
	ctx.r5.u64 = ctx.r25.u64;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828fbea0
	ctx.lr = 0x828FC69C;
	sub_828FBEA0(ctx, base);
	// mr. r23,r3
	ctx.r23.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r23.s32, 0, ctx.xer);
	// beq 0x828fc6c0
	if (ctx.cr0.eq) goto loc_828FC6C0;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,893
	ctx.r7.s64 = 893;
	// addi r5,r11,-28048
	ctx.r5.s64 = ctx.r11.s64 + -28048;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x828FC6C0;
	sub_82892670(ctx, base);
loc_828FC6C0:
	// mr r3,r23
	ctx.r3.u64 = ctx.r23.u64;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8290BFD8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,1712(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 1712);
	// bl 0x8292fd60
	ctx.lr = 0x8290BFF4;
	sub_8292FD60(ctx, base);
	// lwz r11,464(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 464);
	// clrlwi r10,r3,24
	ctx.r10.u64 = ctx.r3.u32 & 0xFF;
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// li r6,0
	ctx.r6.s64 = 0;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cntlzw r11,r10
	ctx.r11.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// li r5,2
	ctx.r5.s64 = 2;
	// rlwinm r4,r11,27,31,31
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// lwz r11,12(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8290C028;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8290CD40) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8290CD48;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r11,-1
	ctx.r11.s64 = -1;
	// li r31,0
	ctx.r31.s64 = 0;
	// li r10,20
	ctx.r10.s64 = 20;
	// stw r11,1012(r30)
	REX_STORE_U32(ctx.r30.u32 + 1012, ctx.r11.u32);
	// addi r11,r30,596
	ctx.r11.s64 = ctx.r30.s64 + 596;
	// stw r31,1708(r30)
	REX_STORE_U32(ctx.r30.u32 + 1708, ctx.r31.u32);
	// stw r31,340(r30)
	REX_STORE_U32(ctx.r30.u32 + 340, ctx.r31.u32);
	// stw r31,1008(r30)
	REX_STORE_U32(ctx.r30.u32 + 1008, ctx.r31.u32);
	// stb r31,1005(r30)
	REX_STORE_U8(ctx.r30.u32 + 1005, ctx.r31.u8);
	// stb r31,1001(r30)
	REX_STORE_U8(ctx.r30.u32 + 1001, ctx.r31.u8);
	// stb r31,1002(r30)
	REX_STORE_U8(ctx.r30.u32 + 1002, ctx.r31.u8);
	// stb r31,1004(r30)
	REX_STORE_U8(ctx.r30.u32 + 1004, ctx.r31.u8);
	// stb r31,1003(r30)
	REX_STORE_U8(ctx.r30.u32 + 1003, ctx.r31.u8);
	// stb r31,1006(r30)
	REX_STORE_U8(ctx.r30.u32 + 1006, ctx.r31.u8);
	// stb r31,1000(r30)
	REX_STORE_U8(ctx.r30.u32 + 1000, ctx.r31.u8);
	// stw r31,1100(r30)
	REX_STORE_U32(ctx.r30.u32 + 1100, ctx.r31.u32);
	// stw r31,1016(r30)
	REX_STORE_U32(ctx.r30.u32 + 1016, ctx.r31.u32);
loc_8290CD94:
	// stw r31,-80(r11)
	REX_STORE_U32(ctx.r11.u32 + -80, ctx.r31.u32);
	// addic. r10,r10,-1
	ctx.xer.ca = ctx.r10.u32 > 0;
	ctx.r10.s64 = ctx.r10.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// stw r31,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r31.u32);
	// stw r31,80(r11)
	REX_STORE_U32(ctx.r11.u32 + 80, ctx.r31.u32);
	// stw r31,160(r11)
	REX_STORE_U32(ctx.r11.u32 + 160, ctx.r31.u32);
	// stw r31,240(r11)
	REX_STORE_U32(ctx.r11.u32 + 240, ctx.r31.u32);
	// stw r31,424(r11)
	REX_STORE_U32(ctx.r11.u32 + 424, ctx.r31.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bne 0x8290cd94
	if (!ctx.cr0.eq) goto loc_8290CD94;
	// mr r29,r31
	ctx.r29.u64 = ctx.r31.u64;
loc_8290CDBC:
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8290c810
	ctx.lr = 0x8290CDC8;
	sub_8290C810(ctx, base);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// cmpwi cr6,r29,3
	ctx.cr6.Compare<i32>(ctx.r29.s32, 3, ctx.xer);
	// blt cr6,0x8290cdbc
	if (ctx.cr6.lt) goto loc_8290CDBC;
	// li r4,8192
	ctx.r4.s64 = 8192;
	// lwz r3,424(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 424);
	// bl 0x8290c040
	ctx.lr = 0x8290CDE0;
	sub_8290C040(ctx, base);
	// stw r31,476(r30)
	REX_STORE_U32(ctx.r30.u32 + 476, ctx.r31.u32);
	// stw r31,480(r30)
	REX_STORE_U32(ctx.r30.u32 + 480, ctx.r31.u32);
	// stw r3,472(r30)
	REX_STORE_U32(ctx.r30.u32 + 472, ctx.r3.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82911D68) {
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
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// fmr f31,f1
	ctx.f31.f64 = ctx.f1.f64;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f0,-14936(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -14936);
	// fcmpu cr6,f31,f0
	ctx.cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// bne cr6,0x82911d9c
	if (!ctx.cr6.eq) goto loc_82911D9C;
	// lis r11,-128
	ctx.r11.s64 = -8388608;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// lfs f1,80(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f1.f64 = f64(temp.f32);
	// b 0x82911e18
	goto loc_82911E18;
loc_82911D9C:
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lfs f0,-24772(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24772);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	ctx.cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// bge cr6,0x82911dbc
	if (!ctx.cr6.lt) goto loc_82911DBC;
	// lis r11,-64
	ctx.r11.s64 = -4194304;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// lfs f1,80(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f1.f64 = f64(temp.f32);
	// b 0x82911e18
	goto loc_82911E18;
loc_82911DBC:
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82a04a40
	ctx.lr = 0x82911DC4;
	sub_82A04A40(ctx, base);
	// cmpwi cr6,r3,4
	ctx.cr6.Compare<i32>(ctx.r3.s32, 4, ctx.xer);
	// beq cr6,0x82911e0c
	if (ctx.cr6.eq) goto loc_82911E0C;
	// cmpwi cr6,r3,512
	ctx.cr6.Compare<i32>(ctx.r3.s32, 512, ctx.xer);
	// beq cr6,0x82911dfc
	if (ctx.cr6.eq) goto loc_82911DFC;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82a02488
	ctx.lr = 0x82911DDC;
	sub_82A02488(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f1.f64;
	// lfd f1,-11880(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -11880);
	// bl 0x82a02488
	ctx.lr = 0x82911DEC;
	sub_82A02488(ctx, base);
	// frsp f0,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f31.f64));
	// frsp f13,f1
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// fdivs f1,f0,f13
	ctx.f1.f64 = f64(f32(ctx.f0.f64 / ctx.f13.f64));
	// b 0x82911e18
	goto loc_82911E18;
loc_82911DFC:
	// lis r11,32640
	ctx.r11.s64 = 2139095040;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// lfs f1,80(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f1.f64 = f64(temp.f32);
	// b 0x82911e18
	goto loc_82911E18;
loc_82911E0C:
	// lis r11,-64
	ctx.r11.s64 = -4194304;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// lfs f1,80(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f1.f64 = f64(temp.f32);
loc_82911E18:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f31,-16(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82919048) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x82919050;
	__savegprlr_25(ctx, base);
	// stfd f30,-80(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -80, ctx.f30.u64);
	// stfd f31,-72(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -72, ctx.f31.u64);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// fmr f31,f1
	ctx.f31.f64 = ctx.f1.f64;
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// mr r27,r6
	ctx.r27.u64 = ctx.r6.u64;
	// bl 0x82915a30
	ctx.lr = 0x82919078;
	sub_82915A30(ctx, base);
	// mr. r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// beq 0x829190bc
	if (ctx.cr0.eq) goto loc_829190BC;
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r29,r1,96
	ctx.r29.s64 = ctx.r1.s64 + 96;
loc_82919088:
	// li r11,1
	ctx.r11.s64 = 1;
	// slw r11,r11,r31
	ctx.r11.u64 = ctx.r31.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r31.u8 & 0x3F));
	// and. r11,r11,r28
	ctx.r11.u64 = ctx.r11.u64 & ctx.r28.u64;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x829190ac
	if (ctx.cr0.eq) goto loc_829190AC;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// lfs f1,0(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82910dc0
	ctx.lr = 0x829190A4;
	sub_82910DC0(ctx, base);
	// fcmpu cr6,f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.cr6.Compare(ctx.f1.f64, ctx.f31.f64);
	// beq cr6,0x829191a0
	if (ctx.cr6.eq) goto loc_829191A0;
loc_829190AC:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// cmplwi cr6,r31,4
	ctx.cr6.Compare<u32>(ctx.r31.u32, 4, ctx.xer);
	// blt cr6,0x82919088
	if (ctx.cr6.lt) goto loc_82919088;
loc_829190BC:
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x8291943c
	if (!ctx.cr6.eq) goto loc_8291943C;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f0,8488(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8488);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// fcmpu cr6,f31,f0
	ctx.cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// lfs f30,-24772(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24772);
	ctx.f30.f64 = f64(temp.f32);
	// beq cr6,0x829190e4
	if (ctx.cr6.eq) goto loc_829190E4;
	// fcmpu cr6,f31,f30
	ctx.cr6.Compare(ctx.f31.f64, ctx.f30.f64);
	// bne cr6,0x8291943c
	if (!ctx.cr6.eq) goto loc_8291943C;
loc_829190E4:
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// rlwinm r10,r11,25,25,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// cmpwi cr6,r10,97
	ctx.cr6.Compare<i32>(ctx.r10.s32, 97, ctx.xer);
	// beq cr6,0x829190fc
	if (ctx.cr6.eq) goto loc_829190FC;
	// cmpwi cr6,r10,96
	ctx.cr6.Compare<i32>(ctx.r10.s32, 96, ctx.xer);
	// bne cr6,0x8291943c
	if (!ctx.cr6.eq) goto loc_8291943C;
loc_829190FC:
	// not r11,r11
	ctx.r11.u64 = ~ctx.r11.u64;
	// rlwinm. r28,r11,31,28,31
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 31) & 0xF;
	ctx.cr0.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// beq 0x8291943c
	if (ctx.cr0.eq) goto loc_8291943C;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x828b1238
	ctx.lr = 0x82919110;
	sub_828B1238(ctx, base);
	// li r27,0
	ctx.r27.s64 = 0;
	// mr. r25,r3
	ctx.r25.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r25.s32, 0, ctx.xer);
	// beq 0x829191cc
	if (ctx.cr0.eq) goto loc_829191CC;
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r31,r25,36
	ctx.r31.s64 = ctx.r25.s64 + 36;
loc_82919124:
	// lwz r11,8(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// rlwinm r11,r11,13,29,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 13) & 0x7;
	// cmplw cr6,r29,r11
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x829191a8
	if (!ctx.cr6.lt) goto loc_829191A8;
	// lwz r27,0(r31)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// addi r6,r1,84
	ctx.r6.s64 = ctx.r1.s64 + 84;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x82911848
	ctx.lr = 0x82919158;
	sub_82911848(ctx, base);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// rlwinm r10,r10,0,18,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x3F80;
	// addi r10,r10,-15232
	ctx.r10.s64 = ctx.r10.s64 + -15232;
	// cntlzw r10,r10
	ctx.r10.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm. r10,r10,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82919194
	if (ctx.cr0.eq) goto loc_82919194;
	// lwz r10,84(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// lwz r4,88(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// addi r10,r10,9
	ctx.r10.s64 = ctx.r10.s64 + 9;
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f1,r10,r11
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82910dc0
	ctx.lr = 0x8291918C;
	sub_82910DC0(ctx, base);
	// fcmpu cr6,f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.cr6.Compare(ctx.f31.f64, ctx.f1.f64);
	// beq cr6,0x829191b0
	if (ctx.cr6.eq) goto loc_829191B0;
loc_82919194:
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// b 0x82919124
	goto loc_82919124;
loc_829191A0:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// b 0x82919440
	goto loc_82919440;
loc_829191A8:
	// li r27,0
	ctx.r27.s64 = 0;
	// b 0x829191b8
	goto loc_829191B8;
loc_829191B0:
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x829191cc
	if (!ctx.cr6.eq) goto loc_829191CC;
loc_829191B8:
	// lwz r11,8(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// lis r10,32
	ctx.r10.s64 = 2097152;
	// rlwinm r11,r11,0,10,12
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x380000;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x8291943c
	if (ctx.cr6.eq) goto loc_8291943C;
loc_829191CC:
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// addi r10,r28,-1
	ctx.r10.s64 = ctx.r28.s64 + -1;
	// fcmpu cr6,f31,f30
	ctx.fpscr.DisableFlushMode();
	ctx.cr6.Compare(ctx.f31.f64, ctx.f30.f64);
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// rlwinm r4,r11,25,25,31
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// andc r31,r28,r10
	ctx.r31.u64 = ctx.r28.u64 & ~ctx.r10.u64;
	// rlwinm r6,r11,18,29,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 18) & 0x7;
	// rlwinm r5,r11,13,29,31
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 13) & 0x7;
	// bne cr6,0x82919244
	if (!ctx.cr6.eq) goto loc_82919244;
	// cmpwi cr6,r4,97
	ctx.cr6.Compare<i32>(ctx.r4.s32, 97, ctx.xer);
	// bne cr6,0x8291921c
	if (!ctx.cr6.eq) goto loc_8291921C;
	// bl 0x8289d958
	ctx.lr = 0x829191FC;
	sub_8289D958(ctx, base);
	// not r11,r31
	ctx.r11.u64 = ~ctx.r31.u64;
	// li r10,-241
	ctx.r10.s64 = -241;
	// rlwimi r10,r11,4,24,27
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xF0) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFF0F);
	// add r11,r3,r30
	ctx.r11.u64 = ctx.r3.u64 + ctx.r30.u64;
	// addi r11,r11,-20
	ctx.r11.s64 = ctx.r11.s64 + -20;
	// lwz r9,12(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// rlwimi r9,r31,0,28,31
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 0) & 0xF) | (ctx.r9.u64 & 0xFFFFFFFFFFFFFFF0);
	// b 0x82919290
	goto loc_82919290;
loc_8291921C:
	// bl 0x8289d958
	ctx.lr = 0x82919220;
	sub_8289D958(ctx, base);
	// lis r10,-1
	ctx.r10.s64 = -65536;
	// not r11,r31
	ctx.r11.u64 = ~ctx.r31.u64;
	// ori r10,r10,4095
	ctx.r10.u64 = ctx.r10.u64 | 4095;
	// rlwimi r10,r11,12,16,19
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 12) & 0xF000) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0FFF);
	// add r11,r3,r30
	ctx.r11.u64 = ctx.r3.u64 + ctx.r30.u64;
	// addi r11,r11,-20
	ctx.r11.s64 = ctx.r11.s64 + -20;
	// lwz r9,12(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// rlwimi r9,r31,8,20,23
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 8) & 0xF00) | (ctx.r9.u64 & 0xFFFFFFFFFFFFF0FF);
	// b 0x82919290
	goto loc_82919290;
loc_82919244:
	// cmpwi cr6,r4,97
	ctx.cr6.Compare<i32>(ctx.r4.s32, 97, ctx.xer);
	// bne cr6,0x82919270
	if (!ctx.cr6.eq) goto loc_82919270;
	// bl 0x8289d958
	ctx.lr = 0x82919250;
	sub_8289D958(ctx, base);
	// not r11,r31
	ctx.r11.u64 = ~ctx.r31.u64;
	// li r10,-16
	ctx.r10.s64 = -16;
	// or r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 | ctx.r10.u64;
	// add r11,r3,r30
	ctx.r11.u64 = ctx.r3.u64 + ctx.r30.u64;
	// addi r11,r11,-20
	ctx.r11.s64 = ctx.r11.s64 + -20;
	// lwz r9,12(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// rlwimi r9,r31,4,24,27
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 4) & 0xF0) | (ctx.r9.u64 & 0xFFFFFFFFFFFFFF0F);
	// b 0x82919290
	goto loc_82919290;
loc_82919270:
	// bl 0x8289d958
	ctx.lr = 0x82919274;
	sub_8289D958(ctx, base);
	// not r11,r31
	ctx.r11.u64 = ~ctx.r31.u64;
	// li r10,-3841
	ctx.r10.s64 = -3841;
	// rlwimi r10,r11,8,20,23
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xF00) | (ctx.r10.u64 & 0xFFFFFFFFFFFFF0FF);
	// add r11,r3,r30
	ctx.r11.u64 = ctx.r3.u64 + ctx.r30.u64;
	// addi r11,r11,-20
	ctx.r11.s64 = ctx.r11.s64 + -20;
	// lwz r9,12(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// rlwimi r9,r31,12,16,19
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 12) & 0xF000) | (ctx.r9.u64 & 0xFFFFFFFFFFFF0FFF);
loc_82919290:
	// and r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 & ctx.r10.u64;
	// cntlzw r9,r31
	ctx.r9.u64 = ctx.r31.u32 == 0 ? 32 : __builtin_clz(ctx.r31.u32);
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// subfic r29,r9,31
	ctx.xer.ca = ctx.r9.u32 <= 31;
	ctx.r29.u64 = static_cast<u64>(31) - ctx.r9.u64;
	// stw r10,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// rlwinm r11,r31,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 1) & 0xFFFFFFFE;
	// lwz r10,8(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// rlwimi r11,r10,0,31,26
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFFFFFFFFE1) | (ctx.r11.u64 & 0x1E);
	// rlwinm r10,r11,0,0,17
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFC000;
	// addi r10,r10,16384
	ctx.r10.s64 = ctx.r10.s64 + 16384;
	// rlwimi r10,r11,0,18,14
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFE3FFF) | (ctx.r10.u64 & 0x1C000);
	// stw r10,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r10.u32);
	// beq cr6,0x82919320
	if (ctx.cr6.eq) goto loc_82919320;
	// lwz r11,12(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// b 0x829192d8
	goto loc_829192D8;
loc_829192D4:
	// addi r11,r10,8
	ctx.r11.s64 = ctx.r10.s64 + 8;
loc_829192D8:
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplw cr6,r10,r27
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r27.u32, ctx.xer);
	// bne cr6,0x829192d4
	if (!ctx.cr6.eq) goto loc_829192D4;
	// lwz r9,8(r27)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r27.u32 + 8);
	// rlwinm r10,r29,5,22,26
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 5) & 0x3E0;
	// rlwinm r10,r10,0,25,23
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFFFFFFFF7F;
	// ori r10,r10,7296
	ctx.r10.u64 = ctx.r10.u64 | 7296;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// lwz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// stw r11,8(r27)
	REX_STORE_U32(ctx.r27.u32 + 8, ctx.r11.u32);
	// stw r27,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r27.u32);
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// stw r30,12(r27)
	REX_STORE_U32(ctx.r27.u32 + 12, ctx.r30.u32);
	// rlwinm r11,r11,0,0,24
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFF80;
	// rlwinm r11,r11,0,24,21
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFFCFF;
	// or r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 | ctx.r11.u64;
	// stw r11,0(r27)
	REX_STORE_U32(ctx.r27.u32 + 0, ctx.r11.u32);
	// b 0x8291940c
	goto loc_8291940C;
loc_82919320:
	// cmplwi cr6,r25,0
	ctx.cr6.Compare<u32>(ctx.r25.u32, 0, ctx.xer);
	// beq cr6,0x8291940c
	if (ctx.cr6.eq) goto loc_8291940C;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x828bb178
	ctx.lr = 0x82919334;
	sub_828BB178(ctx, base);
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x828bb5c8
	ctx.lr = 0x82919340;
	sub_828BB5C8(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x828bb178
	ctx.lr = 0x82919350;
	sub_828BB178(ctx, base);
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// oris r11,r11,256
	ctx.r11.u64 = ctx.r11.u64 | 16777216;
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// lwz r11,8(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// rlwinm. r11,r11,9,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 9) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x829193f8
	if (ctx.cr0.eq) goto loc_829193F8;
	// lwz r3,556(r26)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r26.u32 + 556);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x829193ec
	if (ctx.cr0.eq) goto loc_829193EC;
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82919388
	if (ctx.cr0.eq) goto loc_82919388;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x82919394
	goto loc_82919394;
loc_82919388:
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r11,r11,-4
	ctx.r11.s64 = ctx.r11.s64 + -4;
loc_82919394:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x829193b0
	if (ctx.cr6.eq) goto loc_829193B0;
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r9,12(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// ble cr6,0x829193bc
	if (!ctx.cr6.gt) goto loc_829193BC;
loc_829193B0:
	// li r4,1
	ctx.r4.s64 = 1;
	// bl 0x828de570
	ctx.lr = 0x829193B8;
	sub_828DE570(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
loc_829193BC:
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// addi r9,r10,4
	ctx.r9.s64 = ctx.r10.s64 + 4;
	// addi r8,r10,1
	ctx.r8.s64 = ctx.r10.s64 + 1;
	// rlwinm r10,r9,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r8,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r8.u32);
	// stwx r31,r10,r11
	REX_STORE_U32(ctx.r10.u32 + ctx.r11.u32, ctx.r31.u32);
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// oris r11,r11,128
	ctx.r11.u64 = ctx.r11.u64 | 8388608;
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// lwz r11,12(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 12);
	// sth r11,14(r31)
	REX_STORE_U16(ctx.r31.u32 + 14, ctx.r11.u16);
	// b 0x829193f8
	goto loc_829193F8;
loc_829193EC:
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x828bb4e8
	ctx.lr = 0x829193F8;
	sub_828BB4E8(ctx, base);
loc_829193F8:
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x82918058
	ctx.lr = 0x8291940C;
	sub_82918058(ctx, base);
loc_8291940C:
	// lwz r10,604(r26)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r26.u32 + 604);
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq 0x82919434
	if (ctx.cr0.eq) goto loc_82919434;
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// rlwinm. r11,r11,9,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 9) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82919434
	if (ctx.cr0.eq) goto loc_82919434;
	// lhz r11,14(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 14);
	// add r11,r11,r29
	ctx.r11.u64 = ctx.r11.u64 + ctx.r29.u64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// stwx r30,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r30.u32);
loc_82919434:
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// b 0x82919440
	goto loc_82919440;
loc_8291943C:
	// li r3,4
	ctx.r3.s64 = 4;
loc_82919440:
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f30,-80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// lfd f31,-72(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -72);
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8293F5C0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r4,928
	ctx.r10.s64 = ctx.r4.s64 + 928;
loc_8293F5D4:
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8293f5f0
	if (ctx.cr6.eq) goto loc_8293F5F0;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// blt cr6,0x8293f5d4
	if (ctx.cr6.lt) goto loc_8293F5D4;
loc_8293F5F0:
	// lwz r10,8(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r9,12(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// stw r10,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r10.u32);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// stw r9,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r9.u32);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r9,16(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// lwz r10,20(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// stw r9,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r9.u32);
	// stw r10,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r10.u32);
	// lwz r3,-4(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + -4);
	// bl 0x82950208
	ctx.lr = 0x8293F624;
	sub_82950208(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82946760) {
	REX_FUNC_PROLOGUE();
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// addi r11,r11,-3
	ctx.r11.s64 = ctx.r11.s64 + -3;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82946C18) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x82946C20;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// lwz r3,0(r26)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// lwz r11,1112(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 1112);
	// rlwinm. r11,r11,22,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 22) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x82946c84
	if (!ctx.cr0.eq) goto loc_82946C84;
	// lwz r11,4(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 4);
	// lwz r10,136(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 136);
	// b 0x82946c74
	goto loc_82946C74;
loc_82946C44:
	// lwz r11,28(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 28);
	// b 0x82946c64
	goto loc_82946C64;
loc_82946C4C:
	// lwz r9,228(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 228);
	// clrlwi. r8,r9,31
	ctx.r8.u64 = ctx.r9.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// beq 0x82946c60
	if (ctx.cr0.eq) goto loc_82946C60;
	// ori r9,r9,32
	ctx.r9.u64 = ctx.r9.u64 | 32;
	// stw r9,228(r11)
	REX_STORE_U32(ctx.r11.u32 + 228, ctx.r9.u32);
loc_82946C60:
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
loc_82946C64:
	// lwz r9,8(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmplwi r9,0
	ctx.cr0.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne 0x82946c4c
	if (!ctx.cr0.eq) goto loc_82946C4C;
	// lwz r10,8(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
loc_82946C74:
	// lwz r11,8(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne 0x82946c44
	if (!ctx.cr0.eq) goto loc_82946C44;
	// b 0x82946f4c
	goto loc_82946F4C;
loc_82946C84:
	// lwz r11,352(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 352);
	// addi r31,r11,1
	ctx.r31.s64 = ctx.r11.s64 + 1;
	// rlwinm r4,r31,2,0,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x8290c7b8
	ctx.lr = 0x82946C94;
	sub_8290C7B8(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// ble cr6,0x82946cc0
	if (!ctx.cr6.gt) goto loc_82946CC0;
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
loc_82946CA8:
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmpw cr6,r11,r31
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r31.s32, ctx.xer);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// blt cr6,0x82946ca8
	if (ctx.cr6.lt) goto loc_82946CA8;
loc_82946CC0:
	// lwz r11,4(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 4);
	// lwz r27,136(r11)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r11.u32 + 136);
	// b 0x82946e94
	goto loc_82946E94;
loc_82946CCC:
	// lwz r31,28(r27)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r27.u32 + 28);
	// b 0x82946e84
	goto loc_82946E84;
loc_82946CD4:
	// lwz r11,228(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 228);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82946e80
	if (ctx.cr0.eq) goto loc_82946E80;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,44(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82946CF4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x82946d78
	if (ctx.cr0.eq) goto loc_82946D78;
	// lwz r11,224(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 224);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// bl 0x829631b0
	ctx.lr = 0x82946D0C;
	sub_829631B0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82963210
	ctx.lr = 0x82946D1C;
	sub_82963210(ctx, base);
	// lwz r11,228(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 228);
	// li r30,1
	ctx.r30.s64 = 1;
	// ori r11,r11,32
	ctx.r11.u64 = ctx.r11.u64 | 32;
	// stw r11,228(r31)
	REX_STORE_U32(ctx.r31.u32 + 228, ctx.r11.u32);
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// blt cr6,0x82946e04
	if (ctx.cr6.lt) goto loc_82946E04;
	// addi r29,r31,236
	ctx.r29.s64 = ctx.r31.s64 + 236;
loc_82946D3C:
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// lwz r11,224(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 224);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// bl 0x829631b0
	ctx.lr = 0x82946D50;
	sub_829631B0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82963210
	ctx.lr = 0x82946D60;
	sub_82963210(ctx, base);
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// cmpw cr6,r30,r11
	ctx.cr6.Compare<i32>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
	// ble cr6,0x82946d3c
	if (!ctx.cr6.gt) goto loc_82946D3C;
	// b 0x82946e04
	goto loc_82946E04;
loc_82946D78:
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// cmpwi cr6,r11,50
	ctx.cr6.Compare<i32>(ctx.r11.s32, 50, ctx.xer);
	// bne cr6,0x82946da8
	if (!ctx.cr6.eq) goto loc_82946DA8;
	// lwz r11,224(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 224);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// bl 0x829631b0
	ctx.lr = 0x82946D94;
	sub_829631B0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82963210
	ctx.lr = 0x82946DA4;
	sub_82963210(ctx, base);
	// b 0x82946e04
	goto loc_82946E04;
loc_82946DA8:
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// li r29,1
	ctx.r29.s64 = 1;
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// blt cr6,0x82946e04
	if (ctx.cr6.lt) goto loc_82946E04;
	// addi r30,r31,236
	ctx.r30.s64 = ctx.r31.s64 + 236;
loc_82946DBC:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r10,948(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 948);
	// lwz r9,948(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 948);
	// cmplw cr6,r9,r10
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x82946df0
	if (ctx.cr6.eq) goto loc_82946DF0;
	// lwz r11,224(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 224);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// bl 0x829631b0
	ctx.lr = 0x82946DE0;
	sub_829631B0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82963210
	ctx.lr = 0x82946DF0;
	sub_82963210(ctx, base);
loc_82946DF0:
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// cmpw cr6,r29,r11
	ctx.cr6.Compare<i32>(ctx.r29.s32, ctx.r11.s32, ctx.xer);
	// ble cr6,0x82946dbc
	if (!ctx.cr6.gt) goto loc_82946DBC;
loc_82946E04:
	// lwz r11,228(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 228);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// rlwinm. r11,r11,23,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 23) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82946e2c
	if (ctx.cr0.eq) goto loc_82946E2C;
	// lwz r30,224(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 224);
	// bl 0x8292fe60
	ctx.lr = 0x82946E1C;
	sub_8292FE60(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r3,r30,1
	ctx.r3.s64 = ctx.r30.s64 + 1;
	// lwz r29,224(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 224);
	// b 0x82946e48
	goto loc_82946E48;
loc_82946E2C:
	// bl 0x8293b860
	ctx.lr = 0x82946E30;
	sub_8293B860(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82946e80
	if (ctx.cr0.eq) goto loc_82946E80;
	// lwz r10,236(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 236);
	// lwz r11,224(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 224);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// lwz r29,224(r10)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r10.u32 + 224);
loc_82946E48:
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x829631b0
	ctx.lr = 0x82946E50;
	sub_829631B0(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r3,r29,1
	ctx.r3.s64 = ctx.r29.s64 + 1;
	// bl 0x829631b0
	ctx.lr = 0x82946E60;
	sub_829631B0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// cmpw cr6,r30,r3
	ctx.cr6.Compare<i32>(ctx.r30.s32, ctx.r3.s32, ctx.xer);
	// blt cr6,0x82946e74
	if (ctx.cr6.lt) goto loc_82946E74;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bge cr6,0x82946e78
	if (!ctx.cr6.lt) goto loc_82946E78;
loc_82946E74:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
loc_82946E78:
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// bl 0x82963210
	ctx.lr = 0x82946E80;
	sub_82963210(ctx, base);
loc_82946E80:
	// lwz r31,8(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
loc_82946E84:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne 0x82946cd4
	if (!ctx.cr0.eq) goto loc_82946CD4;
	// lwz r27,8(r27)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r27.u32 + 8);
loc_82946E94:
	// lwz r11,8(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 8);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne 0x82946ccc
	if (!ctx.cr0.eq) goto loc_82946CCC;
	// lwz r11,4(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 4);
	// li r27,0
	ctx.r27.s64 = 0;
	// li r29,0
	ctx.r29.s64 = 0;
	// lwz r30,136(r11)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + 136);
	// b 0x82946f10
	goto loc_82946F10;
loc_82946EB4:
	// lwz r31,28(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
	// b 0x82946f00
	goto loc_82946F00;
loc_82946EBC:
	// lwz r11,228(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 228);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82946efc
	if (ctx.cr0.eq) goto loc_82946EFC;
	// lwz r11,224(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 224);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// bl 0x829631b0
	ctx.lr = 0x82946ED8;
	sub_829631B0(ctx, base);
	// lwz r11,228(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 228);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x82946ef0
	if (!ctx.cr0.eq) goto loc_82946EF0;
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// ori r11,r11,32
	ctx.r11.u64 = ctx.r11.u64 | 32;
	// b 0x82946ef4
	goto loc_82946EF4;
loc_82946EF0:
	// rlwinm r11,r11,0,27,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFFFDF;
loc_82946EF4:
	// stw r11,228(r31)
	REX_STORE_U32(ctx.r31.u32 + 228, ctx.r11.u32);
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
loc_82946EFC:
	// lwz r31,8(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
loc_82946F00:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne 0x82946ebc
	if (!ctx.cr0.eq) goto loc_82946EBC;
	// lwz r30,8(r30)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
loc_82946F10:
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne 0x82946eb4
	if (!ctx.cr0.eq) goto loc_82946EB4;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// lwz r3,0(r26)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// addi r4,r11,-1100
	ctx.r4.s64 = ctx.r11.s64 + -1100;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// bl 0x82553fb8
	ctx.lr = 0x82946F34;
	sub_82553FB8(ctx, base);
	// lwz r11,0(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// lwz r3,420(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 420);
	// lwz r11,412(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 412);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82946F4C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_82946F4C:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82965DB8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x82965DC0;
	__savegprlr_25(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r28,r6
	ctx.r28.u64 = ctx.r6.u64;
	// addi r30,r31,28
	ctx.r30.s64 = ctx.r31.s64 + 28;
	// li r6,1
	ctx.r6.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// mr r27,r8
	ctx.r27.u64 = ctx.r8.u64;
	// stw r4,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r4.u32);
	// mr r29,r9
	ctx.r29.u64 = ctx.r9.u64;
	// stw r7,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r7.u32);
	// mr r26,r10
	ctx.r26.u64 = ctx.r10.u64;
	// bl 0x82965c80
	ctx.lr = 0x82965DF0;
	sub_82965C80(ctx, base);
	// mr. r25,r3
	ctx.r25.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r25.s32, 0, ctx.xer);
	// bge 0x82965e2c
	if (!ctx.cr0.lt) goto loc_82965E2C;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// stw r11,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r11.u32);
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// stw r11,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r11.u32);
	// stw r11,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r11.u32);
	// stw r11,12(r30)
	REX_STORE_U32(ctx.r30.u32 + 12, ctx.r11.u32);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// stw r11,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// stw r11,1080(r31)
	REX_STORE_U32(ctx.r31.u32 + 1080, ctx.r11.u32);
	// b 0x82965e70
	goto loc_82965E70;
loc_82965E2C:
	// mr r7,r26
	ctx.r7.u64 = ctx.r26.u64;
	// stw r28,1080(r31)
	REX_STORE_U32(ctx.r31.u32 + 1080, ctx.r28.u32);
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// addi r3,r31,8
	ctx.r3.s64 = ctx.r31.s64 + 8;
	// bl 0x82966700
	ctx.lr = 0x82965E48;
	sub_82966700(ctx, base);
	// addi r10,r31,56
	ctx.r10.s64 = ctx.r31.s64 + 56;
	// li r9,64
	ctx.r9.s64 = 64;
	// li r11,0
	ctx.r11.s64 = 0;
loc_82965E54:
	// addi r8,r10,8
	ctx.r8.s64 = ctx.r10.s64 + 8;
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// addic. r9,r9,-1
	ctx.xer.ca = ctx.r9.u32 > 0;
	ctx.r9.s64 = ctx.r9.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// addi r10,r10,16
	ctx.r10.s64 = ctx.r10.s64 + 16;
	// stw r11,-4(r8)
	REX_STORE_U32(ctx.r8.u32 + -4, ctx.r11.u32);
	// std r11,0(r8)
	REX_STORE_U64(ctx.r8.u32 + 0, ctx.r11.u64);
	// bne 0x82965e54
	if (!ctx.cr0.eq) goto loc_82965E54;
loc_82965E70:
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8296ACC0) {
	REX_FUNC_PROLOGUE();
	// li r11,6
	ctx.r11.s64 = 6;
	// li r10,3750
	ctx.r10.s64 = 3750;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// stb r11,0(r4)
	REX_STORE_U8(ctx.r4.u32 + 0, ctx.r11.u8);
	// sth r10,2(r4)
	REX_STORE_U16(ctx.r4.u32 + 2, ctx.r10.u16);
	// stb r9,4(r4)
	REX_STORE_U8(ctx.r4.u32 + 4, ctx.r9.u8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8296E078) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x8296f5c0
	ctx.lr = 0x8296E098;
	sub_8296F5C0(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x8296e0ac
	if (ctx.cr6.lt) goto loc_8296E0AC;
	// lwz r4,88(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r3,16(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// bl 0x82b5ec0c
	ctx.lr = 0x8296E0AC;
	__imp__XAudioSubmitRenderDriverFrame(ctx, base);
loc_8296E0AC:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8296FA88) {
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
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,52(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 52);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8296FABC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lbz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 80);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// blt cr6,0x8296faf4
	if (ctx.cr6.lt) goto loc_8296FAF4;
	// beq cr6,0x8296fad8
	if (ctx.cr6.eq) goto loc_8296FAD8;
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x8296faf8
	goto loc_8296FAF8;
loc_8296FAD8:
	// lbz r11,76(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 76);
	// lwz r10,64(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 64);
	// rotlwi r9,r11,1
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 1);
	// add r8,r11,r9
	ctx.r8.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r8,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// b 0x8296faf8
	goto loc_8296FAF8;
loc_8296FAF4:
	// addi r3,r30,40
	ctx.r3.s64 = ctx.r30.s64 + 40;
loc_8296FAF8:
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

DEFINE_REX_FUNC(sub_82975548) {
	REX_FUNC_PROLOGUE();
	// addi r3,r3,-16
	ctx.r3.s64 = ctx.r3.s64 + -16;
	// b 0x82975230
	REX_MUSTTAIL return sub_82975230(ctx, base);
}

DEFINE_REX_FUNC(sub_82975670) {
	REX_FUNC_PROLOGUE();
	// mr r10,r4
	ctx.r10.u64 = ctx.r4.u64;
	// addi r8,r3,16
	ctx.r8.s64 = ctx.r3.s64 + 16;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x829756a0
	if (ctx.cr6.eq) goto loc_829756A0;
	// addi r11,r8,32
	ctx.r11.s64 = ctx.r8.s64 + 32;
	// li r9,14
	ctx.r9.s64 = 14;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8297568C:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x8297568c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8297568C;
loc_829756A0:
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// li r3,0
	ctx.r3.s64 = 0;
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lbz r8,153(r8)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r8.u32 + 153);
	// stb r8,0(r5)
	REX_STORE_U8(ctx.r5.u32 + 0, ctx.r8.u8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829779F0) {
	REX_FUNC_PROLOGUE();
	// addi r3,r3,-16
	ctx.r3.s64 = ctx.r3.s64 + -16;
	// b 0x82977768
	REX_MUSTTAIL return sub_82977768(ctx, base);
}

DEFINE_REX_FUNC(sub_8297A028) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x8297A030;
	__savegprlr_26(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r7
	ctx.r31.u64 = ctx.r7.u64;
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
	// dcbt r0,r3
	// extsw r11,r6
	ctx.r11.s64 = ctx.r6.s32;
	// lfs f13,40(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 40);
	ctx.f13.f64 = f64(temp.f32);
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// stfs f13,36(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// fsubs f6,f13,f0
	ctx.f6.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// vspltisw v18,1
	simde_mm_store_si128((simde__m128i*)ctx.v18.u32, simde_mm_set1_epi32(int(0x1)));
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lfd f5,88(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// addi r30,r1,80
	ctx.r30.s64 = ctx.r1.s64 + 80;
	// vor v23,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v23.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// addi r29,r1,80
	ctx.r29.s64 = ctx.r1.s64 + 80;
	// vor v25,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v25.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// lfd f12,-22680(r11)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r11.u32 + -22680);
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// fmul f10,f10,f12
	ctx.f10.f64 = ctx.f10.f64 * ctx.f12.f64;
	// li r28,4
	ctx.r28.s64 = 4;
	// addi r11,r11,-22624
	ctx.r11.s64 = ctx.r11.s64 + -22624;
	// fmul f9,f11,f12
	ctx.f9.f64 = ctx.f11.f64 * ctx.f12.f64;
	// addi r27,r1,88
	ctx.r27.s64 = ctx.r1.s64 + 88;
	// vor v27,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v27.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// li r26,4
	ctx.r26.s64 = 4;
	// vor v28,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v28.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// li r4,0
	ctx.r4.s64 = 0;
	// vor v30,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v30.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vor v22,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v22.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// lvx128 v12,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// frsp f3,f4
	ctx.f3.f64 = f64(f32(ctx.f4.f64));
	// vor v24,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v24.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vor v26,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v26.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vor v6,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// fctidz f8,f10
	ctx.f8.s64 = std::isnan(ctx.f10.f64) ? i64(0x8000000000000000ULL) : (ctx.f10.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f10.f64));
	// vor v29,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v29.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lvlx v13,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// fctidz f7,f9
	ctx.f7.s64 = std::isnan(ctx.f9.f64) ? i64(0x8000000000000000ULL) : (ctx.f9.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f9.f64));
	// vspltw v7,v13,0
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0xFF));
	// lfs f13,8528(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8528);
	ctx.f13.f64 = f64(temp.f32);
	// fdivs f0,f6,f3
	ctx.f0.f64 = f64(f32(ctx.f6.f64 / ctx.f3.f64));
	// fmuls f2,f0,f13
	ctx.f2.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// stfs f2,80(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// vspltw v17,v11,0
	simde_mm_store_si128((simde__m128i*)ctx.v17.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), 0xFF));
	// lvlx v10,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfd f8,0(r7)
	REX_STORE_U64(ctx.r7.u32 + 0, ctx.f8.u64);
	// vspltw v11,v10,0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0xFF));
	// stfd f7,0(r30)
	REX_STORE_U64(ctx.r30.u32 + 0, ctx.f7.u64);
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
	// vadduwm v16,v12,v12
	simde_mm_store_si128((simde__m128i*)ctx.v16.u32, simde_mm_add_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vor v12,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vaddfp v2,v7,v9
	simde_mm_store_ps(ctx.v2.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v9.f32)));
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// stvx v11,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// stvx v13,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsldoi v13,v13,v8,4
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v8.u8), 12));
	// vadduwm v19,v13,v10
	simde_mm_store_si128((simde__m128i*)ctx.v19.u32, simde_mm_add_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// ld r7,80(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// ld r10,88(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
loc_8297A180:
	// li r9,4
	ctx.r9.s64 = 4;
loc_8297A184:
	// rldicl r11,r10,32,32
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u64, 32) & 0xFFFFFFFF;
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
	// rotlwi r11,r11,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// add r10,r7,r10
	ctx.r10.u64 = ctx.r7.u64 + ctx.r10.u64;
	// rlwinm r8,r11,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r3
	ctx.r11.u64 = ctx.r11.u64 + ctx.r3.u64;
	// addi r8,r11,20
	ctx.r8.s64 = ctx.r11.s64 + 20;
	// addi r29,r11,16
	ctx.r29.s64 = ctx.r11.s64 + 16;
	// addi r30,r11,44
	ctx.r30.s64 = ctx.r11.s64 + 44;
	// addi r28,r11,40
	ctx.r28.s64 = ctx.r11.s64 + 40;
	// lvlx v31,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v31.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r27,r11,12
	ctx.r27.s64 = ctx.r11.s64 + 12;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r11,8
	ctx.r8.s64 = ctx.r11.s64 + 8;
	// lvlx v10,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r29,r11,4
	ctx.r29.s64 = ctx.r11.s64 + 4;
	// lvlx v11,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r26,r11,36
	ctx.r26.s64 = ctx.r11.s64 + 36;
	// lvlx v9,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r11,32
	ctx.r30.s64 = ctx.r11.s64 + 32;
	// addi r28,r11,28
	ctx.r28.s64 = ctx.r11.s64 + 28;
	// lvlx v8,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v5,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r11,24
	ctx.r8.s64 = ctx.r11.s64 + 24;
	// vsldoi v0,v0,v11,4
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8), 12));
	// lvlx v3,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vsldoi v11,v30,v10,4
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)ctx.v10.u8), 12));
	// lvlx v7,0,r26
	temp.u32 = ctx.r26.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vsldoi v10,v28,v8,4
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v28.u8), simde_mm_load_si128((simde__m128i*)ctx.v8.u8), 12));
	// lvlx v4,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vsldoi v12,v12,v13,4
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8), 12));
	// lvlx v1,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vsldoi v8,v25,v3,4
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)ctx.v3.u8), 12));
	// lvlx v3,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vsldoi v13,v29,v9,4
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)ctx.v9.u8), 12));
	// vor v30,v11,v11
	simde_mm_store_si128((simde__m128i*)ctx.v30.u8, simde_mm_load_si128((simde__m128i*)ctx.v11.u8));
	// vsldoi v9,v27,v5,4
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v27.u8), simde_mm_load_si128((simde__m128i*)ctx.v5.u8), 12));
	// vor v28,v10,v10
	simde_mm_store_si128((simde__m128i*)ctx.v28.u8, simde_mm_load_si128((simde__m128i*)ctx.v10.u8));
	// vsldoi v5,v26,v4,4
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v26.u8), simde_mm_load_si128((simde__m128i*)ctx.v4.u8), 12));
	// vsldoi v6,v6,v7,4
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)ctx.v7.u8), 12));
	// vor v25,v8,v8
	simde_mm_store_si128((simde__m128i*)ctx.v25.u8, simde_mm_load_si128((simde__m128i*)ctx.v8.u8));
	// vsldoi v4,v24,v1,4
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v24.u8), simde_mm_load_si128((simde__m128i*)ctx.v1.u8), 12));
	// vor v29,v13,v13
	simde_mm_store_si128((simde__m128i*)ctx.v29.u8, simde_mm_load_si128((simde__m128i*)ctx.v13.u8));
	// vsldoi v7,v23,v31,4
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v23.u8), simde_mm_load_si128((simde__m128i*)ctx.v31.u8), 12));
	// vor v27,v9,v9
	simde_mm_store_si128((simde__m128i*)ctx.v27.u8, simde_mm_load_si128((simde__m128i*)ctx.v9.u8));
	// vsldoi v3,v22,v3,4
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v22.u8), simde_mm_load_si128((simde__m128i*)ctx.v3.u8), 12));
	// vor v26,v5,v5
	simde_mm_store_si128((simde__m128i*)ctx.v26.u8, simde_mm_load_si128((simde__m128i*)ctx.v5.u8));
	// vor v24,v4,v4
	simde_mm_store_si128((simde__m128i*)ctx.v24.u8, simde_mm_load_si128((simde__m128i*)ctx.v4.u8));
	// vor v23,v7,v7
	simde_mm_store_si128((simde__m128i*)ctx.v23.u8, simde_mm_load_si128((simde__m128i*)ctx.v7.u8));
	// vor v22,v3,v3
	simde_mm_store_si128((simde__m128i*)ctx.v22.u8, simde_mm_load_si128((simde__m128i*)ctx.v3.u8));
	// bne cr6,0x8297a184
	if (!ctx.cr6.eq) goto loc_8297A184;
	// vsrw v1,v19,v18
	ctx.v1.u32[0] = ctx.v19.u32[0] >> (ctx.v18.u8[0] & 0x1F);
	ctx.v1.u32[1] = ctx.v19.u32[1] >> (ctx.v18.u8[4] & 0x1F);
	ctx.v1.u32[2] = ctx.v19.u32[2] >> (ctx.v18.u8[8] & 0x1F);
	ctx.v1.u32[3] = ctx.v19.u32[3] >> (ctx.v18.u8[12] & 0x1F);
	// vsubfp v21,v13,v11
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v21.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vsubfp v31,v0,v12
	simde_mm_store_ps(ctx.v31.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32)));
	// rldicl r11,r10,32,32
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u64, 32) & 0xFFFFFFFF;
	// vsubfp v5,v5,v9
	simde_mm_store_ps(ctx.v5.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v9.f32)));
	// addi r8,r5,5120
	ctx.r8.s64 = ctx.r5.s64 + 5120;
	// vsubfp v20,v6,v10
	simde_mm_store_ps(ctx.v20.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v10.f32)));
	// rotlwi r11,r11,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// vcfux v13,v1,31
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(rex::ppc::simd::Convert<f32, u32>(simde_mm_load_si128((simde__m128i*)ctx.v1.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x30000000)))));
	// addi r30,r5,4096
	ctx.r30.s64 = ctx.r5.s64 + 4096;
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r29,r5,3072
	ctx.r29.s64 = ctx.r5.s64 + 3072;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// addi r9,r5,2048
	ctx.r9.s64 = ctx.r5.s64 + 2048;
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// clrldi r10,r10,32
	ctx.r10.u64 = ctx.r10.u64 & 0xFFFFFFFF;
	// add r3,r11,r3
	ctx.r3.u64 = ctx.r11.u64 + ctx.r3.u64;
	// xor r4,r4,r3
	ctx.r4.u64 = ctx.r4.u64 ^ ctx.r3.u64;
	// rlwinm r11,r4,0,0,24
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0xFFFFFF80;
	// vmulfp128 v1,v31,v13
	simde_mm_store_ps(ctx.v1.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v31.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v31,v21,v13
	simde_mm_store_ps(ctx.v31.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v21.f32), simde_mm_load_ps(ctx.v13.f32)));
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// vmulfp128 v5,v5,v13
	simde_mm_store_ps(ctx.v5.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v10,v20,v13,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v20.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v10.f32)));
	// vaddfp v1,v1,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v1.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vaddfp v11,v31,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v31.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vaddfp v9,v5,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vmulfp128 v31,v10,v2
	simde_mm_store_ps(ctx.v31.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v2.f32)));
	// vsubfp v10,v3,v7
	simde_mm_store_ps(ctx.v10.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v7.f32)));
	// vmulfp128 v5,v1,v2
	simde_mm_store_ps(ctx.v5.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v1.f32), simde_mm_load_ps(ctx.v2.f32)));
	// vmulfp128 v1,v11,v2
	simde_mm_store_ps(ctx.v1.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v2.f32)));
	// vsubfp v11,v4,v8
	simde_mm_store_ps(ctx.v11.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v8.f32)));
	// vmulfp128 v21,v9,v2
	simde_mm_store_ps(ctx.v21.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v2.f32)));
	// stvx v31,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v5,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r5,1024
	ctx.r8.s64 = ctx.r5.s64 + 1024;
	// stvx v1,r0,r30
	ea = (ctx.r30.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v11,v11,v13
	simde_mm_store_ps(ctx.v11.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v13,v10,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v21,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v21.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vaddfp v11,v11,v8
	simde_mm_store_ps(ctx.v11.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32)));
	// vaddfp v13,v13,v7
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32)));
	// vmulfp128 v20,v11,v2
	simde_mm_store_ps(ctx.v20.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v2.f32)));
	// vmulfp128 v15,v13,v2
	simde_mm_store_ps(ctx.v15.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v2.f32)));
	// stvx v20,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v20.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v15,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v15.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// beq cr6,0x8297a320
	if (ctx.cr6.eq) goto loc_8297A320;
	// li r9,128
	ctx.r9.s64 = 128;
	// dcbt r9,r3
loc_8297A320:
	// addi r6,r6,-4
	ctx.r6.s64 = ctx.r6.s64 + -4;
	// vaddfp v2,v2,v17
	simde_mm_store_ps(ctx.v2.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v2.f32), simde_mm_load_ps(ctx.v17.f32)));
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// vadduwm v19,v19,v16
	simde_mm_store_si128((simde__m128i*)ctx.v19.u32, simde_mm_add_epi32(simde_mm_load_si128((simde__m128i*)ctx.v19.u32), simde_mm_load_si128((simde__m128i*)ctx.v16.u32)));
	// addi r5,r5,16
	ctx.r5.s64 = ctx.r5.s64 + 16;
	// cmpwi cr6,r6,0
	ctx.cr6.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// bgt cr6,0x8297a180
	if (ctx.cr6.gt) goto loc_8297A180;
	// lbz r8,13(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 13);
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rotlwi r6,r8,2
	ctx.r6.u64 = __builtin_rotateleft32(ctx.r8.u32, 2);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// subf r7,r9,r3
	ctx.r7.u64 = ctx.r3.u64 - ctx.r9.u64;
	// twllei r6,0
	if (ctx.r6.s32 == 0 || ctx.r6.u32 < 0u) ppc_trap(ctx, base, 0);
	// divwu r9,r7,r6
	ctx.r9.u64 = static_cast<u32>(ctx.r6.u32 ? ctx.r7.u32 / ctx.r6.u32 : 0);
	// cmplw cr6,r9,r11
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r11.u32, ctx.xer);
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
	// blt cr6,0x8297a368
	if (ctx.cr6.lt) goto loc_8297A368;
	// mr r8,r11
	ctx.r8.u64 = ctx.r11.u64;
loc_8297A368:
	// lwz r9,20(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// subf r5,r9,r5
	ctx.r5.u64 = ctx.r5.u64 - ctx.r9.u64;
	// stw r8,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r8.u32);
	// rlwinm r9,r5,30,2,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 30) & 0x3FFFFFFF;
	// cmplw cr6,r9,r11
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x8297a388
	if (!ctx.cr6.lt) goto loc_8297A388;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
loc_8297A388:
	// mr r3,r10
	ctx.r3.u64 = ctx.r10.u64;
	// stw r11,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r11.u32);
	// bl 0x82a05e00
	ctx.lr = 0x8297A394;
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

DEFINE_REX_FUNC(sub_829AD820) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// extsh r11,r4
	ctx.r11.s64 = ctx.r4.s16;
	// cmpwi cr6,r11,255
	ctx.cr6.Compare<i32>(ctx.r11.s32, 255, ctx.xer);
	// blt cr6,0x829ad830
	if (ctx.cr6.lt) goto loc_829AD830;
	// li r4,255
	ctx.r4.s64 = 255;
loc_829AD830:
	// lbz r11,20(r6)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r6.u32 + 20);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x829ad87c
	if (!ctx.cr6.eq) goto loc_829AD87C;
	// li r11,0
	ctx.r11.s64 = 0;
	// sth r11,16(r6)
	REX_STORE_U16(ctx.r6.u32 + 16, ctx.r11.u16);
	// lbz r11,21(r6)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r6.u32 + 21);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x829ad8e4
	if (!ctx.cr6.eq) goto loc_829AD8E4;
	// extsh r11,r4
	ctx.r11.s64 = ctx.r4.s16;
	// std r11,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r11.u64);
	// lfd f0,-16(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f0,f0
	ctx.f0.f64 = f64(ctx.f0.s64);
	// frsp f0,f0
	ctx.f0.f64 = f64(f32(ctx.f0.f64));
	// fcmpu cr6,f1,f0
	ctx.cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// blt cr6,0x829ad8e4
	if (ctx.cr6.lt) goto loc_829AD8E4;
	// bso cr6,0x829ad8e4
	if (ctx.cr6.so) goto loc_829AD8E4;
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r11,21(r6)
	REX_STORE_U8(ctx.r6.u32 + 21, ctx.r11.u8);
	// b 0x829ad8e4
	goto loc_829AD8E4;
loc_829AD87C:
	// clrlwi r11,r5,16
	ctx.r11.u64 = ctx.r5.u32 & 0xFFFF;
	// lfs f13,8(r6)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 8);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r11.u64);
	// lhz r11,16(r6)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r6.u32 + 16);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// extsh r11,r11
	ctx.r11.s64 = ctx.r11.s16;
	// sth r11,16(r6)
	REX_STORE_U16(ctx.r6.u32 + 16, ctx.r11.u16);
	// lfd f0,-16(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f0,f0
	ctx.f0.f64 = f64(ctx.f0.s64);
	// frsp f12,f0
	ctx.f12.f64 = f64(f32(ctx.f0.f64));
	// lfs f0,8484(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 8484);
	ctx.f0.f64 = f64(temp.f32);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// fmadds f0,f13,f12,f0
	ctx.f0.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f12.f64, ctx.f0.f64)));
	// fctidz f0,f0
	ctx.f0.s64 = std::isnan(ctx.f0.f64) ? i64(0x8000000000000000ULL) : (ctx.f0.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f0.f64));
	// stfd f0,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.f0.u64);
	// lha r11,-10(r1)
	ctx.r11.s64 = i16(REX_STACK_LOAD_U16(ctx.r1.u32 + -10));
	// cmpw cr6,r10,r11
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
	// ble cr6,0x829ad8e4
	if (!ctx.cr6.gt) goto loc_829AD8E4;
	// extsh r11,r10
	ctx.r11.s64 = ctx.r10.s16;
	// li r10,0
	ctx.r10.s64 = 0;
	// cmpwi cr6,r11,32700
	ctx.cr6.Compare<i32>(ctx.r11.s32, 32700, ctx.xer);
	// stb r10,21(r6)
	REX_STORE_U8(ctx.r6.u32 + 21, ctx.r10.u8);
	// ble cr6,0x829ad8e4
	if (!ctx.cr6.gt) goto loc_829AD8E4;
	// li r11,32700
	ctx.r11.s64 = 32700;
	// sth r11,16(r6)
	REX_STORE_U16(ctx.r6.u32 + 16, ctx.r11.u16);
loc_829AD8E4:
	// lbz r11,21(r6)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r6.u32 + 21);
	// extsb r3,r11
	ctx.r3.s64 = ctx.r11.s8;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829B29F0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dd0
	ctx.lr = 0x829B29F8;
	__savegprlr_18(ctx, base);
	// stwu r1,-208(r1)
	ea = -208 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r7
	ctx.r30.u64 = ctx.r7.u64;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// mr r4,r5
	ctx.r4.u64 = ctx.r5.u64;
	// mr r29,r6
	ctx.r29.u64 = ctx.r6.u64;
	// lwz r10,624(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 624);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// lwz r11,60(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r11,624(r31)
	REX_STORE_U32(ctx.r31.u32 + 624, ctx.r11.u32);
	// bl 0x829b2130
	ctx.lr = 0x829B2A2C;
	sub_829B2130(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x829b2a3c
	if (!ctx.cr0.eq) goto loc_829B2A3C;
loc_829B2A34:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x829b2d48
	goto loc_829B2D48;
loc_829B2A3C:
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r9,620(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 620);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// stw r10,620(r31)
	REX_STORE_U32(ctx.r31.u32 + 620, ctx.r10.u32);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r11,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r11.u32);
	// bl 0x829b2268
	ctx.lr = 0x829B2A64;
	sub_829B2268(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq 0x829b2a34
	if (ctx.cr0.eq) goto loc_829B2A34;
	// lwz r22,92(r31)
	ctx.r22.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// li r18,0
	ctx.r18.s64 = 0;
	// li r24,1
	ctx.r24.s64 = 1;
	// addi r19,r22,-1
	ctx.r19.s64 = ctx.r22.s64 + -1;
	// mr r20,r18
	ctx.r20.u64 = ctx.r18.u64;
	// mr r26,r18
	ctx.r26.u64 = ctx.r18.u64;
	// stw r18,88(r31)
	REX_STORE_U32(ctx.r31.u32 + 88, ctx.r18.u32);
	// cmpwi r22,0
	ctx.cr0.Compare<i32>(ctx.r22.s32, 0, ctx.xer);
	// lis r21,-32009
	ctx.r21.s64 = -2097741824;
	// stw r19,92(r31)
	REX_STORE_U32(ctx.r31.u32 + 92, ctx.r19.u32);
	// ble 0x829b2bc8
	if (!ctx.cr0.gt) goto loc_829B2BC8;
	// addi r23,r31,100
	ctx.r23.s64 = ctx.r31.s64 + 100;
loc_829B2A9C:
	// lwz r10,8(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
	// lwz r9,88(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 88);
	// lwz r11,84(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// cmpw cr6,r10,r11
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x829b2b0c
	if (ctx.cr6.lt) goto loc_829B2B0C;
	// addi r9,r10,32
	ctx.r9.s64 = ctx.r10.s64 + 32;
	// lwz r10,-14068(r21)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r21.u32 + -14068);
	// li r7,2
	ctx.r7.s64 = 2;
	// lwz r4,80(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// mulli r6,r11,72
	ctx.r6.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(72));
	// lwz r3,76(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 76);
	// mulli r5,r9,72
	ctx.r5.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(72));
	// bl 0x829b8ae8
	ctx.lr = 0x829B2AD4;
	sub_829B8AE8(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x829b2bc8
	if (ctx.cr0.eq) goto loc_829B2BC8;
	// lwz r11,84(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// li r5,0
	ctx.r5.s64 = 0;
	// stw r3,80(r31)
	REX_STORE_U32(ctx.r31.u32 + 80, ctx.r3.u32);
	// li r4,2304
	ctx.r4.s64 = 2304;
	// mulli r11,r11,72
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(72));
	// add r3,r11,r3
	ctx.r3.u64 = ctx.r11.u64 + ctx.r3.u64;
	// bl 0x829b0320
	ctx.lr = 0x829B2AF8;
	sub_829B0320(ctx, base);
	// lwz r11,8(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
	// lwz r10,88(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 88);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r11,r11,32
	ctx.r11.s64 = ctx.r11.s64 + 32;
	// stw r11,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
loc_829B2B0C:
	// lwz r30,-4(r23)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r23.u32 + -4);
	// cmpw cr6,r26,r19
	ctx.cr6.Compare<i32>(ctx.r26.s32, ctx.r19.s32, ctx.xer);
	// bge cr6,0x829b2b20
	if (!ctx.cr6.lt) goto loc_829B2B20;
	// lwz r29,0(r23)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r23.u32 + 0);
	// b 0x829b2b24
	goto loc_829B2B24;
loc_829B2B20:
	// mr r29,r18
	ctx.r29.u64 = ctx.r18.u64;
loc_829B2B24:
	// lbz r11,7(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 7);
	// subf. r25,r24,r11
	ctx.r25.u64 = ctx.r11.u64 - ctx.r24.u64;
	ctx.cr0.Compare<i32>(ctx.r25.s32, 0, ctx.xer);
	// ble 0x829b2b40
	if (!ctx.cr0.gt) goto loc_829B2B40;
	// mr r5,r25
	ctx.r5.u64 = ctx.r25.u64;
	// mr r4,r24
	ctx.r4.u64 = ctx.r24.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829b2630
	ctx.lr = 0x829B2B40;
	sub_829B2630(ctx, base);
loc_829B2B40:
	// lbz r11,7(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 7);
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// lbz r10,6(r30)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r30.u32 + 6);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r27,r11,-1
	ctx.r27.s64 = ctx.r11.s64 + -1;
	// beq cr6,0x829b2b88
	if (ctx.cr6.eq) goto loc_829B2B88;
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// clrlwi r5,r11,20
	ctx.r5.u64 = ctx.r11.u32 & 0xFFF;
	// lwz r11,-14068(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + -14068);
	// clrlwi r4,r10,20
	ctx.r4.u64 = ctx.r10.u32 & 0xFFF;
	// lwz r3,68(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
	// bl 0x829b62f8
	ctx.lr = 0x829B2B74;
	sub_829B62F8(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x829b2b88
	if (!ctx.cr0.eq) goto loc_829B2B88;
	// lwz r11,644(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 644);
	// cmpw cr6,r27,r11
	ctx.cr6.Compare<i32>(ctx.r27.s32, ctx.r11.s32, ctx.xer);
	// bgt cr6,0x829b2b94
	if (ctx.cr6.gt) goto loc_829B2B94;
loc_829B2B88:
	// lwz r11,644(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 644);
	// cmpw cr6,r11,r27
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r27.s32, ctx.xer);
	// bne cr6,0x829b2bac
	if (!ctx.cr6.eq) goto loc_829B2BAC;
loc_829B2B94:
	// subf r11,r20,r26
	ctx.r11.u64 = ctx.r26.u64 - ctx.r20.u64;
	// mr r4,r20
	ctx.r4.u64 = ctx.r20.u64;
	// addi r5,r11,1
	ctx.r5.s64 = ctx.r11.s64 + 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829b2750
	ctx.lr = 0x829B2BA8;
	sub_829B2750(ctx, base);
	// addi r20,r26,1
	ctx.r20.s64 = ctx.r26.s64 + 1;
loc_829B2BAC:
	// lbz r11,6(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 6);
	// addi r26,r26,1
	ctx.r26.s64 = ctx.r26.s64 + 1;
	// addi r23,r23,4
	ctx.r23.s64 = ctx.r23.s64 + 4;
	// add r11,r11,r25
	ctx.r11.u64 = ctx.r11.u64 + ctx.r25.u64;
	// cmpw cr6,r26,r22
	ctx.cr6.Compare<i32>(ctx.r26.s32, ctx.r22.s32, ctx.xer);
	// add r24,r11,r24
	ctx.r24.u64 = ctx.r11.u64 + ctx.r24.u64;
	// blt cr6,0x829b2a9c
	if (ctx.cr6.lt) goto loc_829B2A9C;
loc_829B2BC8:
	// lwz r8,88(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 88);
	// cmpwi r8,0
	ctx.cr0.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// beq 0x829b2a34
	if (ctx.cr0.eq) goto loc_829B2A34;
	// lwz r11,16(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
	// lwz r9,12(r28)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32 + 12);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
	// cmpw cr6,r11,r9
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
	// ble cr6,0x829b2c48
	if (!ctx.cr6.gt) goto loc_829B2C48;
	// lwz r11,-14068(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + -14068);
	// li r7,2
	ctx.r7.s64 = 2;
	// lwz r10,8(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
	// mulli r6,r9,72
	ctx.r6.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(72));
	// lwz r4,36(r28)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32 + 36);
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// add r11,r10,r8
	ctx.r11.u64 = ctx.r10.u64 + ctx.r8.u64;
	// addi r11,r11,32
	ctx.r11.s64 = ctx.r11.s64 + 32;
	// srawi r11,r11,5
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1F) != 0);
	ctx.r11.s64 = ctx.r11.s32 >> 5;
	// addze r11,r11
	temp.s64 = ctx.r11.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r11.u32;
	ctx.r11.s64 = temp.s64;
	// rlwinm r30,r11,5,0,26
	ctx.r30.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 5) & 0xFFFFFFE0;
	// mulli r5,r30,72
	ctx.r5.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(72));
	// bl 0x829b8ae8
	ctx.lr = 0x829B2C1C;
	sub_829B8AE8(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x829b2a34
	if (ctx.cr0.eq) goto loc_829B2A34;
	// lwz r11,12(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 12);
	// li r5,0
	ctx.r5.s64 = 0;
	// stw r3,36(r28)
	REX_STORE_U32(ctx.r28.u32 + 36, ctx.r3.u32);
	// subf r10,r11,r30
	ctx.r10.u64 = ctx.r30.u64 - ctx.r11.u64;
	// mulli r11,r11,72
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(72));
	// mulli r4,r10,72
	ctx.r4.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(72));
	// add r3,r11,r3
	ctx.r3.u64 = ctx.r11.u64 + ctx.r3.u64;
	// bl 0x829b0320
	ctx.lr = 0x829B2C44;
	sub_829B0320(ctx, base);
	// stw r30,12(r28)
	REX_STORE_U32(ctx.r28.u32 + 12, ctx.r30.u32);
loc_829B2C48:
	// lwz r11,88(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 88);
	// addic. r9,r11,-1
	ctx.xer.ca = ctx.r11.u32 > 0;
	ctx.r9.s64 = ctx.r11.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// ble 0x829b2ca8
	if (!ctx.cr0.gt) goto loc_829B2CA8;
	// lwz r11,8(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
	// lwz r10,16(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
	// addi r30,r11,-1
	ctx.r30.s64 = ctx.r11.s64 + -1;
	// addi r11,r10,1
	ctx.r11.s64 = ctx.r10.s64 + 1;
	// cmpw cr6,r30,r11
	ctx.cr6.Compare<i32>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x829b2ca8
	if (ctx.cr6.lt) goto loc_829B2CA8;
	// add r11,r30,r9
	ctx.r11.u64 = ctx.r30.u64 + ctx.r9.u64;
	// mulli r29,r30,72
	ctx.r29.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(72));
	// mulli r27,r11,72
	ctx.r27.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(72));
loc_829B2C78:
	// lwz r11,36(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 36);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// add r5,r29,r11
	ctx.r5.u64 = ctx.r29.u64 + ctx.r11.u64;
	// add r4,r27,r11
	ctx.r4.u64 = ctx.r27.u64 + ctx.r11.u64;
	// bl 0x829b28f0
	ctx.lr = 0x829B2C8C;
	sub_829B28F0(ctx, base);
	// lwz r11,16(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r29,r29,-72
	ctx.r29.s64 = ctx.r29.s64 + -72;
	// addi r27,r27,-72
	ctx.r27.s64 = ctx.r27.s64 + -72;
	// cmpw cr6,r30,r11
	ctx.cr6.Compare<i32>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
	// bge cr6,0x829b2c78
	if (!ctx.cr6.lt) goto loc_829B2C78;
loc_829B2CA8:
	// lwz r11,88(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 88);
	// mr r27,r18
	ctx.r27.u64 = ctx.r18.u64;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x829b2d2c
	if (!ctx.cr6.gt) goto loc_829B2D2C;
	// mr r26,r18
	ctx.r26.u64 = ctx.r18.u64;
	// li r29,-1
	ctx.r29.s64 = -1;
loc_829B2CC0:
	// lwz r11,16(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,80(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// add r11,r27,r11
	ctx.r11.u64 = ctx.r27.u64 + ctx.r11.u64;
	// add r30,r26,r10
	ctx.r30.u64 = ctx.r26.u64 + ctx.r10.u64;
	// lwz r10,36(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 36);
	// mulli r11,r11,72
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(72));
	// add r4,r11,r10
	ctx.r4.u64 = ctx.r11.u64 + ctx.r10.u64;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// bl 0x829b28f0
	ctx.lr = 0x829B2CE8;
	sub_829B28F0(ctx, base);
	// lwz r11,36(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 36);
	// stw r29,44(r30)
	REX_STORE_U32(ctx.r30.u32 + 44, ctx.r29.u32);
	// stw r29,40(r30)
	REX_STORE_U32(ctx.r30.u32 + 40, ctx.r29.u32);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// stw r18,28(r30)
	REX_STORE_U32(ctx.r30.u32 + 28, ctx.r18.u32);
	// beq 0x829b2d04
	if (ctx.cr0.eq) goto loc_829B2D04;
	// sth r18,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r18.u16);
loc_829B2D04:
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// stw r18,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r18.u32);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x829b2d18
	if (ctx.cr0.eq) goto loc_829B2D18;
	// sth r18,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r18.u16);
loc_829B2D18:
	// lwz r11,88(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 88);
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// addi r26,r26,72
	ctx.r26.s64 = ctx.r26.s64 + 72;
	// cmpw cr6,r27,r11
	ctx.cr6.Compare<i32>(ctx.r27.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x829b2cc0
	if (ctx.cr6.lt) goto loc_829B2CC0;
loc_829B2D2C:
	// lwz r10,88(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 88);
	// li r3,1
	ctx.r3.s64 = 1;
	// lwz r11,8(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,8(r28)
	REX_STORE_U32(ctx.r28.u32 + 8, ctx.r11.u32);
	// stw r18,88(r31)
	REX_STORE_U32(ctx.r31.u32 + 88, ctx.r18.u32);
loc_829B2D48:
	// addi r1,r1,208
	ctx.r1.s64 = ctx.r1.s64 + 208;
	// b 0x82a02e20
	__restgprlr_18(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829CCA28) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de0
	ctx.lr = 0x829CCA30;
	__savegprlr_22(ctx, base);
	// stwu r1,-224(r1)
	ea = -224 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r11,1
	ctx.r11.s64 = 1;
	// addi r22,r31,16
	ctx.r22.s64 = ctx.r31.s64 + 16;
	// addi r25,r31,24
	ctx.r25.s64 = ctx.r31.s64 + 24;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// addi r26,r31,20
	ctx.r26.s64 = ctx.r31.s64 + 20;
	// sth r11,2(r31)
	REX_STORE_U16(ctx.r31.u32 + 2, ctx.r11.u16);
	// addi r24,r31,14
	ctx.r24.s64 = ctx.r31.s64 + 14;
	// stw r22,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r22.u32);
	// addi r23,r31,15
	ctx.r23.s64 = ctx.r31.s64 + 15;
	// stw r25,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r25.u32);
	// addi r27,r31,13
	ctx.r27.s64 = ctx.r31.s64 + 13;
	// addi r30,r31,12
	ctx.r30.s64 = ctx.r31.s64 + 12;
	// addi r5,r1,104
	ctx.r5.s64 = ctx.r1.s64 + 104;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// mr r10,r26
	ctx.r10.u64 = ctx.r26.u64;
	// mr r9,r24
	ctx.r9.u64 = ctx.r24.u64;
	// mr r8,r23
	ctx.r8.u64 = ctx.r23.u64;
	// mr r7,r27
	ctx.r7.u64 = ctx.r27.u64;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// bl 0x829cad38
	ctx.lr = 0x829CCA90;
	sub_829CAD38(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bge 0x829ccaa0
	if (!ctx.cr0.lt) goto loc_829CCAA0;
loc_829CCA98:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x829cccdc
	goto loc_829CCCDC;
loc_829CCAA0:
	// lbz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// ble cr6,0x829ccb9c
	if (!ctx.cr6.gt) goto loc_829CCB9C;
	// lwz r11,180(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 180);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x829ccad8
	if (!ctx.cr6.eq) goto loc_829CCAD8;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r4,r11,-21216
	ctx.r4.s64 = ctx.r11.s64 + -21216;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-21248
	ctx.r3.s64 = ctx.r11.s64 + -21248;
	// bl 0x829bdb50
	ctx.lr = 0x829CCAD0;
	sub_829BDB50(ctx, base);
loc_829CCAD0:
	// li r3,-1
	ctx.r3.s64 = -1;
	// b 0x829cccdc
	goto loc_829CCCDC;
loc_829CCAD8:
	// lbz r11,0(r24)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// li r30,0
	ctx.r30.s64 = 0;
	// li r10,8
	ctx.r10.s64 = 8;
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// li r9,96
	ctx.r9.s64 = 96;
	// neg r11,r11
	ctx.r11.s64 = static_cast<i64>(-ctx.r11.u64);
	// li r8,10
	ctx.r8.s64 = 10;
	// sth r30,28(r31)
	REX_STORE_U16(ctx.r31.u32 + 28, ctx.r30.u16);
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// stb r10,0(r27)
	REX_STORE_U8(ctx.r27.u32 + 0, ctx.r10.u8);
	// addi r6,r1,96
	ctx.r6.s64 = ctx.r1.s64 + 96;
	// sth r30,36(r31)
	REX_STORE_U16(ctx.r31.u32 + 36, ctx.r30.u16);
	// addi r5,r1,97
	ctx.r5.s64 = ctx.r1.s64 + 97;
	// stw r9,0(r22)
	REX_STORE_U32(ctx.r22.u32 + 0, ctx.r9.u32);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// sth r30,38(r31)
	REX_STORE_U16(ctx.r31.u32 + 38, ctx.r30.u16);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// sth r8,152(r31)
	REX_STORE_U16(ctx.r31.u32 + 152, ctx.r8.u16);
	// stb r11,0(r23)
	REX_STORE_U8(ctx.r23.u32 + 0, ctx.r11.u8);
	// stw r30,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r30.u32);
	// stw r30,40(r31)
	REX_STORE_U32(ctx.r31.u32 + 40, ctx.r30.u32);
	// stw r30,44(r31)
	REX_STORE_U32(ctx.r31.u32 + 44, ctx.r30.u32);
	// stw r30,48(r31)
	REX_STORE_U32(ctx.r31.u32 + 48, ctx.r30.u32);
	// stw r30,52(r31)
	REX_STORE_U32(ctx.r31.u32 + 52, ctx.r30.u32);
	// stw r30,136(r31)
	REX_STORE_U32(ctx.r31.u32 + 136, ctx.r30.u32);
	// bl 0x829cae78
	ctx.lr = 0x829CCB40;
	sub_829CAE78(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x829cca98
	if (ctx.cr0.lt) goto loc_829CCA98;
	// addi r9,r1,126
	ctx.r9.s64 = ctx.r1.s64 + 126;
	// lwz r6,0(r25)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// addi r8,r1,124
	ctx.r8.s64 = ctx.r1.s64 + 124;
	// lbz r5,96(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 96);
	// addi r7,r1,122
	ctx.r7.s64 = ctx.r1.s64 + 122;
	// lbz r4,97(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 97);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// sth r30,120(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 120, ctx.r30.u16);
	// bl 0x829cc3a8
	ctx.lr = 0x829CCB6C;
	sub_829CC3A8(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x829ccad0
	if (ctx.cr0.lt) goto loc_829CCAD0;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// lwz r10,26172(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 26172);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x829ccc9c
	if (ctx.cr6.eq) goto loc_829CCC9C;
	// lwz r3,180(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 180);
	// addi r4,r1,120
	ctx.r4.s64 = ctx.r1.s64 + 120;
	// rotlwi r11,r10,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r10.u32, 0);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CCB98;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x829ccc9c
	goto loc_829CCC9C;
loc_829CCB9C:
	// addi r6,r1,96
	ctx.r6.s64 = ctx.r1.s64 + 96;
	// addi r5,r1,97
	ctx.r5.s64 = ctx.r1.s64 + 97;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x829cae78
	ctx.lr = 0x829CCBB0;
	sub_829CAE78(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x829cca98
	if (ctx.cr0.lt) goto loc_829CCA98;
	// addi r9,r1,98
	ctx.r9.s64 = ctx.r1.s64 + 98;
	// lwz r6,0(r25)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// addi r8,r1,100
	ctx.r8.s64 = ctx.r1.s64 + 100;
	// lbz r5,96(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 96);
	// addi r7,r1,102
	ctx.r7.s64 = ctx.r1.s64 + 102;
	// lbz r4,97(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 97);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829cc3a8
	ctx.lr = 0x829CCBD8;
	sub_829CC3A8(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x829ccad0
	if (ctx.cr0.lt) goto loc_829CCAD0;
	// lhz r6,98(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 98);
	// lhz r5,100(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 100);
	// lhz r4,102(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 102);
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// bl 0x829cd3d0
	ctx.lr = 0x829CCBF4;
	sub_829CD3D0(ctx, base);
	// addi r30,r31,28
	ctx.r30.s64 = ctx.r31.s64 + 28;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// bl 0x829cae38
	ctx.lr = 0x829CCC08;
	sub_829CAE38(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x829cca98
	if (ctx.cr0.lt) goto loc_829CCA98;
	// addi r6,r1,108
	ctx.r6.s64 = ctx.r1.s64 + 108;
	// addi r5,r1,112
	ctx.r5.s64 = ctx.r1.s64 + 112;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x829caec8
	ctx.lr = 0x829CCC24;
	sub_829CAEC8(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x829cca98
	if (ctx.cr0.lt) goto loc_829CCA98;
	// lha r5,0(r30)
	ctx.r5.s64 = i16(REX_LOAD_U16(ctx.r30.u32 + 0));
	// lwz r4,0(r26)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// bl 0x829cd368
	ctx.lr = 0x829CCC3C;
	sub_829CD368(ctx, base);
	// addi r5,r1,108
	ctx.r5.s64 = ctx.r1.s64 + 108;
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// bl 0x829cd380
	ctx.lr = 0x829CCC4C;
	sub_829CD380(ctx, base);
	// addi r11,r31,52
	ctx.r11.s64 = ctx.r31.s64 + 52;
	// addi r10,r31,48
	ctx.r10.s64 = ctx.r31.s64 + 48;
	// addi r9,r31,44
	ctx.r9.s64 = ctx.r31.s64 + 44;
	// addi r8,r31,40
	ctx.r8.s64 = ctx.r31.s64 + 40;
	// addi r7,r31,38
	ctx.r7.s64 = ctx.r31.s64 + 38;
	// addi r6,r31,36
	ctx.r6.s64 = ctx.r31.s64 + 36;
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// addi r5,r31,32
	ctx.r5.s64 = ctx.r31.s64 + 32;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x829caf50
	ctx.lr = 0x829CCC78;
	sub_829CAF50(ctx, base);
	// addi r8,r31,214
	ctx.r8.s64 = ctx.r31.s64 + 214;
	// addi r7,r31,212
	ctx.r7.s64 = ctx.r31.s64 + 212;
	// addi r6,r31,196
	ctx.r6.s64 = ctx.r31.s64 + 196;
	// addi r5,r31,192
	ctx.r5.s64 = ctx.r31.s64 + 192;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x829cb040
	ctx.lr = 0x829CCC94;
	sub_829CB040(ctx, base);
	// li r30,0
	ctx.r30.s64 = 0;
	// sth r30,152(r31)
	REX_STORE_U16(ctx.r31.u32 + 152, ctx.r30.u16);
loc_829CCC9C:
	// lbz r11,0(r24)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// lbz r10,0(r23)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r23.u32 + 0);
	// lwz r9,0(r22)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r22.u32 + 0);
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// lwz r8,60(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// extsb r10,r10
	ctx.r10.s64 = ctx.r10.s8;
	// lwz r7,64(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 64);
	// lwz r6,68(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 68);
	// lha r3,104(r1)
	ctx.r3.s64 = i16(REX_STACK_LOAD_U16(ctx.r1.u32 + 104));
	// stw r30,140(r31)
	REX_STORE_U32(ctx.r31.u32 + 140, ctx.r30.u32);
	// stw r11,80(r31)
	REX_STORE_U32(ctx.r31.u32 + 80, ctx.r11.u32);
	// stw r10,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r10.u32);
	// stw r9,88(r31)
	REX_STORE_U32(ctx.r31.u32 + 88, ctx.r9.u32);
	// stw r8,92(r31)
	REX_STORE_U32(ctx.r31.u32 + 92, ctx.r8.u32);
	// stw r7,96(r31)
	REX_STORE_U32(ctx.r31.u32 + 96, ctx.r7.u32);
	// stw r6,100(r31)
	REX_STORE_U32(ctx.r31.u32 + 100, ctx.r6.u32);
loc_829CCCDC:
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// b 0x82a02e30
	__restgprlr_22(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829E2ED8) {
	REX_FUNC_PROLOGUE();
	// lwz r4,8296(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 8296);
	// b 0x829e5d60
	REX_MUSTTAIL return sub_829E5D60(ctx, base);
}

DEFINE_REX_FUNC(sub_829E37F0) {
	REX_FUNC_PROLOGUE();
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// addi r4,r11,4216
	ctx.r4.s64 = ctx.r11.s64 + 4216;
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// lwz r10,8284(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8284);
	// lwz r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r5,44(r10)
	REX_STORE_U32(ctx.r10.u32 + 44, ctx.r5.u32);
	// bne cr6,0x829e381c
	if (!ctx.cr6.eq) goto loc_829E381C;
	// lwz r11,80(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 80);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
loc_829E381C:
	// b 0x829e3248
	REX_MUSTTAIL return sub_829E3248(ctx, base);
}

DEFINE_REX_FUNC(sub_829E4CC0) {
	REX_FUNC_PROLOGUE();
	// mulli r11,r4,68
	ctx.r11.s64 = static_cast<i64>(ctx.r4.u64 * static_cast<u64>(68));
	// add r11,r11,r3
	ctx.r11.u64 = ctx.r11.u64 + ctx.r3.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// lwz r10,8084(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8084);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829E5EB8) {
	REX_FUNC_PROLOGUE();
	// rotlwi r11,r3,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r3.u32, 0);
	// cmplw cr6,r4,r11
	ctx.cr6.Compare<u32>(ctx.r4.u32, ctx.r11.u32, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// blt cr6,0x829e5ecc
	if (ctx.cr6.lt) goto loc_829E5ECC;
	// li r11,0
	ctx.r11.s64 = 0;
loc_829E5ECC:
	// rldicr r10,r3,0,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u64, 0) & 0xFFFFFFFF00000000;
	// rldicr r11,r11,32,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u64, 32) & 0xFFFFFFFF00000000;
	// clrldi r9,r4,32
	ctx.r9.u64 = ctx.r4.u64 & 0xFFFFFFFF;
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// or r3,r8,r9
	ctx.r3.u64 = ctx.r8.u64 | ctx.r9.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829E7928) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31910
	ctx.r11.s64 = -2091253760;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r8,r11,6144
	ctx.r8.s64 = ctx.r11.s64 + 6144;
	// li r10,384
	ctx.r10.s64 = 384;
	// mr r11,r8
	ctx.r11.u64 = ctx.r8.u64;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_829E7940:
	// stb r9,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r9.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// bdnz 0x829e7940
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829E7940;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r8,384
	ctx.r11.s64 = ctx.r8.s64 + 384;
loc_829E7954:
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmpwi cr6,r10,256
	ctx.cr6.Compare<i32>(ctx.r10.s32, 256, ctx.xer);
	// stb r9,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r9.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// blt cr6,0x829e7954
	if (ctx.cr6.lt) goto loc_829E7954;
	// li r9,255
	ctx.r9.s64 = 255;
	// li r10,384
	ctx.r10.s64 = 384;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_829E7978:
	// stb r9,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r9.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// bdnz 0x829e7978
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829E7978;
	// lis r10,-31910
	ctx.r10.s64 = -2091253760;
	// addi r11,r8,384
	ctx.r11.s64 = ctx.r8.s64 + 384;
	// stw r11,7168(r10)
	REX_STORE_U32(ctx.r10.u32 + 7168, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829EDC80) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// li r4,576
	ctx.r4.s64 = 576;
	// addi r5,r11,-19240
	ctx.r5.s64 = ctx.r11.s64 + -19240;
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// addi r11,r5,1600
	ctx.r11.s64 = ctx.r5.s64 + 1600;
	// li r10,16
	ctx.r10.s64 = 16;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_829EDC9C:
	// sth r9,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r9.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829edc9c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829EDC9C;
	// addi r11,r5,1600
	ctx.r11.s64 = ctx.r5.s64 + 1600;
	// li r8,571
	ctx.r8.s64 = 571;
	// addi r10,r5,1600
	ctx.r10.s64 = ctx.r5.s64 + 1600;
	// mr r7,r4
	ctx.r7.u64 = ctx.r4.u64;
	// li r9,12
	ctx.r9.s64 = 12;
	// addi r10,r10,36
	ctx.r10.s64 = ctx.r10.s64 + 36;
	// sth r8,32(r11)
	REX_STORE_U16(ctx.r11.u32 + 32, ctx.r8.u16);
	// sth r8,34(r11)
	REX_STORE_U16(ctx.r11.u32 + 34, ctx.r8.u16);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_829EDCCC:
	// sth r7,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r7.u16);
	// addi r10,r10,2
	ctx.r10.s64 = ctx.r10.s64 + 2;
	// bdnz 0x829edccc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829EDCCC;
	// addi r11,r5,1600
	ctx.r11.s64 = ctx.r5.s64 + 1600;
	// li r8,555
	ctx.r8.s64 = 555;
	// addi r10,r5,1600
	ctx.r10.s64 = ctx.r5.s64 + 1600;
	// mr r7,r4
	ctx.r7.u64 = ctx.r4.u64;
	// li r9,16
	ctx.r9.s64 = 16;
	// addi r10,r10,64
	ctx.r10.s64 = ctx.r10.s64 + 64;
	// sth r8,60(r11)
	REX_STORE_U16(ctx.r11.u32 + 60, ctx.r8.u16);
	// sth r8,62(r11)
	REX_STORE_U16(ctx.r11.u32 + 62, ctx.r8.u16);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_829EDCFC:
	// sth r7,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r7.u16);
	// addi r10,r10,2
	ctx.r10.s64 = ctx.r10.s64 + 2;
	// bdnz 0x829edcfc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829EDCFC;
	// addi r11,r5,1600
	ctx.r11.s64 = ctx.r5.s64 + 1600;
	// li r10,33
	ctx.r10.s64 = 33;
	// addi r11,r11,96
	ctx.r11.s64 = ctx.r11.s64 + 96;
loc_829EDD14:
	// rlwinm r9,r10,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// ori r8,r9,17421
	ctx.r8.u64 = ctx.r9.u64 | 17421;
	// ori r7,r9,1036
	ctx.r7.u64 = ctx.r9.u64 | 1036;
	// cmpwi cr6,r10,22
	ctx.cr6.Compare<i32>(ctx.r10.s32, 22, ctx.xer);
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// sth r7,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r7.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bge cr6,0x829edd14
	if (!ctx.cr6.lt) goto loc_829EDD14;
	// li r10,21
	ctx.r10.s64 = 21;
loc_829EDD40:
	// rlwinm r9,r10,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// mr r8,r11
	ctx.r8.u64 = ctx.r11.u64;
	// ori r7,r9,17420
	ctx.r7.u64 = ctx.r9.u64 | 17420;
	// ori r6,r9,1035
	ctx.r6.u64 = ctx.r9.u64 | 1035;
	// extsh r9,r7
	ctx.r9.s64 = ctx.r7.s16;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// extsh r7,r6
	ctx.r7.s64 = ctx.r6.s16;
	// mr r6,r11
	ctx.r6.u64 = ctx.r11.u64;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// sth r9,0(r8)
	REX_STORE_U16(ctx.r8.u32 + 0, ctx.r9.u16);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// sth r9,2(r8)
	REX_STORE_U16(ctx.r8.u32 + 2, ctx.r9.u16);
	// cmpwi cr6,r10,16
	ctx.cr6.Compare<i32>(ctx.r10.s32, 16, ctx.xer);
	// sth r7,0(r6)
	REX_STORE_U16(ctx.r6.u32 + 0, ctx.r7.u16);
	// sth r7,2(r6)
	REX_STORE_U16(ctx.r6.u32 + 2, ctx.r7.u16);
	// bge cr6,0x829edd40
	if (!ctx.cr6.lt) goto loc_829EDD40;
	// li r6,15
	ctx.r6.s64 = 15;
loc_829EDD84:
	// rlwinm r9,r6,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 4) & 0xFFFFFFF0;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// ori r3,r9,17418
	ctx.r3.u64 = ctx.r9.u64 | 17418;
	// li r8,8
	ctx.r8.s64 = 8;
	// extsh r7,r3
	ctx.r7.s64 = ctx.r3.s16;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_829EDD9C:
	// sth r7,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r7.u16);
	// addi r10,r10,2
	ctx.r10.s64 = ctx.r10.s64 + 2;
	// bdnz 0x829edd9c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829EDD9C;
	// ori r10,r9,1033
	ctx.r10.u64 = ctx.r9.u64 | 1033;
	// addi r9,r11,16
	ctx.r9.s64 = ctx.r11.s64 + 16;
	// extsh r8,r10
	ctx.r8.s64 = ctx.r10.s16;
	// li r10,8
	ctx.r10.s64 = 8;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_829EDDC0:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eddc0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829EDDC0;
	// addi r6,r6,-1
	ctx.r6.s64 = ctx.r6.s64 + -1;
	// addi r11,r9,16
	ctx.r11.s64 = ctx.r9.s64 + 16;
	// cmpwi cr6,r6,10
	ctx.cr6.Compare<i32>(ctx.r6.s32, 10, ctx.xer);
	// bge cr6,0x829edd84
	if (!ctx.cr6.lt) goto loc_829EDD84;
	// li r6,9
	ctx.r6.s64 = 9;
loc_829EDDE0:
	// rlwinm r9,r6,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 4) & 0xFFFFFFF0;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// ori r7,r9,17417
	ctx.r7.u64 = ctx.r9.u64 | 17417;
	// li r8,16
	ctx.r8.s64 = 16;
	// extsh r7,r7
	ctx.r7.s64 = ctx.r7.s16;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_829EDDF8:
	// sth r7,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r7.u16);
	// addi r10,r10,2
	ctx.r10.s64 = ctx.r10.s64 + 2;
	// bdnz 0x829eddf8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829EDDF8;
	// ori r3,r9,1032
	ctx.r3.u64 = ctx.r9.u64 | 1032;
	// addi r9,r11,32
	ctx.r9.s64 = ctx.r11.s64 + 32;
	// extsh r8,r3
	ctx.r8.s64 = ctx.r3.s16;
	// li r10,16
	ctx.r10.s64 = 16;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_829EDE1C:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829ede1c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829EDE1C;
	// addi r6,r6,-1
	ctx.r6.s64 = ctx.r6.s64 + -1;
	// addi r11,r9,32
	ctx.r11.s64 = ctx.r9.s64 + 32;
	// cmpwi cr6,r6,8
	ctx.cr6.Compare<i32>(ctx.r6.s32, 8, ctx.xer);
	// bge cr6,0x829edde0
	if (!ctx.cr6.lt) goto loc_829EDDE0;
	// sth r4,0(r5)
	REX_STORE_U16(ctx.r5.u32 + 0, ctx.r4.u16);
	// li r10,7
	ctx.r10.s64 = 7;
	// sth r4,2(r5)
	REX_STORE_U16(ctx.r5.u32 + 2, ctx.r4.u16);
	// addi r11,r5,8
	ctx.r11.s64 = ctx.r5.s64 + 8;
	// sth r4,4(r5)
	REX_STORE_U16(ctx.r5.u32 + 4, ctx.r4.u16);
	// sth r4,6(r5)
	REX_STORE_U16(ctx.r5.u32 + 6, ctx.r4.u16);
loc_829EDE50:
	// rlwinm r9,r10,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// ori r8,r9,17415
	ctx.r8.u64 = ctx.r9.u64 | 17415;
	// ori r7,r9,1030
	ctx.r7.u64 = ctx.r9.u64 | 1030;
	// cmpwi cr6,r10,6
	ctx.cr6.Compare<i32>(ctx.r10.s32, 6, ctx.xer);
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// sth r7,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r7.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bge cr6,0x829ede50
	if (!ctx.cr6.lt) goto loc_829EDE50;
	// li r10,5
	ctx.r10.s64 = 5;
loc_829EDE7C:
	// rlwinm r9,r10,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// mr r8,r11
	ctx.r8.u64 = ctx.r11.u64;
	// ori r4,r9,17414
	ctx.r4.u64 = ctx.r9.u64 | 17414;
	// ori r3,r9,1029
	ctx.r3.u64 = ctx.r9.u64 | 1029;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// extsh r9,r4
	ctx.r9.s64 = ctx.r4.s16;
	// mr r6,r11
	ctx.r6.u64 = ctx.r11.u64;
	// extsh r7,r3
	ctx.r7.s64 = ctx.r3.s16;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// sth r9,0(r8)
	REX_STORE_U16(ctx.r8.u32 + 0, ctx.r9.u16);
	// cmpwi cr6,r10,4
	ctx.cr6.Compare<i32>(ctx.r10.s32, 4, ctx.xer);
	// sth r9,2(r8)
	REX_STORE_U16(ctx.r8.u32 + 2, ctx.r9.u16);
	// sth r7,0(r6)
	REX_STORE_U16(ctx.r6.u32 + 0, ctx.r7.u16);
	// sth r7,2(r6)
	REX_STORE_U16(ctx.r6.u32 + 2, ctx.r7.u16);
	// bge cr6,0x829ede7c
	if (!ctx.cr6.lt) goto loc_829EDE7C;
	// li r6,3
	ctx.r6.s64 = 3;
loc_829EDEC0:
	// rlwinm r9,r6,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 4) & 0xFFFFFFF0;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// addi r7,r11,8
	ctx.r7.s64 = ctx.r11.s64 + 8;
	// ori r11,r9,17413
	ctx.r11.u64 = ctx.r9.u64 | 17413;
	// ori r8,r9,1028
	ctx.r8.u64 = ctx.r9.u64 | 1028;
	// extsh r9,r11
	ctx.r9.s64 = ctx.r11.s16;
	// extsh r8,r8
	ctx.r8.s64 = ctx.r8.s16;
	// addi r6,r6,-1
	ctx.r6.s64 = ctx.r6.s64 + -1;
	// addi r11,r7,8
	ctx.r11.s64 = ctx.r7.s64 + 8;
	// cmpwi cr6,r6,2
	ctx.cr6.Compare<i32>(ctx.r6.s32, 2, ctx.xer);
	// sth r9,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r9.u16);
	// sth r9,2(r10)
	REX_STORE_U16(ctx.r10.u32 + 2, ctx.r9.u16);
	// sth r9,4(r10)
	REX_STORE_U16(ctx.r10.u32 + 4, ctx.r9.u16);
	// sth r9,6(r10)
	REX_STORE_U16(ctx.r10.u32 + 6, ctx.r9.u16);
	// sth r8,0(r7)
	REX_STORE_U16(ctx.r7.u32 + 0, ctx.r8.u16);
	// sth r8,2(r7)
	REX_STORE_U16(ctx.r7.u32 + 2, ctx.r8.u16);
	// sth r8,4(r7)
	REX_STORE_U16(ctx.r7.u32 + 4, ctx.r8.u16);
	// sth r8,6(r7)
	REX_STORE_U16(ctx.r7.u32 + 6, ctx.r8.u16);
	// bge cr6,0x829edec0
	if (!ctx.cr6.lt) goto loc_829EDEC0;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// li r8,17427
	ctx.r8.s64 = 17427;
	// li r9,16
	ctx.r9.s64 = 16;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_829EDF1C:
	// sth r8,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r8.u16);
	// addi r10,r10,2
	ctx.r10.s64 = ctx.r10.s64 + 2;
	// bdnz 0x829edf1c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829EDF1C;
	// addi r11,r11,32
	ctx.r11.s64 = ctx.r11.s64 + 32;
	// li r9,1042
	ctx.r9.s64 = 1042;
	// li r10,16
	ctx.r10.s64 = 16;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_829EDF38:
	// sth r9,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r9.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829edf38
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829EDF38;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A04960) {
	REX_FUNC_PROLOGUE();
	// neg r12,r3
	ctx.r12.s64 = static_cast<i64>(-ctx.r3.u64);
	sub_82A04964(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82A049D8) {
	REX_FUNC_PROLOGUE();
	// stfd f1,16(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + 16, ctx.f1.u64);
	// lhz r11,16(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 16);
	// rlwinm r11,r11,0,17,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x7FF0;
	// addi r11,r11,-32752
	ctx.r11.s64 = ctx.r11.s64 + -32752;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// xori r3,r11,1
	ctx.r3.u64 = ctx.r11.u64 ^ 1;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A05518) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x82A05520;
	__savegprlr_25(ctx, base);
	// addi r31,r1,-176
	ctx.r31.s64 = ctx.r1.s64 + -176;
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// mr r25,r4
	ctx.r25.u64 = ctx.r4.u64;
	// cntlzw r11,r26
	ctx.r11.u64 = ctx.r26.u32 == 0 ? 32 : __builtin_clz(ctx.r26.u32);
	// li r27,0
	ctx.r27.s64 = 0;
	// stw r27,96(r31)
	REX_STORE_U32(ctx.r31.u32 + 96, ctx.r27.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// stw r27,92(r31)
	REX_STORE_U32(ctx.r31.u32 + 92, ctx.r27.u32);
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x82a05580
	if (!ctx.cr0.eq) goto loc_82A05580;
	// bl 0x82a08f58
	ctx.lr = 0x82A05554;
	sub_82A08F58(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r10,22
	ctx.r10.s64 = 22;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// bl 0x82a08e08
	ctx.lr = 0x82A05578;
	sub_82A08E08(ctx, base);
	// li r3,22
	ctx.r3.s64 = 22;
	// b 0x82a057d0
	goto loc_82A057D0;
loc_82A05580:
	// li r3,2
	ctx.r3.s64 = 2;
	// stw r27,0(r26)
	REX_STORE_U32(ctx.r26.u32 + 0, ctx.r27.u32);
	// bl 0x82a09f60
	ctx.lr = 0x82A0558C;
	sub_82A09F60(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x82a055a0
	if (!ctx.cr0.eq) goto loc_82A055A0;
	// bl 0x82a08f58
	ctx.lr = 0x82A05598;
	sub_82A08F58(ctx, base);
	// lwz r3,0(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x82a057d0
	goto loc_82A057D0;
loc_82A055A0:
	// li r3,2
	ctx.r3.s64 = 2;
	// bl 0x82a0a0a0
	ctx.lr = 0x82A055A8;
	sub_82A0A0A0(ctx, base);
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// addi r30,r11,-16180
	ctx.r30.s64 = ctx.r11.s64 + -16180;
	// lbz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// li r4,20
	ctx.r4.s64 = 20;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bne 0x82a056a4
	if (!ctx.cr0.eq) goto loc_82A056A4;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// addi r5,r11,-30860
	ctx.r5.s64 = ctx.r11.s64 + -30860;
	// bl 0x82a05e28
	ctx.lr = 0x82A055D4;
	sub_82A05E28(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq 0x82a055f4
	if (ctx.cr0.eq) goto loc_82A055F4;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82a08e70
	ctx.lr = 0x82A055F4;
	sub_82A08E70(ctx, base);
loc_82A055F4:
	// lbz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// extsb r10,r11
	ctx.r10.s64 = ctx.r11.s8;
	// addi r11,r30,3
	ctx.r11.s64 = ctx.r30.s64 + 3;
	// stw r11,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// cmpwi cr6,r10,92
	ctx.cr6.Compare<i32>(ctx.r10.s32, 92, ctx.xer);
	// beq cr6,0x82a05624
	if (ctx.cr6.eq) goto loc_82A05624;
	// cmpwi cr6,r10,47
	ctx.cr6.Compare<i32>(ctx.r10.s32, 47, ctx.xer);
	// beq cr6,0x82a05624
	if (ctx.cr6.eq) goto loc_82A05624;
	// li r11,92
	ctx.r11.s64 = 92;
	// stb r11,3(r30)
	REX_STORE_U8(ctx.r30.u32 + 3, ctx.r11.u8);
	// addi r11,r30,4
	ctx.r11.s64 = ctx.r30.s64 + 4;
	// stw r11,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
loc_82A05624:
	// li r10,116
	ctx.r10.s64 = 116;
	// stb r10,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r10.u8);
	// addi r29,r11,1
	ctx.r29.s64 = ctx.r11.s64 + 1;
	// stw r29,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r29.u32);
	// bl 0x829fd950
	ctx.lr = 0x82A05638;
	sub_829FD950(ctx, base);
	// li r6,32
	ctx.r6.s64 = 32;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// addi r11,r30,20
	ctx.r11.s64 = ctx.r30.s64 + 20;
	// subf r5,r29,r11
	ctx.r5.u64 = ctx.r11.u64 - ctx.r29.u64;
	// bl 0x82a0e7e8
	ctx.lr = 0x82A0564C;
	sub_82A0E7E8(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq 0x82a0566c
	if (ctx.cr0.eq) goto loc_82A0566C;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82a08e70
	ctx.lr = 0x82A0566C;
	sub_82A08E70(ctx, base);
loc_82A0566C:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r5,r11,-16508
	ctx.r5.s64 = ctx.r11.s64 + -16508;
	// li r4,20
	ctx.r4.s64 = 20;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82a0e550
	ctx.lr = 0x82A05680;
	sub_82A0E550(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq 0x82a056b8
	if (ctx.cr0.eq) goto loc_82A056B8;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82a08e70
	ctx.lr = 0x82A056A0;
	sub_82A08E70(ctx, base);
	// b 0x82a056b8
	goto loc_82A056B8;
loc_82A056A4:
	// lis r5,32767
	ctx.r5.s64 = 2147418112;
	// ori r5,r5,65535
	ctx.r5.u64 = ctx.r5.u64 | 65535;
	// bl 0x82a05458
	ctx.lr = 0x82A056B0;
	sub_82A05458(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x82a057a8
	if (!ctx.cr0.eq) goto loc_82A057A8;
loc_82A056B8:
	// bl 0x82a0b4f8
	ctx.lr = 0x82A056BC;
	sub_82A0B4F8(ctx, base);
	// mr. r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// stw r29,88(r31)
	REX_STORE_U32(ctx.r31.u32 + 88, ctx.r29.u32);
	// bne 0x82a056d4
	if (!ctx.cr0.eq) goto loc_82A056D4;
	// li r11,24
	ctx.r11.s64 = 24;
	// stw r11,96(r31)
	REX_STORE_U32(ctx.r31.u32 + 96, ctx.r11.u32);
	// b 0x82a057ac
	goto loc_82A057AC;
loc_82A056D4:
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r11,92(r31)
	REX_STORE_U32(ctx.r31.u32 + 92, ctx.r11.u32);
	// bl 0x82a08f58
	ctx.lr = 0x82A056E0;
	sub_82A08F58(ctx, base);
	// lwz r28,0(r3)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// bl 0x82a08f58
	ctx.lr = 0x82A056E8;
	sub_82A08F58(ctx, base);
	// stw r27,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r27.u32);
loc_82A056EC:
	// li r7,384
	ctx.r7.s64 = 384;
	// mr r6,r25
	ctx.r6.u64 = ctx.r25.u64;
	// lis r5,0
	ctx.r5.s64 = 0;
	// ori r5,r5,34114
	ctx.r5.u64 = ctx.r5.u64 | 34114;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r3,r31,80
	ctx.r3.s64 = ctx.r31.s64 + 80;
	// bl 0x82a0f078
	ctx.lr = 0x82A05708;
	sub_82A0F078(ctx, base);
	// cmpwi cr6,r3,17
	ctx.cr6.Compare<i32>(ctx.r3.s32, 17, ctx.xer);
	// bne cr6,0x82a05734
	if (!ctx.cr6.eq) goto loc_82A05734;
	// lis r5,32767
	ctx.r5.s64 = 2147418112;
	// ori r5,r5,65535
	ctx.r5.u64 = ctx.r5.u64 | 65535;
	// li r4,20
	ctx.r4.s64 = 20;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82a05458
	ctx.lr = 0x82A05724;
	sub_82A05458(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x82a05734
	if (!ctx.cr0.eq) goto loc_82A05734;
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// b 0x82a056ec
	goto loc_82A056EC;
loc_82A05734:
	// bl 0x82a08f58
	ctx.lr = 0x82A05738;
	sub_82A08F58(ctx, base);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x82a0574c
	if (!ctx.cr6.eq) goto loc_82A0574C;
	// bl 0x82a08f58
	ctx.lr = 0x82A05748;
	sub_82A08F58(ctx, base);
	// stw r28,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r28.u32);
loc_82A0574C:
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// cmpwi cr6,r11,-1
	ctx.cr6.Compare<i32>(ctx.r11.s32, -1, ctx.xer);
	// beq cr6,0x82a057ac
	if (ctx.cr6.eq) goto loc_82A057AC;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82a0ea70
	ctx.lr = 0x82A05760;
	sub_82A0EA70(ctx, base);
	// stw r3,28(r29)
	REX_STORE_U32(ctx.r29.u32 + 28, ctx.r3.u32);
	// rotlwi r11,r3,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r3.u32, 0);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82a0577c
	if (!ctx.cr6.eq) goto loc_82A0577C;
	// lwz r3,80(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// bl 0x82a0c510
	ctx.lr = 0x82A05778;
	sub_82A0C510(ctx, base);
	// b 0x82a057ac
	goto loc_82A057AC;
loc_82A0577C:
	// stw r27,4(r29)
	REX_STORE_U32(ctx.r29.u32 + 4, ctx.r27.u32);
	// stw r27,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r27.u32);
	// stw r27,8(r29)
	REX_STORE_U32(ctx.r29.u32 + 8, ctx.r27.u32);
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lwz r11,-15684(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -15684);
	// ori r11,r11,128
	ctx.r11.u64 = ctx.r11.u64 | 128;
	// stw r11,12(r29)
	REX_STORE_U32(ctx.r29.u32 + 12, ctx.r11.u32);
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// stw r11,16(r29)
	REX_STORE_U32(ctx.r29.u32 + 16, ctx.r11.u32);
	// stw r29,0(r26)
	REX_STORE_U32(ctx.r26.u32 + 0, ctx.r29.u32);
	// b 0x82a057ac
	goto loc_82A057AC;
loc_82A057A8:
	// lwz r29,88(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 88);
loc_82A057AC:
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// addi r12,r31,176
	ctx.r12.s64 = ctx.r31.s64 + 176;
	// bl 0x82a057f8
	ctx.lr = 0x82A057B8;
	sub_82A057F8(ctx, base);
	// lwz r30,96(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 96);
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// beq cr6,0x82a057cc
	if (ctx.cr6.eq) goto loc_82A057CC;
	// bl 0x82a08f58
	ctx.lr = 0x82A057C8;
	sub_82A08F58(ctx, base);
	// stw r30,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r30.u32);
loc_82A057CC:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
loc_82A057D0:
	// addi r1,r31,176
	ctx.r1.s64 = ctx.r31.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82A18818) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-27128
	ctx.r3.s64 = ctx.r11.s64 + -27128;
	// b 0x829ffb20
	REX_MUSTTAIL return sub_829FFB20(ctx, base);
}

DEFINE_REX_FUNC(sub_82A18AC0) {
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
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f1,-13792(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -13792);
	// bl 0x829ff4f0
	ctx.lr = 0x82A18AD8;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r11,r11,14996
	ctx.r11.s64 = ctx.r11.s64 + 14996;
	// fctiwz f13,f0
	ctx.f13.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f13,0,r11
	REX_STORE_U32(ctx.r11.u32, ctx.f13.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A1B0D0) {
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
	// addi r11,r11,-24032
	ctx.r11.s64 = ctx.r11.s64 + -24032;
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

DEFINE_REX_FUNC(sub_82A1E870) {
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
	// addi r11,r11,-7104
	ctx.r11.s64 = ctx.r11.s64 + -7104;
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

DEFINE_REX_FUNC(sub_82A222B8) {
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
	// addi r11,r11,11072
	ctx.r11.s64 = ctx.r11.s64 + 11072;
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

DEFINE_REX_FUNC(sub_82A25EC0) {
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
	// addi r11,r11,29088
	ctx.r11.s64 = ctx.r11.s64 + 29088;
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

DEFINE_REX_FUNC(sub_82A29D58) {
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
	// addi r11,r11,-16992
	ctx.r11.s64 = ctx.r11.s64 + -16992;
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

DEFINE_REX_FUNC(sub_82A2DCD8) {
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
	// addi r11,r11,3360
	ctx.r11.s64 = ctx.r11.s64 + 3360;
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

DEFINE_REX_FUNC(sub_82A31D68) {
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
	// addi r11,r11,22400
	ctx.r11.s64 = ctx.r11.s64 + 22400;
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

DEFINE_REX_FUNC(sub_82A35D08) {
	REX_FUNC_PROLOGUE();
	PPCVRegister vTemp{};
	u32 ea{};
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r8,r1,-64
	ctx.r8.s64 = ctx.r1.s64 + -64;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// li r9,8
	ctx.r9.s64 = 8;
	// addi r10,r11,-23904
	ctx.r10.s64 = ctx.r11.s64 + -23904;
	// vupkd3d128 v0,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// addi r11,r1,-64
	ctx.r11.s64 = ctx.r1.s64 + -64;
	// vpermwi128 v13,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v12,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v11,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// vpermwi128 v10,v0,171
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x54));
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,-48
	ctx.r7.s64 = ctx.r1.s64 + -48;
	// stvx v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-32
	ctx.r6.s64 = ctx.r1.s64 + -32;
	// stvx v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-16
	ctx.r5.s64 = ctx.r1.s64 + -16;
	// stvx v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82A35D54:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82a35d54
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A35D54;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A38B88) {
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
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f1,-13792(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -13792);
	// bl 0x829ff4f0
	ctx.lr = 0x82A38BA0;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,-32740
	ctx.r11.s64 = ctx.r11.s64 + -32740;
	// fctiwz f13,f0
	ctx.f13.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f13,0,r11
	REX_STORE_U32(ctx.r11.u32, ctx.f13.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A3B540) {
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
	ctx.lr = 0x82A3B558;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r11,r11,-2992
	ctx.r11.s64 = ctx.r11.s64 + -2992;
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

DEFINE_REX_FUNC(sub_82A3DD08) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// li r5,-1
	ctx.r5.s64 = -1;
	// addi r3,r11,25228
	ctx.r3.s64 = ctx.r11.s64 + 25228;
	// li r4,10
	ctx.r4.s64 = 10;
	// b 0x8252d9e8
	REX_MUSTTAIL return sub_8252D9E8(ctx, base);
}

DEFINE_REX_FUNC(sub_82A3EB48) {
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
	ctx.lr = 0x82A3EB60;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r11,r11,2852
	ctx.r11.s64 = ctx.r11.s64 + 2852;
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

DEFINE_REX_FUNC(sub_82A434F0) {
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
	// lfs f0,-4920(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4920);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-4924(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4924);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,-19632
	ctx.r11.s64 = ctx.r11.s64 + -19632;
	// lfs f0,-4916(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -4916);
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

DEFINE_REX_FUNC(sub_82A47CF0) {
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
	// lfs f0,-4516(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4516);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-4600(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4600);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,-944
	ctx.r11.s64 = ctx.r11.s64 + -944;
	// lfs f0,-4512(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -4512);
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

DEFINE_REX_FUNC(sub_82A4C8F0) {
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
	// addi r11,r11,19472
	ctx.r11.s64 = ctx.r11.s64 + 19472;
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

DEFINE_REX_FUNC(sub_82A56100) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// lis r11,-32010
	ctx.r11.s64 = -2097807360;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r11,r11,1616
	ctx.r11.s64 = ctx.r11.s64 + 1616;
	// li r9,16
	ctx.r9.s64 = 16;
	// lfs f0,-14576(r8)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -14576);
	ctx.f0.f64 = f64(temp.f32);
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// addi r10,r11,32
	ctx.r10.s64 = ctx.r11.s64 + 32;
	// stw r7,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r7.u32);
	// stfs f0,16(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// lfs f0,-14376(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -14376);
	ctx.f0.f64 = f64(temp.f32);
	// lis r8,-32232
	ctx.r8.s64 = -2112356352;
	// stfs f0,20(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// lfs f0,7164(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 7164);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,24(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
	// stw r7,28(r11)
	REX_STORE_U32(ctx.r11.u32 + 28, ctx.r7.u32);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82A56144:
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82a56144
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A56144;
	// li r10,2
	ctx.r10.s64 = 2;
	// stw r10,160(r11)
	REX_STORE_U32(ctx.r11.u32 + 160, ctx.r10.u32);
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// lfs f0,6860(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 6860);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,164(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 164, temp.u32);
	// stfs f0,168(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 168, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A5FBA0) {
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
	// lis r11,-31931
	ctx.r11.s64 = -2092630016;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,-24832
	ctx.r11.s64 = ctx.r11.s64 + -24832;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r10,-1
	ctx.r10.s64 = -1;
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
	// stw r10,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r10.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A65CC0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// li r9,-1
	ctx.r9.s64 = -1;
	// addi r10,r11,-12408
	ctx.r10.s64 = ctx.r11.s64 + -12408;
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// addi r11,r11,9088
	ctx.r11.s64 = ctx.r11.s64 + 9088;
	// stw r9,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r9.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r9,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r9.u32);
	// stw r9,40(r11)
	REX_STORE_U32(ctx.r11.u32 + 40, ctx.r9.u32);
	// stw r9,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r9.u32);
	// stw r9,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r9.u32);
	// stw r9,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r9.u32);
	// stw r9,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r9.u32);
	// stw r9,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r9.u32);
	// stw r9,24(r11)
	REX_STORE_U32(ctx.r11.u32 + 24, ctx.r9.u32);
	// stw r9,28(r11)
	REX_STORE_U32(ctx.r11.u32 + 28, ctx.r9.u32);
	// li r9,-1
	ctx.r9.s64 = -1;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r9,80(r11)
	REX_STORE_U32(ctx.r11.u32 + 80, ctx.r9.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r9,84(r11)
	REX_STORE_U32(ctx.r11.u32 + 84, ctx.r9.u32);
	// stw r9,88(r11)
	REX_STORE_U32(ctx.r11.u32 + 88, ctx.r9.u32);
	// stw r9,52(r11)
	REX_STORE_U32(ctx.r11.u32 + 52, ctx.r9.u32);
	// stw r9,56(r11)
	REX_STORE_U32(ctx.r11.u32 + 56, ctx.r9.u32);
	// stw r9,60(r11)
	REX_STORE_U32(ctx.r11.u32 + 60, ctx.r9.u32);
	// stw r9,64(r11)
	REX_STORE_U32(ctx.r11.u32 + 64, ctx.r9.u32);
	// stw r9,68(r11)
	REX_STORE_U32(ctx.r11.u32 + 68, ctx.r9.u32);
	// stw r9,72(r11)
	REX_STORE_U32(ctx.r11.u32 + 72, ctx.r9.u32);
	// stw r9,76(r11)
	REX_STORE_U32(ctx.r11.u32 + 76, ctx.r9.u32);
	// stw r10,48(r11)
	REX_STORE_U32(ctx.r11.u32 + 48, ctx.r10.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A73160) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-20544
	ctx.r3.s64 = ctx.r11.s64 + -20544;
	// b 0x829ffb20
	REX_MUSTTAIL return sub_829FFB20(ctx, base);
}

DEFINE_REX_FUNC(sub_82A73510) {
	REX_FUNC_PROLOGUE();
	PPCVRegister vTemp{};
	u32 ea{};
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r8,r1,-64
	ctx.r8.s64 = ctx.r1.s64 + -64;
	// lis r11,-32021
	ctx.r11.s64 = -2098528256;
	// li r9,8
	ctx.r9.s64 = 8;
	// addi r10,r11,17008
	ctx.r10.s64 = ctx.r11.s64 + 17008;
	// vupkd3d128 v0,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// addi r11,r1,-64
	ctx.r11.s64 = ctx.r1.s64 + -64;
	// addi r10,r10,16
	ctx.r10.s64 = ctx.r10.s64 + 16;
	// vpermwi128 v13,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v12,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v11,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// vpermwi128 v10,v0,171
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x54));
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,-48
	ctx.r7.s64 = ctx.r1.s64 + -48;
	// stvx v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-32
	ctx.r6.s64 = ctx.r1.s64 + -32;
	// stvx v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-16
	ctx.r5.s64 = ctx.r1.s64 + -16;
	// stvx v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82A73560:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82a73560
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A73560;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A9CC58) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82A9CC60;
	__savegprlr_28(ctx, base);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// addi r9,r1,-76
	ctx.r9.s64 = ctx.r1.s64 + -76;
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r6,r1,-80
	ctx.r6.s64 = ctx.r1.s64 + -80;
	// addi r5,r1,-76
	ctx.r5.s64 = ctx.r1.s64 + -76;
	// addi r4,r1,-72
	ctx.r4.s64 = ctx.r1.s64 + -72;
	// addi r3,r1,-68
	ctx.r3.s64 = ctx.r1.s64 + -68;
	// lfs f13,7744(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 7744);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// lfs f12,7740(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 7740);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f11,7736(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 7736);
	ctx.f11.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lfs f10,7732(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 7732);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lfs f7,7728(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 7728);
	ctx.f7.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f9,7724(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 7724);
	ctx.f9.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f9,-76(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f8,7716(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 7716);
	ctx.f8.f64 = f64(temp.f32);
	// lis r11,-31926
	ctx.r11.s64 = -2092302336;
	// stfs f8,-80(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r11,r11,20144
	ctx.r11.s64 = ctx.r11.s64 + 20144;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f9,-76(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f9,7720(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 7720);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f7,-72(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f9,-80(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lfs f6,-11352(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11352);
	ctx.f6.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f12,7712(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 7712);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f6,-68(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-80
	ctx.r6.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f13,7708(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 7708);
	ctx.f13.f64 = f64(temp.f32);
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// addi r31,r1,-80
	ctx.r31.s64 = ctx.r1.s64 + -80;
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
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
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f8,-80(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,64
	ctx.r12.s64 = 64;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f7,-72(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f9,-80(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,80
	ctx.r12.s64 = 80;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f6,-72(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,96
	ctx.r12.s64 = 96;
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
	// li r12,112
	ctx.r12.s64 = 112;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82ACF2D8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r11,r11,31536
	ctx.r11.s64 = ctx.r11.s64 + 31536;
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82AD2558) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31919
	ctx.r11.s64 = -2091843584;
	// addi r10,r11,-4304
	ctx.r10.s64 = ctx.r11.s64 + -4304;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r10,r10,48
	ctx.r10.s64 = ctx.r10.s64 + 48;
	// lfs f0,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// li r11,4
	ctx.r11.s64 = 4;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
loc_82AD258C:
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// addi r6,r1,92
	ctx.r6.s64 = ctx.r1.s64 + 92;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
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
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r10,80
	ctx.r10.s64 = ctx.r10.s64 + 80;
	// bge cr6,0x82ad258c
	if (!ctx.cr6.lt) goto loc_82AD258C;
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-19480
	ctx.r3.s64 = ctx.r11.s64 + -19480;
	// bl 0x829ffb20
	ctx.lr = 0x82AD25D8;
	sub_829FFB20(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82ADAE48) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82ADAE50;
	__savegprlr_27(ctx, base);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// addi r9,r1,-76
	ctx.r9.s64 = ctx.r1.s64 + -76;
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r6,r1,-80
	ctx.r6.s64 = ctx.r1.s64 + -80;
	// addi r5,r1,-76
	ctx.r5.s64 = ctx.r1.s64 + -76;
	// addi r4,r1,-72
	ctx.r4.s64 = ctx.r1.s64 + -72;
	// addi r3,r1,-68
	ctx.r3.s64 = ctx.r1.s64 + -68;
	// lfs f13,-10800(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10800);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lvlx v7,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-76
	ctx.r9.s64 = ctx.r1.s64 + -76;
	// lfs f12,4788(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4788);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-72
	ctx.r8.s64 = ctx.r1.s64 + -72;
	// lvlx v6,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,-80
	ctx.r10.s64 = ctx.r1.s64 + -80;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v6,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// lfs f11,10380(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10380);
	ctx.f11.f64 = f64(temp.f32);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v7,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f10,-3428(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3428);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f10,-80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-76
	ctx.r6.s64 = ctx.r1.s64 + -76;
	// lvlx v5,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-72
	ctx.r5.s64 = ctx.r1.s64 + -72;
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-68
	ctx.r4.s64 = ctx.r1.s64 + -68;
	// lfs f9,15184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 15184);
	ctx.f9.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v4,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-80
	ctx.r3.s64 = ctx.r1.s64 + -80;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v11,v4,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v12,v5,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v3,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// lvlx v9,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lvlx v2,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lvlx v10,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v9,v2,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v2.f32), 57), 4));
	// stfs f9,-68(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v10,v3,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// lfs f9,15180(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 15180);
	ctx.f9.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f9,-72(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// lfs f9,15176(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 15176);
	ctx.f9.f64 = f64(temp.f32);
	// stfs f9,-76(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lvlx v8,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// lvlx v1,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v8,v1,4,3
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v1.f32), 57), 4));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r11,r11,24544
	ctx.r11.s64 = ctx.r11.s64 + 24544;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v8,v13,3,2
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// lfs f9,-32604(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -32604);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// li r12,256
	ctx.r12.s64 = 256;
	// stvx v8,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// li r12,272
	ctx.r12.s64 = 272;
	// stvx v10,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f8,7696(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 7696);
	ctx.f8.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,288
	ctx.r12.s64 = 288;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,304
	ctx.r12.s64 = 304;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,320(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 320, temp.u32);
	// stfs f9,324(r11)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r11.u32 + 324, temp.u32);
	// stfs f8,328(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 328, temp.u32);
	// lfs f7,15172(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 15172);
	ctx.f7.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v8,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// lvlx v7,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v8,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v7,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f10,-80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v6,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v6,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// lvlx v5,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v11,v5,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v10,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lvlx v4,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v9,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v4,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// lvlx v8,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f7,-68(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f7,15168(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 15168);
	ctx.f7.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f7,-76(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f7,15164(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 15164);
	ctx.f7.f64 = f64(temp.f32);
	// lis r10,-32018
	ctx.r10.s64 = -2098331648;
	// stfs f7,-80(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v7,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r8,1
	ctx.r8.s64 = 1;
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r9,-32214
	ctx.r9.s64 = -2111176704;
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r10,23744
	ctx.r10.s64 = ctx.r10.s64 + 23744;
	// lvlx v6,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r9,-1032
	ctx.r9.s64 = ctx.r9.s64 + -1032;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stw r8,352(r11)
	REX_STORE_U32(ctx.r11.u32 + 352, ctx.r8.u32);
	// li r8,0
	ctx.r8.s64 = 0;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stw r8,356(r11)
	REX_STORE_U32(ctx.r11.u32 + 356, ctx.r8.u32);
	// stw r8,360(r11)
	REX_STORE_U32(ctx.r11.u32 + 360, ctx.r8.u32);
	// li r8,104
	ctx.r8.s64 = 104;
	// vrlimi128 v13,v7,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stw r8,496(r11)
	REX_STORE_U32(ctx.r11.u32 + 496, ctx.r8.u32);
	// vrlimi128 v11,v6,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// stw r10,500(r11)
	REX_STORE_U32(ctx.r11.u32 + 500, ctx.r10.u32);
	// vrlimi128 v9,v8,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// stw r9,336(r11)
	REX_STORE_U32(ctx.r11.u32 + 336, ctx.r9.u32);
	// addi r5,r1,-68
	ctx.r5.s64 = ctx.r1.s64 + -68;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r4,r1,-72
	ctx.r4.s64 = ctx.r1.s64 + -72;
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v11,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// addi r3,r1,-76
	ctx.r3.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// li r12,592
	ctx.r12.s64 = 592;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r31,r1,-72
	ctx.r31.s64 = ctx.r1.s64 + -72;
	// li r12,608
	ctx.r12.s64 = 608;
	// stvx v10,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r30,r1,-68
	ctx.r30.s64 = ctx.r1.s64 + -68;
	// li r12,624
	ctx.r12.s64 = 624;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,640
	ctx.r12.s64 = 640;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,656(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 656, temp.u32);
	// stfs f9,660(r11)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r11.u32 + 660, temp.u32);
	// stfs f8,664(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 664, temp.u32);
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-80
	ctx.r4.s64 = ctx.r1.s64 + -80;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-76
	ctx.r5.s64 = ctx.r1.s64 + -76;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r3,r1,-80
	ctx.r3.s64 = ctx.r1.s64 + -80;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f10,-68(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lvlx v7,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// lvlx v6,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v7,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v12,v6,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v5,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v4,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f13,15160(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 15160);
	ctx.f13.f64 = f64(temp.f32);
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f13,15156(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 15156);
	ctx.f13.f64 = f64(temp.f32);
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f13,15152(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 15152);
	ctx.f13.f64 = f64(temp.f32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v9,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v3,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v8,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v2,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stw r8,688(r11)
	REX_STORE_U32(ctx.r11.u32 + 688, ctx.r8.u32);
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r8,692(r11)
	REX_STORE_U32(ctx.r11.u32 + 692, ctx.r8.u32);
	// stw r8,696(r11)
	REX_STORE_U32(ctx.r11.u32 + 696, ctx.r8.u32);
	// li r8,25
	ctx.r8.s64 = 25;
	// stw r8,832(r11)
	REX_STORE_U32(ctx.r11.u32 + 832, ctx.r8.u32);
	// stw r10,836(r11)
	REX_STORE_U32(ctx.r11.u32 + 836, ctx.r10.u32);
	// stw r9,672(r11)
	REX_STORE_U32(ctx.r11.u32 + 672, ctx.r9.u32);
	// vrlimi128 v9,v3,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// vrlimi128 v8,v2,4,3
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v2.f32), 57), 4));
	// vrlimi128 v11,v5,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// vrlimi128 v10,v4,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// vrlimi128 v13,v12,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 78), 3));
	// vrlimi128 v9,v8,3,2
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 78), 3));
	// vrlimi128 v11,v10,3,2
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 78), 3));
	// li r12,928
	ctx.r12.s64 = 928;
	// stvx v9,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,944
	ctx.r12.s64 = 944;
	// stvx v11,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,960
	ctx.r12.s64 = 960;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,976
	ctx.r12.s64 = 976;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,992(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 992, temp.u32);
	// stfs f9,996(r11)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r11.u32 + 996, temp.u32);
	// stfs f8,1000(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 1000, temp.u32);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82B1D7B8) {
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
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lfs f13,-340(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -340);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-31917
	ctx.r11.s64 = -2091712512;
	// stfs f13,-28(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,24576
	ctx.r11.s64 = ctx.r11.s64 + 24576;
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
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B1DD30) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-18824
	ctx.r3.s64 = ctx.r11.s64 + -18824;
	// b 0x829ffb20
	REX_MUSTTAIL return sub_829FFB20(ctx, base);
}

DEFINE_REX_FUNC(sub_82B1DEC0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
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
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r4,r1,88
	ctx.r4.s64 = ctx.r1.s64 + 88;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,92
	ctx.r10.s64 = ctx.r1.s64 + 92;
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r11,-18752
	ctx.r3.s64 = ctx.r11.s64 + -18752;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r11,-32014
	ctx.r11.s64 = -2098069504;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r11,r11,11440
	ctx.r11.s64 = ctx.r11.s64 + 11440;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lvlx v8,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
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
	// bl 0x829ffb20
	ctx.lr = 0x82B1DF70;
	sub_829FFB20(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B217B0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// std r31,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r10,r1,-36
	ctx.r10.s64 = ctx.r1.s64 + -36;
	// addi r9,r1,-44
	ctx.r9.s64 = ctx.r1.s64 + -44;
	// addi r8,r1,-48
	ctx.r8.s64 = ctx.r1.s64 + -48;
	// addi r7,r1,-40
	ctx.r7.s64 = ctx.r1.s64 + -40;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-40(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// addi r6,r1,-48
	ctx.r6.s64 = ctx.r1.s64 + -48;
	// addi r5,r1,-44
	ctx.r5.s64 = ctx.r1.s64 + -44;
	// addi r4,r1,-40
	ctx.r4.s64 = ctx.r1.s64 + -40;
	// addi r3,r1,-36
	ctx.r3.s64 = ctx.r1.s64 + -36;
	// lfs f13,-12432(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12432);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// stfs f13,-48(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// addi r31,r1,-36
	ctx.r31.s64 = ctx.r1.s64 + -36;
	// stfs f13,-44(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, temp.u32);
	// stfs f13,-36(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r11,-32604
	ctx.r10.s64 = ctx.r11.s64 + -32604;
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lvlx v7,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-48
	ctx.r9.s64 = ctx.r1.s64 + -48;
	// lvlx v6,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-44
	ctx.r8.s64 = ctx.r1.s64 + -44;
	// stfs f0,-36(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// addi r7,r1,-40
	ctx.r7.s64 = ctx.r1.s64 + -40;
	// lfs f13,780(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 780);
	ctx.f13.f64 = f64(temp.f32);
	// vrlimi128 v13,v6,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// stfs f13,-40(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// vrlimi128 v0,v7,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// lfs f13,10380(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10380);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// stfs f13,-44(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f13,24116(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24116);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-48(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-44
	ctx.r6.s64 = ctx.r1.s64 + -44;
	// lvlx v5,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-40
	ctx.r5.s64 = ctx.r1.s64 + -40;
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-36
	ctx.r4.s64 = ctx.r1.s64 + -36;
	// lfs f13,20560(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20560);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v4,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v5,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// stfs f13,-40(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// vrlimi128 v11,v4,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// stfs f0,-36(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// addi r3,r1,-48
	ctx.r3.s64 = ctx.r1.s64 + -48;
	// lfs f13,20556(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20556);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-44(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lfs f13,20552(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20552);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f13,-48(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v3,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v3,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v2,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f13,-48(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// vrlimi128 v9,v2,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v2.f32), 57), 4));
	// lfs f13,20548(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20548);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-36(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// lfs f13,20544(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20544);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-40(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// lfs f13,20540(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20540);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,-44(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, temp.u32);
	// lvlx v8,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v1,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v8,v1,4,3
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v1.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r11,r11,-21616
	ctx.r11.s64 = ctx.r11.s64 + -21616;
	// vrlimi128 v8,v13,3,2
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,256
	ctx.r12.s64 = 256;
	// stvx v8,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,272
	ctx.r12.s64 = 272;
	// stvx v10,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,288
	ctx.r12.s64 = 288;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,304
	ctx.r12.s64 = 304;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,320(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 320, temp.u32);
	// lfs f0,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// stfs f0,324(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 324, temp.u32);
	// lfs f0,7696(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 7696);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,328(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 328, temp.u32);
	// ld r31,-8(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B27F38) {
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
	// lfs f13,21220(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21220);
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
	// lfs f0,21672(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21672);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,21680(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 21680);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r11,-17384
	ctx.r3.s64 = ctx.r11.s64 + -17384;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// lfs f0,21676(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 21676);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,-9760
	ctx.r11.s64 = ctx.r11.s64 + -9760;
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
	// addi r9,r9,9244
	ctx.r9.s64 = ctx.r9.s64 + 9244;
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
	ctx.lr = 0x82B2802C;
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

DEFINE_REX_FUNC(sub_82B2D2C8) {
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
	// lfs f13,22824(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22824);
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
	// lfs f0,22812(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22812);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,22820(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 22820);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r11,-15440
	ctx.r3.s64 = ctx.r11.s64 + -15440;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// lfs f0,22816(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 22816);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,-3280
	ctx.r11.s64 = ctx.r11.s64 + -3280;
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
	// addi r9,r9,12484
	ctx.r9.s64 = ctx.r9.s64 + 12484;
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
	ctx.lr = 0x82B2D3BC;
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

DEFINE_REX_FUNC(sub_82B37E18) {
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
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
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
	// lfs f13,21188(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21188);
	ctx.f13.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,12224
	ctx.r11.s64 = ctx.r11.s64 + 12224;
	// stfs f13,-28(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// li r12,64
	ctx.r12.s64 = 64;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B3AB48) {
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
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r10,r11,19968
	ctx.r10.s64 = ctx.r11.s64 + 19968;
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
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,24512
	ctx.r11.s64 = ctx.r11.s64 + 24512;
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

DEFINE_REX_FUNC(sub_82B3F0A0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// std r31,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// addi r9,r1,-36
	ctx.r9.s64 = ctx.r1.s64 + -36;
	// addi r10,r11,22020
	ctx.r10.s64 = ctx.r11.s64 + 22020;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r8,r1,-44
	ctx.r8.s64 = ctx.r1.s64 + -44;
	// addi r7,r1,-48
	ctx.r7.s64 = ctx.r1.s64 + -48;
	// addi r6,r1,-40
	ctx.r6.s64 = ctx.r1.s64 + -40;
	// lfs f0,31936(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 31936);
	ctx.f0.f64 = f64(temp.f32);
	// addi r5,r1,-48
	ctx.r5.s64 = ctx.r1.s64 + -48;
	// lfs f13,24112(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24112);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,-40(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// addi r4,r1,-44
	ctx.r4.s64 = ctx.r1.s64 + -44;
	// stfs f0,-48(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// addi r3,r1,-40
	ctx.r3.s64 = ctx.r1.s64 + -40;
	// stfs f0,-36(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// addi r31,r1,-36
	ctx.r31.s64 = ctx.r1.s64 + -36;
	// stfs f13,-44(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, temp.u32);
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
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
	// lfs f13,24136(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24136);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// stfs f13,-40(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// addi r9,r11,-16464
	ctx.r9.s64 = ctx.r11.s64 + -16464;
	// stfs f0,-36(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f13,24104(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24104);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stfs f13,-44(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, temp.u32);
	// addi r8,r11,-7376
	ctx.r8.s64 = ctx.r11.s64 + -7376;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,24132(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24132);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f13,-48(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r11,-17872
	ctx.r7.s64 = ctx.r11.s64 + -17872;
	// lvlx v8,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r11,-31916
	ctx.r11.s64 = -2091646976;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,10576
	ctx.r11.s64 = ctx.r11.s64 + 10576;
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,64
	ctx.r12.s64 = 64;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r9,80(r11)
	REX_STORE_U32(ctx.r11.u32 + 80, ctx.r9.u32);
	// li r9,45
	ctx.r9.s64 = 45;
	// stw r9,84(r11)
	REX_STORE_U32(ctx.r11.u32 + 84, ctx.r9.u32);
	// li r9,262
	ctx.r9.s64 = 262;
	// stfs f0,140(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 140, temp.u32);
	// stw r9,88(r11)
	REX_STORE_U32(ctx.r11.u32 + 88, ctx.r9.u32);
	// stfs f0,144(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 144, temp.u32);
	// lfs f0,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// stfs f0,148(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 148, temp.u32);
	// stw r7,136(r11)
	REX_STORE_U32(ctx.r11.u32 + 136, ctx.r7.u32);
	// stw r10,152(r11)
	REX_STORE_U32(ctx.r11.u32 + 152, ctx.r10.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r10,156(r11)
	REX_STORE_U32(ctx.r11.u32 + 156, ctx.r10.u32);
	// ld r31,-8(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B461B8) {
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
	// lfs f0,23868(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23868);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r10,r11,17808
	ctx.r10.s64 = ctx.r11.s64 + 17808;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,24060(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24060);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lfs f0,23864(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23864);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,29344
	ctx.r11.s64 = ctx.r11.s64 + 29344;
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

DEFINE_REX_FUNC(sub_82B4C458) {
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
	// lfs f13,24576(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24576);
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
	// lfs f0,24580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,24588(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24588);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r11,-10096
	ctx.r3.s64 = ctx.r11.s64 + -10096;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// lfs f0,24584(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 24584);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,1056
	ctx.r11.s64 = ctx.r11.s64 + 1056;
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r9,-32234
	ctx.r9.s64 = -2112487424;
	// lvlx v8,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r10,4108
	ctx.r10.s64 = ctx.r10.s64 + 4108;
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r9,5880
	ctx.r9.s64 = ctx.r9.s64 + 5880;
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
	ctx.lr = 0x82B4C54C;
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

DEFINE_REX_FUNC(sub_82B57A78) {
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
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f1,-13792(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -13792);
	// bl 0x829ff4f0
	ctx.lr = 0x82B57A90;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31913
	ctx.r11.s64 = -2091450368;
	// addi r11,r11,32040
	ctx.r11.s64 = ctx.r11.s64 + 32040;
	// fctiwz f13,f0
	ctx.f13.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f13,0,r11
	REX_STORE_U32(ctx.r11.u32, ctx.f13.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B58360) {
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
	ctx.lr = 0x82B58378;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r11,r11,-15724
	ctx.r11.s64 = ctx.r11.s64 + -15724;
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

DEFINE_REX_FUNC(sub_82B58FD0) {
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
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f1,-13792(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -13792);
	// bl 0x829ff4f0
	ctx.lr = 0x82B58FE8;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r11,r11,-11836
	ctx.r11.s64 = ctx.r11.s64 + -11836;
	// fctiwz f13,f0
	ctx.f13.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f13,0,r11
	REX_STORE_U32(ctx.r11.u32, ctx.f13.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B59748) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// li r7,3
	ctx.r7.s64 = 3;
	// addi r11,r11,15244
	ctx.r11.s64 = ctx.r11.s64 + 15244;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r11,r11,56
	ctx.r11.s64 = ctx.r11.s64 + 56;
loc_82B5975C:
	// addi r11,r11,-12
	ctx.r11.s64 = ctx.r11.s64 + -12;
	// lwz r9,-8(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + -8);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x82b59798
	if (ctx.cr6.eq) goto loc_82B59798;
	// lwz r10,-4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + -4);
	// stw r8,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r8.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmpwi cr6,r10,1
	ctx.cr6.Compare<i32>(ctx.r10.s32, 1, ctx.xer);
	// beq cr6,0x82b59794
	if (ctx.cr6.eq) goto loc_82B59794;
	// cmpwi cr6,r10,-1
	ctx.cr6.Compare<i32>(ctx.r10.s32, -1, ctx.xer);
	// bne cr6,0x82b59798
	if (!ctx.cr6.eq) goto loc_82B59798;
	// lwz r6,4(r9)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// cmpwi cr6,r6,-1
	ctx.cr6.Compare<i32>(ctx.r6.s32, -1, ctx.xer);
	// bne cr6,0x82b59798
	if (!ctx.cr6.eq) goto loc_82B59798;
loc_82B59794:
	// stw r8,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r8.u32);
loc_82B59798:
	// addi r7,r7,-1
	ctx.r7.s64 = ctx.r7.s64 + -1;
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// bge cr6,0x82b5975c
	if (!ctx.cr6.lt) goto loc_82B5975C;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5A680) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31931
	ctx.r10.s64 = -2092630016;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,2800(r10)
	REX_STORE_U32(ctx.r10.u32 + 2800, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5AAA0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31932
	ctx.r10.s64 = -2092695552;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,29536(r10)
	REX_STORE_U32(ctx.r10.u32 + 29536, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5B0C8) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5B340) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5B3C8) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5B408) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5B5D8) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5B768) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13480
	ctx.r11.s64 = ctx.r11.s64 + -13480;
	// stw r11,-13904(r10)
	REX_STORE_U32(ctx.r10.u32 + -13904, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5BA68) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-11200(r10)
	REX_STORE_U32(ctx.r10.u32 + -11200, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5BDE0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-8240(r10)
	REX_STORE_U32(ctx.r10.u32 + -8240, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5C230) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-4560(r10)
	REX_STORE_U32(ctx.r10.u32 + -4560, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5C698) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,-26080(r10)
	REX_STORE_U32(ctx.r10.u32 + -26080, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5CB18) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31917
	ctx.r10.s64 = -2091712512;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,30144(r10)
	REX_STORE_U32(ctx.r10.u32 + 30144, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5CFE0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31917
	ctx.r10.s64 = -2091712512;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,28192(r10)
	REX_STORE_U32(ctx.r10.u32 + 28192, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5D4A8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,7968(r10)
	REX_STORE_U32(ctx.r10.u32 + 7968, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5D9E0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31915
	ctx.r10.s64 = -2091581440;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,-18384(r10)
	REX_STORE_U32(ctx.r10.u32 + -18384, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5DE38) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B60938) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lfs f0,0(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fctiwz f13,f0
	ctx.f13.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfd f13,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.f13.u64);
	// lhz r11,-10(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + -10);
	// extsh r11,r11
	ctx.r11.s64 = ctx.r11.s16;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bge cr6,0x82b6096c
	if (!ctx.cr6.lt) goto loc_82B6096C;
	// subfic r11,r11,4
	ctx.xer.ca = ctx.r11.u32 <= 4;
	ctx.r11.u64 = static_cast<u64>(4) - ctx.r11.u64;
	// rlwinm r10,r11,29,3,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 29) & 0x1FFFFFFF;
	// neg r10,r10
	ctx.r10.s64 = static_cast<i64>(-ctx.r10.u64);
	// clrlwi r11,r10,16
	ctx.r11.u64 = ctx.r10.u32 & 0xFFFF;
	// rlwimi r11,r10,16,0,15
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 16) & 0xFFFF0000) | (ctx.r11.u64 & 0xFFFFFFFF0000FFFF);
	// b 0x82b6097c
	goto loc_82B6097C;
loc_82B6096C:
	// addi r9,r11,4
	ctx.r9.s64 = ctx.r11.s64 + 4;
	// rlwinm r11,r9,29,3,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 29) & 0x1FFFFFFF;
	// rlwinm r8,r11,16,0,15
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000;
	// or r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 | ctx.r11.u64;
loc_82B6097C:
	// clrldi r11,r11,32
	ctx.r11.u64 = ctx.r11.u64 & 0xFFFFFFFF;
	// rldicr r7,r11,32,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u64, 32) & 0xFFFFFFFF00000000;
	// or r11,r7,r11
	ctx.r11.u64 = ctx.r7.u64 | ctx.r11.u64;
	// std r11,0(r4)
	REX_STORE_U64(ctx.r4.u32 + 0, ctx.r11.u64);
	// std r11,8(r4)
	REX_STORE_U64(ctx.r4.u32 + 8, ctx.r11.u64);
	// std r11,16(r4)
	REX_STORE_U64(ctx.r4.u32 + 16, ctx.r11.u64);
	// std r11,24(r4)
	REX_STORE_U64(ctx.r4.u32 + 24, ctx.r11.u64);
	// std r11,32(r4)
	REX_STORE_U64(ctx.r4.u32 + 32, ctx.r11.u64);
	// std r11,40(r4)
	REX_STORE_U64(ctx.r4.u32 + 40, ctx.r11.u64);
	// std r11,48(r4)
	REX_STORE_U64(ctx.r4.u32 + 48, ctx.r11.u64);
	// std r11,56(r4)
	REX_STORE_U64(ctx.r4.u32 + 56, ctx.r11.u64);
	// std r11,64(r4)
	REX_STORE_U64(ctx.r4.u32 + 64, ctx.r11.u64);
	// std r11,72(r4)
	REX_STORE_U64(ctx.r4.u32 + 72, ctx.r11.u64);
	// std r11,80(r4)
	REX_STORE_U64(ctx.r4.u32 + 80, ctx.r11.u64);
	// std r11,88(r4)
	REX_STORE_U64(ctx.r4.u32 + 88, ctx.r11.u64);
	// std r11,96(r4)
	REX_STORE_U64(ctx.r4.u32 + 96, ctx.r11.u64);
	// std r11,104(r4)
	REX_STORE_U64(ctx.r4.u32 + 104, ctx.r11.u64);
	// std r11,112(r4)
	REX_STORE_U64(ctx.r4.u32 + 112, ctx.r11.u64);
	// std r11,120(r4)
	REX_STORE_U64(ctx.r4.u32 + 120, ctx.r11.u64);
	// blr 
	return;
}

