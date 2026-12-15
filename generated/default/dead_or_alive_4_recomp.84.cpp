#include "dead_or_alive_4_funcs.84.h"

DEFINE_REX_FUNC(sub_822FD468) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dd8
	ctx.lr = 0x822FD470;
	__savegprlr_20(ctx, base);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r30,-32003
	ctx.r30.s64 = -2097348608;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// li r27,-1
	ctx.r27.s64 = -1;
	// addi r31,r11,-14688
	ctx.r31.s64 = ctx.r11.s64 + -14688;
	// li r24,1
	ctx.r24.s64 = 1;
	// lbz r7,-14681(r30)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r30.u32 + -14681);
	// li r22,0
	ctx.r22.s64 = 0;
	// lis r21,-31997
	ctx.r21.s64 = -2096955392;
	// rotlwi r11,r7,1
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r7.u32, 1);
	// lis r28,-32003
	ctx.r28.s64 = -2097348608;
	// add r8,r7,r11
	ctx.r8.u64 = ctx.r7.u64 + ctx.r11.u64;
	// lis r25,-31997
	ctx.r25.s64 = -2096955392;
	// lbzx r11,r8,r31
	ctx.r11.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r31.u32);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// lis r11,-32224
	ctx.r11.s64 = -2111832064;
	// addi r26,r11,-19980
	ctx.r26.s64 = ctx.r11.s64 + -19980;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// addi r20,r11,-14372
	ctx.r20.s64 = ctx.r11.s64 + -14372;
	// bne cr6,0x822fd580
	if (!cr6.eq) goto loc_822FD580;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,13804(r21)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r21.u32 + 13804);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,-12996(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12996);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// ble cr6,0x822fd580
	if (!cr6.gt) goto loc_822FD580;
	// li r3,100
	ctx.r3.s64 = 100;
	// bl 0x822f25a8
	ctx.lr = 0x822FD4DC;
	sub_822F25A8(ctx, base);
	// lbz r10,23747(r25)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r25.u32 + 23747);
	// clrlwi r8,r3,16
	ctx.r8.u64 = ctx.r3.u32 & 0xFFFF;
	// lbz r7,-14681(r30)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r30.u32 + -14681);
	// lbzx r9,r10,r26
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r26.u32);
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// ble cr6,0x822fd574
	if (!cr6.gt) goto loc_822FD574;
	// rotlwi r10,r7,1
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r7.u32, 1);
	// addi r11,r31,1
	ctx.r11.s64 = ctx.r31.s64 + 1;
	// add r8,r7,r10
	ctx.r8.u64 = ctx.r7.u64 + ctx.r10.u64;
	// stbx r24,r8,r31
	REX_STORE_U8(ctx.r8.u32 + ctx.r31.u32, ctx.r24.u8);
	// lbzx r6,r8,r11
	ctx.r6.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r11.u32);
	// extsb r5,r6
	ctx.r5.s64 = ctx.r6.s8;
	// cmpwi cr6,r5,0
	cr6.Compare<i32>(ctx.r5.s32, 0, xer);
	// ble cr6,0x822fd518
	if (!cr6.gt) goto loc_822FD518;
	// stbx r22,r8,r11
	REX_STORE_U8(ctx.r8.u32 + ctx.r11.u32, ctx.r22.u8);
loc_822FD518:
	// addi r11,r31,2
	ctx.r11.s64 = ctx.r31.s64 + 2;
	// lbzx r4,r8,r11
	ctx.r4.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r11.u32);
	// extsb r3,r4
	ctx.r3.s64 = ctx.r4.s8;
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// ble cr6,0x822fd530
	if (!cr6.gt) goto loc_822FD530;
	// stbx r22,r8,r11
	REX_STORE_U8(ctx.r8.u32 + ctx.r11.u32, ctx.r22.u8);
loc_822FD530:
	// lbzx r11,r7,r20
	ctx.r11.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r20.u32);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x822fd54c
	if (!cr6.eq) goto loc_822FD54C;
	// lwz r11,-14336(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + -14336);
	// li r10,33
	ctx.r10.s64 = 33;
	// sth r10,52(r11)
	REX_STORE_U16(ctx.r11.u32 + 52, ctx.r10.u16);
	// b 0x822fd584
	goto loc_822FD584;
loc_822FD54C:
	// li r11,-1
	ctx.r11.s64 = -1;
	// lis r6,-32003
	ctx.r6.s64 = -2097348608;
	// sth r11,-13972(r6)
	REX_STORE_U16(ctx.r6.u32 + -13972, ctx.r11.u16);
	// bl 0x822fd898
	ctx.lr = 0x822FD55C;
	sub_822FD898(ctx, base);
	// li r11,-1
	ctx.r11.s64 = -1;
	// lhz r9,-13972(r6)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r6.u32 + -13972);
	// sth r11,-13972(r6)
	REX_STORE_U16(ctx.r6.u32 + -13972, ctx.r11.u16);
	// lwz r11,-14336(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + -14336);
	// sth r9,52(r11)
	REX_STORE_U16(ctx.r11.u32 + 52, ctx.r9.u16);
	// b 0x822fd584
	goto loc_822FD584;
loc_822FD574:
	// rotlwi r11,r7,1
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r7.u32, 1);
	// add r8,r7,r11
	ctx.r8.u64 = ctx.r7.u64 + ctx.r11.u64;
	// stbx r27,r8,r31
	REX_STORE_U8(ctx.r8.u32 + ctx.r31.u32, ctx.r27.u8);
loc_822FD580:
	// lwz r11,-14336(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + -14336);
loc_822FD584:
	// addi r6,r31,1
	ctx.r6.s64 = ctx.r31.s64 + 1;
	// li r23,268
	ctx.r23.s64 = 268;
	// lbzx r5,r8,r6
	ctx.r5.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r6.u32);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// bne cr6,0x822fd61c
	if (!cr6.eq) goto loc_822FD61C;
	// lbzx r4,r7,r20
	ctx.r4.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r20.u32);
	// cmplwi cr6,r4,1
	cr6.Compare<u32>(ctx.r4.u32, 1, xer);
	// bne cr6,0x822fd61c
	if (!cr6.eq) goto loc_822FD61C;
	// li r3,100
	ctx.r3.s64 = 100;
	// bl 0x822f25a8
	ctx.lr = 0x822FD5AC;
	sub_822F25A8(ctx, base);
	// lbz r11,23747(r25)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r25.u32 + 23747);
	// addi r10,r26,8
	ctx.r10.s64 = ctx.r26.s64 + 8;
	// lbz r7,-14681(r30)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r30.u32 + -14681);
	// clrlwi r8,r3,16
	ctx.r8.u64 = ctx.r3.u32 & 0xFFFF;
	// lbzx r9,r11,r10
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// rotlwi r11,r7,1
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r7.u32, 1);
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// add r8,r7,r11
	ctx.r8.u64 = ctx.r7.u64 + ctx.r11.u64;
	// ble cr6,0x822fd610
	if (!cr6.gt) goto loc_822FD610;
	// addi r6,r31,1
	ctx.r6.s64 = ctx.r31.s64 + 1;
	// stbx r24,r8,r6
	REX_STORE_U8(ctx.r8.u32 + ctx.r6.u32, ctx.r24.u8);
	// lbzx r5,r8,r31
	ctx.r5.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r31.u32);
	// extsb r4,r5
	ctx.r4.s64 = ctx.r5.s8;
	// cmpwi cr6,r4,0
	cr6.Compare<i32>(ctx.r4.s32, 0, xer);
	// ble cr6,0x822fd5ec
	if (!cr6.gt) goto loc_822FD5EC;
	// stbx r22,r8,r31
	REX_STORE_U8(ctx.r8.u32 + ctx.r31.u32, ctx.r22.u8);
loc_822FD5EC:
	// addi r11,r31,2
	ctx.r11.s64 = ctx.r31.s64 + 2;
	// lbzx r3,r8,r11
	ctx.r3.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r11.u32);
	// extsb r10,r3
	ctx.r10.s64 = ctx.r3.s8;
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// ble cr6,0x822fd604
	if (!cr6.gt) goto loc_822FD604;
	// stbx r22,r8,r11
	REX_STORE_U8(ctx.r8.u32 + ctx.r11.u32, ctx.r22.u8);
loc_822FD604:
	// lwz r11,-14336(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + -14336);
	// sth r23,52(r11)
	REX_STORE_U16(ctx.r11.u32 + 52, ctx.r23.u16);
	// b 0x822fd61c
	goto loc_822FD61C;
loc_822FD610:
	// addi r9,r31,1
	ctx.r9.s64 = ctx.r31.s64 + 1;
	// lwz r11,-14336(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + -14336);
	// stbx r27,r8,r9
	REX_STORE_U8(ctx.r8.u32 + ctx.r9.u32, ctx.r27.u8);
loc_822FD61C:
	// addi r10,r31,2
	ctx.r10.s64 = ctx.r31.s64 + 2;
	// add r6,r8,r10
	ctx.r6.u64 = ctx.r8.u64 + ctx.r10.u64;
	// lbz r5,0(r6)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r6.u32 + 0);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// bne cr6,0x822fd6fc
	if (!cr6.eq) goto loc_822FD6FC;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// lis r9,-32061
	ctx.r9.s64 = -2101149696;
	// addi r29,r9,22476
	ctx.r29.s64 = ctx.r9.s64 + 22476;
	// lwz r10,-14060(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + -14060);
	// lbz r4,1(r10)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r10.u32 + 1);
	// lhz r3,50(r10)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r10.u32 + 50);
	// rotlwi r10,r4,1
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r4.u32, 1);
	// lhzx r9,r10,r29
	ctx.r9.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r29.u32);
	// cmplw cr6,r9,r3
	cr6.Compare<u32>(ctx.r9.u32, ctx.r3.u32, xer);
	// bne cr6,0x822fd6fc
	if (!cr6.eq) goto loc_822FD6FC;
	// lis r9,-32003
	ctx.r9.s64 = -2097348608;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// addi r10,r10,-14028
	ctx.r10.s64 = ctx.r10.s64 + -14028;
	// lbz r9,-14678(r9)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r9.u32 + -14678);
	// rotlwi r5,r9,1
	ctx.r5.u64 = __builtin_rotateleft32(ctx.r9.u32, 1);
	// lhzx r4,r5,r10
	ctx.r4.u64 = REX_LOAD_U16(ctx.r5.u32 + ctx.r10.u32);
	// cmplwi cr6,r4,10
	cr6.Compare<u32>(ctx.r4.u32, 10, xer);
	// bne cr6,0x822fd6fc
	if (!cr6.eq) goto loc_822FD6FC;
	// li r3,100
	ctx.r3.s64 = 100;
	// bl 0x822f25a8
	ctx.lr = 0x822FD680;
	sub_822F25A8(ctx, base);
	// lbz r11,23747(r25)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r25.u32 + 23747);
	// addi r10,r26,16
	ctx.r10.s64 = ctx.r26.s64 + 16;
	// lbz r7,-14681(r30)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r30.u32 + -14681);
	// clrlwi r8,r3,16
	ctx.r8.u64 = ctx.r3.u32 & 0xFFFF;
	// lbzx r9,r11,r10
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// rotlwi r10,r7,1
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r7.u32, 1);
	// addi r11,r31,2
	ctx.r11.s64 = ctx.r31.s64 + 2;
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// add r8,r7,r10
	ctx.r8.u64 = ctx.r7.u64 + ctx.r10.u64;
	// add r6,r8,r11
	ctx.r6.u64 = ctx.r8.u64 + ctx.r11.u64;
	// ble cr6,0x822fd6f4
	if (!cr6.gt) goto loc_822FD6F4;
	// stb r24,0(r6)
	REX_STORE_U8(ctx.r6.u32 + 0, ctx.r24.u8);
	// lbzx r5,r8,r31
	ctx.r5.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r31.u32);
	// extsb r4,r5
	ctx.r4.s64 = ctx.r5.s8;
	// cmpwi cr6,r4,0
	cr6.Compare<i32>(ctx.r4.s32, 0, xer);
	// ble cr6,0x822fd6c4
	if (!cr6.gt) goto loc_822FD6C4;
	// stbx r22,r8,r31
	REX_STORE_U8(ctx.r8.u32 + ctx.r31.u32, ctx.r22.u8);
loc_822FD6C4:
	// addi r11,r31,1
	ctx.r11.s64 = ctx.r31.s64 + 1;
	// lbzx r3,r8,r11
	ctx.r3.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r11.u32);
	// extsb r10,r3
	ctx.r10.s64 = ctx.r3.s8;
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// ble cr6,0x822fd6dc
	if (!cr6.gt) goto loc_822FD6DC;
	// stbx r22,r8,r11
	REX_STORE_U8(ctx.r8.u32 + ctx.r11.u32, ctx.r22.u8);
loc_822FD6DC:
	// lwz r11,-14336(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + -14336);
	// lbz r9,1(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 1);
	// rotlwi r5,r9,1
	ctx.r5.u64 = __builtin_rotateleft32(ctx.r9.u32, 1);
	// lhzx r4,r5,r29
	ctx.r4.u64 = REX_LOAD_U16(ctx.r5.u32 + ctx.r29.u32);
	// sth r4,52(r11)
	REX_STORE_U16(ctx.r11.u32 + 52, ctx.r4.u16);
	// b 0x822fd6fc
	goto loc_822FD6FC;
loc_822FD6F4:
	// lwz r11,-14336(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + -14336);
	// stb r27,0(r6)
	REX_STORE_U8(ctx.r6.u32 + 0, ctx.r27.u8);
loc_822FD6FC:
	// lbzx r3,r8,r31
	ctx.r3.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r31.u32);
	// cmplwi cr6,r3,1
	cr6.Compare<u32>(ctx.r3.u32, 1, xer);
	// bne cr6,0x822fd750
	if (!cr6.eq) goto loc_822FD750;
	// lhz r10,50(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 50);
	// cmplwi cr6,r10,33
	cr6.Compare<u32>(ctx.r10.u32, 33, xer);
	// beq cr6,0x822fd730
	if (cr6.eq) goto loc_822FD730;
	// cmplwi cr6,r10,25
	cr6.Compare<u32>(ctx.r10.u32, 25, xer);
	// beq cr6,0x822fd730
	if (cr6.eq) goto loc_822FD730;
	// lhz r10,52(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 52);
	// cmplwi cr6,r10,33
	cr6.Compare<u32>(ctx.r10.u32, 33, xer);
	// beq cr6,0x822fd730
	if (cr6.eq) goto loc_822FD730;
	// stbx r22,r8,r31
	REX_STORE_U8(ctx.r8.u32 + ctx.r31.u32, ctx.r22.u8);
	// b 0x822fd750
	goto loc_822FD750;
loc_822FD730:
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// lfs f12,13804(r21)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r21.u32 + 13804);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f0,-32480(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -32480);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// bge cr6,0x822fd750
	if (!cr6.lt) goto loc_822FD750;
	// li r9,41
	ctx.r9.s64 = 41;
	// stbx r22,r8,r31
	REX_STORE_U8(ctx.r8.u32 + ctx.r31.u32, ctx.r22.u8);
	// sth r9,52(r11)
	REX_STORE_U16(ctx.r11.u32 + 52, ctx.r9.u16);
loc_822FD750:
	// addi r10,r31,1
	ctx.r10.s64 = ctx.r31.s64 + 1;
	// lbzx r5,r8,r10
	ctx.r5.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r10.u32);
	// cmplwi cr6,r5,1
	cr6.Compare<u32>(ctx.r5.u32, 1, xer);
	// bne cr6,0x822fd7a4
	if (!cr6.eq) goto loc_822FD7A4;
	// lhz r4,50(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 50);
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// bne cr6,0x822fd77c
	if (!cr6.eq) goto loc_822FD77C;
	// lbzx r3,r7,r20
	ctx.r3.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r20.u32);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// bne cr6,0x822fd77c
	if (!cr6.eq) goto loc_822FD77C;
	// stbx r22,r8,r10
	REX_STORE_U8(ctx.r8.u32 + ctx.r10.u32, ctx.r22.u8);
loc_822FD77C:
	// lhz r10,50(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 50);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// bne cr6,0x822fd7a4
	if (!cr6.eq) goto loc_822FD7A4;
	// lbzx r9,r7,r20
	ctx.r9.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r20.u32);
	// cmplwi cr6,r9,1
	cr6.Compare<u32>(ctx.r9.u32, 1, xer);
	// bne cr6,0x822fd7a4
	if (!cr6.eq) goto loc_822FD7A4;
	// lhz r8,52(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 52);
	// cmplwi cr6,r8,268
	cr6.Compare<u32>(ctx.r8.u32, 268, xer);
	// beq cr6,0x822fd7a4
	if (cr6.eq) goto loc_822FD7A4;
	// sth r23,52(r11)
	REX_STORE_U16(ctx.r11.u32 + 52, ctx.r23.u16);
loc_822FD7A4:
	// lbz r7,0(r6)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r6.u32 + 0);
	// cmplwi cr6,r7,1
	cr6.Compare<u32>(ctx.r7.u32, 1, xer);
	// bne cr6,0x822fd7cc
	if (!cr6.eq) goto loc_822FD7CC;
	// lhz r5,50(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 50);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// bne cr6,0x822fd7cc
	if (!cr6.eq) goto loc_822FD7CC;
	// lhz r4,52(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 52);
	// cmplwi cr6,r4,65535
	cr6.Compare<u32>(ctx.r4.u32, 65535, xer);
	// bne cr6,0x822fd7cc
	if (!cr6.eq) goto loc_822FD7CC;
	// stb r22,0(r6)
	REX_STORE_U8(ctx.r6.u32 + 0, ctx.r22.u8);
loc_822FD7CC:
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// b 0x82a02e28
	__restgprlr_20(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8233F3B0) {
	REX_FUNC_PROLOGUE();
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8233F3B8;
	__savegprlr_29(ctx, base);
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03a70
	ctx.lr = 0x8233F3C0;
	__savefpr_26(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lfs f9,4(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 4);
	ctx.f9.f64 = f64(temp.f32);
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// lfs f11,0(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// li r29,0
	ctx.r29.s64 = 0;
	// lfs f0,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f10,f0,f11
	ctx.f10.f64 = f64(f32(ctx.f0.f64 - ctx.f11.f64));
	// fsubs f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// lfs f12,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f8,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f8.f64 = f64(temp.f32);
	// fsubs f9,f12,f9
	ctx.f9.f64 = f64(f32(ctx.f12.f64 - ctx.f9.f64));
	// lfs f29,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f29.f64 = f64(temp.f32);
	// fsubs f12,f8,f12
	ctx.f12.f64 = f64(f32(ctx.f8.f64 - ctx.f12.f64));
	// fcmpu cr6,f13,f29
	cr6.Compare(ctx.f13.f64, ctx.f29.f64);
	// bne cr6,0x8233f410
	if (!cr6.eq) goto loc_8233F410;
	// fcmpu cr6,f12,f29
	cr6.Compare(ctx.f12.f64, ctx.f29.f64);
	// beq cr6,0x8233f550
	if (cr6.eq) goto loc_8233F550;
loc_8233F410:
	// fmuls f7,f13,f10
	ctx.f7.f64 = f64(f32(ctx.f13.f64 * ctx.f10.f64));
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// fmuls f6,f13,f13
	ctx.f6.f64 = f64(f32(ctx.f13.f64 * ctx.f13.f64));
	// lfs f26,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f26.f64 = f64(temp.f32);
	// fmadds f5,f12,f9,f7
	ctx.f5.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f9.f64, ctx.f7.f64)));
	// fmadds f4,f12,f12,f6
	ctx.f4.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f12.f64, ctx.f6.f64)));
	// fdivs f3,f5,f4
	ctx.f3.f64 = f64(f32(ctx.f5.f64 / ctx.f4.f64));
	// fneg f0,f3
	ctx.f0.u64 = ctx.f3.u64 ^ 0x8000000000000000;
	// fcmpu cr6,f0,f29
	cr6.Compare(ctx.f0.f64, ctx.f29.f64);
	// bge cr6,0x8233f440
	if (!cr6.lt) goto loc_8233F440;
	// fmr f0,f29
	ctx.f0.f64 = ctx.f29.f64;
	// b 0x8233f44c
	goto loc_8233F44C;
loc_8233F440:
	// fcmpu cr6,f0,f26
	cr6.Compare(ctx.f0.f64, ctx.f26.f64);
	// ble cr6,0x8233f44c
	if (!cr6.gt) goto loc_8233F44C;
	// fmr f0,f26
	ctx.f0.f64 = ctx.f26.f64;
loc_8233F44C:
	// fmadds f28,f0,f13,f10
	ctx.f28.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f13.f64, ctx.f10.f64)));
	// lfs f13,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f2,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f2.f64 = f64(temp.f32);
	// fmadds f27,f0,f12,f9
	ctx.f27.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f12.f64, ctx.f9.f64)));
	// fsubs f1,f2,f13
	ctx.f1.f64 = f64(f32(ctx.f2.f64 - ctx.f13.f64));
	// lfs f11,20(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 20);
	ctx.f11.f64 = f64(temp.f32);
	// fmadds f0,f1,f0,f13
	ctx.f0.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f0.f64, ctx.f13.f64)));
	// fcmpu cr6,f0,f11
	cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// ble cr6,0x8233f47c
	if (!cr6.gt) goto loc_8233F47C;
	// lfs f30,12(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 12);
	ctx.f30.f64 = f64(temp.f32);
	// fsubs f31,f0,f11
	ctx.f31.f64 = f64(f32(ctx.f0.f64 - ctx.f11.f64));
	// b 0x8233f4b8
	goto loc_8233F4B8;
loc_8233F47C:
	// lfs f13,16(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 16);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bge cr6,0x8233f494
	if (!cr6.lt) goto loc_8233F494;
	// lfs f30,8(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 8);
	ctx.f30.f64 = f64(temp.f32);
	// fsubs f31,f0,f13
	ctx.f31.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// b 0x8233f4b8
	goto loc_8233F4B8;
loc_8233F494:
	// lfs f13,16(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 16);
	ctx.f13.f64 = f64(temp.f32);
	// fmr f31,f29
	ctx.f31.f64 = ctx.f29.f64;
	// fsubs f9,f0,f13
	ctx.f9.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// lfs f12,8(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 8);
	ctx.f12.f64 = f64(temp.f32);
	// fsubs f8,f11,f13
	ctx.f8.f64 = f64(f32(ctx.f11.f64 - ctx.f13.f64));
	// lfs f10,12(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 12);
	ctx.f10.f64 = f64(temp.f32);
	// fsubs f7,f10,f12
	ctx.f7.f64 = f64(f32(ctx.f10.f64 - ctx.f12.f64));
	// fdivs f6,f9,f8
	ctx.f6.f64 = f64(f32(ctx.f9.f64 / ctx.f8.f64));
	// fmadds f30,f6,f7,f12
	ctx.f30.f64 = f64(f32(std::fma(ctx.f6.f64, ctx.f7.f64, ctx.f12.f64)));
loc_8233F4B8:
	// fmuls f5,f27,f27
	ctx.f5.f64 = f64(f32(ctx.f27.f64 * ctx.f27.f64));
	// fmadds f4,f31,f31,f5
	ctx.f4.f64 = f64(f32(std::fma(ctx.f31.f64, ctx.f31.f64, ctx.f5.f64)));
	// fmadds f1,f28,f28,f4
	ctx.f1.f64 = f64(f32(std::fma(ctx.f28.f64, ctx.f28.f64, ctx.f4.f64)));
	// bl 0x82a00128
	ctx.lr = 0x8233F4C8;
	sub_82A00128(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// fcmpu cr6,f13,f30
	cr6.Compare(ctx.f13.f64, ctx.f30.f64);
	// bge cr6,0x8233f550
	if (!cr6.lt) goto loc_8233F550;
	// fmr f0,f26
	ctx.f0.f64 = ctx.f26.f64;
	// fcmpu cr6,f13,f29
	cr6.Compare(ctx.f13.f64, ctx.f29.f64);
	// beq cr6,0x8233f4e8
	if (cr6.eq) goto loc_8233F4E8;
	// fsubs f3,f30,f13
	ctx.f3.f64 = f64(f32(ctx.f30.f64 - ctx.f13.f64));
	// fdivs f0,f3,f13
	ctx.f0.f64 = f64(f32(ctx.f3.f64 / ctx.f13.f64));
loc_8233F4E8:
	// fmuls f13,f28,f0
	ctx.f13.f64 = f64(f32(ctx.f28.f64 * ctx.f0.f64));
	// lfs f2,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f2.f64 = f64(temp.f32);
	// fmuls f12,f31,f0
	ctx.f12.f64 = f64(f32(ctx.f31.f64 * ctx.f0.f64));
	// li r3,1
	ctx.r3.s64 = 1;
	// fmuls f0,f27,f0
	ctx.f0.f64 = f64(f32(ctx.f27.f64 * ctx.f0.f64));
	// fadds f1,f2,f13
	ctx.f1.f64 = f64(f32(ctx.f2.f64 + ctx.f13.f64));
	// stfs f1,0(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lfs f11,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f11.f64 = f64(temp.f32);
	// fadds f10,f12,f11
	ctx.f10.f64 = f64(f32(ctx.f12.f64 + ctx.f11.f64));
	// stfs f10,8(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// lfs f9,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f9.f64 = f64(temp.f32);
	// fadds f8,f0,f9
	ctx.f8.f64 = f64(f32(ctx.f0.f64 + ctx.f9.f64));
	// stfs f8,4(r31)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// lfs f7,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f7.f64 = f64(temp.f32);
	// fadds f6,f13,f7
	ctx.f6.f64 = f64(f32(ctx.f13.f64 + ctx.f7.f64));
	// stfs f6,0(r30)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r30.u32 + 0, temp.u32);
	// lfs f5,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f5.f64 = f64(temp.f32);
	// fadds f4,f5,f12
	ctx.f4.f64 = f64(f32(ctx.f5.f64 + ctx.f12.f64));
	// stfs f4,8(r30)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r30.u32 + 8, temp.u32);
	// lfs f3,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f3.f64 = f64(temp.f32);
	// fadds f2,f0,f3
	ctx.f2.f64 = f64(f32(ctx.f0.f64 + ctx.f3.f64));
	// stfs f2,4(r30)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r30.u32 + 4, temp.u32);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03abc
	ctx.lr = 0x8233F54C;
	__restfpr_26(ctx, base);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_8233F550:
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03abc
	ctx.lr = 0x8233F560;
	__restfpr_26(ctx, base);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823533E0) {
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
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lbz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + 0);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// cmplwi cr6,r11,211
	cr6.Compare<u32>(ctx.r11.u32, 211, xer);
	// bgt cr6,0x823538c8
	if (cr6.gt) goto loc_823538C8;
	// lis r12,-32203
	ctx.r12.s64 = -2110455808;
	// addi r12,r12,13336
	ctx.r12.s64 = ctx.r12.s64 + 13336;
	// rlwinm r0,r11,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r11.u32) {
	case 0:
		goto loc_82353838;
	case 1:
		goto loc_82353838;
	case 2:
		goto loc_82353838;
	case 3:
		goto loc_82353838;
	case 4:
		goto loc_823538C8;
	case 5:
		goto loc_823538C8;
	case 6:
		goto loc_823538C8;
	case 7:
		goto loc_823538C8;
	case 8:
		goto loc_823538C8;
	case 9:
		goto loc_823538C8;
	case 10:
		goto loc_823538C8;
	case 11:
		goto loc_823538C8;
	case 12:
		goto loc_823538C8;
	case 13:
		goto loc_823538C8;
	case 14:
		goto loc_823538C8;
	case 15:
		goto loc_823538C8;
	case 16:
		goto loc_823538C8;
	case 17:
		goto loc_823538C8;
	case 18:
		goto loc_823538C8;
	case 19:
		goto loc_823538C8;
	case 20:
		goto loc_823538C8;
	case 21:
		goto loc_823538C8;
	case 22:
		goto loc_823538C8;
	case 23:
		goto loc_823538C8;
	case 24:
		goto loc_823538C8;
	case 25:
		goto loc_823538C8;
	case 26:
		goto loc_823538C8;
	case 27:
		goto loc_823538C8;
	case 28:
		goto loc_823538C8;
	case 29:
		goto loc_823538C8;
	case 30:
		goto loc_823538C8;
	case 31:
		goto loc_823538C8;
	case 32:
		goto loc_823538C8;
	case 33:
		goto loc_823538C8;
	case 34:
		goto loc_823538C8;
	case 35:
		goto loc_823538C8;
	case 36:
		goto loc_823538C8;
	case 37:
		goto loc_823538C8;
	case 38:
		goto loc_823538C8;
	case 39:
		goto loc_823538C8;
	case 40:
		goto loc_823538C8;
	case 41:
		goto loc_823538C8;
	case 42:
		goto loc_823538C8;
	case 43:
		goto loc_823538C8;
	case 44:
		goto loc_823538C8;
	case 45:
		goto loc_823538C8;
	case 46:
		goto loc_823538C8;
	case 47:
		goto loc_823538C8;
	case 48:
		goto loc_823538C8;
	case 49:
		goto loc_823538C8;
	case 50:
		goto loc_823538C8;
	case 51:
		goto loc_823538C8;
	case 52:
		goto loc_823538C8;
	case 53:
		goto loc_823538C8;
	case 54:
		goto loc_823538C8;
	case 55:
		goto loc_823538C8;
	case 56:
		goto loc_823538C8;
	case 57:
		goto loc_823538C8;
	case 58:
		goto loc_823538C8;
	case 59:
		goto loc_823538C8;
	case 60:
		goto loc_823538C8;
	case 61:
		goto loc_823538C8;
	case 62:
		goto loc_823538C8;
	case 63:
		goto loc_823538C8;
	case 64:
		goto loc_823538C8;
	case 65:
		goto loc_823538C8;
	case 66:
		goto loc_823538C8;
	case 67:
		goto loc_823538C8;
	case 68:
		goto loc_823538C8;
	case 69:
		goto loc_823538C8;
	case 70:
		goto loc_823538C8;
	case 71:
		goto loc_823538C8;
	case 72:
		goto loc_823538C8;
	case 73:
		goto loc_823538C8;
	case 74:
		goto loc_823538C8;
	case 75:
		goto loc_823538C8;
	case 76:
		goto loc_823538C8;
	case 77:
		goto loc_823538C8;
	case 78:
		goto loc_823538C8;
	case 79:
		goto loc_823538C8;
	case 80:
		goto loc_823538C8;
	case 81:
		goto loc_823538C8;
	case 82:
		goto loc_823538C8;
	case 83:
		goto loc_823538C8;
	case 84:
		goto loc_823538C8;
	case 85:
		goto loc_823538C8;
	case 86:
		goto loc_823538C8;
	case 87:
		goto loc_823538C8;
	case 88:
		goto loc_823538C8;
	case 89:
		goto loc_823538C8;
	case 90:
		goto loc_823538C8;
	case 91:
		goto loc_823538C8;
	case 92:
		goto loc_823538C8;
	case 93:
		goto loc_823538C8;
	case 94:
		goto loc_823538C8;
	case 95:
		goto loc_823538C8;
	case 96:
		goto loc_823538C8;
	case 97:
		goto loc_823538C8;
	case 98:
		goto loc_823538C8;
	case 99:
		goto loc_823538C8;
	case 100:
		goto loc_823538C8;
	case 101:
		goto loc_823538C8;
	case 102:
		goto loc_823538C8;
	case 103:
		goto loc_823538C8;
	case 104:
		goto loc_823538C8;
	case 105:
		goto loc_823538C8;
	case 106:
		goto loc_823538C8;
	case 107:
		goto loc_823538C8;
	case 108:
		goto loc_823538C8;
	case 109:
		goto loc_823538C8;
	case 110:
		goto loc_823538C8;
	case 111:
		goto loc_823538C8;
	case 112:
		goto loc_823538C8;
	case 113:
		goto loc_823538C8;
	case 114:
		goto loc_823538C8;
	case 115:
		goto loc_823538C8;
	case 116:
		goto loc_823538C8;
	case 117:
		goto loc_823538C8;
	case 118:
		goto loc_823538C8;
	case 119:
		goto loc_823538C8;
	case 120:
		goto loc_823538C8;
	case 121:
		goto loc_823538C8;
	case 122:
		goto loc_823538C8;
	case 123:
		goto loc_823538C8;
	case 124:
		goto loc_823538C8;
	case 125:
		goto loc_823538C8;
	case 126:
		goto loc_823538C8;
	case 127:
		goto loc_823538C8;
	case 128:
		goto loc_823538C8;
	case 129:
		goto loc_823538C8;
	case 130:
		goto loc_823538C8;
	case 131:
		goto loc_823538C8;
	case 132:
		goto loc_823538C8;
	case 133:
		goto loc_823538C8;
	case 134:
		goto loc_823538C8;
	case 135:
		goto loc_823538C8;
	case 136:
		goto loc_823538C8;
	case 137:
		goto loc_823538C8;
	case 138:
		goto loc_823538C8;
	case 139:
		goto loc_823538C8;
	case 140:
		goto loc_823538C8;
	case 141:
		goto loc_823538C8;
	case 142:
		goto loc_823538C8;
	case 143:
		goto loc_82353768;
	case 144:
		goto loc_823537B0;
	case 145:
		goto loc_823538C8;
	case 146:
		goto loc_823538C8;
	case 147:
		goto loc_823538C8;
	case 148:
		goto loc_823538C8;
	case 149:
		goto loc_823538C8;
	case 150:
		goto loc_823538C8;
	case 151:
		goto loc_823538C8;
	case 152:
		goto loc_823538C8;
	case 153:
		goto loc_823538C8;
	case 154:
		goto loc_823538C8;
	case 155:
		goto loc_823538C8;
	case 156:
		goto loc_823538C8;
	case 157:
		goto loc_823538C8;
	case 158:
		goto loc_823538C8;
	case 159:
		goto loc_82353774;
	case 160:
		goto loc_8235385C;
	case 161:
		goto loc_82353774;
	case 162:
		goto loc_823538C8;
	case 163:
		goto loc_823538C8;
	case 164:
		goto loc_823538C8;
	case 165:
		goto loc_823538C8;
	case 166:
		goto loc_823538C8;
	case 167:
		goto loc_823538C8;
	case 168:
		goto loc_823538C8;
	case 169:
		goto loc_823538C8;
	case 170:
		goto loc_823538C8;
	case 171:
		goto loc_823538C8;
	case 172:
		goto loc_823538C8;
	case 173:
		goto loc_823538C8;
	case 174:
		goto loc_823538C8;
	case 175:
		goto loc_823538C8;
	case 176:
		goto loc_823538C8;
	case 177:
		goto loc_823538C8;
	case 178:
		goto loc_823538C8;
	case 179:
		goto loc_823538C8;
	case 180:
		goto loc_823538C8;
	case 181:
		goto loc_823538C8;
	case 182:
		goto loc_823538C8;
	case 183:
		goto loc_823538C8;
	case 184:
		goto loc_823538C8;
	case 185:
		goto loc_823538C8;
	case 186:
		goto loc_823538C8;
	case 187:
		goto loc_823538C8;
	case 188:
		goto loc_823538C8;
	case 189:
		goto loc_823538C8;
	case 190:
		goto loc_823538C8;
	case 191:
		goto loc_823538C8;
	case 192:
		goto loc_823538C8;
	case 193:
		goto loc_823538C8;
	case 194:
		goto loc_823538C8;
	case 195:
		goto loc_823538C8;
	case 196:
		goto loc_823538C8;
	case 197:
		goto loc_823538C8;
	case 198:
		goto loc_823538C8;
	case 199:
		goto loc_823538C8;
	case 200:
		goto loc_823538C8;
	case 201:
		goto loc_823538C8;
	case 202:
		goto loc_823538C8;
	case 203:
		goto loc_823538C8;
	case 204:
		goto loc_823538C8;
	case 205:
		goto loc_823538C8;
	case 206:
		goto loc_823538C8;
	case 207:
		goto loc_823538C8;
	case 208:
		goto loc_823538C8;
	case 209:
		goto loc_823538C8;
	case 210:
		goto loc_823538C8;
	case 211:
		goto loc_8235378C;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_82353768:
	// lbz r4,2(r3)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r3.u32 + 2);
	// lbz r3,1(r3)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r3.u32 + 1);
	// bl 0x823507c0
	ctx.lr = 0x82353774;
	sub_823507C0(ctx, base);
loc_82353774:
	// li r3,1
	ctx.r3.s64 = 1;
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
loc_8235378C:
	// lbz r4,3(r3)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r3.u32 + 3);
	// lbz r3,1(r3)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r3.u32 + 1);
	// bl 0x823507c0
	ctx.lr = 0x82353798;
	sub_823507C0(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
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
loc_823537B0:
	// lbz r11,1(r3)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + 1);
	// lbz r9,2(r3)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r3.u32 + 2);
	// cmpwi cr6,r11,32
	cr6.Compare<i32>(ctx.r11.s32, 32, xer);
	// beq cr6,0x823537d0
	if (cr6.eq) goto loc_823537D0;
	// cmpwi cr6,r11,33
	cr6.Compare<i32>(ctx.r11.s32, 33, xer);
	// bne cr6,0x823537d4
	if (!cr6.eq) goto loc_823537D4;
	// li r11,10
	ctx.r11.s64 = 10;
	// b 0x823537d4
	goto loc_823537D4;
loc_823537D0:
	// li r11,4
	ctx.r11.s64 = 4;
loc_823537D4:
	// rlwinm r10,r11,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// stw r9,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r9.u32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// li r9,0
	ctx.r9.s64 = 0;
	// lwz r11,-18220(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -18220);
	// stw r9,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r9.u32);
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// ld r4,0(r10)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// lwz r3,-18168(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + -18168);
	// ld r11,56(r10)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r10.u32 + 56);
	// ld r5,8(r10)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r10.u32 + 8);
	// ld r6,16(r10)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r10.u32 + 16);
	// ld r7,24(r10)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r10.u32 + 24);
	// ld r8,32(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 32);
	// ld r9,40(r10)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r10.u32 + 40);
	// ld r10,48(r10)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r10.u32 + 48);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// bl 0x8277f360
	ctx.lr = 0x82353820;
	sub_8277F360(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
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
loc_82353838:
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r3,1
	ctx.r3.s64 = 1;
	// stw r11,-18192(r10)
	REX_STORE_U32(ctx.r10.u32 + -18192, ctx.r11.u32);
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
loc_8235385C:
	// lbz r10,1(r3)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + 1);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r8,2(r3)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r3.u32 + 2);
	// li r7,0
	ctx.r7.s64 = 0;
	// rotlwi r10,r10,6
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r10.u32, 6);
	// addi r11,r11,-28544
	ctx.r11.s64 = ctx.r11.s64 + -28544;
	// lis r9,-31997
	ctx.r9.s64 = -2096955392;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r7,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r7.u32);
	// stw r8,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r8.u32);
	// lwz r3,-18168(r9)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r9.u32 + -18168);
	// ld r31,56(r11)
	ctx.r31.u64 = REX_LOAD_U64(ctx.r11.u32 + 56);
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// ld r5,8(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 8);
	// ld r6,16(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 16);
	// ld r7,24(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 24);
	// ld r8,32(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 32);
	// ld r9,40(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 40);
	// ld r10,48(r11)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r11.u32 + 48);
	// std r31,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r31.u64);
	// bl 0x8277f360
	ctx.lr = 0x823538B0;
	sub_8277F360(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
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
loc_823538C8:
	// li r3,0
	ctx.r3.s64 = 0;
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

DEFINE_REX_FUNC(sub_82373E50) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x82373E58;
	__savegprlr_25(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// li r29,1
	ctx.r29.s64 = 1;
	// addi r26,r11,6448
	ctx.r26.s64 = ctx.r11.s64 + 6448;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,0(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// lwz r10,80(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// slw r11,r29,r11
	ctx.r11.u64 = ctx.r11.u8 & 0x20 ? 0 : (ctx.r29.u32 << (ctx.r11.u8 & 0x3F));
	// and r9,r10,r11
	ctx.r9.u64 = ctx.r10.u64 & ctx.r11.u64;
	// cmpwi cr6,r9,0
	cr6.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq cr6,0x823740c4
	if (cr6.eq) goto loc_823740C4;
	// xor r8,r10,r11
	ctx.r8.u64 = ctx.r10.u64 ^ ctx.r11.u64;
	// lwz r25,76(r31)
	ctx.r25.u64 = REX_LOAD_U32(ctx.r31.u32 + 76);
	// cmpwi cr6,r25,0
	cr6.Compare<i32>(ctx.r25.s32, 0, xer);
	// stw r8,80(r31)
	REX_STORE_U32(ctx.r31.u32 + 80, ctx.r8.u32);
	// ble cr6,0x82373ea0
	if (!cr6.gt) goto loc_82373EA0;
	// li r27,3
	ctx.r27.s64 = 3;
	// b 0x82373f20
	goto loc_82373F20;
loc_82373EA0:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// cmpwi cr6,r11,-1
	cr6.Compare<i32>(ctx.r11.s32, -1, xer);
	// bgt cr6,0x82373ee4
	if (cr6.gt) goto loc_82373EE4;
	// lwz r7,16(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmpwi cr6,r7,-1
	cr6.Compare<i32>(ctx.r7.s32, -1, xer);
	// bgt cr6,0x82373ec0
	if (cr6.gt) goto loc_82373EC0;
	// li r27,-1
	ctx.r27.s64 = -1;
	// b 0x82373f20
	goto loc_82373F20;
loc_82373EC0:
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f13,52(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 52);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// bne cr6,0x82373edc
	if (!cr6.eq) goto loc_82373EDC;
	// li r27,4
	ctx.r27.s64 = 4;
	// b 0x82373f20
	goto loc_82373F20;
loc_82373EDC:
	// li r27,5
	ctx.r27.s64 = 5;
	// b 0x82373f20
	goto loc_82373F20;
loc_82373EE4:
	// lwz r6,16(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmpw cr6,r11,r6
	cr6.Compare<i32>(ctx.r11.s32, ctx.r6.s32, xer);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// bne cr6,0x82373f0c
	if (!cr6.eq) goto loc_82373F0C;
	// lfs f12,52(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 52);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// bne cr6,0x82373f1c
	if (!cr6.eq) goto loc_82373F1C;
	// li r27,0
	ctx.r27.s64 = 0;
	// b 0x82373f20
	goto loc_82373F20;
loc_82373F0C:
	// lfs f11,52(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 52);
	ctx.f11.f64 = f64(temp.f32);
	// mr r27,r29
	ctx.r27.u64 = ctx.r29.u64;
	// fcmpu cr6,f11,f0
	cr6.Compare(ctx.f11.f64, ctx.f0.f64);
	// beq cr6,0x82373f20
	if (cr6.eq) goto loc_82373F20;
loc_82373F1C:
	// li r27,2
	ctx.r27.s64 = 2;
loc_82373F20:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r11,6395(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 6395);
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// beq cr6,0x82373f38
	if (cr6.eq) goto loc_82373F38;
	// cmplwi cr6,r11,2
	cr6.Compare<u32>(ctx.r11.u32, 2, xer);
	// bne cr6,0x82373f48
	if (!cr6.eq) goto loc_82373F48;
loc_82373F38:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r5,-14022(r11)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r11.u32 + -14022);
	// cmplwi cr6,r5,2
	cr6.Compare<u32>(ctx.r5.u32, 2, xer);
	// beq cr6,0x82373f9c
	if (cr6.eq) goto loc_82373F9C;
loc_82373F48:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,27184
	ctx.r11.s64 = ctx.r11.s64 + 27184;
	// lbz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplwi cr6,r4,1
	cr6.Compare<u32>(ctx.r4.u32, 1, xer);
	// bne cr6,0x82373f68
	if (!cr6.eq) goto loc_82373F68;
	// lbz r3,2(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 2);
	// cmplwi cr6,r3,1
	cr6.Compare<u32>(ctx.r3.u32, 1, xer);
	// bne cr6,0x82373f9c
	if (!cr6.eq) goto loc_82373F9C;
loc_82373F68:
	// li r28,0
	ctx.r28.s64 = 0;
	// li r30,0
	ctx.r30.s64 = 0;
loc_82373F70:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8234eee0
	ctx.lr = 0x82373F78;
	sub_8234EEE0(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x82373f84
	if (cr6.eq) goto loc_82373F84;
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
loc_82373F84:
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmpwi cr6,r30,3
	cr6.Compare<i32>(ctx.r30.s32, 3, xer);
	// blt cr6,0x82373f70
	if (cr6.lt) goto loc_82373F70;
	// cmpwi cr6,r28,2
	cr6.Compare<i32>(ctx.r28.s32, 2, xer);
	// blt cr6,0x82373f9c
	if (cr6.lt) goto loc_82373F9C;
	// li r29,0
	ctx.r29.s64 = 0;
loc_82373F9C:
	// cmplwi cr6,r27,5
	cr6.Compare<u32>(ctx.r27.u32, 5, xer);
	// bgt cr6,0x823740c4
	if (cr6.gt) goto loc_823740C4;
	// lis r12,-32201
	ctx.r12.s64 = -2110324736;
	// addi r12,r12,16316
	ctx.r12.s64 = ctx.r12.s64 + 16316;
	// rlwinm r0,r27,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r27.u32) {
	case 0:
		goto loc_82373FD4;
	case 1:
		goto loc_82373FF4;
	case 2:
		goto loc_82374020;
	case 3:
		goto loc_823740A4;
	case 4:
		goto loc_82374054;
	case 5:
		goto loc_82374078;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_82373FD4:
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// lwz r5,12(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// mr r6,r26
	ctx.r6.u64 = ctx.r26.u64;
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// bl 0x82374fa0
	ctx.lr = 0x82373FEC;
	sub_82374FA0(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_82373FF4:
	// mr r10,r29
	ctx.r10.u64 = ctx.r29.u64;
	// lfs f2,48(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 48);
	ctx.f2.f64 = f64(temp.f32);
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// lwz r7,16(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lfs f1,44(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 44);
	ctx.f1.f64 = f64(temp.f32);
	// lwz r5,12(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// bl 0x82375330
	ctx.lr = 0x82374018;
	sub_82375330(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_82374020:
	// lfs f3,52(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 52);
	ctx.f3.f64 = f64(temp.f32);
	// lwz r9,20(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lfs f2,48(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 48);
	ctx.f2.f64 = f64(temp.f32);
	// lwz r7,16(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lfs f1,44(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 44);
	ctx.f1.f64 = f64(temp.f32);
	// lwz r5,12(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// stw r29,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r29.u32);
	// stw r26,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r26.u32);
	// bl 0x82375a50
	ctx.lr = 0x8237404C;
	sub_82375A50(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_82374054:
	// mr r8,r29
	ctx.r8.u64 = ctx.r29.u64;
	// lfs f1,48(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 48);
	ctx.f1.f64 = f64(temp.f32);
	// mr r7,r26
	ctx.r7.u64 = ctx.r26.u64;
	// lwz r5,16(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// bl 0x823769c0
	ctx.lr = 0x82374070;
	sub_823769C0(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_82374078:
	// mr r10,r29
	ctx.r10.u64 = ctx.r29.u64;
	// lfs f2,52(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 52);
	ctx.f2.f64 = f64(temp.f32);
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// lwz r7,20(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lfs f1,48(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 48);
	ctx.f1.f64 = f64(temp.f32);
	// lwz r5,16(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// bl 0x82377148
	ctx.lr = 0x8237409C;
	sub_82377148(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_823740A4:
	// mr r9,r29
	ctx.r9.u64 = ctx.r29.u64;
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r8,r26
	ctx.r8.u64 = ctx.r26.u64;
	// lwz r3,8(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// addi r7,r31,44
	ctx.r7.s64 = ctx.r31.s64 + 44;
	// addi r6,r31,12
	ctx.r6.s64 = ctx.r31.s64 + 12;
	// mr r5,r25
	ctx.r5.u64 = ctx.r25.u64;
	// bl 0x823763a0
	ctx.lr = 0x823740C4;
	sub_823763A0(ctx, base);
loc_823740C4:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82382F18) {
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
	// bl 0x8237e0b8
	ctx.lr = 0x82382F30;
	sub_8237E0B8(ctx, base);
	// bl 0x82384c48
	ctx.lr = 0x82382F34;
	sub_82384C48(ctx, base);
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

DEFINE_REX_FUNC(sub_82385160) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r11,r11,-4856
	ctx.r11.s64 = ctx.r11.s64 + -4856;
	// li r10,0
	ctx.r10.s64 = 0;
loc_82385170:
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// cmpw cr6,r8,r4
	cr6.Compare<i32>(ctx.r8.s32, ctx.r4.s32, xer);
	// beq cr6,0x82385190
	if (cr6.eq) goto loc_82385190;
	// addi r10,r10,28
	ctx.r10.s64 = ctx.r10.s64 + 28;
	// addi r11,r11,28
	ctx.r11.s64 = ctx.r11.s64 + 28;
	// cmplwi cr6,r10,280
	cr6.Compare<u32>(ctx.r10.u32, 280, xer);
	// blt cr6,0x82385170
	if (cr6.lt) goto loc_82385170;
loc_82385190:
	// lwz r7,12(r9)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// bne cr6,0x823851a4
	if (!cr6.eq) goto loc_823851A4;
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_823851A4:
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r6,5
	ctx.r6.s64 = 327680;
	// addi r11,r11,15776
	ctx.r11.s64 = ctx.r11.s64 + 15776;
	// ori r5,r6,64
	ctx.r5.u64 = ctx.r6.u64 | 64;
	// lwzx r10,r11,r5
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r5.u32);
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// beqlr cr6
	if (cr6.eq) return;
	// lis r4,5
	ctx.r4.s64 = 327680;
	// ori r10,r4,68
	ctx.r10.u64 = ctx.r4.u64 | 68;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beqlr cr6
	if (cr6.eq) return;
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82388940) {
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
	// li r31,0
	ctx.r31.s64 = 0;
	// lis r11,-31996
	ctx.r11.s64 = -2096889856;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// addi r11,r11,-19084
	ctx.r11.s64 = ctx.r11.s64 + -19084;
	// stb r10,3(r11)
	REX_STORE_U8(ctx.r11.u32 + 3, ctx.r10.u8);
	// bl 0x823bb078
	ctx.lr = 0x82388968;
	sub_823BB078(ctx, base);
	// bl 0x82388e40
	ctx.lr = 0x8238896C;
	sub_82388E40(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x823b6880
	ctx.lr = 0x82388974;
	sub_823B6880(ctx, base);
	// lis r11,-31996
	ctx.r11.s64 = -2096889856;
	// lis r9,-32251
	ctx.r9.s64 = -2113601536;
	// addi r10,r11,-19060
	ctx.r10.s64 = ctx.r11.s64 + -19060;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lis r8,-31974
	ctx.r8.s64 = -2095448064;
	// lfs f13,-400(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// mr r9,r31
	ctx.r9.u64 = ctx.r31.u64;
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31937
	ctx.r11.s64 = -2093023232;
	// addi r11,r11,15984
	ctx.r11.s64 = ctx.r11.s64 + 15984;
	// stw r9,22928(r8)
	REX_STORE_U32(ctx.r8.u32 + 22928, ctx.r9.u32);
	// lis r8,-31974
	ctx.r8.s64 = -2095448064;
	// stfs f0,0(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// stfs f0,4(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// stw r9,22932(r8)
	REX_STORE_U32(ctx.r8.u32 + 22932, ctx.r9.u32);
	// stfs f13,8(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 8, temp.u32);
	// li r9,-1
	ctx.r9.s64 = -1;
	// stfs f13,12(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 12, temp.u32);
	// lis r8,-32056
	ctx.r8.s64 = -2100822016;
	// stfs f0,16(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// stfs f0,20(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// stfs f13,24(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
	// stfs f13,28(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 28, temp.u32);
	// stfs f0,32(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 32, temp.u32);
	// sth r9,-25836(r8)
	REX_STORE_U16(ctx.r8.u32 + -25836, ctx.r9.u16);
	// stfs f0,36(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 36, temp.u32);
	// lis r8,-32056
	ctx.r8.s64 = -2100822016;
	// stfs f13,40(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 40, temp.u32);
	// stfs f13,44(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 44, temp.u32);
	// stfs f0,48(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 48, temp.u32);
	// stfs f0,52(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 52, temp.u32);
	// stfs f13,56(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 56, temp.u32);
	// sth r9,-25832(r8)
	REX_STORE_U16(ctx.r8.u32 + -25832, ctx.r9.u16);
	// stfs f13,60(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 60, temp.u32);
	// lis r9,32767
	ctx.r9.s64 = 2147418112;
	// stfs f0,64(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 64, temp.u32);
	// lis r8,-32056
	ctx.r8.s64 = -2100822016;
	// stfs f0,68(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 68, temp.u32);
	// ori r9,r9,65535
	ctx.r9.u64 = ctx.r9.u64 | 65535;
	// stfs f13,72(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 72, temp.u32);
	// stfs f13,76(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 76, temp.u32);
	// stfs f0,80(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 80, temp.u32);
	// stfs f0,84(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 84, temp.u32);
	// stfs f13,88(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 88, temp.u32);
	// stw r9,-25828(r8)
	REX_STORE_U32(ctx.r8.u32 + -25828, ctx.r9.u32);
	// stfs f13,92(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 92, temp.u32);
	// lis r8,-31996
	ctx.r8.s64 = -2096889856;
	// stfs f0,96(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 96, temp.u32);
	// mr r9,r31
	ctx.r9.u64 = ctx.r31.u64;
	// stfs f0,100(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 100, temp.u32);
	// stfs f13,104(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 104, temp.u32);
	// stfs f13,108(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 108, temp.u32);
	// stfs f0,112(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 112, temp.u32);
	// stfs f0,116(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 116, temp.u32);
	// stw r9,1200(r8)
	REX_STORE_U32(ctx.r8.u32 + 1200, ctx.r9.u32);
	// stfs f13,120(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 120, temp.u32);
	// lis r8,-31974
	ctx.r8.s64 = -2095448064;
	// stfs f13,124(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 124, temp.u32);
	// stfs f0,128(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 128, temp.u32);
	// stfs f0,132(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 132, temp.u32);
	// stfs f13,136(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 136, temp.u32);
	// stfs f13,140(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 140, temp.u32);
	// stw r9,24424(r8)
	REX_STORE_U32(ctx.r8.u32 + 24424, ctx.r9.u32);
	// stfs f0,144(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 144, temp.u32);
	// stfs f0,148(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 148, temp.u32);
	// stfs f13,152(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 152, temp.u32);
	// stfs f13,156(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 156, temp.u32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lfs f12,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// stfs f12,-15220(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + -15220, temp.u32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f12,23196(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23196);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// stw r31,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r31.u32);
	// stw r31,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r31.u32);
	// stw r31,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r31.u32);
	// stfs f12,-15108(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + -15108, temp.u32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f0,22920(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 22920, temp.u32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f0,22924(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 22924, temp.u32);
	// lis r11,-31996
	ctx.r11.s64 = -2096889856;
	// stfs f13,1244(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 1244, temp.u32);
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

DEFINE_REX_FUNC(sub_82395748) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc4
	ctx.lr = 0x82395750;
	__savegprlr_15(ctx, base);
	// stfd f29,-168(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -168, ctx.f29.u64);
	// stfd f30,-160(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -160, ctx.f30.u64);
	// stfd f31,-152(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -152, ctx.f31.u64);
	// stwu r1,-368(r1)
	ea = -368 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lis r11,-31996
	ctx.r11.s64 = -2096889856;
	// li r9,350
	ctx.r9.s64 = 350;
	// addi r31,r11,-4632
	ctx.r31.s64 = ctx.r11.s64 + -4632;
	// li r8,640
	ctx.r8.s64 = 640;
	// lfs f29,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f29.f64 = f64(temp.f32);
	// li r10,930
	ctx.r10.s64 = 930;
	// mr r22,r4
	ctx.r22.u64 = ctx.r4.u64;
	// fmr f2,f29
	ctx.f2.f64 = ctx.f29.f64;
	// sth r9,114(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 114, ctx.r9.u16);
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// lhz r11,34(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 34);
	// lis r4,11
	ctx.r4.s64 = 720896;
	// sth r9,118(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 118, ctx.r9.u16);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// sth r10,116(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 116, ctx.r10.u16);
	// extsh r11,r11
	ctx.r11.s64 = ctx.r11.s16;
	// sth r10,120(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 120, ctx.r10.u16);
	// li r10,130
	ctx.r10.s64 = 130;
	// addi r9,r11,95
	ctx.r9.s64 = ctx.r11.s64 + 95;
	// sth r8,112(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 112, ctx.r8.u16);
	// sth r8,122(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 122, ctx.r8.u16);
	// ori r4,r4,155
	ctx.r4.u64 = ctx.r4.u64 | 155;
	// lfs f1,16(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// sth r10,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r10.u16);
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r8,r10,95
	ctx.r8.s64 = ctx.r10.s64 + 95;
	// extsh r10,r9
	ctx.r10.s64 = ctx.r9.s16;
	// extsh r9,r8
	ctx.r9.s64 = ctx.r8.s16;
	// rlwinm r8,r11,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// mr r19,r9
	ctx.r19.u64 = ctx.r9.u64;
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// sth r10,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r10.u16);
	// addi r7,r11,95
	ctx.r7.s64 = ctx.r11.s64 + 95;
	// sth r10,100(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 100, ctx.r10.u16);
	// sth r9,102(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 102, ctx.r9.u16);
	// sth r19,104(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 104, ctx.r19.u16);
	// sth r7,106(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 106, ctx.r7.u16);
	// bl 0x82393700
	ctx.lr = 0x823957FC;
	sub_82393700(ctx, base);
	// extsh r21,r22
	ctx.r21.s64 = ctx.r22.s16;
	// fmr f2,f29
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f29.f64;
	// addi r26,r31,56
	ctx.r26.s64 = ctx.r31.s64 + 56;
	// rlwinm r27,r21,2,0,29
	ctx.r27.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r11,r21,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// li r23,0
	ctx.r23.s64 = 0;
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// li r10,16
	ctx.r10.s64 = 16;
	// li r6,2
	ctx.r6.s64 = 2;
	// lhzx r29,r11,r5
	ctx.r29.u64 = REX_LOAD_U16(ctx.r11.u32 + ctx.r5.u32);
	// lhzx r28,r11,r4
	ctx.r28.u64 = REX_LOAD_U16(ctx.r11.u32 + ctx.r4.u32);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// stw r23,132(r3)
	REX_STORE_U32(ctx.r3.u32 + 132, ctx.r23.u32);
	// lfs f3,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f3.f64 = f64(temp.f32);
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// lfs f1,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82391248
	ctx.lr = 0x8239584C;
	sub_82391248(ctx, base);
	// lfs f3,24(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f3.f64 = f64(temp.f32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r6,2
	ctx.r6.s64 = 2;
	// lfs f1,16(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// fmr f2,f3
	ctx.f2.f64 = ctx.f3.f64;
	// bl 0x823913a8
	ctx.lr = 0x82395870;
	sub_823913A8(ctx, base);
	// li r15,2
	ctx.r15.s64 = 2;
	// cmpwi cr6,r21,4
	cr6.Compare<i32>(ctx.r21.s32, 4, xer);
	// lis r16,-32232
	ctx.r16.s64 = -2112356352;
	// bne cr6,0x823958dc
	if (!cr6.eq) goto loc_823958DC;
	// lbz r11,88(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 88);
	// li r9,1
	ctx.r9.s64 = 1;
	// li r6,2
	ctx.r6.s64 = 2;
	// lbz r10,86(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 86);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// lfs f1,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// lfs f2,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f2.f64 = f64(temp.f32);
	// stb r11,95(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 95, ctx.r11.u8);
	// lbz r11,87(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 87);
	// stb r11,87(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 87, ctx.r11.u8);
	// bl 0x82392d00
	ctx.lr = 0x823958B4;
	sub_82392D00(ctx, base);
	// li r8,2
	ctx.r8.s64 = 2;
	// lfs f1,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// lbz r5,87(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 87);
	// lfs f2,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f2.f64 = f64(temp.f32);
	// lbz r4,86(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 86);
	// bl 0x823919b8
	ctx.lr = 0x823958D8;
	sub_823919B8(ctx, base);
	// b 0x823959e0
	goto loc_823959E0;
loc_823958DC:
	// lwzx r25,r27,r26
	ctx.r25.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// lwz r8,100(r25)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r25.u32 + 100);
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x82395964
	if (cr6.eq) goto loc_82395964;
	// lwz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82395964
	if (cr6.eq) goto loc_82395964;
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82395448
	ctx.lr = 0x82395904;
	sub_82395448(ctx, base);
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// lfs f0,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f0.f64 = f64(temp.f32);
	// addi r5,r1,128
	ctx.r5.s64 = ctx.r1.s64 + 128;
	// extsh r10,r10
	ctx.r10.s64 = ctx.r10.s16;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// std r23,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r23.u64);
	// li r3,4
	ctx.r3.s64 = 4;
	// std r23,8(r11)
	REX_STORE_U64(ctx.r11.u32 + 8, ctx.r23.u64);
	// std r23,16(r11)
	REX_STORE_U64(ctx.r11.u32 + 16, ctx.r23.u64);
	// std r23,24(r11)
	REX_STORE_U64(ctx.r11.u32 + 24, ctx.r23.u64);
	// stw r10,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r10.u32);
	// lwz r9,4(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// stfs f0,144(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, temp.u32);
	// lfs f0,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f0.f64 = f64(temp.f32);
	// sth r28,136(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 136, ctx.r28.u16);
	// stfs f0,148(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 148, temp.u32);
	// sth r29,138(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 138, ctx.r29.u16);
	// stb r15,140(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 140, ctx.r15.u8);
	// stw r9,152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 152, ctx.r9.u32);
	// lwz r8,0(r8)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x82395960;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// b 0x823959b0
	goto loc_823959B0;
loc_82395964:
	// cmpwi cr6,r21,5
	cr6.Compare<i32>(ctx.r21.s32, 5, xer);
	// bne cr6,0x82395974
	if (!cr6.eq) goto loc_82395974;
	// lfs f0,7728(r16)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r16.u32 + 7728);
	ctx.f0.f64 = f64(temp.f32);
	// b 0x82395978
	goto loc_82395978;
loc_82395974:
	// fmr f0,f29
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f29.f64;
loc_82395978:
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82395448
	ctx.lr = 0x82395984;
	sub_82395448(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lfs f13,24(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f13.f64 = f64(temp.f32);
	// li r10,1
	ctx.r10.s64 = 1;
	// li r7,2
	ctx.r7.s64 = 2;
	// lfs f1,16(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// fmuls f2,f0,f13
	ctx.f2.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// bl 0x82392528
	ctx.lr = 0x823959B0;
	sub_82392528(ctx, base);
loc_823959B0:
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82395448
	ctx.lr = 0x823959BC;
	sub_82395448(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r7,2
	ctx.r7.s64 = 2;
	// lfs f1,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// lfs f2,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f2.f64 = f64(temp.f32);
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// bl 0x823916a0
	ctx.lr = 0x823959E0;
	sub_823916A0(ctx, base);
loc_823959E0:
	// lbz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 36);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// bne cr6,0x82395a10
	if (!cr6.eq) goto loc_82395A10;
	// lfs f13,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f13.f64 = f64(temp.f32);
	// li r8,0
	ctx.r8.s64 = 0;
	// lfs f0,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// li r6,2
	ctx.r6.s64 = 2;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// fmuls f1,f13,f0
	ctx.f1.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// bl 0x82393188
	ctx.lr = 0x82395A10;
	sub_82393188(ctx, base);
loc_82395A10:
	// lhz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// mr r25,r23
	ctx.r25.u64 = ctx.r23.u64;
	// extsh r5,r6
	ctx.r5.s64 = ctx.r6.s16;
	// cmpwi cr6,r5,0
	cr6.Compare<i32>(ctx.r5.s32, 0, xer);
	// ble cr6,0x82395cc0
	if (!cr6.gt) goto loc_82395CC0;
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// li r17,1
	ctx.r17.s64 = 1;
	// addi r18,r11,-604
	ctx.r18.s64 = ctx.r11.s64 + -604;
	// li r20,3
	ctx.r20.s64 = 3;
	// lfs f30,-32604(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -32604);
	ctx.f30.f64 = f64(temp.f32);
loc_82395A3C:
	// rlwinm r27,r25,2,0,29
	ctx.r27.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 2) & 0xFFFFFFFC;
	// lhz r4,16(r31)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r31.u32 + 16);
	// addi r26,r31,56
	ctx.r26.s64 = ctx.r31.s64 + 56;
	// extsh r3,r4
	ctx.r3.s64 = ctx.r4.s16;
	// cmpw cr6,r25,r3
	cr6.Compare<i32>(ctx.r25.s32, ctx.r3.s32, xer);
	// lwzx r9,r27,r26
	ctx.r9.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// lwz r24,100(r9)
	ctx.r24.u64 = REX_LOAD_U32(ctx.r9.u32 + 100);
	// bne cr6,0x82395a64
	if (!cr6.eq) goto loc_82395A64;
	// lfs f31,20(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f31.f64 = f64(temp.f32);
	// b 0x82395a68
	goto loc_82395A68;
loc_82395A64:
	// fmr f31,f29
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f29.f64;
loc_82395A68:
	// cmpw cr6,r25,r21
	cr6.Compare<i32>(ctx.r25.s32, ctx.r21.s32, xer);
	// beq cr6,0x82395cac
	if (cr6.eq) goto loc_82395CAC;
	// lwz r11,40(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 40);
	// rlwinm r10,r25,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r8,r10,r11
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x82395aa4
	if (cr6.eq) goto loc_82395AA4;
	// rotlwi r11,r8,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r8.u32, 0);
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r10,4(r7)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// add r6,r10,r11
	ctx.r6.u64 = ctx.r10.u64 + ctx.r11.u64;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
	// lbz r5,20(r6)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r6.u32 + 20);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// bne cr6,0x82395aa8
	if (!cr6.eq) goto loc_82395AA8;
loc_82395AA4:
	// mr r11,r23
	ctx.r11.u64 = ctx.r23.u64;
loc_82395AA8:
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// bne cr6,0x82395abc
	if (!cr6.eq) goto loc_82395ABC;
	// stw r15,132(r9)
	REX_STORE_U32(ctx.r9.u32 + 132, ctx.r15.u32);
	// b 0x82395ac0
	goto loc_82395AC0;
loc_82395ABC:
	// stw r17,132(r9)
	REX_STORE_U32(ctx.r9.u32 + 132, ctx.r17.u32);
loc_82395AC0:
	// rlwinm r11,r25,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 1) & 0xFFFFFFFE;
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// addi r8,r1,112
	ctx.r8.s64 = ctx.r1.s64 + 112;
	// fmr f2,f29
	ctx.f2.f64 = ctx.f29.f64;
	// li r10,16
	ctx.r10.s64 = 16;
	// fmr f1,f29
	ctx.f1.f64 = ctx.f29.f64;
	// li r6,3
	ctx.r6.s64 = 3;
	// lhzx r29,r11,r9
	ctx.r29.u64 = REX_LOAD_U16(ctx.r11.u32 + ctx.r9.u32);
	// lhzx r28,r11,r8
	ctx.r28.u64 = REX_LOAD_U16(ctx.r11.u32 + ctx.r8.u32);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x82391248
	ctx.lr = 0x82395AF8;
	sub_82391248(ctx, base);
	// li r10,16
	ctx.r10.s64 = 16;
	// li r6,3
	ctx.r6.s64 = 3;
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// fmr f3,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f3.f64 = ctx.f31.f64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// fmr f2,f29
	ctx.f2.f64 = ctx.f29.f64;
	// fmr f1,f29
	ctx.f1.f64 = ctx.f29.f64;
	// bl 0x82391248
	ctx.lr = 0x82395B1C;
	sub_82391248(ctx, base);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r6,3
	ctx.r6.s64 = 3;
	// lfs f1,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// bl 0x823913a8
	ctx.lr = 0x82395B40;
	sub_823913A8(ctx, base);
	// cmpwi cr6,r25,4
	cr6.Compare<i32>(ctx.r25.s32, 4, xer);
	// bne cr6,0x82395bac
	if (!cr6.eq) goto loc_82395BAC;
	// lbz r11,88(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 88);
	// lfs f12,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f12.f64 = f64(temp.f32);
	// li r9,0
	ctx.r9.s64 = 0;
	// lbz r10,86(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 86);
	// li r6,3
	ctx.r6.s64 = 3;
	// lwz r3,72(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 72);
	// mr r5,r19
	ctx.r5.u64 = ctx.r19.u64;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// li r4,930
	ctx.r4.s64 = 930;
	// fmuls f1,f12,f30
	ctx.f1.f64 = f64(f32(ctx.f12.f64 * ctx.f30.f64));
	// stb r11,95(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 95, ctx.r11.u8);
	// lbz r11,87(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 87);
	// stb r11,87(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 87, ctx.r11.u8);
	// bl 0x82392d00
	ctx.lr = 0x82395B80;
	sub_82392D00(ctx, base);
	// lfs f11,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f11.f64 = f64(temp.f32);
	// li r8,2
	ctx.r8.s64 = 2;
	// mr r7,r19
	ctx.r7.u64 = ctx.r19.u64;
	// lbz r5,87(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 87);
	// li r6,930
	ctx.r6.s64 = 930;
	// lbz r4,86(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 86);
	// lwz r3,72(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 72);
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// fmuls f1,f11,f30
	ctx.f1.f64 = f64(f32(ctx.f11.f64 * ctx.f30.f64));
	// bl 0x823919b8
	ctx.lr = 0x82395BA8;
	sub_823919B8(ctx, base);
	// b 0x82395cac
	goto loc_82395CAC;
loc_82395BAC:
	// cmplwi cr6,r24,0
	cr6.Compare<u32>(ctx.r24.u32, 0, xer);
	// beq cr6,0x82395c2c
	if (cr6.eq) goto loc_82395C2C;
	// lwz r7,0(r24)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r24.u32 + 0);
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq cr6,0x82395c2c
	if (cr6.eq) goto loc_82395C2C;
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82395448
	ctx.lr = 0x82395BCC;
	sub_82395448(ctx, base);
	// addi r11,r1,160
	ctx.r11.s64 = ctx.r1.s64 + 160;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// lfs f10,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f10.f64 = f64(temp.f32);
	// fmuls f9,f10,f30
	ctx.f9.f64 = f64(f32(ctx.f10.f64 * ctx.f30.f64));
	// lwzx r4,r27,r26
	ctx.r4.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// extsh r6,r10
	ctx.r6.s64 = ctx.r10.s16;
	// addi r5,r1,160
	ctx.r5.s64 = ctx.r1.s64 + 160;
	// std r23,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r23.u64);
	// li r3,4
	ctx.r3.s64 = 4;
	// std r23,8(r11)
	REX_STORE_U64(ctx.r11.u32 + 8, ctx.r23.u64);
	// std r23,16(r11)
	REX_STORE_U64(ctx.r11.u32 + 16, ctx.r23.u64);
	// std r23,24(r11)
	REX_STORE_U64(ctx.r11.u32 + 24, ctx.r23.u64);
	// stw r6,160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 160, ctx.r6.u32);
	// lwz r11,4(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 4);
	// stfs f9,176(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, temp.u32);
	// stfs f31,180(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// sth r28,168(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 168, ctx.r28.u16);
	// sth r29,170(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 170, ctx.r29.u16);
	// stb r20,172(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 172, ctx.r20.u8);
	// stw r11,184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, ctx.r11.u32);
	// lwz r10,0(r24)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r24.u32 + 0);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82395C28;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// b 0x82395c78
	goto loc_82395C78;
loc_82395C2C:
	// cmpwi cr6,r25,5
	cr6.Compare<i32>(ctx.r25.s32, 5, xer);
	// bne cr6,0x82395c3c
	if (!cr6.eq) goto loc_82395C3C;
	// lfs f0,7728(r16)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r16.u32 + 7728);
	ctx.f0.f64 = f64(temp.f32);
	// b 0x82395c40
	goto loc_82395C40;
loc_82395C3C:
	// fmr f0,f29
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f29.f64;
loc_82395C40:
	// extsh r4,r25
	ctx.r4.s64 = ctx.r25.s16;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82395448
	ctx.lr = 0x82395C4C;
	sub_82395448(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lfs f8,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f8.f64 = f64(temp.f32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r7,3
	ctx.r7.s64 = 3;
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// fmuls f2,f0,f31
	ctx.f2.f64 = f64(f32(ctx.f0.f64 * ctx.f31.f64));
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// fmuls f1,f8,f30
	ctx.f1.f64 = f64(f32(ctx.f8.f64 * ctx.f30.f64));
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// bl 0x82392528
	ctx.lr = 0x82395C78;
	sub_82392528(ctx, base);
loc_82395C78:
	// extsh r4,r25
	ctx.r4.s64 = ctx.r25.s16;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82395448
	ctx.lr = 0x82395C84;
	sub_82395448(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lfs f7,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f7.f64 = f64(temp.f32);
	// li r7,2
	ctx.r7.s64 = 2;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// lwzx r3,r27,r26
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r26.u32);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// fmuls f1,f7,f30
	ctx.f1.f64 = f64(f32(ctx.f7.f64 * ctx.f30.f64));
	// bl 0x823916a0
	ctx.lr = 0x82395CAC;
	sub_823916A0(ctx, base);
loc_82395CAC:
	// lhz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// addi r25,r25,1
	ctx.r25.s64 = ctx.r25.s64 + 1;
	// extsh r8,r9
	ctx.r8.s64 = ctx.r9.s16;
	// cmpw cr6,r25,r8
	cr6.Compare<i32>(ctx.r25.s32, ctx.r8.s32, xer);
	// blt cr6,0x82395a3c
	if (cr6.lt) goto loc_82395A3C;
loc_82395CC0:
	// mr r11,r23
	ctx.r11.u64 = ctx.r23.u64;
	// stb r11,36(r31)
	REX_STORE_U8(ctx.r31.u32 + 36, ctx.r11.u8);
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r11,85(r31)
	REX_STORE_U8(ctx.r31.u32 + 85, ctx.r11.u8);
	// addi r1,r1,368
	ctx.r1.s64 = ctx.r1.s64 + 368;
	// lfd f29,-168(r1)
	ctx.f29.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -168);
	// lfd f30,-160(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -160);
	// lfd f31,-152(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// b 0x82a02e14
	__restgprlr_15(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823C7138) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x823C7140;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// clrlwi r31,r3,24
	ctx.r31.u64 = ctx.r3.u32 & 0xFF;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r30,r10,-18880
	ctx.r30.s64 = ctx.r10.s64 + -18880;
	// xori r3,r31,1
	ctx.r3.u64 = ctx.r31.u64 ^ 1;
	// addi r10,r30,2724
	ctx.r10.s64 = ctx.r30.s64 + 2724;
	// rlwinm r28,r3,3,0,28
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 3) & 0xFFFFFFF8;
	// lbz r11,23744(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 23744);
	// add r29,r28,r10
	ctx.r29.u64 = ctx.r28.u64 + ctx.r10.u64;
	// cmplwi cr6,r11,15
	cr6.Compare<u32>(ctx.r11.u32, 15, xer);
	// beq cr6,0x823c717c
	if (cr6.eq) goto loc_823C717C;
	// cmplwi cr6,r11,16
	cr6.Compare<u32>(ctx.r11.u32, 16, xer);
	// li r11,0
	ctx.r11.s64 = 0;
	// bne cr6,0x823c7180
	if (!cr6.eq) goto loc_823C7180;
loc_823C717C:
	// li r11,1
	ctx.r11.s64 = 1;
loc_823C7180:
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x823c71b0
	if (!cr6.eq) goto loc_823C71B0;
	// rlwinm r11,r31,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 1) & 0xFFFFFFFE;
	// add r10,r31,r11
	ctx.r10.u64 = ctx.r31.u64 + ctx.r11.u64;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// rlwinm r10,r10,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// lwz r11,-10200(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -10200);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lhz r9,86(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 86);
	// ori r8,r9,1024
	ctx.r8.u64 = ctx.r9.u64 | 1024;
	// sth r8,86(r11)
	REX_STORE_U16(ctx.r11.u32 + 86, ctx.r8.u16);
loc_823C71B0:
	// li r7,64
	ctx.r7.s64 = 64;
	// li r4,5
	ctx.r4.s64 = 5;
	// stw r7,4(r29)
	REX_STORE_U32(ctx.r29.u32 + 4, ctx.r7.u32);
	// bl 0x823c7dd0
	ctx.lr = 0x823C71C0;
	sub_823C7DD0(ctx, base);
	// rlwinm r11,r31,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 3) & 0xFFFFFFF8;
	// stw r3,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r3.u32);
	// addi r10,r30,2708
	ctx.r10.s64 = ctx.r30.s64 + 2708;
	// li r8,8
	ctx.r8.s64 = 8;
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r9,4(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// cmpwi cr6,r9,8
	cr6.Compare<i32>(ctx.r9.s32, 8, xer);
	// ble cr6,0x823c71ec
	if (!cr6.gt) goto loc_823C71EC;
	// cmpwi cr6,r9,64
	cr6.Compare<i32>(ctx.r9.s32, 64, xer);
	// beq cr6,0x823c71ec
	if (cr6.eq) goto loc_823C71EC;
	// stw r8,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r8.u32);
loc_823C71EC:
	// addi r10,r30,2724
	ctx.r10.s64 = ctx.r30.s64 + 2724;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmpwi cr6,r10,8
	cr6.Compare<i32>(ctx.r10.s32, 8, xer);
	// ble cr6,0x823c720c
	if (!cr6.gt) goto loc_823C720C;
	// cmpwi cr6,r10,64
	cr6.Compare<i32>(ctx.r10.s32, 64, xer);
	// beq cr6,0x823c720c
	if (cr6.eq) goto loc_823C720C;
	// stw r8,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r8.u32);
loc_823C720C:
	// rlwinm r11,r31,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r10,r30,-24
	ctx.r10.s64 = ctx.r30.s64 + -24;
	// add r6,r31,r11
	ctx.r6.u64 = ctx.r31.u64 + ctx.r11.u64;
	// rlwinm r11,r6,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmpwi cr6,r10,8
	cr6.Compare<i32>(ctx.r10.s32, 8, xer);
	// ble cr6,0x823c7238
	if (!cr6.gt) goto loc_823C7238;
	// cmpwi cr6,r10,64
	cr6.Compare<i32>(ctx.r10.s32, 64, xer);
	// beq cr6,0x823c7238
	if (cr6.eq) goto loc_823C7238;
	// stw r8,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r8.u32);
loc_823C7238:
	// add r11,r28,r30
	ctx.r11.u64 = ctx.r28.u64 + ctx.r30.u64;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmpwi cr6,r10,8
	cr6.Compare<i32>(ctx.r10.s32, 8, xer);
	// ble cr6,0x823c7254
	if (!cr6.gt) goto loc_823C7254;
	// cmpwi cr6,r10,64
	cr6.Compare<i32>(ctx.r10.s32, 64, xer);
	// beq cr6,0x823c7254
	if (cr6.eq) goto loc_823C7254;
	// stw r8,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r8.u32);
loc_823C7254:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823D1FA0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x823D1FA8;
	__savegprlr_25(ctx, base);
	// stfd f30,-80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -80, ctx.f30.u64);
	// stfd f31,-72(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -72, ctx.f31.u64);
	// stwu r1,-224(r1)
	ea = -224 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r4,720
	ctx.r4.s64 = 720;
	// li r3,1280
	ctx.r3.s64 = 1280;
	// bl 0x823bf868
	ctx.lr = 0x823D1FC4;
	sub_823BF868(ctx, base);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r30,r31,4
	ctx.r30.s64 = ctx.r31.s64 + 4;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// lfs f1,5340(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 5340);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x823d21f8
	ctx.lr = 0x823D1FE0;
	sub_823D21F8(ctx, base);
	// bl 0x82388268
	ctx.lr = 0x823D1FE4;
	sub_82388268(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r11,14971(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 14971);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// bne cr6,0x823d2000
	if (!cr6.eq) goto loc_823D2000;
	// li r10,5
	ctx.r10.s64 = 5;
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// b 0x823d2008
	goto loc_823D2008;
loc_823D2000:
	// li r9,3
	ctx.r9.s64 = 3;
	// stw r9,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r9.u32);
loc_823D2008:
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// lwz r11,-11524(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -11524);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x823d2030
	if (!cr6.eq) goto loc_823D2030;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823d22d0
	ctx.lr = 0x823D2020;
	sub_823D22D0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lfs f2,0(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x823d2580
	ctx.lr = 0x823D2030;
	sub_823D2580(ctx, base);
loc_823D2030:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// li r25,0
	ctx.r25.s64 = 0;
	// li r4,720
	ctx.r4.s64 = 720;
	// lwz r11,3872(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 3872);
	// clrlwi r8,r11,31
	ctx.r8.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x823d205c
	if (cr6.eq) goto loc_823D205C;
	// li r3,1280
	ctx.r3.s64 = 1280;
	// bl 0x823bf868
	ctx.lr = 0x823D2054;
	sub_823BF868(ctx, base);
	// mr r30,r25
	ctx.r30.u64 = ctx.r25.u64;
	// b 0x823d2068
	goto loc_823D2068;
loc_823D205C:
	// li r3,960
	ctx.r3.s64 = 960;
	// bl 0x823bf868
	ctx.lr = 0x823D2064;
	sub_823BF868(ctx, base);
	// li r30,-160
	ctx.r30.s64 = -160;
loc_823D2068:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823d2748
	ctx.lr = 0x823D2074;
	sub_823D2748(ctx, base);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lis r9,-32251
	ctx.r9.s64 = -2113601536;
	// addi r29,r11,-9960
	ctx.r29.s64 = ctx.r11.s64 + -9960;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r26,36
	ctx.r26.s64 = 36;
	// li r27,257
	ctx.r27.s64 = 257;
	// lfs f31,-400(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// li r28,-1
	ctx.r28.s64 = -1;
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// lfs f30,-13104(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13104);
	ctx.f30.f64 = f64(temp.f32);
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// beq cr6,0x823d2120
	if (cr6.eq) goto loc_823D2120;
	// cmplwi cr6,r11,4
	cr6.Compare<u32>(ctx.r11.u32, 4, xer);
	// beq cr6,0x823d2120
	if (cr6.eq) goto loc_823D2120;
	// cmplwi cr6,r11,5
	cr6.Compare<u32>(ctx.r11.u32, 5, xer);
	// beq cr6,0x823d2120
	if (cr6.eq) goto loc_823D2120;
	// cmplwi cr6,r11,6
	cr6.Compare<u32>(ctx.r11.u32, 6, xer);
	// beq cr6,0x823d2120
	if (cr6.eq) goto loc_823D2120;
	// addi r7,r30,292
	ctx.r7.s64 = ctx.r30.s64 + 292;
	// stw r25,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r25.u32);
	// lbz r11,119(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// lis r10,25
	ctx.r10.s64 = 1638400;
	// extsw r5,r7
	ctx.r5.s64 = ctx.r7.s32;
	// lwz r6,8(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// ori r9,r10,3
	ctx.r9.u64 = ctx.r10.u64 | 3;
	// stfs f30,112(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// ori r7,r11,12
	ctx.r7.u64 = ctx.r11.u64 | 12;
	// stfs f31,120(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f31,124(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// sth r26,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r26.u16);
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// sth r27,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r27.u16);
	// stw r9,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r9.u32);
	// stb r6,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r6.u8);
	// stb r7,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r7.u8);
	// stw r28,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r28.u32);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// stfs f12,108(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// bl 0x823bb470
	ctx.lr = 0x823D211C;
	sub_823BB470(ctx, base);
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
loc_823D2120:
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// bne cr6,0x823d21a0
	if (!cr6.eq) goto loc_823D21A0;
	// lwz r11,72(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 72);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x823d21a0
	if (!cr6.eq) goto loc_823D21A0;
	// lbz r6,48(r29)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r29.u32 + 48);
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// bne cr6,0x823d21a0
	if (!cr6.eq) goto loc_823D21A0;
	// addi r5,r30,292
	ctx.r5.s64 = ctx.r30.s64 + 292;
	// stw r25,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r25.u32);
	// lbz r9,119(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// lis r8,25
	ctx.r8.s64 = 1638400;
	// extsw r11,r5
	ctx.r11.s64 = ctx.r5.s32;
	// lwz r4,8(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// ori r7,r8,4
	ctx.r7.u64 = ctx.r8.u64 | 4;
	// stfs f30,112(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// ori r5,r9,12
	ctx.r5.u64 = ctx.r9.u64 | 12;
	// stfs f31,120(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f31,124(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// sth r26,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r26.u16);
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// sth r27,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r27.u16);
	// stw r7,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r7.u32);
	// stb r4,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r4.u8);
	// stb r5,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r5.u8);
	// stw r28,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r28.u32);
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// stfs f9,108(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// bl 0x823bb470
	ctx.lr = 0x823D21A0;
	sub_823BB470(ctx, base);
loc_823D21A0:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823d2b10
	ctx.lr = 0x823D21AC;
	sub_823D2B10(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823d2d58
	ctx.lr = 0x823D21B8;
	sub_823D2D58(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823d3288
	ctx.lr = 0x823D21C4;
	sub_823D3288(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823d3818
	ctx.lr = 0x823D21D0;
	sub_823D3818(ctx, base);
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r11,r11,-12080
	ctx.r11.s64 = ctx.r11.s64 + -12080;
	// lwz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// bl 0x823bf868
	ctx.lr = 0x823D21E4;
	sub_823BF868(ctx, base);
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// lfd f30,-80(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// lfd f31,-72(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -72);
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823E7BC8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,23748
	ctx.r11.s64 = ctx.r11.s64 + 23748;
	// lbz r10,-13977(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + -13977);
	// lbzx r9,r10,r11
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r11.u32);
	// cmplwi cr6,r9,19
	cr6.Compare<u32>(ctx.r9.u32, 19, xer);
	// bne cr6,0x823e7c08
	if (!cr6.eq) goto loc_823E7C08;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r8,23744(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 23744);
	// cmplwi cr6,r8,9
	cr6.Compare<u32>(ctx.r8.u32, 9, xer);
	// beq cr6,0x823e7c08
	if (cr6.eq) goto loc_823E7C08;
	// lis r11,-32768
	ctx.r11.s64 = -2147483648;
	// lis r10,-32058
	ctx.r10.s64 = -2100953088;
	// ori r11,r11,33
	ctx.r11.u64 = ctx.r11.u64 | 33;
	// stw r11,23828(r10)
	REX_STORE_U32(ctx.r10.u32 + 23828, ctx.r11.u32);
	// blr 
	return;
loc_823E7C08:
	// cmpwi cr6,r3,-1
	cr6.Compare<i32>(ctx.r3.s32, -1, xer);
	// beqlr cr6
	if (cr6.eq) return;
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// stw r3,23828(r11)
	REX_STORE_U32(ctx.r11.u32 + 23828, ctx.r3.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_823EA018) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// lwz r11,24480(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 24480);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beqlr cr6
	if (cr6.eq) return;
	// lis r10,-31936
	ctx.r10.s64 = -2092957696;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r10,r10,-9408
	ctx.r10.s64 = ctx.r10.s64 + -9408;
	// ld r11,-11824(r11)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r11.u32 + -11824);
	// ld r10,232(r10)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r10.u32 + 232);
	// subf r11,r11,r10
	ctx.r11.u64 = ctx.r10.u64 - ctx.r11.u64;
	// li r10,0
	ctx.r10.s64 = 0;
	// extsw r11,r11
	ctx.r11.s64 = ctx.r11.s32;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// stw r10,24480(r9)
	REX_STORE_U32(ctx.r9.u32 + 24480, ctx.r10.u32);
	// ble cr6,0x823ea080
	if (!cr6.gt) goto loc_823EA080;
	// lis r10,-31985
	ctx.r10.s64 = -2096168960;
	// extsw r9,r11
	ctx.r9.s64 = ctx.r11.s32;
	// lis r8,15258
	ctx.r8.s64 = 999948288;
	// ori r8,r8,51711
	ctx.r8.u64 = ctx.r8.u64 | 51711;
	// lwz r10,21032(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 21032);
	// ld r7,20168(r10)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r10.u32 + 20168);
	// add r9,r9,r7
	ctx.r9.u64 = ctx.r9.u64 + ctx.r7.u64;
	// cmpld cr6,r9,r8
	cr6.Compare<u64>(ctx.r9.u64, ctx.r8.u64, xer);
	// std r9,20168(r10)
	REX_STORE_U64(ctx.r10.u32 + 20168, ctx.r9.u64);
	// ble cr6,0x823ea080
	if (!cr6.gt) goto loc_823EA080;
	// std r8,20168(r10)
	REX_STORE_U64(ctx.r10.u32 + 20168, ctx.r8.u64);
loc_823EA080:
	// lis r10,-31996
	ctx.r10.s64 = -2096889856;
	// stw r11,-9404(r10)
	REX_STORE_U32(ctx.r10.u32 + -9404, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_823ED300) {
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
	// bl 0x823e9008
	ctx.lr = 0x823ED314;
	sub_823E9008(ctx, base);
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r31,r11,-12412
	ctx.r31.s64 = ctx.r11.s64 + -12412;
	// lbz r11,2(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 2);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x823ed3e4
	if (cr6.lt) goto loc_823ED3E4;
	// beq cr6,0x823ed354
	if (cr6.eq) goto loc_823ED354;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// bge cr6,0x823ed414
	if (!cr6.lt) goto loc_823ED414;
	// bl 0x823e8c78
	ctx.lr = 0x823ED338;
	sub_823E8C78(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x823ed414
	if (cr6.eq) goto loc_823ED414;
	// li r11,1
	ctx.r11.s64 = 1;
	// lbz r10,2(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 2);
	// stb r11,4(r31)
	REX_STORE_U8(ctx.r31.u32 + 4, ctx.r11.u8);
	// addi r11,r10,1
	ctx.r11.s64 = ctx.r10.s64 + 1;
	// b 0x823ed410
	goto loc_823ED410;
loc_823ED354:
	// bl 0x823e1a18
	ctx.lr = 0x823ED358;
	sub_823E1A18(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x823ed380
	if (!cr6.eq) goto loc_823ED380;
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// ble cr6,0x823ed380
	if (!cr6.gt) goto loc_823ED380;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r3,26277(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 26277);
	// bl 0x823e3dd0
	ctx.lr = 0x823ED378;
	sub_823E3DD0(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x823ed414
	if (cr6.eq) goto loc_823ED414;
loc_823ED380:
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// lbz r9,53(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 53);
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r11,r11,-16536
	ctx.r11.s64 = ctx.r11.s64 + -16536;
	// lbz r8,53(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 53);
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// beq cr6,0x823ed3a0
	if (cr6.eq) goto loc_823ED3A0;
	// li r10,0
	ctx.r10.s64 = 0;
loc_823ED3A0:
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
	// stw r10,6896(r11)
	REX_STORE_U32(ctx.r11.u32 + 6896, ctx.r10.u32);
	// bl 0x8243c3b0
	ctx.lr = 0x823ED3AC;
	sub_8243C3B0(ctx, base);
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// li r11,0
	ctx.r11.s64 = 0;
	// beq cr6,0x823ed3c0
	if (cr6.eq) goto loc_823ED3C0;
	// li r11,1
	ctx.r11.s64 = 1;
loc_823ED3C0:
	// stw r11,-11456(r10)
	REX_STORE_U32(ctx.r10.u32 + -11456, ctx.r11.u32);
	// lbz r11,2(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 2);
	// addi r7,r11,1
	ctx.r7.s64 = ctx.r11.s64 + 1;
	// stb r7,2(r31)
	REX_STORE_U8(ctx.r31.u32 + 2, ctx.r7.u8);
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
loc_823ED3E4:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r6,-14061(r11)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r11.u32 + -14061);
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x823ed400
	if (cr6.eq) goto loc_823ED400;
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// cmpwi cr6,r11,120
	cr6.Compare<i32>(ctx.r11.s32, 120, xer);
	// bge cr6,0x823ed40c
	if (!cr6.lt) goto loc_823ED40C;
loc_823ED400:
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bgt cr6,0x823ed414
	if (cr6.gt) goto loc_823ED414;
loc_823ED40C:
	// li r11,1
	ctx.r11.s64 = 1;
loc_823ED410:
	// stb r11,2(r31)
	REX_STORE_U8(ctx.r31.u32 + 2, ctx.r11.u8);
loc_823ED414:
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

DEFINE_REX_FUNC(sub_823F7400) {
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
	// bl 0x823e3460
	ctx.lr = 0x823F7410;
	sub_823E3460(ctx, base);
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r8,r11,-12412
	ctx.r8.s64 = ctx.r11.s64 + -12412;
	// lbz r11,58(r8)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r8.u32 + 58);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x823f746c
	if (cr6.eq) goto loc_823F746C;
	// lbz r10,53(r8)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r8.u32 + 53);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,23760
	ctx.r11.s64 = ctx.r11.s64 + 23760;
	// rotlwi r10,r10,1
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r10.u32, 1);
	// lhzx r9,r10,r11
	ctx.r9.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r11.u32);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// clrlwi r9,r9,16
	ctx.r9.u64 = ctx.r9.u32 & 0xFFFF;
	// cmplwi cr6,r9,999
	cr6.Compare<u32>(ctx.r9.u32, 999, xer);
	// sthx r9,r10,r11
	REX_STORE_U16(ctx.r10.u32 + ctx.r11.u32, ctx.r9.u16);
	// ble cr6,0x823f746c
	if (!cr6.gt) goto loc_823F746C;
	// li r6,999
	ctx.r6.s64 = 999;
	// li r9,3
	ctx.r9.s64 = 3;
	// sthx r6,r10,r11
	REX_STORE_U16(ctx.r10.u32 + ctx.r11.u32, ctx.r6.u16);
	// stb r9,1(r8)
	REX_STORE_U8(ctx.r8.u32 + 1, ctx.r9.u8);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_823F746C:
	// li r11,3
	ctx.r11.s64 = 3;
	// stb r11,1(r8)
	REX_STORE_U8(ctx.r8.u32 + 1, ctx.r11.u8);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_823FC310) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x823FC318;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// bl 0x824029f0
	ctx.lr = 0x823FC328;
	sub_824029F0(ctx, base);
	// addi r11,r3,2047
	ctx.r11.s64 = ctx.r3.s64 + 2047;
	// li r6,4
	ctx.r6.s64 = 4;
	// rlwinm r28,r11,0,0,20
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFF800;
	// li r5,4096
	ctx.r5.s64 = 4096;
	// li r4,-1
	ctx.r4.s64 = -1;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82791b50
	ctx.lr = 0x823FC344;
	sub_82791B50(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x82401f70
	ctx.lr = 0x823FC358;
	sub_82401F70(ctx, base);
	// cmplwi cr6,r29,0
	cr6.Compare<u32>(ctx.r29.u32, 0, xer);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// beq cr6,0x823fc368
	if (cr6.eq) goto loc_823FC368;
	// stw r28,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r28.u32);
loc_823FC368:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823FDB70) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x823FDB78;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r31,r11,-9240
	ctx.r31.s64 = ctx.r11.s64 + -9240;
	// lbz r6,2720(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 2720);
	// mr r5,r6
	ctx.r5.u64 = ctx.r6.u64;
	// cmplwi cr6,r5,255
	cr6.Compare<u32>(ctx.r5.u32, 255, xer);
	// beq cr6,0x823fde38
	if (cr6.eq) goto loc_823FDE38;
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// cmplwi cr6,r5,5
	cr6.Compare<u32>(ctx.r5.u32, 5, xer);
	// addi r29,r11,-5024
	ctx.r29.s64 = ctx.r11.s64 + -5024;
	// lhz r11,2722(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 2722);
	// rotlwi r28,r11,1
	ctx.r28.u64 = __builtin_rotateleft32(ctx.r11.u32, 1);
	// bgt cr6,0x823fde1c
	if (cr6.gt) goto loc_823FDE1C;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// addi r27,r10,23888
	ctx.r27.s64 = ctx.r10.s64 + 23888;
	// lwz r30,1956(r27)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r27.u32 + 1956);
	// lis r12,-32192
	ctx.r12.s64 = -2109734912;
	// addi r12,r12,-9264
	ctx.r12.s64 = ctx.r12.s64 + -9264;
	// rlwinm r0,r5,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r5.u32) {
	case 0:
		goto loc_823FDBE8;
	case 1:
		goto loc_823FDC0C;
	case 2:
		goto loc_823FDC18;
	case 3:
		goto loc_823FDC48;
	case 4:
		goto loc_823FDC9C;
	case 5:
		goto loc_823FDCD8;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_823FDBE8:
	// li r11,255
	ctx.r11.s64 = 255;
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// addi r9,r5,1
	ctx.r9.s64 = ctx.r5.s64 + 1;
	// clrlwi r6,r9,24
	ctx.r6.u64 = ctx.r9.u32 & 0xFF;
	// sth r11,2724(r31)
	REX_STORE_U16(ctx.r31.u32 + 2724, ctx.r11.u16);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,2732(r31)
	REX_STORE_U32(ctx.r31.u32 + 2732, ctx.r11.u32);
	// stw r11,20780(r10)
	REX_STORE_U32(ctx.r10.u32 + 20780, ctx.r11.u32);
	// b 0x823fde24
	goto loc_823FDE24;
loc_823FDC0C:
	// addi r8,r5,1
	ctx.r8.s64 = ctx.r5.s64 + 1;
	// clrlwi r6,r8,24
	ctx.r6.u64 = ctx.r8.u32 & 0xFF;
	// b 0x823fde24
	goto loc_823FDE24;
loc_823FDC18:
	// lwz r3,2736(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 2736);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x823fdc38
	if (cr6.eq) goto loc_823FDC38;
	// li r4,1
	ctx.r4.s64 = 1;
	// bl 0x823fc8b0
	ctx.lr = 0x823FDC2C;
	sub_823FC8B0(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,2736(r31)
	REX_STORE_U32(ctx.r31.u32 + 2736, ctx.r11.u32);
	// lbz r6,2720(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 2720);
loc_823FDC38:
	// clrlwi r11,r6,24
	ctx.r11.u64 = ctx.r6.u32 & 0xFF;
	// addi r7,r11,1
	ctx.r7.s64 = ctx.r11.s64 + 1;
	// clrlwi r6,r7,24
	ctx.r6.u64 = ctx.r7.u32 & 0xFF;
	// b 0x823fde24
	goto loc_823FDE24;
loc_823FDC48:
	// li r3,4
	ctx.r3.s64 = 4;
	// bl 0x8299d178
	ctx.lr = 0x823FDC50;
	sub_8299D178(ctx, base);
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x823fdc68
	if (cr6.eq) goto loc_823FDC68;
	// li r6,0
	ctx.r6.s64 = 0;
	// stw r6,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r6.u32);
	// b 0x823fdc6c
	goto loc_823FDC6C;
loc_823FDC68:
	// li r10,0
	ctx.r10.s64 = 0;
loc_823FDC6C:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r5,2721(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 2721);
	// li r6,0
	ctx.r6.s64 = 0;
	// lhzx r3,r28,r29
	ctx.r3.u64 = REX_LOAD_U16(ctx.r28.u32 + ctx.r29.u32);
	// addi r11,r11,23888
	ctx.r11.s64 = ctx.r11.s64 + 23888;
	// stw r10,2736(r31)
	REX_STORE_U32(ctx.r31.u32 + 2736, ctx.r10.u32);
	// lwz r4,1956(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 1956);
	// bl 0x82401fe0
	ctx.lr = 0x823FDC8C;
	sub_82401FE0(ctx, base);
	// lbz r11,2720(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 2720);
	// addi r5,r11,1
	ctx.r5.s64 = ctx.r11.s64 + 1;
	// clrlwi r6,r5,24
	ctx.r6.u64 = ctx.r5.u32 & 0xFF;
	// b 0x823fde24
	goto loc_823FDE24;
loc_823FDC9C:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824022d0
	ctx.lr = 0x823FDCA4;
	sub_824022D0(ctx, base);
	// lhzx r7,r28,r29
	ctx.r7.u64 = REX_LOAD_U16(ctx.r28.u32 + ctx.r29.u32);
	// clrlwi r4,r3,16
	ctx.r4.u64 = ctx.r3.u32 & 0xFFFF;
	// cmplw cr6,r7,r4
	cr6.Compare<u32>(ctx.r7.u32, ctx.r4.u32, xer);
	// beq cr6,0x823fdcbc
	if (cr6.eq) goto loc_823FDCBC;
	// li r6,3
	ctx.r6.s64 = 3;
	// b 0x823fde24
	goto loc_823FDE24;
loc_823FDCBC:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82402280
	ctx.lr = 0x823FDCC4;
	sub_82402280(ctx, base);
	// clrlwi r3,r3,16
	ctx.r3.u64 = ctx.r3.u32 & 0xFFFF;
	// cmplw cr6,r7,r3
	cr6.Compare<u32>(ctx.r7.u32, ctx.r3.u32, xer);
	// bne cr6,0x823fde28
	if (!cr6.eq) goto loc_823FDE28;
	// addi r11,r5,1
	ctx.r11.s64 = ctx.r5.s64 + 1;
	// stb r11,2720(r31)
	REX_STORE_U8(ctx.r31.u32 + 2720, ctx.r11.u8);
loc_823FDCD8:
	// lis r11,-32215
	ctx.r11.s64 = -2111242240;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r4,r11,-21172
	ctx.r4.s64 = ctx.r11.s64 + -21172;
	// bl 0x82771b48
	ctx.lr = 0x823FDCE8;
	sub_82771B48(ctx, base);
	// clrlwi r10,r3,24
	ctx.r10.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x823fddf4
	if (cr6.eq) goto loc_823FDDF4;
	// lwz r9,20(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// bgt cr6,0x823fdd08
	if (cr6.gt) goto loc_823FDD08;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x823fdd10
	goto loc_823FDD10;
loc_823FDD08:
	// lwz r8,32(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 32);
	// lwz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
loc_823FDD10:
	// stw r11,1960(r27)
	REX_STORE_U32(ctx.r27.u32 + 1960, ctx.r11.u32);
	// lwz r7,20(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// cmplwi cr6,r7,1
	cr6.Compare<u32>(ctx.r7.u32, 1, xer);
	// bgt cr6,0x823fdd28
	if (cr6.gt) goto loc_823FDD28;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x823fdd30
	goto loc_823FDD30;
loc_823FDD28:
	// lwz r6,32(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 32);
	// lwz r11,4(r6)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + 4);
loc_823FDD30:
	// stw r11,1964(r27)
	REX_STORE_U32(ctx.r27.u32 + 1964, ctx.r11.u32);
	// lwz r5,20(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// cmplwi cr6,r5,2
	cr6.Compare<u32>(ctx.r5.u32, 2, xer);
	// bgt cr6,0x823fdd48
	if (cr6.gt) goto loc_823FDD48;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x823fdd50
	goto loc_823FDD50;
loc_823FDD48:
	// lwz r4,32(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 32);
	// lwz r11,8(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 8);
loc_823FDD50:
	// stw r11,1968(r27)
	REX_STORE_U32(ctx.r27.u32 + 1968, ctx.r11.u32);
	// lwz r3,20(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// cmplwi cr6,r3,3
	cr6.Compare<u32>(ctx.r3.u32, 3, xer);
	// bgt cr6,0x823fdd68
	if (cr6.gt) goto loc_823FDD68;
	// li r4,0
	ctx.r4.s64 = 0;
	// b 0x823fdd70
	goto loc_823FDD70;
loc_823FDD68:
	// lwz r11,32(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 32);
	// lwz r4,12(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
loc_823FDD70:
	// stw r4,1972(r27)
	REX_STORE_U32(ctx.r27.u32 + 1972, ctx.r4.u32);
	// lwz r10,20(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// cmplwi cr6,r10,3
	cr6.Compare<u32>(ctx.r10.u32, 3, xer);
	// bgt cr6,0x823fdd88
	if (cr6.gt) goto loc_823FDD88;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x823fdd98
	goto loc_823FDD98;
loc_823FDD88:
	// lwz r11,36(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 36);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x823fdd98
	if (cr6.eq) goto loc_823FDD98;
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
loc_823FDD98:
	// clrlwi r10,r11,20
	ctx.r10.u64 = ctx.r11.u32 & 0xFFF;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// subfic r10,r10,4096
	xer.ca = ctx.r10.u32 <= 4096;
	ctx.r10.u64 = static_cast<u64>(4096) - ctx.r10.u64;
	// bne cr6,0x823fddac
	if (!cr6.eq) goto loc_823FDDAC;
	// li r10,0
	ctx.r10.s64 = 0;
loc_823FDDAC:
	// add r11,r11,r4
	ctx.r11.u64 = ctx.r11.u64 + ctx.r4.u64;
	// stw r4,2728(r31)
	REX_STORE_U32(ctx.r31.u32 + 2728, ctx.r4.u32);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r11,1976(r27)
	REX_STORE_U32(ctx.r27.u32 + 1976, ctx.r11.u32);
	// lwz r9,20(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// cmplwi cr6,r9,3
	cr6.Compare<u32>(ctx.r9.u32, 3, xer);
	// bgt cr6,0x823fddd4
	if (cr6.gt) goto loc_823FDDD4;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,2732(r31)
	REX_STORE_U32(ctx.r31.u32 + 2732, ctx.r11.u32);
	// b 0x823fddf8
	goto loc_823FDDF8;
loc_823FDDD4:
	// lwz r11,36(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 36);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x823fdde8
	if (!cr6.eq) goto loc_823FDDE8;
	// stw r11,2732(r31)
	REX_STORE_U32(ctx.r31.u32 + 2732, ctx.r11.u32);
	// b 0x823fddf8
	goto loc_823FDDF8;
loc_823FDDE8:
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r11,2732(r31)
	REX_STORE_U32(ctx.r31.u32 + 2732, ctx.r11.u32);
	// b 0x823fddf8
	goto loc_823FDDF8;
loc_823FDDF4:
	// lwz r4,2728(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 2728);
loc_823FDDF8:
	// lwz r3,2736(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 2736);
	// bl 0x8277efc8
	ctx.lr = 0x823FDE00;
	sub_8277EFC8(ctx, base);
	// lbz r10,2720(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 2720);
	// lis r9,-31989
	ctx.r9.s64 = -2096431104;
	// lwz r11,2736(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2736);
	// addi r8,r10,1
	ctx.r8.s64 = ctx.r10.s64 + 1;
	// clrlwi r6,r8,24
	ctx.r6.u64 = ctx.r8.u32 & 0xFF;
	// stw r11,20780(r9)
	REX_STORE_U32(ctx.r9.u32 + 20780, ctx.r11.u32);
	// b 0x823fde24
	goto loc_823FDE24;
loc_823FDE1C:
	// sth r11,2724(r31)
	REX_STORE_U16(ctx.r31.u32 + 2724, ctx.r11.u16);
	// li r6,255
	ctx.r6.s64 = 255;
loc_823FDE24:
	// stb r6,2720(r31)
	REX_STORE_U8(ctx.r31.u32 + 2720, ctx.r6.u8);
loc_823FDE28:
	// clrlwi r7,r6,24
	ctx.r7.u64 = ctx.r6.u32 & 0xFF;
	// li r3,1
	ctx.r3.s64 = 1;
	// cmplwi cr6,r7,255
	cr6.Compare<u32>(ctx.r7.u32, 255, xer);
	// bne cr6,0x823fde3c
	if (!cr6.eq) goto loc_823FDE3C;
loc_823FDE38:
	// li r3,0
	ctx.r3.s64 = 0;
loc_823FDE3C:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8241E6B8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r11,24516(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24516);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x8241e6d4
	if (!cr6.eq) goto loc_8241E6D4;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r3,r11,-14656
	ctx.r3.s64 = ctx.r11.s64 + -14656;
	// blr 
	return;
loc_8241E6D4:
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r3,r11,-12624
	ctx.r3.s64 = ctx.r11.s64 + -12624;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8241EE78) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x8241EE80;
	__savegprlr_25(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// li r25,-1
	ctx.r25.s64 = -1;
	// addi r31,r11,-12624
	ctx.r31.s64 = ctx.r11.s64 + -12624;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r10,r11,-23180
	ctx.r10.s64 = ctx.r11.s64 + -23180;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r30,5(r31)
	ctx.r30.u64 = REX_LOAD_U8(ctx.r31.u32 + 5);
	// addi r11,r11,15168
	ctx.r11.s64 = ctx.r11.s64 + 15168;
	// rotlwi r8,r30,1
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r30.u32, 1);
	// mulli r9,r30,156
	ctx.r9.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(156));
	// lhzx r7,r8,r10
	ctx.r7.u64 = REX_LOAD_U16(ctx.r8.u32 + ctx.r10.u32);
	// add r29,r9,r11
	ctx.r29.u64 = ctx.r9.u64 + ctx.r11.u64;
	// extsh r10,r7
	ctx.r10.s64 = ctx.r7.s16;
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// lwz r6,20(r29)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// lfs f0,4(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,8(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 8);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,12(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 12);
	ctx.f12.f64 = f64(temp.f32);
	// clrlwi r26,r6,16
	ctx.r26.u64 = ctx.r6.u32 & 0xFFFF;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f13,84(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f12,88(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// beq cr6,0x8241eee4
	if (cr6.eq) goto loc_8241EEE4;
	// addi r25,r10,-1
	ctx.r25.s64 = ctx.r10.s64 + -1;
loc_8241EEE4:
	// mulli r10,r30,156
	ctx.r10.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(156));
	// lbz r5,11(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 11);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lfs f0,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f12.f64 = f64(temp.f32);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// stfs f0,4(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// stfs f13,8(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 8, temp.u32);
	// stfs f12,12(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 12, temp.u32);
	// beq cr6,0x8241ef34
	if (cr6.eq) goto loc_8241EF34;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lhz r4,60(r31)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r31.u32 + 60);
	// lhz r3,56(r31)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r31.u32 + 56);
	// li r9,-1
	ctx.r9.s64 = -1;
	// addi r28,r10,26296
	ctx.r28.s64 = ctx.r10.s64 + 26296;
	// subf r10,r4,r3
	ctx.r10.u64 = ctx.r3.u64 - ctx.r4.u64;
	// stbx r9,r30,r28
	REX_STORE_U8(ctx.r30.u32 + ctx.r28.u32, ctx.r9.u8);
	// stw r10,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r10.u32);
	// b 0x8241ef54
	goto loc_8241EF54;
loc_8241EF34:
	// lis r8,-31997
	ctx.r8.s64 = -2096955392;
	// lhz r9,60(r31)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r31.u32 + 60);
	// lhz r10,56(r31)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r31.u32 + 56);
	// li r7,1
	ctx.r7.s64 = 1;
	// addi r28,r8,26296
	ctx.r28.s64 = ctx.r8.s64 + 26296;
	// add r8,r9,r10
	ctx.r8.u64 = ctx.r9.u64 + ctx.r10.u64;
	// stbx r7,r30,r28
	REX_STORE_U8(ctx.r30.u32 + ctx.r28.u32, ctx.r7.u8);
	// stw r8,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r8.u32);
loc_8241EF54:
	// lbz r10,12(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 12);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stb r10,62(r11)
	REX_STORE_U8(ctx.r11.u32 + 62, ctx.r10.u8);
	// bl 0x8241e3f8
	ctx.lr = 0x8241EF64;
	sub_8241E3F8(ctx, base);
	// lbz r6,54(r29)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r29.u32 + 54);
	// li r27,0
	ctx.r27.s64 = 0;
	// li r4,1
	ctx.r4.s64 = 1;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// bne cr6,0x8241ef7c
	if (!cr6.eq) goto loc_8241EF7C;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
loc_8241EF7C:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8241e950
	ctx.lr = 0x8241EF84;
	sub_8241E950(ctx, base);
	// lbzx r5,r28,r30
	ctx.r5.u64 = REX_LOAD_U8(ctx.r28.u32 + ctx.r30.u32);
	// cmplwi cr6,r5,1
	cr6.Compare<u32>(ctx.r5.u32, 1, xer);
	// beq cr6,0x8241ef9c
	if (cr6.eq) goto loc_8241EF9C;
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r11,11(r31)
	REX_STORE_U8(ctx.r31.u32 + 11, ctx.r11.u8);
	// b 0x8241efa4
	goto loc_8241EFA4;
loc_8241EF9C:
	// mr r11,r27
	ctx.r11.u64 = ctx.r27.u64;
	// stb r11,11(r31)
	REX_STORE_U8(ctx.r31.u32 + 11, ctx.r11.u8);
loc_8241EFA4:
	// lbz r4,63(r29)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r29.u32 + 63);
	// stb r11,12(r31)
	REX_STORE_U8(ctx.r31.u32 + 12, ctx.r11.u8);
	// sth r26,56(r31)
	REX_STORE_U16(ctx.r31.u32 + 56, ctx.r26.u16);
	// cmplwi cr6,r4,1
	cr6.Compare<u32>(ctx.r4.u32, 1, xer);
	// beq cr6,0x8241f000
	if (cr6.eq) goto loc_8241F000;
	// lbz r3,55(r29)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r29.u32 + 55);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x8241f000
	if (cr6.eq) goto loc_8241F000;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lhz r3,48(r29)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r29.u32 + 48);
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// bl 0x8241f198
	ctx.lr = 0x8241EFD4;
	sub_8241F198(ctx, base);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r11,24516(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24516);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x8241eff4
	if (!cr6.eq) goto loc_8241EFF4;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r11,r11,-14656
	ctx.r11.s64 = ctx.r11.s64 + -14656;
	// stb r27,93(r11)
	REX_STORE_U8(ctx.r11.u32 + 93, ctx.r27.u8);
	// b 0x8241f028
	goto loc_8241F028;
loc_8241EFF4:
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// stb r27,93(r11)
	REX_STORE_U8(ctx.r11.u32 + 93, ctx.r27.u8);
	// b 0x8241f028
	goto loc_8241F028;
loc_8241F000:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r11,24516(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24516);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x8241f01c
	if (!cr6.eq) goto loc_8241F01C;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r11,r11,-14656
	ctx.r11.s64 = ctx.r11.s64 + -14656;
	// b 0x8241f020
	goto loc_8241F020;
loc_8241F01C:
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
loc_8241F020:
	// stw r27,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r27.u32);
	// stb r27,4(r11)
	REX_STORE_U8(ctx.r11.u32 + 4, ctx.r27.u8);
loc_8241F028:
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r11,r11,-22996
	ctx.r11.s64 = ctx.r11.s64 + -22996;
	// lbzx r11,r11,r30
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r30.u32);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8241f060
	if (cr6.eq) goto loc_8241F060;
	// lis r10,-31988
	ctx.r10.s64 = -2096365568;
	// lis r9,-31988
	ctx.r9.s64 = -2096365568;
	// rlwinm r11,r30,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r10,-20056
	ctx.r10.s64 = ctx.r10.s64 + -20056;
	// addi r9,r9,-22804
	ctx.r9.s64 = ctx.r9.s64 + -22804;
	// lfsx f0,r11,r10
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,28(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 28, temp.u32);
	// lfsx f0,r11,r9
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,32(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 32, temp.u32);
loc_8241F060:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82431340) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x82431348;
	__savegprlr_25(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r30,0
	ctx.r30.s64 = 0;
	// lis r25,-32227
	ctx.r25.s64 = -2112028672;
	// lwz r11,144(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 144);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r27,r11,-16536
	ctx.r27.s64 = ctx.r11.s64 + -16536;
	// beq cr6,0x82431408
	if (cr6.eq) goto loc_82431408;
	// lwz r10,22500(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 22500);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82431378;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r3,r27,54
	ctx.r3.s64 = ctx.r27.s64 + 54;
	// bl 0x824329a8
	ctx.lr = 0x82431384;
	sub_824329A8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x824313e8
	if (cr6.eq) goto loc_824313E8;
	// ld r4,136(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 136);
	// cmpldi cr6,r4,0
	cr6.Compare<u64>(ctx.r4.u64, 0, xer);
	// beq cr6,0x824313c0
	if (cr6.eq) goto loc_824313C0;
	// addi r3,r27,54
	ctx.r3.s64 = ctx.r27.s64 + 54;
	// bl 0x824329a8
	ctx.lr = 0x824313A0;
	sub_824329A8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x824313c0
	if (!cr6.eq) goto loc_824313C0;
	// ld r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// stw r30,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r30.u32);
	// cmpldi cr6,r9,0
	cr6.Compare<u64>(ctx.r9.u64, 0, xer);
	// stw r30,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r30.u32);
	// bne cr6,0x82431408
	if (!cr6.eq) goto loc_82431408;
	// b 0x824313f0
	goto loc_824313F0;
loc_824313C0:
	// ld r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// cmpldi cr6,r11,0
	cr6.Compare<u64>(ctx.r11.u64, 0, xer);
	// beq cr6,0x82431408
	if (cr6.eq) goto loc_82431408;
	// cmpldi cr6,r4,0
	cr6.Compare<u64>(ctx.r4.u64, 0, xer);
	// bne cr6,0x82431408
	if (!cr6.eq) goto loc_82431408;
	// mr r4,r11
	ctx.r4.u64 = ctx.r11.u64;
	// addi r3,r27,54
	ctx.r3.s64 = ctx.r27.s64 + 54;
	// bl 0x824329a8
	ctx.lr = 0x824313E0;
	sub_824329A8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x82431408
	if (!cr6.eq) goto loc_82431408;
loc_824313E8:
	// stw r30,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r30.u32);
	// stw r30,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r30.u32);
loc_824313F0:
	// stw r30,152(r31)
	REX_STORE_U32(ctx.r31.u32 + 152, ctx.r30.u32);
	// std r30,0(r31)
	REX_STORE_U64(ctx.r31.u32 + 0, ctx.r30.u64);
	// std r30,136(r31)
	REX_STORE_U64(ctx.r31.u32 + 136, ctx.r30.u64);
	// stw r30,156(r31)
	REX_STORE_U32(ctx.r31.u32 + 156, ctx.r30.u32);
	// stw r30,160(r31)
	REX_STORE_U32(ctx.r31.u32 + 160, ctx.r30.u32);
	// stw r30,168(r31)
	REX_STORE_U32(ctx.r31.u32 + 168, ctx.r30.u32);
loc_82431408:
	// lwz r8,144(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 144);
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x8243153c
	if (cr6.eq) goto loc_8243153C;
	// lwz r7,148(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 148);
	// cmpwi cr6,r7,0
	cr6.Compare<i32>(ctx.r7.s32, 0, xer);
	// beq cr6,0x8243153c
	if (cr6.eq) goto loc_8243153C;
	// bl 0x82790138
	ctx.lr = 0x82431424;
	sub_82790138(ctx, base);
	// lwz r6,160(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 160);
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// subf r5,r6,r26
	ctx.r5.u64 = ctx.r26.u64 - ctx.r6.u64;
	// cmplwi cr6,r5,500
	cr6.Compare<u32>(ctx.r5.u32, 500, xer);
	// ble cr6,0x8243153c
	if (!cr6.gt) goto loc_8243153C;
	// ld r4,136(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 136);
	// cmpldi cr6,r4,0
	cr6.Compare<u64>(ctx.r4.u64, 0, xer);
	// bne cr6,0x82431510
	if (!cr6.eq) goto loc_82431510;
	// bl 0x8243c3b0
	ctx.lr = 0x82431448;
	sub_8243C3B0(ctx, base);
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// bne cr6,0x824314e8
	if (!cr6.eq) goto loc_824314E8;
	// lwz r11,194(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 194);
	// cmplwi cr6,r11,7
	cr6.Compare<u32>(ctx.r11.u32, 7, xer);
	// bne cr6,0x824314a4
	if (!cr6.eq) goto loc_824314A4;
	// addi r4,r31,175
	ctx.r4.s64 = ctx.r31.s64 + 175;
	// addi r3,r31,185
	ctx.r3.s64 = ctx.r31.s64 + 185;
	// ld r29,0(r4)
	ctx.r29.u64 = REX_LOAD_U64(ctx.r4.u32 + 0);
	// ld r28,0(r3)
	ctx.r28.u64 = REX_LOAD_U64(ctx.r3.u32 + 0);
	// bl 0x8243c3b0
	ctx.lr = 0x82431470;
	sub_8243C3B0(ctx, base);
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// bne cr6,0x824314dc
	if (!cr6.eq) goto loc_824314DC;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r3,r27,54
	ctx.r3.s64 = ctx.r27.s64 + 54;
	// bl 0x824324f0
	ctx.lr = 0x82431488;
	sub_824324F0(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x824314dc
	if (cr6.eq) goto loc_824314DC;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x82437440
	ctx.lr = 0x82431498;
	sub_82437440(ctx, base);
	// stw r30,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r30.u32);
	// stw r30,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r30.u32);
	// b 0x82431538
	goto loc_82431538;
loc_824314A4:
	// cmplwi cr6,r11,8
	cr6.Compare<u32>(ctx.r11.u32, 8, xer);
	// bne cr6,0x82431538
	if (!cr6.eq) goto loc_82431538;
	// addi r11,r31,185
	ctx.r11.s64 = ctx.r31.s64 + 185;
	// ld r29,0(r11)
	ctx.r29.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// bl 0x8243c3b0
	ctx.lr = 0x824314B8;
	sub_8243C3B0(ctx, base);
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// bne cr6,0x824314dc
	if (!cr6.eq) goto loc_824314DC;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// addi r3,r27,54
	ctx.r3.s64 = ctx.r27.s64 + 54;
	// bl 0x824325f0
	ctx.lr = 0x824314CC;
	sub_824325F0(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x824314dc
	if (cr6.eq) goto loc_824314DC;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x82437440
	ctx.lr = 0x824314DC;
	sub_82437440(ctx, base);
loc_824314DC:
	// stw r30,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r30.u32);
	// stw r30,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r30.u32);
	// b 0x82431538
	goto loc_82431538;
loc_824314E8:
	// lhz r10,58(r27)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r27.u32 + 58);
	// lhz r8,60(r27)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r27.u32 + 60);
	// rotlwi r9,r10,16
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r10.u32, 16);
	// or r11,r8,r9
	ctx.r11.u64 = ctx.r8.u64 | ctx.r9.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8243150c
	if (cr6.eq) goto loc_8243150C;
	// addi r7,r27,62
	ctx.r7.s64 = ctx.r27.s64 + 62;
	// ld r4,0(r7)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r7.u32 + 0);
	// b 0x82431510
	goto loc_82431510;
loc_8243150C:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
loc_82431510:
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r3,r11,-32304
	ctx.r3.s64 = ctx.r11.s64 + -32304;
	// bl 0x8242bc58
	ctx.lr = 0x8243151C;
	sub_8242BC58(ctx, base);
	// addi r4,r3,380
	ctx.r4.s64 = ctx.r3.s64 + 380;
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// bne cr6,0x8243152c
	if (!cr6.eq) goto loc_8243152C;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
loc_8243152C:
	// li r5,1000
	ctx.r5.s64 = 1000;
	// addi r3,r31,172
	ctx.r3.s64 = ctx.r31.s64 + 172;
	// bl 0x8244af20
	ctx.lr = 0x82431538;
	sub_8244AF20(ctx, base);
loc_82431538:
	// stw r26,160(r31)
	REX_STORE_U32(ctx.r31.u32 + 160, ctx.r26.u32);
loc_8243153C:
	// lwz r6,22500(r25)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r25.u32 + 22500);
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x82431548;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r3,r27,54
	ctx.r3.s64 = ctx.r27.s64 + 54;
	// bl 0x8243e678
	ctx.lr = 0x82431554;
	sub_8243E678(ctx, base);
	// lwz r5,152(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 152);
	// cmplw cr6,r3,r5
	cr6.Compare<u32>(ctx.r3.u32, ctx.r5.u32, xer);
	// beq cr6,0x8243157c
	if (cr6.eq) goto loc_8243157C;
	// stw r3,152(r31)
	REX_STORE_U32(ctx.r31.u32 + 152, ctx.r3.u32);
	// bl 0x8243d748
	ctx.lr = 0x82431568;
	sub_8243D748(ctx, base);
	// std r3,0(r31)
	REX_STORE_U64(ctx.r31.u32 + 0, ctx.r3.u64);
	// stw r30,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r30.u32);
	// std r30,136(r31)
	REX_STORE_U64(ctx.r31.u32 + 136, ctx.r30.u64);
	// stw r30,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r30.u32);
	// stw r30,168(r31)
	REX_STORE_U32(ctx.r31.u32 + 168, ctx.r30.u32);
loc_8243157C:
	// lwz r4,168(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 168);
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// beq cr6,0x824315bc
	if (cr6.eq) goto loc_824315BC;
	// bl 0x82790138
	ctx.lr = 0x8243158C;
	sub_82790138(ctx, base);
	// lwz r11,168(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 168);
	// subf r10,r11,r3
	ctx.r10.u64 = ctx.r3.u64 - ctx.r11.u64;
	// cmplwi cr6,r10,20000
	cr6.Compare<u32>(ctx.r10.u32, 20000, xer);
	// ble cr6,0x824315bc
	if (!cr6.gt) goto loc_824315BC;
	// stw r30,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r30.u32);
	// stw r30,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r30.u32);
	// stw r30,152(r31)
	REX_STORE_U32(ctx.r31.u32 + 152, ctx.r30.u32);
	// std r30,0(r31)
	REX_STORE_U64(ctx.r31.u32 + 0, ctx.r30.u64);
	// std r30,136(r31)
	REX_STORE_U64(ctx.r31.u32 + 136, ctx.r30.u64);
	// stw r30,156(r31)
	REX_STORE_U32(ctx.r31.u32 + 156, ctx.r30.u32);
	// stw r30,160(r31)
	REX_STORE_U32(ctx.r31.u32 + 160, ctx.r30.u32);
	// stw r30,168(r31)
	REX_STORE_U32(ctx.r31.u32 + 168, ctx.r30.u32);
loc_824315BC:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82449778) {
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
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x824497a4
	if (cr6.eq) goto loc_824497A4;
	// li r10,138
	ctx.r10.s64 = 138;
	// stw r10,72(r11)
	REX_STORE_U32(ctx.r11.u32 + 72, ctx.r10.u32);
	// b 0x824497b4
	goto loc_824497B4;
loc_824497A4:
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// bl 0x82446850
	ctx.lr = 0x824497B4;
	sub_82446850(ctx, base);
loc_824497B4:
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

DEFINE_REX_FUNC(sub_8244AE98) {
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
	// lwz r11,32(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// beq cr6,0x8244af08
	if (cr6.eq) goto loc_8244AF08;
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// beq cr6,0x8244af08
	if (cr6.eq) goto loc_8244AF08;
	// lwz r11,44(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8244af08
	if (cr6.eq) goto loc_8244AF08;
	// addi r5,r31,4
	ctx.r5.s64 = ctx.r31.s64 + 4;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r10,7
	ctx.r10.s64 = 7;
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_8244AEE0:
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x8244aee0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8244AEE0;
	// addi r4,r31,48
	ctx.r4.s64 = ctx.r31.s64 + 48;
	// lwz r3,44(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// bl 0x8278fc88
	ctx.lr = 0x8244AEF8;
	sub_8278FC88(ctx, base);
	// li r10,3
	ctx.r10.s64 = 3;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r10.u32);
	// stw r9,44(r31)
	REX_STORE_U32(ctx.r31.u32 + 44, ctx.r9.u32);
loc_8244AF08:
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

DEFINE_REX_FUNC(sub_8244E438) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8244E440;
	__savegprlr_28(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// std r4,176(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 176, ctx.r4.u64);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// std r6,192(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 192, ctx.r6.u64);
	// mr r4,r8
	ctx.r4.u64 = ctx.r8.u64;
	// lwz r11,196(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 196);
	// lwz r10,180(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 180);
	// std r5,184(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 184, ctx.r5.u64);
	// std r7,200(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 200, ctx.r7.u64);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x8244e470
	if (cr6.eq) goto loc_8244E470;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8244E470:
	// lwz r9,200(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 200);
	// lwz r8,184(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 184);
	// subf r31,r8,r9
	ctx.r31.u64 = ctx.r9.u64 - ctx.r8.u64;
	// cmpwi cr6,r31,0
	cr6.Compare<i32>(ctx.r31.s32, 0, xer);
	// ble cr6,0x8244e548
	if (!cr6.gt) goto loc_8244E548;
loc_8244E484:
	// addi r11,r1,176
	ctx.r11.s64 = ctx.r1.s64 + 176;
	// lwz r5,184(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 184);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// srawi r7,r31,1
	xer.ca = (ctx.r31.s32 < 0) & ((ctx.r31.u32 & 0x1) != 0);
	ctx.r7.s64 = ctx.r31.s32 >> 1;
	// addze r30,r7
	temp.s64 = ctx.r7.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r7.u32;
	ctx.r30.s64 = temp.s64;
	// lwz r7,188(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 188);
	// lwz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r3,4(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// add r5,r5,r30
	ctx.r5.u64 = ctx.r5.u64 + ctx.r30.u64;
	// lwz r9,8(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r8,12(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// cmplw cr6,r5,r7
	cr6.Compare<u32>(ctx.r5.u32, ctx.r7.u32, xer);
	// stw r6,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r6.u32);
	// stw r3,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r3.u32);
	// stw r9,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r9.u32);
	// stw r8,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r8.u32);
	// ble cr6,0x8244e4cc
	if (!cr6.gt) goto loc_8244E4CC;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8244E4CC:
	// lwz r29,92(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// cmplw cr6,r5,r29
	cr6.Compare<u32>(ctx.r5.u32, ctx.r29.u32, xer);
	// blt cr6,0x8244e4dc
	if (cr6.lt) goto loc_8244E4DC;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8244E4DC:
	// lwz r10,84(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// mulli r11,r5,136
	ctx.r11.s64 = static_cast<i64>(ctx.r5.u64 * static_cast<u64>(136));
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// bl 0x82445b48
	ctx.lr = 0x8244E4EC;
	sub_82445B48(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x8244e53c
	if (cr6.eq) goto loc_8244E53C;
	// cmplw cr6,r5,r29
	cr6.Compare<u32>(ctx.r5.u32, ctx.r29.u32, xer);
	// blt cr6,0x8244e500
	if (cr6.lt) goto loc_8244E500;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8244E500:
	// addi r6,r5,1
	ctx.r6.s64 = ctx.r5.s64 + 1;
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// subf r9,r30,r31
	ctx.r9.u64 = ctx.r31.u64 - ctx.r30.u64;
	// addi r10,r1,176
	ctx.r10.s64 = ctx.r1.s64 + 176;
	// addi r31,r9,-1
	ctx.r31.s64 = ctx.r9.s64 + -1;
	// stw r6,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r6.u32);
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r3,4(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r9,8(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r8,12(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r5,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r5.u32);
	// stw r3,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r3.u32);
	// stw r9,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r9.u32);
	// stw r8,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r8.u32);
	// b 0x8244e540
	goto loc_8244E540;
loc_8244E53C:
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
loc_8244E540:
	// cmpwi cr6,r31,0
	cr6.Compare<i32>(ctx.r31.s32, 0, xer);
	// bgt cr6,0x8244e484
	if (cr6.gt) goto loc_8244E484;
loc_8244E548:
	// addi r11,r1,176
	ctx.r11.s64 = ctx.r1.s64 + 176;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r6,4(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r5,8(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r4,12(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r7,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r7.u32);
	// stw r6,4(r28)
	REX_STORE_U32(ctx.r28.u32 + 4, ctx.r6.u32);
	// stw r5,8(r28)
	REX_STORE_U32(ctx.r28.u32 + 8, ctx.r5.u32);
	// stw r4,12(r28)
	REX_STORE_U32(ctx.r28.u32 + 12, ctx.r4.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82460180) {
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
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r3,r11,-4976
	ctx.r3.s64 = ctx.r11.s64 + -4976;
	// bl 0x82471450
	ctx.lr = 0x82460198;
	sub_82471450(ctx, base);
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

DEFINE_REX_FUNC(sub_82472020) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82472028;
	__savegprlr_29(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r31,r11,25208
	ctx.r31.s64 = ctx.r11.s64 + 25208;
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x824720c8
	if (!cr6.eq) goto loc_824720C8;
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// addi r10,r11,-27644
	ctx.r10.s64 = ctx.r11.s64 + -27644;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r29,r10,-40
	ctx.r29.s64 = ctx.r10.s64 + -40;
	// addi r30,r11,-25560
	ctx.r30.s64 = ctx.r11.s64 + -25560;
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// stw r9,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r9.u32);
	// lis r6,6184
	ctx.r6.s64 = 405274624;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r29,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r29.u32);
	// li r29,-1
	ctx.r29.s64 = -1;
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r11,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// ori r6,r6,390
	ctx.r6.u64 = ctx.r6.u64 | 390;
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r29,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r29.u32);
	// li r4,704
	ctx.r4.s64 = 704;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r11,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r11.u32);
	// stw r11,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r11.u32);
	// bl 0x823b8a70
	ctx.lr = 0x824720A0;
	sub_823B8A70(ctx, base);
	// lis r11,-32227
	ctx.r11.s64 = -2112028672;
	// addi r5,r31,-4
	ctx.r5.s64 = ctx.r31.s64 + -4;
	// addi r29,r11,-544
	ctx.r29.s64 = ctx.r11.s64 + -544;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r4,r29,376
	ctx.r4.s64 = ctx.r29.s64 + 376;
	// bl 0x8242a6a0
	ctx.lr = 0x824720B8;
	sub_8242A6A0(ctx, base);
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8242a700
	ctx.lr = 0x824720C8;
	sub_8242A700(ctx, base);
loc_824720C8:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824812E8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// lwz r3,-27096(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + -27096);
	// b 0x82480cf8
	REX_MUSTTAIL return sub_82480CF8(ctx, base);
}

DEFINE_REX_FUNC(sub_82481630) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x82481638;
	__savegprlr_23(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// addi r23,r11,-26152
	ctx.r23.s64 = ctx.r11.s64 + -26152;
	// lbz r11,0(r23)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r23.u32 + 0);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// cmplwi cr6,r10,8
	cr6.Compare<u32>(ctx.r10.u32, 8, xer);
	// bgt cr6,0x8248186c
	if (cr6.gt) goto loc_8248186C;
	// lis r12,-32184
	ctx.r12.s64 = -2109210624;
	// addi r12,r12,5740
	ctx.r12.s64 = ctx.r12.s64 + 5740;
	// rlwinm r0,r10,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r10.u32) {
	case 0:
		goto loc_82481690;
	case 1:
		goto loc_82481890;
	case 2:
		goto loc_824818A8;
	case 3:
		goto loc_82481A84;
	case 4:
		goto loc_82481A98;
	case 5:
		goto loc_82481BA0;
	case 6:
		goto loc_82481C64;
	case 7:
		goto loc_82481D64;
	case 8:
		goto loc_82481874;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_82481690:
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// li r11,255
	ctx.r11.s64 = 255;
	// stb r11,-18312(r10)
	REX_STORE_U8(ctx.r10.u32 + -18312, ctx.r11.u8);
	// bl 0x82482288
	ctx.lr = 0x824816A0;
	sub_82482288(ctx, base);
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// addi r30,r11,-28592
	ctx.r30.s64 = ctx.r11.s64 + -28592;
	// lhz r11,216(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 216);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// addi r11,r11,-9660
	ctx.r11.s64 = ctx.r11.s64 + -9660;
	// lwz r29,16(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// addi r27,r11,-9304
	ctx.r27.s64 = ctx.r11.s64 + -9304;
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// addi r31,r11,-28232
	ctx.r31.s64 = ctx.r11.s64 + -28232;
	// lwz r11,224(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 224);
	// lwz r28,72(r27)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r27.u32 + 72);
	// lwz r3,148(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 148);
	// lwzx r26,r10,r11
	ctx.r26.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x8248170c
	if (cr6.eq) goto loc_8248170C;
	// bl 0x824021d8
	ctx.lr = 0x824816E8;
	sub_824021D8(ctx, base);
	// lwz r3,148(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 148);
	// bl 0x82402148
	ctx.lr = 0x824816F0;
	sub_82402148(ctx, base);
	// lwz r3,148(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 148);
	// li r5,4
	ctx.r5.s64 = 4;
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// lwz r10,4(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r4,r11,12
	ctx.r4.s64 = ctx.r11.s64 + 12;
	// bl 0x82791bd8
	ctx.lr = 0x8248170C;
	sub_82791BD8(ctx, base);
loc_8248170C:
	// lhz r9,144(r31)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r31.u32 + 144);
	// li r24,0
	ctx.r24.s64 = 0;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x8248173c
	if (cr6.eq) goto loc_8248173C;
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
loc_82481724:
	// stw r24,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r24.u32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lhz r8,144(r31)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r31.u32 + 144);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// cmpw cr6,r11,r8
	cr6.Compare<i32>(ctx.r11.s32, ctx.r8.s32, xer);
	// blt cr6,0x82481724
	if (cr6.lt) goto loc_82481724;
loc_8248173C:
	// li r4,18
	ctx.r4.s64 = 18;
	// stw r29,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r29.u32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x823b8800
	ctx.lr = 0x8248174C;
	sub_823B8800(ctx, base);
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r7,15
	ctx.r7.s64 = 983040;
	// addi r28,r11,15776
	ctx.r28.s64 = ctx.r11.s64 + 15776;
	// ori r6,r7,140
	ctx.r6.u64 = ctx.r7.u64 | 140;
	// lis r5,15
	ctx.r5.s64 = 983040;
	// li r25,1
	ctx.r25.s64 = 1;
	// ori r4,r5,140
	ctx.r4.u64 = ctx.r5.u64 | 140;
	// lwzx r11,r28,r6
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + ctx.r6.u32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stwx r11,r28,r4
	REX_STORE_U32(ctx.r28.u32 + ctx.r4.u32, ctx.r11.u32);
	// lwz r3,36(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 36);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// bne cr6,0x82481784
	if (!cr6.eq) goto loc_82481784;
	// stw r25,36(r28)
	REX_STORE_U32(ctx.r28.u32 + 36, ctx.r25.u32);
loc_82481784:
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,5
	ctx.r5.s64 = 5;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// clrlwi r3,r26,16
	ctx.r3.u64 = ctx.r26.u32 & 0xFFFF;
	// bl 0x82401fe0
	ctx.lr = 0x82481798;
	sub_82401FE0(ctx, base);
	// lhz r11,276(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 276);
	// lwz r3,188(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 188);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// lwz r29,92(r27)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r27.u32 + 92);
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// lwz r26,-25476(r11)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r11.u32 + -25476);
	// lwz r11,284(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 284);
	// lwzx r30,r10,r11
	ctx.r30.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// beq cr6,0x824817e8
	if (cr6.eq) goto loc_824817E8;
	// bl 0x824021d8
	ctx.lr = 0x824817C4;
	sub_824021D8(ctx, base);
	// lwz r3,188(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 188);
	// bl 0x82402148
	ctx.lr = 0x824817CC;
	sub_82402148(ctx, base);
	// lwz r3,188(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 188);
	// li r5,4
	ctx.r5.s64 = 4;
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// lwz r10,4(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r4,r11,12
	ctx.r4.s64 = ctx.r11.s64 + 12;
	// bl 0x82791bd8
	ctx.lr = 0x824817E8;
	sub_82791BD8(ctx, base);
loc_824817E8:
	// lhz r9,184(r31)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r31.u32 + 184);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x82481814
	if (cr6.eq) goto loc_82481814;
	// mr r10,r29
	ctx.r10.u64 = ctx.r29.u64;
loc_824817FC:
	// stw r24,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r24.u32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lhz r8,184(r31)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r31.u32 + 184);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// cmpw cr6,r11,r8
	cr6.Compare<i32>(ctx.r11.s32, ctx.r8.s32, xer);
	// blt cr6,0x824817fc
	if (cr6.lt) goto loc_824817FC;
loc_82481814:
	// li r4,23
	ctx.r4.s64 = 23;
	// stw r26,188(r31)
	REX_STORE_U32(ctx.r31.u32 + 188, ctx.r26.u32);
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x823b8800
	ctx.lr = 0x82481824;
	sub_823B8800(ctx, base);
	// lis r7,15
	ctx.r7.s64 = 983040;
	// lis r5,15
	ctx.r5.s64 = 983040;
	// ori r6,r7,140
	ctx.r6.u64 = ctx.r7.u64 | 140;
	// ori r4,r5,140
	ctx.r4.u64 = ctx.r5.u64 | 140;
	// lwzx r11,r28,r6
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + ctx.r6.u32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stwx r11,r28,r4
	REX_STORE_U32(ctx.r28.u32 + ctx.r4.u32, ctx.r11.u32);
	// lwz r3,36(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 36);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// bne cr6,0x82481850
	if (!cr6.eq) goto loc_82481850;
	// stw r25,36(r28)
	REX_STORE_U32(ctx.r28.u32 + 36, ctx.r25.u32);
loc_82481850:
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,5
	ctx.r5.s64 = 5;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// clrlwi r3,r30,16
	ctx.r3.u64 = ctx.r30.u32 & 0xFFFF;
	// bl 0x82401fe0
	ctx.lr = 0x82481864;
	sub_82401FE0(ctx, base);
	// mr r11,r25
	ctx.r11.u64 = ctx.r25.u64;
loc_82481868:
	// stb r11,0(r23)
	REX_STORE_U8(ctx.r23.u32 + 0, ctx.r11.u8);
loc_8248186C:
	// bl 0x824b32d8
	ctx.lr = 0x82481870;
	sub_824B32D8(ctx, base);
	// lbz r11,0(r23)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r23.u32 + 0);
loc_82481874:
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// li r3,1
	ctx.r3.s64 = 1;
	// cmplwi cr6,r11,8
	cr6.Compare<u32>(ctx.r11.u32, 8, xer);
	// beq cr6,0x82481888
	if (cr6.eq) goto loc_82481888;
	// li r3,0
	ctx.r3.s64 = 0;
loc_82481888:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
loc_82481890:
	// bl 0x823fc190
	ctx.lr = 0x82481894;
	sub_823FC190(ctx, base);
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// stw r3,-6500(r11)
	REX_STORE_U32(ctx.r11.u32 + -6500, ctx.r3.u32);
	// bl 0x823d0200
	ctx.lr = 0x824818A0;
	sub_823D0200(ctx, base);
	// li r11,2
	ctx.r11.s64 = 2;
	// b 0x82481868
	goto loc_82481868;
loc_824818A8:
	// bl 0x823fc280
	ctx.lr = 0x824818AC;
	sub_823FC280(ctx, base);
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// addi r11,r11,-15812
	ctx.r11.s64 = ctx.r11.s64 + -15812;
	// addi r10,r10,-400
	ctx.r10.s64 = ctx.r10.s64 + -400;
	// lfs f0,12(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 12);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f12,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f13,1460(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 1460);
	ctx.f13.f64 = f64(temp.f32);
	// fnmsubs f12,f0,f13,f12
	ctx.f12.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f13.f64, -ctx.f12.f64)));
	// stfs f12,20(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// fmuls f0,f0,f1
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f1.f64));
	// stfs f1,0(r11)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// fmuls f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// stfs f0,24(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
	// bl 0x823d0318
	ctx.lr = 0x824818E4;
	sub_823D0318(ctx, base);
	// lbz r9,7(r23)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r23.u32 + 7);
	// li r24,0
	ctx.r24.s64 = 0;
	// cmpwi cr6,r9,0
	cr6.Compare<i32>(ctx.r9.s32, 0, xer);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// ble cr6,0x82481934
	if (!cr6.gt) goto loc_82481934;
	// lis r10,-31985
	ctx.r10.s64 = -2096168960;
	// addi r8,r10,-21168
	ctx.r8.s64 = ctx.r10.s64 + -21168;
loc_82481900:
	// addi r10,r23,264
	ctx.r10.s64 = ctx.r23.s64 + 264;
	// lbzx r7,r11,r10
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// extsb r10,r7
	ctx.r10.s64 = ctx.r7.s8;
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// blt cr6,0x82481928
	if (cr6.lt) goto loc_82481928;
	// mulli r6,r10,2448
	ctx.r6.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(2448));
	// addi r5,r8,446
	ctx.r5.s64 = ctx.r8.s64 + 446;
	// lbzx r4,r6,r5
	ctx.r4.u64 = REX_LOAD_U8(ctx.r6.u32 + ctx.r5.u32);
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// beq cr6,0x8248186c
	if (cr6.eq) goto loc_8248186C;
loc_82481928:
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmpw cr6,r11,r9
	cr6.Compare<i32>(ctx.r11.s32, ctx.r9.s32, xer);
	// blt cr6,0x82481900
	if (cr6.lt) goto loc_82481900;
loc_82481934:
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// addi r31,r11,-28592
	ctx.r31.s64 = ctx.r11.s64 + -28592;
	// lhz r11,216(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 216);
	// rotlwi r3,r11,2
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// addi r30,r11,-28232
	ctx.r30.s64 = ctx.r11.s64 + -28232;
	// lwz r11,224(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 224);
	// lwzx r11,r3,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r11.u32);
	// lwz r4,148(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 148);
	// clrlwi r3,r11,16
	ctx.r3.u64 = ctx.r11.u32 & 0xFFFF;
	// bl 0x824020d8
	ctx.lr = 0x82481960;
	sub_824020D8(ctx, base);
	// clrlwi r10,r3,24
	ctx.r10.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x8248186c
	if (cr6.eq) goto loc_8248186C;
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// addi r28,r11,-9304
	ctx.r28.s64 = ctx.r11.s64 + -9304;
	// lwz r11,72(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 72);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// addi r29,r11,15776
	ctx.r29.s64 = ctx.r11.s64 + 15776;
	// bne cr6,0x824819d4
	if (!cr6.eq) goto loc_824819D4;
	// li r3,18
	ctx.r3.s64 = 18;
	// bl 0x823b8908
	ctx.lr = 0x82481994;
	sub_823B8908(ctx, base);
	// lis r8,15
	ctx.r8.s64 = 983040;
	// lis r6,15
	ctx.r6.s64 = 983040;
	// ori r7,r8,140
	ctx.r7.u64 = ctx.r8.u64 | 140;
	// ori r5,r6,140
	ctx.r5.u64 = ctx.r6.u64 | 140;
	// lwzx r11,r29,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r7.u32);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// stwx r11,r29,r5
	REX_STORE_U32(ctx.r29.u32 + ctx.r5.u32, ctx.r11.u32);
	// bge cr6,0x824819cc
	if (!cr6.lt) goto loc_824819CC;
	// lis r4,15
	ctx.r4.s64 = 983040;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// ori r3,r4,140
	ctx.r3.u64 = ctx.r4.u64 | 140;
	// stwx r11,r29,r3
	REX_STORE_U32(ctx.r29.u32 + ctx.r3.u32, ctx.r11.u32);
	// b 0x824819d0
	goto loc_824819D0;
loc_824819CC:
	// bne cr6,0x824819d4
	if (!cr6.eq) goto loc_824819D4;
loc_824819D0:
	// stw r24,36(r29)
	REX_STORE_U32(ctx.r29.u32 + 36, ctx.r24.u32);
loc_824819D4:
	// lhz r11,276(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 276);
	// lwz r10,284(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 284);
	// rotlwi r9,r11,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// lwz r4,188(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 188);
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// lwzx r10,r9,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
	// lwz r11,-25476(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -25476);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82481a08
	if (cr6.eq) goto loc_82481A08;
	// cmplw cr6,r11,r4
	cr6.Compare<u32>(ctx.r11.u32, ctx.r4.u32, xer);
	// beq cr6,0x82481a08
	if (cr6.eq) goto loc_82481A08;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// bne cr6,0x8248186c
	if (!cr6.eq) goto loc_8248186C;
loc_82481A08:
	// clrlwi r3,r10,16
	ctx.r3.u64 = ctx.r10.u32 & 0xFFFF;
	// bl 0x824020d8
	ctx.lr = 0x82481A10;
	sub_824020D8(ctx, base);
	// clrlwi r8,r3,24
	ctx.r8.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x8248186c
	if (cr6.eq) goto loc_8248186C;
	// lwz r11,92(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 92);
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// bne cr6,0x82481a7c
	if (!cr6.eq) goto loc_82481A7C;
	// li r3,23
	ctx.r3.s64 = 23;
	// bl 0x823b8908
	ctx.lr = 0x82481A34;
	sub_823B8908(ctx, base);
	// lis r6,15
	ctx.r6.s64 = 983040;
	// lis r4,15
	ctx.r4.s64 = 983040;
	// ori r5,r6,140
	ctx.r5.u64 = ctx.r6.u64 | 140;
	// ori r3,r4,140
	ctx.r3.u64 = ctx.r4.u64 | 140;
	// lwzx r11,r29,r5
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r5.u32);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// stwx r11,r29,r3
	REX_STORE_U32(ctx.r29.u32 + ctx.r3.u32, ctx.r11.u32);
	// bge cr6,0x82481a74
	if (!cr6.lt) goto loc_82481A74;
	// lis r10,15
	ctx.r10.s64 = 983040;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// ori r9,r10,140
	ctx.r9.u64 = ctx.r10.u64 | 140;
	// stwx r11,r29,r9
	REX_STORE_U32(ctx.r29.u32 + ctx.r9.u32, ctx.r11.u32);
	// li r11,3
	ctx.r11.s64 = 3;
	// stw r24,36(r29)
	REX_STORE_U32(ctx.r29.u32 + 36, ctx.r24.u32);
	// b 0x82481868
	goto loc_82481868;
loc_82481A74:
	// bne cr6,0x82481a7c
	if (!cr6.eq) goto loc_82481A7C;
	// stw r24,36(r29)
	REX_STORE_U32(ctx.r29.u32 + 36, ctx.r24.u32);
loc_82481A7C:
	// li r11,3
	ctx.r11.s64 = 3;
	// b 0x82481868
	goto loc_82481868;
loc_82481A84:
	// li r11,1
	ctx.r11.s64 = 1;
	// lis r10,-31988
	ctx.r10.s64 = -2096365568;
	// stb r11,-15382(r10)
	REX_STORE_U8(ctx.r10.u32 + -15382, ctx.r11.u8);
	// li r11,4
	ctx.r11.s64 = 4;
	// b 0x82481868
	goto loc_82481868;
loc_82481A98:
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x824813c8
	ctx.lr = 0x82481AA0;
	sub_824813C8(ctx, base);
	// lbz r11,7(r23)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r23.u32 + 7);
	// lis r10,-31985
	ctx.r10.s64 = -2096168960;
	// li r31,0
	ctx.r31.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// addi r30,r10,-21168
	ctx.r30.s64 = ctx.r10.s64 + -21168;
	// beq cr6,0x82481af8
	if (cr6.eq) goto loc_82481AF8;
loc_82481AB8:
	// addi r7,r23,264
	ctx.r7.s64 = ctx.r23.s64 + 264;
	// lbzx r6,r31,r7
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + ctx.r7.u32);
	// extsb r3,r6
	ctx.r3.s64 = ctx.r6.s8;
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// blt cr6,0x82481ae8
	if (cr6.lt) goto loc_82481AE8;
	// mulli r5,r3,2448
	ctx.r5.s64 = static_cast<i64>(ctx.r3.u64 * static_cast<u64>(2448));
	// addi r4,r30,446
	ctx.r4.s64 = ctx.r30.s64 + 446;
	// lbzx r10,r5,r4
	ctx.r10.u64 = REX_LOAD_U8(ctx.r5.u32 + ctx.r4.u32);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x82481ae8
	if (cr6.eq) goto loc_82481AE8;
	// bl 0x82482678
	ctx.lr = 0x82481AE4;
	sub_82482678(ctx, base);
	// lbz r11,7(r23)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r23.u32 + 7);
loc_82481AE8:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// clrlwi r9,r11,24
	ctx.r9.u64 = ctx.r11.u32 & 0xFF;
	// cmpw cr6,r31,r9
	cr6.Compare<i32>(ctx.r31.s32, ctx.r9.s32, xer);
	// blt cr6,0x82481ab8
	if (cr6.lt) goto loc_82481AB8;
loc_82481AF8:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r4,6(r23)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r23.u32 + 6);
	// lis r9,-31934
	ctx.r9.s64 = -2092826624;
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r11,r11,-7608
	ctx.r11.s64 = ctx.r11.s64 + -7608;
	// addi r3,r11,28
	ctx.r3.s64 = ctx.r11.s64 + 28;
	// stw r10,-5568(r9)
	REX_STORE_U32(ctx.r9.u32 + -5568, ctx.r10.u32);
	// bl 0x824cb1a0
	ctx.lr = 0x82481B18;
	sub_824CB1A0(ctx, base);
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// addi r11,r11,-12016
	ctx.r11.s64 = ctx.r11.s64 + -12016;
	// lbz r8,12508(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 12508);
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x82481b80
	if (cr6.eq) goto loc_82481B80;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lhz r5,6408(r10)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r10.u32 + 6408);
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lhz r4,26644(r10)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r10.u32 + 26644);
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// std r4,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r4.u64);
	// lfs f0,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f0,9672(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 9672, temp.u32);
	// lfs f0,-5808(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -5808);
	ctx.f0.f64 = f64(temp.f32);
	// lfd f13,80(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f11,f13
	ctx.f11.f64 = f64(ctx.f13.s64);
	// lfd f12,88(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f10,f12
	ctx.f10.f64 = f64(ctx.f12.s64);
	// frsp f9,f11
	ctx.f9.f64 = f64(f32(ctx.f11.f64));
	// frsp f8,f10
	ctx.f8.f64 = f64(f32(ctx.f10.f64));
	// fmuls f13,f9,f0
	ctx.f13.f64 = f64(f32(ctx.f9.f64 * ctx.f0.f64));
	// stfs f13,9664(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 9664, temp.u32);
	// fmuls f0,f8,f0
	ctx.f0.f64 = f64(f32(ctx.f8.f64 * ctx.f0.f64));
	// stfs f0,9668(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 9668, temp.u32);
loc_82481B80:
	// lbz r11,611(r23)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r23.u32 + 611);
	// li r4,0
	ctx.r4.s64 = 0;
	// extsb r3,r11
	ctx.r3.s64 = ctx.r11.s8;
	// mulli r11,r3,2448
	ctx.r11.s64 = static_cast<i64>(ctx.r3.u64 * static_cast<u64>(2448));
	// add r3,r11,r30
	ctx.r3.u64 = ctx.r11.u64 + ctx.r30.u64;
	// bl 0x82483a80
	ctx.lr = 0x82481B98;
	sub_82483A80(ctx, base);
	// li r11,5
	ctx.r11.s64 = 5;
	// b 0x82481868
	goto loc_82481868;
loc_82481BA0:
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x824b4040
	ctx.lr = 0x82481BA8;
	sub_824B4040(ctx, base);
	// lis r11,-31985
	ctx.r11.s64 = -2096168960;
	// li r24,0
	ctx.r24.s64 = 0;
	// addi r29,r11,-21168
	ctx.r29.s64 = ctx.r11.s64 + -21168;
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
	// addi r31,r29,444
	ctx.r31.s64 = ctx.r29.s64 + 444;
loc_82481BBC:
	// lbz r11,-444(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + -444);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x82481be8
	if (!cr6.eq) goto loc_82481BE8;
	// lbz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x82481be8
	if (cr6.eq) goto loc_82481BE8;
	// lbz r9,2(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 2);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x82481be8
	if (cr6.eq) goto loc_82481BE8;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82482678
	ctx.lr = 0x82481BE8;
	sub_82482678(ctx, base);
loc_82481BE8:
	// addis r11,r29,1
	ctx.r11.s64 = ctx.r29.s64 + 65536;
	// addi r31,r31,2448
	ctx.r31.s64 = ctx.r31.s64 + 2448;
	// addi r8,r11,-25924
	ctx.r8.s64 = ctx.r11.s64 + -25924;
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmpw cr6,r31,r8
	cr6.Compare<i32>(ctx.r31.s32, ctx.r8.s32, xer);
	// blt cr6,0x82481bbc
	if (cr6.lt) goto loc_82481BBC;
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// mr r10,r24
	ctx.r10.u64 = ctx.r24.u64;
	// addi r11,r11,-12016
	ctx.r11.s64 = ctx.r11.s64 + -12016;
	// stw r10,11292(r11)
	REX_STORE_U32(ctx.r11.u32 + 11292, ctx.r10.u32);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r10,11296(r11)
	REX_STORE_U32(ctx.r11.u32 + 11296, ctx.r10.u32);
	// bl 0x82482bf0
	ctx.lr = 0x82481C1C;
	sub_82482BF0(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x82481c34
	if (!cr6.eq) goto loc_82481C34;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// lbz r7,-15378(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + -15378);
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq cr6,0x82481c3c
	if (cr6.eq) goto loc_82481C3C;
loc_82481C34:
	// li r11,6
	ctx.r11.s64 = 6;
	// stb r11,0(r23)
	REX_STORE_U8(ctx.r23.u32 + 0, ctx.r11.u8);
loc_82481C3C:
	// bl 0x82482828
	ctx.lr = 0x82481C40;
	sub_82482828(ctx, base);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r31,r11,-4192
	ctx.r31.s64 = ctx.r11.s64 + -4192;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lfs f1,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x824814f8
	ctx.lr = 0x82481C58;
	sub_824814F8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x824815c8
	ctx.lr = 0x82481C60;
	sub_824815C8(ctx, base);
	// b 0x8248186c
	goto loc_8248186C;
loc_82481C64:
	// li r24,0
	ctx.r24.s64 = 0;
	// mr r31,r24
	ctx.r31.u64 = ctx.r24.u64;
loc_82481C6C:
	// extsb r3,r31
	ctx.r3.s64 = ctx.r31.s8;
	// bl 0x824b3700
	ctx.lr = 0x82481C74;
	sub_824B3700(ctx, base);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpwi cr6,r31,16
	cr6.Compare<i32>(ctx.r31.s32, 16, xer);
	// blt cr6,0x82481c6c
	if (cr6.lt) goto loc_82481C6C;
	// lis r10,-31967
	ctx.r10.s64 = -2094989312;
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r10,r10,-12016
	ctx.r10.s64 = ctx.r10.s64 + -12016;
	// addi r11,r11,-5568
	ctx.r11.s64 = ctx.r11.s64 + -5568;
	// lbz r6,12508(r10)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r10.u32 + 12508);
	// stw r24,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r24.u32);
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// stw r24,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r24.u32);
	// beq cr6,0x82481cb8
	if (cr6.eq) goto loc_82481CB8;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f0,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,9664(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + 9664, temp.u32);
	// stfs f0,9668(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + 9668, temp.u32);
	// stfs f0,9672(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + 9672, temp.u32);
loc_82481CB8:
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// addi r11,r11,-9304
	ctx.r11.s64 = ctx.r11.s64 + -9304;
	// lwz r30,92(r11)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + 92);
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// addi r31,r11,-28232
	ctx.r31.s64 = ctx.r11.s64 + -28232;
	// lwz r3,188(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 188);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x82481d08
	if (cr6.eq) goto loc_82481D08;
	// bl 0x824021d8
	ctx.lr = 0x82481CDC;
	sub_824021D8(ctx, base);
	// lwz r3,188(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 188);
	// bl 0x82402148
	ctx.lr = 0x82481CE4;
	sub_82402148(ctx, base);
	// lwz r3,188(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 188);
	// li r5,4
	ctx.r5.s64 = 4;
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// lwz r10,4(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r4,r11,12
	ctx.r4.s64 = ctx.r11.s64 + 12;
	// bl 0x82791bd8
	ctx.lr = 0x82481D00;
	sub_82791BD8(ctx, base);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// stw r11,188(r31)
	REX_STORE_U32(ctx.r31.u32 + 188, ctx.r11.u32);
loc_82481D08:
	// lhz r5,184(r31)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r31.u32 + 184);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x82481d34
	if (cr6.eq) goto loc_82481D34;
	// mr r10,r30
	ctx.r10.u64 = ctx.r30.u64;
loc_82481D1C:
	// stw r24,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r24.u32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lhz r4,184(r31)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r31.u32 + 184);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// cmpw cr6,r11,r4
	cr6.Compare<i32>(ctx.r11.s32, ctx.r4.s32, xer);
	// blt cr6,0x82481d1c
	if (cr6.lt) goto loc_82481D1C;
loc_82481D34:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// addi r31,r11,-7608
	ctx.r31.s64 = ctx.r11.s64 + -7608;
	// lbz r3,108(r31)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r31.u32 + 108);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x82481d58
	if (cr6.eq) goto loc_82481D58;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x823b29b8
	ctx.lr = 0x82481D50;
	sub_823B29B8(ctx, base);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// stb r11,108(r31)
	REX_STORE_U8(ctx.r31.u32 + 108, ctx.r11.u8);
loc_82481D58:
	// li r11,7
	ctx.r11.s64 = 7;
	// stb r11,0(r23)
	REX_STORE_U8(ctx.r23.u32 + 0, ctx.r11.u8);
	// b 0x82481874
	goto loc_82481874;
loc_82481D64:
	// li r3,1
	ctx.r3.s64 = 1;
	// bl 0x824b4040
	ctx.lr = 0x82481D6C;
	sub_824B4040(ctx, base);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r3,20272(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 20272);
	// bl 0x8230e930
	ctx.lr = 0x82481D78;
	sub_8230E930(ctx, base);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// li r30,3
	ctx.r30.s64 = 3;
	// addi r31,r11,-5560
	ctx.r31.s64 = ctx.r11.s64 + -5560;
	// li r24,0
	ctx.r24.s64 = 0;
loc_82481D88:
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x82481d9c
	if (cr6.eq) goto loc_82481D9C;
	// bl 0x8274c998
	ctx.lr = 0x82481D98;
	sub_8274C998(ctx, base);
	// stw r24,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r24.u32);
loc_82481D9C:
	// lwz r3,4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x82481db0
	if (cr6.eq) goto loc_82481DB0;
	// bl 0x8274c998
	ctx.lr = 0x82481DAC;
	sub_8274C998(ctx, base);
	// stw r24,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r24.u32);
loc_82481DB0:
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,92
	ctx.r31.s64 = ctx.r31.s64 + 92;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// bne cr6,0x82481d88
	if (!cr6.eq) goto loc_82481D88;
	// li r11,8
	ctx.r11.s64 = 8;
	// stb r11,0(r23)
	REX_STORE_U8(ctx.r23.u32 + 0, ctx.r11.u8);
	// b 0x82481874
	goto loc_82481874;
}

DEFINE_REX_FUNC(sub_824CA918) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x824CA920;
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
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x824ca950
	if (cr6.eq) goto loc_824CA950;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x824CA94C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// stw r31,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r31.u32);
loc_824CA950:
	// cmplwi cr6,r29,13
	cr6.Compare<u32>(ctx.r29.u32, 13, xer);
	// bgt cr6,0x824cad30
	if (cr6.gt) goto loc_824CAD30;
	// lis r12,-32179
	ctx.r12.s64 = -2108882944;
	// addi r12,r12,-22160
	ctx.r12.s64 = ctx.r12.s64 + -22160;
	// rlwinm r0,r29,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r29.u32) {
	case 0:
		goto loc_824CA9A8;
	case 1:
		goto loc_824CA9E8;
	case 2:
		goto loc_824CAA28;
	case 3:
		goto loc_824CAA68;
	case 4:
		goto loc_824CAAA8;
	case 5:
		goto loc_824CAAE8;
	case 6:
		goto loc_824CAB28;
	case 7:
		goto loc_824CAB68;
	case 8:
		goto loc_824CABA8;
	case 9:
		goto loc_824CABE8;
	case 10:
		goto loc_824CAC28;
	case 11:
		goto loc_824CAC68;
	case 12:
		goto loc_824CACA8;
	case 13:
		goto loc_824CACE8;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_824CA9A8:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r9,r11,-24648
	ctx.r9.s64 = ctx.r11.s64 + -24648;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r8,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r8.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CA9E8:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// addi r9,r11,-24624
	ctx.r9.s64 = ctx.r11.s64 + -24624;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r7,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r7.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CAA28:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r6,1
	ctx.r6.s64 = 1;
	// addi r9,r11,-24600
	ctx.r9.s64 = ctx.r11.s64 + -24600;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r6,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r6.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CAA68:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r5,1
	ctx.r5.s64 = 1;
	// addi r9,r11,-24576
	ctx.r9.s64 = ctx.r11.s64 + -24576;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r5,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r5.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CAAA8:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r9,r11,-24552
	ctx.r9.s64 = ctx.r11.s64 + -24552;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r4,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r4.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CAAE8:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r9,r11,-24528
	ctx.r9.s64 = ctx.r11.s64 + -24528;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r3,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r3.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CAB28:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r9,r11,-24504
	ctx.r9.s64 = ctx.r11.s64 + -24504;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r8,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r8.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CAB68:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// addi r9,r11,-24480
	ctx.r9.s64 = ctx.r11.s64 + -24480;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r7,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r7.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CABA8:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r6,1
	ctx.r6.s64 = 1;
	// addi r9,r11,-24456
	ctx.r9.s64 = ctx.r11.s64 + -24456;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r6,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r6.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CABE8:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r5,1
	ctx.r5.s64 = 1;
	// addi r9,r11,-24432
	ctx.r9.s64 = ctx.r11.s64 + -24432;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r5,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r5.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CAC28:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r9,r11,-24408
	ctx.r9.s64 = ctx.r11.s64 + -24408;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r4,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r4.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CAC68:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r9,r11,-24384
	ctx.r9.s64 = ctx.r11.s64 + -24384;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r3,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r3.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CACA8:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r9,r11,-24360
	ctx.r9.s64 = ctx.r11.s64 + -24360;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r8,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r8.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CACE8:
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824cad28
	if (cr6.eq) goto loc_824CAD28;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r31,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r31.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// addi r9,r11,-24336
	ctx.r9.s64 = ctx.r11.s64 + -24336;
	// li r11,-1
	ctx.r11.s64 = -1;
	// stb r7,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r7.u8);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_824CAD28:
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// stw r10,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r10.u32);
loc_824CAD30:
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824EA700) {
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
	// bl 0x824c9ee8
	ctx.lr = 0x824EA718;
	sub_824C9EE8(ctx, base);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r11,-7228
	ctx.r11.s64 = ctx.r11.s64 + -7228;
	// stw r10,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r10.u32);
	// stb r10,21(r11)
	REX_STORE_U8(ctx.r11.u32 + 21, ctx.r10.u8);
	// li r10,1
	ctx.r10.s64 = 1;
	// stb r10,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r10.u8);
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lfs f0,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,8(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 8, temp.u32);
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

DEFINE_REX_FUNC(sub_824EC510) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// addi r11,r11,-7228
	ctx.r11.s64 = ctx.r11.s64 + -7228;
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// beq cr6,0x824ec52c
	if (cr6.eq) goto loc_824EC52C;
	// li r11,0
	ctx.r11.s64 = 0;
loc_824EC52C:
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beqlr cr6
	if (cr6.eq) return;
	// b 0x824eb838
	REX_MUSTTAIL return sub_824EB838(ctx, base);
}

DEFINE_REX_FUNC(sub_824EF888) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r30,0
	ctx.r30.s64 = 0;
	// li r11,1
	ctx.r11.s64 = 1;
	// li r10,22
	ctx.r10.s64 = 22;
	// li r9,979
	ctx.r9.s64 = 979;
	// lis r8,-256
	ctx.r8.s64 = -16777216;
	// li r4,255
	ctx.r4.s64 = 255;
	// stw r30,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r30.u32);
	// li r3,979
	ctx.r3.s64 = 979;
	// stw r30,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
	// stw r30,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r30.u32);
	// stb r11,12(r31)
	REX_STORE_U8(ctx.r31.u32 + 12, ctx.r11.u8);
	// stw r10,572(r31)
	REX_STORE_U32(ctx.r31.u32 + 572, ctx.r10.u32);
	// stw r9,52(r31)
	REX_STORE_U32(ctx.r31.u32 + 52, ctx.r9.u32);
	// stw r8,568(r31)
	REX_STORE_U32(ctx.r31.u32 + 568, ctx.r8.u32);
	// bl 0x82388170
	ctx.lr = 0x824EF8DC;
	sub_82388170(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r3,r31,56
	ctx.r3.s64 = ctx.r31.s64 + 56;
	// bl 0x8278fb80
	ctx.lr = 0x824EF8EC;
	sub_8278FB80(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r7,30
	ctx.r7.s64 = 30;
	// stw r30,576(r31)
	REX_STORE_U32(ctx.r31.u32 + 576, ctx.r30.u32);
	// lfd f13,-14904(r11)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f12,-13792(r11)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r11.u32 + -13792);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f11,-13800(r11)
	ctx.f11.u64 = REX_LOAD_U64(ctx.r11.u32 + -13800);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// fsel f13,f11,f12,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = ctx.f11.f64 >= 0.0 ? ctx.f12.f64 : ctx.f13.f64;
	// stfs f13,44(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// stfs f13,40(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 40, temp.u32);
	// lfs f10,22916(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22916);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// stfs f10,16(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lfs f0,-1624(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -1624);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// stfs f0,20(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// stfs f0,28(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 28, temp.u32);
	// stfs f0,32(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 32, temp.u32);
	// lfs f9,24988(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24988);
	ctx.f9.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f9,24(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// lfs f8,-13808(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13808);
	ctx.f8.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stfs f8,48(r31)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// lfs f7,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,36(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// stw r30,580(r31)
	REX_STORE_U32(ctx.r31.u32 + 580, ctx.r30.u32);
	// stw r7,584(r31)
	REX_STORE_U32(ctx.r31.u32 + 584, ctx.r7.u32);
	// stb r30,588(r31)
	REX_STORE_U8(ctx.r31.u32 + 588, ctx.r30.u8);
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

DEFINE_REX_FUNC(sub_824FB0C0) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc8
	ctx.lr = 0x824FB0C8;
	__savegprlr_16(ctx, base);
	// stfd f30,-152(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -152, ctx.f30.u64);
	// stfd f31,-144(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -144, ctx.f31.u64);
	// stwu r1,-256(r1)
	ea = -256 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r17,r3
	ctx.r17.u64 = ctx.r3.u64;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// xori r23,r17,1
	ctx.r23.u64 = ctx.r17.u64 ^ 1;
	// addi r25,r11,15168
	ctx.r25.s64 = ctx.r11.s64 + 15168;
	// mulli r19,r17,156
	ctx.r19.s64 = static_cast<i64>(ctx.r17.u64 * static_cast<u64>(156));
	// mulli r18,r23,156
	ctx.r18.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(156));
	// li r16,0
	ctx.r16.s64 = 0;
	// add r31,r19,r25
	ctx.r31.u64 = ctx.r19.u64 + ctx.r25.u64;
	// add r26,r18,r25
	ctx.r26.u64 = ctx.r18.u64 + ctx.r25.u64;
	// lis r12,-32176
	ctx.r12.s64 = -2108686336;
	// addi r12,r12,-20208
	ctx.r12.s64 = ctx.r12.s64 + -20208;
	// rlwinm r0,r4,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r4.u32) {
	case 0:
		goto loc_824FB12C;
	case 1:
		goto loc_824FB3E4;
	case 2:
		goto loc_824FB4D4;
	case 3:
		goto loc_824FB5A8;
	case 4:
		goto loc_824FB630;
	case 5:
		goto loc_824FB6C8;
	case 6:
		goto loc_824FB7C0;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_824FB12C:
	// lis r20,-32003
	ctx.r20.s64 = -2097348608;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lis r21,-32003
	ctx.r21.s64 = -2097348608;
	// addi r22,r10,23748
	ctx.r22.s64 = ctx.r10.s64 + 23748;
	// lbz r11,-13977(r20)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r20.u32 + -13977);
	// lbz r4,-14105(r21)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r21.u32 + -14105);
	// lbzx r10,r11,r22
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r22.u32);
	// cmplwi cr6,r10,50
	cr6.Compare<u32>(ctx.r10.u32, 50, xer);
	// bgt cr6,0x824fb16c
	if (cr6.gt) goto loc_824FB16C;
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lis r9,-32061
	ctx.r9.s64 = -2101149696;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r24,r9,-22792
	ctx.r24.s64 = ctx.r9.s64 + -22792;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r10,r24
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r24.u32);
	// b 0x824fb17c
	goto loc_824FB17C;
loc_824FB16C:
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// rlwinm r9,r11,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r24,r10,-22792
	ctx.r24.s64 = ctx.r10.s64 + -22792;
	// lwzx r3,r9,r24
	ctx.r3.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r24.u32);
loc_824FB17C:
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,224(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 224);
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x824FB18C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lhz r10,50(r31)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r31.u32 + 50);
	// lwz r30,5304(r11)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + 5304);
	// lbz r11,1(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// lhz r6,4(r30)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// cmplwi cr6,r6,65535
	cr6.Compare<u32>(ctx.r6.u32, 65535, xer);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
loc_824FB1B4:
	// lbz r5,0(r30)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// cmplw cr6,r11,r5
	cr6.Compare<u32>(ctx.r11.u32, ctx.r5.u32, xer);
	// bne cr6,0x824fb1d0
	if (!cr6.eq) goto loc_824FB1D0;
	// lhz r4,2(r30)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// clrlwi r3,r10,16
	ctx.r3.u64 = ctx.r10.u32 & 0xFFFF;
	// cmplw cr6,r3,r4
	cr6.Compare<u32>(ctx.r3.u32, ctx.r4.u32, xer);
	// beq cr6,0x824fb1f4
	if (cr6.eq) goto loc_824FB1F4;
loc_824FB1D0:
	// addi r30,r30,24
	ctx.r30.s64 = ctx.r30.s64 + 24;
	// lhz r9,4(r30)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// cmplwi cr6,r9,65535
	cr6.Compare<u32>(ctx.r9.u32, 65535, xer);
	// bne cr6,0x824fb1b4
	if (!cr6.eq) goto loc_824FB1B4;
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f30,-152(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
loc_824FB1F4:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lbz r8,16(r30)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r30.u32 + 16);
	// addi r27,r11,16384
	ctx.r27.s64 = ctx.r11.s64 + 16384;
	// cmplwi cr6,r8,1
	cr6.Compare<u32>(ctx.r8.u32, 1, xer);
	// bne cr6,0x824fb218
	if (!cr6.eq) goto loc_824FB218;
	// addis r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 65536;
	// addi r27,r27,-32768
	ctx.r27.s64 = ctx.r27.s64 + -32768;
loc_824FB218:
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lfs f2,12(r26)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 12);
	ctx.f2.f64 = f64(temp.f32);
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// lfs f1,4(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// addi r3,r11,25984
	ctx.r3.s64 = ctx.r11.s64 + 25984;
	// mr r7,r27
	ctx.r7.u64 = ctx.r27.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x82559a50
	ctx.lr = 0x824FB238;
	sub_82559A50(ctx, base);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// li r28,1
	ctx.r28.s64 = 1;
	// cmpwi cr6,r3,33
	cr6.Compare<i32>(ctx.r3.s32, 33, xer);
	// addi r29,r11,6424
	ctx.r29.s64 = ctx.r11.s64 + 6424;
	// beq cr6,0x824fb25c
	if (cr6.eq) goto loc_824FB25C;
	// cmpwi cr6,r3,22
	cr6.Compare<i32>(ctx.r3.s32, 22, xer);
	// beq cr6,0x824fb25c
	if (cr6.eq) goto loc_824FB25C;
	// cmpwi cr6,r3,38
	cr6.Compare<i32>(ctx.r3.s32, 38, xer);
	// bne cr6,0x824fb280
	if (!cr6.eq) goto loc_824FB280;
loc_824FB25C:
	// lfs f0,12(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,80(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x824fb280
	if (!cr6.gt) goto loc_824FB280;
	// cmpwi cr6,r3,33
	cr6.Compare<i32>(ctx.r3.s32, 33, xer);
	// beq cr6,0x824fb334
	if (cr6.eq) goto loc_824FB334;
	// cmpwi cr6,r3,22
	cr6.Compare<i32>(ctx.r3.s32, 22, xer);
	// beq cr6,0x824fb334
	if (cr6.eq) goto loc_824FB334;
	// b 0x824fb328
	goto loc_824FB328;
loc_824FB280:
	// extsw r5,r27
	ctx.r5.s64 = ctx.r27.s32;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// std r5,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r5.u64);
	// lfs f30,-14124(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14124);
	ctx.f30.f64 = f64(temp.f32);
	// lfd f12,88(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f11,f12
	ctx.f11.f64 = f64(ctx.f12.s64);
	// frsp f31,f11
	ctx.f31.f64 = f64(f32(ctx.f11.f64));
	// fmuls f1,f31,f30
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f30.f64));
	// bl 0x82a00130
	ctx.lr = 0x824FB2A4;
	sub_82A00130(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lfs f10,4(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 4);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f8,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f8.f64 = f64(temp.f32);
	// fmuls f1,f31,f30
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f30.f64));
	// frsp f9,f0
	ctx.f9.f64 = f64(f32(ctx.f0.f64));
	// fmadds f31,f9,f8,f10
	ctx.f31.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f8.f64, ctx.f10.f64)));
	// bl 0x82a00208
	ctx.lr = 0x824FB2C0;
	sub_82A00208(ctx, base);
	// frsp f5,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f5.f64 = f64(f32(ctx.f1.f64));
	// lbz r4,1(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// lfs f7,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f6,12(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 12);
	ctx.f6.f64 = f64(temp.f32);
	// cmplwi cr6,r4,9
	cr6.Compare<u32>(ctx.r4.u32, 9, xer);
	// fmadds f2,f5,f7,f6
	ctx.f2.f64 = f64(f32(std::fma(ctx.f5.f64, ctx.f7.f64, ctx.f6.f64)));
	// beq cr6,0x824fb338
	if (cr6.eq) goto loc_824FB338;
	// lbz r11,-13977(r20)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r20.u32 + -13977);
	// lbz r4,-14105(r21)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r21.u32 + -14105);
	// lbzx r10,r11,r22
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r22.u32);
	// cmplwi cr6,r10,50
	cr6.Compare<u32>(ctx.r10.u32, 50, xer);
	// bgt cr6,0x824fb304
	if (cr6.gt) goto loc_824FB304;
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r11,r24
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r24.u32);
	// b 0x824fb30c
	goto loc_824FB30C;
loc_824FB304:
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r10,r24
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r24.u32);
loc_824FB30C:
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// lwz r8,212(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 212);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x824FB320;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x824fb338
	if (cr6.eq) goto loc_824FB338;
loc_824FB328:
	// addi r6,r29,215
	ctx.r6.s64 = ctx.r29.s64 + 215;
	// mulli r7,r23,592
	ctx.r7.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(592));
	// stbx r28,r7,r6
	REX_STORE_U8(ctx.r7.u32 + ctx.r6.u32, ctx.r28.u8);
loc_824FB334:
	// mr r16,r28
	ctx.r16.u64 = ctx.r28.u64;
loc_824FB338:
	// clrlwi r5,r16,24
	ctx.r5.u64 = ctx.r16.u32 & 0xFF;
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// lhz r10,4(r30)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// addi r4,r25,152
	ctx.r4.s64 = ctx.r25.s64 + 152;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r3,r25,152
	ctx.r3.s64 = ctx.r25.s64 + 152;
	// addi r11,r11,-10128
	ctx.r11.s64 = ctx.r11.s64 + -10128;
	// addi r6,r29,212
	ctx.r6.s64 = ctx.r29.s64 + 212;
	// sth r10,50(r31)
	REX_STORE_U16(ctx.r31.u32 + 50, ctx.r10.u16);
	// mulli r7,r17,592
	ctx.r7.s64 = static_cast<i64>(ctx.r17.u64 * static_cast<u64>(592));
	// lhz r10,4(r30)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// addi r9,r10,1
	ctx.r9.s64 = ctx.r10.s64 + 1;
	// mulli r5,r23,592
	ctx.r5.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(592));
	// sth r9,50(r26)
	REX_STORE_U16(ctx.r26.u32 + 50, ctx.r9.u16);
	// lbzx r4,r19,r4
	ctx.r4.u64 = REX_LOAD_U8(ctx.r19.u32 + ctx.r4.u32);
	// lhz r10,50(r31)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r31.u32 + 50);
	// rotlwi r8,r10,2
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r10.u32, 2);
	// mulli r9,r4,132
	ctx.r9.s64 = static_cast<i64>(ctx.r4.u64 * static_cast<u64>(132));
	// lwzx r9,r9,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	// add r8,r10,r8
	ctx.r8.u64 = ctx.r10.u64 + ctx.r8.u64;
	// addi r29,r29,212
	ctx.r29.s64 = ctx.r29.s64 + 212;
	// rlwinm r10,r8,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 1) & 0xFFFFFFFE;
	// add r4,r9,r10
	ctx.r4.u64 = ctx.r9.u64 + ctx.r10.u64;
	// lbz r10,4(r4)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r4.u32 + 4);
	// stb r10,55(r31)
	REX_STORE_U8(ctx.r31.u32 + 55, ctx.r10.u8);
	// lbzx r9,r18,r3
	ctx.r9.u64 = REX_LOAD_U8(ctx.r18.u32 + ctx.r3.u32);
	// lhz r10,50(r26)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r26.u32 + 50);
	// mulli r8,r9,132
	ctx.r8.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(132));
	// lwzx r11,r8,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r11.u32);
	// rotlwi r9,r10,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r10.u32, 2);
	// add r4,r10,r9
	ctx.r4.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r10,r4,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 1) & 0xFFFFFFFE;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lbz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + 4);
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// stbx r28,r7,r6
	REX_STORE_U8(ctx.r7.u32 + ctx.r6.u32, ctx.r28.u8);
	// stbx r28,r5,r29
	REX_STORE_U8(ctx.r5.u32 + ctx.r29.u32, ctx.r28.u8);
	// stb r11,55(r26)
	REX_STORE_U8(ctx.r26.u32 + 55, ctx.r11.u8);
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f30,-152(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
loc_824FB3E4:
	// lbz r11,55(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 55);
	// cmplwi cr6,r11,4
	cr6.Compare<u32>(ctx.r11.u32, 4, xer);
	// beq cr6,0x824fb478
	if (cr6.eq) goto loc_824FB478;
	// cmplwi cr6,r11,6
	cr6.Compare<u32>(ctx.r11.u32, 6, xer);
	// beq cr6,0x824fb478
	if (cr6.eq) goto loc_824FB478;
	// cmplwi cr6,r11,10
	cr6.Compare<u32>(ctx.r11.u32, 10, xer);
	// beq cr6,0x824fb408
	if (cr6.eq) goto loc_824FB408;
	// cmplwi cr6,r11,11
	cr6.Compare<u32>(ctx.r11.u32, 11, xer);
	// bne cr6,0x824fb594
	if (!cr6.eq) goto loc_824FB594;
loc_824FB408:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lhz r8,50(r31)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r31.u32 + 50);
	// mulli r10,r23,156
	ctx.r10.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(156));
	// lwz r11,5304(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 5304);
	// addi r9,r25,1
	ctx.r9.s64 = ctx.r25.s64 + 1;
	// addis r7,r8,1
	ctx.r7.s64 = ctx.r8.s64 + 65536;
	// addi r7,r7,-1
	ctx.r7.s64 = ctx.r7.s64 + -1;
	// lbzx r9,r10,r9
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r9.u32);
	// clrlwi r8,r7,16
	ctx.r8.u64 = ctx.r7.u32 & 0xFFFF;
	// lhz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r10,65535
	cr6.Compare<u32>(ctx.r10.u32, 65535, xer);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// clrlwi r9,r9,24
	ctx.r9.u64 = ctx.r9.u32 & 0xFF;
loc_824FB43C:
	// lbz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplw cr6,r9,r6
	cr6.Compare<u32>(ctx.r9.u32, ctx.r6.u32, xer);
	// bne cr6,0x824fb454
	if (!cr6.eq) goto loc_824FB454;
	// clrlwi r5,r8,16
	ctx.r5.u64 = ctx.r8.u32 & 0xFFFF;
	// cmplw cr6,r5,r10
	cr6.Compare<u32>(ctx.r5.u32, ctx.r10.u32, xer);
	// beq cr6,0x824fb590
	if (cr6.eq) goto loc_824FB590;
loc_824FB454:
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// lhz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r10,65535
	cr6.Compare<u32>(ctx.r10.u32, 65535, xer);
	// bne cr6,0x824fb43c
	if (!cr6.eq) goto loc_824FB43C;
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f30,-152(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
loc_824FB478:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r9,1(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// lhz r8,50(r31)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r31.u32 + 50);
	// lwz r11,5304(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 5304);
	// lhz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r10,65535
	cr6.Compare<u32>(ctx.r10.u32, 65535, xer);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// clrlwi r9,r9,24
	ctx.r9.u64 = ctx.r9.u32 & 0xFF;
loc_824FB498:
	// lbz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplw cr6,r9,r4
	cr6.Compare<u32>(ctx.r9.u32, ctx.r4.u32, xer);
	// bne cr6,0x824fb4b0
	if (!cr6.eq) goto loc_824FB4B0;
	// clrlwi r3,r8,16
	ctx.r3.u64 = ctx.r8.u32 & 0xFFFF;
	// cmplw cr6,r3,r10
	cr6.Compare<u32>(ctx.r3.u32, ctx.r10.u32, xer);
	// beq cr6,0x824fb590
	if (cr6.eq) goto loc_824FB590;
loc_824FB4B0:
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// lhz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r10,65535
	cr6.Compare<u32>(ctx.r10.u32, 65535, xer);
	// bne cr6,0x824fb498
	if (!cr6.eq) goto loc_824FB498;
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f30,-152(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
loc_824FB4D4:
	// lbz r11,55(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 55);
	// cmplwi cr6,r11,4
	cr6.Compare<u32>(ctx.r11.u32, 4, xer);
	// beq cr6,0x824fb4e8
	if (cr6.eq) goto loc_824FB4E8;
	// cmplwi cr6,r11,6
	cr6.Compare<u32>(ctx.r11.u32, 6, xer);
	// bne cr6,0x824fb594
	if (!cr6.eq) goto loc_824FB594;
loc_824FB4E8:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r9,1(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// lhz r8,50(r31)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r31.u32 + 50);
	// lwz r11,5304(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 5304);
	// lhz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r10,65535
	cr6.Compare<u32>(ctx.r10.u32, 65535, xer);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// clrlwi r9,r9,24
	ctx.r9.u64 = ctx.r9.u32 & 0xFF;
loc_824FB508:
	// lbz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplw cr6,r9,r7
	cr6.Compare<u32>(ctx.r9.u32, ctx.r7.u32, xer);
	// bne cr6,0x824fb520
	if (!cr6.eq) goto loc_824FB520;
	// clrlwi r6,r8,16
	ctx.r6.u64 = ctx.r8.u32 & 0xFFFF;
	// cmplw cr6,r6,r10
	cr6.Compare<u32>(ctx.r6.u32, ctx.r10.u32, xer);
	// beq cr6,0x824fb544
	if (cr6.eq) goto loc_824FB544;
loc_824FB520:
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// lhz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r10,65535
	cr6.Compare<u32>(ctx.r10.u32, 65535, xer);
	// bne cr6,0x824fb508
	if (!cr6.eq) goto loc_824FB508;
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f30,-152(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
loc_824FB544:
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// lfs f4,20(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20);
	ctx.f4.f64 = f64(temp.f32);
	// lfs f0,-11580(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f4,f0
	cr6.Compare(ctx.f4.f64, ctx.f0.f64);
	// beq cr6,0x824fb580
	if (cr6.eq) goto loc_824FB580;
	// fmr f3,f4
	ctx.f3.f64 = ctx.f4.f64;
	// lfs f2,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f2.f64 = f64(temp.f32);
	// fadds f1,f3,f2
	ctx.f1.f64 = f64(f32(ctx.f3.f64 + ctx.f2.f64));
	// stfs f1,8(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// lfs f0,20(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,8(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 8);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f12,f0,f13
	ctx.f12.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f12,8(r26)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r26.u32 + 8, temp.u32);
loc_824FB580:
	// lhz r5,6(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// mr r3,r17
	ctx.r3.u64 = ctx.r17.u64;
	// sth r5,52(r31)
	REX_STORE_U16(ctx.r31.u32 + 52, ctx.r5.u16);
	// bl 0x82518cf0
	ctx.lr = 0x824FB590;
	sub_82518CF0(ctx, base);
loc_824FB590:
	// li r16,1
	ctx.r16.s64 = 1;
loc_824FB594:
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f30,-152(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
loc_824FB5A8:
	// lbz r11,55(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 55);
	// cmplwi cr6,r11,10
	cr6.Compare<u32>(ctx.r11.u32, 10, xer);
	// beq cr6,0x824fb5bc
	if (cr6.eq) goto loc_824FB5BC;
	// cmplwi cr6,r11,11
	cr6.Compare<u32>(ctx.r11.u32, 11, xer);
	// bne cr6,0x824fb594
	if (!cr6.eq) goto loc_824FB594;
loc_824FB5BC:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lhz r9,50(r31)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r31.u32 + 50);
	// mulli r4,r23,156
	ctx.r4.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(156));
	// lwz r11,5304(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 5304);
	// addis r7,r9,1
	ctx.r7.s64 = ctx.r9.s64 + 65536;
	// addi r3,r25,1
	ctx.r3.s64 = ctx.r25.s64 + 1;
	// lhz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// addi r7,r7,-1
	ctx.r7.s64 = ctx.r7.s64 + -1;
	// cmplwi cr6,r8,65535
	cr6.Compare<u32>(ctx.r8.u32, 65535, xer);
	// clrlwi r9,r7,16
	ctx.r9.u64 = ctx.r7.u32 & 0xFFFF;
	// lbzx r10,r4,r3
	ctx.r10.u64 = REX_LOAD_U8(ctx.r4.u32 + ctx.r3.u32);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
loc_824FB5F0:
	// lbz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplw cr6,r10,r6
	cr6.Compare<u32>(ctx.r10.u32, ctx.r6.u32, xer);
	// bne cr6,0x824fb60c
	if (!cr6.eq) goto loc_824FB60C;
	// lhz r5,6(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// clrlwi r4,r9,16
	ctx.r4.u64 = ctx.r9.u32 & 0xFFFF;
	// cmplw cr6,r4,r5
	cr6.Compare<u32>(ctx.r4.u32, ctx.r5.u32, xer);
	// beq cr6,0x824fb590
	if (cr6.eq) goto loc_824FB590;
loc_824FB60C:
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// lhz r3,4(r11)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r3,65535
	cr6.Compare<u32>(ctx.r3.u32, 65535, xer);
	// bne cr6,0x824fb5f0
	if (!cr6.eq) goto loc_824FB5F0;
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f30,-152(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
loc_824FB630:
	// lbz r11,55(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 55);
	// cmplwi cr6,r11,4
	cr6.Compare<u32>(ctx.r11.u32, 4, xer);
	// beq cr6,0x824fb644
	if (cr6.eq) goto loc_824FB644;
	// cmplwi cr6,r11,6
	cr6.Compare<u32>(ctx.r11.u32, 6, xer);
	// bne cr6,0x824fb594
	if (!cr6.eq) goto loc_824FB594;
loc_824FB644:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r10,1(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// lhz r9,50(r31)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r31.u32 + 50);
	// lwz r11,5304(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 5304);
	// lhz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r8,65535
	cr6.Compare<u32>(ctx.r8.u32, 65535, xer);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
loc_824FB664:
	// lbz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplw cr6,r10,r7
	cr6.Compare<u32>(ctx.r10.u32, ctx.r7.u32, xer);
	// bne cr6,0x824fb680
	if (!cr6.eq) goto loc_824FB680;
	// lhz r6,6(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// clrlwi r5,r9,16
	ctx.r5.u64 = ctx.r9.u32 & 0xFFFF;
	// cmplw cr6,r5,r6
	cr6.Compare<u32>(ctx.r5.u32, ctx.r6.u32, xer);
	// beq cr6,0x824fb6a4
	if (cr6.eq) goto loc_824FB6A4;
loc_824FB680:
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// lhz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r4,65535
	cr6.Compare<u32>(ctx.r4.u32, 65535, xer);
	// bne cr6,0x824fb664
	if (!cr6.eq) goto loc_824FB664;
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f30,-152(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
loc_824FB6A4:
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// lhz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + 8);
	// mr r3,r17
	ctx.r3.u64 = ctx.r17.u64;
	// sth r11,52(r31)
	REX_STORE_U16(ctx.r31.u32 + 52, ctx.r11.u16);
	// bl 0x82518cf0
	ctx.lr = 0x824FB6BC;
	sub_82518CF0(ctx, base);
	// mr r3,r17
	ctx.r3.u64 = ctx.r17.u64;
	// bl 0x8250b588
	ctx.lr = 0x824FB6C4;
	sub_8250B588(ctx, base);
	// b 0x824fb590
	goto loc_824FB590;
loc_824FB6C8:
	// lbz r11,55(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 55);
	// cmplwi cr6,r11,4
	cr6.Compare<u32>(ctx.r11.u32, 4, xer);
	// beq cr6,0x824fb760
	if (cr6.eq) goto loc_824FB760;
	// cmplwi cr6,r11,6
	cr6.Compare<u32>(ctx.r11.u32, 6, xer);
	// beq cr6,0x824fb760
	if (cr6.eq) goto loc_824FB760;
	// cmplwi cr6,r11,10
	cr6.Compare<u32>(ctx.r11.u32, 10, xer);
	// beq cr6,0x824fb6ec
	if (cr6.eq) goto loc_824FB6EC;
	// cmplwi cr6,r11,11
	cr6.Compare<u32>(ctx.r11.u32, 11, xer);
	// bne cr6,0x824fb594
	if (!cr6.eq) goto loc_824FB594;
loc_824FB6EC:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lhz r8,50(r31)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r31.u32 + 50);
	// addi r9,r25,1
	ctx.r9.s64 = ctx.r25.s64 + 1;
	// mulli r10,r23,156
	ctx.r10.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(156));
	// lwz r11,5304(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 5304);
	// lbzx r10,r10,r9
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r9.u32);
	// addis r6,r8,1
	ctx.r6.s64 = ctx.r8.s64 + 65536;
	// lhz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// addi r6,r6,-1
	ctx.r6.s64 = ctx.r6.s64 + -1;
	// cmplwi cr6,r7,65535
	cr6.Compare<u32>(ctx.r7.u32, 65535, xer);
	// clrlwi r9,r6,16
	ctx.r9.u64 = ctx.r6.u32 & 0xFFFF;
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
loc_824FB720:
	// lbz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplw cr6,r10,r5
	cr6.Compare<u32>(ctx.r10.u32, ctx.r5.u32, xer);
	// bne cr6,0x824fb73c
	if (!cr6.eq) goto loc_824FB73C;
	// lhz r4,6(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// clrlwi r3,r9,16
	ctx.r3.u64 = ctx.r9.u32 & 0xFFFF;
	// cmplw cr6,r3,r4
	cr6.Compare<u32>(ctx.r3.u32, ctx.r4.u32, xer);
	// beq cr6,0x824fb590
	if (cr6.eq) goto loc_824FB590;
loc_824FB73C:
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// lhz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r8,65535
	cr6.Compare<u32>(ctx.r8.u32, 65535, xer);
	// bne cr6,0x824fb720
	if (!cr6.eq) goto loc_824FB720;
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f30,-152(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
loc_824FB760:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r10,1(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// lhz r9,50(r31)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r31.u32 + 50);
	// lwz r11,5304(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 5304);
	// lhz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r7,65535
	cr6.Compare<u32>(ctx.r7.u32, 65535, xer);
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
loc_824FB780:
	// lbz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplw cr6,r10,r6
	cr6.Compare<u32>(ctx.r10.u32, ctx.r6.u32, xer);
	// bne cr6,0x824fb79c
	if (!cr6.eq) goto loc_824FB79C;
	// lhz r5,6(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// clrlwi r4,r9,16
	ctx.r4.u64 = ctx.r9.u32 & 0xFFFF;
	// cmplw cr6,r4,r5
	cr6.Compare<u32>(ctx.r4.u32, ctx.r5.u32, xer);
	// beq cr6,0x824fb590
	if (cr6.eq) goto loc_824FB590;
loc_824FB79C:
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// lhz r3,4(r11)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r3,65535
	cr6.Compare<u32>(ctx.r3.u32, 65535, xer);
	// bne cr6,0x824fb780
	if (!cr6.eq) goto loc_824FB780;
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f30,-152(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
loc_824FB7C0:
	// lbz r11,55(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 55);
	// cmplwi cr6,r11,10
	cr6.Compare<u32>(ctx.r11.u32, 10, xer);
	// beq cr6,0x824fb7d4
	if (cr6.eq) goto loc_824FB7D4;
	// cmplwi cr6,r11,11
	cr6.Compare<u32>(ctx.r11.u32, 11, xer);
	// bne cr6,0x824fb594
	if (!cr6.eq) goto loc_824FB594;
loc_824FB7D4:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lhz r8,50(r31)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r31.u32 + 50);
	// addi r9,r25,1
	ctx.r9.s64 = ctx.r25.s64 + 1;
	// mulli r10,r23,156
	ctx.r10.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(156));
	// lwz r11,5304(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 5304);
	// lbzx r10,r10,r9
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r9.u32);
	// addis r6,r8,1
	ctx.r6.s64 = ctx.r8.s64 + 65536;
	// lhz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// addi r6,r6,-1
	ctx.r6.s64 = ctx.r6.s64 + -1;
	// cmplwi cr6,r7,65535
	cr6.Compare<u32>(ctx.r7.u32, 65535, xer);
	// clrlwi r9,r6,16
	ctx.r9.u64 = ctx.r6.u32 & 0xFFFF;
	// beq cr6,0x824fb594
	if (cr6.eq) goto loc_824FB594;
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
loc_824FB808:
	// lbz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplw cr6,r10,r5
	cr6.Compare<u32>(ctx.r10.u32, ctx.r5.u32, xer);
	// bne cr6,0x824fb824
	if (!cr6.eq) goto loc_824FB824;
	// lhz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 8);
	// clrlwi r3,r9,16
	ctx.r3.u64 = ctx.r9.u32 & 0xFFFF;
	// cmplw cr6,r3,r4
	cr6.Compare<u32>(ctx.r3.u32, ctx.r4.u32, xer);
	// beq cr6,0x824fb590
	if (cr6.eq) goto loc_824FB590;
loc_824FB824:
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// lhz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// cmplwi cr6,r8,65535
	cr6.Compare<u32>(ctx.r8.u32, 65535, xer);
	// bne cr6,0x824fb808
	if (!cr6.eq) goto loc_824FB808;
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f30,-152(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82a02e18
	__restgprlr_16(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82542EE0) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82542EE8;
	__savegprlr_27(ctx, base);
	// stwu r1,-1152(r1)
	ea = -1152 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// lwz r11,31432(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 31432);
	// lwz r30,96(r11)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// addi r27,r30,16
	ctx.r27.s64 = ctx.r30.s64 + 16;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x82b5e25c
	ctx.lr = 0x82542F0C;
	__imp__RtlEnterCriticalSection(ctx, base);
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// mr r9,r31
	ctx.r9.u64 = ctx.r31.u64;
	// li r10,256
	ctx.r10.s64 = 256;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_82542F20:
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x82542f20
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82542F20;
	// li r7,5
	ctx.r7.s64 = 5;
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8277b660
	ctx.lr = 0x82542F44;
	sub_8277B660(ctx, base);
	// mr r8,r31
	ctx.r8.u64 = ctx.r31.u64;
	// addi r11,r1,84
	ctx.r11.s64 = ctx.r1.s64 + 84;
loc_82542F4C:
	// lwz r9,-4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + -4);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x82542f9c
	if (cr6.eq) goto loc_82542F9C;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r31,504(r9)
	REX_STORE_U32(ctx.r9.u32 + 504, ctx.r31.u32);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x82542f9c
	if (cr6.eq) goto loc_82542F9C;
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r31,504(r10)
	REX_STORE_U32(ctx.r10.u32 + 504, ctx.r31.u32);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x82542f9c
	if (cr6.eq) goto loc_82542F9C;
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r31,504(r9)
	REX_STORE_U32(ctx.r9.u32 + 504, ctx.r31.u32);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x82542f9c
	if (cr6.eq) goto loc_82542F9C;
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// stw r31,504(r10)
	REX_STORE_U32(ctx.r10.u32 + 504, ctx.r31.u32);
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// cmpwi cr6,r8,256
	cr6.Compare<i32>(ctx.r8.s32, 256, xer);
	// blt cr6,0x82542f4c
	if (cr6.lt) goto loc_82542F4C;
loc_82542F9C:
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x82b5e26c
	ctx.lr = 0x82542FA4;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// addi r1,r1,1152
	ctx.r1.s64 = ctx.r1.s64 + 1152;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82548EA0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lfs f1,328(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 328);
	ctx.f1.f64 = f64(temp.f32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82549918) {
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
	// bl 0x8276b6a8
	ctx.lr = 0x82549930;
	sub_8276B6A8(ctx, base);
	// lwz r11,288(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// lfs f0,100(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 100);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,96(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 96);
	ctx.f13.f64 = f64(temp.f32);
	// fmadds f1,f0,f1,f13
	ctx.f1.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f1.f64, ctx.f13.f64)));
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

DEFINE_REX_FUNC(sub_8254DEE8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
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
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r31,r11,26592
	ctx.r31.s64 = ctx.r11.s64 + 26592;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8254DF20;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r31,24(r30)
	REX_STORE_U32(ctx.r30.u32 + 24, ctx.r31.u32);
	// sth r10,28(r30)
	REX_STORE_U16(ctx.r30.u32 + 28, ctx.r10.u16);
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

DEFINE_REX_FUNC(sub_82550848) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// li r11,0
	ctx.r11.s64 = 0;
	// lfs f0,-11580(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,80(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 80, temp.u32);
	// stw r11,28(r3)
	REX_STORE_U32(ctx.r3.u32 + 28, ctx.r11.u32);
	// stfs f0,48(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 48, temp.u32);
	// stw r11,32(r3)
	REX_STORE_U32(ctx.r3.u32 + 32, ctx.r11.u32);
	// stfs f0,56(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 56, temp.u32);
	// stw r11,88(r3)
	REX_STORE_U32(ctx.r3.u32 + 88, ctx.r11.u32);
	// stfs f0,64(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 64, temp.u32);
	// stw r11,92(r3)
	REX_STORE_U32(ctx.r3.u32 + 92, ctx.r11.u32);
	// stfs f0,72(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 72, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_825573D8) {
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
	// lwz r3,28(r4)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r4.u32 + 28);
	// li r31,0
	ctx.r31.s64 = 0;
	// lbz r11,11(r3)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + 11);
	// cmpwi cr6,r11,15
	cr6.Compare<i32>(ctx.r11.s32, 15, xer);
	// blt cr6,0x82557464
	if (cr6.lt) goto loc_82557464;
	// cmpwi cr6,r11,254
	cr6.Compare<i32>(ctx.r11.s32, 254, xer);
	// beq cr6,0x82557464
	if (cr6.eq) goto loc_82557464;
	// lwz r11,24(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 24);
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// bgt cr6,0x82557464
	if (cr6.gt) goto loc_82557464;
	// lis r12,-32171
	ctx.r12.s64 = -2108358656;
	// addi r12,r12,29736
	ctx.r12.s64 = ctx.r12.s64 + 29736;
	// rlwinm r0,r11,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r11.u32) {
	case 0:
		goto loc_82557460;
	case 1:
		goto loc_82557438;
	case 2:
		goto loc_82557444;
	case 3:
		goto loc_82557454;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_82557438:
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82557650
	ctx.lr = 0x82557440;
	sub_82557650(ctx, base);
	// b 0x82557458
	goto loc_82557458;
loc_82557444:
	// lbz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + 8);
	// rlwinm r10,r11,0,0,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFF80;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// bne cr6,0x82557460
	if (!cr6.eq) goto loc_82557460;
loc_82557454:
	// bl 0x82557790
	ctx.lr = 0x82557458;
	sub_82557790(ctx, base);
loc_82557458:
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x82557464
	if (cr6.eq) goto loc_82557464;
loc_82557460:
	// li r31,1
	ctx.r31.s64 = 1;
loc_82557464:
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

DEFINE_REX_FUNC(sub_8255CA70) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f12,384(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 384);
	ctx.f12.f64 = f64(temp.f32);
	// addi r10,r1,-20
	ctx.r10.s64 = ctx.r1.s64 + -20;
	// addi r9,r1,-24
	ctx.r9.s64 = ctx.r1.s64 + -24;
	// addi r8,r1,-32
	ctx.r8.s64 = ctx.r1.s64 + -32;
	// addi r7,r1,-28
	ctx.r7.s64 = ctx.r1.s64 + -28;
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// addi r6,r3,336
	ctx.r6.s64 = ctx.r3.s64 + 336;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lfs f13,4456(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4456);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f11,f12,f13
	ctx.f11.f64 = f64(f32(ctx.f12.f64 * ctx.f13.f64));
	// stfs f11,-24(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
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
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82563EA8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82563EB0;
	__savegprlr_29(ctx, base);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// lwz r11,112(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 112);
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmplw cr6,r30,r10
	cr6.Compare<u32>(ctx.r30.u32, ctx.r10.u32, xer);
	// bge cr6,0x82563f6c
	if (!cr6.lt) goto loc_82563F6C;
	// addi r9,r31,48
	ctx.r9.s64 = ctx.r31.s64 + 48;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// lvx128 v1,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x823dd7d0
	ctx.lr = 0x82563EE0;
	sub_823DD7D0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82563EF0:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82563ef0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82563EF0;
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// lwz r7,116(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 116);
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// addi r5,r1,112
	ctx.r5.s64 = ctx.r1.s64 + 112;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// addi r4,r31,32
	ctx.r4.s64 = ctx.r31.s64 + 32;
	// lvx128 v8,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// rlwinm r11,r30,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 1) & 0xFFFFFFFE;
	// lvx128 v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// add r10,r30,r11
	ctx.r10.u64 = ctx.r30.u64 + ctx.r11.u64;
	// lvx128 v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// rlwinm r9,r10,5,0,26
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 5) & 0xFFFFFFE0;
	// lvx128 v7,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r7,r9
	ea = (ctx.r7.u32 + ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmaddfp v13,v10,v13,v11
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v11.f32)));
	// vmaddfp v13,v12,v9,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v0,v0,v8,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vaddfp v6,v0,v7
	simde_mm_store_ps(ctx.v6.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32)));
	// stvx v6,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_82563F6C:
	// vspltisw v5,0
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_set1_epi32(int(0x0)));
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stvx v5,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82570930) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// addi r11,r11,-17812
	ctx.r11.s64 = ctx.r11.s64 + -17812;
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// stw r3,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r3.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82578660) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dcc
	ctx.lr = 0x82578668;
	__savegprlr_17(ctx, base);
	// stfd f31,-136(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -136, ctx.f31.u64);
	// stwu r1,-640(r1)
	ea = -640 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r19,r3
	ctx.r19.u64 = ctx.r3.u64;
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// mr r20,r6
	ctx.r20.u64 = ctx.r6.u64;
	// addi r11,r11,-17812
	ctx.r11.s64 = ctx.r11.s64 + -17812;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// lwz r9,40(r19)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r19.u32 + 40);
	// mr r18,r4
	ctx.r18.u64 = ctx.r4.u64;
	// mr r17,r5
	ctx.r17.u64 = ctx.r5.u64;
	// rlwinm r6,r9,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// stwx r10,r6,r11
	REX_STORE_U32(ctx.r6.u32 + ctx.r11.u32, ctx.r10.u32);
	// lwz r11,0(r19)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r19.u32 + 0);
	// lwz r10,52(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 52);
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x82578de8
	if (cr6.eq) goto loc_82578DE8;
	// cmpwi cr6,r8,0
	cr6.Compare<i32>(ctx.r8.s32, 0, xer);
	// li r22,0
	ctx.r22.s64 = 0;
	// bne cr6,0x825789a0
	if (!cr6.eq) goto loc_825789A0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82579288
	if (cr6.eq) goto loc_82579288;
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// li r23,0
	ctx.r23.s64 = 0;
	// addi r24,r11,-25284
	ctx.r24.s64 = ctx.r11.s64 + -25284;
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// mr r27,r7
	ctx.r27.u64 = ctx.r7.u64;
	// addi r25,r10,8
	ctx.r25.s64 = ctx.r10.s64 + 8;
	// lfs f31,29316(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29316);
	ctx.f31.f64 = f64(temp.f32);
loc_825786DC:
	// lwz r5,8(r19)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r19.u32 + 8);
	// lwzx r4,r23,r5
	ctx.r4.u64 = REX_LOAD_U32(ctx.r23.u32 + ctx.r5.u32);
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// beq cr6,0x82578974
	if (cr6.eq) goto loc_82578974;
	// lwz r3,-8(r25)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r25.u32 + -8);
	// li r31,0
	ctx.r31.s64 = 0;
	// lwz r26,-4(r25)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r25.u32 + -4);
	// lwz r28,0(r25)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// lwz r30,20(r20)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// bne cr6,0x82578778
	if (!cr6.eq) goto loc_82578778;
	// lwz r11,40(r19)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r19.u32 + 40);
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r29,r10,r24
	ctx.r29.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r24.u32);
	// ble cr6,0x82578768
	if (!cr6.gt) goto loc_82578768;
loc_8257871C:
	// cmpwi cr6,r31,-1
	cr6.Compare<i32>(ctx.r31.s32, -1, xer);
	// beq cr6,0x82578740
	if (cr6.eq) goto loc_82578740;
	// lwz r9,20(r20)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// cmplw cr6,r31,r9
	cr6.Compare<u32>(ctx.r31.u32, ctx.r9.u32, xer);
	// bge cr6,0x82578740
	if (!cr6.lt) goto loc_82578740;
	// lwz r8,32(r20)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r20.u32 + 32);
	// rlwinm r7,r31,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r7,r8
	ctx.r3.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r8.u32);
	// b 0x82578744
	goto loc_82578744;
loc_82578740:
	// li r3,0
	ctx.r3.s64 = 0;
loc_82578744:
	// lhz r6,64(r3)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r3.u32 + 64);
	// cmplw cr6,r6,r26
	cr6.Compare<u32>(ctx.r6.u32, ctx.r26.u32, xer);
	// bne cr6,0x8257875c
	if (!cr6.eq) goto loc_8257875C;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mtctr r29
	ctr.u64 = ctx.r29.u64;
	// bctrl 
	ctx.lr = 0x8257875C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_8257875C:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpw cr6,r31,r30
	cr6.Compare<i32>(ctx.r31.s32, ctx.r30.s32, xer);
	// blt cr6,0x8257871c
	if (cr6.lt) goto loc_8257871C;
loc_82578768:
	// lwz r5,80(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// addi r4,r5,48
	ctx.r4.s64 = ctx.r5.s64 + 48;
	// lvx128 v13,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x825787f8
	goto loc_825787F8;
loc_82578778:
	// lwz r3,40(r19)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r19.u32 + 40);
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r29,r11,r24
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r24.u32);
	// ble cr6,0x825787d8
	if (!cr6.gt) goto loc_825787D8;
loc_8257878C:
	// cmpwi cr6,r31,-1
	cr6.Compare<i32>(ctx.r31.s32, -1, xer);
	// beq cr6,0x825787b0
	if (cr6.eq) goto loc_825787B0;
	// lwz r10,20(r20)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// cmplw cr6,r31,r10
	cr6.Compare<u32>(ctx.r31.u32, ctx.r10.u32, xer);
	// bge cr6,0x825787b0
	if (!cr6.lt) goto loc_825787B0;
	// lwz r9,32(r20)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r20.u32 + 32);
	// rlwinm r8,r31,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r8,r9
	ctx.r3.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r9.u32);
	// b 0x825787b4
	goto loc_825787B4;
loc_825787B0:
	// li r3,0
	ctx.r3.s64 = 0;
loc_825787B4:
	// lhz r7,64(r3)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r3.u32 + 64);
	// cmplw cr6,r7,r28
	cr6.Compare<u32>(ctx.r7.u32, ctx.r28.u32, xer);
	// bne cr6,0x825787cc
	if (!cr6.eq) goto loc_825787CC;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mtctr r29
	ctr.u64 = ctx.r29.u64;
	// bctrl 
	ctx.lr = 0x825787CC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_825787CC:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpw cr6,r31,r30
	cr6.Compare<i32>(ctx.r31.s32, ctx.r30.s32, xer);
	// blt cr6,0x8257878c
	if (cr6.lt) goto loc_8257878C;
loc_825787D8:
	// addi r6,r1,84
	ctx.r6.s64 = ctx.r1.s64 + 84;
	// lwz r5,80(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// stfs f31,84(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r4,r5,48
	ctx.r4.s64 = ctx.r5.s64 + 48;
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lvx128 v13,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v13,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
loc_825787F8:
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r8,r1,144
	ctx.r8.s64 = ctx.r1.s64 + 144;
	// subf r3,r17,r28
	ctx.r3.u64 = ctx.r28.u64 - ctx.r17.u64;
	// addi r10,r1,224
	ctx.r10.s64 = ctx.r1.s64 + 224;
	// rlwinm r11,r3,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 6) & 0xFFFFFFC0;
	// vupkd3d128 v10,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v10 = vTemp;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,144
	ctx.r7.s64 = ctx.r1.s64 + 144;
	// vpermwi128 v9,v10,234
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x15));
	// vpermwi128 v8,v10,186
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x45));
	// vpermwi128 v7,v10,174
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x51));
	// stvx v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,144
	ctx.r6.s64 = ctx.r1.s64 + 144;
	// vrlimi128 v10,v13,14,0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// stvx v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82578840:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82578840
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82578840;
	// addi r11,r1,272
	ctx.r11.s64 = ctx.r1.s64 + 272;
	// addi r10,r1,240
	ctx.r10.s64 = ctx.r1.s64 + 240;
	// addi r4,r1,256
	ctx.r4.s64 = ctx.r1.s64 + 256;
	// addi r3,r1,224
	ctx.r3.s64 = ctx.r1.s64 + 224;
	// addi r8,r1,160
	ctx.r8.s64 = ctx.r1.s64 + 160;
	// lvx128 v6,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r9,8
	ctx.r9.s64 = 8;
	// lvx128 v5,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,160
	ctx.r11.s64 = ctx.r1.s64 + 160;
	// lvx128 v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// lvx128 v11,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v6,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// mr r10,r27
	ctx.r10.u64 = ctx.r27.u64;
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v6,v9,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v5,v9,v13
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v2,v9,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v3,v8,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v4,v8,v0
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v1,v8,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v30,v7,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v29,v7,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v31,v7,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v7,v7,v11
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw v0,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v13,v5,v9
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v11,v4,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v13,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v10,v3,v8
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v12,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,176
	ctx.r7.s64 = ctx.r1.s64 + 176;
	// vmrghw v8,v29,v7
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v11,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,192
	ctx.r6.s64 = ctx.r1.s64 + 192;
	// vmrghw v10,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,208
	ctx.r5.s64 = ctx.r1.s64 + 208;
	// stvx v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82578934:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82578934
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82578934;
	// subf r3,r17,r26
	ctx.r3.u64 = ctx.r26.u64 - ctx.r17.u64;
	// addi r10,r27,64
	ctx.r10.s64 = ctx.r27.s64 + 64;
	// rlwinm r11,r3,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 6) & 0xFFFFFFC0;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82578960:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82578960
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82578960;
loc_82578974:
	// lwz r8,0(r19)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r19.u32 + 0);
	// addi r22,r22,1
	ctx.r22.s64 = ctx.r22.s64 + 1;
	// addi r23,r23,4
	ctx.r23.s64 = ctx.r23.s64 + 4;
	// addi r25,r25,12
	ctx.r25.s64 = ctx.r25.s64 + 12;
	// addi r27,r27,128
	ctx.r27.s64 = ctx.r27.s64 + 128;
	// lwz r11,16(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// cmplw cr6,r22,r11
	cr6.Compare<u32>(ctx.r22.u32, ctx.r11.u32, xer);
	// blt cr6,0x825786dc
	if (cr6.lt) goto loc_825786DC;
	// addi r1,r1,640
	ctx.r1.s64 = ctx.r1.s64 + 640;
	// lfd f31,-136(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -136);
	// b 0x82a02e1c
	__restgprlr_17(ctx, base);
	return;
loc_825789A0:
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82579288
	if (cr6.eq) goto loc_82579288;
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// li r23,0
	ctx.r23.s64 = 0;
	// mr r27,r7
	ctx.r27.u64 = ctx.r7.u64;
	// addi r25,r10,8
	ctx.r25.s64 = ctx.r10.s64 + 8;
	// addi r24,r11,-25284
	ctx.r24.s64 = ctx.r11.s64 + -25284;
loc_825789BC:
	// lwz r7,8(r19)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r19.u32 + 8);
	// lwzx r6,r7,r23
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r23.u32);
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x82578dbc
	if (cr6.eq) goto loc_82578DBC;
	// lwz r11,-8(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + -8);
	// li r31,0
	ctx.r31.s64 = 0;
	// lwz r28,-4(r25)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r25.u32 + -4);
	// lwz r26,0(r25)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// lwz r30,20(r20)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// bne cr6,0x82578bd4
	if (!cr6.eq) goto loc_82578BD4;
	// lwz r5,40(r19)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r19.u32 + 40);
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// rlwinm r4,r5,2,0,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r29,r4,r24
	ctx.r29.u64 = REX_LOAD_U32(ctx.r4.u32 + ctx.r24.u32);
	// ble cr6,0x82578a48
	if (!cr6.gt) goto loc_82578A48;
loc_825789FC:
	// cmpwi cr6,r31,-1
	cr6.Compare<i32>(ctx.r31.s32, -1, xer);
	// beq cr6,0x82578a20
	if (cr6.eq) goto loc_82578A20;
	// lwz r3,20(r20)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// cmplw cr6,r31,r3
	cr6.Compare<u32>(ctx.r31.u32, ctx.r3.u32, xer);
	// bge cr6,0x82578a20
	if (!cr6.lt) goto loc_82578A20;
	// lwz r11,32(r20)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r20.u32 + 32);
	// rlwinm r10,r31,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r10,r11
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// b 0x82578a24
	goto loc_82578A24;
loc_82578A20:
	// li r3,0
	ctx.r3.s64 = 0;
loc_82578A24:
	// lhz r9,64(r3)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r3.u32 + 64);
	// cmplw cr6,r9,r28
	cr6.Compare<u32>(ctx.r9.u32, ctx.r28.u32, xer);
	// bne cr6,0x82578a3c
	if (!cr6.eq) goto loc_82578A3C;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mtctr r29
	ctr.u64 = ctx.r29.u64;
	// bctrl 
	ctx.lr = 0x82578A3C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_82578A3C:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpw cr6,r31,r30
	cr6.Compare<i32>(ctx.r31.s32, ctx.r30.s32, xer);
	// blt cr6,0x825789fc
	if (cr6.lt) goto loc_825789FC;
loc_82578A48:
	// lwz r7,80(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// subf r8,r17,r28
	ctx.r8.u64 = ctx.r28.u64 - ctx.r17.u64;
	// mr r10,r27
	ctx.r10.u64 = ctx.r27.u64;
	// addi r6,r7,48
	ctx.r6.s64 = ctx.r7.s64 + 48;
	// rlwinm r11,r8,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 6) & 0xFFFFFFC0;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// lvx128 v13,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82578A6C:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82578a6c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82578A6C;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r3,r1,464
	ctx.r3.s64 = ctx.r1.s64 + 464;
	// subf r4,r17,r26
	ctx.r4.u64 = ctx.r26.u64 - ctx.r17.u64;
	// addi r10,r1,160
	ctx.r10.s64 = ctx.r1.s64 + 160;
	// rlwinm r11,r4,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 6) & 0xFFFFFFC0;
	// vupkd3d128 v10,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v10 = vTemp;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,464
	ctx.r8.s64 = ctx.r1.s64 + 464;
	// vpermwi128 v9,v10,234
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x15));
	// vpermwi128 v8,v10,186
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x45));
	// vpermwi128 v7,v10,174
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x51));
	// stvx v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,464
	ctx.r7.s64 = ctx.r1.s64 + 464;
	// vrlimi128 v10,v13,14,0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// stvx v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82578AC8:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82578ac8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82578AC8;
	// addi r5,r1,192
	ctx.r5.s64 = ctx.r1.s64 + 192;
	// addi r11,r1,176
	ctx.r11.s64 = ctx.r1.s64 + 176;
	// addi r4,r1,160
	ctx.r4.s64 = ctx.r1.s64 + 160;
	// addi r3,r1,208
	ctx.r3.s64 = ctx.r1.s64 + 208;
	// addi r8,r1,224
	ctx.r8.s64 = ctx.r1.s64 + 224;
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r27,64
	ctx.r10.s64 = ctx.r27.s64 + 64;
	// lvx128 v5,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r9,8
	ctx.r9.s64 = 8;
	// lvx128 v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,224
	ctx.r11.s64 = ctx.r1.s64 + 224;
	// lvx128 v6,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v6,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v6,v9,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v5,v9,v13
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v2,v9,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v4,v8,v0
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v3,v8,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v8,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v31,v7,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v29,v7,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v30,v7,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v7,v7,v11
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmrghw v0,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v13,v5,v9
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v11,v4,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v10,v3,v8
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v8,v29,v7
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v7,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v6,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v5,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// stvx v7,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,240
	ctx.r7.s64 = ctx.r1.s64 + 240;
	// vmrghw v4,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v6,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,256
	ctx.r6.s64 = ctx.r1.s64 + 256;
	// stvx v5,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,272
	ctx.r5.s64 = ctx.r1.s64 + 272;
	// stvx v4,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82578BBC:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82578bbc
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82578BBC;
	// b 0x82578dbc
	goto loc_82578DBC;
loc_82578BD4:
	// lwz r3,40(r19)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r19.u32 + 40);
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r29,r11,r24
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r24.u32);
	// ble cr6,0x82578c34
	if (!cr6.gt) goto loc_82578C34;
loc_82578BE8:
	// cmpwi cr6,r31,-1
	cr6.Compare<i32>(ctx.r31.s32, -1, xer);
	// beq cr6,0x82578c0c
	if (cr6.eq) goto loc_82578C0C;
	// lwz r10,20(r20)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// cmplw cr6,r31,r10
	cr6.Compare<u32>(ctx.r31.u32, ctx.r10.u32, xer);
	// bge cr6,0x82578c0c
	if (!cr6.lt) goto loc_82578C0C;
	// lwz r9,32(r20)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r20.u32 + 32);
	// rlwinm r8,r31,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r8,r9
	ctx.r3.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r9.u32);
	// b 0x82578c10
	goto loc_82578C10;
loc_82578C0C:
	// li r3,0
	ctx.r3.s64 = 0;
loc_82578C10:
	// lhz r7,64(r3)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r3.u32 + 64);
	// cmplw cr6,r7,r26
	cr6.Compare<u32>(ctx.r7.u32, ctx.r26.u32, xer);
	// bne cr6,0x82578c28
	if (!cr6.eq) goto loc_82578C28;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mtctr r29
	ctr.u64 = ctx.r29.u64;
	// bctrl 
	ctx.lr = 0x82578C28;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_82578C28:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpw cr6,r31,r30
	cr6.Compare<i32>(ctx.r31.s32, ctx.r30.s32, xer);
	// blt cr6,0x82578be8
	if (cr6.lt) goto loc_82578BE8;
loc_82578C34:
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r3,r1,400
	ctx.r3.s64 = ctx.r1.s64 + 400;
	// lwz r6,80(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// subf r4,r17,r28
	ctx.r4.u64 = ctx.r28.u64 - ctx.r17.u64;
	// addi r10,r1,288
	ctx.r10.s64 = ctx.r1.s64 + 288;
	// addi r5,r6,48
	ctx.r5.s64 = ctx.r6.s64 + 48;
	// vupkd3d128 v10,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v10 = vTemp;
	// rlwinm r11,r4,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 6) & 0xFFFFFFC0;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,400
	ctx.r8.s64 = ctx.r1.s64 + 400;
	// lvx128 v13,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vpermwi128 v9,v10,234
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x15));
	// vpermwi128 v8,v10,186
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x45));
	// vpermwi128 v7,v10,174
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x51));
	// stvx v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,400
	ctx.r7.s64 = ctx.r1.s64 + 400;
	// vrlimi128 v10,v13,14,0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// stvx v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82578C88:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82578c88
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82578C88;
	// addi r5,r1,320
	ctx.r5.s64 = ctx.r1.s64 + 320;
	// addi r11,r1,304
	ctx.r11.s64 = ctx.r1.s64 + 304;
	// addi r4,r1,288
	ctx.r4.s64 = ctx.r1.s64 + 288;
	// addi r3,r1,336
	ctx.r3.s64 = ctx.r1.s64 + 336;
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mr r10,r27
	ctx.r10.u64 = ctx.r27.u64;
	// lvx128 v5,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r9,8
	ctx.r9.s64 = 8;
	// lvx128 v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// lvx128 v6,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v6,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v6,v9,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v5,v9,v13
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v2,v9,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v3,v8,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v4,v8,v0
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v1,v8,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v31,v7,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v29,v7,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v30,v7,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v7,v7,v11
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmrghw v0,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v13,v5,v9
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v11,v4,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v10,v3,v8
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v3,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v2,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v8,v29,v7
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// stvx v3,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// vmrghw v1,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// stvx v2,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v2.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// vmrghw v31,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v1,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// stvx v31,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82578D7C:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82578d7c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82578D7C;
	// subf r3,r17,r26
	ctx.r3.u64 = ctx.r26.u64 - ctx.r17.u64;
	// addi r10,r27,64
	ctx.r10.s64 = ctx.r27.s64 + 64;
	// rlwinm r11,r3,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 6) & 0xFFFFFFC0;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82578DA8:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82578da8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82578DA8;
loc_82578DBC:
	// lwz r8,0(r19)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r19.u32 + 0);
	// addi r22,r22,1
	ctx.r22.s64 = ctx.r22.s64 + 1;
	// addi r23,r23,4
	ctx.r23.s64 = ctx.r23.s64 + 4;
	// addi r25,r25,12
	ctx.r25.s64 = ctx.r25.s64 + 12;
	// addi r27,r27,128
	ctx.r27.s64 = ctx.r27.s64 + 128;
	// lwz r11,16(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// cmplw cr6,r22,r11
	cr6.Compare<u32>(ctx.r22.u32, ctx.r11.u32, xer);
	// blt cr6,0x825789bc
	if (cr6.lt) goto loc_825789BC;
	// addi r1,r1,640
	ctx.r1.s64 = ctx.r1.s64 + 640;
	// lfd f31,-136(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -136);
	// b 0x82a02e1c
	__restgprlr_17(ctx, base);
	return;
loc_82578DE8:
	// li r21,0
	ctx.r21.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82579288
	if (cr6.eq) goto loc_82579288;
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// li r23,0
	ctx.r23.s64 = 0;
	// addi r25,r11,-25284
	ctx.r25.s64 = ctx.r11.s64 + -25284;
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// mr r24,r7
	ctx.r24.u64 = ctx.r7.u64;
	// lis r22,-31974
	ctx.r22.s64 = -2095448064;
	// lfs f31,29316(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29316);
	ctx.f31.f64 = f64(temp.f32);
loc_82578E10:
	// lwz r11,8(r19)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r19.u32 + 8);
	// lwzx r7,r11,r23
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r23.u32);
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq cr6,0x8257926c
	if (cr6.eq) goto loc_8257926C;
	// lwz r6,25816(r22)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r22.u32 + 25816);
	// rotlwi r4,r7,0
	ctx.r4.u64 = __builtin_rotateleft32(ctx.r7.u32, 0);
	// lwz r5,0(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// lhz r3,30(r4)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r4.u32 + 30);
	// extsh r28,r3
	ctx.r28.s64 = ctx.r3.s16;
	// lwz r11,0(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// lwz r10,52(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 52);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,32(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmplw cr6,r28,r10
	cr6.Compare<u32>(ctx.r28.u32, ctx.r10.u32, xer);
	// blt cr6,0x82578e54
	if (cr6.lt) goto loc_82578E54;
	// li r27,0
	ctx.r27.s64 = 0;
	// b 0x82578e60
	goto loc_82578E60;
loc_82578E54:
	// lwz r9,44(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// rlwinm r8,r28,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r27,r9,r8
	ctx.r27.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r8.u32);
loc_82578E60:
	// lwz r7,40(r19)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r19.u32 + 40);
	// li r31,0
	ctx.r31.s64 = 0;
	// lwz r30,20(r20)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// rlwinm r6,r7,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// lwzx r29,r6,r25
	ctx.r29.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r25.u32);
	// ble cr6,0x82578ec8
	if (!cr6.gt) goto loc_82578EC8;
loc_82578E7C:
	// cmpwi cr6,r31,-1
	cr6.Compare<i32>(ctx.r31.s32, -1, xer);
	// beq cr6,0x82578ea0
	if (cr6.eq) goto loc_82578EA0;
	// lwz r5,20(r20)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// cmplw cr6,r31,r5
	cr6.Compare<u32>(ctx.r31.u32, ctx.r5.u32, xer);
	// bge cr6,0x82578ea0
	if (!cr6.lt) goto loc_82578EA0;
	// lwz r4,32(r20)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r20.u32 + 32);
	// rlwinm r3,r31,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r3,r4
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r4.u32);
	// b 0x82578ea4
	goto loc_82578EA4;
loc_82578EA0:
	// li r3,0
	ctx.r3.s64 = 0;
loc_82578EA4:
	// lhz r11,64(r3)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r3.u32 + 64);
	// cmplw cr6,r11,r28
	cr6.Compare<u32>(ctx.r11.u32, ctx.r28.u32, xer);
	// bne cr6,0x82578ebc
	if (!cr6.eq) goto loc_82578EBC;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mtctr r29
	ctr.u64 = ctx.r29.u64;
	// bctrl 
	ctx.lr = 0x82578EBC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_82578EBC:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpw cr6,r31,r30
	cr6.Compare<i32>(ctx.r31.s32, ctx.r30.s32, xer);
	// blt cr6,0x82578e7c
	if (cr6.lt) goto loc_82578E7C;
loc_82578EC8:
	// lwz r10,80(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lhz r9,66(r10)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r10.u32 + 66);
	// extsh r11,r9
	ctx.r11.s64 = ctx.r9.s16;
	// cmpwi cr6,r11,-1
	cr6.Compare<i32>(ctx.r11.s32, -1, xer);
	// beq cr6,0x82578ef8
	if (cr6.eq) goto loc_82578EF8;
	// lwz r8,20(r20)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// cmplw cr6,r11,r8
	cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, xer);
	// bge cr6,0x82578ef8
	if (!cr6.lt) goto loc_82578EF8;
	// lwz r7,32(r20)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r20.u32 + 32);
	// rlwinm r6,r11,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r6,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r7.u32);
	// b 0x82578efc
	goto loc_82578EFC;
loc_82578EF8:
	// li r11,0
	ctx.r11.s64 = 0;
loc_82578EFC:
	// lhz r5,144(r27)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r27.u32 + 144);
	// li r26,-1
	ctx.r26.s64 = -1;
	// lhz r10,64(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 64);
	// li r28,-1
	ctx.r28.s64 = -1;
	// lhz r4,146(r27)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r27.u32 + 146);
	// extsh r11,r5
	ctx.r11.s64 = ctx.r5.s16;
	// extsh r9,r4
	ctx.r9.s64 = ctx.r4.s16;
	// cmpw cr6,r10,r11
	cr6.Compare<i32>(ctx.r10.s32, ctx.r11.s32, xer);
	// bne cr6,0x82578f2c
	if (!cr6.eq) goto loc_82578F2C;
	// mr r26,r11
	ctx.r26.u64 = ctx.r11.u64;
	// mr r28,r9
	ctx.r28.u64 = ctx.r9.u64;
	// b 0x82578f3c
	goto loc_82578F3C;
loc_82578F2C:
	// cmpw cr6,r10,r9
	cr6.Compare<i32>(ctx.r10.s32, ctx.r9.s32, xer);
	// bne cr6,0x82578f3c
	if (!cr6.eq) goto loc_82578F3C;
	// mr r26,r9
	ctx.r26.u64 = ctx.r9.u64;
	// mr r28,r11
	ctx.r28.u64 = ctx.r11.u64;
loc_82578F3C:
	// lwz r3,40(r19)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r19.u32 + 40);
	// li r31,0
	ctx.r31.s64 = 0;
	// lwz r30,20(r20)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// lwzx r29,r11,r25
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r25.u32);
	// ble cr6,0x82578fa4
	if (!cr6.gt) goto loc_82578FA4;
loc_82578F58:
	// cmpwi cr6,r31,-1
	cr6.Compare<i32>(ctx.r31.s32, -1, xer);
	// beq cr6,0x82578f7c
	if (cr6.eq) goto loc_82578F7C;
	// lwz r10,20(r20)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// cmplw cr6,r31,r10
	cr6.Compare<u32>(ctx.r31.u32, ctx.r10.u32, xer);
	// bge cr6,0x82578f7c
	if (!cr6.lt) goto loc_82578F7C;
	// lwz r9,32(r20)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r20.u32 + 32);
	// rlwinm r8,r31,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r8,r9
	ctx.r3.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r9.u32);
	// b 0x82578f80
	goto loc_82578F80;
loc_82578F7C:
	// li r3,0
	ctx.r3.s64 = 0;
loc_82578F80:
	// lhz r7,64(r3)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r3.u32 + 64);
	// cmplw cr6,r7,r26
	cr6.Compare<u32>(ctx.r7.u32, ctx.r26.u32, xer);
	// bne cr6,0x82578f98
	if (!cr6.eq) goto loc_82578F98;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mtctr r29
	ctr.u64 = ctx.r29.u64;
	// bctrl 
	ctx.lr = 0x82578F98;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_82578F98:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpw cr6,r31,r30
	cr6.Compare<i32>(ctx.r31.s32, ctx.r30.s32, xer);
	// blt cr6,0x82578f58
	if (cr6.lt) goto loc_82578F58;
loc_82578FA4:
	// lwz r6,80(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lhz r5,66(r6)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r6.u32 + 66);
	// extsh r11,r5
	ctx.r11.s64 = ctx.r5.s16;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// blt cr6,0x82578fec
	if (cr6.lt) goto loc_82578FEC;
	// cmpwi cr6,r11,-1
	cr6.Compare<i32>(ctx.r11.s32, -1, xer);
	// beq cr6,0x82578fe0
	if (cr6.eq) goto loc_82578FE0;
	// lwz r4,20(r20)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// cmplw cr6,r11,r4
	cr6.Compare<u32>(ctx.r11.u32, ctx.r4.u32, xer);
	// bge cr6,0x82578fe0
	if (!cr6.lt) goto loc_82578FE0;
	// lwz r3,32(r20)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r20.u32 + 32);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r3
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r3.u32);
	// lhz r11,64(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + 64);
	// b 0x82578ff0
	goto loc_82578FF0;
loc_82578FE0:
	// li r11,0
	ctx.r11.s64 = 0;
	// lhz r11,64(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + 64);
	// b 0x82578ff0
	goto loc_82578FF0;
loc_82578FEC:
	// li r11,-1
	ctx.r11.s64 = -1;
loc_82578FF0:
	// lwz r30,20(r20)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// cmpw cr6,r11,r28
	cr6.Compare<i32>(ctx.r11.s32, ctx.r28.s32, xer);
	// li r31,0
	ctx.r31.s64 = 0;
	// bne cr6,0x82579070
	if (!cr6.eq) goto loc_82579070;
	// lwz r10,40(r19)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r19.u32 + 40);
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r29,r9,r25
	ctx.r29.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r25.u32);
	// ble cr6,0x82579060
	if (!cr6.gt) goto loc_82579060;
loc_82579014:
	// cmpwi cr6,r31,-1
	cr6.Compare<i32>(ctx.r31.s32, -1, xer);
	// beq cr6,0x82579038
	if (cr6.eq) goto loc_82579038;
	// lwz r8,20(r20)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// cmplw cr6,r31,r8
	cr6.Compare<u32>(ctx.r31.u32, ctx.r8.u32, xer);
	// bge cr6,0x82579038
	if (!cr6.lt) goto loc_82579038;
	// lwz r7,32(r20)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r20.u32 + 32);
	// rlwinm r6,r31,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r6,r7
	ctx.r3.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r7.u32);
	// b 0x8257903c
	goto loc_8257903C;
loc_82579038:
	// li r3,0
	ctx.r3.s64 = 0;
loc_8257903C:
	// lhz r5,64(r3)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r3.u32 + 64);
	// cmplw cr6,r5,r26
	cr6.Compare<u32>(ctx.r5.u32, ctx.r26.u32, xer);
	// bne cr6,0x82579054
	if (!cr6.eq) goto loc_82579054;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mtctr r29
	ctr.u64 = ctx.r29.u64;
	// bctrl 
	ctx.lr = 0x82579054;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_82579054:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpw cr6,r31,r30
	cr6.Compare<i32>(ctx.r31.s32, ctx.r30.s32, xer);
	// blt cr6,0x82579014
	if (cr6.lt) goto loc_82579014;
loc_82579060:
	// lwz r4,80(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// addi r3,r4,48
	ctx.r3.s64 = ctx.r4.s64 + 48;
	// lvx128 v13,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x825790f0
	goto loc_825790F0;
loc_82579070:
	// lwz r11,40(r19)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r19.u32 + 40);
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r29,r10,r25
	ctx.r29.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r25.u32);
	// ble cr6,0x825790d0
	if (!cr6.gt) goto loc_825790D0;
loc_82579084:
	// cmpwi cr6,r31,-1
	cr6.Compare<i32>(ctx.r31.s32, -1, xer);
	// beq cr6,0x825790a8
	if (cr6.eq) goto loc_825790A8;
	// lwz r9,20(r20)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r20.u32 + 20);
	// cmplw cr6,r31,r9
	cr6.Compare<u32>(ctx.r31.u32, ctx.r9.u32, xer);
	// bge cr6,0x825790a8
	if (!cr6.lt) goto loc_825790A8;
	// lwz r8,32(r20)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r20.u32 + 32);
	// rlwinm r7,r31,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r7,r8
	ctx.r3.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r8.u32);
	// b 0x825790ac
	goto loc_825790AC;
loc_825790A8:
	// li r3,0
	ctx.r3.s64 = 0;
loc_825790AC:
	// lhz r6,64(r3)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r3.u32 + 64);
	// cmplw cr6,r6,r28
	cr6.Compare<u32>(ctx.r6.u32, ctx.r28.u32, xer);
	// bne cr6,0x825790c4
	if (!cr6.eq) goto loc_825790C4;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mtctr r29
	ctr.u64 = ctx.r29.u64;
	// bctrl 
	ctx.lr = 0x825790C4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_825790C4:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpw cr6,r31,r30
	cr6.Compare<i32>(ctx.r31.s32, ctx.r30.s32, xer);
	// blt cr6,0x82579084
	if (cr6.lt) goto loc_82579084;
loc_825790D0:
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// lwz r4,80(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// stfs f31,84(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r3,r4,48
	ctx.r3.s64 = ctx.r4.s64 + 48;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lvx128 v13,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v13,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
loc_825790F0:
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r8,r1,400
	ctx.r8.s64 = ctx.r1.s64 + 400;
	// subf r11,r17,r28
	ctx.r11.u64 = ctx.r28.u64 - ctx.r17.u64;
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// vupkd3d128 v10,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v10 = vTemp;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,400
	ctx.r7.s64 = ctx.r1.s64 + 400;
	// vpermwi128 v9,v10,234
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x15));
	// vpermwi128 v8,v10,186
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x45));
	// vpermwi128 v7,v10,174
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x51));
	// stvx v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,400
	ctx.r6.s64 = ctx.r1.s64 + 400;
	// vrlimi128 v10,v13,14,0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// stvx v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82579138:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82579138
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82579138;
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// addi r8,r1,288
	ctx.r8.s64 = ctx.r1.s64 + 288;
	// lvx128 v6,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r9,8
	ctx.r9.s64 = 8;
	// lvx128 v5,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,288
	ctx.r11.s64 = ctx.r1.s64 + 288;
	// lvx128 v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// lvx128 v11,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v6,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// mr r10,r24
	ctx.r10.u64 = ctx.r24.u64;
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v6,v9,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v5,v9,v13
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v2,v9,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v31,v7,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v7,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v4,v8,v0
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v3,v8,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v8,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v29,v7,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v7,v7,v11
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw v0,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v13,v5,v9
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v30,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v30.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v11,v4,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v10,v3,v8
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v8,v29,v7
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v29,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v29.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx v30,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,304
	ctx.r7.s64 = ctx.r1.s64 + 304;
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v28,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v28.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// stvx v29,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,320
	ctx.r6.s64 = ctx.r1.s64 + 320;
	// vmrghw v27,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v27.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v28,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v28.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,336
	ctx.r5.s64 = ctx.r1.s64 + 336;
	// stvx v27,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v27.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8257922C:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8257922c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8257922C;
	// subf r3,r17,r26
	ctx.r3.u64 = ctx.r26.u64 - ctx.r17.u64;
	// addi r10,r24,64
	ctx.r10.s64 = ctx.r24.s64 + 64;
	// rlwinm r11,r3,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 6) & 0xFFFFFFC0;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82579258:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82579258
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82579258;
loc_8257926C:
	// lwz r8,0(r19)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r19.u32 + 0);
	// addi r21,r21,1
	ctx.r21.s64 = ctx.r21.s64 + 1;
	// addi r23,r23,4
	ctx.r23.s64 = ctx.r23.s64 + 4;
	// addi r24,r24,128
	ctx.r24.s64 = ctx.r24.s64 + 128;
	// lwz r11,16(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// cmplw cr6,r21,r11
	cr6.Compare<u32>(ctx.r21.u32, ctx.r11.u32, xer);
	// blt cr6,0x82578e10
	if (cr6.lt) goto loc_82578E10;
loc_82579288:
	// addi r1,r1,640
	ctx.r1.s64 = ctx.r1.s64 + 640;
	// lfd f31,-136(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -136);
	// b 0x82a02e1c
	__restgprlr_17(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82618F88) {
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
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// cmpwi cr6,r4,2
	cr6.Compare<i32>(ctx.r4.s32, 2, xer);
	// bne cr6,0x82618fac
	if (!cr6.eq) goto loc_82618FAC;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f11,-8856(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8856);
	ctx.f11.f64 = f64(temp.f32);
	// b 0x82618fb4
	goto loc_82618FB4;
loc_82618FAC:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f11,-14832(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14832);
	ctx.f11.f64 = f64(temp.f32);
loc_82618FB4:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lis r9,-32067
	ctx.r9.s64 = -2101542912;
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// mulli r11,r4,176
	ctx.r11.s64 = static_cast<i64>(ctx.r4.u64 * static_cast<u64>(176));
	// lfs f0,-8860(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -8860);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lfs f0,-28332(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -28332);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// lis r10,-31929
	ctx.r10.s64 = -2092498944;
	// rlwinm r5,r4,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r10,12128
	ctx.r10.s64 = ctx.r10.s64 + 12128;
	// li r7,458
	ctx.r7.s64 = 458;
	// addi r31,r10,160
	ctx.r31.s64 = ctx.r10.s64 + 160;
	// lfs f0,-8864(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -8864);
	ctx.f0.f64 = f64(temp.f32);
	// lis r9,-32251
	ctx.r9.s64 = -2113601536;
	// stfs f0,104(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stw r7,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r7.u32);
	// stw r7,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r7.u32);
	// lfs f0,-400(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// stwx r6,r11,r31
	REX_STORE_U32(ctx.r11.u32 + ctx.r31.u32, ctx.r6.u32);
	// stfs f0,124(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stfs f0,140(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, temp.u32);
	// lfs f13,-8868(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -8868);
	ctx.f13.f64 = f64(temp.f32);
	// lis r9,-32232
	ctx.r9.s64 = -2112356352;
	// stfs f13,112(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// lfs f13,-11580(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -11580);
	ctx.f13.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// stfs f13,116(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, temp.u32);
	// stfs f13,132(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, temp.u32);
	// lfs f12,-8872(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -8872);
	ctx.f12.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// stfs f12,120(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// lfs f12,-8876(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -8876);
	ctx.f12.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// stfs f12,128(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, temp.u32);
	// lfs f13,-8880(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -8880);
	ctx.f13.f64 = f64(temp.f32);
	// addi r9,r10,156
	ctx.r9.s64 = ctx.r10.s64 + 156;
	// rlwinm r10,r4,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 4) & 0xFFFFFFF0;
	// stfs f13,136(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 136, temp.u32);
	// add r4,r10,r8
	ctx.r4.u64 = ctx.r10.u64 + ctx.r8.u64;
	// li r10,457
	ctx.r10.s64 = 457;
	// lfsx f0,r11,r9
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f13,f0,f11
	ctx.f13.f64 = f64(f32(ctx.f0.f64 + ctx.f11.f64));
	// stfsx f13,r11,r9
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + ctx.r9.u32, temp.u32);
	// stw r10,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r10.u32);
	// lwzx r3,r5,r3
	ctx.r3.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r3.u32);
	// bl 0x8257e060
	ctx.lr = 0x82619084;
	sub_8257E060(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826207F8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82620800;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// addi r31,r11,27616
	ctx.r31.s64 = ctx.r11.s64 + 27616;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// lwz r4,-4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// bne cr6,0x82620854
	if (!cr6.eq) goto loc_82620854;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// addi r5,r31,-4
	ctx.r5.s64 = ctx.r31.s64 + -4;
	// addi r30,r11,15120
	ctx.r30.s64 = ctx.r11.s64 + 15120;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r4,r30,-376
	ctx.r4.s64 = ctx.r30.s64 + -376;
	// addi r29,r11,-25560
	ctx.r29.s64 = ctx.r11.s64 + -25560;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8242a6a0
	ctx.lr = 0x82620840;
	sub_8242A6A0(ctx, base);
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8242a700
	ctx.lr = 0x82620850;
	sub_8242A700(ctx, base);
	// lwz r4,-4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
loc_82620854:
	// lwz r11,48(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 48);
	// cmpwi cr6,r11,29
	cr6.Compare<i32>(ctx.r11.s32, 29, xer);
	// bne cr6,0x82620874
	if (!cr6.eq) goto loc_82620874;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// lwz r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r3,r11,-22160
	ctx.r3.s64 = ctx.r11.s64 + -22160;
	// bl 0x827686a0
	ctx.lr = 0x82620870;
	sub_827686A0(ctx, base);
	// b 0x8262087c
	goto loc_8262087C;
loc_82620874:
	// li r3,1
	ctx.r3.s64 = 1;
	// bl 0x82723b38
	ctx.lr = 0x8262087C;
	sub_82723B38(ctx, base);
loc_8262087C:
	// lwz r10,4(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x826208a8
	if (cr6.eq) goto loc_826208A8;
	// rotlwi r3,r10,0
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r10.u32, 0);
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,16(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 16);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x826208A0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_826208A8:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82628688) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82628690;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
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
	// bge cr6,0x826286d4
	if (!cr6.lt) goto loc_826286D4;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bge cr6,0x826286d8
	if (!cr6.lt) goto loc_826286D8;
loc_826286D4:
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
loc_826286D8:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x82628754
	if (cr6.eq) goto loc_82628754;
	// addi r11,r30,16
	ctx.r11.s64 = ctx.r30.s64 + 16;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// beq cr6,0x82628754
	if (cr6.eq) goto loc_82628754;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r31,80
	ctx.r3.s64 = ctx.r31.s64 + 80;
	// bl 0x8234ec40
	ctx.lr = 0x82628700;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x82628738
	if (cr6.eq) goto loc_82628738;
	// lis r11,-32157
	ctx.r11.s64 = -2107441152;
	// stw r30,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r30.u32);
	// li r4,-1
	ctx.r4.s64 = -1;
	// stw r29,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r29.u32);
	// addi r5,r11,-31712
	ctx.r5.s64 = ctx.r11.s64 + -31712;
	// sth r29,14(r30)
	REX_STORE_U16(ctx.r30.u32 + 14, ctx.r29.u16);
	// li r11,-95
	ctx.r11.s64 = -95;
	// sth r4,12(r30)
	REX_STORE_U16(ctx.r30.u32 + 12, ctx.r4.u16);
	// stw r5,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r5.u32);
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_82628738:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r11,r11,-16
	ctx.r11.s64 = ctx.r11.s64 + -16;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bge cr6,0x82628750
	if (!cr6.lt) goto loc_82628750;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_82628750:
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
loc_82628754:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8262B148) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8262B150;
	__savegprlr_28(ctx, base);
	// stfd f30,-56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -56, ctx.f30.u64);
	// stfd f31,-48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f31.u64);
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a03f44
	ctx.lr = 0x8262B160;
	__savevmx_120(ctx, base);
	// stwu r1,-1008(r1)
	ea = -1008 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// vspltisw128 v120,0
	simde_mm_store_si128((simde__m128i*)ctx.v120.u32, simde_mm_set1_epi32(int(0x0)));
	// li r10,72
	ctx.r10.s64 = 72;
	// addi r29,r11,17488
	ctx.r29.s64 = ctx.r11.s64 + 17488;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r9,71
	ctx.r9.s64 = 71;
	// addi r31,r1,284
	ctx.r31.s64 = ctx.r1.s64 + 284;
	// stw r10,284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 284, ctx.r10.u32);
	// addi r30,r29,148
	ctx.r30.s64 = ctx.r29.s64 + 148;
	// stw r10,364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 364, ctx.r10.u32);
	// li r10,84
	ctx.r10.s64 = 84;
	// lfs f0,-11620(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11620);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// stfs f0,260(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 260, temp.u32);
	// stw r9,256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 256, ctx.r9.u32);
	// stw r9,336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 336, ctx.r9.u32);
	// stw r10,444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 444, ctx.r10.u32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f0,-28332(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -28332);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,264(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 264, temp.u32);
	// stfs f0,292(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 292, temp.u32);
	// lfs f13,-11628(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11628);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stfs f13,268(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 268, temp.u32);
	// lfs f31,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f31,272(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 272, temp.u32);
	// stfs f31,280(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 280, temp.u32);
	// stfs f31,300(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 300, temp.u32);
	// stfs f31,308(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 308, temp.u32);
	// lfs f13,-14636(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14636);
	ctx.f13.f64 = f64(temp.f32);
	// li r11,83
	ctx.r11.s64 = 83;
	// stfs f13,276(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 276, temp.u32);
	// stfs f13,304(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 304, temp.u32);
	// lfs f13,-11624(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11624);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stfs f13,328(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 328, temp.u32);
	// stw r11,416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 416, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f31,344(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 344, temp.u32);
	// stfs f31,360(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 360, temp.u32);
	// lfs f11,-19184(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -19184);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,332(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 332, temp.u32);
	// lfs f12,-11632(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11632);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// stfs f12,288(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 288, temp.u32);
	// stfs f31,372(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 372, temp.u32);
	// lfs f13,-11636(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11636);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,340(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 340, temp.u32);
	// lfs f0,28812(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 28812);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,296(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 296, temp.u32);
	// stfs f31,388(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 388, temp.u32);
	// lfs f13,-11640(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11640);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32226
	ctx.r10.s64 = -2111963136;
	// stfs f13,348(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 348, temp.u32);
	// lfs f12,-11644(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11644);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f12,320(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 320, temp.u32);
	// addi r11,r11,-400
	ctx.r11.s64 = ctx.r11.s64 + -400;
	// stfs f12,400(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 400, temp.u32);
	// lfs f13,31944(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 31944);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,352(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 352, temp.u32);
	// stfs f13,380(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 380, temp.u32);
	// lfs f0,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f10,-14576(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14576);
	ctx.f10.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f0,324(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 324, temp.u32);
	// stfs f10,356(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 356, temp.u32);
	// stfs f10,384(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 384, temp.u32);
	// stfs f0,404(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 404, temp.u32);
	// lfs f9,-11648(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11648);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f9,368(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 368, temp.u32);
	// lfs f9,-11652(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11652);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f9,376(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 376, temp.u32);
	// lfs f12,-11656(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11656);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,408(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 408, temp.u32);
	// vupkd3d128 v0,v120,4
	vTemp.s32[3] = ctx.v120.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v120.s16[1];
	vTemp.s32[2] = ctx.v120.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v120.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// stfs f11,412(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 412, temp.u32);
	// li r28,0
	ctx.r28.s64 = 0;
	// stfs f13,480(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 480, temp.u32);
	// stfs f31,424(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 424, temp.u32);
	// lfs f12,-11660(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11660);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,420(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 420, temp.u32);
	// vpermwi128 v123,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v123.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// stfs f31,440(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 440, temp.u32);
	// vpermwi128 v122,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v122.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// stfs f31,452(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 452, temp.u32);
	// vpermwi128 v121,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v121.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// stfs f31,468(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 468, temp.u32);
	// lfs f12,-11664(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11664);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,428(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 428, temp.u32);
	// stfs f0,484(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 484, temp.u32);
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lfs f12,-14404(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14404);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,432(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 432, temp.u32);
	// stfs f12,460(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 460, temp.u32);
	// lfs f11,-13408(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13408);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,436(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 436, temp.u32);
	// stfs f11,464(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 464, temp.u32);
	// lfs f10,-11668(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11668);
	ctx.f10.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f10,448(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 448, temp.u32);
	// lfs f10,-11672(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11672);
	ctx.f10.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f10,456(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 456, temp.u32);
	// lfs f13,-13920(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13920);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,488(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 488, temp.u32);
	// lfs f13,164(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 164);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,492(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 492, temp.u32);
	// lfs f30,-14832(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14832);
	ctx.f30.f64 = f64(temp.f32);
loc_8262B354:
	// lwz r9,-28(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + -28);
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// lwz r7,0(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// lfs f0,-16(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -16);
	ctx.f0.f64 = f64(temp.f32);
	// addi r4,r1,92
	ctx.r4.s64 = ctx.r1.s64 + 92;
	// lfs f13,-20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -20);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,-24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -24);
	ctx.f12.f64 = f64(temp.f32);
	// vupkd3d128 v12,v120,4
	vTemp.s32[3] = ctx.v120.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v120.s16[1];
	vTemp.s32[2] = ctx.v120.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v120.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v12 = vTemp;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stw r9,-4(r30)
	REX_STORE_U32(ctx.r30.u32 + -4, ctx.r9.u32);
	// stfs f13,80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stw r7,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r7.u32);
	// stfs f12,84(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r3,r1,752
	ctx.r3.s64 = ctx.r1.s64 + 752;
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vpermwi128 v127,v12,174
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x51));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vpermwi128 v126,v12,186
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x45));
	// lvlx v13,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v11,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvlx v10,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vpermwi128 v125,v12,234
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x15));
	// vrlimi128 v13,v10,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lfs f11,-12(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -12);
	ctx.f11.f64 = f64(temp.f32);
	// fmuls f1,f11,f30
	ctx.f1.f64 = f64(f32(ctx.f11.f64 * ctx.f30.f64));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vor128 v124,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v124.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// bl 0x82312288
	ctx.lr = 0x8262B3CC;
	sub_82312288(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,192
	ctx.r10.s64 = ctx.r1.s64 + 192;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8262B3DC:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8262b3dc
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8262B3DC;
	// lfs f10,-8(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -8);
	ctx.f10.f64 = f64(temp.f32);
	// addi r3,r1,752
	ctx.r3.s64 = ctx.r1.s64 + 752;
	// fmuls f1,f10,f30
	ctx.f1.f64 = f64(f32(ctx.f10.f64 * ctx.f30.f64));
	// bl 0x82312358
	ctx.lr = 0x8262B400;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8262B410:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8262b410
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8262B410;
	// lfs f9,-4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -4);
	ctx.f9.f64 = f64(temp.f32);
	// addi r3,r1,752
	ctx.r3.s64 = ctx.r1.s64 + 752;
	// fmuls f1,f9,f30
	ctx.f1.f64 = f64(f32(ctx.f9.f64 * ctx.f30.f64));
	// bl 0x82312428
	ctx.lr = 0x8262B434;
	sub_82312428(ctx, base);
	// addi r8,r1,160
	ctx.r8.s64 = ctx.r1.s64 + 160;
	// addi r7,r1,128
	ctx.r7.s64 = ctx.r1.s64 + 128;
	// addi r6,r1,176
	ctx.r6.s64 = ctx.r1.s64 + 176;
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// addi r4,r1,192
	ctx.r4.s64 = ctx.r1.s64 + 192;
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,224
	ctx.r10.s64 = ctx.r1.s64 + 224;
	// lvx128 v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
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
	// addi r3,r1,208
	ctx.r3.s64 = ctx.r1.s64 + 208;
	// vmrglw v7,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,240
	ctx.r8.s64 = ctx.r1.s64 + 240;
	// lvx128 v8,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,688
	ctx.r10.s64 = ctx.r1.s64 + 688;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// lvx128 v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v7,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v10,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v9,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v8,v7,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v9,v11,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v7,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8262B514:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8262b514
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8262B514;
	// addi r6,r1,720
	ctx.r6.s64 = ctx.r1.s64 + 720;
	// addi r5,r1,688
	ctx.r5.s64 = ctx.r1.s64 + 688;
	// addi r4,r1,736
	ctx.r4.s64 = ctx.r1.s64 + 736;
	// addi r3,r1,704
	ctx.r3.s64 = ctx.r1.s64 + 704;
	// addi r10,r30,-148
	ctx.r10.s64 = ctx.r30.s64 + -148;
	// lvx128 v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,624
	ctx.r11.s64 = ctx.r1.s64 + 624;
	// lvx128 v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r9,8
	ctx.r9.s64 = 8;
	// lvx128 v6,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v5,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrglw v6,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v6,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v5,v10,v13
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v2,v10,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v4,v9,v0
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v3,v9,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v10,v10,v11
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v28,v8,v11
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw128 v8,v125,v127
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// vmsum4fp128 v27,v7,v0
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v12,v7,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v26,v7,v13
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v25,v7,v11
	simde_mm_store_ps(ctx.v25.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw128 v7,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// vmrghw v0,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrglw128 v6,v125,v127
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// vmrghw v13,v5,v10
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v11,v4,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v10,v3,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrglw128 v5,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// vmrghw v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v4,v29,v28
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v28.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v13,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v3,v27,v12
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v10,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v12,v9,v4
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v9,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v11,v26,v25
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.u32), simde_mm_load_si128((simde__m128i*)ctx.v26.u32)));
	// vmrglw v8,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrglw v7,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmsum4fp128 v6,v0,v10
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v5,v13,v10
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmrghw v11,v3,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmsum4fp128 v4,v0,v9
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v3,v13,v9
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v2,v0,v8
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v1,v13,v8
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v0,v0,v7
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v13,v13,v7
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v30,v12,v10
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v31,v12,v9
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v29,v12,v8
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v9,v11,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v10,v11,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v8,v11,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v12,v12,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v7,v4,v6
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v6,v3,v5
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v0,v2,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw v13,v1,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v0,v7,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v10,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v12,v29,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v11,v8,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// addi r8,r1,624
	ctx.r8.s64 = ctx.r1.s64 + 624;
	// vmrghw v12,v5,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v11,v10,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,640
	ctx.r7.s64 = ctx.r1.s64 + 640;
	// stvx v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,656
	ctx.r6.s64 = ctx.r1.s64 + 656;
	// stvx v12,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,672
	ctx.r5.s64 = ctx.r1.s64 + 672;
	// stvx v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8262B698:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8262b698
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8262B698;
	// addi r11,r1,88
	ctx.r11.s64 = ctx.r1.s64 + 88;
	// lfs f8,12(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f8.f64 = f64(temp.f32);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// lfs f7,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f7.f64 = f64(temp.f32);
	// addi r9,r1,84
	ctx.r9.s64 = ctx.r1.s64 + 84;
	// lfs f6,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f6.f64 = f64(temp.f32);
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// stfs f8,84(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f7,80(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r3,r1,752
	ctx.r3.s64 = ctx.r1.s64 + 752;
	// stfs f6,88(r1)
	temp.f32 = f32(ctx.f6.f64);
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
	// lfs f5,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f5.f64 = f64(temp.f32);
	// fmuls f1,f5,f30
	ctx.f1.f64 = f64(f32(ctx.f5.f64 * ctx.f30.f64));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vor128 v127,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// bl 0x82312288
	ctx.lr = 0x8262B704;
	sub_82312288(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,192
	ctx.r10.s64 = ctx.r1.s64 + 192;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8262B714:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8262b714
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8262B714;
	// lfs f4,20(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f4.f64 = f64(temp.f32);
	// addi r3,r1,752
	ctx.r3.s64 = ctx.r1.s64 + 752;
	// fmuls f1,f4,f30
	ctx.f1.f64 = f64(f32(ctx.f4.f64 * ctx.f30.f64));
	// bl 0x82312358
	ctx.lr = 0x8262B738;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8262B748:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8262b748
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8262B748;
	// lfs f3,24(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f3.f64 = f64(temp.f32);
	// addi r3,r1,752
	ctx.r3.s64 = ctx.r1.s64 + 752;
	// fmuls f1,f3,f30
	ctx.f1.f64 = f64(f32(ctx.f3.f64 * ctx.f30.f64));
	// bl 0x82312428
	ctx.lr = 0x8262B76C;
	sub_82312428(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// addi r5,r1,160
	ctx.r5.s64 = ctx.r1.s64 + 160;
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// addi r9,r1,192
	ctx.r9.s64 = ctx.r1.s64 + 192;
	// lvx128 v8,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,224
	ctx.r7.s64 = ctx.r1.s64 + 224;
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,208
	ctx.r8.s64 = ctx.r1.s64 + 208;
	// lvx128 v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,240
	ctx.r6.s64 = ctx.r1.s64 + 240;
	// lvx128 v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v10,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v7,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v8,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v9,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,496
	ctx.r10.s64 = ctx.r1.s64 + 496;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// li r9,8
	ctx.r9.s64 = 8;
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
	// lvx128 v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v7,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v10,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v9,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v8,v7,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v9,v11,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v7,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8262B84C:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8262b84c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8262B84C;
	// addi r11,r1,544
	ctx.r11.s64 = ctx.r1.s64 + 544;
	// addi r10,r1,512
	ctx.r10.s64 = ctx.r1.s64 + 512;
	// addi r4,r1,528
	ctx.r4.s64 = ctx.r1.s64 + 528;
	// addi r3,r1,496
	ctx.r3.s64 = ctx.r1.s64 + 496;
	// li r9,8
	ctx.r9.s64 = 8;
	// lvx128 v6,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,560
	ctx.r11.s64 = ctx.r1.s64 + 560;
	// lvx128 v5,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r30,-84
	ctx.r10.s64 = ctx.r30.s64 + -84;
	// lvx128 v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// lvx128 v11,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v6,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v6,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v5,v10,v13
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v2,v10,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v4,v9,v0
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v3,v9,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v10,v10,v11
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v28,v8,v11
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw128 v8,v121,v123
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v123.u32), simde_mm_load_si128((simde__m128i*)ctx.v121.u32)));
	// vmsum4fp128 v27,v7,v0
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v12,v7,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v26,v7,v13
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v25,v7,v11
	simde_mm_store_ps(ctx.v25.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw128 v7,v122,v127
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v122.u32)));
	// vmrghw v0,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrglw128 v6,v121,v123
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v123.u32), simde_mm_load_si128((simde__m128i*)ctx.v121.u32)));
	// vmrghw v11,v4,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v13,v5,v10
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v10,v3,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrglw128 v5,v122,v127
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v122.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v4,v29,v28
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v28.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v13,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v3,v27,v12
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v10,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v12,v9,v4
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v9,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v11,v26,v25
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.u32), simde_mm_load_si128((simde__m128i*)ctx.v26.u32)));
	// vmrglw v8,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrglw v7,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmsum4fp128 v6,v0,v10
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v5,v13,v10
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmrghw v11,v3,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmsum4fp128 v4,v0,v9
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v3,v13,v9
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v2,v0,v8
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v1,v13,v8
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v0,v0,v7
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v13,v13,v7
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v31,v12,v9
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v30,v12,v10
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v29,v12,v8
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v9,v11,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v10,v11,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v8,v11,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v12,v12,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v7,v4,v6
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v6,v3,v5
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v0,v2,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw v13,v1,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v10,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v9,v7,v0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v11,v8,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v12,v29,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v8,v6,v13
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// addi r8,r1,560
	ctx.r8.s64 = ctx.r1.s64 + 560;
	// vmrghw v7,v5,v12
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v6,v10,v11
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// stvx v9,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,576
	ctx.r7.s64 = ctx.r1.s64 + 576;
	// stvx v8,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,592
	ctx.r6.s64 = ctx.r1.s64 + 592;
	// stvx v7,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,608
	ctx.r5.s64 = ctx.r1.s64 + 608;
	// stvx v6,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8262B9D0:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8262b9d0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8262B9D0;
	// addi r11,r31,36
	ctx.r11.s64 = ctx.r31.s64 + 36;
	// stfs f31,4(r30)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r30.u32 + 4, temp.u32);
	// addi r3,r30,-20
	ctx.r3.s64 = ctx.r30.s64 + -20;
	// stfs f31,8(r30)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r30.u32 + 8, temp.u32);
	// stw r28,12(r30)
	REX_STORE_U32(ctx.r30.u32 + 12, ctx.r28.u32);
	// addi r10,r29,676
	ctx.r10.s64 = ctx.r29.s64 + 676;
	// addi r30,r30,176
	ctx.r30.s64 = ctx.r30.s64 + 176;
	// addi r31,r31,80
	ctx.r31.s64 = ctx.r31.s64 + 80;
	// lvx128 v5,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// cmpw cr6,r30,r10
	cr6.Compare<i32>(ctx.r30.s32, ctx.r10.s32, xer);
	// stvx v5,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blt cr6,0x8262b354
	if (cr6.lt) goto loc_8262B354;
	// addi r1,r1,1008
	ctx.r1.s64 = ctx.r1.s64 + 1008;
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a041dc
	ctx.lr = 0x8262BA20;
	__restvmx_120(ctx, base);
	// lfd f30,-56(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// lfd f31,-48(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826A26C8) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x826a2790
	if (cr6.eq) goto loc_826A2790;
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x826a2710
	if (cr6.eq) goto loc_826A2710;
	// addi r10,r11,-1
	ctx.r10.s64 = ctx.r11.s64 + -1;
	// stw r10,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r10.u32);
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
loc_826A2710:
	// lwz r11,28(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// lwz r3,24(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// addi r4,r11,-2
	ctx.r4.s64 = ctx.r11.s64 + -2;
	// bl 0x826a25e0
	ctx.lr = 0x826A2720;
	sub_826A25E0(ctx, base);
	// lwz r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmplw cr6,r3,r9
	cr6.Compare<u32>(ctx.r3.u32, ctx.r9.u32, xer);
	// bge cr6,0x826a2734
	if (!cr6.lt) goto loc_826A2734;
	// stw r3,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r3.u32);
	// b 0x826a273c
	goto loc_826A273C;
loc_826A2734:
	// addi r8,r3,1
	ctx.r8.s64 = ctx.r3.s64 + 1;
	// stw r8,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r8.u32);
loc_826A273C:
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// lwz r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lwz r6,32(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// addi r11,r11,21360
	ctx.r11.s64 = ctx.r11.s64 + 21360;
	// lbz r10,-13977(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + -13977);
	// rotlwi r7,r10,2
	ctx.r7.u64 = __builtin_rotateleft32(ctx.r10.u32, 2);
	// lwzx r5,r7,r11
	ctx.r5.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r11.u32);
	// lwz r11,0(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,24(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 24);
	// add r3,r10,r9
	ctx.r3.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r10,r3,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 4) & 0xFFFFFFF0;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,20(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
	// stw r6,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r6.u32);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r9,r11,12
	ctx.r9.s64 = ctx.r11.s64 + 12;
	// stw r9,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r9.u32);
loc_826A2790:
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

DEFINE_REX_FUNC(sub_826A7888) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x826A7890;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r30,0
	ctx.r30.s64 = 0;
	// lfs f0,-14700(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14700);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,16(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// stw r30,48(r31)
	REX_STORE_U32(ctx.r31.u32 + 48, ctx.r30.u32);
	// stw r30,52(r31)
	REX_STORE_U32(ctx.r31.u32 + 52, ctx.r30.u32);
	// lfs f13,-240(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -240);
	ctx.f13.f64 = f64(temp.f32);
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// stfs f13,28(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 28, temp.u32);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x826a78f8
	if (!cr6.gt) goto loc_826A78F8;
	// mr r29,r30
	ctx.r29.u64 = ctx.r30.u64;
loc_826A78CC:
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// add r3,r11,r29
	ctx.r3.u64 = ctx.r11.u64 + ctx.r29.u64;
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,4(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x826A78E4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r8,20(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r29,r29,240
	ctx.r29.s64 = ctx.r29.s64 + 240;
	// cmplw cr6,r30,r8
	cr6.Compare<u32>(ctx.r30.u32, ctx.r8.u32, xer);
	// blt cr6,0x826a78cc
	if (cr6.lt) goto loc_826A78CC;
loc_826A78F8:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826AB908) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x826AB910;
	__savegprlr_28(ctx, base);
	// stfd f30,-56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -56, ctx.f30.u64);
	// stfd f31,-48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f31.u64);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// li r30,0
	ctx.r30.s64 = 0;
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f30,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f30.f64 = f64(temp.f32);
	// ble cr6,0x826ab9fc
	if (!cr6.gt) goto loc_826AB9FC;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// li r29,0
	ctx.r29.s64 = 0;
	// lfs f31,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
loc_826AB948:
	// lwz r11,48(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// add r3,r29,r11
	ctx.r3.u64 = ctx.r29.u64 + ctx.r11.u64;
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,24(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 24);
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x826AB964;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x826ab984
	if (cr6.eq) goto loc_826AB984;
	// lwz r8,16(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r29,r29,96
	ctx.r29.s64 = ctx.r29.s64 + 96;
	// cmplw cr6,r30,r8
	cr6.Compare<u32>(ctx.r30.u32, ctx.r8.u32, xer);
	// blt cr6,0x826ab948
	if (cr6.lt) goto loc_826AB948;
	// b 0x826ab9fc
	goto loc_826AB9FC;
loc_826AB984:
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lwz r10,48(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// stfs f30,88(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// addi r6,r1,84
	ctx.r6.s64 = ctx.r1.s64 + 84;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lfs f0,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f0.f64 = f64(temp.f32);
	// addi r11,r31,32
	ctx.r11.s64 = ctx.r31.s64 + 32;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvx128 v1,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// rlwinm r11,r30,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 1) & 0xFFFFFFFE;
	// lvlx v0,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// add r9,r30,r11
	ctx.r9.u64 = ctx.r30.u64 + ctx.r11.u64;
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// rlwinm r11,r9,5,0,26
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 5) & 0xFFFFFFE0;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// vor v2,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// lwz r7,0(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x826AB9FC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_826AB9FC:
	// li r6,90
	ctx.r6.s64 = 90;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stw r6,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r6.u32);
	// bl 0x8276b818
	ctx.lr = 0x826ABA0C;
	sub_8276B818(ctx, base);
	// addi r5,r3,120
	ctx.r5.s64 = ctx.r3.s64 + 120;
	// stfs f30,20(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// clrldi r4,r5,32
	ctx.r4.u64 = ctx.r5.u64 & 0xFFFFFFFF;
	// std r4,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r4.u64);
	// lfd f0,96(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// stfs f12,24(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// lfd f30,-56(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// lfd f31,-48(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826B4DA0) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x826B4DA8;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// addi r3,r11,-22160
	ctx.r3.s64 = ctx.r11.s64 + -22160;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// addi r11,r11,29140
	ctx.r11.s64 = ctx.r11.s64 + 29140;
	// lwz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// bl 0x827686a0
	ctx.lr = 0x826B4DD0;
	sub_827686A0(ctx, base);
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
	cr6.Compare<u32>(ctx.r10.u32, 50, xer);
	// bgt cr6,0x826b4e08
	if (cr6.gt) goto loc_826B4E08;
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
	// lwzx r30,r9,r10
	ctx.r30.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
	// b 0x826b4e18
	goto loc_826B4E18;
loc_826B4E08:
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// rlwinm r8,r11,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r10,-22792
	ctx.r10.s64 = ctx.r10.s64 + -22792;
	// lwzx r30,r8,r10
	ctx.r30.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r10.u32);
loc_826B4E18:
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r6,1
	ctx.r6.s64 = 1;
	// addi r31,r11,-25560
	ctx.r31.s64 = ctx.r11.s64 + -25560;
	// li r5,16
	ctx.r5.s64 = 16;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4E34;
	sub_827662C0(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,20
	ctx.r5.s64 = 20;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4E48;
	sub_827662C0(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,24
	ctx.r5.s64 = 24;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4E5C;
	sub_827662C0(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,16
	ctx.r5.s64 = 16;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4E70;
	sub_827662C0(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,20
	ctx.r5.s64 = 20;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4E84;
	sub_827662C0(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,24
	ctx.r5.s64 = 24;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4E98;
	sub_827662C0(ctx, base);
	// lwz r11,40(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 40);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x826b4eac
	if (!cr6.eq) goto loc_826B4EAC;
	// li r5,0
	ctx.r5.s64 = 0;
	// b 0x826b4ed4
	goto loc_826B4ED4;
loc_826B4EAC:
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r7,r10,r11
	ctx.r7.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,24(r7)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + 24);
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r6,r10,r11
	ctx.r6.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,660(r6)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r6.u32 + 660);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r5,r11,12
	ctx.r5.s64 = ctx.r11.s64 + 12;
loc_826B4ED4:
	// li r4,2
	ctx.r4.s64 = 2;
	// lwz r3,60(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// bl 0x8274eb20
	ctx.lr = 0x826B4EE0;
	sub_8274EB20(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,16
	ctx.r5.s64 = 16;
	// li r4,2
	ctx.r4.s64 = 2;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4EF4;
	sub_827662C0(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,20
	ctx.r5.s64 = 20;
	// li r4,2
	ctx.r4.s64 = 2;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4F08;
	sub_827662C0(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,24
	ctx.r5.s64 = 24;
	// li r4,2
	ctx.r4.s64 = 2;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4F1C;
	sub_827662C0(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,2
	ctx.r4.s64 = 2;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4F30;
	sub_827662C0(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,2
	ctx.r4.s64 = 2;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4F44;
	sub_827662C0(ctx, base);
	// lwz r11,40(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 40);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x826b4f58
	if (!cr6.eq) goto loc_826B4F58;
	// li r5,0
	ctx.r5.s64 = 0;
	// b 0x826b4f80
	goto loc_826B4F80;
loc_826B4F58:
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
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,1492(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 1492);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r5,r11,12
	ctx.r5.s64 = ctx.r11.s64 + 12;
loc_826B4F80:
	// li r4,3
	ctx.r4.s64 = 3;
	// lwz r3,60(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// bl 0x8274eb20
	ctx.lr = 0x826B4F8C;
	sub_8274EB20(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,16
	ctx.r5.s64 = 16;
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4FA0;
	sub_827662C0(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,20
	ctx.r5.s64 = 20;
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4FB4;
	sub_827662C0(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,24
	ctx.r5.s64 = 24;
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4FC8;
	sub_827662C0(ctx, base);
	// li r6,2
	ctx.r6.s64 = 2;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4FDC;
	sub_827662C0(ctx, base);
	// li r6,2
	ctx.r6.s64 = 2;
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x826B4FF0;
	sub_827662C0(ctx, base);
	// lis r10,-31975
	ctx.r10.s64 = -2095513600;
	// lwz r11,60(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// addi r10,r10,22896
	ctx.r10.s64 = ctx.r10.s64 + 22896;
	// lfs f0,0(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,5120(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 5120, temp.u32);
	// lfs f0,4(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,5124(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 5124, temp.u32);
	// lfs f0,8(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,5128(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 5128, temp.u32);
	// lfs f0,12(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 12);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,5132(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 5132, temp.u32);
	// ld r3,16(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 16);
	// ori r10,r3,8192
	ctx.r10.u64 = ctx.r3.u64 | 8192;
	// std r10,16(r11)
	REX_STORE_U64(ctx.r11.u32 + 16, ctx.r10.u64);
	// lwz r9,4(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x826b5054
	if (cr6.eq) goto loc_826B5054;
	// rotlwi r3,r9,0
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,16(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x826B504C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_826B5054:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826C6770) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// mulli r10,r4,28
	ctx.r10.s64 = static_cast<i64>(ctx.r4.u64 * static_cast<u64>(28));
	// addi r11,r11,6592
	ctx.r11.s64 = ctx.r11.s64 + 6592;
	// addi r9,r11,20
	ctx.r9.s64 = ctx.r11.s64 + 20;
	// lwzx r3,r10,r9
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826C7398) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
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
	// lis r10,-32025
	ctx.r10.s64 = -2098790400;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r30,r10,25856
	ctx.r30.s64 = ctx.r10.s64 + 25856;
	// addi r11,r11,25828
	ctx.r11.s64 = ctx.r11.s64 + 25828;
	// lis r9,-32025
	ctx.r9.s64 = -2098790400;
	// li r7,320
	ctx.r7.s64 = 320;
	// li r5,189
	ctx.r5.s64 = 189;
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r8,8(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// lbz r10,-13977(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + -13977);
	// rotlwi r6,r10,2
	ctx.r6.u64 = __builtin_rotateleft32(ctx.r10.u32, 2);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lwzx r11,r6,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r11.u32);
	// lfs f1,-13268(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13268);
	ctx.f1.f64 = f64(temp.f32);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r10,25840(r9)
	REX_STORE_U32(ctx.r9.u32 + 25840, ctx.r10.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// add r31,r10,r11
	ctx.r31.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// add r6,r10,r31
	ctx.r6.u64 = ctx.r10.u64 + ctx.r31.u64;
	// add r4,r11,r31
	ctx.r4.u64 = ctx.r11.u64 + ctx.r31.u64;
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x826C7414;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r5,152
	ctx.r5.s64 = 152;
	// lwz r9,8(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// li r10,108
	ctx.r10.s64 = 108;
	// add r4,r9,r31
	ctx.r4.u64 = ctx.r9.u64 + ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r8,16(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r5,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r5.u32);
	// lfs f5,-19184(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f4,-13272(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13272);
	ctx.f4.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f3,-13408(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13408);
	ctx.f3.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f2,-13276(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13276);
	ctx.f2.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f1,-13280(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13280);
	ctx.f1.f64 = f64(temp.f32);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x826C7464;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lis r10,-32025
	ctx.r10.s64 = -2098790400;
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r3,r10,25984
	ctx.r3.s64 = ctx.r10.s64 + 25984;
	// lwz r10,12(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// add r10,r10,r31
	ctx.r10.u64 = ctx.r10.u64 + ctx.r31.u64;
	// stw r10,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r10.u32);
	// stw r11,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r11.u32);
	// bl 0x82555860
	ctx.lr = 0x826C7490;
	sub_82555860(ctx, base);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r3,r11,26176
	ctx.r3.s64 = ctx.r11.s64 + 26176;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f1,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f1.f64 = f64(temp.f32);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x826C74C0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r3,r11,26320
	ctx.r3.s64 = ctx.r11.s64 + 26320;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r11.u32);
	// stw r11,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r11.u32);
	// stw r11,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r11.u32);
	// bl 0x82555860
	ctx.lr = 0x826C74DC;
	sub_82555860(ctx, base);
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

DEFINE_REX_FUNC(sub_826D4008) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x826D4010;
	__savegprlr_25(ctx, base);
	// stfd f31,-72(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -72, ctx.f31.u64);
	// stwu r1,-320(r1)
	ea = -320 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r11,2
	ctx.r11.s64 = 2;
	// lis r25,-31974
	ctx.r25.s64 = -2095448064;
	// li r26,0
	ctx.r26.s64 = 0;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// mr r28,r26
	ctx.r28.u64 = ctx.r26.u64;
	// stw r11,25812(r25)
	REX_STORE_U32(ctx.r25.u32 + 25812, ctx.r11.u32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r11,24504(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24504);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x826d4498
	if (!cr6.eq) goto loc_826D4498;
	// lwz r11,336(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 336);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x826d4498
	if (!cr6.eq) goto loc_826D4498;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x826dc270
	ctx.lr = 0x826D4054;
	sub_826DC270(ctx, base);
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// addi r31,r11,2048
	ctx.r31.s64 = ctx.r11.s64 + 2048;
	// lis r11,-32017
	ctx.r11.s64 = -2098266112;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// li r27,20
	ctx.r27.s64 = 20;
	// lfs f31,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// addi r30,r11,-17616
	ctx.r30.s64 = ctx.r11.s64 + -17616;
loc_826D4074:
	// lwz r10,332(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 332);
	// rlwinm r7,r10,0,25,25
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x40;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq cr6,0x826d40d8
	if (cr6.eq) goto loc_826D40D8;
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,365
	cr6.Compare<u32>(ctx.r11.u32, 365, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,367
	cr6.Compare<u32>(ctx.r11.u32, 367, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,369
	cr6.Compare<u32>(ctx.r11.u32, 369, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,371
	cr6.Compare<u32>(ctx.r11.u32, 371, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,405
	cr6.Compare<u32>(ctx.r11.u32, 405, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,406
	cr6.Compare<u32>(ctx.r11.u32, 406, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,401
	cr6.Compare<u32>(ctx.r11.u32, 401, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,237
	cr6.Compare<u32>(ctx.r11.u32, 237, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,30
	cr6.Compare<u32>(ctx.r11.u32, 30, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,330
	cr6.Compare<u32>(ctx.r11.u32, 330, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
loc_826D40D8:
	// rlwinm r8,r10,0,26,26
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x20;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// bne cr6,0x826d40f0
	if (!cr6.eq) goto loc_826D40F0;
	// bl 0x826cc798
	ctx.lr = 0x826D40E8;
	sub_826CC798(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x826d4144
	if (cr6.eq) goto loc_826D4144;
loc_826D40F0:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,366
	cr6.Compare<u32>(ctx.r11.u32, 366, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,368
	cr6.Compare<u32>(ctx.r11.u32, 368, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,370
	cr6.Compare<u32>(ctx.r11.u32, 370, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,372
	cr6.Compare<u32>(ctx.r11.u32, 372, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,407
	cr6.Compare<u32>(ctx.r11.u32, 407, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,408
	cr6.Compare<u32>(ctx.r11.u32, 408, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,402
	cr6.Compare<u32>(ctx.r11.u32, 402, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,236
	cr6.Compare<u32>(ctx.r11.u32, 236, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,29
	cr6.Compare<u32>(ctx.r11.u32, 29, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,331
	cr6.Compare<u32>(ctx.r11.u32, 331, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
loc_826D4144:
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// bne cr6,0x826d4168
	if (!cr6.eq) goto loc_826D4168;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// bne cr6,0x826d4168
	if (!cr6.eq) goto loc_826D4168;
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,401
	cr6.Compare<u32>(ctx.r11.u32, 401, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
	// cmplwi cr6,r11,402
	cr6.Compare<u32>(ctx.r11.u32, 402, xer);
	// beq cr6,0x826d41ac
	if (cr6.eq) goto loc_826D41AC;
loc_826D4168:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r29,480
	ctx.r4.s64 = ctx.r29.s64 + 480;
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r10,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r30
	ctx.r3.u64 = ctx.r11.u64 + ctx.r30.u64;
	// bl 0x8254a738
	ctx.lr = 0x826D4188;
	sub_8254A738(ctx, base);
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r9,r11,r10
	ctx.r9.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r9,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r30
	ctx.r3.u64 = ctx.r11.u64 + ctx.r30.u64;
	// bl 0x8254c9c0
	ctx.lr = 0x826D41A8;
	sub_8254C9C0(ctx, base);
	// add r28,r3,r28
	ctx.r28.u64 = ctx.r3.u64 + ctx.r28.u64;
loc_826D41AC:
	// addi r27,r27,-1
	ctx.r27.s64 = ctx.r27.s64 + -1;
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// cmplwi cr6,r27,0
	cr6.Compare<u32>(ctx.r27.u32, 0, xer);
	// bne cr6,0x826d4074
	if (!cr6.eq) goto loc_826D4074;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r31,r11,27184
	ctx.r31.s64 = ctx.r11.s64 + 27184;
	// lhz r11,6(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 6);
	// cmplwi cr6,r11,26
	cr6.Compare<u32>(ctx.r11.u32, 26, xer);
	// bne cr6,0x826d4200
	if (!cr6.eq) goto loc_826D4200;
	// lbz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// cmplwi cr6,r6,1
	cr6.Compare<u32>(ctx.r6.u32, 1, xer);
	// bne cr6,0x826d4200
	if (!cr6.eq) goto loc_826D4200;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r29,480
	ctx.r4.s64 = ctx.r29.s64 + 480;
	// addi r3,r30,15120
	ctx.r3.s64 = ctx.r30.s64 + 15120;
	// bl 0x8254a738
	ctx.lr = 0x826D41EC;
	sub_8254A738(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r3,r30,15120
	ctx.r3.s64 = ctx.r30.s64 + 15120;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x826D41FC;
	sub_8254C9C0(ctx, base);
	// lhz r11,6(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 6);
loc_826D4200:
	// lbz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// cmplwi cr6,r4,1
	cr6.Compare<u32>(ctx.r4.u32, 1, xer);
	// bne cr6,0x826d422c
	if (!cr6.eq) goto loc_826D422C;
	// clrlwi r3,r11,16
	ctx.r3.u64 = ctx.r11.u32 & 0xFFFF;
	// cmplwi cr6,r3,80
	cr6.Compare<u32>(ctx.r3.u32, 80, xer);
	// bne cr6,0x826d422c
	if (!cr6.eq) goto loc_826D422C;
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmpwi cr6,r11,1342
	cr6.Compare<i32>(ctx.r11.s32, 1342, xer);
	// blt cr6,0x826d422c
	if (cr6.lt) goto loc_826D422C;
	// cmpwi cr6,r11,1440
	cr6.Compare<i32>(ctx.r11.s32, 1440, xer);
	// ble cr6,0x826d4498
	if (!cr6.gt) goto loc_826D4498;
loc_826D422C:
	// lis r31,-32068
	ctx.r31.s64 = -2101608448;
	// addi r4,r29,608
	ctx.r4.s64 = ctx.r29.s64 + 608;
	// lhz r11,1940(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 1940);
	// cmplwi cr6,r11,430
	cr6.Compare<u32>(ctx.r11.u32, 430, xer);
	// bne cr6,0x826d445c
	if (!cr6.eq) goto loc_826D445C;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stfs f31,108(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// stw r26,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r26.u32);
	// addi r9,r1,104
	ctx.r9.s64 = ctx.r1.s64 + 104;
	// stw r26,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r26.u32);
	// addi r8,r1,100
	ctx.r8.s64 = ctx.r1.s64 + 100;
	// vspltisw v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r7,r1,108
	ctx.r7.s64 = ctx.r1.s64 + 108;
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// vupkd3d128 v12,v12,4
	vTemp.s32[3] = ctx.v12.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v12.s16[1];
	vTemp.s32[2] = ctx.v12.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v12.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v12 = vTemp;
	// lfs f13,-14636(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14636);
	ctx.f13.f64 = f64(temp.f32);
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// stfs f13,104(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// vpermwi128 v9,v12,186
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x45));
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r10,8
	ctx.r10.s64 = 8;
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v11,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vpermwi128 v11,v12,234
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x15));
	// vrlimi128 v13,v10,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// vor v8,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vpermwi128 v0,v12,174
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x51));
	// vrlimi128 v8,v13,3,2
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_826D42B8:
	// ld r6,0(r4)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r4.u32 + 0);
	// addi r4,r4,8
	ctx.r4.s64 = ctx.r4.s64 + 8;
	// std r6,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r6.u64);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// bdnz 0x826d42b8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826D42B8;
	// vmrghw v12,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r5,r1,112
	ctx.r5.s64 = ctx.r1.s64 + 112;
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// vmrglw v7,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r11,r1,160
	ctx.r11.s64 = ctx.r1.s64 + 160;
	// addi r8,r1,112
	ctx.r8.s64 = ctx.r1.s64 + 112;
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
	// addi r10,r1,176
	ctx.r10.s64 = ctx.r1.s64 + 176;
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
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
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
	// addi r7,r1,128
	ctx.r7.s64 = ctx.r1.s64 + 128;
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v11,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,144
	ctx.r6.s64 = ctx.r1.s64 + 144;
	// vmrghw v10,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,160
	ctx.r5.s64 = ctx.r1.s64 + 160;
	// stvx v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826D43AC:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826d43ac
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826D43AC;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r1,176
	ctx.r4.s64 = ctx.r1.s64 + 176;
	// addi r3,r30,17200
	ctx.r3.s64 = ctx.r30.s64 + 17200;
	// bl 0x8254a738
	ctx.lr = 0x826D43D0;
	sub_8254A738(ctx, base);
	// lhz r11,1940(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 1940);
	// li r5,0
	ctx.r5.s64 = 0;
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r3,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r30
	ctx.r3.u64 = ctx.r11.u64 + ctx.r30.u64;
	// bl 0x8254d1f8
	ctx.lr = 0x826D43F0;
	sub_8254D1F8(ctx, base);
	// li r3,8
	ctx.r3.s64 = 8;
	// bl 0x827819a0
	ctx.lr = 0x826D43F8;
	sub_827819A0(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x826d4418
	if (cr6.eq) goto loc_826D4418;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// stw r26,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r26.u32);
	// addi r10,r11,-16980
	ctx.r10.s64 = ctx.r11.s64 + -16980;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// stw r10,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r10.u32);
	// b 0x826d441c
	goto loc_826D441C;
loc_826D4418:
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
loc_826D441C:
	// lwz r10,80(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x826d4434
	if (cr6.eq) goto loc_826D4434;
	// lwz r9,84(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// stw r11,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r11.u32);
	// b 0x826d4438
	goto loc_826D4438;
loc_826D4434:
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
loc_826D4438:
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// lhz r11,1940(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 1940);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r8,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r30
	ctx.r3.u64 = ctx.r11.u64 + ctx.r30.u64;
	// bl 0x8254a8f8
	ctx.lr = 0x826D4458;
	sub_8254A8F8(ctx, base);
	// b 0x826d4494
	goto loc_826D4494;
loc_826D445C:
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// li r5,0
	ctx.r5.s64 = 0;
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r30
	ctx.r3.u64 = ctx.r11.u64 + ctx.r30.u64;
	// bl 0x8254a738
	ctx.lr = 0x826D4474;
	sub_8254A738(ctx, base);
	// lhz r11,1940(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 1940);
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r6,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r30
	ctx.r3.u64 = ctx.r11.u64 + ctx.r30.u64;
	// bl 0x8254c9c0
	ctx.lr = 0x826D4494;
	sub_8254C9C0(ctx, base);
loc_826D4494:
	// add r28,r3,r28
	ctx.r28.u64 = ctx.r3.u64 + ctx.r28.u64;
loc_826D4498:
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// stw r11,25812(r25)
	REX_STORE_U32(ctx.r25.u32 + 25812, ctx.r11.u32);
	// addi r1,r1,320
	ctx.r1.s64 = ctx.r1.s64 + 320;
	// lfd f31,-72(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -72);
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827076E8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x827076F0;
	__savegprlr_29(ctx, base);
	// stfd f29,-56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -56, ctx.f29.u64);
	// stfd f30,-48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f30.u64);
	// stfd f31,-40(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -40, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r10,r31,32
	ctx.r10.s64 = ctx.r31.s64 + 32;
	// addi r9,r31,48
	ctx.r9.s64 = ctx.r31.s64 + 48;
	// lfs f31,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// stfs f31,16(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// stfs f1,256(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 256, temp.u32);
	// stvx v1,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v2,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v2.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,-3428(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3428);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// bl 0x8276b5f0
	ctx.lr = 0x8270773C;
	sub_8276B5F0(ctx, base);
	// fmr f29,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f29.f64 = ctx.f1.f64;
	// bl 0x8276b6a8
	ctx.lr = 0x82707744;
	sub_8276B6A8(ctx, base);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f30,24660(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24660);
	ctx.f30.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// fadds f13,f29,f30
	ctx.f13.f64 = f64(f32(ctx.f29.f64 + ctx.f30.f64));
	// lfs f0,1116(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1116);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// fmadds f12,f1,f0,f13
	ctx.f12.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f0.f64, ctx.f13.f64)));
	// lfs f0,-10308(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10308);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f11,f12,f0
	ctx.f11.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// stfs f11,64(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 64, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x82707770;
	sub_8276B6A8(ctx, base);
	// fmuls f10,f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f10.f64 = f64(f32(ctx.f1.f64 * ctx.f30.f64));
	// stfs f31,244(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 244, temp.u32);
	// stfs f31,248(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 248, temp.u32);
	// stfs f10,240(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 240, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x82707784;
	sub_8276B6A8(ctx, base);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// addi r30,r11,27252
	ctx.r30.s64 = ctx.r11.s64 + 27252;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f0,-22464(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + -22464);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// fnmsubs f0,f1,f0,f13
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f1.f64, ctx.f0.f64, -ctx.f13.f64)));
	// stfs f0,68(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 68, temp.u32);
	// stfs f0,72(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 72, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x827077A8;
	sub_8276B6A8(ctx, base);
	// lfs f0,0(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// fmuls f9,f1,f0
	ctx.f9.f64 = f64(f32(ctx.f1.f64 * ctx.f0.f64));
	// stfs f9,252(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 252, temp.u32);
	// bl 0x82706890
	ctx.lr = 0x827077C0;
	sub_82706890(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lfd f29,-56(r1)
	ctx.f29.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -56);
	// lfd f30,-48(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// lfd f31,-40(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -40);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8270E3B8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x8270E3C0;
	__savegprlr_26(ctx, base);
	// stfd f30,-72(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -72, ctx.f30.u64);
	// stfd f31,-64(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -64, ctx.f31.u64);
	// addi r12,r1,-80
	ctx.r12.s64 = ctx.r1.s64 + -80;
	// bl 0x82a03f64
	ctx.lr = 0x8270E3D0;
	__savevmx_124(ctx, base);
	// stwu r1,-560(r1)
	ea = -560 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// li r9,8
	ctx.r9.s64 = 8;
	// vupkd3d128 v10,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v10 = vTemp;
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// lwz r8,528(r29)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r29.u32 + 528);
	// addi r11,r11,144
	ctx.r11.s64 = ctx.r11.s64 + 144;
	// vpermwi128 v9,v10,234
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x15));
	// vpermwi128 v8,v10,186
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x45));
	// vpermwi128 v7,v10,174
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x51));
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// xori r11,r8,1
	ctx.r11.u64 = ctx.r8.u64 ^ 1;
	// vrlimi128 v10,v13,14,0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// addi r7,r11,1
	ctx.r7.s64 = ctx.r11.s64 + 1;
	// rlwinm r11,r7,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 6) & 0xFFFFFFC0;
	// add r11,r11,r29
	ctx.r11.u64 = ctx.r11.u64 + ctx.r29.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8270E41C:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8270e41c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8270E41C;
	// addi r5,r1,160
	ctx.r5.s64 = ctx.r1.s64 + 160;
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// addi r28,r29,32
	ctx.r28.s64 = ctx.r29.s64 + 32;
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,208
	ctx.r9.s64 = ctx.r1.s64 + 208;
	// lvx128 v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r27,r29,48
	ctx.r27.s64 = ctx.r29.s64 + 48;
	// lvx128 v6,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v5,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// vmrglw v6,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// addi r30,r11,-12800
	ctx.r30.s64 = ctx.r11.s64 + -12800;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r7,r1,124
	ctx.r7.s64 = ctx.r1.s64 + 124;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r6,r1,120
	ctx.r6.s64 = ctx.r1.s64 + 120;
	// vmrghw v12,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r5,r1,116
	ctx.r5.s64 = ctx.r1.s64 + 116;
	// vmrglw v11,v11,v6
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stw r30,192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 192, ctx.r30.u32);
	// vmsum4fp128 v6,v9,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// lfs f30,-11580(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f30.f64 = f64(temp.f32);
	// vmsum4fp128 v5,v9,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// vmsum4fp128 v2,v9,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// stfs f30,116(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, temp.u32);
	// vmsum4fp128 v9,v9,v11
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// li r26,0
	ctx.r26.s64 = 0;
	// vmsum4fp128 v4,v8,v0
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// addi r4,r1,192
	ctx.r4.s64 = ctx.r1.s64 + 192;
	// vmsum4fp128 v3,v8,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// addi r3,r1,352
	ctx.r3.s64 = ctx.r1.s64 + 352;
	// vmsum4fp128 v1,v8,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// lfs f31,-400(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// vmsum4fp128 v8,v8,v11
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// stfs f31,120(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// vmsum4fp128 v30,v7,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// stfs f31,124(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// vmsum4fp128 v28,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// stfs f31,112(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// vmsum4fp128 v27,v10,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// lwz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v31,v7,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v29,v7,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v7,v7,v11
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw v0,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// lvx128 v6,r0,r27
	ea = (ctx.r27.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v5,v9
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v11,v4,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v10,v3,v8
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// lvx128 v8,r0,r28
	ea = (ctx.r28.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v8,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw128 v127,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// addi r8,r1,224
	ctx.r8.s64 = ctx.r1.s64 + 224;
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw128 v126,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx v6,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vmrghw v7,v29,v7
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw128 v124,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,240
	ctx.r10.s64 = ctx.r1.s64 + 240;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stw r26,256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 256, ctx.r26.u32);
	// vmrghw128 v125,v9,v7
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8270E57C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
loc_8270E588:
	// ld r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r3.u32 + 0);
	// addi r3,r3,8
	ctx.r3.s64 = ctx.r3.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8270e588
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8270E588;
	// addi r8,r1,160
	ctx.r8.s64 = ctx.r1.s64 + 160;
	// addi r7,r1,128
	ctx.r7.s64 = ctx.r1.s64 + 128;
	// addi r6,r1,176
	ctx.r6.s64 = ctx.r1.s64 + 176;
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,352
	ctx.r10.s64 = ctx.r1.s64 + 352;
	// lvx128 v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// lvx128 v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v9,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmrglw v10,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v10,v127,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v9,v127,v13
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v6,v127,v12
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v5,v127,v11
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v7,v126,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v3,v126,v11
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v8,v126,v0
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v4,v126,v12
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v2,v125,v0
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v31,v125,v13
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v125,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v30,v125,v11
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v29,v124,v0
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v124.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v28,v124,v13
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v124.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v27,v124,v11
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v124.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v12,v124,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v124.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmrghw v0,v10,v6
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v13,v9,v5
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v10,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v7,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v11,v8,v4
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v9,v2,v1
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw v8,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v6,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx v7,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// vmrghw v5,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v29,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v13,v28,v27
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v27.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// stvx v6,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,160
	ctx.r8.s64 = ctx.r1.s64 + 160;
	// vmrghw v4,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v5,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,176
	ctx.r7.s64 = ctx.r1.s64 + 176;
	// stvx v4,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8270E67C:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8270e67c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8270E67C;
	// addi r31,r1,352
	ctx.r31.s64 = ctx.r1.s64 + 352;
	// stw r30,192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 192, ctx.r30.u32);
	// ld r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// ld r4,8(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 8);
	// ld r5,16(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 16);
	// ld r6,24(r31)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r31.u32 + 24);
	// ld r7,32(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 32);
	// ld r8,40(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 40);
	// ld r9,48(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 48);
	// ld r10,56(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 56);
	// bl 0x823121e0
	ctx.lr = 0x8270E6BC;
	sub_823121E0(ctx, base);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r4,r31,48
	ctx.r4.s64 = ctx.r31.s64 + 48;
	// li r5,16
	ctx.r5.s64 = 16;
	// stvx v1,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82a02e70
	ctx.lr = 0x8270E6D4;
	sub_82A02E70(ctx, base);
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// ld r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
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
	// bl 0x82311fa8
	ctx.lr = 0x8270E6F8;
	sub_82311FA8(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,352
	ctx.r10.s64 = ctx.r1.s64 + 352;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8270E708:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8270e708
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8270E708;
	// lwz r8,528(r29)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r29.u32 + 528);
	// addi r11,r1,352
	ctx.r11.s64 = ctx.r1.s64 + 352;
	// li r9,8
	ctx.r9.s64 = 8;
	// xori r10,r8,1
	ctx.r10.u64 = ctx.r8.u64 ^ 1;
	// addi r7,r10,3
	ctx.r7.s64 = ctx.r10.s64 + 3;
	// rlwinm r10,r7,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 6) & 0xFFFFFFC0;
	// add r10,r10,r29
	ctx.r10.u64 = ctx.r10.u64 + ctx.r29.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8270E73C:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8270e73c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8270E73C;
	// addi r10,r1,288
	ctx.r10.s64 = ctx.r1.s64 + 288;
	// lvx128 v3,r0,r28
	ea = (ctx.r28.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,124
	ctx.r4.s64 = ctx.r1.s64 + 124;
	// lvx128 v2,r0,r27
	ea = (ctx.r27.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,120
	ctx.r3.s64 = ctx.r1.s64 + 120;
	// stfs f30,116(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, temp.u32);
	// addi r5,r1,112
	ctx.r5.s64 = ctx.r1.s64 + 112;
	// stfs f31,120(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// addi r11,r1,116
	ctx.r11.s64 = ctx.r1.s64 + 116;
	// stfs f31,124(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stvx v3,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,304
	ctx.r9.s64 = ctx.r1.s64 + 304;
	// stfs f31,112(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// lwz r8,4(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// stvx v2,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v2.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r30,272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 272, ctx.r30.u32);
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,320
	ctx.r7.s64 = ctx.r1.s64 + 320;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,272
	ctx.r4.s64 = ctx.r1.s64 + 272;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// lvlx v11,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stw r26,336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 336, ctx.r26.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x8270E7C8;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,352
	ctx.r10.s64 = ctx.r1.s64 + 352;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8270E7D8:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8270e7d8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8270E7D8;
	// addi r31,r1,352
	ctx.r31.s64 = ctx.r1.s64 + 352;
	// stw r30,272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 272, ctx.r30.u32);
	// ld r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// ld r4,8(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 8);
	// ld r5,16(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 16);
	// ld r6,24(r31)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r31.u32 + 24);
	// ld r7,32(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 32);
	// ld r8,40(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 40);
	// ld r9,48(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 48);
	// ld r10,56(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 56);
	// bl 0x823121e0
	ctx.lr = 0x8270E818;
	sub_823121E0(ctx, base);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r4,r31,48
	ctx.r4.s64 = ctx.r31.s64 + 48;
	// li r5,16
	ctx.r5.s64 = 16;
	// stvx v1,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82a02e70
	ctx.lr = 0x8270E830;
	sub_82A02E70(ctx, base);
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// ld r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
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
	// bl 0x82311fa8
	ctx.lr = 0x8270E854;
	sub_82311FA8(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,352
	ctx.r10.s64 = ctx.r1.s64 + 352;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8270E864:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8270e864
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8270E864;
	// lwz r8,528(r29)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r29.u32 + 528);
	// addi r11,r1,352
	ctx.r11.s64 = ctx.r1.s64 + 352;
	// li r9,8
	ctx.r9.s64 = 8;
	// xori r10,r8,1
	ctx.r10.u64 = ctx.r8.u64 ^ 1;
	// addi r7,r10,5
	ctx.r7.s64 = ctx.r10.s64 + 5;
	// rlwinm r10,r7,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 6) & 0xFFFFFFC0;
	// add r10,r10,r29
	ctx.r10.u64 = ctx.r10.u64 + ctx.r29.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8270E898:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8270e898
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8270E898;
	// addi r1,r1,560
	ctx.r1.s64 = ctx.r1.s64 + 560;
	// addi r12,r1,-80
	ctx.r12.s64 = ctx.r1.s64 + -80;
	// bl 0x82a041fc
	ctx.lr = 0x8270E8B8;
	__restvmx_124(ctx, base);
	// lfd f30,-72(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -72);
	// lfd f31,-64(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8274AED8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stfd f30,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.f30.u64);
	// stfd f31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,30092
	ctx.r3.s64 = ctx.r11.s64 + 30092;
	// bl 0x8276b5f0
	ctx.lr = 0x8274AEF8;
	sub_8276B5F0(ctx, base);
	// fmr f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f1.f64;
	// bl 0x82a00130
	ctx.lr = 0x8274AF00;
	sub_82A00130(ctx, base);
	// fmr f30,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f30.f64 = ctx.f1.f64;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82a00208
	ctx.lr = 0x8274AF0C;
	sub_82A00208(ctx, base);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// addi r10,r1,92
	ctx.r10.s64 = ctx.r1.s64 + 92;
	// stfs f13,92(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// addi r9,r1,88
	ctx.r9.s64 = ctx.r1.s64 + 88;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// addi r7,r1,84
	ctx.r7.s64 = ctx.r1.s64 + 84;
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// frsp f0,f30
	ctx.f0.f64 = f64(f32(ctx.f30.f64));
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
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
	// vor v1,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f30,-24(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// lfd f31,-16(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8274F978) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8274F980;
	__savegprlr_28(ctx, base);
	// stfd f31,-48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f31.u64);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// addi r11,r1,192
	ctx.r11.s64 = ctx.r1.s64 + 192;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// mr r28,r6
	ctx.r28.u64 = ctx.r6.u64;
	// li r30,32
	ctx.r30.s64 = 32;
	// stvx v1,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// cmplwi cr6,r31,15
	cr6.Compare<u32>(ctx.r31.u32, 15, xer);
	// li r11,0
	ctx.r11.s64 = 0;
	// bgt cr6,0x8274fca8
	if (cr6.gt) goto loc_8274FCA8;
	// lis r12,-32224
	ctx.r12.s64 = -2111832064;
	// addi r12,r12,-19616
	ctx.r12.s64 = ctx.r12.s64 + -19616;
	// lbzx r0,r12,r31
	ctx.r0.u64 = REX_LOAD_U8(ctx.r12.u32 + ctx.r31.u32);
	// rlwinm r0,r0,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r0.u32 | (ctx.r0.u64 << 32), 2) & 0xFFFFFFFC;
	// lis r12,-32139
	ctx.r12.s64 = -2106261504;
	// addi r12,r12,-1580
	ctx.r12.s64 = ctx.r12.s64 + -1580;
	// add r12,r12,r0
	ctx.r12.u64 = ctx.r12.u64 + ctx.r0.u64;
	// mtctr r12
	ctr.u64 = ctx.r12.u64;
	// nop 
	// bctr 
	switch (ctx.r31.u32) {
	case 0:
		goto loc_8274F9D8;
	case 1:
		goto loc_8274F9D4;
	case 2:
		goto loc_8274F9D8;
	case 3:
		goto loc_8274FB9C;
	case 4:
		goto loc_8274FAC0;
	case 5:
		goto loc_8274FAC0;
	case 6:
		goto loc_8274FC2C;
	case 7:
		goto loc_8274FC50;
	case 8:
		goto loc_8274FCA8;
	case 9:
		goto loc_8274FCA8;
	case 10:
		goto loc_8274F9D8;
	case 11:
		goto loc_8274FCA8;
	case 12:
		goto loc_8274FB9C;
	case 13:
		goto loc_8274FCA8;
	case 14:
		goto loc_8274FC94;
	case 15:
		goto loc_8274FC9C;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_8274F9D4:
	// bl 0x8274f7c8
	ctx.lr = 0x8274F9D8;
	sub_8274F7C8(ctx, base);
loc_8274F9D8:
	// cmplwi cr6,r31,10
	cr6.Compare<u32>(ctx.r31.u32, 10, xer);
	// bne cr6,0x8274f9e4
	if (!cr6.eq) goto loc_8274F9E4;
	// li r31,2
	ctx.r31.s64 = 2;
loc_8274F9E4:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vspltisw v13,0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_set1_epi32(int(0x0)));
	// li r9,1
	ctx.r9.s64 = 1;
	// addi r10,r10,-23532
	ctx.r10.s64 = ctx.r10.s64 + -23532;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r11,r11,-23536
	ctx.r11.s64 = ctx.r11.s64 + -23536;
	// lbzx r10,r31,r10
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + ctx.r10.u32);
	// lbzx r11,r31,r11
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + ctx.r11.u32);
	// rotlwi r8,r11,1
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r11.u32, 1);
	// slw r10,r9,r10
	ctx.r10.u64 = ctx.r10.u8 & 0x20 ? 0 : (ctx.r9.u32 << (ctx.r10.u8 & 0x3F));
	// extsw r10,r10
	ctx.r10.s64 = ctx.r10.s32;
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f0,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(ctx.f0.s64);
	// slw r10,r9,r11
	ctx.r10.u64 = ctx.r11.u8 & 0x20 ? 0 : (ctx.r9.u32 << (ctx.r11.u8 & 0x3F));
	// frsp f13,f0
	ctx.f13.f64 = f64(f32(ctx.f0.f64));
	// mulli r9,r11,3
	ctx.r9.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(3));
	// extsw r10,r10
	ctx.r10.s64 = ctx.r10.s32;
	// std r10,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r10.u64);
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lfs f0,-400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// stfs f13,92(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lfd f13,96(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f13,f13
	ctx.f13.f64 = f64(ctx.f13.s64);
	// frsp f13,f13
	ctx.f13.f64 = f64(f32(ctx.f13.f64));
	// fsubs f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// lvx128 v12,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// vmulfp128 v0,v1,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v1.f32), simde_mm_load_ps(ctx.v12.f32)));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaxfp v0,v13,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_max_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// vminfp v0,v12,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_min_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrfin v0,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_round_ps(simde_mm_load_ps(ctx.v0.f32), SIMDE_MM_FROUND_TO_NEAREST_INT | SIMDE_MM_FROUND_NO_EXC));
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// vctsxs v0,v0,0
	ctx.vscr.sat |= u8(rex::ppc::simd::IsConvertSaturating<true>(simde_mm_load_ps(ctx.v0.f32)));
	simde_mm_store_si128((simde__m128i*)ctx.v0.s32, rex::ppc::simd::ConvertSaturate<i32, f32>(simde_mm_load_ps(ctx.v0.f32)));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r10,108(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	// slw r10,r10,r9
	ctx.r10.u64 = ctx.r9.u8 & 0x20 ? 0 : (ctx.r10.u32 << (ctx.r9.u8 & 0x3F));
	// lwz r9,104(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// slw r9,r9,r8
	ctx.r9.u64 = ctx.r8.u8 & 0x20 ? 0 : (ctx.r9.u32 << (ctx.r8.u8 & 0x3F));
	// lwz r8,100(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// or r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 | ctx.r9.u64;
	// slw r11,r8,r11
	ctx.r11.u64 = ctx.r11.u8 & 0x20 ? 0 : (ctx.r8.u32 << (ctx.r11.u8 & 0x3F));
	// or r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 | ctx.r11.u64;
loc_8274FAB0:
	// lwz r10,96(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
loc_8274FAB8:
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// b 0x8274fcac
	goto loc_8274FCAC;
loc_8274FAC0:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// cmplwi cr6,r31,5
	cr6.Compare<u32>(ctx.r31.u32, 5, xer);
	// lfs f0,-2040(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2040);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,-23504
	ctx.r11.s64 = ctx.r11.s64 + -23504;
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// vmulfp128 v0,v1,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v1.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r11,r11,-23520
	ctx.r11.s64 = ctx.r11.s64 + -23520;
	// lvx128 v12,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r11,r11,-23488
	ctx.r11.s64 = ctx.r11.s64 + -23488;
	// lvx128 v11,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f0,-400(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v10,v10,0
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0xFF));
	// lfs f0,29316(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29316);
	ctx.f0.f64 = f64(temp.f32);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvlx v9,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v9,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// vmaxfp v0,v9,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_max_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vminfp v0,v10,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_min_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v0,v0,v12,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrfin v0,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_round_ps(simde_mm_load_ps(ctx.v0.f32), SIMDE_MM_FROUND_TO_NEAREST_INT | SIMDE_MM_FROUND_NO_EXC));
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vctsxs v0,v0,0
	ctx.vscr.sat |= u8(rex::ppc::simd::IsConvertSaturating<true>(simde_mm_load_ps(ctx.v0.f32)));
	simde_mm_store_si128((simde__m128i*)ctx.v0.s32, rex::ppc::simd::ConvertSaturate<i32, f32>(simde_mm_load_ps(ctx.v0.f32)));
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// vxor v0,v0,v11
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_xor_si128(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8)));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r11,100(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// rlwinm r11,r11,16,0,15
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000;
	// bne cr6,0x8274fab0
	if (!cr6.eq) goto loc_8274FAB0;
	// lwz r9,96(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// lwz r10,108(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	// or r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 | ctx.r9.u64;
	// lwz r9,104(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// rlwinm r10,r10,16,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 16) & 0xFFFF0000;
	// or r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 | ctx.r9.u64;
	// b 0x8274fc8c
	goto loc_8274FC8C;
loc_8274FB9C:
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// li r31,0
	ctx.r31.s64 = 0;
	// lfs f31,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
loc_8274FBA8:
	// addi r11,r1,192
	ctx.r11.s64 = ctx.r1.s64 + 192;
	// li r4,-124
	ctx.r4.s64 = -124;
	// lfsx f1,r31,r11
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r11.u32);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82a037c8
	ctx.lr = 0x8274FBB8;
	sub_82A037C8(ctx, base);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// stfsx f0,r31,r11
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + ctx.r11.u32, temp.u32);
	// lwzx r10,r31,r11
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r11.u32);
	// addis r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 65536;
	// addi r10,r10,-32768
	ctx.r10.s64 = ctx.r10.s64 + -32768;
	// stwx r10,r31,r11
	REX_STORE_U32(ctx.r31.u32 + ctx.r11.u32, ctx.r10.u32);
	// rlwinm. r9,r10,0,1,5
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x7C000000;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq 0x8274fbf4
	if (cr0.eq) goto loc_8274FBF4;
	// lfsx f0,r31,r11
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r11.u32);
	ctx.f0.f64 = f64(temp.f32);
	// li r10,1023
	ctx.r10.s64 = 1023;
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// blt cr6,0x8274fbf8
	if (cr6.lt) goto loc_8274FBF8;
	// li r10,511
	ctx.r10.s64 = 511;
	// b 0x8274fbf8
	goto loc_8274FBF8;
loc_8274FBF4:
	// rlwinm r10,r10,16,22,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 16) & 0x3FF;
loc_8274FBF8:
	// stwx r10,r31,r11
	REX_STORE_U32(ctx.r31.u32 + ctx.r11.u32, ctx.r10.u32);
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// cmplwi cr6,r31,16
	cr6.Compare<u32>(ctx.r31.u32, 16, xer);
	// blt cr6,0x8274fba8
	if (cr6.lt) goto loc_8274FBA8;
	// lwz r11,108(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	// lwz r10,104(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// rlwinm r11,r11,10,0,21
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 10) & 0xFFFFFC00;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// lwz r10,100(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// rlwinm r11,r11,10,0,21
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 10) & 0xFFFFFC00;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// rlwinm r11,r11,10,0,21
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 10) & 0xFFFFFC00;
	// b 0x8274fab0
	goto loc_8274FAB0;
loc_8274FC2C:
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// vpkd3d128 v0,v1,3,1,3
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	ctx.vscr.sat |= rex::ppc::simd::PackD3D<3, 1, 3>(ctx.v0, ctx.v1);
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// stvewx v0,r0,r11
	ea = (ctx.r11.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v0.u32[3 - ((ea & 0xF) >> 2)]);
	// lhz r10,82(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 82);
	// lhz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 80);
	// rlwimi r11,r10,16,0,15
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 16) & 0xFFFF0000) | (ctx.r11.u64 & 0xFFFFFFFF0000FFFF);
	// b 0x8274fab8
	goto loc_8274FAB8;
loc_8274FC50:
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// li r9,4
	ctx.r9.s64 = 4;
	// vpkd3d128 v0,v1,5,2,2
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	ctx.vscr.sat |= rex::ppc::simd::PackD3D<5, 2, 2>(ctx.v0, ctx.v1);
	// vspltw v13,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vspltw v0,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// stvewx v13,r0,r11
	ea = (ctx.r11.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v13.u32[3 - ((ea & 0xF) >> 2)]);
	// stvewx v0,r10,r9
	ea = (ctx.r10.u32 + ctx.r9.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v0.u32[3 - ((ea & 0xF) >> 2)]);
	// lhz r9,82(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 82);
	// lhz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 80);
	// lhz r8,86(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 86);
	// lhz r10,84(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 84);
	// rlwimi r11,r9,16,0,15
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 16) & 0xFFFF0000) | (ctx.r11.u64 & 0xFFFFFFFF0000FFFF);
	// rlwimi r10,r8,16,0,15
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 16) & 0xFFFF0000) | (ctx.r10.u64 & 0xFFFFFFFF0000FFFF);
loc_8274FC8C:
	// li r30,64
	ctx.r30.s64 = 64;
	// b 0x8274fcac
	goto loc_8274FCAC;
loc_8274FC94:
	// lwz r11,192(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 192);
	// b 0x8274fab8
	goto loc_8274FAB8;
loc_8274FC9C:
	// lwz r11,192(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 192);
	// lwz r10,196(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 196);
	// b 0x8274fc8c
	goto loc_8274FC8C;
loc_8274FCA8:
	// lwz r10,80(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
loc_8274FCAC:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r10,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r10.u32);
	// stw r11,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r11.u32);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// lfd f31,-48(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82770A00) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lwz r11,244(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 244);
	// lwz r10,240(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 240);
	// cmpw cr6,r10,r11
	cr6.Compare<i32>(ctx.r10.s32, ctx.r11.s32, xer);
	// bge cr6,0x82770a58
	if (!cr6.lt) goto loc_82770A58;
loc_82770A10:
	// lwz r8,240(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 240);
	// mr r11,r6
	ctx.r11.u64 = ctx.r6.u64;
	// li r9,32
	ctx.r9.s64 = 32;
	// rlwinm r10,r8,5,0,26
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 5) & 0xFFFFFFE0;
	// add r10,r10,r5
	ctx.r10.u64 = ctx.r10.u64 + ctx.r5.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82770A28:
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r7,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r7.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82770a28
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82770A28;
	// lwz r11,240(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 240);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// rotlwi r10,r11,0
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// stw r11,240(r3)
	REX_STORE_U32(ctx.r3.u32 + 240, ctx.r11.u32);
	// lwz r9,244(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 244);
	// cmpw cr6,r10,r9
	cr6.Compare<i32>(ctx.r10.s32, ctx.r9.s32, xer);
	// blt cr6,0x82770a10
	if (cr6.lt) goto loc_82770A10;
loc_82770A58:
	// lwz r11,60(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 60);
	// lwz r8,13636(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 13636);
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_827740F8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-352(r1)
	ea = -352 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r12,384
	ctx.r12.s64 = 384;
	// stvx128 v1,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// lfs f1,384(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 384);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82312288
	ctx.lr = 0x82774120;
	sub_82312288(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82774130:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82774130
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82774130;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// lfs f1,392(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 392);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82312428
	ctx.lr = 0x82774150;
	sub_82312428(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82774160:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82774160
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82774160;
	// addi r3,r1,272
	ctx.r3.s64 = ctx.r1.s64 + 272;
	// lfs f1,388(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 388);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82312358
	ctx.lr = 0x82774180;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82774190:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82774190
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82774190;
	// addi r6,r1,240
	ctx.r6.s64 = ctx.r1.s64 + 240;
	// addi r5,r1,208
	ctx.r5.s64 = ctx.r1.s64 + 208;
	// addi r4,r1,256
	ctx.r4.s64 = ctx.r1.s64 + 256;
	// addi r3,r1,224
	ctx.r3.s64 = ctx.r1.s64 + 224;
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// lvx128 v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,160
	ctx.r10.s64 = ctx.r1.s64 + 160;
	// lvx128 v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,176
	ctx.r9.s64 = ctx.r1.s64 + 176;
	// lvx128 v9,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v7,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v9,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,192
	ctx.r8.s64 = ctx.r1.s64 + 192;
	// lvx128 v8,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r5,r1,128
	ctx.r5.s64 = ctx.r1.s64 + 128;
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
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
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v7,v10,v0
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// lvx128 v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v28,v8,v11
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v27,v10,v0
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v26,v10,v13
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v25,v10,v11
	simde_mm_store_ps(ctx.v25.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// lvx128 v5,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// lvx128 v6,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v8,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrglw v6,v5,v6
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// lvx128 v3,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v10,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// lvx128 v4,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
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
	// vmrghw v3,v27,v12
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v11,v26,v25
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.u32), simde_mm_load_si128((simde__m128i*)ctx.v26.u32)));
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
	// vmsum4fp128 v31,v12,v9
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v6,v0,v10
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v5,v13,v10
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v2,v0,v8
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v1,v13,v8
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v30,v12,v10
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v29,v12,v8
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v0,v0,v7
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v13,v13,v7
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v12,v12,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v9,v11,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v10,v11,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmrghw v0,v2,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmsum4fp128 v8,v11,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v7,v4,v6
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v6,v3,v5
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// vmrghw v13,v1,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmrghw v0,v7,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v12,v29,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v13,v6,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v12,v5,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// vmrghw v10,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// vmrghw v11,v8,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v11,v10,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// stvx v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// stvx v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82774354:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82774354
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82774354;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,352
	ctx.r1.s64 = ctx.r1.s64 + 352;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8279CAD8) {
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
	// bl 0x827a3030
	ctx.lr = 0x8279CAF0;
	sub_827A3030(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// stw r11,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// stw r11,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r11.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// stw r11,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r11.u32);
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

DEFINE_REX_FUNC(sub_827A12E0) {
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
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// subf r8,r31,r30
	ctx.r8.u64 = ctx.r30.u64 - ctx.r31.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r11.u32);
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r11.u32);
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,12(r30)
	REX_STORE_U32(ctx.r30.u32 + 12, ctx.r11.u32);
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r11.u32);
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,20(r30)
	REX_STORE_U32(ctx.r30.u32 + 20, ctx.r11.u32);
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r9,r11,r10
	ctx.r9.u64 = ctx.r11.u64 | ctx.r10.u64;
	// addi r11,r31,28
	ctx.r11.s64 = ctx.r31.s64 + 28;
	// li r10,11
	ctx.r10.s64 = 11;
	// stw r9,24(r30)
	REX_STORE_U32(ctx.r30.u32 + 24, ctx.r9.u32);
loc_827A1404:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addic. r10,r10,-1
	xer.ca = ctx.r10.u32 > 0;
	ctx.r10.s64 = ctx.r10.s64 + -1;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// mr r7,r9
	ctx.r7.u64 = ctx.r9.u64;
	// mr r6,r9
	ctx.r6.u64 = ctx.r9.u64;
	// rlwimi r7,r9,16,16,31
	ctx.r7.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 16) & 0xFFFF) | (ctx.r7.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r6,r9,16,0,15
	ctx.r6.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 16) & 0xFFFF0000) | (ctx.r6.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r9,r7,24,16,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 24) & 0xFFFF;
	// rlwinm r7,r6,8,0,15
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 8) & 0xFFFF0000;
	// or r9,r9,r7
	ctx.r9.u64 = ctx.r9.u64 | ctx.r7.u64;
	// stwx r9,r8,r11
	REX_STORE_U32(ctx.r8.u32 + ctx.r11.u32, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bne 0x827a1404
	if (!cr0.eq) goto loc_827A1404;
	// addi r4,r31,72
	ctx.r4.s64 = ctx.r31.s64 + 72;
	// addi r3,r30,72
	ctx.r3.s64 = ctx.r30.s64 + 72;
	// bl 0x827a11b8
	ctx.lr = 0x827A1440;
	sub_827A11B8(ctx, base);
	// lwz r11,104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,104(r30)
	REX_STORE_U32(ctx.r30.u32 + 104, ctx.r11.u32);
	// lwz r11,108(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 108);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,108(r30)
	REX_STORE_U32(ctx.r30.u32 + 108, ctx.r11.u32);
	// lwz r11,112(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 112);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,112(r30)
	REX_STORE_U32(ctx.r30.u32 + 112, ctx.r11.u32);
	// lwz r11,116(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 116);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,116(r30)
	REX_STORE_U32(ctx.r30.u32 + 116, ctx.r11.u32);
	// lwz r11,120(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 120);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// rlwimi r10,r11,16,16,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0000);
	// rlwimi r9,r11,16,0,15
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000) | (ctx.r9.u64 & 0xFFFFFFFF0000FFFF);
	// rlwinm r11,r10,24,16,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFFFF;
	// rlwinm r10,r9,8,0,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFF0000;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,120(r30)
	REX_STORE_U32(ctx.r30.u32 + 120, ctx.r11.u32);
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

DEFINE_REX_FUNC(sub_827BA8B8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x827BA8C0;
	__savegprlr_23(ctx, base);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r27,r5
	ctx.r27.u64 = ctx.r5.u64;
	// mr r23,r6
	ctx.r23.u64 = ctx.r6.u64;
	// mr r26,r7
	ctx.r26.u64 = ctx.r7.u64;
	// mr r25,r8
	ctx.r25.u64 = ctx.r8.u64;
	// mr r24,r9
	ctx.r24.u64 = ctx.r9.u64;
	// rlwinm. r11,r3,0,15,15
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x10000;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x827ba8f0
	if (cr0.eq) goto loc_827BA8F0;
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// ori r3,r3,16389
	ctx.r3.u64 = ctx.r3.u64 | 16389;
	// b 0x827baa94
	goto loc_827BAA94;
loc_827BA8F0:
	// li r29,0
	ctx.r29.s64 = 0;
	// rlwinm. r11,r3,0,14,14
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x20000;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// mr r28,r29
	ctx.r28.u64 = ctx.r29.u64;
	// beq 0x827ba904
	if (cr0.eq) goto loc_827BA904;
	// li r28,8
	ctx.r28.s64 = 8;
loc_827BA904:
	// rlwinm. r11,r3,0,30,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x2;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x827ba910
	if (cr0.eq) goto loc_827BA910;
	// ori r28,r28,16
	ctx.r28.u64 = ctx.r28.u64 | 16;
loc_827BA910:
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// stw r29,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r29.u32);
	// lis r3,1
	ctx.r3.s64 = 65536;
	// stw r29,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r29.u32);
	// bl 0x8279b278
	ctx.lr = 0x827BA924;
	sub_8279B278(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// blt 0x827baa94
	if (cr0.lt) goto loc_827BAA94;
	// lwz r3,96(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827BA940;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,96(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,12(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827BA95C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82a03370
	ctx.lr = 0x827BA968;
	sub_82A03370(ctx, base);
	// addi r4,r1,104
	ctx.r4.s64 = ctx.r1.s64 + 104;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r29,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r29.u32);
	// bl 0x8279c9d0
	ctx.lr = 0x827BA978;
	sub_8279C9D0(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// bge 0x827ba990
	if (!cr0.lt) goto loc_827BA990;
	// lis r11,-30602
	ctx.r11.s64 = -2005532672;
	// ori r11,r11,2905
	ctx.r11.u64 = ctx.r11.u64 | 2905;
	// cmpw cr6,r31,r11
	cr6.Compare<i32>(ctx.r31.s32, ctx.r11.s32, xer);
	// bne cr6,0x827baa58
	if (!cr6.eq) goto loc_827BAA58;
loc_827BA990:
	// lwz r3,96(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827BA9A4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,96(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,12(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827BA9C0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,104(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// stw r24,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r24.u32);
	// mr r10,r25
	ctx.r10.u64 = ctx.r25.u64;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// addi r7,r1,100
	ctx.r7.s64 = ctx.r1.s64 + 100;
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82884ce8
	ctx.lr = 0x827BA9F0;
	sub_82884CE8(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// mr r30,r31
	ctx.r30.u64 = ctx.r31.u64;
	// blt 0x827baa58
	if (cr0.lt) goto loc_827BAA58;
	// addi r4,r1,108
	ctx.r4.s64 = ctx.r1.s64 + 108;
	// lwz r3,100(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// bl 0x8279b278
	ctx.lr = 0x827BAA08;
	sub_8279B278(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt 0x827baa58
	if (cr0.lt) goto loc_827BAA58;
	// lwz r3,96(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827BAA24;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,108(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,12(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827BAA40;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r5,100(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// bl 0x82a02e70
	ctx.lr = 0x827BAA4C;
	sub_82A02E70(ctx, base);
	// lwz r11,108(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
	// stw r11,0(r23)
	REX_STORE_U32(ctx.r23.u32 + 0, ctx.r11.u32);
loc_827BAA58:
	// lwz r3,104(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x827baa74
	if (cr6.eq) goto loc_827BAA74;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827BAA74;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_827BAA74:
	// lwz r3,96(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x827baa90
	if (cr6.eq) goto loc_827BAA90;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827BAA90;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_827BAA90:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_827BAA94:
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827D9D30) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x827D9D38;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r29,r6
	ctx.r29.u64 = ctx.r6.u64;
	// mr r28,r7
	ctx.r28.u64 = ctx.r7.u64;
	// not r31,r5
	ctx.r31.u64 = ~ctx.r5.u64;
	// b 0x827d9d5c
	goto loc_827D9D5C;
loc_827D9D50:
	// lwz r31,36(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// cmplwi r31,0
	cr0.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq 0x827d9d80
	if (cr0.eq) goto loc_827D9D80;
loc_827D9D5C:
	// li r7,0
	ctx.r7.s64 = 0;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827d8bc0
	ctx.lr = 0x827D9D74;
	sub_827D8BC0(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// bge 0x827d9d50
	if (!cr0.lt) goto loc_827D9D50;
	// b 0x827d9d84
	goto loc_827D9D84;
loc_827D9D80:
	// li r3,0
	ctx.r3.s64 = 0;
loc_827D9D84:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827DD290) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x827DD298;
	__savegprlr_25(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r25,r3
	ctx.r25.u64 = ctx.r3.u64;
	// lwz r27,24(r25)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r25.u32 + 24);
	// lwz r10,4(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// bne cr6,0x827dd2dc
	if (!cr6.eq) goto loc_827DD2DC;
	// lwz r11,12(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827DD2C0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x827dd2d4
	if (!cr6.eq) goto loc_827DD2D4;
loc_827DD2C8:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_827DD2D4:
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// lwz r10,4(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
loc_827DD2DC:
	// lbz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// rotlwi r31,r9,8
	ctx.r31.u64 = __builtin_rotateleft32(ctx.r9.u32, 8);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// bne cr6,0x827dd314
	if (!cr6.eq) goto loc_827DD314;
	// lwz r8,12(r27)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x827DD304;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x827dd2c8
	if (cr6.eq) goto loc_827DD2C8;
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// lwz r10,4(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
loc_827DD314:
	// lbz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// addi r30,r11,1
	ctx.r30.s64 = ctx.r11.s64 + 1;
	// addi r29,r10,-1
	ctx.r29.s64 = ctx.r10.s64 + -1;
	// add r11,r9,r31
	ctx.r11.u64 = ctx.r9.u64 + ctx.r31.u64;
	// addi r26,r11,-2
	ctx.r26.s64 = ctx.r11.s64 + -2;
	// cmpwi cr6,r26,14
	cr6.Compare<i32>(ctx.r26.s32, 14, xer);
	// blt cr6,0x827dd338
	if (cr6.lt) goto loc_827DD338;
	// li r28,14
	ctx.r28.s64 = 14;
	// b 0x827dd348
	goto loc_827DD348;
loc_827DD338:
	// cmpwi cr6,r26,0
	cr6.Compare<i32>(ctx.r26.s32, 0, xer);
	// mr r28,r26
	ctx.r28.u64 = ctx.r26.u64;
	// bgt cr6,0x827dd348
	if (cr6.gt) goto loc_827DD348;
	// li r28,0
	ctx.r28.s64 = 0;
loc_827DD348:
	// li r31,0
	ctx.r31.s64 = 0;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x827dd39c
	if (cr6.eq) goto loc_827DD39C;
loc_827DD354:
	// cmplwi cr6,r29,0
	cr6.Compare<u32>(ctx.r29.u32, 0, xer);
	// bne cr6,0x827dd37c
	if (!cr6.eq) goto loc_827DD37C;
	// lwz r7,12(r27)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x827DD36C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x827dd2c8
	if (cr6.eq) goto loc_827DD2C8;
	// lwz r30,0(r27)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// lwz r29,4(r27)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
loc_827DD37C:
	// lbz r6,0(r30)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// stbx r6,r31,r5
	REX_STORE_U8(ctx.r31.u32 + ctx.r5.u32, ctx.r6.u8);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmplw cr6,r31,r28
	cr6.Compare<u32>(ctx.r31.u32, ctx.r28.u32, xer);
	// blt cr6,0x827dd354
	if (cr6.lt) goto loc_827DD354;
loc_827DD39C:
	// lwz r11,420(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 420);
	// subf r31,r28,r26
	ctx.r31.u64 = ctx.r26.u64 - ctx.r28.u64;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// cmpwi cr6,r11,224
	cr6.Compare<i32>(ctx.r11.s32, 224, xer);
	// beq cr6,0x827dd3f8
	if (cr6.eq) goto loc_827DD3F8;
	// cmpwi cr6,r11,238
	cr6.Compare<i32>(ctx.r11.s32, 238, xer);
	// beq cr6,0x827dd3e4
	if (cr6.eq) goto loc_827DD3E4;
	// lwz r4,0(r25)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// li r11,68
	ctx.r11.s64 = 68;
	// stw r11,20(r4)
	REX_STORE_U32(ctx.r4.u32 + 20, ctx.r11.u32);
	// lwz r10,0(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// lwz r9,420(r25)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r25.u32 + 420);
	// stw r9,24(r10)
	REX_STORE_U32(ctx.r10.u32 + 24, ctx.r9.u32);
	// lwz r8,0(r25)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// lwz r7,0(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x827DD3E0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// b 0x827dd408
	goto loc_827DD408;
loc_827DD3E4:
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x827dd168
	ctx.lr = 0x827DD3F4;
	sub_827DD168(ctx, base);
	// b 0x827dd408
	goto loc_827DD408;
loc_827DD3F8:
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x827dce30
	ctx.lr = 0x827DD408;
	sub_827DCE30(ctx, base);
loc_827DD408:
	// cmpwi cr6,r31,0
	cr6.Compare<i32>(ctx.r31.s32, 0, xer);
	// stw r30,0(r27)
	REX_STORE_U32(ctx.r27.u32 + 0, ctx.r30.u32);
	// stw r29,4(r27)
	REX_STORE_U32(ctx.r27.u32 + 4, ctx.r29.u32);
	// ble cr6,0x827dd430
	if (!cr6.gt) goto loc_827DD430;
	// lwz r6,24(r25)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r25.u32 + 24);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// lwz r5,16(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 16);
	// mtctr r5
	ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x827DD430;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_827DD430:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827E83E8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCRegister reserved{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x827E83F0;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// li r28,0
	ctx.r28.s64 = 0;
	// addi r30,r11,-18608
	ctx.r30.s64 = ctx.r11.s64 + -18608;
	// mr r27,r28
	ctx.r27.u64 = ctx.r28.u64;
	// addi r8,r30,4
	ctx.r8.s64 = ctx.r30.s64 + 4;
	// li r31,1
	ctx.r31.s64 = 1;
loc_827E840C:
	// mfmsr r9
	ctx.r9.u64 = REX_CHECK_GLOBAL_LOCK();
	// mtmsrd r13,1
	ctx.msr = (ctx.r13.u32 & 0x8002) | (ctx.msr & ~0x8002);
	REX_ENTER_GLOBAL_LOCK();
	// lwarx r10,0,r8
	ea = ctx.r8.u32;
	reserved.u32 = *(u32*)REX_RAW_ADDR(ea);
	ctx.r10.u64 = __builtin_bswap32(reserved.u32);
	// cmpw cr6,r10,r28
	cr6.Compare<i32>(ctx.r10.s32, ctx.r28.s32, xer);
	// bne cr6,0x827e8460
	if (!cr6.eq) goto loc_827E8460;
	// stwcx. r31,0,r8
	ea = ctx.r8.u32;
	cr0.lt = 0;
	cr0.gt = 0;
	cr0.eq = reinterpret_cast<std::atomic<u32>*>(REX_RAW_ADDR(ea))->compare_exchange_strong(reserved.u32, __builtin_bswap32(ctx.r31.u32), std::memory_order_acq_rel, std::memory_order_acquire);
	// mtmsrd r9,1
	ctx.msr = (ctx.r9.u32 & 0x8002) | (ctx.msr & ~0x8002);
	REX_LEAVE_GLOBAL_LOCK();
	// bne 0x827e840c
	if (!cr0.eq) goto loc_827E840C;
	// b 0x827e8468
	goto loc_827E8468;
loc_827E8430:
	// li r3,1
	ctx.r3.s64 = 1;
	// bl 0x82791280
	ctx.lr = 0x827E8438;
	sub_82791280(ctx, base);
	// addi r8,r30,4
	ctx.r8.s64 = ctx.r30.s64 + 4;
loc_827E843C:
	// mfmsr r9
	ctx.r9.u64 = REX_CHECK_GLOBAL_LOCK();
	// mtmsrd r13,1
	ctx.msr = (ctx.r13.u32 & 0x8002) | (ctx.msr & ~0x8002);
	REX_ENTER_GLOBAL_LOCK();
	// lwarx r10,0,r8
	ea = ctx.r8.u32;
	reserved.u32 = *(u32*)REX_RAW_ADDR(ea);
	ctx.r10.u64 = __builtin_bswap32(reserved.u32);
	// cmpw cr6,r10,r28
	cr6.Compare<i32>(ctx.r10.s32, ctx.r28.s32, xer);
	// bne cr6,0x827e8460
	if (!cr6.eq) goto loc_827E8460;
	// stwcx. r31,0,r8
	ea = ctx.r8.u32;
	cr0.lt = 0;
	cr0.gt = 0;
	cr0.eq = reinterpret_cast<std::atomic<u32>*>(REX_RAW_ADDR(ea))->compare_exchange_strong(reserved.u32, __builtin_bswap32(ctx.r31.u32), std::memory_order_acq_rel, std::memory_order_acquire);
	// mtmsrd r9,1
	ctx.msr = (ctx.r9.u32 & 0x8002) | (ctx.msr & ~0x8002);
	REX_LEAVE_GLOBAL_LOCK();
	// bne 0x827e843c
	if (!cr0.eq) goto loc_827E843C;
	// b 0x827e8468
	goto loc_827E8468;
loc_827E8460:
	// stwcx. r10,0,r8
	ea = ctx.r8.u32;
	cr0.lt = 0;
	cr0.gt = 0;
	cr0.eq = reinterpret_cast<std::atomic<u32>*>(REX_RAW_ADDR(ea))->compare_exchange_strong(reserved.u32, __builtin_bswap32(ctx.r10.u32), std::memory_order_acq_rel, std::memory_order_acquire);
	// mtmsrd r9,1
	ctx.msr = (ctx.r9.u32 & 0x8002) | (ctx.msr & ~0x8002);
	REX_LEAVE_GLOBAL_LOCK();
loc_827E8468:
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// beq cr6,0x827e8430
	if (cr6.eq) goto loc_827E8430;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lis r29,-32073
	ctx.r29.s64 = -2101936128;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x827e8490
	if (!cr6.eq) goto loc_827E8490;
	// bl 0x82b5e97c
	ctx.lr = 0x827E8488;
	__imp__KeTlsAlloc(ctx, base);
	// stw r3,21864(r29)
	REX_STORE_U32(ctx.r29.u32 + 21864, ctx.r3.u32);
	// b 0x827e8494
	goto loc_827E8494;
loc_827E8490:
	// lwz r3,21864(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 21864);
loc_827E8494:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmpwi cr6,r3,-1
	cr6.Compare<i32>(ctx.r3.s32, -1, xer);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// bne cr6,0x827e84b4
	if (!cr6.eq) goto loc_827E84B4;
	// lis r27,-32768
	ctx.r27.s64 = -2147483648;
	// ori r27,r27,16389
	ctx.r27.u64 = ctx.r27.u64 | 16389;
	// b 0x827e8514
	goto loc_827E8514;
loc_827E84B4:
	// bl 0x82b5e95c
	ctx.lr = 0x827E84B8;
	__imp__KeTlsGetValue(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// bne 0x827e8508
	if (!cr0.eq) goto loc_827E8508;
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// li r3,24
	ctx.r3.s64 = 24;
	// bl 0x827930e0
	ctx.lr = 0x827E84CC;
	sub_827930E0(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// bne 0x827e84e0
	if (!cr0.eq) goto loc_827E84E0;
	// lis r27,-32761
	ctx.r27.s64 = -2147024896;
	// ori r27,r27,14
	ctx.r27.u64 = ctx.r27.u64 | 14;
	// b 0x827e8514
	goto loc_827E8514;
loc_827E84E0:
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// mr r9,r28
	ctx.r9.u64 = ctx.r28.u64;
	// li r10,6
	ctx.r10.s64 = 6;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_827E84F0:
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x827e84f0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_827E84F0;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r3,21864(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 21864);
	// bl 0x82b5e96c
	ctx.lr = 0x827E8508;
	__imp__KeTlsSetValue(ctx, base);
loc_827E8508:
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_827E8514:
	// addi r11,r30,4
	ctx.r11.s64 = ctx.r30.s64 + 4;
loc_827E8518:
	// mfmsr r9
	ctx.r9.u64 = REX_CHECK_GLOBAL_LOCK();
	// mtmsrd r13,1
	ctx.msr = (ctx.r13.u32 & 0x8002) | (ctx.msr & ~0x8002);
	REX_ENTER_GLOBAL_LOCK();
	// lwarx r10,0,r11
	ea = ctx.r11.u32;
	reserved.u32 = *(u32*)REX_RAW_ADDR(ea);
	ctx.r10.u64 = __builtin_bswap32(reserved.u32);
	// stwcx. r28,0,r11
	ea = ctx.r11.u32;
	cr0.lt = 0;
	cr0.gt = 0;
	cr0.eq = reinterpret_cast<std::atomic<u32>*>(REX_RAW_ADDR(ea))->compare_exchange_strong(reserved.u32, __builtin_bswap32(ctx.r28.u32), std::memory_order_acq_rel, std::memory_order_acquire);
	// mtmsrd r9,1
	ctx.msr = (ctx.r9.u32 & 0x8002) | (ctx.msr & ~0x8002);
	REX_LEAVE_GLOBAL_LOCK();
	// bne 0x827e8518
	if (!cr0.eq) goto loc_827E8518;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827F7BA0) {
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
	// addi r4,r10,7172
	ctx.r4.s64 = ctx.r10.s64 + 7172;
	// mr r5,r11
	ctx.r5.u64 = ctx.r11.u64;
	// bl 0x827f4850
	ctx.lr = 0x827F7BC4;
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

DEFINE_REX_FUNC(sub_827F9678) {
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
	// addi r4,r10,6664
	ctx.r4.s64 = ctx.r10.s64 + 6664;
	// mr r5,r11
	ctx.r5.u64 = ctx.r11.u64;
	// bl 0x827f4850
	ctx.lr = 0x827F969C;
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

DEFINE_REX_FUNC(sub_827FD670) {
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
	// addi r5,r11,17756
	ctx.r5.s64 = ctx.r11.s64 + 17756;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x827fd328
	ctx.lr = 0x827FD69C;
	sub_827FD328(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82812918
	ctx.lr = 0x827FD6A4;
	sub_82812918(ctx, base);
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

DEFINE_REX_FUNC(sub_827FE030) {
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
	// addi r5,r11,10692
	ctx.r5.s64 = ctx.r11.s64 + 10692;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x827fd328
	ctx.lr = 0x827FE05C;
	sub_827FD328(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82812c88
	ctx.lr = 0x827FE064;
	sub_82812C88(ctx, base);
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

DEFINE_REX_FUNC(sub_82804630) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82804638;
	__savegprlr_28(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r30,0
	ctx.r30.s64 = 0;
	// lwz r29,256(r4)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r4.u32 + 256);
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// clrlwi. r8,r11,12
	ctx.r8.u64 = ctx.r11.u32 & 0xFFFFF;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// beq 0x828046e8
	if (cr0.eq) goto loc_828046E8;
	// rotlwi r9,r29,0
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r29.u32, 0);
	// lwz r5,20(r4)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r4.u32 + 20);
	// rlwinm r7,r8,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r10,r8,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// li r11,0
	ctx.r11.s64 = 0;
	// lwz r9,8(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// add r6,r7,r9
	ctx.r6.u64 = ctx.r7.u64 + ctx.r9.u64;
	// add r7,r10,r9
	ctx.r7.u64 = ctx.r10.u64 + ctx.r9.u64;
loc_82804670:
	// lwzx r10,r11,r9
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// lwz r3,0(r7)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// rlwinm r28,r10,2,0,29
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r31,0(r6)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// rlwinm r3,r3,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// cmplw cr6,r10,r31
	cr6.Compare<u32>(ctx.r10.u32, ctx.r31.u32, xer);
	// lwzx r31,r28,r5
	ctx.r31.u64 = REX_LOAD_U32(ctx.r28.u32 + ctx.r5.u32);
	// lwzx r3,r3,r5
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r5.u32);
	// bne cr6,0x8280470c
	if (!cr6.eq) goto loc_8280470C;
	// lwz r28,8(r29)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// lwz r10,56(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 56);
	// lwzx r28,r28,r11
	ctx.r28.u64 = REX_LOAD_U32(ctx.r28.u32 + ctx.r11.u32);
	// cmplw cr6,r10,r28
	cr6.Compare<u32>(ctx.r10.u32, ctx.r28.u32, xer);
	// beq cr6,0x828046bc
	if (cr6.eq) goto loc_828046BC;
	// cmpwi cr6,r10,-1
	cr6.Compare<i32>(ctx.r10.s32, -1, xer);
	// beq cr6,0x8280470c
	if (cr6.eq) goto loc_8280470C;
	// lwz r28,56(r31)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 56);
	// cmplw cr6,r10,r28
	cr6.Compare<u32>(ctx.r10.u32, ctx.r28.u32, xer);
	// bne cr6,0x8280470c
	if (!cr6.eq) goto loc_8280470C;
loc_828046BC:
	// lwz r10,60(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 60);
	// lwz r3,60(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// xoris r10,r10,8
	ctx.r10.u64 = ctx.r10.u64 ^ 524288;
	// cmplw cr6,r10,r3
	cr6.Compare<u32>(ctx.r10.u32, ctx.r3.u32, xer);
	// bne cr6,0x8280470c
	if (!cr6.eq) goto loc_8280470C;
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// addi r6,r6,4
	ctx.r6.s64 = ctx.r6.s64 + 4;
	// cmplw cr6,r30,r8
	cr6.Compare<u32>(ctx.r30.u32, ctx.r8.u32, xer);
	// blt cr6,0x82804670
	if (cr6.lt) goto loc_82804670;
loc_828046E8:
	// mr r11,r8
	ctx.r11.u64 = ctx.r8.u64;
	// lwz r10,256(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 256);
	// li r9,7
	ctx.r9.s64 = 7;
	// li r3,0
	ctx.r3.s64 = 0;
	// rlwimi r11,r9,28,0,11
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 28) & 0xFFF00000) | (ctx.r11.u64 & 0xFFFFFFFF000FFFFF);
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,256(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 256);
	// stw r8,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r8.u32);
loc_82804708:
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_8280470C:
	// li r3,1
	ctx.r3.s64 = 1;
	// b 0x82804708
	goto loc_82804708;
}

DEFINE_REX_FUNC(sub_8280DBD8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8280DBE0;
	__savegprlr_28(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r28,0
	ctx.r28.s64 = 0;
	// lis r4,21317
	ctx.r4.s64 = 1397030912;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// ori r4,r4,21072
	ctx.r4.u64 = ctx.r4.u64 | 21072;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stw r28,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r28.u32);
	// bl 0x827e9470
	ctx.lr = 0x8280DC00;
	sub_827E9470(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8282a498
	ctx.lr = 0x8280DC08;
	sub_8282A498(ctx, base);
	// mr. r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r30.s32, 0, xer);
	// blt 0x8280dd30
	if (cr0.lt) goto loc_8280DD30;
	// lwz r3,224(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 224);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8280DC28;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr. r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r30.s32, 0, xer);
	// blt 0x8280dd30
	if (cr0.lt) goto loc_8280DD30;
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// bne cr6,0x8280dc88
	if (!cr6.eq) goto loc_8280DC88;
	// lwz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8280DC4C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,12(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8280DC68;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,1
	ctx.r6.s64 = 1;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x827e9520
	ctx.lr = 0x8280DC80;
	sub_827E9520(ctx, base);
	// mr. r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r30.s32, 0, xer);
	// blt 0x8280dd30
	if (cr0.lt) goto loc_8280DD30;
loc_8280DC88:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x827e9490
	ctx.lr = 0x8280DC90;
	sub_827E9490(ctx, base);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// cmplwi cr6,r29,32768
	cr6.Compare<u32>(ctx.r29.u32, 32768, xer);
	// bgt cr6,0x8280dd14
	if (cr6.gt) goto loc_8280DD14;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x8280c190
	ctx.lr = 0x8280DCA8;
	sub_8280C190(ctx, base);
	// mr. r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r30.s32, 0, xer);
	// blt 0x8280dd30
	if (cr0.lt) goto loc_8280DD30;
	// addi r11,r29,1
	ctx.r11.s64 = ctx.r29.s64 + 1;
	// lwz r9,272(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 272);
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r11,268(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 268);
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
	// addi r4,r11,4
	ctx.r4.s64 = ctx.r11.s64 + 4;
	// rlwinm r5,r9,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// bl 0x829ffc00
	ctx.lr = 0x8280DCD4;
	sub_829FFC00(ctx, base);
	// lwz r11,268(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 268);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// addi r4,r11,4
	ctx.r4.s64 = ctx.r11.s64 + 4;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x827e9708
	ctx.lr = 0x8280DCE8;
	sub_827E9708(ctx, base);
	// mr. r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r30.s32, 0, xer);
	// blt 0x8280dd30
	if (cr0.lt) goto loc_8280DD30;
	// lwz r11,272(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 272);
	// mr r30,r28
	ctx.r30.u64 = ctx.r28.u64;
	// lwz r10,288(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// add r11,r11,r29
	ctx.r11.u64 = ctx.r11.u64 + ctx.r29.u64;
	// add r10,r29,r10
	ctx.r10.u64 = ctx.r29.u64 + ctx.r10.u64;
	// stw r11,272(r31)
	REX_STORE_U32(ctx.r31.u32 + 272, ctx.r11.u32);
	// stw r10,288(r31)
	REX_STORE_U32(ctx.r31.u32 + 288, ctx.r10.u32);
	// stw r11,284(r31)
	REX_STORE_U32(ctx.r31.u32 + 284, ctx.r11.u32);
	// b 0x8280dd30
	goto loc_8280DD30;
loc_8280DD14:
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// li r5,4548
	ctx.r5.s64 = 4548;
	// addi r6,r11,20620
	ctx.r6.s64 = ctx.r11.s64 + 20620;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82829748
	ctx.lr = 0x8280DD28;
	sub_82829748(ctx, base);
	// lis r30,-32768
	ctx.r30.s64 = -2147483648;
	// ori r30,r30,16389
	ctx.r30.u64 = ctx.r30.u64 | 16389;
loc_8280DD30:
	// lwz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x8280dd50
	if (cr6.eq) goto loc_8280DD50;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8280DD4C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// stw r28,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r28.u32);
loc_8280DD50:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x827e94a8
	ctx.lr = 0x8280DD58;
	sub_827E94A8(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828183E0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x828183E8;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// li r3,116
	ctx.r3.s64 = 116;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x828174f8
	ctx.lr = 0x828183FC;
	sub_828174F8(ctx, base);
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq 0x82818410
	if (cr0.eq) goto loc_82818410;
	// bl 0x82816e00
	ctx.lr = 0x82818408;
	sub_82816E00(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// b 0x82818414
	goto loc_82818414;
loc_82818410:
	// li r31,0
	ctx.r31.s64 = 0;
loc_82818414:
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// bne cr6,0x82818424
	if (!cr6.eq) goto loc_82818424;
loc_8281841C:
	// li r3,-1
	ctx.r3.s64 = -1;
	// b 0x82818458
	goto loc_82818458;
loc_82818424:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828178b0
	ctx.lr = 0x82818430;
	sub_828178B0(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// bge 0x8281844c
	if (!cr0.lt) goto loc_8281844C;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82553fb8
	ctx.lr = 0x82818440;
	sub_82553FB8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82817550
	ctx.lr = 0x82818448;
	sub_82817550(ctx, base);
	// b 0x8281841c
	goto loc_8281841C;
loc_8281844C:
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82818030
	ctx.lr = 0x82818458;
	sub_82818030(ctx, base);
loc_82818458:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8281C250) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	// lwz r9,20(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// rlwinm r11,r4,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r10,16(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// lwzx r11,r11,r9
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r9,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
	// stw r5,72(r11)
	REX_STORE_U32(ctx.r11.u32 + 72, ctx.r5.u32);
	// lwz r10,32(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 32);
	// cmplwi r10,0
	cr0.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq 0x8281c2b8
	if (cr0.eq) goto loc_8281C2B8;
	// lwz r9,12(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r8,16(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// add r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 + ctx.r8.u64;
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r8,r9,r10
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
	// cmpwi cr6,r8,-1
	cr6.Compare<i32>(ctx.r8.s32, -1, xer);
	// beq cr6,0x8281c2b4
	if (cr6.eq) goto loc_8281C2B4;
	// stw r8,76(r11)
	REX_STORE_U32(ctx.r11.u32 + 76, ctx.r8.u32);
	// lwzx r8,r9,r10
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
	// lwz r7,20(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// rlwinm r8,r8,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r8,r8,r7
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r7.u32);
	// stw r4,80(r8)
	REX_STORE_U32(ctx.r8.u32 + 80, ctx.r4.u32);
loc_8281C2B4:
	// stwx r4,r9,r10
	REX_STORE_U32(ctx.r9.u32 + ctx.r10.u32, ctx.r4.u32);
loc_8281C2B8:
	// lwz r4,20(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmpwi cr6,r4,-1
	cr6.Compare<i32>(ctx.r4.s32, -1, xer);
	// beqlr cr6
	if (cr6.eq) return;
	// b 0x8281c1b0
	REX_MUSTTAIL return sub_8281C1B0(ctx, base);
}

DEFINE_REX_FUNC(sub_82827D00) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dd0
	ctx.lr = 0x82827D08;
	__savegprlr_18(ctx, base);
	// stwu r1,-272(r1)
	ea = -272 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// li r21,0
	ctx.r21.s64 = 0;
	// mr r28,r21
	ctx.r28.u64 = ctx.r21.u64;
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x82827d60
	if (!cr6.gt) goto loc_82827D60;
	// lwz r9,16(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// rotlwi r8,r11,0
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
loc_82827D2C:
	// lwz r10,0(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// lwz r11,4(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// rlwinm. r7,r11,0,23,23
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x100;
	cr0.Compare<i32>(ctx.r7.s32, 0, xer);
	// beq 0x82827d54
	if (cr0.eq) goto loc_82827D54;
	// rlwinm. r7,r11,0,21,21
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x400;
	cr0.Compare<i32>(ctx.r7.s32, 0, xer);
	// bne 0x82827d4c
	if (!cr0.eq) goto loc_82827D4C;
	// rlwinm. r11,r11,0,20,20
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x800;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82827d54
	if (cr0.eq) goto loc_82827D54;
loc_82827D4C:
	// lwz r11,8(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// add r28,r11,r28
	ctx.r28.u64 = ctx.r11.u64 + ctx.r28.u64;
loc_82827D54:
	// addic. r8,r8,-1
	xer.ca = ctx.r8.u32 > 0;
	ctx.r8.s64 = ctx.r8.s64 + -1;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bne 0x82827d2c
	if (!cr0.eq) goto loc_82827D2C;
loc_82827D60:
	// lwz r11,12(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// rlwinm r11,r11,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r11,r11,r28
	ctx.r11.u64 = ctx.r11.u64 + ctx.r28.u64;
	// rlwinm r31,r11,4,0,27
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827930e0
	ctx.lr = 0x82827D7C;
	sub_827930E0(ctx, base);
	// mr. r20,r3
	ctx.r20.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r20.s32, 0, xer);
	// bne 0x82827d90
	if (!cr0.eq) goto loc_82827D90;
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,14
	ctx.r3.u64 = ctx.r3.u64 | 14;
	// b 0x82828544
	goto loc_82828544;
loc_82827D90:
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// li r4,255
	ctx.r4.s64 = 255;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82a03370
	ctx.lr = 0x82827DA0;
	sub_82A03370(ctx, base);
	// lwz r10,8(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// mr r18,r21
	ctx.r18.u64 = ctx.r21.u64;
	// mr r11,r21
	ctx.r11.u64 = ctx.r21.u64;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// ble cr6,0x82827ddc
	if (!cr6.gt) goto loc_82827DDC;
	// mr r10,r21
	ctx.r10.u64 = ctx.r21.u64;
loc_82827DB8:
	// lwz r8,20(r29)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lwzx r8,r10,r8
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// stw r9,48(r8)
	REX_STORE_U32(ctx.r8.u32 + 48, ctx.r9.u32);
	// lwz r9,8(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// cmplw cr6,r11,r9
	cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, xer);
	// blt cr6,0x82827db8
	if (cr6.lt) goto loc_82827DB8;
loc_82827DDC:
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// mr r31,r21
	ctx.r31.u64 = ctx.r21.u64;
	// li r19,1
	ctx.r19.s64 = 1;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x82827fc4
	if (!cr6.gt) goto loc_82827FC4;
	// mr r30,r21
	ctx.r30.u64 = ctx.r21.u64;
loc_82827DF4:
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// lwzx r11,r30,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r11.u32);
	// lwz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm. r11,r4,0,23,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x100;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82827fa0
	if (cr0.eq) goto loc_82827FA0;
	// rlwinm. r11,r4,0,21,21
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x400;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82827e18
	if (!cr0.eq) goto loc_82827E18;
	// rlwinm. r11,r4,0,20,20
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x800;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82827fa0
	if (cr0.eq) goto loc_82827FA0;
loc_82827E18:
	// mr r3,r21
	ctx.r3.u64 = ctx.r21.u64;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x82827ec4
	if (cr6.eq) goto loc_82827EC4;
	// lwz r5,8(r29)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
loc_82827E28:
	// mr r7,r21
	ctx.r7.u64 = ctx.r21.u64;
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x82827eb0
	if (cr6.eq) goto loc_82827EB0;
	// lwz r6,20(r29)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// mr r8,r6
	ctx.r8.u64 = ctx.r6.u64;
loc_82827E3C:
	// lwz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplw cr6,r10,r31
	cr6.Compare<u32>(ctx.r10.u32, ctx.r31.u32, xer);
	// bne cr6,0x82827e9c
	if (!cr6.eq) goto loc_82827E9C;
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmpwi cr6,r10,-1
	cr6.Compare<i32>(ctx.r10.s32, -1, xer);
	// bne cr6,0x82827e9c
	if (!cr6.eq) goto loc_82827E9C;
	// lwz r10,12(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r9,16(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// add r10,r10,r3
	ctx.r10.u64 = ctx.r10.u64 + ctx.r3.u64;
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r10,r20
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r20.u32);
	// cmpwi cr6,r10,-1
	cr6.Compare<i32>(ctx.r10.s32, -1, xer);
	// beq cr6,0x82827e9c
	if (cr6.eq) goto loc_82827E9C;
	// rlwinm. r9,r4,0,20,20
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x800;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// bne 0x82827eb0
	if (!cr0.eq) goto loc_82827EB0;
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lfd f0,32(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + 32);
	// lwzx r11,r10,r6
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r6.u32);
	// lfd f13,32(r11)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r11.u32 + 32);
	// fcmpu cr6,f0,f13
	ctx.fpscr.DisableFlushMode();
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x82827eb0
	if (!cr6.eq) goto loc_82827EB0;
loc_82827E9C:
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// addi r7,r7,1
	ctx.r7.s64 = ctx.r7.s64 + 1;
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// cmplw cr6,r7,r11
	cr6.Compare<u32>(ctx.r7.u32, ctx.r11.u32, xer);
	// blt cr6,0x82827e3c
	if (cr6.lt) goto loc_82827E3C;
loc_82827EB0:
	// cmplw cr6,r7,r5
	cr6.Compare<u32>(ctx.r7.u32, ctx.r5.u32, xer);
	// beq cr6,0x82827ec4
	if (cr6.eq) goto loc_82827EC4;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// cmplw cr6,r3,r28
	cr6.Compare<u32>(ctx.r3.u32, ctx.r28.u32, xer);
	// blt cr6,0x82827e28
	if (cr6.lt) goto loc_82827E28;
loc_82827EC4:
	// rlwinm. r11,r4,0,20,20
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x800;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x82827fa0
	if (!cr6.gt) goto loc_82827FA0;
	// mr r7,r21
	ctx.r7.u64 = ctx.r21.u64;
	// bne 0x82827f5c
	if (!cr0.eq) goto loc_82827F5C;
loc_82827EE0:
	// lwz r11,20(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// lwzx r11,r7,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r11.u32);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplw cr6,r10,r31
	cr6.Compare<u32>(ctx.r10.u32, ctx.r31.u32, xer);
	// bne cr6,0x82827f44
	if (!cr6.eq) goto loc_82827F44;
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmpwi cr6,r10,-1
	cr6.Compare<i32>(ctx.r10.s32, -1, xer);
	// lwz r10,12(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// add r10,r10,r3
	ctx.r10.u64 = ctx.r10.u64 + ctx.r3.u64;
	// stw r10,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// bne cr6,0x82827f44
	if (!cr6.eq) goto loc_82827F44;
	// lwz r9,16(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r10,r20
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r20.u32);
	// cmpwi cr6,r9,-1
	cr6.Compare<i32>(ctx.r9.s32, -1, xer);
	// bne cr6,0x82827f30
	if (!cr6.eq) goto loc_82827F30;
	// stwx r8,r10,r20
	REX_STORE_U32(ctx.r10.u32 + ctx.r20.u32, ctx.r8.u32);
	// b 0x82827f44
	goto loc_82827F44;
loc_82827F30:
	// lwz r9,116(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 116);
	// mr r18,r19
	ctx.r18.u64 = ctx.r19.u64;
	// stw r9,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r9.u32);
	// lwzx r10,r10,r20
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r20.u32);
	// stw r10,48(r11)
	REX_STORE_U32(ctx.r11.u32 + 48, ctx.r10.u32);
loc_82827F44:
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// cmplw cr6,r8,r11
	cr6.Compare<u32>(ctx.r8.u32, ctx.r11.u32, xer);
	// blt cr6,0x82827ee0
	if (cr6.lt) goto loc_82827EE0;
	// b 0x82827fa0
	goto loc_82827FA0;
loc_82827F5C:
	// lwz r11,20(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// lwzx r11,r7,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r11.u32);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplw cr6,r10,r31
	cr6.Compare<u32>(ctx.r10.u32, ctx.r31.u32, xer);
	// bne cr6,0x82827f8c
	if (!cr6.eq) goto loc_82827F8C;
	// lwz r9,12(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// add r11,r9,r3
	ctx.r11.u64 = ctx.r9.u64 + ctx.r3.u64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// stwx r8,r11,r20
	REX_STORE_U32(ctx.r11.u32 + ctx.r20.u32, ctx.r8.u32);
loc_82827F8C:
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// cmplw cr6,r8,r11
	cr6.Compare<u32>(ctx.r8.u32, ctx.r11.u32, xer);
	// blt cr6,0x82827f5c
	if (cr6.lt) goto loc_82827F5C;
loc_82827FA0:
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// cmplw cr6,r31,r11
	cr6.Compare<u32>(ctx.r31.u32, ctx.r11.u32, xer);
	// blt cr6,0x82827df4
	if (cr6.lt) goto loc_82827DF4;
	// cmpwi cr6,r18,0
	cr6.Compare<i32>(ctx.r18.s32, 0, xer);
	// beq cr6,0x82827fc4
	if (cr6.eq) goto loc_82827FC4;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x828213f0
	ctx.lr = 0x82827FC4;
	sub_828213F0(ctx, base);
loc_82827FC4:
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
	// li r22,-1
	ctx.r22.s64 = -1;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x82828030
	if (!cr6.gt) goto loc_82828030;
	// mr r9,r21
	ctx.r9.u64 = ctx.r21.u64;
loc_82827FDC:
	// lwz r11,20(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// lwz r10,16(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// lwzx r11,r9,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm r7,r7,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r7,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r10.u32);
	// lwz r10,4(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// rlwinm. r7,r10,0,23,23
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x100;
	cr0.Compare<i32>(ctx.r7.s32, 0, xer);
	// beq 0x8282801c
	if (cr0.eq) goto loc_8282801C;
	// rlwinm. r7,r10,0,21,21
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x400;
	cr0.Compare<i32>(ctx.r7.s32, 0, xer);
	// bne 0x8282801c
	if (!cr0.eq) goto loc_8282801C;
	// rlwinm. r10,r10,0,20,20
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x800;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// bne 0x8282801c
	if (!cr0.eq) goto loc_8282801C;
	// stw r22,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r22.u32);
	// lwz r10,120(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 120);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
loc_8282801C:
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// cmplw cr6,r8,r11
	cr6.Compare<u32>(ctx.r8.u32, ctx.r11.u32, xer);
	// blt cr6,0x82827fdc
	if (cr6.lt) goto loc_82827FDC;
loc_82828030:
	// lwz r11,12(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// mr r23,r21
	ctx.r23.u64 = ctx.r21.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x828283c4
	if (!cr6.gt) goto loc_828283C4;
	// mr r24,r21
	ctx.r24.u64 = ctx.r21.u64;
	// li r25,-1
	ctx.r25.s64 = -1;
loc_82828048:
	// lwz r11,24(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 24);
	// lwzx r26,r24,r11
	ctx.r26.u64 = REX_LOAD_U32(ctx.r24.u32 + ctx.r11.u32);
	// lwz r11,0(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// rlwinm. r11,r11,0,0,11
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFF00000;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x828283b0
	if (cr0.eq) goto loc_828283B0;
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// std r25,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r25.u64);
	// mr r31,r21
	ctx.r31.u64 = ctx.r21.u64;
	// std r21,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r21.u64);
	// mr r27,r21
	ctx.r27.u64 = ctx.r21.u64;
	// std r25,8(r11)
	REX_STORE_U64(ctx.r11.u32 + 8, ctx.r25.u64);
	// mr r28,r21
	ctx.r28.u64 = ctx.r21.u64;
	// std r21,8(r10)
	REX_STORE_U64(ctx.r10.u32 + 8, ctx.r21.u64);
	// bl 0x82816e78
	ctx.lr = 0x82828090;
	sub_82816E78(ctx, base);
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq 0x82828210
	if (cr0.eq) goto loc_82828210;
	// addi r30,r1,128
	ctx.r30.s64 = ctx.r1.s64 + 128;
loc_8282809C:
	// lwz r8,84(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// lwz r5,20(r29)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// lwz r10,120(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 120);
	// lwz r11,0(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r11,r5
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r5.u32);
	// lwz r11,4(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// cmplw cr6,r10,r11
	cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, xer);
	// bne cr6,0x828281e8
	if (!cr6.eq) goto loc_828281E8;
	// lwz r11,8(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// cmpwi cr6,r11,-1
	cr6.Compare<i32>(ctx.r11.s32, -1, xer);
	// bne cr6,0x828281e8
	if (!cr6.eq) goto loc_828281E8;
	// lwz r11,108(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 108);
	// mr r10,r19
	ctx.r10.u64 = ctx.r19.u64;
	// cmplwi cr6,r3,1
	cr6.Compare<u32>(ctx.r3.u32, 1, xer);
	// not r11,r11
	ctx.r11.u64 = ~ctx.r11.u64;
	// rlwinm r11,r11,4,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0x1;
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// ble cr6,0x82828128
	if (!cr6.gt) goto loc_82828128;
	// addi r11,r8,4
	ctx.r11.s64 = ctx.r8.s64 + 4;
loc_828280EC:
	// lwz r7,0(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmpwi cr6,r7,0
	cr6.Compare<i32>(ctx.r7.s32, 0, xer);
	// beq cr6,0x82828128
	if (cr6.eq) goto loc_82828128;
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lfd f0,32(r9)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r9.u32 + 32);
	// rlwinm r7,r7,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r7,r7,r5
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r5.u32);
	// lfd f13,32(r7)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r7.u32 + 32);
	// fcmpu cr6,f0,f13
	ctx.fpscr.DisableFlushMode();
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// beq cr6,0x82828118
	if (cr6.eq) goto loc_82828118;
	// stw r21,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r21.u32);
loc_82828118:
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r10,r3
	cr6.Compare<u32>(ctx.r10.u32, ctx.r3.u32, xer);
	// blt cr6,0x828280ec
	if (cr6.lt) goto loc_828280EC;
loc_82828128:
	// mr r7,r21
	ctx.r7.u64 = ctx.r21.u64;
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x828281e0
	if (cr6.eq) goto loc_828281E0;
	// rlwinm r11,r31,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
loc_82828140:
	// lwz r9,0(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// mr r11,r21
	ctx.r11.u64 = ctx.r21.u64;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// rlwinm r10,r9,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r10,r5
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r5.u32);
	// beq cr6,0x82828190
	if (cr6.eq) goto loc_82828190;
	// lfd f0,32(r10)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r10.u32 + 32);
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
loc_82828160:
	// lwz r4,0(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// rlwinm r4,r4,2,0,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r4,r4,r5
	ctx.r4.u64 = REX_LOAD_U32(ctx.r4.u32 + ctx.r5.u32);
	// lfd f13,32(r4)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r4.u32 + 32);
	// fcmpu cr6,f13,f0
	ctx.fpscr.DisableFlushMode();
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// beq cr6,0x82828188
	if (cr6.eq) goto loc_82828188;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// cmplw cr6,r11,r31
	cr6.Compare<u32>(ctx.r11.u32, ctx.r31.u32, xer);
	// blt cr6,0x82828160
	if (cr6.lt) goto loc_82828160;
loc_82828188:
	// cmplwi cr6,r11,4
	cr6.Compare<u32>(ctx.r11.u32, 4, xer);
	// beq cr6,0x828281dc
	if (cr6.eq) goto loc_828281DC;
loc_82828190:
	// cmplw cr6,r11,r31
	cr6.Compare<u32>(ctx.r11.u32, ctx.r31.u32, xer);
	// bne cr6,0x828281a4
	if (!cr6.eq) goto loc_828281A4;
	// stw r9,0(r6)
	REX_STORE_U32(ctx.r6.u32 + 0, ctx.r9.u32);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// addi r6,r6,4
	ctx.r6.s64 = ctx.r6.s64 + 4;
loc_828281A4:
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// bne cr6,0x828281c8
	if (!cr6.eq) goto loc_828281C8;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// slw r9,r19,r7
	ctx.r9.u64 = ctx.r7.u8 & 0x20 ? 0 : (ctx.r19.u32 << (ctx.r7.u8 & 0x3F));
	// lwzx r4,r11,r10
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// or r9,r9,r4
	ctx.r9.u64 = ctx.r9.u64 | ctx.r4.u64;
	// stwx r9,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r9.u32);
loc_828281C8:
	// addi r7,r7,1
	ctx.r7.s64 = ctx.r7.s64 + 1;
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// cmplw cr6,r7,r3
	cr6.Compare<u32>(ctx.r7.u32, ctx.r3.u32, xer);
	// blt cr6,0x82828140
	if (cr6.lt) goto loc_82828140;
	// b 0x828281e0
	goto loc_828281E0;
loc_828281DC:
	// mr r27,r19
	ctx.r27.u64 = ctx.r19.u64;
loc_828281E0:
	// cmpwi cr6,r27,0
	cr6.Compare<i32>(ctx.r27.s32, 0, xer);
	// bne cr6,0x8282829c
	if (!cr6.eq) goto loc_8282829C;
loc_828281E8:
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// bl 0x82816e78
	ctx.lr = 0x82828200;
	sub_82816E78(ctx, base);
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// bne 0x8282809c
	if (!cr0.eq) goto loc_8282809C;
	// cmpwi cr6,r27,0
	cr6.Compare<i32>(ctx.r27.s32, 0, xer);
	// bne cr6,0x8282829c
	if (!cr6.eq) goto loc_8282829C;
loc_82828210:
	// addi r6,r1,112
	ctx.r6.s64 = ctx.r1.s64 + 112;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// mr r4,r20
	ctx.r4.u64 = ctx.r20.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8281b438
	ctx.lr = 0x82828224;
	sub_8281B438(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// blt 0x8282829c
	if (cr0.lt) goto loc_8282829C;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r31,r21
	ctx.r31.u64 = ctx.r21.u64;
	// b 0x82828280
	goto loc_82828280;
loc_82828238:
	// lwz r5,88(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r10,20(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// lwz r9,120(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 120);
	// lwz r11,0(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplw cr6,r9,r10
	cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, xer);
	// bne cr6,0x82828278
	if (!cr6.eq) goto loc_82828278;
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmpwi cr6,r11,-1
	cr6.Compare<i32>(ctx.r11.s32, -1, xer);
	// bne cr6,0x82828278
	if (!cr6.eq) goto loc_82828278;
	// mr r6,r3
	ctx.r6.u64 = ctx.r3.u64;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8281b258
	ctx.lr = 0x82828278;
	sub_8281B258(ctx, base);
loc_82828278:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
loc_82828280:
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x82816e78
	ctx.lr = 0x8282828C;
	sub_82816E78(ctx, base);
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// bne 0x82828238
	if (!cr0.eq) goto loc_82828238;
	// mr r18,r19
	ctx.r18.u64 = ctx.r19.u64;
	// b 0x828283b0
	goto loc_828283B0;
loc_8282829C:
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r28,r21
	ctx.r28.u64 = ctx.r21.u64;
	// b 0x8282839c
	goto loc_8282839C;
loc_828282A8:
	// lwz r4,80(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lwz r10,20(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// lwz r9,120(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 120);
	// lwz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplw cr6,r9,r10
	cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, xer);
	// bne cr6,0x82828394
	if (!cr6.eq) goto loc_82828394;
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmpwi cr6,r11,-1
	cr6.Compare<i32>(ctx.r11.s32, -1, xer);
	// bne cr6,0x82828394
	if (!cr6.eq) goto loc_82828394;
	// mr r30,r21
	ctx.r30.u64 = ctx.r21.u64;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x82828310
	if (cr6.eq) goto loc_82828310;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// rlwinm r5,r31,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a03290
	ctx.lr = 0x828282F0;
	sub_82A03290(ctx, base);
	// mr r11,r21
	ctx.r11.u64 = ctx.r21.u64;
loc_828282F4:
	// slw r9,r19,r30
	ctx.r9.u64 = ctx.r30.u8 & 0x20 ? 0 : (ctx.r19.u32 << (ctx.r30.u8 & 0x3F));
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplw cr6,r30,r31
	cr6.Compare<u32>(ctx.r30.u32, ctx.r31.u32, xer);
	// stwx r9,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// blt cr6,0x828282f4
	if (cr6.lt) goto loc_828282F4;
loc_82828310:
	// cmplwi cr6,r31,4
	cr6.Compare<u32>(ctx.r31.u32, 4, xer);
	// bge cr6,0x8282836c
	if (!cr6.lt) goto loc_8282836C;
	// subfic r10,r31,4
	xer.ca = ctx.r31.u32 <= 4;
	ctx.r10.u64 = static_cast<u64>(4) - ctx.r31.u64;
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r11,r31,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// add r8,r11,r9
	ctx.r8.u64 = ctx.r11.u64 + ctx.r9.u64;
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// rlwinm. r9,r10,30,2,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 30) & 0x3FFFFFFF;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq 0x82828350
	if (cr0.eq) goto loc_82828350;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82828344:
	// stw r6,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r6.u32);
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// bdnz 0x82828344
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82828344;
loc_82828350:
	// rlwinm. r10,r10,30,2,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 30) & 0x3FFFFFFF;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// mr r9,r22
	ctx.r9.u64 = ctx.r22.u64;
	// beq 0x8282836c
	if (cr0.eq) goto loc_8282836C;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_82828360:
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x82828360
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82828360;
loc_8282836C:
	// addi r6,r1,112
	ctx.r6.s64 = ctx.r1.s64 + 112;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// mr r4,r20
	ctx.r4.u64 = ctx.r20.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8281b438
	ctx.lr = 0x82828380;
	sub_8281B438(ctx, base);
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// lwz r5,80(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8281b258
	ctx.lr = 0x82828394;
	sub_8281B258(ctx, base);
loc_82828394:
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
loc_8282839C:
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x82816e78
	ctx.lr = 0x828283A8;
	sub_82816E78(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	cr0.Compare<i32>(ctx.r31.s32, 0, xer);
	// bne 0x828282a8
	if (!cr0.eq) goto loc_828282A8;
loc_828283B0:
	// lwz r11,12(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// addi r24,r24,4
	ctx.r24.s64 = ctx.r24.s64 + 4;
	// cmplw cr6,r23,r11
	cr6.Compare<u32>(ctx.r23.u32, ctx.r11.u32, xer);
	// blt cr6,0x82828048
	if (cr6.lt) goto loc_82828048;
loc_828283C4:
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// mr r7,r21
	ctx.r7.u64 = ctx.r21.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x8282845c
	if (!cr6.gt) goto loc_8282845C;
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
loc_828283DC:
	// lwz r11,20(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// lwz r5,16(r29)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// lwz r9,120(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 120);
	// lwzx r10,r8,r11
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r11.u32);
	// lwz r11,4(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// rlwinm r4,r11,2,0,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// cmplw cr6,r9,r11
	cr6.Compare<u32>(ctx.r9.u32, ctx.r11.u32, xer);
	// lwzx r11,r4,r5
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + ctx.r5.u32);
	// bne cr6,0x82828418
	if (!cr6.eq) goto loc_82828418;
	// lwz r5,12(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// cmpwi cr6,r5,-1
	cr6.Compare<i32>(ctx.r5.s32, -1, xer);
	// bne cr6,0x82828418
	if (!cr6.eq) goto loc_82828418;
	// lwz r11,116(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 116);
	// stw r11,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r11.u32);
	// b 0x82828448
	goto loc_82828448;
loc_82828418:
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm. r5,r11,0,23,23
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x100;
	cr0.Compare<i32>(ctx.r5.s32, 0, xer);
	// beq 0x82828448
	if (cr0.eq) goto loc_82828448;
	// rlwinm. r5,r11,0,25,25
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x40;
	cr0.Compare<i32>(ctx.r5.s32, 0, xer);
	// beq 0x82828448
	if (cr0.eq) goto loc_82828448;
	// rlwinm. r11,r11,0,20,20
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x800;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82828448
	if (!cr0.eq) goto loc_82828448;
	// lwz r11,8(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// stw r9,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r9.u32);
	// cmpwi cr6,r11,-1
	cr6.Compare<i32>(ctx.r11.s32, -1, xer);
	// beq cr6,0x82828448
	if (cr6.eq) goto loc_82828448;
	// mr r6,r19
	ctx.r6.u64 = ctx.r19.u64;
loc_82828448:
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// addi r7,r7,1
	ctx.r7.s64 = ctx.r7.s64 + 1;
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// cmplw cr6,r7,r11
	cr6.Compare<u32>(ctx.r7.u32, ctx.r11.u32, xer);
	// blt cr6,0x828283dc
	if (cr6.lt) goto loc_828283DC;
loc_8282845C:
	// lwz r11,120(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 120);
	// cmpwi cr6,r6,0
	cr6.Compare<i32>(ctx.r6.s32, 0, xer);
	// lwz r10,16(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// ori r10,r10,64
	ctx.r10.u64 = ctx.r10.u64 | 64;
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// beq cr6,0x8282849c
	if (cr6.eq) goto loc_8282849C;
	// lwz r11,120(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 120);
	// lwz r10,16(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// ori r10,r10,1024
	ctx.r10.u64 = ctx.r10.u64 | 1024;
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
loc_8282849C:
	// lwz r11,120(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 120);
	// mr r8,r21
	ctx.r8.u64 = ctx.r21.u64;
	// lwz r10,16(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// stw r21,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r21.u32);
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x82828520
	if (!cr6.gt) goto loc_82828520;
	// mr r9,r21
	ctx.r9.u64 = ctx.r21.u64;
loc_828284C4:
	// lwz r11,20(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// lwz r10,120(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 120);
	// lwzx r11,r9,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplw cr6,r10,r7
	cr6.Compare<u32>(ctx.r10.u32, ctx.r7.u32, xer);
	// bne cr6,0x8282850c
	if (!cr6.eq) goto loc_8282850C;
	// lwz r7,8(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmpwi cr6,r7,-1
	cr6.Compare<i32>(ctx.r7.s32, -1, xer);
	// bne cr6,0x8282850c
	if (!cr6.eq) goto loc_8282850C;
	// lwz r7,16(r29)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwzx r10,r10,r7
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r7.u32);
	// lwz r7,8(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// cmplw cr6,r7,r11
	cr6.Compare<u32>(ctx.r7.u32, ctx.r11.u32, xer);
	// bgt cr6,0x8282850c
	if (cr6.gt) goto loc_8282850C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
loc_8282850C:
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// cmplw cr6,r8,r11
	cr6.Compare<u32>(ctx.r8.u32, ctx.r11.u32, xer);
	// blt cr6,0x828284c4
	if (cr6.lt) goto loc_828284C4;
loc_82828520:
	// cmpwi cr6,r18,0
	cr6.Compare<i32>(ctx.r18.s32, 0, xer);
	// beq cr6,0x82828530
	if (cr6.eq) goto loc_82828530;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82822788
	ctx.lr = 0x82828530;
	sub_82822788(ctx, base);
loc_82828530:
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// stw r19,220(r29)
	REX_STORE_U32(ctx.r29.u32 + 220, ctx.r19.u32);
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82793178
	ctx.lr = 0x82828540;
	sub_82793178(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
loc_82828544:
	// addi r1,r1,272
	ctx.r1.s64 = ctx.r1.s64 + 272;
	// b 0x82a02e20
	__restgprlr_18(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8287F600) {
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
	// lwz r11,204(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 204);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// lwz r11,196(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 196);
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// bl 0x8287f170
	ctx.lr = 0x8287F620;
	sub_8287F170(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82880D28) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82880D30;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// rlwinm r29,r30,27,5,31
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 27) & 0x7FFFFFF;
	// cmplwi cr6,r29,8
	cr6.Compare<u32>(ctx.r29.u32, 8, xer);
	// blt cr6,0x82880d6c
	if (cr6.lt) goto loc_82880D6C;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,911
	ctx.r7.s64 = 911;
	// addi r6,r11,20904
	ctx.r6.s64 = ctx.r11.s64 + 20904;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r5,r11,20840
	ctx.r5.s64 = ctx.r11.s64 + 20840;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r4,r11,20808
	ctx.r4.s64 = ctx.r11.s64 + 20808;
	// bl 0x82892670
	ctx.lr = 0x82880D6C;
	sub_82892670(ctx, base);
loc_82880D6C:
	// li r9,1
	ctx.r9.s64 = 1;
	// clrlwi r10,r30,27
	ctx.r10.u64 = ctx.r30.u32 & 0x1F;
	// rlwinm r11,r29,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// slw r10,r9,r10
	ctx.r10.u64 = ctx.r10.u8 & 0x20 ? 0 : (ctx.r9.u32 << (ctx.r10.u8 & 0x3F));
	// lwzx r9,r11,r31
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	// or r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 | ctx.r9.u64;
	// stwx r10,r11,r31
	REX_STORE_U32(ctx.r11.u32 + ctx.r31.u32, ctx.r10.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82882CC0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82882CC8;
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
	// li r3,0
	ctx.r3.s64 = 0;
loc_82882CDC:
	// cmplwi cr6,r29,0
	cr6.Compare<u32>(ctx.r29.u32, 0, xer);
	// beq cr6,0x82882d2c
	if (cr6.eq) goto loc_82882D2C;
	// lbz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplwi cr6,r11,10
	cr6.Compare<u32>(ctx.r11.u32, 10, xer);
	// beq cr6,0x82882d1c
	if (cr6.eq) goto loc_82882D1C;
	// lhz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r31.u32 + 8);
	// add r10,r10,r31
	ctx.r10.u64 = ctx.r10.u64 + ctx.r31.u64;
	// stb r11,16(r10)
	REX_STORE_U8(ctx.r10.u32 + 16, ctx.r11.u8);
	// lhz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// clrlwi r11,r11,16
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFF;
	// cmplwi cr6,r11,511
	cr6.Compare<u32>(ctx.r11.u32, 511, xer);
	// sth r11,8(r31)
	REX_STORE_U16(ctx.r31.u32 + 8, ctx.r11.u16);
	// blt cr6,0x82882d24
	if (cr6.lt) goto loc_82882D24;
loc_82882D1C:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82882c50
	ctx.lr = 0x82882D24;
	sub_82882C50(ctx, base);
loc_82882D24:
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bge cr6,0x82882cdc
	if (!cr6.lt) goto loc_82882CDC;
loc_82882D2C:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828869C8) {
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
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// lis r4,9351
	ctx.r4.s64 = 612827136;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lwz r31,232(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 232);
	// bl 0x827930e0
	ctx.lr = 0x828869F0;
	sub_827930E0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// stw r30,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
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

DEFINE_REX_FUNC(sub_82889A20) {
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
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// lwz r11,20(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// lwz r31,232(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 232);
	// addi r11,r11,27
	ctx.r11.s64 = ctx.r11.s64 + 27;
	// lwz r10,36(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 36);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// cmpw cr6,r11,r9
	cr6.Compare<i32>(ctx.r11.s32, ctx.r9.s32, xer);
	// ble cr6,0x82889a68
	if (!cr6.gt) goto loc_82889A68;
	// li r3,-11
	ctx.r3.s64 = -11;
	// b 0x82889ad4
	goto loc_82889AD4;
loc_82889A68:
	// addi r10,r11,1
	ctx.r10.s64 = ctx.r11.s64 + 1;
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// cmpw cr6,r9,r10
	cr6.Compare<i32>(ctx.r9.s32, ctx.r10.s32, xer);
	// bge cr6,0x82889a80
	if (!cr6.lt) goto loc_82889A80;
loc_82889A78:
	// li r3,-12
	ctx.r3.s64 = -12;
	// b 0x82889ad4
	goto loc_82889AD4;
loc_82889A80:
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lbzx r11,r8,r11
	ctx.r11.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r11.u32);
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// cmplwi cr6,r11,255
	cr6.Compare<u32>(ctx.r11.u32, 255, xer);
	// beq cr6,0x82889a9c
	if (cr6.eq) goto loc_82889A9C;
	// li r3,-16
	ctx.r3.s64 = -16;
	// b 0x82889ad4
	goto loc_82889AD4;
loc_82889A9C:
	// lwz r11,104(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 104);
	// add r7,r10,r11
	ctx.r7.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r7,r7,-1
	ctx.r7.s64 = ctx.r7.s64 + -1;
	// cmpw cr6,r9,r7
	cr6.Compare<i32>(ctx.r9.s32, ctx.r7.s32, xer);
	// blt cr6,0x82889a78
	if (cr6.lt) goto loc_82889A78;
	// addi r5,r11,-1
	ctx.r5.s64 = ctx.r11.s64 + -1;
	// add r4,r10,r8
	ctx.r4.u64 = ctx.r10.u64 + ctx.r8.u64;
	// bl 0x82a02e70
	ctx.lr = 0x82889ABC;
	sub_82A02E70(ctx, base);
	// lwz r11,104(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 104);
	// lwz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// li r3,0
	ctx.r3.s64 = 0;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
loc_82889AD4:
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

DEFINE_REX_FUNC(sub_82891298) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x828912A0;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-1
	ctx.r11.s64 = -65536;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// ori r11,r11,512
	ctx.r11.u64 = ctx.r11.u64 | 512;
	// mr r27,r6
	ctx.r27.u64 = ctx.r6.u64;
	// cmplw cr6,r4,r11
	cr6.Compare<u32>(ctx.r4.u32, ctx.r11.u32, xer);
	// bge cr6,0x828912c0
	if (!cr6.lt) goto loc_828912C0;
	// bl 0x82790420
	ctx.lr = 0x828912C0;
	sub_82790420(ctx, base);
loc_828912C0:
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// lwz r30,0(r27)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// addi r29,r11,4
	ctx.r29.s64 = ctx.r11.s64 + 4;
	// lwz r26,0(r11)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// clrlwi r31,r26,21
	ctx.r31.u64 = ctx.r26.u32 & 0x7FF;
	// cmplwi cr6,r31,256
	cr6.Compare<u32>(ctx.r31.u32, 256, xer);
	// blt cr6,0x828912e8
	if (cr6.lt) goto loc_828912E8;
	// bl 0x82790420
	ctx.lr = 0x828912E4;
	sub_82790420(ctx, base);
	// li r31,255
	ctx.r31.s64 = 255;
loc_828912E8:
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// rlwimi r11,r26,12,21,23
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r26.u32 | (ctx.r26.u64 << 32), 12) & 0x700) | (ctx.r11.u64 & 0xFFFFFFFFFFFFF8FF);
	// rlwinm r11,r11,0,19,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x1F00;
	// cmplwi cr6,r11,512
	cr6.Compare<u32>(ctx.r11.u32, 512, xer);
	// beq cr6,0x82891300
	if (cr6.eq) goto loc_82891300;
	// bl 0x82790420
	ctx.lr = 0x82891300;
	sub_82790420(ctx, base);
loc_82891300:
	// li r11,28
	ctx.r11.s64 = 28;
	// li r10,1
	ctx.r10.s64 = 1;
	// rlwimi r31,r10,16,0,15
	ctx.r31.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 16) & 0xFFFF0000) | (ctx.r31.u64 & 0xFFFFFFFF0000FFFF);
	// addi r10,r29,4
	ctx.r10.s64 = ctx.r29.s64 + 4;
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// addi r11,r30,4
	ctx.r11.s64 = ctx.r30.s64 + 4;
	// stw r31,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r31.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r9,0(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// addi r8,r11,4
	ctx.r8.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// stw r10,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r10.u32);
	// stw r8,0(r27)
	REX_STORE_U32(ctx.r27.u32 + 0, ctx.r8.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828973D0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x828973D8;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// addi r31,r11,20808
	ctx.r31.s64 = ctx.r11.s64 + 20808;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// cmplwi cr6,r29,0
	cr6.Compare<u32>(ctx.r29.u32, 0, xer);
	// addi r30,r11,27944
	ctx.r30.s64 = ctx.r11.s64 + 27944;
	// bne cr6,0x82897414
	if (!cr6.eq) goto loc_82897414;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,3388
	ctx.r7.s64 = 3388;
	// addi r5,r11,28540
	ctx.r5.s64 = ctx.r11.s64 + 28540;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82897414;
	sub_82892670(ctx, base);
loc_82897414:
	// lwz r11,20(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x82897428
	if (!cr6.eq) goto loc_82897428;
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x828974a0
	goto loc_828974A0;
loc_82897428:
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne 0x8289743c
	if (!cr0.eq) goto loc_8289743C;
	// li r28,0
	ctx.r28.s64 = 0;
	// b 0x82897448
	goto loc_82897448;
loc_8289743C:
	// lwz r28,8(r11)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmplwi r28,0
	cr0.Compare<u32>(ctx.r28.u32, 0, xer);
	// bne 0x82897464
	if (!cr0.eq) goto loc_82897464;
loc_82897448:
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,3399
	ctx.r7.s64 = 3399;
	// addi r5,r11,28304
	ctx.r5.s64 = ctx.r11.s64 + 28304;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82897464;
	sub_82892670(ctx, base);
loc_82897464:
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// cmplw cr6,r28,r11
	cr6.Compare<u32>(ctx.r28.u32, ctx.r11.u32, xer);
	// bne cr6,0x8289748c
	if (!cr6.eq) goto loc_8289748C;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,3402
	ctx.r7.s64 = 3402;
	// addi r5,r11,28592
	ctx.r5.s64 = ctx.r11.s64 + 28592;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x8289748C;
	sub_82892670(ctx, base);
loc_8289748C:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82895b88
	ctx.lr = 0x82897494;
	sub_82895B88(ctx, base);
	// lwz r11,20(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,20(r29)
	REX_STORE_U32(ctx.r29.u32 + 20, ctx.r11.u32);
loc_828974A0:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8289DDF8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// rlwinm r10,r11,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r3,32(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 32);
	// clrlwi. r10,r3,31
	ctx.r10.u64 = ctx.r3.u32 & 0x1;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// bne 0x8289de6c
	if (!cr0.eq) goto loc_8289DE6C;
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x8289de6c
	if (cr6.eq) goto loc_8289DE6C;
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// rlwinm. r10,r11,1,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x8289de6c
	if (cr0.eq) goto loc_8289DE6C;
	// rlwinm r10,r11,12,22,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 12) & 0x3FF;
	// cmplwi cr6,r10,1023
	cr6.Compare<u32>(ctx.r10.u32, 1023, xer);
	// beq cr6,0x8289de6c
	if (cr6.eq) goto loc_8289DE6C;
	// lwz r11,16(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// rlwinm. r9,r11,1,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq 0x8289de6c
	if (cr0.eq) goto loc_8289DE6C;
	// rlwinm r11,r11,12,22,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 12) & 0x3FF;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x8289de6c
	if (!cr6.eq) goto loc_8289DE6C;
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// rlwinm r11,r11,25,25,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r11,31
	cr6.Compare<u32>(ctx.r11.u32, 31, xer);
	// blt cr6,0x8289de60
	if (cr6.lt) goto loc_8289DE60;
	// cmplwi cr6,r11,81
	cr6.Compare<u32>(ctx.r11.u32, 81, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x8289de64
	if (!cr6.gt) goto loc_8289DE64;
loc_8289DE60:
	// li r11,0
	ctx.r11.s64 = 0;
loc_8289DE64:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bnelr 
	if (!cr0.eq) return;
loc_8289DE6C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_828A7710) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x828A7718;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// bl 0x828a6c68
	ctx.lr = 0x828A772C;
	sub_828A6C68(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmpwi cr6,r31,-1
	cr6.Compare<i32>(ctx.r31.s32, -1, xer);
	// bne cr6,0x828a7760
	if (!cr6.eq) goto loc_828A7760;
	// li r4,3517
	ctx.r4.s64 = 3517;
	// lwz r3,32(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 32);
	// bl 0x82885d08
	ctx.lr = 0x828A7744;
	sub_82885D08(ctx, base);
loc_828A7744:
	// addi r5,r11,-1
	ctx.r5.s64 = ctx.r11.s64 + -1;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x828a6f00
	ctx.lr = 0x828A7754;
	sub_828A6F00(ctx, base);
	// cmpwi cr6,r3,-1
	cr6.Compare<i32>(ctx.r3.s32, -1, xer);
	// beq cr6,0x828a7778
	if (cr6.eq) goto loc_828A7778;
	// addi r31,r3,1
	ctx.r31.s64 = ctx.r3.s64 + 1;
loc_828A7760:
	// add r11,r31,r30
	ctx.r11.u64 = ctx.r31.u64 + ctx.r30.u64;
	// cmplwi cr6,r11,256
	cr6.Compare<u32>(ctx.r11.u32, 256, xer);
	// ble cr6,0x828a7744
	if (!cr6.gt) goto loc_828A7744;
	// li r4,3517
	ctx.r4.s64 = 3517;
	// lwz r3,32(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 32);
	// bl 0x82885d08
	ctx.lr = 0x828A7778;
	sub_82885D08(ctx, base);
loc_828A7778:
	// add r11,r31,r30
	ctx.r11.u64 = ctx.r31.u64 + ctx.r30.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r5,r11,-1
	ctx.r5.s64 = ctx.r11.s64 + -1;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x828a0078
	ctx.lr = 0x828A778C;
	sub_828A0078(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828ABC08) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02ddc
	ctx.lr = 0x828ABC10;
	__savegprlr_21(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// rlwinm. r10,r11,2,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0x1;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// bne 0x828abf60
	if (!cr0.eq) goto loc_828ABF60;
	// lwz r8,8(r29)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// oris r11,r11,16384
	ctx.r11.u64 = ctx.r11.u64 | 1073741824;
	// mr r21,r31
	ctx.r21.u64 = ctx.r31.u64;
	// rlwinm r10,r8,25,25,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 25) & 0x7F;
	// li r24,0
	ctx.r24.s64 = 0;
	// cmplwi cr6,r10,1
	cr6.Compare<u32>(ctx.r10.u32, 1, xer);
	// stw r11,16(r29)
	REX_STORE_U32(ctx.r29.u32 + 16, ctx.r11.u32);
	// blt cr6,0x828abc54
	if (cr6.lt) goto loc_828ABC54;
	// cmplwi cr6,r10,102
	cr6.Compare<u32>(ctx.r10.u32, 102, xer);
	// li r9,1
	ctx.r9.s64 = 1;
	// ble cr6,0x828abc58
	if (!cr6.gt) goto loc_828ABC58;
loc_828ABC54:
	// mr r9,r24
	ctx.r9.u64 = ctx.r24.u64;
loc_828ABC58:
	// clrlwi. r9,r9,24
	ctx.r9.u64 = ctx.r9.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq 0x828abf54
	if (cr0.eq) goto loc_828ABF54;
	// clrlwi r22,r11,22
	ctx.r22.u64 = ctx.r11.u32 & 0x3FF;
	// cmplwi cr6,r10,1
	cr6.Compare<u32>(ctx.r10.u32, 1, xer);
	// blt cr6,0x828abc78
	if (cr6.lt) goto loc_828ABC78;
	// cmplwi cr6,r10,30
	cr6.Compare<u32>(ctx.r10.u32, 30, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x828abc7c
	if (!cr6.gt) goto loc_828ABC7C;
loc_828ABC78:
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_828ABC7C:
	// clrlwi. r23,r11,24
	ctx.r23.u64 = ctx.r11.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r23.s32, 0, xer);
	// beq 0x828abcb8
	if (cr0.eq) goto loc_828ABCB8;
	// cmplwi r10,0
	cr0.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq 0x828abca8
	if (cr0.eq) goto loc_828ABCA8;
	// cmplwi cr6,r10,11
	cr6.Compare<u32>(ctx.r10.u32, 11, xer);
	// ble cr6,0x828abca0
	if (!cr6.gt) goto loc_828ABCA0;
	// addi r11,r10,-25
	ctx.r11.s64 = ctx.r10.s64 + -25;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// bgt cr6,0x828abca8
	if (cr6.gt) goto loc_828ABCA8;
loc_828ABCA0:
	// li r11,1
	ctx.r11.s64 = 1;
	// b 0x828abcac
	goto loc_828ABCAC;
loc_828ABCA8:
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_828ABCAC:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bne 0x828abcbc
	if (!cr0.eq) goto loc_828ABCBC;
loc_828ABCB8:
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_828ABCBC:
	// lwz r10,12(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// mr r28,r24
	ctx.r28.u64 = ctx.r24.u64;
	// clrlwi. r27,r11,24
	ctx.r27.u64 = ctx.r11.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r27.s32, 0, xer);
	// rlwinm r10,r10,10,29,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 10) & 0x7;
	// li r25,-1
	ctx.r25.s64 = -1;
	// addi r26,r10,-1
	ctx.r26.s64 = ctx.r10.s64 + -1;
	// beq 0x828abcfc
	if (cr0.eq) goto loc_828ABCFC;
	// rlwinm. r11,r8,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 27) & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x828abcf4
	if (!cr0.eq) goto loc_828ABCF4;
	// rlwinm. r11,r8,7,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 7) & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x828abcf4
	if (!cr0.eq) goto loc_828ABCF4;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x828aabc0
	ctx.lr = 0x828ABCF0;
	sub_828AABC0(ctx, base);
	// b 0x828abcf8
	goto loc_828ABCF8;
loc_828ABCF4:
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
loc_828ABCF8:
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
loc_828ABCFC:
	// lwz r10,4(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
loc_828ABD04:
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x828abd78
	if (cr6.eq) goto loc_828ABD78;
	// lwz r11,16(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// subf r9,r24,r11
	ctx.r9.u64 = ctx.r11.u64 - ctx.r24.u64;
	// cntlzw r9,r9
	ctx.r9.u64 = ctx.r9.u32 == 0 ? 32 : __builtin_clz(ctx.r9.u32);
	// rlwinm r9,r9,27,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 27) & 0x1;
	// xori r9,r9,1
	ctx.r9.u64 = ctx.r9.u64 ^ 1;
	// cmplwi r9,0
	cr0.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq 0x828abd70
	if (cr0.eq) goto loc_828ABD70;
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// rlwinm r9,r9,0,4,6
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xE000000;
	// cntlzw r9,r9
	ctx.r9.u64 = ctx.r9.u32 == 0 ? 32 : __builtin_clz(ctx.r9.u32);
	// rlwinm r9,r9,27,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 27) & 0x1;
	// xori r9,r9,1
	ctx.r9.u64 = ctx.r9.u64 ^ 1;
	// cmplwi r9,0
	cr0.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq 0x828abd70
	if (cr0.eq) goto loc_828ABD70;
	// lwz r9,20(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// lwz r8,20(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmplw cr6,r8,r9
	cr6.Compare<u32>(ctx.r8.u32, ctx.r9.u32, xer);
	// bne cr6,0x828abd70
	if (!cr6.eq) goto loc_828ABD70;
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// rlwinm. r9,r11,1,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq 0x828abd70
	if (cr0.eq) goto loc_828ABD70;
	// rlwinm r11,r11,12,22,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 12) & 0x3FF;
	// cmplw cr6,r11,r30
	cr6.Compare<u32>(ctx.r11.u32, ctx.r30.u32, xer);
	// ble cr6,0x828abd70
	if (!cr6.gt) goto loc_828ABD70;
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
loc_828ABD70:
	// lwz r10,8(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// b 0x828abd04
	goto loc_828ABD04;
loc_828ABD78:
	// lwz r31,0(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// b 0x828abf4c
	goto loc_828ABF4C;
loc_828ABD80:
	// lwz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm r8,r10,25,25,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r8,1
	cr6.Compare<u32>(ctx.r8.u32, 1, xer);
	// blt cr6,0x828abd9c
	if (cr6.lt) goto loc_828ABD9C;
	// cmplwi cr6,r8,102
	cr6.Compare<u32>(ctx.r8.u32, 102, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x828abda0
	if (!cr6.gt) goto loc_828ABDA0;
loc_828ABD9C:
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_828ABDA0:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x828abf44
	if (cr0.eq) goto loc_828ABF44;
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// clrlwi r11,r11,22
	ctx.r11.u64 = ctx.r11.u32 & 0x3FF;
	// cmplw cr6,r22,r11
	cr6.Compare<u32>(ctx.r22.u32, ctx.r11.u32, xer);
	// bgt cr6,0x828abf54
	if (cr6.gt) goto loc_828ABF54;
	// blt cr6,0x828abf44
	if (cr6.lt) goto loc_828ABF44;
	// cmplwi cr6,r23,0
	cr6.Compare<u32>(ctx.r23.u32, 0, xer);
	// beq cr6,0x828abe6c
	if (cr6.eq) goto loc_828ABE6C;
	// cmplwi cr6,r8,1
	cr6.Compare<u32>(ctx.r8.u32, 1, xer);
	// blt cr6,0x828abdd8
	if (cr6.lt) goto loc_828ABDD8;
	// cmplwi cr6,r8,30
	cr6.Compare<u32>(ctx.r8.u32, 30, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x828abddc
	if (!cr6.gt) goto loc_828ABDDC;
loc_828ABDD8:
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_828ABDDC:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x828abe44
	if (cr0.eq) goto loc_828ABE44;
	// cmplwi r8,0
	cr0.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq 0x828abe08
	if (cr0.eq) goto loc_828ABE08;
	// cmplwi cr6,r8,11
	cr6.Compare<u32>(ctx.r8.u32, 11, xer);
	// ble cr6,0x828abe00
	if (!cr6.gt) goto loc_828ABE00;
	// addi r11,r8,-25
	ctx.r11.s64 = ctx.r8.s64 + -25;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// bgt cr6,0x828abe08
	if (cr6.gt) goto loc_828ABE08;
loc_828ABE00:
	// li r11,1
	ctx.r11.s64 = 1;
	// b 0x828abe0c
	goto loc_828ABE0C;
loc_828ABE08:
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_828ABE0C:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x828abe44
	if (cr0.eq) goto loc_828ABE44;
	// cmplwi cr6,r27,0
	cr6.Compare<u32>(ctx.r27.u32, 0, xer);
	// beq cr6,0x828abf54
	if (cr6.eq) goto loc_828ABF54;
	// rlwinm. r11,r10,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x828abe38
	if (!cr0.eq) goto loc_828ABE38;
	// rlwinm. r11,r10,7,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 7) & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x828abe38
	if (!cr0.eq) goto loc_828ABE38;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828aabc0
	ctx.lr = 0x828ABE34;
	sub_828AABC0(ctx, base);
	// b 0x828abe3c
	goto loc_828ABE3C;
loc_828ABE38:
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
loc_828ABE3C:
	// cmplw cr6,r28,r3
	cr6.Compare<u32>(ctx.r28.u32, ctx.r3.u32, xer);
	// bgt cr6,0x828abf54
	if (cr6.gt) goto loc_828ABF54;
loc_828ABE44:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm r8,r11,25,25,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r8,31
	cr6.Compare<u32>(ctx.r8.u32, 31, xer);
	// blt cr6,0x828abe60
	if (cr6.lt) goto loc_828ABE60;
	// cmplwi cr6,r8,81
	cr6.Compare<u32>(ctx.r8.u32, 81, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x828abe64
	if (!cr6.gt) goto loc_828ABE64;
loc_828ABE60:
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_828ABE64:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x828abf54
	if (!cr0.eq) goto loc_828ABF54;
loc_828ABE6C:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// rlwinm r11,r11,10,29,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 10) & 0x7;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// cmpw cr6,r26,r11
	cr6.Compare<i32>(ctx.r26.s32, ctx.r11.s32, xer);
	// blt cr6,0x828abf54
	if (cr6.lt) goto loc_828ABF54;
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// mr r9,r24
	ctx.r9.u64 = ctx.r24.u64;
loc_828ABE88:
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x828abefc
	if (cr6.eq) goto loc_828ABEFC;
	// lwz r11,16(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// subf r7,r24,r11
	ctx.r7.u64 = ctx.r11.u64 - ctx.r24.u64;
	// cntlzw r7,r7
	ctx.r7.u64 = ctx.r7.u32 == 0 ? 32 : __builtin_clz(ctx.r7.u32);
	// rlwinm r7,r7,27,31,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 27) & 0x1;
	// xori r7,r7,1
	ctx.r7.u64 = ctx.r7.u64 ^ 1;
	// cmplwi r7,0
	cr0.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq 0x828abef4
	if (cr0.eq) goto loc_828ABEF4;
	// lwz r7,0(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// rlwinm r7,r7,0,4,6
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 0) & 0xE000000;
	// cntlzw r7,r7
	ctx.r7.u64 = ctx.r7.u32 == 0 ? 32 : __builtin_clz(ctx.r7.u32);
	// rlwinm r7,r7,27,31,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 27) & 0x1;
	// xori r7,r7,1
	ctx.r7.u64 = ctx.r7.u64 ^ 1;
	// cmplwi r7,0
	cr0.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq 0x828abef4
	if (cr0.eq) goto loc_828ABEF4;
	// lwz r7,20(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r6,20(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmplw cr6,r6,r7
	cr6.Compare<u32>(ctx.r6.u32, ctx.r7.u32, xer);
	// bne cr6,0x828abef4
	if (!cr6.eq) goto loc_828ABEF4;
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// rlwinm. r7,r11,1,31,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	cr0.Compare<i32>(ctx.r7.s32, 0, xer);
	// beq 0x828abef4
	if (cr0.eq) goto loc_828ABEF4;
	// rlwinm r11,r11,12,22,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 12) & 0x3FF;
	// cmplw cr6,r11,r9
	cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, xer);
	// ble cr6,0x828abef4
	if (!cr6.gt) goto loc_828ABEF4;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
loc_828ABEF4:
	// lwz r10,8(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// b 0x828abe88
	goto loc_828ABE88;
loc_828ABEFC:
	// cmplw cr6,r30,r9
	cr6.Compare<u32>(ctx.r30.u32, ctx.r9.u32, xer);
	// bgt cr6,0x828abf54
	if (cr6.gt) goto loc_828ABF54;
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// rlwinm r11,r11,0,18,24
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x3F80;
	// addi r11,r11,-12288
	ctx.r11.s64 = ctx.r11.s64 + -12288;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm. r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x828abf44
	if (cr0.eq) goto loc_828ABF44;
	// addi r11,r8,-96
	ctx.r11.s64 = ctx.r8.s64 + -96;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm. r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x828abf44
	if (cr0.eq) goto loc_828ABF44;
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// lwz r10,36(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 36);
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r10,12(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// cmplw cr6,r10,r11
	cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, xer);
	// blt cr6,0x828abf54
	if (cr6.lt) goto loc_828ABF54;
loc_828ABF44:
	// addi r21,r31,24
	ctx.r21.s64 = ctx.r31.s64 + 24;
	// lwz r31,0(r21)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r21.u32 + 0);
loc_828ABF4C:
	// cmplwi r31,0
	cr0.Compare<u32>(ctx.r31.u32, 0, xer);
	// bne 0x828abd80
	if (!cr0.eq) goto loc_828ABD80;
loc_828ABF54:
	// lwz r11,0(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 0);
	// stw r11,24(r29)
	REX_STORE_U32(ctx.r29.u32 + 24, ctx.r11.u32);
	// stw r29,0(r21)
	REX_STORE_U32(ctx.r21.u32 + 0, ctx.r29.u32);
loc_828ABF60:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e2c
	__restgprlr_21(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828DF9F8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x828DFA00;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// std r5,144(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 144, ctx.r5.u64);
	// li r8,4
	ctx.r8.s64 = 4;
	// li r7,2
	ctx.r7.s64 = 2;
	// li r6,6
	ctx.r6.s64 = 6;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// lwz r4,20(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// bl 0x82913580
	ctx.lr = 0x828DFA28;
	sub_82913580(ctx, base);
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r11,r11,0
	ctx.r11.s64 = ctx.r11.s64 + 0;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq 0x828dfa5c
	if (cr0.eq) goto loc_828DFA5C;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r5,12(r29)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// bl 0x828a9ac0
	ctx.lr = 0x828DFA58;
	sub_828A9AC0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
loc_828DFA5C:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a9b38
	ctx.lr = 0x828DFA64;
	sub_828A9B38(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r11,36(r31)
	REX_STORE_U32(ctx.r31.u32 + 36, ctx.r11.u32);
	// bl 0x828de8c8
	ctx.lr = 0x828DFA78;
	sub_828DE8C8(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a9b38
	ctx.lr = 0x828DFA84;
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
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828F5CA0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x828F5CA8;
	__savegprlr_24(ctx, base);
	// mullw r11,r6,r7
	ctx.r11.s64 = static_cast<i64>(ctx.r6.s32) * static_cast<i64>(ctx.r7.s32);
	// add r24,r11,r4
	ctx.r24.u64 = ctx.r11.u64 + ctx.r4.u64;
	// cmplw cr6,r4,r24
	cr6.Compare<u32>(ctx.r4.u32, ctx.r24.u32, xer);
	// bge cr6,0x828f5d90
	if (!cr6.lt) goto loc_828F5D90;
	// rlwinm r11,r5,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r25,r7,1,0,30
	ctx.r25.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 1) & 0xFFFFFFFE;
	// add r26,r11,r4
	ctx.r26.u64 = ctx.r11.u64 + ctx.r4.u64;
loc_828F5CC4:
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplw cr6,r4,r26
	cr6.Compare<u32>(ctx.r4.u32, ctx.r26.u32, xer);
	// bge cr6,0x828f5d7c
	if (!cr6.lt) goto loc_828F5D7C;
	// subf r10,r4,r26
	ctx.r10.u64 = ctx.r26.u64 - ctx.r4.u64;
	// addi r11,r4,4
	ctx.r11.s64 = ctx.r4.s64 + 4;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// addi r27,r7,-4
	ctx.r27.s64 = ctx.r7.s64 + -4;
	// rlwinm r10,r10,29,3,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 29) & 0x1FFFFFFF;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
loc_828F5CE8:
	// lwzx r9,r27,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r27.u32 + ctx.r11.u32);
	// addic. r10,r10,-1
	xer.ca = ctx.r10.u32 > 0;
	ctx.r10.s64 = ctx.r10.s64 + -1;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// lwz r6,-4(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + -4);
	// rlwinm r28,r9,30,2,25
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 30) & 0x3FFFFFC0;
	// lwzx r5,r11,r7
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
	// rlwinm r29,r6,30,2,25
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 30) & 0x3FFFFFC0;
	// lwz r31,0(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// clrlwi r6,r6,8
	ctx.r6.u64 = ctx.r6.u32 & 0xFFFFFF;
	// clrlwi r9,r9,8
	ctx.r9.u64 = ctx.r9.u32 & 0xFFFFFF;
	// rlwinm r6,r6,0,24,15
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 0) & 0xFFFFFFFFFFFF00FF;
	// rlwinm r9,r9,0,24,15
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFFFF00FF;
	// rlwinm r28,r28,0,18,9
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 0) & 0xFFFFFFFFFFC03FFF;
	// rlwinm r29,r29,0,18,9
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 0) & 0xFFFFFFFFFFC03FFF;
	// add r9,r6,r9
	ctx.r9.u64 = ctx.r6.u64 + ctx.r9.u64;
	// add r29,r29,r28
	ctx.r29.u64 = ctx.r29.u64 + ctx.r28.u64;
	// rlwinm r28,r5,30,2,25
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 30) & 0x3FFFFFC0;
	// clrlwi r6,r5,8
	ctx.r6.u64 = ctx.r5.u32 & 0xFFFFFF;
	// rlwinm r28,r28,0,18,9
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 0) & 0xFFFFFFFFFFC03FFF;
	// rlwinm r6,r6,0,24,15
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 0) & 0xFFFFFFFFFFFF00FF;
	// add r5,r29,r28
	ctx.r5.u64 = ctx.r29.u64 + ctx.r28.u64;
	// add r9,r9,r6
	ctx.r9.u64 = ctx.r9.u64 + ctx.r6.u64;
	// rlwinm r29,r31,30,2,25
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 30) & 0x3FFFFFC0;
	// clrlwi r6,r31,8
	ctx.r6.u64 = ctx.r31.u32 & 0xFFFFFF;
	// rlwinm r29,r29,0,18,9
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 0) & 0xFFFFFFFFFFC03FFF;
	// rlwinm r6,r6,0,24,15
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 0) & 0xFFFFFFFFFFFF00FF;
	// add r5,r5,r29
	ctx.r5.u64 = ctx.r5.u64 + ctx.r29.u64;
	// add r9,r9,r6
	ctx.r9.u64 = ctx.r9.u64 + ctx.r6.u64;
	// addis r6,r5,128
	ctx.r6.s64 = ctx.r5.s64 + 8388608;
	// addis r9,r9,2
	ctx.r9.s64 = ctx.r9.s64 + 131072;
	// addi r6,r6,128
	ctx.r6.s64 = ctx.r6.s64 + 128;
	// addi r9,r9,2
	ctx.r9.s64 = ctx.r9.s64 + 2;
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// rlwimi r6,r9,30,24,31
	ctx.r6.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 30) & 0xFF) | (ctx.r6.u64 & 0xFFFFFFFFFFFFFF00);
	// rlwimi r6,r9,30,8,15
	ctx.r6.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 30) & 0xFF0000) | (ctx.r6.u64 & 0xFFFFFFFFFF00FFFF);
	// stw r6,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r6.u32);
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// bne 0x828f5ce8
	if (!cr0.eq) goto loc_828F5CE8;
loc_828F5D7C:
	// add r4,r25,r4
	ctx.r4.u64 = ctx.r25.u64 + ctx.r4.u64;
	// add r3,r3,r8
	ctx.r3.u64 = ctx.r3.u64 + ctx.r8.u64;
	// add r26,r26,r25
	ctx.r26.u64 = ctx.r26.u64 + ctx.r25.u64;
	// cmplw cr6,r4,r24
	cr6.Compare<u32>(ctx.r4.u32, ctx.r24.u32, xer);
	// blt cr6,0x828f5cc4
	if (cr6.lt) goto loc_828F5CC4;
loc_828F5D90:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828FEAF8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x828FEB00;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// mr r28,r6
	ctx.r28.u64 = ctx.r6.u64;
	// mr r31,r7
	ctx.r31.u64 = ctx.r7.u64;
	// lwz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// li r4,24
	ctx.r4.s64 = 24;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x828FEB2C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// stw r29,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r29.u32);
	// stw r28,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r28.u32);
	// beq cr6,0x828feb54
	if (cr6.eq) goto loc_828FEB54;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r11,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r11.u32);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// stw r11,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r11.u32);
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// stw r11,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r11.u32);
loc_828FEB54:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x828feb68
	if (!cr6.eq) goto loc_828FEB68;
	// stw r3,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r3.u32);
	// b 0x828feb70
	goto loc_828FEB70;
loc_828FEB68:
	// lwz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// stw r3,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r3.u32);
loc_828FEB70:
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// stw r3,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r3.u32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r11.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829069F8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x82906A00;
	__savegprlr_14(ctx, base);
	// stwu r1,-704(r1)
	ea = -704 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r11,-1
	ctx.r11.s64 = -1;
	// li r31,0
	ctx.r31.s64 = 0;
	// lwz r24,28(r30)
	ctx.r24.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// stw r30,724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 724, ctx.r30.u32);
	// stw r31,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// stw r31,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r31.u32);
	// lwz r11,12424(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 12424);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r4,r11,20808
	ctx.r4.s64 = ctx.r11.s64 + 20808;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// addi r6,r11,-25976
	ctx.r6.s64 = ctx.r11.s64 + -25976;
	// stw r4,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r4.u32);
	// stw r6,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r6.u32);
	// bne cr6,0x82906a5c
	if (!cr6.eq) goto loc_82906A5C;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,12247
	ctx.r7.s64 = 12247;
	// addi r5,r11,-24272
	ctx.r5.s64 = ctx.r11.s64 + -24272;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82906A5C;
	sub_82892670(ctx, base);
loc_82906A5C:
	// lwz r11,10820(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 10820);
	// lwz r9,12028(r24)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r24.u32 + 12028);
	// lwz r8,13164(r24)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r24.u32 + 13164);
	// add r9,r9,r11
	ctx.r9.u64 = ctx.r9.u64 + ctx.r11.u64;
	// lwz r10,12(r24)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r24.u32 + 12);
	// lwz r22,12424(r24)
	ctx.r22.u64 = REX_LOAD_U32(ctx.r24.u32 + 12424);
	// add r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 + ctx.r8.u64;
	// addi r7,r10,5
	ctx.r7.s64 = ctx.r10.s64 + 5;
	// li r8,6
	ctx.r8.s64 = 6;
	// rlwinm r9,r9,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// divwu r8,r7,r8
	ctx.r8.u64 = static_cast<u32>(ctx.r8.u32 ? ctx.r7.u32 / ctx.r8.u32 : 0);
	// add r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 + ctx.r8.u64;
	// stw r9,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r9.u32);
	// clrlwi. r8,r9,31
	ctx.r8.u64 = ctx.r9.u32 & 0x1;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// beq 0x82906aa0
	if (cr0.eq) goto loc_82906AA0;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// stw r9,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r9.u32);
loc_82906AA0:
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// stw r31,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r31.u32);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// rlwinm r23,r9,31,1,31
	ctx.r23.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 31) & 0x7FFFFFFF;
	// addi r15,r24,13152
	ctx.r15.s64 = ctx.r24.s64 + 13152;
	// add r11,r11,r23
	ctx.r11.u64 = ctx.r11.u64 + ctx.r23.u64;
	// mr r21,r31
	ctx.r21.u64 = ctx.r31.u64;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// li r16,1
	ctx.r16.s64 = 1;
	// stw r11,12428(r24)
	REX_STORE_U32(ctx.r24.u32 + 12428, ctx.r11.u32);
	// lwz r11,8(r15)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r15.u32 + 8);
	// lwz r4,0(r15)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r15.u32 + 0);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82906b18
	if (cr6.eq) goto loc_82906B18;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// li r9,6
	ctx.r9.s64 = 6;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82906AE8:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82906ae8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82906AE8;
	// lwz r11,20(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 20);
	// stw r11,0(r15)
	REX_STORE_U32(ctx.r15.u32 + 0, ctx.r11.u32);
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82906B14;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r10,r16
	ctx.r10.u64 = ctx.r16.u64;
loc_82906B18:
	// lwz r11,8(r15)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r15.u32 + 8);
	// mr r20,r10
	ctx.r20.u64 = ctx.r10.u64;
	// lwz r14,140(r1)
	ctx.r14.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 140);
	// addi r19,r1,288
	ctx.r19.s64 = ctx.r1.s64 + 288;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// lwz r18,136(r1)
	ctx.r18.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 136);
	// addi r17,r1,416
	ctx.r17.s64 = ctx.r1.s64 + 416;
	// stw r11,8(r15)
	REX_STORE_U32(ctx.r15.u32 + 8, ctx.r11.u32);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// addi r11,r11,-24280
	ctx.r11.s64 = ctx.r11.s64 + -24280;
	// stw r11,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r11,r11,-18424
	ctx.r11.s64 = ctx.r11.s64 + -18424;
	// stw r11,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r11.u32);
loc_82906B50:
	// cmplwi cr6,r20,0
	cr6.Compare<u32>(ctx.r20.u32, 0, xer);
	// beq cr6,0x8290722c
	if (cr6.eq) goto loc_8290722C;
	// lwz r28,132(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 132);
	// cmplw cr6,r21,r28
	cr6.Compare<u32>(ctx.r21.u32, ctx.r28.u32, xer);
	// bne cr6,0x829070fc
	if (!cr6.eq) goto loc_829070FC;
	// lwz r27,128(r1)
	ctx.r27.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	// clrlwi. r11,r27,31
	ctx.r11.u64 = ctx.r27.u32 & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906ba0
	if (cr0.eq) goto loc_82906BA0;
	// mulli r11,r31,6
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// add r11,r11,r22
	ctx.r11.u64 = ctx.r11.u64 + ctx.r22.u64;
	// li r9,3
	ctx.r9.s64 = 3;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// lhz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// rlwimi r10,r14,12,0,19
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r14.u32 | (ctx.r14.u64 << 32), 12) & 0xFFFFF000) | (ctx.r10.u64 & 0xFFFFFFFF00000FFF);
	// sth r10,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r10.u16);
	// lwz r10,2(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 2);
	// rlwimi r10,r18,5,25,26
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r18.u32 | (ctx.r18.u64 << 32), 5) & 0x60) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFF9F);
	// rlwimi r10,r9,2,28,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xF) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFFF0);
	// stw r10,2(r11)
	REX_STORE_U32(ctx.r11.u32 + 2, ctx.r10.u32);
	// b 0x82907088
	goto loc_82907088;
loc_82906BA0:
	// rlwinm. r11,r27,0,0,0
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x80000000;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906bb8
	if (cr0.eq) goto loc_82906BB8;
	// lwz r11,100(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// cmpwi cr6,r11,-1
	cr6.Compare<i32>(ctx.r11.s32, -1, xer);
	// beq cr6,0x82907088
	if (cr6.eq) goto loc_82907088;
	// b 0x82906dbc
	goto loc_82906DBC;
loc_82906BB8:
	// rlwinm. r11,r27,0,16,16
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x8000;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906c78
	if (cr0.eq) goto loc_82906C78;
	// mulli r11,r31,6
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// add r11,r11,r22
	ctx.r11.u64 = ctx.r11.u64 + ctx.r22.u64;
	// rlwinm r7,r23,4,0,27
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r10,r31,1
	ctx.r10.s64 = ctx.r31.s64 + 1;
	// clrlwi r7,r7,16
	ctx.r7.u64 = ctx.r7.u32 & 0xFFFF;
	// mulli r6,r10,6
	ctx.r6.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(6));
	// lhz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// clrlwi r4,r4,20
	ctx.r4.u64 = ctx.r4.u32 & 0xFFF;
	// ori r5,r7,2
	ctx.r5.u64 = ctx.r7.u64 | 2;
	// addi r7,r11,2
	ctx.r7.s64 = ctx.r11.s64 + 2;
	// mulli r9,r21,12
	ctx.r9.s64 = static_cast<i64>(ctx.r21.u64 * static_cast<u64>(12));
	// sth r4,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r4.u16);
	// add r11,r6,r22
	ctx.r11.u64 = ctx.r6.u64 + ctx.r22.u64;
	// lwz r6,0(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// add r9,r9,r24
	ctx.r9.u64 = ctx.r9.u64 + ctx.r24.u64;
	// rlwinm r6,r6,0,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 0) & 0xFFFFFFFC;
	// addi r31,r10,1
	ctx.r31.s64 = ctx.r10.s64 + 1;
	// ori r6,r6,108
	ctx.r6.u64 = ctx.r6.u64 | 108;
	// addi r10,r9,16
	ctx.r10.s64 = ctx.r9.s64 + 16;
	// mulli r8,r23,12
	ctx.r8.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(12));
	// stw r6,0(r7)
	REX_STORE_U32(ctx.r7.u32 + 0, ctx.r6.u32);
	// lwz r7,2(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 2);
	// sth r5,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r5.u16);
	// rlwimi r7,r16,0,28,11
	ctx.r7.u64 = (__builtin_rotateleft64(ctx.r16.u32 | (ctx.r16.u64 << 32), 0) & 0xFFFFFFFFFFF0000F) | (ctx.r7.u64 & 0xFFFF0);
	// addi r9,r9,28
	ctx.r9.s64 = ctx.r9.s64 + 28;
	// addi r21,r21,2
	ctx.r21.s64 = ctx.r21.s64 + 2;
	// addi r23,r23,2
	ctx.r23.s64 = ctx.r23.s64 + 2;
	// stw r7,2(r11)
	REX_STORE_U32(ctx.r11.u32 + 2, ctx.r7.u32);
	// lwz r11,12424(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 12424);
	// lwz r7,0(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// stw r7,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// lwz r7,4(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r7,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r7.u32);
	// lwz r10,8(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lwz r11,12424(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 12424);
	// lwz r10,0(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lwz r10,4(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// lwz r10,8(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// b 0x82907088
	goto loc_82907088;
loc_82906C78:
	// rlwinm. r11,r27,0,30,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x2;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82906ef0
	if (!cr0.eq) goto loc_82906EF0;
	// rlwinm. r11,r27,0,15,15
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x10000;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82906ef0
	if (!cr0.eq) goto loc_82906EF0;
	// rlwinm. r11,r27,0,29,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x4;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906ccc
	if (cr0.eq) goto loc_82906CCC;
	// mulli r11,r31,6
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// mr r8,r31
	ctx.r8.u64 = ctx.r31.u64;
	// add r11,r11,r22
	ctx.r11.u64 = ctx.r11.u64 + ctx.r22.u64;
	// addi r10,r18,-128
	ctx.r10.s64 = ctx.r18.s64 + -128;
	// li r9,16395
	ctx.r9.s64 = 16395;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// stw r8,0(r19)
	REX_STORE_U32(ctx.r19.u32 + 0, ctx.r8.u32);
	// lhz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// andi. r8,r8,65531
	ctx.r8.u64 = ctx.r8.u64 & 65531;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// lwz r8,2(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 2);
	// rlwimi r8,r10,6,18,25
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 6) & 0x3FC0) | (ctx.r8.u64 & 0xFFFFFFFFFFFFC03F);
	// rlwimi r8,r9,0,26,31
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x3F) | (ctx.r8.u64 & 0xFFFFFFFFFFFFFFC0);
	// rlwimi r8,r9,0,17,17
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x4000) | (ctx.r8.u64 & 0xFFFFFFFFFFFFBFFF);
	// b 0x82906e58
	goto loc_82906E58;
loc_82906CCC:
	// rlwinm. r11,r27,0,28,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x8;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906d24
	if (cr0.eq) goto loc_82906D24;
	// mulli r11,r31,6
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// lwz r5,-4(r19)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r19.u32 + -4);
	// add r11,r11,r22
	ctx.r11.u64 = ctx.r11.u64 + ctx.r22.u64;
	// addi r9,r18,-128
	ctx.r9.s64 = ctx.r18.s64 + -128;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// li r8,16427
	ctx.r8.s64 = 16427;
	// mr r7,r31
	ctx.r7.u64 = ctx.r31.u64;
	// lhz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// stw r10,-4(r19)
	REX_STORE_U32(ctx.r19.u32 + -4, ctx.r10.u32);
	// mulli r10,r5,6
	ctx.r10.s64 = static_cast<i64>(ctx.r5.u64 * static_cast<u64>(6));
	// andi. r6,r6,65531
	ctx.r6.u64 = ctx.r6.u64 & 65531;
	cr0.Compare<i32>(ctx.r6.s32, 0, xer);
	// sth r6,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r6.u16);
	// lwz r6,2(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 2);
	// rlwimi r6,r9,6,18,25
	ctx.r6.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 6) & 0x3FC0) | (ctx.r6.u64 & 0xFFFFFFFFFFFFC03F);
	// rlwimi r6,r8,0,26,31
	ctx.r6.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0x3F) | (ctx.r6.u64 & 0xFFFFFFFFFFFFFFC0);
	// rlwimi r6,r8,0,17,17
	ctx.r6.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0x4000) | (ctx.r6.u64 & 0xFFFFFFFFFFFFBFFF);
	// stw r6,2(r11)
	REX_STORE_U32(ctx.r11.u32 + 2, ctx.r6.u32);
	// lhzx r11,r10,r22
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r22.u32);
	// rlwimi r11,r7,3,0,28
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8) | (ctx.r11.u64 & 0xFFFFFFFF00000007);
	// b 0x82906ec8
	goto loc_82906EC8;
loc_82906D24:
	// rlwinm. r11,r27,0,27,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x10;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906d3c
	if (cr0.eq) goto loc_82906D3C;
	// lwz r11,-4(r19)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r19.u32 + -4);
	// addi r17,r17,-4
	ctx.r17.s64 = ctx.r17.s64 + -4;
	// addi r19,r19,-4
	ctx.r19.s64 = ctx.r19.s64 + -4;
	// b 0x82906dbc
	goto loc_82906DBC;
loc_82906D3C:
	// rlwinm. r11,r27,0,26,26
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x20;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906da8
	if (cr0.eq) goto loc_82906DA8;
	// mulli r11,r31,6
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// add r10,r11,r22
	ctx.r10.u64 = ctx.r11.u64 + ctx.r22.u64;
	// li r9,41
	ctx.r9.s64 = 41;
	// cmpwi cr6,r18,-1
	cr6.Compare<i32>(ctx.r18.s32, -1, xer);
	// lwz r11,2(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 2);
	// rlwimi r11,r9,0,26,31
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x3F) | (ctx.r11.u64 & 0xFFFFFFFFFFFFFFC0);
	// stw r11,2(r10)
	REX_STORE_U32(ctx.r10.u32 + 2, ctx.r11.u32);
	// bne cr6,0x82906d78
	if (!cr6.eq) goto loc_82906D78;
	// lhz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r10.u32 + 0);
	// rlwinm r11,r11,0,26,17
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFC03F;
	// ori r9,r9,4
	ctx.r9.u64 = ctx.r9.u64 | 4;
	// sth r9,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r9.u16);
	// b 0x82906d8c
	goto loc_82906D8C;
loc_82906D78:
	// lhz r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r10.u32 + 0);
	// addi r9,r18,-128
	ctx.r9.s64 = ctx.r18.s64 + -128;
	// rlwimi r11,r9,6,18,25
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 6) & 0x3FC0) | (ctx.r11.u64 & 0xFFFFFFFFFFFFC03F);
	// andi. r8,r8,65531
	ctx.r8.u64 = ctx.r8.u64 & 65531;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// sth r8,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r8.u16);
loc_82906D8C:
	// stw r11,2(r10)
	REX_STORE_U32(ctx.r10.u32 + 2, ctx.r11.u32);
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// rlwinm r10,r14,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r14.u32 | (ctx.r14.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r1,160
	ctx.r9.s64 = ctx.r1.s64 + 160;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// stwx r11,r10,r9
	REX_STORE_U32(ctx.r10.u32 + ctx.r9.u32, ctx.r11.u32);
	// b 0x82907088
	goto loc_82907088;
loc_82906DA8:
	// rlwinm. r11,r27,0,24,24
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x80;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906dd0
	if (cr0.eq) goto loc_82906DD0;
	// rlwinm r11,r14,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r14.u32 | (ctx.r14.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r1,160
	ctx.r10.s64 = ctx.r1.s64 + 160;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
loc_82906DBC:
	// mulli r11,r11,6
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(6));
	// lhzx r10,r11,r22
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + ctx.r22.u32);
	// rlwimi r10,r31,3,0,28
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 3) & 0xFFFFFFF8) | (ctx.r10.u64 & 0xFFFFFFFF00000007);
	// sthx r10,r11,r22
	REX_STORE_U16(ctx.r11.u32 + ctx.r22.u32, ctx.r10.u16);
	// b 0x82907088
	goto loc_82907088;
loc_82906DD0:
	// rlwinm. r11,r27,0,25,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x40;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906df0
	if (cr0.eq) goto loc_82906DF0;
	// mulli r11,r31,6
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// add r11,r11,r22
	ctx.r11.u64 = ctx.r11.u64 + ctx.r22.u64;
	// li r10,5
	ctx.r10.s64 = 5;
	// lwz r9,2(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 2);
	// rlwimi r9,r10,1,27,31
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0x1F) | (ctx.r9.u64 & 0xFFFFFFFFFFFFFFE0);
	// b 0x82906e1c
	goto loc_82906E1C;
loc_82906DF0:
	// rlwinm. r11,r27,0,21,21
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x400;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906e28
	if (cr0.eq) goto loc_82906E28;
	// mulli r11,r31,6
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// stw r31,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r31.u32);
	// add r11,r11,r22
	ctx.r11.u64 = ctx.r11.u64 + ctx.r22.u64;
	// li r10,11
	ctx.r10.s64 = 11;
	// lhz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// ori r9,r9,4
	ctx.r9.u64 = ctx.r9.u64 | 4;
	// sth r9,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r9.u16);
	// lwz r9,2(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 2);
	// rlwimi r9,r10,0,17,31
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x7FFF) | (ctx.r9.u64 & 0xFFFFFFFFFFFF8000);
loc_82906E1C:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// stw r9,2(r11)
	REX_STORE_U32(ctx.r11.u32 + 2, ctx.r9.u32);
	// b 0x82907088
	goto loc_82907088;
loc_82906E28:
	// rlwinm. r11,r27,0,23,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x100;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906e68
	if (cr0.eq) goto loc_82906E68;
	// mulli r11,r31,6
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// stw r31,0(r19)
	REX_STORE_U32(ctx.r19.u32 + 0, ctx.r31.u32);
	// add r11,r11,r22
	ctx.r11.u64 = ctx.r11.u64 + ctx.r22.u64;
	// addi r10,r31,1
	ctx.r10.s64 = ctx.r31.s64 + 1;
	// li r9,7
	ctx.r9.s64 = 7;
	// mr r31,r10
	ctx.r31.u64 = ctx.r10.u64;
	// lwz r8,2(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 2);
	// stw r10,0(r17)
	REX_STORE_U32(ctx.r17.u32 + 0, ctx.r10.u32);
	// rlwimi r8,r18,27,0,4
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r18.u32 | (ctx.r18.u64 << 32), 27) & 0xF8000000) | (ctx.r8.u64 & 0xFFFFFFFF07FFFFFF);
	// rlwimi r8,r9,0,27,31
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x1F) | (ctx.r8.u64 & 0xFFFFFFFFFFFFFFE0);
loc_82906E58:
	// addi r17,r17,4
	ctx.r17.s64 = ctx.r17.s64 + 4;
	// stw r8,2(r11)
	REX_STORE_U32(ctx.r11.u32 + 2, ctx.r8.u32);
	// addi r19,r19,4
	ctx.r19.s64 = ctx.r19.s64 + 4;
	// b 0x82907088
	goto loc_82907088;
loc_82906E68:
	// rlwinm. r11,r27,0,22,22
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x200;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82906ed4
	if (cr0.eq) goto loc_82906ED4;
	// mulli r11,r31,6
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// lwz r9,-4(r17)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r17.u32 + -4);
	// add r11,r11,r22
	ctx.r11.u64 = ctx.r11.u64 + ctx.r22.u64;
	// lwz r10,-4(r19)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r19.u32 + -4);
	// rlwinm r8,r18,27,0,4
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r18.u32 | (ctx.r18.u64 << 32), 27) & 0xF8000000;
	// mulli r10,r10,6
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(6));
	// lhz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// rlwimi r6,r9,3,0,28
	ctx.r6.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 3) & 0xFFFFFFF8) | (ctx.r6.u64 & 0xFFFFFFFF00000007);
	// lwz r9,2(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 2);
	// addi r7,r31,1
	ctx.r7.s64 = ctx.r31.s64 + 1;
	// rlwinm r9,r9,0,6,25
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x3FFFFC0;
	// addi r17,r17,-4
	ctx.r17.s64 = ctx.r17.s64 + -4;
	// rlwinm r9,r9,0,20,17
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFFFFCFFF;
	// addi r19,r19,-4
	ctx.r19.s64 = ctx.r19.s64 + -4;
	// or r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 | ctx.r8.u64;
	// sth r6,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r6.u16);
	// rlwinm r9,r9,0,20,17
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFFFFCFFF;
	// rlwinm r9,r9,0,6,4
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFBFFFFFF;
	// ori r9,r9,40
	ctx.r9.u64 = ctx.r9.u64 | 40;
	// stw r9,2(r11)
	REX_STORE_U32(ctx.r11.u32 + 2, ctx.r9.u32);
	// lhzx r11,r10,r22
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r22.u32);
	// rlwimi r11,r7,3,16,28
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFF8) | (ctx.r11.u64 & 0xFFFFFFFFFFFF0007);
loc_82906EC8:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// sthx r11,r10,r22
	REX_STORE_U16(ctx.r10.u32 + ctx.r22.u32, ctx.r11.u16);
	// b 0x82907088
	goto loc_82907088;
loc_82906ED4:
	// li r7,12655
	ctx.r7.s64 = 12655;
	// lwz r6,84(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// li r3,0
	ctx.r3.s64 = 0;
	// lwz r5,112(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	// lwz r4,88(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// bl 0x82892670
	ctx.lr = 0x82906EEC;
	sub_82892670(ctx, base);
	// b 0x82907088
	goto loc_82907088;
loc_82906EF0:
	// lwz r11,144(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	// li r4,0
	ctx.r4.s64 = 0;
	// stw r16,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r16.u32);
	// subf r11,r28,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r28.u64;
	// add. r3,r11,r14
	ctx.r3.u64 = ctx.r11.u64 + ctx.r14.u64;
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq 0x82907088
	if (cr0.eq) goto loc_82907088;
	// lwz r30,104(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// mulli r11,r21,12
	ctx.r11.s64 = static_cast<i64>(ctx.r21.u64 * static_cast<u64>(12));
	// addi r9,r30,902
	ctx.r9.s64 = ctx.r30.s64 + 902;
	// mulli r10,r31,6
	ctx.r10.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// add r11,r11,r24
	ctx.r11.u64 = ctx.r11.u64 + ctx.r24.u64;
	// add r10,r10,r22
	ctx.r10.u64 = ctx.r10.u64 + ctx.r22.u64;
	// mulli r9,r9,12
	ctx.r9.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(12));
	// addi r7,r11,16
	ctx.r7.s64 = ctx.r11.s64 + 16;
	// mulli r8,r23,12
	ctx.r8.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(12));
	// addi r11,r10,2
	ctx.r11.s64 = ctx.r10.s64 + 2;
	// add r5,r9,r24
	ctx.r5.u64 = ctx.r9.u64 + ctx.r24.u64;
	// li r29,3
	ctx.r29.s64 = 3;
loc_82906F38:
	// li r10,6
	ctx.r10.s64 = 6;
	// divwu r10,r4,r10
	ctx.r10.u64 = static_cast<u32>(ctx.r10.u32 ? ctx.r4.u32 / ctx.r10.u32 : 0);
	// mulli r10,r10,6
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(6));
	// subf. r6,r10,r4
	ctx.r6.u64 = ctx.r4.u64 - ctx.r10.u64;
	cr0.Compare<i32>(ctx.r6.s32, 0, xer);
	// bne 0x82906f84
	if (!cr0.eq) goto loc_82906F84;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// subf r9,r4,r3
	ctx.r9.u64 = ctx.r3.u64 - ctx.r4.u64;
	// rlwimi r10,r16,0,28,11
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r16.u32 | (ctx.r16.u64 << 32), 0) & 0xFFFFFFFFFFF0000F) | (ctx.r10.u64 & 0xFFFF0);
	// cmplwi cr6,r9,6
	cr6.Compare<u32>(ctx.r9.u32, 6, xer);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lhz r10,-2(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + -2);
	// rlwimi r10,r23,4,0,27
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 4) & 0xFFFFFFF0) | (ctx.r10.u64 & 0xFFFFFFFF0000000F);
	// clrlwi r10,r10,16
	ctx.r10.u64 = ctx.r10.u32 & 0xFFFF;
	// sth r10,-2(r11)
	REX_STORE_U16(ctx.r11.u32 + -2, ctx.r10.u16);
	// blt cr6,0x82906f7c
	if (cr6.lt) goto loc_82906F7C;
	// rlwimi r10,r29,1,28,15
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 1) & 0xFFFFFFFFFFFF000F) | (ctx.r10.u64 & 0xFFF0);
	// b 0x82906f80
	goto loc_82906F80;
loc_82906F7C:
	// rlwimi r10,r9,0,28,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xF) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFFF0);
loc_82906F80:
	// sth r10,-2(r11)
	REX_STORE_U16(ctx.r11.u32 + -2, ctx.r10.u16);
loc_82906F84:
	// add r10,r4,r28
	ctx.r10.u64 = ctx.r4.u64 + ctx.r28.u64;
	// cmplw cr6,r10,r18
	cr6.Compare<u32>(ctx.r10.u32, ctx.r18.u32, xer);
	// blt cr6,0x8290700c
	if (cr6.lt) goto loc_8290700C;
	// add r9,r14,r18
	ctx.r9.u64 = ctx.r14.u64 + ctx.r18.u64;
	// cmplw cr6,r10,r9
	cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, xer);
	// bge cr6,0x8290700c
	if (!cr6.lt) goto loc_8290700C;
	// cmplw cr6,r10,r18
	cr6.Compare<u32>(ctx.r10.u32, ctx.r18.u32, xer);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r9,r6,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 1) & 0xFFFFFFFE;
	// bne cr6,0x82906fb4
	if (!cr6.eq) goto loc_82906FB4;
	// slw r9,r29,r9
	ctx.r9.u64 = ctx.r9.u8 & 0x20 ? 0 : (ctx.r29.u32 << (ctx.r9.u8 & 0x3F));
	// b 0x82906fb8
	goto loc_82906FB8;
loc_82906FB4:
	// slw r9,r16,r9
	ctx.r9.u64 = ctx.r9.u8 & 0x20 ? 0 : (ctx.r16.u32 << (ctx.r9.u8 & 0x3F));
loc_82906FB8:
	// rlwinm r9,r9,20,0,11
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 20) & 0xFFF00000;
	// or r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 | ctx.r10.u64;
	// rlwimi r9,r10,0,12,31
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFF) | (ctx.r9.u64 & 0xFFFFFFFFFFF00000);
	// rlwinm. r10,r27,0,15,15
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 0) & 0x10000;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// beq 0x82906fe4
	if (cr0.eq) goto loc_82906FE4;
	// rotlwi r10,r9,0
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// slw r9,r16,r6
	ctx.r9.u64 = ctx.r6.u8 & 0x20 ? 0 : (ctx.r16.u32 << (ctx.r6.u8 & 0x3F));
	// rlwinm r9,r9,14,12,17
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 14) & 0xFC000;
	// or r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 | ctx.r10.u64;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
loc_82906FE4:
	// lwz r10,12424(r24)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r24.u32 + 12424);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// lwz r9,0(r5)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// lwz r9,4(r5)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r5.u32 + 4);
	// stw r9,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r9.u32);
	// lwz r9,8(r5)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r5.u32 + 8);
	// addi r5,r5,12
	ctx.r5.s64 = ctx.r5.s64 + 12;
	// b 0x82907050
	goto loc_82907050;
loc_8290700C:
	// rlwinm r9,r6,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 1) & 0xFFFFFFFE;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// li r26,2
	ctx.r26.s64 = 2;
	// addi r21,r21,1
	ctx.r21.s64 = ctx.r21.s64 + 1;
	// slw r9,r26,r9
	ctx.r9.u64 = ctx.r9.u8 & 0x20 ? 0 : (ctx.r26.u32 << (ctx.r9.u8 & 0x3F));
	// rlwinm r9,r9,20,0,11
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 20) & 0xFFF00000;
	// or r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 | ctx.r10.u64;
	// rlwimi r9,r10,0,12,31
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFF) | (ctx.r9.u64 & 0xFFFFFFFFFFF00000);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// lwz r10,12424(r24)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r24.u32 + 12424);
	// lwz r9,0(r7)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// lwz r9,4(r7)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// stw r9,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r9.u32);
	// lwz r9,8(r7)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r7.u32 + 8);
	// addi r7,r7,12
	ctx.r7.s64 = ctx.r7.s64 + 12;
loc_82907050:
	// stw r9,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r9.u32);
	// addi r8,r8,12
	ctx.r8.s64 = ctx.r8.s64 + 12;
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// cmplwi cr6,r6,5
	cr6.Compare<u32>(ctx.r6.u32, 5, xer);
	// beq cr6,0x82907070
	if (cr6.eq) goto loc_82907070;
	// addi r10,r3,-1
	ctx.r10.s64 = ctx.r3.s64 + -1;
	// cmplw cr6,r4,r10
	cr6.Compare<u32>(ctx.r4.u32, ctx.r10.u32, xer);
	// bne cr6,0x82907078
	if (!cr6.eq) goto loc_82907078;
loc_82907070:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// addi r11,r11,6
	ctx.r11.s64 = ctx.r11.s64 + 6;
loc_82907078:
	// addi r4,r4,1
	ctx.r4.s64 = ctx.r4.s64 + 1;
	// cmplw cr6,r4,r3
	cr6.Compare<u32>(ctx.r4.u32, ctx.r3.u32, xer);
	// blt cr6,0x82906f38
	if (cr6.lt) goto loc_82906F38;
	// stw r30,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r30.u32);
loc_82907088:
	// lwz r10,8(r15)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r15.u32 + 8);
	// li r11,0
	ctx.r11.s64 = 0;
	// lwz r4,0(r15)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r15.u32 + 0);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x829070e8
	if (cr6.eq) goto loc_829070E8;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// li r9,6
	ctx.r9.s64 = 6;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829070AC:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x829070ac
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829070AC;
	// lwz r11,20(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 20);
	// stw r11,0(r15)
	REX_STORE_U32(ctx.r15.u32 + 0, ctx.r11.u32);
	// lwz r11,724(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 724);
	// lwz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829070DC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r14,140(r1)
	ctx.r14.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 140);
	// lwz r18,136(r1)
	ctx.r18.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 136);
	// mr r11,r16
	ctx.r11.u64 = ctx.r16.u64;
loc_829070E8:
	// lwz r10,8(r15)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r15.u32 + 8);
	// mr r20,r11
	ctx.r20.u64 = ctx.r11.u64;
	// addi r11,r10,-1
	ctx.r11.s64 = ctx.r10.s64 + -1;
	// stw r11,8(r15)
	REX_STORE_U32(ctx.r15.u32 + 8, ctx.r11.u32);
	// b 0x8290737c
	goto loc_8290737C;
loc_829070FC:
	// subf. r27,r21,r28
	ctx.r27.u64 = ctx.r28.u64 - ctx.r21.u64;
	cr0.Compare<i32>(ctx.r27.s32, 0, xer);
	// li r25,0
	ctx.r25.s64 = 0;
	// beq 0x8290737c
	if (cr0.eq) goto loc_8290737C;
	// mulli r11,r21,12
	ctx.r11.s64 = static_cast<i64>(ctx.r21.u64 * static_cast<u64>(12));
	// mulli r10,r31,6
	ctx.r10.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// add r11,r11,r24
	ctx.r11.u64 = ctx.r11.u64 + ctx.r24.u64;
	// add r10,r10,r22
	ctx.r10.u64 = ctx.r10.u64 + ctx.r22.u64;
	// mulli r26,r23,12
	ctx.r26.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(12));
	// addi r29,r11,16
	ctx.r29.s64 = ctx.r11.s64 + 16;
	// addi r30,r10,2
	ctx.r30.s64 = ctx.r10.s64 + 2;
	// add r21,r27,r21
	ctx.r21.u64 = ctx.r27.u64 + ctx.r21.u64;
loc_82907128:
	// li r11,6
	ctx.r11.s64 = 6;
	// divwu r11,r25,r11
	ctx.r11.u64 = static_cast<u32>(ctx.r11.u32 ? ctx.r25.u32 / ctx.r11.u32 : 0);
	// mulli r11,r11,6
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(6));
	// subf. r28,r11,r25
	ctx.r28.u64 = ctx.r25.u64 - ctx.r11.u64;
	cr0.Compare<i32>(ctx.r28.s32, 0, xer);
	// bne 0x82907178
	if (!cr0.eq) goto loc_82907178;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// subf r10,r25,r27
	ctx.r10.u64 = ctx.r27.u64 - ctx.r25.u64;
	// rlwimi r11,r16,0,28,11
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r16.u32 | (ctx.r16.u64 << 32), 0) & 0xFFFFFFFFFFF0000F) | (ctx.r11.u64 & 0xFFFF0);
	// cmplwi cr6,r10,6
	cr6.Compare<u32>(ctx.r10.u32, 6, xer);
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// lhz r11,-2(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + -2);
	// rlwimi r11,r23,4,0,27
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 4) & 0xFFFFFFF0) | (ctx.r11.u64 & 0xFFFFFFFF0000000F);
	// clrlwi r11,r11,16
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFF;
	// sth r11,-2(r30)
	REX_STORE_U16(ctx.r30.u32 + -2, ctx.r11.u16);
	// blt cr6,0x82907170
	if (cr6.lt) goto loc_82907170;
	// li r10,3
	ctx.r10.s64 = 3;
	// rlwimi r11,r10,1,28,15
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFFFFFF000F) | (ctx.r11.u64 & 0xFFF0);
	// b 0x82907174
	goto loc_82907174;
loc_82907170:
	// rlwimi r11,r10,0,28,31
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xF) | (ctx.r11.u64 & 0xFFFFFFFFFFFFFFF0);
loc_82907174:
	// sth r11,-2(r30)
	REX_STORE_U16(ctx.r30.u32 + -2, ctx.r11.u16);
loc_82907178:
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x829071b4
	if (cr6.eq) goto loc_829071B4;
	// cmplwi cr6,r25,0
	cr6.Compare<u32>(ctx.r25.u32, 0, xer);
	// beq cr6,0x829071a4
	if (cr6.eq) goto loc_829071A4;
	// li r7,12695
	ctx.r7.s64 = 12695;
	// lwz r6,84(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// li r3,0
	ctx.r3.s64 = 0;
	// lwz r5,96(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// lwz r4,88(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// bl 0x82892670
	ctx.lr = 0x829071A4;
	sub_82892670(ctx, base);
loc_829071A4:
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r9,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r9.u32);
	// li r9,2
	ctx.r9.s64 = 2;
	// b 0x829071b8
	goto loc_829071B8;
loc_829071B4:
	// li r9,0
	ctx.r9.s64 = 0;
loc_829071B8:
	// rlwinm r10,r28,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 1) & 0xFFFFFFFE;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// cmplwi cr6,r28,5
	cr6.Compare<u32>(ctx.r28.u32, 5, xer);
	// slw r10,r9,r10
	ctx.r10.u64 = ctx.r10.u8 & 0x20 ? 0 : (ctx.r9.u32 << (ctx.r10.u8 & 0x3F));
	// rlwinm r10,r10,20,0,11
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 20) & 0xFFF00000;
	// or r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 | ctx.r11.u64;
	// rlwimi r10,r11,0,12,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFF00000);
	// stw r10,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r10.u32);
	// lwz r11,12424(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 12424);
	// lwz r10,0(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// add r11,r11,r26
	ctx.r11.u64 = ctx.r11.u64 + ctx.r26.u64;
	// addi r26,r26,12
	ctx.r26.s64 = ctx.r26.s64 + 12;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lwz r10,4(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// lwz r10,8(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// addi r29,r29,12
	ctx.r29.s64 = ctx.r29.s64 + 12;
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// beq cr6,0x82907214
	if (cr6.eq) goto loc_82907214;
	// addi r11,r27,-1
	ctx.r11.s64 = ctx.r27.s64 + -1;
	// cmplw cr6,r25,r11
	cr6.Compare<u32>(ctx.r25.u32, ctx.r11.u32, xer);
	// bne cr6,0x8290721c
	if (!cr6.eq) goto loc_8290721C;
loc_82907214:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// addi r30,r30,6
	ctx.r30.s64 = ctx.r30.s64 + 6;
loc_8290721C:
	// addi r25,r25,1
	ctx.r25.s64 = ctx.r25.s64 + 1;
	// cmplw cr6,r25,r27
	cr6.Compare<u32>(ctx.r25.u32, ctx.r27.u32, xer);
	// blt cr6,0x82907128
	if (cr6.lt) goto loc_82907128;
	// b 0x8290737c
	goto loc_8290737C;
loc_8290722C:
	// lwz r11,12(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 12);
	// li r25,0
	ctx.r25.s64 = 0;
	// subf. r27,r21,r11
	ctx.r27.u64 = ctx.r11.u64 - ctx.r21.u64;
	cr0.Compare<i32>(ctx.r27.s32, 0, xer);
	// beq 0x8290737c
	if (cr0.eq) goto loc_8290737C;
	// mulli r11,r21,12
	ctx.r11.s64 = static_cast<i64>(ctx.r21.u64 * static_cast<u64>(12));
	// mulli r10,r31,6
	ctx.r10.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// add r11,r11,r24
	ctx.r11.u64 = ctx.r11.u64 + ctx.r24.u64;
	// add r10,r10,r22
	ctx.r10.u64 = ctx.r10.u64 + ctx.r22.u64;
	// mulli r26,r23,12
	ctx.r26.s64 = static_cast<i64>(ctx.r23.u64 * static_cast<u64>(12));
	// addi r29,r11,16
	ctx.r29.s64 = ctx.r11.s64 + 16;
	// addi r30,r10,2
	ctx.r30.s64 = ctx.r10.s64 + 2;
	// add r21,r27,r21
	ctx.r21.u64 = ctx.r27.u64 + ctx.r21.u64;
loc_8290725C:
	// li r11,6
	ctx.r11.s64 = 6;
	// divwu r11,r25,r11
	ctx.r11.u64 = static_cast<u32>(ctx.r11.u32 ? ctx.r25.u32 / ctx.r11.u32 : 0);
	// mulli r11,r11,6
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(6));
	// subf. r28,r11,r25
	ctx.r28.u64 = ctx.r25.u64 - ctx.r11.u64;
	cr0.Compare<i32>(ctx.r28.s32, 0, xer);
	// bne 0x829072cc
	if (!cr0.eq) goto loc_829072CC;
	// lhz r10,-2(r30)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r30.u32 + -2);
	// subf r9,r25,r27
	ctx.r9.u64 = ctx.r27.u64 - ctx.r25.u64;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// rlwimi r10,r23,4,0,27
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 4) & 0xFFFFFFF0) | (ctx.r10.u64 & 0xFFFFFFFF0000000F);
	// clrlwi r11,r11,12
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFFF;
	// clrlwi r10,r10,16
	ctx.r10.u64 = ctx.r10.u32 & 0xFFFF;
	// cmplwi cr6,r9,6
	cr6.Compare<u32>(ctx.r9.u32, 6, xer);
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// sth r10,-2(r30)
	REX_STORE_U16(ctx.r30.u32 + -2, ctx.r10.u16);
	// bgt cr6,0x829072a4
	if (cr6.gt) goto loc_829072A4;
	// stw r16,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r16.u32);
	// rlwimi r11,r16,1,28,31
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r16.u32 | (ctx.r16.u64 << 32), 1) & 0xF) | (ctx.r11.u64 & 0xFFFFFFFFFFFFFFF0);
	// b 0x829072a8
	goto loc_829072A8;
loc_829072A4:
	// rlwimi r11,r16,0,28,31
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r16.u32 | (ctx.r16.u64 << 32), 0) & 0xF) | (ctx.r11.u64 & 0xFFFFFFFFFFFFFFF0);
loc_829072A8:
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// cmplwi cr6,r9,6
	cr6.Compare<u32>(ctx.r9.u32, 6, xer);
	// blt cr6,0x829072c4
	if (cr6.lt) goto loc_829072C4;
	// li r11,3
	ctx.r11.s64 = 3;
	// rlwimi r10,r11,1,28,15
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFFFFFF000F) | (ctx.r10.u64 & 0xFFF0);
	// sth r10,-2(r30)
	REX_STORE_U16(ctx.r30.u32 + -2, ctx.r10.u16);
	// b 0x829072cc
	goto loc_829072CC;
loc_829072C4:
	// rlwimi r10,r9,0,28,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xF) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFFF0);
	// sth r10,-2(r30)
	REX_STORE_U16(ctx.r30.u32 + -2, ctx.r10.u16);
loc_829072CC:
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82907308
	if (cr6.eq) goto loc_82907308;
	// cmplwi cr6,r25,0
	cr6.Compare<u32>(ctx.r25.u32, 0, xer);
	// beq cr6,0x829072f8
	if (cr6.eq) goto loc_829072F8;
	// li r7,12773
	ctx.r7.s64 = 12773;
	// lwz r6,84(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// li r3,0
	ctx.r3.s64 = 0;
	// lwz r5,96(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// lwz r4,88(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// bl 0x82892670
	ctx.lr = 0x829072F8;
	sub_82892670(ctx, base);
loc_829072F8:
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r9,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r9.u32);
	// li r9,2
	ctx.r9.s64 = 2;
	// b 0x8290730c
	goto loc_8290730C;
loc_82907308:
	// li r9,0
	ctx.r9.s64 = 0;
loc_8290730C:
	// rlwinm r10,r28,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 1) & 0xFFFFFFFE;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// cmplwi cr6,r28,5
	cr6.Compare<u32>(ctx.r28.u32, 5, xer);
	// slw r10,r9,r10
	ctx.r10.u64 = ctx.r10.u8 & 0x20 ? 0 : (ctx.r9.u32 << (ctx.r10.u8 & 0x3F));
	// rlwinm r10,r10,20,0,11
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 20) & 0xFFF00000;
	// or r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 | ctx.r11.u64;
	// rlwimi r10,r11,0,12,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFF00000);
	// stw r10,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r10.u32);
	// lwz r11,12424(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 12424);
	// lwz r10,0(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// add r11,r11,r26
	ctx.r11.u64 = ctx.r11.u64 + ctx.r26.u64;
	// addi r26,r26,12
	ctx.r26.s64 = ctx.r26.s64 + 12;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lwz r10,4(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// lwz r10,8(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// addi r29,r29,12
	ctx.r29.s64 = ctx.r29.s64 + 12;
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// beq cr6,0x82907368
	if (cr6.eq) goto loc_82907368;
	// addi r11,r27,-1
	ctx.r11.s64 = ctx.r27.s64 + -1;
	// cmplw cr6,r25,r11
	cr6.Compare<u32>(ctx.r25.u32, ctx.r11.u32, xer);
	// bne cr6,0x82907370
	if (!cr6.eq) goto loc_82907370;
loc_82907368:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// addi r30,r30,6
	ctx.r30.s64 = ctx.r30.s64 + 6;
loc_82907370:
	// addi r25,r25,1
	ctx.r25.s64 = ctx.r25.s64 + 1;
	// cmplw cr6,r25,r27
	cr6.Compare<u32>(ctx.r25.u32, ctx.r27.u32, xer);
	// blt cr6,0x8290725c
	if (cr6.lt) goto loc_8290725C;
loc_8290737C:
	// lwz r11,12(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 12);
	// cmplw cr6,r21,r11
	cr6.Compare<u32>(ctx.r21.u32, ctx.r11.u32, xer);
	// blt cr6,0x82906b50
	if (cr6.lt) goto loc_82906B50;
	// lwz r11,92(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x829073b4
	if (!cr6.eq) goto loc_829073B4;
	// mulli r11,r31,6
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// add r11,r11,r22
	ctx.r11.u64 = ctx.r11.u64 + ctx.r22.u64;
	// rlwinm r10,r23,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r23.u32 | (ctx.r23.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// sth r10,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r10.u16);
	// lwz r10,2(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 2);
	// rlwimi r10,r16,1,28,11
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r16.u32 | (ctx.r16.u64 << 32), 1) & 0xFFFFFFFFFFF0000F) | (ctx.r10.u64 & 0xFFFF0);
	// stw r10,2(r11)
	REX_STORE_U32(ctx.r11.u32 + 2, ctx.r10.u32);
loc_829073B4:
	// lwz r10,108(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	// cmplw cr6,r31,r10
	cr6.Compare<u32>(ctx.r31.u32, ctx.r10.u32, xer);
	// bge cr6,0x829073e8
	if (!cr6.lt) goto loc_829073E8;
	// mulli r11,r31,6
	ctx.r11.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(6));
	// add r11,r11,r22
	ctx.r11.u64 = ctx.r11.u64 + ctx.r22.u64;
	// subf r10,r31,r10
	ctx.r10.u64 = ctx.r10.u64 - ctx.r31.u64;
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
loc_829073D0:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addic. r10,r10,-1
	xer.ca = ctx.r10.u32 > 0;
	ctx.r10.s64 = ctx.r10.s64 + -1;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// rlwinm r9,r9,0,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFF0;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,6
	ctx.r11.s64 = ctx.r11.s64 + 6;
	// bne 0x829073d0
	if (!cr0.eq) goto loc_829073D0;
loc_829073E8:
	// addi r1,r1,704
	ctx.r1.s64 = ctx.r1.s64 + 704;
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829702C0) {
	REX_FUNC_PROLOGUE();
	// addi r3,r3,-4
	ctx.r3.s64 = ctx.r3.s64 + -4;
	// b 0x82970408
	REX_MUSTTAIL return sub_82970408(ctx, base);
}

DEFINE_REX_FUNC(sub_82970698) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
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
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// bl 0x82970f90
	ctx.lr = 0x829706B8;
	sub_82970F90(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,36(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x829706D0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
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

DEFINE_REX_FUNC(sub_82974380) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// addi r11,r11,-28848
	ctx.r11.s64 = ctx.r11.s64 + -28848;
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82974CF0) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x82974CF8;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// mr r26,r5
	ctx.r26.u64 = ctx.r5.u64;
	// bl 0x82b5eb8c
	ctx.lr = 0x82974D0C;
	__imp__KeRaiseIrqlToDpcLevel(ctx, base);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// addi r31,r11,-14320
	ctx.r31.s64 = ctx.r11.s64 + -14320;
	// mr r30,r13
	ctx.r30.u64 = ctx.r13.u64;
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x82974d34
	if (cr6.eq) goto loc_82974D34;
	// lwz r6,8(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmplw cr6,r30,r6
	cr6.Compare<u32>(ctx.r30.u32, ctx.r6.u32, xer);
	// beq cr6,0x82974d54
	if (cr6.eq) goto loc_82974D54;
loc_82974D34:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82b5e7fc
	ctx.lr = 0x82974D3C;
	__imp__KeAcquireSpinLockAtRaisedIrql(ctx, base);
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r30,r29
	ctx.r30.u64 = ctx.r29.u64;
	// stw r6,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r6.u32);
	// stb r30,12(r31)
	REX_STORE_U8(ctx.r31.u32 + 12, ctx.r30.u8);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// b 0x82974d58
	goto loc_82974D58;
loc_82974D54:
	// lbz r30,12(r31)
	ctx.r30.u64 = REX_LOAD_U8(ctx.r31.u32 + 12);
loc_82974D58:
	// addi r9,r28,4
	ctx.r9.s64 = ctx.r28.s64 + 4;
	// addi r8,r11,1
	ctx.r8.s64 = ctx.r11.s64 + 1;
	// addi r11,r9,12
	ctx.r11.s64 = ctx.r9.s64 + 12;
	// stw r8,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r8.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x82974e6c
	if (cr6.eq) goto loc_82974E6C;
	// lwz r7,8(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// subf r11,r7,r10
	ctx.r11.u64 = ctx.r10.u64 - ctx.r7.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82974e6c
	if (cr6.eq) goto loc_82974E6C;
	// add r10,r7,r11
	ctx.r10.u64 = ctx.r7.u64 + ctx.r11.u64;
	// lwz r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// cmplw cr6,r8,r10
	cr6.Compare<u32>(ctx.r8.u32, ctx.r10.u32, xer);
	// beq cr6,0x82974db0
	if (cr6.eq) goto loc_82974DB0;
	// lwz r7,4(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r7,4(r8)
	REX_STORE_U32(ctx.r8.u32 + 4, ctx.r7.u32);
	// lwz r6,4(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// lwz r5,0(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r5,0(r6)
	REX_STORE_U32(ctx.r6.u32 + 0, ctx.r5.u32);
	// stw r10,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r10.u32);
	// stw r10,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r10.u32);
loc_82974DB0:
	// lwz r10,8(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// li r8,22
	ctx.r8.s64 = 22;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// lwz r4,4(r9)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// stw r4,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r4.u32);
	// stw r10,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r10.u32);
	// addi r9,r11,8
	ctx.r9.s64 = ctx.r11.s64 + 8;
	// lwz r3,4(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r10,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r10.u32);
	// mr r10,r27
	ctx.r10.u64 = ctx.r27.u64;
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
loc_82974DE0:
	// lwz r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// stw r8,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r8.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bdnz 0x82974de0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82974DE0;
	// lhz r7,88(r28)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r28.u32 + 88);
	// lwz r6,12(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r5,20(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// twllei r7,0
	if (ctx.r7.s32 == 0 || ctx.r7.u32 < 0u) ppc_trap(ctx, base, 0);
	// divwu r4,r6,r7
	ctx.r4.u64 = static_cast<u32>(ctx.r7.u32 ? ctx.r6.u32 / ctx.r7.u32 : 0);
	// lwz r3,24(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// stw r4,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r4.u32);
	// lhz r10,88(r28)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r28.u32 + 88);
	// divwu r9,r5,r10
	ctx.r9.u64 = static_cast<u32>(ctx.r10.u32 ? ctx.r5.u32 / ctx.r10.u32 : 0);
	// twllei r10,0
	if (ctx.r10.s32 == 0 || ctx.r10.u32 < 0u) ppc_trap(ctx, base, 0);
	// stw r9,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r9.u32);
	// lhz r8,88(r28)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r28.u32 + 88);
	// divwu. r10,r3,r8
	ctx.r10.u64 = static_cast<u32>(ctx.r8.u32 ? ctx.r3.u32 / ctx.r8.u32 : 0);
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// twllei r8,0
	if (ctx.r8.s32 == 0 || ctx.r8.u32 < 0u) ppc_trap(ctx, base, 0);
	// stw r10,24(r11)
	REX_STORE_U32(ctx.r11.u32 + 24, ctx.r10.u32);
	// bne 0x82974e44
	if (!cr0.eq) goto loc_82974E44;
	// rotlwi r7,r4,0
	ctx.r7.u64 = __builtin_rotateleft32(ctx.r4.u32, 0);
	// rotlwi r6,r9,0
	ctx.r6.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// subf r5,r6,r7
	ctx.r5.u64 = ctx.r7.u64 - ctx.r6.u64;
	// stw r5,24(r11)
	REX_STORE_U32(ctx.r11.u32 + 24, ctx.r5.u32);
loc_82974E44:
	// clrlwi r4,r26,31
	ctx.r4.u64 = ctx.r26.u32 & 0x1;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// li r4,24
	ctx.r4.s64 = 24;
	// beq cr6,0x82974eb8
	if (cr6.eq) goto loc_82974EB8;
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// li r5,8
	ctx.r5.s64 = 8;
	// lwz r10,68(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// b 0x82974ec8
	goto loc_82974EC8;
loc_82974E6C:
	// mr r11,r13
	ctx.r11.u64 = ctx.r13.u64;
	// cmpwi cr6,r8,0
	cr6.Compare<i32>(ctx.r8.s32, 0, xer);
	// beq cr6,0x82974ea8
	if (cr6.eq) goto loc_82974EA8;
	// cmplw cr6,r11,r6
	cr6.Compare<u32>(ctx.r11.u32, ctx.r6.u32, xer);
	// bne cr6,0x82974ea8
	if (!cr6.eq) goto loc_82974EA8;
	// addi r11,r8,-1
	ctx.r11.s64 = ctx.r8.s64 + -1;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// stw r11,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r11.u32);
	// bne cr6,0x82974ea8
	if (!cr6.eq) goto loc_82974EA8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stb r11,12(r31)
	REX_STORE_U8(ctx.r31.u32 + 12, ctx.r11.u8);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// bl 0x82b5e7cc
	ctx.lr = 0x82974EA0;
	__imp__KeReleaseSpinLockFromRaisedIrql(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82b5eb9c
	ctx.lr = 0x82974EA8;
	__imp__KfLowerIrql(ctx, base);
loc_82974EA8:
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,14
	ctx.r3.u64 = ctx.r3.u64 | 14;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
loc_82974EB8:
	// lwz r9,0(r28)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r8,68(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 68);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
loc_82974EC8:
	// bctrl 
	ctx.lr = 0x82974ECC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addi r11,r28,16
	ctx.r11.s64 = ctx.r28.s64 + 16;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x82974eec
	if (cr6.eq) goto loc_82974EEC;
	// lwz r7,8(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// subf r11,r7,r10
	ctx.r11.u64 = ctx.r10.u64 - ctx.r7.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x82974f08
	if (!cr6.eq) goto loc_82974F08;
loc_82974EEC:
	// lwz r6,0(r28)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,32
	ctx.r4.s64 = 32;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// lwz r11,68(r6)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + 68);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82974F08;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_82974F08:
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// mr r10,r13
	ctx.r10.u64 = ctx.r13.u64;
	// cmpwi cr6,r9,0
	cr6.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq cr6,0x82974f50
	if (cr6.eq) goto loc_82974F50;
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmplw cr6,r10,r11
	cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, xer);
	// bne cr6,0x82974f50
	if (!cr6.eq) goto loc_82974F50;
	// addi r11,r9,-1
	ctx.r11.s64 = ctx.r9.s64 + -1;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// stw r11,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r11.u32);
	// bne cr6,0x82974f50
	if (!cr6.eq) goto loc_82974F50;
	// lbz r30,12(r31)
	ctx.r30.u64 = REX_LOAD_U8(ctx.r31.u32 + 12);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stb r11,12(r31)
	REX_STORE_U8(ctx.r31.u32 + 12, ctx.r11.u8);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// bl 0x82b5e7cc
	ctx.lr = 0x82974F48;
	__imp__KeReleaseSpinLockFromRaisedIrql(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82b5eb9c
	ctx.lr = 0x82974F50;
	__imp__KfLowerIrql(ctx, base);
loc_82974F50:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8298B538) {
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
	// clrlwi r11,r4,16
	ctx.r11.u64 = ctx.r4.u32 & 0xFFFF;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,65535
	cr6.Compare<u32>(ctx.r11.u32, 65535, xer);
	// beq cr6,0x8298b590
	if (cr6.eq) goto loc_8298B590;
loc_8298B558:
	// lwz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwzx r9,r11,r10
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
	// stwx r9,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r9.u32);
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r7,24(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 24);
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x8298B580;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// clrlwi r11,r4,16
	ctx.r11.u64 = ctx.r4.u32 & 0xFFFF;
	// cmplwi cr6,r11,65535
	cr6.Compare<u32>(ctx.r11.u32, 65535, xer);
	// bne cr6,0x8298b558
	if (!cr6.eq) goto loc_8298B558;
loc_8298B590:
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

DEFINE_REX_FUNC(sub_8298E5C0) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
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
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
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
	ctx.lr = 0x8298E61C;
	sub_8298D1B8(ctx, base);
	// clrlwi r11,r30,31
	ctx.r11.u64 = ctx.r30.u32 & 0x1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8298e63c
	if (cr6.eq) goto loc_8298E63C;
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// ori r4,r4,32774
	ctx.r4.u64 = ctx.r4.u64 | 32774;
	// bl 0x82793178
	ctx.lr = 0x8298E638;
	sub_82793178(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_8298E63C:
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

DEFINE_REX_FUNC(sub_82990DB8) {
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
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,16(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// cmpwi cr6,r11,2
	cr6.Compare<i32>(ctx.r11.s32, 2, xer);
	// bne cr6,0x82990e5c
	if (!cr6.eq) goto loc_82990E5C;
	// lhz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r3.u32 + 8);
	// lfs f13,20(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 20);
	ctx.f13.f64 = f64(temp.f32);
	// extsw r10,r11
	ctx.r10.s64 = ctx.r11.s32;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfs f0,8532(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8532);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfd f12,80(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f11,f12
	ctx.f11.f64 = f64(ctx.f12.s64);
	// frsp f10,f11
	ctx.f10.f64 = f64(f32(ctx.f11.f64));
	// fdivs f9,f0,f10
	ctx.f9.f64 = f64(f32(ctx.f0.f64 / ctx.f10.f64));
	// fadds f0,f9,f13
	ctx.f0.f64 = f64(f32(ctx.f9.f64 + ctx.f13.f64));
	// lfs f13,8488(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8488);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f0,20(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 20, temp.u32);
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// blt cr6,0x82990e44
	if (cr6.lt) goto loc_82990E44;
	// bso cr6,0x82990e44
	if (cr6.so) goto loc_82990E44;
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// li r8,0
	ctx.r8.s64 = 0;
	// stfs f13,4(r3)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r3.u32 + 4, temp.u32);
	// lwz r7,4(r9)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// stw r8,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r8.u32);
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x82990E30;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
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
loc_82990E44:
	// bl 0x82990d08
	ctx.lr = 0x82990E48;
	sub_82990D08(ctx, base);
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
loc_82990E5C:
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x82990ed8
	if (!cr6.eq) goto loc_82990ED8;
	// lhz r6,8(r3)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r3.u32 + 8);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f8,20(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 20);
	ctx.f8.f64 = f64(temp.f32);
	// extsw r5,r6
	ctx.r5.s64 = ctx.r6.s32;
	// lfs f0,8532(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8532);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// lfs f13,-24772(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24772);
	ctx.f13.f64 = f64(temp.f32);
	// lfd f7,80(r1)
	ctx.f7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f6,f7
	ctx.f6.f64 = f64(ctx.f7.s64);
	// frsp f5,f6
	ctx.f5.f64 = f64(f32(ctx.f6.f64));
	// fdivs f4,f0,f5
	ctx.f4.f64 = f64(f32(ctx.f0.f64 / ctx.f5.f64));
	// fsubs f0,f8,f4
	ctx.f0.f64 = f64(f32(ctx.f8.f64 - ctx.f4.f64));
	// stfs f0,20(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 20, temp.u32);
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bgt cr6,0x82990e44
	if (cr6.gt) goto loc_82990E44;
	// bso cr6,0x82990e44
	if (cr6.so) goto loc_82990E44;
	// lwz r4,0(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// li r11,0
	ctx.r11.s64 = 0;
	// stfs f13,4(r3)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r3.u32 + 4, temp.u32);
	// lwz r10,0(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// stw r11,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r11.u32);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82990EC4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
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
loc_82990ED8:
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

DEFINE_REX_FUNC(sub_82998BA8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// stw r4,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r4.u32);
	// sth r5,8(r3)
	REX_STORE_U16(ctx.r3.u32 + 8, ctx.r5.u16);
	// addi r11,r11,-14692
	ctx.r11.s64 = ctx.r11.s64 + -14692;
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829995E8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r8,r3,108
	ctx.r8.s64 = ctx.r3.s64 + 108;
	// addi r10,r3,88
	ctx.r10.s64 = ctx.r3.s64 + 88;
	// li r9,20
	ctx.r9.s64 = 20;
	// stw r11,112(r3)
	REX_STORE_U32(ctx.r3.u32 + 112, ctx.r11.u32);
	// stw r11,116(r3)
	REX_STORE_U32(ctx.r3.u32 + 116, ctx.r11.u32);
	// stw r11,120(r3)
	REX_STORE_U32(ctx.r3.u32 + 120, ctx.r11.u32);
	// stw r11,124(r3)
	REX_STORE_U32(ctx.r3.u32 + 124, ctx.r11.u32);
	// stw r11,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r11.u32);
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82999610:
	// stb r11,0(r10)
	REX_STORE_U8(ctx.r10.u32 + 0, ctx.r11.u8);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// bdnz 0x82999610
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82999610;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// li r9,22
	ctx.r9.s64 = 22;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82999628:
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82999628
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82999628;
	// stw r11,128(r3)
	REX_STORE_U32(ctx.r3.u32 + 128, ctx.r11.u32);
	// stw r11,132(r3)
	REX_STORE_U32(ctx.r3.u32 + 132, ctx.r11.u32);
	// stw r11,136(r3)
	REX_STORE_U32(ctx.r3.u32 + 136, ctx.r11.u32);
	// stw r8,132(r3)
	REX_STORE_U32(ctx.r3.u32 + 132, ctx.r8.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8299C068) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// addi r11,r11,-14232
	ctx.r11.s64 = ctx.r11.s64 + -14232;
	// lwz r3,52(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// beq cr6,0x8299c0ac
	if (cr6.eq) goto loc_8299C0AC;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,12(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8299C0AC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_8299C0AC:
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r11,r11,-14600
	ctx.r11.s64 = ctx.r11.s64 + -14600;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// bl 0x82990298
	ctx.lr = 0x8299C0C0;
	sub_82990298(ctx, base);
	// clrlwi r9,r30,31
	ctx.r9.u64 = ctx.r30.u32 & 0x1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x8299c0e0
	if (cr6.eq) goto loc_8299C0E0;
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// ori r4,r4,32780
	ctx.r4.u64 = ctx.r4.u64 | 32780;
	// bl 0x82793178
	ctx.lr = 0x8299C0DC;
	sub_82793178(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_8299C0E0:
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

DEFINE_REX_FUNC(sub_8299FEF0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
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
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x8299ff4c
	if (cr6.eq) goto loc_8299FF4C;
	// lwz r3,4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// li r30,0
	ctx.r30.s64 = 0;
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq 0x8299ff30
	if (cr0.eq) goto loc_8299FF30;
	// lis r4,24970
	ctx.r4.s64 = 1636433920;
	// ori r4,r4,3
	ctx.r4.u64 = ctx.r4.u64 | 3;
	// bl 0x82793178
	ctx.lr = 0x8299FF2C;
	sub_82793178(ctx, base);
	// stw r30,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
loc_8299FF30:
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// bl 0x8299f658
	ctx.lr = 0x8299FF38;
	sub_8299F658(ctx, base);
	// lis r4,24970
	ctx.r4.s64 = 1636433920;
	// stw r30,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r30.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// ori r4,r4,32787
	ctx.r4.u64 = ctx.r4.u64 | 32787;
	// bl 0x82793178
	ctx.lr = 0x8299FF4C;
	sub_82793178(ctx, base);
loc_8299FF4C:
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

DEFINE_REX_FUNC(sub_829A3378) {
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
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r7,r3
	ctx.r7.u64 = ctx.r3.u64;
	// mr r31,r5
	ctx.r31.u64 = ctx.r5.u64;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq cr6,0x829a34c8
	if (cr6.eq) goto loc_829A34C8;
	// lwz r11,0(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// cmplwi cr6,r11,64206
	cr6.Compare<u32>(ctx.r11.u32, 64206, xer);
	// bne cr6,0x829a34c8
	if (!cr6.eq) goto loc_829A34C8;
	// lbz r11,12(r7)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r7.u32 + 12);
	// cmplwi cr6,r11,11
	cr6.Compare<u32>(ctx.r11.u32, 11, xer);
	// beq cr6,0x829a33bc
	if (cr6.eq) goto loc_829A33BC;
	// li r3,6115
	ctx.r3.s64 = 6115;
	// b 0x829a34cc
	goto loc_829A34CC;
loc_829A33BC:
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// bne cr6,0x829a33cc
	if (!cr6.eq) goto loc_829A33CC;
	// li r3,6170
	ctx.r3.s64 = 6170;
	// b 0x829a34cc
	goto loc_829A34CC;
loc_829A33CC:
	// lwz r11,8(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 8);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x829a33e0
	if (!cr6.eq) goto loc_829A33E0;
	// li r3,6130
	ctx.r3.s64 = 6130;
	// b 0x829a34cc
	goto loc_829A34CC;
loc_829A33E0:
	// lwz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x829a33f4
	if (!cr6.eq) goto loc_829A33F4;
	// li r3,6125
	ctx.r3.s64 = 6125;
	// b 0x829a34cc
	goto loc_829A34CC;
loc_829A33F4:
	// addi r8,r4,14
	ctx.r8.s64 = ctx.r4.s64 + 14;
	// lhz r11,12(r4)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r4.u32 + 12);
	// lhz r10,0(r8)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r8.u32 + 0);
	// cmplw cr6,r10,r11
	cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, xer);
	// blt cr6,0x829a3410
	if (cr6.lt) goto loc_829A3410;
	// li r3,6145
	ctx.r3.s64 = 6145;
	// b 0x829a34cc
	goto loc_829A34CC;
loc_829A3410:
	// lhz r10,18(r4)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r4.u32 + 18);
	// cmplw cr6,r10,r11
	cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, xer);
	// blt cr6,0x829a3424
	if (cr6.lt) goto loc_829A3424;
	// li r3,6150
	ctx.r3.s64 = 6150;
	// b 0x829a34cc
	goto loc_829A34CC;
loc_829A3424:
	// addi r9,r4,16
	ctx.r9.s64 = ctx.r4.s64 + 16;
	// lbz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r9.u32 + 0);
	// cmplwi cr6,r11,7
	cr6.Compare<u32>(ctx.r11.u32, 7, xer);
	// ble cr6,0x829a343c
	if (!cr6.gt) goto loc_829A343C;
	// li r3,6135
	ctx.r3.s64 = 6135;
	// b 0x829a34cc
	goto loc_829A34CC;
loc_829A343C:
	// lbz r11,20(r4)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r4.u32 + 20);
	// cmplwi cr6,r11,7
	cr6.Compare<u32>(ctx.r11.u32, 7, xer);
	// ble cr6,0x829a3450
	if (!cr6.gt) goto loc_829A3450;
	// li r3,6140
	ctx.r3.s64 = 6140;
	// b 0x829a34cc
	goto loc_829A34CC;
loc_829A3450:
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// lwz r3,16(r7)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r7.u32 + 16);
	// addi r30,r1,160
	ctx.r30.s64 = ctx.r1.s64 + 160;
	// stw r4,28(r7)
	REX_STORE_U32(ctx.r7.u32 + 28, ctx.r4.u32);
	// addi r5,r4,4
	ctx.r5.s64 = ctx.r4.s64 + 4;
	// lhz r7,12(r4)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r4.u32 + 12);
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// lwz r6,8(r4)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r4.u32 + 8);
	// lwz r4,0(r4)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r30,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r30.u32);
	// bl 0x829a57b8
	ctx.lr = 0x829A3480;
	sub_829A57B8(ctx, base);
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x829a34c0
	if (cr6.eq) goto loc_829A34C0;
	// lfs f0,96(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f0.f64 = f64(temp.f32);
	// addi r10,r31,52
	ctx.r10.s64 = ctx.r31.s64 + 52;
	// stfs f0,0(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// li r11,0
	ctx.r11.s64 = 0;
loc_829A3498:
	// addi r9,r1,160
	ctx.r9.s64 = ctx.r1.s64 + 160;
	// addi r8,r1,112
	ctx.r8.s64 = ctx.r1.s64 + 112;
	// lfsx f0,r11,r9
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	ctx.f0.f64 = f64(temp.f32);
	// lfsx f13,r11,r8
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r8.u32);
	ctx.f13.f64 = f64(temp.f32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stfs f0,-48(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + -48, temp.u32);
	// stfs f13,0(r10)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r10.u32 + 0, temp.u32);
	// cmpwi cr6,r11,48
	cr6.Compare<i32>(ctx.r11.s32, 48, xer);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// blt cr6,0x829a3498
	if (cr6.lt) goto loc_829A3498;
loc_829A34C0:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x829a34cc
	goto loc_829A34CC;
loc_829A34C8:
	// li r3,6100
	ctx.r3.s64 = 6100;
loc_829A34CC:
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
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

DEFINE_REX_FUNC(sub_829B0330) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x829B0338;
	__savegprlr_25(ctx, base);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// bne cr6,0x829b0348
	if (!cr6.eq) goto loc_829B0348;
loc_829B0340:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x829b05dc
	goto loc_829B05DC;
loc_829B0348:
	// cmplw cr6,r5,r7
	cr6.Compare<u32>(ctx.r5.u32, ctx.r7.u32, xer);
	// beq cr6,0x829b0340
	if (cr6.eq) goto loc_829B0340;
	// lis r11,32767
	ctx.r11.s64 = 2147418112;
	// cmpwi cr6,r8,0
	cr6.Compare<i32>(ctx.r8.s32, 0, xer);
	// ori r25,r11,65535
	ctx.r25.u64 = ctx.r11.u64 | 65535;
	// beq cr6,0x829b037c
	if (cr6.eq) goto loc_829B037C;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq cr6,0x829b037c
	if (cr6.eq) goto loc_829B037C;
	// li r11,0
	ctx.r11.s64 = 0;
	// mr r26,r8
	ctx.r26.u64 = ctx.r8.u64;
	// mr r9,r7
	ctx.r9.u64 = ctx.r7.u64;
	// sth r11,0(r7)
	REX_STORE_U16(ctx.r7.u32 + 0, ctx.r11.u16);
	// b 0x829b0384
	goto loc_829B0384;
loc_829B037C:
	// mr r26,r25
	ctx.r26.u64 = ctx.r25.u64;
	// li r9,0
	ctx.r9.s64 = 0;
loc_829B0384:
	// cmpwi cr6,r6,-1
	cr6.Compare<i32>(ctx.r6.s32, -1, xer);
	// bne cr6,0x829b0390
	if (!cr6.eq) goto loc_829B0390;
	// mr r6,r25
	ctx.r6.u64 = ctx.r25.u64;
loc_829B0390:
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// cmpwi cr6,r6,0
	cr6.Compare<i32>(ctx.r6.s32, 0, xer);
	// ble cr6,0x829b05a4
	if (!cr6.gt) goto loc_829B05A4;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// addi r31,r11,-5600
	ctx.r31.s64 = ctx.r11.s64 + -5600;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// addi r30,r11,-5608
	ctx.r30.s64 = ctx.r11.s64 + -5608;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// addi r29,r11,-5652
	ctx.r29.s64 = ctx.r11.s64 + -5652;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// addi r28,r11,-5752
	ctx.r28.s64 = ctx.r11.s64 + -5752;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// addi r27,r11,-5768
	ctx.r27.s64 = ctx.r11.s64 + -5768;
loc_829B03C8:
	// cmpw cr6,r3,r26
	cr6.Compare<i32>(ctx.r3.s32, ctx.r26.s32, xer);
	// bge cr6,0x829b05a4
	if (!cr6.lt) goto loc_829B05A4;
	// lbzx r10,r4,r5
	ctx.r10.u64 = REX_LOAD_U8(ctx.r4.u32 + ctx.r5.u32);
	// mr. r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x829b05a4
	if (cr0.eq) goto loc_829B05A4;
	// cmplwi cr6,r11,32
	cr6.Compare<u32>(ctx.r11.u32, 32, xer);
	// blt cr6,0x829b03fc
	if (cr6.lt) goto loc_829B03FC;
	// cmplwi cr6,r11,126
	cr6.Compare<u32>(ctx.r11.u32, 126, xer);
	// bgt cr6,0x829b03fc
	if (cr6.gt) goto loc_829B03FC;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x829b0594
	if (cr6.eq) goto loc_829B0594;
	// extsb r11,r10
	ctx.r11.s64 = ctx.r10.s8;
	// b 0x829b0584
	goto loc_829B0584;
loc_829B03FC:
	// cmplwi cr6,r11,161
	cr6.Compare<u32>(ctx.r11.u32, 161, xer);
	// blt cr6,0x829b0424
	if (cr6.lt) goto loc_829B0424;
	// cmplwi cr6,r11,223
	cr6.Compare<u32>(ctx.r11.u32, 223, xer);
	// bgt cr6,0x829b0424
	if (cr6.gt) goto loc_829B0424;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x829b0594
	if (cr6.eq) goto loc_829B0594;
	// extsb r11,r10
	ctx.r11.s64 = ctx.r10.s8;
	// addis r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 65536;
	// addi r11,r11,-320
	ctx.r11.s64 = ctx.r11.s64 + -320;
	// b 0x829b0584
	goto loc_829B0584;
loc_829B0424:
	// cmplwi cr6,r11,129
	cr6.Compare<u32>(ctx.r11.u32, 129, xer);
	// blt cr6,0x829b0434
	if (cr6.lt) goto loc_829B0434;
	// cmplwi cr6,r11,132
	cr6.Compare<u32>(ctx.r11.u32, 132, xer);
	// ble cr6,0x829b0474
	if (!cr6.gt) goto loc_829B0474;
loc_829B0434:
	// cmplwi cr6,r11,135
	cr6.Compare<u32>(ctx.r11.u32, 135, xer);
	// blt cr6,0x829b0444
	if (cr6.lt) goto loc_829B0444;
	// cmplwi cr6,r11,159
	cr6.Compare<u32>(ctx.r11.u32, 159, xer);
	// ble cr6,0x829b0474
	if (!cr6.gt) goto loc_829B0474;
loc_829B0444:
	// cmplwi cr6,r11,224
	cr6.Compare<u32>(ctx.r11.u32, 224, xer);
	// blt cr6,0x829b0454
	if (cr6.lt) goto loc_829B0454;
	// cmplwi cr6,r11,234
	cr6.Compare<u32>(ctx.r11.u32, 234, xer);
	// ble cr6,0x829b0474
	if (!cr6.gt) goto loc_829B0474;
loc_829B0454:
	// cmplwi cr6,r11,237
	cr6.Compare<u32>(ctx.r11.u32, 237, xer);
	// blt cr6,0x829b0464
	if (cr6.lt) goto loc_829B0464;
	// cmplwi cr6,r11,238
	cr6.Compare<u32>(ctx.r11.u32, 238, xer);
	// ble cr6,0x829b0474
	if (!cr6.gt) goto loc_829B0474;
loc_829B0464:
	// cmplwi cr6,r11,250
	cr6.Compare<u32>(ctx.r11.u32, 250, xer);
	// blt cr6,0x829b0578
	if (cr6.lt) goto loc_829B0578;
	// cmplwi cr6,r11,252
	cr6.Compare<u32>(ctx.r11.u32, 252, xer);
	// bgt cr6,0x829b0578
	if (cr6.gt) goto loc_829B0578;
loc_829B0474:
	// add r10,r4,r5
	ctx.r10.u64 = ctx.r4.u64 + ctx.r5.u64;
	// lbz r10,1(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 1);
	// cmplwi cr6,r10,64
	cr6.Compare<u32>(ctx.r10.u32, 64, xer);
	// blt cr6,0x829b0570
	if (cr6.lt) goto loc_829B0570;
	// cmplwi cr6,r10,252
	cr6.Compare<u32>(ctx.r10.u32, 252, xer);
	// bgt cr6,0x829b0570
	if (cr6.gt) goto loc_829B0570;
	// cmplwi cr6,r11,129
	cr6.Compare<u32>(ctx.r11.u32, 129, xer);
	// blt cr6,0x829b04c4
	if (cr6.lt) goto loc_829B04C4;
	// cmplwi cr6,r11,132
	cr6.Compare<u32>(ctx.r11.u32, 132, xer);
	// bgt cr6,0x829b04c4
	if (cr6.gt) goto loc_829B04C4;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x829b0570
	if (cr6.eq) goto loc_829B0570;
	// addi r11,r11,-129
	ctx.r11.s64 = ctx.r11.s64 + -129;
	// addi r10,r10,-64
	ctx.r10.s64 = ctx.r10.s64 + -64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lwzx r11,r11,r27
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r27.u32);
	// lhzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + ctx.r10.u32);
	// sth r11,0(r9)
	REX_STORE_U16(ctx.r9.u32 + 0, ctx.r11.u16);
	// b 0x829b0570
	goto loc_829B0570;
loc_829B04C4:
	// cmplwi cr6,r11,135
	cr6.Compare<u32>(ctx.r11.u32, 135, xer);
	// blt cr6,0x829b04ec
	if (cr6.lt) goto loc_829B04EC;
	// cmplwi cr6,r11,159
	cr6.Compare<u32>(ctx.r11.u32, 159, xer);
	// bgt cr6,0x829b04ec
	if (cr6.gt) goto loc_829B04EC;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x829b0570
	if (cr6.eq) goto loc_829B0570;
	// addi r11,r11,-135
	ctx.r11.s64 = ctx.r11.s64 + -135;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r28
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r28.u32);
	// b 0x829b0560
	goto loc_829B0560;
loc_829B04EC:
	// cmplwi cr6,r11,224
	cr6.Compare<u32>(ctx.r11.u32, 224, xer);
	// blt cr6,0x829b0514
	if (cr6.lt) goto loc_829B0514;
	// cmplwi cr6,r11,234
	cr6.Compare<u32>(ctx.r11.u32, 234, xer);
	// bgt cr6,0x829b0514
	if (cr6.gt) goto loc_829B0514;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x829b0570
	if (cr6.eq) goto loc_829B0570;
	// addi r11,r11,-224
	ctx.r11.s64 = ctx.r11.s64 + -224;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r29
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r29.u32);
	// b 0x829b0560
	goto loc_829B0560;
loc_829B0514:
	// cmplwi cr6,r11,237
	cr6.Compare<u32>(ctx.r11.u32, 237, xer);
	// blt cr6,0x829b053c
	if (cr6.lt) goto loc_829B053C;
	// cmplwi cr6,r11,238
	cr6.Compare<u32>(ctx.r11.u32, 238, xer);
	// bgt cr6,0x829b053c
	if (cr6.gt) goto loc_829B053C;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x829b0570
	if (cr6.eq) goto loc_829B0570;
	// addi r11,r11,-237
	ctx.r11.s64 = ctx.r11.s64 + -237;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r30
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r30.u32);
	// b 0x829b0560
	goto loc_829B0560;
loc_829B053C:
	// cmplwi cr6,r11,250
	cr6.Compare<u32>(ctx.r11.u32, 250, xer);
	// blt cr6,0x829b0570
	if (cr6.lt) goto loc_829B0570;
	// cmplwi cr6,r11,252
	cr6.Compare<u32>(ctx.r11.u32, 252, xer);
	// bgt cr6,0x829b0570
	if (cr6.gt) goto loc_829B0570;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x829b0570
	if (cr6.eq) goto loc_829B0570;
	// addi r11,r11,-250
	ctx.r11.s64 = ctx.r11.s64 + -250;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r31
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
loc_829B0560:
	// addi r10,r10,-64
	ctx.r10.s64 = ctx.r10.s64 + -64;
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + ctx.r10.u32);
	// sth r11,0(r7)
	REX_STORE_U16(ctx.r7.u32 + 0, ctx.r11.u16);
loc_829B0570:
	// addi r4,r4,1
	ctx.r4.s64 = ctx.r4.s64 + 1;
	// b 0x829b0588
	goto loc_829B0588;
loc_829B0578:
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x829b0594
	if (cr6.eq) goto loc_829B0594;
	// li r11,-1
	ctx.r11.s64 = -1;
loc_829B0584:
	// sth r11,0(r9)
	REX_STORE_U16(ctx.r9.u32 + 0, ctx.r11.u16);
loc_829B0588:
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x829b0594
	if (cr6.eq) goto loc_829B0594;
	// addi r9,r9,2
	ctx.r9.s64 = ctx.r9.s64 + 2;
loc_829B0594:
	// addi r4,r4,1
	ctx.r4.s64 = ctx.r4.s64 + 1;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// cmpw cr6,r4,r6
	cr6.Compare<i32>(ctx.r4.s32, ctx.r6.s32, xer);
	// blt cr6,0x829b03c8
	if (cr6.lt) goto loc_829B03C8;
loc_829B05A4:
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x829b05b4
	if (cr6.eq) goto loc_829B05B4;
	// cmpw cr6,r26,r25
	cr6.Compare<i32>(ctx.r26.s32, ctx.r25.s32, xer);
	// bne cr6,0x829b05b8
	if (!cr6.eq) goto loc_829B05B8;
loc_829B05B4:
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
loc_829B05B8:
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x829b05dc
	if (cr6.eq) goto loc_829B05DC;
	// cmpw cr6,r3,r8
	cr6.Compare<i32>(ctx.r3.s32, ctx.r8.s32, xer);
	// bge cr6,0x829b05dc
	if (!cr6.lt) goto loc_829B05DC;
	// cmpw cr6,r4,r6
	cr6.Compare<i32>(ctx.r4.s32, ctx.r6.s32, xer);
	// bge cr6,0x829b05dc
	if (!cr6.lt) goto loc_829B05DC;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// sth r11,0(r9)
	REX_STORE_U16(ctx.r9.u32 + 0, ctx.r11.u16);
loc_829B05DC:
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829C43F0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x829C43F8;
	__savegprlr_28(ctx, base);
	// stfd f31,-48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r31,-32009
	ctx.r31.s64 = -2097741824;
	// fmr f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f1.f64;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// lwz r3,24372(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 24372);
	// bl 0x829c8e70
	ctx.lr = 0x829C441C;
	sub_829C8E70(ctx, base);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829c3710
	ctx.lr = 0x829C4430;
	sub_829C3710(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lwz r3,24372(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 24372);
	// bl 0x829c8ed8
	ctx.lr = 0x829C443C;
	sub_829C8ED8(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lfd f31,-48(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829C6A40) {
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
	// lis r31,-32009
	ctx.r31.s64 = -2097741824;
	// lwz r11,25768(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 25768);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x829c6a78
	if (!cr6.eq) goto loc_829C6A78;
	// bl 0x829cc048
	ctx.lr = 0x829C6A64;
	sub_829CC048(ctx, base);
	// lis r11,-31911
	ctx.r11.s64 = -2091319296;
	// li r5,5504
	ctx.r5.s64 = 5504;
	// addi r3,r11,-25280
	ctx.r3.s64 = ctx.r11.s64 + -25280;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82a03370
	ctx.lr = 0x829C6A78;
	sub_82A03370(ctx, base);
loc_829C6A78:
	// lwz r11,25768(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 25768);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,25768(r31)
	REX_STORE_U32(ctx.r31.u32 + 25768, ctx.r11.u32);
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

DEFINE_REX_FUNC(sub_829CA180) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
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
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// addi r31,r11,26136
	ctx.r31.s64 = ctx.r11.s64 + 26136;
	// lwz r3,-4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// bl 0x829c8e70
	ctx.lr = 0x829CA1A4;
	sub_829C8E70(ctx, base);
	// lwz r30,0(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x829ca1c4
	if (cr6.eq) goto loc_829CA1C4;
loc_829CA1B0:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829ca0b8
	ctx.lr = 0x829CA1B8;
	sub_829CA0B8(ctx, base);
	// lwz r30,64(r30)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r30.u32 + 64);
	// cmplwi r30,0
	cr0.Compare<u32>(ctx.r30.u32, 0, xer);
	// bne 0x829ca1b0
	if (!cr0.eq) goto loc_829CA1B0;
loc_829CA1C4:
	// lwz r3,-4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// bl 0x829c8ed8
	ctx.lr = 0x829CA1CC;
	sub_829C8ED8(ctx, base);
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

DEFINE_REX_FUNC(sub_829CD368) {
	REX_FUNC_PROLOGUE();
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r3,r5
	ctx.r3.u64 = ctx.r5.u64;
	// addi r6,r11,50
	ctx.r6.s64 = ctx.r11.s64 + 50;
	// addi r5,r11,48
	ctx.r5.s64 = ctx.r11.s64 + 48;
	// b 0x829cabe0
	REX_MUSTTAIL return sub_829CABE0(ctx, base);
}

DEFINE_REX_FUNC(sub_829CE138) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x829CE140;
	__savegprlr_25(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// mr r27,r6
	ctx.r27.u64 = ctx.r6.u64;
	// mr r30,r7
	ctx.r30.u64 = ctx.r7.u64;
	// mr r26,r8
	ctx.r26.u64 = ctx.r8.u64;
	// mr r29,r9
	ctx.r29.u64 = ctx.r9.u64;
	// mr r25,r10
	ctx.r25.u64 = ctx.r10.u64;
	// cmpwi cr6,r4,4096
	cr6.Compare<i32>(ctx.r4.s32, 4096, xer);
	// bge cr6,0x829ce178
	if (!cr6.lt) goto loc_829CE178;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r3,-1
	ctx.r3.s64 = -1;
	// sth r11,0(r28)
	REX_STORE_U16(ctx.r28.u32 + 0, ctx.r11.u16);
	// b 0x829ce20c
	goto loc_829CE20C;
loc_829CE178:
	// addi r7,r1,92
	ctx.r7.s64 = ctx.r1.s64 + 92;
	// addi r6,r1,88
	ctx.r6.s64 = ctx.r1.s64 + 88;
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829cdda8
	ctx.lr = 0x829CE190;
	sub_829CDDA8(ctx, base);
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// bne 0x829ce1a0
	if (!cr0.eq) goto loc_829CE1A0;
loc_829CE198:
	// li r3,-1
	ctx.r3.s64 = -1;
	// b 0x829ce20c
	goto loc_829CE20C;
loc_829CE1A0:
	// subf r11,r31,r3
	ctx.r11.u64 = ctx.r3.u64 - ctx.r31.u64;
	// extsh. r11,r11
	ctx.r11.s64 = ctx.r11.s16;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// sth r11,0(r28)
	REX_STORE_U16(ctx.r28.u32 + 0, ctx.r11.u16);
	// ble 0x829ce198
	if (!cr0.gt) goto loc_829CE198;
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// li r7,-1
	ctx.r7.s64 = -1;
	// lwz r10,84(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// li r3,0
	ctx.r3.s64 = 0;
	// lwz r9,88(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r8,92(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// stw r11,0(r25)
	REX_STORE_U32(ctx.r25.u32 + 0, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r10,0(r29)
	REX_STORE_U8(ctx.r29.u32 + 0, ctx.r10.u8);
	// lwz r10,244(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 244);
	// stb r9,0(r30)
	REX_STORE_U8(ctx.r30.u32 + 0, ctx.r9.u8);
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// stb r7,0(r27)
	REX_STORE_U8(ctx.r27.u32 + 0, ctx.r7.u8);
	// lbz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// lbz r9,0(r29)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r29.u32 + 0);
	// extsb r10,r10
	ctx.r10.s64 = ctx.r10.s8;
	// extsb r9,r9
	ctx.r9.s64 = ctx.r9.s8;
	// mullw r10,r10,r9
	ctx.r10.s64 = static_cast<i64>(ctx.r10.s32) * static_cast<i64>(ctx.r9.s32);
	// srawi r10,r10,3
	xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0x7) != 0);
	ctx.r10.s64 = ctx.r10.s32 >> 3;
	// addze r10,r10
	temp.s64 = ctx.r10.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r10.u32;
	ctx.r10.s64 = temp.s64;
	// stb r10,0(r26)
	REX_STORE_U8(ctx.r26.u32 + 0, ctx.r10.u8);
	// lwz r10,252(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 252);
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
loc_829CE20C:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829D5220) {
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
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r11,0
	ctx.r11.s64 = 0;
	// lwz r10,2596(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 2596);
	// cmpwi cr6,r10,1
	cr6.Compare<i32>(ctx.r10.s32, 1, xer);
	// bne cr6,0x829d524c
	if (!cr6.eq) goto loc_829D524C;
	// li r11,1
	ctx.r11.s64 = 1;
loc_829D524C:
	// lwz r9,2592(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 2592);
	// cmpwi cr6,r9,1
	cr6.Compare<i32>(ctx.r9.s32, 1, xer);
	// bne cr6,0x829d525c
	if (!cr6.eq) goto loc_829D525C;
	// ori r11,r11,2
	ctx.r11.u64 = ctx.r11.u64 | 2;
loc_829D525C:
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// beq cr6,0x829d52bc
	if (cr6.eq) goto loc_829D52BC;
	// cmpwi cr6,r11,2
	cr6.Compare<i32>(ctx.r11.s32, 2, xer);
	// beq cr6,0x829d52b4
	if (cr6.eq) goto loc_829D52B4;
	// cmpwi cr6,r11,3
	cr6.Compare<i32>(ctx.r11.s32, 3, xer);
	// bne cr6,0x829d52ac
	if (!cr6.eq) goto loc_829D52AC;
	// li r4,25
	ctx.r4.s64 = 25;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829de920
	ctx.lr = 0x829D5280;
	sub_829DE920(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmpwi cr6,r31,0
	cr6.Compare<i32>(ctx.r31.s32, 0, xer);
	// bne cr6,0x829d52c0
	if (!cr6.eq) goto loc_829D52C0;
	// bl 0x829e67a8
	ctx.lr = 0x829D5290;
	sub_829E67A8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x829d52ac
	if (!cr6.eq) goto loc_829D52AC;
	// li r4,72
	ctx.r4.s64 = 72;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829de920
	ctx.lr = 0x829D52A4;
	sub_829DE920(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x829d52c0
	if (!cr6.eq) goto loc_829D52C0;
loc_829D52AC:
	// li r31,3
	ctx.r31.s64 = 3;
	// b 0x829d52c0
	goto loc_829D52C0;
loc_829D52B4:
	// li r31,2
	ctx.r31.s64 = 2;
	// b 0x829d52c0
	goto loc_829D52C0;
loc_829D52BC:
	// li r31,1
	ctx.r31.s64 = 1;
loc_829D52C0:
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// li r4,25
	ctx.r4.s64 = 25;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829de970
	ctx.lr = 0x829D52D0;
	sub_829DE970(ctx, base);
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

DEFINE_REX_FUNC(sub_829DAE20) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x829DAE28;
	__savegprlr_26(ctx, base);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lhz r8,30(r3)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r3.u32 + 30);
	// lhz r7,28(r3)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r3.u32 + 28);
	// lis r6,-30584
	ctx.r6.s64 = -2004353024;
	// addi r9,r11,-14144
	ctx.r9.s64 = ctx.r11.s64 + -14144;
	// lwz r29,0(r3)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// extsh r11,r8
	ctx.r11.s64 = ctx.r8.s16;
	// lwz r30,24(r3)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r3.u32 + 24);
	// extsh r7,r7
	ctx.r7.s64 = ctx.r7.s16;
	// lwz r8,20(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// ori r10,r6,34953
	ctx.r10.u64 = ctx.r6.u64 | 34953;
	// lwz r5,16(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// lwz r6,12(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// mr r28,r10
	ctx.r28.u64 = ctx.r10.u64;
	// lwz r7,8(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// mr r27,r10
	ctx.r27.u64 = ctx.r10.u64;
	// lwz r26,4(r3)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// rlwinm r10,r29,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// srawi r31,r11,1
	xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1) != 0);
	ctx.r31.s64 = ctx.r11.s32 >> 1;
	// cmpwi cr6,r26,0
	cr6.Compare<i32>(ctx.r26.s32, 0, xer);
	// addze r31,r31
	temp.s64 = ctx.r31.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r31.u32;
	ctx.r31.s64 = temp.s64;
	// lwzx r10,r10,r9
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// add r9,r31,r30
	ctx.r9.u64 = ctx.r31.u64 + ctx.r30.u64;
	// srawi r31,r11,1
	xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1) != 0);
	ctx.r31.s64 = ctx.r11.s32 >> 1;
	// add r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 + ctx.r8.u64;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// divw r8,r9,r10
	ctx.r8.u64 = static_cast<u32>((ctx.r10.s32 && !(ctx.r9.s32 == INT32_MIN && ctx.r10.s32 == -1)) ? ctx.r9.s32 / ctx.r10.s32 : 0);
	// add r8,r8,r5
	ctx.r8.u64 = ctx.r8.u64 + ctx.r5.u64;
	// addze r5,r31
	temp.s64 = ctx.r31.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r31.u32;
	ctx.r5.s64 = temp.s64;
	// divw r31,r9,r10
	ctx.r31.u64 = static_cast<u32>((ctx.r10.s32 && !(ctx.r9.s32 == INT32_MIN && ctx.r10.s32 == -1)) ? ctx.r9.s32 / ctx.r10.s32 : 0);
	// rlwinm r5,r5,1,0,30
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 1) & 0xFFFFFFFE;
	// mullw r10,r31,r10
	ctx.r10.s64 = static_cast<i64>(ctx.r31.s32) * static_cast<i64>(ctx.r10.s32);
	// subf r31,r5,r11
	ctx.r31.u64 = ctx.r11.u64 - ctx.r5.u64;
	// mulhw r11,r8,r28
	ctx.r11.s64 = (static_cast<i64>(ctx.r8.s32) * static_cast<i64>(ctx.r28.s32)) >> 32;
	// subf r5,r10,r9
	ctx.r5.u64 = ctx.r9.u64 - ctx.r10.u64;
	// add r9,r11,r8
	ctx.r9.u64 = ctx.r11.u64 + ctx.r8.u64;
	// srawi r11,r9,5
	xer.ca = (ctx.r9.s32 < 0) & ((ctx.r9.u32 & 0x1F) != 0);
	ctx.r11.s64 = ctx.r9.s32 >> 5;
	// rlwinm r10,r11,1,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// add r11,r6,r10
	ctx.r11.u64 = ctx.r6.u64 + ctx.r10.u64;
	// mulli r6,r10,60
	ctx.r6.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(60));
	// mulhw r10,r11,r27
	ctx.r10.s64 = (static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r27.s32)) >> 32;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// subf r8,r6,r8
	ctx.r8.u64 = ctx.r8.u64 - ctx.r6.u64;
	// srawi r10,r10,5
	xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0x1F) != 0);
	ctx.r10.s64 = ctx.r10.s32 >> 5;
	// rlwinm r9,r10,1,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0x1;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// mulli r9,r10,60
	ctx.r9.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(60));
	// add r10,r7,r10
	ctx.r10.u64 = ctx.r7.u64 + ctx.r10.u64;
	// subf r11,r9,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r9.u64;
	// beq cr6,0x829daf40
	if (cr6.eq) goto loc_829DAF40;
	// cmpwi cr6,r8,0
	cr6.Compare<i32>(ctx.r8.s32, 0, xer);
	// bne cr6,0x829daf40
	if (!cr6.eq) goto loc_829DAF40;
	// lis r7,26214
	ctx.r7.s64 = 1717960704;
	// ori r6,r7,26215
	ctx.r6.u64 = ctx.r7.u64 | 26215;
	// mulhw r9,r11,r6
	ctx.r9.s64 = (static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r6.s32)) >> 32;
	// srawi r9,r9,2
	xer.ca = (ctx.r9.s32 < 0) & ((ctx.r9.u32 & 0x3) != 0);
	ctx.r9.s64 = ctx.r9.s32 >> 2;
	// rlwinm r7,r9,1,31,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0x1;
	// add r9,r9,r7
	ctx.r9.u64 = ctx.r9.u64 + ctx.r7.u64;
	// rlwinm r7,r9,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// add r7,r9,r7
	ctx.r7.u64 = ctx.r9.u64 + ctx.r7.u64;
	// rlwinm r6,r7,1,0,30
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 1) & 0xFFFFFFFE;
	// subf. r9,r6,r11
	ctx.r9.u64 = ctx.r11.u64 - ctx.r6.u64;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq 0x829daf40
	if (cr0.eq) goto loc_829DAF40;
	// cmpwi cr6,r5,0
	cr6.Compare<i32>(ctx.r5.s32, 0, xer);
	// beq cr6,0x829daf3c
	if (cr6.eq) goto loc_829DAF3C;
	// cmpwi cr6,r5,1
	cr6.Compare<i32>(ctx.r5.s32, 1, xer);
	// bne cr6,0x829daf40
	if (!cr6.eq) goto loc_829DAF40;
loc_829DAF3C:
	// li r5,2
	ctx.r5.s64 = 2;
loc_829DAF40:
	// stw r29,0(r4)
	REX_STORE_U32(ctx.r4.u32 + 0, ctx.r29.u32);
	// lwz r6,4(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// stw r10,8(r4)
	REX_STORE_U32(ctx.r4.u32 + 8, ctx.r10.u32);
	// stw r11,12(r4)
	REX_STORE_U32(ctx.r4.u32 + 12, ctx.r11.u32);
	// stw r8,16(r4)
	REX_STORE_U32(ctx.r4.u32 + 16, ctx.r8.u32);
	// stw r5,20(r4)
	REX_STORE_U32(ctx.r4.u32 + 20, ctx.r5.u32);
	// stw r6,4(r4)
	REX_STORE_U32(ctx.r4.u32 + 4, ctx.r6.u32);
	// sth r31,30(r4)
	REX_STORE_U16(ctx.r4.u32 + 30, ctx.r31.u16);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829EA9F8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x829EAA00;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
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
	// bl 0x829e7c28
	ctx.lr = 0x829EAA18;
	sub_829E7C28(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x829eaa38
	if (cr6.eq) goto loc_829EAA38;
	// lis r4,-253
	ctx.r4.s64 = -16580608;
	// li r3,0
	ctx.r3.s64 = 0;
	// ori r4,r4,527
	ctx.r4.u64 = ctx.r4.u64 | 527;
	// bl 0x829eb3a8
	ctx.lr = 0x829EAA30;
	sub_829EB3A8(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_829EAA38:
	// lwz r11,712(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 712);
	// lis r10,3
	ctx.r10.s64 = 196608;
	// rlwinm r8,r11,11,0,20
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 11) & 0xFFFFF800;
	// ori r9,r10,65535
	ctx.r9.u64 = ctx.r10.u64 | 65535;
	// stw r8,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r8.u32);
	// lwz r7,728(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 728);
	// stw r7,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r7.u32);
	// lwz r11,708(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 708);
	// cmpw cr6,r11,r9
	cr6.Compare<i32>(ctx.r11.s32, ctx.r9.s32, xer);
	// bne cr6,0x829eaa74
	if (!cr6.eq) goto loc_829EAA74;
	// li r6,-1
	ctx.r6.s64 = -1;
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r6,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r6.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_829EAA74:
	// lwz r5,728(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 728);
	// lis r4,-28254
	ctx.r4.s64 = -1851654144;
	// mullw r11,r5,r11
	ctx.r11.s64 = static_cast<i64>(ctx.r5.s32) * static_cast<i64>(ctx.r11.s32);
	// ori r3,r4,46021
	ctx.r3.u64 = ctx.r4.u64 | 46021;
	// mulhw r10,r11,r3
	ctx.r10.s64 = (static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r3.s32)) >> 32;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// srawi r11,r11,10
	xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x3FF) != 0);
	ctx.r11.s64 = ctx.r11.s32 >> 10;
	// rlwinm r10,r11,1,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r10,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r10.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82A010B8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	// stfd f1,16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 16, ctx.f1.u64);
	// lhz r11,16(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 16);
	// rlwinm. r11,r11,0,17,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x7FF0;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82a010e0
	if (!cr0.eq) goto loc_82A010E0;
	// lwz r11,16(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 16);
	// clrlwi. r11,r11,12
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82a0111c
	if (!cr0.eq) goto loc_82A0111C;
	// lwz r11,20(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 20);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x82a0111c
	if (!cr6.eq) goto loc_82A0111C;
loc_82A010E0:
	// fctid f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.s64 = std::isnan(ctx.f1.f64) ? i64(0x8000000000000000ULL) : (ctx.f1.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvtsd_si64(simde_mm_load_sd(&ctx.f1.f64));
	// fcfid f0,f0
	ctx.f0.f64 = f64(ctx.f0.s64);
	// fcmpu cr6,f0,f1
	cr6.Compare(ctx.f0.f64, ctx.f1.f64);
	// bne cr6,0x82a0111c
	if (!cr6.eq) goto loc_82A0111C;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f0,-13568(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -13568);
	// fmul f0,f1,f0
	ctx.f0.f64 = ctx.f1.f64 * ctx.f0.f64;
	// fctid f13,f0
	ctx.f13.s64 = std::isnan(ctx.f0.f64) ? i64(0x8000000000000000ULL) : (ctx.f0.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvtsd_si64(simde_mm_load_sd(&ctx.f0.f64));
	// fcfid f13,f13
	ctx.f13.f64 = f64(ctx.f13.s64);
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// bne cr6,0x82a01114
	if (!cr6.eq) goto loc_82A01114;
	// li r3,2
	ctx.r3.s64 = 2;
	// blr 
	return;
loc_82A01114:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
loc_82A0111C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(__savevmx_14) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// li r11,-288
	ctx.r11.s64 = -288;
	// stvx v14,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v14.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-272
	ctx.r11.s64 = -272;
	// stvx v15,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v15.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-256
	ctx.r11.s64 = -256;
	// stvx v16,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v16.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-240
	ctx.r11.s64 = -240;
	// stvx v17,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v17.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-224
	ctx.r11.s64 = -224;
	// stvx v18,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v18.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-208
	ctx.r11.s64 = -208;
	// stvx v19,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v19.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-192
	ctx.r11.s64 = -192;
	// stvx v20,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v20.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-176
	ctx.r11.s64 = -176;
	// stvx v21,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v21.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-160
	ctx.r11.s64 = -160;
	// stvx v22,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v22.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-144
	ctx.r11.s64 = -144;
	// stvx v23,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v23.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-128
	ctx.r11.s64 = -128;
	// stvx v24,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v24.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-112
	ctx.r11.s64 = -112;
	// stvx v25,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-96
	ctx.r11.s64 = -96;
	// stvx v26,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v26.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-80
	ctx.r11.s64 = -80;
	// stvx v27,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v27.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-64
	ctx.r11.s64 = -64;
	// stvx v28,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v28.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-48
	ctx.r11.s64 = -48;
	// stvx v29,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-32
	ctx.r11.s64 = -32;
	// stvx v30,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-16
	ctx.r11.s64 = -16;
	// stvx v31,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(__restvmx_123) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// li r11,-80
	ctx.r11.s64 = -80;
	// lvx128 v123,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v123.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-64
	ctx.r11.s64 = -64;
	// lvx128 v124,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v124.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-48
	ctx.r11.s64 = -48;
	// lvx128 v125,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v125.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-32
	ctx.r11.s64 = -32;
	// lvx128 v126,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-16
	ctx.r11.s64 = -16;
	// lvx128 v127,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A04E50) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82A04E58;
	__savegprlr_29(ctx, base);
	// stfd f30,-48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f30.u64);
	// stfd f31,-40(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -40, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-16377
	ctx.r11.s64 = -1073283072;
	// fmr f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f1.f64;
	// li r3,248
	ctx.r3.s64 = 248;
	// stfd f31,160(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 160, ctx.f31.u64);
	// ori r29,r11,65279
	ctx.r29.u64 = ctx.r11.u64 | 65279;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x82a07ed0
	ctx.lr = 0x82A04E80;
	sub_82A07ED0(ctx, base);
	// lhz r11,160(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 160);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// rlwinm r11,r11,0,17,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x7FF0;
	// cmplwi cr6,r11,32752
	cr6.Compare<u32>(ctx.r11.u32, 32752, xer);
	// bne cr6,0x82a04edc
	if (!cr6.eq) goto loc_82A04EDC;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82a07d60
	ctx.lr = 0x82A04E9C;
	sub_82A07D60(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// ble 0x82a04ec8
	if (!cr0.gt) goto loc_82A04EC8;
	// cmpwi cr6,r3,2
	cr6.Compare<i32>(ctx.r3.s32, 2, xer);
	// ble cr6,0x82a05074
	if (!cr6.gt) goto loc_82A05074;
	// cmpwi cr6,r3,3
	cr6.Compare<i32>(ctx.r3.s32, 3, xer);
	// bne cr6,0x82a04ec8
	if (!cr6.eq) goto loc_82A04EC8;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// li r3,31
	ctx.r3.s64 = 31;
	// bl 0x82a079d0
	ctx.lr = 0x82A04EC4;
	sub_82A079D0(ctx, base);
	// b 0x82a0509c
	goto loc_82A0509C;
loc_82A04EC8:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r3,8
	ctx.r3.s64 = 8;
	// lfd f0,-14904(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// fadd f2,f31,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f31.f64 + ctx.f0.f64;
	// b 0x82a0508c
	goto loc_82A0508C;
loc_82A04EDC:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f0,-14936(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -14936);
	// fcmpu cr6,f31,f0
	ctx.fpscr.DisableFlushMode();
	cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// beq cr6,0x82a05074
	if (cr6.eq) goto loc_82A05074;
	// fcmpu cr6,f31,f0
	cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// bge cr6,0x82a04efc
	if (!cr6.lt) goto loc_82A04EFC;
	// fneg f1,f31
	ctx.f1.u64 = ctx.f31.u64 ^ 0x8000000000000000;
	// b 0x82a04f00
	goto loc_82A04F00;
loc_82A04EFC:
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
loc_82A04F00:
	// fcmpu cr6,f31,f0
	cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// li r31,-1
	ctx.r31.s64 = -1;
	// blt cr6,0x82a04f10
	if (cr6.lt) goto loc_82A04F10;
	// li r31,1
	ctx.r31.s64 = 1;
loc_82A04F10:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f30,-14904(r11)
	ctx.f30.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// fcmpu cr6,f1,f30
	cr6.Compare(ctx.f1.f64, ctx.f30.f64);
	// addi r11,r11,-9032
	ctx.r11.s64 = ctx.r11.s64 + -9032;
	// ble cr6,0x82a04fc0
	if (!cr6.gt) goto loc_82A04FC0;
	// lfd f0,8(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + 8);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// ble cr6,0x82a04f8c
	if (!cr6.gt) goto loc_82A04F8C;
	// lfd f0,16(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + 16);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// ble cr6,0x82a04f54
	if (!cr6.gt) goto loc_82A04F54;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// lfd f0,12784(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + 12784);
	// fmul f2,f0,f31
	ctx.f2.f64 = ctx.f0.f64 * ctx.f31.f64;
loc_82A04F4C:
	// li r3,17
	ctx.r3.s64 = 17;
	// b 0x82a0508c
	goto loc_82A0508C;
loc_82A04F54:
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x82a01f88
	ctx.lr = 0x82A04F5C;
	sub_82A01F88(ctx, base);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// addi r4,r11,-1
	ctx.r4.s64 = ctx.r11.s64 + -1;
	// cmpwi cr6,r4,1024
	cr6.Compare<i32>(ctx.r4.s32, 1024, xer);
	// stw r4,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r4.u32);
	// ble cr6,0x82a04f80
	if (!cr6.gt) goto loc_82A04F80;
	// addi r4,r4,-1536
	ctx.r4.s64 = ctx.r4.s64 + -1536;
	// bl 0x82a07ce8
	ctx.lr = 0x82A04F78;
	sub_82A07CE8(ctx, base);
	// fmr f2,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f1.f64;
	// b 0x82a04f4c
	goto loc_82A04F4C;
loc_82A04F80:
	// bl 0x82a07ce8
	ctx.lr = 0x82A04F84;
	sub_82A07CE8(ctx, base);
	// fmr f2,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f1.f64;
	// b 0x82a04fb0
	goto loc_82A04FB0;
loc_82A04F8C:
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x82a01f88
	ctx.lr = 0x82A04F94;
	sub_82A01F88(ctx, base);
	// lwz r4,80(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// bl 0x82a07ce8
	ctx.lr = 0x82A04F9C;
	sub_82A07CE8(ctx, base);
	// fdiv f0,f30,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f30.f64 / ctx.f1.f64;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fsub f13,f1,f0
	ctx.f13.f64 = ctx.f1.f64 - ctx.f0.f64;
	// lfd f0,-13568(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -13568);
	// fmul f2,f13,f0
	ctx.f2.f64 = ctx.f13.f64 * ctx.f0.f64;
loc_82A04FB0:
	// cmpwi cr6,r31,0
	cr6.Compare<i32>(ctx.r31.s32, 0, xer);
	// bge cr6,0x82a05068
	if (!cr6.lt) goto loc_82A05068;
	// fneg f2,f2
	ctx.f2.u64 = ctx.f2.u64 ^ 0x8000000000000000;
	// b 0x82a05068
	goto loc_82A05068;
loc_82A04FC0:
	// lfd f0,0(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// fcmpu cr6,f1,f0
	cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// bge cr6,0x82a05010
	if (!cr6.lt) goto loc_82A05010;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// stfd f2,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.f2.u64);
	// lhz r11,88(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 88);
	// rlwinm. r11,r11,0,17,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x7FF0;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82a05068
	if (!cr0.eq) goto loc_82A05068;
	// lwz r11,88(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// clrlwi. r11,r11,12
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82a04ff8
	if (!cr0.eq) goto loc_82A04FF8;
	// lwz r11,92(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82a05068
	if (cr6.eq) goto loc_82A05068;
loc_82A04FF8:
	// li r4,1536
	ctx.r4.s64 = 1536;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82a07d28
	ctx.lr = 0x82A05004;
	sub_82A07D28(ctx, base);
	// fmr f2,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f1.f64;
	// li r3,18
	ctx.r3.s64 = 18;
	// b 0x82a0508c
	goto loc_82A0508C;
loc_82A05010:
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// fmul f0,f31,f31
	ctx.f0.f64 = ctx.f31.f64 * ctx.f31.f64;
	// lfd f13,-8920(r10)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r10.u32 + -8920);
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lfd f12,-8928(r10)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r10.u32 + -8928);
	// fsub f11,f0,f12
	ctx.f11.f64 = ctx.f0.f64 - ctx.f12.f64;
	// lfd f12,40(r11)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r11.u32 + 40);
	// fnmsub f12,f0,f13,f12
	ctx.f12.f64 = -std::fma(ctx.f0.f64, ctx.f13.f64, -ctx.f12.f64);
	// lfd f13,64(r11)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r11.u32 + 64);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// fmadd f11,f11,f0,f13
	ctx.f11.f64 = std::fma(ctx.f11.f64, ctx.f0.f64, ctx.f13.f64);
	// lfd f13,-8936(r11)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r11.u32 + -8936);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// fmsub f12,f12,f0,f13
	ctx.f12.f64 = std::fma(ctx.f12.f64, ctx.f0.f64, -ctx.f13.f64);
	// lfd f13,-8944(r11)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r11.u32 + -8944);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// fmsub f11,f11,f0,f13
	ctx.f11.f64 = std::fma(ctx.f11.f64, ctx.f0.f64, -ctx.f13.f64);
	// lfd f13,-8952(r11)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r11.u32 + -8952);
	// fmsub f13,f12,f0,f13
	ctx.f13.f64 = std::fma(ctx.f12.f64, ctx.f0.f64, -ctx.f13.f64);
	// fdiv f13,f13,f11
	ctx.f13.f64 = ctx.f13.f64 / ctx.f11.f64;
	// fmadd f0,f13,f0,f30
	ctx.f0.f64 = std::fma(ctx.f13.f64, ctx.f0.f64, ctx.f30.f64);
	// fmul f2,f0,f31
	ctx.f2.f64 = ctx.f0.f64 * ctx.f31.f64;
loc_82A05068:
	// rlwinm. r11,r30,0,28,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 0) & 0x8;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82a05088
	if (cr0.eq) goto loc_82A05088;
	// fmr f31,f2
	ctx.f31.f64 = ctx.f2.f64;
loc_82A05074:
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82a07ed0
	ctx.lr = 0x82A05080;
	sub_82A07ED0(ctx, base);
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// b 0x82a0509c
	goto loc_82A0509C;
loc_82A05088:
	// li r3,16
	ctx.r3.s64 = 16;
loc_82A0508C:
	// mr r7,r30
	ctx.r7.u64 = ctx.r30.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// li r4,31
	ctx.r4.s64 = 31;
	// bl 0x82a07ad8
	ctx.lr = 0x82A0509C;
	sub_82A07AD8(ctx, base);
loc_82A0509C:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lfd f30,-48(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// lfd f31,-40(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -40);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82A18100) {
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
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -13792);
	// bl 0x829ff4f0
	ctx.lr = 0x82A18118;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// addi r11,r11,-12024
	ctx.r11.s64 = ctx.r11.s64 + -12024;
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

DEFINE_REX_FUNC(sub_82A19618) {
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
	// addi r11,r11,-32480
	ctx.r11.s64 = ctx.r11.s64 + -32480;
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

DEFINE_REX_FUNC(sub_82A1CB88) {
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
	// addi r11,r11,-15680
	ctx.r11.s64 = ctx.r11.s64 + -15680;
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

DEFINE_REX_FUNC(sub_82A20550) {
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
	// addi r11,r11,1984
	ctx.r11.s64 = ctx.r11.s64 + 1984;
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

DEFINE_REX_FUNC(sub_82A241D0) {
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
	// addi r11,r11,20480
	ctx.r11.s64 = ctx.r11.s64 + 20480;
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

DEFINE_REX_FUNC(sub_82A28008) {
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
	// addi r11,r11,-26464
	ctx.r11.s64 = ctx.r11.s64 + -26464;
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

DEFINE_REX_FUNC(sub_82A2BF78) {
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
	// addi r11,r11,-6304
	ctx.r11.s64 = ctx.r11.s64 + -6304;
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

DEFINE_REX_FUNC(sub_82A300C8) {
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
	// lfs f0,-14260(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14260);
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
	// addi r11,r11,14048
	ctx.r11.s64 = ctx.r11.s64 + 14048;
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

DEFINE_REX_FUNC(sub_82A344C8) {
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
	// addi r11,r11,-30432
	ctx.r11.s64 = ctx.r11.s64 + -30432;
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

DEFINE_REX_FUNC(sub_82A38DE8) {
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
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -5680);
	// bl 0x829ff4f0
	ctx.lr = 0x82A38E00;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,-32696
	ctx.r11.s64 = ctx.r11.s64 + -32696;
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

DEFINE_REX_FUNC(sub_82A3BF88) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lfs f0,21448(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21448);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-12684(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12684);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,-2828(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -2828, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A3CF50) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// lfs f0,-2380(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2380);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f13,22832(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22832);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// fsubs f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// stfs f0,-1612(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -1612, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A3EA18) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r3,r11,2640
	ctx.r3.s64 = ctx.r11.s64 + 2640;
	// b 0x82311e68
	REX_MUSTTAIL return sub_82311E68(ctx, base);
}

DEFINE_REX_FUNC(sub_82A3F728) {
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
	// addi r6,r1,-28
	ctx.r6.s64 = ctx.r1.s64 + -28;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// lfs f0,-5508(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -5508);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lfs f13,-5512(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5512);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// stfs f13,-32(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,29584
	ctx.r11.s64 = ctx.r11.s64 + 29584;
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

DEFINE_REX_FUNC(sub_82A43E70) {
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
	// addi r11,r11,-17072
	ctx.r11.s64 = ctx.r11.s64 + -17072;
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

DEFINE_REX_FUNC(sub_82A48A78) {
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
	// lfs f0,-4400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-4404(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4404);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,2640
	ctx.r11.s64 = ctx.r11.s64 + 2640;
	// lfs f0,-4396(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -4396);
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

DEFINE_REX_FUNC(sub_82A4D670) {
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
	// addi r11,r11,22928
	ctx.r11.s64 = ctx.r11.s64 + 22928;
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

DEFINE_REX_FUNC(sub_82A602C0) {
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
	// addi r11,r11,352
	ctx.r11.s64 = ctx.r11.s64 + 352;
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

DEFINE_REX_FUNC(sub_82A67978) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// lis r8,-32232
	ctx.r8.s64 = -2112356352;
	// lis r9,-32229
	ctx.r9.s64 = -2112159744;
	// addi r11,r11,-22256
	ctx.r11.s64 = ctx.r11.s64 + -22256;
	// li r10,20
	ctx.r10.s64 = 20;
	// addi r11,r11,32
	ctx.r11.s64 = ctx.r11.s64 + 32;
	// lfs f0,-11580(r8)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// li r7,0
	ctx.r7.s64 = 0;
	// lfs f13,29316(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 29316);
	ctx.f13.f64 = f64(temp.f32);
loc_82A679A0:
	// addi r9,r11,16
	ctx.r9.s64 = ctx.r11.s64 + 16;
	// stfs f0,40(r11)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 40, temp.u32);
	// addi r8,r11,-16
	ctx.r8.s64 = ctx.r11.s64 + -16;
	// stfs f0,36(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 36, temp.u32);
	// addi r6,r11,-32
	ctx.r6.s64 = ctx.r11.s64 + -32;
	// stfs f0,32(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 32, temp.u32);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stfs f13,44(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 44, temp.u32);
	// stw r7,48(r11)
	REX_STORE_U32(ctx.r11.u32 + 48, ctx.r7.u32);
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r11,96
	ctx.r11.s64 = ctx.r11.s64 + 96;
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bge cr6,0x82a679a0
	if (!cr6.lt) goto loc_82A679A0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A76B38) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82A76B40;
	__savegprlr_27(ctx, base);
	// addi r12,r1,-48
	ctx.r12.s64 = ctx.r1.s64 + -48;
	// bl 0x82a03a50
	ctx.lr = 0x82A76B48;
	__savefpr_18(ctx, base);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f1,8(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + 8);
	// bl 0x82a00128
	ctx.lr = 0x82A76B58;
	sub_82A00128(ctx, base);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// addi r30,r11,-15588
	ctx.r30.s64 = ctx.r11.s64 + -15588;
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// addi r31,r11,-18560
	ctx.r31.s64 = ctx.r11.s64 + -18560;
	// li r11,6
	ctx.r11.s64 = 6;
	// frsp f0,f0
	ctx.f0.f64 = f64(f32(ctx.f0.f64));
	// stw r11,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r11.u32);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// addi r29,r11,31652
	ctx.r29.s64 = ctx.r11.s64 + 31652;
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// addi r28,r11,28156
	ctx.r28.s64 = ctx.r11.s64 + 28156;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f28,-9632(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + -9632);
	ctx.f28.f64 = f64(temp.f32);
	// stfs f28,240(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 240, temp.u32);
	// stw r30,128(r31)
	REX_STORE_U32(ctx.r31.u32 + 128, ctx.r30.u32);
	// lfs f26,27984(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 27984);
	ctx.f26.f64 = f64(temp.f32);
	// lfs f29,-3496(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + -3496);
	ctx.f29.f64 = f64(temp.f32);
	// lfd f1,0(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// stfs f26,244(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 244, temp.u32);
	// stfs f29,248(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 248, temp.u32);
	// lfs f31,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f31.f64 = f64(temp.f32);
	// fmuls f0,f0,f31
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f31.f64));
	// stfs f0,124(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 124, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76BC0;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// lfs f27,1192(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 1192);
	ctx.f27.f64 = f64(temp.f32);
	// stw r11,272(r31)
	REX_STORE_U32(ctx.r31.u32 + 272, ctx.r11.u32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// stfs f27,368(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 368, temp.u32);
	// stw r30,256(r31)
	REX_STORE_U32(ctx.r31.u32 + 256, ctx.r30.u32);
	// addi r27,r11,4788
	ctx.r27.s64 = ctx.r11.s64 + 4788;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// frsp f13,f0
	ctx.f13.f64 = f64(f32(ctx.f0.f64));
	// lfs f30,14960(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 14960);
	ctx.f30.f64 = f64(temp.f32);
	// stfs f30,372(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 372, temp.u32);
	// stfs f29,376(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 376, temp.u32);
	// lfd f1,-8(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -8);
	// fmuls f0,f13,f31
	ctx.f0.f64 = f64(f32(ctx.f13.f64 * ctx.f31.f64));
	// stfs f0,252(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 252, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76C04;
	sub_82A00128(ctx, base);
	// li r11,6
	ctx.r11.s64 = 6;
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// stw r11,400(r31)
	REX_STORE_U32(ctx.r31.u32 + 400, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f25,-10748(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10748);
	ctx.f25.f64 = f64(temp.f32);
	// lis r11,-32049
	ctx.r11.s64 = -2100363264;
	// frsp f12,f0
	ctx.f12.f64 = f64(f32(ctx.f0.f64));
	// stfs f25,496(r31)
	temp.f32 = f32(ctx.f25.f64);
	REX_STORE_U32(ctx.r31.u32 + 496, temp.u32);
	// stw r30,384(r31)
	REX_STORE_U32(ctx.r31.u32 + 384, ctx.r30.u32);
	// stfs f30,500(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 500, temp.u32);
	// lfs f13,-29544(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -29544);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,504(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 504, temp.u32);
	// lfd f1,-16(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -16);
	// fmuls f0,f12,f31
	ctx.f0.f64 = f64(f32(ctx.f12.f64 * ctx.f31.f64));
	// stfs f0,380(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 380, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76C48;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// lfs f24,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f24.f64 = f64(temp.f32);
	// stw r11,528(r31)
	REX_STORE_U32(ctx.r31.u32 + 528, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f27,624(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 624, temp.u32);
	// stw r30,512(r31)
	REX_STORE_U32(ctx.r31.u32 + 512, ctx.r30.u32);
	// stfs f26,628(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 628, temp.u32);
	// stfs f24,632(r31)
	temp.f32 = f32(ctx.f24.f64);
	REX_STORE_U32(ctx.r31.u32 + 632, temp.u32);
	// frsp f11,f0
	ctx.f11.f64 = f64(f32(ctx.f0.f64));
	// lfd f1,-24(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -24);
	// fmuls f0,f11,f31
	ctx.f0.f64 = f64(f32(ctx.f11.f64 * ctx.f31.f64));
	// stfs f0,508(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 508, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76C80;
	sub_82A00128(ctx, base);
	// li r11,6
	ctx.r11.s64 = 6;
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// stw r11,656(r31)
	REX_STORE_U32(ctx.r31.u32 + 656, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// frsp f10,f0
	ctx.f10.f64 = f64(f32(ctx.f0.f64));
	// lfs f23,-11704(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11704);
	ctx.f23.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f23,752(r31)
	temp.f32 = f32(ctx.f23.f64);
	REX_STORE_U32(ctx.r31.u32 + 752, temp.u32);
	// lfs f22,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f22.f64 = f64(temp.f32);
	// stw r30,640(r31)
	REX_STORE_U32(ctx.r31.u32 + 640, ctx.r30.u32);
	// stfs f22,756(r31)
	temp.f32 = f32(ctx.f22.f64);
	REX_STORE_U32(ctx.r31.u32 + 756, temp.u32);
	// stfs f23,760(r31)
	temp.f32 = f32(ctx.f23.f64);
	REX_STORE_U32(ctx.r31.u32 + 760, temp.u32);
	// lfd f1,-32(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -32);
	// fmuls f0,f10,f31
	ctx.f0.f64 = f64(f32(ctx.f10.f64 * ctx.f31.f64));
	// stfs f0,636(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 636, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76CC0;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,784(r31)
	REX_STORE_U32(ctx.r31.u32 + 784, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f28,880(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 880, temp.u32);
	// stw r30,768(r31)
	REX_STORE_U32(ctx.r31.u32 + 768, ctx.r30.u32);
	// stfs f30,884(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 884, temp.u32);
	// frsp f9,f0
	ctx.f9.f64 = f64(f32(ctx.f0.f64));
	// lfs f21,-7052(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -7052);
	ctx.f21.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f21,888(r31)
	temp.f32 = f32(ctx.f21.f64);
	REX_STORE_U32(ctx.r31.u32 + 888, temp.u32);
	// lfd f1,-40(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -40);
	// fmuls f0,f9,f31
	ctx.f0.f64 = f64(f32(ctx.f9.f64 * ctx.f31.f64));
	// stfs f0,764(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 764, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76CFC;
	sub_82A00128(ctx, base);
	// li r11,6
	ctx.r11.s64 = 6;
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// stw r11,912(r31)
	REX_STORE_U32(ctx.r31.u32 + 912, ctx.r11.u32);
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lfs f28,10380(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10380);
	ctx.f28.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// frsp f8,f0
	ctx.f8.f64 = f64(f32(ctx.f0.f64));
	// stfs f28,1008(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 1008, temp.u32);
	// stw r30,896(r31)
	REX_STORE_U32(ctx.r31.u32 + 896, ctx.r30.u32);
	// stfs f30,1012(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 1012, temp.u32);
	// lfs f20,-14564(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14564);
	ctx.f20.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f20,1016(r31)
	temp.f32 = f32(ctx.f20.f64);
	REX_STORE_U32(ctx.r31.u32 + 1016, temp.u32);
	// lfd f1,-48(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -48);
	// fmuls f0,f8,f31
	ctx.f0.f64 = f64(f32(ctx.f8.f64 * ctx.f31.f64));
	// stfs f0,892(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 892, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76D40;
	sub_82A00128(ctx, base);
	// frsp f7,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f7.f64 = f64(f32(ctx.f1.f64));
	// li r11,6
	ctx.r11.s64 = 6;
	// fmuls f0,f7,f31
	ctx.f0.f64 = f64(f32(ctx.f7.f64 * ctx.f31.f64));
	// stfs f0,1020(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 1020, temp.u32);
	// stw r11,1040(r31)
	REX_STORE_U32(ctx.r31.u32 + 1040, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-10924(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10924);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,1136(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 1136, temp.u32);
	// stw r30,1024(r31)
	REX_STORE_U32(ctx.r31.u32 + 1024, ctx.r30.u32);
	// stfs f30,1140(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 1140, temp.u32);
	// stfs f24,1144(r31)
	temp.f32 = f32(ctx.f24.f64);
	REX_STORE_U32(ctx.r31.u32 + 1144, temp.u32);
	// lfd f1,-56(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -56);
	// bl 0x82a00128
	ctx.lr = 0x82A76D78;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,1168(r31)
	REX_STORE_U32(ctx.r31.u32 + 1168, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f20,1264(r31)
	temp.f32 = f32(ctx.f20.f64);
	REX_STORE_U32(ctx.r31.u32 + 1264, temp.u32);
	// stw r30,1152(r31)
	REX_STORE_U32(ctx.r31.u32 + 1152, ctx.r30.u32);
	// stfs f30,1268(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 1268, temp.u32);
	// frsp f6,f0
	ctx.f6.f64 = f64(f32(ctx.f0.f64));
	// lfs f27,-14768(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14768);
	ctx.f27.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f27,1272(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 1272, temp.u32);
	// lfd f1,-64(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -64);
	// fmuls f0,f6,f31
	ctx.f0.f64 = f64(f32(ctx.f6.f64 * ctx.f31.f64));
	// stfs f0,1148(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 1148, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76DB4;
	sub_82A00128(ctx, base);
	// li r11,6
	ctx.r11.s64 = 6;
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// stw r11,1296(r31)
	REX_STORE_U32(ctx.r31.u32 + 1296, ctx.r11.u32);
	// stfs f29,1392(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 1392, temp.u32);
	// stw r30,1280(r31)
	REX_STORE_U32(ctx.r31.u32 + 1280, ctx.r30.u32);
	// stfs f26,1396(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 1396, temp.u32);
	// stfs f25,1400(r31)
	temp.f32 = f32(ctx.f25.f64);
	REX_STORE_U32(ctx.r31.u32 + 1400, temp.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// frsp f5,f0
	ctx.f5.f64 = f64(f32(ctx.f0.f64));
	// lfd f1,-72(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -72);
	// fmuls f0,f5,f31
	ctx.f0.f64 = f64(f32(ctx.f5.f64 * ctx.f31.f64));
	// stfs f0,1276(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 1276, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76DE8;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,1424(r31)
	REX_STORE_U32(ctx.r31.u32 + 1424, ctx.r11.u32);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// addi r29,r11,-9036
	ctx.r29.s64 = ctx.r11.s64 + -9036;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// frsp f4,f0
	ctx.f4.f64 = f64(f32(ctx.f0.f64));
	// lfs f19,3368(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 3368);
	ctx.f19.f64 = f64(temp.f32);
	// stfs f19,1520(r31)
	temp.f32 = f32(ctx.f19.f64);
	REX_STORE_U32(ctx.r31.u32 + 1520, temp.u32);
	// stw r30,1408(r31)
	REX_STORE_U32(ctx.r31.u32 + 1408, ctx.r30.u32);
	// stfs f30,1524(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 1524, temp.u32);
	// stfs f28,1528(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 1528, temp.u32);
	// lfd f1,-80(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -80);
	// fmuls f0,f4,f31
	ctx.f0.f64 = f64(f32(ctx.f4.f64 * ctx.f31.f64));
	// stfs f0,1404(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 1404, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76E28;
	sub_82A00128(ctx, base);
	// li r11,6
	ctx.r11.s64 = 6;
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// stw r11,1552(r31)
	REX_STORE_U32(ctx.r31.u32 + 1552, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-14788(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14788);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// frsp f3,f0
	ctx.f3.f64 = f64(f32(ctx.f0.f64));
	// stfs f13,1648(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 1648, temp.u32);
	// stw r30,1536(r31)
	REX_STORE_U32(ctx.r31.u32 + 1536, ctx.r30.u32);
	// stfs f30,1652(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 1652, temp.u32);
	// lfs f13,10324(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10324);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,1656(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 1656, temp.u32);
	// lfd f1,-88(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -88);
	// fmuls f0,f3,f31
	ctx.f0.f64 = f64(f32(ctx.f3.f64 * ctx.f31.f64));
	// stfs f0,1532(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 1532, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76E6C;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,1680(r31)
	REX_STORE_U32(ctx.r31.u32 + 1680, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f21,1776(r31)
	temp.f32 = f32(ctx.f21.f64);
	REX_STORE_U32(ctx.r31.u32 + 1776, temp.u32);
	// stw r30,1664(r31)
	REX_STORE_U32(ctx.r31.u32 + 1664, ctx.r30.u32);
	// stfs f30,1780(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 1780, temp.u32);
	// stfs f29,1784(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 1784, temp.u32);
	// frsp f2,f0
	ctx.f2.f64 = f64(f32(ctx.f0.f64));
	// lfd f1,-96(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -96);
	// fmuls f0,f2,f31
	ctx.f0.f64 = f64(f32(ctx.f2.f64 * ctx.f31.f64));
	// stfs f0,1660(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 1660, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76EA0;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,1808(r31)
	REX_STORE_U32(ctx.r31.u32 + 1808, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f28,1904(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 1904, temp.u32);
	// stw r30,1792(r31)
	REX_STORE_U32(ctx.r31.u32 + 1792, ctx.r30.u32);
	// stfs f30,1908(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 1908, temp.u32);
	// stfs f28,1912(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 1912, temp.u32);
	// frsp f0,f0
	ctx.f0.f64 = f64(f32(ctx.f0.f64));
	// lfd f1,-104(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -104);
	// fmuls f0,f0,f31
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f31.f64));
	// stfs f0,1788(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 1788, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76ED4;
	sub_82A00128(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,1936(r31)
	REX_STORE_U32(ctx.r31.u32 + 1936, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r30,1920(r31)
	REX_STORE_U32(ctx.r31.u32 + 1920, ctx.r30.u32);
	// fmuls f0,f13,f31
	ctx.f0.f64 = f64(f32(ctx.f13.f64 * ctx.f31.f64));
	// stfs f0,1916(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 1916, temp.u32);
	// stfs f29,2032(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 2032, temp.u32);
	// stfs f26,2036(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 2036, temp.u32);
	// lfd f1,-112(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -112);
	// stfs f24,2040(r31)
	temp.f32 = f32(ctx.f24.f64);
	REX_STORE_U32(ctx.r31.u32 + 2040, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76F04;
	sub_82A00128(ctx, base);
	// li r11,6
	ctx.r11.s64 = 6;
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// stw r11,2064(r31)
	REX_STORE_U32(ctx.r31.u32 + 2064, ctx.r11.u32);
	// stfs f27,2160(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 2160, temp.u32);
	// stw r30,2048(r31)
	REX_STORE_U32(ctx.r31.u32 + 2048, ctx.r30.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// frsp f12,f0
	ctx.f12.f64 = f64(f32(ctx.f0.f64));
	// stfs f30,2164(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 2164, temp.u32);
	// lfs f26,-14740(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14740);
	ctx.f26.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f26,2168(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 2168, temp.u32);
	// fmuls f0,f12,f31
	ctx.f0.f64 = f64(f32(ctx.f12.f64 * ctx.f31.f64));
	// lfd f1,-120(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -120);
	// stfs f0,2044(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2044, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76F40;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// lfs f18,-2624(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + -2624);
	ctx.f18.f64 = f64(temp.f32);
	// stw r11,2192(r31)
	REX_STORE_U32(ctx.r31.u32 + 2192, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f29,2288(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 2288, temp.u32);
	// stw r30,2176(r31)
	REX_STORE_U32(ctx.r31.u32 + 2176, ctx.r30.u32);
	// stfs f22,2292(r31)
	temp.f32 = f32(ctx.f22.f64);
	REX_STORE_U32(ctx.r31.u32 + 2292, temp.u32);
	// stfs f18,2296(r31)
	temp.f32 = f32(ctx.f18.f64);
	REX_STORE_U32(ctx.r31.u32 + 2296, temp.u32);
	// frsp f11,f0
	ctx.f11.f64 = f64(f32(ctx.f0.f64));
	// lfd f1,-128(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -128);
	// fmuls f0,f11,f31
	ctx.f0.f64 = f64(f32(ctx.f11.f64 * ctx.f31.f64));
	// stfs f0,2172(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2172, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76F78;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,2320(r31)
	REX_STORE_U32(ctx.r31.u32 + 2320, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f20,2416(r31)
	temp.f32 = f32(ctx.f20.f64);
	REX_STORE_U32(ctx.r31.u32 + 2416, temp.u32);
	// stw r30,2304(r31)
	REX_STORE_U32(ctx.r31.u32 + 2304, ctx.r30.u32);
	// stfs f28,2420(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 2420, temp.u32);
	// lfs f28,0(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 0);
	ctx.f28.f64 = f64(temp.f32);
	// frsp f10,f0
	ctx.f10.f64 = f64(f32(ctx.f0.f64));
	// stfs f28,2424(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 2424, temp.u32);
	// lfd f1,-136(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -136);
	// fmuls f0,f10,f31
	ctx.f0.f64 = f64(f32(ctx.f10.f64 * ctx.f31.f64));
	// stfs f0,2300(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2300, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76FB0;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,2448(r31)
	REX_STORE_U32(ctx.r31.u32 + 2448, ctx.r11.u32);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// stfs f29,2544(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 2544, temp.u32);
	// stw r30,2432(r31)
	REX_STORE_U32(ctx.r31.u32 + 2432, ctx.r30.u32);
	// stfs f30,2548(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 2548, temp.u32);
	// frsp f9,f0
	ctx.f9.f64 = f64(f32(ctx.f0.f64));
	// lfs f24,-3428(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3428);
	ctx.f24.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f24,2552(r31)
	temp.f32 = f32(ctx.f24.f64);
	REX_STORE_U32(ctx.r31.u32 + 2552, temp.u32);
	// lfd f1,-144(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -144);
	// fmuls f0,f9,f31
	ctx.f0.f64 = f64(f32(ctx.f9.f64 * ctx.f31.f64));
	// stfs f0,2428(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2428, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A76FEC;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,2576(r31)
	REX_STORE_U32(ctx.r31.u32 + 2576, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f28,2672(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 2672, temp.u32);
	// stw r30,2560(r31)
	REX_STORE_U32(ctx.r31.u32 + 2560, ctx.r30.u32);
	// stfs f29,2676(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 2676, temp.u32);
	// stfs f26,2680(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 2680, temp.u32);
	// frsp f8,f0
	ctx.f8.f64 = f64(f32(ctx.f0.f64));
	// lfd f1,-152(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -152);
	// fmuls f0,f8,f31
	ctx.f0.f64 = f64(f32(ctx.f8.f64 * ctx.f31.f64));
	// stfs f0,2556(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2556, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A77020;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,2704(r31)
	REX_STORE_U32(ctx.r31.u32 + 2704, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f26,2800(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 2800, temp.u32);
	// stw r30,2688(r31)
	REX_STORE_U32(ctx.r31.u32 + 2688, ctx.r30.u32);
	// stfs f30,2804(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 2804, temp.u32);
	// stfs f29,2808(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 2808, temp.u32);
	// frsp f7,f0
	ctx.f7.f64 = f64(f32(ctx.f0.f64));
	// lfd f1,-160(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -160);
	// fmuls f0,f7,f31
	ctx.f0.f64 = f64(f32(ctx.f7.f64 * ctx.f31.f64));
	// stfs f0,2684(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2684, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A77054;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// frsp f6,f0
	ctx.f6.f64 = f64(f32(ctx.f0.f64));
	// stw r11,2832(r31)
	REX_STORE_U32(ctx.r31.u32 + 2832, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f26,2928(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 2928, temp.u32);
	// stw r30,2816(r31)
	REX_STORE_U32(ctx.r31.u32 + 2816, ctx.r30.u32);
	// stfs f27,2932(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 2932, temp.u32);
	// stfs f18,2936(r31)
	temp.f32 = f32(ctx.f18.f64);
	REX_STORE_U32(ctx.r31.u32 + 2936, temp.u32);
	// lfd f1,-168(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -168);
	// fmuls f0,f6,f31
	ctx.f0.f64 = f64(f32(ctx.f6.f64 * ctx.f31.f64));
	// stfs f0,2812(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2812, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A77088;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stfs f29,3056(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 3056, temp.u32);
	// stw r11,2960(r31)
	REX_STORE_U32(ctx.r31.u32 + 2960, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f30,3060(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 3060, temp.u32);
	// stw r30,2944(r31)
	REX_STORE_U32(ctx.r31.u32 + 2944, ctx.r30.u32);
	// stfs f25,3064(r31)
	temp.f32 = f32(ctx.f25.f64);
	REX_STORE_U32(ctx.r31.u32 + 3064, temp.u32);
	// frsp f5,f0
	ctx.f5.f64 = f64(f32(ctx.f0.f64));
	// lfd f1,-176(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -176);
	// fmuls f0,f5,f31
	ctx.f0.f64 = f64(f32(ctx.f5.f64 * ctx.f31.f64));
	// stfs f0,2940(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2940, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A770BC;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,3088(r31)
	REX_STORE_U32(ctx.r31.u32 + 3088, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// frsp f4,f0
	ctx.f4.f64 = f64(f32(ctx.f0.f64));
	// lfs f13,-10044(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10044);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,3184(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 3184, temp.u32);
	// stw r30,3072(r31)
	REX_STORE_U32(ctx.r31.u32 + 3072, ctx.r30.u32);
	// stfs f30,3188(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 3188, temp.u32);
	// stfs f24,3192(r31)
	temp.f32 = f32(ctx.f24.f64);
	REX_STORE_U32(ctx.r31.u32 + 3192, temp.u32);
	// lfd f1,-184(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -184);
	// fmuls f0,f4,f31
	ctx.f0.f64 = f64(f32(ctx.f4.f64 * ctx.f31.f64));
	// stfs f0,3068(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 3068, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A770F8;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,3216(r31)
	REX_STORE_U32(ctx.r31.u32 + 3216, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// frsp f3,f0
	ctx.f3.f64 = f64(f32(ctx.f0.f64));
	// lfs f13,-8956(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8956);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,3312(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 3312, temp.u32);
	// stw r30,3200(r31)
	REX_STORE_U32(ctx.r31.u32 + 3200, ctx.r30.u32);
	// stfs f27,3316(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 3316, temp.u32);
	// stfs f23,3320(r31)
	temp.f32 = f32(ctx.f23.f64);
	REX_STORE_U32(ctx.r31.u32 + 3320, temp.u32);
	// lfd f1,-192(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -192);
	// fmuls f0,f3,f31
	ctx.f0.f64 = f64(f32(ctx.f3.f64 * ctx.f31.f64));
	// stfs f0,3196(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 3196, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A77134;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,3344(r31)
	REX_STORE_U32(ctx.r31.u32 + 3344, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f21,3440(r31)
	temp.f32 = f32(ctx.f21.f64);
	REX_STORE_U32(ctx.r31.u32 + 3440, temp.u32);
	// stw r30,3328(r31)
	REX_STORE_U32(ctx.r31.u32 + 3328, ctx.r30.u32);
	// stfs f30,3444(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 3444, temp.u32);
	// stfs f27,3448(r31)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r31.u32 + 3448, temp.u32);
	// frsp f2,f0
	ctx.f2.f64 = f64(f32(ctx.f0.f64));
	// lfd f1,-200(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -200);
	// fmuls f0,f2,f31
	ctx.f0.f64 = f64(f32(ctx.f2.f64 * ctx.f31.f64));
	// stfs f0,3324(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 3324, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A77168;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,3472(r31)
	REX_STORE_U32(ctx.r31.u32 + 3472, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f28,3568(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 3568, temp.u32);
	// stw r30,3456(r31)
	REX_STORE_U32(ctx.r31.u32 + 3456, ctx.r30.u32);
	// stfs f22,3572(r31)
	temp.f32 = f32(ctx.f22.f64);
	REX_STORE_U32(ctx.r31.u32 + 3572, temp.u32);
	// stfs f24,3576(r31)
	temp.f32 = f32(ctx.f24.f64);
	REX_STORE_U32(ctx.r31.u32 + 3576, temp.u32);
	// frsp f0,f0
	ctx.f0.f64 = f64(f32(ctx.f0.f64));
	// lfd f1,-208(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -208);
	// fmuls f0,f0,f31
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f31.f64));
	// stfs f0,3452(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 3452, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A7719C;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// lfs f13,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// stw r11,3600(r31)
	REX_STORE_U32(ctx.r31.u32 + 3600, ctx.r11.u32);
	// stfs f13,3696(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 3696, temp.u32);
	// frsp f13,f0
	ctx.f13.f64 = f64(f32(ctx.f0.f64));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r30,3584(r31)
	REX_STORE_U32(ctx.r31.u32 + 3584, ctx.r30.u32);
	// stfs f30,3700(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 3700, temp.u32);
	// stfs f29,3704(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 3704, temp.u32);
	// lfd f1,-216(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -216);
	// fmuls f0,f13,f31
	ctx.f0.f64 = f64(f32(ctx.f13.f64 * ctx.f31.f64));
	// stfs f0,3580(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 3580, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A771D4;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// li r11,6
	ctx.r11.s64 = 6;
	// stw r11,3728(r31)
	REX_STORE_U32(ctx.r31.u32 + 3728, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f19,3824(r31)
	temp.f32 = f32(ctx.f19.f64);
	REX_STORE_U32(ctx.r31.u32 + 3824, temp.u32);
	// stw r30,3712(r31)
	REX_STORE_U32(ctx.r31.u32 + 3712, ctx.r30.u32);
	// stfs f30,3828(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 3828, temp.u32);
	// stfs f29,3832(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 3832, temp.u32);
	// frsp f12,f0
	ctx.f12.f64 = f64(f32(ctx.f0.f64));
	// lfd f1,-224(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -224);
	// fmuls f0,f12,f31
	ctx.f0.f64 = f64(f32(ctx.f12.f64 * ctx.f31.f64));
	// stfs f0,3708(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 3708, temp.u32);
	// bl 0x82a00128
	ctx.lr = 0x82A77208;
	sub_82A00128(ctx, base);
	// frsp f11,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f11.f64 = f64(f32(ctx.f1.f64));
	// li r11,6
	ctx.r11.s64 = 6;
	// fmuls f0,f11,f31
	ctx.f0.f64 = f64(f32(ctx.f11.f64 * ctx.f31.f64));
	// stfs f0,3836(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 3836, temp.u32);
	// stfs f28,3952(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 3952, temp.u32);
	// stw r11,3856(r31)
	REX_STORE_U32(ctx.r31.u32 + 3856, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f30,3956(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 3956, temp.u32);
	// stw r30,3840(r31)
	REX_STORE_U32(ctx.r31.u32 + 3840, ctx.r30.u32);
	// stfs f29,3960(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 3960, temp.u32);
	// lfd f1,-232(r11)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -232);
	// bl 0x82a00128
	ctx.lr = 0x82A77238;
	sub_82A00128(ctx, base);
	// frsp f10,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f10.f64 = f64(f32(ctx.f1.f64));
	// fmuls f0,f10,f31
	ctx.f0.f64 = f64(f32(ctx.f10.f64 * ctx.f31.f64));
	// stfs f0,3964(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 3964, temp.u32);
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// addi r12,r1,-48
	ctx.r12.s64 = ctx.r1.s64 + -48;
	// bl 0x82a03a9c
	ctx.lr = 0x82A77250;
	__restfpr_18(ctx, base);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82ADFDB8) {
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
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + -5680);
	// bl 0x829ff4f0
	ctx.lr = 0x82ADFDD0;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31918
	ctx.r11.s64 = -2091778048;
	// addi r11,r11,-12348
	ctx.r11.s64 = ctx.r11.s64 + -12348;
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

DEFINE_REX_FUNC(sub_82AE1450) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-19032
	ctx.r3.s64 = ctx.r11.s64 + -19032;
	// b 0x829ffb20
	REX_MUSTTAIL return sub_829FFB20(ctx, base);
}

DEFINE_REX_FUNC(sub_82AE1578) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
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
	// lis r11,-31918
	ctx.r11.s64 = -2091778048;
	// addi r10,r11,-8848
	ctx.r10.s64 = ctx.r11.s64 + -8848;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r10,r10,48
	ctx.r10.s64 = ctx.r10.s64 + 48;
	// lfs f0,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// li r11,10
	ctx.r11.s64 = 10;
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
loc_82AE15AC:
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
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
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
	// bge cr6,0x82ae15ac
	if (!cr6.lt) goto loc_82AE15AC;
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-19008
	ctx.r3.s64 = ctx.r11.s64 + -19008;
	// bl 0x829ffb20
	ctx.lr = 0x82AE15F8;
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

DEFINE_REX_FUNC(sub_82AE8228) {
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
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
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
	// lfs f13,17164(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 17164);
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
	// lfs f0,17468(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 17468);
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
	// lfs f0,17476(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 17476);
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
	// lfs f0,17464(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 17464);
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
	// lis r11,-31917
	ctx.r11.s64 = -2091712512;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,-14784
	ctx.r11.s64 = ctx.r11.s64 + -14784;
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
	// li r9,263
	ctx.r9.s64 = 263;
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

DEFINE_REX_FUNC(sub_82AF1858) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82AF1860;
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
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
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
	// lfs f13,-14348(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14348);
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
	// lfs f12,18764(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 18764);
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
	// lfs f10,18812(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 18812);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f10,-60(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,18788(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 18788);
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
	// lis r11,-31917
	ctx.r11.s64 = -2091712512;
	// stfs f13,-60(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// addi r5,r1,-56
	ctx.r5.s64 = ctx.r1.s64 + -56;
	// addi r11,r11,6928
	ctx.r11.s64 = ctx.r11.s64 + 6928;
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
	// lfs f9,18756(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 18756);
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
	// lfs f10,18780(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 18780);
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
	// lfs f13,18740(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 18740);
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
	// lfs f13,18808(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 18808);
	ctx.f13.f64 = f64(temp.f32);
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// stfs f13,-60(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f13,18752(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 18752);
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

DEFINE_REX_FUNC(sub_82B1E6F0) {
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
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// lfs f0,7696(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 7696);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31917
	ctx.r11.s64 = -2091712512;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// addi r11,r11,12480
	ctx.r11.s64 = ctx.r11.s64 + 12480;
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

DEFINE_REX_FUNC(sub_82B20D10) {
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
	// lfs f0,1116(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1116);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// addi r11,r11,-25024
	ctx.r11.s64 = ctx.r11.s64 + -25024;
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
	// li r12,112
	ctx.r12.s64 = 112;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B22618) {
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
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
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
	// lfs f13,-14768(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14768);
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
	// vrlimi128 v12,v5,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// lfs f13,20736(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20736);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v4,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-36
	ctx.r4.s64 = ctx.r1.s64 + -36;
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
	// stfs f0,-48(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// lfs f13,20732(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20732);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f13,-44(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -44, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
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
	// lfs f13,20728(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20728);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-36(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// lfs f13,20724(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20724);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-40(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// lfs f13,20720(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20720);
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
	// vrlimi128 v8,v1,4,3
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v1.f32), 57), 4));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r11,r11,-18592
	ctx.r11.s64 = ctx.r11.s64 + -18592;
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

DEFINE_REX_FUNC(sub_82B28FB8) {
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
	// lfs f13,21892(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21892);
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
	// lfs f0,21880(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21880);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,21888(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 21888);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r11,-17000
	ctx.r3.s64 = ctx.r11.s64 + -17000;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// lfs f0,21884(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 21884);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,-8480
	ctx.r11.s64 = ctx.r11.s64 + -8480;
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
	// addi r9,r9,9884
	ctx.r9.s64 = ctx.r9.s64 + 9884;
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
	ctx.lr = 0x82B290AC;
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

DEFINE_REX_FUNC(sub_82B2DD38) {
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
	// li r4,7
	ctx.r4.s64 = 7;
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
	// addi r5,r11,-12240
	ctx.r5.s64 = ctx.r11.s64 + -12240;
	// lis r11,-31916
	ctx.r11.s64 = -2091646976;
	// addi r3,r11,-2928
	ctx.r3.s64 = ctx.r11.s64 + -2928;
	// bl 0x825d21f8
	ctx.lr = 0x82B2DD80;
	sub_825D21F8(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-15008
	ctx.r3.s64 = ctx.r11.s64 + -15008;
	// bl 0x829ffb20
	ctx.lr = 0x82B2DD8C;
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

DEFINE_REX_FUNC(sub_82B2EFE8) {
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
	// li r4,69
	ctx.r4.s64 = 69;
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
	// addi r7,r11,7448
	ctx.r7.s64 = ctx.r11.s64 + 7448;
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r5,r11,-8560
	ctx.r5.s64 = ctx.r11.s64 + -8560;
	// lis r11,-31916
	ctx.r11.s64 = -2091646976;
	// addi r3,r11,-28096
	ctx.r3.s64 = ctx.r11.s64 + -28096;
	// bl 0x825d21f8
	ctx.lr = 0x82B2F030;
	sub_825D21F8(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-13904
	ctx.r3.s64 = ctx.r11.s64 + -13904;
	// bl 0x829ffb20
	ctx.lr = 0x82B2F03C;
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

DEFINE_REX_FUNC(sub_82B31358) {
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
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// li r4,103
	ctx.r4.s64 = 103;
	// addi r9,r11,-13232
	ctx.r9.s64 = ctx.r11.s64 + -13232;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// lfs f1,-23180(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -23180);
	ctx.f1.f64 = f64(temp.f32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r8,r11,-13904
	ctx.r8.s64 = ctx.r11.s64 + -13904;
	// lis r11,-31916
	ctx.r11.s64 = -2091646976;
	// addi r30,r11,4464
	ctx.r30.s64 = ctx.r11.s64 + 4464;
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r31,r11,-2640
	ctx.r31.s64 = ctx.r11.s64 + -2640;
	// lwz r7,52(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
	// lwz r6,48(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// lwz r5,44(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// bl 0x825d21f8
	ctx.lr = 0x82B313AC;
	sub_825D21F8(ctx, base);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32074
	ctx.r10.s64 = -2102001664;
	// addi r11,r11,2992
	ctx.r11.s64 = ctx.r11.s64 + 2992;
	// addi r3,r10,-12128
	ctx.r3.s64 = ctx.r10.s64 + -12128;
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// stw r31,448(r30)
	REX_STORE_U32(ctx.r30.u32 + 448, ctx.r31.u32);
	// bl 0x829ffb20
	ctx.lr = 0x82B313C8;
	sub_829FFB20(ctx, base);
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

DEFINE_REX_FUNC(sub_82B36B50) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82B36B58;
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
	// addi r11,r11,9584
	ctx.r11.s64 = ctx.r11.s64 + 9584;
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

DEFINE_REX_FUNC(sub_82B3E2F8) {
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
	// addi r10,r11,-32512
	ctx.r10.s64 = ctx.r11.s64 + -32512;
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
	// addi r11,r11,-20976
	ctx.r11.s64 = ctx.r11.s64 + -20976;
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

DEFINE_REX_FUNC(sub_82B43390) {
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
	// addi r3,r1,-20
	ctx.r3.s64 = ctx.r1.s64 + -20;
	// lfs f0,23480(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23480);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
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
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lfs f0,23768(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23768);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r10,r11,4752
	ctx.r10.s64 = ctx.r11.s64 + 4752;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,23764(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23764);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lfs f0,23760(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23760);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,12944
	ctx.r11.s64 = ctx.r11.s64 + 12944;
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

DEFINE_REX_FUNC(sub_82B48B30) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82B48B38;
	__savegprlr_27(ctx, base);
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
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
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
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// lfs f12,24364(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24364);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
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
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// lfs f12,24360(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24360);
	ctx.f12.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,24428(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24428);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r11,r11,-8032
	ctx.r11.s64 = ctx.r11.s64 + -8032;
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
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
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f12,24424(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24424);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,24420(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24420);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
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
	// lfs f11,24416(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24416);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,24412(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24412);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// li r12,48
	ctx.r12.s64 = 48;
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
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// lfs f11,24408(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24408);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// lfs f11,24404(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24404);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// li r12,64
	ctx.r12.s64 = 64;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lfs f11,24400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24400);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lfs f11,24396(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24396);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f11,24392(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24392);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,80
	ctx.r12.s64 = 80;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f11,24388(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24388);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f11,24384(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24384);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,96
	ctx.r12.s64 = 96;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f12,24380(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24380);
	ctx.f12.f64 = f64(temp.f32);
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,112
	ctx.r12.s64 = 112;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-72
	ctx.r4.s64 = ctx.r1.s64 + -72;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-68
	ctx.r5.s64 = ctx.r1.s64 + -68;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-76
	ctx.r3.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f13,-10852(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10852);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lfs f13,24376(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24376);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,128
	ctx.r12.s64 = 128;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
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
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f13,-13948(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13948);
	ctx.f13.f64 = f64(temp.f32);
	// addi r10,r1,-80
	ctx.r10.s64 = ctx.r1.s64 + -80;
	// li r12,144
	ctx.r12.s64 = 144;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,208
	ctx.r12.s64 = 208;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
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
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f13,24372(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24372);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,-14756(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14756);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// li r12,224
	ctx.r12.s64 = 224;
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
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f0,24368(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24368);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lfs f13,-14784(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14784);
	ctx.f13.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,240
	ctx.r12.s64 = 240;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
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
	// li r12,256
	ctx.r12.s64 = 256;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

