#include "dead_or_alive_4_funcs.166.h"

DEFINE_REX_FUNC(sub_82304370) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r9,r11,-14028
	ctx.r9.s64 = ctx.r11.s64 + -14028;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r6,0(r10)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r10.u32 + 0);
	// lbz r11,-14681(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -14681);
	// rotlwi r8,r11,1
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r11.u32, 1);
	// addi r11,r10,-1
	ctx.r11.s64 = ctx.r10.s64 + -1;
	// addi r7,r11,-1
	ctx.r7.s64 = ctx.r11.s64 + -1;
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// lbz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// stw r7,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r7.u32);
	// lhzx r11,r8,r9
	ctx.r11.u64 = REX_LOAD_U16(ctx.r8.u32 + ctx.r9.u32);
	// cmplw cr6,r11,r6
	cr6.Compare<u32>(ctx.r11.u32, ctx.r6.u32, xer);
	// blt cr6,0x823043b8
	if (cr6.lt) goto loc_823043B8;
	// clrlwi r5,r10,16
	ctx.r5.u64 = ctx.r10.u32 & 0xFFFF;
	// cmplw cr6,r11,r5
	cr6.Compare<u32>(ctx.r11.u32, ctx.r5.u32, xer);
	// blelr cr6
	if (!cr6.gt) return;
loc_823043B8:
	// li r4,1
	ctx.r4.s64 = 1;
	// stb r4,4(r3)
	REX_STORE_U8(ctx.r3.u32 + 4, ctx.r4.u8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_823061B8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x823061C0;
	__savegprlr_24(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32224
	ctx.r11.s64 = -2111832064;
	// mr r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	// addi r25,r11,-20672
	ctx.r25.s64 = ctx.r11.s64 + -20672;
	// addi r3,r24,3160
	ctx.r3.s64 = ctx.r24.s64 + 3160;
	// addi r4,r25,-920
	ctx.r4.s64 = ctx.r25.s64 + -920;
	// li r5,400
	ctx.r5.s64 = 400;
	// bl 0x82a02e70
	ctx.lr = 0x823061E0;
	sub_82A02E70(ctx, base);
	// li r27,0
	ctx.r27.s64 = 0;
	// mr r28,r27
	ctx.r28.u64 = ctx.r27.u64;
loc_823061E8:
	// cmpwi cr6,r28,23
	cr6.Compare<i32>(ctx.r28.s32, 23, xer);
	// bge cr6,0x823061f8
	if (!cr6.lt) goto loc_823061F8;
	// lbzx r10,r28,r25
	ctx.r10.u64 = REX_LOAD_U8(ctx.r28.u32 + ctx.r25.u32);
	// b 0x823061fc
	goto loc_823061FC;
loc_823061F8:
	// li r10,23
	ctx.r10.s64 = 23;
loc_823061FC:
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
	// cmpwi cr6,r11,23
	cr6.Compare<i32>(ctx.r11.s32, 23, xer);
	// bge cr6,0x8230621c
	if (!cr6.lt) goto loc_8230621C;
	// cmpwi cr6,r10,23
	cr6.Compare<i32>(ctx.r10.s32, 23, xer);
	// bge cr6,0x8230621c
	if (!cr6.lt) goto loc_8230621C;
	// cmpw cr6,r11,r10
	cr6.Compare<i32>(ctx.r11.s32, ctx.r10.s32, xer);
	// bne cr6,0x82306224
	if (!cr6.eq) goto loc_82306224;
loc_8230621C:
	// li r26,253
	ctx.r26.s64 = 253;
	// b 0x82306258
	goto loc_82306258;
loc_82306224:
	// ble cr6,0x82306234
	if (!cr6.gt) goto loc_82306234;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
loc_82306234:
	// addi r9,r11,2
	ctx.r9.s64 = ctx.r11.s64 + 2;
	// addi r8,r11,1
	ctx.r8.s64 = ctx.r11.s64 + 1;
	// mulli r7,r11,23
	ctx.r7.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(23));
	// mullw r6,r9,r8
	ctx.r6.s64 = static_cast<i64>(ctx.r9.s32) * static_cast<i64>(ctx.r8.s32);
	// srawi r5,r6,1
	xer.ca = (ctx.r6.s32 < 0) & ((ctx.r6.u32 & 0x1) != 0);
	ctx.r5.s64 = ctx.r6.s32 >> 1;
	// addze r4,r5
	temp.s64 = ctx.r5.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r5.u32;
	ctx.r4.s64 = temp.s64;
	// subf r11,r4,r7
	ctx.r11.u64 = ctx.r7.u64 - ctx.r4.u64;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// clrlwi r26,r3,24
	ctx.r26.u64 = ctx.r3.u32 & 0xFF;
loc_82306258:
	// rlwinm r11,r28,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r9,r25,-520
	ctx.r9.s64 = ctx.r25.s64 + -520;
	// add r10,r28,r11
	ctx.r10.u64 = ctx.r28.u64 + ctx.r11.u64;
	// mulli r11,r28,120
	ctx.r11.s64 = static_cast<i64>(ctx.r28.u64 * static_cast<u64>(120));
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r11,r11,r24
	ctx.r11.u64 = ctx.r11.u64 + ctx.r24.u64;
	// li r30,3
	ctx.r30.s64 = 3;
	// add r29,r10,r9
	ctx.r29.u64 = ctx.r10.u64 + ctx.r9.u64;
	// addi r31,r11,3598
	ctx.r31.s64 = ctx.r11.s64 + 3598;
loc_8230627C:
	// li r5,16
	ctx.r5.s64 = 16;
	// lwz r4,0(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r3,r31,-34
	ctx.r3.s64 = ctx.r31.s64 + -34;
	// stw r27,-38(r31)
	REX_STORE_U32(ctx.r31.u32 + -38, ctx.r27.u32);
	// sth r27,-2(r31)
	REX_STORE_U16(ctx.r31.u32 + -2, ctx.r27.u16);
	// stb r26,0(r31)
	REX_STORE_U8(ctx.r31.u32 + 0, ctx.r26.u8);
	// bl 0x8278ef98
	ctx.lr = 0x82306298;
	sub_8278EF98(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// addi r31,r31,40
	ctx.r31.s64 = ctx.r31.s64 + 40;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// bne cr6,0x8230627c
	if (!cr6.eq) goto loc_8230627C;
	// addi r9,r28,1
	ctx.r9.s64 = ctx.r28.s64 + 1;
	// clrlwi r28,r9,24
	ctx.r28.u64 = ctx.r9.u32 & 0xFF;
	// cmplwi cr6,r28,23
	cr6.Compare<u32>(ctx.r28.u32, 23, xer);
	// blt cr6,0x823061e8
	if (cr6.lt) goto loc_823061E8;
	// mr r31,r27
	ctx.r31.u64 = ctx.r27.u64;
loc_823062C0:
	// addi r9,r25,-240
	ctx.r9.s64 = ctx.r25.s64 + -240;
	// rlwinm r10,r31,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 3) & 0xFFFFFFF8;
	// addi r11,r31,158
	ctx.r11.s64 = ctx.r31.s64 + 158;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r9,r11,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// li r5,16
	ctx.r5.s64 = 16;
	// add r8,r11,r9
	ctx.r8.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r8,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// lbz r9,4(r10)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + 4);
	// lwz r4,0(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// add r11,r11,r24
	ctx.r11.u64 = ctx.r11.u64 + ctx.r24.u64;
	// addi r3,r11,4
	ctx.r3.s64 = ctx.r11.s64 + 4;
	// stw r27,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r27.u32);
	// sth r27,36(r11)
	REX_STORE_U16(ctx.r11.u32 + 36, ctx.r27.u16);
	// stb r9,38(r11)
	REX_STORE_U8(ctx.r11.u32 + 38, ctx.r9.u8);
	// bl 0x8278ef98
	ctx.lr = 0x82306300;
	sub_8278EF98(ctx, base);
	// addi r6,r31,1
	ctx.r6.s64 = ctx.r31.s64 + 1;
	// clrlwi r31,r6,24
	ctx.r31.u64 = ctx.r6.u32 & 0xFF;
	// cmplwi cr6,r31,30
	cr6.Compare<u32>(ctx.r31.u32, 30, xer);
	// blt cr6,0x823062c0
	if (cr6.lt) goto loc_823062C0;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8231C468) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8231C470;
	__savegprlr_29(ctx, base);
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03a70
	ctx.lr = 0x8231C478;
	__savefpr_26(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lbz r11,3851(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 3851);
	// cmplwi cr6,r11,8
	cr6.Compare<u32>(ctx.r11.u32, 8, xer);
	// bge cr6,0x8231c4a4
	if (!cr6.lt) goto loc_8231C4A4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stb r11,3851(r31)
	REX_STORE_U8(ctx.r31.u32 + 3851, ctx.r11.u8);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03abc
	ctx.lr = 0x8231C4A0;
	__restfpr_26(ctx, base);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_8231C4A4:
	// lis r30,-31984
	ctx.r30.s64 = -2096103424;
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
	// rlwinm r9,r11,0,16,16
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x8000;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// addi r10,r11,-400
	ctx.r10.s64 = ctx.r11.s64 + -400;
	// beq cr6,0x8231c4c8
	if (cr6.eq) goto loc_8231C4C8;
	// lfs f26,1460(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 1460);
	ctx.f26.f64 = f64(temp.f32);
	// b 0x8231c4d0
	goto loc_8231C4D0;
loc_8231C4C8:
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// lfs f26,22020(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22020);
	ctx.f26.f64 = f64(temp.f32);
loc_8231C4D0:
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// li r8,840
	ctx.r8.s64 = 840;
	// bne cr6,0x8231c4e0
	if (!cr6.eq) goto loc_8231C4E0;
	// li r8,210
	ctx.r8.s64 = 210;
loc_8231C4E0:
	// li r29,0
	ctx.r29.s64 = 0;
	// stb r29,3837(r31)
	REX_STORE_U8(ctx.r31.u32 + 3837, ctx.r29.u8);
	// stb r29,3838(r31)
	REX_STORE_U8(ctx.r31.u32 + 3838, ctx.r29.u8);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
	// rlwinm r9,r11,0,18,18
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2000;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x8231c71c
	if (cr6.eq) goto loc_8231C71C;
	// clrlwi r8,r11,31
	ctx.r8.u64 = ctx.r11.u32 & 0x1;
	// lfs f11,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// lis r9,-32232
	ctx.r9.s64 = -2112356352;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// lis r5,-32229
	ctx.r5.s64 = -2112159744;
	// addi r9,r9,-5900
	ctx.r9.s64 = ctx.r9.s64 + -5900;
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// lfs f12,28156(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 28156);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f9,-5680(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -5680);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f10,-11976(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + -11976);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f13,-11980(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -11980);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f8,-14508(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -14508);
	ctx.f8.f64 = f64(temp.f32);
	// beq cr6,0x8231c5b4
	if (cr6.eq) goto loc_8231C5B4;
	// lis r6,0
	ctx.r6.s64 = 0;
	// lwz r7,3812(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r5,r6,57032
	ctx.r5.u64 = ctx.r6.u64 | 57032;
	// lhzx r4,r7,r5
	ctx.r4.u64 = REX_LOAD_U16(ctx.r7.u32 + ctx.r5.u32);
	// extsw r3,r4
	ctx.r3.s64 = ctx.r4.s32;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f7,f0
	ctx.f7.f64 = f64(ctx.f0.s64);
	// frsp f6,f7
	ctx.f6.f64 = f64(f32(ctx.f7.f64));
	// fmuls f0,f6,f8
	ctx.f0.f64 = f64(f32(ctx.f6.f64 * ctx.f8.f64));
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// ble cr6,0x8231c570
	if (!cr6.gt) goto loc_8231C570;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
	// b 0x8231c57c
	goto loc_8231C57C;
loc_8231C570:
	// fcmpu cr6,f0,f9
	cr6.Compare(ctx.f0.f64, ctx.f9.f64);
	// bge cr6,0x8231c57c
	if (!cr6.lt) goto loc_8231C57C;
	// fmr f0,f9
	ctx.f0.f64 = ctx.f9.f64;
loc_8231C57C:
	// fmuls f5,f0,f26
	ctx.f5.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// lfs f4,48(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 48);
	ctx.f4.f64 = f64(temp.f32);
	// fnmsubs f3,f5,f12,f4
	ctx.f3.f64 = f64(f32(-std::fma(ctx.f5.f64, ctx.f12.f64, -ctx.f4.f64)));
	// stfs f3,48(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// fmr f0,f3
	ctx.f0.f64 = ctx.f3.f64;
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x8231c5a0
	if (!cr6.gt) goto loc_8231C5A0;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
	// b 0x8231c5ac
	goto loc_8231C5AC;
loc_8231C5A0:
	// fcmpu cr6,f0,f10
	cr6.Compare(ctx.f0.f64, ctx.f10.f64);
	// bge cr6,0x8231c5ac
	if (!cr6.lt) goto loc_8231C5AC;
	// fmr f0,f10
	ctx.f0.f64 = ctx.f10.f64;
loc_8231C5AC:
	// stfs f0,48(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231C5B4:
	// rlwinm r10,r11,0,30,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x8231c63c
	if (cr6.eq) goto loc_8231C63C;
	// lis r8,0
	ctx.r8.s64 = 0;
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r7,r8,57034
	ctx.r7.u64 = ctx.r8.u64 | 57034;
	// lhzx r6,r9,r7
	ctx.r6.u64 = REX_LOAD_U16(ctx.r9.u32 + ctx.r7.u32);
	// extsw r5,r6
	ctx.r5.s64 = ctx.r6.s32;
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// lfd f2,80(r1)
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f1,f2
	ctx.f1.f64 = f64(ctx.f2.s64);
	// frsp f0,f1
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// fmuls f0,f0,f8
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f8.f64));
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// ble cr6,0x8231c5f8
	if (!cr6.gt) goto loc_8231C5F8;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
	// b 0x8231c604
	goto loc_8231C604;
loc_8231C5F8:
	// fcmpu cr6,f0,f9
	cr6.Compare(ctx.f0.f64, ctx.f9.f64);
	// bge cr6,0x8231c604
	if (!cr6.lt) goto loc_8231C604;
	// fmr f0,f9
	ctx.f0.f64 = ctx.f9.f64;
loc_8231C604:
	// fmuls f7,f0,f26
	ctx.f7.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// lfs f6,48(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 48);
	ctx.f6.f64 = f64(temp.f32);
	// fmadds f5,f7,f12,f6
	ctx.f5.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f12.f64, ctx.f6.f64)));
	// stfs f5,48(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// fmr f0,f5
	ctx.f0.f64 = ctx.f5.f64;
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x8231c628
	if (!cr6.gt) goto loc_8231C628;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
	// b 0x8231c634
	goto loc_8231C634;
loc_8231C628:
	// fcmpu cr6,f0,f10
	cr6.Compare(ctx.f0.f64, ctx.f10.f64);
	// bge cr6,0x8231c634
	if (!cr6.lt) goto loc_8231C634;
	// fmr f0,f10
	ctx.f0.f64 = ctx.f10.f64;
loc_8231C634:
	// stfs f0,48(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231C63C:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// rlwinm r4,r11,0,29,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x4;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// lfs f13,-11984(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11984);
	ctx.f13.f64 = f64(temp.f32);
	// beq cr6,0x8231c6a8
	if (cr6.eq) goto loc_8231C6A8;
	// lis r11,0
	ctx.r11.s64 = 0;
	// lwz r3,3812(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r10,r11,57036
	ctx.r10.u64 = ctx.r11.u64 | 57036;
	// lhzx r9,r3,r10
	ctx.r9.u64 = REX_LOAD_U16(ctx.r3.u32 + ctx.r10.u32);
	// extsw r8,r9
	ctx.r8.s64 = ctx.r9.s32;
	// std r8,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r8.u64);
	// lfd f4,80(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// frsp f2,f3
	ctx.f2.f64 = f64(f32(ctx.f3.f64));
	// fmuls f0,f2,f8
	ctx.f0.f64 = f64(f32(ctx.f2.f64 * ctx.f8.f64));
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// ble cr6,0x8231c688
	if (!cr6.gt) goto loc_8231C688;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
	// b 0x8231c694
	goto loc_8231C694;
loc_8231C688:
	// fcmpu cr6,f0,f9
	cr6.Compare(ctx.f0.f64, ctx.f9.f64);
	// bge cr6,0x8231c694
	if (!cr6.lt) goto loc_8231C694;
	// fmr f0,f9
	ctx.f0.f64 = ctx.f9.f64;
loc_8231C694:
	// fmuls f1,f0,f26
	ctx.f1.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// lfs f0,52(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 52);
	ctx.f0.f64 = f64(temp.f32);
	// fmadds f12,f1,f13,f0
	ctx.f12.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f13.f64, ctx.f0.f64)));
	// stfs f12,52(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231C6A8:
	// rlwinm r7,r11,0,28,28
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x8;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq cr6,0x8231d1e0
	if (cr6.eq) goto loc_8231D1E0;
	// lis r5,0
	ctx.r5.s64 = 0;
	// lwz r6,3812(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r4,r5,57038
	ctx.r4.u64 = ctx.r5.u64 | 57038;
	// lhzx r3,r6,r4
	ctx.r3.u64 = REX_LOAD_U16(ctx.r6.u32 + ctx.r4.u32);
	// extsw r11,r3
	ctx.r11.s64 = ctx.r3.s32;
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lfd f10,80(r1)
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f7,f10
	ctx.f7.f64 = f64(ctx.f10.s64);
	// frsp f6,f7
	ctx.f6.f64 = f64(f32(ctx.f7.f64));
	// fmuls f0,f6,f8
	ctx.f0.f64 = f64(f32(ctx.f6.f64 * ctx.f8.f64));
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// ble cr6,0x8231c6fc
	if (!cr6.gt) goto loc_8231C6FC;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
	// lfs f4,52(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 52);
	ctx.f4.f64 = f64(temp.f32);
	// fmuls f5,f0,f26
	ctx.f5.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// fnmsubs f3,f5,f13,f4
	ctx.f3.f64 = f64(f32(-std::fma(ctx.f5.f64, ctx.f13.f64, -ctx.f4.f64)));
	// stfs f3,52(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// b 0x8231d1e0
	goto loc_8231D1E0;
loc_8231C6FC:
	// fcmpu cr6,f0,f9
	cr6.Compare(ctx.f0.f64, ctx.f9.f64);
	// bge cr6,0x8231c708
	if (!cr6.lt) goto loc_8231C708;
	// fmr f0,f9
	ctx.f0.f64 = ctx.f9.f64;
loc_8231C708:
	// fmuls f5,f0,f26
	ctx.f5.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// lfs f4,52(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 52);
	ctx.f4.f64 = f64(temp.f32);
	// fnmsubs f3,f5,f13,f4
	ctx.f3.f64 = f64(f32(-std::fma(ctx.f5.f64, ctx.f13.f64, -ctx.f4.f64)));
	// stfs f3,52(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// b 0x8231d1e0
	goto loc_8231D1E0;
loc_8231C71C:
	// rlwinm r9,r11,0,19,19
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x1000;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x8231cac8
	if (cr6.eq) goto loc_8231CAC8;
	// li r11,1
	ctx.r11.s64 = 1;
	// lfs f29,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f29.f64 = f64(temp.f32);
	// lis r9,-32232
	ctx.r9.s64 = -2112356352;
	// addi r9,r9,-5900
	ctx.r9.s64 = ctx.r9.s64 + -5900;
	// stb r11,3837(r31)
	REX_STORE_U8(ctx.r31.u32 + 3837, ctx.r11.u8);
	// stb r11,3838(r31)
	REX_STORE_U8(ctx.r31.u32 + 3838, ctx.r11.u8);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
	// lfs f28,-5680(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -5680);
	ctx.f28.f64 = f64(temp.f32);
	// clrlwi r8,r11,31
	ctx.r8.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// lfs f27,-14508(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -14508);
	ctx.f27.f64 = f64(temp.f32);
	// beq cr6,0x8231c7b0
	if (cr6.eq) goto loc_8231C7B0;
	// lis r6,0
	ctx.r6.s64 = 0;
	// lwz r7,3812(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r5,r6,57032
	ctx.r5.u64 = ctx.r6.u64 | 57032;
	// lhzx r4,r7,r5
	ctx.r4.u64 = REX_LOAD_U16(ctx.r7.u32 + ctx.r5.u32);
	// extsw r3,r4
	ctx.r3.s64 = ctx.r4.s32;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// lfd f2,80(r1)
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f1,f2
	ctx.f1.f64 = f64(ctx.f2.s64);
	// frsp f0,f1
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// fmuls f0,f0,f27
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231c794
	if (!cr6.gt) goto loc_8231C794;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231c7a0
	goto loc_8231C7A0;
loc_8231C794:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231c7a0
	if (!cr6.lt) goto loc_8231C7A0;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231C7A0:
	// lfs f13,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f13.f64 = f64(temp.f32);
	// fmadds f12,f0,f26,f13
	ctx.f12.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f26.f64, ctx.f13.f64)));
	// stfs f12,20(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231C7B0:
	// rlwinm r10,r11,0,30,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x8231c810
	if (cr6.eq) goto loc_8231C810;
	// lis r8,0
	ctx.r8.s64 = 0;
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r7,r8,57034
	ctx.r7.u64 = ctx.r8.u64 | 57034;
	// lhzx r6,r9,r7
	ctx.r6.u64 = REX_LOAD_U16(ctx.r9.u32 + ctx.r7.u32);
	// extsw r5,r6
	ctx.r5.s64 = ctx.r6.s32;
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// fmuls f0,f9,f27
	ctx.f0.f64 = f64(f32(ctx.f9.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231c7f4
	if (!cr6.gt) goto loc_8231C7F4;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231c800
	goto loc_8231C800;
loc_8231C7F4:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231c800
	if (!cr6.lt) goto loc_8231C800;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231C800:
	// lfs f8,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f8.f64 = f64(temp.f32);
	// fnmsubs f7,f0,f26,f8
	ctx.f7.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f26.f64, -ctx.f8.f64)));
	// stfs f7,20(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231C810:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// rlwinm r4,r11,0,29,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x4;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// lfs f30,-14124(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14124);
	ctx.f30.f64 = f64(temp.f32);
	// beq cr6,0x8231c8d0
	if (cr6.eq) goto loc_8231C8D0;
	// lis r11,0
	ctx.r11.s64 = 0;
	// lwz r3,3812(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r10,r11,57036
	ctx.r10.u64 = ctx.r11.u64 | 57036;
	// lhzx r9,r3,r10
	ctx.r9.u64 = REX_LOAD_U16(ctx.r3.u32 + ctx.r10.u32);
	// extsw r8,r9
	ctx.r8.s64 = ctx.r9.s32;
	// std r8,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r8.u64);
	// lfd f6,80(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// frsp f4,f5
	ctx.f4.f64 = f64(f32(ctx.f5.f64));
	// fmuls f0,f4,f27
	ctx.f0.f64 = f64(f32(ctx.f4.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231c85c
	if (!cr6.gt) goto loc_8231C85C;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231c868
	goto loc_8231C868;
loc_8231C85C:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231c868
	if (!cr6.lt) goto loc_8231C868;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231C868:
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// fmuls f31,f0,f26
	ctx.f31.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// extsw r7,r11
	ctx.r7.s64 = ctx.r11.s32;
	// std r7,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r7.u64);
	// lfd f3,80(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// frsp f1,f2
	ctx.f1.f64 = f64(f32(ctx.f2.f64));
	// fmuls f1,f1,f30
	ctx.f1.f64 = f64(f32(ctx.f1.f64 * ctx.f30.f64));
	// bl 0x82a00208
	ctx.lr = 0x8231C88C;
	sub_82A00208(ctx, base);
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lfs f13,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f13.f64 = f64(temp.f32);
	// extsw r6,r11
	ctx.r6.s64 = ctx.r11.s32;
	// std r6,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r6.u64);
	// fnmsubs f12,f0,f31,f13
	ctx.f12.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f31.f64, -ctx.f13.f64)));
	// stfs f12,16(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// fmuls f1,f9,f30
	ctx.f1.f64 = f64(f32(ctx.f9.f64 * ctx.f30.f64));
	// bl 0x82a00130
	ctx.lr = 0x8231C8BC;
	sub_82A00130(ctx, base);
	// frsp f8,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f8.f64 = f64(f32(ctx.f1.f64));
	// lfs f7,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f7.f64 = f64(temp.f32);
	// fmadds f6,f8,f31,f7
	ctx.f6.f64 = f64(f32(std::fma(ctx.f8.f64, ctx.f31.f64, ctx.f7.f64)));
	// stfs f6,24(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231C8D0:
	// rlwinm r5,r11,0,28,28
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x8;
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x8231c988
	if (cr6.eq) goto loc_8231C988;
	// lis r3,0
	ctx.r3.s64 = 0;
	// lwz r4,3812(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r11,r3,57038
	ctx.r11.u64 = ctx.r3.u64 | 57038;
	// lhzx r10,r4,r11
	ctx.r10.u64 = REX_LOAD_U16(ctx.r4.u32 + ctx.r11.u32);
	// extsw r9,r10
	ctx.r9.s64 = ctx.r10.s32;
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lfd f5,80(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// frsp f3,f4
	ctx.f3.f64 = f64(f32(ctx.f4.f64));
	// fmuls f0,f3,f27
	ctx.f0.f64 = f64(f32(ctx.f3.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231c914
	if (!cr6.gt) goto loc_8231C914;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231c920
	goto loc_8231C920;
loc_8231C914:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231c920
	if (!cr6.lt) goto loc_8231C920;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231C920:
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// fmuls f31,f0,f26
	ctx.f31.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// extsw r8,r11
	ctx.r8.s64 = ctx.r11.s32;
	// std r8,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r8.u64);
	// lfd f2,80(r1)
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f1,f2
	ctx.f1.f64 = f64(ctx.f2.s64);
	// frsp f0,f1
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// fmuls f1,f0,f30
	ctx.f1.f64 = f64(f32(ctx.f0.f64 * ctx.f30.f64));
	// bl 0x82a00208
	ctx.lr = 0x8231C944;
	sub_82A00208(ctx, base);
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lfs f12,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f12.f64 = f64(temp.f32);
	// extsw r7,r11
	ctx.r7.s64 = ctx.r11.s32;
	// std r7,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r7.u64);
	// fmadds f11,f13,f31,f12
	ctx.f11.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f31.f64, ctx.f12.f64)));
	// stfs f11,16(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lfd f10,80(r1)
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f9,f10
	ctx.f9.f64 = f64(ctx.f10.s64);
	// frsp f8,f9
	ctx.f8.f64 = f64(f32(ctx.f9.f64));
	// fmuls f1,f8,f30
	ctx.f1.f64 = f64(f32(ctx.f8.f64 * ctx.f30.f64));
	// bl 0x82a00130
	ctx.lr = 0x8231C974;
	sub_82A00130(ctx, base);
	// frsp f7,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f7.f64 = f64(f32(ctx.f1.f64));
	// lfs f6,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f6.f64 = f64(temp.f32);
	// fnmsubs f5,f7,f31,f6
	ctx.f5.f64 = f64(f32(-std::fma(ctx.f7.f64, ctx.f31.f64, -ctx.f6.f64)));
	// stfs f5,24(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231C988:
	// rlwinm r6,r11,0,24,24
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x8231ca40
	if (cr6.eq) goto loc_8231CA40;
	// lis r4,0
	ctx.r4.s64 = 0;
	// lwz r5,3812(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r3,r4,57040
	ctx.r3.u64 = ctx.r4.u64 | 57040;
	// lhzx r11,r5,r3
	ctx.r11.u64 = REX_LOAD_U16(ctx.r5.u32 + ctx.r3.u32);
	// extsw r10,r11
	ctx.r10.s64 = ctx.r11.s32;
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfd f4,80(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// frsp f2,f3
	ctx.f2.f64 = f64(f32(ctx.f3.f64));
	// fmuls f0,f2,f27
	ctx.f0.f64 = f64(f32(ctx.f2.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231c9cc
	if (!cr6.gt) goto loc_8231C9CC;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231c9d8
	goto loc_8231C9D8;
loc_8231C9CC:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231c9d8
	if (!cr6.lt) goto loc_8231C9D8;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231C9D8:
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// fmuls f31,f0,f26
	ctx.f31.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// extsw r9,r11
	ctx.r9.s64 = ctx.r11.s32;
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lfd f1,80(r1)
	ctx.f1.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f0,f1
	ctx.f0.f64 = f64(ctx.f1.s64);
	// frsp f13,f0
	ctx.f13.f64 = f64(f32(ctx.f0.f64));
	// fmuls f1,f13,f30
	ctx.f1.f64 = f64(f32(ctx.f13.f64 * ctx.f30.f64));
	// bl 0x82a00130
	ctx.lr = 0x8231C9FC;
	sub_82A00130(ctx, base);
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// frsp f12,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f12.f64 = f64(f32(ctx.f1.f64));
	// lfs f11,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f11.f64 = f64(temp.f32);
	// extsw r8,r11
	ctx.r8.s64 = ctx.r11.s32;
	// std r8,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r8.u64);
	// fnmsubs f10,f12,f31,f11
	ctx.f10.f64 = f64(f32(-std::fma(ctx.f12.f64, ctx.f31.f64, -ctx.f11.f64)));
	// stfs f10,16(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lfd f9,80(r1)
	ctx.f9.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f8,f9
	ctx.f8.f64 = f64(ctx.f9.s64);
	// frsp f7,f8
	ctx.f7.f64 = f64(f32(ctx.f8.f64));
	// fmuls f1,f7,f30
	ctx.f1.f64 = f64(f32(ctx.f7.f64 * ctx.f30.f64));
	// bl 0x82a00208
	ctx.lr = 0x8231CA2C;
	sub_82A00208(ctx, base);
	// frsp f6,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = f64(f32(ctx.f1.f64));
	// lfs f5,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f5.f64 = f64(temp.f32);
	// fnmsubs f4,f6,f31,f5
	ctx.f4.f64 = f64(f32(-std::fma(ctx.f6.f64, ctx.f31.f64, -ctx.f5.f64)));
	// stfs f4,24(r31)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231CA40:
	// rlwinm r7,r11,0,27,27
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x10;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq cr6,0x8231d1e0
	if (cr6.eq) goto loc_8231D1E0;
	// lis r5,0
	ctx.r5.s64 = 0;
	// lwz r6,3812(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r4,r5,57042
	ctx.r4.u64 = ctx.r5.u64 | 57042;
	// lhzx r3,r6,r4
	ctx.r3.u64 = REX_LOAD_U16(ctx.r6.u32 + ctx.r4.u32);
	// extsw r11,r3
	ctx.r11.s64 = ctx.r3.s32;
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lfd f3,80(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// frsp f1,f2
	ctx.f1.f64 = f64(f32(ctx.f2.f64));
	// fmuls f0,f1,f27
	ctx.f0.f64 = f64(f32(ctx.f1.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231ca84
	if (!cr6.gt) goto loc_8231CA84;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231ca90
	goto loc_8231CA90;
loc_8231CA84:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231ca90
	if (!cr6.lt) goto loc_8231CA90;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231CA90:
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// fmuls f31,f0,f26
	ctx.f31.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// extsw r10,r11
	ctx.r10.s64 = ctx.r11.s32;
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// fmuls f1,f12,f30
	ctx.f1.f64 = f64(f32(ctx.f12.f64 * ctx.f30.f64));
	// bl 0x82a00130
	ctx.lr = 0x8231CAB4;
	sub_82A00130(ctx, base);
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// extsw r9,r11
	ctx.r9.s64 = ctx.r11.s32;
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lfd f8,80(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// b 0x8231d1b0
	goto loc_8231D1B0;
loc_8231CAC8:
	// rlwinm r7,r11,0,25,25
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x40;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// bne cr6,0x8231ce24
	if (!cr6.eq) goto loc_8231CE24;
	// rlwinm r6,r11,0,26,26
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x20;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// bne cr6,0x8231ce24
	if (!cr6.eq) goto loc_8231CE24;
	// lis r9,-32232
	ctx.r9.s64 = -2112356352;
	// lfs f13,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// clrlwi r5,r11,31
	ctx.r5.u64 = ctx.r11.u32 & 0x1;
	// addi r7,r9,-5900
	ctx.r7.s64 = ctx.r9.s64 + -5900;
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// lfs f11,-5680(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -5680);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f9,-14508(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -14508);
	ctx.f9.f64 = f64(temp.f32);
	// beq cr6,0x8231cb80
	if (cr6.eq) goto loc_8231CB80;
	// lis r3,0
	ctx.r3.s64 = 0;
	// lwz r4,3812(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r11,r3,57032
	ctx.r11.u64 = ctx.r3.u64 | 57032;
	// lhzx r10,r4,r11
	ctx.r10.u64 = REX_LOAD_U16(ctx.r4.u32 + ctx.r11.u32);
	// extsw r9,r10
	ctx.r9.s64 = ctx.r10.s32;
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lfd f2,80(r1)
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f1,f2
	ctx.f1.f64 = f64(ctx.f2.s64);
	// frsp f0,f1
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// fmuls f0,f0,f9
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f9.f64));
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x8231cb3c
	if (!cr6.gt) goto loc_8231CB3C;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
	// b 0x8231cb48
	goto loc_8231CB48;
loc_8231CB3C:
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// bge cr6,0x8231cb48
	if (!cr6.lt) goto loc_8231CB48;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_8231CB48:
	// extsw r6,r8
	ctx.r6.s64 = ctx.r8.s32;
	// lwz r10,32(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// std r6,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r6.u64);
	// lfd f12,80(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f12
	ctx.f10.f64 = f64(ctx.f12.s64);
	// frsp f8,f10
	ctx.f8.f64 = f64(f32(ctx.f10.f64));
	// fmuls f7,f8,f0
	ctx.f7.f64 = f64(f32(ctx.f8.f64 * ctx.f0.f64));
	// fctiwz f6,f7
	ctx.f6.s64 = std::isnan(ctx.f7.f64) ? i64(INT_MIN) : (ctx.f7.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f7.f64));
	// stfiwx f6,0,r5
	REX_STORE_U32(ctx.r5.u32, ctx.f6.u32);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// add r4,r11,r10
	ctx.r4.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r4,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r4.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231CB80:
	// rlwinm r3,r11,0,30,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x8231cc08
	if (cr6.eq) goto loc_8231CC08;
	// lis r10,0
	ctx.r10.s64 = 0;
	// lwz r11,3812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r9,r10,57034
	ctx.r9.u64 = ctx.r10.u64 | 57034;
	// lhzx r6,r11,r9
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + ctx.r9.u32);
	// extsw r5,r6
	ctx.r5.s64 = ctx.r6.s32;
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// lfd f5,80(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// frsp f3,f4
	ctx.f3.f64 = f64(f32(ctx.f4.f64));
	// fmuls f0,f3,f9
	ctx.f0.f64 = f64(f32(ctx.f3.f64 * ctx.f9.f64));
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x8231cbc4
	if (!cr6.gt) goto loc_8231CBC4;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
	// b 0x8231cbd0
	goto loc_8231CBD0;
loc_8231CBC4:
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// bge cr6,0x8231cbd0
	if (!cr6.lt) goto loc_8231CBD0;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_8231CBD0:
	// extsw r4,r8
	ctx.r4.s64 = ctx.r8.s32;
	// lwz r11,32(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// std r4,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r4.u64);
	// lfd f2,80(r1)
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f1,f2
	ctx.f1.f64 = f64(ctx.f2.s64);
	// frsp f12,f1
	ctx.f12.f64 = f64(f32(ctx.f1.f64));
	// fmuls f10,f12,f0
	ctx.f10.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// fctiwz f8,f10
	ctx.f8.s64 = std::isnan(ctx.f10.f64) ? i64(INT_MIN) : (ctx.f10.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f10.f64));
	// stfiwx f8,0,r3
	REX_STORE_U32(ctx.r3.u32, ctx.f8.u32);
	// lwz r10,80(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// subf r9,r10,r11
	ctx.r9.u64 = ctx.r11.u64 - ctx.r10.u64;
	// stw r9,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r9.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231CC08:
	// rlwinm r6,r11,0,29,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x4;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x8231cc90
	if (cr6.eq) goto loc_8231CC90;
	// lis r4,0
	ctx.r4.s64 = 0;
	// lwz r5,3812(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r3,r4,57036
	ctx.r3.u64 = ctx.r4.u64 | 57036;
	// lhzx r11,r5,r3
	ctx.r11.u64 = REX_LOAD_U16(ctx.r5.u32 + ctx.r3.u32);
	// extsw r10,r11
	ctx.r10.s64 = ctx.r11.s32;
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfd f7,80(r1)
	ctx.f7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f6,f7
	ctx.f6.f64 = f64(ctx.f7.s64);
	// frsp f5,f6
	ctx.f5.f64 = f64(f32(ctx.f6.f64));
	// fmuls f0,f5,f9
	ctx.f0.f64 = f64(f32(ctx.f5.f64 * ctx.f9.f64));
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x8231cc4c
	if (!cr6.gt) goto loc_8231CC4C;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
	// b 0x8231cc58
	goto loc_8231CC58;
loc_8231CC4C:
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// bge cr6,0x8231cc58
	if (!cr6.lt) goto loc_8231CC58;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_8231CC58:
	// extsw r9,r8
	ctx.r9.s64 = ctx.r8.s32;
	// lwz r5,36(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lfd f4,80(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// frsp f2,f3
	ctx.f2.f64 = f64(f32(ctx.f3.f64));
	// fmuls f1,f2,f0
	ctx.f1.f64 = f64(f32(ctx.f2.f64 * ctx.f0.f64));
	// fctiwz f0,f1
	ctx.f0.s64 = std::isnan(ctx.f1.f64) ? i64(INT_MIN) : (ctx.f1.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f1.f64));
	// stfiwx f0,0,r6
	REX_STORE_U32(ctx.r6.u32, ctx.f0.u32);
	// lwz r4,80(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// subf r3,r4,r5
	ctx.r3.u64 = ctx.r5.u64 - ctx.r4.u64;
	// stw r3,36(r31)
	REX_STORE_U32(ctx.r31.u32 + 36, ctx.r3.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231CC90:
	// rlwinm r10,r11,0,28,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x8;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x8231cd18
	if (cr6.eq) goto loc_8231CD18;
	// lis r6,0
	ctx.r6.s64 = 0;
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r5,r6,57038
	ctx.r5.u64 = ctx.r6.u64 | 57038;
	// lhzx r4,r9,r5
	ctx.r4.u64 = REX_LOAD_U16(ctx.r9.u32 + ctx.r5.u32);
	// extsw r3,r4
	ctx.r3.s64 = ctx.r4.s32;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// lfd f12,80(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f12
	ctx.f10.f64 = f64(ctx.f12.s64);
	// frsp f8,f10
	ctx.f8.f64 = f64(f32(ctx.f10.f64));
	// fmuls f0,f8,f9
	ctx.f0.f64 = f64(f32(ctx.f8.f64 * ctx.f9.f64));
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x8231ccd4
	if (!cr6.gt) goto loc_8231CCD4;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
	// b 0x8231cce0
	goto loc_8231CCE0;
loc_8231CCD4:
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// bge cr6,0x8231cce0
	if (!cr6.lt) goto loc_8231CCE0;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_8231CCE0:
	// extsw r11,r8
	ctx.r11.s64 = ctx.r8.s32;
	// lwz r10,36(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lfd f7,80(r1)
	ctx.f7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f6,f7
	ctx.f6.f64 = f64(ctx.f7.s64);
	// frsp f5,f6
	ctx.f5.f64 = f64(f32(ctx.f6.f64));
	// fmuls f4,f5,f0
	ctx.f4.f64 = f64(f32(ctx.f5.f64 * ctx.f0.f64));
	// fctiwz f3,f4
	ctx.f3.s64 = std::isnan(ctx.f4.f64) ? i64(INT_MIN) : (ctx.f4.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f4.f64));
	// stfiwx f3,0,r9
	REX_STORE_U32(ctx.r9.u32, ctx.f3.u32);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r8,36(r31)
	REX_STORE_U32(ctx.r31.u32 + 36, ctx.r8.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231CD18:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f10,0(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 0);
	ctx.f10.f64 = f64(temp.f32);
	// rlwinm r6,r11,0,24,24
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// lfs f12,-11988(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11988);
	ctx.f12.f64 = f64(temp.f32);
	// beq cr6,0x8231cda4
	if (cr6.eq) goto loc_8231CDA4;
	// lis r4,0
	ctx.r4.s64 = 0;
	// lwz r5,3812(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r3,r4,57040
	ctx.r3.u64 = ctx.r4.u64 | 57040;
	// lhzx r11,r5,r3
	ctx.r11.u64 = REX_LOAD_U16(ctx.r5.u32 + ctx.r3.u32);
	// extsw r10,r11
	ctx.r10.s64 = ctx.r11.s32;
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfd f2,80(r1)
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f1,f2
	ctx.f1.f64 = f64(ctx.f2.s64);
	// frsp f0,f1
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// fmuls f0,f0,f9
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f9.f64));
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x8231cd68
	if (!cr6.gt) goto loc_8231CD68;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
	// b 0x8231cd74
	goto loc_8231CD74;
loc_8231CD68:
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// bge cr6,0x8231cd74
	if (!cr6.lt) goto loc_8231CD74;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_8231CD74:
	// lfs f8,44(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 44);
	ctx.f8.f64 = f64(temp.f32);
	// fnmsubs f0,f0,f26,f8
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f26.f64, -ctx.f8.f64)));
	// stfs f0,44(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// fcmpu cr6,f0,f12
	cr6.Compare(ctx.f0.f64, ctx.f12.f64);
	// ble cr6,0x8231cd8c
	if (!cr6.gt) goto loc_8231CD8C;
	// fmr f0,f12
	ctx.f0.f64 = ctx.f12.f64;
loc_8231CD8C:
	// stfs f0,44(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// fcmpu cr6,f0,f10
	cr6.Compare(ctx.f0.f64, ctx.f10.f64);
	// bge cr6,0x8231cd9c
	if (!cr6.lt) goto loc_8231CD9C;
	// fmr f0,f10
	ctx.f0.f64 = ctx.f10.f64;
loc_8231CD9C:
	// stfs f0,44(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231CDA4:
	// rlwinm r9,r11,0,27,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x10;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x8231d1e0
	if (cr6.eq) goto loc_8231D1E0;
	// lis r7,0
	ctx.r7.s64 = 0;
	// lwz r8,3812(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r6,r7,57042
	ctx.r6.u64 = ctx.r7.u64 | 57042;
	// lhzx r5,r8,r6
	ctx.r5.u64 = REX_LOAD_U16(ctx.r8.u32 + ctx.r6.u32);
	// extsw r4,r5
	ctx.r4.s64 = ctx.r5.s32;
	// std r4,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r4.u64);
	// lfd f7,80(r1)
	ctx.f7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f6,f7
	ctx.f6.f64 = f64(ctx.f7.s64);
	// frsp f5,f6
	ctx.f5.f64 = f64(f32(ctx.f6.f64));
	// fmuls f0,f5,f9
	ctx.f0.f64 = f64(f32(ctx.f5.f64 * ctx.f9.f64));
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x8231cde8
	if (!cr6.gt) goto loc_8231CDE8;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
	// b 0x8231cdf4
	goto loc_8231CDF4;
loc_8231CDE8:
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// bge cr6,0x8231cdf4
	if (!cr6.lt) goto loc_8231CDF4;
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
loc_8231CDF4:
	// lfs f4,44(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 44);
	ctx.f4.f64 = f64(temp.f32);
	// fmadds f0,f0,f26,f4
	ctx.f0.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f26.f64, ctx.f4.f64)));
	// stfs f0,44(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// fcmpu cr6,f0,f12
	cr6.Compare(ctx.f0.f64, ctx.f12.f64);
	// ble cr6,0x8231ce0c
	if (!cr6.gt) goto loc_8231CE0C;
	// fmr f0,f12
	ctx.f0.f64 = ctx.f12.f64;
loc_8231CE0C:
	// stfs f0,44(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// fcmpu cr6,f0,f10
	cr6.Compare(ctx.f0.f64, ctx.f10.f64);
	// bge cr6,0x8231ce1c
	if (!cr6.lt) goto loc_8231CE1C;
	// fmr f0,f10
	ctx.f0.f64 = ctx.f10.f64;
loc_8231CE1C:
	// stfs f0,44(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// b 0x8231d1e0
	goto loc_8231D1E0;
loc_8231CE24:
	// lis r9,-32232
	ctx.r9.s64 = -2112356352;
	// lfs f29,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f29.f64 = f64(temp.f32);
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// addi r9,r9,-5900
	ctx.r9.s64 = ctx.r9.s64 + -5900;
	// clrlwi r3,r11,31
	ctx.r3.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// lfs f27,-14508(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -14508);
	ctx.f27.f64 = f64(temp.f32);
	// lfs f28,-5680(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -5680);
	ctx.f28.f64 = f64(temp.f32);
	// beq cr6,0x8231ce9c
	if (cr6.eq) goto loc_8231CE9C;
	// lis r10,0
	ctx.r10.s64 = 0;
	// lwz r11,3812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r9,r10,57032
	ctx.r9.u64 = ctx.r10.u64 | 57032;
	// lhzx r8,r11,r9
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + ctx.r9.u32);
	// extsw r7,r8
	ctx.r7.s64 = ctx.r8.s32;
	// std r7,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r7.u64);
	// lfd f3,80(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// frsp f1,f2
	ctx.f1.f64 = f64(f32(ctx.f2.f64));
	// fmuls f0,f1,f27
	ctx.f0.f64 = f64(f32(ctx.f1.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231ce80
	if (!cr6.gt) goto loc_8231CE80;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231ce8c
	goto loc_8231CE8C;
loc_8231CE80:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231ce8c
	if (!cr6.lt) goto loc_8231CE8C;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231CE8C:
	// lfs f13,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f13.f64 = f64(temp.f32);
	// fmadds f12,f0,f26,f13
	ctx.f12.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f26.f64, ctx.f13.f64)));
	// stfs f12,20(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231CE9C:
	// rlwinm r6,r11,0,30,30
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x8231cefc
	if (cr6.eq) goto loc_8231CEFC;
	// lis r4,0
	ctx.r4.s64 = 0;
	// lwz r5,3812(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r3,r4,57034
	ctx.r3.u64 = ctx.r4.u64 | 57034;
	// lhzx r11,r5,r3
	ctx.r11.u64 = REX_LOAD_U16(ctx.r5.u32 + ctx.r3.u32);
	// extsw r10,r11
	ctx.r10.s64 = ctx.r11.s32;
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// fmuls f0,f9,f27
	ctx.f0.f64 = f64(f32(ctx.f9.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231cee0
	if (!cr6.gt) goto loc_8231CEE0;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231ceec
	goto loc_8231CEEC;
loc_8231CEE0:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231ceec
	if (!cr6.lt) goto loc_8231CEEC;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231CEEC:
	// lfs f8,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f8.f64 = f64(temp.f32);
	// fnmsubs f7,f0,f26,f8
	ctx.f7.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f26.f64, -ctx.f8.f64)));
	// stfs f7,20(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231CEFC:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// rlwinm r9,r11,0,29,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x4;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// lfs f30,-14124(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14124);
	ctx.f30.f64 = f64(temp.f32);
	// beq cr6,0x8231cfbc
	if (cr6.eq) goto loc_8231CFBC;
	// lis r7,0
	ctx.r7.s64 = 0;
	// lwz r8,3812(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r6,r7,57036
	ctx.r6.u64 = ctx.r7.u64 | 57036;
	// lhzx r5,r8,r6
	ctx.r5.u64 = REX_LOAD_U16(ctx.r8.u32 + ctx.r6.u32);
	// extsw r4,r5
	ctx.r4.s64 = ctx.r5.s32;
	// std r4,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r4.u64);
	// lfd f6,80(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// frsp f4,f5
	ctx.f4.f64 = f64(f32(ctx.f5.f64));
	// fmuls f0,f4,f27
	ctx.f0.f64 = f64(f32(ctx.f4.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231cf48
	if (!cr6.gt) goto loc_8231CF48;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231cf54
	goto loc_8231CF54;
loc_8231CF48:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231cf54
	if (!cr6.lt) goto loc_8231CF54;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231CF54:
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// fmuls f31,f0,f26
	ctx.f31.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// extsw r3,r11
	ctx.r3.s64 = ctx.r11.s32;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// lfd f3,80(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// frsp f1,f2
	ctx.f1.f64 = f64(f32(ctx.f2.f64));
	// fmuls f1,f1,f30
	ctx.f1.f64 = f64(f32(ctx.f1.f64 * ctx.f30.f64));
	// bl 0x82a00208
	ctx.lr = 0x8231CF78;
	sub_82A00208(ctx, base);
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lfs f13,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f13.f64 = f64(temp.f32);
	// extsw r11,r11
	ctx.r11.s64 = ctx.r11.s32;
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// fnmsubs f12,f0,f31,f13
	ctx.f12.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f31.f64, -ctx.f13.f64)));
	// stfs f12,16(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// fmuls f1,f9,f30
	ctx.f1.f64 = f64(f32(ctx.f9.f64 * ctx.f30.f64));
	// bl 0x82a00130
	ctx.lr = 0x8231CFA8;
	sub_82A00130(ctx, base);
	// frsp f8,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f8.f64 = f64(f32(ctx.f1.f64));
	// lfs f7,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f7.f64 = f64(temp.f32);
	// fmadds f6,f8,f31,f7
	ctx.f6.f64 = f64(f32(std::fma(ctx.f8.f64, ctx.f31.f64, ctx.f7.f64)));
	// stfs f6,24(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231CFBC:
	// rlwinm r10,r11,0,28,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x8;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x8231d074
	if (cr6.eq) goto loc_8231D074;
	// lis r8,0
	ctx.r8.s64 = 0;
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r7,r8,57038
	ctx.r7.u64 = ctx.r8.u64 | 57038;
	// lhzx r6,r9,r7
	ctx.r6.u64 = REX_LOAD_U16(ctx.r9.u32 + ctx.r7.u32);
	// extsw r5,r6
	ctx.r5.s64 = ctx.r6.s32;
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// lfd f5,80(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// frsp f3,f4
	ctx.f3.f64 = f64(f32(ctx.f4.f64));
	// fmuls f0,f3,f27
	ctx.f0.f64 = f64(f32(ctx.f3.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231d000
	if (!cr6.gt) goto loc_8231D000;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231d00c
	goto loc_8231D00C;
loc_8231D000:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231d00c
	if (!cr6.lt) goto loc_8231D00C;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231D00C:
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// fmuls f31,f0,f26
	ctx.f31.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// extsw r4,r11
	ctx.r4.s64 = ctx.r11.s32;
	// std r4,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r4.u64);
	// lfd f2,80(r1)
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f1,f2
	ctx.f1.f64 = f64(ctx.f2.s64);
	// frsp f0,f1
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// fmuls f1,f0,f30
	ctx.f1.f64 = f64(f32(ctx.f0.f64 * ctx.f30.f64));
	// bl 0x82a00208
	ctx.lr = 0x8231D030;
	sub_82A00208(ctx, base);
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lfs f12,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f12.f64 = f64(temp.f32);
	// extsw r3,r11
	ctx.r3.s64 = ctx.r11.s32;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// fmadds f11,f13,f31,f12
	ctx.f11.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f31.f64, ctx.f12.f64)));
	// stfs f11,16(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lfd f10,80(r1)
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f9,f10
	ctx.f9.f64 = f64(ctx.f10.s64);
	// frsp f8,f9
	ctx.f8.f64 = f64(f32(ctx.f9.f64));
	// fmuls f1,f8,f30
	ctx.f1.f64 = f64(f32(ctx.f8.f64 * ctx.f30.f64));
	// bl 0x82a00130
	ctx.lr = 0x8231D060;
	sub_82A00130(ctx, base);
	// frsp f7,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f7.f64 = f64(f32(ctx.f1.f64));
	// lfs f6,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f6.f64 = f64(temp.f32);
	// fnmsubs f5,f7,f31,f6
	ctx.f5.f64 = f64(f32(-std::fma(ctx.f7.f64, ctx.f31.f64, -ctx.f6.f64)));
	// stfs f5,24(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231D074:
	// rlwinm r10,r11,0,24,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x8231d12c
	if (cr6.eq) goto loc_8231D12C;
	// lis r8,0
	ctx.r8.s64 = 0;
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r7,r8,57040
	ctx.r7.u64 = ctx.r8.u64 | 57040;
	// lhzx r6,r9,r7
	ctx.r6.u64 = REX_LOAD_U16(ctx.r9.u32 + ctx.r7.u32);
	// extsw r5,r6
	ctx.r5.s64 = ctx.r6.s32;
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// lfd f4,80(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// frsp f2,f3
	ctx.f2.f64 = f64(f32(ctx.f3.f64));
	// fmuls f0,f2,f27
	ctx.f0.f64 = f64(f32(ctx.f2.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231d0b8
	if (!cr6.gt) goto loc_8231D0B8;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231d0c4
	goto loc_8231D0C4;
loc_8231D0B8:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231d0c4
	if (!cr6.lt) goto loc_8231D0C4;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231D0C4:
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// fmuls f31,f0,f26
	ctx.f31.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// extsw r4,r11
	ctx.r4.s64 = ctx.r11.s32;
	// std r4,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r4.u64);
	// lfd f1,80(r1)
	ctx.f1.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f0,f1
	ctx.f0.f64 = f64(ctx.f1.s64);
	// frsp f13,f0
	ctx.f13.f64 = f64(f32(ctx.f0.f64));
	// fmuls f1,f13,f30
	ctx.f1.f64 = f64(f32(ctx.f13.f64 * ctx.f30.f64));
	// bl 0x82a00130
	ctx.lr = 0x8231D0E8;
	sub_82A00130(ctx, base);
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// frsp f12,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f12.f64 = f64(f32(ctx.f1.f64));
	// lfs f11,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f11.f64 = f64(temp.f32);
	// extsw r3,r11
	ctx.r3.s64 = ctx.r11.s32;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// fnmsubs f10,f12,f31,f11
	ctx.f10.f64 = f64(f32(-std::fma(ctx.f12.f64, ctx.f31.f64, -ctx.f11.f64)));
	// stfs f10,16(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lfd f9,80(r1)
	ctx.f9.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f8,f9
	ctx.f8.f64 = f64(ctx.f9.s64);
	// frsp f7,f8
	ctx.f7.f64 = f64(f32(ctx.f8.f64));
	// fmuls f1,f7,f30
	ctx.f1.f64 = f64(f32(ctx.f7.f64 * ctx.f30.f64));
	// bl 0x82a00208
	ctx.lr = 0x8231D118;
	sub_82A00208(ctx, base);
	// frsp f6,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = f64(f32(ctx.f1.f64));
	// lfs f5,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f5.f64 = f64(temp.f32);
	// fnmsubs f4,f6,f31,f5
	ctx.f4.f64 = f64(f32(-std::fma(ctx.f6.f64, ctx.f31.f64, -ctx.f5.f64)));
	// stfs f4,24(r31)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// lwz r11,4576(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4576);
loc_8231D12C:
	// rlwinm r11,r11,0,27,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x10;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8231d1e0
	if (cr6.eq) goto loc_8231D1E0;
	// lis r9,0
	ctx.r9.s64 = 0;
	// lwz r10,3812(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// ori r8,r9,57042
	ctx.r8.u64 = ctx.r9.u64 | 57042;
	// lhzx r7,r10,r8
	ctx.r7.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r8.u32);
	// extsw r6,r7
	ctx.r6.s64 = ctx.r7.s32;
	// std r6,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r6.u64);
	// lfd f3,80(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// frsp f1,f2
	ctx.f1.f64 = f64(f32(ctx.f2.f64));
	// fmuls f0,f1,f27
	ctx.f0.f64 = f64(f32(ctx.f1.f64 * ctx.f27.f64));
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// ble cr6,0x8231d170
	if (!cr6.gt) goto loc_8231D170;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8231d17c
	goto loc_8231D17C;
loc_8231D170:
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// bge cr6,0x8231d17c
	if (!cr6.lt) goto loc_8231D17C;
	// fmr f0,f28
	ctx.f0.f64 = ctx.f28.f64;
loc_8231D17C:
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// fmuls f31,f0,f26
	ctx.f31.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// extsw r5,r11
	ctx.r5.s64 = ctx.r11.s32;
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// fmuls f1,f12,f30
	ctx.f1.f64 = f64(f32(ctx.f12.f64 * ctx.f30.f64));
	// bl 0x82a00130
	ctx.lr = 0x8231D1A0;
	sub_82A00130(ctx, base);
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// extsw r4,r11
	ctx.r4.s64 = ctx.r11.s32;
	// std r4,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r4.u64);
	// lfd f8,80(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
loc_8231D1B0:
	// fcfid f7,f8
	ctx.fpscr.DisableFlushMode();
	ctx.f7.f64 = f64(ctx.f8.s64);
	// lfs f10,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f10.f64 = f64(temp.f32);
	// frsp f11,f1
	ctx.f11.f64 = f64(f32(ctx.f1.f64));
	// frsp f6,f7
	ctx.f6.f64 = f64(f32(ctx.f7.f64));
	// fmadds f9,f11,f31,f10
	ctx.f9.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f31.f64, ctx.f10.f64)));
	// stfs f9,16(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// fmuls f1,f6,f30
	ctx.f1.f64 = f64(f32(ctx.f6.f64 * ctx.f30.f64));
	// bl 0x82a00208
	ctx.lr = 0x8231D1D0;
	sub_82A00208(ctx, base);
	// frsp f5,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f5.f64 = f64(f32(ctx.f1.f64));
	// lfs f4,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f4.f64 = f64(temp.f32);
	// fmadds f3,f5,f31,f4
	ctx.f3.f64 = f64(f32(std::fma(ctx.f5.f64, ctx.f31.f64, ctx.f4.f64)));
	// stfs f3,24(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
loc_8231D1E0:
	// lis r3,0
	ctx.r3.s64 = 0;
	// sth r29,32(r31)
	REX_STORE_U16(ctx.r31.u32 + 32, ctx.r29.u16);
	// lwz r11,32(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// ori r10,r3,32768
	ctx.r10.u64 = ctx.r3.u64 | 32768;
	// cmpw cr6,r11,r10
	cr6.Compare<i32>(ctx.r11.s32, ctx.r10.s32, xer);
	// ble cr6,0x8231d200
	if (!cr6.gt) goto loc_8231D200;
	// addis r9,r11,-1
	ctx.r9.s64 = ctx.r11.s64 + -65536;
	// stw r9,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r9.u32);
loc_8231D200:
	// lwz r11,32(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// cmpwi cr6,r11,16383
	cr6.Compare<i32>(ctx.r11.s32, 16383, xer);
	// ble cr6,0x8231d224
	if (!cr6.gt) goto loc_8231D224;
	// li r11,16383
	ctx.r11.s64 = 16383;
	// stw r11,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r11.u32);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03abc
	ctx.lr = 0x8231D220;
	__restfpr_26(ctx, base);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_8231D224:
	// cmpwi cr6,r11,-16383
	cr6.Compare<i32>(ctx.r11.s32, -16383, xer);
	// bge cr6,0x8231d230
	if (!cr6.lt) goto loc_8231D230;
	// li r11,-16383
	ctx.r11.s64 = -16383;
loc_8231D230:
	// stw r11,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r11.u32);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03abc
	ctx.lr = 0x8231D240;
	__restfpr_26(ctx, base);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823AD130) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc8
	ctx.lr = 0x823AD138;
	__savegprlr_16(ctx, base);
	// addi r12,r1,-136
	ctx.r12.s64 = ctx.r1.s64 + -136;
	// bl 0x82a03a54
	ctx.lr = 0x823AD140;
	__savefpr_19(ctx, base);
	// stwu r1,-432(r1)
	ea = -432 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// fmr f28,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f28.f64 = ctx.f1.f64;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// li r18,0
	ctx.r18.s64 = 0;
	// addi r11,r11,-29560
	ctx.r11.s64 = ctx.r11.s64 + -29560;
	// lbz r10,4362(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 4362);
	// lbzx r16,r10,r11
	ctx.r16.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r11.u32);
	// cmpwi cr6,r16,255
	cr6.Compare<i32>(ctx.r16.s32, 255, xer);
	// bne cr6,0x823ad1b4
	if (!cr6.eq) goto loc_823AD1B4;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// mr r8,r18
	ctx.r8.u64 = ctx.r18.u64;
	// addi r7,r11,-29564
	ctx.r7.s64 = ctx.r11.s64 + -29564;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// addi r9,r11,-29548
	ctx.r9.s64 = ctx.r11.s64 + -29548;
loc_823AD180:
	// lbzx r11,r10,r9
	ctx.r11.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r9.u32);
	// cmplwi cr6,r11,255
	cr6.Compare<u32>(ctx.r11.u32, 255, xer);
	// beq cr6,0x823ad198
	if (cr6.eq) goto loc_823AD198;
	// lbzx r6,r11,r7
	ctx.r6.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r7.u32);
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// bne cr6,0x823ad1b0
	if (!cr6.eq) goto loc_823AD1B0;
loc_823AD198:
	// addi r4,r10,1
	ctx.r4.s64 = ctx.r10.s64 + 1;
	// clrlwi r8,r4,24
	ctx.r8.u64 = ctx.r4.u32 & 0xFF;
	// mr r10,r8
	ctx.r10.u64 = ctx.r8.u64;
	// cmplwi cr6,r10,4
	cr6.Compare<u32>(ctx.r10.u32, 4, xer);
	// blt cr6,0x823ad180
	if (cr6.lt) goto loc_823AD180;
	// b 0x823ad1b4
	goto loc_823AD1B4;
loc_823AD1B0:
	// clrlwi r16,r8,24
	ctx.r16.u64 = ctx.r8.u32 & 0xFF;
loc_823AD1B4:
	// lis r7,-32217
	ctx.r7.s64 = -2111373312;
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// addi r23,r7,-21840
	ctx.r23.s64 = ctx.r7.s64 + -21840;
	// lis r7,-31996
	ctx.r7.s64 = -2096889856;
	// addi r8,r11,24660
	ctx.r8.s64 = ctx.r11.s64 + 24660;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// lis r9,-32251
	ctx.r9.s64 = -2113601536;
	// addi r31,r7,17280
	ctx.r31.s64 = ctx.r7.s64 + 17280;
	// lis r7,-32217
	ctx.r7.s64 = -2111373312;
	// lfs f0,3528(r8)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 3528);
	ctx.f0.f64 = f64(temp.f32);
	// addi r11,r11,-11580
	ctx.r11.s64 = ctx.r11.s64 + -11580;
	// lfs f25,492(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 492);
	ctx.f25.f64 = f64(temp.f32);
	// addi r10,r10,-32604
	ctx.r10.s64 = ctx.r10.s64 + -32604;
	// lfs f26,0(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 0);
	ctx.f26.f64 = f64(temp.f32);
	// addi r9,r9,-400
	ctx.r9.s64 = ctx.r9.s64 + -400;
	// fmuls f19,f28,f0
	ctx.f19.f64 = f64(f32(ctx.f28.f64 * ctx.f0.f64));
	// addi r19,r7,-21432
	ctx.r19.s64 = ctx.r7.s64 + -21432;
	// lis r7,-31996
	ctx.r7.s64 = -2096889856;
	// lfs f23,5680(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 5680);
	ctx.f23.f64 = f64(temp.f32);
	// mr r25,r18
	ctx.r25.u64 = ctx.r18.u64;
	// lfs f20,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f20.f64 = f64(temp.f32);
	// extsh r20,r5
	ctx.r20.s64 = ctx.r5.s16;
	// lfs f31,0(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 0);
	ctx.f31.f64 = f64(temp.f32);
	// mr r26,r18
	ctx.r26.u64 = ctx.r18.u64;
	// lfs f21,136(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 136);
	ctx.f21.f64 = f64(temp.f32);
	// addi r24,r7,1248
	ctx.r24.s64 = ctx.r7.s64 + 1248;
	// lfs f24,780(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 780);
	ctx.f24.f64 = f64(temp.f32);
	// li r21,40
	ctx.r21.s64 = 40;
	// lfs f22,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f22.f64 = f64(temp.f32);
	// li r22,-1
	ctx.r22.s64 = -1;
	// li r17,16
	ctx.r17.s64 = 16;
loc_823AD234:
	// mulli r11,r26,44
	ctx.r11.s64 = static_cast<i64>(ctx.r26.u64 * static_cast<u64>(44));
	// add r3,r20,r26
	ctx.r3.u64 = ctx.r20.u64 + ctx.r26.u64;
	// add r27,r11,r31
	ctx.r27.u64 = ctx.r11.u64 + ctx.r31.u64;
	// extsh r29,r3
	ctx.r29.s64 = ctx.r3.s16;
	// addi r30,r27,72
	ctx.r30.s64 = ctx.r27.s64 + 72;
	// rlwinm r11,r29,5,0,26
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 5) & 0xFFFFFFE0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// add r28,r11,r24
	ctx.r28.u64 = ctx.r11.u64 + ctx.r24.u64;
	// bl 0x8238dc48
	ctx.lr = 0x823AD258;
	sub_8238DC48(ctx, base);
	// lfs f0,0(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fctiwz f13,f0
	ctx.f13.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfd f13,112(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 112, ctx.f13.u64);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lhz r11,118(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 118);
	// sth r11,26(r30)
	REX_STORE_U16(ctx.r30.u32 + 26, ctx.r11.u16);
	// bl 0x823a8708
	ctx.lr = 0x823AD274;
	sub_823A8708(ctx, base);
	// extsb r10,r3
	ctx.r10.s64 = ctx.r3.s8;
	// cmpw cr6,r10,r26
	cr6.Compare<i32>(ctx.r10.s32, ctx.r26.s32, xer);
	// bne cr6,0x823ad300
	if (!cr6.eq) goto loc_823AD300;
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// cmpw cr6,r29,r11
	cr6.Compare<i32>(ctx.r29.s32, ctx.r11.s32, xer);
	// bge cr6,0x823ad300
	if (!cr6.lt) goto loc_823AD300;
	// extsh r3,r16
	ctx.r3.s64 = ctx.r16.s16;
	// bl 0x8278fdc8
	ctx.lr = 0x823AD294;
	sub_8278FDC8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x823ad300
	if (cr6.eq) goto loc_823AD300;
	// extsb r4,r25
	ctx.r4.s64 = ctx.r25.s8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823adc30
	ctx.lr = 0x823AD2A8;
	sub_823ADC30(ctx, base);
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x823ad2cc
	if (cr6.eq) goto loc_823AD2CC;
	// mr r11,r18
	ctx.r11.u64 = ctx.r18.u64;
	// fmr f3,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f3.f64 = ctx.f31.f64;
	// stw r11,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r11.u32);
	// stfs f3,8(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// b 0x823ad30c
	goto loc_823AD30C;
loc_823AD2CC:
	// lfs f0,8(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f3,f0,f23
	ctx.f3.f64 = f64(f32(ctx.f0.f64 + ctx.f23.f64));
	// stfs f3,8(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// fcmpu cr6,f3,f25
	cr6.Compare(ctx.f3.f64, ctx.f25.f64);
	// ble cr6,0x823ad2ec
	if (!cr6.gt) goto loc_823AD2EC;
	// fmr f3,f25
	ctx.f3.f64 = ctx.f25.f64;
	// stfs f3,8(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// b 0x823ad30c
	goto loc_823AD30C;
loc_823AD2EC:
	// fcmpu cr6,f3,f31
	cr6.Compare(ctx.f3.f64, ctx.f31.f64);
	// bge cr6,0x823ad30c
	if (!cr6.lt) goto loc_823AD30C;
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// stfs f3,8(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// b 0x823ad30c
	goto loc_823AD30C;
loc_823AD300:
	// lis r9,-32717
	ctx.r9.s64 = -2144141312;
	// fmr f3,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f3.f64 = ctx.f31.f64;
	// ori r9,r9,13107
	ctx.r9.u64 = ctx.r9.u64 | 13107;
loc_823AD30C:
	// li r4,1
	ctx.r4.s64 = 1;
	// fmr f4,f31
	ctx.f4.f64 = ctx.f31.f64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// fmr f1,f19
	ctx.f1.f64 = ctx.f19.f64;
	// bl 0x8238e5a0
	ctx.lr = 0x823AD324;
	sub_8238E5A0(ctx, base);
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// cmpw cr6,r11,r29
	cr6.Compare<i32>(ctx.r11.s32, ctx.r29.s32, xer);
	// ble cr6,0x823ad4a8
	if (!cr6.gt) goto loc_823AD4A8;
	// extsh r3,r16
	ctx.r3.s64 = ctx.r16.s16;
	// bl 0x8278fdc8
	ctx.lr = 0x823AD338;
	sub_8278FDC8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x823ad4a8
	if (cr6.eq) goto loc_823AD4A8;
	// lwz r11,24(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 24);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x823ad380
	if (cr6.eq) goto loc_823AD380;
	// lwz r7,28(r28)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r28.u32 + 28);
	// clrldi r8,r11,32
	ctx.r8.u64 = ctx.r11.u64 & 0xFFFFFFFF;
	// std r8,120(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 120, ctx.r8.u64);
	// std r7,128(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 128, ctx.r7.u64);
	// lfd f12,120(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 120);
	// lfd f11,128(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 128);
	// fcfid f10,f12
	ctx.fpscr.DisableFlushMode();
	ctx.f10.f64 = f64(ctx.f12.s64);
	// fcfid f9,f11
	ctx.f9.f64 = f64(ctx.f11.s64);
	// frsp f8,f10
	ctx.f8.f64 = f64(f32(ctx.f10.f64));
	// frsp f7,f9
	ctx.f7.f64 = f64(f32(ctx.f9.f64));
	// fdivs f6,f7,f8
	ctx.f6.f64 = f64(f32(ctx.f7.f64 / ctx.f8.f64));
	// fmuls f27,f6,f21
	ctx.f27.f64 = f64(f32(ctx.f6.f64 * ctx.f21.f64));
	// b 0x823ad384
	goto loc_823AD384;
loc_823AD380:
	// fmr f27,f20
	ctx.fpscr.DisableFlushMode();
	ctx.f27.f64 = ctx.f20.f64;
loc_823AD384:
	// lhz r11,516(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 516);
	// addi r5,r29,1
	ctx.r5.s64 = ctx.r29.s64 + 1;
	// mr r4,r23
	ctx.r4.u64 = ctx.r23.u64;
	// extsh r11,r11
	ctx.r11.s64 = ctx.r11.s16;
	// addi r3,r1,160
	ctx.r3.s64 = ctx.r1.s64 + 160;
	// subfic r6,r11,20
	xer.ca = ctx.r11.u32 <= 20;
	ctx.r6.u64 = static_cast<u64>(20) - ctx.r11.u64;
	// extsw r11,r11
	ctx.r11.s64 = ctx.r11.s32;
	// extsw r10,r6
	ctx.r10.s64 = ctx.r6.s32;
	// std r11,136(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 136, ctx.r11.u64);
	// std r10,144(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 144, ctx.r10.u64);
	// lfd f5,136(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 136);
	// lfd f4,144(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 144);
	// fcfid f3,f5
	ctx.f3.f64 = f64(ctx.f5.s64);
	// fcfid f2,f4
	ctx.f2.f64 = f64(ctx.f4.s64);
	// frsp f1,f3
	ctx.f1.f64 = f64(f32(ctx.f3.f64));
	// frsp f0,f2
	ctx.f0.f64 = f64(f32(ctx.f2.f64));
	// fmuls f30,f1,f26
	ctx.f30.f64 = f64(f32(ctx.f1.f64 * ctx.f26.f64));
	// fmuls f29,f0,f26
	ctx.f29.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// bl 0x8278fb80
	ctx.lr = 0x823AD3D0;
	sub_8278FB80(ctx, base);
	// lhz r8,26(r30)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r30.u32 + 26);
	// li r10,144
	ctx.r10.s64 = 144;
	// mr r9,r22
	ctx.r9.u64 = ctx.r22.u64;
	// fmr f3,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f3.f64 = ctx.f31.f64;
	// li r7,1
	ctx.r7.s64 = 1;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// extsh r6,r8
	ctx.r6.s64 = ctx.r8.s16;
	// fmr f1,f28
	ctx.f1.f64 = ctx.f28.f64;
	// li r5,100
	ctx.r5.s64 = 100;
	// stw r18,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r18.u32);
	// addi r4,r1,160
	ctx.r4.s64 = ctx.r1.s64 + 160;
	// sth r21,102(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 102, ctx.r21.u16);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8238db68
	ctx.lr = 0x823AD408;
	sub_8238DB68(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lbz r4,0(r28)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r28.u32 + 0);
	// bl 0x823ad850
	ctx.lr = 0x823AD414;
	sub_823AD850(ctx, base);
	// cmpwi cr6,r3,-1
	cr6.Compare<i32>(ctx.r3.s32, -1, xer);
	// beq cr6,0x823ad448
	if (cr6.eq) goto loc_823AD448;
	// lhz r7,98(r27)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r27.u32 + 98);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r4,116
	ctx.r4.s64 = 116;
	// fmr f4,f24
	ctx.fpscr.DisableFlushMode();
	ctx.f4.f64 = ctx.f24.f64;
	// extsh r5,r7
	ctx.r5.s64 = ctx.r7.s16;
	// fmr f3,f24
	ctx.f3.f64 = ctx.f24.f64;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// sth r18,94(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 94, ctx.r18.u16);
	// stb r17,87(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 87, ctx.r17.u8);
	// fmr f1,f28
	ctx.f1.f64 = ctx.f28.f64;
	// bl 0x8238d970
	ctx.lr = 0x823AD448;
	sub_8238D970(ctx, base);
loc_823AD448:
	// lhz r11,28(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 28);
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r7,4(r28)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
	// extsh r8,r11
	ctx.r8.s64 = ctx.r11.s16;
	// fmr f2,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// fmr f1,f28
	ctx.f1.f64 = ctx.f28.f64;
	// bl 0x823a98e0
	ctx.lr = 0x823AD468;
	sub_823A98E0(ctx, base);
	// li r9,0
	ctx.r9.s64 = 0;
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r8,28(r28)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r28.u32 + 28);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r7,24(r28)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r28.u32 + 24);
	// fmr f2,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// fmuls f1,f30,f28
	ctx.f1.f64 = f64(f32(ctx.f30.f64 * ctx.f28.f64));
	// bl 0x823a9980
	ctx.lr = 0x823AD488;
	sub_823A9980(ctx, base);
	// li r4,1
	ctx.r4.s64 = 1;
	// fmr f4,f29
	ctx.fpscr.DisableFlushMode();
	ctx.f4.f64 = ctx.f29.f64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// fmr f3,f27
	ctx.f3.f64 = ctx.f27.f64;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// fmr f1,f28
	ctx.f1.f64 = ctx.f28.f64;
	// bl 0x823a9a80
	ctx.lr = 0x823AD4A4;
	sub_823A9A80(ctx, base);
	// b 0x823ad4c4
	goto loc_823AD4C4;
loc_823AD4A8:
	// li r8,0
	ctx.r8.s64 = 0;
	// fmr f2,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// mr r7,r19
	ctx.r7.u64 = ctx.r19.u64;
	// fmuls f1,f28,f22
	ctx.f1.f64 = f64(f32(ctx.f28.f64 * ctx.f22.f64));
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x823a98e0
	ctx.lr = 0x823AD4C4;
	sub_823A98E0(ctx, base);
loc_823AD4C4:
	// addi r6,r26,1
	ctx.r6.s64 = ctx.r26.s64 + 1;
	// extsh r25,r6
	ctx.r25.s64 = ctx.r6.s16;
	// mr r26,r25
	ctx.r26.u64 = ctx.r25.u64;
	// cmpwi cr6,r26,10
	cr6.Compare<i32>(ctx.r26.s32, 10, xer);
	// blt cr6,0x823ad234
	if (cr6.lt) goto loc_823AD234;
	// addi r1,r1,432
	ctx.r1.s64 = ctx.r1.s64 + 432;
	// addi r12,r1,-136
	ctx.r12.s64 = ctx.r1.s64 + -136;
	// bl 0x82a03aa0
	ctx.lr = 0x823AD4E4;
	__restfpr_19(ctx, base);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823CCF10) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x823CCF18;
	__savegprlr_26(ctx, base);
	// stfd f30,-72(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -72, ctx.f30.u64);
	// stfd f31,-64(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -64, ctx.f31.u64);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// mr r27,r6
	ctx.r27.u64 = ctx.r6.u64;
	// lfs f31,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lfs f0,-11072(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11072);
	ctx.f0.f64 = f64(temp.f32);
	// mulli r10,r30,156
	ctx.r10.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(156));
	// stfs f31,40(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 40, temp.u32);
	// stfs f31,44(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r11,r11,15168
	ctx.r11.s64 = ctx.r11.s64 + 15168;
	// li r26,0
	ctx.r26.s64 = 0;
	// add r29,r10,r11
	ctx.r29.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x823ccfac
	if (!cr6.eq) goto loc_823CCFAC;
	// lbz r10,1(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// lwz r9,8(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// rotlwi r8,r10,1
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r10.u32, 1);
	// subf r3,r8,r9
	ctx.r3.u64 = ctx.r9.u64 - ctx.r8.u64;
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bge cr6,0x823ccf8c
	if (!cr6.lt) goto loc_823CCF8C;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
loc_823CCF8C:
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// li r4,20
	ctx.r4.s64 = 20;
	// bl 0x823ccb48
	ctx.lr = 0x823CCF9C;
	sub_823CCB48(ctx, base);
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// stfs f1,40(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 40, temp.u32);
	// lfs f0,29168(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29168);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,48(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
loc_823CCFAC:
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lwz r11,-23428(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -23428);
	// cmpwi cr6,r11,17
	cr6.Compare<i32>(ctx.r11.s32, 17, xer);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// addi r9,r11,24660
	ctx.r9.s64 = ctx.r11.s64 + 24660;
	// ble cr6,0x823cd000
	if (!cr6.gt) goto loc_823CD000;
	// lbz r7,56(r31)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r31.u32 + 56);
	// cmplwi cr6,r7,128
	cr6.Compare<u32>(ctx.r7.u32, 128, xer);
	// blt cr6,0x823ccfdc
	if (cr6.lt) goto loc_823CCFDC;
	// li r6,2
	ctx.r6.s64 = 2;
	// sth r26,58(r31)
	REX_STORE_U16(ctx.r31.u32 + 58, ctx.r26.u16);
	// stb r6,56(r31)
	REX_STORE_U8(ctx.r31.u32 + 56, ctx.r6.u8);
loc_823CCFDC:
	// lfs f0,48(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 48);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// ble cr6,0x823ccff8
	if (!cr6.gt) goto loc_823CCFF8;
	// lfs f13,-560(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -560);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// stfs f0,48(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// b 0x823cd014
	goto loc_823CD014;
loc_823CCFF8:
	// stfs f31,48(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// b 0x823cd014
	goto loc_823CD014;
loc_823CD000:
	// lbz r5,56(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 56);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// bne cr6,0x823cd014
	if (!cr6.eq) goto loc_823CD014;
	// li r4,-1
	ctx.r4.s64 = -1;
	// stb r4,56(r31)
	REX_STORE_U8(ctx.r31.u32 + 56, ctx.r4.u8);
loc_823CD014:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r10,-13249(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + -13249);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// bne cr6,0x823cd04c
	if (!cr6.eq) goto loc_823CD04C;
	// lbz r3,56(r31)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r31.u32 + 56);
	// extsb r11,r3
	ctx.r11.s64 = ctx.r3.s8;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// lwz r11,52(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
	// addi r8,r11,1
	ctx.r8.s64 = ctx.r11.s64 + 1;
	// stw r8,52(r31)
	REX_STORE_U32(ctx.r31.u32 + 52, ctx.r8.u32);
	// ble cr6,0x823cd04c
	if (!cr6.gt) goto loc_823CD04C;
	// lhz r11,58(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 58);
	// addi r6,r11,1
	ctx.r6.s64 = ctx.r11.s64 + 1;
	// sth r6,58(r31)
	REX_STORE_U16(ctx.r31.u32 + 58, ctx.r6.u16);
loc_823CD04C:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r4,26682(r11)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r11.u32 + 26682);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// addi r28,r11,-32604
	ctx.r28.s64 = ctx.r11.s64 + -32604;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// lfs f30,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f30.f64 = f64(temp.f32);
	// beq cr6,0x823cd11c
	if (cr6.eq) goto loc_823CD11C;
	// lbz r11,33(r29)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r29.u32 + 33);
	// lbz r8,2(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 2);
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// cmplw cr6,r8,r3
	cr6.Compare<u32>(ctx.r8.u32, ctx.r3.u32, xer);
	// beq cr6,0x823cd088
	if (cr6.eq) goto loc_823CD088;
	// stb r11,2(r31)
	REX_STORE_U8(ctx.r31.u32 + 2, ctx.r11.u8);
	// stb r26,6(r31)
	REX_STORE_U8(ctx.r31.u32 + 6, ctx.r26.u8);
loc_823CD088:
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// bne cr6,0x823cd09c
	if (!cr6.eq) goto loc_823CD09C;
	// lbz r11,6(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 6);
	// addi r6,r11,1
	ctx.r6.s64 = ctx.r11.s64 + 1;
	// stb r6,6(r31)
	REX_STORE_U8(ctx.r31.u32 + 6, ctx.r6.u8);
loc_823CD09C:
	// lbz r4,6(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 6);
	// extsb r3,r4
	ctx.r3.s64 = ctx.r4.s8;
	// cmpwi cr6,r3,20
	cr6.Compare<i32>(ctx.r3.s32, 20, xer);
	// ble cr6,0x823cd0b4
	if (!cr6.gt) goto loc_823CD0B4;
	// li r11,20
	ctx.r11.s64 = 20;
	// stb r11,6(r31)
	REX_STORE_U8(ctx.r31.u32 + 6, ctx.r11.u8);
loc_823CD0B4:
	// cmpwi cr6,r27,0
	cr6.Compare<i32>(ctx.r27.s32, 0, xer);
	// bne cr6,0x823cd0c4
	if (!cr6.eq) goto loc_823CD0C4;
	// addi r4,r28,-1332
	ctx.r4.s64 = ctx.r28.s64 + -1332;
	// b 0x823cd0cc
	goto loc_823CD0CC;
loc_823CD0C4:
	// lis r11,-32010
	ctx.r11.s64 = -2097807360;
	// addi r4,r11,-16224
	ctx.r4.s64 = ctx.r11.s64 + -16224;
loc_823CD0CC:
	// lbz r10,6(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 6);
	// lfs f0,0(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// li r7,0
	ctx.r7.s64 = 0;
	// extsb r6,r10
	ctx.r6.s64 = ctx.r10.s8;
	// li r5,4
	ctx.r5.s64 = 4;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// std r6,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r6.u64);
	// lfd f13,80(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f12,f13
	ctx.f12.f64 = f64(ctx.f13.s64);
	// frsp f11,f12
	ctx.f11.f64 = f64(f32(ctx.f12.f64));
	// fmuls f1,f11,f0
	ctx.f1.f64 = f64(f32(ctx.f11.f64 * ctx.f0.f64));
	// stfs f1,8(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// bl 0x823ce418
	ctx.lr = 0x823CD100;
	sub_823CE418(ctx, base);
	// lfs f10,40(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 40);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f8,96(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f8.f64 = f64(temp.f32);
	// lfs f9,100(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	ctx.f9.f64 = f64(temp.f32);
	// fadds f7,f10,f8
	ctx.f7.f64 = f64(f32(ctx.f10.f64 + ctx.f8.f64));
	// stfs f9,44(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// stfs f7,40(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 40, temp.u32);
	// b 0x823cd120
	goto loc_823CD120;
loc_823CD11C:
	// stfs f30,8(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
loc_823CD120:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// addi r7,r10,-12024
	ctx.r7.s64 = ctx.r10.s64 + -12024;
	// lbz r11,23744(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 23744);
	// cmplwi cr6,r11,15
	cr6.Compare<u32>(ctx.r11.u32, 15, xer);
	// beq cr6,0x823cd17c
	if (cr6.eq) goto loc_823CD17C;
	// cmplwi cr6,r11,16
	cr6.Compare<u32>(ctx.r11.u32, 16, xer);
	// beq cr6,0x823cd17c
	if (cr6.eq) goto loc_823CD17C;
	// clrlwi r11,r30,24
	ctx.r11.u64 = ctx.r30.u32 & 0xFF;
	// lhz r8,36(r29)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r29.u32 + 36);
	// addi r4,r7,75
	ctx.r4.s64 = ctx.r7.s64 + 75;
	// lhz r5,44(r29)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r29.u32 + 44);
	// mulli r3,r11,77
	ctx.r3.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(77));
	// lbzx r9,r3,r4
	ctx.r9.u64 = REX_LOAD_U8(ctx.r3.u32 + ctx.r4.u32);
	// not r6,r9
	ctx.r6.u64 = ~ctx.r9.u64;
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// clrlwi r11,r6,31
	ctx.r11.u64 = ctx.r6.u32 & 0x1;
	// addi r10,r10,6400
	ctx.r10.s64 = ctx.r10.s64 + 6400;
	// add r4,r11,r9
	ctx.r4.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r3,r4,1,0,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r10,r3,r10
	ctx.r10.u64 = REX_LOAD_U16(ctx.r3.u32 + ctx.r10.u32);
	// b 0x823cd1a4
	goto loc_823CD1A4;
loc_823CD17C:
	// rlwinm r11,r30,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 1) & 0xFFFFFFFE;
	// add r11,r30,r11
	ctx.r11.u64 = ctx.r30.u64 + ctx.r11.u64;
	// rlwinm r10,r11,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lwz r11,-10208(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -10208);
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r11,88(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 88);
	// clrlwi r8,r11,23
	ctx.r8.u64 = ctx.r11.u32 & 0x1FF;
	// rlwinm r10,r11,14,23,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 14) & 0x1FF;
	// rlwinm r5,r11,23,23,31
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 23) & 0x1FF;
loc_823CD1A4:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// cmpwi cr6,r27,0
	cr6.Compare<i32>(ctx.r27.s32, 0, xer);
	// addi r6,r11,26908
	ctx.r6.s64 = ctx.r11.s64 + 26908;
	// bne cr6,0x823cd1f4
	if (!cr6.eq) goto loc_823CD1F4;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r10,r11,6448
	ctx.r10.s64 = ctx.r11.s64 + 6448;
	// clrlwi r11,r8,16
	ctx.r11.u64 = ctx.r8.u32 & 0xFFFF;
	// lbzx r9,r30,r10
	ctx.r9.u64 = REX_LOAD_U8(ctx.r30.u32 + ctx.r10.u32);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x823cd1e8
	if (cr6.eq) goto loc_823CD1E8;
	// rlwinm r8,r30,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 1) & 0xFFFFFFFE;
	// clrlwi r10,r5,16
	ctx.r10.u64 = ctx.r5.u32 & 0xFFFF;
	// add r7,r10,r11
	ctx.r7.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lhzx r9,r8,r6
	ctx.r9.u64 = REX_LOAD_U16(ctx.r8.u32 + ctx.r6.u32);
	// cmpw cr6,r9,r7
	cr6.Compare<i32>(ctx.r9.s32, ctx.r7.s32, xer);
	// bge cr6,0x823cd1e8
	if (!cr6.lt) goto loc_823CD1E8;
	// subf r11,r10,r9
	ctx.r11.u64 = ctx.r9.u64 - ctx.r10.u64;
loc_823CD1E8:
	// lbz r4,1(r29)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r29.u32 + 1);
	// stb r4,3(r31)
	REX_STORE_U8(ctx.r31.u32 + 3, ctx.r4.u8);
	// b 0x823cd264
	goto loc_823CD264;
loc_823CD1F4:
	// clrlwi r11,r10,16
	ctx.r11.u64 = ctx.r10.u32 & 0xFFFF;
	// clrlwi r10,r30,24
	ctx.r10.u64 = ctx.r30.u32 & 0xFF;
	// addi r3,r7,75
	ctx.r3.s64 = ctx.r7.s64 + 75;
	// mulli r9,r10,77
	ctx.r9.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(77));
	// lbzx r4,r9,r3
	ctx.r4.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r3.u32);
	// xori r10,r4,1
	ctx.r10.u64 = ctx.r4.u64 ^ 1;
	// clrlwi r3,r10,24
	ctx.r3.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r3,255
	cr6.Compare<u32>(ctx.r3.u32, 255, xer);
	// bne cr6,0x823cd220
	if (!cr6.eq) goto loc_823CD220;
	// addi r10,r7,75
	ctx.r10.s64 = ctx.r7.s64 + 75;
	// lbzx r10,r9,r10
	ctx.r10.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r10.u32);
loc_823CD220:
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
	// rlwinm r8,r10,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 + ctx.r8.u64;
	// add r9,r10,r9
	ctx.r9.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lbzx r8,r9,r7
	ctx.r8.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r7.u32);
	// stb r8,3(r31)
	REX_STORE_U8(ctx.r31.u32 + 3, ctx.r8.u8);
	// lhz r7,36(r29)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r29.u32 + 36);
	// cmpw cr6,r11,r7
	cr6.Compare<i32>(ctx.r11.s32, ctx.r7.s32, xer);
	// bne cr6,0x823cd264
	if (!cr6.eq) goto loc_823CD264;
	// rlwinm r4,r30,1,0,30
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r3,r4,r6
	ctx.r3.u64 = REX_LOAD_U16(ctx.r4.u32 + ctx.r6.u32);
	// cmpw cr6,r11,r3
	cr6.Compare<i32>(ctx.r11.s32, ctx.r3.s32, xer);
	// beq cr6,0x823cd264
	if (cr6.eq) goto loc_823CD264;
	// lis r10,-31912
	ctx.r10.s64 = -2091384832;
	// lwz r9,-11528(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + -11528);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// stw r9,-11528(r10)
	REX_STORE_U32(ctx.r10.u32 + -11528, ctx.r9.u32);
loc_823CD264:
	// rlwinm r10,r30,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 1) & 0xFFFFFFFE;
	// lfs f11,-1444(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + -1444);
	ctx.f11.f64 = f64(temp.f32);
	// extsw r9,r11
	ctx.r9.s64 = ctx.r11.s32;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// lhzx r8,r10,r6
	ctx.r8.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r6.u32);
	// stfs f31,36(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lfd f6,80(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// extsw r7,r8
	ctx.r7.s64 = ctx.r8.s32;
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// std r7,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r7.u64);
	// lfd f4,96(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// frsp f0,f5
	ctx.f0.f64 = f64(f32(ctx.f5.f64));
	// frsp f13,f3
	ctx.f13.f64 = f64(f32(ctx.f3.f64));
	// fdivs f2,f0,f13
	ctx.f2.f64 = f64(f32(ctx.f0.f64 / ctx.f13.f64));
	// stfs f2,12(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 12, temp.u32);
	// fdivs f12,f11,f13
	ctx.f12.f64 = f64(f32(ctx.f11.f64 / ctx.f13.f64));
	// bne cr6,0x823cd2b8
	if (!cr6.eq) goto loc_823CD2B8;
	// stfs f31,20(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// b 0x823cd2d0
	goto loc_823CD2D0;
loc_823CD2B8:
	// fmuls f0,f0,f12
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f12.f64));
	// lfs f13,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f0,20(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bge cr6,0x823cd2d0
	if (!cr6.lt) goto loc_823CD2D0;
	// stfs f13,20(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
loc_823CD2D0:
	// cmpwi cr6,r27,0
	cr6.Compare<i32>(ctx.r27.s32, 0, xer);
	// bne cr6,0x823cd2f8
	if (!cr6.eq) goto loc_823CD2F8;
	// clrlwi r5,r5,16
	ctx.r5.u64 = ctx.r5.u32 & 0xFFFF;
	// std r5,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r5.u64);
	// lfd f1,96(r1)
	ctx.f1.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f0,f1
	ctx.f0.f64 = f64(ctx.f1.s64);
	// frsp f13,f0
	ctx.f13.f64 = f64(f32(ctx.f0.f64));
	// fmuls f12,f13,f12
	ctx.f12.f64 = f64(f32(ctx.f13.f64 * ctx.f12.f64));
	// stfs f12,28(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 28, temp.u32);
	// b 0x823cd2fc
	goto loc_823CD2FC;
loc_823CD2F8:
	// stfs f31,28(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 28, temp.u32);
loc_823CD2FC:
	// lfs f12,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f12.f64 = f64(temp.f32);
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// fsubs f13,f11,f12
	ctx.f13.f64 = f64(f32(ctx.f11.f64 - ctx.f12.f64));
	// lfs f0,28(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 28);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f11,32(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 32, temp.u32);
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// stfs f13,16(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// fsubs f11,f13,f0
	ctx.f11.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// stfs f11,24(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// beq cr6,0x823cd328
	if (cr6.eq) goto loc_823CD328;
	// li r11,128
	ctx.r11.s64 = 128;
loc_823CD328:
	// stb r11,5(r31)
	REX_STORE_U8(ctx.r31.u32 + 5, ctx.r11.u8);
	// cmpwi cr6,r27,0
	cr6.Compare<i32>(ctx.r27.s32, 0, xer);
	// li r11,2
	ctx.r11.s64 = 2;
	// beq cr6,0x823cd33c
	if (cr6.eq) goto loc_823CD33C;
	// li r11,3
	ctx.r11.s64 = 3;
loc_823CD33C:
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// stb r11,4(r31)
	REX_STORE_U8(ctx.r31.u32 + 4, ctx.r11.u8);
	// li r10,1
	ctx.r10.s64 = 1;
	// ble cr6,0x823cd350
	if (!cr6.gt) goto loc_823CD350;
	// stb r10,57(r31)
	REX_STORE_U8(ctx.r31.u32 + 57, ctx.r10.u8);
loc_823CD350:
	// lbz r11,56(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 56);
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x823cd390
	if (!cr6.eq) goto loc_823CD390;
	// lbz r9,57(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 57);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x823cd43c
	if (cr6.eq) goto loc_823CD43C;
	// fcmpu cr6,f0,f30
	cr6.Compare(ctx.f0.f64, ctx.f30.f64);
	// bge cr6,0x823cd43c
	if (!cr6.lt) goto loc_823CD43C;
	// stb r26,57(r31)
	REX_STORE_U8(ctx.r31.u32 + 57, ctx.r26.u8);
	// stb r10,56(r31)
	REX_STORE_U8(ctx.r31.u32 + 56, ctx.r10.u8);
	// sth r26,58(r31)
	REX_STORE_U16(ctx.r31.u32 + 58, ctx.r26.u16);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f30,-72(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -72);
	// lfd f31,-64(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
loc_823CD390:
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x823cd3b8
	if (!cr6.eq) goto loc_823CD3B8;
	// lbz r8,57(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 57);
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// bne cr6,0x823cd438
	if (!cr6.eq) goto loc_823CD438;
	// lhz r7,58(r31)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r31.u32 + 58);
	// stfs f12,64(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 64, temp.u32);
	// extsh r6,r7
	ctx.r6.s64 = ctx.r7.s16;
	// cmpwi cr6,r6,24
	cr6.Compare<i32>(ctx.r6.s32, 24, xer);
	// b 0x823cd434
	goto loc_823CD434;
loc_823CD3B8:
	// cmpwi cr6,r11,2
	cr6.Compare<i32>(ctx.r11.s32, 2, xer);
	// bne cr6,0x823cd43c
	if (!cr6.eq) goto loc_823CD43C;
	// lhz r5,58(r31)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r31.u32 + 58);
	// extsh r11,r5
	ctx.r11.s64 = ctx.r5.s16;
	// cmpwi cr6,r11,8
	cr6.Compare<i32>(ctx.r11.s32, 8, xer);
	// bge cr6,0x823cd3f8
	if (!cr6.lt) goto loc_823CD3F8;
	// extsw r4,r11
	ctx.r4.s64 = ctx.r11.s32;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// std r4,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r4.u64);
	// lfd f10,96(r1)
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f9,f10
	ctx.f9.f64 = f64(ctx.f10.s64);
	// lfs f0,20924(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20924);
	ctx.f0.f64 = f64(temp.f32);
	// frsp f8,f9
	ctx.f8.f64 = f64(f32(ctx.f9.f64));
	// fmuls f7,f8,f0
	ctx.f7.f64 = f64(f32(ctx.f8.f64 * ctx.f0.f64));
	// stfs f7,64(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 64, temp.u32);
	// b 0x823cd42c
	goto loc_823CD42C;
loc_823CD3F8:
	// extsw r3,r11
	ctx.r3.s64 = ctx.r11.s32;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// std r3,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r3.u64);
	// lfd f6,96(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// lfs f13,-7524(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -7524);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// frsp f0,f5
	ctx.f0.f64 = f64(f32(ctx.f5.f64));
	// fsubs f4,f0,f13
	ctx.f4.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// fadds f3,f4,f0
	ctx.f3.f64 = f64(f32(ctx.f4.f64 + ctx.f0.f64));
	// lfs f0,20924(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20924);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f2,f3,f0
	ctx.f2.f64 = f64(f32(ctx.f3.f64 * ctx.f0.f64));
	// stfs f2,64(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 64, temp.u32);
loc_823CD42C:
	// lfs f1,64(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 64);
	ctx.f1.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f12
	cr6.Compare(ctx.f1.f64, ctx.f12.f64);
loc_823CD434:
	// ble cr6,0x823cd43c
	if (!cr6.gt) goto loc_823CD43C;
loc_823CD438:
	// stb r26,56(r31)
	REX_STORE_U8(ctx.r31.u32 + 56, ctx.r26.u8);
loc_823CD43C:
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f30,-72(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -72);
	// lfd f31,-64(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823FD2F0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// addi r10,r10,-9240
	ctx.r10.s64 = ctx.r10.s64 + -9240;
	// addi r9,r10,408
	ctx.r9.s64 = ctx.r10.s64 + 408;
	// rlwinm r10,r11,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// add r31,r10,r9
	ctx.r31.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lbz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// cmplwi cr6,r10,255
	cr6.Compare<u32>(ctx.r10.u32, 255, xer);
	// beq cr6,0x823fd360
	if (cr6.eq) goto loc_823FD360;
	// rlwinm r9,r11,3,0,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// add r9,r11,r9
	ctx.r9.u64 = ctx.r11.u64 + ctx.r9.u64;
	// addi r10,r10,23888
	ctx.r10.s64 = ctx.r10.s64 + 23888;
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r7,r10,1332
	ctx.r7.s64 = ctx.r10.s64 + 1332;
	// lwzx r3,r8,r7
	ctx.r3.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r7.u32);
	// bl 0x82402148
	ctx.lr = 0x823FD344;
	sub_82402148(ctx, base);
	// li r11,255
	ctx.r11.s64 = 255;
	// li r10,0
	ctx.r10.s64 = 0;
	// stb r11,0(r31)
	REX_STORE_U8(ctx.r31.u32 + 0, ctx.r11.u8);
	// stb r11,2(r31)
	REX_STORE_U8(ctx.r31.u32 + 2, ctx.r11.u8);
	// stb r11,3(r31)
	REX_STORE_U8(ctx.r31.u32 + 3, ctx.r11.u8);
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// stw r10,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r10.u32);
loc_823FD360:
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

DEFINE_REX_FUNC(sub_82400450) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de0
	ctx.lr = 0x82400458;
	__savegprlr_22(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r24,r5
	ctx.r24.u64 = ctx.r5.u64;
	// mr r23,r6
	ctx.r23.u64 = ctx.r6.u64;
	// mr r22,r7
	ctx.r22.u64 = ctx.r7.u64;
	// bl 0x82400210
	ctx.lr = 0x82400470;
	sub_82400210(ctx, base);
	// mr r7,r3
	ctx.r7.u64 = ctx.r3.u64;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// clrlwi r27,r7,24
	ctx.r27.u64 = ctx.r7.u32 & 0xFF;
	// addi r28,r11,-9240
	ctx.r28.s64 = ctx.r11.s64 + -9240;
	// rlwinm r11,r27,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 2) & 0xFFFFFFFC;
	// clrlwi r25,r30,24
	ctx.r25.u64 = ctx.r30.u32 & 0xFF;
	// add r11,r27,r11
	ctx.r11.u64 = ctx.r27.u64 + ctx.r11.u64;
	// addi r10,r28,268
	ctx.r10.s64 = ctx.r28.s64 + 268;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// cmplwi cr6,r25,255
	cr6.Compare<u32>(ctx.r25.u32, 255, xer);
	// add r29,r11,r10
	ctx.r29.u64 = ctx.r11.u64 + ctx.r10.u64;
	// beq cr6,0x824005ac
	if (cr6.eq) goto loc_824005AC;
	// clrlwi r6,r24,16
	ctx.r6.u64 = ctx.r24.u32 & 0xFFFF;
	// cmplwi cr6,r6,65535
	cr6.Compare<u32>(ctx.r6.u32, 65535, xer);
	// beq cr6,0x824005ac
	if (cr6.eq) goto loc_824005AC;
	// cmplwi cr6,r27,7
	cr6.Compare<u32>(ctx.r27.u32, 7, xer);
	// bge cr6,0x824005ac
	if (!cr6.lt) goto loc_824005AC;
	// mr r4,r24
	ctx.r4.u64 = ctx.r24.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82400378
	ctx.lr = 0x824004C0;
	sub_82400378(ctx, base);
	// lhz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r3.u32 + 0);
	// cmplwi cr6,r10,65535
	cr6.Compare<u32>(ctx.r10.u32, 65535, xer);
	// bne cr6,0x824004d8
	if (!cr6.eq) goto loc_824004D8;
loc_824004CC:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e30
	__restgprlr_22(ctx, base);
	return;
loc_824004D8:
	// lbz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r29.u32 + 0);
	// cmplwi cr6,r11,255
	cr6.Compare<u32>(ctx.r11.u32, 255, xer);
	// bne cr6,0x824004fc
	if (!cr6.eq) goto loc_824004FC;
	// lbz r9,4(r29)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r29.u32 + 4);
	// cmplw cr6,r9,r25
	cr6.Compare<u32>(ctx.r9.u32, ctx.r25.u32, xer);
	// bne cr6,0x824004fc
	if (!cr6.eq) goto loc_824004FC;
	// lhz r8,8(r29)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r29.u32 + 8);
	// cmplw cr6,r8,r6
	cr6.Compare<u32>(ctx.r8.u32, ctx.r6.u32, xer);
	// beq cr6,0x824004cc
	if (cr6.eq) goto loc_824004CC;
loc_824004FC:
	// li r26,0
	ctx.r26.s64 = 0;
	// cmplwi cr6,r11,255
	cr6.Compare<u32>(ctx.r11.u32, 255, xer);
	// beq cr6,0x8240056c
	if (cr6.eq) goto loc_8240056C;
	// mr r4,r7
	ctx.r4.u64 = ctx.r7.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82400210
	ctx.lr = 0x82400514;
	sub_82400210(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// addi r10,r28,268
	ctx.r10.s64 = ctx.r28.s64 + 268;
	// rlwinm r9,r11,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r7,r11,r9
	ctx.r7.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r7,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// add r31,r11,r10
	ctx.r31.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lbz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// cmplwi cr6,r6,255
	cr6.Compare<u32>(ctx.r6.u32, 255, xer);
	// beq cr6,0x8240056c
	if (cr6.eq) goto loc_8240056C;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82402148
	ctx.lr = 0x82400540;
	sub_82402148(ctx, base);
	// lis r5,0
	ctx.r5.s64 = 0;
	// li r10,255
	ctx.r10.s64 = 255;
	// stb r26,2(r31)
	REX_STORE_U8(ctx.r31.u32 + 2, ctx.r26.u8);
	// ori r11,r5,65535
	ctx.r11.u64 = ctx.r5.u64 | 65535;
	// stw r26,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r26.u32);
	// stw r26,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r26.u32);
	// stb r10,0(r31)
	REX_STORE_U8(ctx.r31.u32 + 0, ctx.r10.u8);
	// stb r10,3(r31)
	REX_STORE_U8(ctx.r31.u32 + 3, ctx.r10.u8);
	// stb r10,4(r31)
	REX_STORE_U8(ctx.r31.u32 + 4, ctx.r10.u8);
	// sth r11,6(r31)
	REX_STORE_U16(ctx.r31.u32 + 6, ctx.r11.u16);
	// sth r11,8(r31)
	REX_STORE_U16(ctx.r31.u32 + 8, ctx.r11.u16);
loc_8240056C:
	// cmplwi cr6,r25,4
	cr6.Compare<u32>(ctx.r25.u32, 4, xer);
	// bne cr6,0x82400584
	if (!cr6.eq) goto loc_82400584;
	// addi r4,r27,1
	ctx.r4.s64 = ctx.r27.s64 + 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// clrlwi r4,r4,24
	ctx.r4.u64 = ctx.r4.u32 & 0xFF;
	// bl 0x82400960
	ctx.lr = 0x82400584;
	sub_82400960(ctx, base);
loc_82400584:
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r26,0(r29)
	REX_STORE_U8(ctx.r29.u32 + 0, ctx.r26.u8);
	// stb r22,1(r29)
	REX_STORE_U8(ctx.r29.u32 + 1, ctx.r22.u8);
	// li r3,1
	ctx.r3.s64 = 1;
	// stb r30,3(r29)
	REX_STORE_U8(ctx.r29.u32 + 3, ctx.r30.u8);
	// sth r24,6(r29)
	REX_STORE_U16(ctx.r29.u32 + 6, ctx.r24.u16);
	// stb r23,2(r29)
	REX_STORE_U8(ctx.r29.u32 + 2, ctx.r23.u8);
	// stb r11,0(r28)
	REX_STORE_U8(ctx.r28.u32 + 0, ctx.r11.u8);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e30
	__restgprlr_22(ctx, base);
	return;
loc_824005AC:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e30
	__restgprlr_22(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824114A8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x824114B0;
	__savegprlr_28(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// bl 0x82410ad8
	ctx.lr = 0x824114C4;
	sub_82410AD8(ctx, base);
	// addi r30,r31,28
	ctx.r30.s64 = ctx.r31.s64 + 28;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82410ad8
	ctx.lr = 0x824114D4;
	sub_82410AD8(ctx, base);
	// lhz r10,2(r31)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r31.u32 + 2);
	// extsw r11,r29
	ctx.r11.s64 = ctx.r29.s32;
	// lfs f12,24(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f12.f64 = f64(temp.f32);
	// extsh r7,r10
	ctx.r7.s64 = ctx.r10.s16;
	// lfs f11,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f10,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f10.f64 = f64(temp.f32);
	// addi r9,r28,4
	ctx.r9.s64 = ctx.r28.s64 + 4;
	// lfs f9,12(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f9.f64 = f64(temp.f32);
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// std r7,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r7.u64);
	// lfd f8,80(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// lfd f6,88(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f7,f8
	ctx.f7.f64 = f64(ctx.f8.s64);
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// frsp f13,f7
	ctx.f13.f64 = f64(f32(ctx.f7.f64));
	// frsp f4,f5
	ctx.f4.f64 = f64(f32(ctx.f5.f64));
	// fsubs f0,f13,f4
	ctx.f0.f64 = f64(f32(ctx.f13.f64 - ctx.f4.f64));
	// fmadds f3,f12,f0,f11
	ctx.f3.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f0.f64, ctx.f11.f64)));
	// lfs f12,-13748(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13748);
	ctx.f12.f64 = f64(temp.f32);
	// fmadds f2,f3,f0,f10
	ctx.f2.f64 = f64(f32(std::fma(ctx.f3.f64, ctx.f0.f64, ctx.f10.f64)));
	// fmadds f1,f2,f0,f9
	ctx.f1.f64 = f64(f32(std::fma(ctx.f2.f64, ctx.f0.f64, ctx.f9.f64)));
	// fmuls f0,f1,f12
	ctx.f0.f64 = f64(f32(ctx.f1.f64 * ctx.f12.f64));
	// fctiwz f11,f0
	ctx.f11.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f11,0,r28
	REX_STORE_U32(ctx.r28.u32, ctx.f11.u32);
	// lhz r6,2(r30)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// lfs f10,24(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 24);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f9,20(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 20);
	ctx.f9.f64 = f64(temp.f32);
	// extsh r4,r6
	ctx.r4.s64 = ctx.r6.s16;
	// lfs f8,16(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f8.f64 = f64(temp.f32);
	// lfs f7,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f7.f64 = f64(temp.f32);
	// std r4,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r4.u64);
	// lfd f6,88(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// frsp f4,f5
	ctx.f4.f64 = f64(f32(ctx.f5.f64));
	// fsubs f0,f13,f4
	ctx.f0.f64 = f64(f32(ctx.f13.f64 - ctx.f4.f64));
	// fmadds f3,f10,f0,f9
	ctx.f3.f64 = f64(f32(std::fma(ctx.f10.f64, ctx.f0.f64, ctx.f9.f64)));
	// fmadds f2,f3,f0,f8
	ctx.f2.f64 = f64(f32(std::fma(ctx.f3.f64, ctx.f0.f64, ctx.f8.f64)));
	// fmadds f1,f2,f0,f7
	ctx.f1.f64 = f64(f32(std::fma(ctx.f2.f64, ctx.f0.f64, ctx.f7.f64)));
	// fmuls f0,f1,f12
	ctx.f0.f64 = f64(f32(ctx.f1.f64 * ctx.f12.f64));
	// fctiwz f13,f0
	ctx.f13.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f13,0,r9
	REX_STORE_U32(ctx.r9.u32, ctx.f13.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8241E950) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r11,24516(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24516);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x8241e96c
	if (!cr6.eq) goto loc_8241E96C;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r11,r11,-14656
	ctx.r11.s64 = ctx.r11.s64 + -14656;
	// b 0x8241e974
	goto loc_8241E974;
loc_8241E96C:
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r11,r11,-12624
	ctx.r11.s64 = ctx.r11.s64 + -12624;
loc_8241E974:
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// mulli r9,r3,156
	ctx.r9.s64 = static_cast<i64>(ctx.r3.u64 * static_cast<u64>(156));
	// addi r10,r10,15168
	ctx.r10.s64 = ctx.r10.s64 + 15168;
	// clrlwi r8,r3,24
	ctx.r8.u64 = ctx.r3.u32 & 0xFF;
	// cmpwi cr6,r4,0
	cr6.Compare<i32>(ctx.r4.s32, 0, xer);
	// add r5,r9,r10
	ctx.r5.u64 = ctx.r9.u64 + ctx.r10.u64;
	// stb r8,5(r11)
	REX_STORE_U8(ctx.r11.u32 + 5, ctx.r8.u8);
	// lbz r10,33(r5)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r5.u32 + 33);
	// lbz r9,1(r5)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r5.u32 + 1);
	// lbz r7,2(r5)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r5.u32 + 2);
	// stb r10,8(r11)
	REX_STORE_U8(ctx.r11.u32 + 8, ctx.r10.u8);
	// stb r9,6(r11)
	REX_STORE_U8(ctx.r11.u32 + 6, ctx.r9.u8);
	// stb r7,7(r11)
	REX_STORE_U8(ctx.r11.u32 + 7, ctx.r7.u8);
	// beq cr6,0x8241ea48
	if (cr6.eq) goto loc_8241EA48;
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// clrlwi r4,r8,24
	ctx.r4.u64 = ctx.r8.u32 & 0xFF;
	// addi r10,r10,-12024
	ctx.r10.s64 = ctx.r10.s64 + -12024;
	// mulli r7,r4,77
	ctx.r7.s64 = static_cast<i64>(ctx.r4.u64 * static_cast<u64>(77));
	// addi r6,r10,75
	ctx.r6.s64 = ctx.r10.s64 + 75;
	// lbzx r9,r7,r6
	ctx.r9.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r6.u32);
	// xori r9,r9,1
	ctx.r9.u64 = ctx.r9.u64 ^ 1;
	// clrlwi r6,r9,24
	ctx.r6.u64 = ctx.r9.u32 & 0xFF;
	// cmplwi cr6,r6,255
	cr6.Compare<u32>(ctx.r6.u32, 255, xer);
	// bne cr6,0x8241e9dc
	if (!cr6.eq) goto loc_8241E9DC;
	// addi r4,r10,75
	ctx.r4.s64 = ctx.r10.s64 + 75;
	// lbzx r9,r7,r4
	ctx.r9.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r4.u32);
loc_8241E9DC:
	// clrlwi r9,r9,24
	ctx.r9.u64 = ctx.r9.u32 & 0xFF;
	// clrlwi r8,r8,24
	ctx.r8.u64 = ctx.r8.u32 & 0xFF;
	// rlwinm r6,r9,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r3,r10,75
	ctx.r3.s64 = ctx.r10.s64 + 75;
	// add r9,r9,r6
	ctx.r9.u64 = ctx.r9.u64 + ctx.r6.u64;
	// mulli r8,r8,77
	ctx.r8.s64 = static_cast<i64>(ctx.r8.u64 * static_cast<u64>(77));
	// lbzx r3,r8,r3
	ctx.r3.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r3.u32);
	// add r7,r9,r7
	ctx.r7.u64 = ctx.r9.u64 + ctx.r7.u64;
	// addi r4,r10,3
	ctx.r4.s64 = ctx.r10.s64 + 3;
	// xori r9,r3,1
	ctx.r9.u64 = ctx.r3.u64 ^ 1;
	// lbzx r6,r7,r4
	ctx.r6.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r4.u32);
	// clrlwi r7,r9,24
	ctx.r7.u64 = ctx.r9.u32 & 0xFF;
	// cmplwi cr6,r7,255
	cr6.Compare<u32>(ctx.r7.u32, 255, xer);
	// stb r6,9(r11)
	REX_STORE_U8(ctx.r11.u32 + 9, ctx.r6.u8);
	// bne cr6,0x8241ea20
	if (!cr6.eq) goto loc_8241EA20;
	// addi r6,r10,75
	ctx.r6.s64 = ctx.r10.s64 + 75;
	// lbzx r9,r8,r6
	ctx.r9.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r6.u32);
loc_8241EA20:
	// clrlwi r9,r9,24
	ctx.r9.u64 = ctx.r9.u32 & 0xFF;
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// rlwinm r10,r9,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// li r4,1
	ctx.r4.s64 = 1;
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// add r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 + ctx.r8.u64;
	// stb r4,66(r11)
	REX_STORE_U8(ctx.r11.u32 + 66, ctx.r4.u8);
	// lbzx r9,r10,r3
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r3.u32);
	// stb r9,10(r11)
	REX_STORE_U8(ctx.r11.u32 + 10, ctx.r9.u8);
	// b 0x8241ea5c
	goto loc_8241EA5C;
loc_8241EA48:
	// lbz r8,34(r5)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r5.u32 + 34);
	// li r7,0
	ctx.r7.s64 = 0;
	// stb r10,9(r11)
	REX_STORE_U8(ctx.r11.u32 + 9, ctx.r10.u8);
	// stb r8,10(r11)
	REX_STORE_U8(ctx.r11.u32 + 10, ctx.r8.u8);
	// stb r7,66(r11)
	REX_STORE_U8(ctx.r11.u32 + 66, ctx.r7.u8);
loc_8241EA5C:
	// lbz r10,62(r5)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r5.u32 + 62);
	// lwz r6,20(r5)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r5.u32 + 20);
	// stb r10,11(r11)
	REX_STORE_U8(ctx.r11.u32 + 11, ctx.r10.u8);
	// sth r6,56(r11)
	REX_STORE_U16(ctx.r11.u32 + 56, ctx.r6.u16);
	// stb r10,12(r11)
	REX_STORE_U8(ctx.r11.u32 + 12, ctx.r10.u8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8242A5D8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,-32656
	ctx.r11.s64 = ctx.r11.s64 + -32656;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x8242a684
	if (cr6.eq) goto loc_8242A684;
	// lwz r10,348(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 348);
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq cr6,0x8242a684
	if (cr6.eq) goto loc_8242A684;
	// lis r30,-31912
	ctx.r30.s64 = -2091384832;
	// lwz r31,-10840(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + -10840);
	// cmpwi cr6,r31,-1
	cr6.Compare<i32>(ctx.r31.s32, -1, xer);
	// beq cr6,0x8242a684
	if (cr6.eq) goto loc_8242A684;
	// lwz r11,328(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 328);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x8242a62c
	if (cr6.eq) goto loc_8242A62C;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
loc_8242A62C:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r11,23752(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// lbz r10,37(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 37);
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// lbz r4,-14393(r11)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r11.u32 + -14393);
	// li r11,1
	ctx.r11.s64 = 1;
	// bne cr6,0x8242a650
	if (!cr6.eq) goto loc_8242A650;
	// li r11,0
	ctx.r11.s64 = 0;
loc_8242A650:
	// clrlwi r9,r11,24
	ctx.r9.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x8242a680
	if (cr6.eq) goto loc_8242A680;
	// clrlwi r8,r4,24
	ctx.r8.u64 = ctx.r4.u32 & 0xFF;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x8242a680
	if (cr6.eq) goto loc_8242A680;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82388170
	ctx.lr = 0x8242A670;
	sub_82388170(ctx, base);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// li r5,0
	ctx.r5.s64 = 0;
	// lfs f1,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x8238adb0
	ctx.lr = 0x8242A680;
	sub_8238ADB0(ctx, base);
loc_8242A680:
	// stw r31,-10840(r30)
	REX_STORE_U32(ctx.r30.u32 + -10840, ctx.r31.u32);
loc_8242A684:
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

DEFINE_REX_FUNC(sub_8242F558) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x8242F560;
	__savegprlr_27(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// li r27,0
	ctx.r27.s64 = 0;
	// addi r31,r11,7344
	ctx.r31.s64 = ctx.r11.s64 + 7344;
	// mr r28,r27
	ctx.r28.u64 = ctx.r27.u64;
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8242f668
	if (cr6.eq) goto loc_8242F668;
	// mr r30,r27
	ctx.r30.u64 = ctx.r27.u64;
	// addi r29,r31,14412
	ctx.r29.s64 = ctx.r31.s64 + 14412;
loc_8242F588:
	// lwz r11,64(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 64);
	// clrlwi r10,r11,27
	ctx.r10.u64 = ctx.r11.u32 & 0x1F;
	// add r10,r10,r30
	ctx.r10.u64 = ctx.r10.u64 + ctx.r30.u64;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r10,14612(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 14612);
	// addi r8,r10,1
	ctx.r8.s64 = ctx.r10.s64 + 1;
	// lwz r10,56(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 56);
	// add r7,r9,r10
	ctx.r7.u64 = ctx.r9.u64 + ctx.r10.u64;
	// cmplw cr6,r11,r8
	cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, xer);
	// mulli r9,r7,28
	ctx.r9.s64 = static_cast<i64>(ctx.r7.u64 * static_cast<u64>(28));
	// add r9,r9,r31
	ctx.r9.u64 = ctx.r9.u64 + ctx.r31.u64;
	// addi r6,r9,80
	ctx.r6.s64 = ctx.r9.s64 + 80;
	// lwz r8,76(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 76);
	// lwz r9,0(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// stw r6,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r6.u32);
	// stw r8,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r8.u32);
	// stw r9,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r9.u32);
	// bgt cr6,0x8242f5dc
	if (cr6.gt) goto loc_8242F5DC;
	// stw r27,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r27.u32);
	// stw r27,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r27.u32);
	// b 0x8242f5ec
	goto loc_8242F5EC;
loc_8242F5DC:
	// andc r5,r8,r9
	ctx.r5.u64 = ctx.r8.u64 & ~ctx.r9.u64;
	// andc r4,r9,r8
	ctx.r4.u64 = ctx.r9.u64 & ~ctx.r8.u64;
	// stw r5,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r5.u32);
	// stw r4,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r4.u32);
loc_8242F5EC:
	// lwz r9,14620(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 14620);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x8242f614
	if (cr6.eq) goto loc_8242F614;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// rotlwi r11,r9,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8242F60C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,64(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 64);
	// lwz r10,56(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 56);
loc_8242F614:
	// clrlwi r11,r11,27
	ctx.r11.u64 = ctx.r11.u32 & 0x1F;
	// mr r8,r29
	ctx.r8.u64 = ctx.r29.u64;
	// add r9,r11,r30
	ctx.r9.u64 = ctx.r11.u64 + ctx.r30.u64;
	// rlwinm r11,r9,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r31,76
	ctx.r9.s64 = ctx.r31.s64 + 76;
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// mulli r11,r7,28
	ctx.r11.s64 = static_cast<i64>(ctx.r7.u64 * static_cast<u64>(28));
	// add r10,r11,r9
	ctx.r10.u64 = ctx.r11.u64 + ctx.r9.u64;
	// li r11,28
	ctx.r11.s64 = 28;
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
loc_8242F63C:
	// lbz r6,0(r10)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r10.u32 + 0);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// stb r6,0(r8)
	REX_STORE_U8(ctx.r8.u32 + 0, ctx.r6.u8);
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// bdnz 0x8242f63c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8242F63C;
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// addi r30,r30,32
	ctx.r30.s64 = ctx.r30.s64 + 32;
	// addi r29,r29,28
	ctx.r29.s64 = ctx.r29.s64 + 28;
	// cmplw cr6,r28,r11
	cr6.Compare<u32>(ctx.r28.u32, ctx.r11.u32, xer);
	// blt cr6,0x8242f588
	if (cr6.lt) goto loc_8242F588;
loc_8242F668:
	// lwz r11,56(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 56);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,56(r31)
	REX_STORE_U32(ctx.r31.u32 + 56, ctx.r11.u32);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82439378) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-832(r1)
	ea = -832 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r31,r11,-24832
	ctx.r31.s64 = ctx.r11.s64 + -24832;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// bne cr6,0x82439420
	if (!cr6.eq) goto loc_82439420;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,34
	ctx.r5.s64 = 34;
	// li r4,16
	ctx.r4.s64 = 16;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x8242ba28
	ctx.lr = 0x824393B4;
	sub_8242BA28(ctx, base);
	// li r11,10
	ctx.r11.s64 = 10;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// rlwinm r10,r11,8,24,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xFF;
	// rldicl r9,r11,56,8
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u64, 56) & 0xFFFFFFFFFFFFFF;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stb r11,176(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 176, ctx.r11.u8);
	// lwz r11,2440(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2440);
	// stb r10,173(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 173, ctx.r10.u8);
	// rlwinm r8,r11,8,24,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xFF;
	// sth r9,174(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 174, ctx.r9.u16);
	// rldicl r7,r11,56,8
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u64, 56) & 0xFFFFFFFFFFFFFF;
	// stb r11,168(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 168, ctx.r11.u8);
	// lwz r11,2436(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2436);
	// stb r8,165(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 165, ctx.r8.u8);
	// rlwinm r6,r11,8,24,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xFF;
	// sth r7,166(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 166, ctx.r7.u16);
	// rldicl r5,r11,56,8
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u64, 56) & 0xFFFFFFFFFFFFFF;
	// stb r11,172(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 172, ctx.r11.u8);
	// stb r6,169(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 169, ctx.r6.u8);
	// sth r5,170(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 170, ctx.r5.u16);
	// bl 0x8243b138
	ctx.lr = 0x82439408;
	sub_8243B138(ctx, base);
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
	ctx.lr = 0x82439420;
	sub_8244AF80(ctx, base);
loc_82439420:
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// stw r11,2444(r31)
	REX_STORE_U32(ctx.r31.u32 + 2444, ctx.r11.u32);
	// stw r11,2436(r31)
	REX_STORE_U32(ctx.r31.u32 + 2436, ctx.r11.u32);
	// stw r11,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// stw r11,2464(r31)
	REX_STORE_U32(ctx.r31.u32 + 2464, ctx.r11.u32);
	// addi r1,r1,832
	ctx.r1.s64 = ctx.r1.s64 + 832;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8243E730) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8243E738;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8243e7e4
	if (cr6.eq) goto loc_8243E7E4;
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r31,r11,-16536
	ctx.r31.s64 = ctx.r11.s64 + -16536;
	// lbz r10,267(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 267);
	// lhz r8,268(r31)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r31.u32 + 268);
	// rotlwi r9,r10,16
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r10.u32, 16);
	// lbz r5,270(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 270);
	// or r7,r8,r9
	ctx.r7.u64 = ctx.r8.u64 | ctx.r9.u64;
	// rlwinm r6,r7,8,0,23
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 8) & 0xFFFFFF00;
	// or r11,r5,r6
	ctx.r11.u64 = ctx.r5.u64 | ctx.r6.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x8243e7d8
	if (!cr6.eq) goto loc_8243E7D8;
	// lhz r4,58(r31)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r31.u32 + 58);
	// lhz r11,60(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 60);
	// rotlwi r3,r4,16
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r4.u32, 16);
	// or r29,r11,r3
	ctx.r29.u64 = ctx.r11.u64 | ctx.r3.u64;
	// cmplwi cr6,r29,0
	cr6.Compare<u32>(ctx.r29.u32, 0, xer);
	// beq cr6,0x8243e79c
	if (cr6.eq) goto loc_8243E79C;
	// addi r10,r31,62
	ctx.r10.s64 = ctx.r31.s64 + 62;
	// ld r30,0(r10)
	ctx.r30.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// b 0x8243e7a0
	goto loc_8243E7A0;
loc_8243E79C:
	// li r30,0
	ctx.r30.s64 = 0;
loc_8243E7A0:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x824336d8
	ctx.lr = 0x8243E7A8;
	sub_824336D8(ctx, base);
	// cmpld cr6,r30,r3
	cr6.Compare<u64>(ctx.r30.u64, ctx.r3.u64, xer);
	// bne cr6,0x8243e7e4
	if (!cr6.eq) goto loc_8243E7E4;
	// cmplwi cr6,r29,1
	cr6.Compare<u32>(ctx.r29.u32, 1, xer);
	// ble cr6,0x8243e7c4
	if (!cr6.gt) goto loc_8243E7C4;
	// addi r9,r31,74
	ctx.r9.s64 = ctx.r31.s64 + 74;
	// ld r31,0(r9)
	ctx.r31.u64 = REX_LOAD_U64(ctx.r9.u32 + 0);
	// b 0x8243e7c8
	goto loc_8243E7C8;
loc_8243E7C4:
	// li r31,0
	ctx.r31.s64 = 0;
loc_8243E7C8:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82433748
	ctx.lr = 0x8243E7D0;
	sub_82433748(ctx, base);
	// cmpld cr6,r31,r3
	cr6.Compare<u64>(ctx.r31.u64, ctx.r3.u64, xer);
	// bne cr6,0x8243e7e4
	if (!cr6.eq) goto loc_8243E7E4;
loc_8243E7D8:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_8243E7E4:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82449978) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r30,16
	ctx.r30.s64 = 16;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// lwz r3,4380(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 4380);
	// bl 0x8278fdc8
	ctx.lr = 0x824499A4;
	sub_8278FDC8(ctx, base);
	// cmpwi cr6,r3,2
	cr6.Compare<i32>(ctx.r3.s32, 2, xer);
	// beq cr6,0x824499bc
	if (cr6.eq) goto loc_824499BC;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82446ed8
	ctx.lr = 0x824499B4;
	sub_82446ED8(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x82449a2c
	goto loc_82449A2C;
loc_824499BC:
	// lwz r11,72(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 72);
	// cmpwi cr6,r11,3
	cr6.Compare<i32>(ctx.r11.s32, 3, xer);
	// beq cr6,0x82449a10
	if (cr6.eq) goto loc_82449A10;
	// cmpwi cr6,r11,74
	cr6.Compare<i32>(ctx.r11.s32, 74, xer);
	// beq cr6,0x82449a28
	if (cr6.eq) goto loc_82449A28;
	// cmpwi cr6,r11,75
	cr6.Compare<i32>(ctx.r11.s32, 75, xer);
	// beq cr6,0x82449a28
	if (cr6.eq) goto loc_82449A28;
	// lwz r11,4300(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4300);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x824499f0
	if (cr6.eq) goto loc_824499F0;
	// lwz r10,4304(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4304);
	// subf r9,r11,r10
	ctx.r9.u64 = ctx.r10.u64 - ctx.r11.u64;
	// srawi r11,r9,3
	xer.ca = (ctx.r9.s32 < 0) & ((ctx.r9.u32 & 0x7) != 0);
	ctx.r11.s64 = ctx.r9.s32 >> 3;
loc_824499F0:
	// cntlzw r8,r11
	ctx.r8.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r5,r8,27,31,31
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 27) & 0x1;
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x82449a28
	if (cr6.eq) goto loc_82449A28;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82446ed8
	ctx.lr = 0x82449A08;
	sub_82446ED8(ctx, base);
	// li r30,6
	ctx.r30.s64 = 6;
	// b 0x82449a28
	goto loc_82449A28;
loc_82449A10:
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// lwz r11,-9408(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -9408);
	// cmplwi cr6,r11,4
	cr6.Compare<u32>(ctx.r11.u32, 4, xer);
	// bne cr6,0x82449a28
	if (!cr6.eq) goto loc_82449A28;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82446ed8
	ctx.lr = 0x82449A28;
	sub_82446ED8(ctx, base);
loc_82449A28:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
loc_82449A2C:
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

DEFINE_REX_FUNC(sub_8244EDF0) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x8244EDF8;
	__savegprlr_25(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r25,r8
	ctx.r25.u64 = ctx.r8.u64;
	// std r9,248(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 248, ctx.r9.u64);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// mr r30,r6
	ctx.r30.u64 = ctx.r6.u64;
	// mr r26,r7
	ctx.r26.u64 = ctx.r7.u64;
	// cmplw cr6,r4,r5
	cr6.Compare<u32>(ctx.r4.u32, ctx.r5.u32, xer);
	// std r25,240(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 240, ctx.r25.u64);
	// beq cr6,0x8244eed0
	if (cr6.eq) goto loc_8244EED0;
	// lwz r28,252(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 252);
	// lwz r29,244(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 244);
	// lwz r31,248(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 248);
loc_8244EE28:
	// cmplw cr6,r30,r26
	cr6.Compare<u32>(ctx.r30.u32, ctx.r26.u32, xer);
	// beq cr6,0x8244eed0
	if (cr6.eq) goto loc_8244EED0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82445b48
	ctx.lr = 0x8244EE38;
	sub_82445B48(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x8244ee7c
	if (cr6.eq) goto loc_8244EE7C;
	// cmplw cr6,r31,r28
	cr6.Compare<u32>(ctx.r31.u32, ctx.r28.u32, xer);
	// blt cr6,0x8244ee4c
	if (cr6.lt) goto loc_8244EE4C;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8244EE4C:
	// mulli r11,r31,136
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(136));
	// add r10,r11,r29
	ctx.r10.u64 = ctx.r11.u64 + ctx.r29.u64;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// li r9,34
	ctx.r9.s64 = 34;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8244EE60:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x8244ee60
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8244EE60;
	// addi r30,r30,136
	ctx.r30.s64 = ctx.r30.s64 + 136;
	// b 0x8244eeb4
	goto loc_8244EEB4;
loc_8244EE7C:
	// cmplw cr6,r31,r28
	cr6.Compare<u32>(ctx.r31.u32, ctx.r28.u32, xer);
	// blt cr6,0x8244ee88
	if (cr6.lt) goto loc_8244EE88;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8244EE88:
	// mulli r11,r31,136
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(136));
	// add r10,r11,r29
	ctx.r10.u64 = ctx.r11.u64 + ctx.r29.u64;
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// li r9,34
	ctx.r9.s64 = 34;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8244EE9C:
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x8244ee9c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8244EE9C;
	// addi r4,r4,136
	ctx.r4.s64 = ctx.r4.s64 + 136;
loc_8244EEB4:
	// cmplw cr6,r31,r28
	cr6.Compare<u32>(ctx.r31.u32, ctx.r28.u32, xer);
	// blt cr6,0x8244eec0
	if (cr6.lt) goto loc_8244EEC0;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8244EEC0:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmplw cr6,r4,r5
	cr6.Compare<u32>(ctx.r4.u32, ctx.r5.u32, xer);
	// stw r31,248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 248, ctx.r31.u32);
	// bne cr6,0x8244ee28
	if (!cr6.eq) goto loc_8244EE28;
loc_8244EED0:
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// lbz r8,80(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 80);
	// li r31,0
	ctx.r31.s64 = 0;
	// ld r7,248(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 248);
	// mr r6,r25
	ctx.r6.u64 = ctx.r25.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stb r31,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r31.u8);
	// lbz r9,80(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 80);
	// bl 0x8244ef28
	ctx.lr = 0x8244EEF4;
	sub_8244EF28(ctx, base);
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// lbz r8,80(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 80);
	// mr r5,r26
	ctx.r5.u64 = ctx.r26.u64;
	// ld r6,96(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// ld r7,104(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 104);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// stb r31,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r31.u8);
	// lbz r9,80(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 80);
	// bl 0x8244ef28
	ctx.lr = 0x8244EF1C;
	sub_8244EF28(ctx, base);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8245F418) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x8245F420;
	__savegprlr_25(ctx, base);
	// stfd f31,-72(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -72, ctx.f31.u64);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r11,r11,25536
	ctx.r11.s64 = ctx.r11.s64 + 25536;
	// lwz r10,11364(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 11364);
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq cr6,0x8245f444
	if (cr6.eq) goto loc_8245F444;
	// addi r30,r11,11368
	ctx.r30.s64 = ctx.r11.s64 + 11368;
	// b 0x8245f45c
	goto loc_8245F45C;
loc_8245F444:
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// blt cr6,0x8245f748
	if (cr6.lt) goto loc_8245F748;
	// mulli r10,r10,280
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(280));
	// addi r11,r11,164
	ctx.r11.s64 = ctx.r11.s64 + 164;
	// add r30,r10,r11
	ctx.r30.u64 = ctx.r10.u64 + ctx.r11.u64;
loc_8245F45C:
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// li r25,0
	ctx.r25.s64 = 0;
	// lis r9,-31987
	ctx.r9.s64 = -2096300032;
	// mr r29,r25
	ctx.r29.u64 = ctx.r25.u64;
	// lfs f31,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// addi r31,r9,-28080
	ctx.r31.s64 = ctx.r9.s64 + -28080;
	// lbz r27,-13249(r10)
	ctx.r27.u64 = REX_LOAD_U8(ctx.r10.u32 + -13249);
	// li r26,1
	ctx.r26.s64 = 1;
loc_8245F480:
	// rlwinm r11,r29,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 3) & 0xFFFFFFF8;
	// add r28,r11,r30
	ctx.r28.u64 = ctx.r11.u64 + ctx.r30.u64;
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x8245f6f0
	if (cr6.lt) goto loc_8245F6F0;
	// beq cr6,0x8245f668
	if (cr6.eq) goto loc_8245F668;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// bge cr6,0x8245f730
	if (!cr6.lt) goto loc_8245F730;
	// clrlwi r11,r27,24
	ctx.r11.u64 = ctx.r27.u32 & 0xFF;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x8245f5e0
	if (!cr6.eq) goto loc_8245F5E0;
	// cmpwi cr6,r29,0
	cr6.Compare<i32>(ctx.r29.s32, 0, xer);
	// bne cr6,0x8245f524
	if (!cr6.eq) goto loc_8245F524;
	// lhz r11,6(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 6);
	// lfs f11,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f0,48(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 48);
	ctx.f0.f64 = f64(temp.f32);
	// extsh r9,r11
	ctx.r9.s64 = ctx.r11.s16;
	// lfs f9,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f7,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f7.f64 = f64(temp.f32);
	// fsubs f10,f0,f11
	ctx.f10.f64 = f64(f32(ctx.f0.f64 - ctx.f11.f64));
	// lfs f13,52(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 52);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,56(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 56);
	ctx.f12.f64 = f64(temp.f32);
	// fsubs f8,f13,f9
	ctx.f8.f64 = f64(f32(ctx.f13.f64 - ctx.f9.f64));
	// fsubs f6,f12,f7
	ctx.f6.f64 = f64(f32(ctx.f12.f64 - ctx.f7.f64));
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lfd f5,80(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// frsp f0,f4
	ctx.f0.f64 = f64(f32(ctx.f4.f64));
	// fdivs f3,f10,f0
	ctx.f3.f64 = f64(f32(ctx.f10.f64 / ctx.f0.f64));
	// fdivs f2,f8,f0
	ctx.f2.f64 = f64(f32(ctx.f8.f64 / ctx.f0.f64));
	// fdivs f1,f6,f0
	ctx.f1.f64 = f64(f32(ctx.f6.f64 / ctx.f0.f64));
	// fmr f0,f11
	ctx.f0.f64 = ctx.f11.f64;
	// fadds f13,f3,f0
	ctx.f13.f64 = f64(f32(ctx.f3.f64 + ctx.f0.f64));
	// stfs f13,0(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lfs f12,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f12.f64 = f64(temp.f32);
	// fadds f11,f2,f12
	ctx.f11.f64 = f64(f32(ctx.f2.f64 + ctx.f12.f64));
	// stfs f11,4(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// lfs f10,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f10.f64 = f64(temp.f32);
	// fadds f9,f1,f10
	ctx.f9.f64 = f64(f32(ctx.f1.f64 + ctx.f10.f64));
	// stfs f9,8(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// b 0x8245f5c0
	goto loc_8245F5C0;
loc_8245F524:
	// cmpwi cr6,r29,1
	cr6.Compare<i32>(ctx.r29.s32, 1, xer);
	// bne cr6,0x8245f59c
	if (!cr6.eq) goto loc_8245F59C;
	// lhz r11,14(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 14);
	// lfs f5,12(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f8,60(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 60);
	ctx.f8.f64 = f64(temp.f32);
	// extsh r7,r11
	ctx.r7.s64 = ctx.r11.s16;
	// fsubs f4,f8,f5
	ctx.f4.f64 = f64(f32(ctx.f8.f64 - ctx.f5.f64));
	// lfs f3,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f3.f64 = f64(temp.f32);
	// lfs f7,64(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 64);
	ctx.f7.f64 = f64(temp.f32);
	// fsubs f2,f7,f3
	ctx.f2.f64 = f64(f32(ctx.f7.f64 - ctx.f3.f64));
	// lfs f1,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f6,68(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 68);
	ctx.f6.f64 = f64(temp.f32);
	// fmr f7,f5
	ctx.f7.f64 = ctx.f5.f64;
	// std r7,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r7.u64);
	// fsubs f13,f6,f1
	ctx.f13.f64 = f64(f32(ctx.f6.f64 - ctx.f1.f64));
	// lfd f12,88(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f11,f12
	ctx.f11.f64 = f64(ctx.f12.s64);
	// frsp f0,f11
	ctx.f0.f64 = f64(f32(ctx.f11.f64));
	// fdivs f10,f4,f0
	ctx.f10.f64 = f64(f32(ctx.f4.f64 / ctx.f0.f64));
	// fdivs f9,f2,f0
	ctx.f9.f64 = f64(f32(ctx.f2.f64 / ctx.f0.f64));
	// fdivs f8,f13,f0
	ctx.f8.f64 = f64(f32(ctx.f13.f64 / ctx.f0.f64));
	// fadds f6,f10,f7
	ctx.f6.f64 = f64(f32(ctx.f10.f64 + ctx.f7.f64));
	// stfs f6,12(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 12, temp.u32);
	// lfs f5,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f5.f64 = f64(temp.f32);
	// fadds f4,f9,f5
	ctx.f4.f64 = f64(f32(ctx.f9.f64 + ctx.f5.f64));
	// stfs f4,16(r31)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lfs f3,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f3.f64 = f64(temp.f32);
	// fadds f2,f8,f3
	ctx.f2.f64 = f64(f32(ctx.f8.f64 + ctx.f3.f64));
	// stfs f2,20(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// b 0x8245f5c0
	goto loc_8245F5C0;
loc_8245F59C:
	// mulli r11,r29,52
	ctx.r11.s64 = static_cast<i64>(ctx.r29.u64 * static_cast<u64>(52));
	// lhz r5,6(r28)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r28.u32 + 6);
	// addi r6,r29,-2
	ctx.r6.s64 = ctx.r29.s64 + -2;
	// add r9,r11,r30
	ctx.r9.u64 = ctx.r11.u64 + ctx.r30.u64;
	// addi r10,r31,24
	ctx.r10.s64 = ctx.r31.s64 + 24;
	// mulli r11,r6,52
	ctx.r11.s64 = static_cast<i64>(ctx.r6.u64 * static_cast<u64>(52));
	// addi r4,r9,-32
	ctx.r4.s64 = ctx.r9.s64 + -32;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// bl 0x8245f170
	ctx.lr = 0x8245F5C0;
	sub_8245F170(ctx, base);
loc_8245F5C0:
	// lhz r11,6(r28)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r28.u32 + 6);
	// addi r4,r11,-1
	ctx.r4.s64 = ctx.r11.s64 + -1;
	// extsh r11,r4
	ctx.r11.s64 = ctx.r4.s16;
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// sth r11,6(r28)
	REX_STORE_U16(ctx.r28.u32 + 6, ctx.r11.u16);
	// bge cr6,0x8245f730
	if (!cr6.lt) goto loc_8245F730;
	// sth r26,6(r28)
	REX_STORE_U16(ctx.r28.u32 + 6, ctx.r26.u16);
	// b 0x8245f730
	goto loc_8245F730;
loc_8245F5E0:
	// cmpwi cr6,r29,0
	cr6.Compare<i32>(ctx.r29.s32, 0, xer);
	// bne cr6,0x8245f604
	if (!cr6.eq) goto loc_8245F604;
	// lfs f1,48(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 48);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f0,52(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 52);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f1,0(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lfs f13,56(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 56);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f0,4(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// stfs f13,8(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// b 0x8245f730
	goto loc_8245F730;
loc_8245F604:
	// cmpwi cr6,r29,1
	cr6.Compare<i32>(ctx.r29.s32, 1, xer);
	// bne cr6,0x8245f628
	if (!cr6.eq) goto loc_8245F628;
	// lfs f12,60(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 60);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f11,64(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 64);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f12,12(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 12, temp.u32);
	// lfs f10,68(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 68);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f11,16(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// stfs f10,20(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// b 0x8245f730
	goto loc_8245F730;
loc_8245F628:
	// mulli r11,r29,52
	ctx.r11.s64 = static_cast<i64>(ctx.r29.u64 * static_cast<u64>(52));
	// addi r10,r29,-2
	ctx.r10.s64 = ctx.r29.s64 + -2;
	// add r9,r11,r30
	ctx.r9.u64 = ctx.r11.u64 + ctx.r30.u64;
	// mulli r11,r10,52
	ctx.r11.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(52));
	// addi r10,r31,24
	ctx.r10.s64 = ctx.r31.s64 + 24;
	// addi r8,r9,-32
	ctx.r8.s64 = ctx.r9.s64 + -32;
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// li r9,13
	ctx.r9.s64 = 13;
	// mr r11,r8
	ctx.r11.u64 = ctx.r8.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8245F650:
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r7,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r7.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x8245f650
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8245F650;
	// b 0x8245f730
	goto loc_8245F730;
loc_8245F668:
	// cmpwi cr6,r29,0
	cr6.Compare<i32>(ctx.r29.s32, 0, xer);
	// bne cr6,0x8245f68c
	if (!cr6.eq) goto loc_8245F68C;
	// lfs f9,48(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 48);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f8,52(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 52);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f9,0(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lfs f7,56(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 56);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f8,4(r31)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// stfs f7,8(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// b 0x8245f730
	goto loc_8245F730;
loc_8245F68C:
	// cmpwi cr6,r29,1
	cr6.Compare<i32>(ctx.r29.s32, 1, xer);
	// bne cr6,0x8245f6b0
	if (!cr6.eq) goto loc_8245F6B0;
	// lfs f6,60(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 60);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f5,64(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 64);
	ctx.f5.f64 = f64(temp.f32);
	// stfs f6,12(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 12, temp.u32);
	// lfs f4,68(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 68);
	ctx.f4.f64 = f64(temp.f32);
	// stfs f5,16(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// stfs f4,20(r31)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// b 0x8245f730
	goto loc_8245F730;
loc_8245F6B0:
	// mulli r11,r29,52
	ctx.r11.s64 = static_cast<i64>(ctx.r29.u64 * static_cast<u64>(52));
	// addi r6,r29,-2
	ctx.r6.s64 = ctx.r29.s64 + -2;
	// add r9,r11,r30
	ctx.r9.u64 = ctx.r11.u64 + ctx.r30.u64;
	// mulli r11,r6,52
	ctx.r11.s64 = static_cast<i64>(ctx.r6.u64 * static_cast<u64>(52));
	// addi r10,r31,24
	ctx.r10.s64 = ctx.r31.s64 + 24;
	// addi r5,r9,-32
	ctx.r5.s64 = ctx.r9.s64 + -32;
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// li r9,13
	ctx.r9.s64 = 13;
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8245F6D8:
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r4,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r4.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x8245f6d8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8245F6D8;
	// b 0x8245f730
	goto loc_8245F730;
loc_8245F6F0:
	// cmpwi cr6,r29,0
	cr6.Compare<i32>(ctx.r29.s32, 0, xer);
	// bne cr6,0x8245f708
	if (!cr6.eq) goto loc_8245F708;
	// stfs f31,8(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// stfs f31,4(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// stfs f31,0(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// b 0x8245f730
	goto loc_8245F730;
loc_8245F708:
	// cmpwi cr6,r29,1
	cr6.Compare<i32>(ctx.r29.s32, 1, xer);
	// bne cr6,0x8245f720
	if (!cr6.eq) goto loc_8245F720;
	// stfs f31,20(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// stfs f31,16(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// stfs f31,12(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 12, temp.u32);
	// b 0x8245f730
	goto loc_8245F730;
loc_8245F720:
	// addi r3,r29,-2
	ctx.r3.s64 = ctx.r29.s64 + -2;
	// addi r10,r31,24
	ctx.r10.s64 = ctx.r31.s64 + 24;
	// mulli r11,r3,52
	ctx.r11.s64 = static_cast<i64>(ctx.r3.u64 * static_cast<u64>(52));
	// stwx r25,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r25.u32);
loc_8245F730:
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// cmpwi cr6,r29,6
	cr6.Compare<i32>(ctx.r29.s32, 6, xer);
	// blt cr6,0x8245f480
	if (cr6.lt) goto loc_8245F480;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8245e9c8
	ctx.lr = 0x8245F748;
	sub_8245E9C8(ctx, base);
loc_8245F748:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// lfd f31,-72(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -72);
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8249FE30) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8249FE38;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// cmpwi cr6,r3,4
	cr6.Compare<i32>(ctx.r3.s32, 4, xer);
	// bne cr6,0x8249fec4
	if (!cr6.eq) goto loc_8249FEC4;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r31,r11,-11784
	ctx.r31.s64 = ctx.r11.s64 + -11784;
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r30,8(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// add r8,r10,r9
	ctx.r8.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lwz r9,12(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// addi r11,r30,15
	ctx.r11.s64 = ctx.r30.s64 + 15;
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// cmplw cr6,r11,r8
	cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, xer);
	// stw r9,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r9.u32);
	// bge cr6,0x8249fe84
	if (!cr6.lt) goto loc_8249FE84;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bge cr6,0x8249fe88
	if (!cr6.lt) goto loc_8249FE88;
loc_8249FE84:
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
loc_8249FE88:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// addi r11,r30,16
	ctx.r11.s64 = ctx.r30.s64 + 16;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r31,80
	ctx.r3.s64 = ctx.r31.s64 + 80;
	// bl 0x8234ec40
	ctx.lr = 0x8249FEB0;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x824a0190
	if (cr6.eq) goto loc_824A0190;
	// lis r11,-32182
	ctx.r11.s64 = -2109079552;
	// addi r5,r11,440
	ctx.r5.s64 = ctx.r11.s64 + 440;
	// b 0x824a0168
	goto loc_824A0168;
loc_8249FEC4:
	// cmpwi cr6,r3,5
	cr6.Compare<i32>(ctx.r3.s32, 5, xer);
	// bne cr6,0x8249ff4c
	if (!cr6.eq) goto loc_8249FF4C;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r31,r11,-11784
	ctx.r31.s64 = ctx.r11.s64 + -11784;
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r30,8(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// add r8,r10,r9
	ctx.r8.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lwz r9,12(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// addi r11,r30,15
	ctx.r11.s64 = ctx.r30.s64 + 15;
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// cmplw cr6,r11,r8
	cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, xer);
	// stw r9,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r9.u32);
	// bge cr6,0x8249ff0c
	if (!cr6.lt) goto loc_8249FF0C;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bge cr6,0x8249ff10
	if (!cr6.lt) goto loc_8249FF10;
loc_8249FF0C:
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
loc_8249FF10:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// addi r11,r30,16
	ctx.r11.s64 = ctx.r30.s64 + 16;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r31,80
	ctx.r3.s64 = ctx.r31.s64 + 80;
	// bl 0x8234ec40
	ctx.lr = 0x8249FF38;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x824a0190
	if (cr6.eq) goto loc_824A0190;
	// lis r11,-32182
	ctx.r11.s64 = -2109079552;
	// addi r5,r11,2032
	ctx.r5.s64 = ctx.r11.s64 + 2032;
	// b 0x824a0168
	goto loc_824A0168;
loc_8249FF4C:
	// cmpwi cr6,r3,6
	cr6.Compare<i32>(ctx.r3.s32, 6, xer);
	// bne cr6,0x8249ffd4
	if (!cr6.eq) goto loc_8249FFD4;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r31,r11,-11784
	ctx.r31.s64 = ctx.r11.s64 + -11784;
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r30,8(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// add r8,r10,r9
	ctx.r8.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lwz r9,12(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// addi r11,r30,15
	ctx.r11.s64 = ctx.r30.s64 + 15;
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// cmplw cr6,r11,r8
	cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, xer);
	// stw r9,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r9.u32);
	// bge cr6,0x8249ff94
	if (!cr6.lt) goto loc_8249FF94;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bge cr6,0x8249ff98
	if (!cr6.lt) goto loc_8249FF98;
loc_8249FF94:
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
loc_8249FF98:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// addi r11,r30,16
	ctx.r11.s64 = ctx.r30.s64 + 16;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r31,80
	ctx.r3.s64 = ctx.r31.s64 + 80;
	// bl 0x8234ec40
	ctx.lr = 0x8249FFC0;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x824a0190
	if (cr6.eq) goto loc_824A0190;
	// lis r11,-32182
	ctx.r11.s64 = -2109079552;
	// addi r5,r11,3728
	ctx.r5.s64 = ctx.r11.s64 + 3728;
	// b 0x824a0168
	goto loc_824A0168;
loc_8249FFD4:
	// cmpwi cr6,r3,8
	cr6.Compare<i32>(ctx.r3.s32, 8, xer);
	// bne cr6,0x824a005c
	if (!cr6.eq) goto loc_824A005C;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r31,r11,-11784
	ctx.r31.s64 = ctx.r11.s64 + -11784;
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r30,8(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// add r8,r10,r9
	ctx.r8.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lwz r9,12(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// addi r11,r30,15
	ctx.r11.s64 = ctx.r30.s64 + 15;
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// cmplw cr6,r11,r8
	cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, xer);
	// stw r9,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r9.u32);
	// bge cr6,0x824a001c
	if (!cr6.lt) goto loc_824A001C;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bge cr6,0x824a0020
	if (!cr6.lt) goto loc_824A0020;
loc_824A001C:
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
loc_824A0020:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// addi r11,r30,16
	ctx.r11.s64 = ctx.r30.s64 + 16;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r31,80
	ctx.r3.s64 = ctx.r31.s64 + 80;
	// bl 0x8234ec40
	ctx.lr = 0x824A0048;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x824a0190
	if (cr6.eq) goto loc_824A0190;
	// lis r11,-32182
	ctx.r11.s64 = -2109079552;
	// addi r5,r11,5312
	ctx.r5.s64 = ctx.r11.s64 + 5312;
	// b 0x824a0168
	goto loc_824A0168;
loc_824A005C:
	// cmpwi cr6,r3,9
	cr6.Compare<i32>(ctx.r3.s32, 9, xer);
	// bne cr6,0x824a00e4
	if (!cr6.eq) goto loc_824A00E4;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r31,r11,-11784
	ctx.r31.s64 = ctx.r11.s64 + -11784;
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r30,8(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// add r8,r10,r9
	ctx.r8.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lwz r9,12(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// addi r11,r30,15
	ctx.r11.s64 = ctx.r30.s64 + 15;
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// cmplw cr6,r11,r8
	cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, xer);
	// stw r9,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r9.u32);
	// bge cr6,0x824a00a4
	if (!cr6.lt) goto loc_824A00A4;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bge cr6,0x824a00a8
	if (!cr6.lt) goto loc_824A00A8;
loc_824A00A4:
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
loc_824A00A8:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// addi r11,r30,16
	ctx.r11.s64 = ctx.r30.s64 + 16;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r31,48
	ctx.r3.s64 = ctx.r31.s64 + 48;
	// bl 0x8234ec40
	ctx.lr = 0x824A00D0;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x824a0190
	if (cr6.eq) goto loc_824A0190;
	// lis r11,-32182
	ctx.r11.s64 = -2109079552;
	// addi r5,r11,7072
	ctx.r5.s64 = ctx.r11.s64 + 7072;
	// b 0x824a0168
	goto loc_824A0168;
loc_824A00E4:
	// cmpwi cr6,r3,10
	cr6.Compare<i32>(ctx.r3.s32, 10, xer);
	// bne cr6,0x824a01ac
	if (!cr6.eq) goto loc_824A01AC;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r31,r11,-11784
	ctx.r31.s64 = ctx.r11.s64 + -11784;
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r30,8(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// add r8,r10,r9
	ctx.r8.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lwz r9,12(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// addi r11,r30,15
	ctx.r11.s64 = ctx.r30.s64 + 15;
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// cmplw cr6,r11,r8
	cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, xer);
	// stw r9,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r9.u32);
	// bge cr6,0x824a012c
	if (!cr6.lt) goto loc_824A012C;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bge cr6,0x824a0130
	if (!cr6.lt) goto loc_824A0130;
loc_824A012C:
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
loc_824A0130:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// addi r11,r30,16
	ctx.r11.s64 = ctx.r30.s64 + 16;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// beq cr6,0x824a01ac
	if (cr6.eq) goto loc_824A01AC;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r31,80
	ctx.r3.s64 = ctx.r31.s64 + 80;
	// bl 0x8234ec40
	ctx.lr = 0x824A0158;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x824a0190
	if (cr6.eq) goto loc_824A0190;
	// lis r11,-32182
	ctx.r11.s64 = -2109079552;
	// addi r5,r11,8760
	ctx.r5.s64 = ctx.r11.s64 + 8760;
loc_824A0168:
	// li r11,-101
	ctx.r11.s64 = -101;
	// stw r30,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r30.u32);
	// li r4,-1
	ctx.r4.s64 = -1;
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// sth r29,14(r30)
	REX_STORE_U16(ctx.r30.u32 + 14, ctx.r29.u16);
	// sth r4,12(r30)
	REX_STORE_U16(ctx.r30.u32 + 12, ctx.r4.u16);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// stw r5,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r5.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824A0190:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r11,r11,-16
	ctx.r11.s64 = ctx.r11.s64 + -16;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bge cr6,0x824a01a8
	if (!cr6.lt) goto loc_824A01A8;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_824A01A8:
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
loc_824A01AC:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824C0548) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x824C0550;
	__savegprlr_23(ctx, base);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// lis r10,-31988
	ctx.r10.s64 = -2096365568;
	// addi r31,r11,-21504
	ctx.r31.s64 = ctx.r11.s64 + -21504;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,296
	ctx.r4.s64 = 296;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stb r11,-14658(r10)
	REX_STORE_U8(ctx.r10.u32 + -14658, ctx.r11.u8);
	// bl 0x82791bd8
	ctx.lr = 0x824C0578;
	sub_82791BD8(ctx, base);
	// li r5,296
	ctx.r5.s64 = 296;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82790270
	ctx.lr = 0x824C0588;
	sub_82790270(ctx, base);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// li r5,1212
	ctx.r5.s64 = 1212;
	// addi r3,r11,-18312
	ctx.r3.s64 = ctx.r11.s64 + -18312;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82a03370
	ctx.lr = 0x824C059C;
	sub_82A03370(ctx, base);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// li r5,544
	ctx.r5.s64 = 544;
	// addi r30,r11,-16592
	ctx.r30.s64 = ctx.r11.s64 + -16592;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82a03370
	ctx.lr = 0x824C05B4;
	sub_82A03370(ctx, base);
	// lis r11,-31985
	ctx.r11.s64 = -2096168960;
	// addi r29,r11,-21168
	ctx.r29.s64 = ctx.r11.s64 + -21168;
	// li r11,0
	ctx.r11.s64 = 0;
	// mr r31,r29
	ctx.r31.u64 = ctx.r29.u64;
	// stb r11,0(r30)
	REX_STORE_U8(ctx.r30.u32 + 0, ctx.r11.u8);
	// stb r11,1(r30)
	REX_STORE_U8(ctx.r30.u32 + 1, ctx.r11.u8);
loc_824C05CC:
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,2448
	ctx.r4.s64 = 2448;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82791bd8
	ctx.lr = 0x824C05DC;
	sub_82791BD8(ctx, base);
	// li r5,2448
	ctx.r5.s64 = 2448;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82790270
	ctx.lr = 0x824C05EC;
	sub_82790270(ctx, base);
	// addis r11,r29,1
	ctx.r11.s64 = ctx.r29.s64 + 65536;
	// addi r31,r31,2448
	ctx.r31.s64 = ctx.r31.s64 + 2448;
	// addi r11,r11,-23920
	ctx.r11.s64 = ctx.r11.s64 + -23920;
	// cmpw cr6,r31,r11
	cr6.Compare<i32>(ctx.r31.s32, ctx.r11.s32, xer);
	// blt cr6,0x824c05cc
	if (cr6.lt) goto loc_824C05CC;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r9,665
	ctx.r9.s64 = 43581440;
	// addi r11,r11,23888
	ctx.r11.s64 = ctx.r11.s64 + 23888;
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
	// lwz r11,1332(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 1332);
	// clrlwi r10,r11,30
	ctx.r10.u64 = ctx.r11.u32 & 0x3;
	// subfic r10,r10,4
	xer.ca = ctx.r10.u32 <= 4;
	ctx.r10.u64 = static_cast<u64>(4) - ctx.r10.u64;
	// stw r11,536(r30)
	REX_STORE_U32(ctx.r30.u32 + 536, ctx.r11.u32);
	// addi r7,r10,15360
	ctx.r7.s64 = ctx.r10.s64 + 15360;
	// stw r9,540(r30)
	REX_STORE_U32(ctx.r30.u32 + 540, ctx.r9.u32);
	// cmplw cr6,r7,r8
	cr6.Compare<u32>(ctx.r7.u32, ctx.r8.u32, xer);
	// ble cr6,0x824c0638
	if (!cr6.gt) goto loc_824C0638;
	// li r31,0
	ctx.r31.s64 = 0;
	// b 0x824c0674
	goto loc_824C0674;
loc_824C0638:
	// lis r6,664
	ctx.r6.s64 = 43515904;
	// add r31,r11,r10
	ctx.r31.u64 = ctx.r11.u64 + ctx.r10.u64;
	// ori r3,r6,50176
	ctx.r3.u64 = ctx.r6.u64 | 50176;
	// li r5,4
	ctx.r5.s64 = 4;
	// subf r11,r10,r3
	ctx.r11.u64 = ctx.r3.u64 - ctx.r10.u64;
	// li r4,15360
	ctx.r4.s64 = 15360;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,540(r30)
	REX_STORE_U32(ctx.r30.u32 + 540, ctx.r11.u32);
	// addi r11,r31,15360
	ctx.r11.s64 = ctx.r31.s64 + 15360;
	// stw r11,536(r30)
	REX_STORE_U32(ctx.r30.u32 + 536, ctx.r11.u32);
	// bl 0x82791bd8
	ctx.lr = 0x824C0664;
	sub_82791BD8(ctx, base);
	// li r5,15360
	ctx.r5.s64 = 15360;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82790270
	ctx.lr = 0x824C0674;
	sub_82790270(ctx, base);
loc_824C0674:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// stw r31,-16600(r11)
	REX_STORE_U32(ctx.r11.u32 + -16600, ctx.r31.u32);
	// bl 0x824c0d18
	ctx.lr = 0x824C0680;
	sub_824C0D18(ctx, base);
	// bl 0x824c32e8
	ctx.lr = 0x824C0684;
	sub_824C32E8(ctx, base);
	// lis r29,-31984
	ctx.r29.s64 = -2096103424;
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// lis r4,2
	ctx.r4.s64 = 131072;
	// addi r11,r11,-21168
	ctx.r11.s64 = ctx.r11.s64 + -21168;
	// stw r3,-17100(r29)
	REX_STORE_U32(ctx.r29.u32 + -17100, ctx.r3.u32);
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// bl 0x82784098
	ctx.lr = 0x824C06A0;
	sub_82784098(ctx, base);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// li r26,0
	ctx.r26.s64 = 0;
	// addi r31,r11,-7228
	ctx.r31.s64 = ctx.r11.s64 + -7228;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r23,1
	ctx.r23.s64 = 1;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// stb r11,21(r31)
	REX_STORE_U8(ctx.r31.u32 + 21, ctx.r11.u8);
	// stb r11,23(r31)
	REX_STORE_U8(ctx.r31.u32 + 23, ctx.r11.u8);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// li r11,0
	ctx.r11.s64 = 0;
	// stfs f0,8(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// stw r26,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r26.u32);
	// stw r11,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// stb r11,20(r31)
	REX_STORE_U8(ctx.r31.u32 + 20, ctx.r11.u8);
	// mr r11,r23
	ctx.r11.u64 = ctx.r23.u64;
	// stb r11,0(r31)
	REX_STORE_U8(ctx.r31.u32 + 0, ctx.r11.u8);
	// li r11,0
	ctx.r11.s64 = 0;
	// stb r11,1(r31)
	REX_STORE_U8(ctx.r31.u32 + 1, ctx.r11.u8);
	// stb r11,2(r31)
	REX_STORE_U8(ctx.r31.u32 + 2, ctx.r11.u8);
	// stb r11,3(r31)
	REX_STORE_U8(ctx.r31.u32 + 3, ctx.r11.u8);
	// stb r11,4(r31)
	REX_STORE_U8(ctx.r31.u32 + 4, ctx.r11.u8);
	// lis r11,-31985
	ctx.r11.s64 = -2096168960;
	// lwz r7,21032(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 21032);
loc_824C0704:
	// clrlwi r11,r10,24
	ctx.r11.u64 = ctx.r10.u32 & 0xFF;
	// rlwinm r9,r11,27,5,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x7FFFFFF;
	// srawi r4,r11,5
	xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1F) != 0);
	ctx.r4.s64 = ctx.r11.s32 >> 5;
	// addi r9,r9,2856
	ctx.r9.s64 = ctx.r9.s64 + 2856;
	// addze r3,r4
	temp.s64 = ctx.r4.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r4.u32;
	ctx.r3.s64 = temp.s64;
	// rlwinm r6,r9,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r9,r3,5,0,26
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 5) & 0xFFFFFFE0;
	// lwzx r5,r6,r7
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r7.u32);
	// subf r6,r9,r11
	ctx.r6.u64 = ctx.r11.u64 - ctx.r9.u64;
	// slw r4,r23,r6
	ctx.r4.u64 = ctx.r6.u8 & 0x20 ? 0 : (ctx.r23.u32 << (ctx.r6.u8 & 0x3F));
	// and r3,r4,r5
	ctx.r3.u64 = ctx.r4.u64 & ctx.r5.u64;
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x824c0744
	if (cr6.eq) goto loc_824C0744;
	// clrlwi r11,r8,24
	ctx.r11.u64 = ctx.r8.u32 & 0xFF;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// clrlwi r8,r11,24
	ctx.r8.u64 = ctx.r11.u32 & 0xFF;
loc_824C0744:
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmpwi cr6,r10,11
	cr6.Compare<i32>(ctx.r10.s32, 11, xer);
	// blt cr6,0x824c0704
	if (cr6.lt) goto loc_824C0704;
	// clrlwi r10,r8,24
	ctx.r10.u64 = ctx.r8.u32 & 0xFF;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// bne cr6,0x824c0764
	if (!cr6.eq) goto loc_824C0764;
	// mr r26,r23
	ctx.r26.u64 = ctx.r23.u64;
	// stw r26,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r26.u32);
loc_824C0764:
	// cmpwi cr6,r26,0
	cr6.Compare<i32>(ctx.r26.s32, 0, xer);
	// bne cr6,0x824c0830
	if (!cr6.eq) goto loc_824C0830;
	// lwz r11,-17100(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + -17100);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x824c0780
	if (cr6.eq) goto loc_824C0780;
	// li r26,4
	ctx.r26.s64 = 4;
	// b 0x824c07fc
	goto loc_824C07FC;
loc_824C0780:
	// lwz r24,80(r1)
	ctx.r24.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// mr r25,r23
	ctx.r25.u64 = ctx.r23.u64;
	// li r27,0
	ctx.r27.s64 = 0;
loc_824C078C:
	// cmplwi cr6,r27,5
	cr6.Compare<u32>(ctx.r27.u32, 5, xer);
	// bgt cr6,0x824c07a4
	if (cr6.gt) goto loc_824C07A4;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x824c3580
	ctx.lr = 0x824C079C;
	sub_824C3580(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// b 0x824c07a8
	goto loc_824C07A8;
loc_824C07A4:
	// mr r28,r24
	ctx.r28.u64 = ctx.r24.u64;
loc_824C07A8:
	// li r29,0
	ctx.r29.s64 = 0;
	// cmpwi cr6,r28,0
	cr6.Compare<i32>(ctx.r28.s32, 0, xer);
	// ble cr6,0x824c07e0
	if (!cr6.gt) goto loc_824C07E0;
loc_824C07B4:
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x824c3648
	ctx.lr = 0x824C07C0;
	sub_824C3648(ctx, base);
	// clrlwi r9,r3,24
	ctx.r9.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x824c07dc
	if (cr6.eq) goto loc_824C07DC;
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// cmpw cr6,r29,r28
	cr6.Compare<i32>(ctx.r29.s32, ctx.r28.s32, xer);
	// blt cr6,0x824c07b4
	if (cr6.lt) goto loc_824C07B4;
	// b 0x824c07e0
	goto loc_824C07E0;
loc_824C07DC:
	// li r25,0
	ctx.r25.s64 = 0;
loc_824C07E0:
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// cmpwi cr6,r27,6
	cr6.Compare<i32>(ctx.r27.s32, 6, xer);
	// blt cr6,0x824c078c
	if (cr6.lt) goto loc_824C078C;
	// clrlwi r8,r25,24
	ctx.r8.u64 = ctx.r25.u32 & 0xFF;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x824c0800
	if (cr6.eq) goto loc_824C0800;
	// li r26,3
	ctx.r26.s64 = 3;
loc_824C07FC:
	// stw r26,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r26.u32);
loc_824C0800:
	// cmpwi cr6,r26,0
	cr6.Compare<i32>(ctx.r26.s32, 0, xer);
	// bne cr6,0x824c0830
	if (!cr6.eq) goto loc_824C0830;
	// bl 0x824c4f60
	ctx.lr = 0x824C080C;
	sub_824C4F60(ctx, base);
	// lwz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x824c082c
	if (cr6.eq) goto loc_824C082C;
	// li r26,2
	ctx.r26.s64 = 2;
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// stw r26,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r26.u32);
	// stw r11,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// b 0x824c083c
	goto loc_824C083C;
loc_824C082C:
	// lwz r26,12(r31)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
loc_824C0830:
	// cmpwi cr6,r26,1
	cr6.Compare<i32>(ctx.r26.s32, 1, xer);
	// mr r11,r23
	ctx.r11.u64 = ctx.r23.u64;
	// beq cr6,0x824c0840
	if (cr6.eq) goto loc_824C0840;
loc_824C083C:
	// li r11,0
	ctx.r11.s64 = 0;
loc_824C0840:
	// clrlwi r7,r11,24
	ctx.r7.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// bne cr6,0x824c0868
	if (!cr6.eq) goto loc_824C0868;
	// cmpwi cr6,r26,2
	cr6.Compare<i32>(ctx.r26.s32, 2, xer);
	// mr r11,r23
	ctx.r11.u64 = ctx.r23.u64;
	// beq cr6,0x824c085c
	if (cr6.eq) goto loc_824C085C;
	// li r11,0
	ctx.r11.s64 = 0;
loc_824C085C:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x824c0878
	if (cr6.eq) goto loc_824C0878;
loc_824C0868:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// li r3,216
	ctx.r3.s64 = 216;
	// lfs f1,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82543010
	ctx.lr = 0x824C0878;
	sub_82543010(ctx, base);
loc_824C0878:
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r29,r11,21328
	ctx.r29.s64 = ctx.r11.s64 + 21328;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x824e9858
	ctx.lr = 0x824C0888;
	sub_824E9858(ctx, base);
	// li r8,0
	ctx.r8.s64 = 0;
	// lwz r9,536(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 536);
	// lis r10,24
	ctx.r10.s64 = 1572864;
	// clrlwi r5,r9,20
	ctx.r5.u64 = ctx.r9.u32 & 0xFFF;
	// stb r8,4(r29)
	REX_STORE_U8(ctx.r29.u32 + 4, ctx.r8.u8);
	// lis r8,-32025
	ctx.r8.s64 = -2098790400;
	// subfic r11,r5,4096
	xer.ca = ctx.r5.u32 <= 4096;
	ctx.r11.u64 = static_cast<u64>(4096) - ctx.r5.u64;
	// addi r3,r8,21024
	ctx.r3.s64 = ctx.r8.s64 + 21024;
	// li r8,544
	ctx.r8.s64 = 544;
	// add r4,r11,r10
	ctx.r4.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r8,52(r3)
	REX_STORE_U32(ctx.r3.u32 + 52, ctx.r8.u32);
	// li r8,384
	ctx.r8.s64 = 384;
	// stw r8,56(r3)
	REX_STORE_U32(ctx.r3.u32 + 56, ctx.r8.u32);
	// li r8,2
	ctx.r8.s64 = 2;
	// stw r8,60(r3)
	REX_STORE_U32(ctx.r3.u32 + 60, ctx.r8.u32);
	// lwz r8,540(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 540);
	// cmplw cr6,r8,r4
	cr6.Compare<u32>(ctx.r8.u32, ctx.r4.u32, xer);
	// bge cr6,0x824c08d8
	if (!cr6.lt) goto loc_824C08D8;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x824c08f4
	goto loc_824C08F4;
loc_824C08D8:
	// add r9,r9,r11
	ctx.r9.u64 = ctx.r9.u64 + ctx.r11.u64;
	// subf r11,r11,r8
	ctx.r11.u64 = ctx.r8.u64 - ctx.r11.u64;
	// subf r11,r10,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r10.u64;
	// stw r11,540(r30)
	REX_STORE_U32(ctx.r30.u32 + 540, ctx.r11.u32);
	// add r11,r9,r10
	ctx.r11.u64 = ctx.r9.u64 + ctx.r10.u64;
	// stw r11,536(r30)
	REX_STORE_U32(ctx.r30.u32 + 536, ctx.r11.u32);
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
loc_824C08F4:
	// addi r9,r11,4095
	ctx.r9.s64 = ctx.r11.s64 + 4095;
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// rlwinm r8,r9,0,0,19
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFF000;
	// li r6,0
	ctx.r6.s64 = 0;
	// subf r10,r11,r8
	ctx.r10.u64 = ctx.r8.u64 - ctx.r11.u64;
	// lis r5,10280
	ctx.r5.s64 = 673710080;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// subf r10,r10,r7
	ctx.r10.u64 = ctx.r7.u64 - ctx.r10.u64;
	// ori r5,r5,390
	ctx.r5.u64 = ctx.r5.u64 | 390;
	// stw r6,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r6.u32);
	// addi r4,r1,88
	ctx.r4.s64 = ctx.r1.s64 + 88;
	// stw r11,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r11.u32);
	// stw r10,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r10.u32);
	// bl 0x824cfbe0
	ctx.lr = 0x824C092C;
	sub_824CFBE0(ctx, base);
	// lis r10,-32056
	ctx.r10.s64 = -2100822016;
	// lwz r11,536(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 536);
	// addi r7,r10,-28592
	ctx.r7.s64 = ctx.r10.s64 + -28592;
	// lwz r10,540(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 540);
	// clrlwi r9,r11,20
	ctx.r9.u64 = ctx.r11.u32 & 0xFFF;
	// subfic r9,r9,4096
	xer.ca = ctx.r9.u32 <= 4096;
	ctx.r9.u64 = static_cast<u64>(4096) - ctx.r9.u64;
	// lwz r8,268(r7)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r7.u32 + 268);
	// add r6,r8,r9
	ctx.r6.u64 = ctx.r8.u64 + ctx.r9.u64;
	// cmplw cr6,r10,r6
	cr6.Compare<u32>(ctx.r10.u32, ctx.r6.u32, xer);
	// bge cr6,0x824c095c
	if (!cr6.lt) goto loc_824C095C;
	// li r9,0
	ctx.r9.s64 = 0;
	// b 0x824c097c
	goto loc_824C097C;
loc_824C095C:
	// add r6,r11,r9
	ctx.r6.u64 = ctx.r11.u64 + ctx.r9.u64;
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
	// subf r5,r8,r10
	ctx.r5.u64 = ctx.r10.u64 - ctx.r8.u64;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// subf r10,r9,r5
	ctx.r10.u64 = ctx.r5.u64 - ctx.r9.u64;
	// mr r9,r6
	ctx.r9.u64 = ctx.r6.u64;
	// stw r11,536(r30)
	REX_STORE_U32(ctx.r30.u32 + 536, ctx.r11.u32);
	// stw r10,540(r30)
	REX_STORE_U32(ctx.r30.u32 + 540, ctx.r10.u32);
loc_824C097C:
	// clrlwi r4,r11,20
	ctx.r4.u64 = ctx.r11.u32 & 0xFFF;
	// stw r9,-9380(r31)
	REX_STORE_U32(ctx.r31.u32 + -9380, ctx.r9.u32);
	// lwz r8,292(r7)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r7.u32 + 292);
	// subfic r9,r4,4096
	xer.ca = ctx.r4.u32 <= 4096;
	ctx.r9.u64 = static_cast<u64>(4096) - ctx.r4.u64;
	// add r7,r8,r9
	ctx.r7.u64 = ctx.r8.u64 + ctx.r9.u64;
	// cmplw cr6,r10,r7
	cr6.Compare<u32>(ctx.r10.u32, ctx.r7.u32, xer);
	// bge cr6,0x824c09a8
	if (!cr6.lt) goto loc_824C09A8;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,-9376(r31)
	REX_STORE_U32(ctx.r31.u32 + -9376, ctx.r11.u32);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
loc_824C09A8:
	// add r6,r9,r11
	ctx.r6.u64 = ctx.r9.u64 + ctx.r11.u64;
	// add r11,r7,r11
	ctx.r11.u64 = ctx.r7.u64 + ctx.r11.u64;
	// subf r3,r8,r10
	ctx.r3.u64 = ctx.r10.u64 - ctx.r8.u64;
	// stw r6,-9376(r31)
	REX_STORE_U32(ctx.r31.u32 + -9376, ctx.r6.u32);
	// stw r11,536(r30)
	REX_STORE_U32(ctx.r30.u32 + 536, ctx.r11.u32);
	// subf r11,r9,r3
	ctx.r11.u64 = ctx.r3.u64 - ctx.r9.u64;
	// stw r11,540(r30)
	REX_STORE_U32(ctx.r30.u32 + 540, ctx.r11.u32);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824E4038) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x824E4040;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r31,r11,29700
	ctx.r31.s64 = ctx.r11.s64 + 29700;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x824E405C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// li r28,1
	ctx.r28.s64 = 1;
	// addi r11,r11,-32304
	ctx.r11.s64 = ctx.r11.s64 + -32304;
	// ld r11,6352(r11)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r11.u32 + 6352);
	// cmpld cr6,r11,r3
	cr6.Compare<u64>(ctx.r11.u64, ctx.r3.u64, xer);
	// beq cr6,0x824e4078
	if (cr6.eq) goto loc_824E4078;
	// li r28,0
	ctx.r28.s64 = 0;
loc_824E4078:
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// li r29,1
	ctx.r29.s64 = 1;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// lwz r10,468(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 468);
	// cmpwi cr6,r10,1
	cr6.Compare<i32>(ctx.r10.s32, 1, xer);
	// beq cr6,0x824e4094
	if (cr6.eq) goto loc_824E4094;
	// li r29,0
	ctx.r29.s64 = 0;
loc_824E4094:
	// addi r9,r31,-5496
	ctx.r9.s64 = ctx.r31.s64 + -5496;
	// lwz r8,0(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x824E40A4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r11,r11,-16536
	ctx.r11.s64 = ctx.r11.s64 + -16536;
	// addi r3,r11,54
	ctx.r3.s64 = ctx.r11.s64 + 54;
	// bl 0x824329a8
	ctx.lr = 0x824E40B8;
	sub_824329A8(ctx, base);
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// li r31,1
	ctx.r31.s64 = 1;
	// beq cr6,0x824e40c8
	if (cr6.eq) goto loc_824E40C8;
	// li r31,0
	ctx.r31.s64 = 0;
loc_824E40C8:
	// bl 0x8243c3b0
	ctx.lr = 0x824E40CC;
	sub_8243C3B0(ctx, base);
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// li r7,1
	ctx.r7.s64 = 1;
	// beq cr6,0x824e40dc
	if (cr6.eq) goto loc_824E40DC;
	// li r7,0
	ctx.r7.s64 = 0;
loc_824E40DC:
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r3,r30,32
	ctx.r3.s64 = ctx.r30.s64 + 32;
	// bl 0x824e4f50
	ctx.lr = 0x824E40F0;
	sub_824E4F50(ctx, base);
	// stw r3,28(r30)
	REX_STORE_U32(ctx.r30.u32 + 28, ctx.r3.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824E9710) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r11,23752(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x824e9738
	if (!cr6.eq) goto loc_824E9738;
	// li r10,0
	ctx.r10.s64 = 0;
	// b 0x824e9740
	goto loc_824E9740;
loc_824E9738:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r10,-14417(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + -14417);
loc_824E9740:
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// rlwinm r9,r10,2,22,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0x3FC;
	// addi r11,r11,15288
	ctx.r11.s64 = ctx.r11.s64 + 15288;
	// lis r10,-32226
	ctx.r10.s64 = -2111963136;
	// addi r8,r11,9696
	ctx.r8.s64 = ctx.r11.s64 + 9696;
	// lis r11,-31993
	ctx.r11.s64 = -2096693248;
	// addi r4,r10,32236
	ctx.r4.s64 = ctx.r10.s64 + 32236;
	// addi r31,r11,-26968
	ctx.r31.s64 = ctx.r11.s64 + -26968;
	// li r5,65
	ctx.r5.s64 = 65;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwzx r6,r9,r8
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r8.u32);
	// bl 0x8278fb80
	ctx.lr = 0x824E9770;
	sub_8278FB80(ctx, base);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// addi r6,r11,-24772
	ctx.r6.s64 = ctx.r11.s64 + -24772;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// li r4,0
	ctx.r4.s64 = 0;
	// lfs f1,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x824d54b8
	ctx.lr = 0x824E978C;
	sub_824D54B8(ctx, base);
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

DEFINE_REX_FUNC(sub_824EE700) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x824EE708;
	__savegprlr_24(ctx, base);
	// addi r12,r1,-72
	ctx.r12.s64 = ctx.r1.s64 + -72;
	// bl 0x82a03a68
	ctx.lr = 0x824EE710;
	__savefpr_24(ctx, base);
	// stwu r1,-272(r1)
	ea = -272 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// cmplwi cr6,r4,5
	cr6.Compare<u32>(ctx.r4.u32, 5, xer);
	// bgt cr6,0x824ee728
	if (cr6.gt) goto loc_824EE728;
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// bl 0x824c3580
	ctx.lr = 0x824EE724;
	sub_824C3580(ctx, base);
	// b 0x824ee72c
	goto loc_824EE72C;
loc_824EE728:
	// lwz r3,84(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
loc_824EE72C:
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// ble cr6,0x824ee984
	if (!cr6.gt) goto loc_824EE984;
	// cmpwi cr6,r3,4
	cr6.Compare<i32>(ctx.r3.s32, 4, xer);
	// ble cr6,0x824ee984
	if (!cr6.gt) goto loc_824EE984;
	// extsw r9,r3
	ctx.r9.s64 = ctx.r3.s32;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lis r10,-31934
	ctx.r10.s64 = -2092826624;
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// li r25,0
	ctx.r25.s64 = 0;
	// std r9,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r9.u64);
	// li r31,255
	ctx.r31.s64 = 255;
	// lfs f0,24988(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24988);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// li r26,36
	ctx.r26.s64 = 36;
	// addi r11,r11,-9508
	ctx.r11.s64 = ctx.r11.s64 + -9508;
	// stw r25,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r25.u32);
	// li r27,257
	ctx.r27.s64 = 257;
	// lbz r6,119(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// li r28,3
	ctx.r28.s64 = 3;
	// stb r31,81(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 81, ctx.r31.u8);
	// ori r5,r6,12
	ctx.r5.u64 = ctx.r6.u64 | 12;
	// sth r26,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r26.u16);
	// lfs f13,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// stb r31,82(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 82, ctx.r31.u8);
	// fmuls f10,f1,f13
	ctx.f10.f64 = f64(f32(ctx.f1.f64 * ctx.f13.f64));
	// lfs f13,-2252(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -2252);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// stfs f13,112(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// sth r27,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r27.u16);
	// addi r29,r10,24660
	ctx.r29.s64 = ctx.r10.s64 + 24660;
	// stb r28,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r28.u8);
	// lis r10,-31934
	ctx.r10.s64 = -2092826624;
	// stb r5,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r5.u8);
	// stb r31,83(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 83, ctx.r31.u8);
	// lfs f12,-560(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + -560);
	ctx.f12.f64 = f64(temp.f32);
	// fadds f31,f13,f12
	ctx.f31.f64 = f64(f32(ctx.f13.f64 + ctx.f12.f64));
	// lfs f11,-2276(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -2276);
	ctx.f11.f64 = f64(temp.f32);
	// fctiwz f9,f10
	ctx.f9.s64 = std::isnan(ctx.f10.f64) ? i64(INT_MIN) : (ctx.f10.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f10.f64));
	// stfs f11,108(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// stfiwx f9,0,r8
	REX_STORE_U32(ctx.r8.u32, ctx.f9.u32);
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lfs f11,-1744(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + -1744);
	ctx.f11.f64 = f64(temp.f32);
	// addi r10,r10,-240
	ctx.r10.s64 = ctx.r10.s64 + -240;
	// lfs f10,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f10.f64 = f64(temp.f32);
	// lfd f8,88(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f7,f8
	ctx.f7.f64 = f64(ctx.f8.s64);
	// frsp f13,f7
	ctx.f13.f64 = f64(f32(ctx.f7.f64));
	// lwz r30,84(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// fmuls f11,f13,f11
	ctx.f11.f64 = f64(f32(ctx.f13.f64 * ctx.f11.f64));
	// fdivs f6,f10,f13
	ctx.f6.f64 = f64(f32(ctx.f10.f64 / ctx.f13.f64));
	// cmpwi cr6,r30,255
	cr6.Compare<i32>(ctx.r30.s32, 255, xer);
	// fsubs f5,f0,f11
	ctx.f5.f64 = f64(f32(ctx.f0.f64 - ctx.f11.f64));
	// fsel f13,f5,f11,f0
	ctx.f13.f64 = ctx.f5.f64 >= 0.0 ? ctx.f11.f64 : ctx.f0.f64;
	// lfs f0,19796(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 19796);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lfs f11,25016(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 25016);
	ctx.f11.f64 = f64(temp.f32);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// fsubs f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// fsubs f4,f13,f11
	ctx.f4.f64 = f64(f32(ctx.f13.f64 - ctx.f11.f64));
	// lfs f11,-20(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -20);
	ctx.f11.f64 = f64(temp.f32);
	// fsubs f30,f13,f11
	ctx.f30.f64 = f64(f32(ctx.f13.f64 - ctx.f11.f64));
	// lfs f13,25020(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 25020);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// lfs f11,-1444(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -1444);
	ctx.f11.f64 = f64(temp.f32);
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// fsubs f13,f4,f13
	ctx.f13.f64 = f64(f32(ctx.f4.f64 - ctx.f13.f64));
	// fadds f25,f31,f30
	ctx.f25.f64 = f64(f32(ctx.f31.f64 + ctx.f30.f64));
	// fmadds f29,f13,f2,f11
	ctx.f29.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f2.f64, ctx.f11.f64)));
	// fmsubs f28,f6,f13,f12
	ctx.f28.f64 = f64(f32(std::fma(ctx.f6.f64, ctx.f13.f64, -ctx.f12.f64)));
	// fadds f27,f29,f0
	ctx.f27.f64 = f64(f32(ctx.f29.f64 + ctx.f0.f64));
	// fadds f24,f27,f28
	ctx.f24.f64 = f64(f32(ctx.f27.f64 + ctx.f28.f64));
	// bgt cr6,0x824ee858
	if (cr6.gt) goto loc_824EE858;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
loc_824EE858:
	// stb r11,80(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 80, ctx.r11.u8);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// li r24,64
	ctx.r24.s64 = 64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lfs f26,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f26.f64 = f64(temp.f32);
	// lis r11,22
	ctx.r11.s64 = 1441792;
	// stfs f26,120(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stb r24,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r24.u8);
	// ori r10,r11,145
	ctx.r10.u64 = ctx.r11.u64 | 145;
	// stfs f26,124(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stw r10,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r10.u32);
	// lwz r9,80(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// stw r9,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r9.u32);
	// bl 0x823bb340
	ctx.lr = 0x824EE890;
	sub_823BB340(ctx, base);
	// lis r8,22
	ctx.r8.s64 = 1441792;
	// stfs f31,112(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// ori r7,r8,146
	ctx.r7.u64 = ctx.r8.u64 | 146;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lfs f0,-11240(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11240);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f3,f30,f0
	ctx.f3.f64 = f64(f32(ctx.f30.f64 * ctx.f0.f64));
	// stw r7,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r7.u32);
	// stfs f3,124(r1)
	temp.f32 = f32(ctx.f3.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// bl 0x823bb340
	ctx.lr = 0x824EE8B8;
	sub_823BB340(ctx, base);
	// lis r6,22
	ctx.r6.s64 = 1441792;
	// stfs f25,112(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f25.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f26,124(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// ori r5,r6,147
	ctx.r5.u64 = ctx.r6.u64 | 147;
	// stw r5,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r5.u32);
	// bl 0x823bb340
	ctx.lr = 0x824EE8D4;
	sub_823BB340(ctx, base);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// stw r25,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r25.u32);
	// lbz r3,119(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// stfs f29,112(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// sth r26,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r26.u16);
	// cmpwi cr6,r30,255
	cr6.Compare<i32>(ctx.r30.s32, 255, xer);
	// sth r27,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r27.u16);
	// stb r28,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r28.u8);
	// lfs f0,-2272(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2272);
	ctx.f0.f64 = f64(temp.f32);
	// ori r11,r3,12
	ctx.r11.u64 = ctx.r3.u64 | 12;
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// stb r31,81(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 81, ctx.r31.u8);
	// stb r31,82(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 82, ctx.r31.u8);
	// stb r31,83(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 83, ctx.r31.u8);
	// stb r11,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r11.u8);
	// bgt cr6,0x824ee918
	if (cr6.gt) goto loc_824EE918;
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
loc_824EE918:
	// stb r31,80(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 80, ctx.r31.u8);
	// lis r9,22
	ctx.r9.s64 = 1441792;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f26,120(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// ori r8,r9,148
	ctx.r8.u64 = ctx.r9.u64 | 148;
	// stfs f26,124(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stb r24,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r24.u8);
	// stw r8,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r8.u32);
	// lwz r7,80(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// stw r7,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r7.u32);
	// bl 0x823bb340
	ctx.lr = 0x824EE944;
	sub_823BB340(ctx, base);
	// lis r6,22
	ctx.r6.s64 = 1441792;
	// lfs f0,0(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// fmuls f2,f28,f0
	ctx.f2.f64 = f64(f32(ctx.f28.f64 * ctx.f0.f64));
	// ori r5,r6,149
	ctx.r5.u64 = ctx.r6.u64 | 149;
	// stfs f27,112(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// stfs f2,124(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stw r5,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r5.u32);
	// bl 0x823bb340
	ctx.lr = 0x824EE968;
	sub_823BB340(ctx, base);
	// lis r4,22
	ctx.r4.s64 = 1441792;
	// stfs f24,112(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f24.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f26,124(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// ori r11,r4,150
	ctx.r11.u64 = ctx.r4.u64 | 150;
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// bl 0x823bb340
	ctx.lr = 0x824EE984;
	sub_823BB340(ctx, base);
loc_824EE984:
	// addi r1,r1,272
	ctx.r1.s64 = ctx.r1.s64 + 272;
	// addi r12,r1,-72
	ctx.r12.s64 = ctx.r1.s64 + -72;
	// bl 0x82a03ab4
	ctx.lr = 0x824EE990;
	__restfpr_24(ctx, base);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8250B588) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// bl 0x82a03a70
	ctx.lr = 0x8250B5A0;
	__savefpr_26(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mulli r10,r3,156
	ctx.r10.s64 = static_cast<i64>(ctx.r3.u64 * static_cast<u64>(156));
	// addi r11,r11,15168
	ctx.r11.s64 = ctx.r11.s64 + 15168;
	// xori r9,r3,1
	ctx.r9.u64 = ctx.r3.u64 ^ 1;
	// add r31,r10,r11
	ctx.r31.u64 = ctx.r10.u64 + ctx.r11.u64;
	// mulli r10,r9,156
	ctx.r10.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(156));
	// lbz r8,1(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// add r30,r10,r11
	ctx.r30.u64 = ctx.r10.u64 + ctx.r11.u64;
	// cmplwi cr6,r8,17
	cr6.Compare<u32>(ctx.r8.u32, 17, xer);
	// bne cr6,0x8250b690
	if (!cr6.eq) goto loc_8250B690;
	// lbz r7,55(r31)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r31.u32 + 55);
	// cmplwi cr6,r7,4
	cr6.Compare<u32>(ctx.r7.u32, 4, xer);
	// bne cr6,0x8250b690
	if (!cr6.eq) goto loc_8250B690;
	// lhz r6,50(r31)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r31.u32 + 50);
	// cmplwi cr6,r6,462
	cr6.Compare<u32>(ctx.r6.u32, 462, xer);
	// bne cr6,0x8250b690
	if (!cr6.eq) goto loc_8250B690;
	// lfs f0,12(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,12(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f12,f0,f13
	ctx.f12.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// lfs f11,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f10,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f10.f64 = f64(temp.f32);
	// fsubs f2,f11,f10
	ctx.f2.f64 = f64(f32(ctx.f11.f64 - ctx.f10.f64));
	// fneg f1,f12
	ctx.f1.u64 = ctx.f12.u64 ^ 0x8000000000000000;
	// bl 0x829ffda8
	ctx.lr = 0x8250B604;
	sub_829FFDA8(ctx, base);
	// frsp f9,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lfs f0,-14120(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14120);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f8,f9,f0
	ctx.f8.f64 = f64(f32(ctx.f9.f64 * ctx.f0.f64));
	// fctiwz f7,f8
	ctx.f7.s64 = std::isnan(ctx.f8.f64) ? i64(INT_MIN) : (ctx.f8.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f8.f64));
	// stfiwx f7,0,r5
	REX_STORE_U32(ctx.r5.u32, ctx.f7.u32);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// extsw r4,r11
	ctx.r4.s64 = ctx.r11.s32;
	// stw r11,20(r30)
	REX_STORE_U32(ctx.r30.u32 + 20, ctx.r11.u32);
	// lfs f28,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f28.f64 = f64(temp.f32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// std r4,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r4.u64);
	// lfd f6,80(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// lfs f27,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f27.f64 = f64(temp.f32);
	// lfs f26,12(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f26.f64 = f64(temp.f32);
	// lfs f30,-14124(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14124);
	ctx.f30.f64 = f64(temp.f32);
	// frsp f31,f5
	ctx.f31.f64 = f64(f32(ctx.f5.f64));
	// fmuls f1,f31,f30
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f30.f64));
	// bl 0x82a00208
	ctx.lr = 0x8250B65C;
	sub_82A00208(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmuls f1,f31,f30
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f30.f64));
	// lfs f29,-13856(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13856);
	ctx.f29.f64 = f64(temp.f32);
	// frsp f4,f0
	ctx.f4.f64 = f64(f32(ctx.f0.f64));
	// fmadds f31,f4,f29,f28
	ctx.f31.f64 = f64(f32(std::fma(ctx.f4.f64, ctx.f29.f64, ctx.f28.f64)));
	// bl 0x82a00130
	ctx.lr = 0x8250B678;
	sub_82A00130(ctx, base);
	// frsp f3,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f3.f64 = f64(f32(ctx.f1.f64));
	// stfs f31,4(r30)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r30.u32 + 4, temp.u32);
	// stfs f27,8(r30)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r30.u32 + 8, temp.u32);
	// fneg f2,f3
	ctx.f2.u64 = ctx.f3.u64 ^ 0x8000000000000000;
	// fmadds f0,f2,f29,f26
	ctx.f0.f64 = f64(f32(std::fma(ctx.f2.f64, ctx.f29.f64, ctx.f26.f64)));
	// stfs f0,12(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 12, temp.u32);
loc_8250B690:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// addi r12,r1,-24
	ctx.r12.s64 = ctx.r1.s64 + -24;
	// bl 0x82a03abc
	ctx.lr = 0x8250B69C;
	__restfpr_26(ctx, base);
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

DEFINE_REX_FUNC(sub_8251A3C8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// lbz r7,23744(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 23744);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmplwi cr6,r7,6
	cr6.Compare<u32>(ctx.r7.u32, 6, xer);
	// stb r11,-7251(r10)
	REX_STORE_U8(ctx.r10.u32 + -7251, ctx.r11.u8);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// addi r11,r11,7952
	ctx.r11.s64 = ctx.r11.s64 + 7952;
	// beq cr6,0x8251a404
	if (cr6.eq) goto loc_8251A404;
	// li r10,1
	ctx.r10.s64 = 1;
	// stb r10,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r10.u8);
	// b 0x8251a40c
	goto loc_8251A40C;
loc_8251A404:
	// li r10,0
	ctx.r10.s64 = 0;
	// stb r10,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r10.u8);
loc_8251A40C:
	// stb r10,1(r11)
	REX_STORE_U8(ctx.r11.u32 + 1, ctx.r10.u8);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r11,8044
	ctx.r11.s64 = ctx.r11.s64 + 8044;
	// stb r10,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r10.u8);
	// stb r10,1(r11)
	REX_STORE_U8(ctx.r11.u32 + 1, ctx.r10.u8);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// lbz r11,14870(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 14870);
	// stb r11,6083(r10)
	REX_STORE_U8(ctx.r10.u32 + 6083, ctx.r11.u8);
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// li r11,0
	ctx.r11.s64 = 0;
	// stb r11,7931(r10)
	REX_STORE_U8(ctx.r10.u32 + 7931, ctx.r11.u8);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r11,15168
	ctx.r11.s64 = ctx.r11.s64 + 15168;
	// sth r10,44(r11)
	REX_STORE_U16(ctx.r11.u32 + 44, ctx.r10.u16);
	// sth r10,200(r11)
	REX_STORE_U16(ctx.r11.u32 + 200, ctx.r10.u16);
	// bl 0x8251bc60
	ctx.lr = 0x8251A458;
	sub_8251BC60(ctx, base);
	// cmplwi cr6,r7,6
	cr6.Compare<u32>(ctx.r7.u32, 6, xer);
	// bne cr6,0x8251a488
	if (!cr6.eq) goto loc_8251A488;
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// sth r11,7992(r10)
	REX_STORE_U16(ctx.r10.u32 + 7992, ctx.r11.u16);
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// stb r11,7926(r10)
	REX_STORE_U8(ctx.r10.u32 + 7926, ctx.r11.u8);
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// stb r11,-7249(r10)
	REX_STORE_U8(ctx.r10.u32 + -7249, ctx.r11.u8);
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// li r11,-1
	ctx.r11.s64 = -1;
	// sth r11,7988(r10)
	REX_STORE_U16(ctx.r10.u32 + 7988, ctx.r11.u16);
loc_8251A488:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8251D8F0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8251D8F8;
	__savegprlr_29(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r31,-31974
	ctx.r31.s64 = -2095448064;
	// li r4,2
	ctx.r4.s64 = 2;
	// lhz r11,25756(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 25756);
	// extsh r10,r11
	ctx.r10.s64 = ctx.r11.s16;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// addi r30,r11,8068
	ctx.r30.s64 = ctx.r11.s64 + 8068;
	// rlwinm r11,r10,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// add r3,r11,r30
	ctx.r3.u64 = ctx.r11.u64 + ctx.r30.u64;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r29,23752(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// bl 0x8251c2d0
	ctx.lr = 0x8251D928;
	sub_8251C2D0(ctx, base);
	// lhz r11,25756(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 25756);
	// li r4,2
	ctx.r4.s64 = 2;
	// extsh r9,r11
	ctx.r9.s64 = ctx.r11.s16;
	// rlwinm r8,r9,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r3,r8,r30
	ctx.r3.u64 = REX_LOAD_U16(ctx.r8.u32 + ctx.r30.u32);
	// bl 0x8251ca28
	ctx.lr = 0x8251D940;
	sub_8251CA28(ctx, base);
	// clrlwi r7,r3,24
	ctx.r7.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq cr6,0x8251d968
	if (cr6.eq) goto loc_8251D968;
	// lhz r10,25756(r31)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r31.u32 + 25756);
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// li r11,1
	ctx.r11.s64 = 1;
	// addi r6,r10,-1
	ctx.r6.s64 = ctx.r10.s64 + -1;
	// stw r11,25760(r9)
	REX_STORE_U32(ctx.r9.u32 + 25760, ctx.r11.u32);
	// sth r6,25756(r31)
	REX_STORE_U16(ctx.r31.u32 + 25756, ctx.r6.u16);
	// b 0x8251d9a4
	goto loc_8251D9A4;
loc_8251D968:
	// lhz r11,25756(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 25756);
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// rlwinm r3,r4,1,0,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 1) & 0xFFFFFFFE;
	// li r4,2
	ctx.r4.s64 = 2;
	// lhzx r3,r3,r30
	ctx.r3.u64 = REX_LOAD_U16(ctx.r3.u32 + ctx.r30.u32);
	// bl 0x8251d0d0
	ctx.lr = 0x8251D980;
	sub_8251D0D0(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8251d9a4
	if (cr6.eq) goto loc_8251D9A4;
	// li r10,1
	ctx.r10.s64 = 1;
	// li r9,4
	ctx.r9.s64 = 4;
	// li r8,5
	ctx.r8.s64 = 5;
	// stb r10,0(r29)
	REX_STORE_U8(ctx.r29.u32 + 0, ctx.r10.u8);
	// stb r9,1(r29)
	REX_STORE_U8(ctx.r29.u32 + 1, ctx.r9.u8);
	// stb r8,2(r29)
	REX_STORE_U8(ctx.r29.u32 + 2, ctx.r8.u8);
loc_8251D9A4:
	// lhz r6,25756(r31)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r31.u32 + 25756);
	// lbz r7,0(r29)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r29.u32 + 0);
	// extsh r5,r6
	ctx.r5.s64 = ctx.r6.s16;
	// lbz r11,1(r29)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r29.u32 + 1);
	// lbz r10,2(r29)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r29.u32 + 2);
	// rlwinm r4,r5,1,0,30
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 1) & 0xFFFFFFFE;
	// sth r7,80(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 80, ctx.r7.u16);
	// sth r11,82(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 82, ctx.r11.u16);
	// sth r10,84(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 84, ctx.r10.u16);
	// lhzx r3,r4,r30
	ctx.r3.u64 = REX_LOAD_U16(ctx.r4.u32 + ctx.r30.u32);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// bne cr6,0x8251d9ec
	if (!cr6.eq) goto loc_8251D9EC;
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// li r5,1
	ctx.r5.s64 = 1;
	// addi r6,r11,19392
	ctx.r6.s64 = ctx.r11.s64 + 19392;
	// li r4,4
	ctx.r4.s64 = 4;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x8251c4f0
	ctx.lr = 0x8251D9EC;
	sub_8251C4F0(ctx, base);
loc_8251D9EC:
	// lhz r9,80(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 80);
	// lhz r7,82(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 82);
	// lhz r5,84(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 84);
	// stb r9,0(r29)
	REX_STORE_U8(ctx.r29.u32 + 0, ctx.r9.u8);
	// stb r7,1(r29)
	REX_STORE_U8(ctx.r29.u32 + 1, ctx.r7.u8);
	// stb r5,2(r29)
	REX_STORE_U8(ctx.r29.u32 + 2, ctx.r5.u8);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82529F58) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82529F60;
	__savegprlr_27(ctx, base);
	// stfd f30,-64(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -64, ctx.f30.u64);
	// stfd f31,-56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -56, ctx.f31.u64);
	// stwu r1,-208(r1)
	ea = -208 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lwz r7,4(r27)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
	// cmpwi cr6,r7,4
	cr6.Compare<i32>(ctx.r7.s32, 4, xer);
	// bgt cr6,0x8252a138
	if (cr6.gt) goto loc_8252A138;
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// lwz r11,-18556(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -18556);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x82529f98
	if (cr6.eq) goto loc_82529F98;
	// bl 0x8253e8f0
	ctx.lr = 0x82529F94;
	sub_8253E8F0(ctx, base);
	// mr r7,r3
	ctx.r7.u64 = ctx.r3.u64;
loc_82529F98:
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// li r4,720
	ctx.r4.s64 = 720;
	// li r3,1280
	ctx.r3.s64 = 1280;
	// lwz r29,-29500(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + -29500);
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// lwz r28,-29496(r11)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r11.u32 + -29496);
	// bl 0x823bf868
	ctx.lr = 0x82529FB4;
	sub_823BF868(ctx, base);
	// lis r11,-31990
	ctx.r11.s64 = -2096496640;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r31,r11,-23896
	ctx.r31.s64 = ctx.r11.s64 + -23896;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addis r5,r7,6
	ctx.r5.s64 = ctx.r7.s64 + 393216;
	// li r3,-1
	ctx.r3.s64 = -1;
	// stw r10,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r10.u32);
	// li r8,36
	ctx.r8.s64 = 36;
	// lfs f31,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f31.f64 = f64(temp.f32);
	// lbz r9,119(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f30,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f30.f64 = f64(temp.f32);
	// ori r4,r9,12
	ctx.r4.u64 = ctx.r9.u64 | 12;
	// stfs f0,0(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// li r6,257
	ctx.r6.s64 = 257;
	// stfs f0,4(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r5,r5,118
	ctx.r5.s64 = ctx.r5.s64 + 118;
	// sth r8,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r8.u16);
	// lfs f0,-6332(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6332);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,112(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// stb r10,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r10.u8);
	// sth r6,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r6.u16);
	// stw r5,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r5.u32);
	// stb r4,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r4.u8);
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// stw r3,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r3.u32);
	// stfs f0,120(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stfs f0,124(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// bl 0x82521328
	ctx.lr = 0x8252A030;
	sub_82521328(ctx, base);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// addi r11,r11,21020
	ctx.r11.s64 = ctx.r11.s64 + 21020;
	// beq cr6,0x8252a0b4
	if (cr6.eq) goto loc_8252A0B4;
	// cmpwi cr6,r3,2
	cr6.Compare<i32>(ctx.r3.s32, 2, xer);
	// addi r11,r11,-8
	ctx.r11.s64 = ctx.r11.s64 + -8;
	// beq cr6,0x8252a080
	if (cr6.eq) goto loc_8252A080;
	// srawi r10,r30,1
	xer.ca = (ctx.r30.s32 < 0) & ((ctx.r30.u32 & 0x1) != 0);
	ctx.r10.s64 = ctx.r30.s32 >> 1;
	// addze r9,r10
	temp.s64 = ctx.r10.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r10.u32;
	ctx.r9.s64 = temp.s64;
	// rlwinm r8,r9,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// subf r7,r8,r30
	ctx.r7.u64 = ctx.r30.u64 - ctx.r8.u64;
	// rlwinm r6,r7,1,0,30
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r5,r6,r11
	ctx.r5.u64 = REX_LOAD_U16(ctx.r6.u32 + ctx.r11.u32);
	// extsh r3,r5
	ctx.r3.s64 = ctx.r5.s16;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// stfs f12,108(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// b 0x8252a0e4
	goto loc_8252A0E4;
loc_8252A080:
	// srawi r10,r30,2
	xer.ca = (ctx.r30.s32 < 0) & ((ctx.r30.u32 & 0x3) != 0);
	ctx.r10.s64 = ctx.r30.s32 >> 2;
	// addze r9,r10
	temp.s64 = ctx.r10.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r10.u32;
	ctx.r9.s64 = temp.s64;
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// subf r7,r8,r30
	ctx.r7.u64 = ctx.r30.u64 - ctx.r8.u64;
	// rlwinm r6,r7,1,0,30
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r5,r6,r11
	ctx.r5.u64 = REX_LOAD_U16(ctx.r6.u32 + ctx.r11.u32);
	// extsh r3,r5
	ctx.r3.s64 = ctx.r5.s16;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.fpscr.DisableFlushMode();
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// stfs f9,108(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// b 0x8252a0e4
	goto loc_8252A0E4;
loc_8252A0B4:
	// srawi r10,r30,1
	xer.ca = (ctx.r30.s32 < 0) & ((ctx.r30.u32 & 0x1) != 0);
	ctx.r10.s64 = ctx.r30.s32 >> 1;
	// addze r9,r10
	temp.s64 = ctx.r10.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r10.u32;
	ctx.r9.s64 = temp.s64;
	// rlwinm r8,r9,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// subf r7,r8,r30
	ctx.r7.u64 = ctx.r30.u64 - ctx.r8.u64;
	// rlwinm r6,r7,1,0,30
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r5,r6,r11
	ctx.r5.u64 = REX_LOAD_U16(ctx.r6.u32 + ctx.r11.u32);
	// extsh r3,r5
	ctx.r3.s64 = ctx.r5.s16;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// lfd f8,80(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f7,f8
	ctx.fpscr.DisableFlushMode();
	ctx.f7.f64 = f64(ctx.f8.s64);
	// frsp f6,f7
	ctx.f6.f64 = f64(f32(ctx.f7.f64));
	// stfs f6,108(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
loc_8252A0E4:
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// beq cr6,0x8252a11c
	if (cr6.eq) goto loc_8252A11C;
	// bl 0x8253e3c8
	ctx.lr = 0x8252A0F4;
	sub_8253E3C8(ctx, base);
	// cmpwi cr6,r3,3
	cr6.Compare<i32>(ctx.r3.s32, 3, xer);
	// bne cr6,0x8252a114
	if (!cr6.eq) goto loc_8252A114;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// mulli r10,r30,140
	ctx.r10.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(140));
	// addi r11,r11,12864
	ctx.r11.s64 = ctx.r11.s64 + 12864;
	// lwzx r9,r10,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// cmpwi cr6,r9,4
	cr6.Compare<i32>(ctx.r9.s32, 4, xer);
	// beq cr6,0x8252a11c
	if (cr6.eq) goto loc_8252A11C;
loc_8252A114:
	// li r8,127
	ctx.r8.s64 = 127;
	// stb r8,128(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 128, ctx.r8.u8);
loc_8252A11C:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x823bb470
	ctx.lr = 0x8252A124;
	sub_823BB470(ctx, base);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stfs f31,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// stfs f30,4(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// bl 0x823bf868
	ctx.lr = 0x8252A138;
	sub_823BF868(ctx, base);
loc_8252A138:
	// addi r1,r1,208
	ctx.r1.s64 = ctx.r1.s64 + 208;
	// lfd f30,-64(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// lfd f31,-56(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8253C8D0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8253C8D8;
	__savegprlr_29(ctx, base);
	// stfd f31,-40(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -40, ctx.f31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// li r29,1
	ctx.r29.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// bl 0x8253b738
	ctx.lr = 0x8253C8F8;
	sub_8253B738(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// ble cr6,0x8253c924
	if (!cr6.gt) goto loc_8253C924;
	// rotlwi r11,r4,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r4.u32, 0);
	// cmplwi cr6,r11,2
	cr6.Compare<u32>(ctx.r11.u32, 2, xer);
	// blt cr6,0x8253c918
	if (cr6.lt) goto loc_8253C918;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r11.u32);
	// b 0x8253c948
	goto loc_8253C948;
loc_8253C918:
	// addi r10,r11,1
	ctx.r10.s64 = ctx.r11.s64 + 1;
	// stw r10,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r10.u32);
	// b 0x8253c948
	goto loc_8253C948;
loc_8253C924:
	// bge cr6,0x8253c948
	if (!cr6.lt) goto loc_8253C948;
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x8253c940
	if (!cr6.eq) goto loc_8253C940;
	// li r9,2
	ctx.r9.s64 = 2;
	// stw r9,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r9.u32);
	// b 0x8253c948
	goto loc_8253C948;
loc_8253C940:
	// addi r8,r11,-1
	ctx.r8.s64 = ctx.r11.s64 + -1;
	// stw r8,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r8.u32);
loc_8253C948:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// lfs f31,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// beq cr6,0x8253c970
	if (cr6.eq) goto loc_8253C970;
	// lwz r7,4(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplw cr6,r4,r7
	cr6.Compare<u32>(ctx.r4.u32, ctx.r7.u32, xer);
	// beq cr6,0x8253c970
	if (cr6.eq) goto loc_8253C970;
	// li r3,9
	ctx.r3.s64 = 9;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82543010
	ctx.lr = 0x8253C970;
	sub_82543010(ctx, base);
loc_8253C970:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// mulli r6,r30,44
	ctx.r6.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(44));
	// addi r11,r11,4576
	ctx.r11.s64 = ctx.r11.s64 + 4576;
	// addi r5,r11,8
	ctx.r5.s64 = ctx.r11.s64 + 8;
	// lwzx r30,r6,r5
	ctx.r30.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r5.u32);
	// andi. r4,r30,272
	ctx.r4.u64 = ctx.r30.u64 & 272;
	cr0.Compare<i32>(ctx.r4.s32, 0, xer);
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// beq cr6,0x8253c9ec
	if (cr6.eq) goto loc_8253C9EC;
	// bl 0x823b1358
	ctx.lr = 0x8253C994;
	sub_823B1358(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x8253c9ec
	if (cr6.eq) goto loc_8253C9EC;
	// li r3,60
	ctx.r3.s64 = 60;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82543010
	ctx.lr = 0x8253C9A8;
	sub_82543010(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x8253c9c8
	if (cr6.lt) goto loc_8253C9C8;
	// beq cr6,0x8253c9c0
	if (cr6.eq) goto loc_8253C9C0;
	// li r31,3
	ctx.r31.s64 = 3;
	// b 0x8253c9cc
	goto loc_8253C9CC;
loc_8253C9C0:
	// li r31,7
	ctx.r31.s64 = 7;
	// b 0x8253c9cc
	goto loc_8253C9CC;
loc_8253C9C8:
	// li r31,6
	ctx.r31.s64 = 6;
loc_8253C9CC:
	// li r11,15
	ctx.r11.s64 = 15;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// bl 0x823b16f0
	ctx.lr = 0x8253C9DC;
	sub_823B16F0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lfd f31,-40(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -40);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_8253C9EC:
	// andi. r10,r30,544
	ctx.r10.u64 = ctx.r30.u64 & 544;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x8253ca20
	if (cr6.eq) goto loc_8253CA20;
	// bl 0x823b1358
	ctx.lr = 0x8253C9FC;
	sub_823B1358(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x8253ca20
	if (cr6.eq) goto loc_8253CA20;
	// li r3,5
	ctx.r3.s64 = 5;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82543010
	ctx.lr = 0x8253CA10;
	sub_82543010(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lfd f31,-40(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -40);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_8253CA20:
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lfd f31,-40(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -40);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82547268) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82547270;
	__savegprlr_29(ctx, base);
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03a78
	ctx.lr = 0x82547278;
	__savefpr_28(ctx, base);
	// stwu r1,-336(r1)
	ea = -336 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r7
	ctx.r29.u64 = ctx.r7.u64;
	// fmr f29,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f29.f64 = ctx.f1.f64;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lfs f13,8(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 8);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f13,f13,f13
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f13.f64));
	// lfs f0,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fmadds f1,f0,f0,f13
	ctx.f1.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f0.f64, ctx.f13.f64)));
	// bl 0x82a00128
	ctx.lr = 0x8254729C;
	sub_82A00128(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r31,r11,-5900
	ctx.r31.s64 = ctx.r11.s64 + -5900;
	// lfs f28,-5680(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -5680);
	ctx.f28.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f28
	cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// beq cr6,0x82547480
	if (cr6.eq) goto loc_82547480;
	// lfs f12,8(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 8);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f28
	cr6.Compare(ctx.f12.f64, ctx.f28.f64);
	// beq cr6,0x82547480
	if (cr6.eq) goto loc_82547480;
	// lfs f11,4(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 4);
	ctx.f11.f64 = f64(temp.f32);
	// fdivs f1,f11,f0
	ctx.f1.f64 = f64(f32(ctx.f11.f64 / ctx.f0.f64));
	// bl 0x829ffcc0
	ctx.lr = 0x825472CC;
	sub_829FFCC0(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lfs f10,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f9,8(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 8);
	ctx.f9.f64 = f64(temp.f32);
	// fdivs f1,f10,f9
	ctx.f1.f64 = f64(f32(ctx.f10.f64 / ctx.f9.f64));
	// frsp f8,f0
	ctx.f8.f64 = f64(f32(ctx.f0.f64));
	// fneg f30,f8
	ctx.f30.u64 = ctx.f8.u64 ^ 0x8000000000000000;
	// bl 0x829ffcc0
	ctx.lr = 0x825472E8;
	sub_829FFCC0(ctx, base);
	// frsp f6,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = f64(f32(ctx.f1.f64));
	// lfs f7,8(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 8);
	ctx.f7.f64 = f64(temp.f32);
	// fcmpu cr6,f7,f28
	cr6.Compare(ctx.f7.f64, ctx.f28.f64);
	// fneg f31,f6
	ctx.f31.u64 = ctx.f6.u64 ^ 0x8000000000000000;
	// ble cr6,0x82547308
	if (!cr6.gt) goto loc_82547308;
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lfs f0,17164(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 17164);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f31,f31,f0
	ctx.f31.f64 = f64(f32(ctx.f31.f64 + ctx.f0.f64));
loc_82547308:
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// bl 0x82312288
	ctx.lr = 0x82547314;
	sub_82312288(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82547324:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82547324
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82547324;
	// addi r3,r1,208
	ctx.r3.s64 = ctx.r1.s64 + 208;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82312358
	ctx.lr = 0x82547344;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82547354:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82547354
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82547354;
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// addi r5,r1,128
	ctx.r5.s64 = ctx.r1.s64 + 128;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// lvx128 v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,160
	ctx.r11.s64 = ctx.r1.s64 + 160;
	// lvx128 v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,176
	ctx.r10.s64 = ctx.r1.s64 + 176;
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
	// addi r9,r1,192
	ctx.r9.s64 = ctx.r1.s64 + 192;
	// lvx128 v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// lvx128 v8,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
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
	// lvx128 v10,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// li r9,8
	ctx.r9.s64 = 8;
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
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v11,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,112
	ctx.r6.s64 = ctx.r1.s64 + 112;
	// vmrghw v10,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,128
	ctx.r5.s64 = ctx.r1.s64 + 128;
	// stvx v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82547468:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82547468
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82547468;
	// b 0x825474dc
	goto loc_825474DC;
loc_82547480:
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// li r9,8
	ctx.r9.s64 = 8;
	// vupkd3d128 v0,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// vpermwi128 v9,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v8,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v7,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// vpermwi128 v6,v0,171
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x54));
	// stvx v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// stvx v8,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// stvx v7,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// stvx v6,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_825474C8:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x825474c8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_825474C8;
loc_825474DC:
	// lfs f5,140(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 140);
	ctx.f5.f64 = f64(temp.f32);
	// fdivs f4,f29,f5
	ctx.f4.f64 = f64(f32(ctx.f29.f64 / ctx.f5.f64));
	// lfs f0,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f30,f4,f0
	ctx.f30.f64 = f64(f32(ctx.f4.f64 * ctx.f0.f64));
	// bl 0x8276b6a8
	ctx.lr = 0x825474F0;
	sub_8276B6A8(ctx, base);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// addi r31,r30,96
	ctx.r31.s64 = ctx.r30.s64 + 96;
	// lfs f31,-32604(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f31.f64 = f64(temp.f32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// fsubs f3,f1,f31
	ctx.f3.f64 = f64(f32(ctx.f1.f64 - ctx.f31.f64));
	// lfs f29,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f29.f64 = f64(temp.f32);
	// fmuls f2,f3,f30
	ctx.f2.f64 = f64(f32(ctx.f3.f64 * ctx.f30.f64));
	// fmuls f1,f2,f29
	ctx.f1.f64 = f64(f32(ctx.f2.f64 * ctx.f29.f64));
	// stfs f1,0(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x82547518;
	sub_8276B6A8(ctx, base);
	// fsubs f0,f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64 - ctx.f31.f64));
	// fmuls f13,f0,f30
	ctx.f13.f64 = f64(f32(ctx.f0.f64 * ctx.f30.f64));
	// fmuls f12,f13,f29
	ctx.f12.f64 = f64(f32(ctx.f13.f64 * ctx.f29.f64));
	// stfs f12,100(r30)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r30.u32 + 100, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x8254752C;
	sub_8276B6A8(ctx, base);
	// fsubs f11,f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f11.f64 = f64(f32(ctx.f1.f64 - ctx.f31.f64));
	// addi r4,r1,192
	ctx.r4.s64 = ctx.r1.s64 + 192;
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// addi r11,r1,160
	ctx.r11.s64 = ctx.r1.s64 + 160;
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// lvx128 v5,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v4,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v3,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v2,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// fmuls f10,f11,f30
	ctx.f10.f64 = f64(f32(ctx.f11.f64 * ctx.f30.f64));
	// fmuls f9,f10,f29
	ctx.f9.f64 = f64(f32(ctx.f10.f64 * ctx.f29.f64));
	// stfs f9,104(r30)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r30.u32 + 104, temp.u32);
	// lvx128 v0,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// lvx128 v1,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmaddfp v13,v4,v13,v5
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v5.f32)));
	// vmaddfp v13,v12,v3,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v3.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v0,v0,v2,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v2.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vaddfp v31,v0,v1
	simde_mm_store_ps(ctx.v31.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v1.f32)));
	// stvx v31,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x8276b6a8
	ctx.lr = 0x82547588;
	sub_8276B6A8(ctx, base);
	// fsubs f8,f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f8.f64 = f64(f32(ctx.f1.f64 - ctx.f31.f64));
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// stfs f28,116(r30)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r30.u32 + 116, temp.u32);
	// lfs f30,24660(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24660);
	ctx.f30.f64 = f64(temp.f32);
	// fmuls f7,f8,f30
	ctx.f7.f64 = f64(f32(ctx.f8.f64 * ctx.f30.f64));
	// stfs f7,112(r30)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r30.u32 + 112, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x825475A4;
	sub_8276B6A8(ctx, base);
	// fsubs f6,f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = f64(f32(ctx.f1.f64 - ctx.f31.f64));
	// fmuls f5,f6,f30
	ctx.f5.f64 = f64(f32(ctx.f6.f64 * ctx.f30.f64));
	// stfs f5,120(r30)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r30.u32 + 120, temp.u32);
	// addi r1,r1,336
	ctx.r1.s64 = ctx.r1.s64 + 336;
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03ac4
	ctx.lr = 0x825475BC;
	__restfpr_28(ctx, base);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82586EF0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// rlwinm r11,r4,0,30,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x2;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82586f68
	if (cr6.eq) goto loc_82586F68;
	// addi r30,r31,-4
	ctx.r30.s64 = ctx.r31.s64 + -4;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mulli r10,r11,44
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(44));
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// add r10,r10,r31
	ctx.r10.u64 = ctx.r10.u64 + ctx.r31.u64;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// blt cr6,0x82586f4c
	if (cr6.lt) goto loc_82586F4C;
	// lis r9,-32214
	ctx.r9.s64 = -2111176704;
	// addi r9,r9,-10592
	ctx.r9.s64 = ctx.r9.s64 + -10592;
loc_82586F38:
	// addi r10,r10,-44
	ctx.r10.s64 = ctx.r10.s64 + -44;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// bge cr6,0x82586f38
	if (!cr6.lt) goto loc_82586F38;
loc_82586F4C:
	// clrlwi r10,r4,31
	ctx.r10.u64 = ctx.r4.u32 & 0x1;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x82586f60
	if (cr6.eq) goto loc_82586F60;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82a00840
	ctx.lr = 0x82586F60;
	sub_82A00840(ctx, base);
loc_82586F60:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// b 0x82586f8c
	goto loc_82586F8C;
loc_82586F68:
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// clrlwi r9,r4,31
	ctx.r9.u64 = ctx.r4.u32 & 0x1;
	// addi r11,r11,-10592
	ctx.r11.s64 = ctx.r11.s64 + -10592;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// beq cr6,0x82586f88
	if (cr6.eq) goto loc_82586F88;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82a005d0
	ctx.lr = 0x82586F88;
	sub_82A005D0(ctx, base);
loc_82586F88:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_82586F8C:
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

DEFINE_REX_FUNC(sub_82594930) {
	REX_FUNC_PROLOGUE();
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx128 v1,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,-14364(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14364);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// bge cr6,0x82594950
	if (!cr6.lt) goto loc_82594950;
loc_82594948:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_82594950:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-12448(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12448);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// ble cr6,0x82594970
	if (!cr6.gt) goto loc_82594970;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-12452(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12452);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// blt cr6,0x82594948
	if (cr6.lt) goto loc_82594948;
loc_82594970:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-12456(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12456);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// ble cr6,0x82594990
	if (!cr6.gt) goto loc_82594990;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-12460(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12460);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// blt cr6,0x82594948
	if (cr6.lt) goto loc_82594948;
loc_82594990:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-12464(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12464);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// ble cr6,0x825949b0
	if (!cr6.gt) goto loc_825949B0;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-12468(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12468);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// blt cr6,0x82594948
	if (cr6.lt) goto loc_82594948;
loc_825949B0:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-12472(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12472);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// ble cr6,0x825949d0
	if (!cr6.gt) goto loc_825949D0;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f0,27252(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 27252);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// blt cr6,0x82594948
	if (cr6.lt) goto loc_82594948;
loc_825949D0:
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f13,24(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 24);
	ctx.f13.f64 = f64(temp.f32);
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// lfs f12,16(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 16);
	ctx.f12.f64 = f64(temp.f32);
	// addi r9,r1,-28
	ctx.r9.s64 = ctx.r1.s64 + -28;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// stfs f12,-20(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// addi r7,r1,-24
	ctx.r7.s64 = ctx.r1.s64 + -24;
	// vspltisw v10,1
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_set1_epi32(int(0x1)));
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// vspltisw v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_set1_epi32(int(0x0)));
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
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
	// vcfsx v11,v10,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v11.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v10.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// lfs f0,20744(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20744);
	ctx.f0.f64 = f64(temp.f32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vmsum3fp128 v0,v0,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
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
	// vmulfp128 v13,v0,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v12,v13,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v12,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f13,-16(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + -16);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// blt cr6,0x82594948
	if (cr6.lt) goto loc_82594948;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// li r3,0
	ctx.r3.s64 = 0;
	// lfs f0,-240(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -240);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// bgtlr cr6
	if (cr6.gt) return;
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_825AF9D0) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x825AF9D8;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r29,0
	ctx.r29.s64 = 0;
	// lwz r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x825afa24
	if (cr6.eq) goto loc_825AFA24;
	// lis r8,-32214
	ctx.r8.s64 = -2111176704;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// li r10,1999
	ctx.r10.s64 = 1999;
	// addi r8,r8,-15376
	ctx.r8.s64 = ctx.r8.s64 + -15376;
	// li r7,-1
	ctx.r7.s64 = -1;
loc_825AFA04:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stw r7,120(r11)
	REX_STORE_U32(ctx.r11.u32 + 120, ctx.r7.u32);
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// addi r11,r11,144
	ctx.r11.s64 = ctx.r11.s64 + 144;
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// bge cr6,0x825afa04
	if (!cr6.lt) goto loc_825AFA04;
	// mr r30,r9
	ctx.r30.u64 = ctx.r9.u64;
	// b 0x825afa28
	goto loc_825AFA28;
loc_825AFA24:
	// mr r30,r29
	ctx.r30.u64 = ctx.r29.u64;
loc_825AFA28:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// subf r10,r9,r30
	ctx.r10.u64 = ctx.r30.u64 - ctx.r9.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addis r4,r10,4
	ctx.r4.s64 = ctx.r10.s64 + 262144;
	// addi r4,r4,25856
	ctx.r4.s64 = ctx.r4.s64 + 25856;
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825AFA48;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// li r6,2000
	ctx.r6.s64 = 2000;
	// addi r9,r11,26548
	ctx.r9.s64 = ctx.r11.s64 + 26548;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// li r5,1
	ctx.r5.s64 = 1;
	// addi r8,r11,26556
	ctx.r8.s64 = ctx.r11.s64 + 26556;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r7,r11,26584
	ctx.r7.s64 = ctx.r11.s64 + 26584;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r10,r11,26620
	ctx.r10.s64 = ctx.r11.s64 + 26620;
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r4,r10,4
	ctx.r4.s64 = ctx.r10.s64 + 4;
	// stwx r30,r11,r9
	REX_STORE_U32(ctx.r11.u32 + ctx.r9.u32, ctx.r30.u32);
	// stwx r6,r11,r8
	REX_STORE_U32(ctx.r11.u32 + ctx.r8.u32, ctx.r6.u32);
	// stwx r5,r11,r7
	REX_STORE_U32(ctx.r11.u32 + ctx.r7.u32, ctx.r5.u32);
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// stwx r29,r11,r4
	REX_STORE_U32(ctx.r11.u32 + ctx.r4.u32, ctx.r29.u32);
	// stwx r29,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_825B5350) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02ddc
	ctx.lr = 0x825B5358;
	__savegprlr_21(ctx, base);
	// addi r12,r1,-96
	ctx.r12.s64 = ctx.r1.s64 + -96;
	// bl 0x82a03a54
	ctx.lr = 0x825B5360;
	__savefpr_19(ctx, base);
	// addi r12,r1,-208
	ctx.r12.s64 = ctx.r1.s64 + -208;
	// bl 0x82a03f64
	ctx.lr = 0x825B5368;
	__savevmx_124(ctx, base);
	// stwu r1,-384(r1)
	ea = -384 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// vor128 v126,v1,v1
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_load_si128((simde__m128i*)ctx.v1.u8));
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// vor128 v125,v2,v2
	simde_mm_store_si128((simde__m128i*)ctx.v125.u8, simde_mm_load_si128((simde__m128i*)ctx.v2.u8));
	// addi r11,r11,10288
	ctx.r11.s64 = ctx.r11.s64 + 10288;
	// vor128 v124,v3,v3
	simde_mm_store_si128((simde__m128i*)ctx.v124.u8, simde_mm_load_si128((simde__m128i*)ctx.v3.u8));
	// lis r31,6990
	ctx.r31.s64 = 458096640;
	// addi r10,r10,7728
	ctx.r10.s64 = ctx.r10.s64 + 7728;
	// lis r29,-31978
	ctx.r29.s64 = -2095710208;
	// lis r3,-32234
	ctx.r3.s64 = -2112487424;
	// lis r4,-32229
	ctx.r4.s64 = -2112159744;
	// lfs f23,-13716(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13716);
	ctx.f23.f64 = f64(temp.f32);
	// lis r5,-32225
	ctx.r5.s64 = -2111897600;
	// lfs f24,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f24.f64 = f64(temp.f32);
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// lfs f31,-19308(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -19308);
	ctx.f31.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lfs f21,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f21.f64 = f64(temp.f32);
	// lis r8,-32009
	ctx.r8.s64 = -2097741824;
	// lfs f29,27252(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 27252);
	ctx.f29.f64 = f64(temp.f32);
	// lis r9,-32251
	ctx.r9.s64 = -2113601536;
	// lfs f26,24660(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 24660);
	ctx.f26.f64 = f64(temp.f32);
	// ori r26,r31,33205
	ctx.r26.u64 = ctx.r31.u64 | 33205;
	// lfs f27,-32604(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + -32604);
	ctx.f27.f64 = f64(temp.f32);
	// li r21,0
	ctx.r21.s64 = 0;
	// lfs f22,-14832(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + -14832);
	ctx.f22.f64 = f64(temp.f32);
	// lis r31,21845
	ctx.r31.s64 = 1431633920;
	// lfs f19,-14652(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -14652);
	ctx.f19.f64 = f64(temp.f32);
	// lfs f20,-23180(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -23180);
	ctx.f20.f64 = f64(temp.f32);
	// lwz r11,-16088(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + -16088);
	// lfs f25,-400(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -400);
	ctx.f25.f64 = f64(temp.f32);
	// li r22,1
	ctx.r22.s64 = 1;
	// mr r28,r21
	ctx.r28.u64 = ctx.r21.u64;
	// lis r25,-31997
	ctx.r25.s64 = -2096955392;
	// ori r27,r31,21846
	ctx.r27.u64 = ctx.r31.u64 | 21846;
	// li r23,3
	ctx.r23.s64 = 3;
loc_825B53FC:
	// lwz r10,24000(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24000);
	// add r10,r10,r22
	ctx.r10.u64 = ctx.r10.u64 + ctx.r22.u64;
	// mulhw r9,r10,r26
	ctx.r9.s64 = (static_cast<i64>(ctx.r10.s32) * static_cast<i64>(ctx.r26.s32)) >> 32;
	// srawi r9,r9,5
	xer.ca = (ctx.r9.s32 < 0) & ((ctx.r9.u32 & 0x1F) != 0);
	ctx.r9.s64 = ctx.r9.s32 >> 5;
	// rlwinm r8,r9,1,31,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0x1;
	// add r8,r9,r8
	ctx.r8.u64 = ctx.r9.u64 + ctx.r8.u64;
	// mulli r7,r8,300
	ctx.r7.s64 = static_cast<i64>(ctx.r8.u64 * static_cast<u64>(300));
	// subf r30,r7,r10
	ctx.r30.u64 = ctx.r10.u64 - ctx.r7.u64;
	// rlwinm r10,r30,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// add r6,r30,r10
	ctx.r6.u64 = ctx.r30.u64 + ctx.r10.u64;
	// rlwinm r10,r6,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 4) & 0xFFFFFFF0;
	// add r31,r10,r11
	ctx.r31.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lbz r5,76(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 76);
	// rlwinm r3,r5,0,30,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0x2;
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x825b5628
	if (!cr6.eq) goto loc_825B5628;
	// bl 0x8276b6a8
	ctx.lr = 0x825B5440;
	sub_8276B6A8(ctx, base);
	// fmuls f30,f1,f29
	ctx.fpscr.DisableFlushMode();
	ctx.f30.f64 = f64(f32(ctx.f1.f64 * ctx.f29.f64));
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// bl 0x82a00130
	ctx.lr = 0x825B544C;
	sub_82A00130(ctx, base);
	// fmr f28,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f28.f64 = ctx.f1.f64;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// bl 0x82a00208
	ctx.lr = 0x825B5458;
	sub_82A00208(ctx, base);
	// addi r11,r1,92
	ctx.r11.s64 = ctx.r1.s64 + 92;
	// frsp f0,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f28.f64));
	// addi r10,r1,88
	ctx.r10.s64 = ctx.r1.s64 + 88;
	// frsp f13,f1
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// stfs f13,92(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f25,88(r1)
	temp.f32 = f32(ctx.f25.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// lvlx v0,0,r11
	temp.u32 = ctx.r11.u32;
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
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vor128 v127,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// bl 0x8276b6a8
	ctx.lr = 0x825B54A4;
	sub_8276B6A8(ctx, base);
	// addi r7,r1,92
	ctx.r7.s64 = ctx.r1.s64 + 92;
	// stfs f1,92(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f1.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v0,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmulfp128 v0,v125,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vmulfp128 v0,v0,v127
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vaddfp128 v0,v126,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v0,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x8276b6a8
	ctx.lr = 0x825B54C8;
	sub_8276B6A8(ctx, base);
	// addi r6,r1,92
	ctx.r6.s64 = ctx.r1.s64 + 92;
	// fmuls f12,f1,f26
	ctx.fpscr.DisableFlushMode();
	ctx.f12.f64 = f64(f32(ctx.f1.f64 * ctx.f26.f64));
	// stfs f12,92(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// addi r24,r31,16
	ctx.r24.s64 = ctx.r31.s64 + 16;
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmulfp128 v0,v127,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v0,r0,r24
	ea = (ctx.r24.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x8276b6a8
	ctx.lr = 0x825B54EC;
	sub_8276B6A8(ctx, base);
	// addi r5,r1,92
	ctx.r5.s64 = ctx.r1.s64 + 92;
	// fmadds f11,f1,f23,f26
	ctx.fpscr.DisableFlushMode();
	ctx.f11.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f23.f64, ctx.f26.f64)));
	// stfs f11,92(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvx128 v13,r0,r24
	ea = (ctx.r24.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmulfp128 v0,v124,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v124.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vaddfp v13,v13,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v13,r0,r24
	ea = (ctx.r24.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x8276b6a8
	ctx.lr = 0x825B5514;
	sub_8276B6A8(ctx, base);
	// fmr f30,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f30.f64 = ctx.f1.f64;
	// bl 0x8276b6a8
	ctx.lr = 0x825B551C;
	sub_8276B6A8(ctx, base);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// fmuls f10,f30,f29
	ctx.fpscr.DisableFlushMode();
	ctx.f10.f64 = f64(f32(ctx.f30.f64 * ctx.f29.f64));
	// addi r3,r1,84
	ctx.r3.s64 = ctx.r1.s64 + 84;
	// fmuls f9,f1,f29
	ctx.f9.f64 = f64(f32(ctx.f1.f64 * ctx.f29.f64));
	// addi r11,r1,92
	ctx.r11.s64 = ctx.r1.s64 + 92;
	// stfs f10,84(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r10,r1,88
	ctx.r10.s64 = ctx.r1.s64 + 88;
	// stfs f9,80(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f31,88(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r9,r31,32
	ctx.r9.s64 = ctx.r31.s64 + 32;
	// stfs f31,92(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v0,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r11
	temp.u32 = ctx.r11.u32;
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
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x8276b6a8
	ctx.lr = 0x825B556C;
	sub_8276B6A8(ctx, base);
	// fsubs f8,f1,f27
	ctx.fpscr.DisableFlushMode();
	ctx.f8.f64 = f64(f32(ctx.f1.f64 - ctx.f27.f64));
	// fmuls f0,f8,f24
	ctx.f0.f64 = f64(f32(ctx.f8.f64 * ctx.f24.f64));
	// stfs f0,48(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// ble cr6,0x825b5588
	if (!cr6.gt) goto loc_825B5588;
	// fmr f13,f20
	ctx.f13.f64 = ctx.f20.f64;
	// b 0x825b558c
	goto loc_825B558C;
loc_825B5588:
	// fmr f13,f19
	ctx.f13.f64 = ctx.f19.f64;
loc_825B558C:
	// fadds f7,f0,f13
	ctx.f7.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// fmuls f6,f7,f22
	ctx.f6.f64 = f64(f32(ctx.f7.f64 * ctx.f22.f64));
	// stfs f6,48(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x825B559C;
	sub_8276B6A8(ctx, base);
	// fsubs f5,f1,f27
	ctx.fpscr.DisableFlushMode();
	ctx.f5.f64 = f64(f32(ctx.f1.f64 - ctx.f27.f64));
	// fmuls f0,f5,f24
	ctx.f0.f64 = f64(f32(ctx.f5.f64 * ctx.f24.f64));
	// stfs f0,52(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// ble cr6,0x825b55b8
	if (!cr6.gt) goto loc_825B55B8;
	// fmr f13,f20
	ctx.f13.f64 = ctx.f20.f64;
	// b 0x825b55bc
	goto loc_825B55BC;
loc_825B55B8:
	// fmr f13,f19
	ctx.f13.f64 = ctx.f19.f64;
loc_825B55BC:
	// fadds f4,f0,f13
	ctx.f4.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f31,60(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 60, temp.u32);
	// stfs f31,56(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 56, temp.u32);
	// fmuls f3,f4,f22
	ctx.f3.f64 = f64(f32(ctx.f4.f64 * ctx.f22.f64));
	// stfs f3,52(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x825B55D4;
	sub_8276B6A8(ctx, base);
	// lbz r11,26647(r25)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r25.u32 + 26647);
	// mulhw r10,r30,r27
	ctx.r10.s64 = (static_cast<i64>(ctx.r30.s32) * static_cast<i64>(ctx.r27.s32)) >> 32;
	// lbz r8,76(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 76);
	// rotlwi r9,r11,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// fmadds f2,f1,f21,f27
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f21.f64, ctx.f27.f64)));
	// stfs f25,68(r31)
	temp.f32 = f32(ctx.f25.f64);
	REX_STORE_U32(ctx.r31.u32 + 68, temp.u32);
	// stb r21,77(r31)
	REX_STORE_U8(ctx.r31.u32 + 77, ctx.r21.u8);
	// stfs f2,64(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 64, temp.u32);
	// extsb r7,r8
	ctx.r7.s64 = ctx.r8.s8;
	// add r6,r11,r9
	ctx.r6.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r10,1,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0x1;
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// stw r6,72(r31)
	REX_STORE_U32(ctx.r31.u32 + 72, ctx.r6.u32);
	// add r5,r11,r10
	ctx.r5.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r11,-16088(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + -16088);
	// subf r4,r5,r30
	ctx.r4.u64 = ctx.r30.u64 - ctx.r5.u64;
	// rlwimi r7,r4,4,0,27
	ctx.r7.u64 = (__builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 4) & 0xFFFFFFF0) | (ctx.r7.u64 & 0xFFFFFFFF0000000F);
	// rlwimi r7,r23,0,30,31
	ctx.r7.u64 = (__builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 0) & 0x3) | (ctx.r7.u64 & 0xFFFFFFFFFFFFFFFC);
	// stb r7,76(r31)
	REX_STORE_U8(ctx.r31.u32 + 76, ctx.r7.u8);
loc_825B5628:
	// addi r22,r22,1
	ctx.r22.s64 = ctx.r22.s64 + 1;
	// cmpwi cr6,r22,300
	cr6.Compare<i32>(ctx.r22.s32, 300, xer);
	// ble cr6,0x825b53fc
	if (!cr6.gt) goto loc_825B53FC;
	// lwz r9,24004(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 24004);
	// lis r4,0
	ctx.r4.s64 = 0;
	// lwz r10,24000(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24000);
	// add r9,r9,r28
	ctx.r9.u64 = ctx.r9.u64 + ctx.r28.u64;
	// add r10,r10,r22
	ctx.r10.u64 = ctx.r10.u64 + ctx.r22.u64;
	// ori r3,r4,56925
	ctx.r3.u64 = ctx.r4.u64 | 56925;
	// mulhw r8,r10,r26
	ctx.r8.s64 = (static_cast<i64>(ctx.r10.s32) * static_cast<i64>(ctx.r26.s32)) >> 32;
	// stw r9,24004(r11)
	REX_STORE_U32(ctx.r11.u32 + 24004, ctx.r9.u32);
	// srawi r9,r8,5
	xer.ca = (ctx.r8.s32 < 0) & ((ctx.r8.u32 & 0x1F) != 0);
	ctx.r9.s64 = ctx.r8.s32 >> 5;
	// rlwinm r8,r9,1,31,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0x1;
	// add r7,r9,r8
	ctx.r7.u64 = ctx.r9.u64 + ctx.r8.u64;
	// mulli r6,r7,300
	ctx.r6.s64 = static_cast<i64>(ctx.r7.u64 * static_cast<u64>(300));
	// subf r5,r6,r10
	ctx.r5.u64 = ctx.r10.u64 - ctx.r6.u64;
	// stw r5,24000(r11)
	REX_STORE_U32(ctx.r11.u32 + 24000, ctx.r5.u32);
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// addi r11,r11,-12016
	ctx.r11.s64 = ctx.r11.s64 + -12016;
	// lbzx r10,r11,r3
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r3.u32);
	// li r3,1
	ctx.r3.s64 = 1;
	// extsb r10,r10
	ctx.r10.s64 = ctx.r10.s8;
	// cmplwi cr6,r10,4
	cr6.Compare<u32>(ctx.r10.u32, 4, xer);
	// bgt cr6,0x825b56a4
	if (cr6.gt) goto loc_825B56A4;
	// mulli r10,r10,4336
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(4336));
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lbz r10,3836(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x825b56a4
	if (cr6.eq) goto loc_825B56A4;
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r9,3282(r11)
	REX_STORE_U8(ctx.r11.u32 + 3282, ctx.r9.u8);
loc_825B56A4:
	// addi r1,r1,384
	ctx.r1.s64 = ctx.r1.s64 + 384;
	// addi r12,r1,-208
	ctx.r12.s64 = ctx.r1.s64 + -208;
	// bl 0x82a041fc
	ctx.lr = 0x825B56B0;
	__restvmx_124(ctx, base);
	// addi r12,r1,-96
	ctx.r12.s64 = ctx.r1.s64 + -96;
	// bl 0x82a03aa0
	ctx.lr = 0x825B56B8;
	__restfpr_19(ctx, base);
	// b 0x82a02e2c
	__restgprlr_21(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_825DA480) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// addi r10,r3,48
	ctx.r10.s64 = ctx.r3.s64 + 48;
	// addi r11,r3,184
	ctx.r11.s64 = ctx.r3.s64 + 184;
	// addi r9,r11,16
	ctx.r9.s64 = ctx.r11.s64 + 16;
	// addi r8,r11,152
	ctx.r8.s64 = ctx.r11.s64 + 152;
	// lwz r6,32(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 32);
	// addi r7,r11,288
	ctx.r7.s64 = ctx.r11.s64 + 288;
	// lwz r5,36(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 36);
	// addi r11,r11,424
	ctx.r11.s64 = ctx.r11.s64 + 424;
	// subfic r4,r6,1
	xer.ca = ctx.r6.u32 <= 1;
	ctx.r4.u64 = static_cast<u64>(1) - ctx.r6.u64;
	// subfic r6,r5,1
	xer.ca = ctx.r5.u32 <= 1;
	ctx.r6.u64 = static_cast<u64>(1) - ctx.r5.u64;
	// stw r4,32(r10)
	REX_STORE_U32(ctx.r10.u32 + 32, ctx.r4.u32);
	// stw r6,36(r10)
	REX_STORE_U32(ctx.r10.u32 + 36, ctx.r6.u32);
	// lwz r5,32(r9)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r9.u32 + 32);
	// lwz r4,36(r9)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r9.u32 + 36);
	// subfic r10,r5,1
	xer.ca = ctx.r5.u32 <= 1;
	ctx.r10.u64 = static_cast<u64>(1) - ctx.r5.u64;
	// subfic r6,r4,1
	xer.ca = ctx.r4.u32 <= 1;
	ctx.r6.u64 = static_cast<u64>(1) - ctx.r4.u64;
	// stw r10,32(r9)
	REX_STORE_U32(ctx.r9.u32 + 32, ctx.r10.u32);
	// stw r6,36(r9)
	REX_STORE_U32(ctx.r9.u32 + 36, ctx.r6.u32);
	// lwz r5,32(r8)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r8.u32 + 32);
	// lwz r4,36(r8)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r8.u32 + 36);
	// subfic r10,r5,1
	xer.ca = ctx.r5.u32 <= 1;
	ctx.r10.u64 = static_cast<u64>(1) - ctx.r5.u64;
	// subfic r9,r4,1
	xer.ca = ctx.r4.u32 <= 1;
	ctx.r9.u64 = static_cast<u64>(1) - ctx.r4.u64;
	// stw r10,32(r8)
	REX_STORE_U32(ctx.r8.u32 + 32, ctx.r10.u32);
	// stw r9,36(r8)
	REX_STORE_U32(ctx.r8.u32 + 36, ctx.r9.u32);
	// lwz r8,32(r7)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r7.u32 + 32);
	// lwz r6,36(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 36);
	// subfic r5,r8,1
	xer.ca = ctx.r8.u32 <= 1;
	ctx.r5.u64 = static_cast<u64>(1) - ctx.r8.u64;
	// subfic r4,r6,1
	xer.ca = ctx.r6.u32 <= 1;
	ctx.r4.u64 = static_cast<u64>(1) - ctx.r6.u64;
	// stw r5,32(r7)
	REX_STORE_U32(ctx.r7.u32 + 32, ctx.r5.u32);
	// stw r4,36(r7)
	REX_STORE_U32(ctx.r7.u32 + 36, ctx.r4.u32);
	// lwz r10,32(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// lwz r9,36(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// subfic r8,r10,1
	xer.ca = ctx.r10.u32 <= 1;
	ctx.r8.u64 = static_cast<u64>(1) - ctx.r10.u64;
	// subfic r7,r9,1
	xer.ca = ctx.r9.u32 <= 1;
	ctx.r7.u64 = static_cast<u64>(1) - ctx.r9.u64;
	// stw r8,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r8.u32);
	// stw r7,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r7.u32);
	// bl 0x825ea6f0
	ctx.lr = 0x825DA520;
	sub_825EA6F0(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x825da52c
	if (!cr6.eq) goto loc_825DA52C;
	// bl 0x825dc828
	ctx.lr = 0x825DA52C;
	sub_825DC828(ctx, base);
loc_825DA52C:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_825DE598) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x825DE5A0;
	__savegprlr_29(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// li r29,1
	ctx.r29.s64 = 1;
	// addi r5,r10,-11648
	ctx.r5.s64 = ctx.r10.s64 + -11648;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r30,r10,-14504
	ctx.r30.s64 = ctx.r10.s64 + -14504;
	// lis r11,-32162
	ctx.r11.s64 = -2107768832;
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// addi r4,r30,-9040
	ctx.r4.s64 = ctx.r30.s64 + -9040;
	// addi r3,r30,24
	ctx.r3.s64 = ctx.r30.s64 + 24;
	// addi r10,r11,-15896
	ctx.r10.s64 = ctx.r11.s64 + -15896;
	// mr r9,r31
	ctx.r9.u64 = ctx.r31.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r7,5
	ctx.r7.s64 = 5;
	// li r6,1
	ctx.r6.s64 = 1;
	// bl 0x8257c208
	ctx.lr = 0x825DE5E4;
	sub_8257C208(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// lis r11,-32162
	ctx.r11.s64 = -2107768832;
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// addi r5,r10,-25776
	ctx.r5.s64 = ctx.r10.s64 + -25776;
	// addi r4,r30,13352
	ctx.r4.s64 = ctx.r30.s64 + 13352;
	// addi r3,r30,-16144
	ctx.r3.s64 = ctx.r30.s64 + -16144;
	// addi r10,r11,-15896
	ctx.r10.s64 = ctx.r11.s64 + -15896;
	// mr r9,r31
	ctx.r9.u64 = ctx.r31.u64;
	// li r8,4
	ctx.r8.s64 = 4;
	// li r7,5
	ctx.r7.s64 = 5;
	// li r6,34
	ctx.r6.s64 = 34;
	// bl 0x8257c208
	ctx.lr = 0x825DE614;
	sub_8257C208(ctx, base);
	// li r29,0
	ctx.r29.s64 = 0;
loc_825DE618:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r4,2176
	ctx.r4.s64 = 2176;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825DE630;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r8,r3
	ctx.r8.u64 = ctx.r3.u64;
	// addi r9,r30,-16204
	ctx.r9.s64 = ctx.r30.s64 + -16204;
	// li r4,2176
	ctx.r4.s64 = 2176;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stwx r8,r29,r9
	REX_STORE_U32(ctx.r29.u32 + ctx.r9.u32, ctx.r8.u32);
	// lwz r7,0(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r6,4(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825DE654;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r5,r30,6596
	ctx.r5.s64 = ctx.r30.s64 + 6596;
	// li r4,4352
	ctx.r4.s64 = 4352;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stwx r11,r29,r5
	REX_STORE_U32(ctx.r29.u32 + ctx.r5.u32, ctx.r11.u32);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r9,4(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825DE678;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r7,r3
	ctx.r7.u64 = ctx.r3.u64;
	// addi r8,r30,2708
	ctx.r8.s64 = ctx.r30.s64 + 2708;
	// li r4,4352
	ctx.r4.s64 = 4352;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stwx r7,r29,r8
	REX_STORE_U32(ctx.r29.u32 + ctx.r8.u32, ctx.r7.u32);
	// lwz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r5,4(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 4);
	// mtctr r5
	ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x825DE69C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addi r4,r30,6616
	ctx.r4.s64 = ctx.r30.s64 + 6616;
	// stwx r3,r29,r4
	REX_STORE_U32(ctx.r29.u32 + ctx.r4.u32, ctx.r3.u32);
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// cmplwi cr6,r29,20
	cr6.Compare<u32>(ctx.r29.u32, 20, xer);
	// blt cr6,0x825de618
	if (cr6.lt) goto loc_825DE618;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r4,408
	ctx.r4.s64 = 408;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825DE6C8;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r3,-27116(r30)
	REX_STORE_U32(ctx.r30.u32 + -27116, ctx.r3.u32);
	// li r4,136
	ctx.r4.s64 = 136;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r8,4(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825DE6E4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r7,0(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r3,6656(r30)
	REX_STORE_U32(ctx.r30.u32 + 6656, ctx.r3.u32);
	// li r4,4624
	ctx.r4.s64 = 4624;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r6,4(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825DE700;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r3,12388(r30)
	REX_STORE_U32(ctx.r30.u32 + 12388, ctx.r3.u32);
	// li r4,2176
	ctx.r4.s64 = 2176;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,4(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 4);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x825DE71C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// stw r3,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r3.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_825E7A88) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	// rlwinm r10,r4,28,28,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 28) & 0xF;
	// clrlwi r11,r4,24
	ctx.r11.u64 = ctx.r4.u32 & 0xFF;
	// clrlwi r8,r10,24
	ctx.r8.u64 = ctx.r10.u32 & 0xFF;
	// rlwinm r7,r11,0,28,28
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x8;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// std r8,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r8.u64);
	// lfd f0,-16(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f13,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f1,f13
	ctx.f1.f64 = f64(f32(ctx.f13.f64));
	// beq cr6,0x825e7abc
	if (cr6.eq) goto loc_825E7ABC;
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// lfs f0,-32604(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f1,f1,f0
	ctx.f1.f64 = f64(f32(ctx.f1.f64 + ctx.f0.f64));
loc_825E7ABC:
	// rlwinm r6,r11,0,29,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x4;
	// lis r10,-32234
	ctx.r10.s64 = -2112487424;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// addi r10,r10,-4364
	ctx.r10.s64 = ctx.r10.s64 + -4364;
	// beq cr6,0x825e7ad8
	if (cr6.eq) goto loc_825E7AD8;
	// lfs f0,9152(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 9152);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f1,f1,f0
	ctx.f1.f64 = f64(f32(ctx.f1.f64 + ctx.f0.f64));
loc_825E7AD8:
	// rlwinm r5,r11,0,30,30
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x825e7af0
	if (cr6.eq) goto loc_825E7AF0;
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// lfs f0,-14372(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -14372);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f1,f1,f0
	ctx.f1.f64 = f64(f32(ctx.f1.f64 + ctx.f0.f64));
loc_825E7AF0:
	// clrlwi r4,r11,31
	ctx.r4.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// beqlr cr6
	if (cr6.eq) return;
	// lfs f0,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f1,f1,f0
	ctx.f1.f64 = f64(f32(ctx.f1.f64 + ctx.f0.f64));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_825E8C68) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x825E8C70;
	__savegprlr_29(ctx, base);
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03a78
	ctx.lr = 0x825E8C78;
	__savefpr_28(ctx, base);
	// stwu r1,-960(r1)
	ea = -960 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,40(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 40);
	// li r30,0
	ctx.r30.s64 = 0;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lwz r10,36(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r9,32(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmplwi cr6,r9,141
	cr6.Compare<u32>(ctx.r9.u32, 141, xer);
	// bgt cr6,0x825e8ca8
	if (cr6.gt) goto loc_825E8CA8;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// b 0x825e8cb0
	goto loc_825E8CB0;
loc_825E8CA8:
	// lwz r8,44(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// lwz r11,564(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 564);
loc_825E8CB0:
	// lwz r7,20(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// bgt cr6,0x825e8cc4
	if (cr6.gt) goto loc_825E8CC4;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// b 0x825e8ccc
	goto loc_825E8CCC;
loc_825E8CC4:
	// lwz r6,32(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// lwz r11,0(r6)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
loc_825E8CCC:
	// stw r30,104(r11)
	REX_STORE_U32(ctx.r11.u32 + 104, ctx.r30.u32);
	// lwz r5,40(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 40);
	// lwz r4,0(r5)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// lwz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r10,36(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,32(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmplwi cr6,r10,141
	cr6.Compare<u32>(ctx.r10.u32, 141, xer);
	// bgt cr6,0x825e8cf8
	if (cr6.gt) goto loc_825E8CF8;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// b 0x825e8d00
	goto loc_825E8D00;
loc_825E8CF8:
	// lwz r9,44(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// lwz r11,564(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 564);
loc_825E8D00:
	// lwz r8,20(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// bgt cr6,0x825e8d14
	if (cr6.gt) goto loc_825E8D14;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// b 0x825e8d1c
	goto loc_825E8D1C;
loc_825E8D14:
	// lwz r7,32(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
loc_825E8D1C:
	// lwz r10,28(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x825e8d38
	if (cr6.eq) goto loc_825E8D38;
	// lwz r6,24(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// bgt cr6,0x825e8d3c
	if (cr6.gt) goto loc_825E8D3C;
loc_825E8D38:
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
loc_825E8D3C:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r9,1023
	ctx.r9.s64 = 1023;
	// lfs f0,-10304(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10304);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// stfs f0,48(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 48, temp.u32);
	// stw r9,56(r11)
	REX_STORE_U32(ctx.r11.u32 + 56, ctx.r9.u32);
	// lfs f29,-11580(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f29.f64 = f64(temp.f32);
	// stfs f29,52(r11)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r11.u32 + 52, temp.u32);
	// lwz r5,40(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 40);
	// lwz r4,0(r5)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// lwz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r10,36(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r3,32(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmplwi cr6,r3,141
	cr6.Compare<u32>(ctx.r3.u32, 141, xer);
	// bgt cr6,0x825e8d84
	if (cr6.gt) goto loc_825E8D84;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// b 0x825e8d8c
	goto loc_825E8D8C;
loc_825E8D84:
	// lwz r11,44(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// lwz r11,564(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 564);
loc_825E8D8C:
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// bgt cr6,0x825e8da0
	if (cr6.gt) goto loc_825E8DA0;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// b 0x825e8da8
	goto loc_825E8DA8;
loc_825E8DA0:
	// lwz r8,32(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// lwz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
loc_825E8DA8:
	// lwz r10,28(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x825e8dcc
	if (cr6.eq) goto loc_825E8DCC;
	// lwz r7,24(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// cmplwi cr6,r7,1
	cr6.Compare<u32>(ctx.r7.u32, 1, xer);
	// ble cr6,0x825e8dcc
	if (!cr6.gt) goto loc_825E8DCC;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r11,r11,64
	ctx.r11.s64 = ctx.r11.s64 + 64;
	// b 0x825e8dd0
	goto loc_825E8DD0;
loc_825E8DCC:
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
loc_825E8DD0:
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// stfs f29,48(r11)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r11.u32 + 48, temp.u32);
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// stfs f0,52(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 52, temp.u32);
	// fmr f6,f29
	ctx.f6.f64 = ctx.f29.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r9,56(r11)
	REX_STORE_U32(ctx.r11.u32 + 56, ctx.r9.u32);
	// lfs f30,-32480(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -32480);
	ctx.f30.f64 = f64(temp.f32);
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// fmr f9,f30
	ctx.f9.f64 = ctx.f30.f64;
	// fmr f8,f30
	ctx.f8.f64 = ctx.f30.f64;
	// lfs f31,-400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fmr f7,f31
	ctx.f7.f64 = ctx.f31.f64;
	// lfs f5,-10308(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10308);
	ctx.f5.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f28,-10312(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10312);
	ctx.f28.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fmr f4,f28
	ctx.f4.f64 = ctx.f28.f64;
	// lfs f3,-10316(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10316);
	ctx.f3.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f2,-10320(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10320);
	ctx.f2.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f1,-10324(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10324);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x825d9d40
	ctx.lr = 0x825E8E34;
	sub_825D9D40(ctx, base);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// fmr f9,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = ctx.f30.f64;
	// addi r3,r1,192
	ctx.r3.s64 = ctx.r1.s64 + 192;
	// fmr f8,f30
	ctx.f8.f64 = ctx.f30.f64;
	// addi r31,r11,-12800
	ctx.r31.s64 = ctx.r11.s64 + -12800;
	// fmr f7,f31
	ctx.f7.f64 = ctx.f31.f64;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f6,f29
	ctx.f6.f64 = ctx.f29.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// fmr f4,f28
	ctx.f4.f64 = ctx.f28.f64;
	// stw r31,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r31.u32);
	// lfs f5,-10328(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10328);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f3,-10332(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10332);
	ctx.f3.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f2,-10336(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10336);
	ctx.f2.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f1,-10340(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10340);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x825d9d40
	ctx.lr = 0x825E8E80;
	sub_825D9D40(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f9,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = ctx.f30.f64;
	// addi r3,r1,272
	ctx.r3.s64 = ctx.r1.s64 + 272;
	// fmr f8,f30
	ctx.f8.f64 = ctx.f30.f64;
	// fmr f7,f31
	ctx.f7.f64 = ctx.f31.f64;
	// stw r31,192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 192, ctx.r31.u32);
	// fmr f6,f29
	ctx.f6.f64 = ctx.f29.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// fmr f4,f28
	ctx.f4.f64 = ctx.f28.f64;
	// lfs f5,-10344(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10344);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f3,-10348(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10348);
	ctx.f3.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f2,-10352(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10352);
	ctx.f2.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f1,-10356(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10356);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x825d9d40
	ctx.lr = 0x825E8EC4;
	sub_825D9D40(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f9,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = ctx.f31.f64;
	// addi r3,r1,352
	ctx.r3.s64 = ctx.r1.s64 + 352;
	// fmr f8,f31
	ctx.f8.f64 = ctx.f31.f64;
	// fmr f7,f31
	ctx.f7.f64 = ctx.f31.f64;
	// stw r31,272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 272, ctx.r31.u32);
	// fmr f6,f29
	ctx.f6.f64 = ctx.f29.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// fmr f4,f28
	ctx.f4.f64 = ctx.f28.f64;
	// lfs f5,-10360(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10360);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f3,-10364(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10364);
	ctx.f3.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f2,-10368(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10368);
	ctx.f2.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f1,-10372(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10372);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x825d9d40
	ctx.lr = 0x825E8F08;
	sub_825D9D40(ctx, base);
	// fmr f9,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = ctx.f31.f64;
	// addi r3,r1,432
	ctx.r3.s64 = ctx.r1.s64 + 432;
	// fmr f8,f31
	ctx.f8.f64 = ctx.f31.f64;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f7,f31
	ctx.f7.f64 = ctx.f31.f64;
	// stw r31,352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 352, ctx.r31.u32);
	// fmr f6,f29
	ctx.f6.f64 = ctx.f29.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// fmr f4,f28
	ctx.f4.f64 = ctx.f28.f64;
	// lfs f5,-10376(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10376);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f3,-10380(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10380);
	ctx.f3.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f2,-10384(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10384);
	ctx.f2.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f1,-10388(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10388);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x825d9d40
	ctx.lr = 0x825E8F4C;
	sub_825D9D40(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f9,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = ctx.f31.f64;
	// addi r3,r1,512
	ctx.r3.s64 = ctx.r1.s64 + 512;
	// fmr f8,f31
	ctx.f8.f64 = ctx.f31.f64;
	// stw r31,432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 432, ctx.r31.u32);
	// fmr f7,f31
	ctx.f7.f64 = ctx.f31.f64;
	// fmr f6,f29
	ctx.f6.f64 = ctx.f29.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// fmr f4,f28
	ctx.f4.f64 = ctx.f28.f64;
	// lfs f5,-10392(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10392);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f3,-10396(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10396);
	ctx.f3.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f2,-10400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10400);
	ctx.f2.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f1,-10404(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10404);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x825d9d40
	ctx.lr = 0x825E8F90;
	sub_825D9D40(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f9,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = ctx.f31.f64;
	// addi r3,r1,592
	ctx.r3.s64 = ctx.r1.s64 + 592;
	// fmr f8,f31
	ctx.f8.f64 = ctx.f31.f64;
	// fmr f7,f31
	ctx.f7.f64 = ctx.f31.f64;
	// stw r31,512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 512, ctx.r31.u32);
	// fmr f6,f29
	ctx.f6.f64 = ctx.f29.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// fmr f4,f28
	ctx.f4.f64 = ctx.f28.f64;
	// lfs f5,-10408(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10408);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f3,-10412(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10412);
	ctx.f3.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f2,-10416(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10416);
	ctx.f2.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f1,-10420(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10420);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x825d9d40
	ctx.lr = 0x825E8FD4;
	sub_825D9D40(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f9,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = ctx.f30.f64;
	// addi r3,r1,672
	ctx.r3.s64 = ctx.r1.s64 + 672;
	// fmr f8,f30
	ctx.f8.f64 = ctx.f30.f64;
	// fmr f7,f31
	ctx.f7.f64 = ctx.f31.f64;
	// stw r31,592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 592, ctx.r31.u32);
	// fmr f6,f29
	ctx.f6.f64 = ctx.f29.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// fmr f4,f28
	ctx.f4.f64 = ctx.f28.f64;
	// lfs f5,-10424(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10424);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f3,-10428(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10428);
	ctx.f3.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f2,-10432(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10432);
	ctx.f2.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f1,-10436(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10436);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x825d9d40
	ctx.lr = 0x825E9018;
	sub_825D9D40(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f9,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = ctx.f30.f64;
	// fmr f8,f30
	ctx.f8.f64 = ctx.f30.f64;
	// addi r3,r1,752
	ctx.r3.s64 = ctx.r1.s64 + 752;
	// fmr f7,f31
	ctx.f7.f64 = ctx.f31.f64;
	// stw r31,672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 672, ctx.r31.u32);
	// fmr f6,f29
	ctx.f6.f64 = ctx.f29.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// fmr f4,f28
	ctx.f4.f64 = ctx.f28.f64;
	// lfs f5,-10440(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10440);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f3,-10444(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10444);
	ctx.f3.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f2,-10448(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10448);
	ctx.f2.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f1,-10452(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10452);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x825d9d40
	ctx.lr = 0x825E905C;
	sub_825D9D40(ctx, base);
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// stw r31,752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 752, ctx.r31.u32);
	// addi r29,r1,112
	ctx.r29.s64 = ctx.r1.s64 + 112;
	// addi r30,r11,-9360
	ctx.r30.s64 = ctx.r11.s64 + -9360;
	// addi r31,r30,16
	ctx.r31.s64 = ctx.r30.s64 + 16;
loc_825E9070:
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// addi r3,r1,832
	ctx.r3.s64 = ctx.r1.s64 + 832;
	// bl 0x827730d0
	ctx.lr = 0x825E907C;
	sub_827730D0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_825E908C:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x825e908c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_825E908C;
	// addi r31,r31,96
	ctx.r31.s64 = ctx.r31.s64 + 96;
	// addi r5,r30,880
	ctx.r5.s64 = ctx.r30.s64 + 880;
	// addi r29,r29,80
	ctx.r29.s64 = ctx.r29.s64 + 80;
	// cmpw cr6,r31,r5
	cr6.Compare<i32>(ctx.r31.s32, ctx.r5.s32, xer);
	// blt cr6,0x825e9070
	if (cr6.lt) goto loc_825E9070;
	// lis r9,-32214
	ctx.r9.s64 = -2111176704;
	// addi r11,r1,832
	ctx.r11.s64 = ctx.r1.s64 + 832;
	// li r10,8
	ctx.r10.s64 = 8;
	// addi r9,r9,-12800
	ctx.r9.s64 = ctx.r9.s64 + -12800;
loc_825E90C4:
	// addi r11,r11,-80
	ctx.r11.s64 = ctx.r11.s64 + -80;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// bge cr6,0x825e90c4
	if (!cr6.lt) goto loc_825E90C4;
	// addi r1,r1,960
	ctx.r1.s64 = ctx.r1.s64 + 960;
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03ac4
	ctx.lr = 0x825E90E4;
	__restfpr_28(ctx, base);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82611F68) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// bne cr6,0x82611f80
	if (!cr6.eq) goto loc_82611F80;
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_82611F80:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// lwz r9,16(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// rlwinm r8,r10,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// stwx r4,r8,r9
	REX_STORE_U32(ctx.r8.u32 + ctx.r9.u32, ctx.r4.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826125B8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// rlwinm r11,r4,0,30,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x2;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82612630
	if (cr6.eq) goto loc_82612630;
	// addi r30,r31,-4
	ctx.r30.s64 = ctx.r31.s64 + -4;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mulli r10,r11,104
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(104));
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// add r10,r10,r31
	ctx.r10.u64 = ctx.r10.u64 + ctx.r31.u64;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// blt cr6,0x82612614
	if (cr6.lt) goto loc_82612614;
	// lis r9,-32214
	ctx.r9.s64 = -2111176704;
	// addi r9,r9,-11532
	ctx.r9.s64 = ctx.r9.s64 + -11532;
loc_82612600:
	// addi r10,r10,-104
	ctx.r10.s64 = ctx.r10.s64 + -104;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// bge cr6,0x82612600
	if (!cr6.lt) goto loc_82612600;
loc_82612614:
	// clrlwi r10,r4,31
	ctx.r10.u64 = ctx.r4.u32 & 0x1;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x82612628
	if (cr6.eq) goto loc_82612628;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82a00840
	ctx.lr = 0x82612628;
	sub_82A00840(ctx, base);
loc_82612628:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// b 0x82612654
	goto loc_82612654;
loc_82612630:
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// clrlwi r9,r4,31
	ctx.r9.u64 = ctx.r4.u32 & 0x1;
	// addi r11,r11,-11532
	ctx.r11.s64 = ctx.r11.s64 + -11532;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// beq cr6,0x82612650
	if (cr6.eq) goto loc_82612650;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82a005d0
	ctx.lr = 0x82612650;
	sub_82A005D0(ctx, base);
loc_82612650:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_82612654:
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

DEFINE_REX_FUNC(sub_82616ED0) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x82616ED8;
	__savegprlr_24(ctx, base);
	// stwu r1,-272(r1)
	ea = -272 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r10,r10,23748
	ctx.r10.s64 = ctx.r10.s64 + 23748;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// lbz r11,-13977(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -13977);
	// lbzx r10,r11,r10
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// cmplwi cr6,r10,50
	cr6.Compare<u32>(ctx.r10.u32, 50, xer);
	// bgt cr6,0x82616f1c
	if (cr6.gt) goto loc_82616F1C;
	// rlwinm r9,r10,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// add r11,r9,r11
	ctx.r11.u64 = ctx.r9.u64 + ctx.r11.u64;
	// addi r10,r10,-22792
	ctx.r10.s64 = ctx.r10.s64 + -22792;
	// rlwinm r9,r11,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r9,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
	// b 0x82616f2c
	goto loc_82616F2C;
loc_82616F1C:
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// rlwinm r8,r11,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r10,-22792
	ctx.r10.s64 = ctx.r10.s64 + -22792;
	// lwzx r11,r8,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r10.u32);
loc_82616F2C:
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// lwz r11,40(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 40);
	// addi r10,r10,1684
	ctx.r10.s64 = ctx.r10.s64 + 1684;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// addi r7,r10,4572
	ctx.r7.s64 = ctx.r10.s64 + 4572;
	// lwz r10,0(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// rlwinm r6,r10,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r4,r6,r7
	ctx.r4.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r7.u32);
	// bne cr6,0x82616f58
	if (!cr6.eq) goto loc_82616F58;
	// li r5,0
	ctx.r5.s64 = 0;
	// b 0x82616f80
	goto loc_82616F80;
loc_82616F58:
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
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
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,2852(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 2852);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r5,r11,12
	ctx.r5.s64 = ctx.r11.s64 + 12;
loc_82616F80:
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// addi r9,r1,92
	ctx.r9.s64 = ctx.r1.s64 + 92;
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// addi r6,r1,88
	ctx.r6.s64 = ctx.r1.s64 + 88;
	// lfs f0,22928(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22928);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r29,r1,84
	ctx.r29.s64 = ctx.r1.s64 + 84;
	// addi r28,r1,88
	ctx.r28.s64 = ctx.r1.s64 + 88;
	// addi r27,r1,92
	ctx.r27.s64 = ctx.r1.s64 + 92;
	// lfs f0,-14768(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14768);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r26,r1,84
	ctx.r26.s64 = ctx.r1.s64 + 84;
	// addi r10,r11,24116
	ctx.r10.s64 = ctx.r11.s64 + 24116;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r25,r1,88
	ctx.r25.s64 = ctx.r1.s64 + 88;
	// addi r11,r11,-5900
	ctx.r11.s64 = ctx.r11.s64 + -5900;
	// addi r24,r1,92
	ctx.r24.s64 = ctx.r1.s64 + 92;
	// lfs f0,2500(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 2500);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,88
	ctx.r8.s64 = ctx.r1.s64 + 88;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,92
	ctx.r7.s64 = ctx.r1.s64 + 92;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f0,-5680(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5680);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,27596(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 27596);
	ctx.f13.f64 = f64(temp.f32);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// stfs f13,88(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r9,r1,84
	ctx.r9.s64 = ctx.r1.s64 + 84;
	// lfs f13,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,128
	ctx.r8.s64 = ctx.r1.s64 + 128;
	// lvlx v0,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lfs f13,10236(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 10236);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,84(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lfs f13,-27984(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -27984);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// lfs f13,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,144
	ctx.r7.s64 = ctx.r1.s64 + 144;
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f12,-8668(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8668);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// stfs f13,88(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f12,84(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stvx v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r26
	temp.u32 = ctx.r26.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r25
	temp.u32 = ctx.r25.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r24
	temp.u32 = ctx.r24.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// addi r3,r11,16592
	ctx.r3.s64 = ctx.r11.s64 + 16592;
	// stfs f13,88(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r11,r1,160
	ctx.r11.s64 = ctx.r1.s64 + 160;
	// stfs f13,84(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r9,r1,84
	ctx.r9.s64 = ctx.r1.s64 + 84;
	// addi r8,r1,88
	ctx.r8.s64 = ctx.r1.s64 + 88;
	// stfs f13,80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r29,r1,92
	ctx.r29.s64 = ctx.r1.s64 + 92;
	// li r7,1
	ctx.r7.s64 = 1;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,112
	ctx.r6.s64 = ctx.r1.s64 + 112;
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,176
	ctx.r10.s64 = ctx.r1.s64 + 176;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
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
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x827179d0
	ctx.lr = 0x82617134;
	sub_827179D0(ctx, base);
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x82617160
	if (cr6.eq) goto loc_82617160;
	// rotlwi r3,r9,0
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,16(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x82617158;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addi r1,r1,272
	ctx.r1.s64 = ctx.r1.s64 + 272;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
loc_82617160:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,272
	ctx.r1.s64 = ctx.r1.s64 + 272;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82631780) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// addi r11,r11,4576
	ctx.r11.s64 = ctx.r11.s64 + 4576;
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// rlwinm r11,r11,0,20,20
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x800;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r10,27632(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 27632);
	// beq cr6,0x826317bc
	if (cr6.eq) goto loc_826317BC;
	// xori r10,r10,1
	ctx.r10.u64 = ctx.r10.u64 ^ 1;
	// stw r10,27632(r11)
	REX_STORE_U32(ctx.r11.u32 + 27632, ctx.r10.u32);
loc_826317BC:
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// bne cr6,0x82631824
	if (!cr6.eq) goto loc_82631824;
	// lis r30,-31912
	ctx.r30.s64 = -2091384832;
	// lbz r31,-14105(r11)
	ctx.r31.u64 = REX_LOAD_U8(ctx.r11.u32 + -14105);
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// lbz r9,-11267(r30)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r30.u32 + -11267);
	// cmplw cr6,r9,r10
	cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, xer);
	// beq cr6,0x8263181c
	if (cr6.eq) goto loc_8263181C;
	// lis r9,-32003
	ctx.r9.s64 = -2097348608;
	// mulli r8,r10,232
	ctx.r8.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(232));
	// lbz r7,-13977(r9)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r9.u32 + -13977);
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r5,232
	ctx.r5.s64 = 232;
	// addi r10,r10,23748
	ctx.r10.s64 = ctx.r10.s64 + 23748;
	// addi r11,r11,15080
	ctx.r11.s64 = ctx.r11.s64 + 15080;
	// add r4,r8,r11
	ctx.r4.u64 = ctx.r8.u64 + ctx.r11.u64;
	// lis r11,-32060
	ctx.r11.s64 = -2101084160;
	// lbzx r6,r7,r10
	ctx.r6.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r10.u32);
	// addi r11,r11,29848
	ctx.r11.s64 = ctx.r11.s64 + 29848;
	// mulli r10,r6,232
	ctx.r10.s64 = static_cast<i64>(ctx.r6.u64 * static_cast<u64>(232));
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// bl 0x82a02e70
	ctx.lr = 0x8263181C;
	sub_82A02E70(ctx, base);
loc_8263181C:
	// stb r31,-11267(r30)
	REX_STORE_U8(ctx.r30.u32 + -11267, ctx.r31.u8);
	// b 0x82631830
	goto loc_82631830;
loc_82631824:
	// lbz r11,-14105(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -14105);
	// lis r10,-31912
	ctx.r10.s64 = -2091384832;
	// stb r11,-11267(r10)
	REX_STORE_U8(ctx.r10.u32 + -11267, ctx.r11.u8);
loc_82631830:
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

DEFINE_REX_FUNC(sub_826391D8) {
	REX_FUNC_PROLOGUE();
	// li r3,14
	ctx.r3.s64 = 14;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826391E0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// beq cr6,0x82639210
	if (cr6.eq) goto loc_82639210;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// li r10,4
	ctx.r10.s64 = 4;
	// addi r11,r11,-8188
	ctx.r11.s64 = ctx.r11.s64 + -8188;
	// addi r9,r4,112
	ctx.r9.s64 = ctx.r4.s64 + 112;
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// stw r10,16(r4)
	REX_STORE_U32(ctx.r4.u32 + 16, ctx.r10.u32);
	// stw r11,0(r4)
	REX_STORE_U32(ctx.r4.u32 + 0, ctx.r11.u32);
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
loc_82639210:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826398D0) {
	REX_FUNC_PROLOGUE();
	// lwz r3,80(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 80);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826398F8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// addi r11,r4,16
	ctx.r11.s64 = ctx.r4.s64 + 16;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82639F10) {
	REX_FUNC_PROLOGUE();
	// lwz r11,152(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 152);
	// rlwinm r3,r11,0,20,23
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xF00;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8263ACE0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x8263ad2c
	if (cr6.eq) goto loc_8263AD2C;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8263a060
	ctx.lr = 0x8263AD08;
	sub_8263A060(ctx, base);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r11,r11,-7040
	ctx.r11.s64 = ctx.r11.s64 + -7040;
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
loc_8263AD2C:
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

DEFINE_REX_FUNC(sub_8263C768) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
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
	// lis r31,-32003
	ctx.r31.s64 = -2097348608;
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// addi r11,r11,-5744
	ctx.r11.s64 = ctx.r11.s64 + -5744;
	// lbz r10,-13977(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + -13977);
	// mulli r10,r10,168
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(168));
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r4,32(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 32);
	// lwz r8,52(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 52);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x8263C7A4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lbz r7,-13977(r31)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r31.u32 + -13977);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// mulli r10,r7,168
	ctx.r10.s64 = static_cast<i64>(ctx.r7.u64 * static_cast<u64>(168));
	// addi r11,r11,-5408
	ctx.r11.s64 = ctx.r11.s64 + -5408;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r6,0(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r4,32(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 32);
	// lwz r5,52(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 52);
	// mtctr r5
	ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x8263C7CC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lbz r4,-13977(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + -13977);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// mulli r10,r4,168
	ctx.r10.s64 = static_cast<i64>(ctx.r4.u64 * static_cast<u64>(168));
	// addi r11,r11,-5072
	ctx.r11.s64 = ctx.r11.s64 + -5072;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r4,32(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 32);
	// lwz r10,52(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 52);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8263C7F4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lbz r9,-13977(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + -13977);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// mulli r10,r9,168
	ctx.r10.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(168));
	// addi r11,r11,-4736
	ctx.r11.s64 = ctx.r11.s64 + -4736;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r4,32(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 32);
	// lwz r7,52(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 52);
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x8263C81C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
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

DEFINE_REX_FUNC(sub_82642128) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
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
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r11,r31,288
	ctx.r11.s64 = ctx.r31.s64 + 288;
	// lwz r3,156(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 156);
	// cmpwi cr6,r3,-1
	cr6.Compare<i32>(ctx.r3.s32, -1, xer);
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// ble cr6,0x8264215c
	if (!cr6.gt) goto loc_8264215C;
	// addi r4,r31,16
	ctx.r4.s64 = ctx.r31.s64 + 16;
	// bl 0x8257e060
	ctx.lr = 0x8264215C;
	sub_8257E060(ctx, base);
loc_8264215C:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lis r10,-31926
	ctx.r10.s64 = -2092302336;
	// addi r10,r10,15120
	ctx.r10.s64 = ctx.r10.s64 + 15120;
	// lbz r11,-13977(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -13977);
	// addi r9,r10,336
	ctx.r9.s64 = ctx.r10.s64 + 336;
	// rotlwi r10,r11,1
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 1);
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r7,r8,7,0,24
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 7) & 0xFFFFFF80;
	// lwzx r6,r7,r9
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r9.u32);
	// cmpwi cr6,r6,0
	cr6.Compare<i32>(ctx.r6.s32, 0, xer);
	// beq cr6,0x826421e0
	if (cr6.eq) goto loc_826421E0;
	// bl 0x8276b770
	ctx.lr = 0x8264218C;
	sub_8276B770(ctx, base);
	// li r11,2
	ctx.r11.s64 = 2;
	// lis r5,27670
	ctx.r5.s64 = 1813381120;
	// li r10,1
	ctx.r10.s64 = 1;
	// ori r4,r5,49517
	ctx.r4.u64 = ctx.r5.u64 | 49517;
	// stw r11,308(r31)
	REX_STORE_U32(ctx.r31.u32 + 308, ctx.r11.u32);
	// mulhwu r11,r3,r4
	ctx.r11.u64 = (static_cast<u64>(ctx.r3.u32) * static_cast<u64>(ctx.r4.u32)) >> 32;
	// stw r10,92(r31)
	REX_STORE_U32(ctx.r31.u32 + 92, ctx.r10.u32);
	// subf r9,r11,r3
	ctx.r9.u64 = ctx.r3.u64 - ctx.r11.u64;
	// rlwinm r10,r9,31,1,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 31) & 0x7FFFFFFF;
	// add r8,r10,r11
	ctx.r8.u64 = ctx.r10.u64 + ctx.r11.u64;
	// rlwinm r7,r8,26,6,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 26) & 0x3FFFFFF;
	// mulli r6,r7,90
	ctx.r6.s64 = static_cast<i64>(ctx.r7.u64 * static_cast<u64>(90));
	// subf r11,r6,r3
	ctx.r11.u64 = ctx.r3.u64 - ctx.r6.u64;
	// addi r11,r11,120
	ctx.r11.s64 = ctx.r11.s64 + 120;
	// extsw r5,r11
	ctx.r5.s64 = ctx.r11.s32;
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// stfs f12,312(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 312, temp.u32);
	// b 0x82642228
	goto loc_82642228;
loc_826421E0:
	// bl 0x8276b770
	ctx.lr = 0x826421E4;
	sub_8276B770(ctx, base);
	// lis r4,-30584
	ctx.r4.s64 = -2004353024;
	// li r10,3
	ctx.r10.s64 = 3;
	// ori r11,r4,34953
	ctx.r11.u64 = ctx.r4.u64 | 34953;
	// li r9,1
	ctx.r9.s64 = 1;
	// mulhwu r8,r3,r11
	ctx.r8.u64 = (static_cast<u64>(ctx.r3.u32) * static_cast<u64>(ctx.r11.u32)) >> 32;
	// stw r10,308(r31)
	REX_STORE_U32(ctx.r31.u32 + 308, ctx.r10.u32);
	// stw r9,92(r31)
	REX_STORE_U32(ctx.r31.u32 + 92, ctx.r9.u32);
	// rlwinm r7,r8,26,6,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 26) & 0x3FFFFFF;
	// subfic r6,r7,2
	xer.ca = ctx.r7.u32 <= 2;
	ctx.r6.u64 = static_cast<u64>(2) - ctx.r7.u64;
	// mulli r11,r6,120
	ctx.r11.s64 = static_cast<i64>(ctx.r6.u64 * static_cast<u64>(120));
	// add r11,r11,r3
	ctx.r11.u64 = ctx.r11.u64 + ctx.r3.u64;
	// extsw r5,r11
	ctx.r5.s64 = ctx.r11.s32;
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.fpscr.DisableFlushMode();
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// stfs f9,312(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 312, temp.u32);
loc_82642228:
	// stw r11,128(r31)
	REX_STORE_U32(ctx.r31.u32 + 128, ctx.r11.u32);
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

DEFINE_REX_FUNC(sub_82648508) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// addi r11,r3,32
	ctx.r11.s64 = ctx.r3.s64 + 32;
	// addi r10,r3,16
	ctx.r10.s64 = ctx.r3.s64 + 16;
	// addi r9,r3,48
	ctx.r9.s64 = ctx.r3.s64 + 48;
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v13,v0,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v13,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82649A18) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x82649518
	ctx.lr = 0x82649A30;
	sub_82649518(ctx, base);
	// bl 0x8276b6a8
	ctx.lr = 0x82649A34;
	sub_8276B6A8(ctx, base);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lfs f0,-32604(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f13,7728(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 7728);
	ctx.f13.f64 = f64(temp.f32);
	// fmadds f0,f1,f0,f13
	ctx.f0.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f0.f64, ctx.f13.f64)));
	// stfs f0,688(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 688, temp.u32);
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

DEFINE_REX_FUNC(sub_8264CD30) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// cmpwi cr6,r4,0
	cr6.Compare<i32>(ctx.r4.s32, 0, xer);
	// bge cr6,0x8264cd3c
	if (!cr6.lt) goto loc_8264CD3C;
	// lwz r4,268(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 268);
loc_8264CD3C:
	// cmpwi cr6,r4,3
	cr6.Compare<i32>(ctx.r4.s32, 3, xer);
	// blt cr6,0x8264cd50
	if (cr6.lt) goto loc_8264CD50;
	// cmpwi cr6,r4,8
	cr6.Compare<i32>(ctx.r4.s32, 8, xer);
	// li r3,1
	ctx.r3.s64 = 1;
	// blelr cr6
	if (!cr6.gt) return;
loc_8264CD50:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8264E0E0) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lwz r11,280(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 280);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// blt cr6,0x8264e404
	if (cr6.lt) goto loc_8264E404;
	// cmpwi cr6,r11,22
	cr6.Compare<i32>(ctx.r11.s32, 22, xer);
	// bge cr6,0x8264e404
	if (!cr6.lt) goto loc_8264E404;
	// lwz r10,284(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 284);
	// cmplwi cr6,r11,21
	cr6.Compare<u32>(ctx.r11.u32, 21, xer);
	// stw r11,268(r31)
	REX_STORE_U32(ctx.r31.u32 + 268, ctx.r11.u32);
	// stw r10,272(r31)
	REX_STORE_U32(ctx.r31.u32 + 272, ctx.r10.u32);
	// bgt cr6,0x8264e3f0
	if (cr6.gt) goto loc_8264E3F0;
	// lis r12,-32155
	ctx.r12.s64 = -2107310080;
	// addi r12,r12,-7884
	ctx.r12.s64 = ctx.r12.s64 + -7884;
	// rlwinm r0,r11,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r11.u32) {
	case 0:
		goto loc_8264E18C;
	case 1:
		goto loc_8264E1A0;
	case 2:
		goto loc_8264E1B4;
	case 3:
		goto loc_8264E1C8;
	case 4:
		goto loc_8264E1F8;
	case 5:
		goto loc_8264E220;
	case 6:
		goto loc_8264E234;
	case 7:
		goto loc_8264E250;
	case 8:
		goto loc_8264E270;
	case 9:
		goto loc_8264E284;
	case 10:
		goto loc_8264E2B4;
	case 11:
		goto loc_8264E2DC;
	case 12:
		goto loc_8264E2F0;
	case 13:
		goto loc_8264E310;
	case 14:
		goto loc_8264E330;
	case 15:
		goto loc_8264E344;
	case 16:
		goto loc_8264E358;
	case 17:
		goto loc_8264E36C;
	case 18:
		goto loc_8264E38C;
	case 19:
		goto loc_8264E3AC;
	case 20:
		goto loc_8264E3C0;
	case 21:
		goto loc_8264E3D4;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_8264E18C:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,64
	ctx.r4.s64 = 64;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,32(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// b 0x8264e3e4
	goto loc_8264E3E4;
loc_8264E1A0:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,72
	ctx.r4.s64 = 72;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,36(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// b 0x8264e3e4
	goto loc_8264E3E4;
loc_8264E1B4:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,61
	ctx.r4.s64 = 61;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,40(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 40);
	// b 0x8264e3e4
	goto loc_8264E3E4;
loc_8264E1C8:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lwz r9,288(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// li r4,77
	ctx.r4.s64 = 77;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r10,48(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// mullw r9,r9,r10
	ctx.r9.s64 = static_cast<i64>(ctx.r9.s32) * static_cast<i64>(ctx.r10.s32);
	// lwz r10,52(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 52);
	// lwz r11,44(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// add r8,r10,r11
	ctx.r8.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r8,276(r31)
	REX_STORE_U32(ctx.r31.u32 + 276, ctx.r8.u32);
	// b 0x8264e3e8
	goto loc_8264E3E8;
loc_8264E1F8:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lwz r7,288(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// li r4,78
	ctx.r4.s64 = 78;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r10,48(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// lwz r11,44(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mullw r10,r7,r10
	ctx.r10.s64 = static_cast<i64>(ctx.r7.s32) * static_cast<i64>(ctx.r10.s32);
	// add r6,r10,r11
	ctx.r6.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r6,276(r31)
	REX_STORE_U32(ctx.r31.u32 + 276, ctx.r6.u32);
	// b 0x8264e3e8
	goto loc_8264E3E8;
loc_8264E220:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,79
	ctx.r4.s64 = 79;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,44(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// b 0x8264e3e4
	goto loc_8264E3E4;
loc_8264E234:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lwz r5,288(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,48(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// mullw r4,r5,r11
	ctx.r4.s64 = static_cast<i64>(ctx.r5.s32) * static_cast<i64>(ctx.r11.s32);
	// stw r4,276(r31)
	REX_STORE_U32(ctx.r31.u32 + 276, ctx.r4.u32);
	// b 0x8264e3f0
	goto loc_8264E3F0;
loc_8264E250:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lwz r10,288(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// li r4,76
	ctx.r4.s64 = 76;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// mullw r9,r10,r11
	ctx.r9.s64 = static_cast<i64>(ctx.r10.s32) * static_cast<i64>(ctx.r11.s32);
	// stw r9,276(r31)
	REX_STORE_U32(ctx.r31.u32 + 276, ctx.r9.u32);
	// b 0x8264e3e8
	goto loc_8264E3E8;
loc_8264E270:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,80
	ctx.r4.s64 = 80;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,52(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 52);
	// b 0x8264e3e4
	goto loc_8264E3E4;
loc_8264E284:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lwz r8,288(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// li r4,68
	ctx.r4.s64 = 68;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r10,60(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// mullw r9,r8,r10
	ctx.r9.s64 = static_cast<i64>(ctx.r8.s32) * static_cast<i64>(ctx.r10.s32);
	// lwz r10,64(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
	// lwz r11,56(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// add r7,r10,r11
	ctx.r7.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r7,276(r31)
	REX_STORE_U32(ctx.r31.u32 + 276, ctx.r7.u32);
	// b 0x8264e3e8
	goto loc_8264E3E8;
loc_8264E2B4:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lwz r6,288(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// li r4,69
	ctx.r4.s64 = 69;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r10,60(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// lwz r11,56(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// mullw r10,r6,r10
	ctx.r10.s64 = static_cast<i64>(ctx.r6.s32) * static_cast<i64>(ctx.r10.s32);
	// add r5,r10,r11
	ctx.r5.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r5,276(r31)
	REX_STORE_U32(ctx.r31.u32 + 276, ctx.r5.u32);
	// b 0x8264e3e8
	goto loc_8264E3E8;
loc_8264E2DC:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,70
	ctx.r4.s64 = 70;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,56(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// b 0x8264e3e4
	goto loc_8264E3E4;
loc_8264E2F0:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lwz r10,288(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// li r4,66
	ctx.r4.s64 = 66;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,60(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// mullw r9,r10,r11
	ctx.r9.s64 = static_cast<i64>(ctx.r10.s32) * static_cast<i64>(ctx.r11.s32);
	// stw r9,276(r31)
	REX_STORE_U32(ctx.r31.u32 + 276, ctx.r9.u32);
	// b 0x8264e3e8
	goto loc_8264E3E8;
loc_8264E310:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lwz r8,288(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// li r4,67
	ctx.r4.s64 = 67;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,108(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 108);
	// mullw r7,r8,r11
	ctx.r7.s64 = static_cast<i64>(ctx.r8.s32) * static_cast<i64>(ctx.r11.s32);
	// stw r7,276(r31)
	REX_STORE_U32(ctx.r31.u32 + 276, ctx.r7.u32);
	// b 0x8264e3e8
	goto loc_8264E3E8;
loc_8264E330:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,71
	ctx.r4.s64 = 71;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,64(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
	// b 0x8264e3e4
	goto loc_8264E3E4;
loc_8264E344:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,60
	ctx.r4.s64 = 60;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,68(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
	// b 0x8264e3e4
	goto loc_8264E3E4;
loc_8264E358:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,59
	ctx.r4.s64 = 59;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,72(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 72);
	// b 0x8264e3e4
	goto loc_8264E3E4;
loc_8264E36C:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,62
	ctx.r4.s64 = 62;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r10,84(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// lwz r11,76(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// add r6,r10,r11
	ctx.r6.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r6,276(r31)
	REX_STORE_U32(ctx.r31.u32 + 276, ctx.r6.u32);
	// b 0x8264e3e8
	goto loc_8264E3E8;
loc_8264E38C:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,63
	ctx.r4.s64 = 63;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r10,88(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 88);
	// lwz r11,80(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 80);
	// add r5,r10,r11
	ctx.r5.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r5,276(r31)
	REX_STORE_U32(ctx.r31.u32 + 276, ctx.r5.u32);
	// b 0x8264e3e8
	goto loc_8264E3E8;
loc_8264E3AC:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,74
	ctx.r4.s64 = 74;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,92(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 92);
	// b 0x8264e3e4
	goto loc_8264E3E4;
loc_8264E3C0:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,65
	ctx.r4.s64 = 65;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,96(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// b 0x8264e3e4
	goto loc_8264E3E4;
loc_8264E3D4:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r4,73
	ctx.r4.s64 = 73;
	// addi r11,r11,7088
	ctx.r11.s64 = ctx.r11.s64 + 7088;
	// lwz r11,100(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 100);
loc_8264E3E4:
	// stw r11,276(r31)
	REX_STORE_U32(ctx.r31.u32 + 276, ctx.r11.u32);
loc_8264E3E8:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8264cc70
	ctx.lr = 0x8264E3F0;
	sub_8264CC70(ctx, base);
loc_8264E3F0:
	// li r11,0
	ctx.r11.s64 = 0;
	// li r4,-1
	ctx.r4.s64 = -1;
	// stw r11,284(r31)
	REX_STORE_U32(ctx.r31.u32 + 284, ctx.r11.u32);
	// stw r4,280(r31)
	REX_STORE_U32(ctx.r31.u32 + 280, ctx.r4.u32);
	// stw r11,288(r31)
	REX_STORE_U32(ctx.r31.u32 + 288, ctx.r11.u32);
loc_8264E404:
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

DEFINE_REX_FUNC(sub_82662D20) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stfd f31,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.f31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32069
	ctx.r11.s64 = -2101673984;
	// li r10,255
	ctx.r10.s64 = 255;
	// addi r11,r11,25776
	ctx.r11.s64 = ctx.r11.s64 + 25776;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lfs f31,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// lis r10,-32069
	ctx.r10.s64 = -2101673984;
	// stfs f31,25792(r10)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r10.u32 + 25792, temp.u32);
	// li r10,250
	ctx.r10.s64 = 250;
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// li r10,234
	ctx.r10.s64 = 234;
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// bl 0x82711648
	ctx.lr = 0x82662D6C;
	sub_82711648(ctx, base);
	// lwz r11,40(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82662da0
	if (cr6.eq) goto loc_82662DA0;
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
	// lwz r10,276(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 276);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
loc_82662DA0:
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// addi r9,r10,30832
	ctx.r9.s64 = ctx.r10.s64 + 30832;
	// stw r11,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// lwz r11,40(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82662de0
	if (cr6.eq) goto loc_82662DE0;
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r8,r10,r11
	ctx.r8.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,24(r8)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + 24);
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r7,r10,r11
	ctx.r7.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,292(r7)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + 292);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
loc_82662DE0:
	// stw r11,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r11.u32);
	// lwz r11,40(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82662e18
	if (cr6.eq) goto loc_82662E18;
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r6,r10,r11
	ctx.r6.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,24(r6)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r6.u32 + 24);
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r5,r10,r11
	ctx.r5.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,308(r5)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r5.u32 + 308);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
loc_82662E18:
	// stw r11,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r11.u32);
	// lwz r11,40(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82662e50
	if (cr6.eq) goto loc_82662E50;
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r3,24(r4)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r4.u32 + 24);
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
loc_82662E50:
	// lis r10,-32142
	ctx.r10.s64 = -2106458112;
	// stw r11,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r11.u32);
	// addi r9,r10,-26296
	ctx.r9.s64 = ctx.r10.s64 + -26296;
	// lis r10,-32069
	ctx.r10.s64 = -2101673984;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x82662e74
	if (cr6.eq) goto loc_82662E74;
	// lis r11,-32142
	ctx.r11.s64 = -2106458112;
	// addi r11,r11,-26296
	ctx.r11.s64 = ctx.r11.s64 + -26296;
	// b 0x82662e7c
	goto loc_82662E7C;
loc_82662E74:
	// lis r11,-32154
	ctx.r11.s64 = -2107244544;
	// addi r11,r11,-31080
	ctx.r11.s64 = ctx.r11.s64 + -31080;
loc_82662E7C:
	// stw r11,25232(r10)
	REX_STORE_U32(ctx.r10.u32 + 25232, ctx.r11.u32);
	// lis r11,-32069
	ctx.r11.s64 = -2101673984;
	// li r10,195
	ctx.r10.s64 = 195;
	// addi r11,r11,26168
	ctx.r11.s64 = ctx.r11.s64 + 26168;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lis r10,-32069
	ctx.r10.s64 = -2101673984;
	// stfs f31,26184(r10)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r10.u32 + 26184, temp.u32);
	// li r10,168
	ctx.r10.s64 = 168;
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// li r10,144
	ctx.r10.s64 = 144;
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// bl 0x8270f0f8
	ctx.lr = 0x82662EAC;
	sub_8270F0F8(ctx, base);
	// bl 0x82711210
	ctx.lr = 0x82662EB0;
	sub_82711210(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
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

DEFINE_REX_FUNC(sub_8266F618) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	// lis r11,-32019
	ctx.r11.s64 = -2098397184;
	// addi r11,r11,1776
	ctx.r11.s64 = ctx.r11.s64 + 1776;
	// lwz r10,44(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// beqlr cr6
	if (cr6.eq) return;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f0,36(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 36);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-14536(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14536);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fsubs f9,f0,f13
	ctx.f9.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// lfs f13,32(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 32);
	ctx.f13.f64 = f64(temp.f32);
	// lfd f12,-14528(r10)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r10.u32 + -14528);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfd f11,-14520(r10)
	ctx.f11.u64 = REX_LOAD_U64(ctx.r10.u32 + -14520);
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// fsel f0,f9,f0,f12
	ctx.f0.f64 = ctx.f9.f64 >= 0.0 ? ctx.f0.f64 : ctx.f12.f64;
	// lfs f10,-24724(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -24724);
	ctx.f10.f64 = f64(temp.f32);
	// lis r10,-32009
	ctx.r10.s64 = -2097741824;
	// lfs f12,-19684(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -19684);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// fsubs f8,f0,f12
	ctx.f8.f64 = f64(f32(ctx.f0.f64 - ctx.f12.f64));
	// fsel f12,f8,f11,f0
	ctx.f12.f64 = ctx.f8.f64 >= 0.0 ? ctx.f11.f64 : ctx.f0.f64;
	// lfs f11,-11580(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f11.f64 = f64(temp.f32);
	// fmadds f0,f12,f10,f13
	ctx.f0.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f10.f64, ctx.f13.f64)));
	// stfs f0,32(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 32, temp.u32);
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// blt cr6,0x8266f694
	if (cr6.lt) goto loc_8266F694;
	// bso cr6,0x8266f694
	if (cr6.so) goto loc_8266F694;
	// fcmpu cr6,f13,f11
	cr6.Compare(ctx.f13.f64, ctx.f11.f64);
	// bso cr6,0x8266f694
	if (cr6.so) goto loc_8266F694;
	// ble cr6,0x8266f6ac
	if (!cr6.gt) goto loc_8266F6AC;
loc_8266F694:
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// bgt cr6,0x8266f6b8
	if (cr6.gt) goto loc_8266F6B8;
	// bso cr6,0x8266f6b8
	if (cr6.so) goto loc_8266F6B8;
	// fcmpu cr6,f13,f11
	cr6.Compare(ctx.f13.f64, ctx.f11.f64);
	// blt cr6,0x8266f6b8
	if (cr6.lt) goto loc_8266F6B8;
	// bso cr6,0x8266f6b8
	if (cr6.so) goto loc_8266F6B8;
loc_8266F6AC:
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lfs f13,29348(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 29348);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f12,f12,f13
	ctx.f12.f64 = f64(f32(ctx.f12.f64 * ctx.f13.f64));
loc_8266F6B8:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f7,40(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 40);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f13,-13960(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13960);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// fmuls f13,f0,f13
	ctx.f13.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// stfs f13,40(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 40, temp.u32);
	// fmadds f0,f7,f10,f12
	ctx.f0.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f10.f64, ctx.f12.f64)));
	// stfs f0,36(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 36, temp.u32);
	// lfs f12,12680(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 12680);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f12
	cr6.Compare(ctx.f0.f64, ctx.f12.f64);
	// bgelr cr6
	if (!cr6.lt) return;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f12,-13948(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13948);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f12
	cr6.Compare(ctx.f0.f64, ctx.f12.f64);
	// blelr cr6
	if (!cr6.gt) return;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f0,-13952(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13952);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// bgelr cr6
	if (!cr6.lt) return;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f0,-13956(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13956);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// blelr cr6
	if (!cr6.gt) return;
	// li r10,0
	ctx.r10.s64 = 0;
	// stfs f11,40(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 40, temp.u32);
	// stfs f11,36(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 36, temp.u32);
	// stw r10,44(r11)
	REX_STORE_U32(ctx.r11.u32 + 44, ctx.r10.u32);
	// stfs f11,32(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 32, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82677A98) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x82677AA0;
	__savegprlr_14(ctx, base);
	// addi r12,r1,-152
	ctx.r12.s64 = ctx.r1.s64 + -152;
	// bl 0x82a03a44
	ctx.lr = 0x82677AA8;
	__savefpr_15(ctx, base);
	// addi r12,r1,-288
	ctx.r12.s64 = ctx.r1.s64 + -288;
	// bl 0x82a03f54
	ctx.lr = 0x82677AB0;
	__savevmx_122(ctx, base);
	// stwu r1,-1552(r1)
	ea = -1552 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// mr r14,r3
	ctx.r14.u64 = ctx.r3.u64;
	// addi r20,r11,-25560
	ctx.r20.s64 = ctx.r11.s64 + -25560;
	// lbz r11,64(r20)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r20.u32 + 64);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x82677ad4
	if (!cr6.eq) goto loc_82677AD4;
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r11,64(r20)
	REX_STORE_U8(ctx.r20.u32 + 64, ctx.r11.u8);
loc_82677AD4:
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r31,r11,-22160
	ctx.r31.s64 = ctx.r11.s64 + -22160;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,4
	ctx.r4.s64 = 4;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827674e8
	ctx.lr = 0x82677AF0;
	sub_827674E8(ctx, base);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r3,60(r20)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r20.u32 + 60);
	// lwz r4,27888(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 27888);
	// bl 0x82751e10
	ctx.lr = 0x82677B00;
	sub_82751E10(ctx, base);
	// lis r11,-31966
	ctx.r11.s64 = -2094923776;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// addi r11,r11,-20240
	ctx.r11.s64 = ctx.r11.s64 + -20240;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82677B14:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82677b14
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82677B14;
	// lwz r11,2524(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2524);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x82677ca0
	if (cr6.eq) goto loc_82677CA0;
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// li r9,8
	ctx.r9.s64 = 8;
	// addi r10,r31,1088
	ctx.r10.s64 = ctx.r31.s64 + 1088;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82677B44:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82677b44
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82677B44;
	// lwz r11,2376(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2376);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x82677c78
	if (!cr6.eq) goto loc_82677C78;
	// addi r7,r1,160
	ctx.r7.s64 = ctx.r1.s64 + 160;
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// addi r5,r1,176
	ctx.r5.s64 = ctx.r1.s64 + 176;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// li r3,2240
	ctx.r3.s64 = 2240;
	// lvx128 v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,2256
	ctx.r11.s64 = 2256;
	// lvx128 v12,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r10,2272
	ctx.r10.s64 = 2272;
	// lvx128 v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v10,v12,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// lvx128 v7,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v8,v12,v13
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v9,v7,v11
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// lvx128 v0,r3,r31
	ea = (ctx.r3.u32 + ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v7,v7,v11
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// li r9,2288
	ctx.r9.s64 = 2288;
	// lvx128 v13,r11,r31
	ea = (ctx.r11.u32 + ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,128
	ctx.r8.s64 = ctx.r1.s64 + 128;
	// lvx128 v12,r10,r31
	ea = (ctx.r10.u32 + ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// vmrghw v11,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// addi r10,r31,1216
	ctx.r10.s64 = ctx.r31.s64 + 1216;
	// vmrglw v10,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v9,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrglw v8,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmsum4fp128 v7,v0,v11
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v6,v0,v10
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v3,v0,v9
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v2,v0,v8
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// lvx128 v0,r9,r31
	ea = (ctx.r9.u32 + ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v1,v13,v9
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v5,v13,v11
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v4,v13,v10
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v13,v13,v8
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v30,v12,v9
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v31,v12,v11
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v9,v0,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v11,v0,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v29,v12,v10
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v12,v12,v8
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v28,v0,v10
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v27,v0,v8
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v10,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v8,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v10,v0,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v13,v4,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v7,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v0,v11,v9
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v9,v8,v13
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v12,v29,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// stvx v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,144
	ctx.r7.s64 = ctx.r1.s64 + 144;
	// vmrghw v13,v28,v27
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v27.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v8,v7,v12
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// stvx v9,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,160
	ctx.r6.s64 = ctx.r1.s64 + 160;
	// vmrghw v7,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v8,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,176
	ctx.r5.s64 = ctx.r1.s64 + 176;
	// stvx v7,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82677C64:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82677c64
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82677C64;
loc_82677C78:
	// li r6,4
	ctx.r6.s64 = 4;
	// lwz r3,60(r20)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r20.u32 + 60);
	// li r4,21
	ctx.r4.s64 = 21;
	// addi r5,r31,1088
	ctx.r5.s64 = ctx.r31.s64 + 1088;
	// bl 0x82751248
	ctx.lr = 0x82677C8C;
	sub_82751248(ctx, base);
	// li r6,4
	ctx.r6.s64 = 4;
	// li r4,25
	ctx.r4.s64 = 25;
	// lwz r3,60(r20)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r20.u32 + 60);
	// addi r5,r31,1216
	ctx.r5.s64 = ctx.r31.s64 + 1216;
	// bl 0x82751248
	ctx.lr = 0x82677CA0;
	sub_82751248(ctx, base);
loc_82677CA0:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// addi r30,r11,-400
	ctx.r30.s64 = ctx.r11.s64 + -400;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r10,r1,84
	ctx.r10.s64 = ctx.r1.s64 + 84;
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// lfs f31,0(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f31.f64 = f64(temp.f32);
	// lfs f27,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f27.f64 = f64(temp.f32);
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f27,96(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stfs f27,84(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f27,88(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// lvlx v0,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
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
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,1328
	ctx.r12.s64 = 1328;
	// stvx v0,r31,r12
	ea = (ctx.r31.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,1344
	ctx.r12.s64 = 1344;
	// stvx v0,r31,r12
	ea = (ctx.r31.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x827677f8
	ctx.lr = 0x82677D08;
	sub_827677F8(ctx, base);
	// lwz r11,2304(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2304);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x82677d38
	if (cr6.eq) goto loc_82677D38;
	// li r7,0
	ctx.r7.s64 = 0;
	// lwz r3,60(r20)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r20.u32 + 60);
	// li r6,1
	ctx.r6.s64 = 1;
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// li r4,1
	ctx.r4.s64 = 1;
	// stw r7,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r7.u32);
	// bl 0x827514d8
	ctx.lr = 0x82677D30;
	sub_827514D8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,2304(r31)
	REX_STORE_U32(ctx.r31.u32 + 2304, ctx.r11.u32);
loc_82677D38:
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,96
	ctx.r4.s64 = 96;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82766248
	ctx.lr = 0x82677D48;
	sub_82766248(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,40
	ctx.r4.s64 = 40;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82766248
	ctx.lr = 0x82677D58;
	sub_82766248(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,48
	ctx.r4.s64 = 48;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82766248
	ctx.lr = 0x82677D68;
	sub_82766248(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,108
	ctx.r4.s64 = 108;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82766248
	ctx.lr = 0x82677D78;
	sub_82766248(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,60
	ctx.r4.s64 = 60;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82766248
	ctx.lr = 0x82677D88;
	sub_82766248(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,80
	ctx.r4.s64 = 80;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82766248
	ctx.lr = 0x82677D98;
	sub_82766248(ctx, base);
	// li r5,6
	ctx.r5.s64 = 6;
	// li r4,72
	ctx.r4.s64 = 72;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82766248
	ctx.lr = 0x82677DA8;
	sub_82766248(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,76
	ctx.r4.s64 = 76;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82766248
	ctx.lr = 0x82677DB8;
	sub_82766248(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,16
	ctx.r5.s64 = 16;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x827662c0
	ctx.lr = 0x82677DCC;
	sub_827662C0(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,20
	ctx.r5.s64 = 20;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x827662c0
	ctx.lr = 0x82677DE0;
	sub_827662C0(ctx, base);
	// li r6,2
	ctx.r6.s64 = 2;
	// li r5,24
	ctx.r5.s64 = 24;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x827662c0
	ctx.lr = 0x82677DF4;
	sub_827662C0(ctx, base);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r4,r1,192
	ctx.r4.s64 = ctx.r1.s64 + 192;
	// addi r3,r11,26592
	ctx.r3.s64 = ctx.r11.s64 + 26592;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,8(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x82677E10;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lis r11,-32010
	ctx.r11.s64 = -2097807360;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f18,164(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 164);
	ctx.f18.f64 = f64(temp.f32);
	// addi r24,r11,9104
	ctx.r24.s64 = ctx.r11.s64 + 9104;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lis r3,-32225
	ctx.r3.s64 = -2111897600;
	// addi r16,r11,4788
	ctx.r16.s64 = ctx.r11.s64 + 4788;
	// lfd f0,-11896(r10)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r10.u32 + -11896);
	// lis r11,-32019
	ctx.r11.s64 = -2098397184;
	// lis r4,-32229
	ctx.r4.s64 = -2112159744;
	// fres f25,f0
	ctx.f25.f64 = f64(f32(1.0 / ctx.f0.f64));
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// lfs f26,-32604(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + -32604);
	ctx.f26.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// lis r10,-32068
	ctx.r10.s64 = -2101608448;
	// addi r17,r11,14096
	ctx.r17.s64 = ctx.r11.s64 + 14096;
	// lfs f16,24660(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 24660);
	ctx.f16.f64 = f64(temp.f32);
	// lis r11,255
	ctx.r11.s64 = 16711680;
	// lfs f19,-14572(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -14572);
	ctx.f19.f64 = f64(temp.f32);
	// lfs f22,-6928(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -6928);
	ctx.f22.f64 = f64(temp.f32);
	// li r15,0
	ctx.r15.s64 = 0;
	// lfs f23,-6932(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -6932);
	ctx.f23.f64 = f64(temp.f32);
	// lis r5,-32233
	ctx.r5.s64 = -2112421888;
	// lfs f15,29168(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 29168);
	ctx.f15.f64 = f64(temp.f32);
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// ori r18,r11,65535
	ctx.r18.u64 = ctx.r11.u64 | 65535;
	// lfs f21,-13036(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + -13036);
	ctx.f21.f64 = f64(temp.f32);
	// lfs f20,0(r16)
	temp.u32 = REX_LOAD_U32(ctx.r16.u32 + 0);
	ctx.f20.f64 = f64(temp.f32);
	// lfs f17,-9508(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + -9508);
	ctx.f17.f64 = f64(temp.f32);
loc_82677E88:
	// addi r25,r24,4
	ctx.r25.s64 = ctx.r24.s64 + 4;
	// lwz r10,24(r24)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r24.u32 + 24);
	// lwz r26,16(r24)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r24.u32 + 16);
	// li r22,0
	ctx.r22.s64 = 0;
	// lfs f0,0(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lwz r19,4(r10)
	ctx.r19.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// lfs f13,8(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 8);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f12,f13,f0
	ctx.f12.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// cmplwi cr6,r19,0
	cr6.Compare<u32>(ctx.r19.u32, 0, xer);
	// fmuls f24,f12,f25
	ctx.f24.f64 = f64(f32(ctx.f12.f64 * ctx.f25.f64));
	// beq cr6,0x82678384
	if (cr6.eq) goto loc_82678384;
	// li r21,0
	ctx.r21.s64 = 0;
	// li r23,0
	ctx.r23.s64 = 0;
loc_82677EBC:
	// lwz r9,16(r25)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r25.u32 + 16);
	// lwz r8,424(r26)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r26.u32 + 424);
	// lwz r11,40(r14)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r14.u32 + 40);
	// rlwinm r7,r8,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// lwz r6,0(r9)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// lwzx r9,r7,r6
	ctx.r9.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r6.u32);
	// bne cr6,0x82677ee4
	if (!cr6.eq) goto loc_82677EE4;
	// li r5,0
	ctx.r5.s64 = 0;
	// b 0x82677f10
	goto loc_82677F10;
loc_82677EE4:
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r5,r10,r11
	ctx.r5.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,24(r5)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r5.u32 + 24);
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,20(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 20);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r5,r11,12
	ctx.r5.s64 = ctx.r11.s64 + 12;
loc_82677F10:
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r3,60(r20)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r20.u32 + 60);
	// bl 0x8274eb20
	ctx.lr = 0x82677F1C;
	sub_8274EB20(ctx, base);
	// li r6,24
	ctx.r6.s64 = 24;
	// li r5,38
	ctx.r5.s64 = 38;
	// lwz r3,60(r20)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r20.u32 + 60);
	// li r4,6
	ctx.r4.s64 = 6;
	// bl 0x82750ac8
	ctx.lr = 0x82677F30;
	sub_82750AC8(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x826786d8
	if (cr6.eq) goto loc_826786D8;
	// lfs f11,4(r26)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 4);
	ctx.f11.f64 = f64(temp.f32);
	// fres f0,f11
	ctx.f0.f64 = f64(f32(1.0 / ctx.f11.f64));
	// lfs f10,0(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 0);
	ctx.f10.f64 = f64(temp.f32);
	// fmuls f9,f10,f0
	ctx.f9.f64 = f64(f32(ctx.f10.f64 * ctx.f0.f64));
	// lfs f0,22464(r16)
	temp.u32 = REX_LOAD_U32(ctx.r16.u32 + 22464);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f1,f9,f0
	ctx.f1.f64 = f64(f32(ctx.f9.f64 * ctx.f0.f64));
	// bl 0x82a00130
	ctx.lr = 0x82677F58;
	sub_82A00130(ctx, base);
	// vspltisw128 v127,0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r7,r1,304
	ctx.r7.s64 = ctx.r1.s64 + 304;
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// lfs f8,8(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 8);
	ctx.f8.f64 = f64(temp.f32);
	// addi r10,r1,84
	ctx.r10.s64 = ctx.r1.s64 + 84;
	// lfs f7,12(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 12);
	ctx.f7.f64 = f64(temp.f32);
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// addi r4,r1,480
	ctx.r4.s64 = ctx.r1.s64 + 480;
	// lwz r11,24(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 24);
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// vupkd3d128 v12,v127,4
	vTemp.s32[3] = ctx.v127.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[1];
	vTemp.s32[2] = ctx.v127.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v12 = vTemp;
	// stfs f31,88(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vor128 v0,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// stvx128 v127,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,320
	ctx.r6.s64 = ctx.r1.s64 + 320;
	// vor128 v13,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// addi r7,r1,192
	ctx.r7.s64 = ctx.r1.s64 + 192;
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// vpermwi128 v9,v12,234
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x15));
	// vpermwi128 v8,v12,186
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x45));
	// fmadds f6,f8,f0,f7
	ctx.f6.f64 = f64(f32(std::fma(ctx.f8.f64, ctx.f0.f64, ctx.f7.f64)));
	// stfs f6,84(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stvx128 v127,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,288
	ctx.r5.s64 = ctx.r1.s64 + 288;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vpermwi128 v7,v12,174
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x51));
	// lvx128 v10,r8,r23
	ea = (ctx.r8.u32 + ctx.r23.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,208
	ctx.r6.s64 = ctx.r1.s64 + 208;
	// vupkd3d128 v6,v127,4
	vTemp.s32[3] = ctx.v127.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[1];
	vTemp.s32[2] = ctx.v127.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v6 = vTemp;
	// stvx v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v11,v127,7,0
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v127.f32), 228), 7));
	// lvlx v3,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,288
	ctx.r10.s64 = ctx.r1.s64 + 288;
	// lvlx v2,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vmrghw v5,v9,v7
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx128 v127,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,480
	ctx.r3.s64 = ctx.r1.s64 + 480;
	// vrlimi128 v13,v2,2,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v2.f32), 78), 2));
	// vmrglw v7,v9,v7
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vrlimi128 v0,v3,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// addi r5,r1,224
	ctx.r5.s64 = ctx.r1.s64 + 224;
	// stvx v11,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,304
	ctx.r9.s64 = ctx.r1.s64 + 304;
	// addi r4,r1,240
	ctx.r4.s64 = ctx.r1.s64 + 240;
	// stvx v12,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v12,v10,14,0
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 228), 14));
	// addi r11,r1,480
	ctx.r11.s64 = ctx.r1.s64 + 480;
	// vpermwi128 v10,v6,171
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), 0x54));
	// lvx128 v6,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,320
	ctx.r8.s64 = ctx.r1.s64 + 320;
	// vmrghw v4,v8,v12
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v3,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v2,v8,v12
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// stvx v12,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v9,v5,v4
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v5,v4
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// lvx128 v5,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v8,v7,v2
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// lvx128 v4,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v7,v7,v2
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmsum4fp128 v30,v6,v9
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v29,v5,v9
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v28,v4,v9
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v27,v3,v9
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v2,v6,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v1,v5,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v31,v4,v12
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v6,v8
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v12,v3,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v6,v6,v7
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v26,v5,v8
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v25,v4,v8
	simde_mm_store_ps(ctx.v25.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmrghw v9,v2,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmsum4fp128 v5,v5,v7
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// lwz r11,28(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 28);
	// vmsum4fp128 v4,v4,v7
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// fmr f0,f31
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.f0.f64 = ctx.f31.f64;
	// vmsum4fp128 v8,v3,v8
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// vmsum4fp128 v3,v3,v7
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v7,v30,v6
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrghw v6,v1,v26
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v2,v31,v25
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v5,v29,v5
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v4,v28,v4
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v1,v12,v8
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v12,v9,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v9,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v8,v2,v4
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw v5,v27,v3
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrglw v6,v12,v8
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v7,v12,v8
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v12,v1,v5
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v8,v9,v12
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrglw v5,v9,v12
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v12,v7,v8
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v9,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrglw v8,v7,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrglw v7,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmsum4fp128 v6,v11,v12
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v5,v11,v9
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v3,v0,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v31,v13,v12
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v2,v0,v9
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v30,v13,v9
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v4,v11,v8
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v1,v0,v8
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v29,v13,v8
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v10,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v8,v10,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v0,v0,v7
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v13,v13,v7
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v10,v10,v7
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v7,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v6,v3,v2
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v12,v12,v9
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v11,v4,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v0,v1,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v13,v29,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v10,v8,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw128 v126,v7,v11
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw128 v125,v6,v0
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw128 v124,v5,v13
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw128 v123,v12,v10
	simde_mm_store_si128((simde__m128i*)ctx.v123.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// beq cr6,0x8267818c
	if (cr6.eq) goto loc_8267818C;
	// lwzx r11,r21,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + ctx.r11.u32);
	// cmplwi cr6,r11,33
	cr6.Compare<u32>(ctx.r11.u32, 33, xer);
	// bge cr6,0x8267818c
	if (!cr6.lt) goto loc_8267818C;
	// mulli r10,r11,44
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(44));
	// lwz r11,112(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 112);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r3,r11,3
	ctx.r3.s64 = ctx.r11.s64 + 3;
	// lwz r11,80(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 80);
	// rlwinm r10,r3,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f0,r10,r11
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	ctx.f0.f64 = f64(temp.f32);
loc_8267818C:
	// fmuls f5,f0,f15
	ctx.fpscr.DisableFlushMode();
	ctx.f5.f64 = f64(f32(ctx.f0.f64 * ctx.f15.f64));
	// vupkd3d128 v0,v127,4
	vTemp.s32[3] = ctx.v127.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[1];
	vTemp.s32[2] = ctx.v127.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r30,r1,564
	ctx.r30.s64 = ctx.r1.s64 + 564;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// addi r28,r26,28
	ctx.r28.s64 = ctx.r26.s64 + 28;
	// vspltw128 v122,v0,3
	simde_mm_store_si128((simde__m128i*)ctx.v122.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x0));
	// fctidz f4,f5
	ctx.f4.s64 = std::isnan(ctx.f5.f64) ? i64(0x8000000000000000ULL) : (ctx.f5.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f5.f64));
	// stfd f4,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.f4.u64);
	// lbz r11,95(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 95);
	// rotlwi r9,r11,24
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 24);
	// or r27,r9,r18
	ctx.r27.u64 = ctx.r9.u64 | ctx.r18.u64;
loc_826781BC:
	// clrldi r8,r29,32
	ctx.r8.u64 = ctx.r29.u64 & 0xFFFFFFFF;
	// fmr f28,f27
	ctx.fpscr.DisableFlushMode();
	ctx.f28.f64 = ctx.f27.f64;
	// std r8,352(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 352, ctx.r8.u64);
	// lfd f3,352(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 352);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// frsp f30,f2
	ctx.f30.f64 = f64(f32(ctx.f2.f64));
	// fmuls f29,f30,f25
	ctx.f29.f64 = f64(f32(ctx.f30.f64 * ctx.f25.f64));
	// fmadds f1,f29,f23,f22
	ctx.f1.f64 = f64(f32(std::fma(ctx.f29.f64, ctx.f23.f64, ctx.f22.f64)));
	// bl 0x82a00208
	ctx.lr = 0x826781E0;
	sub_82A00208(ctx, base);
	// frsp f1,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = f64(f32(ctx.f1.f64));
	// cmplwi cr6,r29,0
	cr6.Compare<u32>(ctx.r29.u32, 0, xer);
	// fadds f0,f1,f31
	ctx.f0.f64 = f64(f32(ctx.f1.f64 + ctx.f31.f64));
	// fmuls f0,f0,f26
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f26.f64));
	// fadds f13,f0,f29
	ctx.f13.f64 = f64(f32(ctx.f0.f64 + ctx.f29.f64));
	// fmuls f0,f13,f26
	ctx.f0.f64 = f64(f32(ctx.f13.f64 * ctx.f26.f64));
	// beq cr6,0x82678204
	if (cr6.eq) goto loc_82678204;
	// lfs f12,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// fmuls f28,f12,f0
	ctx.f28.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
loc_82678204:
	// addi r10,r30,12
	ctx.r10.s64 = ctx.r30.s64 + 12;
	// lfs f11,0(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f9,4(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 4);
	ctx.f9.f64 = f64(temp.f32);
	// fmadds f13,f30,f24,f11
	ctx.f13.f64 = f64(f32(std::fma(ctx.f30.f64, ctx.f24.f64, ctx.f11.f64)));
	// lfs f0,32(r24)
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 32);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f7,f9,f28
	ctx.f7.f64 = f64(f32(ctx.f9.f64 + ctx.f28.f64));
	// stfs f0,20(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 20, temp.u32);
	// addi r11,r30,-4
	ctx.r11.s64 = ctx.r30.s64 + -4;
	// stfs f31,24(r30)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r30.u32 + 24, temp.u32);
	// vor128 v8,v126,v126
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_load_si128((simde__m128i*)ctx.v126.u8));
	// stfs f13,16(r30)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r30.u32 + 16, temp.u32);
	// vor128 v5,v122,v122
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_load_si128((simde__m128i*)ctx.v122.u8));
	// stfs f7,0(r10)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r10.u32 + 0, temp.u32);
	// addi r7,r1,272
	ctx.r7.s64 = ctx.r1.s64 + 272;
	// lvx128 v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,256
	ctx.r6.s64 = ctx.r1.s64 + 256;
	// vspltw v11,v13,2
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x55));
	// lfs f10,0(r24)
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 0);
	ctx.f10.f64 = f64(temp.f32);
	// fadds f8,f28,f10
	ctx.f8.f64 = f64(f32(ctx.f28.f64 + ctx.f10.f64));
	// stfs f0,4(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 4, temp.u32);
	// stfs f31,8(r30)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r30.u32 + 8, temp.u32);
	// vspltw v9,v13,1
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0xAA));
	// stfs f13,0(r30)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r30.u32 + 0, temp.u32);
	// vspltw v13,v13,0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0xFF));
	// vmaddcfp128 v11,v124,v11,v123
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v11.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v124.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v123.f32)));
	// stfs f8,0(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// vspltw v12,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// fnmsubs f0,f25,f30,f31
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f25.f64, ctx.f30.f64, -ctx.f31.f64)));
	// vspltw v10,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// stfs f27,12(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 12, temp.u32);
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// stfs f31,36(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// stfs f0,40(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 40, temp.u32);
	// stw r27,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r27.u32);
	// vmaddcfp128 v12,v124,v12,v123
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v124.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_load_ps(ctx.v123.f32)));
	// stfs f0,16(r31)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// stw r27,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r27.u32);
	// addi r28,r28,20
	ctx.r28.s64 = ctx.r28.s64 + 20;
	// addi r30,r30,32
	ctx.r30.s64 = ctx.r30.s64 + 32;
	// cmplwi cr6,r29,19
	cr6.Compare<u32>(ctx.r29.u32, 19, xer);
	// vmaddfp128 v11,v9,v125,v11
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v11.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v125.f32)), simde_mm_load_ps(ctx.v11.f32)));
	// vor128 v9,v126,v126
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_load_si128((simde__m128i*)ctx.v126.u8));
	// vmaddfp128 v12,v10,v125,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v125.f32)), simde_mm_load_ps(ctx.v12.f32)));
	// vupkd3d128 v10,v127,4
	vTemp.s32[3] = ctx.v127.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[1];
	vTemp.s32[2] = ctx.v127.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v10 = vTemp;
	// vspltw v10,v10,3
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x0));
	// vmaddcfp128 v8,v13,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v11.f32)));
	// vor v6,v10,v10
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_load_si128((simde__m128i*)ctx.v10.u8));
	// vmaddcfp128 v9,v0,v9,v12
	simde_mm_store_ps(ctx.v9.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v12.f32)));
	// vor128 v0,v122,v122
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_load_si128((simde__m128i*)ctx.v122.u8));
	// vspltw v13,v8,3
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), 0x0));
	// stvx v8,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrefp v11,v13
	simde_mm_store_ps(ctx.v11.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_load_ps(ctx.v13.f32)));
	// vspltw v7,v9,3
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0x0));
	// stvx v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrefp v12,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_load_ps(ctx.v7.f32)));
	// vnmsubfp v0,v13,v11,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v0.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vnmsubfp v6,v7,v12,v6
	simde_mm_store_ps(ctx.v6.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_load_ps(ctx.v6.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v0,v11,v0,v11
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v0.f32)), simde_mm_load_ps(ctx.v11.f32)));
	// vnmsubfp v5,v13,v0,v5
	simde_mm_store_ps(ctx.v5.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)), simde_mm_load_ps(ctx.v5.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v13,v12,v6,v12
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v6.f32)), simde_mm_load_ps(ctx.v12.f32)));
	// vcmpeqfp v4,v0,v0
	simde_mm_store_ps(ctx.v4.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vmaddfp v6,v0,v5,v0
	simde_mm_store_ps(ctx.v6.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v5.f32)), simde_mm_load_ps(ctx.v0.f32)));
	// vnmsubfp v10,v7,v13,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v10.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vcmpeqfp v0,v13,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v4,v11,v6,v4
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)ctx.v6.u8))));
	// vmaddfp v13,v13,v10,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v4,v8,v4
	simde_mm_store_ps(ctx.v4.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v4.f32)));
	// vsel v0,v12,v13,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8))));
	// stvx v4,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v5,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f3,256(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 256);
	ctx.f3.f64 = f64(temp.f32);
	// stfs f3,20(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// lfs f6,272(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 272);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f5,276(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 276);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f4,280(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 280);
	ctx.f4.f64 = f64(temp.f32);
	// stfs f6,-4(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + -4, temp.u32);
	// stfs f5,0(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// stfs f4,4(r31)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// lfs f2,260(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 260);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,264(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 264);
	ctx.f1.f64 = f64(temp.f32);
	// stfs f2,24(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// stfs f1,28(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 28, temp.u32);
	// addi r31,r31,48
	ctx.r31.s64 = ctx.r31.s64 + 48;
	// blt cr6,0x826781bc
	if (cr6.lt) goto loc_826781BC;
	// lwz r11,60(r20)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r20.u32 + 60);
	// addi r22,r22,1
	ctx.r22.s64 = ctx.r22.s64 + 1;
	// addi r23,r23,16
	ctx.r23.s64 = ctx.r23.s64 + 16;
	// addi r21,r21,4
	ctx.r21.s64 = ctx.r21.s64 + 4;
	// addi r26,r26,428
	ctx.r26.s64 = ctx.r26.s64 + 428;
	// cmplw cr6,r22,r19
	cr6.Compare<u32>(ctx.r22.u32, ctx.r19.u32, xer);
	// lwz r5,13636(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 13636);
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// blt cr6,0x82677ebc
	if (cr6.lt) goto loc_82677EBC;
loc_82678384:
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// bne cr6,0x826786c0
	if (!cr6.eq) goto loc_826786C0;
	// lwz r11,24(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 24);
	// li r4,418
	ctx.r4.s64 = 418;
	// mr r3,r14
	ctx.r3.u64 = ctx.r14.u64;
	// lwz r30,4(r11)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// bl 0x82568d28
	ctx.lr = 0x826783A0;
	sub_82568D28(ctx, base);
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// lwz r3,60(r20)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r20.u32 + 60);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8274eb20
	ctx.lr = 0x826783B0;
	sub_8274EB20(ctx, base);
	// li r6,24
	ctx.r6.s64 = 24;
	// rlwinm r5,r30,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r3,60(r20)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r20.u32 + 60);
	// li r4,13
	ctx.r4.s64 = 13;
	// bl 0x82750ac8
	ctx.lr = 0x826783C4;
	sub_82750AC8(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x826786d8
	if (cr6.eq) goto loc_826786D8;
	// lfs f0,32(r24)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 32);
	ctx.f0.f64 = f64(temp.f32);
	// lwz r28,16(r24)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r24.u32 + 16);
	// fadds f0,f0,f16
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f16.f64));
	// stfs f19,128(r1)
	temp.f32 = f32(ctx.f19.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, temp.u32);
	// stfs f18,132(r1)
	temp.f32 = f32(ctx.f18.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, temp.u32);
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// stfs f31,140(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, temp.u32);
	// stfs f19,144(r1)
	temp.f32 = f32(ctx.f19.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, temp.u32);
	// stfs f19,148(r1)
	temp.f32 = f32(ctx.f19.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 148, temp.u32);
	// stfs f31,156(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 156, temp.u32);
	// stfs f18,160(r1)
	temp.f32 = f32(ctx.f18.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 160, temp.u32);
	// stfs f19,164(r1)
	temp.f32 = f32(ctx.f19.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 164, temp.u32);
	// stfs f31,172(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 172, temp.u32);
	// stfs f18,176(r1)
	temp.f32 = f32(ctx.f18.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, temp.u32);
	// stfs f18,180(r1)
	temp.f32 = f32(ctx.f18.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// stfs f31,188(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 188, temp.u32);
	// stfs f0,136(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 136, temp.u32);
	// stfs f0,152(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 152, temp.u32);
	// stfs f0,168(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 168, temp.u32);
	// stfs f0,184(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, temp.u32);
	// beq cr6,0x826786b4
	if (cr6.eq) goto loc_826786B4;
	// stfs f27,96(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// vspltisw128 v123,0
	simde_mm_store_si128((simde__m128i*)ctx.v123.u32, simde_mm_set1_epi32(int(0x0)));
	// stfs f27,84(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r31,r3,16
	ctx.r31.s64 = ctx.r3.s64 + 16;
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// li r27,0
	ctx.r27.s64 = 0;
	// stfs f27,88(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// li r29,0
	ctx.r29.s64 = 0;
loc_82678440:
	// addi r10,r1,88
	ctx.r10.s64 = ctx.r1.s64 + 88;
	// lwz r9,24(r24)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r24.u32 + 24);
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// vupkd3d128 v0,v123,4
	vTemp.s32[3] = ctx.v123.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[1];
	vTemp.s32[2] = ctx.v123.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// addi r7,r1,84
	ctx.r7.s64 = ctx.r1.s64 + 84;
	// lfs f13,4(r28)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// fres f0,f13
	ctx.f0.f64 = f64(f32(1.0 / ctx.f13.f64));
	// addi r3,r1,416
	ctx.r3.s64 = ctx.r1.s64 + 416;
	// lfs f12,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// lvlx v13,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lwz r4,0(r9)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vpermwi128 v8,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvlx v9,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vpermwi128 v11,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vrlimi128 v12,v9,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stvx128 v123,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v123.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v7,r4,r29
	ea = (ctx.r4.u32 + ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,416
	ctx.r11.s64 = ctx.r1.s64 + 416;
	// vpermwi128 v9,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// addi r6,r1,192
	ctx.r6.s64 = ctx.r1.s64 + 192;
	// addi r9,r1,208
	ctx.r9.s64 = ctx.r1.s64 + 208;
	// vrlimi128 v13,v12,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 78), 3));
	// vmrghw v12,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r8,r1,224
	ctx.r8.s64 = ctx.r1.s64 + 224;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,416
	ctx.r10.s64 = ctx.r1.s64 + 416;
	// addi r7,r1,240
	ctx.r7.s64 = ctx.r1.s64 + 240;
	// lvx128 v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vaddfp v13,v7,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32)));
	// fmuls f11,f0,f12
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.f11.f64 = f64(f32(ctx.f0.f64 * ctx.f12.f64));
	// fmuls f1,f11,f21
	ctx.f1.f64 = f64(f32(ctx.f11.f64 * ctx.f21.f64));
	// vrlimi128 v0,v13,14,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// vmrghw v8,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v9,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v12,v8
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v13,v11,v9
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v9
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v9,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v12,v12,v8
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmsum4fp128 v8,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v7,v10,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v5,v10,v11
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v6,v10,v12
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// lvx128 v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v4,v9,v0
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v3,v9,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v2,v9,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v1,v9,v11
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// lvx128 v9,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v31,v10,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v10,v13
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v29,v10,v12
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v13,v9,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v10,v10,v11
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v0,v9,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v12,v9,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v11,v9,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw v9,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v8,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v7,v4,v3
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v6,v2,v1
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw128 v127,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw128 v126,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v10,v29,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v13,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw128 v125,v5,v10
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw128 v124,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// bl 0x82a00130
	ctx.lr = 0x82678570;
	sub_82A00130(ctx, base);
	// frsp f10,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f10.f64 = f64(f32(ctx.f1.f64));
	// lwz r11,28(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 28);
	// fmr f0,f31
	ctx.f0.f64 = ctx.f31.f64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// fadds f9,f10,f26
	ctx.f9.f64 = f64(f32(ctx.f10.f64 + ctx.f26.f64));
	// fmadds f13,f9,f20,f26
	ctx.f13.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f20.f64, ctx.f26.f64)));
	// beq cr6,0x826785b4
	if (cr6.eq) goto loc_826785B4;
	// lwzx r11,r27,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r11.u32);
	// cmplwi cr6,r11,33
	cr6.Compare<u32>(ctx.r11.u32, 33, xer);
	// bge cr6,0x826785b4
	if (!cr6.lt) goto loc_826785B4;
	// mulli r10,r11,44
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(44));
	// lwz r11,112(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 112);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r6,r11,3
	ctx.r6.s64 = ctx.r11.s64 + 3;
	// lwz r11,80(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 80);
	// rlwinm r5,r6,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f0,r5,r11
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + ctx.r11.u32);
	ctx.f0.f64 = f64(temp.f32);
loc_826785B4:
	// vupkd3d128 v0,v123,4
	vTemp.s32[3] = ctx.v123.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[1];
	vTemp.s32[2] = ctx.v123.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// addi r10,r31,-8
	ctx.r10.s64 = ctx.r31.s64 + -8;
	// li r11,0
	ctx.r11.s64 = 0;
	// vspltw v8,v0,3
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x0));
loc_826785C4:
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// vor v10,v8,v8
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_load_si128((simde__m128i*)ctx.v8.u8));
	// vor v9,v8,v8
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_load_si128((simde__m128i*)ctx.v8.u8));
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// addi r3,r1,496
	ctx.r3.s64 = ctx.r1.s64 + 496;
	// lvx128 v0,r11,r4
	ea = (ctx.r11.u32 + ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmaddcfp128 v13,v125,v13,v124
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v124.f32)));
	// vmaddfp128 v13,v12,v126,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v126.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vor128 v12,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// vmaddcfp128 v12,v0,v12,v13
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vspltw v11,v12,3
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x0));
	// stvx128 v12,r11,r3
	ea = (ctx.r11.u32 + ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// cmplwi cr6,r11,64
	cr6.Compare<u32>(ctx.r11.u32, 64, xer);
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
	// stvx v3,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f8,112(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f8.f64 = f64(temp.f32);
	// lfs f7,116(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f6,120(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f8,-8(r10)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r10.u32 + -8, temp.u32);
	// stfs f7,-4(r10)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r10.u32 + -4, temp.u32);
	// stfs f6,0(r10)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r10.u32 + 0, temp.u32);
	// addi r10,r10,24
	ctx.r10.s64 = ctx.r10.s64 + 24;
	// blt cr6,0x826785c4
	if (cr6.lt) goto loc_826785C4;
	// fmuls f5,f0,f13
	ctx.f5.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// stfs f27,0(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// addi r29,r29,16
	ctx.r29.s64 = ctx.r29.s64 + 16;
	// stfs f27,4(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r27,r27,4
	ctx.r27.s64 = ctx.r27.s64 + 4;
	// stfs f27,24(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// addi r28,r28,428
	ctx.r28.s64 = ctx.r28.s64 + 428;
	// stfs f31,28(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 28, temp.u32);
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// stfs f31,48(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// stfs f31,52(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// stfs f31,72(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 72, temp.u32);
	// stfs f27,76(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 76, temp.u32);
	// fmuls f4,f5,f17
	ctx.f4.f64 = f64(f32(ctx.f5.f64 * ctx.f17.f64));
	// fctidz f3,f4
	ctx.f3.s64 = std::isnan(ctx.f4.f64) ? i64(0x8000000000000000ULL) : (ctx.f4.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f4.f64));
	// stfd f3,360(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 360, ctx.f3.u64);
	// lbz r11,367(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 367);
	// rotlwi r8,r11,24
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r11.u32, 24);
	// or r11,r8,r18
	ctx.r11.u64 = ctx.r8.u64 | ctx.r18.u64;
	// stw r11,68(r31)
	REX_STORE_U32(ctx.r31.u32 + 68, ctx.r11.u32);
	// stw r11,44(r31)
	REX_STORE_U32(ctx.r31.u32 + 44, ctx.r11.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// stw r11,-4(r31)
	REX_STORE_U32(ctx.r31.u32 + -4, ctx.r11.u32);
	// addi r31,r31,96
	ctx.r31.s64 = ctx.r31.s64 + 96;
	// bne cr6,0x82678440
	if (!cr6.eq) goto loc_82678440;
loc_826786B4:
	// lwz r11,60(r20)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r20.u32 + 60);
	// lwz r7,13636(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 13636);
	// stw r7,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
loc_826786C0:
	// addi r15,r15,1
	ctx.r15.s64 = ctx.r15.s64 + 1;
	// addi r24,r24,48
	ctx.r24.s64 = ctx.r24.s64 + 48;
	// cmplwi cr6,r15,2
	cr6.Compare<u32>(ctx.r15.u32, 2, xer);
	// blt cr6,0x82677e88
	if (cr6.lt) goto loc_82677E88;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82766148
	ctx.lr = 0x826786D8;
	sub_82766148(ctx, base);
loc_826786D8:
	// addi r1,r1,1552
	ctx.r1.s64 = ctx.r1.s64 + 1552;
	// addi r12,r1,-288
	ctx.r12.s64 = ctx.r1.s64 + -288;
	// bl 0x82a041ec
	ctx.lr = 0x826786E4;
	__restvmx_122(ctx, base);
	// addi r12,r1,-152
	ctx.r12.s64 = ctx.r1.s64 + -152;
	// bl 0x82a03a90
	ctx.lr = 0x826786EC;
	__restfpr_15(ctx, base);
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82714548) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82714550;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// bl 0x82722830
	ctx.lr = 0x8271455C;
	sub_82722830(ctx, base);
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r10,92(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 92);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82714570;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x82714664
	if (cr6.eq) goto loc_82714664;
	// lwz r27,456(r29)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r29.u32 + 456);
	// cmplwi cr6,r27,0
	cr6.Compare<u32>(ctx.r27.u32, 0, xer);
	// beq cr6,0x82714664
	if (cr6.eq) goto loc_82714664;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// lwz r28,452(r29)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r29.u32 + 452);
	// lwz r8,448(r29)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r29.u32 + 448);
	// addi r31,r11,-11784
	ctx.r31.s64 = ctx.r11.s64 + -11784;
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r30,8(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// add r7,r10,r9
	ctx.r7.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lwz r9,12(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// addi r11,r30,15
	ctx.r11.s64 = ctx.r30.s64 + 15;
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// cmplw cr6,r11,r7
	cr6.Compare<u32>(ctx.r11.u32, ctx.r7.u32, xer);
	// stw r9,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r9.u32);
	// bge cr6,0x827145c8
	if (!cr6.lt) goto loc_827145C8;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bge cr6,0x827145cc
	if (!cr6.lt) goto loc_827145CC;
loc_827145C8:
	// li r11,0
	ctx.r11.s64 = 0;
loc_827145CC:
	// clrlwi r5,r11,24
	ctx.r5.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x82714664
	if (cr6.eq) goto loc_82714664;
	// addi r11,r30,16
	ctx.r11.s64 = ctx.r30.s64 + 16;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// beq cr6,0x82714664
	if (cr6.eq) goto loc_82714664;
	// cmplwi cr6,r8,1
	cr6.Compare<u32>(ctx.r8.u32, 1, xer);
	// blt cr6,0x8271460c
	if (cr6.lt) goto loc_8271460C;
	// beq cr6,0x82714604
	if (cr6.eq) goto loc_82714604;
	// cmplwi cr6,r8,3
	cr6.Compare<u32>(ctx.r8.u32, 3, xer);
	// bge cr6,0x82714664
	if (!cr6.lt) goto loc_82714664;
	// addi r3,r31,80
	ctx.r3.s64 = ctx.r31.s64 + 80;
	// b 0x82714610
	goto loc_82714610;
loc_82714604:
	// addi r3,r31,48
	ctx.r3.s64 = ctx.r31.s64 + 48;
	// b 0x82714610
	goto loc_82714610;
loc_8271460C:
	// addi r3,r31,16
	ctx.r3.s64 = ctx.r31.s64 + 16;
loc_82714610:
	// li r4,1
	ctx.r4.s64 = 1;
	// bl 0x8234ec40
	ctx.lr = 0x82714618;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x82714648
	if (cr6.eq) goto loc_82714648;
	// stw r30,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r30.u32);
	// li r4,-1
	ctx.r4.s64 = -1;
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r27,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r27.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// stw r28,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r28.u32);
	// sth r4,12(r30)
	REX_STORE_U16(ctx.r30.u32 + 12, ctx.r4.u16);
	// sth r3,14(r30)
	REX_STORE_U16(ctx.r30.u32 + 14, ctx.r3.u16);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82714648:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r11,r11,-16
	ctx.r11.s64 = ctx.r11.s64 + -16;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bge cr6,0x82714660
	if (!cr6.lt) goto loc_82714660;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_82714660:
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
loc_82714664:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827206C0) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x827206C8;
	__savegprlr_28(ctx, base);
	// addi r12,r1,-40
	ctx.r12.s64 = ctx.r1.s64 + -40;
	// bl 0x82a03a60
	ctx.lr = 0x827206D0;
	__savefpr_22(ctx, base);
	// li r12,-144
	ctx.r12.s64 = -144;
	// stvx128 v127,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stwu r1,-512(r1)
	ea = -512 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// std r7,592(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 592, ctx.r7.u64);
	// std r8,600(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 600, ctx.r8.u64);
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// std r9,608(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 608, ctx.r9.u64);
	// addi r8,r1,92
	ctx.r8.s64 = ctx.r1.s64 + 92;
	// std r10,616(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 616, ctx.r10.u64);
	// addi r9,r1,84
	ctx.r9.s64 = ctx.r1.s64 + 84;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// stfs f6,676(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 676, temp.u32);
	// lfs f26,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f26.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f7,684(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 684, temp.u32);
	// fmr f27,f1
	ctx.f27.f64 = ctx.f1.f64;
	// addi r28,r11,-400
	ctx.r28.s64 = ctx.r11.s64 + -400;
	// stfs f26,88(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f26,92(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lis r11,-31913
	ctx.r11.s64 = -2091450368;
	// stfs f26,80(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// fmr f24,f2
	ctx.f24.f64 = ctx.f2.f64;
	// addi r11,r11,25584
	ctx.r11.s64 = ctx.r11.s64 + 25584;
	// li r12,544
	ctx.r12.s64 = 544;
	// stvx128 v1,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// fmr f25,f3
	ctx.f25.f64 = ctx.f3.f64;
	// lfs f30,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f30.f64 = f64(temp.f32);
	// fmr f23,f4
	ctx.f23.f64 = ctx.f4.f64;
	// stfs f30,84(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// fmr f22,f5
	ctx.f22.f64 = ctx.f5.f64;
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// mr r31,r11
	ctx.r31.u64 = ctx.r11.u64;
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
	// vor128 v127,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
loc_82720770:
	// lfs f0,64(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 64);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f26
	cr6.Compare(ctx.f0.f64, ctx.f26.f64);
	// blt cr6,0x82720794
	if (cr6.lt) goto loc_82720794;
	// bso cr6,0x82720794
	if (cr6.so) goto loc_82720794;
	// addi r31,r31,80
	ctx.r31.s64 = ctx.r31.s64 + 80;
	// addi r6,r11,6400
	ctx.r6.s64 = ctx.r11.s64 + 6400;
	// cmpw cr6,r31,r6
	cr6.Compare<i32>(ctx.r31.s32, ctx.r6.s32, xer);
	// blt cr6,0x82720770
	if (cr6.lt) goto loc_82720770;
	// b 0x82720b8c
	goto loc_82720B8C;
loc_82720794:
	// bl 0x8276b6a8
	ctx.lr = 0x82720798;
	sub_8276B6A8(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// lfs f29,-14832(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14832);
	ctx.f29.f64 = f64(temp.f32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// fmuls f28,f25,f29
	ctx.f28.f64 = f64(f32(ctx.f25.f64 * ctx.f29.f64));
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v0,r31,r12
	ea = (ctx.r31.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f31,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f31.f64 = f64(temp.f32);
	// fmsubs f13,f0,f31,f30
	ctx.f13.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f31.f64, -ctx.f30.f64)));
	// fmr f1,f28
	ctx.f1.f64 = ctx.f28.f64;
	// fmadds f27,f13,f24,f27
	ctx.f27.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f24.f64, ctx.f27.f64)));
	// bl 0x82a00208
	ctx.lr = 0x827207CC;
	sub_82A00208(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lfs f10,544(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 544);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f12,548(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 548);
	ctx.f12.f64 = f64(temp.f32);
	// fmr f1,f28
	ctx.f1.f64 = ctx.f28.f64;
	// stfs f12,20(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// frsp f11,f0
	ctx.f11.f64 = f64(f32(ctx.f0.f64));
	// fmadds f9,f11,f27,f10
	ctx.f9.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f27.f64, ctx.f10.f64)));
	// stfs f9,16(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// bl 0x82a00130
	ctx.lr = 0x827207F0;
	sub_82A00130(ctx, base);
	// frsp f8,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f8.f64 = f64(f32(ctx.f1.f64));
	// lfs f7,552(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 552);
	ctx.f7.f64 = f64(temp.f32);
	// fmadds f6,f8,f27,f7
	ctx.f6.f64 = f64(f32(std::fma(ctx.f8.f64, ctx.f27.f64, ctx.f7.f64)));
	// stfs f6,24(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x82720804;
	sub_8276B6A8(ctx, base);
	// fmsubs f5,f1,f31,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f5.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f31.f64, -ctx.f30.f64)));
	// lfs f0,160(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 160);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f28,f5,f0
	ctx.f28.f64 = f64(f32(ctx.f5.f64 * ctx.f0.f64));
	// bl 0x8276b6a8
	ctx.lr = 0x82720814;
	sub_8276B6A8(ctx, base);
	// fmr f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = ctx.f1.f64;
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// fmuls f1,f28,f29
	ctx.f1.f64 = f64(f32(ctx.f28.f64 * ctx.f29.f64));
	// addi r29,r11,23784
	ctx.r29.s64 = ctx.r11.s64 + 23784;
	// lfs f0,316(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 316);
	ctx.f0.f64 = f64(temp.f32);
	// fmsubs f4,f13,f31,f30
	ctx.f4.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f31.f64, -ctx.f30.f64)));
	// fmsubs f28,f4,f0,f0
	ctx.f28.f64 = f64(f32(std::fma(ctx.f4.f64, ctx.f0.f64, -ctx.f0.f64)));
	// bl 0x82312288
	ctx.lr = 0x82720838;
	sub_82312288(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,240
	ctx.r10.s64 = ctx.r1.s64 + 240;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82720848:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82720848
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82720848;
	// fneg f3,f25
	ctx.fpscr.DisableFlushMode();
	ctx.f3.u64 = ctx.f25.u64 ^ 0x8000000000000000;
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// fmuls f1,f3,f29
	ctx.f1.f64 = f64(f32(ctx.f3.f64 * ctx.f29.f64));
	// bl 0x82312358
	ctx.lr = 0x8272086C;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,176
	ctx.r10.s64 = ctx.r1.s64 + 176;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8272087C:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8272087c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8272087C;
	// addi r3,r1,304
	ctx.r3.s64 = ctx.r1.s64 + 304;
	// fmuls f1,f28,f29
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = f64(f32(ctx.f28.f64 * ctx.f29.f64));
	// bl 0x82312428
	ctx.lr = 0x8272089C;
	sub_82312428(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_827208AC:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x827208ac
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827208AC;
	// addi r11,r1,272
	ctx.r11.s64 = ctx.r1.s64 + 272;
	// addi r10,r1,240
	ctx.r10.s64 = ctx.r1.s64 + 240;
	// addi r9,r1,288
	ctx.r9.s64 = ctx.r1.s64 + 288;
	// addi r8,r1,256
	ctx.r8.s64 = ctx.r1.s64 + 256;
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// lvx128 v11,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// lvx128 v9,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v7,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v9,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,160
	ctx.r4.s64 = ctx.r1.s64 + 160;
	// lvx128 v8,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,208
	ctx.r3.s64 = ctx.r1.s64 + 208;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r11,r1,176
	ctx.r11.s64 = ctx.r1.s64 + 176;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r10,r1,224
	ctx.r10.s64 = ctx.r1.s64 + 224;
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r9,r1,192
	ctx.r9.s64 = ctx.r1.s64 + 192;
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v5,v9,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v7,v10,v0
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// lvx128 v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v28,v8,v11
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v27,v10,v0
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v26,v10,v13
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v25,v10,v11
	simde_mm_store_ps(ctx.v25.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// lvx128 v5,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// lvx128 v6,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v8,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrglw v6,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// lvx128 v3,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v10,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// lvx128 v4,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v7,v3,v4
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrglw v5,v3,v4
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v4,v29,v28
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v28.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v13,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v11,v26,v25
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.u32), simde_mm_load_si128((simde__m128i*)ctx.v26.u32)));
	// vmrghw v3,v27,v12
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v12,v9,v4
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v9,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrglw v8,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v10,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrglw v7,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v3,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmsum4fp128 v4,v0,v9
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v3,v13,v9
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v6,v0,v10
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v2,v0,v8
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v30,v12,v9
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v5,v13,v10
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v1,v13,v8
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v0,v0,v7
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v31,v13,v7
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v29,v12,v10
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v28,v12,v8
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v27,v12,v7
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v9,v11,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v10,v11,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// addi r8,r1,624
	ctx.r8.s64 = ctx.r1.s64 + 624;
	// vmsum4fp128 v8,v11,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// addi r7,r1,592
	ctx.r7.s64 = ctx.r1.s64 + 592;
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// addi r6,r1,640
	ctx.r6.s64 = ctx.r1.s64 + 640;
	// addi r5,r1,608
	ctx.r5.s64 = ctx.r1.s64 + 608;
	// vmrghw v5,v3,v5
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v4,v4,v6
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// addi r30,r31,32
	ctx.r30.s64 = ctx.r31.s64 + 32;
	// lvx128 v7,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v3,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// lvx128 v26,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v26.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v2,v2,v0
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// lvx128 v25,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v25.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v26,v7
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v26.u32)));
	// lvx128 v24,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v24.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v1,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrghw v12,v24,v25
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.u32), simde_mm_load_si128((simde__m128i*)ctx.v24.u32)));
	// vmrglw v7,v26,v7
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v26.u32)));
	// vmrglw v6,v24,v25
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.u32), simde_mm_load_si128((simde__m128i*)ctx.v24.u32)));
	// vmrghw v31,v28,v27
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v27.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v4,v2
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v30,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v30.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v9,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v8,v8,v11
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v11,v5,v3
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmsum4fp128 v4,v12,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmrghw v10,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrglw v7,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmsum4fp128 v6,v12,v0
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmrghw v8,v30,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmsum4fp128 v5,v12,v9
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v3,v11,v0
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v31,v10,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v2,v11,v9
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v30,v10,v9
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v1,v11,v13
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v29,v10,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v0,v8,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v9,v8,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v13,v8,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v10,v10,v7
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v8,v8,v7
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v12,v12,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v7,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v6,v3,v2
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v0,v0,v9
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vspltw128 v9,v127,2
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x55));
	// vmrghw v10,v29,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v13,v13,v8
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v11,v1,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vspltw128 v8,v127,1
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0xAA));
	// vmrghw v10,v5,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v11,v6,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v12,v4,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vspltw128 v6,v127,0
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0xFF));
	// vmaddfp v0,v10,v9,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v0.f32)));
	// vmrghw v12,v7,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmaddfp v0,v8,v11,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32)), simde_mm_load_ps(ctx.v0.f32)));
	// vmaddfp v0,v6,v12,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v0,r0,r30
	ea = (ctx.r30.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x8276b6a8
	ctx.lr = 0x82720B14;
	sub_8276B6A8(ctx, base);
	// fsubs f2,f22,f23
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = f64(f32(ctx.f22.f64 - ctx.f23.f64));
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// lvx128 v13,r0,r30
	ea = (ctx.r30.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// fmadds f0,f2,f1,f23
	ctx.f0.f64 = f64(f32(std::fma(ctx.f2.f64, ctx.f1.f64, ctx.f23.f64)));
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvlx v0,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmulfp128 v12,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v12,r0,r30
	ea = (ctx.r30.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x8276b6a8
	ctx.lr = 0x82720B3C;
	sub_8276B6A8(ctx, base);
	// fmsubs f1,f1,f31,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f31.f64, -ctx.f30.f64)));
	// lfs f0,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f0,f1,f0
	ctx.f0.f64 = f64(f32(ctx.f1.f64 * ctx.f0.f64));
	// fmuls f13,f0,f29
	ctx.f13.f64 = f64(f32(ctx.f0.f64 * ctx.f29.f64));
	// stfs f13,48(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x82720B54;
	sub_8276B6A8(ctx, base);
	// fmsubs f12,f1,f31,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f12.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f31.f64, -ctx.f30.f64)));
	// lfs f28,164(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 164);
	ctx.f28.f64 = f64(temp.f32);
	// stfs f26,56(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 56, temp.u32);
	// stfs f26,60(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 60, temp.u32);
	// stfs f26,64(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 64, temp.u32);
	// fmuls f11,f12,f28
	ctx.f11.f64 = f64(f32(ctx.f12.f64 * ctx.f28.f64));
	// fmuls f10,f11,f29
	ctx.f10.f64 = f64(f32(ctx.f11.f64 * ctx.f29.f64));
	// stfs f10,52(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x82720B78;
	sub_8276B6A8(ctx, base);
	// fmsubs f9,f1,f31,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f31.f64, -ctx.f30.f64)));
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f0,26948(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 26948);
	ctx.f0.f64 = f64(temp.f32);
	// fmadds f8,f9,f28,f0
	ctx.f8.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f28.f64, ctx.f0.f64)));
	// stfs f8,68(r31)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r31.u32 + 68, temp.u32);
loc_82720B8C:
	// addi r1,r1,512
	ctx.r1.s64 = ctx.r1.s64 + 512;
	// li r0,-144
	ctx.r0.s64 = -144;
	// lvx128 v127,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r12,r1,-40
	ctx.r12.s64 = ctx.r1.s64 + -40;
	// bl 0x82a03aac
	ctx.lr = 0x82720BA0;
	__restfpr_22(ctx, base);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82756F70) {
	REX_FUNC_PROLOGUE();
	// lbz r3,11585(r3)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r3.u32 + 11585);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82756FE8) {
	REX_FUNC_PROLOGUE();
	// lbz r3,11581(r3)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r3.u32 + 11581);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82757108) {
	REX_FUNC_PROLOGUE();
	PPCCRRegister cr6{};
	PPCRegister temp{};
	// stw r4,28(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 28, ctx.r4.u32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f12,11920(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 11920);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// lfs f13,28(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 28);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,11924(r3)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r3.u32 + 11924, temp.u32);
	// stfs f13,11932(r3)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r3.u32 + 11932, temp.u32);
	// bne cr6,0x82757138
	if (!cr6.eq) goto loc_82757138;
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// li r11,0
	ctx.r11.s64 = 0;
	// beq cr6,0x8275713c
	if (cr6.eq) goto loc_8275713C;
loc_82757138:
	// li r11,1
	ctx.r11.s64 = 1;
loc_8275713C:
	// lwz r10,11656(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 11656);
	// lfs f12,11928(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 11928);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// rlwimi r10,r11,11,20,20
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 11) & 0x800) | (ctx.r10.u64 & 0xFFFFFFFFFFFFF7FF);
	// stw r10,11656(r3)
	REX_STORE_U32(ctx.r3.u32 + 11656, ctx.r10.u32);
	// bne cr6,0x82757160
	if (!cr6.eq) goto loc_82757160;
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// li r9,0
	ctx.r9.s64 = 0;
	// beq cr6,0x82757164
	if (cr6.eq) goto loc_82757164;
loc_82757160:
	// li r9,1
	ctx.r9.s64 = 1;
loc_82757164:
	// rlwimi r10,r9,12,19,19
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 12) & 0x1000) | (ctx.r10.u64 & 0xFFFFFFFFFFFFEFFF);
	// addi r11,r3,16
	ctx.r11.s64 = ctx.r3.s64 + 16;
	// li r12,1
	ctx.r12.s64 = 1;
	// rldicr r12,r12,32,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 32) & 0xFFFFFFFFFFFFFFFF;
	// stw r10,11656(r3)
	REX_STORE_U32(ctx.r3.u32 + 11656, ctx.r10.u32);
	// ld r10,32(r11)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r11.u32 + 32);
	// oris r10,r10,256
	ctx.r10.u64 = ctx.r10.u64 | 16777216;
	// std r10,32(r11)
	REX_STORE_U64(ctx.r11.u32 + 32, ctx.r10.u64);
	// oris r10,r10,64
	ctx.r10.u64 = ctx.r10.u64 | 4194304;
	// std r10,32(r11)
	REX_STORE_U64(ctx.r11.u32 + 32, ctx.r10.u64);
	// ld r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r11.u32 + 24);
	// or r10,r10,r12
	ctx.r10.u64 = ctx.r10.u64 | ctx.r12.u64;
	// std r10,24(r11)
	REX_STORE_U64(ctx.r11.u32 + 24, ctx.r10.u64);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8275BD18) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x8275BD20;
	__savegprlr_24(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// lis r24,-32256
	ctx.r24.s64 = -2113929216;
	// addi r28,r26,32
	ctx.r28.s64 = ctx.r26.s64 + 32;
	// lis r25,-32256
	ctx.r25.s64 = -2113929216;
loc_8275BD34:
	// lis r11,-5
	ctx.r11.s64 = -327680;
	// lwz r27,0(r26)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// addi r29,r1,80
	ctx.r29.s64 = ctx.r1.s64 + 80;
	// ori r11,r11,27680
	ctx.r11.u64 = ctx.r11.u64 | 27680;
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lwz r11,4(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 4);
	// lwz r10,628(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 628);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x8275bdb4
	if (cr6.eq) goto loc_8275BDB4;
	// li r29,0
	ctx.r29.s64 = 0;
	// b 0x8275bdb4
	goto loc_8275BDB4;
loc_8275BD60:
	// bl 0x82b5e72c
	ctx.lr = 0x8275BD64;
	__imp__KeGetCurrentProcessType(ctx, base);
	// cmpwi cr6,r3,2
	cr6.Compare<i32>(ctx.r3.s32, 2, xer);
	// beq cr6,0x8275bd74
	if (cr6.eq) goto loc_8275BD74;
	// lwz r11,1464(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 1464);
	// b 0x8275bd78
	goto loc_8275BD78;
loc_8275BD74:
	// lwz r11,1460(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 1460);
loc_8275BD78:
	// lwz r31,0(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r30,r31,14032
	ctx.r30.s64 = ctx.r31.s64 + 14032;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82b5e25c
	ctx.lr = 0x8275BD88;
	__imp__RtlEnterCriticalSection(ctx, base);
	// lbz r11,10434(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 10434);
	// rlwinm. r11,r11,0,28,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x8;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x8275bdac
	if (cr0.eq) goto loc_8275BDAC;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8275ad70
	ctx.lr = 0x8275BD9C;
	sub_8275AD70(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r4,13976(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 13976);
	// bl 0x8275aee0
	ctx.lr = 0x8275BDAC;
	sub_8275AEE0(ctx, base);
loc_8275BDAC:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82b5e26c
	ctx.lr = 0x8275BDB4;
	__imp__RtlLeaveCriticalSection(ctx, base);
loc_8275BDB4:
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82b5e3dc
	ctx.lr = 0x8275BDCC;
	__imp__KeWaitForSingleObject(ctx, base);
	// cmplwi cr6,r3,258
	cr6.Compare<u32>(ctx.r3.u32, 258, xer);
	// beq cr6,0x8275bd60
	if (cr6.eq) goto loc_8275BD60;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82b5e3cc
	ctx.lr = 0x8275BDDC;
	__imp__KeResetEvent(ctx, base);
	// lwz r11,4(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8275bdf4
	if (cr6.eq) goto loc_8275BDF4;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x8275bae8
	ctx.lr = 0x8275BDF0;
	sub_8275BAE8(ctx, base);
	// b 0x8275bd34
	goto loc_8275BD34;
loc_8275BDF4:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82764660) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82764668;
	__savegprlr_28(ctx, base);
	// stwu r1,-2192(r1)
	ea = -2192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// bl 0x82b5e4bc
	ctx.lr = 0x8276467C;
	__imp__KeEnterCriticalRegion(ctx, base);
	// lis r28,-32256
	ctx.r28.s64 = -2113929216;
	// lwz r3,1428(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 1428);
	// bl 0x82b5e25c
	ctx.lr = 0x82764688;
	__imp__RtlEnterCriticalSection(ctx, base);
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// beq cr6,0x82764698
	if (cr6.eq) goto loc_82764698;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82b5e94c
	ctx.lr = 0x82764698;
	__imp__VdRetrainEDRAMWorker(ctx, base);
loc_82764698:
	// li r11,0
	ctx.r11.s64 = 0;
	// li r8,2048
	ctx.r8.s64 = 2048;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// addi r6,r1,84
	ctx.r6.s64 = ctx.r1.s64 + 84;
	// li r5,4096
	ctx.r5.s64 = 4096;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// bl 0x82b5e93c
	ctx.lr = 0x827646C0;
	__imp__VdRetrainEDRAM(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq 0x82764730
	if (cr0.eq) goto loc_82764730;
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// bne cr6,0x827646d8
	if (!cr6.eq) goto loc_827646D8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8275a3d8
	ctx.lr = 0x827646D8;
	sub_8275A3D8(ctx, base);
loc_827646D8:
	// li r4,4096
	ctx.r4.s64 = 4096;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82759140
	ctx.lr = 0x827646E4;
	sub_82759140(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r8,2048
	ctx.r8.s64 = 2048;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// addi r6,r1,84
	ctx.r6.s64 = ctx.r1.s64 + 84;
	// li r5,4096
	ctx.r5.s64 = 4096;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// bl 0x82b5e93c
	ctx.lr = 0x8276470C;
	__imp__VdRetrainEDRAM(ctx, base);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r11,r11,-4
	ctx.r11.s64 = ctx.r11.s64 + -4;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// bl 0x8275a3d8
	ctx.lr = 0x82764728;
	sub_8275A3D8(ctx, base);
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// bne cr6,0x827646d8
	if (!cr6.eq) goto loc_827646D8;
loc_82764730:
	// lwz r3,1428(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 1428);
	// bl 0x82b5e26c
	ctx.lr = 0x82764738;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// bl 0x82b5e4ac
	ctx.lr = 0x8276473C;
	__imp__KeLeaveCriticalRegion(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,2192
	ctx.r1.s64 = ctx.r1.s64 + 2192;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8276A438) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// addi r31,r11,27488
	ctx.r31.s64 = ctx.r11.s64 + 27488;
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmplwi cr6,r3,254
	cr6.Compare<u32>(ctx.r3.u32, 254, xer);
	// beq cr6,0x8276a470
	if (cr6.eq) goto loc_8276A470;
	// bl 0x8278fdc8
	ctx.lr = 0x8276A468;
	sub_8278FDC8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x8276a478
	if (!cr6.eq) goto loc_8276A478;
loc_8276A470:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x8276a4f0
	goto loc_8276A4F0;
loc_8276A478:
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,7
	ctx.r9.s64 = 7;
	// addi r11,r31,52
	ctx.r11.s64 = ctx.r31.s64 + 52;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8276A488:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x8276a488
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8276A488;
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// li r3,254
	ctx.r3.s64 = 254;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x8276a4a8
	if (!cr6.eq) goto loc_8276A4A8;
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
loc_8276A4A8:
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// addi r7,r31,52
	ctx.r7.s64 = ctx.r31.s64 + 52;
	// addi r6,r11,-23460
	ctx.r6.s64 = ctx.r11.s64 + -23460;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r5,r11,14680
	ctx.r5.s64 = ctx.r11.s64 + 14680;
	// bl 0x8278f710
	ctx.lr = 0x8276A4C4;
	sub_8278F710(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r3,997
	cr6.Compare<u32>(ctx.r3.u32, 997, xer);
	// beq cr6,0x8276a4e0
	if (cr6.eq) goto loc_8276A4E0;
	// li r10,1
	ctx.r10.s64 = 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// rlwimi r11,r10,24,4,7
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xF000000) | (ctx.r11.u64 & 0xFFFFFFFFF0FFFFFF);
	// b 0x8276a4ec
	goto loc_8276A4EC;
loc_8276A4E0:
	// li r9,1
	ctx.r9.s64 = 1;
	// li r3,1
	ctx.r3.s64 = 1;
	// rlwimi r11,r9,25,4,7
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 25) & 0xF000000) | (ctx.r11.u64 & 0xFFFFFFFFF0FFFFFF);
loc_8276A4EC:
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
loc_8276A4F0:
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

DEFINE_REX_FUNC(sub_82771C40) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// std r31,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r3,20(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 20, ctx.r3.u32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r9,r1,-36
	ctx.r9.s64 = ctx.r1.s64 + -36;
	// addi r8,r1,-44
	ctx.r8.s64 = ctx.r1.s64 + -44;
	// addi r7,r1,-48
	ctx.r7.s64 = ctx.r1.s64 + -48;
	// lfs f0,-14908(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14908);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-40(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// addi r6,r1,-40
	ctx.r6.s64 = ctx.r1.s64 + -40;
	// addi r5,r1,-48
	ctx.r5.s64 = ctx.r1.s64 + -48;
	// addi r4,r1,-44
	ctx.r4.s64 = ctx.r1.s64 + -44;
	// addi r31,r1,-36
	ctx.r31.s64 = ctx.r1.s64 + -36;
	// lfs f0,-14144(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14144);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// stfs f0,-48(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// addi r11,r11,28188
	ctx.r11.s64 = ctx.r11.s64 + 28188;
	// lfs f0,888(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 888);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,-44(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, temp.u32);
	// lfs f0,-14140(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14140);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// stfs f0,-36(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-36
	ctx.r8.s64 = ctx.r1.s64 + -36;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-44
	ctx.r6.s64 = ctx.r1.s64 + -44;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-40
	ctx.r9.s64 = ctx.r1.s64 + -40;
	// lfs f0,-400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lfs f11,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// stfs f0,-36(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// stfs f11,-48(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// addi r7,r1,-48
	ctx.r7.s64 = ctx.r1.s64 + -48;
	// lfs f13,-14148(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14148);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r3,r11,-15712
	ctx.r3.s64 = ctx.r11.s64 + -15712;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-40(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// lfs f12,-14152(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14152);
	ctx.f12.f64 = f64(temp.f32);
	// addi r10,r1,-40
	ctx.r10.s64 = ctx.r1.s64 + -40;
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f12,-44(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, temp.u32);
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-36(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// stfs f13,-40(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// stfs f12,-44(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, temp.u32);
	// stfs f11,-48(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v0,r3,r12
	ea = (ctx.r3.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r10
	temp.u32 = ctx.r10.u32;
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
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r3,r12
	ea = (ctx.r3.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// ld r31,-8(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82781118) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// addi r11,r1,48
	ctx.r11.s64 = ctx.r1.s64 + 48;
	// std r7,48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 48, ctx.r7.u64);
	// std r8,56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 56, ctx.r8.u64);
	// addi r10,r1,-16
	ctx.r10.s64 = ctx.r1.s64 + -16;
	// mr r7,r5
	ctx.r7.u64 = ctx.r5.u64;
	// cmplw cr6,r5,r6
	cr6.Compare<u32>(ctx.r5.u32, ctx.r6.u32, xer);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r5,8(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r4,12(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r8,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r8.u32);
	// stw r5,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r5.u32);
	// stw r4,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r4.u32);
	// beq cr6,0x827811b8
	if (cr6.eq) goto loc_827811B8;
	// lwz r4,-4(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -4);
	// lwz r5,-12(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -12);
	// lwz r8,-8(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
loc_82781160:
	// rlwinm r11,r8,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// add r10,r11,r5
	ctx.r10.u64 = ctx.r11.u64 + ctx.r5.u64;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x82781198
	if (cr6.eq) goto loc_82781198;
	// mr r11,r7
	ctx.r11.u64 = ctx.r7.u64;
	// li r9,18
	ctx.r9.s64 = 18;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82781184:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82781184
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82781184;
loc_82781198:
	// cmplw cr6,r8,r4
	cr6.Compare<u32>(ctx.r8.u32, ctx.r4.u32, xer);
	// blt cr6,0x827811a4
	if (cr6.lt) goto loc_827811A4;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_827811A4:
	// addi r7,r7,144
	ctx.r7.s64 = ctx.r7.s64 + 144;
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// cmplw cr6,r7,r6
	cr6.Compare<u32>(ctx.r7.u32, ctx.r6.u32, xer);
	// bne cr6,0x82781160
	if (!cr6.eq) goto loc_82781160;
	// stw r8,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r8.u32);
loc_827811B8:
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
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
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82786670) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82786678;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82786698;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// clrlwi r9,r3,24
	ctx.r9.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x827866e4
	if (cr6.eq) goto loc_827866E4;
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r7,12(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x827866B8;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r6,16(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// rlwinm r5,r30,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r5,r6
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r6.u32);
	// lwz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmplw cr6,r29,r4
	cr6.Compare<u32>(ctx.r29.u32, ctx.r4.u32, xer);
	// bge cr6,0x827866e4
	if (!cr6.lt) goto loc_827866E4;
	// lwz r3,4(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm r11,r29,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r3,r11
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r11.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_827866E4:
	// li r3,-1
	ctx.r3.s64 = -1;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82789380) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82789388;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82789404
	if (cr6.eq) goto loc_82789404;
	// li r30,0
	ctx.r30.s64 = 0;
loc_827893A0:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r29,0(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// bl 0x82789080
	ctx.lr = 0x827893AC;
	sub_82789080(ctx, base);
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x827893e0
	if (cr6.eq) goto loc_827893E0;
	// addi r11,r11,-16
	ctx.r11.s64 = ctx.r11.s64 + -16;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmpwi cr6,r10,1
	cr6.Compare<i32>(ctx.r10.s32, 1, xer);
	// bne cr6,0x827893dc
	if (!cr6.eq) goto loc_827893DC;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r30,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r30.u32);
	// addi r9,r10,15
	ctx.r9.s64 = ctx.r10.s64 + 15;
	// rlwinm r8,r9,0,0,27
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFF0;
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
loc_827893DC:
	// stw r30,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r30.u32);
loc_827893E0:
	// stw r30,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r30.u32);
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82789404
	if (cr6.eq) goto loc_82789404;
	// stw r30,4(r29)
	REX_STORE_U32(ctx.r29.u32 + 4, ctx.r30.u32);
	// mr r31,r11
	ctx.r31.u64 = ctx.r11.u64;
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// bne cr6,0x827893a0
	if (!cr6.eq) goto loc_827893A0;
loc_82789404:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8278E7C8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x8278E7D0;
	__savegprlr_27(ctx, base);
	// stfd f31,-56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -56, ctx.f31.u64);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// fmr f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f1.f64;
	// li r27,0
	ctx.r27.s64 = 0;
	// mr r29,r7
	ctx.r29.u64 = ctx.r7.u64;
	// mr r28,r9
	ctx.r28.u64 = ctx.r9.u64;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// stw r5,12992(r31)
	REX_STORE_U32(ctx.r31.u32 + 12992, ctx.r5.u32);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x8278e89c
	if (cr6.eq) goto loc_8278E89C;
	// addi r10,r6,8
	ctx.r10.s64 = ctx.r6.s64 + 8;
	// addi r11,r31,13000
	ctx.r11.s64 = ctx.r31.s64 + 13000;
	// mr r7,r5
	ctx.r7.u64 = ctx.r5.u64;
loc_8278E80C:
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// cmplw cr6,r3,r9
	cr6.Compare<u32>(ctx.r3.u32, ctx.r9.u32, xer);
	// bgt cr6,0x8278e81c
	if (cr6.gt) goto loc_8278E81C;
	// mr r3,r9
	ctx.r3.u64 = ctx.r9.u64;
loc_8278E81C:
	// addi r8,r10,4
	ctx.r8.s64 = ctx.r10.s64 + 4;
	// lwz r9,0(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// cmplw cr6,r4,r9
	cr6.Compare<u32>(ctx.r4.u32, ctx.r9.u32, xer);
	// bgt cr6,0x8278e830
	if (cr6.gt) goto loc_8278E830;
	// mr r4,r9
	ctx.r4.u64 = ctx.r9.u64;
loc_8278E830:
	// lwz r6,-8(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + -8);
	// addi r9,r10,-4
	ctx.r9.s64 = ctx.r10.s64 + -4;
	// addic. r7,r7,-1
	xer.ca = ctx.r7.u32 > 0;
	ctx.r7.s64 = ctx.r7.s64 + -1;
	cr0.Compare<i32>(ctx.r7.s32, 0, xer);
	// stw r6,-4(r11)
	REX_STORE_U32(ctx.r11.u32 + -4, ctx.r6.u32);
	// lwz r6,0(r9)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// stw r6,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r6.u32);
	// lwz r6,0(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r6,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r6.u32);
	// lwz r6,0(r8)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// stw r6,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r6.u32);
	// lwz r6,-8(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + -8);
	// rlwinm r6,r6,0,0,26
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 0) & 0xFFFFFFE0;
	// stw r6,236(r11)
	REX_STORE_U32(ctx.r11.u32 + 236, ctx.r6.u32);
	// lwz r6,0(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r10,r10,16
	ctx.r10.s64 = ctx.r10.s64 + 16;
	// addi r6,r6,31
	ctx.r6.s64 = ctx.r6.s64 + 31;
	// rlwinm r6,r6,0,0,26
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 0) & 0xFFFFFFE0;
	// stw r6,244(r11)
	REX_STORE_U32(ctx.r11.u32 + 244, ctx.r6.u32);
	// lwz r9,0(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// rlwinm r9,r9,0,0,26
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFE0;
	// stw r9,240(r11)
	REX_STORE_U32(ctx.r11.u32 + 240, ctx.r9.u32);
	// lwz r9,0(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// addi r9,r9,31
	ctx.r9.s64 = ctx.r9.s64 + 31;
	// rlwinm r9,r9,0,0,26
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFE0;
	// stw r9,248(r11)
	REX_STORE_U32(ctx.r11.u32 + 248, ctx.r9.u32);
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// bne 0x8278e80c
	if (!cr0.eq) goto loc_8278E80C;
loc_8278E89C:
	// mr r10,r27
	ctx.r10.u64 = ctx.r27.u64;
	// stw r3,13476(r31)
	REX_STORE_U32(ctx.r31.u32 + 13476, ctx.r3.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// stw r4,13480(r31)
	REX_STORE_U32(ctx.r31.u32 + 13480, ctx.r4.u32);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// stw r27,13484(r31)
	REX_STORE_U32(ctx.r31.u32 + 13484, ctx.r27.u32);
	// beq cr6,0x8278e8f8
	if (cr6.eq) goto loc_8278E8F8;
	// addi r11,r31,13236
	ctx.r11.s64 = ctx.r31.s64 + 13236;
loc_8278E8BC:
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,8(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r6,12(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// subf r9,r7,r9
	ctx.r9.u64 = ctx.r9.u64 - ctx.r7.u64;
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// subf r7,r7,r6
	ctx.r7.u64 = ctx.r6.u64 - ctx.r7.u64;
	// cmplw cr6,r10,r9
	cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, xer);
	// bgt cr6,0x8278e8e0
	if (cr6.gt) goto loc_8278E8E0;
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
loc_8278E8E0:
	// cmplw cr6,r8,r7
	cr6.Compare<u32>(ctx.r8.u32, ctx.r7.u32, xer);
	// bgt cr6,0x8278e8ec
	if (cr6.gt) goto loc_8278E8EC;
	// mr r8,r7
	ctx.r8.u64 = ctx.r7.u64;
loc_8278E8EC:
	// addic. r5,r5,-1
	xer.ca = ctx.r5.u32 > 0;
	ctx.r5.s64 = ctx.r5.s64 + -1;
	cr0.Compare<i32>(ctx.r5.s32, 0, xer);
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// bne 0x8278e8bc
	if (!cr0.eq) goto loc_8278E8BC;
loc_8278E8F8:
	// addi r11,r31,12808
	ctx.r11.s64 = ctx.r31.s64 + 12808;
	// stw r10,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r10.u32);
	// stw r27,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r27.u32);
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// stw r27,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r27.u32);
	// stw r8,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r8.u32);
	// li r11,6
	ctx.r11.s64 = 6;
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
loc_8278E91C:
	// lwz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// stw r11,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bdnz 0x8278e91c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8278E91C;
	// addi r10,r31,12832
	ctx.r10.s64 = ctx.r31.s64 + 12832;
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// addi r30,r9,-23648
	ctx.r30.s64 = ctx.r9.s64 + -23648;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r8,4(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// lwz r7,8(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// lwz r10,12(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// stw r8,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r8.u32);
	// stw r7,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r7.u32);
	// stw r10,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// bl 0x82758800
	ctx.lr = 0x8278E96C;
	sub_82758800(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,-23624
	ctx.r4.s64 = ctx.r11.s64 + -23624;
	// bl 0x82758738
	ctx.lr = 0x8278E97C;
	sub_82758738(ctx, base);
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// li r4,63
	ctx.r4.s64 = 63;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8274f0c0
	ctx.lr = 0x8278E998;
	sub_8274F0C0(ctx, base);
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82758800
	ctx.lr = 0x8278E9A4;
	sub_82758800(ctx, base);
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82758738
	ctx.lr = 0x8278E9B0;
	sub_82758738(ctx, base);
	// cmplwi cr6,r29,0
	cr6.Compare<u32>(ctx.r29.u32, 0, xer);
	// beq cr6,0x8278e9c8
	if (cr6.eq) goto loc_8278E9C8;
	// addi r11,r31,13488
	ctx.r11.s64 = ctx.r31.s64 + 13488;
	// lvx128 v0,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x8278e9d0
	goto loc_8278E9D0;
loc_8278E9C8:
	// std r27,13488(r31)
	REX_STORE_U64(ctx.r31.u32 + 13488, ctx.r27.u64);
	// std r27,13496(r31)
	REX_STORE_U64(ctx.r31.u32 + 13496, ctx.r27.u64);
loc_8278E9D0:
	// lwz r10,12536(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12536);
	// stfs f31,13504(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 13504, temp.u32);
	// stw r28,13508(r31)
	REX_STORE_U32(ctx.r31.u32 + 13508, ctx.r28.u32);
	// cmplwi r10,0
	cr0.Compare<u32>(ctx.r10.u32, 0, xer);
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// bne 0x8278e9ec
	if (!cr0.eq) goto loc_8278E9EC;
	// lwz r11,12552(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12552);
loc_8278E9EC:
	// lwz r8,12540(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 12540);
	// li r9,2
	ctx.r9.s64 = 2;
	// lwz r7,12544(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 12544);
	// lwz r6,12548(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 12548);
	// lwz r5,12552(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 12552);
	// stw r11,12968(r31)
	REX_STORE_U32(ctx.r31.u32 + 12968, ctx.r11.u32);
	// stw r10,12972(r31)
	REX_STORE_U32(ctx.r31.u32 + 12972, ctx.r10.u32);
	// stw r8,12976(r31)
	REX_STORE_U32(ctx.r31.u32 + 12976, ctx.r8.u32);
	// stw r7,12980(r31)
	REX_STORE_U32(ctx.r31.u32 + 12980, ctx.r7.u32);
	// stw r6,12984(r31)
	REX_STORE_U32(ctx.r31.u32 + 12984, ctx.r6.u32);
	// stw r5,12988(r31)
	REX_STORE_U32(ctx.r31.u32 + 12988, ctx.r5.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addis r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 524288;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lbz r11,10432(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 10432);
	// stw r9,12964(r31)
	REX_STORE_U32(ctx.r31.u32 + 12964, ctx.r9.u32);
	// ori r11,r11,16
	ctx.r11.u64 = ctx.r11.u64 | 16;
	// stw r27,12960(r31)
	REX_STORE_U32(ctx.r31.u32 + 12960, ctx.r27.u32);
	// stb r11,10432(r31)
	REX_STORE_U8(ctx.r31.u32 + 10432, ctx.r11.u8);
	// rlwinm. r10,r11,0,27,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x10;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x8278eac0
	if (cr0.eq) goto loc_8278EAC0;
	// lwz r11,12536(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12536);
	// lwz r10,12972(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12972);
	// cmplw cr6,r10,r11
	cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, xer);
	// beq cr6,0x8278ea58
	if (cr6.eq) goto loc_8278EA58;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x8278eac0
	if (!cr6.eq) goto loc_8278EAC0;
loc_8278EA58:
	// lwz r11,12540(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12540);
	// lwz r10,12976(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12976);
	// cmplw cr6,r10,r11
	cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, xer);
	// beq cr6,0x8278ea70
	if (cr6.eq) goto loc_8278EA70;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x8278eac0
	if (!cr6.eq) goto loc_8278EAC0;
loc_8278EA70:
	// lwz r11,12544(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12544);
	// lwz r10,12980(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12980);
	// cmplw cr6,r10,r11
	cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, xer);
	// beq cr6,0x8278ea88
	if (cr6.eq) goto loc_8278EA88;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x8278eac0
	if (!cr6.eq) goto loc_8278EAC0;
loc_8278EA88:
	// lwz r11,12548(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12548);
	// lwz r10,12984(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12984);
	// cmplw cr6,r10,r11
	cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, xer);
	// beq cr6,0x8278eaa0
	if (cr6.eq) goto loc_8278EAA0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x8278eac0
	if (!cr6.eq) goto loc_8278EAC0;
loc_8278EAA0:
	// lwz r11,12552(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12552);
	// lwz r10,12988(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12988);
	// cmplw cr6,r10,r11
	cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, xer);
	// beq cr6,0x8278eab8
	if (cr6.eq) goto loc_8278EAB8;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x8278eac0
	if (!cr6.eq) goto loc_8278EAC0;
loc_8278EAB8:
	// li r11,1
	ctx.r11.s64 = 1;
	// b 0x8278eac4
	goto loc_8278EAC4;
loc_8278EAC0:
	// mr r11,r27
	ctx.r11.u64 = ctx.r27.u64;
loc_8278EAC4:
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// lbz r10,10432(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 10432);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// rlwimi r10,r11,2,29,29
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0x4) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFFFB);
	// stb r10,10432(r31)
	REX_STORE_U8(ctx.r31.u32 + 10432, ctx.r10.u8);
	// bl 0x8275be70
	ctx.lr = 0x8278EAE8;
	sub_8275BE70(ctx, base);
	// addi r3,r31,13556
	ctx.r3.s64 = ctx.r31.s64 + 13556;
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// lwz r10,12(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// addi r9,r11,4
	ctx.r9.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r9,r10
	cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, xer);
	// ble cr6,0x8278eb08
	if (!cr6.gt) goto loc_8278EB08;
	// bl 0x827591a8
	ctx.lr = 0x8278EB04;
	sub_827591A8(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
loc_8278EB08:
	// lis r10,-31232
	ctx.r10.s64 = -2046820352;
	// addi r9,r11,4
	ctx.r9.s64 = ctx.r11.s64 + 4;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// stw r9,13564(r31)
	REX_STORE_U32(ctx.r31.u32 + 13564, ctx.r9.u32);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// ble cr6,0x8278eb34
	if (!cr6.gt) goto loc_8278EB34;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82759fc0
	ctx.lr = 0x8278EB30;
	sub_82759FC0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
loc_8278EB34:
	// lis r10,-16384
	ctx.r10.s64 = -1073741824;
	// li r9,25
	ctx.r9.s64 = 25;
	// ori r10,r10,17920
	ctx.r10.u64 = ctx.r10.u64 | 17920;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// stwu r10,4(r11)
	ea = 4 + ctx.r11.u32;
	REX_STORE_U32(ea, ctx.r10.u32);
	ctx.r11.u32 = ea;
	// stwu r9,4(r11)
	ea = 4 + ctx.r11.u32;
	REX_STORE_U32(ea, ctx.r9.u32);
	ctx.r11.u32 = ea;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// bl 0x82758800
	ctx.lr = 0x8278EB58;
	sub_82758800(ctx, base);
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82756020
	ctx.lr = 0x8278EB64;
	sub_82756020(ctx, base);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f31,-56(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827B3E30) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x827B3E38;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r5,1
	ctx.r5.s64 = 65536;
	// lis r4,16
	ctx.r4.s64 = 1048576;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x827e5338
	ctx.lr = 0x827B3E4C;
	sub_827E5338(ctx, base);
	// addi r3,r31,24
	ctx.r3.s64 = ctx.r31.s64 + 24;
	// bl 0x827b7c00
	ctx.lr = 0x827B3E54;
	sub_827B7C00(ctx, base);
	// li r30,0
	ctx.r30.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r30,676(r31)
	REX_STORE_U32(ctx.r31.u32 + 676, ctx.r30.u32);
	// bl 0x827b3088
	ctx.lr = 0x827B3E64;
	sub_827B3088(ctx, base);
	// li r29,1
	ctx.r29.s64 = 1;
	// stw r30,56(r31)
	REX_STORE_U32(ctx.r31.u32 + 56, ctx.r30.u32);
	// li r5,508
	ctx.r5.s64 = 508;
	// stw r30,60(r31)
	REX_STORE_U32(ctx.r31.u32 + 60, ctx.r30.u32);
	// li r4,0
	ctx.r4.s64 = 0;
	// stw r30,68(r31)
	REX_STORE_U32(ctx.r31.u32 + 68, ctx.r30.u32);
	// addi r3,r31,108
	ctx.r3.s64 = ctx.r31.s64 + 108;
	// stw r30,72(r31)
	REX_STORE_U32(ctx.r31.u32 + 72, ctx.r30.u32);
	// stw r30,88(r31)
	REX_STORE_U32(ctx.r31.u32 + 88, ctx.r30.u32);
	// stw r29,64(r31)
	REX_STORE_U32(ctx.r31.u32 + 64, ctx.r29.u32);
	// stw r29,76(r31)
	REX_STORE_U32(ctx.r31.u32 + 76, ctx.r29.u32);
	// stw r29,80(r31)
	REX_STORE_U32(ctx.r31.u32 + 80, ctx.r29.u32);
	// stw r29,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r29.u32);
	// stw r30,92(r31)
	REX_STORE_U32(ctx.r31.u32 + 92, ctx.r30.u32);
	// stw r30,96(r31)
	REX_STORE_U32(ctx.r31.u32 + 96, ctx.r30.u32);
	// stw r30,100(r31)
	REX_STORE_U32(ctx.r31.u32 + 100, ctx.r30.u32);
	// stw r30,104(r31)
	REX_STORE_U32(ctx.r31.u32 + 104, ctx.r30.u32);
	// stw r30,616(r31)
	REX_STORE_U32(ctx.r31.u32 + 616, ctx.r30.u32);
	// stw r30,620(r31)
	REX_STORE_U32(ctx.r31.u32 + 620, ctx.r30.u32);
	// bl 0x82a03370
	ctx.lr = 0x827B3EB4;
	sub_82A03370(ctx, base);
	// std r30,632(r31)
	REX_STORE_U64(ctx.r31.u32 + 632, ctx.r30.u64);
	// std r30,640(r31)
	REX_STORE_U64(ctx.r31.u32 + 640, ctx.r30.u64);
	// std r30,648(r31)
	REX_STORE_U64(ctx.r31.u32 + 648, ctx.r30.u64);
	// std r30,656(r31)
	REX_STORE_U64(ctx.r31.u32 + 656, ctx.r30.u64);
	// stw r29,664(r31)
	REX_STORE_U32(ctx.r31.u32 + 664, ctx.r29.u32);
	// bl 0x827a2f50
	ctx.lr = 0x827B3ECC;
	sub_827A2F50(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827BA518) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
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
	// lwz r7,8(r4)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r4.u32 + 8);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r10,0
	ctx.r10.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// mr r8,r7
	ctx.r8.u64 = ctx.r7.u64;
	// cmplwi r7,0
	cr0.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq 0x827ba608
	if (cr0.eq) goto loc_827BA608;
	// lbz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r7.u32 + 0);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x827ba608
	if (cr6.eq) goto loc_827BA608;
	// li r9,16
	ctx.r9.s64 = 16;
loc_827BA554:
	// lbz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r8.u32 + 0);
	// extsb. r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x827ba594
	if (cr0.eq) goto loc_827BA594;
	// cmpwi cr6,r11,119
	cr6.Compare<i32>(ctx.r11.s32, 119, xer);
	// bgt cr6,0x827ba5e0
	if (cr6.gt) goto loc_827BA5E0;
	// beq cr6,0x827ba5d8
	if (cr6.eq) goto loc_827BA5D8;
	// cmpwi cr6,r11,97
	cr6.Compare<i32>(ctx.r11.s32, 97, xer);
	// beq cr6,0x827ba5d8
	if (cr6.eq) goto loc_827BA5D8;
	// cmpwi cr6,r11,98
	cr6.Compare<i32>(ctx.r11.s32, 98, xer);
	// beq cr6,0x827ba5f8
	if (cr6.eq) goto loc_827BA5F8;
	// cmpwi cr6,r11,103
	cr6.Compare<i32>(ctx.r11.s32, 103, xer);
	// beq cr6,0x827ba600
	if (cr6.eq) goto loc_827BA600;
	// cmpwi cr6,r11,114
	cr6.Compare<i32>(ctx.r11.s32, 114, xer);
	// bne cr6,0x827ba5b4
	if (!cr6.eq) goto loc_827BA5B4;
loc_827BA58C:
	// li r10,0
	ctx.r10.s64 = 0;
loc_827BA590:
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
loc_827BA594:
	// slw r11,r10,r9
	ctx.r11.u64 = ctx.r9.u8 & 0x20 ? 0 : (ctx.r10.u32 << (ctx.r9.u8 & 0x3F));
	// addi r9,r9,2
	ctx.r9.s64 = ctx.r9.s64 + 2;
	// or r3,r11,r3
	ctx.r3.u64 = ctx.r11.u64 | ctx.r3.u64;
	// cmplwi cr6,r9,24
	cr6.Compare<u32>(ctx.r9.u32, 24, xer);
	// blt cr6,0x827ba554
	if (cr6.lt) goto loc_827BA554;
	// lbz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r8.u32 + 0);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x827ba60c
	if (cr6.eq) goto loc_827BA60C;
loc_827BA5B4:
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r5,2004
	ctx.r5.s64 = 2004;
	// addi r6,r11,28440
	ctx.r6.s64 = ctx.r11.s64 + 28440;
	// bl 0x827b87b0
	ctx.lr = 0x827BA5C8;
	sub_827B87B0(ctx, base);
	// li r11,1
	ctx.r11.s64 = 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r11,76(r31)
	REX_STORE_U32(ctx.r31.u32 + 76, ctx.r11.u32);
	// b 0x827ba60c
	goto loc_827BA60C;
loc_827BA5D8:
	// li r10,3
	ctx.r10.s64 = 3;
	// b 0x827ba590
	goto loc_827BA590;
loc_827BA5E0:
	// cmpwi cr6,r11,120
	cr6.Compare<i32>(ctx.r11.s32, 120, xer);
	// beq cr6,0x827ba58c
	if (cr6.eq) goto loc_827BA58C;
	// cmpwi cr6,r11,121
	cr6.Compare<i32>(ctx.r11.s32, 121, xer);
	// beq cr6,0x827ba600
	if (cr6.eq) goto loc_827BA600;
	// cmpwi cr6,r11,122
	cr6.Compare<i32>(ctx.r11.s32, 122, xer);
	// bne cr6,0x827ba5b4
	if (!cr6.eq) goto loc_827BA5B4;
loc_827BA5F8:
	// li r10,2
	ctx.r10.s64 = 2;
	// b 0x827ba590
	goto loc_827BA590;
loc_827BA600:
	// li r10,1
	ctx.r10.s64 = 1;
	// b 0x827ba590
	goto loc_827BA590;
loc_827BA608:
	// lis r3,228
	ctx.r3.s64 = 14942208;
loc_827BA60C:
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

DEFINE_REX_FUNC(sub_827D2AF8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x827D2B00;
	__savegprlr_14(ctx, base);
	// stfd f31,-160(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -160, ctx.f31.u64);
	// stwu r1,-368(r1)
	ea = -368 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r16,r4
	ctx.r16.u64 = ctx.r4.u64;
	// mr r18,r3
	ctx.r18.u64 = ctx.r3.u64;
	// mr r15,r5
	ctx.r15.u64 = ctx.r5.u64;
	// mr r26,r6
	ctx.r26.u64 = ctx.r6.u64;
	// cmplwi cr6,r16,0
	cr6.Compare<u32>(ctx.r16.u32, 0, xer);
	// bne cr6,0x827d2b30
	if (!cr6.eq) goto loc_827D2B30;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// bne cr6,0x827d484c
	if (!cr6.eq) goto loc_827D484C;
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x827d4854
	goto loc_827D4854;
loc_827D2B30:
	// lwz r11,4(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 4);
	// cmpwi cr6,r11,13
	cr6.Compare<i32>(ctx.r11.s32, 13, xer);
	// bne cr6,0x827d484c
	if (!cr6.eq) goto loc_827D484C;
	// li r22,0
	ctx.r22.s64 = 0;
	// lwz r11,32(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 32);
	// lwz r10,24(r16)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r16.u32 + 24);
	// li r27,0
	ctx.r27.s64 = 0;
	// lwz r9,20(r16)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r16.u32 + 20);
	// li r31,0
	ctx.r31.s64 = 0;
	// li r14,0
	ctx.r14.s64 = 0;
	// li r30,0
	ctx.r30.s64 = 0;
	// stw r22,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r22.u32);
	// li r28,0
	ctx.r28.s64 = 0;
	// mullw r21,r9,r10
	ctx.r21.s64 = static_cast<i64>(ctx.r9.s32) * static_cast<i64>(ctx.r10.s32);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq 0x827d2b8c
	if (cr0.eq) goto loc_827D2B8C;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmpwi cr6,r10,13
	cr6.Compare<i32>(ctx.r10.s32, 13, xer);
	// bne cr6,0x827d2b8c
	if (!cr6.eq) goto loc_827D2B8C;
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
	// lwz r11,24(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// lwz r10,20(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// mullw r27,r11,r10
	ctx.r27.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r10.s32);
loc_827D2B8C:
	// lwz r11,36(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 36);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq 0x827d2bb4
	if (cr0.eq) goto loc_827D2BB4;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmpwi cr6,r10,13
	cr6.Compare<i32>(ctx.r10.s32, 13, xer);
	// bne cr6,0x827d2bb4
	if (!cr6.eq) goto loc_827D2BB4;
	// mr r28,r11
	ctx.r28.u64 = ctx.r11.u64;
	// lwz r11,24(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 24);
	// lwz r10,20(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 20);
	// mullw r31,r11,r10
	ctx.r31.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r10.s32);
loc_827D2BB4:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d2bd0
	if (cr6.eq) goto loc_827D2BD0;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1d50
	ctx.lr = 0x827D2BC8;
	sub_827C1D50(ctx, base);
	// mr. r14,r3
	ctx.r14.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r14.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
loc_827D2BD0:
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d2bf4
	if (cr6.eq) goto loc_827D2BF4;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1d50
	ctx.lr = 0x827D2BE4;
	sub_827C1D50(ctx, base);
	// stw r3,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r3.u32);
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// rotlwi r22,r3,0
	ctx.r22.u64 = __builtin_rotateleft32(ctx.r3.u32, 0);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
loc_827D2BF4:
	// lwz r11,28(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 28);
	// li r29,0
	ctx.r29.s64 = 0;
	// li r20,1
	ctx.r20.s64 = 1;
	// cmpwi r11,0
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// blt 0x827d2c2c
	if (cr0.lt) goto loc_827D2C2C;
	// cmpwi cr6,r11,3
	cr6.Compare<i32>(ctx.r11.s32, 3, xer);
	// ble cr6,0x827d2c28
	if (!cr6.gt) goto loc_827D2C28;
	// cmpwi cr6,r11,19
	cr6.Compare<i32>(ctx.r11.s32, 19, xer);
	// ble cr6,0x827d2c2c
	if (!cr6.gt) goto loc_827D2C2C;
	// cmpwi cr6,r11,21
	cr6.Compare<i32>(ctx.r11.s32, 21, xer);
	// ble cr6,0x827d2c74
	if (!cr6.gt) goto loc_827D2C74;
	// cmpwi cr6,r11,23
	cr6.Compare<i32>(ctx.r11.s32, 23, xer);
	// bgt cr6,0x827d2c2c
	if (cr6.gt) goto loc_827D2C2C;
loc_827D2C28:
	// mr r29,r26
	ctx.r29.u64 = ctx.r26.u64;
loc_827D2C2C:
	// lwz r11,40(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 40);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x827d2c7c
	if (cr6.eq) goto loc_827D2C7C;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d2c5c
	if (cr6.eq) goto loc_827D2C5C;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r14
	ctx.r5.u64 = ctx.r14.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827d2af8
	ctx.lr = 0x827D2C54;
	sub_827D2AF8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
loc_827D2C5C:
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d2cc4
	if (cr6.eq) goto loc_827D2CC4;
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r5,r22
	ctx.r5.u64 = ctx.r22.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// b 0x827d2cb4
	goto loc_827D2CB4;
loc_827D2C74:
	// mr r29,r20
	ctx.r29.u64 = ctx.r20.u64;
	// b 0x827d2c2c
	goto loc_827D2C2C;
loc_827D2C7C:
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d2ca0
	if (cr6.eq) goto loc_827D2CA0;
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r5,r22
	ctx.r5.u64 = ctx.r22.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827d2af8
	ctx.lr = 0x827D2C98;
	sub_827D2AF8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
loc_827D2CA0:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d2cc4
	if (cr6.eq) goto loc_827D2CC4;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r14
	ctx.r5.u64 = ctx.r14.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
loc_827D2CB4:
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827d2af8
	ctx.lr = 0x827D2CBC;
	sub_827D2AF8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
loc_827D2CC4:
	// lwz r10,28(r16)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r16.u32 + 28);
	// cmplwi cr6,r10,26
	cr6.Compare<u32>(ctx.r10.u32, 26, xer);
	// bgt cr6,0x827d47ac
	if (cr6.gt) goto loc_827D47AC;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r23,-1
	ctx.r23.s64 = -1;
	// li r19,257
	ctx.r19.s64 = 257;
	// lfd f31,-14936(r11)
	ctx.f31.u64 = REX_LOAD_U64(ctx.r11.u32 + -14936);
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// addi r12,r12,-31256
	ctx.r12.s64 = ctx.r12.s64 + -31256;
	// rlwinm r0,r10,1,0,30
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U16(ctx.r12.u32 + ctx.r0.u32);
	// lis r12,-32131
	ctx.r12.s64 = -2105737216;
	// addi r12,r12,11528
	ctx.r12.s64 = ctx.r12.s64 + 11528;
	// add r12,r12,r0
	ctx.r12.u64 = ctx.r12.u64 + ctx.r0.u64;
	// mtctr r12
	ctr.u64 = ctx.r12.u64;
	// nop 
	// bctr 
	switch (ctx.r10.u32) {
	case 0:
		goto loc_827D2D08;
	case 1:
		goto loc_827D2D08;
	case 2:
		goto loc_827D2F44;
	case 3:
		goto loc_827D2F98;
	case 4:
		goto loc_827D2FDC;
	case 5:
		goto loc_827D30E0;
	case 6:
		goto loc_827D312C;
	case 7:
		goto loc_827D39E4;
	case 8:
		goto loc_827D3A30;
	case 9:
		goto loc_827D3AE4;
	case 10:
		goto loc_827D3170;
	case 11:
		goto loc_827D31C4;
	case 12:
		goto loc_827D3278;
	case 13:
		goto loc_827D32C4;
	case 14:
		goto loc_827D331C;
	case 15:
		goto loc_827D336C;
	case 16:
		goto loc_827D33C0;
	case 17:
		goto loc_827D34FC;
	case 18:
		goto loc_827D3638;
	case 19:
		goto loc_827D3810;
	case 20:
		goto loc_827D2E04;
	case 21:
		goto loc_827D2EF0;
	case 22:
		goto loc_827D3D28;
	case 23:
		goto loc_827D3D5C;
	case 24:
		goto loc_827D3DEC;
	case 25:
		goto loc_827D4008;
	case 26:
		goto loc_827D4074;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_827D2D08:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d2dec
	if (cr6.eq) goto loc_827D2DEC;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// cmplwi cr6,r27,1
	cr6.Compare<u32>(ctx.r27.u32, 1, xer);
	// bne cr6,0x827d2d6c
	if (!cr6.eq) goto loc_827D2D6C;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d2d44
	if (cr6.eq) goto loc_827D2D44;
	// mr r10,r15
	ctx.r10.u64 = ctx.r15.u64;
	// mr r11,r21
	ctx.r11.u64 = ctx.r21.u64;
loc_827D2D30:
	// lwz r9,0(r14)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r14.u32 + 0);
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bne 0x827d2d30
	if (!cr0.eq) goto loc_827D2D30;
loc_827D2D44:
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// lwz r11,160(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 160);
	// cmplw cr6,r21,r11
	cr6.Compare<u32>(ctx.r21.u32, ctx.r11.u32, xer);
	// ble cr6,0x827d40bc
	if (!cr6.gt) goto loc_827D40BC;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// rlwinm r31,r11,1,0,30
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// bne cr6,0x827d408c
	if (!cr6.eq) goto loc_827D408C;
	// li r31,16
	ctx.r31.s64 = 16;
	// b 0x827d408c
	goto loc_827D408C;
loc_827D2D6C:
	// cmplw cr6,r21,r27
	cr6.Compare<u32>(ctx.r21.u32, ctx.r27.u32, xer);
	// beq cr6,0x827d2ecc
	if (cr6.eq) goto loc_827D2ECC;
	// lwz r11,20(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 20);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// bne cr6,0x827d2d88
	if (!cr6.eq) goto loc_827D2D88;
	// cmplw cr6,r21,r27
	cr6.Compare<u32>(ctx.r21.u32, ctx.r27.u32, xer);
	// blt cr6,0x827d2ecc
	if (cr6.lt) goto loc_827D2ECC;
loc_827D2D88:
	// lwz r10,20(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bgt cr6,0x827d47c4
	if (cr6.gt) goto loc_827D47C4;
	// lwz r10,24(r16)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r16.u32 + 24);
	// lwz r9,24(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// cmplw cr6,r10,r9
	cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, xer);
	// bgt cr6,0x827d47c4
	if (cr6.gt) goto loc_827D47C4;
	// li r31,0
	ctx.r31.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x827d2d44
	if (cr6.eq) goto loc_827D2D44;
loc_827D2DB0:
	// lwz r10,24(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// lwz r11,24(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 24);
	// mullw r10,r10,r31
	ctx.r10.s64 = static_cast<i64>(ctx.r10.s32) * static_cast<i64>(ctx.r31.s32);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r5,r11,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r4,r10,r14
	ctx.r4.u64 = ctx.r10.u64 + ctx.r14.u64;
	// mullw r10,r11,r31
	ctx.r10.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r31.s32);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r3,r10,r15
	ctx.r3.u64 = ctx.r10.u64 + ctx.r15.u64;
	// bl 0x82a02e70
	ctx.lr = 0x827D2DD8;
	sub_82A02E70(ctx, base);
	// lwz r11,20(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 20);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmplw cr6,r31,r11
	cr6.Compare<u32>(ctx.r31.u32, ctx.r11.u32, xer);
	// blt cr6,0x827d2db0
	if (cr6.lt) goto loc_827D2DB0;
	// b 0x827d2d44
	goto loc_827D2D44;
loc_827D2DEC:
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// lwz r4,32(r16)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r16.u32 + 32);
	// mr r5,r15
	ctx.r5.u64 = ctx.r15.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827d4860
	ctx.lr = 0x827D2E00;
	sub_827D4860(ctx, base);
	// b 0x827d3ffc
	goto loc_827D3FFC;
loc_827D2E04:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d2d44
	if (cr6.eq) goto loc_827D2D44;
	// lwz r11,8(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
	// lwz r10,0(r14)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r14.u32 + 0);
	// lwz r9,8(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmplw cr6,r10,r9
	cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, xer);
	// bge cr6,0x827d2e40
	if (!cr6.lt) goto loc_827D2E40;
	// lwz r9,20(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r10,r9
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// b 0x827d2e44
	goto loc_827D2E44;
loc_827D2E40:
	// li r10,0
	ctx.r10.s64 = 0;
loc_827D2E44:
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x827d2ec4
	if (cr6.eq) goto loc_827D2EC4;
	// lwz r9,116(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 116);
	// lwz r10,4(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// cmplw cr6,r9,r10
	cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, xer);
	// bne cr6,0x827d2ec4
	if (!cr6.eq) goto loc_827D2EC4;
	// li r10,0
	ctx.r10.s64 = 0;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d2e98
	if (cr6.eq) goto loc_827D2E98;
	// lwz r9,20(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// mr r11,r14
	ctx.r11.u64 = ctx.r14.u64;
loc_827D2E70:
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r8,r8,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r8,r8,r9
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r9.u32);
	// lwz r8,48(r8)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + 48);
	// cmpwi cr6,r8,-1
	cr6.Compare<i32>(ctx.r8.s32, -1, xer);
	// beq cr6,0x827d2ee0
	if (cr6.eq) goto loc_827D2EE0;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r10,r21
	cr6.Compare<u32>(ctx.r10.u32, ctx.r21.u32, xer);
	// blt cr6,0x827d2e70
	if (cr6.lt) goto loc_827D2E70;
loc_827D2E98:
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// li r8,0
	ctx.r8.s64 = 0;
	// rlwimi r5,r20,28,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r20.u32 | (ctx.r20.u64 << 32), 28) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
loc_827D2EA8:
	// li r9,0
	ctx.r9.s64 = 0;
	// mr r6,r14
	ctx.r6.u64 = ctx.r14.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D2EBC;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
loc_827D2EC4:
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
loc_827D2ECC:
	// mr r4,r14
	ctx.r4.u64 = ctx.r14.u64;
loc_827D2ED0:
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// rlwinm r5,r21,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a02e70
	ctx.lr = 0x827D2EDC;
	sub_82A02E70(ctx, base);
	// b 0x827d2d44
	goto loc_827D2D44;
loc_827D2EE0:
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// addi r6,r11,-30168
	ctx.r6.s64 = ctx.r11.s64 + -30168;
	// b 0x827d47b8
	goto loc_827D47B8;
loc_827D2EF0:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d2d44
	if (cr6.eq) goto loc_827D2D44;
	// lwz r9,8(r18)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
	// li r10,0
	ctx.r10.s64 = 0;
	// mr r11,r14
	ctx.r11.u64 = ctx.r14.u64;
	// lwz r9,20(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 20);
loc_827D2F18:
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r8,r8,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r8,r8,r9
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r9.u32);
	// lwz r8,48(r8)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + 48);
	// cmpwi cr6,r8,-1
	cr6.Compare<i32>(ctx.r8.s32, -1, xer);
	// beq cr6,0x827d2ee0
	if (cr6.eq) goto loc_827D2EE0;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r10,r21
	cr6.Compare<u32>(ctx.r10.u32, ctx.r21.u32, xer);
	// blt cr6,0x827d2f18
	if (cr6.lt) goto loc_827D2F18;
	// b 0x827d2e98
	goto loc_827D2E98;
loc_827D2F44:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// mr r4,r21
	ctx.r4.u64 = ctx.r21.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D2F58;
	sub_827C1CD8(ctx, base);
	// mr. r8,r3
	ctx.r8.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d2f84
	if (cr6.eq) goto loc_827D2F84;
	// mr r10,r8
	ctx.r10.u64 = ctx.r8.u64;
	// mr r11,r21
	ctx.r11.u64 = ctx.r21.u64;
loc_827D2F70:
	// lwz r9,32(r18)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r18.u32 + 32);
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bne 0x827d2f70
	if (!cr0.eq) goto loc_827D2F70;
loc_827D2F84:
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// li r11,129
	ctx.r11.s64 = 129;
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// rlwimi r5,r11,22,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 22) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
	// b 0x827d2ea8
	goto loc_827D2EA8;
loc_827D2F98:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// mr r4,r21
	ctx.r4.u64 = ctx.r21.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D2FAC;
	sub_827C1CD8(ctx, base);
	// mr. r8,r3
	ctx.r8.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d2f84
	if (cr6.eq) goto loc_827D2F84;
	// mr r10,r8
	ctx.r10.u64 = ctx.r8.u64;
	// mr r11,r21
	ctx.r11.u64 = ctx.r21.u64;
loc_827D2FC4:
	// lwz r9,40(r18)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r18.u32 + 40);
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bne 0x827d2fc4
	if (!cr0.eq) goto loc_827D2FC4;
	// b 0x827d2f84
	goto loc_827D2F84;
loc_827D2FDC:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// rlwinm r4,r21,1,0,30
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 1) & 0xFFFFFFFE;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D2FF8;
	sub_827C1CD8(ctx, base);
	// mr. r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// addi r9,r1,144
	ctx.r9.s64 = ctx.r1.s64 + 144;
	// rlwinm r8,r21,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// li r11,2
	ctx.r11.s64 = 2;
loc_827D300C:
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
	// stw r7,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r7.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827d300c
	if (!cr0.eq) goto loc_827D300C;
	// lwz r29,144(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3050
	if (cr6.eq) goto loc_827D3050;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3050
	if (cr0.eq) goto loc_827D3050;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3044:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3044
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3044;
loc_827D3050:
	// lwz r30,148(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 148);
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d30a4
	if (cr6.eq) goto loc_827D30A4;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d307c
	if (cr0.eq) goto loc_827D307C;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3070:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3070
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3070;
loc_827D307C:
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d30a4
	if (cr6.eq) goto loc_827D30A4;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d30a4
	if (cr0.eq) goto loc_827D30A4;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3098:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3098
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3098;
loc_827D30A4:
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c5820
	ctx.lr = 0x827D30C0;
	sub_827C5820(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// li r11,515
	ctx.r11.s64 = 515;
	// li r9,23
	ctx.r9.s64 = 23;
	// rlwimi r5,r11,20,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 20) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
	// mr r7,r30
	ctx.r7.u64 = ctx.r30.u64;
	// b 0x827d3d10
	goto loc_827D3D10;
loc_827D30E0:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3118
	if (cr6.eq) goto loc_827D3118;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3118
	if (cr0.eq) goto loc_827D3118;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D310C:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d310c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D310C;
loc_827D3118:
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// rlwimi r5,r19,20,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r19.u32 | (ctx.r19.u64 << 32), 20) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
loc_827D3120:
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// b 0x827d36e8
	goto loc_827D36E8;
loc_827D312C:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3164
	if (cr6.eq) goto loc_827D3164;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3164
	if (cr0.eq) goto loc_827D3164;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3158:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3158
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3158;
loc_827D3164:
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// rlwimi r5,r20,28,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r20.u32 | (ctx.r20.u64 << 32), 28) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
	// b 0x827d3120
	goto loc_827D3120;
loc_827D3170:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d31b0
	if (cr6.eq) goto loc_827D31B0;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d31b0
	if (cr0.eq) goto loc_827D31B0;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D31A4:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d31a4
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D31A4;
loc_827D31B0:
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// li r11,129
	ctx.r11.s64 = 129;
	// li r9,0
	ctx.r9.s64 = 0;
	// rlwimi r5,r11,22,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 22) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
	// b 0x827d36e4
	goto loc_827D36E4;
loc_827D31C4:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// mr r4,r21
	ctx.r4.u64 = ctx.r21.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D31E8;
	sub_827C1CD8(ctx, base);
	// mr. r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r29.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3240
	if (cr6.eq) goto loc_827D3240;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3218
	if (cr0.eq) goto loc_827D3218;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D320C:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d320c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D320C;
loc_827D3218:
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3240
	if (cr6.eq) goto loc_827D3240;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3240
	if (cr0.eq) goto loc_827D3240;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3234:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3234
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3234;
loc_827D3240:
	// clrlwi r30,r21,12
	ctx.r30.u64 = ctx.r21.u32 & 0xFFFFF;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// oris r5,r30,4112
	ctx.r5.u64 = ctx.r30.u64 | 269484032;
	// bl 0x827c20f8
	ctx.lr = 0x827D3264;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// oris r5,r30,8256
	ctx.r5.u64 = ctx.r30.u64 | 541065216;
	// b 0x827d3d0c
	goto loc_827D3D0C;
loc_827D3278:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d32b8
	if (cr6.eq) goto loc_827D32B8;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d32b8
	if (cr0.eq) goto loc_827D32B8;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D32AC:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d32ac
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D32AC;
loc_827D32B8:
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// rlwimi r5,r19,21,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r19.u32 | (ctx.r19.u64 << 32), 21) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
	// b 0x827d36e0
	goto loc_827D36E0;
loc_827D32C4:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3304
	if (cr6.eq) goto loc_827D3304;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3304
	if (cr0.eq) goto loc_827D3304;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D32F8:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d32f8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D32F8;
loc_827D3304:
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// rlwimi r5,r19,21,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r19.u32 | (ctx.r19.u64 << 32), 21) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
loc_827D330C:
	// li r9,23
	ctx.r9.s64 = 23;
	// mr r8,r14
	ctx.r8.u64 = ctx.r14.u64;
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
	// b 0x827d3d14
	goto loc_827D3D14;
loc_827D331C:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d335c
	if (cr6.eq) goto loc_827D335C;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d335c
	if (cr0.eq) goto loc_827D335C;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3350:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3350
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3350;
loc_827D335C:
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// li r11,515
	ctx.r11.s64 = 515;
	// rlwimi r5,r11,20,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 20) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
	// b 0x827d330c
	goto loc_827D330C;
loc_827D336C:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d33ac
	if (cr6.eq) goto loc_827D33AC;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d33ac
	if (cr0.eq) goto loc_827D33AC;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D33A0:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d33a0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D33A0;
loc_827D33AC:
	// li r11,515
	ctx.r11.s64 = 515;
	// li r9,23
	ctx.r9.s64 = 23;
loc_827D33B4:
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// rlwimi r5,r11,20,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 20) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
	// b 0x827d36e4
	goto loc_827D36E4;
loc_827D33C0:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// rlwinm r31,r21,2,0,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D33E8;
	sub_827C1CD8(ctx, base);
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// addi r9,r1,144
	ctx.r9.s64 = ctx.r1.s64 + 144;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// li r11,4
	ctx.r11.s64 = 4;
loc_827D33FC:
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// add r10,r31,r10
	ctx.r10.u64 = ctx.r31.u64 + ctx.r10.u64;
	// stw r8,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r8.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827d33fc
	if (!cr0.eq) goto loc_827D33FC;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x827d3438
	if (cr6.eq) goto loc_827D3438;
	// mr r11,r23
	ctx.r11.u64 = ctx.r23.u64;
	// cmplwi r31,0
	cr0.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq 0x827d3438
	if (cr0.eq) goto loc_827D3438;
	// mtctr r31
	ctr.u64 = ctx.r31.u64;
loc_827D342C:
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// addi r3,r3,4
	ctx.r3.s64 = ctx.r3.s64 + 4;
	// bdnz 0x827d342c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D342C;
loc_827D3438:
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3460
	if (cr6.eq) goto loc_827D3460;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3460
	if (cr0.eq) goto loc_827D3460;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3454:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3454
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3454;
loc_827D3460:
	// lwz r29,144(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	// clrlwi r30,r21,12
	ctx.r30.u64 = ctx.r21.u32 & 0xFFFFF;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// oris r5,r30,4112
	ctx.r5.u64 = ctx.r30.u64 | 269484032;
	// bl 0x827c20f8
	ctx.lr = 0x827D3488;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r8,r29
	ctx.r8.u64 = ctx.r29.u64;
	// lwz r29,148(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 148);
	// li r9,0
	ctx.r9.s64 = 0;
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// oris r5,r30,8256
	ctx.r5.u64 = ctx.r30.u64 | 541065216;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D34B4;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// lwz r28,152(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 152);
	// lwz r29,156(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 156);
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c5820
	ctx.lr = 0x827D34E0;
	sub_827C5820(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// li r9,23
	ctx.r9.s64 = 23;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// oris r5,r30,8240
	ctx.r5.u64 = ctx.r30.u64 | 540016640;
	// b 0x827d3d14
	goto loc_827D3D14;
loc_827D34FC:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// rlwinm r31,r21,2,0,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D3524;
	sub_827C1CD8(ctx, base);
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// addi r9,r1,144
	ctx.r9.s64 = ctx.r1.s64 + 144;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// li r11,4
	ctx.r11.s64 = 4;
loc_827D3538:
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// add r10,r10,r31
	ctx.r10.u64 = ctx.r10.u64 + ctx.r31.u64;
	// stw r8,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r8.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827d3538
	if (!cr0.eq) goto loc_827D3538;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x827d3574
	if (cr6.eq) goto loc_827D3574;
	// mr r11,r23
	ctx.r11.u64 = ctx.r23.u64;
	// cmplwi r31,0
	cr0.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq 0x827d3574
	if (cr0.eq) goto loc_827D3574;
	// mtctr r31
	ctr.u64 = ctx.r31.u64;
loc_827D3568:
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// addi r3,r3,4
	ctx.r3.s64 = ctx.r3.s64 + 4;
	// bdnz 0x827d3568
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3568;
loc_827D3574:
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d359c
	if (cr6.eq) goto loc_827D359C;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d359c
	if (cr0.eq) goto loc_827D359C;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3590:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3590
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3590;
loc_827D359C:
	// lwz r29,144(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	// clrlwi r30,r21,12
	ctx.r30.u64 = ctx.r21.u32 & 0xFFFFF;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// oris r5,r30,4112
	ctx.r5.u64 = ctx.r30.u64 | 269484032;
	// bl 0x827c20f8
	ctx.lr = 0x827D35C4;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r8,r29
	ctx.r8.u64 = ctx.r29.u64;
	// lwz r29,148(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 148);
	// li r9,0
	ctx.r9.s64 = 0;
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// oris r5,r30,8256
	ctx.r5.u64 = ctx.r30.u64 | 541065216;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D35F0;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// lwz r28,152(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 152);
	// lwz r29,156(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 156);
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c5820
	ctx.lr = 0x827D361C;
	sub_827C5820(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
loc_827D3628:
	// li r9,23
	ctx.r9.s64 = 23;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// oris r5,r30,8224
	ctx.r5.u64 = ctx.r30.u64 | 538968064;
	// b 0x827d3d14
	goto loc_827D3D14;
loc_827D3638:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// li r8,0
	ctx.r8.s64 = 0;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d36d4
	if (cr6.eq) goto loc_827D36D4;
	// lwz r10,8(r18)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
	// mr r11,r22
	ctx.r11.u64 = ctx.r22.u64;
	// subf r9,r22,r14
	ctx.r9.u64 = ctx.r14.u64 - ctx.r22.u64;
	// lwz r10,20(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
loc_827D366C:
	// lwzx r7,r9,r11
	ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	// rlwinm r7,r7,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r7,r7,r10
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r10.u32);
	// lwz r7,0(r7)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// clrlwi. r7,r7,31
	ctx.r7.u64 = ctx.r7.u32 & 0x1;
	cr0.Compare<i32>(ctx.r7.s32, 0, xer);
	// beq 0x827d36f0
	if (cr0.eq) goto loc_827D36F0;
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r7,r7,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r7,r7,r10
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r10.u32);
	// lwz r7,0(r7)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// clrlwi. r7,r7,31
	ctx.r7.u64 = ctx.r7.u32 & 0x1;
	cr0.Compare<i32>(ctx.r7.s32, 0, xer);
	// beq 0x827d36f0
	if (cr0.eq) goto loc_827D36F0;
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r8,r21
	cr6.Compare<u32>(ctx.r8.u32, ctx.r21.u32, xer);
	// blt cr6,0x827d366c
	if (cr6.lt) goto loc_827D366C;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d36d4
	if (cr6.eq) goto loc_827D36D4;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d36d4
	if (cr0.eq) goto loc_827D36D4;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D36C8:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d36c8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D36C8;
loc_827D36D4:
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// li r11,517
	ctx.r11.s64 = 517;
	// rlwimi r5,r11,20,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 20) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
loc_827D36E0:
	// li r9,23
	ctx.r9.s64 = 23;
loc_827D36E4:
	// mr r8,r22
	ctx.r8.u64 = ctx.r22.u64;
loc_827D36E8:
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// b 0x827d3d14
	goto loc_827D3D14;
loc_827D36F0:
	// mulli r4,r21,3
	ctx.r4.s64 = static_cast<i64>(ctx.r21.u64 * static_cast<u64>(3));
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D36FC;
	sub_827C1CD8(ctx, base);
	// mr. r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// addi r9,r1,144
	ctx.r9.s64 = ctx.r1.s64 + 144;
	// rlwinm r8,r21,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// li r11,3
	ctx.r11.s64 = 3;
loc_827D3710:
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// add r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 + ctx.r8.u64;
	// stw r7,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r7.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827d3710
	if (!cr0.eq) goto loc_827D3710;
	// rlwinm r11,r21,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r28,144(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	// mr r8,r23
	ctx.r8.u64 = ctx.r23.u64;
	// mr r9,r28
	ctx.r9.u64 = ctx.r28.u64;
	// rlwinm. r10,r11,30,2,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 30) & 0x3FFFFFFF;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x827d3750
	if (cr0.eq) goto loc_827D3750;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_827D3744:
	// stw r8,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r8.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bdnz 0x827d3744
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3744;
loc_827D3750:
	// lwz r27,148(r1)
	ctx.r27.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 148);
	// rlwinm. r10,r11,30,2,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 30) & 0x3FFFFFFF;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// mr r8,r23
	ctx.r8.u64 = ctx.r23.u64;
	// mr r9,r27
	ctx.r9.u64 = ctx.r27.u64;
	// beq 0x827d3774
	if (cr0.eq) goto loc_827D3774;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_827D3768:
	// stw r8,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r8.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bdnz 0x827d3768
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3768;
loc_827D3774:
	// lwz r29,152(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 152);
	// rlwinm. r10,r11,30,2,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 30) & 0x3FFFFFFF;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// mr r8,r23
	ctx.r8.u64 = ctx.r23.u64;
	// mr r9,r29
	ctx.r9.u64 = ctx.r29.u64;
	// beq 0x827d3798
	if (cr0.eq) goto loc_827D3798;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_827D378C:
	// stw r8,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r8.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bdnz 0x827d378c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D378C;
loc_827D3798:
	// rlwinm. r11,r11,30,2,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 30) & 0x3FFFFFFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// mr r10,r15
	ctx.r10.u64 = ctx.r15.u64;
	// mr r9,r23
	ctx.r9.u64 = ctx.r23.u64;
	// beq 0x827d37b8
	if (cr0.eq) goto loc_827D37B8;
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
loc_827D37AC:
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x827d37ac
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D37AC;
loc_827D37B8:
	// clrlwi r30,r21,12
	ctx.r30.u64 = ctx.r21.u32 & 0xFFFFF;
	// li r9,0
	ctx.r9.s64 = 0;
	// mr r8,r22
	ctx.r8.u64 = ctx.r22.u64;
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// oris r5,r30,8272
	ctx.r5.u64 = ctx.r30.u64 | 542113792;
	// bl 0x827c20f8
	ctx.lr = 0x827D37DC;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
	// mr r7,r28
	ctx.r7.u64 = ctx.r28.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c5820
	ctx.lr = 0x827D3800;
	sub_827C5820(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// b 0x827d3628
	goto loc_827D3628;
loc_827D3810:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// rlwinm r31,r21,2,0,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D3838;
	sub_827C1CD8(ctx, base);
	// mr. r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// addi r9,r1,144
	ctx.r9.s64 = ctx.r1.s64 + 144;
	// li r11,4
	ctx.r11.s64 = 4;
loc_827D3848:
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// add r10,r10,r31
	ctx.r10.u64 = ctx.r10.u64 + ctx.r31.u64;
	// stw r8,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r8.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827d3848
	if (!cr0.eq) goto loc_827D3848;
	// lwz r26,144(r1)
	ctx.r26.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d388c
	if (cr6.eq) goto loc_827D388C;
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d388c
	if (cr0.eq) goto loc_827D388C;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3880:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3880
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3880;
loc_827D388C:
	// lwz r27,148(r1)
	ctx.r27.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 148);
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d38b8
	if (cr6.eq) goto loc_827D38B8;
	// mr r11,r27
	ctx.r11.u64 = ctx.r27.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d38b8
	if (cr0.eq) goto loc_827D38B8;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D38AC:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d38ac
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D38AC;
loc_827D38B8:
	// lwz r29,152(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 152);
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d38e4
	if (cr6.eq) goto loc_827D38E4;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d38e4
	if (cr0.eq) goto loc_827D38E4;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D38D8:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d38d8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D38D8;
loc_827D38E4:
	// lwz r28,156(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 156);
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3938
	if (cr6.eq) goto loc_827D3938;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3910
	if (cr0.eq) goto loc_827D3910;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3904:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3904
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3904;
loc_827D3910:
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3938
	if (cr6.eq) goto loc_827D3938;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3938
	if (cr0.eq) goto loc_827D3938;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D392C:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d392c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D392C;
loc_827D3938:
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r5,r26
	ctx.r5.u64 = ctx.r26.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c5820
	ctx.lr = 0x827D3954;
	sub_827C5820(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c5820
	ctx.lr = 0x827D3978;
	sub_827C5820(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// clrlwi r30,r21,12
	ctx.r30.u64 = ctx.r21.u32 & 0xFFFFF;
	// li r9,4
	ctx.r9.s64 = 4;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r7,r26
	ctx.r7.u64 = ctx.r26.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// oris r5,r30,8256
	ctx.r5.u64 = ctx.r30.u64 | 541065216;
	// bl 0x827c20f8
	ctx.lr = 0x827D39A4;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// li r9,8
	ctx.r9.s64 = 8;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// oris r5,r30,4112
	ctx.r5.u64 = ctx.r30.u64 | 269484032;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D39CC;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// li r9,23
	ctx.r9.s64 = 23;
	// mr r7,r28
	ctx.r7.u64 = ctx.r28.u64;
	// oris r5,r30,8224
	ctx.r5.u64 = ctx.r30.u64 | 538968064;
	// b 0x827d3d10
	goto loc_827D3D10;
loc_827D39E4:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3a24
	if (cr6.eq) goto loc_827D3A24;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3a24
	if (cr0.eq) goto loc_827D3A24;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3A18:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3a18
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3A18;
loc_827D3A24:
	// li r11,517
	ctx.r11.s64 = 517;
	// li r9,0
	ctx.r9.s64 = 0;
	// b 0x827d33b4
	goto loc_827D33B4;
loc_827D3A30:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// mr r4,r21
	ctx.r4.u64 = ctx.r21.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D3A54;
	sub_827C1CD8(ctx, base);
	// mr. r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r29.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3aac
	if (cr6.eq) goto loc_827D3AAC;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3a84
	if (cr0.eq) goto loc_827D3A84;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3A78:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3a78
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3A78;
loc_827D3A84:
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3aac
	if (cr6.eq) goto loc_827D3AAC;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3aac
	if (cr0.eq) goto loc_827D3AAC;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3AA0:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3aa0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3AA0;
loc_827D3AAC:
	// clrlwi r30,r21,12
	ctx.r30.u64 = ctx.r21.u32 & 0xFFFFF;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// oris r5,r30,4144
	ctx.r5.u64 = ctx.r30.u64 | 271581184;
	// bl 0x827c20f8
	ctx.lr = 0x827D3AD0;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// oris r5,r30,8272
	ctx.r5.u64 = ctx.r30.u64 | 542113792;
	// b 0x827d3d0c
	goto loc_827D3D0C;
loc_827D3AE4:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// rlwinm r4,r21,3,0,28
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 3) & 0xFFFFFFF8;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D3B08;
	sub_827C1CD8(ctx, base);
	// mr. r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// addi r9,r1,160
	ctx.r9.s64 = ctx.r1.s64 + 160;
	// rlwinm r8,r21,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// li r11,8
	ctx.r11.s64 = 8;
loc_827D3B1C:
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
	// stw r7,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r7.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827d3b1c
	if (!cr0.eq) goto loc_827D3B1C;
	// addi r9,r1,160
	ctx.r9.s64 = ctx.r1.s64 + 160;
	// li r8,8
	ctx.r8.s64 = 8;
loc_827D3B3C:
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3b64
	if (cr6.eq) goto loc_827D3B64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3b64
	if (cr0.eq) goto loc_827D3B64;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3B58:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3b58
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3B58;
loc_827D3B64:
	// addic. r8,r8,-1
	xer.ca = ctx.r8.u32 > 0;
	ctx.r8.s64 = ctx.r8.s64 + -1;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827d3b3c
	if (!cr0.eq) goto loc_827D3B3C;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3b98
	if (cr6.eq) goto loc_827D3B98;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3b98
	if (cr0.eq) goto loc_827D3B98;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3B8C:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3b8c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3B8C;
loc_827D3B98:
	// clrlwi r30,r21,12
	ctx.r30.u64 = ctx.r21.u32 & 0xFFFFF;
	// lwz r29,160(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 160);
	// li r9,0
	ctx.r9.s64 = 0;
	// oris r26,r30,8272
	ctx.r26.u64 = ctx.r30.u64 | 542113792;
	// mr r8,r22
	ctx.r8.u64 = ctx.r22.u64;
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// mr r5,r26
	ctx.r5.u64 = ctx.r26.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D3BC4;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// lwz r28,164(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 164);
	// oris r27,r30,4112
	ctx.r27.u64 = ctx.r30.u64 | 269484032;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D3BF4;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// lwz r28,168(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 168);
	// li r9,23
	ctx.r9.s64 = 23;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// oris r5,r30,8240
	ctx.r5.u64 = ctx.r30.u64 | 540016640;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D3C20;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// lwz r29,172(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 172);
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D3C4C;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// lwz r28,176(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 176);
	// mr r9,r21
	ctx.r9.u64 = ctx.r21.u64;
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c4b68
	ctx.lr = 0x827D3C78;
	sub_827C4B68(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// lwz r29,180(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 180);
	// li r9,64
	ctx.r9.s64 = 64;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r28
	ctx.r7.u64 = ctx.r28.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// oris r5,r30,4144
	ctx.r5.u64 = ctx.r30.u64 | 271581184;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D3CA4;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r8,r29
	ctx.r8.u64 = ctx.r29.u64;
	// lwz r29,184(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 184);
	// li r9,0
	ctx.r9.s64 = 0;
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r26
	ctx.r5.u64 = ctx.r26.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D3CD0;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// lwz r29,188(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 188);
	// li r9,4
	ctx.r9.s64 = 4;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// oris r5,r30,4160
	ctx.r5.u64 = ctx.r30.u64 | 272629760;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D3CFC;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r7,r28
	ctx.r7.u64 = ctx.r28.u64;
	// mr r5,r26
	ctx.r5.u64 = ctx.r26.u64;
loc_827D3D0C:
	// li r9,0
	ctx.r9.s64 = 0;
loc_827D3D10:
	// mr r8,r29
	ctx.r8.u64 = ctx.r29.u64;
loc_827D3D14:
	// mr r6,r15
	ctx.r6.u64 = ctx.r15.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D3D24;
	sub_827C20F8(ctx, base);
	// b 0x827d3ffc
	goto loc_827D3FFC;
loc_827D3D28:
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// mr r10,r22
	ctx.r10.u64 = ctx.r22.u64;
	// lwz r9,16(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// stw r26,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r26.u32);
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// mr r5,r15
	ctx.r5.u64 = ctx.r15.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827cff48
	ctx.lr = 0x827D3D58;
	sub_827CFF48(ctx, base);
	// b 0x827d3ffc
	goto loc_827D3FFC;
loc_827D3D5C:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// lwz r11,36(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 36);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq 0x827d47c4
	if (cr0.eq) goto loc_827D47C4;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmpwi cr6,r10,14
	cr6.Compare<i32>(ctx.r10.s32, 14, xer);
	// bne cr6,0x827d3da0
	if (!cr6.eq) goto loc_827D3DA0;
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmpwi cr6,r10,2
	cr6.Compare<i32>(ctx.r10.s32, 2, xer);
	// bne cr6,0x827d47c4
	if (!cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// lwz r11,24(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r4,r11,r14
	ctx.r4.u64 = ctx.r11.u64 + ctx.r14.u64;
	// b 0x827d2ed0
	goto loc_827D2ED0;
loc_827D3DA0:
	// cmpwi cr6,r10,1
	cr6.Compare<i32>(ctx.r10.s32, 1, xer);
	// bne cr6,0x827d47c4
	if (!cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d2d44
	if (cr6.eq) goto loc_827D2D44;
	// mr r10,r15
	ctx.r10.u64 = ctx.r15.u64;
	// mr r11,r21
	ctx.r11.u64 = ctx.r21.u64;
loc_827D3DC4:
	// lwz r8,8(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// lwz r8,24(r8)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + 24);
	// rlwinm r8,r8,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r8,r8,r14
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r14.u32);
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// lwz r9,12(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
	// bne 0x827d3dc4
	if (!cr0.eq) goto loc_827D3DC4;
	// b 0x827d2d44
	goto loc_827D2D44;
loc_827D3DEC:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827d47c4
	if (cr6.eq) goto loc_827D47C4;
	// cmplwi cr6,r15,0
	cr6.Compare<u32>(ctx.r15.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// mulli r4,r21,3
	ctx.r4.s64 = static_cast<i64>(ctx.r21.u64 * static_cast<u64>(3));
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D3E10;
	sub_827C1CD8(ctx, base);
	// mr. r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// addi r9,r1,144
	ctx.r9.s64 = ctx.r1.s64 + 144;
	// rlwinm r24,r21,2,0,29
	ctx.r24.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// li r11,3
	ctx.r11.s64 = 3;
loc_827D3E24:
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// add r10,r24,r10
	ctx.r10.u64 = ctx.r24.u64 + ctx.r10.u64;
	// stw r8,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r8.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827d3e24
	if (!cr0.eq) goto loc_827D3E24;
	// lwz r25,144(r1)
	ctx.r25.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	// li r26,0
	ctx.r26.s64 = 0;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3ec4
	if (cr6.eq) goto loc_827D3EC4;
	// mr r31,r25
	ctx.r31.u64 = ctx.r25.u64;
	// add r29,r24,r22
	ctx.r29.u64 = ctx.r24.u64 + ctx.r22.u64;
	// subf r28,r22,r14
	ctx.r28.u64 = ctx.r14.u64 - ctx.r22.u64;
	// subf r27,r25,r22
	ctx.r27.u64 = ctx.r22.u64 - ctx.r25.u64;
loc_827D3E5C:
	// add r30,r27,r31
	ctx.r30.u64 = ctx.r27.u64 + ctx.r31.u64;
	// addi r5,r1,160
	ctx.r5.s64 = ctx.r1.s64 + 160;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// lwzx r4,r28,r30
	ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32 + ctx.r30.u32);
	// bl 0x827c0440
	ctx.lr = 0x827D3E70;
	sub_827C0440(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// blt 0x827d3ec4
	if (cr0.lt) goto loc_827D3EC4;
	// lfd f13,160(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 160);
	// fcmpu cr6,f13,f31
	ctx.fpscr.DisableFlushMode();
	cr6.Compare(ctx.f13.f64, ctx.f31.f64);
	// bgt cr6,0x827d3ea8
	if (cr6.gt) goto loc_827D3EA8;
	// lfd f0,168(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 168);
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// blt cr6,0x827d3ea8
	if (cr6.lt) goto loc_827D3EA8;
	// fcmpu cr6,f13,f31
	cr6.Compare(ctx.f13.f64, ctx.f31.f64);
	// bne cr6,0x827d3ec4
	if (!cr6.eq) goto loc_827D3EC4;
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// bne cr6,0x827d3ec4
	if (!cr6.eq) goto loc_827D3EC4;
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// b 0x827d3eac
	goto loc_827D3EAC;
loc_827D3EA8:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
loc_827D3EAC:
	// addi r26,r26,1
	ctx.r26.s64 = ctx.r26.s64 + 1;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// cmplw cr6,r26,r21
	cr6.Compare<u32>(ctx.r26.u32, ctx.r21.u32, xer);
	// blt cr6,0x827d3e5c
	if (cr6.lt) goto loc_827D3E5C;
loc_827D3EC4:
	// cmplw cr6,r26,r21
	cr6.Compare<u32>(ctx.r26.u32, ctx.r21.u32, xer);
	// bne cr6,0x827d3f0c
	if (!cr6.eq) goto loc_827D3F0C;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3ef4
	if (cr6.eq) goto loc_827D3EF4;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3ef4
	if (cr0.eq) goto loc_827D3EF4;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3EE8:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3ee8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3EE8;
loc_827D3EF4:
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// li r9,0
	ctx.r9.s64 = 0;
	// rlwimi r5,r20,28,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r20.u32 | (ctx.r20.u64 << 32), 28) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r25
	ctx.r7.u64 = ctx.r25.u64;
	// b 0x827d3d14
	goto loc_827D3D14;
loc_827D3F0C:
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3f34
	if (cr6.eq) goto loc_827D3F34;
	// mr r11,r25
	ctx.r11.u64 = ctx.r25.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3f34
	if (cr0.eq) goto loc_827D3F34;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3F28:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3f28
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3F28;
loc_827D3F34:
	// lwz r29,148(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 148);
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3f60
	if (cr6.eq) goto loc_827D3F60;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3f60
	if (cr0.eq) goto loc_827D3F60;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3F54:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3f54
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3F54;
loc_827D3F60:
	// lwz r30,152(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 152);
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d3f8c
	if (cr6.eq) goto loc_827D3F8C;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r21,0
	cr0.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq 0x827d3f8c
	if (cr0.eq) goto loc_827D3F8C;
	// mtctr r21
	ctr.u64 = ctx.r21.u64;
loc_827D3F80:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d3f80
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D3F80;
loc_827D3F8C:
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
	// mr r7,r14
	ctx.r7.u64 = ctx.r14.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r25
	ctx.r5.u64 = ctx.r25.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c5820
	ctx.lr = 0x827D3FA8;
	sub_827C5820(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// li r9,23
	ctx.r9.s64 = 23;
	// rlwimi r5,r19,21,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r19.u32 | (ctx.r19.u64 << 32), 21) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
	// mr r8,r25
	ctx.r8.u64 = ctx.r25.u64;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D3FD4;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r9,r21
	ctx.r9.u64 = ctx.r21.u64;
	// mr r8,r30
	ctx.r8.u64 = ctx.r30.u64;
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
	// add r6,r24,r22
	ctx.r6.u64 = ctx.r24.u64 + ctx.r22.u64;
	// mr r5,r15
	ctx.r5.u64 = ctx.r15.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c4b68
	ctx.lr = 0x827D3FFC;
	sub_827C4B68(ctx, base);
loc_827D3FFC:
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// bge 0x827d2d44
	if (!cr0.lt) goto loc_827D2D44;
	// b 0x827d47d4
	goto loc_827D47D4;
loc_827D4008:
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// lwz r4,32(r16)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r16.u32 + 32);
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1718
	ctx.lr = 0x827D4018;
	sub_827C1718(ctx, base);
	// mr. r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r5.s32, 0, xer);
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bne 0x827d4040
	if (!cr0.eq) goto loc_827D4040;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lwz r7,56(r16)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r16.u32 + 56);
	// li r5,3510
	ctx.r5.s64 = 3510;
	// addi r6,r11,-30208
	ctx.r6.s64 = ctx.r11.s64 + -30208;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// bl 0x827c1fe0
	ctx.lr = 0x827D403C;
	sub_827C1FE0(ctx, base);
	// b 0x827d47c4
	goto loc_827D47C4;
loc_827D4040:
	// lwz r11,56(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 56);
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// lwz r4,144(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// mr r7,r15
	ctx.r7.u64 = ctx.r15.u64;
	// stw r11,56(r18)
	REX_STORE_U32(ctx.r18.u32 + 56, ctx.r11.u32);
	// lwz r6,36(r16)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r16.u32 + 36);
	// bl 0x827d1b88
	ctx.lr = 0x827D4064;
	sub_827D1B88(ctx, base);
	// lwz r11,56(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 56);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,56(r18)
	REX_STORE_U32(ctx.r18.u32 + 56, ctx.r11.u32);
	// b 0x827d3ffc
	goto loc_827D3FFC;
loc_827D4074:
	// mr r5,r15
	ctx.r5.u64 = ctx.r15.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c91d8
	ctx.lr = 0x827D4084;
	sub_827C91D8(ctx, base);
	// b 0x827d3ffc
	goto loc_827D3FFC;
loc_827D4088:
	// rlwinm r31,r31,1,0,30
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 1) & 0xFFFFFFFE;
loc_827D408C:
	// cmplw cr6,r31,r21
	cr6.Compare<u32>(ctx.r31.u32, ctx.r21.u32, xer);
	// blt cr6,0x827d4088
	if (cr6.lt) goto loc_827D4088;
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// rlwinm r3,r31,3,0,28
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 3) & 0xFFFFFFF8;
	// bl 0x827930e0
	ctx.lr = 0x827D40A0;
	sub_827930E0(ctx, base);
	// mr. r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r30.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// lwz r3,156(r18)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r18.u32 + 156);
	// bl 0x82793178
	ctx.lr = 0x827D40B4;
	sub_82793178(ctx, base);
	// stw r30,156(r18)
	REX_STORE_U32(ctx.r18.u32 + 156, ctx.r30.u32);
	// stw r31,160(r18)
	REX_STORE_U32(ctx.r18.u32 + 160, ctx.r31.u32);
loc_827D40BC:
	// lwz r25,156(r18)
	ctx.r25.u64 = REX_LOAD_U32(ctx.r18.u32 + 156);
	// rlwinm r11,r21,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// lwz r4,16(r16)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r16.u32 + 16);
	// add r17,r11,r25
	ctx.r17.u64 = ctx.r11.u64 + ctx.r25.u64;
	// mr r5,r17
	ctx.r5.u64 = ctx.r17.u64;
	// bl 0x827c2ca8
	ctx.lr = 0x827D40D8;
	sub_827C2CA8(ctx, base);
	// li r27,0
	ctx.r27.s64 = 0;
	// li r24,0
	ctx.r24.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// mr r9,r25
	ctx.r9.u64 = ctx.r25.u64;
	// subf r6,r17,r15
	ctx.r6.u64 = ctx.r15.u64 - ctx.r17.u64;
	// subf r5,r25,r17
	ctx.r5.u64 = ctx.r17.u64 - ctx.r25.u64;
loc_827D40F8:
	// lwz r11,8(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
	// add r7,r5,r9
	ctx.r7.u64 = ctx.r5.u64 + ctx.r9.u64;
	// lwzx r10,r7,r6
	ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r6.u32);
	// lwz r8,8(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmplw cr6,r10,r8
	cr6.Compare<u32>(ctx.r10.u32, ctx.r8.u32, xer);
	// bge cr6,0x827d4120
	if (!cr6.lt) goto loc_827D4120;
	// lwz r8,20(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r8,r10,r8
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r8.u32);
	// b 0x827d4124
	goto loc_827D4124;
loc_827D4120:
	// li r8,0
	ctx.r8.s64 = 0;
loc_827D4124:
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x827d4280
	if (cr6.eq) goto loc_827D4280;
	// lwz r11,116(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 116);
	// lwz r10,4(r8)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x827d418c
	if (cr6.eq) goto loc_827D418C;
	// lwz r3,0(r7)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// clrlwi. r3,r3,31
	ctx.r3.u64 = ctx.r3.u32 & 0x1;
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq 0x827d4160
	if (cr0.eq) goto loc_827D4160;
	// lwz r3,0(r8)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// clrlwi. r3,r3,31
	ctx.r3.u64 = ctx.r3.u32 & 0x1;
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne 0x827d4160
	if (!cr0.eq) goto loc_827D4160;
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// stw r20,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r20.u32);
	// b 0x827d4194
	goto loc_827D4194;
loc_827D4160:
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x827d418c
	if (cr6.eq) goto loc_827D418C;
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// rlwinm. r11,r11,0,30,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x827d418c
	if (cr0.eq) goto loc_827D418C;
	// lwz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// rlwinm. r11,r11,0,30,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x827d418c
	if (!cr0.eq) goto loc_827D418C;
	// addi r24,r24,1
	ctx.r24.s64 = ctx.r24.s64 + 1;
	// li r11,2
	ctx.r11.s64 = 2;
	// b 0x827d4190
	goto loc_827D4190;
loc_827D418C:
	// li r11,0
	ctx.r11.s64 = 0;
loc_827D4190:
	// stw r11,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
loc_827D4194:
	// addi r4,r4,1
	ctx.r4.s64 = ctx.r4.s64 + 1;
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// cmplw cr6,r4,r21
	cr6.Compare<u32>(ctx.r4.u32, ctx.r21.u32, xer);
	// blt cr6,0x827d40f8
	if (cr6.lt) goto loc_827D40F8;
	// cmplwi cr6,r27,0
	cr6.Compare<u32>(ctx.r27.u32, 0, xer);
	// beq cr6,0x827d431c
	if (cr6.eq) goto loc_827D431C;
	// rlwinm r31,r27,2,0,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D41BC;
	sub_827C1CD8(ctx, base);
	// mr. r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x827d4338
	if (cr0.eq) goto loc_827D4338;
	// addi r9,r1,144
	ctx.r9.s64 = ctx.r1.s64 + 144;
	// li r11,4
	ctx.r11.s64 = 4;
loc_827D41CC:
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// add r10,r10,r31
	ctx.r10.u64 = ctx.r10.u64 + ctx.r31.u64;
	// stw r8,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r8.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827d41cc
	if (!cr0.eq) goto loc_827D41CC;
	// lwz r28,148(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 148);
	// cmplwi cr6,r27,0
	cr6.Compare<u32>(ctx.r27.u32, 0, xer);
	// beq cr6,0x827d4210
	if (cr6.eq) goto loc_827D4210;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r27,0
	cr0.Compare<u32>(ctx.r27.u32, 0, xer);
	// beq 0x827d4210
	if (cr0.eq) goto loc_827D4210;
	// mtctr r27
	ctr.u64 = ctx.r27.u64;
loc_827D4204:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d4204
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D4204;
loc_827D4210:
	// lwz r29,152(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 152);
	// cmplwi cr6,r27,0
	cr6.Compare<u32>(ctx.r27.u32, 0, xer);
	// beq cr6,0x827d423c
	if (cr6.eq) goto loc_827D423C;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r27,0
	cr0.Compare<u32>(ctx.r27.u32, 0, xer);
	// beq 0x827d423c
	if (cr0.eq) goto loc_827D423C;
	// mtctr r27
	ctr.u64 = ctx.r27.u64;
loc_827D4230:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d4230
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D4230;
loc_827D423C:
	// lwz r30,156(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 156);
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// lwz r7,144(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	// subf r26,r15,r25
	ctx.r26.u64 = ctx.r25.u64 - ctx.r15.u64;
	// mr r10,r30
	ctx.r10.u64 = ctx.r30.u64;
	// subf r6,r30,r7
	ctx.r6.u64 = ctx.r7.u64 - ctx.r30.u64;
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
loc_827D4258:
	// lwzx r9,r26,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r26.u32 + ctx.r11.u32);
	// cmplwi cr6,r9,1
	cr6.Compare<u32>(ctx.r9.u32, 1, xer);
	// bne cr6,0x827d4298
	if (!cr6.eq) goto loc_827D4298;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stwx r9,r6,r10
	REX_STORE_U32(ctx.r6.u32 + ctx.r10.u32, ctx.r9.u32);
	// lwz r9,28(r16)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r16.u32 + 28);
	// cmpwi cr6,r9,0
	cr6.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq cr6,0x827d428c
	if (cr6.eq) goto loc_827D428C;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// b 0x827d4290
	goto loc_827D4290;
loc_827D4280:
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r6,r11,-31544
	ctx.r6.s64 = ctx.r11.s64 + -31544;
	// b 0x827d47b4
	goto loc_827D47B4;
loc_827D428C:
	// mr r9,r23
	ctx.r9.u64 = ctx.r23.u64;
loc_827D4290:
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
loc_827D4298:
	// addic. r8,r8,-1
	xer.ca = ctx.r8.u32 > 0;
	ctx.r8.s64 = ctx.r8.s64 + -1;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bne 0x827d4258
	if (!cr0.eq) goto loc_827D4258;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c5820
	ctx.lr = 0x827D42BC;
	sub_827C5820(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r9,23
	ctx.r9.s64 = 23;
	// rlwimi r5,r19,21,0,11
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r19.u32 | (ctx.r19.u64 << 32), 21) & 0xFFF00000) | (ctx.r5.u64 & 0xFFFFFFFF000FFFFF);
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D42E8;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d4
	if (cr0.lt) goto loc_827D47D4;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r21
	ctx.r10.u64 = ctx.r21.u64;
loc_827D42F8:
	// lwzx r9,r11,r26
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r26.u32);
	// cmplwi cr6,r9,1
	cr6.Compare<u32>(ctx.r9.u32, 1, xer);
	// bne cr6,0x827d4310
	if (!cr6.eq) goto loc_827D4310;
	// lwz r9,0(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
loc_827D4310:
	// addic. r10,r10,-1
	xer.ca = ctx.r10.u32 > 0;
	ctx.r10.s64 = ctx.r10.s64 + -1;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bne 0x827d42f8
	if (!cr0.eq) goto loc_827D42F8;
loc_827D431C:
	// cmplwi cr6,r24,0
	cr6.Compare<u32>(ctx.r24.u32, 0, xer);
	// beq cr6,0x827d4714
	if (cr6.eq) goto loc_827D4714;
	// mulli r4,r24,11
	ctx.r4.s64 = static_cast<i64>(ctx.r24.u64 * static_cast<u64>(11));
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1cd8
	ctx.lr = 0x827D4330;
	sub_827C1CD8(ctx, base);
	// mr. r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// bne 0x827d435c
	if (!cr0.eq) goto loc_827D435C;
loc_827D4338:
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r6,r11,16416
	ctx.r6.s64 = ctx.r11.s64 + 16416;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1fe0
	ctx.lr = 0x827D4350;
	sub_827C1FE0(ctx, base);
	// lis r31,-32761
	ctx.r31.s64 = -2147024896;
	// ori r31,r31,14
	ctx.r31.u64 = ctx.r31.u64 | 14;
	// b 0x827d47d4
	goto loc_827D47D4;
loc_827D435C:
	// addi r9,r1,160
	ctx.r9.s64 = ctx.r1.s64 + 160;
	// rlwinm r8,r24,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r24.u32 | (ctx.r24.u64 << 32), 2) & 0xFFFFFFFC;
	// li r11,11
	ctx.r11.s64 = 11;
loc_827D4368:
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
	// stw r7,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r7.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827d4368
	if (!cr0.eq) goto loc_827D4368;
	// subf r19,r15,r25
	ctx.r19.u64 = ctx.r25.u64 - ctx.r15.u64;
	// lwz r22,200(r1)
	ctx.r22.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 200);
	// lwz r25,160(r1)
	ctx.r25.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 160);
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r22
	ctx.r10.u64 = ctx.r22.u64;
	// subf r20,r22,r25
	ctx.r20.u64 = ctx.r25.u64 - ctx.r22.u64;
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
loc_827D439C:
	// lwzx r9,r19,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r19.u32 + ctx.r11.u32);
	// cmplwi cr6,r9,2
	cr6.Compare<u32>(ctx.r9.u32, 2, xer);
	// bne cr6,0x827d43d0
	if (!cr6.eq) goto loc_827D43D0;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stwx r9,r20,r10
	REX_STORE_U32(ctx.r20.u32 + ctx.r10.u32, ctx.r9.u32);
	// lwz r9,28(r16)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r16.u32 + 28);
	// cmpwi cr6,r9,0
	cr6.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq cr6,0x827d43c4
	if (cr6.eq) goto loc_827D43C4;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// b 0x827d43c8
	goto loc_827D43C8;
loc_827D43C4:
	// mr r9,r23
	ctx.r9.u64 = ctx.r23.u64;
loc_827D43C8:
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
loc_827D43D0:
	// addic. r8,r8,-1
	xer.ca = ctx.r8.u32 > 0;
	ctx.r8.s64 = ctx.r8.s64 + -1;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bne 0x827d439c
	if (!cr0.eq) goto loc_827D439C;
	// addi r9,r1,164
	ctx.r9.s64 = ctx.r1.s64 + 164;
	// li r8,9
	ctx.r8.s64 = 9;
loc_827D43E4:
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// cmplwi cr6,r24,0
	cr6.Compare<u32>(ctx.r24.u32, 0, xer);
	// beq cr6,0x827d440c
	if (cr6.eq) goto loc_827D440C;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// cmplwi r24,0
	cr0.Compare<u32>(ctx.r24.u32, 0, xer);
	// beq 0x827d440c
	if (cr0.eq) goto loc_827D440C;
	// mtctr r24
	ctr.u64 = ctx.r24.u64;
loc_827D4400:
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827d4400
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827D4400;
loc_827D440C:
	// addic. r8,r8,-1
	xer.ca = ctx.r8.u32 > 0;
	ctx.r8.s64 = ctx.r8.s64 + -1;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x827d43e4
	if (!cr0.eq) goto loc_827D43E4;
	// lwz r28,164(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 164);
	// clrlwi r30,r24,12
	ctx.r30.u64 = ctx.r24.u32 & 0xFFFFF;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r25
	ctx.r7.u64 = ctx.r25.u64;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// oris r5,r30,4128
	ctx.r5.u64 = ctx.r30.u64 | 270532608;
	// bl 0x827c20f8
	ctx.lr = 0x827D4440;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d0
	if (cr0.lt) goto loc_827D47D0;
	// lwz r26,168(r1)
	ctx.r26.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 168);
	// li r9,20
	ctx.r9.s64 = 20;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r28
	ctx.r7.u64 = ctx.r28.u64;
	// mr r6,r26
	ctx.r6.u64 = ctx.r26.u64;
	// oris r5,r30,4160
	ctx.r5.u64 = ctx.r30.u64 | 272629760;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D446C;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d0
	if (cr0.lt) goto loc_827D47D0;
	// lwz r29,172(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 172);
	// oris r27,r30,4112
	ctx.r27.u64 = ctx.r30.u64 | 269484032;
	// li r9,24
	ctx.r9.s64 = 24;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r26
	ctx.r7.u64 = ctx.r26.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D449C;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d0
	if (cr0.lt) goto loc_827D47D0;
	// lwz r23,176(r1)
	ctx.r23.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 176);
	// oris r24,r30,8256
	ctx.r24.u64 = ctx.r30.u64 | 541065216;
	// li r9,2
	ctx.r9.s64 = 2;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// mr r6,r23
	ctx.r6.u64 = ctx.r23.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// mr r5,r24
	ctx.r5.u64 = ctx.r24.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D44CC;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d0
	if (cr0.lt) goto loc_827D47D0;
	// lwz r28,180(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 180);
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r25
	ctx.r7.u64 = ctx.r25.u64;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D44F8;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d0
	if (cr0.lt) goto loc_827D47D0;
	// mr r7,r25
	ctx.r7.u64 = ctx.r25.u64;
	// lwz r25,184(r1)
	ctx.r25.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 184);
	// oris r29,r30,8224
	ctx.r29.u64 = ctx.r30.u64 | 538968064;
	// li r9,23
	ctx.r9.s64 = 23;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// mr r6,r25
	ctx.r6.u64 = ctx.r25.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D4528;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d0
	if (cr0.lt) goto loc_827D47D0;
	// lwz r28,188(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 188);
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r7,r26
	ctx.r7.u64 = ctx.r26.u64;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D4554;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d0
	if (cr0.lt) goto loc_827D47D0;
	// mr r7,r28
	ctx.r7.u64 = ctx.r28.u64;
	// lwz r28,192(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 192);
	// li r9,23
	ctx.r9.s64 = 23;
	// mr r8,r26
	ctx.r8.u64 = ctx.r26.u64;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D4580;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d0
	if (cr0.lt) goto loc_827D47D0;
	// lwz r29,196(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 196);
	// li r9,23
	ctx.r9.s64 = 23;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// mr r7,r25
	ctx.r7.u64 = ctx.r25.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// oris r5,r30,8272
	ctx.r5.u64 = ctx.r30.u64 | 542113792;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D45AC;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d0
	if (cr0.lt) goto loc_827D47D0;
	// li r9,2
	ctx.r9.s64 = 2;
	// mr r8,r29
	ctx.r8.u64 = ctx.r29.u64;
	// mr r7,r23
	ctx.r7.u64 = ctx.r23.u64;
	// mr r6,r22
	ctx.r6.u64 = ctx.r22.u64;
	// mr r5,r24
	ctx.r5.u64 = ctx.r24.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c20f8
	ctx.lr = 0x827D45D4;
	sub_827C20F8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827d47d0
	if (cr0.lt) goto loc_827D47D0;
	// mr r28,r15
	ctx.r28.u64 = ctx.r15.u64;
	// mr r29,r22
	ctx.r29.u64 = ctx.r22.u64;
	// mr r27,r21
	ctx.r27.u64 = ctx.r21.u64;
loc_827D45E8:
	// lwzx r11,r19,r28
	ctx.r11.u64 = REX_LOAD_U32(ctx.r19.u32 + ctx.r28.u32);
	// cmplwi cr6,r11,2
	cr6.Compare<u32>(ctx.r11.u32, 2, xer);
	// bne cr6,0x827d4704
	if (!cr6.eq) goto loc_827D4704;
	// lwz r11,8(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
	// lwzx r10,r29,r20
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r20.u32);
	// lwz r9,0(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r11,20(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// lwzx r31,r10,r11
	ctx.r31.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// lwzx r30,r9,r11
	ctx.r30.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rlwinm. r10,r11,0,24,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x827d4630
	if (cr0.eq) goto loc_827D4630;
	// ori r11,r11,256
	ctx.r11.u64 = ctx.r11.u64 | 256;
	// lfd f0,32(r31)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r31.u32 + 32);
	// stfd f0,40(r31)
	REX_STORE_U64(ctx.r31.u32 + 40, ctx.f0.u64);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
loc_827D4630:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rlwinm. r11,r11,0,23,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x100;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x827d46f8
	if (cr0.eq) goto loc_827D46F8;
	// lfd f1,32(r31)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r31.u32 + 32);
	// bl 0x82a049d8
	ctx.lr = 0x827D4644;
	sub_82A049D8(ctx, base);
	// lfd f0,32(r31)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r31.u32 + 32);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq 0x827d4680
	if (cr0.eq) goto loc_827D4680;
	// fcmpu cr6,f0,f31
	ctx.fpscr.DisableFlushMode();
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// blt cr6,0x827d4670
	if (cr6.lt) goto loc_827D4670;
	// bso cr6,0x827d4670
	if (cr6.so) goto loc_827D4670;
	// lfd f13,184(r18)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r18.u32 + 184);
	// fadd f1,f13,f0
	ctx.f1.f64 = ctx.f13.f64 + ctx.f0.f64;
	// bl 0x82a00970
	ctx.lr = 0x827D4668;
	sub_82A00970(ctx, base);
	// stfd f1,32(r30)
	REX_STORE_U64(ctx.r30.u32 + 32, ctx.f1.u64);
	// b 0x827d4684
	goto loc_827D4684;
loc_827D4670:
	// lfd f13,184(r18)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r18.u32 + 184);
	// fsub f1,f13,f0
	ctx.f1.f64 = ctx.f13.f64 - ctx.f0.f64;
	// bl 0x82a00970
	ctx.lr = 0x827D467C;
	sub_82A00970(ctx, base);
	// fneg f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = ctx.f1.u64 ^ 0x8000000000000000;
loc_827D4680:
	// stfd f0,32(r30)
	REX_STORE_U64(ctx.r30.u32 + 32, ctx.f0.u64);
loc_827D4684:
	// lfd f1,40(r31)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r31.u32 + 40);
	// bl 0x82a049d8
	ctx.lr = 0x827D468C;
	sub_82A049D8(ctx, base);
	// lfd f0,40(r31)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r31.u32 + 40);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq 0x827d46c8
	if (cr0.eq) goto loc_827D46C8;
	// fcmpu cr6,f0,f31
	ctx.fpscr.DisableFlushMode();
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// blt cr6,0x827d46b8
	if (cr6.lt) goto loc_827D46B8;
	// bso cr6,0x827d46b8
	if (cr6.so) goto loc_827D46B8;
	// lfd f13,184(r18)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r18.u32 + 184);
	// fadd f1,f13,f0
	ctx.f1.f64 = ctx.f13.f64 + ctx.f0.f64;
	// bl 0x82a00970
	ctx.lr = 0x827D46B0;
	sub_82A00970(ctx, base);
	// stfd f1,40(r30)
	REX_STORE_U64(ctx.r30.u32 + 40, ctx.f1.u64);
	// b 0x827d46cc
	goto loc_827D46CC;
loc_827D46B8:
	// lfd f13,184(r18)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r18.u32 + 184);
	// fsub f1,f13,f0
	ctx.f1.f64 = ctx.f13.f64 - ctx.f0.f64;
	// bl 0x82a00970
	ctx.lr = 0x827D46C4;
	sub_82A00970(ctx, base);
	// fneg f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = ctx.f1.u64 ^ 0x8000000000000000;
loc_827D46C8:
	// stfd f0,40(r30)
	REX_STORE_U64(ctx.r30.u32 + 40, ctx.f0.u64);
loc_827D46CC:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lfd f0,32(r30)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r30.u32 + 32);
	// lfd f13,40(r30)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r30.u32 + 40);
	// ori r11,r11,256
	ctx.r11.u64 = ctx.r11.u64 | 256;
	// fcmpu cr6,f0,f13
	ctx.fpscr.DisableFlushMode();
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// bne cr6,0x827d46f0
	if (!cr6.eq) goto loc_827D46F0;
	// ori r11,r11,128
	ctx.r11.u64 = ctx.r11.u64 | 128;
	// b 0x827d46f4
	goto loc_827D46F4;
loc_827D46F0:
	// rlwinm r11,r11,0,25,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFFF7F;
loc_827D46F4:
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
loc_827D46F8:
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// stw r11,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r11.u32);
loc_827D4704:
	// addic. r27,r27,-1
	xer.ca = ctx.r27.u32 > 0;
	ctx.r27.s64 = ctx.r27.s64 + -1;
	cr0.Compare<i32>(ctx.r27.s32, 0, xer);
	// addi r28,r28,4
	ctx.r28.s64 = ctx.r28.s64 + 4;
	// bne 0x827d45e8
	if (!cr0.eq) goto loc_827D45E8;
	// lwz r22,128(r1)
	ctx.r22.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
loc_827D4714:
	// cmplwi cr6,r21,0
	cr6.Compare<u32>(ctx.r21.u32, 0, xer);
	// beq cr6,0x827d47a4
	if (cr6.eq) goto loc_827D47A4;
	// mr r9,r17
	ctx.r9.u64 = ctx.r17.u64;
	// subf r6,r17,r15
	ctx.r6.u64 = ctx.r15.u64 - ctx.r17.u64;
	// mr r7,r21
	ctx.r7.u64 = ctx.r21.u64;
loc_827D4728:
	// lwz r11,8(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 8);
	// lwzx r10,r6,r9
	ctx.r10.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r9.u32);
	// lwz r8,0(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r5,r8,0,7,3
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0xFFFFFFFFF1FFFFFF;
	// lwz r11,20(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// lwzx r8,r10,r11
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// lwz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// or r10,r5,r11
	ctx.r10.u64 = ctx.r5.u64 | ctx.r11.u64;
	// stw r10,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r10.u32);
	// rlwinm. r11,r10,0,4,6
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xE000000;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// lwz r10,0(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// rlwinm r10,r10,0,4,6
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xE000000;
	// bne 0x827d4764
	if (!cr0.eq) goto loc_827D4764;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_827D4764:
	// lwz r5,92(r8)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r8.u32 + 92);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// bne cr6,0x827d477c
	if (!cr6.eq) goto loc_827D477C;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// blt cr6,0x827d4788
	if (cr6.lt) goto loc_827D4788;
	// b 0x827d4784
	goto loc_827D4784;
loc_827D477C:
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bgt cr6,0x827d4788
	if (cr6.gt) goto loc_827D4788;
loc_827D4784:
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_827D4788:
	// lwz r10,0(r8)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// addic. r7,r7,-1
	xer.ca = ctx.r7.u32 > 0;
	ctx.r7.s64 = ctx.r7.s64 + -1;
	cr0.Compare<i32>(ctx.r7.s32, 0, xer);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// rlwinm r10,r10,0,7,3
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFFF1FFFFFF;
	// or r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 | ctx.r11.u64;
	// stw r11,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r11.u32);
	// bne 0x827d4728
	if (!cr0.eq) goto loc_827D4728;
loc_827D47A4:
	// li r31,0
	ctx.r31.s64 = 0;
	// b 0x827d47d4
	goto loc_827D47D4;
loc_827D47AC:
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r6,r11,-30248
	ctx.r6.s64 = ctx.r11.s64 + -30248;
loc_827D47B4:
	// li r4,0
	ctx.r4.s64 = 0;
loc_827D47B8:
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x827c1fe0
	ctx.lr = 0x827D47C4;
	sub_827C1FE0(ctx, base);
loc_827D47C4:
	// lis r31,-32768
	ctx.r31.s64 = -2147483648;
	// ori r31,r31,16389
	ctx.r31.u64 = ctx.r31.u64 | 16389;
	// b 0x827d47d4
	goto loc_827D47D4;
loc_827D47D0:
	// lwz r22,128(r1)
	ctx.r22.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
loc_827D47D4:
	// cmplwi cr6,r22,0
	cr6.Compare<u32>(ctx.r22.u32, 0, xer);
	// beq cr6,0x827d480c
	if (cr6.eq) goto loc_827D480C;
	// addi r3,r22,-8
	ctx.r3.s64 = ctx.r22.s64 + -8;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// stw r11,140(r18)
	REX_STORE_U32(ctx.r18.u32 + 140, ctx.r11.u32);
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// cmpwi r11,0
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// ble 0x827d47fc
	if (!cr0.gt) goto loc_827D47FC;
	// stw r11,144(r18)
	REX_STORE_U32(ctx.r18.u32 + 144, ctx.r11.u32);
	// b 0x827d480c
	goto loc_827D480C;
loc_827D47FC:
	// neg r11,r11
	ctx.r11.s64 = static_cast<i64>(-ctx.r11.u64);
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// stw r11,144(r18)
	REX_STORE_U32(ctx.r18.u32 + 144, ctx.r11.u32);
	// bl 0x82793178
	ctx.lr = 0x827D480C;
	sub_82793178(ctx, base);
loc_827D480C:
	// cmplwi cr6,r14,0
	cr6.Compare<u32>(ctx.r14.u32, 0, xer);
	// beq cr6,0x827d4844
	if (cr6.eq) goto loc_827D4844;
	// addi r3,r14,-8
	ctx.r3.s64 = ctx.r14.s64 + -8;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// stw r11,140(r18)
	REX_STORE_U32(ctx.r18.u32 + 140, ctx.r11.u32);
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// cmpwi r11,0
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// ble 0x827d4834
	if (!cr0.gt) goto loc_827D4834;
	// stw r11,144(r18)
	REX_STORE_U32(ctx.r18.u32 + 144, ctx.r11.u32);
	// b 0x827d4844
	goto loc_827D4844;
loc_827D4834:
	// neg r11,r11
	ctx.r11.s64 = static_cast<i64>(-ctx.r11.u64);
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// stw r11,144(r18)
	REX_STORE_U32(ctx.r18.u32 + 144, ctx.r11.u32);
	// bl 0x82793178
	ctx.lr = 0x827D4844;
	sub_82793178(ctx, base);
loc_827D4844:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// b 0x827d4854
	goto loc_827D4854;
loc_827D484C:
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// ori r3,r3,16389
	ctx.r3.u64 = ctx.r3.u64 | 16389;
loc_827D4854:
	// addi r1,r1,368
	ctx.r1.s64 = ctx.r1.s64 + 368;
	// lfd f31,-160(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -160);
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82901AF8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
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
	// bl 0x828fe9b8
	ctx.lr = 0x82901B18;
	sub_828FE9B8(ctx, base);
	// li r11,60
	ctx.r11.s64 = 60;
	// clrlwi r10,r3,16
	ctx.r10.u64 = ctx.r3.u32 & 0xFFFF;
	// li r7,1
	ctx.r7.s64 = 1;
	// sth r11,2(r30)
	REX_STORE_U16(ctx.r30.u32 + 2, ctx.r11.u16);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// rlwinm r11,r11,0,16,2
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFE000FFFF;
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// addi r11,r30,4
	ctx.r11.s64 = ctx.r30.s64 + 4;
	// sth r10,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r10.u16);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwimi r9,r7,18,8,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 18) & 0xFF0000) | (ctx.r9.u64 & 0xFFFFFFFFFF00FFFF);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// sth r9,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r9.u16);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r8,16(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// rlwimi r8,r9,0,16,9
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFFC0FFFF) | (ctx.r8.u64 & 0x3F0000);
	// rotlwi r9,r8,0
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r8.u32, 0);
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// lwz r8,16(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// rlwimi r8,r9,0,9,7
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFF7FFFFF) | (ctx.r8.u64 & 0x800000);
	// oris r9,r8,64
	ctx.r9.u64 = ctx.r8.u64 | 4194304;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r9,28(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwimi r8,r9,20,29,31
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 20) & 0x7) | (ctx.r8.u64 & 0xFFFFFFFFFFFFFFF8);
	// rotlwi r9,r8,0
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r8.u32, 0);
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// lwz r8,28(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// rlwimi r9,r8,24,25,27
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 24) & 0x70) | (ctx.r9.u64 & 0xFFFFFFFFFFFFFF8F);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// rotlwi r9,r9,0
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// lwz r8,28(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// rlwimi r9,r8,28,21,23
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 28) & 0x700) | (ctx.r9.u64 & 0xFFFFFFFFFFFFF8FF);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// rotlwi r9,r9,0
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// lwz r8,28(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// rlwimi r8,r9,0,20,16
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFFFF8FFF) | (ctx.r8.u64 & 0x7000);
	// rotlwi r9,r8,0
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r8.u32, 0);
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// lwz r8,28(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// rlwimi r9,r8,20,28,28
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 20) & 0x8) | (ctx.r9.u64 & 0xFFFFFFFFFFFFFFF7);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// rotlwi r9,r9,0
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// lwz r8,28(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// rlwimi r9,r8,24,24,24
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 24) & 0x80) | (ctx.r9.u64 & 0xFFFFFFFFFFFFFF7F);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// rotlwi r9,r9,0
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// lwz r8,28(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// rlwimi r9,r8,28,20,20
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 28) & 0x800) | (ctx.r9.u64 & 0xFFFFFFFFFFFFF7FF);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// rotlwi r9,r9,0
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// lwz r8,28(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// rlwimi r9,r8,0,16,16
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0x8000) | (ctx.r9.u64 & 0xFFFFFFFFFFFF7FFF);
	// oris r9,r9,16
	ctx.r9.u64 = ctx.r9.u64 | 1048576;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// rlwinm. r9,r9,0,8,8
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x800000;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq 0x82901c1c
	if (cr0.eq) goto loc_82901C1C;
	// lwz r9,40(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
loc_82901C1C:
	// li r9,48
	ctx.r9.s64 = 48;
	// li r8,0
	ctx.r8.s64 = 0;
	// sth r9,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r9.u16);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r9,r9,0,16,2
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFE000FFFF;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// sth r9,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r9.u16);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r6,4(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwimi r9,r6,0,10,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 0) & 0x3F0000) | (ctx.r9.u64 & 0xFFFFFFFFFFC0FFFF);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// rotlwi r9,r9,0
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// lwz r6,4(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwimi r9,r6,0,8,8
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 0) & 0x800000) | (ctx.r9.u64 & 0xFFFFFFFFFF7FFFFF);
	// oris r9,r9,64
	ctx.r9.u64 = ctx.r9.u64 | 4194304;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// lwz r9,8(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// clrlwi r9,r9,30
	ctx.r9.u64 = ctx.r9.u32 & 0x3;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwinm. r9,r9,0,8,8
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x800000;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq 0x82901c94
	if (cr0.eq) goto loc_82901C94;
	// lwz r9,12(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
loc_82901C94:
	// sth r10,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r10.u16);
	// li r9,17
	ctx.r9.s64 = 17;
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// li r12,-17477
	ctx.r12.s64 = -17477;
	// li r6,65
	ctx.r6.s64 = 65;
	// rlwimi r5,r9,18,8,15
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 18) & 0xFF0000) | (ctx.r5.u64 & 0xFFFFFFFFFF00FFFF);
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// and r5,r5,r12
	ctx.r5.u64 = ctx.r5.u64 & ctx.r12.u64;
	// ori r5,r5,13107
	ctx.r5.u64 = ctx.r5.u64 | 13107;
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// sth r6,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r6.u16);
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r5,r5,0,16,2
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0xFFFFFFFFE000FFFF;
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r5,4(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// sth r5,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r5.u16);
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwimi r5,r4,0,10,15
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x3F0000) | (ctx.r5.u64 & 0xFFFFFFFFFFC0FFFF);
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// rotlwi r5,r5,0
	ctx.r5.u64 = __builtin_rotateleft32(ctx.r5.u32, 0);
	// lwz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwimi r5,r4,0,8,8
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x800000) | (ctx.r5.u64 & 0xFFFFFFFFFF7FFFFF);
	// oris r5,r5,64
	ctx.r5.u64 = ctx.r5.u64 | 4194304;
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// lwz r5,8(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm r5,r5,0,26,27
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0x30;
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r5,4(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwinm. r5,r5,0,8,8
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0x800000;
	cr0.Compare<i32>(ctx.r5.s32, 0, xer);
	// beq 0x82901d38
	if (cr0.eq) goto loc_82901D38;
	// lwz r5,12(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
loc_82901D38:
	// sth r10,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r10.u16);
	// li r12,-17477
	ctx.r12.s64 = -17477;
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// li r5,49
	ctx.r5.s64 = 49;
	// li r3,45
	ctx.r3.s64 = 45;
	// rlwimi r4,r9,18,8,15
	ctx.r4.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 18) & 0xFF0000) | (ctx.r4.u64 & 0xFFFFFFFFFF00FFFF);
	// stw r4,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r4.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// and r4,r4,r12
	ctx.r4.u64 = ctx.r4.u64 & ctx.r12.u64;
	// ori r4,r4,13107
	ctx.r4.u64 = ctx.r4.u64 | 13107;
	// stw r4,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r4.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// sth r10,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r10.u16);
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwimi r4,r9,18,8,15
	ctx.r4.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 18) & 0xFF0000) | (ctx.r4.u64 & 0xFFFFFFFFFF00FFFF);
	// stw r4,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r4.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// and r4,r4,r12
	ctx.r4.u64 = ctx.r4.u64 & ctx.r12.u64;
	// ori r4,r4,13107
	ctx.r4.u64 = ctx.r4.u64 | 13107;
	// stw r4,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r4.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// sth r5,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r5.u16);
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r5,r5,0,16,2
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0xFFFFFFFFE000FFFF;
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// sth r10,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r10.u16);
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwimi r5,r7,18,8,15
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 18) & 0xFF0000) | (ctx.r5.u64 & 0xFFFFFFFFFF00FFFF);
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// sth r10,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r10.u16);
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwimi r5,r7,18,8,15
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 18) & 0xFF0000) | (ctx.r5.u64 & 0xFFFFFFFFFF00FFFF);
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// sth r3,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r3.u16);
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r5,r5,0,16,2
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0xFFFFFFFFE000FFFF;
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r5,4(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// sth r5,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r5.u16);
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwimi r5,r4,0,10,15
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x3F0000) | (ctx.r5.u64 & 0xFFFFFFFFFFC0FFFF);
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// rotlwi r5,r5,0
	ctx.r5.u64 = __builtin_rotateleft32(ctx.r5.u32, 0);
	// lwz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwimi r5,r4,0,8,8
	ctx.r5.u64 = (__builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x800000) | (ctx.r5.u64 & 0xFFFFFFFFFF7FFFFF);
	// oris r5,r5,64
	ctx.r5.u64 = ctx.r5.u64 | 4194304;
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// lwz r5,8(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm r5,r5,0,28,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0xC;
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r5,4(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwinm. r5,r5,0,8,8
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0x800000;
	cr0.Compare<i32>(ctx.r5.s32, 0, xer);
	// beq 0x82901e40
	if (cr0.eq) goto loc_82901E40;
	// lwz r5,12(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// stw r5,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r5.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
loc_82901E40:
	// sth r10,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r10.u16);
	// li r12,-17477
	ctx.r12.s64 = -17477;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwimi r10,r9,18,8,15
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 18) & 0xFF0000) | (ctx.r10.u64 & 0xFFFFFFFFFF00FFFF);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// and r10,r10,r12
	ctx.r10.u64 = ctx.r10.u64 & ctx.r12.u64;
	// ori r10,r10,13107
	ctx.r10.u64 = ctx.r10.u64 | 13107;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// sth r6,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r6.u16);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r10,r10,0,16,2
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFFE000FFFF;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// sth r10,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r10.u16);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwimi r10,r9,0,10,15
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x3F0000) | (ctx.r10.u64 & 0xFFFFFFFFFFC0FFFF);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// rotlwi r10,r10,0
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r10.u32, 0);
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwimi r10,r9,0,8,8
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x800000) | (ctx.r10.u64 & 0xFFFFFFFFFF7FFFFF);
	// oris r10,r10,64
	ctx.r10.u64 = ctx.r10.u64 | 4194304;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// lwz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm r10,r10,0,24,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xC0;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwinm. r10,r10,0,8,8
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x800000;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x82901edc
	if (cr0.eq) goto loc_82901EDC;
	// lwz r10,12(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
loc_82901EDC:
	// sth r8,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r8.u16);
	// li r12,-26215
	ctx.r12.s64 = -26215;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwimi r10,r6,16,8,15
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 16) & 0xFF0000) | (ctx.r10.u64 & 0xFFFFFFFFFF00FFFF);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stb r7,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r7.u8);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// and r10,r10,r12
	ctx.r10.u64 = ctx.r10.u64 & ctx.r12.u64;
	// ori r10,r10,4369
	ctx.r10.u64 = ctx.r10.u64 | 4369;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// sth r8,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r8.u16);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwimi r10,r6,16,8,15
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 16) & 0xFF0000) | (ctx.r10.u64 & 0xFFFFFFFFFF00FFFF);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stb r7,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r7.u8);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// addi r3,r11,4
	ctx.r3.s64 = ctx.r11.s64 + 4;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// and r10,r10,r12
	ctx.r10.u64 = ctx.r10.u64 & ctx.r12.u64;
	// ori r10,r10,4369
	ctx.r10.u64 = ctx.r10.u64 | 4369;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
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

DEFINE_REX_FUNC(sub_8292D2C8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8292D2D0;
	__savegprlr_28(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// mr r31,r6
	ctx.r31.u64 = ctx.r6.u64;
	// mr r29,r7
	ctx.r29.u64 = ctx.r7.u64;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// bne cr6,0x8292d30c
	if (!cr6.eq) goto loc_8292D30C;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,3411
	ctx.r7.s64 = 3411;
	// addi r6,r11,-11704
	ctx.r6.s64 = ctx.r11.s64 + -11704;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r5,r11,21136
	ctx.r5.s64 = ctx.r11.s64 + 21136;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r4,r11,20808
	ctx.r4.s64 = ctx.r11.s64 + 20808;
	// bl 0x82892670
	ctx.lr = 0x8292D30C;
	sub_82892670(ctx, base);
loc_8292D30C:
	// li r4,129
	ctx.r4.s64 = 129;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x828fe088
	ctx.lr = 0x8292D318;
	sub_828FE088(ctx, base);
	// stfs f1,0(r28)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r28.u32 + 0, temp.u32);
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x8292d35c
	if (cr6.eq) goto loc_8292D35C;
	// cmplwi cr6,r29,0
	cr6.Compare<u32>(ctx.r29.u32, 0, xer);
	// beq cr6,0x8292d35c
	if (cr6.eq) goto loc_8292D35C;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x82929f00
	ctx.lr = 0x8292D334;
	sub_82929F00(ctx, base);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,-11384
	ctx.r4.s64 = ctx.r11.s64 + -11384;
	// lis r11,-32072
	ctx.r11.s64 = -2101870592;
	// li r6,104
	ctx.r6.s64 = 104;
	// addi r11,r11,24440
	ctx.r11.s64 = ctx.r11.s64 + 24440;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r5,416(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 416);
	// mtctr r31
	ctr.u64 = ctx.r31.u64;
	// bctrl 
	ctx.lr = 0x8292D35C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_8292D35C:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8292FE48) {
	REX_FUNC_PROLOGUE();
	// lbz r3,2072(r3)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r3.u32 + 2072);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829300D8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x829300E0;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// li r31,0
	ctx.r31.s64 = 0;
	// lwz r3,2068(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 2068);
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq 0x82930154
	if (cr0.eq) goto loc_82930154;
	// li r30,0
	ctx.r30.s64 = 0;
loc_82930104:
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// cmplw cr6,r31,r11
	cr6.Compare<u32>(ctx.r31.u32, ctx.r11.u32, xer);
	// bge cr6,0x8293011c
	if (!cr6.lt) goto loc_8293011C;
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// add r3,r11,r30
	ctx.r3.u64 = ctx.r11.u64 + ctx.r30.u64;
	// b 0x82930124
	goto loc_82930124;
loc_8293011C:
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x8294fdd8
	ctx.lr = 0x82930124;
	sub_8294FDD8(ctx, base);
loc_82930124:
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// cmplw cr6,r11,r28
	cr6.Compare<u32>(ctx.r11.u32, ctx.r28.u32, xer);
	// bne cr6,0x8293013c
	if (!cr6.eq) goto loc_8293013C;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r3,2068(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 2068);
	// bl 0x8294fd10
	ctx.lr = 0x8293013C;
	sub_8294FD10(ctx, base);
loc_8293013C:
	// lwz r3,2068(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 2068);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// cmplw cr6,r31,r11
	cr6.Compare<u32>(ctx.r31.u32, ctx.r11.u32, xer);
	// blt cr6,0x82930104
	if (cr6.lt) goto loc_82930104;
loc_82930154:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829386D0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x829386D8;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// li r5,12
	ctx.r5.s64 = 12;
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r31,12(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// mr r27,r7
	ctx.r27.u64 = ctx.r7.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828925d8
	ctx.lr = 0x82938700;
	sub_828925D8(ctx, base);
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,13
	ctx.r4.s64 = 13;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828925d8
	ctx.lr = 0x82938714;
	sub_828925D8(ctx, base);
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// li r5,12
	ctx.r5.s64 = 12;
	// li r4,17
	ctx.r4.s64 = 17;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828925d8
	ctx.lr = 0x82938728;
	sub_828925D8(ctx, base);
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// li r5,6
	ctx.r5.s64 = 6;
	// li r4,29
	ctx.r4.s64 = 29;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828925d8
	ctx.lr = 0x8293873C;
	sub_828925D8(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,9
	ctx.r5.s64 = 9;
	// li r4,35
	ctx.r4.s64 = 35;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828925d8
	ctx.lr = 0x82938750;
	sub_828925D8(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,44
	ctx.r4.s64 = 44;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828925d8
	ctx.lr = 0x82938764;
	sub_828925D8(ctx, base);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r5,4
	ctx.r5.s64 = 4;
	// addi r11,r11,9880
	ctx.r11.s64 = ctx.r11.s64 + 9880;
	// li r4,45
	ctx.r4.s64 = 45;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r6,24(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// bl 0x828925d8
	ctx.lr = 0x82938780;
	sub_828925D8(ctx, base);
	// lwz r11,12(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// lwz r10,56(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 56);
	// addi r9,r11,6
	ctx.r9.s64 = ctx.r11.s64 + 6;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// stw r11,108(r30)
	REX_STORE_U32(ctx.r30.u32 + 108, ctx.r11.u32);
	// stw r9,12(r30)
	REX_STORE_U32(ctx.r30.u32 + 12, ctx.r9.u32);
	// stw r10,56(r30)
	REX_STORE_U32(ctx.r30.u32 + 56, ctx.r10.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8293ED98) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lwz r11,928(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 928);
	// lwz r10,928(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 928);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x8293ee1c
	if (!cr6.eq) goto loc_8293EE1C;
	// lwz r11,900(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 900);
	// lwz r10,900(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 900);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x8293ee1c
	if (!cr6.eq) goto loc_8293EE1C;
	// lwz r11,932(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 932);
	// lwz r10,932(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 932);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x8293ee1c
	if (!cr6.eq) goto loc_8293EE1C;
	// lwz r11,908(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 908);
	// lwz r10,908(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 908);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x8293ee1c
	if (!cr6.eq) goto loc_8293EE1C;
	// lwz r11,936(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 936);
	// lwz r10,936(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 936);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x8293ee1c
	if (!cr6.eq) goto loc_8293EE1C;
	// lwz r11,916(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 916);
	// lwz r10,916(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 916);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x8293ee1c
	if (!cr6.eq) goto loc_8293EE1C;
	// lwz r11,940(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 940);
	// lwz r10,940(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 940);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x8293ee1c
	if (!cr6.eq) goto loc_8293EE1C;
	// lwz r11,924(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 924);
	// li r3,0
	ctx.r3.s64 = 0;
	// lwz r10,924(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 924);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beqlr cr6
	if (cr6.eq) return;
loc_8293EE1C:
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82946718) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_TAIL_INDIRECT_FUNC(ctr.u32);
}

DEFINE_REX_FUNC(sub_829468D8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x829468E0;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// addi r30,r3,8
	ctx.r30.s64 = ctx.r3.s64 + 8;
	// li r31,2
	ctx.r31.s64 = 2;
loc_829468F0:
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82946908;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addic. r31,r31,-1
	xer.ca = ctx.r31.u32 > 0;
	ctx.r31.s64 = ctx.r31.s64 + -1;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// bne 0x829468f0
	if (!cr0.eq) goto loc_829468F0;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8294B200) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x8294B208;
	__savegprlr_24(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lwz r10,2148(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 2148);
	// lwz r11,2152(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 2152);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// lwz r9,12(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,2148(r29)
	REX_STORE_U32(ctx.r29.u32 + 2148, ctx.r10.u32);
	// stw r11,2152(r29)
	REX_STORE_U32(ctx.r29.u32 + 2152, ctx.r11.u32);
	// lwz r4,432(r9)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r9.u32 + 432);
	// bl 0x8292fda8
	ctx.lr = 0x8294B238;
	sub_8292FDA8(ctx, base);
	// lwz r30,136(r29)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r29.u32 + 136);
	// b 0x8294b2c4
	goto loc_8294B2C4;
loc_8294B240:
	// lwz r31,28(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
	// b 0x8294b2b4
	goto loc_8294B2B4;
loc_8294B248:
	// lwz r11,228(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 228);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x8294b2b0
	if (cr0.eq) goto loc_8294B2B0;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,36(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8294B268;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x8294b28c
	if (!cr0.eq) goto loc_8294B28C;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,40(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 40);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8294B284;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x8294b2b0
	if (cr0.eq) goto loc_8294B2B0;
loc_8294B28C:
	// lwz r11,2148(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 2148);
	// lwz r10,956(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 956);
	// stw r11,892(r31)
	REX_STORE_U32(ctx.r31.u32 + 892, ctx.r11.u32);
	// lwz r11,2152(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 2152);
	// cmpw cr6,r10,r11
	cr6.Compare<i32>(ctx.r10.s32, ctx.r11.s32, xer);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// ble cr6,0x8294b2ac
	if (!cr6.gt) goto loc_8294B2AC;
	// addi r11,r10,1
	ctx.r11.s64 = ctx.r10.s64 + 1;
loc_8294B2AC:
	// stw r11,956(r31)
	REX_STORE_U32(ctx.r31.u32 + 956, ctx.r11.u32);
loc_8294B2B0:
	// lwz r31,8(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
loc_8294B2B4:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne 0x8294b248
	if (!cr0.eq) goto loc_8294B248;
	// lwz r30,8(r30)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
loc_8294B2C4:
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne 0x8294b240
	if (!cr0.eq) goto loc_8294B240;
	// li r26,0
	ctx.r26.s64 = 0;
	// li r25,0
	ctx.r25.s64 = 0;
	// li r24,1
	ctx.r24.s64 = 1;
loc_8294B2DC:
	// lwz r11,2068(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 2068);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplw cr6,r24,r10
	cr6.Compare<u32>(ctx.r24.u32, ctx.r10.u32, xer);
	// ble cr6,0x8294b2f4
	if (!cr6.gt) goto loc_8294B2F4;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x8294b300
	goto loc_8294B300;
loc_8294B2F4:
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// li r11,1
	ctx.r11.s64 = 1;
	// lwzx r26,r10,r25
	ctx.r26.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r25.u32);
loc_8294B300:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x8294b410
	if (cr0.eq) goto loc_8294B410;
	// lwz r11,228(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 228);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x8294b404
	if (cr0.eq) goto loc_8294B404;
	// lwz r11,2148(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 2148);
	// lwz r10,956(r26)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r26.u32 + 956);
	// stw r11,892(r26)
	REX_STORE_U32(ctx.r26.u32 + 892, ctx.r11.u32);
	// lwz r11,2152(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 2152);
	// cmpw cr6,r10,r11
	cr6.Compare<i32>(ctx.r10.s32, ctx.r11.s32, xer);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// ble cr6,0x8294b334
	if (!cr6.gt) goto loc_8294B334;
	// addi r11,r10,1
	ctx.r11.s64 = ctx.r10.s64 + 1;
loc_8294B334:
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stw r11,956(r26)
	REX_STORE_U32(ctx.r26.u32 + 956, ctx.r11.u32);
	// lwz r4,84(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// bl 0x8294fdd8
	ctx.lr = 0x8294B344;
	sub_8294FDD8(ctx, base);
	// stw r26,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r26.u32);
loc_8294B348:
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82957020
	ctx.lr = 0x8294B350;
	sub_82957020(ctx, base);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// li r30,1
	ctx.r30.s64 = 1;
	// lwz r11,20(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 20);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// blt cr6,0x8294b3f4
	if (cr6.lt) goto loc_8294B3F4;
	// addi r28,r27,236
	ctx.r28.s64 = ctx.r27.s64 + 236;
loc_8294B368:
	// lwz r31,0(r28)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// cmplwi r31,0
	cr0.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq 0x8294b3e0
	if (cr0.eq) goto loc_8294B3E0;
loc_8294B374:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82952bf0
	ctx.lr = 0x8294B37C;
	sub_82952BF0(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x8294b390
	if (cr0.eq) goto loc_8294B390;
	// lwz r31,236(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 236);
	// cmplwi r31,0
	cr0.Compare<u32>(ctx.r31.u32, 0, xer);
	// bne 0x8294b374
	if (!cr0.eq) goto loc_8294B374;
loc_8294B390:
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x8294b3e0
	if (cr6.eq) goto loc_8294B3E0;
	// lwz r11,2152(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 2152);
	// lwz r10,956(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 956);
	// cmpw cr6,r10,r11
	cr6.Compare<i32>(ctx.r10.s32, ctx.r11.s32, xer);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// ble cr6,0x8294b3b0
	if (!cr6.gt) goto loc_8294B3B0;
	// addi r11,r10,1
	ctx.r11.s64 = ctx.r10.s64 + 1;
loc_8294B3B0:
	// stw r11,956(r31)
	REX_STORE_U32(ctx.r31.u32 + 956, ctx.r11.u32);
	// lwz r11,2148(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 2148);
	// lwz r10,892(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 892);
	// subf r10,r10,r11
	ctx.r10.u64 = ctx.r11.u64 - ctx.r10.u64;
	// cntlzw r10,r10
	ctx.r10.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm. r10,r10,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// bne 0x8294b3e0
	if (!cr0.eq) goto loc_8294B3E0;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stw r11,892(r31)
	REX_STORE_U32(ctx.r31.u32 + 892, ctx.r11.u32);
	// lwz r4,84(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// bl 0x8294fdd8
	ctx.lr = 0x8294B3DC;
	sub_8294FDD8(ctx, base);
	// stw r31,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r31.u32);
loc_8294B3E0:
	// lwz r11,20(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 20);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r28,r28,4
	ctx.r28.s64 = ctx.r28.s64 + 4;
	// cmpw cr6,r30,r11
	cr6.Compare<i32>(ctx.r30.s32, ctx.r11.s32, xer);
	// ble cr6,0x8294b368
	if (!cr6.gt) goto loc_8294B368;
loc_8294B3F4:
	// lwz r11,84(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm. r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x8294b348
	if (cr0.eq) goto loc_8294B348;
loc_8294B404:
	// addi r24,r24,1
	ctx.r24.s64 = ctx.r24.s64 + 1;
	// addi r25,r25,4
	ctx.r25.s64 = ctx.r25.s64 + 4;
	// b 0x8294b2dc
	goto loc_8294B2DC;
loc_8294B410:
	// lwz r30,136(r29)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r29.u32 + 136);
	// li r28,0
	ctx.r28.s64 = 0;
	// li r27,0
	ctx.r27.s64 = 0;
	// b 0x8294b4d0
	goto loc_8294B4D0;
loc_8294B420:
	// lwz r31,28(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
	// b 0x8294b4c0
	goto loc_8294B4C0;
loc_8294B428:
	// lwz r11,228(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 228);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x8294b4bc
	if (cr0.eq) goto loc_8294B4BC;
	// lwz r11,892(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 892);
	// lwz r10,2148(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 2148);
	// subf r11,r11,r10
	ctx.r11.u64 = ctx.r10.u64 - ctx.r11.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm. r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x8294b4bc
	if (!cr0.eq) goto loc_8294B4BC;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,48(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8294B460;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq 0x8294b488
	if (cr0.eq) goto loc_8294B488;
	// lbz r11,2116(r29)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r29.u32 + 2116);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne 0x8294b488
	if (!cr0.eq) goto loc_8294B488;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lwz r6,56(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 56);
	// addi r3,r29,184
	ctx.r3.s64 = ctx.r29.s64 + 184;
	// lwz r5,80(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// bl 0x8294c210
	ctx.lr = 0x8294B488;
	sub_8294C210(ctx, base);
loc_8294B488:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,96(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8294B49C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// addi r11,r11,-137
	ctx.r11.s64 = ctx.r11.s64 + -137;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm. r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x8294b4b8
	if (cr0.eq) goto loc_8294B4B8;
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// b 0x8294b4bc
	goto loc_8294B4BC;
loc_8294B4B8:
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
loc_8294B4BC:
	// lwz r31,8(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
loc_8294B4C0:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne 0x8294b428
	if (!cr0.eq) goto loc_8294B428;
	// lwz r30,8(r30)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
loc_8294B4D0:
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne 0x8294b420
	if (!cr0.eq) goto loc_8294B420;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x829309f8
	ctx.lr = 0x8294B4E4;
	sub_829309F8(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x8294b510
	if (!cr0.eq) goto loc_8294B510;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,154
	ctx.r7.s64 = 154;
	// addi r6,r11,-16
	ctx.r6.s64 = ctx.r11.s64 + -16;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r5,r11,-2328
	ctx.r5.s64 = ctx.r11.s64 + -2328;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r4,r11,20808
	ctx.r4.s64 = ctx.r11.s64 + 20808;
	// bl 0x82892670
	ctx.lr = 0x8294B510;
	sub_82892670(ctx, base);
loc_8294B510:
	// cmpwi cr6,r28,0
	cr6.Compare<i32>(ctx.r28.s32, 0, xer);
	// beq cr6,0x8294b52c
	if (cr6.eq) goto loc_8294B52C;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// lwz r3,12(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// addi r4,r11,304
	ctx.r4.s64 = ctx.r11.s64 + 304;
	// bl 0x82553fb8
	ctx.lr = 0x8294B52C;
	sub_82553FB8(ctx, base);
loc_8294B52C:
	// cmpwi cr6,r27,0
	cr6.Compare<i32>(ctx.r27.s32, 0, xer);
	// beq cr6,0x8294b548
	if (cr6.eq) goto loc_8294B548;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// lwz r3,12(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// addi r4,r11,240
	ctx.r4.s64 = ctx.r11.s64 + 240;
	// bl 0x82553fb8
	ctx.lr = 0x8294B548;
	sub_82553FB8(ctx, base);
loc_8294B548:
	// lwz r4,88(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r3,92(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// bl 0x8290c1d8
	ctx.lr = 0x8294B554;
	sub_8290C1D8(ctx, base);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82969438) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lbz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r4.u32 + 0);
	// li r8,0
	ctx.r8.s64 = 0;
	// mr r9,r8
	ctx.r9.u64 = ctx.r8.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x829694a8
	if (cr6.eq) goto loc_829694A8;
loc_8296944C:
	// lwz r10,4(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
	// lwz r7,16(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// lbzx r11,r9,r10
	ctx.r11.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r10.u32);
	// addi r11,r11,-128
	ctx.r11.s64 = ctx.r11.s64 + -128;
	// cmplw cr6,r11,r7
	cr6.Compare<u32>(ctx.r11.u32, ctx.r7.u32, xer);
	// bge cr6,0x82969498
	if (!cr6.lt) goto loc_82969498;
	// lwz r10,20(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r6,4(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x82969498
	if (cr6.eq) goto loc_82969498;
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x82969498
	if (cr6.eq) goto loc_82969498;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82969498
	if (cr6.eq) goto loc_82969498;
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// stw r8,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r8.u32);
loc_82969498:
	// lbz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r4.u32 + 0);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// cmplw cr6,r9,r11
	cr6.Compare<u32>(ctx.r9.u32, ctx.r11.u32, xer);
	// blt cr6,0x8296944c
	if (cr6.lt) goto loc_8296944C;
loc_829694A8:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8296F470) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lis r10,-32252
	ctx.r10.s64 = -2113667072;
	// addi r3,r31,12
	ctx.r3.s64 = ctx.r31.s64 + 12;
	// addi r11,r11,-32688
	ctx.r11.s64 = ctx.r11.s64 + -32688;
	// addi r10,r10,-32768
	ctx.r10.s64 = ctx.r10.s64 + -32768;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// stw r10,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r10.u32);
	// bl 0x82974ad0
	ctx.lr = 0x8296F4AC;
	sub_82974AD0(ctx, base);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// clrlwi r10,r30,31
	ctx.r10.u64 = ctx.r30.u32 & 0x1;
	// addi r11,r11,32180
	ctx.r11.s64 = ctx.r11.s64 + 32180;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// beq cr6,0x8296f4d8
	if (cr6.eq) goto loc_8296F4D8;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// lis r5,24962
	ctx.r5.s64 = 1635909632;
	// addi r3,r11,-14292
	ctx.r3.s64 = ctx.r11.s64 + -14292;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x8296a760
	ctx.lr = 0x8296F4D8;
	sub_8296A760(ctx, base);
loc_8296F4D8:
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

DEFINE_REX_FUNC(sub_82974140) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r4,12
	cr6.Compare<u32>(ctx.r4.u32, 12, xer);
	// bgt cr6,0x82974258
	if (cr6.gt) goto loc_82974258;
	// lis r12,-32105
	ctx.r12.s64 = -2104033280;
	// addi r12,r12,16756
	ctx.r12.s64 = ctx.r12.s64 + 16756;
	// rlwinm r0,r4,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r4.u32) {
	case 0:
		goto loc_829741A8;
	case 1:
		goto loc_829741CC;
	case 2:
		goto loc_829741D8;
	case 3:
		goto loc_829741E4;
	case 4:
		goto loc_829741F0;
	case 5:
		goto loc_829741FC;
	case 6:
		goto loc_82974208;
	case 7:
		goto loc_82974214;
	case 8:
		goto loc_82974220;
	case 9:
		goto loc_8297422C;
	case 10:
		goto loc_82974238;
	case 11:
		goto loc_82974244;
	case 12:
		goto loc_82974250;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_829741A8:
	// addi r11,r31,4
	ctx.r11.s64 = ctx.r31.s64 + 4;
	// li r10,12
	ctx.r10.s64 = 12;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_829741B4:
	// lwz r10,0(r5)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// addi r5,r5,4
	ctx.r5.s64 = ctx.r5.s64 + 4;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x829741b4
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829741B4;
	// b 0x82974258
	goto loc_82974258;
loc_829741CC:
	// lwz r9,0(r5)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// stw r9,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r9.u32);
	// b 0x82974258
	goto loc_82974258;
loc_829741D8:
	// lwz r8,4(r5)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r5.u32 + 4);
	// stw r8,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r8.u32);
	// b 0x82974258
	goto loc_82974258;
loc_829741E4:
	// lfs f0,8(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,12(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 12, temp.u32);
	// b 0x82974258
	goto loc_82974258;
loc_829741F0:
	// lfs f13,12(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 12);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,16(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// b 0x82974258
	goto loc_82974258;
loc_829741FC:
	// lfs f12,16(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 16);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,20(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// b 0x82974258
	goto loc_82974258;
loc_82974208:
	// lwz r7,20(r5)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r5.u32 + 20);
	// stw r7,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r7.u32);
	// b 0x82974258
	goto loc_82974258;
loc_82974214:
	// lfs f11,24(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 24);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,28(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 28, temp.u32);
	// b 0x82974258
	goto loc_82974258;
loc_82974220:
	// lwz r6,28(r5)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r5.u32 + 28);
	// stw r6,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r6.u32);
	// b 0x82974258
	goto loc_82974258;
loc_8297422C:
	// lfs f10,32(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 32);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f10,36(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// b 0x82974258
	goto loc_82974258;
loc_82974238:
	// lfs f9,36(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 36);
	ctx.f9.f64 = f64(temp.f32);
	// stfs f9,40(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 40, temp.u32);
	// b 0x82974258
	goto loc_82974258;
loc_82974244:
	// lfs f8,40(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 40);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f8,44(r31)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// b 0x82974258
	goto loc_82974258;
loc_82974250:
	// lfs f7,44(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 44);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,48(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
loc_82974258:
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82971ed8
	ctx.lr = 0x82974260;
	sub_82971ED8(ctx, base);
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r31,4
	ctx.r4.s64 = ctx.r31.s64 + 4;
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lfs f1,88(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 88);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82973e70
	ctx.lr = 0x8297427C;
	sub_82973E70(ctx, base);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// lwz r11,4(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// add r3,r11,r31
	ctx.r3.u64 = ctx.r11.u64 + ctx.r31.u64;
	// bl 0x829723b0
	ctx.lr = 0x82974290;
	sub_829723B0(ctx, base);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829877B8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x829877C0;
	__savegprlr_27(ctx, base);
	// stfd f31,-56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -56, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// fmr f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f1.f64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// addi r28,r31,140
	ctx.r28.s64 = ctx.r31.s64 + 140;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82b5e25c
	ctx.lr = 0x829877E0;
	__imp__RtlEnterCriticalSection(ctx, base);
	// lwz r30,120(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 120);
	// li r27,0
	ctx.r27.s64 = 0;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x82987864
	if (cr6.eq) goto loc_82987864;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82987808;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lbz r9,9(r3)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r3.u32 + 9);
	// rlwinm r8,r9,0,30,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x8298785c
	if (cr6.eq) goto loc_8298785C;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8298b5a8
	ctx.lr = 0x82987828;
	sub_8298B5A8(ctx, base);
	// addi r30,r31,24
	ctx.r30.s64 = ctx.r31.s64 + 24;
	// lwz r31,28(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// cmplw cr6,r31,r30
	cr6.Compare<u32>(ctx.r31.u32, ctx.r30.u32, xer);
	// beq cr6,0x82987864
	if (cr6.eq) goto loc_82987864;
loc_82987838:
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// addi r3,r31,-12
	ctx.r3.s64 = ctx.r31.s64 + -12;
	// bne cr6,0x82987848
	if (!cr6.eq) goto loc_82987848;
	// li r3,0
	ctx.r3.s64 = 0;
loc_82987848:
	// bl 0x8298c8d0
	ctx.lr = 0x8298784C;
	sub_8298C8D0(ctx, base);
	// lwz r31,4(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplw cr6,r31,r30
	cr6.Compare<u32>(ctx.r31.u32, ctx.r30.u32, xer);
	// bne cr6,0x82987838
	if (!cr6.eq) goto loc_82987838;
	// b 0x82987864
	goto loc_82987864;
loc_8298785C:
	// lis r27,-30009
	ctx.r27.s64 = -1966669824;
	// ori r27,r27,11
	ctx.r27.u64 = ctx.r27.u64 | 11;
loc_82987864:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82b5e26c
	ctx.lr = 0x8298786C;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lfd f31,-56(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8298A6E0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x8298a4c8
	ctx.lr = 0x8298A700;
	sub_8298A4C8(ctx, base);
	// clrlwi r11,r30,31
	ctx.r11.u64 = ctx.r30.u32 & 0x1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8298a720
	if (cr6.eq) goto loc_8298A720;
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// ori r4,r4,32809
	ctx.r4.u64 = ctx.r4.u64 | 32809;
	// bl 0x82793178
	ctx.lr = 0x8298A71C;
	sub_82793178(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_8298A720:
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

DEFINE_REX_FUNC(sub_8298C170) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8298C178;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// lwz r11,60(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// addi r28,r11,140
	ctx.r28.s64 = ctx.r11.s64 + 140;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82b5e25c
	ctx.lr = 0x8298C194;
	__imp__RtlEnterCriticalSection(ctx, base);
	// lwz r11,52(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
	// li r30,0
	ctx.r30.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8298c1f0
	if (cr6.eq) goto loc_8298C1F0;
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r9,64(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 64);
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x8298C1B8;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// rlwinm r8,r3,0,26,26
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x20;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x8298c1e0
	if (cr6.eq) goto loc_8298C1E0;
	// lis r30,-30009
	ctx.r30.s64 = -1966669824;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// ori r30,r30,6
	ctx.r30.u64 = ctx.r30.u64 | 6;
	// bl 0x82b5e26c
	ctx.lr = 0x8298C1D4;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_8298C1E0:
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lwz r3,52(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
	// bl 0x82990ef8
	ctx.lr = 0x8298C1EC;
	sub_82990EF8(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
loc_8298C1F0:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82b5e26c
	ctx.lr = 0x8298C1F8;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8298F3D0) {
	REX_FUNC_PROLOGUE();
	// addi r3,r3,-8
	ctx.r3.s64 = ctx.r3.s64 + -8;
	// b 0x8298f5a8
	REX_MUSTTAIL return sub_8298F5A8(ctx, base);
}

DEFINE_REX_FUNC(sub_8298F408) {
	REX_FUNC_PROLOGUE();
	// lwz r11,280(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 280);
	// addi r3,r11,88
	ctx.r3.s64 = ctx.r11.s64 + 88;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8298F6B8) {
	REX_FUNC_PROLOGUE();
	// addi r3,r3,-8
	ctx.r3.s64 = ctx.r3.s64 + -8;
	// b 0x8298f970
	REX_MUSTTAIL return sub_8298F970(ctx, base);
}

DEFINE_REX_FUNC(sub_8298FB88) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r11,r11,-20480
	ctx.r11.s64 = ctx.r11.s64 + -20480;
	// clrlwi r10,r4,31
	ctx.r10.u64 = ctx.r4.u32 & 0x1;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// beq cr6,0x8298fbc4
	if (cr6.eq) goto loc_8298FBC4;
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// ori r4,r4,32799
	ctx.r4.u64 = ctx.r4.u64 | 32799;
	// bl 0x82793178
	ctx.lr = 0x8298FBC0;
	sub_82793178(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_8298FBC4:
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

DEFINE_REX_FUNC(sub_82991690) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,40(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 40);
	// li r3,0
	ctx.r3.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x829916e4
	if (cr6.eq) goto loc_829916E4;
	// lwz r11,24(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// lwz r10,36(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x829916d0
	if (cr6.eq) goto loc_829916D0;
	// rotlwi r3,r10,0
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r10.u32, 0);
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,48(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 48);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x829916D0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_829916D0:
	// clrlwi r7,r3,24
	ctx.r7.u64 = ctx.r3.u32 & 0xFF;
	// li r3,1
	ctx.r3.s64 = 1;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// bne cr6,0x829916e4
	if (!cr6.eq) goto loc_829916E4;
	// li r3,0
	ctx.r3.s64 = 0;
loc_829916E4:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829940F0) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r11,r11,-16064
	ctx.r11.s64 = ctx.r11.s64 + -16064;
	// lis r10,-32252
	ctx.r10.s64 = -2113667072;
	// lis r9,-32252
	ctx.r9.s64 = -2113667072;
	// lis r8,-32252
	ctx.r8.s64 = -2113667072;
	// lis r7,-32252
	ctx.r7.s64 = -2113667072;
	// lis r6,-32252
	ctx.r6.s64 = -2113667072;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// addi r30,r31,340
	ctx.r30.s64 = ctx.r31.s64 + 340;
	// lwz r11,344(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 344);
	// addi r10,r10,-19148
	ctx.r10.s64 = ctx.r10.s64 + -19148;
	// addi r9,r9,-18868
	ctx.r9.s64 = ctx.r9.s64 + -18868;
	// addi r8,r8,-16068
	ctx.r8.s64 = ctx.r8.s64 + -16068;
	// addi r7,r7,-19160
	ctx.r7.s64 = ctx.r7.s64 + -19160;
	// addi r6,r6,-16072
	ctx.r6.s64 = ctx.r6.s64 + -16072;
	// stw r10,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r10.u32);
	// cmplwi cr6,r11,16
	cr6.Compare<u32>(ctx.r11.u32, 16, xer);
	// stw r9,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r9.u32);
	// stw r8,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r8.u32);
	// stw r7,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r7.u32);
	// stw r6,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r6.u32);
	// beq cr6,0x82994168
	if (cr6.eq) goto loc_82994168;
	// cmplwi cr6,r11,8
	cr6.Compare<u32>(ctx.r11.u32, 8, xer);
	// bne cr6,0x82994178
	if (!cr6.eq) goto loc_82994178;
loc_82994168:
	// li r11,32
	ctx.r11.s64 = 32;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,344(r31)
	REX_STORE_U32(ctx.r31.u32 + 344, ctx.r11.u32);
	// bl 0x8298c8e8
	ctx.lr = 0x82994178;
	sub_8298C8E8(ctx, base);
loc_82994178:
	// lwz r11,352(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 352);
	// lwz r4,228(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 228);
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// beq cr6,0x829941b4
	if (cr6.eq) goto loc_829941B4;
loc_82994188:
	// lwz r10,0(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// cmplw cr6,r10,r30
	cr6.Compare<u32>(ctx.r10.u32, ctx.r30.u32, xer);
	// beq cr6,0x829941a4
	if (cr6.eq) goto loc_829941A4;
	// lwz r4,4(r4)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// bne cr6,0x82994188
	if (!cr6.eq) goto loc_82994188;
	// b 0x829941b4
	goto loc_829941B4;
loc_829941A4:
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// beq cr6,0x829941b4
	if (cr6.eq) goto loc_829941B4;
	// addi r3,r11,24
	ctx.r3.s64 = ctx.r11.s64 + 24;
	// bl 0x8298d108
	ctx.lr = 0x829941B4;
	sub_8298D108(ctx, base);
loc_829941B4:
	// lwz r3,384(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 384);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x829941d4
	if (cr6.eq) goto loc_829941D4;
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r8,0(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x829941D4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_829941D4:
	// lwz r3,396(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 396);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x829941f4
	if (cr6.eq) goto loc_829941F4;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r6,4(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x829941F4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_829941F4:
	// lwz r3,392(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 392);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x82994214
	if (cr6.eq) goto loc_82994214;
	// lwz r5,0(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r11,4(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 4);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82994214;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_82994214:
	// lwz r3,400(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 400);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x82994234
	if (cr6.eq) goto loc_82994234;
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r9,4(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x82994234;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_82994234:
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lis r10,-32252
	ctx.r10.s64 = -2113667072;
	// lis r9,-32252
	ctx.r9.s64 = -2113667072;
	// lis r8,-32252
	ctx.r8.s64 = -2113667072;
	// lis r7,-32252
	ctx.r7.s64 = -2113667072;
	// addi r11,r11,-18864
	ctx.r11.s64 = ctx.r11.s64 + -18864;
	// addi r10,r10,-19148
	ctx.r10.s64 = ctx.r10.s64 + -19148;
	// addi r9,r9,-18868
	ctx.r9.s64 = ctx.r9.s64 + -18868;
	// addi r8,r8,-18872
	ctx.r8.s64 = ctx.r8.s64 + -18872;
	// addi r7,r7,-19160
	ctx.r7.s64 = ctx.r7.s64 + -19160;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// stw r10,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r10.u32);
	// stw r9,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r9.u32);
	// stw r8,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r8.u32);
	// stw r7,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r7.u32);
	// bl 0x8298d1b8
	ctx.lr = 0x82994278;
	sub_8298D1B8(ctx, base);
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

DEFINE_REX_FUNC(sub_8299E410) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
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
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,-13720(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -13720);
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// bl 0x8299e908
	ctx.lr = 0x8299E434;
	sub_8299E908(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// blt 0x8299e44c
	if (cr0.lt) goto loc_8299E44C;
	// li r5,1
	ctx.r5.s64 = 1;
	// lwz r3,44(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x829a2a10
	ctx.lr = 0x8299E44C;
	sub_829A2A10(ctx, base);
loc_8299E44C:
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

DEFINE_REX_FUNC(sub_829A1238) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de0
	ctx.lr = 0x829A1240;
	__savegprlr_22(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r5,48
	ctx.r5.s64 = 48;
	// addi r24,r31,1376
	ctx.r24.s64 = ctx.r31.s64 + 1376;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r24
	ctx.r3.u64 = ctx.r24.u64;
	// li r22,0
	ctx.r22.s64 = 0;
	// bl 0x82790270
	ctx.lr = 0x829A1260;
	sub_82790270(ctx, base);
	// addi r30,r31,1112
	ctx.r30.s64 = ctx.r31.s64 + 1112;
	// mr r29,r24
	ctx.r29.u64 = ctx.r24.u64;
	// li r28,4
	ctx.r28.s64 = 4;
loc_829A126C:
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq 0x829a1280
	if (cr0.eq) goto loc_829A1280;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x829a43f0
	ctx.lr = 0x829A1280;
	sub_829A43F0(ctx, base);
loc_829A1280:
	// addic. r28,r28,-1
	xer.ca = ctx.r28.u32 > 0;
	ctx.r28.s64 = ctx.r28.s64 + -1;
	cr0.Compare<i32>(ctx.r28.s32, 0, xer);
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// addi r29,r29,12
	ctx.r29.s64 = ctx.r29.s64 + 12;
	// bne 0x829a126c
	if (!cr0.eq) goto loc_829A126C;
	// addi r23,r31,1832
	ctx.r23.s64 = ctx.r31.s64 + 1832;
	// li r5,408
	ctx.r5.s64 = 408;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r23
	ctx.r3.u64 = ctx.r23.u64;
	// bl 0x82790270
	ctx.lr = 0x829A12A4;
	sub_82790270(ctx, base);
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// mr r27,r22
	ctx.r27.u64 = ctx.r22.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x829a13f0
	if (!cr6.gt) goto loc_829A13F0;
	// addi r30,r31,1128
	ctx.r30.s64 = ctx.r31.s64 + 1128;
	// mr r25,r23
	ctx.r25.u64 = ctx.r23.u64;
	// li r26,-1
	ctx.r26.s64 = -1;
loc_829A12C0:
	// lwz r11,1308(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1308);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x829a13c0
	if (!cr6.eq) goto loc_829A13C0;
	// lwz r29,0(r30)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r28,r27
	ctx.r28.u64 = ctx.r27.u64;
	// ld r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r29.u32 + 0);
	// cmpldi cr6,r11,0
	cr6.Compare<u64>(ctx.r11.u64, 0, xer);
	// beq cr6,0x829a1310
	if (cr6.eq) goto loc_829A1310;
	// mr r10,r26
	ctx.r10.u64 = ctx.r26.u64;
	// li r8,4
	ctx.r8.s64 = 4;
	// addi r11,r29,36
	ctx.r11.s64 = ctx.r29.s64 + 36;
loc_829A12EC:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplw cr6,r10,r9
	cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, xer);
	// blt cr6,0x829a12fc
	if (cr6.lt) goto loc_829A12FC;
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
loc_829A12FC:
	// addic. r8,r8,-1
	xer.ca = ctx.r8.u32 > 0;
	ctx.r8.s64 = ctx.r8.s64 + -1;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bne 0x829a12ec
	if (!cr0.eq) goto loc_829A12EC;
	// mr r3,r10
	ctx.r3.u64 = ctx.r10.u64;
	// b 0x829a1314
	goto loc_829A1314;
loc_829A1310:
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
loc_829A1314:
	// lwz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// addi r11,r27,1
	ctx.r11.s64 = ctx.r27.s64 + 1;
	// mr r5,r11
	ctx.r5.u64 = ctx.r11.u64;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bge cr6,0x829a13c0
	if (!cr6.lt) goto loc_829A13C0;
	// rotlwi r4,r10,0
	ctx.r4.u64 = __builtin_rotateleft32(ctx.r10.u32, 0);
	// addi r6,r30,4
	ctx.r6.s64 = ctx.r30.s64 + 4;
loc_829A1330:
	// lwz r7,0(r6)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// li r9,4
	ctx.r9.s64 = 4;
	// addi r10,r7,36
	ctx.r10.s64 = ctx.r7.s64 + 36;
loc_829A1340:
	// lwz r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// cmplw cr6,r11,r8
	cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, xer);
	// blt cr6,0x829a1350
	if (cr6.lt) goto loc_829A1350;
	// mr r11,r8
	ctx.r11.u64 = ctx.r8.u64;
loc_829A1350:
	// addic. r9,r9,-1
	xer.ca = ctx.r9.u32 > 0;
	ctx.r9.s64 = ctx.r9.s64 + -1;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bne 0x829a1340
	if (!cr0.eq) goto loc_829A1340;
	// ld r10,0(r7)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r7.u32 + 0);
	// cmpldi cr6,r10,0
	cr6.Compare<u64>(ctx.r10.u64, 0, xer);
	// beq cr6,0x829a1378
	if (cr6.eq) goto loc_829A1378;
	// cmplw cr6,r11,r3
	cr6.Compare<u32>(ctx.r11.u32, ctx.r3.u32, xer);
	// bge cr6,0x829a1378
	if (!cr6.lt) goto loc_829A1378;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
loc_829A1378:
	// addi r5,r5,1
	ctx.r5.s64 = ctx.r5.s64 + 1;
	// addi r6,r6,4
	ctx.r6.s64 = ctx.r6.s64 + 4;
	// cmplw cr6,r5,r4
	cr6.Compare<u32>(ctx.r5.u32, ctx.r4.u32, xer);
	// blt cr6,0x829a1330
	if (cr6.lt) goto loc_829A1330;
	// cmplw cr6,r28,r27
	cr6.Compare<u32>(ctx.r28.u32, ctx.r27.u32, xer);
	// beq cr6,0x829a13c0
	if (cr6.eq) goto loc_829A13C0;
	// addi r11,r28,282
	ctx.r11.s64 = ctx.r28.s64 + 282;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r11,r31
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	// xor r10,r10,r29
	ctx.r10.u64 = ctx.r10.u64 ^ ctx.r29.u64;
	// stw r10,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r10.u32);
	// lwzx r10,r11,r31
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	// lwz r9,0(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// xor r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 ^ ctx.r9.u64;
	// stwx r10,r11,r31
	REX_STORE_U32(ctx.r11.u32 + ctx.r31.u32, ctx.r10.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// xor r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 ^ ctx.r11.u64;
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
loc_829A13C0:
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// ld r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r3.u32 + 0);
	// cmpldi cr6,r11,0
	cr6.Compare<u64>(ctx.r11.u64, 0, xer);
	// beq cr6,0x829a13d8
	if (cr6.eq) goto loc_829A13D8;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// bl 0x829a2c90
	ctx.lr = 0x829A13D8;
	sub_829A2C90(ctx, base);
loc_829A13D8:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// addi r25,r25,12
	ctx.r25.s64 = ctx.r25.s64 + 12;
	// cmplw cr6,r27,r11
	cr6.Compare<u32>(ctx.r27.u32, ctx.r11.u32, xer);
	// blt cr6,0x829a12c0
	if (cr6.lt) goto loc_829A12C0;
loc_829A13F0:
	// lis r10,-32071
	ctx.r10.s64 = -2101805056;
	// stw r22,1308(r31)
	REX_STORE_U32(ctx.r31.u32 + 1308, ctx.r22.u32);
	// addi r11,r31,1328
	ctx.r11.s64 = ctx.r31.s64 + 1328;
	// addi r10,r10,-6520
	ctx.r10.s64 = ctx.r10.s64 + -6520;
	// addi r7,r11,48
	ctx.r7.s64 = ctx.r11.s64 + 48;
	// mr r8,r22
	ctx.r8.u64 = ctx.r22.u64;
	// cmplw cr6,r11,r7
	cr6.Compare<u32>(ctx.r11.u32, ctx.r7.u32, xer);
	// lwz r6,12(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// bge cr6,0x829a1450
	if (!cr6.lt) goto loc_829A1450;
	// addi r5,r24,48
	ctx.r5.s64 = ctx.r24.s64 + 48;
	// subf r4,r11,r24
	ctx.r4.u64 = ctx.r24.u64 - ctx.r11.u64;
loc_829A141C:
	// add r9,r4,r11
	ctx.r9.u64 = ctx.r4.u64 + ctx.r11.u64;
	// cmplw cr6,r9,r5
	cr6.Compare<u32>(ctx.r9.u32, ctx.r5.u32, xer);
	// bge cr6,0x829a1444
	if (!cr6.lt) goto loc_829A1444;
	// rlwinm r10,r6,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r10,r9
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// add r8,r9,r8
	ctx.r8.u64 = ctx.r9.u64 + ctx.r8.u64;
	// stwx r9,r10,r11
	REX_STORE_U32(ctx.r10.u32 + ctx.r11.u32, ctx.r9.u32);
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
	// cmplw cr6,r11,r7
	cr6.Compare<u32>(ctx.r11.u32, ctx.r7.u32, xer);
	// blt cr6,0x829a141c
	if (cr6.lt) goto loc_829A141C;
loc_829A1444:
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x829a1450
	if (cr6.eq) goto loc_829A1450;
	// mr r22,r8
	ctx.r22.u64 = ctx.r8.u64;
loc_829A1450:
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// li r6,2
	ctx.r6.s64 = 2;
	// addi r11,r11,-6624
	ctx.r11.s64 = ctx.r11.s64 + -6624;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,12(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// bl 0x829a0ba8
	ctx.lr = 0x829A146C;
	sub_829A0BA8(ctx, base);
	// cmplw cr6,r3,r22
	cr6.Compare<u32>(ctx.r3.u32, ctx.r22.u32, xer);
	// ble cr6,0x829a1478
	if (!cr6.gt) goto loc_829A1478;
	// mr r22,r3
	ctx.r22.u64 = ctx.r3.u64;
loc_829A1478:
	// lwz r11,1324(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1324);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x829a148c
	if (!cr6.eq) goto loc_829A148C;
	// li r11,2
	ctx.r11.s64 = 2;
	// stw r11,1324(r31)
	REX_STORE_U32(ctx.r31.u32 + 1324, ctx.r11.u32);
loc_829A148C:
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// lwz r6,1324(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 1324);
	// addi r29,r23,408
	ctx.r29.s64 = ctx.r23.s64 + 408;
	// addi r11,r11,-6592
	ctx.r11.s64 = ctx.r11.s64 + -6592;
	// addi r30,r31,1424
	ctx.r30.s64 = ctx.r31.s64 + 1424;
	// cmplw cr6,r23,r29
	cr6.Compare<u32>(ctx.r23.u32, ctx.r29.u32, xer);
	// lwz r5,12(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// mr r11,r23
	ctx.r11.u64 = ctx.r23.u64;
	// bge cr6,0x829a14d4
	if (!cr6.lt) goto loc_829A14D4;
	// rlwinm r10,r5,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
loc_829A14B4:
	// lwzx r9,r10,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// cmplwi cr6,r9,1
	cr6.Compare<u32>(ctx.r9.u32, 1, xer);
	// ble cr6,0x829a14c8
	if (!cr6.gt) goto loc_829A14C8;
	// li r9,1
	ctx.r9.s64 = 1;
	// stwx r9,r10,r11
	REX_STORE_U32(ctx.r10.u32 + ctx.r11.u32, ctx.r9.u32);
loc_829A14C8:
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
	// cmplw cr6,r11,r29
	cr6.Compare<u32>(ctx.r11.u32, ctx.r29.u32, xer);
	// blt cr6,0x829a14b4
	if (cr6.lt) goto loc_829A14B4;
loc_829A14D4:
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829a0ba8
	ctx.lr = 0x829A14E0;
	sub_829A0BA8(ctx, base);
	// addi r10,r30,408
	ctx.r10.s64 = ctx.r30.s64 + 408;
	// mr r11,r23
	ctx.r11.u64 = ctx.r23.u64;
	// cmplw cr6,r30,r10
	cr6.Compare<u32>(ctx.r30.u32, ctx.r10.u32, xer);
	// bge cr6,0x829a151c
	if (!cr6.lt) goto loc_829A151C;
	// subf r8,r23,r30
	ctx.r8.u64 = ctx.r30.u64 - ctx.r23.u64;
loc_829A14F4:
	// cmplw cr6,r11,r29
	cr6.Compare<u32>(ctx.r11.u32, ctx.r29.u32, xer);
	// bge cr6,0x829a151c
	if (!cr6.lt) goto loc_829A151C;
	// rlwinm r9,r5,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// add r7,r9,r11
	ctx.r7.u64 = ctx.r9.u64 + ctx.r11.u64;
	// lwzx r7,r7,r8
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r8.u32);
	// stwx r7,r9,r11
	REX_STORE_U32(ctx.r9.u32 + ctx.r11.u32, ctx.r7.u32);
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
	// add r9,r11,r8
	ctx.r9.u64 = ctx.r11.u64 + ctx.r8.u64;
	// cmplw cr6,r9,r10
	cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, xer);
	// blt cr6,0x829a14f4
	if (cr6.lt) goto loc_829A14F4;
loc_829A151C:
	// cmplw cr6,r3,r22
	cr6.Compare<u32>(ctx.r3.u32, ctx.r22.u32, xer);
	// ble cr6,0x829a1528
	if (!cr6.gt) goto loc_829A1528;
	// mr r22,r3
	ctx.r22.u64 = ctx.r3.u64;
loc_829A1528:
	// cmplwi cr6,r22,0
	cr6.Compare<u32>(ctx.r22.u32, 0, xer);
	// beq cr6,0x829a153c
	if (cr6.eq) goto loc_829A153C;
	// lwz r11,1320(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1320);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,1320(r31)
	REX_STORE_U32(ctx.r31.u32 + 1320, ctx.r11.u32);
loc_829A153C:
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e30
	__restgprlr_22(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829BAB90) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// cmplwi cr6,r3,255
	cr6.Compare<u32>(ctx.r3.u32, 255, xer);
	// bgt cr6,0x829babc0
	if (cr6.gt) goto loc_829BABC0;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// bne cr6,0x829babb8
	if (!cr6.eq) goto loc_829BABB8;
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// addi r3,r11,29892
	ctx.r3.s64 = ctx.r11.s64 + 29892;
	// b 0x829babc8
	goto loc_829BABC8;
loc_829BABB8:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x829babd0
	goto loc_829BABD0;
loc_829BABC0:
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// addi r3,r11,29836
	ctx.r3.s64 = ctx.r11.s64 + 29836;
loc_829BABC8:
	// bl 0x829bdad0
	ctx.lr = 0x829BABCC;
	sub_829BDAD0(ctx, base);
	// li r3,-3
	ctx.r3.s64 = -3;
loc_829BABD0:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829BC458) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x829BC460;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r26,-32009
	ctx.r26.s64 = -2097741824;
	// lwz r11,-13836(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + -13836);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x829bc504
	if (!cr6.eq) goto loc_829BC504;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// lis r30,-31910
	ctx.r30.s64 = -2091253760;
	// addi r29,r11,-13900
	ctx.r29.s64 = ctx.r11.s64 + -13900;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// lis r31,-32009
	ctx.r31.s64 = -2097741824;
	// addi r27,r11,-13860
	ctx.r27.s64 = ctx.r11.s64 + -13860;
	// lis r28,-32009
	ctx.r28.s64 = -2097741824;
loc_829BC490:
	// lwz r11,-13868(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + -13868);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-13868(r28)
	REX_STORE_U32(ctx.r28.u32 + -13868, ctx.r11.u32);
	// bl 0x829bf568
	ctx.lr = 0x829BC4A0;
	sub_829BF568(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq 0x829bc4b4
	if (cr0.eq) goto loc_829BC4B4;
	// lwz r11,-13876(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -13876);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x829bc4f8
	if (!cr6.eq) goto loc_829BC4F8;
loc_829BC4B4:
	// lwz r11,-13876(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -13876);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x829bc4d4
	if (!cr6.eq) goto loc_829BC4D4;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,-13876(r31)
	REX_STORE_U32(ctx.r31.u32 + -13876, ctx.r11.u32);
	// lwz r4,8(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// lwz r3,-27296(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + -27296);
	// bl 0x827912b0
	ctx.lr = 0x829BC4D4;
	sub_827912B0(ctx, base);
loc_829BC4D4:
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x829bc4f0
	if (cr6.eq) goto loc_829BC4F0;
	// lwz r3,4(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829BC4F0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_829BC4F0:
	// lwz r3,-27296(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + -27296);
	// bl 0x82791420
	ctx.lr = 0x829BC4F8;
	sub_82791420(ctx, base);
loc_829BC4F8:
	// lwz r11,-13836(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + -13836);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x829bc490
	if (cr6.eq) goto loc_829BC490;
loc_829BC504:
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// li r10,1
	ctx.r10.s64 = 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r10,-13832(r11)
	REX_STORE_U32(ctx.r11.u32 + -13832, ctx.r10.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829C1718) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x829C1720;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r28,-32009
	ctx.r28.s64 = -2097741824;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// lwz r3,22560(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 22560);
	// bl 0x829c8e70
	ctx.lr = 0x829C1738;
	sub_829C8E70(ctx, base);
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// bne cr6,0x829c1750
	if (!cr6.eq) goto loc_829C1750;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-29548
	ctx.r3.s64 = ctx.r11.s64 + -29548;
	// bl 0x829bd760
	ctx.lr = 0x829C174C;
	sub_829BD760(ctx, base);
	// b 0x829c178c
	goto loc_829C178C;
loc_829C1750:
	// li r29,0
	ctx.r29.s64 = 0;
	// cmplwi cr6,r30,1
	cr6.Compare<u32>(ctx.r30.u32, 1, xer);
	// blt cr6,0x829c177c
	if (cr6.lt) goto loc_829C177C;
	// beq cr6,0x829c1770
	if (cr6.eq) goto loc_829C1770;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-29592
	ctx.r3.s64 = ctx.r11.s64 + -29592;
	// bl 0x829bd760
	ctx.lr = 0x829C176C;
	sub_829BD760(ctx, base);
	// b 0x829c1788
	goto loc_829C1788;
loc_829C1770:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c0308
	ctx.lr = 0x829C1778;
	sub_829C0308(ctx, base);
	// b 0x829c1784
	goto loc_829C1784;
loc_829C177C:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c0178
	ctx.lr = 0x829C1784;
	sub_829C0178(ctx, base);
loc_829C1784:
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
loc_829C1788:
	// mr r31,r29
	ctx.r31.u64 = ctx.r29.u64;
loc_829C178C:
	// lwz r3,22560(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 22560);
	// bl 0x829c8ed8
	ctx.lr = 0x829C1794;
	sub_829C8ED8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829C54E8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x829C54F0;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// bl 0x829e2058
	ctx.lr = 0x829C54F8;
	sub_829E2058(ctx, base);
	// lis r29,-32009
	ctx.r29.s64 = -2097741824;
	// lwz r11,25712(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 25712);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x829c5510
	if (cr6.eq) goto loc_829C5510;
	// bl 0x829e2058
	ctx.lr = 0x829C550C;
	sub_829E2058(ctx, base);
	// b 0x829c556c
	goto loc_829C556C;
loc_829C5510:
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r11,25712(r29)
	REX_STORE_U32(ctx.r29.u32 + 25712, ctx.r11.u32);
	// bl 0x829e2058
	ctx.lr = 0x829C551C;
	sub_829E2058(ctx, base);
	// bl 0x829c7aa0
	ctx.lr = 0x829C5520;
	sub_829C7AA0(ctx, base);
	// li r10,2
	ctx.r10.s64 = 2;
	// lis r11,-31911
	ctx.r11.s64 = -2091319296;
	// addi r30,r11,31968
	ctx.r30.s64 = ctx.r11.s64 + 31968;
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
	// stw r10,25712(r29)
	REX_STORE_U32(ctx.r29.u32 + 25712, ctx.r10.u32);
loc_829C5534:
	// lbz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// bne cr6,0x829c5548
	if (!cr6.eq) goto loc_829C5548;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829cbe28
	ctx.lr = 0x829C5548;
	sub_829CBE28(ctx, base);
loc_829C5548:
	// addi r31,r31,196
	ctx.r31.s64 = ctx.r31.s64 + 196;
	// addi r11,r30,6272
	ctx.r11.s64 = ctx.r30.s64 + 6272;
	// cmpw cr6,r31,r11
	cr6.Compare<i32>(ctx.r31.s32, ctx.r11.s32, xer);
	// blt cr6,0x829c5534
	if (cr6.lt) goto loc_829C5534;
	// li r11,3
	ctx.r11.s64 = 3;
	// stw r11,25712(r29)
	REX_STORE_U32(ctx.r29.u32 + 25712, ctx.r11.u32);
	// bl 0x829c4bb0
	ctx.lr = 0x829C5564;
	sub_829C4BB0(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,25712(r29)
	REX_STORE_U32(ctx.r29.u32 + 25712, ctx.r11.u32);
loc_829C556C:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829CA240) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x829CA248;
	__savegprlr_27(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r28,0
	ctx.r28.s64 = 0;
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
	// lbz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// extsb. r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// ble 0x829ca284
	if (!cr0.gt) goto loc_829CA284;
	// addi r11,r30,20
	ctx.r11.s64 = ctx.r30.s64 + 20;
loc_829CA268:
	// stw r28,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r28.u32);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// lbz r9,2(r30)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// extsb r9,r9
	ctx.r9.s64 = ctx.r9.s8;
	// cmpw cr6,r10,r9
	cr6.Compare<i32>(ctx.r10.s32, ctx.r9.s32, xer);
	// blt cr6,0x829ca268
	if (cr6.lt) goto loc_829CA268;
loc_829CA284:
	// lbz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// mr r27,r28
	ctx.r27.u64 = ctx.r28.u64;
	// stw r28,44(r30)
	REX_STORE_U32(ctx.r30.u32 + 44, ctx.r28.u32);
	// extsb. r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// ble 0x829ca330
	if (!cr0.gt) goto loc_829CA330;
	// addi r29,r30,4
	ctx.r29.s64 = ctx.r30.s64 + 4;
loc_829CA29C:
	// lwz r31,0(r29)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r11,20(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CA2B4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,36(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CA2CC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,24(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CA2EC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r5,84(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// lwz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// bl 0x82a03370
	ctx.lr = 0x829CA2FC;
	sub_82A03370(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,28(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CA318;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lbz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// cmpw cr6,r27,r11
	cr6.Compare<i32>(ctx.r27.s32, ctx.r11.s32, xer);
	// blt cr6,0x829ca29c
	if (cr6.lt) goto loc_829CA29C;
loc_829CA330:
	// lbz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// extsb. r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// ble 0x829ca3d4
	if (!cr0.gt) goto loc_829CA3D4;
	// addi r29,r30,12
	ctx.r29.s64 = ctx.r30.s64 + 12;
loc_829CA340:
	// lwz r31,0(r29)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r11,20(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CA358;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,36(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CA370;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,24(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CA390;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r5,84(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// lwz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// bl 0x82a03370
	ctx.lr = 0x829CA3A0;
	sub_82A03370(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,28(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CA3BC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lbz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// cmpw cr6,r28,r11
	cr6.Compare<i32>(ctx.r28.s32, ctx.r11.s32, xer);
	// blt cr6,0x829ca340
	if (cr6.lt) goto loc_829CA340;
loc_829CA3D4:
	// li r11,2
	ctx.r11.s64 = 2;
	// stb r11,1(r30)
	REX_STORE_U8(ctx.r30.u32 + 1, ctx.r11.u8);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829D7440) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-14404
	ctx.r3.s64 = ctx.r11.s64 + -14404;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829D7840) {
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
	// bl 0x829d7468
	ctx.lr = 0x829D7850;
	sub_829D7468(ctx, base);
	// lis r11,-32005
	ctx.r11.s64 = -2097479680;
	// addi r11,r11,27264
	ctx.r11.s64 = ctx.r11.s64 + 27264;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829D8CD8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lwz r11,280(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 280);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// stw r11,0(r5)
	REX_STORE_U32(ctx.r5.u32 + 0, ctx.r11.u32);
	// beq cr6,0x829d8d04
	if (cr6.eq) goto loc_829D8D04;
	// lwz r31,316(r3)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r3.u32 + 316);
	// lwz r5,320(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 320);
	// b 0x829d8d14
	goto loc_829D8D14;
loc_829D8D04:
	// lwz r31,272(r3)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r3.u32 + 272);
	// cmpwi cr6,r31,0
	cr6.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt cr6,0x829d8d40
	if (cr6.lt) goto loc_829D8D40;
	// lwz r5,276(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 276);
loc_829D8D14:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829d4ce8
	ctx.lr = 0x829D8D1C;
	sub_829D4CE8(ctx, base);
	// lis r11,-31910
	ctx.r11.s64 = -2091253760;
	// stw r31,9752(r11)
	REX_STORE_U32(ctx.r11.u32 + 9752, ctx.r31.u32);
	// lis r11,-31910
	ctx.r11.s64 = -2091253760;
	// stw r3,9736(r11)
	REX_STORE_U32(ctx.r11.u32 + 9736, ctx.r3.u32);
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
loc_829D8D40:
	// li r3,-1
	ctx.r3.s64 = -1;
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

DEFINE_REX_FUNC(sub_829DE9E0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x829DE9E8;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// bne cr6,0x829dea1c
	if (!cr6.eq) goto loc_829DEA1C;
	// lis r11,-31910
	ctx.r11.s64 = -2091253760;
	// rlwinm r10,r30,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,9152
	ctx.r11.s64 = ctx.r11.s64 + 9152;
	// lwzx r9,r10,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// stw r9,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r9.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_829DEA1C:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829e4098
	ctx.lr = 0x829DEA24;
	sub_829E4098(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x829dea44
	if (cr6.eq) goto loc_829DEA44;
	// lis r4,-256
	ctx.r4.s64 = -16777216;
	// li r3,0
	ctx.r3.s64 = 0;
	// ori r4,r4,275
	ctx.r4.u64 = ctx.r4.u64 | 275;
	// bl 0x829e4230
	ctx.lr = 0x829DEA3C;
	sub_829E4230(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_829DEA44:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829de920
	ctx.lr = 0x829DEA50;
	sub_829DE920(ctx, base);
	// stw r3,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r3.u32);
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829E1D80) {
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
	// bl 0x829e2058
	ctx.lr = 0x829E1D98;
	sub_829E2058(ctx, base);
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829e18f8
	ctx.lr = 0x829E1DA4;
	sub_829E18F8(ctx, base);
	// bl 0x829e2058
	ctx.lr = 0x829E1DA8;
	sub_829E2058(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829e18f8
	ctx.lr = 0x829E1DB4;
	sub_829E18F8(ctx, base);
	// bl 0x829e2058
	ctx.lr = 0x829E1DB8;
	sub_829E2058(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829e1bb8
	ctx.lr = 0x829E1DC0;
	sub_829E1BB8(ctx, base);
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

DEFINE_REX_FUNC(sub_829E4148) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lis r31,-32003
	ctx.r31.s64 = -2097348608;
	// lwz r3,-27680(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + -27680);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x829e4174
	if (cr6.eq) goto loc_829E4174;
	// bl 0x829c8dd0
	ctx.lr = 0x829E416C;
	sub_829C8DD0(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,-27680(r31)
	REX_STORE_U32(ctx.r31.u32 + -27680, ctx.r11.u32);
loc_829E4174:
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

DEFINE_REX_FUNC(sub_829E6958) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// bl 0x829e67a8
	ctx.lr = 0x829E6968;
	sub_829E67A8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x829e6990
	if (!cr6.eq) goto loc_829E6990;
	// bl 0x829e67d0
	ctx.lr = 0x829E6974;
	sub_829E67D0(ctx, base);
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// std r3,-23400(r11)
	REX_STORE_U64(ctx.r11.u32 + -23400, ctx.r3.u64);
	// bl 0x829e6748
	ctx.lr = 0x829E6980;
	sub_829E6748(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_829E6990:
	// lis r11,-31910
	ctx.r11.s64 = -2091253760;
	// lwz r11,9712(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 9712);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x829e69f4
	if (cr6.eq) goto loc_829E69F4;
	// lwz r10,72(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 72);
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq cr6,0x829e69f4
	if (cr6.eq) goto loc_829E69F4;
	// lwz r10,4188(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4188);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x829e69f4
	if (cr6.eq) goto loc_829E69F4;
	// lwz r3,4208(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 4208);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r1,84
	ctx.r4.s64 = ctx.r1.s64 + 84;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x829E69CC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r9,80(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// lwz r8,84(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// extsw r11,r9
	ctx.r11.s64 = ctx.r9.s32;
	// extsw r3,r8
	ctx.r3.s64 = ctx.r8.s32;
	// std r11,-23400(r10)
	REX_STORE_U64(ctx.r10.u32 + -23400, ctx.r11.u64);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_829E69F4:
	// lis r11,-31910
	ctx.r11.s64 = -2091253760;
	// lis r9,-32003
	ctx.r9.s64 = -2097348608;
	// addi r11,r11,9152
	ctx.r11.s64 = ctx.r11.s64 + 9152;
	// lwz r10,440(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 440);
	// lwz r7,432(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 432);
	// extsw r10,r10
	ctx.r10.s64 = ctx.r10.s32;
	// mulli r6,r7,1000
	ctx.r6.s64 = static_cast<i64>(ctx.r7.u64 * static_cast<u64>(1000));
	// std r10,-23400(r9)
	REX_STORE_U64(ctx.r9.u32 + -23400, ctx.r10.u64);
	// extsw r3,r6
	ctx.r3.s64 = ctx.r6.s32;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829FF290) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lfs f0,8(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,4(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f12,f13,f0
	ctx.f12.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// lfs f11,4(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f10,8(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 8);
	ctx.f10.f64 = f64(temp.f32);
	// fmsubs f9,f11,f10,f12
	ctx.f9.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f10.f64, -ctx.f12.f64)));
	// stfs f9,0(r5)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r5.u32 + 0, temp.u32);
	// lfs f8,0(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// lfs f7,8(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 8);
	ctx.f7.f64 = f64(temp.f32);
	// fmuls f6,f8,f7
	ctx.f6.f64 = f64(f32(ctx.f8.f64 * ctx.f7.f64));
	// lfs f5,8(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 8);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f4,0(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 0);
	ctx.f4.f64 = f64(temp.f32);
	// fmsubs f3,f5,f4,f6
	ctx.f3.f64 = f64(f32(std::fma(ctx.f5.f64, ctx.f4.f64, -ctx.f6.f64)));
	// stfs f3,4(r5)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r5.u32 + 4, temp.u32);
	// lfs f2,4(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,0(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// fmuls f0,f2,f1
	ctx.f0.f64 = f64(f32(ctx.f2.f64 * ctx.f1.f64));
	// lfs f13,4(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,0(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// fmsubs f11,f13,f12,f0
	ctx.f11.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f12.f64, -ctx.f0.f64)));
	// stfs f11,8(r5)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r5.u32 + 8, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A02E70) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr1{};
	PPCCRRegister cr6{};
	PPCCRRegister cr7{};
	u32 ea{};
	// std r3,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r3.u64);
	// clrlwi r6,r3,29
	ctx.r6.u64 = ctx.r3.u32 & 0x7;
	// dcbt r0,r4
	// cmplwi r6,0
	cr0.Compare<u32>(ctx.r6.u32, 0, xer);
	// subfic r6,r6,8
	xer.ca = ctx.r6.u32 <= 8;
	ctx.r6.u64 = static_cast<u64>(8) - ctx.r6.u64;
	// beq 0x82a02eb4
	if (cr0.eq) goto loc_82A02EB4;
	// cmplw r5,r6
	cr0.Compare<u32>(ctx.r5.u32, ctx.r6.u32, xer);
	// ble 0x82a02ed0
	if (!cr0.gt) goto loc_82A02ED0;
	// addi r3,r3,-1
	ctx.r3.s64 = ctx.r3.s64 + -1;
	// addi r4,r4,-1
	ctx.r4.s64 = ctx.r4.s64 + -1;
	// subf r5,r6,r5
	ctx.r5.u64 = ctx.r5.u64 - ctx.r6.u64;
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
loc_82A02EA0:
	// lbzu r6,1(r4)
	ea = 1 + ctx.r4.u32;
	ctx.r6.u64 = REX_LOAD_U8(ea);
	ctx.r4.u32 = ea;
	// stbu r6,1(r3)
	ea = 1 + ctx.r3.u32;
	REX_STORE_U8(ea, ctx.r6.u8);
	ctx.r3.u32 = ea;
	// bdnz 0x82a02ea0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A02EA0;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// addi r4,r4,1
	ctx.r4.s64 = ctx.r4.s64 + 1;
loc_82A02EB4:
	// clrlwi r6,r4,29
	ctx.r6.u64 = ctx.r4.u32 & 0x7;
	// cmplwi cr6,r6,4
	cr6.Compare<u32>(ctx.r6.u32, 4, xer);
	// cmplwi cr1,r6,0
	cr1.Compare<u32>(ctx.r6.u32, 0, xer);
	// cmplwi cr7,r5,128
	cr7.Compare<u32>(ctx.r5.u32, 128, xer);
	// beq cr6,0x82a03050
	if (cr6.eq) goto loc_82A03050;
	// bne cr1,0x82a03180
	if (!cr1.eq) goto loc_82A03180;
	// bge cr7,0x82a02f24
	if (!cr7.lt) goto loc_82A02F24;
loc_82A02ED0:
	// dcbtst r0,r3
	// addi r4,r4,-8
	ctx.r4.s64 = ctx.r4.s64 + -8;
	// addi r3,r3,-8
	ctx.r3.s64 = ctx.r3.s64 + -8;
loc_82A02EDC:
	// rlwinm r7,r5,29,28,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 29) & 0xF;
	// clrlwi r6,r5,29
	ctx.r6.u64 = ctx.r5.u32 & 0x7;
	// cmplwi cr1,r7,0
	cr1.Compare<u32>(ctx.r7.u32, 0, xer);
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr1,0x82a02f00
	if (cr1.eq) goto loc_82A02F00;
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
loc_82A02EF4:
	// ldu r7,8(r4)
	ea = 8 + ctx.r4.u32;
	ctx.r7.u64 = REX_LOAD_U64(ea);
	ctx.r4.u32 = ea;
	// stdu r7,8(r3)
	ea = 8 + ctx.r3.u32;
	REX_STORE_U64(ea, ctx.r7.u64);
	ctx.r3.u32 = ea;
	// bdnz 0x82a02ef4
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A02EF4;
loc_82A02F00:
	// beq cr6,0x82a02f1c
	if (cr6.eq) goto loc_82A02F1C;
	// addi r3,r3,7
	ctx.r3.s64 = ctx.r3.s64 + 7;
	// addi r4,r4,7
	ctx.r4.s64 = ctx.r4.s64 + 7;
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
loc_82A02F10:
	// lbzu r7,1(r4)
	ea = 1 + ctx.r4.u32;
	ctx.r7.u64 = REX_LOAD_U8(ea);
	ctx.r4.u32 = ea;
	// stbu r7,1(r3)
	ea = 1 + ctx.r3.u32;
	REX_STORE_U8(ea, ctx.r7.u8);
	ctx.r3.u32 = ea;
	// bdnz 0x82a02f10
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A02F10;
loc_82A02F1C:
	// ld r3,-8(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
loc_82A02F24:
	// clrlwi r6,r3,25
	ctx.r6.u64 = ctx.r3.u32 & 0x7F;
	// addi r3,r3,-8
	ctx.r3.s64 = ctx.r3.s64 + -8;
	// addi r4,r4,-8
	ctx.r4.s64 = ctx.r4.s64 + -8;
	// cmplwi r6,0
	cr0.Compare<u32>(ctx.r6.u32, 0, xer);
	// subfic r6,r6,128
	xer.ca = ctx.r6.u32 <= 128;
	ctx.r6.u64 = static_cast<u64>(128) - ctx.r6.u64;
	// beq 0x82a02f54
	if (cr0.eq) goto loc_82A02F54;
	// rlwinm r7,r6,29,3,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 29) & 0x1FFFFFFF;
	// subf r5,r6,r5
	ctx.r5.u64 = ctx.r5.u64 - ctx.r6.u64;
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
loc_82A02F48:
	// ldu r7,8(r4)
	ea = 8 + ctx.r4.u32;
	ctx.r7.u64 = REX_LOAD_U64(ea);
	ctx.r4.u32 = ea;
	// stdu r7,8(r3)
	ea = 8 + ctx.r3.u32;
	REX_STORE_U64(ea, ctx.r7.u64);
	ctx.r3.u32 = ea;
	// bdnz 0x82a02f48
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A02F48;
loc_82A02F54:
	// rlwinm r6,r5,25,7,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 25) & 0x1FFFFFF;
	// cmplwi r6,0
	cr0.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq 0x82a02edc
	if (cr0.eq) goto loc_82A02EDC;
	// addi r10,r5,127
	ctx.r10.s64 = ctx.r5.s64 + 127;
	// clrlwi r8,r5,25
	ctx.r8.u64 = ctx.r5.u32 & 0x7F;
	// rlwinm r10,r10,25,7,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 25) & 0x1FFFFFF;
	// cmplwi cr1,r8,0
	cr1.Compare<u32>(ctx.r8.u32, 0, xer);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// clrlwi r10,r10,29
	ctx.r10.u64 = ctx.r10.u32 & 0x7;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_82A02F84:
	// dcbt r9,r4
	// addi r9,r9,128
	ctx.r9.s64 = ctx.r9.s64 + 128;
	// bdnz 0x82a02f84
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A02F84;
	// add r12,r4,r5
	ctx.r12.u64 = ctx.r4.u64 + ctx.r5.u64;
	// li r10,8
	ctx.r10.s64 = 8;
	// subf r11,r9,r12
	ctx.r11.u64 = ctx.r12.u64 - ctx.r9.u64;
	// add r12,r3,r5
	ctx.r12.u64 = ctx.r3.u64 + ctx.r5.u64;
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
loc_82A02FA4:
	// ld r6,8(r4)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r4.u32 + 8);
	// ld r7,16(r4)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r4.u32 + 16);
	// ld r8,24(r4)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r4.u32 + 24);
	// std r6,8(r3)
	REX_STORE_U64(ctx.r3.u32 + 8, ctx.r6.u64);
	// ld r6,32(r4)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r4.u32 + 32);
	// std r7,16(r3)
	REX_STORE_U64(ctx.r3.u32 + 16, ctx.r7.u64);
	// ld r7,40(r4)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r4.u32 + 40);
	// std r8,24(r3)
	REX_STORE_U64(ctx.r3.u32 + 24, ctx.r8.u64);
	// ld r8,48(r4)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r4.u32 + 48);
	// std r6,32(r3)
	REX_STORE_U64(ctx.r3.u32 + 32, ctx.r6.u64);
	// ld r6,56(r4)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r4.u32 + 56);
	// std r7,40(r3)
	REX_STORE_U64(ctx.r3.u32 + 40, ctx.r7.u64);
	// ld r7,64(r4)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r4.u32 + 64);
	// std r8,48(r3)
	REX_STORE_U64(ctx.r3.u32 + 48, ctx.r8.u64);
	// ld r8,72(r4)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r4.u32 + 72);
	// std r6,56(r3)
	REX_STORE_U64(ctx.r3.u32 + 56, ctx.r6.u64);
	// ld r6,80(r4)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r4.u32 + 80);
	// std r7,64(r3)
	REX_STORE_U64(ctx.r3.u32 + 64, ctx.r7.u64);
	// ld r7,88(r4)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r4.u32 + 88);
	// std r8,72(r3)
	REX_STORE_U64(ctx.r3.u32 + 72, ctx.r8.u64);
	// ld r8,96(r4)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r4.u32 + 96);
	// std r6,80(r3)
	REX_STORE_U64(ctx.r3.u32 + 80, ctx.r6.u64);
	// ld r6,104(r4)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r4.u32 + 104);
	// std r7,88(r3)
	REX_STORE_U64(ctx.r3.u32 + 88, ctx.r7.u64);
	// ld r7,112(r4)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r4.u32 + 112);
	// std r8,96(r3)
	REX_STORE_U64(ctx.r3.u32 + 96, ctx.r8.u64);
	// ld r8,120(r4)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r4.u32 + 120);
	// std r6,104(r3)
	REX_STORE_U64(ctx.r3.u32 + 104, ctx.r6.u64);
	// ldu r6,128(r4)
	ea = 128 + ctx.r4.u32;
	ctx.r6.u64 = REX_LOAD_U64(ea);
	ctx.r4.u32 = ea;
	// std r7,112(r3)
	REX_STORE_U64(ctx.r3.u32 + 112, ctx.r7.u64);
	// std r8,120(r3)
	REX_STORE_U64(ctx.r3.u32 + 120, ctx.r8.u64);
	// stdu r6,128(r3)
	ea = 128 + ctx.r3.u32;
	REX_STORE_U64(ea, ctx.r6.u64);
	ctx.r3.u32 = ea;
	// cmplw r4,r11
	cr0.Compare<u32>(ctx.r4.u32, ctx.r11.u32, xer);
	// bge 0x82a03038
	if (!cr0.lt) goto loc_82A03038;
	// dcbt r9,r4
	// bdnz 0x82a02fa4
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A02FA4;
loc_82A03034:
	// b 0x82a03034
	goto loc_82A03034;
loc_82A03038:
	// beq cr1,0x82a03048
	if (cr1.eq) goto loc_82A03048;
	// li r8,-1
	ctx.r8.s64 = -1;
	// dcbtst r8,r12
	// cmplwi cr1,r8,0
	cr1.Compare<u32>(ctx.r8.u32, 0, xer);
loc_82A03048:
	// bdnz 0x82a02fa4
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A02FA4;
	// b 0x82a02edc
	goto loc_82A02EDC;
loc_82A03050:
	// addi r4,r4,-4
	ctx.r4.s64 = ctx.r4.s64 + -4;
	// bge cr7,0x82a030a8
	if (!cr7.lt) goto loc_82A030A8;
	// dcbtst r0,r3
	// addi r3,r3,-4
	ctx.r3.s64 = ctx.r3.s64 + -4;
loc_82A03060:
	// rlwinm r7,r5,30,27,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 30) & 0x1F;
	// clrlwi r6,r5,30
	ctx.r6.u64 = ctx.r5.u32 & 0x3;
	// cmplwi cr1,r7,0
	cr1.Compare<u32>(ctx.r7.u32, 0, xer);
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr1,0x82a03084
	if (cr1.eq) goto loc_82A03084;
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
loc_82A03078:
	// lwzu r7,4(r4)
	ea = 4 + ctx.r4.u32;
	ctx.r7.u64 = REX_LOAD_U32(ea);
	ctx.r4.u32 = ea;
	// stwu r7,4(r3)
	ea = 4 + ctx.r3.u32;
	REX_STORE_U32(ea, ctx.r7.u32);
	ctx.r3.u32 = ea;
	// bdnz 0x82a03078
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A03078;
loc_82A03084:
	// beq cr6,0x82a030a0
	if (cr6.eq) goto loc_82A030A0;
	// addi r3,r3,3
	ctx.r3.s64 = ctx.r3.s64 + 3;
	// addi r4,r4,3
	ctx.r4.s64 = ctx.r4.s64 + 3;
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
loc_82A03094:
	// lbzu r7,1(r4)
	ea = 1 + ctx.r4.u32;
	ctx.r7.u64 = REX_LOAD_U8(ea);
	ctx.r4.u32 = ea;
	// stbu r7,1(r3)
	ea = 1 + ctx.r3.u32;
	REX_STORE_U8(ea, ctx.r7.u8);
	ctx.r3.u32 = ea;
	// bdnz 0x82a03094
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A03094;
loc_82A030A0:
	// ld r3,-8(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
loc_82A030A8:
	// clrlwi r6,r3,25
	ctx.r6.u64 = ctx.r3.u32 & 0x7F;
	// addi r3,r3,-4
	ctx.r3.s64 = ctx.r3.s64 + -4;
	// cmplwi r6,0
	cr0.Compare<u32>(ctx.r6.u32, 0, xer);
	// subfic r6,r6,128
	xer.ca = ctx.r6.u32 <= 128;
	ctx.r6.u64 = static_cast<u64>(128) - ctx.r6.u64;
	// beq 0x82a030d4
	if (cr0.eq) goto loc_82A030D4;
	// rlwinm r7,r6,30,2,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 30) & 0x3FFFFFFF;
	// subf r5,r6,r5
	ctx.r5.u64 = ctx.r5.u64 - ctx.r6.u64;
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
loc_82A030C8:
	// lwzu r7,4(r4)
	ea = 4 + ctx.r4.u32;
	ctx.r7.u64 = REX_LOAD_U32(ea);
	ctx.r4.u32 = ea;
	// stwu r7,4(r3)
	ea = 4 + ctx.r3.u32;
	REX_STORE_U32(ea, ctx.r7.u32);
	ctx.r3.u32 = ea;
	// bdnz 0x82a030c8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A030C8;
loc_82A030D4:
	// rlwinm r6,r5,25,7,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 25) & 0x1FFFFFF;
	// cmplwi r6,0
	cr0.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq 0x82a03060
	if (cr0.eq) goto loc_82A03060;
	// addi r10,r5,127
	ctx.r10.s64 = ctx.r5.s64 + 127;
	// clrlwi r8,r5,25
	ctx.r8.u64 = ctx.r5.u32 & 0x7F;
	// rlwinm r10,r10,25,7,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 25) & 0x1FFFFFF;
	// cmplwi cr1,r8,0
	cr1.Compare<u32>(ctx.r8.u32, 0, xer);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// clrlwi r10,r10,29
	ctx.r10.u64 = ctx.r10.u32 & 0x7;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// li r9,4
	ctx.r9.s64 = 4;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_82A03104:
	// dcbt r9,r4
	// addi r9,r9,128
	ctx.r9.s64 = ctx.r9.s64 + 128;
	// bdnz 0x82a03104
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A03104;
	// add r12,r4,r5
	ctx.r12.u64 = ctx.r4.u64 + ctx.r5.u64;
	// li r10,8
	ctx.r10.s64 = 8;
	// subf r11,r9,r12
	ctx.r11.u64 = ctx.r12.u64 - ctx.r9.u64;
	// add r12,r3,r5
	ctx.r12.u64 = ctx.r3.u64 + ctx.r5.u64;
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
loc_82A03124:
	// li r6,8
	ctx.r6.s64 = 8;
loc_82A03128:
	// addi r6,r6,-1
	ctx.r6.s64 = ctx.r6.s64 + -1;
	// lwz r0,4(r4)
	ctx.r0.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
	// lwz r7,8(r4)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r4.u32 + 8);
	// lwz r8,12(r4)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r4.u32 + 12);
	// cmplwi r6,0
	cr0.Compare<u32>(ctx.r6.u32, 0, xer);
	// stw r0,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r0.u32);
	// lwzu r0,16(r4)
	ea = 16 + ctx.r4.u32;
	ctx.r0.u64 = REX_LOAD_U32(ea);
	ctx.r4.u32 = ea;
	// stw r7,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r7.u32);
	// stw r8,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r8.u32);
	// stwu r0,16(r3)
	ea = 16 + ctx.r3.u32;
	REX_STORE_U32(ea, ctx.r0.u32);
	ctx.r3.u32 = ea;
	// bne 0x82a03128
	if (!cr0.eq) goto loc_82A03128;
	// cmplw r4,r11
	cr0.Compare<u32>(ctx.r4.u32, ctx.r11.u32, xer);
	// bge 0x82a03168
	if (!cr0.lt) goto loc_82A03168;
	// dcbt r9,r4
	// bdnz 0x82a03124
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A03124;
loc_82A03164:
	// b 0x82a03164
	goto loc_82A03164;
loc_82A03168:
	// beq cr1,0x82a03178
	if (cr1.eq) goto loc_82A03178;
	// li r8,-1
	ctx.r8.s64 = -1;
	// dcbtst r8,r12
	// cmplwi cr1,r8,0
	cr1.Compare<u32>(ctx.r8.u32, 0, xer);
loc_82A03178:
	// bdnz 0x82a03124
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A03124;
	// b 0x82a03060
	goto loc_82A03060;
loc_82A03180:
	// addi r4,r4,-1
	ctx.r4.s64 = ctx.r4.s64 + -1;
	// bge cr7,0x82a031b4
	if (!cr7.lt) goto loc_82A031B4;
	// dcbtst r0,r3
	// addi r3,r3,-1
	ctx.r3.s64 = ctx.r3.s64 + -1;
loc_82A03190:
	// clrlwi r6,r5,25
	ctx.r6.u64 = ctx.r5.u32 & 0x7F;
	// cmplwi r6,0
	cr0.Compare<u32>(ctx.r6.u32, 0, xer);
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
	// beq 0x82a031ac
	if (cr0.eq) goto loc_82A031AC;
loc_82A031A0:
	// lbzu r6,1(r4)
	ea = 1 + ctx.r4.u32;
	ctx.r6.u64 = REX_LOAD_U8(ea);
	ctx.r4.u32 = ea;
	// stbu r6,1(r3)
	ea = 1 + ctx.r3.u32;
	REX_STORE_U8(ea, ctx.r6.u8);
	ctx.r3.u32 = ea;
	// bdnz 0x82a031a0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A031A0;
loc_82A031AC:
	// ld r3,-8(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
loc_82A031B4:
	// clrlwi r6,r3,25
	ctx.r6.u64 = ctx.r3.u32 & 0x7F;
	// addi r3,r3,-1
	ctx.r3.s64 = ctx.r3.s64 + -1;
	// cmplwi r6,0
	cr0.Compare<u32>(ctx.r6.u32, 0, xer);
	// subfic r6,r6,128
	xer.ca = ctx.r6.u32 <= 128;
	ctx.r6.u64 = static_cast<u64>(128) - ctx.r6.u64;
	// beq 0x82a031dc
	if (cr0.eq) goto loc_82A031DC;
	// subf r5,r6,r5
	ctx.r5.u64 = ctx.r5.u64 - ctx.r6.u64;
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
loc_82A031D0:
	// lbzu r6,1(r4)
	ea = 1 + ctx.r4.u32;
	ctx.r6.u64 = REX_LOAD_U8(ea);
	ctx.r4.u32 = ea;
	// stbu r6,1(r3)
	ea = 1 + ctx.r3.u32;
	REX_STORE_U8(ea, ctx.r6.u8);
	ctx.r3.u32 = ea;
	// bdnz 0x82a031d0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A031D0;
loc_82A031DC:
	// rlwinm r6,r5,25,7,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 25) & 0x1FFFFFF;
	// cmplwi r6,0
	cr0.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq 0x82a03190
	if (cr0.eq) goto loc_82A03190;
	// addi r10,r5,127
	ctx.r10.s64 = ctx.r5.s64 + 127;
	// clrlwi r8,r5,25
	ctx.r8.u64 = ctx.r5.u32 & 0x7F;
	// rlwinm r10,r10,25,7,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 25) & 0x1FFFFFF;
	// cmplwi cr1,r8,0
	cr1.Compare<u32>(ctx.r8.u32, 0, xer);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// clrlwi r10,r10,29
	ctx.r10.u64 = ctx.r10.u32 & 0x7;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// li r9,1
	ctx.r9.s64 = 1;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_82A0320C:
	// dcbt r9,r4
	// addi r9,r9,128
	ctx.r9.s64 = ctx.r9.s64 + 128;
	// bdnz 0x82a0320c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A0320C;
	// add r12,r4,r5
	ctx.r12.u64 = ctx.r4.u64 + ctx.r5.u64;
	// li r10,1
	ctx.r10.s64 = 1;
	// subf r11,r9,r12
	ctx.r11.u64 = ctx.r12.u64 - ctx.r9.u64;
	// add r12,r3,r5
	ctx.r12.u64 = ctx.r3.u64 + ctx.r5.u64;
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
loc_82A0322C:
	// li r6,32
	ctx.r6.s64 = 32;
loc_82A03230:
	// lbz r7,4(r4)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r4.u32 + 4);
	// lbz r8,3(r4)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r4.u32 + 3);
	// addi r6,r6,-1
	ctx.r6.s64 = ctx.r6.s64 + -1;
	// rlwimi r7,r8,8,16,23
	ctx.r7.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 8) & 0xFF00) | (ctx.r7.u64 & 0xFFFFFFFFFFFF00FF);
	// lbz r9,2(r4)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r4.u32 + 2);
	// cmplwi r6,0
	cr0.Compare<u32>(ctx.r6.u32, 0, xer);
	// rlwimi r7,r9,16,8,15
	ctx.r7.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 16) & 0xFF0000) | (ctx.r7.u64 & 0xFFFFFFFFFF00FFFF);
	// lbz r10,1(r4)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r4.u32 + 1);
	// addi r4,r4,4
	ctx.r4.s64 = ctx.r4.s64 + 4;
	// rlwimi r7,r10,24,0,7
	ctx.r7.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFF000000) | (ctx.r7.u64 & 0xFFFFFFFF00FFFFFF);
	// stw r7,1(r3)
	REX_STORE_U32(ctx.r3.u32 + 1, ctx.r7.u32);
	// addi r3,r3,4
	ctx.r3.s64 = ctx.r3.s64 + 4;
	// bne 0x82a03230
	if (!cr0.eq) goto loc_82A03230;
	// cmplw r4,r11
	cr0.Compare<u32>(ctx.r4.u32, ctx.r11.u32, xer);
	// bge 0x82a03278
	if (!cr0.lt) goto loc_82A03278;
	// dcbt r9,r4
	// bdnz 0x82a0322c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A0322C;
loc_82A03274:
	// b 0x82a03274
	goto loc_82A03274;
loc_82A03278:
	// beq cr1,0x82a03288
	if (cr1.eq) goto loc_82A03288;
	// li r8,-1
	ctx.r8.s64 = -1;
	// dcbtst r8,r12
	// cmplwi cr1,r8,0
	cr1.Compare<u32>(ctx.r8.u32, 0, xer);
loc_82A03288:
	// bdnz 0x82a0322c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A0322C;
	// b 0x82a03190
	goto loc_82A03190;
}

DEFINE_REX_FUNC(sub_82A17FD0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32049
	ctx.r11.s64 = -2100363264;
	// lis r10,-32011
	ctx.r10.s64 = -2097872896;
	// addi r11,r11,-22420
	ctx.r11.s64 = ctx.r11.s64 + -22420;
	// addi r10,r10,12008
	ctx.r10.s64 = ctx.r10.s64 + 12008;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r9,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r9.u32);
	// lwz r9,8(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r9,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r9.u32);
	// lwz r9,12(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r9,24(r10)
	REX_STORE_U32(ctx.r10.u32 + 24, ctx.r9.u32);
	// lwz r9,16(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// stw r9,32(r10)
	REX_STORE_U32(ctx.r10.u32 + 32, ctx.r9.u32);
	// lwz r9,20(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// stw r9,40(r10)
	REX_STORE_U32(ctx.r10.u32 + 40, ctx.r9.u32);
	// lwz r9,24(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// stw r9,48(r10)
	REX_STORE_U32(ctx.r10.u32 + 48, ctx.r9.u32);
	// lwz r9,28(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// lwz r11,32(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// stw r9,56(r10)
	REX_STORE_U32(ctx.r10.u32 + 56, ctx.r9.u32);
	// stw r11,64(r10)
	REX_STORE_U32(ctx.r10.u32 + 64, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A1A180) {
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
	// addi r11,r11,-29088
	ctx.r11.s64 = ctx.r11.s64 + -29088;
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

DEFINE_REX_FUNC(sub_82A1D7D0) {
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
	// addi r11,r11,-12064
	ctx.r11.s64 = ctx.r11.s64 + -12064;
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

DEFINE_REX_FUNC(sub_82A21120) {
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
	// addi r11,r11,5888
	ctx.r11.s64 = ctx.r11.s64 + 5888;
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

DEFINE_REX_FUNC(sub_82A24DA8) {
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
	// addi r11,r11,23936
	ctx.r11.s64 = ctx.r11.s64 + 23936;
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

DEFINE_REX_FUNC(sub_82A28BD8) {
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
	// addi r11,r11,-22560
	ctx.r11.s64 = ctx.r11.s64 + -22560;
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

DEFINE_REX_FUNC(sub_82A2CB58) {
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
	// addi r11,r11,-2336
	ctx.r11.s64 = ctx.r11.s64 + -2336;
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

DEFINE_REX_FUNC(sub_82A30A18) {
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
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r6,r1,-28
	ctx.r6.s64 = ctx.r1.s64 + -28;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// lfs f0,-8712(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -8712);
	ctx.f0.f64 = f64(temp.f32);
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
	// addi r11,r11,16768
	ctx.r11.s64 = ctx.r11.s64 + 16768;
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

DEFINE_REX_FUNC(sub_82A34F18) {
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
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,-26944
	ctx.r11.s64 = ctx.r11.s64 + -26944;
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

DEFINE_REX_FUNC(sub_82A39AE0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// li r10,47
	ctx.r10.s64 = 47;
	// addi r11,r11,-592
	ctx.r11.s64 = ctx.r11.s64 + -592;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r11,r11,144
	ctx.r11.s64 = ctx.r11.s64 + 144;
loc_82A39AF4:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stw r9,-80(r11)
	REX_STORE_U32(ctx.r11.u32 + -80, ctx.r9.u32);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// stw r9,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r9.u32);
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// addi r11,r11,160
	ctx.r11.s64 = ctx.r11.s64 + 160;
	// bge cr6,0x82a39af4
	if (!cr6.lt) goto loc_82A39AF4;
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-24528
	ctx.r3.s64 = ctx.r11.s64 + -24528;
	// b 0x829ffb20
	REX_MUSTTAIL return sub_829FFB20(ctx, base);
}

DEFINE_REX_FUNC(sub_82A3BB68) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// addi r11,r11,21444
	ctx.r11.s64 = ctx.r11.s64 + 21444;
	// lfs f13,-32604(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -32604);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f12,-48(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -48);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// fmadds f0,f0,f13,f12
	ctx.f0.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f13.f64, ctx.f12.f64)));
	// stfs f0,-2948(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -2948, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A3CFB0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// lfs f0,-2384(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2384);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f13,24640(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24640);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,-2284(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -2284, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A3EAB0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r3,r11,2704
	ctx.r3.s64 = ctx.r11.s64 + 2704;
	// b 0x82311e68
	REX_MUSTTAIL return sub_82311E68(ctx, base);
}

DEFINE_REX_FUNC(sub_82A3F918) {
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
	// lfs f0,-5492(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5492);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-5496(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5496);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,30096
	ctx.r11.s64 = ctx.r11.s64 + 30096;
	// lfs f0,-5488(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -5488);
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

DEFINE_REX_FUNC(sub_82A44270) {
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
	// addi r11,r11,-16016
	ctx.r11.s64 = ctx.r11.s64 + -16016;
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

DEFINE_REX_FUNC(sub_82A48E78) {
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
	// addi r11,r11,3728
	ctx.r11.s64 = ctx.r11.s64 + 3728;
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

DEFINE_REX_FUNC(sub_82A4DA60) {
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
	// addi r11,r11,24016
	ctx.r11.s64 = ctx.r11.s64 + 24016;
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

DEFINE_REX_FUNC(sub_82A605C0) {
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
	// addi r11,r11,-464
	ctx.r11.s64 = ctx.r11.s64 + -464;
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

DEFINE_REX_FUNC(sub_82A68078) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82A68080;
	__savegprlr_27(ctx, base);
	// stfd f30,-64(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -64, ctx.f30.u64);
	// stfd f31,-56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -56, ctx.f31.u64);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r30,r11,-32336
	ctx.r30.s64 = ctx.r11.s64 + -32336;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f5,-7276(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -7276);
	ctx.f5.f64 = f64(temp.f32);
	// lis r10,-32010
	ctx.r10.s64 = -2097807360;
	// li r27,13
	ctx.r27.s64 = 13;
	// addi r29,r10,4032
	ctx.r29.s64 = ctx.r10.s64 + 4032;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// lfs f13,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// fmr f6,f13
	ctx.f6.f64 = ctx.f13.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// addi r11,r11,-16112
	ctx.r11.s64 = ctx.r11.s64 + -16112;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// lfs f9,-1332(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -1332);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fmr f3,f9
	ctx.f3.f64 = ctx.f9.f64;
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// lfs f12,-1336(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -1336);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fmr f2,f12
	ctx.f2.f64 = ctx.f12.f64;
	// lfs f8,-1340(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -1340);
	ctx.f8.f64 = f64(temp.f32);
	// lis r10,-31929
	ctx.r10.s64 = -2092498944;
	// fmr f1,f8
	ctx.f1.f64 = ctx.f8.f64;
	// addi r28,r10,240
	ctx.r28.s64 = ctx.r10.s64 + 240;
	// li r10,431
	ctx.r10.s64 = 431;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82563b58
	ctx.lr = 0x82A68114;
	sub_82563B58(ctx, base);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// addi r3,r28,128
	ctx.r3.s64 = ctx.r28.s64 + 128;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r11,r11,18592
	ctx.r11.s64 = ctx.r11.s64 + 18592;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// lfs f11,-1344(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -1344);
	ctx.f11.f64 = f64(temp.f32);
	// li r10,432
	ctx.r10.s64 = 432;
	// fmr f2,f11
	ctx.f2.f64 = ctx.f11.f64;
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A68154;
	sub_82563B58(ctx, base);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r3,r28,256
	ctx.r3.s64 = ctx.r28.s64 + 256;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// addi r11,r11,32464
	ctx.r11.s64 = ctx.r11.s64 + 32464;
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// lfs f10,-1348(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -1348);
	ctx.f10.f64 = f64(temp.f32);
	// li r10,433
	ctx.r10.s64 = 433;
	// fmr f2,f10
	ctx.f2.f64 = ctx.f10.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A68194;
	sub_82563B58(ctx, base);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// addi r11,r11,-18128
	ctx.r11.s64 = ctx.r11.s64 + -18128;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// fmr f2,f12
	ctx.f2.f64 = ctx.f12.f64;
	// lfs f5,-7272(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -7272);
	ctx.f5.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f7,-1352(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -1352);
	ctx.f7.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fmr f3,f7
	ctx.f3.f64 = ctx.f7.f64;
	// lfs f31,-1356(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -1356);
	ctx.f31.f64 = f64(temp.f32);
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// li r10,434
	ctx.r10.s64 = 434;
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// addi r3,r28,384
	ctx.r3.s64 = ctx.r28.s64 + 384;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A681EC;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// li r10,435
	ctx.r10.s64 = 435;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r11,r11,-7968
	ctx.r11.s64 = ctx.r11.s64 + -7968;
	// fmr f2,f11
	ctx.f2.f64 = ctx.f11.f64;
	// addi r3,r28,512
	ctx.r3.s64 = ctx.r28.s64 + 512;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A68224;
	sub_82563B58(ctx, base);
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// li r10,436
	ctx.r10.s64 = 436;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r11,r11,9200
	ctx.r11.s64 = ctx.r11.s64 + 9200;
	// fmr f2,f10
	ctx.f2.f64 = ctx.f10.f64;
	// addi r3,r28,640
	ctx.r3.s64 = ctx.r28.s64 + 640;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A6825C;
	sub_82563B58(ctx, base);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// addi r3,r28,768
	ctx.r3.s64 = ctx.r28.s64 + 768;
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// addi r11,r11,20608
	ctx.r11.s64 = ctx.r11.s64 + 20608;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// lfs f5,-10500(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10500);
	ctx.f5.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fmr f2,f12
	ctx.f2.f64 = ctx.f12.f64;
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// fmr f1,f9
	ctx.f1.f64 = ctx.f9.f64;
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// lfs f30,-1360(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -1360);
	ctx.f30.f64 = f64(temp.f32);
	// li r10,437
	ctx.r10.s64 = 437;
	// fmr f3,f30
	ctx.f3.f64 = ctx.f30.f64;
	// bl 0x82563b58
	ctx.lr = 0x82A682AC;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// li r10,438
	ctx.r10.s64 = 438;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// addi r11,r11,-24480
	ctx.r11.s64 = ctx.r11.s64 + -24480;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r3,r28,896
	ctx.r3.s64 = ctx.r28.s64 + 896;
	// fmr f2,f11
	ctx.f2.f64 = ctx.f11.f64;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A682E4;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// addi r11,r11,-22256
	ctx.r11.s64 = ctx.r11.s64 + -22256;
	// fmr f2,f10
	ctx.f2.f64 = ctx.f10.f64;
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// li r10,439
	ctx.r10.s64 = 439;
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// addi r3,r28,1024
	ctx.r3.s64 = ctx.r28.s64 + 1024;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A6831C;
	sub_82563B58(ctx, base);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// addi r3,r28,1152
	ctx.r3.s64 = ctx.r28.s64 + 1152;
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// addi r11,r11,-14080
	ctx.r11.s64 = ctx.r11.s64 + -14080;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// lfs f5,-10504(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10504);
	ctx.f5.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// fmr f2,f12
	ctx.f2.f64 = ctx.f12.f64;
	// fmr f1,f7
	ctx.f1.f64 = ctx.f7.f64;
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// lfs f3,-1364(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -1364);
	ctx.f3.f64 = f64(temp.f32);
	// li r10,440
	ctx.r10.s64 = 440;
	// bl 0x82563b58
	ctx.lr = 0x82A68368;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// li r10,441
	ctx.r10.s64 = 441;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// addi r11,r11,-5824
	ctx.r11.s64 = ctx.r11.s64 + -5824;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r3,r28,1280
	ctx.r3.s64 = ctx.r28.s64 + 1280;
	// fmr f2,f11
	ctx.f2.f64 = ctx.f11.f64;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A683A0;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// li r10,442
	ctx.r10.s64 = 442;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r11,r11,-12064
	ctx.r11.s64 = ctx.r11.s64 + -12064;
	// fmr f2,f10
	ctx.f2.f64 = ctx.f10.f64;
	// addi r3,r28,1408
	ctx.r3.s64 = ctx.r28.s64 + 1408;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A683D8;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// li r10,443
	ctx.r10.s64 = 443;
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// addi r11,r11,-29040
	ctx.r11.s64 = ctx.r11.s64 + -29040;
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// addi r3,r28,1536
	ctx.r3.s64 = ctx.r28.s64 + 1536;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// fmr f2,f12
	ctx.f2.f64 = ctx.f12.f64;
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// lfs f5,-10508(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10508);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f9,-1368(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -1368);
	ctx.f9.f64 = f64(temp.f32);
	// fmr f3,f9
	ctx.f3.f64 = ctx.f9.f64;
	// bl 0x82563b58
	ctx.lr = 0x82A68428;
	sub_82563B58(ctx, base);
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// addi r11,r11,11232
	ctx.r11.s64 = ctx.r11.s64 + 11232;
	// fmr f2,f11
	ctx.f2.f64 = ctx.f11.f64;
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// li r10,444
	ctx.r10.s64 = 444;
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// addi r3,r28,1664
	ctx.r3.s64 = ctx.r28.s64 + 1664;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A68460;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// li r10,445
	ctx.r10.s64 = 445;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r11,r11,6032
	ctx.r11.s64 = ctx.r11.s64 + 6032;
	// fmr f2,f10
	ctx.f2.f64 = ctx.f10.f64;
	// addi r3,r28,1792
	ctx.r3.s64 = ctx.r28.s64 + 1792;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A68498;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// li r10,446
	ctx.r10.s64 = 446;
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// addi r11,r11,3312
	ctx.r11.s64 = ctx.r11.s64 + 3312;
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// addi r3,r28,1920
	ctx.r3.s64 = ctx.r28.s64 + 1920;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// fmr f2,f12
	ctx.f2.f64 = ctx.f12.f64;
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f5,-10512(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10512);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f7,-1372(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -1372);
	ctx.f7.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmr f3,f7
	ctx.f3.f64 = ctx.f7.f64;
	// lfs f1,-1376(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -1376);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82563b58
	ctx.lr = 0x82A684EC;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// li r10,447
	ctx.r10.s64 = 447;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r11,r11,-1776
	ctx.r11.s64 = ctx.r11.s64 + -1776;
	// fmr f2,f11
	ctx.f2.f64 = ctx.f11.f64;
	// addi r3,r28,2048
	ctx.r3.s64 = ctx.r28.s64 + 2048;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A68524;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// li r10,448
	ctx.r10.s64 = 448;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r11,r11,-10000
	ctx.r11.s64 = ctx.r11.s64 + -10000;
	// fmr f2,f10
	ctx.f2.f64 = ctx.f10.f64;
	// addi r3,r28,2176
	ctx.r3.s64 = ctx.r28.s64 + 2176;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A6855C;
	sub_82563B58(ctx, base);
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r11,r11,13248
	ctx.r11.s64 = ctx.r11.s64 + 13248;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// fmr f3,f8
	ctx.f3.f64 = ctx.f8.f64;
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// fmr f2,f12
	ctx.f2.f64 = ctx.f12.f64;
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// fmr f1,f9
	ctx.f1.f64 = ctx.f9.f64;
	// lfs f5,-10516(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10516);
	ctx.f5.f64 = f64(temp.f32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// li r10,449
	ctx.r10.s64 = 449;
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// addi r3,r28,2304
	ctx.r3.s64 = ctx.r28.s64 + 2304;
	// bl 0x82563b58
	ctx.lr = 0x82A685A4;
	sub_82563B58(ctx, base);
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// li r10,450
	ctx.r10.s64 = 450;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// addi r11,r11,22624
	ctx.r11.s64 = ctx.r11.s64 + 22624;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r3,r28,2432
	ctx.r3.s64 = ctx.r28.s64 + 2432;
	// fmr f2,f11
	ctx.f2.f64 = ctx.f11.f64;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A685DC;
	sub_82563B58(ctx, base);
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// li r10,451
	ctx.r10.s64 = 451;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r11,r11,15264
	ctx.r11.s64 = ctx.r11.s64 + 15264;
	// fmr f2,f10
	ctx.f2.f64 = ctx.f10.f64;
	// addi r3,r28,2560
	ctx.r3.s64 = ctx.r28.s64 + 2560;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A68614;
	sub_82563B58(ctx, base);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r3,r28,2688
	ctx.r3.s64 = ctx.r28.s64 + 2688;
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// addi r11,r11,-20240
	ctx.r11.s64 = ctx.r11.s64 + -20240;
	// fmr f2,f12
	ctx.f2.f64 = ctx.f12.f64;
	// fmr f1,f7
	ctx.f1.f64 = ctx.f7.f64;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// lfs f5,-10520(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10520);
	ctx.f5.f64 = f64(temp.f32);
	// li r10,452
	ctx.r10.s64 = 452;
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A6865C;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// li r10,453
	ctx.r10.s64 = 453;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r11,r11,-31056
	ctx.r11.s64 = ctx.r11.s64 + -31056;
	// fmr f2,f11
	ctx.f2.f64 = ctx.f11.f64;
	// addi r3,r28,2816
	ctx.r3.s64 = ctx.r28.s64 + 2816;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A68694;
	sub_82563B58(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// fmr f6,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = ctx.f13.f64;
	// li r10,454
	ctx.r10.s64 = 454;
	// fmr f4,f13
	ctx.f4.f64 = ctx.f13.f64;
	// addi r11,r11,-3792
	ctx.r11.s64 = ctx.r11.s64 + -3792;
	// fmr f2,f10
	ctx.f2.f64 = ctx.f10.f64;
	// addi r3,r28,2944
	ctx.r3.s64 = ctx.r28.s64 + 2944;
	// stw r31,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r31.u32);
	// stw r31,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r31.u32);
	// stw r27,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r27.u32);
	// stw r30,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r30.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// bl 0x82563b58
	ctx.lr = 0x82A686CC;
	sub_82563B58(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-21208
	ctx.r3.s64 = ctx.r11.s64 + -21208;
	// bl 0x829ffb20
	ctx.lr = 0x82A686D8;
	sub_829FFB20(ctx, base);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f30,-64(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// lfd f31,-56(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82ACE220) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// li r9,-1
	ctx.r9.s64 = -1;
	// addi r10,r11,-2160
	ctx.r10.s64 = ctx.r11.s64 + -2160;
	// lis r11,-31919
	ctx.r11.s64 = -2091843584;
	// addi r11,r11,1920
	ctx.r11.s64 = ctx.r11.s64 + 1920;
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

DEFINE_REX_FUNC(sub_82AD2F58) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de0
	ctx.lr = 0x82AD2F60;
	__savegprlr_22(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31919
	ctx.r11.s64 = -2091843584;
	// li r22,4
	ctx.r22.s64 = 4;
	// addi r11,r11,-1184
	ctx.r11.s64 = ctx.r11.s64 + -1184;
	// mr r28,r22
	ctx.r28.u64 = ctx.r22.u64;
	// addi r31,r11,16
	ctx.r31.s64 = ctx.r11.s64 + 16;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// li r27,1
	ctx.r27.s64 = 1;
	// addi r26,r11,-14536
	ctx.r26.s64 = ctx.r11.s64 + -14536;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// addi r25,r11,-18784
	ctx.r25.s64 = ctx.r11.s64 + -18784;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// addi r24,r11,-14840
	ctx.r24.s64 = ctx.r11.s64 + -14840;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// addi r23,r11,-14872
	ctx.r23.s64 = ctx.r11.s64 + -14872;
loc_82AD2F9C:
	// addi r30,r31,-16
	ctx.r30.s64 = ctx.r31.s64 + -16;
	// stw r27,-8(r31)
	REX_STORE_U32(ctx.r31.u32 + -8, ctx.r27.u32);
	// addi r29,r31,-12
	ctx.r29.s64 = ctx.r31.s64 + -12;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r25,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r25.u32);
	// stw r27,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r27.u32);
	// bl 0x82580c18
	ctx.lr = 0x82AD2FB8;
	sub_82580C18(ctx, base);
	// addi r28,r28,-1
	ctx.r28.s64 = ctx.r28.s64 + -1;
	// stw r26,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r26.u32);
	// stw r24,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r24.u32);
	// addi r31,r31,128
	ctx.r31.s64 = ctx.r31.s64 + 128;
	// stw r23,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r23.u32);
	// cmpwi cr6,r28,0
	cr6.Compare<i32>(ctx.r28.s32, 0, xer);
	// stw r22,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r22.u32);
	// bge cr6,0x82ad2f9c
	if (!cr6.lt) goto loc_82AD2F9C;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e30
	__restgprlr_22(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82AD8448) {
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
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// lfs f0,28128(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 28128);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31919
	ctx.r11.s64 = -2091843584;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// addi r11,r11,11600
	ctx.r11.s64 = ctx.r11.s64 + 11600;
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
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
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82ADC070) {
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
	// lfs f0,15372(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 15372);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,14408(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 14408);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lfs f0,15368(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 15368);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31919
	ctx.r11.s64 = -2091843584;
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,11664
	ctx.r11.s64 = ctx.r11.s64 + 11664;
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

DEFINE_REX_FUNC(sub_82ADFCD8) {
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
	// lfs f13,-14364(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14364);
	ctx.f13.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r11,-31919
	ctx.r11.s64 = -2091843584;
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// stfs f13,-24(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,17872
	ctx.r11.s64 = ctx.r11.s64 + 17872;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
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
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82AE8100) {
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
	// lfs f13,-14348(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14348);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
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
	// stfs f0,-36(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lfs f0,17452(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 17452);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f0,-40(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// addi r9,r11,-24120
	ctx.r9.s64 = ctx.r11.s64 + -24120;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,17472(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 17472);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stfs f0,-44(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, temp.u32);
	// addi r8,r11,-7376
	ctx.r8.s64 = ctx.r11.s64 + -7376;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,17468(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 17468);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32017
	ctx.r11.s64 = -2098266112;
	// stfs f0,-48(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r11,10592
	ctx.r7.s64 = ctx.r11.s64 + 10592;
	// lvlx v8,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r11,-31918
	ctx.r11.s64 = -2091778048;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,29392
	ctx.r11.s64 = ctx.r11.s64 + 29392;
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
	// li r9,17
	ctx.r9.s64 = 17;
	// stw r9,84(r11)
	REX_STORE_U32(ctx.r11.u32 + 84, ctx.r9.u32);
	// lis r9,-32251
	ctx.r9.s64 = -2113601536;
	// lfs f0,-400(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// li r9,264
	ctx.r9.s64 = 264;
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

DEFINE_REX_FUNC(sub_82AF1580) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82AF1588;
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
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// stfs f0,-56(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// addi r6,r1,-64
	ctx.r6.s64 = ctx.r1.s64 + -64;
	// stfs f0,-64(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// addi r5,r1,-60
	ctx.r5.s64 = ctx.r1.s64 + -60;
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// addi r4,r1,-56
	ctx.r4.s64 = ctx.r1.s64 + -56;
	// addi r3,r1,-52
	ctx.r3.s64 = ctx.r1.s64 + -52;
	// lfs f13,27252(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 27252);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-60(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// addi r31,r1,-64
	ctx.r31.s64 = ctx.r1.s64 + -64;
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r7,18
	ctx.r7.s64 = 18;
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,-60
	ctx.r30.s64 = ctx.r1.s64 + -60;
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lfs f12,18768(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 18768);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// stfs f12,-56(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// lfs f10,18804(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 18804);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f10,-60(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,18764(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 18764);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f12,-64(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// addi r8,r11,-24624
	ctx.r8.s64 = ctx.r11.s64 + -24624;
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lvlx v8,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// addi r10,r11,-7376
	ctx.r10.s64 = ctx.r11.s64 + -7376;
	// lvlx v7,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// addi r6,r1,-52
	ctx.r6.s64 = ctx.r1.s64 + -52;
	// stfs f0,-56(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// addi r9,r11,25728
	ctx.r9.s64 = ctx.r11.s64 + 25728;
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// lis r11,-31918
	ctx.r11.s64 = -2091778048;
	// stfs f13,-60(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// addi r5,r1,-56
	ctx.r5.s64 = ctx.r1.s64 + -56;
	// addi r11,r11,25888
	ctx.r11.s64 = ctx.r11.s64 + 25888;
	// stfs f0,-64(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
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
	// stw r8,80(r11)
	REX_STORE_U32(ctx.r11.u32 + 80, ctx.r8.u32);
	// stw r7,84(r11)
	REX_STORE_U32(ctx.r11.u32 + 84, ctx.r7.u32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lfs f12,-11148(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -11148);
	ctx.f12.f64 = f64(temp.f32);
	// li r7,409
	ctx.r7.s64 = 409;
	// stfs f12,140(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 140, temp.u32);
	// stw r7,88(r11)
	REX_STORE_U32(ctx.r11.u32 + 88, ctx.r7.u32);
	// lis r7,-32232
	ctx.r7.s64 = -2112356352;
	// lfs f11,7696(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 7696);
	ctx.f11.f64 = f64(temp.f32);
	// li r7,0
	ctx.r7.s64 = 0;
	// stfs f11,144(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 144, temp.u32);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stfs f0,148(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 148, temp.u32);
	// stw r9,136(r11)
	REX_STORE_U32(ctx.r11.u32 + 136, ctx.r9.u32);
	// stw r7,152(r11)
	REX_STORE_U32(ctx.r11.u32 + 152, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stw r7,156(r11)
	REX_STORE_U32(ctx.r11.u32 + 156, ctx.r7.u32);
	// lvlx v0,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f10,-56(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// addi r4,r1,-64
	ctx.r4.s64 = ctx.r1.s64 + -64;
	// stfs f0,-60(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// addi r3,r1,-56
	ctx.r3.s64 = ctx.r1.s64 + -56;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// addi r6,r1,-52
	ctx.r6.s64 = ctx.r1.s64 + -52;
	// addi r5,r1,-60
	ctx.r5.s64 = ctx.r1.s64 + -60;
	// lfs f9,18760(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 18760);
	ctx.f9.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f9,-52(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r31,r1,-60
	ctx.r31.s64 = ctx.r1.s64 + -60;
	// addi r30,r1,-56
	ctx.r30.s64 = ctx.r1.s64 + -56;
	// addi r29,r1,-52
	ctx.r29.s64 = ctx.r1.s64 + -52;
	// lfs f10,18756(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 18756);
	ctx.f10.f64 = f64(temp.f32);
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// stfs f10,-64(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// lvlx v10,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-56
	ctx.r3.s64 = ctx.r1.s64 + -56;
	// lvlx v9,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-64
	ctx.r5.s64 = ctx.r1.s64 + -64;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-60
	ctx.r4.s64 = ctx.r1.s64 + -60;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v10,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// vrlimi128 v11,v9,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f13,-60(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// addi r6,r1,-52
	ctx.r6.s64 = ctx.r1.s64 + -52;
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// stfs f0,-56(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// stfs f0,-64(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// li r12,208
	ctx.r12.s64 = 208;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,224
	ctx.r12.s64 = 224;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r8,240(r11)
	REX_STORE_U32(ctx.r11.u32 + 240, ctx.r8.u32);
	// li r8,18
	ctx.r8.s64 = 18;
	// stw r8,244(r11)
	REX_STORE_U32(ctx.r11.u32 + 244, ctx.r8.u32);
	// li r8,409
	ctx.r8.s64 = 409;
	// stfs f12,300(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 300, temp.u32);
	// stw r8,248(r11)
	REX_STORE_U32(ctx.r11.u32 + 248, ctx.r8.u32);
	// li r8,0
	ctx.r8.s64 = 0;
	// stfs f11,304(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 304, temp.u32);
	// stw r10,160(r11)
	REX_STORE_U32(ctx.r11.u32 + 160, ctx.r10.u32);
	// stfs f0,308(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 308, temp.u32);
	// stw r9,296(r11)
	REX_STORE_U32(ctx.r11.u32 + 296, ctx.r9.u32);
	// stw r8,312(r11)
	REX_STORE_U32(ctx.r11.u32 + 312, ctx.r8.u32);
	// li r8,-1
	ctx.r8.s64 = -1;
	// stw r8,316(r11)
	REX_STORE_U32(ctx.r11.u32 + 316, ctx.r8.u32);
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// lvlx v0,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v9,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lfs f13,18744(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 18744);
	ctx.f13.f64 = f64(temp.f32);
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// stfs f13,-56(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// lfs f13,18800(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 18800);
	ctx.f13.f64 = f64(temp.f32);
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// stfs f13,-60(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f13,18740(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 18740);
	ctx.f13.f64 = f64(temp.f32);
	// lis r8,-31974
	ctx.r8.s64 = -2095448064;
	// stfs f13,-64(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r8,-22936
	ctx.r8.s64 = ctx.r8.s64 + -22936;
	// lvlx v8,0,r31
	temp.u32 = ctx.r31.u32;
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
	// li r12,368
	ctx.r12.s64 = 368;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,384
	ctx.r12.s64 = 384;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r8,400(r11)
	REX_STORE_U32(ctx.r11.u32 + 400, ctx.r8.u32);
	// li r8,11
	ctx.r8.s64 = 11;
	// stw r8,404(r11)
	REX_STORE_U32(ctx.r11.u32 + 404, ctx.r8.u32);
	// stfs f12,460(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 460, temp.u32);
	// li r8,2
	ctx.r8.s64 = 2;
	// stw r8,408(r11)
	REX_STORE_U32(ctx.r11.u32 + 408, ctx.r8.u32);
	// stfs f11,464(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 464, temp.u32);
	// stw r10,320(r11)
	REX_STORE_U32(ctx.r11.u32 + 320, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stfs f0,468(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 468, temp.u32);
	// stw r9,456(r11)
	REX_STORE_U32(ctx.r11.u32 + 456, ctx.r9.u32);
	// stw r10,472(r11)
	REX_STORE_U32(ctx.r11.u32 + 472, ctx.r10.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r10,476(r11)
	REX_STORE_U32(ctx.r11.u32 + 476, ctx.r10.u32);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82B1E6B8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-31917
	ctx.r11.s64 = -2091712512;
	// lis r9,-32214
	ctx.r9.s64 = -2111176704;
	// addi r11,r11,13328
	ctx.r11.s64 = ctx.r11.s64 + 13328;
	// li r10,13
	ctx.r10.s64 = 13;
	// addi r9,r9,2564
	ctx.r9.s64 = ctx.r9.s64 + 2564;
	// li r8,512
	ctx.r8.s64 = 512;
loc_82B1E6D0:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stw r8,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r8.u32);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,96
	ctx.r11.s64 = ctx.r11.s64 + 96;
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// bge cr6,0x82b1e6d0
	if (!cr6.lt) goto loc_82B1E6D0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B1E7F0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82B1E7F8;
	__savegprlr_27(ctx, base);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// addi r10,r11,22020
	ctx.r10.s64 = ctx.r11.s64 + 22020;
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// addi r7,r1,-80
	ctx.r7.s64 = ctx.r1.s64 + -80;
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// lfs f0,31936(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 31936);
	ctx.f0.f64 = f64(temp.f32);
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lfs f13,10380(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10380);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f11,-7052(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -7052);
	ctx.f11.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// lvlx v7,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// lvlx v6,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// lfs f10,20416(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20416);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v6,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v7,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f10,-76(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f9,20412(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20412);
	ctx.f9.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f9,-80(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-76
	ctx.r5.s64 = ctx.r1.s64 + -76;
	// lvlx v5,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-72
	ctx.r4.s64 = ctx.r1.s64 + -72;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-68
	ctx.r3.s64 = ctx.r1.s64 + -68;
	// lvlx v4,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v5,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v11,v4,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lfs f12,-13756(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13756);
	ctx.f12.f64 = f64(temp.f32);
	// addi r11,r1,-80
	ctx.r11.s64 = ctx.r1.s64 + -80;
	// lvlx v10,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lvlx v3,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lvlx v9,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v3,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// lvlx v2,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v9,v2,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v2.f32), 57), 4));
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lvlx v8,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// lvlx v1,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v8,v1,4,3
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v1.f32), 57), 4));
	// lvlx v11,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r11,-32014
	ctx.r11.s64 = -2098069504;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// addi r11,r11,11504
	ctx.r11.s64 = ctx.r11.s64 + 11504;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v8,v13,3,2
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v8,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v10,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// lvlx v8,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-72
	ctx.r8.s64 = ctx.r1.s64 + -72;
	// lvlx v7,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v8,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-76
	ctx.r6.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v13,v7,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f10,-76(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f9,-80(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lvlx v6,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v6,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// lvlx v5,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v11,v5,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r31,r1,-72
	ctx.r31.s64 = ctx.r1.s64 + -72;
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
	// lvlx v3,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v9,v3,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f9,-80(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// lvlx v8,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v8,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-68
	ctx.r8.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f10,-8624(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -8624);
	ctx.f10.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// stfs f10,80(r11)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r11.u32 + 80, temp.u32);
	// addi r7,r1,-80
	ctx.r7.s64 = ctx.r1.s64 + -80;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r6,r1,-76
	ctx.r6.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v13,v11,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lfs f10,-13752(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -13752);
	ctx.f10.f64 = f64(temp.f32);
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// stfs f10,84(r11)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r11.u32 + 84, temp.u32);
	// li r12,96
	ctx.r12.s64 = 96;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,112
	ctx.r12.s64 = 112;
	// stvx v10,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,128
	ctx.r12.s64 = 128;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,144
	ctx.r12.s64 = 144;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-76
	ctx.r5.s64 = ctx.r1.s64 + -76;
	// lvlx v9,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r4,r1,-80
	ctx.r4.s64 = ctx.r1.s64 + -80;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r3,r1,-76
	ctx.r3.s64 = ctx.r1.s64 + -76;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v7,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// lvlx v8,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lfs f11,-14768(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -14768);
	ctx.f11.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// lfs f11,-11704(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -11704);
	ctx.f11.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lfs f11,-10044(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -10044);
	ctx.f11.f64 = f64(temp.f32);
	// lis r9,-32229
	ctx.r9.s64 = -2112159744;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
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
	// lvlx v10,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v6,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// lvlx v5,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-80
	ctx.r6.s64 = ctx.r1.s64 + -80;
	// lfs f11,24660(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 24660);
	ctx.f11.f64 = f64(temp.f32);
	// vrlimi128 v10,v5,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r5,r1,-76
	ctx.r5.s64 = ctx.r1.s64 + -76;
	// lfs f11,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v10,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 78), 3));
	// lfs f11,-1404(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -1404);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v9,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-72
	ctx.r4.s64 = ctx.r1.s64 + -72;
	// lvlx v7,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-68
	ctx.r3.s64 = ctx.r1.s64 + -68;
	// lvlx v8,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v9,v7,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// lvlx v4,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v8,v4,4,3
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// stfs f10,160(r11)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r11.u32 + 160, temp.u32);
	// lfs f11,20408(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 20408);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,164(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 164, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v9,v8,3,2
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 78), 3));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,176
	ctx.r12.s64 = 176;
	// stvx v9,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,192
	ctx.r12.s64 = 192;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,208
	ctx.r12.s64 = 208;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,224
	ctx.r12.s64 = 224;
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
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r8,r1,-72
	ctx.r8.s64 = ctx.r1.s64 + -72;
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r6,r1,-76
	ctx.r6.s64 = ctx.r1.s64 + -76;
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lfs f11,-5560(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -5560);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32234
	ctx.r10.s64 = -2112487424;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lfs f10,24116(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24116);
	ctx.f10.f64 = f64(temp.f32);
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// stfs f10,-80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v7,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lvlx v6,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v12,v7,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v11,v6,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v4,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v10,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lvlx v5,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v9,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v5,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v9,v4,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// lfs f9,-10924(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10924);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f9,-72(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r3,r1,-68
	ctx.r3.s64 = ctx.r1.s64 + -68;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// lvlx v3,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lvlx v8,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v3,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// lvlx v2,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// lfs f8,20404(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 20404);
	ctx.f8.f64 = f64(temp.f32);
	// vrlimi128 v8,v2,4,3
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v2.f32), 57), 4));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f8,240(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 240, temp.u32);
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v8,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 78), 3));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lfs f8,20400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 20400);
	ctx.f8.f64 = f64(temp.f32);
	// addi r10,r1,-72
	ctx.r10.s64 = ctx.r1.s64 + -72;
	// stfs f8,244(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 244, temp.u32);
	// li r12,256
	ctx.r12.s64 = 256;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v7,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lvlx v6,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v13,v6,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// stfs f10,-80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v7,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// lvlx v5,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-68
	ctx.r8.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-72
	ctx.r9.s64 = ctx.r1.s64 + -72;
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v5,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// lvlx v4,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v11,v4,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// addi r6,r1,-80
	ctx.r6.s64 = ctx.r1.s64 + -80;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r31,r1,-80
	ctx.r31.s64 = ctx.r1.s64 + -80;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lvlx v2,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v10,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v3,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v9,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v3,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v9,v2,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v2.f32), 57), 4));
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// lvlx v8,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// lvlx v1,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v8,v1,4,3
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v1.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f8,320(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 320, temp.u32);
	// lfs f8,20396(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 20396);
	ctx.f8.f64 = f64(temp.f32);
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// stfs f8,324(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 324, temp.u32);
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v8,v13,3,2
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,336
	ctx.r12.s64 = 336;
	// stvx v8,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,352
	ctx.r12.s64 = 352;
	// stvx v10,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,368
	ctx.r12.s64 = 368;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,384
	ctx.r12.s64 = 384;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v8,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v7,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f9,-72(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v6,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v5,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v10,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v7,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// vrlimi128 v0,v8,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v11,v5,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v12,v6,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// lvlx v8,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v4,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lvlx v9,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v4,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v9,v8,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// stfs f10,-80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v7,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lvlx v6,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v7,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v11,v6,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// stfs f8,400(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 400, temp.u32);
	// lfs f8,20392(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 20392);
	ctx.f8.f64 = f64(temp.f32);
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// stfs f8,404(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 404, temp.u32);
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v11,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,416
	ctx.r12.s64 = 416;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,432
	ctx.r12.s64 = 432;
	// stvx v10,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,448
	ctx.r12.s64 = 448;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,464
	ctx.r12.s64 = 464;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v10,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v9,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f10,-80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-72
	ctx.r8.s64 = ctx.r1.s64 + -72;
	// lvlx v8,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-76
	ctx.r6.s64 = ctx.r1.s64 + -76;
	// lvlx v7,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v6,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v5,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f9,-72(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// lvlx v7,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v4,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v6,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// lvlx v9,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v5,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// lvlx v8,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v9,v4,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// vrlimi128 v8,v7,4,3
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f8,480(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 480, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// vrlimi128 v13,v10,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 78), 3));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v9,v8,3,2
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 78), 3));
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// lfs f8,20388(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 20388);
	ctx.f8.f64 = f64(temp.f32);
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// stfs f8,484(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 484, temp.u32);
	// addi r10,r1,-76
	ctx.r10.s64 = ctx.r1.s64 + -76;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// li r12,496
	ctx.r12.s64 = 496;
	// stvx v9,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-72
	ctx.r4.s64 = ctx.r1.s64 + -72;
	// li r12,512
	ctx.r12.s64 = 512;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,-68
	ctx.r3.s64 = ctx.r1.s64 + -68;
	// li r12,528
	ctx.r12.s64 = 528;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,544
	ctx.r12.s64 = 544;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f10,-80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v5,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v6,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v12,v6,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v11,v5,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v4,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v4,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// lvlx v3,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v9,v3,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f10,-80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v1,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v8,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v2,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v7,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v8,v2,4,3
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v2.f32), 57), 4));
	// stfs f8,560(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 560, temp.u32);
	// lfs f8,20384(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 20384);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f8,564(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 564, temp.u32);
	// vrlimi128 v7,v1,4,3
	simde_mm_store_ps(ctx.v7.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v1.f32), 57), 4));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v8,v7,3,2
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 78), 3));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// li r12,576
	ctx.r12.s64 = 576;
	// stvx v8,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// li r12,592
	ctx.r12.s64 = 592;
	// stvx v10,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r31,r1,-80
	ctx.r31.s64 = ctx.r1.s64 + -80;
	// li r12,608
	ctx.r12.s64 = 608;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,624
	ctx.r12.s64 = 624;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v8,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-72
	ctx.r8.s64 = ctx.r1.s64 + -72;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-76
	ctx.r9.s64 = ctx.r1.s64 + -76;
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// lvlx v7,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v8,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v7,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f9,-72(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-72
	ctx.r5.s64 = ctx.r1.s64 + -72;
	// lvlx v6,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v6,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// lvlx v5,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-80
	ctx.r3.s64 = ctx.r1.s64 + -80;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v11,v5,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lvlx v10,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lvlx v4,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v9,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v4,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// lvlx v3,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v9,v3,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f10,-68(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v9,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lvlx v8,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v8,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// stfs f8,640(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 640, temp.u32);
	// lfs f0,20380(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 20380);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,644(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 644, temp.u32);
	// vrlimi128 v13,v11,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// li r12,656
	ctx.r12.s64 = 656;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,672
	ctx.r12.s64 = 672;
	// stvx v10,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,688
	ctx.r12.s64 = 688;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,704
	ctx.r12.s64 = 704;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

