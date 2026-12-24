#include "dead_or_alive_4_funcs.110.h"

DEFINE_REX_FUNC(sub_82301BA0) {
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
	// sth r3,118(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 118, ctx.r3.u16);
	// addi r3,r1,118
	ctx.r3.s64 = ctx.r1.s64 + 118;
	// bl 0x82301938
	ctx.lr = 0x82301BB8;
	sub_82301938(ctx, base);
	// lhz r11,118(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 118);
	// lis r9,-32003
	ctx.r9.s64 = -2097348608;
	// extsh r7,r11
	ctx.r7.s64 = ctx.r11.s16;
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// lwz r9,-14088(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + -14088);
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r10,r6,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 1) & 0xFFFFFFFE;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lhz r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r10.u32 + 0);
	// subf r5,r7,r8
	ctx.r5.u64 = ctx.r8.u64 - ctx.r7.u64;
	// cmpwi cr6,r5,1
	cr6.Compare<i32>(ctx.r5.s32, 1, xer);
	// bne cr6,0x82301c3c
	if (!cr6.eq) goto loc_82301C3C;
	// cmplwi cr6,r8,1
	cr6.Compare<u32>(ctx.r8.u32, 1, xer);
	// bne cr6,0x82301c28
	if (!cr6.eq) goto loc_82301C28;
	// addi r4,r11,1
	ctx.r4.s64 = ctx.r11.s64 + 1;
	// lhz r3,4(r10)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r10.u32 + 4);
	// clrlwi r11,r4,28
	ctx.r11.u64 = ctx.r4.u32 & 0xF;
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r11,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r10,r11,r9
	ctx.r10.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lhz r9,4(r10)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r10.u32 + 4);
	// or r3,r9,r3
	ctx.r3.u64 = ctx.r9.u64 | ctx.r3.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_82301C28:
	// lhz r3,4(r10)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r10.u32 + 4);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_82301C3C:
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

DEFINE_REX_FUNC(sub_82309CF8) {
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
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// addi r31,r11,27488
	ctx.r31.s64 = ctx.r11.s64 + 27488;
	// lwz r11,1280(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1280);
	// cmpwi cr6,r11,8
	cr6.Compare<i32>(ctx.r11.s32, 8, xer);
	// beq cr6,0x82309d34
	if (cr6.eq) goto loc_82309D34;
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
loc_82309D34:
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8276a060
	ctx.lr = 0x82309D40;
	sub_8276A060(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x82309d50
	if (cr6.eq) goto loc_82309D50;
	// li r11,4
	ctx.r11.s64 = 4;
	// stw r11,1280(r31)
	REX_STORE_U32(ctx.r31.u32 + 1280, ctx.r11.u32);
loc_82309D50:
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

DEFINE_REX_FUNC(sub_8230D038) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8230D040;
	__savegprlr_28(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,1
	ctx.r11.s64 = 65536;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// ori r11,r11,2300
	ctx.r11.u64 = ctx.r11.u64 | 2300;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// mr r31,r5
	ctx.r31.u64 = ctx.r5.u64;
	// lbzx r10,r29,r11
	ctx.r10.u64 = REX_LOAD_U8(ctx.r29.u32 + ctx.r11.u32);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x8230d19c
	if (cr6.eq) goto loc_8230D19C;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x8230d19c
	if (cr6.eq) goto loc_8230D19C;
	// lbzx r9,r28,r11
	ctx.r9.u64 = REX_LOAD_U8(ctx.r28.u32 + ctx.r11.u32);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x8230d19c
	if (cr6.eq) goto loc_8230D19C;
	// addi r30,r29,80
	ctx.r30.s64 = ctx.r29.s64 + 80;
	// li r10,0
	ctx.r10.s64 = 0;
	// lwz r9,28000(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 28000);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x8230d0b0
	if (cr6.eq) goto loc_8230D0B0;
	// ld r8,0(r28)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r28.u32 + 0);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
loc_8230D094:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// cmpld cr6,r8,r7
	cr6.Compare<u64>(ctx.r8.u64, ctx.r7.u64, xer);
	// beq cr6,0x8230d1a4
	if (cr6.eq) goto loc_8230D1A4;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,56
	ctx.r11.s64 = ctx.r11.s64 + 56;
	// cmplw cr6,r10,r9
	cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, xer);
	// blt cr6,0x8230d094
	if (cr6.lt) goto loc_8230D094;
loc_8230D0B0:
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x8230c5c0
	ctx.lr = 0x8230D0B8;
	sub_8230C5C0(ctx, base);
	// ld r3,0(r28)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r28.u32 + 0);
	// li r5,16
	ctx.r5.s64 = 16;
	// addi r4,r28,8
	ctx.r4.s64 = ctx.r28.s64 + 8;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// bl 0x8278ef98
	ctx.lr = 0x8230D0D0;
	sub_8278EF98(ctx, base);
	// lbz r11,72(r28)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r28.u32 + 72);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stb r11,134(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 134, ctx.r11.u8);
	// bl 0x8230ca18
	ctx.lr = 0x8230D0E4;
	sub_8230CA18(ctx, base);
loc_8230D0E4:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mulli r9,r31,156
	ctx.r9.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(156));
	// addi r11,r11,15168
	ctx.r11.s64 = ctx.r11.s64 + 15168;
	// lis r10,-32058
	ctx.r10.s64 = -2100953088;
	// addi r8,r11,1
	ctx.r8.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,-24584
	ctx.r10.s64 = ctx.r10.s64 + -24584;
	// lbzx r7,r9,r8
	ctx.r7.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r8.u32);
	// lbzx r11,r7,r10
	ctx.r11.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r10.u32);
	// cmplwi cr6,r11,23
	cr6.Compare<u32>(ctx.r11.u32, 23, xer);
	// bge cr6,0x8230d19c
	if (!cr6.lt) goto loc_8230D19C;
	// rlwinm r9,r11,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lis r10,-32002
	ctx.r10.s64 = -2097283072;
	// add r6,r11,r9
	ctx.r6.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// rlwinm r8,r6,3,0,28
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// addi r10,r10,1136
	ctx.r10.s64 = ctx.r10.s64 + 1136;
	// lbz r9,23744(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 23744);
	// add r11,r8,r29
	ctx.r11.u64 = ctx.r8.u64 + ctx.r29.u64;
	// rlwinm r8,r31,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 1) & 0xFFFFFFFE;
	// cmplwi cr6,r9,6
	cr6.Compare<u32>(ctx.r9.u32, 6, xer);
	// add r5,r31,r8
	ctx.r5.u64 = ctx.r31.u64 + ctx.r8.u64;
	// rlwinm r8,r5,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
	// lwz r4,0(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r4,30124(r11)
	REX_STORE_U32(ctx.r11.u32 + 30124, ctx.r4.u32);
	// lwz r3,4(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r3,30128(r11)
	REX_STORE_U32(ctx.r11.u32 + 30128, ctx.r3.u32);
	// lwz r10,8(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// stw r10,30132(r11)
	REX_STORE_U32(ctx.r11.u32 + 30132, ctx.r10.u32);
	// beq cr6,0x8230d19c
	if (cr6.eq) goto loc_8230D19C;
	// cmplwi cr6,r9,8
	cr6.Compare<u32>(ctx.r9.u32, 8, xer);
	// beq cr6,0x8230d19c
	if (cr6.eq) goto loc_8230D19C;
	// rlwinm r8,r31,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 1) & 0xFFFFFFFE;
	// lis r11,-32002
	ctx.r11.s64 = -2097283072;
	// add r8,r31,r8
	ctx.r8.u64 = ctx.r31.u64 + ctx.r8.u64;
	// addi r11,r11,1160
	ctx.r11.s64 = ctx.r11.s64 + 1160;
	// rlwinm r8,r8,4,0,27
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r10,r29,31032
	ctx.r10.s64 = ctx.r29.s64 + 31032;
	// li r9,12
	ctx.r9.s64 = 12;
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8230D188:
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r7,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r7.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x8230d188
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8230D188;
loc_8230D19C:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_8230D1A4:
	// mulli r11,r10,56
	ctx.r11.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(56));
	// add r11,r11,r30
	ctx.r11.u64 = ctx.r11.u64 + ctx.r30.u64;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8230d0b0
	if (cr6.eq) goto loc_8230D0B0;
	// lwz r10,40(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 40);
	// cmplwi cr6,r10,1
	cr6.Compare<u32>(ctx.r10.u32, 1, xer);
	// bgt cr6,0x8230d1d8
	if (cr6.gt) goto loc_8230D1D8;
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,40(r11)
	REX_STORE_U32(ctx.r11.u32 + 40, ctx.r10.u32);
	// lhz r6,52(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 52);
	// rlwinm r5,r6,31,1,31
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 31) & 0x7FFFFFFF;
	// sth r5,52(r11)
	REX_STORE_U16(ctx.r11.u32 + 52, ctx.r5.u16);
	// b 0x8230d0e4
	goto loc_8230D0E4;
loc_8230D1D8:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stw r10,40(r11)
	REX_STORE_U32(ctx.r11.u32 + 40, ctx.r10.u32);
	// lhz r6,52(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 52);
	// rlwinm r5,r6,31,1,31
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 31) & 0x7FFFFFFF;
	// sth r5,52(r11)
	REX_STORE_U16(ctx.r11.u32 + 52, ctx.r5.u16);
	// b 0x8230d0e4
	goto loc_8230D0E4;
}

DEFINE_REX_FUNC(sub_82334B28) {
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
	// lis r9,-32003
	ctx.r9.s64 = -2097348608;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mr r10,r4
	ctx.r10.u64 = ctx.r4.u64;
	// addi r11,r11,23748
	ctx.r11.s64 = ctx.r11.s64 + 23748;
	// lbz r9,-13977(r9)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r9.u32 + -13977);
	// lbzx r11,r9,r11
	ctx.r11.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r11.u32);
	// cmpwi cr6,r11,10
	cr6.Compare<i32>(ctx.r11.s32, 10, xer);
	// beq cr6,0x82334bec
	if (cr6.eq) goto loc_82334BEC;
	// cmpwi cr6,r11,17
	cr6.Compare<i32>(ctx.r11.s32, 17, xer);
	// beq cr6,0x82334bb0
	if (cr6.eq) goto loc_82334BB0;
	// cmpwi cr6,r11,24
	cr6.Compare<i32>(ctx.r11.s32, 24, xer);
	// beq cr6,0x82334b78
	if (cr6.eq) goto loc_82334B78;
loc_82334B64:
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
loc_82334B78:
	// lis r11,-31918
	ctx.r11.s64 = -2091778048;
	// li r9,8
	ctx.r9.s64 = 8;
	// addi r11,r11,-27792
	ctx.r11.s64 = ctx.r11.s64 + -27792;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82334B88:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82334b88
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82334B88;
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
loc_82334BB0:
	// lis r9,-31932
	ctx.r9.s64 = -2092695552;
	// mulli r11,r3,912
	ctx.r11.s64 = static_cast<i64>(ctx.r3.u64 * static_cast<u64>(912));
	// addi r9,r9,-17824
	ctx.r9.s64 = ctx.r9.s64 + -17824;
	// addi r7,r9,32
	ctx.r7.s64 = ctx.r9.s64 + 32;
	// lwzx r6,r11,r7
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
	// cmpwi cr6,r6,0
	cr6.Compare<i32>(ctx.r6.s32, 0, xer);
	// beq cr6,0x82334b64
	if (cr6.eq) goto loc_82334B64;
	// mr r4,r10
	ctx.r4.u64 = ctx.r10.u64;
	// add r3,r11,r9
	ctx.r3.u64 = ctx.r11.u64 + ctx.r9.u64;
	// bl 0x825bcbd0
	ctx.lr = 0x82334BD8;
	sub_825BCBD0(ctx, base);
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
loc_82334BEC:
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// addi r11,r11,12496
	ctx.r11.s64 = ctx.r11.s64 + 12496;
	// lwz r11,32(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x82334b64
	if (cr6.eq) goto loc_82334B64;
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// li r9,8
	ctx.r9.s64 = 8;
	// addi r11,r11,-4592
	ctx.r11.s64 = ctx.r11.s64 + -4592;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82334C10:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82334c10
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82334C10;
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

DEFINE_REX_FUNC(sub_823438B8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x823438C0;
	__savegprlr_25(ctx, base);
	// stfd f30,-80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -80, ctx.f30.u64);
	// stfd f31,-72(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -72, ctx.f31.u64);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r25,r3
	ctx.r25.u64 = ctx.r3.u64;
	// lhz r11,0(r25)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r25.u32 + 0);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82343a84
	if (cr6.eq) goto loc_82343A84;
	// lis r10,3
	ctx.r10.s64 = 196608;
	// lwz r27,4(r25)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r25.u32 + 4);
	// ori r9,r10,34616
	ctx.r9.u64 = ctx.r10.u64 | 34616;
	// lwz r10,12(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 12);
	// lwzx r8,r10,r9
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// cmpwi cr6,r8,0
	cr6.Compare<i32>(ctx.r8.s32, 0, xer);
	// bne cr6,0x82343a84
	if (!cr6.eq) goto loc_82343A84;
	// lbz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
	// addis r10,r10,3
	ctx.r10.s64 = ctx.r10.s64 + 196608;
	// addi r10,r10,29104
	ctx.r10.s64 = ctx.r10.s64 + 29104;
	// cmpwi cr6,r11,128
	cr6.Compare<i32>(ctx.r11.s32, 128, xer);
	// blt cr6,0x8234391c
	if (cr6.lt) goto loc_8234391C;
	// addi r7,r11,-64
	ctx.r7.s64 = ctx.r11.s64 + -64;
	// rlwinm r11,r7,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 6) & 0xFFFFFFC0;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// b 0x82343928
	goto loc_82343928;
loc_8234391C:
	// lwz r10,5456(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 5456);
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
loc_82343928:
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// li r9,8
	ctx.r9.s64 = 8;
	// addi r26,r10,-3392
	ctx.r26.s64 = ctx.r10.s64 + -3392;
	// mr r10,r26
	ctx.r10.u64 = ctx.r26.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8234393C:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8234393c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8234393C;
	// lhz r28,0(r25)
	ctx.r28.u64 = REX_LOAD_U16(ctx.r25.u32 + 0);
	// lwz r30,28(r27)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r27.u32 + 28);
	// lwz r29,8(r25)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// cmpwi cr6,r28,0
	cr6.Compare<i32>(ctx.r28.s32, 0, xer);
	// ble cr6,0x82343a4c
	if (!cr6.gt) goto loc_82343A4C;
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r31,r29,24
	ctx.r31.s64 = ctx.r29.s64 + 24;
	// lfs f31,-11580(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lfs f30,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f30.f64 = f64(temp.f32);
loc_82343978:
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// lfs f0,8(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// mr r5,r26
	ctx.r5.u64 = ctx.r26.u64;
	// lfs f13,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lfs f12,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f13,84(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// bl 0x8279b450
	ctx.lr = 0x823439A0;
	sub_8279B450(ctx, base);
	// lfs f11,96(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,0(r29)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r29.u32 + 0, temp.u32);
	// lfs f10,100(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f10,-20(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + -20, temp.u32);
	// lfs f9,104(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	ctx.f9.f64 = f64(temp.f32);
	// stfs f9,-16(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + -16, temp.u32);
	// stfs f30,-12(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + -12, temp.u32);
	// stfs f31,-8(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + -8, temp.u32);
	// lfs f8,4(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 4);
	ctx.f8.f64 = f64(temp.f32);
	// fneg f13,f8
	ctx.f13.u64 = ctx.f8.u64 ^ 0x8000000000000000;
	// stfs f13,-4(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + -4, temp.u32);
	// lfs f0,12(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 12);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// blt cr6,0x823439f0
	if (cr6.lt) goto loc_823439F0;
	// bso cr6,0x823439f0
	if (cr6.so) goto loc_823439F0;
	// fcmpu cr6,f0,f30
	cr6.Compare(ctx.f0.f64, ctx.f30.f64);
	// bge cr6,0x823439f0
	if (!cr6.lt) goto loc_823439F0;
	// fsubs f7,f30,f0
	ctx.f7.f64 = f64(f32(ctx.f30.f64 - ctx.f0.f64));
	// fdivs f6,f13,f7
	ctx.f6.f64 = f64(f32(ctx.f13.f64 / ctx.f7.f64));
	// stfs f6,-4(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + -4, temp.u32);
loc_823439F0:
	// fmr f5,f31
	ctx.f5.f64 = ctx.f31.f64;
	// stfs f31,0(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lfs f0,20(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 20);
	ctx.f0.f64 = f64(temp.f32);
	// addi r28,r28,-1
	ctx.r28.s64 = ctx.r28.s64 + -1;
	// lfs f4,-8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -8);
	ctx.f4.f64 = f64(temp.f32);
	// addi r30,r30,16
	ctx.r30.s64 = ctx.r30.s64 + 16;
	// lfs f3,-4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -4);
	ctx.f3.f64 = f64(temp.f32);
	// fmuls f1,f4,f0
	ctx.f1.f64 = f64(f32(ctx.f4.f64 * ctx.f0.f64));
	// lfs f2,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f2.f64 = f64(temp.f32);
	// fmuls f13,f3,f0
	ctx.f13.f64 = f64(f32(ctx.f3.f64 * ctx.f0.f64));
	// fmuls f11,f2,f0
	ctx.f11.f64 = f64(f32(ctx.f2.f64 * ctx.f0.f64));
	// stfs f1,-8(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + -8, temp.u32);
	// stfs f13,-4(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + -4, temp.u32);
	// addi r29,r29,64
	ctx.r29.s64 = ctx.r29.s64 + 64;
	// stfs f11,4(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// cmpwi cr6,r28,0
	cr6.Compare<i32>(ctx.r28.s32, 0, xer);
	// fmuls f12,f5,f0
	ctx.f12.f64 = f64(f32(ctx.f5.f64 * ctx.f0.f64));
	// stfs f12,0(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// stfs f31,8(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// stfs f31,12(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 12, temp.u32);
	// stfs f31,16(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// addi r31,r31,64
	ctx.r31.s64 = ctx.r31.s64 + 64;
	// bgt cr6,0x82343978
	if (cr6.gt) goto loc_82343978;
loc_82343A4C:
	// lwz r4,32(r27)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r27.u32 + 32);
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// li r4,0
	ctx.r4.s64 = 0;
	// bne cr6,0x82343a68
	if (!cr6.eq) goto loc_82343A68;
	// bl 0x82343db8
	ctx.lr = 0x82343A64;
	sub_82343DB8(ctx, base);
	// b 0x82343a6c
	goto loc_82343A6C;
loc_82343A68:
	// bl 0x82343fb8
	ctx.lr = 0x82343A6C;
	sub_82343FB8(ctx, base);
loc_82343A6C:
	// li r6,0
	ctx.r6.s64 = 0;
	// lwz r7,16(r25)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r25.u32 + 16);
	// lwz r5,12(r25)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r25.u32 + 12);
	// lwz r4,40(r27)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r27.u32 + 40);
	// lhz r3,2(r27)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r27.u32 + 2);
	// bl 0x8233a0b8
	ctx.lr = 0x82343A84;
	sub_8233A0B8(ctx, base);
loc_82343A84:
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f30,-80(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// lfd f31,-72(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -72);
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82355920) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82355928;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x82355958
	if (cr6.eq) goto loc_82355958;
	// lis r11,-32224
	ctx.r11.s64 = -2111832064;
	// li r5,16
	ctx.r5.s64 = 16;
	// addi r3,r11,-1824
	ctx.r3.s64 = ctx.r11.s64 + -1824;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x829ff950
	ctx.lr = 0x82355950;
	sub_829FF950(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x82355964
	if (cr6.eq) goto loc_82355964;
loc_82355958:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_82355964:
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x823559dc
	if (!cr6.eq) goto loc_823559DC;
	// lwz r9,28(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// lwz r10,24(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// add r9,r9,r31
	ctx.r9.u64 = ctx.r9.u64 + ctx.r31.u64;
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// stw r9,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r9.u32);
	// ble cr6,0x823559b4
	if (!cr6.gt) goto loc_823559B4;
	// li r10,0
	ctx.r10.s64 = 0;
loc_8235598C:
	// lwz r9,28(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// add r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 + ctx.r10.u64;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// lwz r8,0(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// add r8,r8,r31
	ctx.r8.u64 = ctx.r8.u64 + ctx.r31.u64;
	// stw r8,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r8.u32);
	// lwz r9,24(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// cmpw cr6,r11,r9
	cr6.Compare<i32>(ctx.r11.s32, ctx.r9.s32, xer);
	// blt cr6,0x8235598c
	if (cr6.lt) goto loc_8235598C;
loc_823559B4:
	// lwz r7,16(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmplwi cr6,r7,2
	cr6.Compare<u32>(ctx.r7.u32, 2, xer);
	// blt cr6,0x823559d4
	if (cr6.lt) goto loc_823559D4;
	// lwz r11,32(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x823559d4
	if (cr6.eq) goto loc_823559D4;
	// add r6,r11,r31
	ctx.r6.u64 = ctx.r11.u64 + ctx.r31.u64;
	// stw r6,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r6.u32);
loc_823559D4:
	// li r5,1
	ctx.r5.s64 = 1;
	// stw r5,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r5.u32);
loc_823559DC:
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// li r30,0
	ctx.r30.s64 = 0;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// ble cr6,0x82355a20
	if (!cr6.gt) goto loc_82355A20;
loc_823559EC:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82355b68
	ctx.lr = 0x823559F8;
	sub_82355B68(ctx, base);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// bl 0x823563f0
	ctx.lr = 0x82355A04;
	sub_823563F0(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82356128
	ctx.lr = 0x82355A0C;
	sub_82356128(ctx, base);
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// add r28,r3,r28
	ctx.r28.u64 = ctx.r3.u64 + ctx.r28.u64;
	// cmpw cr6,r30,r11
	cr6.Compare<i32>(ctx.r30.s32, ctx.r11.s32, xer);
	// blt cr6,0x823559ec
	if (cr6.lt) goto loc_823559EC;
loc_82355A20:
	// lwz r4,16(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmplwi cr6,r4,2
	cr6.Compare<u32>(ctx.r4.u32, 2, xer);
	// blt cr6,0x82355a48
	if (cr6.lt) goto loc_82355A48;
	// lwz r3,32(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x82355a48
	if (cr6.eq) goto loc_82355A48;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x82355de8
	ctx.lr = 0x82355A40;
	sub_82355DE8(ctx, base);
	// lwz r3,32(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// bl 0x82355c70
	ctx.lr = 0x82355A48;
	sub_82355C70(ctx, base);
loc_82355A48:
	// lwz r3,20(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8236C398) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// beq cr6,0x8236c554
	if (cr6.eq) goto loc_8236C554;
	// lwz r11,64(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 64);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// blt cr6,0x8236c420
	if (cr6.lt) goto loc_8236C420;
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// add r11,r11,r4
	ctx.r11.u64 = ctx.r11.u64 + ctx.r4.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8236C3C0:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8236c3c0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8236C3C0;
	// addi r8,r3,48
	ctx.r8.s64 = ctx.r3.s64 + 48;
	// addi r7,r1,-16
	ctx.r7.s64 = ctx.r1.s64 + -16;
	// addi r5,r1,-32
	ctx.r5.s64 = ctx.r1.s64 + -32;
	// addi r11,r1,-48
	ctx.r11.s64 = ctx.r1.s64 + -48;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r3,160
	ctx.r6.s64 = ctx.r3.s64 + 160;
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// lvx128 v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// lvx128 v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lvx128 v8,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v13,v10,v13,v11
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v11.f32)));
	// vmaddfp v13,v12,v9,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v0,v0,v8,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x8236c430
	goto loc_8236C430;
loc_8236C420:
	// addi r9,r3,48
	ctx.r9.s64 = ctx.r3.s64 + 48;
	// addi r8,r3,160
	ctx.r8.s64 = ctx.r3.s64 + 160;
	// lvx128 v7,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v7,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8236C430:
	// lwz r11,128(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 128);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// blt cr6,0x8236c4b0
	if (cr6.lt) goto loc_8236C4B0;
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// add r11,r11,r4
	ctx.r11.u64 = ctx.r11.u64 + ctx.r4.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8236C450:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8236c450
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8236C450;
	// addi r6,r3,112
	ctx.r6.s64 = ctx.r3.s64 + 112;
	// addi r5,r1,-16
	ctx.r5.s64 = ctx.r1.s64 + -16;
	// addi r10,r1,-32
	ctx.r10.s64 = ctx.r1.s64 + -32;
	// addi r9,r1,-48
	ctx.r9.s64 = ctx.r1.s64 + -48;
	// addi r8,r1,-64
	ctx.r8.s64 = ctx.r1.s64 + -64;
	// lvx128 v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r3,192
	ctx.r11.s64 = ctx.r3.s64 + 192;
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// lvx128 v6,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v5,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// lvx128 v4,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lvx128 v3,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v13,v5,v13,v6
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v6.f32)));
	// vmaddfp v13,v12,v4,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v4.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v0,v0,v3,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v3.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x8236c4c0
	goto loc_8236C4C0;
loc_8236C4B0:
	// addi r7,r3,112
	ctx.r7.s64 = ctx.r3.s64 + 112;
	// addi r6,r3,192
	ctx.r6.s64 = ctx.r3.s64 + 192;
	// lvx128 v2,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v2,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v2.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8236C4C0:
	// lwz r11,96(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 96);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// blt cr6,0x8236c540
	if (cr6.lt) goto loc_8236C540;
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// addi r10,r1,-64
	ctx.r10.s64 = ctx.r1.s64 + -64;
	// add r11,r11,r4
	ctx.r11.u64 = ctx.r11.u64 + ctx.r4.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8236C4E0:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8236c4e0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8236C4E0;
	// addi r4,r3,80
	ctx.r4.s64 = ctx.r3.s64 + 80;
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// addi r9,r1,-32
	ctx.r9.s64 = ctx.r1.s64 + -32;
	// addi r8,r1,-48
	ctx.r8.s64 = ctx.r1.s64 + -48;
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// lvx128 v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r3,176
	ctx.r10.s64 = ctx.r3.s64 + 176;
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// lvx128 v1,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v31,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v31.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// lvx128 v30,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v30.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lvx128 v29,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v29.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v13,v31,v13,v1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v31.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v1.f32)));
	// vmaddfp v13,v12,v30,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v30.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v0,v0,v29,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v29.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
loc_8236C540:
	// addi r6,r3,80
	ctx.r6.s64 = ctx.r3.s64 + 80;
	// addi r5,r3,176
	ctx.r5.s64 = ctx.r3.s64 + 176;
	// lvx128 v28,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v28.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v28,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v28.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
loc_8236C554:
	// addi r4,r3,48
	ctx.r4.s64 = ctx.r3.s64 + 48;
	// addi r11,r3,112
	ctx.r11.s64 = ctx.r3.s64 + 112;
	// addi r10,r3,80
	ctx.r10.s64 = ctx.r3.s64 + 80;
	// addi r9,r3,160
	ctx.r9.s64 = ctx.r3.s64 + 160;
	// addi r8,r3,192
	ctx.r8.s64 = ctx.r3.s64 + 192;
	// addi r7,r3,176
	ctx.r7.s64 = ctx.r3.s64 + 176;
	// lvx128 v27,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v27.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v26,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v26.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v25,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v25.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v27,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v27.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v26,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v26.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v25,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82380A40) {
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
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r11,r11,27184
	ctx.r11.s64 = ctx.r11.s64 + 27184;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// addi r9,r11,114
	ctx.r9.s64 = ctx.r11.s64 + 114;
	// addi r10,r10,15168
	ctx.r10.s64 = ctx.r10.s64 + 15168;
	// lwz r11,28(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// li r6,255
	ctx.r6.s64 = 255;
	// addi r8,r10,1
	ctx.r8.s64 = ctx.r10.s64 + 1;
	// lhz r7,2(r11)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r11.u32 + 2);
	// lhz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// clrlwi r3,r7,24
	ctx.r3.u64 = ctx.r7.u32 & 0xFF;
	// clrlwi r5,r5,24
	ctx.r5.u64 = ctx.r5.u32 & 0xFF;
	// lbzx r3,r3,r9
	ctx.r3.u64 = REX_LOAD_U8(ctx.r3.u32 + ctx.r9.u32);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mulli r10,r11,156
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(156));
	// lbzx r4,r10,r8
	ctx.r4.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r8.u32);
	// bl 0x823ffb88
	ctx.lr = 0x82380A98;
	sub_823FFB88(ctx, base);
	// lwz r11,28(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// li r9,0
	ctx.r9.s64 = 0;
	// lhz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// rlwinm r10,r8,23,9,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 23) & 0x7FFFFE;
	// stw r9,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r9.u32);
	// add r7,r10,r11
	ctx.r7.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r7,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r7.u32);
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

DEFINE_REX_FUNC(sub_82382D00) {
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
	// lhz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 8);
	// clrlwi r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x82382d54
	if (cr6.eq) goto loc_82382D54;
	// lwz r9,28(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r4,0
	ctx.r4.s64 = 0;
	// lhz r8,2(r9)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r9.u32 + 2);
	// extsh r6,r8
	ctx.r6.s64 = ctx.r8.s16;
	// std r6,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r6.u64);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(ctx.f0.s64);
	// lfs f0,-13744(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13744);
	ctx.f0.f64 = f64(temp.f32);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// fmuls f1,f12,f0
	ctx.f1.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// bl 0x825427f0
	ctx.lr = 0x82382D54;
	sub_825427F0(ctx, base);
loc_82382D54:
	// lwz r11,28(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// li r5,0
	ctx.r5.s64 = 0;
	// lhz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// stw r5,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r5.u32);
	// rlwinm r10,r4,23,9,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 23) & 0x7FFFFE;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r3,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r3.u32);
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

DEFINE_REX_FUNC(sub_82386CC8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x82386CD0;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// lbz r10,5(r3)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + 5);
	// addi r11,r11,-4684
	ctx.r11.s64 = ctx.r11.s64 + -4684;
	// rotlwi r9,r10,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r10.u32, 2);
	// addi r8,r11,2
	ctx.r8.s64 = ctx.r11.s64 + 2;
	// lhzx r26,r9,r8
	ctx.r26.u64 = REX_LOAD_U16(ctx.r9.u32 + ctx.r8.u32);
	// cmplwi cr6,r26,70
	cr6.Compare<u32>(ctx.r26.u32, 70, xer);
	// bne cr6,0x82386d0c
	if (!cr6.eq) goto loc_82386D0C;
	// lis r10,-31996
	ctx.r10.s64 = -2096889856;
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// addi r11,r11,-2420
	ctx.r11.s64 = ctx.r11.s64 + -2420;
	// lwz r10,-19184(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + -19184);
	// rlwinm r6,r10,1,0,30
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r26,r6,r11
	ctx.r26.u64 = REX_LOAD_U16(ctx.r6.u32 + ctx.r11.u32);
loc_82386D0C:
	// lis r31,-31974
	ctx.r31.s64 = -2095448064;
	// li r6,2
	ctx.r6.s64 = 2;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r11,31432(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// lwz r3,96(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// bl 0x8277b888
	ctx.lr = 0x82386D28;
	sub_8277B888(ctx, base);
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r3,31432(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// bl 0x82771050
	ctx.lr = 0x82386D34;
	sub_82771050(ctx, base);
	// li r6,2
	ctx.r6.s64 = 2;
	// li r5,1
	ctx.r5.s64 = 1;
	// lwz r3,31432(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x827771d0
	ctx.lr = 0x82386D48;
	sub_827771D0(ctx, base);
	// bl 0x823850d0
	ctx.lr = 0x82386D4C;
	sub_823850D0(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x82386dc0
	if (!cr6.eq) goto loc_82386DC0;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lis r29,-31984
	ctx.r29.s64 = -2096103424;
	// addi r31,r11,3880
	ctx.r31.s64 = ctx.r11.s64 + 3880;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r30,-31984
	ctx.r30.s64 = -2096103424;
	// addi r27,r11,23888
	ctx.r27.s64 = ctx.r11.s64 + 23888;
	// li r28,1
	ctx.r28.s64 = 1;
loc_82386D70:
	// bl 0x82385120
	ctx.lr = 0x82386D74;
	sub_82385120(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x82386d90
	if (!cr6.eq) goto loc_82386D90;
	// li r6,0
	ctx.r6.s64 = 0;
	// lwz r4,292(r27)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r27.u32 + 292);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r3,6
	ctx.r3.s64 = 6;
	// bl 0x82401fe0
	ctx.lr = 0x82386D90;
	sub_82401FE0(ctx, base);
loc_82386D90:
	// lwz r11,4556(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4556);
	// lwz r3,4552(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 4552);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r28,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r28.u32);
	// rlwinm r4,r5,0,30,28
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0xFFFFFFFFFFFFFFFB;
	// stw r4,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r4.u32);
	// bl 0x827925e8
	ctx.lr = 0x82386DB4;
	sub_827925E8(ctx, base);
	// bl 0x823850d0
	ctx.lr = 0x82386DB8;
	sub_823850D0(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x82386d70
	if (cr6.eq) goto loc_82386D70;
loc_82386DC0:
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x8237dd68
	ctx.lr = 0x82386DCC;
	sub_8237DD68(ctx, base);
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x82383ef8
	ctx.lr = 0x82386DD4;
	sub_82383EF8(ctx, base);
	// lis r11,-31996
	ctx.r11.s64 = -2096889856;
	// stw r3,-19144(r11)
	REX_STORE_U32(ctx.r11.u32 + -19144, ctx.r3.u32);
	// li r3,60
	ctx.r3.s64 = 60;
	// bl 0x82387798
	ctx.lr = 0x82386DE4;
	sub_82387798(ctx, base);
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// li r11,4
	ctx.r11.s64 = 4;
	// stb r11,-13978(r10)
	REX_STORE_U8(ctx.r10.u32 + -13978, ctx.r11.u8);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8238C5E8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	// lis r3,-32229
	ctx.r3.s64 = -2112159744;
	// lis r4,-32232
	ctx.r4.s64 = -2112356352;
	// lis r5,-32212
	ctx.r5.s64 = -2111045632;
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// lis r9,-31912
	ctx.r9.s64 = -2091384832;
	// lis r11,-31937
	ctx.r11.s64 = -2093023232;
	// lfs f12,29348(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 29348);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f11,-11580(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + -11580);
	ctx.f11.f64 = f64(temp.f32);
	// li r10,0
	ctx.r10.s64 = 0;
	// lfs f13,-12024(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + -12024);
	ctx.f13.f64 = f64(temp.f32);
	// addi r7,r11,17932
	ctx.r7.s64 = ctx.r11.s64 + 17932;
	// lfs f0,-12028(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -12028);
	ctx.f0.f64 = f64(temp.f32);
	// lwz r6,-12080(r9)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + -12080);
loc_8238C61C:
	// clrldi r5,r6,32
	ctx.r5.u64 = ctx.r6.u64 & 0xFFFFFFFF;
	// subfic r9,r10,16
	xer.ca = ctx.r10.u32 <= 16;
	ctx.r9.u64 = static_cast<u64>(16) - ctx.r10.u64;
	// addi r8,r10,1
	ctx.r8.s64 = ctx.r10.s64 + 1;
	// mulli r11,r10,44
	ctx.r11.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(44));
	// std r5,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r5.u64);
	// addi r10,r7,1152
	ctx.r10.s64 = ctx.r7.s64 + 1152;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// extsh r10,r8
	ctx.r10.s64 = ctx.r8.s16;
	// rlwinm r8,r9,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// cmpwi cr6,r10,16
	cr6.Compare<i32>(ctx.r10.s32, 16, xer);
	// add r4,r9,r8
	ctx.r4.u64 = ctx.r9.u64 + ctx.r8.u64;
	// stfs f13,8(r11)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 8, temp.u32);
	// stfs f12,12(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 12, temp.u32);
	// stfs f11,16(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// sth r4,32(r11)
	REX_STORE_U16(ctx.r11.u32 + 32, ctx.r4.u16);
	// lfd f10,-16(r1)
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f9,f10
	ctx.f9.f64 = f64(ctx.f10.s64);
	// frsp f8,f9
	ctx.f8.f64 = f64(f32(ctx.f9.f64));
	// fadds f7,f8,f0
	ctx.f7.f64 = f64(f32(ctx.f8.f64 + ctx.f0.f64));
	// stfs f7,4(r11)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// blt cr6,0x8238c61c
	if (cr6.lt) goto loc_8238C61C;
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_823909A0) {
	REX_FUNC_PROLOGUE();
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// mr r8,r7
	ctx.r8.u64 = ctx.r7.u64;
	// mr r7,r6
	ctx.r7.u64 = ctx.r6.u64;
	// li r4,-1
	ctx.r4.s64 = -1;
	// b 0x823907d0
	REX_MUSTTAIL return sub_823907D0(ctx, base);
}

DEFINE_REX_FUNC(sub_82391088) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82391090;
	__savegprlr_29(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r8,r5
	ctx.r8.u64 = ctx.r5.u64;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x823911c4
	if (cr6.eq) goto loc_823911C4;
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x823910f4
	if (cr6.eq) goto loc_823910F4;
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// li r3,1
	ctx.r3.s64 = 1;
	// std r10,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r10.u64);
	// std r10,8(r11)
	REX_STORE_U64(ctx.r11.u32 + 8, ctx.r10.u64);
	// std r10,16(r11)
	REX_STORE_U64(ctx.r11.u32 + 16, ctx.r10.u64);
	// std r10,24(r11)
	REX_STORE_U64(ctx.r11.u32 + 24, ctx.r10.u64);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// stw r8,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r8.u32);
	// stw r11,120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, ctx.r11.u32);
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x823910EC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_823910F4:
	// lhz r10,4(r30)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// lbz r7,10(r31)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r31.u32 + 10);
	// li r11,0
	ctx.r11.s64 = 0;
	// extsh r6,r10
	ctx.r6.s64 = ctx.r10.s16;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// std r6,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r6.u64);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(ctx.f0.s64);
	// lfs f0,1060(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 1060);
	ctx.f0.f64 = f64(temp.f32);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// fmuls f11,f12,f0
	ctx.f11.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// fctiwz f10,f11
	ctx.f10.s64 = std::isnan(ctx.f11.f64) ? i64(INT_MIN) : (ctx.f11.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f11.f64));
	// stfiwx f10,0,r9
	REX_STORE_U32(ctx.r9.u32, ctx.f10.u32);
	// beq cr6,0x8239116c
	if (cr6.eq) goto loc_8239116C;
	// cmplwi cr6,r10,1
	cr6.Compare<u32>(ctx.r10.u32, 1, xer);
	// bne cr6,0x82391150
	if (!cr6.eq) goto loc_82391150;
	// lwz r5,80(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// srawi r4,r5,1
	xer.ca = (ctx.r5.s32 < 0) & ((ctx.r5.u32 & 0x1) != 0);
	ctx.r4.s64 = ctx.r5.s32 >> 1;
	// addze r11,r4
	temp.s64 = ctx.r4.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r4.u32;
	ctx.r11.s64 = temp.s64;
	// b 0x8239116c
	goto loc_8239116C;
loc_82391150:
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// twllei r10,0
	if (ctx.r10.s32 == 0 || ctx.r10.u32 < 0u) ppc_trap(ctx, base, 0);
	// rotlwi r9,r11,1
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 1);
	// divw r11,r11,r10
	ctx.r11.u64 = static_cast<u32>((ctx.r10.s32 && !(ctx.r11.s32 == INT32_MIN && ctx.r10.s32 == -1)) ? ctx.r11.s32 / ctx.r10.s32 : 0);
	// addi r3,r9,-1
	ctx.r3.s64 = ctx.r9.s64 + -1;
	// andc r10,r10,r3
	ctx.r10.u64 = ctx.r10.u64 & ~ctx.r3.u64;
	// twlgei r10,-1
	if (ctx.r10.s32 == -1 || ctx.r10.u32 > 4294967295u) ppc_trap(ctx, base, 0);
loc_8239116C:
	// lwz r9,100(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 100);
	// lwz r10,92(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 92);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x82391188
	if (cr6.eq) goto loc_82391188;
	// lbz r6,1(r10)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r10.u32 + 1);
	// extsb r10,r6
	ctx.r10.s64 = ctx.r6.s8;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
loc_82391188:
	// add r4,r31,r8
	ctx.r4.u64 = ctx.r31.u64 + ctx.r8.u64;
	// lbz r5,8(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 8);
	// extsh r29,r11
	ctx.r29.s64 = ctx.r11.s16;
	// extsb r6,r7
	ctx.r6.s64 = ctx.r7.s8;
	// li r8,1
	ctx.r8.s64 = 1;
	// extsb r5,r5
	ctx.r5.s64 = ctx.r5.s8;
	// addi r3,r30,16
	ctx.r3.s64 = ctx.r30.s64 + 16;
	// lbz r4,12(r4)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r4.u32 + 12);
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// bl 0x8238b610
	ctx.lr = 0x823911B0;
	sub_8238B610(ctx, base);
	// lbz r3,10(r31)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r31.u32 + 10);
	// stw r31,100(r30)
	REX_STORE_U32(ctx.r30.u32 + 100, ctx.r31.u32);
	// rlwinm r11,r3,31,1,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 31) & 0x7FFFFFFF;
	// mullw r10,r11,r29
	ctx.r10.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r29.s32);
	// sth r10,104(r30)
	REX_STORE_U16(ctx.r30.u32 + 104, ctx.r10.u16);
loc_823911C4:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823A0DD8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02ddc
	ctx.lr = 0x823A0DE0;
	__savegprlr_21(ctx, base);
	// addi r12,r1,-96
	ctx.r12.s64 = ctx.r1.s64 + -96;
	// bl 0x82a03a70
	ctx.lr = 0x823A0DE8;
	__savefpr_26(ctx, base);
	// stwu r1,-336(r1)
	ea = -336 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r4,720
	ctx.r4.s64 = 720;
	// li r3,1280
	ctx.r3.s64 = 1280;
	// lwz r22,-29500(r11)
	ctx.r22.u64 = REX_LOAD_U32(ctx.r11.u32 + -29500);
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// lwz r21,-29496(r11)
	ctx.r21.u64 = REX_LOAD_U32(ctx.r11.u32 + -29496);
	// bl 0x823bf868
	ctx.lr = 0x823A0E0C;
	sub_823BF868(ctx, base);
	// lis r11,-31990
	ctx.r11.s64 = -2096496640;
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// addi r31,r11,-23896
	ctx.r31.s64 = ctx.r11.s64 + -23896;
	// li r9,12
	ctx.r9.s64 = 12;
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_823A0E24:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x823a0e24
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_823A0E24;
	// bl 0x82388268
	ctx.lr = 0x823A0E3C;
	sub_82388268(ctx, base);
	// lhz r8,4(r30)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// lhz r6,2(r30)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// extsh r3,r8
	ctx.r3.s64 = ctx.r8.s16;
	// lfs f13,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r23,r11,6148
	ctx.r23.s64 = ctx.r11.s64 + 6148;
	// extsh r11,r6
	ctx.r11.s64 = ctx.r6.s16;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// lfs f0,-12048(r23)
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + -12048);
	ctx.f0.f64 = f64(temp.f32);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// fmuls f12,f13,f0
	ctx.f12.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// lfs f0,-24636(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24636);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmuls f26,f12,f0
	ctx.f26.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// lfs f0,-13652(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13652);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31996
	ctx.r11.s64 = -2096889856;
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// lfd f9,88(r1)
	ctx.f9.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f8,f9
	ctx.f8.f64 = f64(ctx.f9.s64);
	// frsp f7,f10
	ctx.f7.f64 = f64(f32(ctx.f10.f64));
	// frsp f6,f8
	ctx.f6.f64 = f64(f32(ctx.f8.f64));
	// fmuls f5,f7,f0
	ctx.f5.f64 = f64(f32(ctx.f7.f64 * ctx.f0.f64));
	// fmuls f4,f6,f0
	ctx.f4.f64 = f64(f32(ctx.f6.f64 * ctx.f0.f64));
	// fctiwz f3,f5
	ctx.f3.s64 = std::isnan(ctx.f5.f64) ? i64(INT_MIN) : (ctx.f5.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f5.f64));
	// stfiwx f3,0,r7
	REX_STORE_U32(ctx.r7.u32, ctx.f3.u32);
	// fctiwz f2,f4
	ctx.f2.s64 = std::isnan(ctx.f4.f64) ? i64(INT_MIN) : (ctx.f4.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f4.f64));
	// lwz r10,80(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// extsw r8,r10
	ctx.r8.s64 = ctx.r10.s32;
	// stfiwx f2,0,r9
	REX_STORE_U32(ctx.r9.u32, ctx.f2.u32);
	// std r8,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r8.u64);
	// lwz r7,80(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// extsw r6,r7
	ctx.r6.s64 = ctx.r7.s32;
	// lfd f1,88(r1)
	ctx.f1.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f0,f1
	ctx.f0.f64 = f64(ctx.f1.s64);
	// std r6,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r6.u64);
	// frsp f0,f0
	ctx.f0.f64 = f64(f32(ctx.f0.f64));
	// stfs f0,4(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// lfd f13,88(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f12,f13
	ctx.f12.f64 = f64(ctx.f13.s64);
	// frsp f0,f12
	ctx.f0.f64 = f64(f32(ctx.f12.f64));
	// stfs f0,0(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lbz r5,1(r30)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r30.u32 + 1);
	// lfs f0,-5388(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5388);
	ctx.f0.f64 = f64(temp.f32);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x823a0f0c
	if (cr6.eq) goto loc_823A0F0C;
	// lfs f11,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f11.f64 = f64(temp.f32);
	// fmuls f0,f11,f0
	ctx.f0.f64 = f64(f32(ctx.f11.f64 * ctx.f0.f64));
	// b 0x823a0f20
	goto loc_823A0F20;
loc_823A0F0C:
	// lfs f10,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// fmuls f9,f10,f0
	ctx.f9.f64 = f64(f32(ctx.f10.f64 * ctx.f0.f64));
	// lfs f0,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f0,f9,f0
	ctx.f0.f64 = f64(f32(ctx.f9.f64 * ctx.f0.f64));
loc_823A0F20:
	// stfs f0,20(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// lbz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// lis r3,-69
	ctx.r3.s64 = -4521984;
	// li r29,255
	ctx.r29.s64 = 255;
	// li r28,0
	ctx.r28.s64 = 0;
	// ori r26,r3,48059
	ctx.r26.u64 = ctx.r3.u64 | 48059;
	// stb r11,33(r31)
	REX_STORE_U8(ctx.r31.u32 + 33, ctx.r11.u8);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r27,-1
	ctx.r27.s64 = -1;
	// lbz r4,1(r30)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r30.u32 + 1);
	// li r24,80
	ctx.r24.s64 = 80;
	// stb r29,125(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 125, ctx.r29.u8);
	// li r25,1
	ctx.r25.s64 = 1;
	// stb r28,124(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 124, ctx.r28.u8);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stw r26,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r26.u32);
	// lfs f0,-10992(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10992);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stw r27,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r27.u32);
	// addi r11,r11,20764
	ctx.r11.s64 = ctx.r11.s64 + 20764;
	// stb r24,126(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 126, ctx.r24.u8);
	// stb r29,127(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 127, ctx.r29.u8);
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// lfs f27,-10996(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10996);
	ctx.f27.f64 = f64(temp.f32);
	// stb r29,128(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 128, ctx.r29.u8);
	// stb r28,129(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 129, ctx.r28.u8);
	// stw r25,120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, ctx.r25.u32);
	// lfs f31,2048(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 2048);
	ctx.f31.f64 = f64(temp.f32);
	// lfs f30,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f30.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f31,100(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// stfs f30,104(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// lfs f29,-13412(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13412);
	ctx.f29.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f29,108(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// lfs f28,-11000(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11000);
	ctx.f28.f64 = f64(temp.f32);
	// beq cr6,0x823a0fc0
	if (cr6.eq) goto loc_823A0FC0;
	// stfs f28,104(r1)
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// stfs f27,108(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
loc_823A0FC0:
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x823c0148
	ctx.lr = 0x823A0FCC;
	sub_823C0148(ctx, base);
	// lwz r11,20(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x823a1090
	if (!cr6.eq) goto loc_823A1090;
	// lbz r10,1(r30)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r30.u32 + 1);
	// lfs f0,-17728(r23)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + -17728);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stw r26,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r26.u32);
	// stfs f31,100(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// stw r27,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r27.u32);
	// stfs f30,104(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// stb r28,124(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 124, ctx.r28.u8);
	// stfs f29,108(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// stb r29,125(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 125, ctx.r29.u8);
	// stb r24,126(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 126, ctx.r24.u8);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// stb r29,127(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 127, ctx.r29.u8);
	// stb r29,128(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 128, ctx.r29.u8);
	// stb r28,129(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 129, ctx.r28.u8);
	// stw r25,120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, ctx.r25.u32);
	// beq cr6,0x823a1024
	if (cr6.eq) goto loc_823A1024;
	// stfs f28,104(r1)
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// stfs f27,108(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
loc_823A1024:
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x823c0148
	ctx.lr = 0x823A1030;
	sub_823C0148(ctx, base);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f0,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,0(r23)
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// stfs f0,0(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lfs f0,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,4(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r30,r11,-29032
	ctx.r30.s64 = ctx.r11.s64 + -29032;
	// lwz r11,56(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 56);
	// lwz r3,24(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// bl 0x823bb470
	ctx.lr = 0x823A1068;
	sub_823BB470(ctx, base);
	// lwz r11,56(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 56);
	// lwz r3,28(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// bl 0x823bb470
	ctx.lr = 0x823A1074;
	sub_823BB470(ctx, base);
	// lwz r11,56(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 56);
	// lwz r3,32(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// bl 0x823bb470
	ctx.lr = 0x823A1080;
	sub_823BB470(ctx, base);
	// lwz r11,56(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 56);
	// lwz r3,36(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// stfs f26,12(r3)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r3.u32 + 12, temp.u32);
	// bl 0x823bb470
	ctx.lr = 0x823A1090;
	sub_823BB470(ctx, base);
loc_823A1090:
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// li r9,12
	ctx.r9.s64 = 12;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_823A10A0:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x823a10a0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_823A10A0;
	// mr r4,r21
	ctx.r4.u64 = ctx.r21.u64;
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// bl 0x823bf868
	ctx.lr = 0x823A10C0;
	sub_823BF868(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,336
	ctx.r1.s64 = ctx.r1.s64 + 336;
	// addi r12,r1,-96
	ctx.r12.s64 = ctx.r1.s64 + -96;
	// bl 0x82a03abc
	ctx.lr = 0x823A10D0;
	__restfpr_26(ctx, base);
	// b 0x82a02e2c
	__restgprlr_21(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823B9748) {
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
	// lis r11,-31990
	ctx.r11.s64 = -2096496640;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r31,r11,-23896
	ctx.r31.s64 = ctx.r11.s64 + -23896;
	// lfs f13,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,36(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// lfs f13,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,12(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,40(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 40, temp.u32);
	// lbz r11,20(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 20);
	// stb r11,33(r31)
	REX_STORE_U8(ctx.r31.u32 + 33, ctx.r11.u8);
	// lfs f0,28(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 28);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,24(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// lfs f0,32(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 32);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,28(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 28, temp.u32);
	// lfs f0,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,8(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// lfs f13,16(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,12(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 12, temp.u32);
	// lbz r11,27(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 27);
	// rlwinm r11,r11,25,7,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x1FFFFFF;
	// stb r11,44(r31)
	REX_STORE_U8(ctx.r31.u32 + 44, ctx.r11.u8);
	// lbz r10,27(r30)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r30.u32 + 27);
	// rlwinm r11,r10,26,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 26) & 0x1;
	// stb r11,45(r31)
	REX_STORE_U8(ctx.r31.u32 + 45, ctx.r11.u8);
	// lbz r8,27(r30)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r30.u32 + 27);
	// rlwinm r7,r8,0,27,27
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0x10;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// bne cr6,0x823b97e4
	if (!cr6.eq) goto loc_823B97E4;
	// lbz r5,24(r30)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r30.u32 + 24);
	// stb r5,32(r31)
	REX_STORE_U8(ctx.r31.u32 + 32, ctx.r5.u8);
	// b 0x823b97e8
	goto loc_823B97E8;
loc_823B97E4:
	// lbz r5,32(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 32);
loc_823B97E8:
	// lfs f13,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// clrlwi r6,r5,24
	ctx.r6.u64 = ctx.r5.u32 & 0xFF;
	// stfs f13,0(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lfs f0,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// stfs f0,4(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// beq cr6,0x823b988c
	if (cr6.eq) goto loc_823B988C;
	// addi r4,r31,4
	ctx.r4.s64 = ctx.r31.s64 + 4;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823b9200
	ctx.lr = 0x823B9810;
	sub_823B9200(ctx, base);
	// lbz r9,32(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 32);
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// rlwinm r11,r9,26,6,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 26) & 0x3FFFFFF;
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// lfs f12,-32604(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -32604);
	ctx.f12.f64 = f64(temp.f32);
	// bne cr6,0x823b983c
	if (!cr6.eq) goto loc_823B983C;
	// lfs f11,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f0,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fnmsubs f13,f11,f12,f0
	ctx.f13.f64 = f64(f32(-std::fma(ctx.f11.f64, ctx.f12.f64, -ctx.f0.f64)));
	// stfs f13,0(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// b 0x823b985c
	goto loc_823B985C;
loc_823B983C:
	// cmplwi cr6,r11,2
	cr6.Compare<u32>(ctx.r11.u32, 2, xer);
	// bne cr6,0x823b9858
	if (!cr6.eq) goto loc_823B9858;
	// lfs f10,12(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f0,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f13,f0,f10
	ctx.f13.f64 = f64(f32(ctx.f0.f64 - ctx.f10.f64));
	// stfs f13,0(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// b 0x823b985c
	goto loc_823B985C;
loc_823B9858:
	// lfs f13,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
loc_823B985C:
	// rlwinm r11,r9,28,30,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 28) & 0x3;
	// lfs f0,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// bne cr6,0x823b9878
	if (!cr6.eq) goto loc_823B9878;
	// lfs f9,16(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f9.f64 = f64(temp.f32);
	// fnmsubs f0,f9,f12,f0
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f9.f64, ctx.f12.f64, -ctx.f0.f64)));
	// b 0x823b9888
	goto loc_823B9888;
loc_823B9878:
	// cmplwi cr6,r11,2
	cr6.Compare<u32>(ctx.r11.u32, 2, xer);
	// bne cr6,0x823b988c
	if (!cr6.eq) goto loc_823B988C;
	// lfs f8,16(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f8.f64 = f64(temp.f32);
	// fsubs f0,f0,f8
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f8.f64));
loc_823B9888:
	// stfs f0,4(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
loc_823B988C:
	// lbz r3,22(r30)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r30.u32 + 22);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// lfs f12,12464(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 12464);
	ctx.f12.f64 = f64(temp.f32);
	// lfd f7,80(r1)
	ctx.f7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f6,f7
	ctx.f6.f64 = f64(ctx.f7.s64);
	// frsp f5,f6
	ctx.f5.f64 = f64(f32(ctx.f6.f64));
	// fmuls f11,f5,f12
	ctx.f11.f64 = f64(f32(ctx.f5.f64 * ctx.f12.f64));
	// stfs f11,20(r31)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// lbz r10,21(r30)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r30.u32 + 21);
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfd f4,80(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// frsp f2,f3
	ctx.f2.f64 = f64(f32(ctx.f3.f64));
	// fmuls f12,f2,f12
	ctx.f12.f64 = f64(f32(ctx.f2.f64 * ctx.f12.f64));
	// stfs f12,16(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lbz r9,27(r30)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r30.u32 + 27);
	// rlwinm r8,r9,0,27,27
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x10;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// bne cr6,0x823b98fc
	if (!cr6.eq) goto loc_823B98FC;
	// lbz r11,25(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 25);
	// stb r11,32(r31)
	REX_STORE_U8(ctx.r31.u32 + 32, ctx.r11.u8);
	// lfs f1,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f1.f64 = f64(temp.f32);
	// fadds f13,f1,f13
	ctx.f13.f64 = f64(f32(ctx.f1.f64 + ctx.f13.f64));
	// stfs f13,36(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// lfs f13,12(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 + ctx.f0.f64));
	// b 0x823b9910
	goto loc_823B9910;
loc_823B98FC:
	// lfs f12,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f12.f64 = f64(temp.f32);
	// fadds f13,f12,f13
	ctx.f13.f64 = f64(f32(ctx.f12.f64 + ctx.f13.f64));
	// stfs f13,36(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// lfs f11,12(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f11.f64 = f64(temp.f32);
	// fadds f0,f11,f0
	ctx.f0.f64 = f64(f32(ctx.f11.f64 + ctx.f0.f64));
loc_823B9910:
	// stfs f0,40(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 40, temp.u32);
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

DEFINE_REX_FUNC(sub_823D03C8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x823D03D0;
	__savegprlr_24(ctx, base);
	// addi r12,r1,-72
	ctx.r12.s64 = ctx.r1.s64 + -72;
	// bl 0x82a03a74
	ctx.lr = 0x823D03D8;
	__savefpr_27(ctx, base);
	// stwu r1,-256(r1)
	ea = -256 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// bl 0x82388268
	ctx.lr = 0x823D03E0;
	sub_82388268(ctx, base);
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// li r30,0
	ctx.r30.s64 = 0;
	// addi r31,r11,-15812
	ctx.r31.s64 = ctx.r11.s64 + -15812;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lis r9,1
	ctx.r9.s64 = 65536;
	// addi r25,r11,-400
	ctx.r25.s64 = ctx.r11.s64 + -400;
	// stw r30,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r30.u32);
	// lis r11,-31990
	ctx.r11.s64 = -2096496640;
	// lbz r10,119(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// li r28,36
	ctx.r28.s64 = 36;
	// lbz r7,118(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 118);
	// addi r24,r11,-23896
	ctx.r24.s64 = ctx.r11.s64 + -23896;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// lfs f13,8(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f13.f64 = f64(temp.f32);
	// ori r8,r10,12
	ctx.r8.u64 = ctx.r10.u64 | 12;
	// stfs f13,112(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// clrlwi r6,r7,28
	ctx.r6.u64 = ctx.r7.u32 & 0xF;
	// lfs f30,1460(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 1460);
	ctx.f30.f64 = f64(temp.f32);
	// li r26,257
	ctx.r26.s64 = 257;
	// lfs f0,12(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f0.f64 = f64(temp.f32);
	// li r27,-1
	ctx.r27.s64 = -1;
	// lfs f13,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// fnmsubs f0,f0,f30,f13
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f30.f64, -ctx.f13.f64)));
	// stfs f30,120(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stb r11,33(r24)
	REX_STORE_U8(ctx.r24.u32 + 33, ctx.r11.u8);
	// stfs f30,124(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// sth r28,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r28.u16);
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// sth r26,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r26.u16);
	// stw r9,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r9.u32);
	// stb r30,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r30.u8);
	// stb r8,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r8.u8);
	// stw r27,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r27.u32);
	// stb r6,118(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 118, ctx.r6.u8);
	// stb r30,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r30.u8);
	// bl 0x823bb470
	ctx.lr = 0x823D0474;
	sub_823BB470(ctx, base);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f0,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f27,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f27.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f27
	cr6.Compare(ctx.f0.f64, ctx.f27.f64);
	// ble cr6,0x823d0778
	if (!cr6.gt) goto loc_823D0778;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f0,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// stw r30,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r30.u32);
	// lis r3,1
	ctx.r3.s64 = 65536;
	// lbz r4,119(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// addi r29,r11,32008
	ctx.r29.s64 = ctx.r11.s64 + 32008;
	// sth r28,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r28.u16);
	// ori r9,r4,12
	ctx.r9.u64 = ctx.r4.u64 | 12;
	// sth r26,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r26.u16);
	// lfs f13,-14576(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14576);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fadds f28,f0,f13
	ctx.f28.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// lfs f0,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f28,108(r1)
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// stb r30,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r30.u8);
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// stb r9,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r9.u8);
	// lfs f13,-5912(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -5912);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fadds f13,f0,f13
	ctx.f13.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stw r27,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r27.u32);
	// stfs f13,112(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// stb r30,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r30.u8);
	// lhz r8,16(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 16);
	// lhz r7,40(r11)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r11.u32 + 40);
	// lfs f0,-5916(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -5916);
	ctx.f0.f64 = f64(temp.f32);
	// ori r10,r3,1
	ctx.r10.u64 = ctx.r3.u64 | 1;
	// lhz r6,36(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 36);
	// extsh r3,r7
	ctx.r3.s64 = ctx.r7.s16;
	// lhz r4,12(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 12);
	// extsh r5,r8
	ctx.r5.s64 = ctx.r8.s16;
	// extsh r11,r6
	ctx.r11.s64 = ctx.r6.s16;
	// stfs f0,124(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// lfs f0,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f0.f64 = f64(temp.f32);
	// stw r10,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r10.u32);
	// extsh r10,r4
	ctx.r10.s64 = ctx.r4.s16;
	// subf r9,r11,r3
	ctx.r9.u64 = ctx.r3.u64 - ctx.r11.u64;
	// subf r8,r10,r5
	ctx.r8.u64 = ctx.r5.u64 - ctx.r10.u64;
	// extsw r7,r9
	ctx.r7.s64 = ctx.r9.s32;
	// extsw r6,r8
	ctx.r6.s64 = ctx.r8.s32;
	// std r7,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r7.u64);
	// std r6,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r6.u64);
	// lfd f12,80(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// lfd f11,88(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f10,f12
	ctx.f10.f64 = f64(ctx.f12.s64);
	// fcfid f9,f11
	ctx.f9.f64 = f64(ctx.f11.s64);
	// frsp f8,f10
	ctx.f8.f64 = f64(f32(ctx.f10.f64));
	// frsp f7,f9
	ctx.f7.f64 = f64(f32(ctx.f9.f64));
	// fadds f6,f8,f7
	ctx.f6.f64 = f64(f32(ctx.f8.f64 + ctx.f7.f64));
	// fmuls f31,f6,f30
	ctx.f31.f64 = f64(f32(ctx.f6.f64 * ctx.f30.f64));
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// bge cr6,0x823d0564
	if (!cr6.lt) goto loc_823D0564;
	// fdivs f29,f0,f31
	ctx.f29.f64 = f64(f32(ctx.f0.f64 / ctx.f31.f64));
	// b 0x823d0568
	goto loc_823D0568;
loc_823D0564:
	// fmr f29,f30
	ctx.f29.f64 = ctx.f30.f64;
loc_823D0568:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f29,120(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// bl 0x823bb470
	ctx.lr = 0x823D0574;
	sub_823BB470(ctx, base);
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// lfs f0,24(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// lhz r5,16(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 16);
	// lhz r4,12(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 12);
	// extsh r3,r5
	ctx.r3.s64 = ctx.r5.s16;
	// extsh r10,r4
	ctx.r10.s64 = ctx.r4.s16;
	// subf r9,r10,r3
	ctx.r9.u64 = ctx.r3.u64 - ctx.r10.u64;
	// extsw r8,r9
	ctx.r8.s64 = ctx.r9.s32;
	// std r8,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r8.u64);
	// lfd f5,88(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// frsp f3,f4
	ctx.f3.f64 = f64(f32(ctx.f4.f64));
	// fmadds f29,f3,f29,f28
	ctx.f29.f64 = f64(f32(std::fma(ctx.f3.f64, ctx.f29.f64, ctx.f28.f64)));
	// stfs f29,108(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// ble cr6,0x823d060c
	if (!cr6.gt) goto loc_823D060C;
	// lhz r4,24(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 24);
	// fsubs f2,f0,f31
	ctx.f2.f64 = f64(f32(ctx.f0.f64 - ctx.f31.f64));
	// lhz r5,28(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 28);
	// lis r7,1
	ctx.r7.s64 = 65536;
	// extsh r10,r4
	ctx.r10.s64 = ctx.r4.s16;
	// extsh r11,r5
	ctx.r11.s64 = ctx.r5.s16;
	// ori r6,r7,2
	ctx.r6.u64 = ctx.r7.u64 | 2;
	// subf r9,r10,r11
	ctx.r9.u64 = ctx.r11.u64 - ctx.r10.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// extsw r8,r9
	ctx.r8.s64 = ctx.r9.s32;
	// stw r6,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r6.u32);
	// std r8,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r8.u64);
	// lfd f1,88(r1)
	ctx.f1.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f0,f1
	ctx.f0.f64 = f64(ctx.f1.s64);
	// frsp f13,f0
	ctx.f13.f64 = f64(f32(ctx.f0.f64));
	// fdivs f12,f2,f13
	ctx.f12.f64 = f64(f32(ctx.f2.f64 / ctx.f13.f64));
	// stfs f12,120(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// bl 0x823bb470
	ctx.lr = 0x823D05FC;
	sub_823BB470(ctx, base);
	// lfs f0,24(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f11,f0,f31
	ctx.f11.f64 = f64(f32(ctx.f0.f64 - ctx.f31.f64));
	// fadds f29,f11,f29
	ctx.f29.f64 = f64(f32(ctx.f11.f64 + ctx.f29.f64));
	// stfs f29,108(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
loc_823D060C:
	// lis r7,1
	ctx.r7.s64 = 65536;
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// ori r6,r7,3
	ctx.r6.u64 = ctx.r7.u64 | 3;
	// stw r6,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r6.u32);
	// bge cr6,0x823d062c
	if (!cr6.lt) goto loc_823D062C;
	// fdivs f10,f0,f31
	ctx.f10.f64 = f64(f32(ctx.f0.f64 / ctx.f31.f64));
	// stfs f10,120(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// b 0x823d0630
	goto loc_823D0630;
loc_823D062C:
	// stfs f30,120(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
loc_823D0630:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x823bb470
	ctx.lr = 0x823D0638;
	sub_823BB470(ctx, base);
	// lfs f0,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f27
	cr6.Compare(ctx.f0.f64, ctx.f27.f64);
	// ble cr6,0x823d0778
	if (!cr6.gt) goto loc_823D0778;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// stw r30,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r30.u32);
	// lbz r10,119(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// lis r9,1
	ctx.r9.s64 = 65536;
	// lwz r29,28(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// lfs f0,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// ori r8,r9,4
	ctx.r8.u64 = ctx.r9.u64 | 4;
	// stfs f29,108(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// ori r7,r10,12
	ctx.r7.u64 = ctx.r10.u64 | 12;
	// sth r28,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r28.u16);
	// lbz r6,26647(r11)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r11.u32 + 26647);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// rlwinm r5,r29,1,0,30
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 1) & 0xFFFFFFFE;
	// sth r26,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r26.u16);
	// li r4,255
	ctx.r4.s64 = 255;
	// stb r30,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r30.u8);
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r8,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r8.u32);
	// stb r7,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r7.u8);
	// lfs f13,-5920(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5920);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f9,f0,f13
	ctx.f9.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// lfs f0,0(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f9,112(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// stfs f0,120(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stfs f0,124(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// bl 0x823cca90
	ctx.lr = 0x823D06AC;
	sub_823CCA90(ctx, base);
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// lbz r3,118(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 118);
	// lis r6,27670
	ctx.r6.s64 = 1813381120;
	// extsw r7,r10
	ctx.r7.s64 = ctx.r10.s32;
	// ori r11,r6,49517
	ctx.r11.u64 = ctx.r6.u64 | 49517;
	// li r8,80
	ctx.r8.s64 = 80;
	// mr r5,r11
	ctx.r5.u64 = ctx.r11.u64;
	// mr r4,r11
	ctx.r4.u64 = ctx.r11.u64;
	// std r7,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r7.u64);
	// li r11,255
	ctx.r11.s64 = 255;
	// stb r8,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r8.u8);
	// stb r11,81(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 81, ctx.r11.u8);
	// stb r11,82(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 82, ctx.r11.u8);
	// stb r11,83(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 83, ctx.r11.u8);
	// clrlwi r11,r3,28
	ctx.r11.u64 = ctx.r3.u32 & 0xF;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// ori r9,r11,64
	ctx.r9.u64 = ctx.r11.u64 | 64;
	// mulhwu r11,r29,r5
	ctx.r11.u64 = (static_cast<u64>(ctx.r29.u32) * static_cast<u64>(ctx.r5.u32)) >> 32;
	// stb r9,118(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 118, ctx.r9.u8);
	// subf r6,r11,r29
	ctx.r6.u64 = ctx.r29.u64 - ctx.r11.u64;
	// rlwinm r10,r6,31,1,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 31) & 0x7FFFFFFF;
	// add r5,r10,r11
	ctx.r5.u64 = ctx.r10.u64 + ctx.r11.u64;
	// rlwinm r11,r5,25,7,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 25) & 0x1FFFFFF;
	// mulli r10,r11,180
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(180));
	// subf r9,r10,r29
	ctx.r9.u64 = ctx.r29.u64 - ctx.r10.u64;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r29,-31990
	ctx.r29.s64 = -2096496640;
	// rlwinm r11,r9,17,0,14
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 17) & 0xFFFE0000;
	// lfs f0,12464(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 12464);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32233
	ctx.r10.s64 = -2112421888;
	// lfd f8,88(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f7,f8
	ctx.f7.f64 = f64(ctx.f8.s64);
	// frsp f6,f7
	ctx.f6.f64 = f64(f32(ctx.f7.f64));
	// fmuls f5,f6,f0
	ctx.f5.f64 = f64(f32(ctx.f6.f64 * ctx.f0.f64));
	// lfs f0,-9508(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -9508);
	ctx.f0.f64 = f64(temp.f32);
	// mulhwu r10,r11,r4
	ctx.r10.u64 = (static_cast<u64>(ctx.r11.u32) * static_cast<u64>(ctx.r4.u32)) >> 32;
	// fmuls f4,f5,f0
	ctx.f4.f64 = f64(f32(ctx.f5.f64 * ctx.f0.f64));
	// subf r7,r10,r11
	ctx.r7.u64 = ctx.r11.u64 - ctx.r10.u64;
	// rlwinm r11,r7,31,1,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 31) & 0x7FFFFFFF;
	// fctidz f3,f4
	ctx.f3.s64 = std::isnan(ctx.f4.f64) ? i64(0x8000000000000000ULL) : (ctx.f4.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f4.f64));
	// stfd f3,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.f3.u64);
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r6,24,8,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 24) & 0xFFFFFF;
	// stw r11,-24024(r29)
	REX_STORE_U32(ctx.r29.u32 + -24024, ctx.r11.u32);
	// lbz r8,95(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 95);
	// stb r8,80(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 80, ctx.r8.u8);
	// lwz r5,80(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// stw r5,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r5.u32);
	// bl 0x823bb470
	ctx.lr = 0x823D0770;
	sub_823BB470(ctx, base);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// stw r11,-24024(r29)
	REX_STORE_U32(ctx.r29.u32 + -24024, ctx.r11.u32);
loc_823D0778:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r11,23752(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x823d0790
	if (!cr6.eq) goto loc_823D0790;
	// mr r8,r30
	ctx.r8.u64 = ctx.r30.u64;
	// b 0x823d0798
	goto loc_823D0798;
loc_823D0790:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r8,-14417(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + -14417);
loc_823D0798:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stw r30,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r30.u32);
	// lis r4,17519
	ctx.r4.s64 = 1148125184;
	// lbz r5,118(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 118);
	// lbz r6,119(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// rlwinm r7,r8,2,22,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0x3FC;
	// ori r3,r4,34391
	ctx.r3.u64 = ctx.r4.u64 | 34391;
	// lwz r11,28(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// clrlwi r4,r5,27
	ctx.r4.u64 = ctx.r5.u32 & 0x1F;
	// lfs f0,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-5924(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -5924);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32011
	ctx.r10.s64 = -2097872896;
	// ori r8,r4,32
	ctx.r8.u64 = ctx.r4.u64 | 32;
	// stfs f0,104(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// addi r9,r10,15288
	ctx.r9.s64 = ctx.r10.s64 + 15288;
	// lfs f0,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// fadds f2,f0,f13
	ctx.f2.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// addi r5,r9,13888
	ctx.r5.s64 = ctx.r9.s64 + 13888;
	// stfs f2,108(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// ori r9,r6,16
	ctx.r9.u64 = ctx.r6.u64 | 16;
	// stfs f27,120(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// addi r10,r10,23132
	ctx.r10.s64 = ctx.r10.s64 + 23132;
	// sth r28,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r28.u16);
	// clrlwi r4,r9,24
	ctx.r4.u64 = ctx.r9.u32 & 0xFF;
	// stb r30,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r30.u8);
	// stw r27,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r27.u32);
	// ori r6,r4,32
	ctx.r6.u64 = ctx.r4.u64 | 32;
	// li r4,128
	ctx.r4.s64 = 128;
	// lfs f0,5324(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 5324);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,124(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stfs f0,128(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, temp.u32);
	// stb r6,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r6.u8);
	// lfs f13,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// stb r4,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r4.u8);
	// andi. r9,r8,230
	ctx.r9.u64 = ctx.r8.u64 & 230;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// lwzx r8,r7,r5
	ctx.r8.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r5.u32);
	// li r7,264
	ctx.r7.s64 = 264;
	// ori r5,r9,1
	ctx.r5.u64 = ctx.r9.u64 | 1;
	// mulhwu r9,r11,r3
	ctx.r9.u64 = (static_cast<u64>(ctx.r11.u32) * static_cast<u64>(ctx.r3.u32)) >> 32;
	// stw r8,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r8.u32);
	// sth r7,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r7.u16);
	// stb r5,118(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 118, ctx.r5.u8);
	// subf r3,r9,r11
	ctx.r3.u64 = ctx.r11.u64 - ctx.r9.u64;
	// rlwinm r8,r3,31,1,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 31) & 0x7FFFFFFF;
	// add r9,r8,r9
	ctx.r9.u64 = ctx.r8.u64 + ctx.r9.u64;
	// rlwinm r8,r9,26,6,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 26) & 0x3FFFFFF;
	// mulli r7,r8,101
	ctx.r7.s64 = static_cast<i64>(ctx.r8.u64 * static_cast<u64>(101));
	// subf r6,r7,r11
	ctx.r6.u64 = ctx.r11.u64 - ctx.r7.u64;
	// clrldi r5,r6,32
	ctx.r5.u64 = ctx.r6.u64 & 0xFFFFFFFF;
	// std r5,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r5.u64);
	// lfd f1,88(r1)
	ctx.f1.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f0,f1
	ctx.f0.f64 = f64(ctx.f1.s64);
	// frsp f0,f0
	ctx.f0.f64 = f64(f32(ctx.f0.f64));
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x823d087c
	if (!cr6.gt) goto loc_823D087C;
	// fsubs f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
loc_823D087C:
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lfs f13,19748(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 19748);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// stfs f0,16(r24)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r24.u32 + 16, temp.u32);
	// bl 0x823bb568
	ctx.lr = 0x823D0898;
	sub_823BB568(ctx, base);
	// bl 0x82388268
	ctx.lr = 0x823D089C;
	sub_82388268(ctx, base);
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// addi r12,r1,-72
	ctx.r12.s64 = ctx.r1.s64 + -72;
	// bl 0x82a03ac0
	ctx.lr = 0x823D08A8;
	__restfpr_27(ctx, base);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823FEA60) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x823FEA68;
	__savegprlr_25(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// clrlwi r10,r28,24
	ctx.r10.u64 = ctx.r28.u32 & 0xFF;
	// addi r11,r11,-9240
	ctx.r11.s64 = ctx.r11.s64 + -9240;
	// mulli r10,r10,44
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(44));
	// addi r9,r11,4
	ctx.r9.s64 = ctx.r11.s64 + 4;
	// add r9,r10,r9
	ctx.r9.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lbz r8,0(r9)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r9.u32 + 0);
	// cmplwi cr6,r8,255
	cr6.Compare<u32>(ctx.r8.u32, 255, xer);
	// bne cr6,0x823feaa0
	if (!cr6.eq) goto loc_823FEAA0;
	// lbz r7,5(r9)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r9.u32 + 5);
	// cmplwi cr6,r7,255
	cr6.Compare<u32>(ctx.r7.u32, 255, xer);
	// bne cr6,0x823feb28
	if (!cr6.eq) goto loc_823FEB28;
loc_823FEAA0:
	// addi r6,r11,7
	ctx.r6.s64 = ctx.r11.s64 + 7;
	// lbzx r5,r10,r6
	ctx.r5.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r6.u32);
	// cmplwi cr6,r5,255
	cr6.Compare<u32>(ctx.r5.u32, 255, xer);
	// beq cr6,0x823feb28
	if (cr6.eq) goto loc_823FEB28;
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,-24436
	ctx.r4.s64 = ctx.r11.s64 + -24436;
	// bl 0x824053f8
	ctx.lr = 0x823FEAC0;
	sub_824053F8(ctx, base);
	// li r27,1
	ctx.r27.s64 = 1;
	// lis r26,-32003
	ctx.r26.s64 = -2097348608;
	// mr r11,r27
	ctx.r11.u64 = ctx.r27.u64;
	// lis r29,-31984
	ctx.r29.s64 = -2096103424;
	// lis r30,-31984
	ctx.r30.s64 = -2096103424;
	// lbz r25,-13249(r26)
	ctx.r25.u64 = REX_LOAD_U8(ctx.r26.u32 + -13249);
	// stb r11,-13249(r26)
	REX_STORE_U8(ctx.r26.u32 + -13249, ctx.r11.u8);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// addi r31,r11,3880
	ctx.r31.s64 = ctx.r11.s64 + 3880;
	// stb r25,104(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 104, ctx.r25.u8);
loc_823FEAE8:
	// lwz r11,4556(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4556);
	// lwz r3,4552(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 4552);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r27,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r27.u32);
	// rlwinm r10,r4,0,30,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0xFFFFFFFFFFFFFFFB;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// bl 0x827925e8
	ctx.lr = 0x823FEB0C;
	sub_827925E8(ctx, base);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x823fe990
	ctx.lr = 0x823FEB14;
	sub_823FE990(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x823feae8
	if (cr6.eq) goto loc_823FEAE8;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x824054b8
	ctx.lr = 0x823FEB24;
	sub_824054B8(ctx, base);
	// stb r25,-13249(r26)
	REX_STORE_U8(ctx.r26.u32 + -13249, ctx.r25.u8);
loc_823FEB28:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82403950) {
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
	// lis r11,-32172
	ctx.r11.s64 = -2108424192;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// addi r4,r11,-10432
	ctx.r4.s64 = ctx.r11.s64 + -10432;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r3,2
	ctx.r3.s64 = 2;
	// stb r11,-14053(r10)
	REX_STORE_U8(ctx.r10.u32 + -14053, ctx.r11.u8);
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// li r11,2
	ctx.r11.s64 = 2;
	// stb r11,-13998(r10)
	REX_STORE_U8(ctx.r10.u32 + -13998, ctx.r11.u8);
	// bl 0x824f3340
	ctx.lr = 0x82403988;
	sub_824F3340(ctx, base);
	// bl 0x82405170
	ctx.lr = 0x8240398C;
	sub_82405170(ctx, base);
	// li r31,0
	ctx.r31.s64 = 0;
loc_82403990:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827335e8
	ctx.lr = 0x82403998;
	sub_827335E8(ctx, base);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmplwi cr6,r31,4
	cr6.Compare<u32>(ctx.r31.u32, 4, xer);
	// blt cr6,0x82403990
	if (cr6.lt) goto loc_82403990;
	// lis r11,-31937
	ctx.r11.s64 = -2093023232;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r9,r11,19840
	ctx.r9.s64 = ctx.r11.s64 + 19840;
	// lis r11,-31996
	ctx.r11.s64 = -2096889856;
	// addi r9,r9,100
	ctx.r9.s64 = ctx.r9.s64 + 100;
	// addi r11,r11,30256
	ctx.r11.s64 = ctx.r11.s64 + 30256;
	// stw r10,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r10.u32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// li r10,4
	ctx.r10.s64 = 4;
	// lfs f0,29316(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29316);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// addi r11,r11,-26612
	ctx.r11.s64 = ctx.r11.s64 + -26612;
	// stfs f0,-56(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -56, temp.u32);
	// stfs f0,-28(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -28, temp.u32);
loc_824039DC:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stfs f0,0(r9)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r9.u32 + 0, temp.u32);
	// addi r9,r9,104
	ctx.r9.s64 = ctx.r9.s64 + 104;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// bne cr6,0x824039dc
	if (!cr6.eq) goto loc_824039DC;
	// stfs f0,0(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// bl 0x82733a00
	ctx.lr = 0x824039F8;
	sub_82733A00(ctx, base);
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

DEFINE_REX_FUNC(sub_82410CD8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lhz r9,4(r4)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r4.u32 + 4);
	// fsubs f7,f2,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f7.f64 = f64(f32(ctx.f2.f64 - ctx.f1.f64));
	// lhz r7,6(r4)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r4.u32 + 6);
	// stfs f1,12(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 12, temp.u32);
	// extsh r4,r9
	ctx.r4.s64 = ctx.r9.s16;
	// lhz r10,6(r3)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r3.u32 + 6);
	// extsh r9,r7
	ctx.r9.s64 = ctx.r7.s16;
	// extsh r5,r10
	ctx.r5.s64 = ctx.r10.s16;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// std r4,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r4.u64);
	// std r9,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r9.u64);
	// std r5,-32(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -32, ctx.r5.u64);
	// lfs f8,-14684(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14684);
	ctx.f8.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f10,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r11,r11,-400
	ctx.r11.s64 = ctx.r11.s64 + -400;
	// lfs f12,-14228(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14228);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f9,164(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 164);
	ctx.f9.f64 = f64(temp.f32);
	// lfd f4,-24(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// lfd f2,-16(r1)
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// fcfid f1,f2
	ctx.f1.f64 = f64(ctx.f2.s64);
	// lfd f6,-32(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -32);
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// frsp f13,f3
	ctx.f13.f64 = f64(f32(ctx.f3.f64));
	// frsp f11,f1
	ctx.f11.f64 = f64(f32(ctx.f1.f64));
	// frsp f0,f5
	ctx.f0.f64 = f64(f32(ctx.f5.f64));
	// fmuls f13,f13,f12
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f12.f64));
	// stfs f13,16(r3)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r3.u32 + 16, temp.u32);
	// fmuls f12,f11,f12
	ctx.f12.f64 = f64(f32(ctx.f11.f64 * ctx.f12.f64));
	// lfs f11,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// fdivs f11,f11,f0
	ctx.f11.f64 = f64(f32(ctx.f11.f64 / ctx.f0.f64));
	// fmuls f6,f0,f0
	ctx.f6.f64 = f64(f32(ctx.f0.f64 * ctx.f0.f64));
	// fadds f5,f12,f13
	ctx.f5.f64 = f64(f32(ctx.f12.f64 + ctx.f13.f64));
	// fmuls f0,f7,f11
	ctx.f0.f64 = f64(f32(ctx.f7.f64 * ctx.f11.f64));
	// fmadds f4,f13,f10,f12
	ctx.f4.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f10.f64, ctx.f12.f64)));
	// fmadds f2,f0,f8,f5
	ctx.f2.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f8.f64, ctx.f5.f64)));
	// fmsubs f3,f0,f9,f4
	ctx.f3.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f9.f64, -ctx.f4.f64)));
	// fdivs f0,f2,f6
	ctx.f0.f64 = f64(f32(ctx.f2.f64 / ctx.f6.f64));
	// stfs f0,24(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 24, temp.u32);
	// fmuls f1,f3,f11
	ctx.f1.f64 = f64(f32(ctx.f3.f64 * ctx.f11.f64));
	// stfs f1,20(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 20, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8241C240) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8241C248;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// addi r11,r11,30928
	ctx.r11.s64 = ctx.r11.s64 + 30928;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// lis r8,-31988
	ctx.r8.s64 = -2096365568;
	// rlwinm r4,r29,1,0,30
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r31,r9,-3392
	ctx.r31.s64 = ctx.r9.s64 + -3392;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// addi r5,r8,-15768
	ctx.r5.s64 = ctx.r8.s64 + -15768;
	// add r4,r29,r4
	ctx.r4.u64 = ctx.r29.u64 + ctx.r4.u64;
	// addi r9,r11,16
	ctx.r9.s64 = ctx.r11.s64 + 16;
	// mr r8,r31
	ctx.r8.u64 = ctx.r31.u64;
	// addi r7,r11,32
	ctx.r7.s64 = ctx.r11.s64 + 32;
	// ld r28,0(r10)
	ctx.r28.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// rlwinm r4,r4,5,0,26
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 5) & 0xFFFFFFE0;
	// ld r10,8(r10)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r10.u32 + 8);
	// mr r11,r8
	ctx.r11.u64 = ctx.r8.u64;
	// mr r8,r7
	ctx.r8.u64 = ctx.r7.u64;
	// add r30,r4,r5
	ctx.r30.u64 = ctx.r4.u64 + ctx.r5.u64;
	// ld r5,0(r9)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r9.u32 + 0);
	// addi r7,r31,16
	ctx.r7.s64 = ctx.r31.s64 + 16;
	// ld r4,8(r9)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r9.u32 + 8);
	// addi r6,r31,32
	ctx.r6.s64 = ctx.r31.s64 + 32;
	// std r28,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r28.u64);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// std r10,8(r11)
	REX_STORE_U64(ctx.r11.u32 + 8, ctx.r10.u64);
	// ld r9,0(r8)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r8.u32 + 0);
	// std r5,0(r7)
	REX_STORE_U64(ctx.r7.u32 + 0, ctx.r5.u64);
	// ld r8,8(r8)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r8.u32 + 8);
	// std r4,8(r7)
	REX_STORE_U64(ctx.r7.u32 + 8, ctx.r4.u64);
	// lhz r7,58(r30)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r30.u32 + 58);
	// std r9,0(r6)
	REX_STORE_U64(ctx.r6.u32 + 0, ctx.r9.u64);
	// extsh r4,r7
	ctx.r4.s64 = ctx.r7.s16;
	// std r8,8(r6)
	REX_STORE_U64(ctx.r6.u32 + 8, ctx.r8.u64);
	// bl 0x82731da0
	ctx.lr = 0x8241C2D8;
	sub_82731DA0(ctx, base);
	// lhz r6,56(r30)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r30.u32 + 56);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// extsh r4,r6
	ctx.r4.s64 = ctx.r6.s16;
	// bl 0x82731d40
	ctx.lr = 0x8241C2E8;
	sub_82731D40(ctx, base);
	// lhz r5,54(r30)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r30.u32 + 54);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// extsh r4,r5
	ctx.r4.s64 = ctx.r5.s16;
	// bl 0x82731e00
	ctx.lr = 0x8241C2F8;
	sub_82731E00(ctx, base);
	// lhz r4,52(r30)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r30.u32 + 52);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// extsh r4,r4
	ctx.r4.s64 = ctx.r4.s16;
	// bl 0x82731d40
	ctx.lr = 0x8241C308;
	sub_82731D40(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// rlwinm r10,r29,11,0,20
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 11) & 0xFFFFF800;
	// addi r11,r11,-3952
	ctx.r11.s64 = ctx.r11.s64 + -3952;
	// addi r11,r11,64
	ctx.r11.s64 = ctx.r11.s64 + 64;
	// add r9,r10,r11
	ctx.r9.u64 = ctx.r10.u64 + ctx.r11.u64;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
loc_8241C328:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x8241c328
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8241C328;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82426398) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x824263A0;
	__savegprlr_23(ctx, base);
	// stfd f31,-88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -88, ctx.f31.u64);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mulli r31,r26,592
	ctx.r31.s64 = static_cast<i64>(ctx.r26.u64 * static_cast<u64>(592));
	// lfs f31,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// addi r11,r11,15168
	ctx.r11.s64 = ctx.r11.s64 + 15168;
	// mulli r10,r26,156
	ctx.r10.s64 = static_cast<i64>(ctx.r26.u64 * static_cast<u64>(156));
	// add r23,r10,r11
	ctx.r23.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lis r24,-31997
	ctx.r24.s64 = -2096955392;
	// addi r30,r11,6424
	ctx.r30.s64 = ctx.r11.s64 + 6424;
	// addi r6,r30,372
	ctx.r6.s64 = ctx.r30.s64 + 372;
	// addi r7,r30,376
	ctx.r7.s64 = ctx.r30.s64 + 376;
	// lfs f0,14864(r24)
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 14864);
	ctx.f0.f64 = f64(temp.f32);
	// addi r8,r30,380
	ctx.r8.s64 = ctx.r30.s64 + 380;
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// add r28,r31,r6
	ctx.r28.u64 = ctx.r31.u64 + ctx.r6.u64;
	// add r29,r31,r7
	ctx.r29.u64 = ctx.r31.u64 + ctx.r7.u64;
	// add r27,r31,r8
	ctx.r27.u64 = ctx.r31.u64 + ctx.r8.u64;
	// addi r9,r30,388
	ctx.r9.s64 = ctx.r30.s64 + 388;
	// addi r10,r30,392
	ctx.r10.s64 = ctx.r30.s64 + 392;
	// lfs f13,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// addi r11,r30,396
	ctx.r11.s64 = ctx.r30.s64 + 396;
	// lfs f12,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f11,0(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// beq cr6,0x82426438
	if (cr6.eq) goto loc_82426438;
	// lfsx f10,r31,r9
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r9.u32);
	ctx.f10.f64 = f64(temp.f32);
	// lfsx f9,r31,r10
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r10.u32);
	ctx.f9.f64 = f64(temp.f32);
	// fmadds f7,f13,f0,f10
	ctx.f7.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f0.f64, ctx.f10.f64)));
	// lfsx f8,r31,r11
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r11.u32);
	ctx.f8.f64 = f64(temp.f32);
	// fmadds f6,f12,f0,f9
	ctx.f6.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f0.f64, ctx.f9.f64)));
	// fmadds f5,f11,f0,f8
	ctx.f5.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f0.f64, ctx.f8.f64)));
	// stfsx f7,r31,r9
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + ctx.r9.u32, temp.u32);
	// stfsx f6,r31,r10
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + ctx.r10.u32, temp.u32);
	// stfsx f5,r31,r11
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + ctx.r11.u32, temp.u32);
	// b 0x8242645c
	goto loc_8242645C;
loc_82426438:
	// lfsx f4,r31,r9
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r9.u32);
	ctx.f4.f64 = f64(temp.f32);
	// lfsx f3,r31,r10
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r10.u32);
	ctx.f3.f64 = f64(temp.f32);
	// fadds f1,f13,f4
	ctx.f1.f64 = f64(f32(ctx.f13.f64 + ctx.f4.f64));
	// lfsx f2,r31,r11
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r11.u32);
	ctx.f2.f64 = f64(temp.f32);
	// fadds f10,f12,f3
	ctx.f10.f64 = f64(f32(ctx.f12.f64 + ctx.f3.f64));
	// fadds f9,f11,f2
	ctx.f9.f64 = f64(f32(ctx.f11.f64 + ctx.f2.f64));
	// stfsx f1,r31,r9
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + ctx.r9.u32, temp.u32);
	// stfsx f10,r31,r10
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + ctx.r10.u32, temp.u32);
	// stfsx f9,r31,r11
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + ctx.r11.u32, temp.u32);
loc_8242645C:
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// beq cr6,0x8242648c
	if (cr6.eq) goto loc_8242648C;
	// lfs f8,4(r23)
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + 4);
	ctx.f8.f64 = f64(temp.f32);
	// lfs f7,8(r23)
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + 8);
	ctx.f7.f64 = f64(temp.f32);
	// fmadds f6,f13,f0,f8
	ctx.f6.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f0.f64, ctx.f8.f64)));
	// lfs f5,12(r23)
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + 12);
	ctx.f5.f64 = f64(temp.f32);
	// fmadds f4,f12,f0,f7
	ctx.f4.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f0.f64, ctx.f7.f64)));
	// fmadds f3,f11,f0,f5
	ctx.f3.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f0.f64, ctx.f5.f64)));
	// stfs f6,4(r23)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r23.u32 + 4, temp.u32);
	// stfs f4,8(r23)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r23.u32 + 8, temp.u32);
	// stfs f3,12(r23)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r23.u32 + 12, temp.u32);
	// b 0x824264b0
	goto loc_824264B0;
loc_8242648C:
	// lfs f2,4(r23)
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + 4);
	ctx.f2.f64 = f64(temp.f32);
	// fadds f0,f2,f13
	ctx.f0.f64 = f64(f32(ctx.f2.f64 + ctx.f13.f64));
	// lfs f1,8(r23)
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + 8);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f13,12(r23)
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + 12);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f12,f1,f12
	ctx.f12.f64 = f64(f32(ctx.f1.f64 + ctx.f12.f64));
	// fadds f11,f13,f11
	ctx.f11.f64 = f64(f32(ctx.f13.f64 + ctx.f11.f64));
	// stfs f0,4(r23)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r23.u32 + 4, temp.u32);
	// stfs f12,8(r23)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r23.u32 + 8, temp.u32);
	// stfs f11,12(r23)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r23.u32 + 12, temp.u32);
loc_824264B0:
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x82427b10
	ctx.lr = 0x824264B8;
	sub_82427B10(ctx, base);
	// lfs f10,8(r23)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + 8);
	ctx.f10.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f10
	cr6.Compare(ctx.f1.f64, ctx.f10.f64);
	// blt cr6,0x824264d0
	if (cr6.lt) goto loc_824264D0;
	// bso cr6,0x824264d0
	if (cr6.so) goto loc_824264D0;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x82427c70
	ctx.lr = 0x824264D0;
	sub_82427C70(ctx, base);
loc_824264D0:
	// addi r11,r30,344
	ctx.r11.s64 = ctx.r30.s64 + 344;
	// lfs f2,14864(r24)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 14864);
	ctx.f2.f64 = f64(temp.f32);
	// fcmpu cr6,f2,f31
	cr6.Compare(ctx.f2.f64, ctx.f31.f64);
	// add r26,r31,r11
	ctx.r26.u64 = ctx.r31.u64 + ctx.r11.u64;
	// beq cr6,0x82426550
	if (cr6.eq) goto loc_82426550;
	// addi r25,r30,352
	ctx.r25.s64 = ctx.r30.s64 + 352;
	// lfs f9,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f8,0(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// fnmsubs f7,f8,f2,f9
	ctx.f7.f64 = f64(f32(-std::fma(ctx.f8.f64, ctx.f2.f64, -ctx.f9.f64)));
	// stfs f7,0(r29)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r29.u32 + 0, temp.u32);
	// lfsx f1,r31,r25
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r25.u32);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82a012b0
	ctx.lr = 0x82426500;
	sub_82A012B0(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// addi r11,r30,356
	ctx.r11.s64 = ctx.r30.s64 + 356;
	// lfs f2,14864(r24)
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 14864);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f6,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f6.f64 = f64(temp.f32);
	// lfsx f1,r31,r25
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r25.u32);
	ctx.f1.f64 = f64(temp.f32);
	// lfsx f5,r31,r11
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r11.u32);
	ctx.f5.f64 = f64(temp.f32);
	// fmuls f4,f5,f2
	ctx.f4.f64 = f64(f32(ctx.f5.f64 * ctx.f2.f64));
	// frsp f3,f0
	ctx.f3.f64 = f64(f32(ctx.f0.f64));
	// fmsubs f0,f3,f6,f4
	ctx.f0.f64 = f64(f32(std::fma(ctx.f3.f64, ctx.f6.f64, -ctx.f4.f64)));
	// stfs f0,0(r28)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r28.u32 + 0, temp.u32);
	// bl 0x82a012b0
	ctx.lr = 0x8242652C;
	sub_82A012B0(ctx, base);
	// addi r10,r30,364
	ctx.r10.s64 = ctx.r30.s64 + 364;
	// lfs f0,14864(r24)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 14864);
	ctx.f0.f64 = f64(temp.f32);
	// frsp f10,f1
	ctx.f10.f64 = f64(f32(ctx.f1.f64));
	// lfs f13,0(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// lfsx f12,r31,r10
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r10.u32);
	ctx.f12.f64 = f64(temp.f32);
	// fmuls f11,f12,f0
	ctx.f11.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// fmsubs f9,f10,f13,f11
	ctx.f9.f64 = f64(f32(std::fma(ctx.f10.f64, ctx.f13.f64, -ctx.f11.f64)));
	// stfs f9,0(r27)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r27.u32 + 0, temp.u32);
	// b 0x82426590
	goto loc_82426590;
loc_82426550:
	// addi r9,r30,352
	ctx.r9.s64 = ctx.r30.s64 + 352;
	// lfs f7,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f7.f64 = f64(temp.f32);
	// addi r8,r30,356
	ctx.r8.s64 = ctx.r30.s64 + 356;
	// lfs f8,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// addi r7,r30,364
	ctx.r7.s64 = ctx.r30.s64 + 364;
	// lfs f6,0(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 0);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f3,0(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 0);
	ctx.f3.f64 = f64(temp.f32);
	// fsubs f2,f8,f3
	ctx.f2.f64 = f64(f32(ctx.f8.f64 - ctx.f3.f64));
	// stfs f2,0(r29)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r29.u32 + 0, temp.u32);
	// lfsx f0,r31,r9
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r9.u32);
	ctx.f0.f64 = f64(temp.f32);
	// lfsx f5,r31,r8
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r8.u32);
	ctx.f5.f64 = f64(temp.f32);
	// lfsx f4,r31,r7
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r7.u32);
	ctx.f4.f64 = f64(temp.f32);
	// fmsubs f1,f0,f7,f5
	ctx.f1.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f7.f64, -ctx.f5.f64)));
	// fmsubs f0,f0,f6,f4
	ctx.f0.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f6.f64, -ctx.f4.f64)));
	// stfs f1,0(r28)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r28.u32 + 0, temp.u32);
	// stfs f0,0(r27)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r27.u32 + 0, temp.u32);
loc_82426590:
	// lbz r6,74(r23)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r23.u32 + 74);
	// cmplwi cr6,r6,2
	cr6.Compare<u32>(ctx.r6.u32, 2, xer);
	// bne cr6,0x824265c4
	if (!cr6.eq) goto loc_824265C4;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f13,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// bge cr6,0x824265c4
	if (!cr6.lt) goto loc_824265C4;
	// addi r4,r30,348
	ctx.r4.s64 = ctx.r30.s64 + 348;
	// li r5,3
	ctx.r5.s64 = 3;
	// lfsx f12,r31,r4
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r4.u32);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,0(r26)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r26.u32 + 0, temp.u32);
	// stb r5,74(r23)
	REX_STORE_U8(ctx.r23.u32 + 74, ctx.r5.u8);
loc_824265C4:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// lfd f31,-88(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -88);
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8243D480) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,-16536
	ctx.r11.s64 = ctx.r11.s64 + -16536;
	// lhz r10,58(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 58);
	// lhz r8,60(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 60);
	// rotlwi r9,r10,16
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r10.u32, 16);
	// or r10,r8,r9
	ctx.r10.u64 = ctx.r8.u64 | ctx.r9.u64;
	// cmplw cr6,r3,r10
	cr6.Compare<u32>(ctx.r3.u32, ctx.r10.u32, xer);
	// bge cr6,0x8243d4b8
	if (!cr6.lt) goto loc_8243D4B8;
	// addi r7,r11,62
	ctx.r7.s64 = ctx.r11.s64 + 62;
	// rlwinm r11,r3,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 1) & 0xFFFFFFFE;
	// add r6,r3,r11
	ctx.r6.u64 = ctx.r3.u64 + ctx.r11.u64;
	// rlwinm r5,r6,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// ldx r3,r5,r7
	ctx.r3.u64 = REX_LOAD_U64(ctx.r5.u32 + ctx.r7.u32);
	// blr 
	return;
loc_8243D4B8:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8243DDC8) {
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
	// lis r11,-32227
	ctx.r11.s64 = -2112028672;
	// li r31,0
	ctx.r31.s64 = 0;
	// lwz r11,22500(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 22500);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8243DDEC;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r5,r11,-16536
	ctx.r5.s64 = ctx.r11.s64 + -16536;
	// addi r3,r5,271
	ctx.r3.s64 = ctx.r5.s64 + 271;
	// bl 0x82433230
	ctx.lr = 0x8243DE00;
	sub_82433230(ctx, base);
	// cmplwi cr6,r3,2
	cr6.Compare<u32>(ctx.r3.u32, 2, xer);
	// bge cr6,0x8243de4c
	if (!cr6.lt) goto loc_8243DE4C;
	// rlwinm r10,r3,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r5,291
	ctx.r9.s64 = ctx.r5.s64 + 291;
	// lwzx r8,r10,r9
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x8243de34
	if (cr6.eq) goto loc_8243DE34;
	// li r3,1
	ctx.r3.s64 = 1;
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
loc_8243DE34:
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
loc_8243DE4C:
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

DEFINE_REX_FUNC(sub_82445300) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x82445308;
	__savegprlr_25(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r3,0(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// cmpwi cr6,r3,-1
	cr6.Compare<i32>(ctx.r3.s32, -1, xer);
	// beq cr6,0x824457d0
	if (cr6.eq) goto loc_824457D0;
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82b5e00c
	ctx.lr = 0x82445328;
	__imp__XNotifyGetNext(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x824457d0
	if (cr6.eq) goto loc_824457D0;
	// lis r11,512
	ctx.r11.s64 = 33554432;
	// ori r10,r11,10
	ctx.r10.u64 = ctx.r11.u64 | 10;
	// lwz r11,84(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bgt cr6,0x82445798
	if (cr6.gt) goto loc_82445798;
	// beq cr6,0x82445780
	if (cr6.eq) goto loc_82445780;
	// cmplwi cr6,r11,14
	cr6.Compare<u32>(ctx.r11.u32, 14, xer);
	// bgt cr6,0x824455c0
	if (cr6.gt) goto loc_824455C0;
	// beq cr6,0x8244557c
	if (cr6.eq) goto loc_8244557C;
	// cmplwi cr6,r11,9
	cr6.Compare<u32>(ctx.r11.u32, 9, xer);
	// beq cr6,0x82445514
	if (cr6.eq) goto loc_82445514;
	// cmplwi cr6,r11,10
	cr6.Compare<u32>(ctx.r11.u32, 10, xer);
	// bne cr6,0x824457d0
	if (!cr6.eq) goto loc_824457D0;
	// lis r27,-32025
	ctx.r27.s64 = -2098790400;
	// li r25,0
	ctx.r25.s64 = 0;
	// li r29,4
	ctx.r29.s64 = 4;
	// mr r30,r25
	ctx.r30.u64 = ctx.r25.u64;
	// lwz r11,-5104(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + -5104);
	// addi r28,r11,4336
	ctx.r28.s64 = ctx.r11.s64 + 4336;
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,-5424
	ctx.r11.s64 = ctx.r11.s64 + -5424;
	// lwz r26,44(r28)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r28.u32 + 44);
	// addi r31,r11,32
	ctx.r31.s64 = ctx.r11.s64 + 32;
loc_8244538C:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8278fdc8
	ctx.lr = 0x82445394;
	sub_8278FDC8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x824453e8
	if (!cr6.eq) goto loc_824453E8;
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824453f4
	if (cr6.eq) goto loc_824453F4;
	// rotlwi r11,r10,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r10.u32, 0);
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// beq cr6,0x824453bc
	if (cr6.eq) goto loc_824453BC;
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// bne cr6,0x824453d8
	if (!cr6.eq) goto loc_824453D8;
loc_824453BC:
	// addi r3,r31,-28
	ctx.r3.s64 = ctx.r31.s64 + -28;
	// bl 0x82792008
	ctx.lr = 0x824453C4;
	sub_82792008(ctx, base);
	// lwz r3,-32(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + -32);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x824453d8
	if (cr6.eq) goto loc_824453D8;
	// bl 0x8278f600
	ctx.lr = 0x824453D4;
	sub_8278F600(ctx, base);
	// stw r25,-32(r31)
	REX_STORE_U32(ctx.r31.u32 + -32, ctx.r25.u32);
loc_824453D8:
	// stw r25,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r25.u32);
	// stw r25,80(r31)
	REX_STORE_U32(ctx.r31.u32 + 80, ctx.r25.u32);
	// stw r25,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r25.u32);
	// b 0x824453fc
	goto loc_824453FC;
loc_824453E8:
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// bne cr6,0x824453fc
	if (!cr6.eq) goto loc_824453FC;
loc_824453F4:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8244b778
	ctx.lr = 0x824453FC;
	sub_8244B778(ctx, base);
loc_824453FC:
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r31,r31,120
	ctx.r31.s64 = ctx.r31.s64 + 120;
	// cmplwi cr6,r29,0
	cr6.Compare<u32>(ctx.r29.u32, 0, xer);
	// bne cr6,0x8244538c
	if (!cr6.eq) goto loc_8244538C;
	// cmplwi cr6,r26,4
	cr6.Compare<u32>(ctx.r26.u32, 4, xer);
	// bge cr6,0x82445438
	if (!cr6.lt) goto loc_82445438;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x8278fdc8
	ctx.lr = 0x82445420;
	sub_8278FDC8(ctx, base);
	// cmpwi cr6,r3,2
	cr6.Compare<i32>(ctx.r3.s32, 2, xer);
	// beq cr6,0x82445438
	if (cr6.eq) goto loc_82445438;
	// lwz r11,-5104(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + -5104);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,4336
	ctx.r3.s64 = ctx.r11.s64 + 4336;
	// bl 0x824459c8
	ctx.lr = 0x82445438;
	sub_824459C8(ctx, base);
loc_82445438:
	// lwz r11,-5104(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + -5104);
	// lwz r8,16(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// lwz r11,48(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 48);
	// cmpwi cr6,r8,2
	cr6.Compare<i32>(ctx.r8.s32, 2, xer);
	// beq cr6,0x824454b4
	if (cr6.eq) goto loc_824454B4;
	// cmplwi cr6,r26,4
	cr6.Compare<u32>(ctx.r26.u32, 4, xer);
	// blt cr6,0x824454b4
	if (cr6.lt) goto loc_824454B4;
	// cmplwi cr6,r11,4
	cr6.Compare<u32>(ctx.r11.u32, 4, xer);
	// blt cr6,0x824454b4
	if (cr6.lt) goto loc_824454B4;
	// mr r31,r25
	ctx.r31.u64 = ctx.r25.u64;
	// li r29,1
	ctx.r29.s64 = 1;
loc_82445464:
	// lwz r6,80(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// slw r7,r29,r31
	ctx.r7.u64 = ctx.r31.u8 & 0x20 ? 0 : (ctx.r29.u32 << (ctx.r31.u8 & 0x3F));
	// and r5,r7,r6
	ctx.r5.u64 = ctx.r7.u64 & ctx.r6.u64;
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x824454a8
	if (cr6.eq) goto loc_824454A8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8278fdc8
	ctx.lr = 0x82445480;
	sub_8278FDC8(ctx, base);
	// cmpwi cr6,r3,2
	cr6.Compare<i32>(ctx.r3.s32, 2, xer);
	// bne cr6,0x824454a8
	if (!cr6.eq) goto loc_824454A8;
	// addi r4,r1,88
	ctx.r4.s64 = ctx.r1.s64 + 88;
	// lwz r11,-5104(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + -5104);
	// stw r31,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r3,r11,4336
	ctx.r3.s64 = ctx.r11.s64 + 4336;
	// lwz r4,0(r4)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// bl 0x82445878
	ctx.lr = 0x824454A0;
	sub_82445878(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x824454b4
	if (!cr6.eq) goto loc_824454B4;
loc_824454A8:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmplwi cr6,r31,4
	cr6.Compare<u32>(ctx.r31.u32, 4, xer);
	// blt cr6,0x82445464
	if (cr6.lt) goto loc_82445464;
loc_824454B4:
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// mr r31,r25
	ctx.r31.u64 = ctx.r25.u64;
	// addi r28,r11,-4944
	ctx.r28.s64 = ctx.r11.s64 + -4944;
	// li r30,4
	ctx.r30.s64 = 4;
	// mr r29,r28
	ctx.r29.u64 = ctx.r28.u64;
loc_824454C8:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8278fdc8
	ctx.lr = 0x824454D0;
	sub_8278FDC8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x824454e8
	if (cr6.eq) goto loc_824454E8;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82445088
	ctx.lr = 0x824454E4;
	sub_82445088(ctx, base);
	// b 0x824454f8
	goto loc_824454F8;
loc_824454E8:
	// cmplwi cr6,r31,4
	cr6.Compare<u32>(ctx.r31.u32, 4, xer);
	// bge cr6,0x824454f8
	if (!cr6.lt) goto loc_824454F8;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8244f2d0
	ctx.lr = 0x824454F8;
	sub_8244F2D0(ctx, base);
loc_824454F8:
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// addi r29,r29,96
	ctx.r29.s64 = ctx.r29.s64 + 96;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// bne cr6,0x824454c8
	if (!cr6.eq) goto loc_824454C8;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_82445514:
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lis r10,-31988
	ctx.r10.s64 = -2096365568;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// stw r11,7340(r10)
	REX_STORE_U32(ctx.r10.u32 + 7340, ctx.r11.u32);
	// bne cr6,0x824457d0
	if (!cr6.eq) goto loc_824457D0;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// addi r29,r11,4336
	ctx.r29.s64 = ctx.r11.s64 + 4336;
	// lwz r3,44(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 44);
	// cmplwi cr6,r3,4
	cr6.Compare<u32>(ctx.r3.u32, 4, xer);
	// bge cr6,0x824457d0
	if (!cr6.lt) goto loc_824457D0;
	// addi r31,r29,100
	ctx.r31.s64 = ctx.r29.s64 + 100;
	// li r30,10
	ctx.r30.s64 = 10;
loc_82445548:
	// addi r5,r31,4
	ctx.r5.s64 = ctx.r31.s64 + 4;
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r3,44(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 44);
	// bl 0x8278fdd0
	ctx.lr = 0x82445558;
	sub_8278FDD0(ctx, base);
	// cntlzw r11,r3
	ctx.r11.u64 = ctx.r3.u32 == 0 ? 32 : __builtin_clz(ctx.r3.u32);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// rlwinm r10,r11,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// addi r31,r31,12
	ctx.r31.s64 = ctx.r31.s64 + 12;
	// bne cr6,0x82445548
	if (!cr6.eq) goto loc_82445548;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_8244557C:
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r30,r11,-4944
	ctx.r30.s64 = ctx.r11.s64 + -4944;
	// li r29,1
	ctx.r29.s64 = 1;
loc_8244558C:
	// lwz r8,80(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// slw r9,r29,r31
	ctx.r9.u64 = ctx.r31.u8 & 0x20 ? 0 : (ctx.r29.u32 << (ctx.r31.u8 & 0x3F));
	// and r7,r9,r8
	ctx.r7.u64 = ctx.r9.u64 & ctx.r8.u64;
	// cmplwi cr6,r7,0
	cr6.Compare<u32>(ctx.r7.u32, 0, xer);
	// beq cr6,0x824455ac
	if (cr6.eq) goto loc_824455AC;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82445088
	ctx.lr = 0x824455AC;
	sub_82445088(ctx, base);
loc_824455AC:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmplwi cr6,r31,4
	cr6.Compare<u32>(ctx.r31.u32, 4, xer);
	// blt cr6,0x8244558c
	if (cr6.lt) goto loc_8244558C;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_824455C0:
	// addis r11,r11,-512
	ctx.r11.s64 = ctx.r11.s64 + -33554432;
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x824456b0
	if (cr0.eq) goto loc_824456B0;
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// bne cr6,0x824457d0
	if (!cr6.eq) goto loc_824457D0;
	// lis r31,-32025
	ctx.r31.s64 = -2098790400;
	// lwz r11,-5104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -5104);
	// lwz r6,4380(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 4380);
	// cmplwi cr6,r6,4
	cr6.Compare<u32>(ctx.r6.u32, 4, xer);
	// blt cr6,0x82445604
	if (cr6.lt) goto loc_82445604;
	// lwz r4,80(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// addi r3,r11,4336
	ctx.r3.s64 = ctx.r11.s64 + 4336;
	// stw r4,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r4.u32);
	// lwz r4,0(r5)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// bl 0x82445878
	ctx.lr = 0x82445600;
	sub_82445878(ctx, base);
	// lwz r11,-5104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -5104);
loc_82445604:
	// lwz r10,4380(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4380);
	// lwz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// cmplw cr6,r3,r10
	cr6.Compare<u32>(ctx.r3.u32, ctx.r10.u32, xer);
	// bne cr6,0x824457d0
	if (!cr6.eq) goto loc_824457D0;
	// addi r4,r11,4616
	ctx.r4.s64 = ctx.r11.s64 + 4616;
	// cmplwi cr6,r3,4
	cr6.Compare<u32>(ctx.r3.u32, 4, xer);
	// bge cr6,0x824457d0
	if (!cr6.lt) goto loc_824457D0;
	// bl 0x82963790
	ctx.lr = 0x82445624;
	sub_82963790(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// bne cr6,0x824457d0
	if (!cr6.eq) goto loc_824457D0;
	// lwz r7,-5104(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + -5104);
	// lis r9,21571
	ctx.r9.s64 = 1413677056;
	// addi r3,r7,4616
	ctx.r3.s64 = ctx.r7.s64 + 4616;
	// ori r8,r9,2001
	ctx.r8.u64 = ctx.r9.u64 | 2001;
	// lwz r6,16(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// cmplw cr6,r6,r8
	cr6.Compare<u32>(ctx.r6.u32, ctx.r8.u32, xer);
	// bne cr6,0x824456a0
	if (!cr6.eq) goto loc_824456A0;
	// ld r5,32(r7)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r7.u32 + 32);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// ld r4,20(r3)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r3.u32 + 20);
	// addi r10,r1,88
	ctx.r10.s64 = ctx.r1.s64 + 88;
	// addi r8,r11,8
	ctx.r8.s64 = ctx.r11.s64 + 8;
	// std r5,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r5.u64);
	// std r4,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r4.u64);
loc_82445664:
	// lbz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// lbz r6,0(r10)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r10.u32 + 0);
	// subf. r9,r6,r9
	ctx.r9.u64 = ctx.r9.u64 - ctx.r6.u64;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// bne 0x82445684
	if (!cr0.eq) goto loc_82445684;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmpw cr6,r11,r8
	cr6.Compare<i32>(ctx.r11.s32, ctx.r8.s32, xer);
	// bne cr6,0x82445664
	if (!cr6.eq) goto loc_82445664;
loc_82445684:
	// cmpwi cr6,r9,0
	cr6.Compare<i32>(ctx.r9.s32, 0, xer);
	// bne cr6,0x824456a0
	if (!cr6.eq) goto loc_824456A0;
	// li r5,84
	ctx.r5.s64 = 84;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82a03370
	ctx.lr = 0x82445698;
	sub_82A03370(ctx, base);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_824456A0:
	// addi r3,r7,24
	ctx.r3.s64 = ctx.r7.s64 + 24;
	// bl 0x82449a48
	ctx.lr = 0x824456A8;
	sub_82449A48(ctx, base);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_824456B0:
	// lis r5,21
	ctx.r5.s64 = 1376256;
	// lwz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// ori r4,r5,4336
	ctx.r4.u64 = ctx.r5.u64 | 4336;
	// cmpw cr6,r3,r4
	cr6.Compare<i32>(ctx.r3.s32, ctx.r4.s32, xer);
	// beq cr6,0x824456e0
	if (cr6.eq) goto loc_824456E0;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// addi r3,r11,4336
	ctx.r3.s64 = ctx.r11.s64 + 4336;
	// bl 0x824459c8
	ctx.lr = 0x824456D8;
	sub_824459C8(ctx, base);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_824456E0:
	// lis r27,-32025
	ctx.r27.s64 = -2098790400;
	// lwz r11,-5104(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + -5104);
	// lwz r11,4380(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4380);
	// cmplwi cr6,r11,4
	cr6.Compare<u32>(ctx.r11.u32, 4, xer);
	// blt cr6,0x824457d0
	if (cr6.lt) goto loc_824457D0;
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// li r30,254
	ctx.r30.s64 = 254;
	// addi r11,r11,-5424
	ctx.r11.s64 = ctx.r11.s64 + -5424;
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r28,r11,32
	ctx.r28.s64 = ctx.r11.s64 + 32;
	// li r29,4
	ctx.r29.s64 = 4;
loc_8244570C:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8278fdc8
	ctx.lr = 0x82445714;
	sub_8278FDC8(ctx, base);
	// cmpwi cr6,r3,2
	cr6.Compare<i32>(ctx.r3.s32, 2, xer);
	// bne cr6,0x8244574c
	if (!cr6.eq) goto loc_8244574C;
	// cmplwi cr6,r30,4
	cr6.Compare<u32>(ctx.r30.u32, 4, xer);
	// bge cr6,0x8244572c
	if (!cr6.lt) goto loc_8244572C;
	// li r30,255
	ctx.r30.s64 = 255;
	// b 0x82445738
	goto loc_82445738;
loc_8244572C:
	// cmplwi cr6,r30,254
	cr6.Compare<u32>(ctx.r30.u32, 254, xer);
	// bne cr6,0x82445738
	if (!cr6.eq) goto loc_82445738;
	// mr r30,r31
	ctx.r30.u64 = ctx.r31.u64;
loc_82445738:
	// lwz r10,0(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// bne cr6,0x8244574c
	if (!cr6.eq) goto loc_8244574C;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8244b778
	ctx.lr = 0x8244574C;
	sub_8244B778(ctx, base);
loc_8244574C:
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// addi r28,r28,120
	ctx.r28.s64 = ctx.r28.s64 + 120;
	// cmplwi cr6,r29,0
	cr6.Compare<u32>(ctx.r29.u32, 0, xer);
	// bne cr6,0x8244570c
	if (!cr6.eq) goto loc_8244570C;
	// cmplwi cr6,r30,4
	cr6.Compare<u32>(ctx.r30.u32, 4, xer);
	// bge cr6,0x824457d0
	if (!cr6.lt) goto loc_824457D0;
	// lwz r11,-5104(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + -5104);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r3,r11,4336
	ctx.r3.s64 = ctx.r11.s64 + 4336;
	// bl 0x82445878
	ctx.lr = 0x82445778;
	sub_82445878(ctx, base);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_82445780:
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// addi r3,r11,4700
	ctx.r3.s64 = ctx.r11.s64 + 4700;
	// bl 0x8244ab68
	ctx.lr = 0x82445790;
	sub_8244AB68(ctx, base);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_82445798:
	// lis r9,1024
	ctx.r9.s64 = 67108864;
	// ori r10,r9,3
	ctx.r10.u64 = ctx.r9.u64 | 3;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bgt cr6,0x824457d0
	if (cr6.gt) goto loc_824457D0;
	// beq cr6,0x824457c0
	if (cr6.eq) goto loc_824457C0;
	// addis r11,r11,-1024
	ctx.r11.s64 = ctx.r11.s64 + -67108864;
	// addic. r11,r11,-1
	xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x824457c0
	if (cr0.eq) goto loc_824457C0;
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// bne cr6,0x824457d0
	if (!cr6.eq) goto loc_824457D0;
loc_824457C0:
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// addi r3,r11,4564
	ctx.r3.s64 = ctx.r11.s64 + 4564;
	// bl 0x8244aa60
	ctx.lr = 0x824457D0;
	sub_8244AA60(ctx, base);
loc_824457D0:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82494738) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de0
	ctx.lr = 0x82494740;
	__savegprlr_22(ctx, base);
	// stwu r1,-336(r1)
	ea = -336 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// std r5,368(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 368, ctx.r5.u64);
	// std r3,352(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 352, ctx.r3.u64);
	// std r7,384(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 384, ctx.r7.u64);
	// lwz r7,356(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 356);
	// std r4,360(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 360, ctx.r4.u64);
	// std r6,376(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 376, ctx.r6.u64);
	// std r8,392(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 392, ctx.r8.u64);
	// lwz r11,372(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 372);
	// cmplw cr6,r11,r7
	cr6.Compare<u32>(ctx.r11.u32, ctx.r7.u32, xer);
	// beq cr6,0x82494770
	if (cr6.eq) goto loc_82494770;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_82494770:
	// lwz r25,360(r1)
	ctx.r25.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 360);
	// lwz r10,376(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 376);
	// lwz r26,388(r1)
	ctx.r26.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 388);
	// subf r31,r25,r10
	ctx.r31.u64 = ctx.r10.u64 - ctx.r25.u64;
	// cmplw cr6,r26,r7
	cr6.Compare<u32>(ctx.r26.u32, ctx.r7.u32, xer);
	// beq cr6,0x8249478c
	if (cr6.eq) goto loc_8249478C;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8249478C:
	// lwz r24,392(r1)
	ctx.r24.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 392);
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// cmpwi cr6,r31,0
	cr6.Compare<i32>(ctx.r31.s32, 0, xer);
	// subf r8,r25,r24
	ctx.r8.u64 = ctx.r24.u64 - ctx.r25.u64;
	// mr r29,r8
	ctx.r29.u64 = ctx.r8.u64;
	// beq cr6,0x824947d4
	if (cr6.eq) goto loc_824947D4;
loc_824947A4:
	// divw r6,r29,r11
	ctx.r6.u64 = static_cast<u32>((ctx.r11.s32 && !(ctx.r29.s32 == INT32_MIN && ctx.r11.s32 == -1)) ? ctx.r29.s32 / ctx.r11.s32 : 0);
	// rotlwi r9,r29,1
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r29.u32, 1);
	// mullw r5,r6,r11
	ctx.r5.s64 = static_cast<i64>(ctx.r6.s32) * static_cast<i64>(ctx.r11.s32);
	// addi r4,r9,-1
	ctx.r4.s64 = ctx.r9.s64 + -1;
	// subf r10,r5,r29
	ctx.r10.u64 = ctx.r29.u64 - ctx.r5.u64;
	// andc r3,r11,r4
	ctx.r3.u64 = ctx.r11.u64 & ~ctx.r4.u64;
	// twllei r11,0
	if (ctx.r11.s32 == 0 || ctx.r11.u32 < 0u) ppc_trap(ctx, base, 0);
	// mr r29,r11
	ctx.r29.u64 = ctx.r11.u64;
	// twlgei r3,-1
	if (ctx.r3.s32 == -1 || ctx.r3.u32 > 4294967295u) ppc_trap(ctx, base, 0);
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// bne cr6,0x824947a4
	if (!cr6.eq) goto loc_824947A4;
loc_824947D4:
	// cmplw cr6,r26,r7
	cr6.Compare<u32>(ctx.r26.u32, ctx.r7.u32, xer);
	// beq cr6,0x824947e0
	if (cr6.eq) goto loc_824947E0;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_824947E0:
	// cmpw cr6,r29,r8
	cr6.Compare<i32>(ctx.r29.s32, ctx.r8.s32, xer);
	// bge cr6,0x82494b38
	if (!cr6.lt) goto loc_82494B38;
	// cmpwi cr6,r29,0
	cr6.Compare<i32>(ctx.r29.s32, 0, xer);
	// ble cr6,0x82494b38
	if (!cr6.gt) goto loc_82494B38;
	// lwz r27,364(r1)
	ctx.r27.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 364);
	// add r30,r25,r29
	ctx.r30.u64 = ctx.r25.u64 + ctx.r29.u64;
loc_824947F8:
	// addi r11,r1,352
	ctx.r11.s64 = ctx.r1.s64 + 352;
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// cmplw cr6,r30,r27
	cr6.Compare<u32>(ctx.r30.u32, ctx.r27.u32, xer);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r7,8(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r6,12(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// stw r8,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r8.u32);
	// stw r7,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r7.u32);
	// stw r6,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r6.u32);
	// ble cr6,0x8249482c
	if (!cr6.gt) goto loc_8249482C;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8249482C:
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// stw r30,120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, ctx.r30.u32);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// lwz r6,124(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 124);
	// cmplw cr6,r30,r6
	cr6.Compare<u32>(ctx.r30.u32, ctx.r6.u32, xer);
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r3,8(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r5,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r5.u32);
	// stw r4,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r4.u32);
	// stw r3,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r3.u32);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// blt cr6,0x82494868
	if (cr6.lt) goto loc_82494868;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_82494868:
	// lwz r28,116(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	// rlwinm r10,r30,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// add r9,r10,r28
	ctx.r9.u64 = ctx.r10.u64 + ctx.r28.u64;
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// addi r8,r1,192
	ctx.r8.s64 = ctx.r1.s64 + 192;
	// add r7,r30,r31
	ctx.r7.u64 = ctx.r30.u64 + ctx.r31.u64;
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplw cr6,r7,r6
	cr6.Compare<u32>(ctx.r7.u32, ctx.r6.u32, xer);
	// ld r23,0(r9)
	ctx.r23.u64 = REX_LOAD_U64(ctx.r9.u32 + 0);
	// lwz r3,8(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// ld r9,8(r9)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r9.u32 + 8);
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r5,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r5.u32);
	// stw r4,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r4.u32);
	// std r23,0(r8)
	REX_STORE_U64(ctx.r8.u32 + 0, ctx.r23.u64);
	// stw r3,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r3.u32);
	// std r9,8(r8)
	REX_STORE_U64(ctx.r8.u32 + 8, ctx.r9.u64);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// ble cr6,0x824948c0
	if (!cr6.gt) goto loc_824948C0;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_824948C0:
	// lwz r10,212(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// cmplw cr6,r10,r26
	cr6.Compare<u32>(ctx.r10.u32, ctx.r26.u32, xer);
	// beq cr6,0x824948d0
	if (cr6.eq) goto loc_824948D0;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_824948D0:
	// cmplw cr6,r7,r24
	cr6.Compare<u32>(ctx.r7.u32, ctx.r24.u32, xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// beq cr6,0x824948e0
	if (cr6.eq) goto loc_824948E0;
	// li r11,0
	ctx.r11.s64 = 0;
loc_824948E0:
	// clrlwi r8,r11,24
	ctx.r8.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// beq cr6,0x824948f4
	if (cr6.eq) goto loc_824948F4;
	// addi r3,r1,352
	ctx.r3.s64 = ctx.r1.s64 + 352;
	// b 0x82494904
	goto loc_82494904;
loc_824948F4:
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r1,224
	ctx.r3.s64 = ctx.r1.s64 + 224;
	// bl 0x8244f268
	ctx.lr = 0x82494904;
	sub_8244F268(ctx, base);
loc_82494904:
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// lwz r6,4(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// lwz r5,8(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// lwz r4,12(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// stw r7,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r6,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r6.u32);
	// stw r5,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r5.u32);
	// stw r4,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r4.u32);
loc_82494928:
	// lwz r6,100(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// cmplw cr6,r6,r28
	cr6.Compare<u32>(ctx.r6.u32, ctx.r28.u32, xer);
	// beq cr6,0x82494938
	if (cr6.eq) goto loc_82494938;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_82494938:
	// lwz r7,104(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplw cr6,r7,r30
	cr6.Compare<u32>(ctx.r7.u32, ctx.r30.u32, xer);
	// beq cr6,0x8249494c
	if (cr6.eq) goto loc_8249494C;
	// li r11,0
	ctx.r11.s64 = 0;
loc_8249494C:
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// cntlzw r10,r11
	ctx.r10.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r5,r10,27,31,31
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x82494af4
	if (cr6.eq) goto loc_82494AF4;
	// lwz r5,108(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	// cmplw cr6,r7,r5
	cr6.Compare<u32>(ctx.r7.u32, ctx.r5.u32, xer);
	// blt cr6,0x82494970
	if (cr6.lt) goto loc_82494970;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_82494970:
	// lwz r11,88(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// rlwinm r10,r7,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 4) & 0xFFFFFFF0;
	// lwz r4,92(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// add r8,r10,r6
	ctx.r8.u64 = ctx.r10.u64 + ctx.r6.u64;
	// cmplw cr6,r11,r4
	cr6.Compare<u32>(ctx.r11.u32, ctx.r4.u32, xer);
	// blt cr6,0x8249498c
	if (cr6.lt) goto loc_8249498C;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_8249498C:
	// lwz r10,84(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// ld r3,0(r8)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r8.u32 + 0);
	// cmplw cr6,r26,r6
	cr6.Compare<u32>(ctx.r26.u32, ctx.r6.u32, xer);
	// add r9,r11,r10
	ctx.r9.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r23,4(r11)
	ctx.r23.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r22,8(r11)
	ctx.r22.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// ld r3,8(r8)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r8.u32 + 8);
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r4,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r4.u32);
	// stw r23,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r23.u32);
	// stw r22,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r22.u32);
	// std r3,8(r9)
	REX_STORE_U64(ctx.r9.u32 + 8, ctx.r3.u64);
	// stw r11,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
	// beq cr6,0x824949dc
	if (cr6.eq) goto loc_824949DC;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_824949DC:
	// subf r11,r7,r24
	ctx.r11.u64 = ctx.r24.u64 - ctx.r7.u64;
	// cmpw cr6,r31,r11
	cr6.Compare<i32>(ctx.r31.s32, ctx.r11.s32, xer);
	// bge cr6,0x82494a54
	if (!cr6.lt) goto loc_82494A54;
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// add r9,r7,r31
	ctx.r9.u64 = ctx.r7.u64 + ctx.r31.u64;
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// cmplw cr6,r9,r5
	cr6.Compare<u32>(ctx.r9.u32, ctx.r5.u32, xer);
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r6,8(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r5,12(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// stw r7,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r7.u32);
	// stw r6,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r6.u32);
	// stw r5,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r5.u32);
	// ble cr6,0x82494a20
	if (!cr6.gt) goto loc_82494A20;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_82494A20:
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// stw r9,152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 152, ctx.r9.u32);
	// addi r10,r1,160
	ctx.r10.s64 = ctx.r1.s64 + 160;
	// addi r9,r1,160
	ctx.r9.s64 = ctx.r1.s64 + 160;
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r3,4(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r8,8(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r7,12(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r4,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r4.u32);
	// stw r3,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r3.u32);
	// stw r8,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r8.u32);
	// stw r7,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r7.u32);
	// b 0x82494acc
	goto loc_82494ACC;
loc_82494A54:
	// cmplw cr6,r26,r6
	cr6.Compare<u32>(ctx.r26.u32, ctx.r6.u32, xer);
	// beq cr6,0x82494a60
	if (cr6.eq) goto loc_82494A60;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_82494A60:
	// subf r9,r11,r31
	ctx.r9.u64 = ctx.r31.u64 - ctx.r11.u64;
	// addi r11,r1,352
	ctx.r11.s64 = ctx.r1.s64 + 352;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// add r9,r25,r9
	ctx.r9.u64 = ctx.r25.u64 + ctx.r9.u64;
	// cmplw cr6,r9,r27
	cr6.Compare<u32>(ctx.r9.u32, ctx.r27.u32, xer);
	// lwz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r3,12(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r6,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r6.u32);
	// stw r5,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r5.u32);
	// stw r4,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r4.u32);
	// stw r3,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r3.u32);
	// ble cr6,0x82494a9c
	if (!cr6.gt) goto loc_82494A9C;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_82494A9C:
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// stw r9,136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 136, ctx.r9.u32);
	// addi r10,r1,176
	ctx.r10.s64 = ctx.r1.s64 + 176;
	// addi r9,r1,176
	ctx.r9.s64 = ctx.r1.s64 + 176;
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r6,8(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r5,12(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// stw r7,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r7.u32);
	// stw r6,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r6.u32);
	// stw r5,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r5.u32);
loc_82494ACC:
	// lwz r4,0(r9)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// lwz r3,4(r9)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// lwz r10,8(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// lwz r9,12(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
	// stw r4,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r4.u32);
	// stw r3,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r3.u32);
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// stw r9,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r9.u32);
	// b 0x82494928
	goto loc_82494928;
loc_82494AF4:
	// lwz r10,88(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r8,92(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// cmplw cr6,r10,r8
	cr6.Compare<u32>(ctx.r10.u32, ctx.r8.u32, xer);
	// blt cr6,0x82494b08
	if (cr6.lt) goto loc_82494B08;
	// twi 31,r0,22
	ppc_trap(ctx, base, 22);
loc_82494B08:
	// addi r11,r1,192
	ctx.r11.s64 = ctx.r1.s64 + 192;
	// lwz r9,84(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// cmpwi cr6,r29,0
	cr6.Compare<i32>(ctx.r29.s32, 0, xer);
	// ld r6,8(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 8);
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// std r6,8(r10)
	REX_STORE_U64(ctx.r10.u32 + 8, ctx.r6.u64);
	// bgt cr6,0x824947f8
	if (cr6.gt) goto loc_824947F8;
loc_82494B38:
	// addi r1,r1,336
	ctx.r1.s64 = ctx.r1.s64 + 336;
	// b 0x82a02e30
	__restgprlr_22(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824BB948) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x824BB950;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r5,4
	ctx.r5.s64 = 4;
	// addi r30,r31,3200
	ctx.r30.s64 = ctx.r31.s64 + 3200;
	// li r4,8260
	ctx.r4.s64 = 8260;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82791bd8
	ctx.lr = 0x824BB96C;
	sub_82791BD8(ctx, base);
	// li r5,8260
	ctx.r5.s64 = 8260;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82790270
	ctx.lr = 0x824BB97C;
	sub_82790270(ctx, base);
	// addi r29,r31,11460
	ctx.r29.s64 = ctx.r31.s64 + 11460;
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,8260
	ctx.r4.s64 = 8260;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82791bd8
	ctx.lr = 0x824BB990;
	sub_82791BD8(ctx, base);
	// li r5,8260
	ctx.r5.s64 = 8260;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82790270
	ctx.lr = 0x824BB9A0;
	sub_82790270(ctx, base);
	// addi r29,r31,3076
	ctx.r29.s64 = ctx.r31.s64 + 3076;
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,124
	ctx.r4.s64 = 124;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82791bd8
	ctx.lr = 0x824BB9B4;
	sub_82791BD8(ctx, base);
	// li r5,124
	ctx.r5.s64 = 124;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82790270
	ctx.lr = 0x824BB9C4;
	sub_82790270(ctx, base);
	// lis r9,0
	ctx.r9.s64 = 0;
	// addi r10,r31,3080
	ctx.r10.s64 = ctx.r31.s64 + 3080;
	// li r11,30
	ctx.r11.s64 = 30;
	// ori r9,r9,65535
	ctx.r9.u64 = ctx.r9.u64 | 65535;
loc_824BB9D4:
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// sth r9,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r9.u16);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x824bb9d4
	if (!cr6.eq) goto loc_824BB9D4;
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// addi r8,r31,3232
	ctx.r8.s64 = ctx.r31.s64 + 3232;
	// li r7,26
	ctx.r7.s64 = 26;
	// oris r3,r3,1024
	ctx.r3.u64 = ctx.r3.u64 | 67108864;
	// li r6,9
	ctx.r6.s64 = 9;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,10000
	ctx.r4.s64 = 10000;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// stw r3,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r3.u32);
	// addi r10,r31,5
	ctx.r10.s64 = ctx.r31.s64 + 5;
	// lwz r3,32(r8)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r8.u32 + 32);
	// ori r3,r3,128
	ctx.r3.u64 = ctx.r3.u64 | 128;
	// stw r3,32(r8)
	REX_STORE_U32(ctx.r8.u32 + 32, ctx.r3.u32);
	// lwz r8,0(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// ori r3,r8,1
	ctx.r3.u64 = ctx.r8.u64 | 1;
	// stw r3,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r3.u32);
	// sth r7,0(r31)
	REX_STORE_U16(ctx.r31.u32 + 0, ctx.r7.u16);
	// stb r6,0(r29)
	REX_STORE_U8(ctx.r29.u32 + 0, ctx.r6.u8);
	// stb r5,11456(r31)
	REX_STORE_U8(ctx.r31.u32 + 11456, ctx.r5.u8);
	// stb r11,2(r31)
	REX_STORE_U8(ctx.r31.u32 + 2, ctx.r11.u8);
	// stb r11,3(r31)
	REX_STORE_U8(ctx.r31.u32 + 3, ctx.r11.u8);
	// std r4,20168(r31)
	REX_STORE_U64(ctx.r31.u32 + 20168, ctx.r4.u64);
	// std r11,20176(r31)
	REX_STORE_U64(ctx.r31.u32 + 20176, ctx.r11.u64);
	// std r11,20184(r31)
	REX_STORE_U64(ctx.r31.u32 + 20184, ctx.r11.u64);
loc_824BBA48:
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
	// stb r11,0(r10)
	REX_STORE_U8(ctx.r10.u32 + 0, ctx.r11.u8);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// stb r11,1(r10)
	REX_STORE_U8(ctx.r10.u32 + 1, ctx.r11.u8);
	// stb r11,2(r10)
	REX_STORE_U8(ctx.r10.u32 + 2, ctx.r11.u8);
	// stb r11,3(r10)
	REX_STORE_U8(ctx.r10.u32 + 3, ctx.r11.u8);
	// cmpwi cr6,r9,255
	cr6.Compare<i32>(ctx.r9.s32, 255, xer);
	// stb r11,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r11.u8);
	// stb r8,-1(r10)
	REX_STORE_U8(ctx.r10.u32 + -1, ctx.r8.u8);
	// stb r11,5(r10)
	REX_STORE_U8(ctx.r10.u32 + 5, ctx.r11.u8);
	// stb r11,6(r10)
	REX_STORE_U8(ctx.r10.u32 + 6, ctx.r11.u8);
	// stb r11,7(r10)
	REX_STORE_U8(ctx.r10.u32 + 7, ctx.r11.u8);
	// stb r11,8(r10)
	REX_STORE_U8(ctx.r10.u32 + 8, ctx.r11.u8);
	// stb r11,9(r10)
	REX_STORE_U8(ctx.r10.u32 + 9, ctx.r11.u8);
	// addi r10,r10,12
	ctx.r10.s64 = ctx.r10.s64 + 12;
	// blt cr6,0x824bba48
	if (cr6.lt) goto loc_824BBA48;
	// addi r3,r31,19720
	ctx.r3.s64 = ctx.r31.s64 + 19720;
	// stb r11,3064(r31)
	REX_STORE_U8(ctx.r31.u32 + 3064, ctx.r11.u8);
	// stb r11,3065(r31)
	REX_STORE_U8(ctx.r31.u32 + 3065, ctx.r11.u8);
	// stb r11,3066(r31)
	REX_STORE_U8(ctx.r31.u32 + 3066, ctx.r11.u8);
	// stb r11,3067(r31)
	REX_STORE_U8(ctx.r31.u32 + 3067, ctx.r11.u8);
	// stb r11,3068(r31)
	REX_STORE_U8(ctx.r31.u32 + 3068, ctx.r11.u8);
	// stb r11,3069(r31)
	REX_STORE_U8(ctx.r31.u32 + 3069, ctx.r11.u8);
	// stb r11,3070(r31)
	REX_STORE_U8(ctx.r31.u32 + 3070, ctx.r11.u8);
	// stb r11,3071(r31)
	REX_STORE_U8(ctx.r31.u32 + 3071, ctx.r11.u8);
	// stb r11,3072(r31)
	REX_STORE_U8(ctx.r31.u32 + 3072, ctx.r11.u8);
	// stb r11,3073(r31)
	REX_STORE_U8(ctx.r31.u32 + 3073, ctx.r11.u8);
	// stb r11,3074(r31)
	REX_STORE_U8(ctx.r31.u32 + 3074, ctx.r11.u8);
	// bl 0x824c0b30
	ctx.lr = 0x824BBABC;
	sub_824C0B30(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-31985
	ctx.r10.s64 = -2096168960;
	// lwz r11,23752(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// addi r11,r11,16560
	ctx.r11.s64 = ctx.r11.s64 + 16560;
	// stw r11,21032(r10)
	REX_STORE_U32(ctx.r10.u32 + 21032, ctx.r11.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824C9658) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// cmpwi cr6,r5,0
	cr6.Compare<i32>(ctx.r5.s32, 0, xer);
	// addi r11,r11,-7728
	ctx.r11.s64 = ctx.r11.s64 + -7728;
	// bne cr6,0x824c9678
	if (!cr6.eq) goto loc_824C9678;
	// lbz r10,1(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 1);
	// clrlwi r9,r3,24
	ctx.r9.u64 = ctx.r3.u32 & 0xFF;
	// cmplw cr6,r10,r9
	cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, xer);
	// beqlr cr6
	if (cr6.eq) return;
loc_824C9678:
	// li r10,0
	ctx.r10.s64 = 0;
	// stb r3,1(r11)
	REX_STORE_U8(ctx.r11.u32 + 1, ctx.r3.u8);
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// beqlr cr6
	if (cr6.eq) return;
	// lwz r5,0(r4)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// addi r10,r11,8
	ctx.r10.s64 = ctx.r11.s64 + 8;
	// addi r9,r4,16
	ctx.r9.s64 = ctx.r4.s64 + 16;
	// addi r8,r11,24
	ctx.r8.s64 = ctx.r11.s64 + 24;
	// addi r7,r4,32
	ctx.r7.s64 = ctx.r4.s64 + 32;
	// addi r6,r11,40
	ctx.r6.s64 = ctx.r11.s64 + 40;
	// stw r5,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r5.u32);
	// lwz r3,4(r4)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
	// stw r3,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r3.u32);
	// lwz r5,8(r4)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r4.u32 + 8);
	// stw r5,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r5.u32);
	// lwz r3,12(r4)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r4.u32 + 12);
	// stw r3,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r3.u32);
	// lwz r10,0(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// stw r10,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r10.u32);
	// lwz r5,4(r9)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// stw r5,4(r8)
	REX_STORE_U32(ctx.r8.u32 + 4, ctx.r5.u32);
	// lwz r3,8(r9)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// stw r3,8(r8)
	REX_STORE_U32(ctx.r8.u32 + 8, ctx.r3.u32);
	// lwz r10,12(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
	// stw r10,12(r8)
	REX_STORE_U32(ctx.r8.u32 + 12, ctx.r10.u32);
	// lwz r9,0(r7)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// stw r9,0(r6)
	REX_STORE_U32(ctx.r6.u32 + 0, ctx.r9.u32);
	// lwz r8,4(r7)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// stw r8,4(r6)
	REX_STORE_U32(ctx.r6.u32 + 4, ctx.r8.u32);
	// lwz r5,8(r7)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r7.u32 + 8);
	// stw r5,8(r6)
	REX_STORE_U32(ctx.r6.u32 + 8, ctx.r5.u32);
	// lwz r3,12(r7)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r7.u32 + 12);
	// stw r3,12(r6)
	REX_STORE_U32(ctx.r6.u32 + 12, ctx.r3.u32);
	// lfs f0,48(r4)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 48);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,56(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 56, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_824CC948) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x824CC950;
	__savegprlr_29(ctx, base);
	// stfd f30,-48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f30.u64);
	// stfd f31,-40(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -40, ctx.f31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lfs f13,20(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 20);
	ctx.f13.f64 = f64(temp.f32);
	// addi r11,r11,-7608
	ctx.r11.s64 = ctx.r11.s64 + -7608;
	// addi r5,r11,60
	ctx.r5.s64 = ctx.r11.s64 + 60;
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r9,56(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// lwz r31,104(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// rlwinm r7,r9,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lis r9,-32251
	ctx.r9.s64 = -2113601536;
	// lbz r8,6(r10)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r10.u32 + 6);
	// add r6,r8,r10
	ctx.r6.u64 = ctx.r8.u64 + ctx.r10.u64;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lwzx r29,r7,r5
	ctx.r29.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r5.u32);
	// lfs f0,1116(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 1116);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f30,f13,f0
	ctx.f30.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// lbz r30,8(r6)
	ctx.r30.u64 = REX_LOAD_U8(ctx.r6.u32 + 8);
	// lfs f31,-400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x824cf430
	ctx.lr = 0x824CC9A8;
	sub_824CF430(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x824cf6a0
	ctx.lr = 0x824CC9B8;
	sub_824CF6A0(ctx, base);
	// li r7,1
	ctx.r7.s64 = 1;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// fmr f2,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x824cd0f0
	ctx.lr = 0x824CC9D0;
	sub_824CD0F0(ctx, base);
	// fsubs f1,f31,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = f64(f32(ctx.f31.f64 - ctx.f30.f64));
	// bl 0x824cced0
	ctx.lr = 0x824CC9D8;
	sub_824CCED0(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lfd f30,-48(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// lfd f31,-40(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -40);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824D8AA0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	// li r11,0
	ctx.r11.s64 = 0;
	// lfs f13,4(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// stw r11,40(r3)
	REX_STORE_U32(ctx.r3.u32 + 40, ctx.r11.u32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// ble cr6,0x824d8ad0
	if (!cr6.gt) goto loc_824D8AD0;
	// lfs f12,16(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 16);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// bgt cr6,0x824d8ad0
	if (cr6.gt) goto loc_824D8AD0;
	// li r11,1
	ctx.r11.s64 = 1;
	// bns cr6,0x824d8ad4
	if (!cr6.so) goto loc_824D8AD4;
loc_824D8AD0:
	// li r11,0
	ctx.r11.s64 = 0;
loc_824D8AD4:
	// clrlwi r10,r11,24
	ctx.r10.u64 = ctx.r11.u32 & 0xFF;
	// stfs f0,0(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 0, temp.u32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x824d8b04
	if (cr6.eq) goto loc_824D8B04;
	// lfs f11,8(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 8);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// fdivs f10,f13,f11
	ctx.f10.f64 = f64(f32(ctx.f13.f64 / ctx.f11.f64));
	// stfs f0,16(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 16, temp.u32);
	// stfs f10,4(r3)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r3.u32 + 4, temp.u32);
	// stfs f0,12(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 12, temp.u32);
	// blr 
	return;
loc_824D8B04:
	// stfs f0,4(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 4, temp.u32);
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,16(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 16, temp.u32);
	// stfs f0,12(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 12, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_824DECD0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// addi r12,r1,-8
	ctx.r12.s64 = ctx.r1.s64 + -8;
	// bl 0x82a03a60
	ctx.lr = 0x824DECE0;
	__savefpr_22(ctx, base);
	// stwu r1,-224(r1)
	ea = -224 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-9376(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9376);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// fmuls f0,f3,f13
	ctx.f0.f64 = f64(f32(ctx.f3.f64 * ctx.f13.f64));
	// fmuls f13,f4,f13
	ctx.f13.f64 = f64(f32(ctx.f4.f64 * ctx.f13.f64));
	// lfs f12,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f12
	cr6.Compare(ctx.f0.f64, ctx.f12.f64);
	// beq cr6,0x824defb8
	if (cr6.eq) goto loc_824DEFB8;
	// fcmpu cr6,f13,f12
	cr6.Compare(ctx.f13.f64, ctx.f12.f64);
	// beq cr6,0x824defb8
	if (cr6.eq) goto loc_824DEFB8;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// addi r10,r11,-9508
	ctx.r10.s64 = ctx.r11.s64 + -9508;
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// addi r11,r11,22928
	ctx.r11.s64 = ctx.r11.s64 + 22928;
	// li r8,0
	ctx.r8.s64 = 0;
	// lfs f12,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// li r4,36
	ctx.r4.s64 = 36;
	// fmuls f7,f8,f12
	ctx.f7.f64 = f64(f32(ctx.f8.f64 * ctx.f12.f64));
	// li r3,257
	ctx.r3.s64 = 257;
	// lfs f12,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// fsubs f5,f0,f12
	ctx.f5.f64 = f64(f32(ctx.f0.f64 - ctx.f12.f64));
	// lfs f12,-13692(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -13692);
	ctx.f12.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// fsubs f4,f13,f12
	ctx.f4.f64 = f64(f32(ctx.f13.f64 - ctx.f12.f64));
	// stw r8,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r8.u32);
	// lbz r5,119(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// sth r4,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r4.u16);
	// li r4,3
	ctx.r4.s64 = 3;
	// sth r3,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r3.u16);
	// ori r3,r5,12
	ctx.r3.u64 = ctx.r5.u64 | 12;
	// lfs f12,-9380(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -9380);
	ctx.f12.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// fctiwz f3,f7
	ctx.f3.s64 = std::isnan(ctx.f7.f64) ? i64(INT_MIN) : (ctx.f7.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f7.f64));
	// fmuls f12,f0,f12
	ctx.f12.f64 = f64(f32(ctx.f0.f64 * ctx.f12.f64));
	// stb r4,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r4.u8);
	// stb r3,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r3.u8);
	// lfs f11,-9384(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -9384);
	ctx.f11.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// fmuls f11,f13,f11
	ctx.f11.f64 = f64(f32(ctx.f13.f64 * ctx.f11.f64));
	// lfd f10,-14904(r9)
	ctx.f10.u64 = REX_LOAD_U64(ctx.r9.u32 + -14904);
	// lis r9,23
	ctx.r9.s64 = 1507328;
	// ori r6,r9,38
	ctx.r6.u64 = ctx.r9.u64 | 38;
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// stw r6,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r6.u32);
	// lfd f9,-14936(r9)
	ctx.f9.u64 = REX_LOAD_U64(ctx.r9.u32 + -14936);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// lfs f8,-10900(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -10900);
	ctx.f8.f64 = f64(temp.f32);
	// lis r9,-32234
	ctx.r9.s64 = -2112487424;
	// stfiwx f3,0,r7
	REX_STORE_U32(ctx.r7.u32, ctx.f3.u32);
	// fmuls f6,f0,f8
	ctx.f6.f64 = f64(f32(ctx.f0.f64 * ctx.f8.f64));
	// lfs f3,204(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 204);
	ctx.f3.f64 = f64(temp.f32);
	// fmuls f8,f13,f8
	ctx.f8.f64 = f64(f32(ctx.f13.f64 * ctx.f8.f64));
	// lfs f23,1712(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1712);
	ctx.f23.f64 = f64(temp.f32);
	// lfs f0,19748(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 19748);
	ctx.f0.f64 = f64(temp.f32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// fmuls f0,f5,f0
	ctx.f0.f64 = f64(f32(ctx.f5.f64 * ctx.f0.f64));
	// lfs f5,4088(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4088);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f7,-10172(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -10172);
	ctx.f7.f64 = f64(temp.f32);
	// fmuls f7,f4,f7
	ctx.f7.f64 = f64(f32(ctx.f4.f64 * ctx.f7.f64));
	// lfs f4,4388(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4388);
	ctx.f4.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// fsubs f31,f1,f6
	ctx.f31.f64 = f64(f32(ctx.f1.f64 - ctx.f6.f64));
	// stfs f31,108(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// fneg f1,f0
	ctx.f1.u64 = ctx.f0.u64 ^ 0x8000000000000000;
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f30,f13,f12
	ctx.f30.f64 = f64(f32(ctx.f13.f64 - ctx.f12.f64));
	// fsubs f29,f13,f11
	ctx.f29.f64 = f64(f32(ctx.f13.f64 - ctx.f11.f64));
	// fneg f6,f7
	ctx.f6.u64 = ctx.f7.u64 ^ 0x8000000000000000;
	// fsel f13,f30,f12,f10
	ctx.f13.f64 = ctx.f30.f64 >= 0.0 ? ctx.f12.f64 : ctx.f10.f64;
	// fsel f12,f29,f11,f10
	ctx.f12.f64 = ctx.f29.f64 >= 0.0 ? ctx.f11.f64 : ctx.f10.f64;
	// fsel f11,f1,f9,f0
	ctx.f11.f64 = ctx.f1.f64 >= 0.0 ? ctx.f9.f64 : ctx.f0.f64;
	// lfs f0,-31912(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -31912);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f30,f2,f8
	ctx.f30.f64 = f64(f32(ctx.f2.f64 - ctx.f8.f64));
	// li r10,255
	ctx.r10.s64 = 255;
	// fsel f10,f6,f9,f7
	ctx.f10.f64 = ctx.f6.f64 >= 0.0 ? ctx.f9.f64 : ctx.f7.f64;
	// stfs f30,112(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// fmuls f29,f13,f0
	ctx.f29.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// fmuls f28,f12,f0
	ctx.f28.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// fmuls f27,f11,f0
	ctx.f27.f64 = f64(f32(ctx.f11.f64 * ctx.f0.f64));
	// fmuls f26,f10,f0
	ctx.f26.f64 = f64(f32(ctx.f10.f64 * ctx.f0.f64));
	// fmadds f25,f29,f5,f31
	ctx.f25.f64 = f64(f32(std::fma(ctx.f29.f64, ctx.f5.f64, ctx.f31.f64)));
	// fmadds f24,f28,f4,f30
	ctx.f24.f64 = f64(f32(std::fma(ctx.f28.f64, ctx.f4.f64, ctx.f30.f64)));
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// cmpwi cr6,r11,255
	cr6.Compare<i32>(ctx.r11.s32, 255, xer);
	// fmadds f22,f27,f3,f25
	ctx.f22.f64 = f64(f32(std::fma(ctx.f27.f64, ctx.f3.f64, ctx.f25.f64)));
	// fmadds f23,f26,f23,f24
	ctx.f23.f64 = f64(f32(std::fma(ctx.f26.f64, ctx.f23.f64, ctx.f24.f64)));
	// bgt cr6,0x824dee4c
	if (cr6.gt) goto loc_824DEE4C;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
loc_824DEE4C:
	// stb r10,81(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 81, ctx.r10.u8);
	// cmpwi cr6,r11,255
	cr6.Compare<i32>(ctx.r11.s32, 255, xer);
	// li r10,255
	ctx.r10.s64 = 255;
	// bgt cr6,0x824dee60
	if (cr6.gt) goto loc_824DEE60;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
loc_824DEE60:
	// stb r10,82(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 82, ctx.r10.u8);
	// cmpwi cr6,r11,255
	cr6.Compare<i32>(ctx.r11.s32, 255, xer);
	// ble cr6,0x824dee70
	if (!cr6.gt) goto loc_824DEE70;
	// li r11,255
	ctx.r11.s64 = 255;
loc_824DEE70:
	// li r6,255
	ctx.r6.s64 = 255;
	// stb r11,83(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 83, ctx.r11.u8);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f29,120(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stfs f28,124(r1)
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stb r8,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r8.u8);
	// stb r6,80(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 80, ctx.r6.u8);
	// lwz r5,80(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// stw r5,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r5.u32);
	// bl 0x823bb340
	ctx.lr = 0x824DEE98;
	sub_823BB340(ctx, base);
	// lis r4,23
	ctx.r4.s64 = 1507328;
	// stfs f25,108(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f25.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f30,112(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// ori r11,r4,39
	ctx.r11.u64 = ctx.r4.u64 | 39;
	// stfs f27,120(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stfs f28,124(r1)
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// bl 0x823bb340
	ctx.lr = 0x824DEEBC;
	sub_823BB340(ctx, base);
	// lis r10,23
	ctx.r10.s64 = 1507328;
	// stfs f22,108(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f22.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f30,112(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// ori r9,r10,40
	ctx.r9.u64 = ctx.r10.u64 | 40;
	// stfs f29,120(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stfs f28,124(r1)
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stw r9,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r9.u32);
	// bl 0x823bb340
	ctx.lr = 0x824DEEE0;
	sub_823BB340(ctx, base);
	// lis r8,23
	ctx.r8.s64 = 1507328;
	// stfs f31,108(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f24,112(r1)
	temp.f32 = f32(ctx.f24.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// ori r7,r8,41
	ctx.r7.u64 = ctx.r8.u64 | 41;
	// stfs f29,120(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stfs f26,124(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stw r7,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r7.u32);
	// bl 0x823bb340
	ctx.lr = 0x824DEF04;
	sub_823BB340(ctx, base);
	// lis r6,23
	ctx.r6.s64 = 1507328;
	// stfs f25,108(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f25.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f24,112(r1)
	temp.f32 = f32(ctx.f24.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// ori r5,r6,42
	ctx.r5.u64 = ctx.r6.u64 | 42;
	// stfs f27,120(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stfs f26,124(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stw r5,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r5.u32);
	// bl 0x823bb340
	ctx.lr = 0x824DEF28;
	sub_823BB340(ctx, base);
	// lis r4,23
	ctx.r4.s64 = 1507328;
	// stfs f22,108(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f22.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f24,112(r1)
	temp.f32 = f32(ctx.f24.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// ori r11,r4,43
	ctx.r11.u64 = ctx.r4.u64 | 43;
	// stfs f29,120(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stfs f26,124(r1)
	temp.f32 = f32(ctx.f26.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// bl 0x823bb340
	ctx.lr = 0x824DEF4C;
	sub_823BB340(ctx, base);
	// lis r10,23
	ctx.r10.s64 = 1507328;
	// stfs f31,108(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f23,112(r1)
	temp.f32 = f32(ctx.f23.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// ori r9,r10,44
	ctx.r9.u64 = ctx.r10.u64 | 44;
	// stfs f29,120(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stfs f28,124(r1)
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stw r9,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r9.u32);
	// bl 0x823bb340
	ctx.lr = 0x824DEF70;
	sub_823BB340(ctx, base);
	// lis r8,23
	ctx.r8.s64 = 1507328;
	// stfs f25,108(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f25.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f23,112(r1)
	temp.f32 = f32(ctx.f23.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// ori r7,r8,45
	ctx.r7.u64 = ctx.r8.u64 | 45;
	// stfs f27,120(r1)
	temp.f32 = f32(ctx.f27.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stfs f28,124(r1)
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stw r7,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r7.u32);
	// bl 0x823bb340
	ctx.lr = 0x824DEF94;
	sub_823BB340(ctx, base);
	// lis r6,23
	ctx.r6.s64 = 1507328;
	// stfs f22,108(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f22.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// stfs f23,112(r1)
	temp.f32 = f32(ctx.f23.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// ori r5,r6,46
	ctx.r5.u64 = ctx.r6.u64 | 46;
	// stfs f29,120(r1)
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stfs f28,124(r1)
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stw r5,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r5.u32);
	// bl 0x823bb340
	ctx.lr = 0x824DEFB8;
	sub_823BB340(ctx, base);
loc_824DEFB8:
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// addi r12,r1,-8
	ctx.r12.s64 = ctx.r1.s64 + -8;
	// bl 0x82a03aac
	ctx.lr = 0x824DEFC4;
	__restfpr_22(ctx, base);
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_824F8C50) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x824F8C58;
	__savegprlr_23(ctx, base);
	// stfd f31,-88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -88, ctx.f31.u64);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// li r23,0
	ctx.r23.s64 = 0;
	// xori r10,r28,1
	ctx.r10.u64 = ctx.r28.u64 ^ 1;
	// mulli r9,r28,156
	ctx.r9.s64 = static_cast<i64>(ctx.r28.u64 * static_cast<u64>(156));
	// lfs f31,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mulli r10,r10,156
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(156));
	// addi r11,r11,15168
	ctx.r11.s64 = ctx.r11.s64 + 15168;
	// li r26,0
	ctx.r26.s64 = 0;
	// li r27,14
	ctx.r27.s64 = 14;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// add r29,r9,r11
	ctx.r29.u64 = ctx.r9.u64 + ctx.r11.u64;
	// li r25,0
	ctx.r25.s64 = 0;
	// lhz r11,50(r10)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + 50);
	// cmplwi cr6,r11,214
	cr6.Compare<u32>(ctx.r11.u32, 214, xer);
	// beq cr6,0x824f8f20
	if (cr6.eq) goto loc_824F8F20;
	// cmplwi cr6,r11,217
	cr6.Compare<u32>(ctx.r11.u32, 217, xer);
	// beq cr6,0x824f8f20
	if (cr6.eq) goto loc_824F8F20;
	// cmplwi cr6,r11,225
	cr6.Compare<u32>(ctx.r11.u32, 225, xer);
	// beq cr6,0x824f8f20
	if (cr6.eq) goto loc_824F8F20;
	// lhz r9,50(r29)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r29.u32 + 50);
	// lis r24,-32061
	ctx.r24.s64 = -2101149696;
	// cmplwi cr6,r9,3
	cr6.Compare<u32>(ctx.r9.u32, 3, xer);
	// beq cr6,0x824f8cd4
	if (cr6.eq) goto loc_824F8CD4;
	// li r4,5
	ctx.r4.s64 = 5;
	// bl 0x8250c9e0
	ctx.lr = 0x824F8CCC;
	sub_8250C9E0(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x824f8dfc
	if (cr6.eq) goto loc_824F8DFC;
loc_824F8CD4:
	// lwz r11,28(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 28);
	// addi r9,r1,92
	ctx.r9.s64 = ctx.r1.s64 + 92;
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// lfs f2,12(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 12);
	ctx.f2.f64 = f64(temp.f32);
	// addi r31,r11,16384
	ctx.r31.s64 = ctx.r11.s64 + 16384;
	// lfs f1,4(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r11,25984
	ctx.r3.s64 = ctx.r11.s64 + 25984;
	// mr r8,r31
	ctx.r8.u64 = ctx.r31.u64;
	// bl 0x82559b38
	ctx.lr = 0x824F8D00;
	sub_82559B38(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// lfs f2,12(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 12);
	ctx.f2.f64 = f64(temp.f32);
	// addi r3,r1,84
	ctx.r3.s64 = ctx.r1.s64 + 84;
	// lfs f1,4(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x8255a4a8
	ctx.lr = 0x824F8D18;
	sub_8255A4A8(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmpwi cr6,r31,0
	cr6.Compare<i32>(ctx.r31.s32, 0, xer);
	// blt cr6,0x824f8d2c
	if (cr6.lt) goto loc_824F8D2C;
	// bl 0x824f6588
	ctx.lr = 0x824F8D28;
	sub_824F6588(ctx, base);
	// b 0x824f8d30
	goto loc_824F8D30;
loc_824F8D2C:
	// li r3,0
	ctx.r3.s64 = 0;
loc_824F8D30:
	// lfs f0,80(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f0.f64 = f64(temp.f32);
	// cmpwi cr6,r30,34
	cr6.Compare<i32>(ctx.r30.s32, 34, xer);
	// lfs f13,84(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	ctx.f13.f64 = f64(temp.f32);
	// beq cr6,0x824f8d50
	if (cr6.eq) goto loc_824F8D50;
	// cmpwi cr6,r30,38
	cr6.Compare<i32>(ctx.r30.s32, 38, xer);
	// beq cr6,0x824f8d50
	if (cr6.eq) goto loc_824F8D50;
	// cmpwi cr6,r30,39
	cr6.Compare<i32>(ctx.r30.s32, 39, xer);
	// bne cr6,0x824f8d78
	if (!cr6.eq) goto loc_824F8D78;
loc_824F8D50:
	// cmpwi cr6,r3,34
	cr6.Compare<i32>(ctx.r3.s32, 34, xer);
	// beq cr6,0x824f8d68
	if (cr6.eq) goto loc_824F8D68;
	// cmpwi cr6,r3,38
	cr6.Compare<i32>(ctx.r3.s32, 38, xer);
	// beq cr6,0x824f8d68
	if (cr6.eq) goto loc_824F8D68;
	// cmpwi cr6,r3,39
	cr6.Compare<i32>(ctx.r3.s32, 39, xer);
	// bne cr6,0x824f8d78
	if (!cr6.eq) goto loc_824F8D78;
loc_824F8D68:
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bgt cr6,0x824f8dc4
	if (cr6.gt) goto loc_824F8DC4;
	// bso cr6,0x824f8dc4
	if (cr6.so) goto loc_824F8DC4;
	// li r3,0
	ctx.r3.s64 = 0;
loc_824F8D78:
	// cmpwi cr6,r30,34
	cr6.Compare<i32>(ctx.r30.s32, 34, xer);
	// beq cr6,0x824f8d90
	if (cr6.eq) goto loc_824F8D90;
	// cmpwi cr6,r30,38
	cr6.Compare<i32>(ctx.r30.s32, 38, xer);
	// beq cr6,0x824f8d90
	if (cr6.eq) goto loc_824F8D90;
	// cmpwi cr6,r30,39
	cr6.Compare<i32>(ctx.r30.s32, 39, xer);
	// bne cr6,0x824f8dc4
	if (!cr6.eq) goto loc_824F8DC4;
loc_824F8D90:
	// lwz r4,92(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// fmr f31,f0
	ctx.f31.f64 = ctx.f0.f64;
	// lwz r26,88(r1)
	ctx.r26.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// mr r25,r4
	ctx.r25.u64 = ctx.r4.u64;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// bne cr6,0x824f8db0
	if (!cr6.eq) goto loc_824F8DB0;
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x824f8df8
	goto loc_824F8DF8;
loc_824F8DB0:
	// lwz r3,-19552(r24)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r24.u32 + -19552);
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,80(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 80);
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// b 0x824f8df4
	goto loc_824F8DF4;
loc_824F8DC4:
	// cmpwi cr6,r3,34
	cr6.Compare<i32>(ctx.r3.s32, 34, xer);
	// beq cr6,0x824f8ddc
	if (cr6.eq) goto loc_824F8DDC;
	// cmpwi cr6,r3,38
	cr6.Compare<i32>(ctx.r3.s32, 38, xer);
	// beq cr6,0x824f8ddc
	if (cr6.eq) goto loc_824F8DDC;
	// cmpwi cr6,r3,39
	cr6.Compare<i32>(ctx.r3.s32, 39, xer);
	// bne cr6,0x824f8dfc
	if (!cr6.eq) goto loc_824F8DFC;
loc_824F8DDC:
	// lwz r3,-19552(r24)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r24.u32 + -19552);
	// fmr f31,f13
	ctx.f31.f64 = ctx.f13.f64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r6,0(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,84(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 84);
	// mtctr r5
	ctr.u64 = ctx.r5.u64;
loc_824F8DF4:
	// bctrl 
	ctx.lr = 0x824F8DF8;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_824F8DF8:
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
loc_824F8DFC:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lfs f0,13804(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 13804);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f31
	cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// ble cr6,0x824f8f10
	if (!cr6.gt) goto loc_824F8F10;
	// cmpwi cr6,r27,14
	cr6.Compare<i32>(ctx.r27.s32, 14, xer);
	// beq cr6,0x824f8f10
	if (cr6.eq) goto loc_824F8F10;
	// cmpwi cr6,r26,0
	cr6.Compare<i32>(ctx.r26.s32, 0, xer);
	// mr r31,r26
	ctx.r31.u64 = ctx.r26.u64;
	// bgt cr6,0x824f8e24
	if (cr6.gt) goto loc_824F8E24;
	// neg r31,r26
	ctx.r31.s64 = static_cast<i64>(-ctx.r26.u64);
loc_824F8E24:
	// cmpwi cr6,r27,12
	cr6.Compare<i32>(ctx.r27.s32, 12, xer);
	// beq cr6,0x824f8ee0
	if (cr6.eq) goto loc_824F8EE0;
	// cmplwi cr6,r25,0
	cr6.Compare<u32>(ctx.r25.u32, 0, xer);
	// beq cr6,0x824f8e54
	if (cr6.eq) goto loc_824F8E54;
	// lwz r3,-19552(r24)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r24.u32 + -19552);
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,104(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x824F8E4C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x824f8ee0
	if (!cr6.eq) goto loc_824F8EE0;
loc_824F8E54:
	// cmpwi cr6,r27,9
	cr6.Compare<i32>(ctx.r27.s32, 9, xer);
	// beq cr6,0x824f8ebc
	if (cr6.eq) goto loc_824F8EBC;
	// cmpwi cr6,r27,11
	cr6.Compare<i32>(ctx.r27.s32, 11, xer);
	// beq cr6,0x824f8ebc
	if (cr6.eq) goto loc_824F8EBC;
	// cmpwi cr6,r27,10
	cr6.Compare<i32>(ctx.r27.s32, 10, xer);
	// bne cr6,0x824f8f10
	if (!cr6.eq) goto loc_824F8F10;
	// cmpwi cr6,r31,10922
	cr6.Compare<i32>(ctx.r31.s32, 10922, xer);
	// bgt cr6,0x824f8f10
	if (cr6.gt) goto loc_824F8F10;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f13,26616(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 26616);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f31,f13
	cr6.Compare(ctx.f31.f64, ctx.f13.f64);
	// bso cr6,0x824f8e88
	if (cr6.so) goto loc_824F8E88;
	// ble cr6,0x824f8ea8
	if (!cr6.gt) goto loc_824F8EA8;
loc_824F8E88:
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lfs f0,-32480(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32480);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f31,f0
	cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// bgt cr6,0x824f8f10
	if (cr6.gt) goto loc_824F8F10;
	// bso cr6,0x824f8f10
	if (cr6.so) goto loc_824F8F10;
	// lhz r9,50(r29)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r29.u32 + 50);
	// cmplwi cr6,r9,3
	cr6.Compare<u32>(ctx.r9.u32, 3, xer);
	// beq cr6,0x824f8f10
	if (cr6.eq) goto loc_824F8F10;
loc_824F8EA8:
	// fcmpu cr6,f31,f13
	cr6.Compare(ctx.f31.f64, ctx.f13.f64);
	// bgt cr6,0x824f8ed8
	if (cr6.gt) goto loc_824F8ED8;
	// bso cr6,0x824f8ed8
	if (cr6.so) goto loc_824F8ED8;
	// li r3,214
	ctx.r3.s64 = 214;
	// b 0x824f8f00
	goto loc_824F8F00;
loc_824F8EBC:
	// cmpwi cr6,r31,10922
	cr6.Compare<i32>(ctx.r31.s32, 10922, xer);
	// bgt cr6,0x824f8f10
	if (cr6.gt) goto loc_824F8F10;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f0,26616(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 26616);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f31,f0
	cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// bgt cr6,0x824f8f10
	if (cr6.gt) goto loc_824F8F10;
	// bso cr6,0x824f8f10
	if (cr6.so) goto loc_824F8F10;
loc_824F8ED8:
	// li r3,217
	ctx.r3.s64 = 217;
	// b 0x824f8f00
	goto loc_824F8F00;
loc_824F8EE0:
	// cmpwi cr6,r31,10922
	cr6.Compare<i32>(ctx.r31.s32, 10922, xer);
	// bgt cr6,0x824f8f10
	if (cr6.gt) goto loc_824F8F10;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f0,26616(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 26616);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f31,f0
	cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// bgt cr6,0x824f8f10
	if (cr6.gt) goto loc_824F8F10;
	// bso cr6,0x824f8f10
	if (cr6.so) goto loc_824F8F10;
	// li r3,225
	ctx.r3.s64 = 225;
loc_824F8F00:
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x82504020
	ctx.lr = 0x824F8F0C;
	sub_82504020(ctx, base);
	// li r23,1
	ctx.r23.s64 = 1;
loc_824F8F10:
	// mr r3,r23
	ctx.r3.u64 = ctx.r23.u64;
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f31,-88(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -88);
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
loc_824F8F20:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f31,-88(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -88);
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82516770) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x82516778;
	__savegprlr_24(ctx, base);
	// lis r10,-31984
	ctx.r10.s64 = -2096103424;
	// mulli r8,r3,156
	ctx.r8.s64 = static_cast<i64>(ctx.r3.u64 * static_cast<u64>(156));
	// addi r10,r10,5736
	ctx.r10.s64 = ctx.r10.s64 + 5736;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// mulli r9,r3,592
	ctx.r9.s64 = static_cast<i64>(ctx.r3.u64 * static_cast<u64>(592));
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
	// addi r11,r11,6424
	ctx.r11.s64 = ctx.r11.s64 + 6424;
	// li r7,1
	ctx.r7.s64 = 1;
	// li r8,10
	ctx.r8.s64 = 10;
	// add r9,r9,r11
	ctx.r9.u64 = ctx.r9.u64 + ctx.r11.u64;
	// addi r11,r9,468
	ctx.r11.s64 = ctx.r9.s64 + 468;
	// lhz r5,50(r10)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r10.u32 + 50);
	// lhz r4,52(r10)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r10.u32 + 52);
	// addi r6,r9,38
	ctx.r6.s64 = ctx.r9.s64 + 38;
	// lbz r3,55(r10)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r10.u32 + 55);
	// lbz r31,74(r10)
	ctx.r31.u64 = REX_LOAD_U8(ctx.r10.u32 + 74);
	// lbz r30,79(r10)
	ctx.r30.u64 = REX_LOAD_U8(ctx.r10.u32 + 79);
	// lbz r29,73(r10)
	ctx.r29.u64 = REX_LOAD_U8(ctx.r10.u32 + 73);
	// lbz r28,54(r10)
	ctx.r28.u64 = REX_LOAD_U8(ctx.r10.u32 + 54);
	// lbz r27,152(r10)
	ctx.r27.u64 = REX_LOAD_U8(ctx.r10.u32 + 152);
	// lbz r26,64(r10)
	ctx.r26.u64 = REX_LOAD_U8(ctx.r10.u32 + 64);
	// lbz r25,62(r10)
	ctx.r25.u64 = REX_LOAD_U8(ctx.r10.u32 + 62);
	// lwz r24,20(r10)
	ctx.r24.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
	// addi r10,r11,20
	ctx.r10.s64 = ctx.r11.s64 + 20;
	// stb r7,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r7.u8);
	// stb r7,1(r11)
	REX_STORE_U8(ctx.r11.u32 + 1, ctx.r7.u8);
	// sth r5,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r5.u16);
	// sth r4,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r4.u16);
	// stb r3,6(r11)
	REX_STORE_U8(ctx.r11.u32 + 6, ctx.r3.u8);
	// stb r31,7(r11)
	REX_STORE_U8(ctx.r11.u32 + 7, ctx.r31.u8);
	// stb r30,8(r11)
	REX_STORE_U8(ctx.r11.u32 + 8, ctx.r30.u8);
	// stb r29,9(r11)
	REX_STORE_U8(ctx.r11.u32 + 9, ctx.r29.u8);
	// stb r28,10(r11)
	REX_STORE_U8(ctx.r11.u32 + 10, ctx.r28.u8);
	// stb r27,11(r11)
	REX_STORE_U8(ctx.r11.u32 + 11, ctx.r27.u8);
	// stb r26,12(r11)
	REX_STORE_U8(ctx.r11.u32 + 12, ctx.r26.u8);
	// stb r25,13(r11)
	REX_STORE_U8(ctx.r11.u32 + 13, ctx.r25.u8);
	// stw r24,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r24.u32);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
loc_82516810:
	// lbz r8,0(r6)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r6.u32 + 0);
	// addi r6,r6,1
	ctx.r6.s64 = ctx.r6.s64 + 1;
	// stb r8,0(r10)
	REX_STORE_U8(ctx.r10.u32 + 0, ctx.r8.u8);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// bdnz 0x82516810
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82516810;
	// addi r10,r9,70
	ctx.r10.s64 = ctx.r9.s64 + 70;
	// addi r8,r11,30
	ctx.r8.s64 = ctx.r11.s64 + 30;
	// li r7,12
	ctx.r7.s64 = 12;
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
loc_82516834:
	// lhz r7,0(r10)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r10.u32 + 0);
	// addi r10,r10,2
	ctx.r10.s64 = ctx.r10.s64 + 2;
	// sth r7,0(r8)
	REX_STORE_U16(ctx.r8.u32 + 0, ctx.r7.u16);
	// addi r8,r8,2
	ctx.r8.s64 = ctx.r8.s64 + 2;
	// bdnz 0x82516834
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82516834;
	// addi r10,r9,96
	ctx.r10.s64 = ctx.r9.s64 + 96;
	// addi r8,r11,56
	ctx.r8.s64 = ctx.r11.s64 + 56;
	// addi r7,r9,112
	ctx.r7.s64 = ctx.r9.s64 + 112;
	// addi r6,r11,72
	ctx.r6.s64 = ctx.r11.s64 + 72;
	// li r5,6
	ctx.r5.s64 = 6;
	// lwz r4,0(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r4,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r4.u32);
	// lwz r3,4(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r3,4(r8)
	REX_STORE_U32(ctx.r8.u32 + 4, ctx.r3.u32);
	// lwz r4,8(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// stw r4,8(r8)
	REX_STORE_U32(ctx.r8.u32 + 8, ctx.r4.u32);
	// lwz r3,12(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// stw r3,12(r8)
	REX_STORE_U32(ctx.r8.u32 + 12, ctx.r3.u32);
	// mtctr r5
	ctr.u64 = ctx.r5.u64;
loc_82516880:
	// lhz r10,0(r7)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r7.u32 + 0);
	// addi r7,r7,2
	ctx.r7.s64 = ctx.r7.s64 + 2;
	// sth r10,0(r6)
	REX_STORE_U16(ctx.r6.u32 + 0, ctx.r10.u16);
	// addi r6,r6,2
	ctx.r6.s64 = ctx.r6.s64 + 2;
	// bdnz 0x82516880
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82516880;
	// addi r10,r9,124
	ctx.r10.s64 = ctx.r9.s64 + 124;
	// addi r8,r11,84
	ctx.r8.s64 = ctx.r11.s64 + 84;
	// addi r7,r9,130
	ctx.r7.s64 = ctx.r9.s64 + 130;
	// addi r6,r11,90
	ctx.r6.s64 = ctx.r11.s64 + 90;
	// addi r9,r9,308
	ctx.r9.s64 = ctx.r9.s64 + 308;
	// lhz r4,0(r10)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r10.u32 + 0);
	// addi r5,r11,96
	ctx.r5.s64 = ctx.r11.s64 + 96;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// mr r9,r5
	ctx.r9.u64 = ctx.r5.u64;
	// li r5,7
	ctx.r5.s64 = 7;
	// sth r4,0(r8)
	REX_STORE_U16(ctx.r8.u32 + 0, ctx.r4.u16);
	// lhz r3,2(r10)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r10.u32 + 2);
	// sth r3,2(r8)
	REX_STORE_U16(ctx.r8.u32 + 2, ctx.r3.u16);
	// lhz r10,4(r10)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r10.u32 + 4);
	// sth r10,4(r8)
	REX_STORE_U16(ctx.r8.u32 + 4, ctx.r10.u16);
	// lbz r8,0(r7)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r7.u32 + 0);
	// stb r8,0(r6)
	REX_STORE_U8(ctx.r6.u32 + 0, ctx.r8.u8);
	// lbz r4,1(r7)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r7.u32 + 1);
	// stb r4,1(r6)
	REX_STORE_U8(ctx.r6.u32 + 1, ctx.r4.u8);
	// lbz r3,2(r7)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r7.u32 + 2);
	// stb r3,2(r6)
	REX_STORE_U8(ctx.r6.u32 + 2, ctx.r3.u8);
	// mtctr r5
	ctr.u64 = ctx.r5.u64;
loc_825168EC:
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r10,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r10.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bdnz 0x825168ec
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_825168EC;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82521018) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// li r8,-1
	ctx.r8.s64 = -1;
	// addi r11,r11,8432
	ctx.r11.s64 = ctx.r11.s64 + 8432;
	// li r10,0
	ctx.r10.s64 = 0;
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmpwi cr6,r9,0
	cr6.Compare<i32>(ctx.r9.s32, 0, xer);
	// blelr cr6
	if (!cr6.gt) return;
	// addi r11,r3,12
	ctx.r11.s64 = ctx.r3.s64 + 12;
loc_8252103C:
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmpwi cr6,r7,0
	cr6.Compare<i32>(ctx.r7.s32, 0, xer);
	// beq cr6,0x8252104c
	if (cr6.eq) goto loc_8252104C;
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
loc_8252104C:
	// cmpw cr6,r8,r4
	cr6.Compare<i32>(ctx.r8.s32, ctx.r4.s32, xer);
	// beq cr6,0x82521068
	if (cr6.eq) goto loc_82521068;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// cmpw cr6,r10,r9
	cr6.Compare<i32>(ctx.r10.s32, ctx.r9.s32, xer);
	// blt cr6,0x8252103c
	if (cr6.lt) goto loc_8252103C;
	// blr 
	return;
loc_82521068:
	// rlwinm r11,r10,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r3,r11,r3
	ctx.r3.u64 = ctx.r11.u64 + ctx.r3.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82524D30) {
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
	// bl 0x8253e3c8
	ctx.lr = 0x82524D40;
	sub_8253E3C8(ctx, base);
	// cmpwi cr6,r3,3
	cr6.Compare<i32>(ctx.r3.s32, 3, xer);
	// bne cr6,0x82524d60
	if (!cr6.eq) goto loc_82524D60;
	// li r11,4
	ctx.r11.s64 = 4;
	// stw r11,0(r5)
	REX_STORE_U32(ctx.r5.u32 + 0, ctx.r11.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_82524D60:
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r10,0(r5)
	REX_STORE_U32(ctx.r5.u32 + 0, ctx.r10.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82527420) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lis r10,-31936
	ctx.r10.s64 = -2092957696;
	// addi r10,r10,-16536
	ctx.r10.s64 = ctx.r10.s64 + -16536;
	// lbz r9,7942(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 7942);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// lbz r10,53(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 53);
	// beq cr6,0x8252746c
	if (cr6.eq) goto loc_8252746C;
	// not r8,r10
	ctx.r8.u64 = ~ctx.r10.u64;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// li r9,0
	ctx.r9.s64 = 0;
	// clrlwi r7,r8,31
	ctx.r7.u64 = ctx.r8.u32 & 0x1;
	// addi r10,r10,18176
	ctx.r10.s64 = ctx.r10.s64 + 18176;
	// lis r8,-31984
	ctx.r8.s64 = -2096103424;
	// stb r9,7942(r11)
	REX_STORE_U8(ctx.r11.u32 + 7942, ctx.r9.u8);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbzx r3,r7,r10
	ctx.r3.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r10.u32);
	// stb r9,7954(r8)
	REX_STORE_U8(ctx.r8.u32 + 7954, ctx.r9.u8);
	// stb r3,7943(r11)
	REX_STORE_U8(ctx.r11.u32 + 7943, ctx.r3.u8);
	// blr 
	return;
loc_8252746C:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r3,7943(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 7943);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8252ADF0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x8252ADF8;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lis r29,-31984
	ctx.r29.s64 = -2096103424;
	// addi r31,r11,3880
	ctx.r31.s64 = ctx.r11.s64 + 3880;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lis r30,-31984
	ctx.r30.s64 = -2096103424;
	// addi r27,r11,25264
	ctx.r27.s64 = ctx.r11.s64 + 25264;
	// li r28,1
	ctx.r28.s64 = 1;
loc_8252AE18:
	// lwz r11,4(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x8252ae18
	if (cr6.eq) goto loc_8252AE18;
	// lbz r11,156(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 156);
	// cmplwi cr6,r11,255
	cr6.Compare<u32>(ctx.r11.u32, 255, xer);
	// beq cr6,0x8252ae48
	if (cr6.eq) goto loc_8252AE48;
	// bl 0x8252ae70
	ctx.lr = 0x8252AE34;
	sub_8252AE70(ctx, base);
	// lis r11,-32173
	ctx.r11.s64 = -2108489728;
	// li r4,0
	ctx.r4.s64 = 0;
	// lbz r5,156(r27)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r27.u32 + 156);
	// addi r3,r11,-20448
	ctx.r3.s64 = ctx.r11.s64 + -20448;
	// bl 0x823bb3f8
	ctx.lr = 0x8252AE48;
	sub_823BB3F8(ctx, base);
loc_8252AE48:
	// lwz r11,4556(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4556);
	// lwz r3,4552(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 4552);
	// mulli r11,r11,28
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r28,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r28.u32);
	// rlwinm r8,r9,0,30,28
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFFFFFFFB;
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// bl 0x827925e8
	ctx.lr = 0x8252AE6C;
	sub_827925E8(ctx, base);
	// b 0x8252ae18
	goto loc_8252AE18;
}

DEFINE_REX_FUNC(sub_8252DFB8) {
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
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r31,r11,14240
	ctx.r31.s64 = ctx.r11.s64 + 14240;
	// addi r3,r31,20
	ctx.r3.s64 = ctx.r31.s64 + 20;
	// lwz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// bl 0x8252f628
	ctx.lr = 0x8252DFE4;
	sub_8252F628(ctx, base);
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// cmpwi cr6,r11,3
	cr6.Compare<i32>(ctx.r11.s32, 3, xer);
	// lbz r10,26682(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 26682);
	// clrlwi r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	// add r9,r3,r10
	ctx.r9.u64 = ctx.r3.u64 + ctx.r10.u64;
	// lbz r10,4(r9)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r9.u32 + 4);
	// stw r10,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r10.u32);
	// beq cr6,0x8252e014
	if (cr6.eq) goto loc_8252E014;
	// cmpwi cr6,r11,4
	cr6.Compare<i32>(ctx.r11.s32, 4, xer);
	// beq cr6,0x8252e028
	if (cr6.eq) goto loc_8252E028;
	// b 0x8252e020
	goto loc_8252E020;
loc_8252E014:
	// lbz r8,2(r30)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// cmplwi cr6,r8,4
	cr6.Compare<u32>(ctx.r8.u32, 4, xer);
	// bne cr6,0x8252e028
	if (!cr6.eq) goto loc_8252E028;
loc_8252E020:
	// lwz r3,204(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 204);
	// bl 0x8252c730
	ctx.lr = 0x8252E028;
	sub_8252C730(ctx, base);
loc_8252E028:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r11,6384
	ctx.r11.s64 = ctx.r11.s64 + 6384;
	// li r3,1
	ctx.r3.s64 = 1;
	// stb r10,1(r11)
	REX_STORE_U8(ctx.r11.u32 + 1, ctx.r10.u8);
	// stb r10,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r10.u8);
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

DEFINE_REX_FUNC(sub_82533328) {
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
	// stwu r1,-400(r1)
	ea = -400 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32224
	ctx.r11.s64 = -2111832064;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// addi r4,r11,-16596
	ctx.r4.s64 = ctx.r11.s64 + -16596;
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// addi r11,r11,2300
	ctx.r11.s64 = ctx.r11.s64 + 2300;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lwz r6,4(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// bl 0x829ff5e0
	ctx.lr = 0x8253335C;
	sub_829FF5E0(ctx, base);
	// bl 0x82b5dfdc
	ctx.lr = 0x82533360;
	__imp__XGetLanguage(ctx, base);
	// cmplwi cr6,r3,9
	cr6.Compare<u32>(ctx.r3.u32, 9, xer);
	// bne cr6,0x8253336c
	if (!cr6.eq) goto loc_8253336C;
	// li r3,1
	ctx.r3.s64 = 1;
loc_8253336C:
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// rlwinm r10,r3,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,-25204
	ctx.r11.s64 = ctx.r11.s64 + -25204;
	// addi r5,r31,1
	ctx.r5.s64 = ctx.r31.s64 + 1;
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r4,-4(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + -4);
	// bl 0x8278fb80
	ctx.lr = 0x82533390;
	sub_8278FB80(ctx, base);
	// lis r11,-32224
	ctx.r11.s64 = -2111832064;
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// addi r4,r11,-17776
	ctx.r4.s64 = ctx.r11.s64 + -17776;
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r3,r11,27488
	ctx.r3.s64 = ctx.r11.s64 + 27488;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// addi r11,r11,-25188
	ctx.r11.s64 = ctx.r11.s64 + -25188;
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// bl 0x82309498
	ctx.lr = 0x825333B8;
	sub_82309498(ctx, base);
	// addi r1,r1,400
	ctx.r1.s64 = ctx.r1.s64 + 400;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8253A590) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8253A598;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r29,r11,12656
	ctx.r29.s64 = ctx.r11.s64 + 12656;
	// lis r11,-19946
	ctx.r11.s64 = -1307181056;
	// ori r30,r11,17097
	ctx.r30.u64 = ctx.r11.u64 | 17097;
loc_8253A5B0:
	// bl 0x824061a0
	ctx.lr = 0x8253A5B4;
	sub_824061A0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// mulhw r10,r11,r30
	ctx.r10.s64 = (static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r30.s32)) >> 32;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// srawi r10,r10,4
	xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0xF) != 0);
	ctx.r10.s64 = ctx.r10.s32 >> 4;
	// rlwinm r9,r10,1,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0x1;
	// add r9,r10,r9
	ctx.r9.u64 = ctx.r10.u64 + ctx.r9.u64;
	// mulli r8,r9,23
	ctx.r8.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(23));
	// subf r4,r8,r11
	ctx.r4.u64 = ctx.r11.u64 - ctx.r8.u64;
	// stw r4,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r4.u32);
	// bl 0x825274d8
	ctx.lr = 0x8253A5E0;
	sub_825274D8(ctx, base);
	// lwz r7,36(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 36);
	// li r11,254
	ctx.r11.s64 = 254;
	// cmpwi cr6,r7,3
	cr6.Compare<i32>(ctx.r7.s32, 3, xer);
	// bne cr6,0x8253a5f4
	if (!cr6.eq) goto loc_8253A5F4;
	// lbz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + 0);
loc_8253A5F4:
	// cmpwi cr6,r11,255
	cr6.Compare<i32>(ctx.r11.s32, 255, xer);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// beq cr6,0x8253a5b0
	if (cr6.eq) goto loc_8253A5B0;
	// cmpwi cr6,r11,254
	cr6.Compare<i32>(ctx.r11.s32, 254, xer);
	// beq cr6,0x8253a5b0
	if (cr6.eq) goto loc_8253A5B0;
	// lis r10,-32058
	ctx.r10.s64 = -2100953088;
	// addi r10,r10,-24584
	ctx.r10.s64 = ctx.r10.s64 + -24584;
	// lbzx r10,r11,r10
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r11,23752(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// add r6,r10,r11
	ctx.r6.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lbz r5,16322(r6)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r6.u32 + 16322);
	// stw r5,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r5.u32);
	// bl 0x824061a0
	ctx.lr = 0x8253A62C;
	sub_824061A0(ctx, base);
	// lwz r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r5,r31,8
	ctx.r5.s64 = ctx.r31.s64 + 8;
	// divw r8,r11,r9
	ctx.r8.u64 = static_cast<u32>((ctx.r9.s32 && !(ctx.r11.s32 == INT32_MIN && ctx.r9.s32 == -1)) ? ctx.r11.s32 / ctx.r9.s32 : 0);
	// rotlwi r10,r11,1
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 1);
	// mullw r7,r8,r9
	ctx.r7.s64 = static_cast<i64>(ctx.r8.s32) * static_cast<i64>(ctx.r9.s32);
	// subf r8,r7,r11
	ctx.r8.u64 = ctx.r11.u64 - ctx.r7.u64;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// andc r7,r9,r10
	ctx.r7.u64 = ctx.r9.u64 & ~ctx.r10.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// twllei r9,0
	if (ctx.r9.s32 == 0 || ctx.r9.u32 < 0u) ppc_trap(ctx, base, 0);
	// stw r8,0(r5)
	REX_STORE_U32(ctx.r5.u32 + 0, ctx.r8.u32);
	// twlgei r7,-1
	if (ctx.r7.s32 == -1 || ctx.r7.u32 > 4294967295u) ppc_trap(ctx, base, 0);
	// bl 0x8253a6c0
	ctx.lr = 0x8253A66C;
	sub_8253A6C0(ctx, base);
	// clrlwi r6,r3,24
	ctx.r6.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r6,0
	cr6.Compare<u32>(ctx.r6.u32, 0, xer);
	// beq cr6,0x8253a6a8
	if (cr6.eq) goto loc_8253A6A8;
	// lwz r11,0(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// lwz r4,16(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// twllei r4,0
	if (ctx.r4.s32 == 0 || ctx.r4.u32 < 0u) ppc_trap(ctx, base, 0);
	// divw r10,r3,r4
	ctx.r10.u64 = static_cast<u32>((ctx.r4.s32 && !(ctx.r3.s32 == INT32_MIN && ctx.r4.s32 == -1)) ? ctx.r3.s32 / ctx.r4.s32 : 0);
	// rotlwi r11,r3,1
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r3.u32, 1);
	// mullw r9,r10,r4
	ctx.r9.s64 = static_cast<i64>(ctx.r10.s32) * static_cast<i64>(ctx.r4.s32);
	// addi r8,r11,-1
	ctx.r8.s64 = ctx.r11.s64 + -1;
	// subf r7,r9,r3
	ctx.r7.u64 = ctx.r3.u64 - ctx.r9.u64;
	// andc r6,r4,r8
	ctx.r6.u64 = ctx.r4.u64 & ~ctx.r8.u64;
	// twlgei r6,-1
	if (ctx.r6.s32 == -1 || ctx.r6.u32 > 4294967295u) ppc_trap(ctx, base, 0);
	// stw r7,0(r5)
	REX_STORE_U32(ctx.r5.u32 + 0, ctx.r7.u32);
loc_8253A6A8:
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,1
	ctx.r4.s64 = 1;
	// stw r5,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r5.u32);
	// stb r4,50(r31)
	REX_STORE_U8(ctx.r31.u32 + 50, ctx.r4.u8);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_825443C0) {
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
	// mr r8,r3
	ctx.r8.u64 = ctx.r3.u64;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// cmpwi cr6,r8,-1
	cr6.Compare<i32>(ctx.r8.s32, -1, xer);
	// stw r8,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r8.u32);
	// beq cr6,0x82544450
	if (cr6.eq) goto loc_82544450;
	// rlwinm r3,r8,4,28,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xF;
	// cmplwi cr6,r3,7
	cr6.Compare<u32>(ctx.r3.u32, 7, xer);
	// beq cr6,0x82544404
	if (cr6.eq) goto loc_82544404;
	// cmplwi cr6,r3,9
	cr6.Compare<u32>(ctx.r3.u32, 9, xer);
	// beq cr6,0x82544404
	if (cr6.eq) goto loc_82544404;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r4,r1,116
	ctx.r4.s64 = ctx.r1.s64 + 116;
	// lwz r3,25796(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 25796);
	// bl 0x825428e8
	ctx.lr = 0x82544404;
	sub_825428E8(ctx, base);
loc_82544404:
	// cmplwi cr6,r3,5
	cr6.Compare<u32>(ctx.r3.u32, 5, xer);
	// beq cr6,0x8254443c
	if (cr6.eq) goto loc_8254443C;
	// cmplwi cr6,r3,4
	cr6.Compare<u32>(ctx.r3.u32, 4, xer);
	// beq cr6,0x8254443c
	if (cr6.eq) goto loc_8254443C;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// li r6,8
	ctx.r6.s64 = 8;
	// mr r4,r8
	ctx.r4.u64 = ctx.r8.u64;
	// lwz r11,31432(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 31432);
	// lwz r3,96(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// bl 0x8277b888
	ctx.lr = 0x8254442C;
	sub_8277B888(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_8254443C:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// li r6,8
	ctx.r6.s64 = 8;
	// mr r4,r8
	ctx.r4.u64 = ctx.r8.u64;
	// lwz r3,31432(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 31432);
	// bl 0x827771d0
	ctx.lr = 0x82544450;
	sub_827771D0(ctx, base);
loc_82544450:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82548E98) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lfs f1,324(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 324);
	ctx.f1.f64 = f64(temp.f32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_825497B8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x825497C0;
	__savegprlr_29(ctx, base);
	// stfd f31,-40(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -40, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// fmr f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f1.f64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// mr r30,r6
	ctx.r30.u64 = ctx.r6.u64;
	// lbz r11,7995(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 7995);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x825498f4
	if (!cr6.eq) goto loc_825498F4;
	// lwz r11,288(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// lwz r10,124(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 124);
	// cmpwi cr6,r10,-1
	cr6.Compare<i32>(ctx.r10.s32, -1, xer);
	// beq cr6,0x825498f4
	if (cr6.eq) goto loc_825498F4;
	// rotlwi r10,r11,0
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// lwz r9,136(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 136);
	// lwz r8,128(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 128);
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// bge cr6,0x82549830
	if (!cr6.lt) goto loc_82549830;
	// addi r11,r11,144
	ctx.r11.s64 = ctx.r11.s64 + 144;
	// lvx128 v0,r0,r30
	ea = (ctx.r30.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vaddfp v12,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v12,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r11,288(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// lwz r10,136(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 136);
	// addi r7,r10,1
	ctx.r7.s64 = ctx.r10.s64 + 1;
	// stw r7,136(r11)
	REX_STORE_U32(ctx.r11.u32 + 136, ctx.r7.u32);
loc_82549830:
	// lwz r11,288(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// lwz r6,136(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 136);
	// lwz r5,128(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 128);
	// cmplw cr6,r6,r5
	cr6.Compare<u32>(ctx.r6.u32, ctx.r5.u32, xer);
	// bne cr6,0x825498f4
	if (!cr6.eq) goto loc_825498F4;
	// rotlwi r11,r11,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// lwz r10,124(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 124);
	// cmplwi cr6,r10,503
	cr6.Compare<u32>(ctx.r10.u32, 503, xer);
	// bgt cr6,0x82549868
	if (cr6.gt) goto loc_82549868;
	// lis r9,-32061
	ctx.r9.s64 = -2101149696;
	// rlwinm r4,r10,2,0,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r9,-28096
	ctx.r9.s64 = ctx.r9.s64 + -28096;
	// lwzx r4,r4,r9
	ctx.r4.u64 = REX_LOAD_U32(ctx.r4.u32 + ctx.r9.u32);
	// b 0x8254986c
	goto loc_8254986C;
loc_82549868:
	// li r4,0
	ctx.r4.s64 = 0;
loc_8254986C:
	// addi r3,r11,160
	ctx.r3.s64 = ctx.r11.s64 + 160;
	// bl 0x82549710
	ctx.lr = 0x82549874;
	sub_82549710(ctx, base);
	// lwz r11,288(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// addi r8,r11,144
	ctx.r8.s64 = ctx.r11.s64 + 144;
	// addi r10,r10,208
	ctx.r10.s64 = ctx.r10.s64 + 208;
	// lwz r7,128(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 128);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lvx128 v11,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// std r7,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r7.u64);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(ctx.f0.s64);
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// fdivs f11,f0,f12
	ctx.f11.f64 = f64(f32(ctx.f0.f64 / ctx.f12.f64));
	// stfs f11,80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvlx v0,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmulfp128 v0,v11,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r11,288(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// addi r3,r11,160
	ctx.r3.s64 = ctx.r11.s64 + 160;
	// bl 0x8257e398
	ctx.lr = 0x825498CC;
	sub_8257E398(ctx, base);
	// lwz r11,288(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// addi r3,r11,160
	ctx.r3.s64 = ctx.r11.s64 + 160;
	// lwz r6,0(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,12(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 12);
	// mtctr r5
	ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x825498E4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,288(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 288);
	// lwz r10,136(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 136);
	// addi r4,r10,1
	ctx.r4.s64 = ctx.r10.s64 + 1;
	// stw r4,136(r11)
	REX_STORE_U32(ctx.r11.u32 + 136, ctx.r4.u32);
loc_825498F4:
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x825485b8
	ctx.lr = 0x82549908;
	sub_825485B8(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lfd f31,-40(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -40);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8255F778) {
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
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lfs f1,15544(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 15544);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82312358
	ctx.lr = 0x8255F79C;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r31,16
	ctx.r10.s64 = ctx.r31.s64 + 16;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8255F7AC:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8255f7ac
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8255F7AC;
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

DEFINE_REX_FUNC(sub_82562ED8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// lfs f0,8(r4)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// fcmpu cr6,f0,f1
	cr6.Compare(ctx.f0.f64, ctx.f1.f64);
	// bgt cr6,0x82562f90
	if (cr6.gt) goto loc_82562F90;
	// fneg f13,f1
	ctx.f13.u64 = ctx.f1.u64 ^ 0x8000000000000000;
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// blt cr6,0x82562f90
	if (cr6.lt) goto loc_82562F90;
	// lwz r11,112(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 112);
	// li r3,0
	ctx.r3.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmplwi cr6,r10,1
	cr6.Compare<u32>(ctx.r10.u32, 1, xer);
	// blelr cr6
	if (!cr6.gt) return;
	// fmuls f0,f1,f1
	ctx.f0.f64 = f64(f32(ctx.f1.f64 * ctx.f1.f64));
	// li r10,80
	ctx.r10.s64 = 80;
loc_82562F14:
	// lwz r11,116(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 116);
	// lvx128 v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,-16
	ctx.r7.s64 = ctx.r1.s64 + -16;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v0,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vmsum3fp128 v0,v0,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stvx v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f12,-16(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + -16);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// bge cr6,0x82562f64
	if (!cr6.lt) goto loc_82562F64;
	// lfs f11,48(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 48);
	ctx.f11.f64 = f64(temp.f32);
	// li r3,1
	ctx.r3.s64 = 1;
	// fadds f10,f2,f11
	ctx.f10.f64 = f64(f32(ctx.f2.f64 + ctx.f11.f64));
	// stfs f10,48(r11)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r11.u32 + 48, temp.u32);
	// lwz r11,116(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 116);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lfs f9,52(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 52);
	ctx.f9.f64 = f64(temp.f32);
	// fadds f8,f2,f9
	ctx.f8.f64 = f64(f32(ctx.f2.f64 + ctx.f9.f64));
	// stfs f8,52(r11)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r11.u32 + 52, temp.u32);
loc_82562F64:
	// lwz r6,112(r9)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + 112);
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r10,r10,80
	ctx.r10.s64 = ctx.r10.s64 + 80;
	// lwz r5,20(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 20);
	// cmplw cr6,r8,r5
	cr6.Compare<u32>(ctx.r8.u32, ctx.r5.u32, xer);
	// blt cr6,0x82562f14
	if (cr6.lt) goto loc_82562F14;
	// cmplwi cr6,r3,1
	cr6.Compare<u32>(ctx.r3.u32, 1, xer);
	// bnelr cr6
	if (!cr6.eq) return;
	// li r4,1
	ctx.r4.s64 = 1;
	// stw r4,72(r9)
	REX_STORE_U32(ctx.r9.u32 + 72, ctx.r4.u32);
	// blr 
	return;
loc_82562F90:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82568598) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lwz r11,-12060(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -12060);
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x82568630
	if (!cr6.eq) goto loc_82568630;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r11,6395(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 6395);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// beq cr6,0x82568630
	if (cr6.eq) goto loc_82568630;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r10,27184(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 27184);
	// cmplwi cr6,r10,1
	cr6.Compare<u32>(ctx.r10.u32, 1, xer);
	// beq cr6,0x82568630
	if (cr6.eq) goto loc_82568630;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r11,-13998(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -13998);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// beq cr6,0x82568628
	if (cr6.eq) goto loc_82568628;
	// cmplwi cr6,r11,2
	cr6.Compare<u32>(ctx.r11.u32, 2, xer);
	// beq cr6,0x82568628
	if (cr6.eq) goto loc_82568628;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// beq cr6,0x82568628
	if (cr6.eq) goto loc_82568628;
	// cmplwi cr6,r11,5
	cr6.Compare<u32>(ctx.r11.u32, 5, xer);
	// beq cr6,0x82568628
	if (cr6.eq) goto loc_82568628;
	// cmplwi cr6,r11,6
	cr6.Compare<u32>(ctx.r11.u32, 6, xer);
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r10,-14106(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + -14106);
	// bne cr6,0x8256861c
	if (!cr6.eq) goto loc_8256861C;
	// clrlwi r11,r10,24
	ctx.r11.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// beq cr6,0x82568628
	if (cr6.eq) goto loc_82568628;
	// cmplwi cr6,r11,2
	cr6.Compare<u32>(ctx.r11.u32, 2, xer);
	// beq cr6,0x82568628
	if (cr6.eq) goto loc_82568628;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// beq cr6,0x82568628
	if (cr6.eq) goto loc_82568628;
loc_8256861C:
	// clrlwi r9,r10,24
	ctx.r9.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r9,5
	cr6.Compare<u32>(ctx.r9.u32, 5, xer);
	// bne cr6,0x82568630
	if (!cr6.eq) goto loc_82568630;
loc_82568628:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
loc_82568630:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82570918) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// addi r11,r11,-17812
	ctx.r11.s64 = ctx.r11.s64 + -17812;
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r3,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r3.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82576490) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de0
	ctx.lr = 0x82576498;
	__savegprlr_22(ctx, base);
	// stfd f30,-104(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -104, ctx.f30.u64);
	// stfd f31,-96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -96, ctx.f31.u64);
	// addi r12,r1,-112
	ctx.r12.s64 = ctx.r1.s64 + -112;
	// bl 0x82a03f3c
	ctx.lr = 0x825764A8;
	__savevmx_119(ctx, base);
	// stwu r1,-800(r1)
	ea = -800 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r25,r3
	ctx.r25.u64 = ctx.r3.u64;
	// vspltisw128 v127,0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_set1_epi32(int(0x0)));
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r10,r1,176
	ctx.r10.s64 = ctx.r1.s64 + 176;
	// addi r9,r1,180
	ctx.r9.s64 = ctx.r1.s64 + 180;
	// addi r8,r1,272
	ctx.r8.s64 = ctx.r1.s64 + 272;
	// lwz r31,12(r25)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r25.u32 + 12);
	// addi r7,r1,184
	ctx.r7.s64 = ctx.r1.s64 + 184;
	// lfs f31,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// addi r3,r1,192
	ctx.r3.s64 = ctx.r1.s64 + 192;
	// stfs f31,184(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, temp.u32);
	// mr r23,r4
	ctx.r23.u64 = ctx.r4.u64;
	// mr r24,r5
	ctx.r24.u64 = ctx.r5.u64;
	// mr r22,r6
	ctx.r22.u64 = ctx.r6.u64;
	// lfs f0,48(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 48);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,272(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 272, temp.u32);
	// lfs f13,44(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 44);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,40(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 40);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f13,180(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// stfs f12,176(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, temp.u32);
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vupkd3d128 v12,v127,4
	vTemp.s32[3] = ctx.v127.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[1];
	vTemp.s32[2] = ctx.v127.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v12 = vTemp;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f11,72(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 72);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f10,68(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 68);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f9,56(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 56);
	ctx.f9.f64 = f64(temp.f32);
	// fadds f3,f11,f10
	ctx.f3.f64 = f64(f32(ctx.f11.f64 + ctx.f10.f64));
	// lfs f8,52(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 52);
	ctx.f8.f64 = f64(temp.f32);
	// vpermwi128 v125,v12,174
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x51));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f7,60(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 60);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f6,64(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 64);
	ctx.f6.f64 = f64(temp.f32);
	// fadds f2,f9,f8
	ctx.f2.f64 = f64(f32(ctx.f9.f64 + ctx.f8.f64));
	// fsubs f1,f7,f6
	ctx.f1.f64 = f64(f32(ctx.f7.f64 - ctx.f6.f64));
	// vpermwi128 v124,v12,186
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x45));
	// vpermwi128 v123,v12,234
	simde_mm_store_si128((simde__m128i*)ctx.v123.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x15));
	// vor128 v126,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// bl 0x8256c9c0
	ctx.lr = 0x82576554;
	sub_8256C9C0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,288
	ctx.r10.s64 = ctx.r1.s64 + 288;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82576564:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82576564
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82576564;
	// vmrghw128 v12,v124,v126
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v126.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// addi r5,r1,288
	ctx.r5.s64 = ctx.r1.s64 + 288;
	// vmrghw128 v13,v123,v125
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v123.u32)));
	// addi r4,r1,304
	ctx.r4.s64 = ctx.r1.s64 + 304;
	// vmrglw128 v7,v124,v126
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v126.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// addi r3,r1,320
	ctx.r3.s64 = ctx.r1.s64 + 320;
	// vmrglw128 v11,v123,v125
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v123.u32)));
	// addi r10,r1,336
	ctx.r10.s64 = ctx.r1.s64 + 336;
	// addi r11,r25,48
	ctx.r11.s64 = ctx.r25.s64 + 48;
	// lwz r30,4(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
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
	// vmsum4fp128 v30,v8,v0
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v29,v8,v12
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v28,v8,v13
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v31,v9,v11
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// lvx128 v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v0,v10,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw v13,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v11,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vupkd3d128 v3,v127,4
	vTemp.s32[3] = ctx.v127.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[1];
	vTemp.s32[2] = ctx.v127.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v3 = vTemp;
	// vmrghw v6,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrghw v10,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v7,v4,v31
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v8,v28,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v5,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vor128 v0,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// vmrghw v12,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vor128 v13,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// vmrghw v4,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v11,v10,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v10,v6,v8
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vrlimi128 v0,v9,8,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 228), 8));
	// vrlimi128 v13,v9,4,0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 228), 4));
	// vmrghw v8,v5,v4
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrglw v5,v12,v10
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v7,v12,v10
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vor128 v12,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// vmrghw v6,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v4,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vpermwi128 v11,v3,171
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), 0x54));
	// vrlimi128 v12,v9,2,0
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 228), 2));
	// vmrglw v9,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v10,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v8,v5,v4
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrglw v7,v5,v4
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmsum4fp128 v5,v0,v9
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v6,v0,v10
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v2,v0,v8
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v0,v0,v7
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v4,v13,v10
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v1,v13,v8
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v31,v12,v10
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v30,v12,v8
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v3,v13,v9
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v29,v12,v9
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v13,v13,v7
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v12,v12,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v10,v11,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v8,v11,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v28,v11,v9
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v7,v11,v7
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v11,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v0,v5,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v0,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lwz r11,120(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 120);
	// vmrghw v11,v10,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v9,v4,v1
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// vmrghw v13,v3,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v6,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v12,v29,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v10,v28,v7
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v13,v9,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v12,v6,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// beq cr6,0x82576f08
	if (cr6.eq) goto loc_82576F08;
	// extsw r9,r11
	ctx.r9.s64 = ctx.r11.s32;
	// lwz r4,116(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 116);
	// addi r8,r1,176
	ctx.r8.s64 = ctx.r1.s64 + 176;
	// lfs f5,8(r30)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f5.f64 = f64(temp.f32);
	// extsw r3,r4
	ctx.r3.s64 = ctx.r4.s32;
	// lfs f4,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f4.f64 = f64(temp.f32);
	// addi r7,r1,184
	ctx.r7.s64 = ctx.r1.s64 + 184;
	// lfs f3,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f3.f64 = f64(temp.f32);
	// addi r6,r1,180
	ctx.r6.s64 = ctx.r1.s64 + 180;
	// vmrghw128 v126,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// std r9,256(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 256, ctx.r9.u64);
	// addi r5,r1,188
	ctx.r5.s64 = ctx.r1.s64 + 188;
	// vmrglw128 v124,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stfs f5,180(r1)
	temp.f32 = f32(ctx.f5.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// stfs f4,184(r1)
	temp.f32 = f32(ctx.f4.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, temp.u32);
	// vupkd3d128 v12,v127,4
	vTemp.s32[3] = ctx.v127.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[1];
	vTemp.s32[2] = ctx.v127.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v12 = vTemp;
	// stfs f3,176(r1)
	temp.f32 = f32(ctx.f3.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, temp.u32);
	// vmrglw128 v123,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v123.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// stfs f31,188(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 188, temp.u32);
	// vmrghw128 v125,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvlx v6,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v5,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vpermwi128 v0,v12,174
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x51));
	// lvlx v8,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vpermwi128 v13,v12,186
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x45));
	// lvlx v7,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v8,v6,4,3
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// vrlimi128 v7,v5,4,3
	simde_mm_store_ps(ctx.v7.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// vpermwi128 v12,v12,234
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x15));
	// vmrghw128 v11,v126,v125
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// vmrghw128 v10,v124,v123
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v123.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// vmrglw128 v9,v126,v125
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// vrlimi128 v8,v7,3,2
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 78), 3));
	// vmrglw128 v7,v124,v123
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v123.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// vmsum4fp128 v6,v12,v11
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v5,v12,v10
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v3,v13,v11
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v2,v13,v10
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v31,v0,v11
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v30,v0,v10
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v4,v12,v9
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v1,v13,v9
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v29,v0,v9
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v10,v8,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v11,v8,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v9,v8,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v12,v12,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v13,v13,v7
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v0,v0,v7
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v8,v8,v7
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v7,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v6,v3,v2
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v11,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v4,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v13,v1,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v0,v29,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v10,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw128 v122,v7,v12
	simde_mm_store_si128((simde__m128i*)ctx.v122.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw128 v121,v6,v13
	simde_mm_store_si128((simde__m128i*)ctx.v121.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw128 v120,v5,v0
	simde_mm_store_si128((simde__m128i*)ctx.v120.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw128 v119,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v119.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lfd f2,256(r1)
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 256);
	// std r3,256(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 256, ctx.r3.u64);
	// fcfid f1,f2
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.f1.f64 = f64(ctx.f2.s64);
	// addi r3,r1,192
	ctx.r3.s64 = ctx.r1.s64 + 192;
	// frsp f0,f1
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lfs f1,20(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 20);
	ctx.f1.f64 = f64(temp.f32);
	// lfd f13,256(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 256);
	// fcfid f12,f13
	ctx.f12.f64 = f64(ctx.f13.s64);
	// frsp f11,f12
	ctx.f11.f64 = f64(f32(ctx.f12.f64));
	// fdivs f10,f0,f11
	ctx.f10.f64 = f64(f32(ctx.f0.f64 / ctx.f11.f64));
	// fsubs f30,f31,f10
	ctx.f30.f64 = f64(f32(ctx.f31.f64 - ctx.f10.f64));
	// bl 0x82312428
	ctx.lr = 0x82576818;
	sub_82312428(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,352
	ctx.r10.s64 = ctx.r1.s64 + 352;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82576828:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82576828
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82576828;
	// addi r3,r1,192
	ctx.r3.s64 = ctx.r1.s64 + 192;
	// lfs f1,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82312358
	ctx.lr = 0x82576848;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,288
	ctx.r10.s64 = ctx.r1.s64 + 288;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82576858:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82576858
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82576858;
	// addi r3,r1,192
	ctx.r3.s64 = ctx.r1.s64 + 192;
	// lfs f1,12(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82312288
	ctx.lr = 0x82576878;
	sub_82312288(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,416
	ctx.r10.s64 = ctx.r1.s64 + 416;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82576888:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82576888
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82576888;
	// addi r6,r1,320
	ctx.r6.s64 = ctx.r1.s64 + 320;
	// addi r5,r1,288
	ctx.r5.s64 = ctx.r1.s64 + 288;
	// addi r4,r1,336
	ctx.r4.s64 = ctx.r1.s64 + 336;
	// addi r3,r1,304
	ctx.r3.s64 = ctx.r1.s64 + 304;
	// addi r11,r1,416
	ctx.r11.s64 = ctx.r1.s64 + 416;
	// lvx128 v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,432
	ctx.r10.s64 = ctx.r1.s64 + 432;
	// lvx128 v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,448
	ctx.r9.s64 = ctx.r1.s64 + 448;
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
	// addi r8,r1,464
	ctx.r8.s64 = ctx.r1.s64 + 464;
	// lvx128 v8,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,384
	ctx.r7.s64 = ctx.r1.s64 + 384;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r6,r1,352
	ctx.r6.s64 = ctx.r1.s64 + 352;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r5,r1,400
	ctx.r5.s64 = ctx.r1.s64 + 400;
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r4,r1,368
	ctx.r4.s64 = ctx.r1.s64 + 368;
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
	// lvx128 v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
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
	// vmrghw128 v12,v121,v119
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v119.u32), simde_mm_load_si128((simde__m128i*)ctx.v121.u32)));
	// vmsum4fp128 v8,v11,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmrghw128 v13,v122,v120
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v120.u32), simde_mm_load_si128((simde__m128i*)ctx.v122.u32)));
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v4,v4,v6
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v2,v2,v0
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// lwz r3,124(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 124);
	// vmrglw128 v6,v121,v119
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v119.u32), simde_mm_load_si128((simde__m128i*)ctx.v121.u32)));
	// lwz r11,120(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 120);
	// vmrglw128 v7,v122,v120
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v120.u32), simde_mm_load_si128((simde__m128i*)ctx.v122.u32)));
	// addi r6,r1,288
	ctx.r6.s64 = ctx.r1.s64 + 288;
	// vmrghw v5,v3,v5
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// lwz r10,116(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 116);
	// vmrghw v3,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// lwz r9,8(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// subf r11,r11,r3
	ctx.r11.u64 = ctx.r3.u64 - ctx.r11.u64;
	// vmrghw v1,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// vmrghw v12,v4,v2
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// vmrghw v31,v28,v27
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v27.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// mullw r11,r8,r9
	ctx.r11.s64 = static_cast<i64>(ctx.r8.s32) * static_cast<i64>(ctx.r9.s32);
	// stfs f31,188(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 188, temp.u32);
	// vmsum4fp128 v4,v12,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmrghw v30,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v30.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v9,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrglw v7,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmsum4fp128 v6,v12,v0
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmrghw v8,v8,v11
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v11,v5,v3
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmsum4fp128 v5,v12,v9
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmrghw v10,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmsum4fp128 v12,v12,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// addi r7,r1,180
	ctx.r7.s64 = ctx.r1.s64 + 180;
	// vmrghw v8,v30,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// addi r5,r1,176
	ctx.r5.s64 = ctx.r1.s64 + 176;
	// vmsum4fp128 v3,v11,v0
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// addi r4,r1,184
	ctx.r4.s64 = ctx.r1.s64 + 184;
	// vmsum4fp128 v2,v11,v9
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// addi r3,r1,188
	ctx.r3.s64 = ctx.r1.s64 + 188;
	// vmsum4fp128 v1,v11,v13
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v31,v10,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v10,v9
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v29,v10,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v9,v8,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v0,v8,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v13,v8,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v10,v10,v7
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v8,v8,v7
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v7,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v12,v4,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v6,v3,v2
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v12,v7,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v11,v1,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v11,v6,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v0,v0,v9
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v12,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,304
	ctx.r9.s64 = ctx.r1.s64 + 304;
	// vmrghw v10,v29,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v13,v13,v8
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// stvx v11,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// vmrghw v10,v5,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// addi r6,r1,320
	ctx.r6.s64 = ctx.r1.s64 + 320;
	// add r8,r11,r9
	ctx.r8.u64 = ctx.r11.u64 + ctx.r9.u64;
	// vmrghw v9,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// rlwinm r11,r8,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r31,r11,8
	ctx.r31.s64 = ctx.r11.s64 + 8;
	// stvx v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vupkd3d128 v10,v127,4
	vTemp.s32[3] = ctx.v127.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[1];
	vTemp.s32[2] = ctx.v127.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v10 = vTemp;
	// lfs f9,8(r31)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f8,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f9,184(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, temp.u32);
	// stfs f8,176(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, temp.u32);
	// addi r11,r1,336
	ctx.r11.s64 = ctx.r1.s64 + 336;
	// lfs f7,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,180(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// vmrglw128 v8,v126,v125
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// vmrglw128 v7,v124,v123
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v123.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// lfs f1,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f1.f64 = f64(temp.f32);
	// stvx v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,352
	ctx.r3.s64 = ctx.r1.s64 + 352;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v0,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 57), 4));
	// vrlimi128 v12,v11,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vpermwi128 v0,v10,174
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x51));
	// vor v11,v13,v13
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v13.u8));
	// vpermwi128 v13,v10,186
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x45));
	// vor v9,v12,v12
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_load_si128((simde__m128i*)ctx.v12.u8));
	// vpermwi128 v12,v10,234
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x15));
	// vmrghw128 v10,v126,v125
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// vmsum4fp128 v29,v0,v8
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v1,v13,v8
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vrlimi128 v11,v9,3,2
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// vmrghw128 v9,v124,v123
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v123.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// vmsum4fp128 v5,v13,v10
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v6,v12,v10
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v31,v0,v10
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v3,v13,v9
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v13,v13,v7
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v4,v12,v9
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v30,v0,v9
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v2,v12,v8
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v28,v11,v7
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v12,v12,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v0,v0,v7
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v10,v11,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v9,v11,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v8,v11,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmrghw v7,v5,v3
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v13,v1,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v11,v6,v4
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v6,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw128 v126,v7,v13
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v12,v2,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw v0,v29,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v10,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v13,v8,v28
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v28.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw128 v127,v11,v12
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw128 v125,v6,v0
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw128 v124,v10,v13
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// bl 0x82312428
	ctx.lr = 0x82576BF0;
	sub_82312428(ctx, base);
	// addi r10,r1,192
	ctx.r10.s64 = ctx.r1.s64 + 192;
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
loc_82576BFC:
	// ld r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r3.u32 + 0);
	// addi r3,r3,8
	ctx.r3.s64 = ctx.r3.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82576bfc
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82576BFC;
	// addi r3,r1,416
	ctx.r3.s64 = ctx.r1.s64 + 416;
	// lfs f1,16(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82312358
	ctx.lr = 0x82576C1C;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,352
	ctx.r10.s64 = ctx.r1.s64 + 352;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82576C2C:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82576c2c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82576C2C;
	// addi r3,r1,480
	ctx.r3.s64 = ctx.r1.s64 + 480;
	// lfs f1,12(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82312288
	ctx.lr = 0x82576C4C;
	sub_82312288(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,416
	ctx.r10.s64 = ctx.r1.s64 + 416;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82576C5C:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82576c5c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82576C5C;
	// addi r6,r1,384
	ctx.r6.s64 = ctx.r1.s64 + 384;
	// addi r5,r1,352
	ctx.r5.s64 = ctx.r1.s64 + 352;
	// addi r4,r1,400
	ctx.r4.s64 = ctx.r1.s64 + 400;
	// addi r3,r1,368
	ctx.r3.s64 = ctx.r1.s64 + 368;
	// addi r11,r1,416
	ctx.r11.s64 = ctx.r1.s64 + 416;
	// lvx128 v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,432
	ctx.r10.s64 = ctx.r1.s64 + 432;
	// lvx128 v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,448
	ctx.r9.s64 = ctx.r1.s64 + 448;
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
	// addi r8,r1,464
	ctx.r8.s64 = ctx.r1.s64 + 464;
	// lvx128 v8,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,224
	ctx.r7.s64 = ctx.r1.s64 + 224;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r6,r1,192
	ctx.r6.s64 = ctx.r1.s64 + 192;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r5,r1,240
	ctx.r5.s64 = ctx.r1.s64 + 240;
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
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
	// lvx128 v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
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
	// vmrghw128 v12,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// vmsum4fp128 v8,v11,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmrghw128 v13,v127,v125
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v127.u32)));
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v4,v4,v6
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v2,v2,v0
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// addi r11,r1,192
	ctx.r11.s64 = ctx.r1.s64 + 192;
	// vmrglw128 v6,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// vmrglw128 v7,v127,v125
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v127.u32)));
	// addi r4,r1,192
	ctx.r4.s64 = ctx.r1.s64 + 192;
	// vmrghw v5,v3,v5
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// li r5,64
	ctx.r5.s64 = 64;
	// vmrghw v3,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v1,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrghw v31,v28,v27
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v27.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v4,v2
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v30,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v30.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmsum4fp128 v4,v12,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmrghw v9,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v8,v8,v11
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrglw v7,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmsum4fp128 v6,v12,v0
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmrghw v11,v5,v3
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v10,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmsum4fp128 v5,v12,v9
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmrghw v8,v30,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmsum4fp128 v12,v12,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v3,v11,v0
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v31,v10,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v2,v11,v9
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v1,v11,v13
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v30,v10,v9
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v29,v10,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v0,v8,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v9,v8,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v13,v8,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v8,v8,v7
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v10,v10,v7
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v7,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v12,v4,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v6,v3,v2
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v0,v0,v9
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v13,v13,v8
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v8,v7,v12
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v11,v1,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v10,v29,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v7,v6,v11
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v6,v5,v10
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// stvx v8,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// vmrghw v5,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v7,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,224
	ctx.r9.s64 = ctx.r1.s64 + 224;
	// stvx v6,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,240
	ctx.r8.s64 = ctx.r1.s64 + 240;
	// stvx v5,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82a02e70
	ctx.lr = 0x82576EB0;
	sub_82A02E70(ctx, base);
	// ld r7,344(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 344);
	// addi r3,r1,480
	ctx.r3.s64 = ctx.r1.s64 + 480;
	// ld r4,288(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 288);
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// ld r5,296(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 296);
	// ld r6,304(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 304);
	// ld r8,320(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 320);
	// std r7,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r7.u64);
	// ld r7,312(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 312);
	// ld r9,328(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 328);
	// ld r10,336(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 336);
	// bl 0x82587e68
	ctx.lr = 0x82576EE0;
	sub_82587E68(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,288
	ctx.r10.s64 = ctx.r1.s64 + 288;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82576EF0:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82576ef0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82576EF0;
	// b 0x825772e4
	goto loc_825772E4;
loc_82576F08:
	// addi r5,r1,176
	ctx.r5.s64 = ctx.r1.s64 + 176;
	// vmrghw v4,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// addi r4,r1,184
	ctx.r4.s64 = ctx.r1.s64 + 184;
	// vmrghw v3,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r3,r1,188
	ctx.r3.s64 = ctx.r1.s64 + 188;
	// lfs f6,8(r30)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f6.f64 = f64(temp.f32);
	// addi r11,r1,180
	ctx.r11.s64 = ctx.r1.s64 + 180;
	// lfs f5,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f4,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f4.f64 = f64(temp.f32);
	// vmrglw v6,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// stfs f6,188(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 188, temp.u32);
	// vmrglw v9,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stfs f5,184(r1)
	temp.f32 = f32(ctx.f5.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, temp.u32);
	// vor v12,v4,v4
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_load_si128((simde__m128i*)ctx.v4.u8));
	// stfs f4,176(r1)
	temp.f32 = f32(ctx.f4.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, temp.u32);
	// vor v13,v3,v3
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_load_si128((simde__m128i*)ctx.v3.u8));
	// stfs f31,180(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// vupkd3d128 v8,v127,4
	vTemp.s32[3] = ctx.v127.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[1];
	vTemp.s32[2] = ctx.v127.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v127.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v8 = vTemp;
	// lvlx v7,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,480
	ctx.r3.s64 = ctx.r1.s64 + 480;
	// lvlx v5,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vmrghw v0,v12,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// lvlx v10,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v5,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// vrlimi128 v10,v7,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vmrglw v13,v12,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v12,v9,v6
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// lfs f1,20(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 20);
	ctx.f1.f64 = f64(temp.f32);
	// vor v5,v11,v11
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_load_si128((simde__m128i*)ctx.v11.u8));
	// vmrglw v11,v9,v6
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vor v7,v10,v10
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_load_si128((simde__m128i*)ctx.v10.u8));
	// vpermwi128 v9,v8,174
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), 0x51));
	// vpermwi128 v10,v8,234
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), 0x15));
	// vpermwi128 v8,v8,186
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), 0x45));
	// vrlimi128 v7,v5,3,2
	simde_mm_store_ps(ctx.v7.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 78), 3));
	// vmsum4fp128 v31,v9,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v6,v10,v0
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v5,v10,v12
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v3,v8,v0
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v2,v8,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v30,v9,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v4,v10,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v8,v13
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v29,v9,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v10,v10,v11
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v12,v7,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v0,v7,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v11,v7,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v7,v7,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmrghw v13,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v6,v3,v2
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v10,v4,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v8,v1,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v9,v29,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v0,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw128 v127,v13,v10
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v7,v11
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw128 v126,v6,v8
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw128 v125,v5,v9
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw128 v124,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// bl 0x82312428
	ctx.lr = 0x8257700C;
	sub_82312428(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,416
	ctx.r10.s64 = ctx.r1.s64 + 416;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8257701C:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8257701c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8257701C;
	// addi r3,r1,480
	ctx.r3.s64 = ctx.r1.s64 + 480;
	// lfs f1,16(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 16);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82312358
	ctx.lr = 0x8257703C;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,192
	ctx.r10.s64 = ctx.r1.s64 + 192;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8257704C:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8257704c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8257704C;
	// addi r3,r1,480
	ctx.r3.s64 = ctx.r1.s64 + 480;
	// lfs f1,12(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 12);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82312288
	ctx.lr = 0x8257706C;
	sub_82312288(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,352
	ctx.r10.s64 = ctx.r1.s64 + 352;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8257707C:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8257707c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8257707C;
	// addi r6,r1,224
	ctx.r6.s64 = ctx.r1.s64 + 224;
	// addi r5,r1,192
	ctx.r5.s64 = ctx.r1.s64 + 192;
	// addi r4,r1,240
	ctx.r4.s64 = ctx.r1.s64 + 240;
	// addi r3,r1,208
	ctx.r3.s64 = ctx.r1.s64 + 208;
	// addi r11,r1,352
	ctx.r11.s64 = ctx.r1.s64 + 352;
	// lvx128 v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,368
	ctx.r10.s64 = ctx.r1.s64 + 368;
	// lvx128 v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,384
	ctx.r9.s64 = ctx.r1.s64 + 384;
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
	// addi r8,r1,400
	ctx.r8.s64 = ctx.r1.s64 + 400;
	// lvx128 v8,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,448
	ctx.r7.s64 = ctx.r1.s64 + 448;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r6,r1,416
	ctx.r6.s64 = ctx.r1.s64 + 416;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r5,r1,464
	ctx.r5.s64 = ctx.r1.s64 + 464;
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r4,r1,432
	ctx.r4.s64 = ctx.r1.s64 + 432;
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
	// lvx128 v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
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
	// vmrghw128 v12,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// vmsum4fp128 v8,v11,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmrghw128 v13,v127,v125
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v127.u32)));
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v4,v4,v6
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v2,v2,v0
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// addi r3,r1,192
	ctx.r3.s64 = ctx.r1.s64 + 192;
	// vmrglw128 v6,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r10,r1,288
	ctx.r10.s64 = ctx.r1.s64 + 288;
	// vmrglw128 v7,v127,v125
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v125.u32), simde_mm_load_si128((simde__m128i*)ctx.v127.u32)));
	// addi r11,r1,192
	ctx.r11.s64 = ctx.r1.s64 + 192;
	// vmrghw v5,v3,v5
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmrghw v3,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v1,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v4,v2
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v31,v28,v27
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v27.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmsum4fp128 v4,v12,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmrghw v30,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v30.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v9,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrglw v7,v7,v6
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmsum4fp128 v6,v12,v0
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmrghw v8,v8,v11
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v11,v5,v3
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmsum4fp128 v5,v12,v9
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmrghw v10,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmsum4fp128 v12,v12,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v8,v30,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmsum4fp128 v3,v11,v0
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v2,v11,v9
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v1,v11,v13
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v31,v10,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v10,v9
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v29,v10,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v10,v10,v7
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v0,v8,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v9,v8,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v13,v8,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v8,v8,v7
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v7,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v12,v4,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v6,v3,v2
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v2,v7,v12
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v11,v1,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v1,v6,v11
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v10,v29,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// stvx v2,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v2.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,208
	ctx.r8.s64 = ctx.r1.s64 + 208;
	// vmrghw v0,v0,v9
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v13,v13,v8
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v31,v5,v10
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// stvx v1,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,224
	ctx.r7.s64 = ctx.r1.s64 + 224;
	// vmrghw v30,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v30.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v31,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,240
	ctx.r6.s64 = ctx.r1.s64 + 240;
	// stvx v30,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_825772D0:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x825772d0
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_825772D0;
loc_825772E4:
	// addi r11,r1,288
	ctx.r11.s64 = ctx.r1.s64 + 288;
	// mr r10,r22
	ctx.r10.u64 = ctx.r22.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_825772F4:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x825772f4
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_825772F4;
	// lwz r11,0(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// lwz r10,56(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x825774d0
	if (cr6.eq) goto loc_825774D0;
	// lwz r10,0(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lwz r27,60(r11)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// lwz r26,64(r11)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// ble cr6,0x82577778
	if (!cr6.gt) goto loc_82577778;
	// addi r3,r1,320
	ctx.r3.s64 = ctx.r1.s64 + 320;
	// addi r11,r1,288
	ctx.r11.s64 = ctx.r1.s64 + 288;
	// addi r9,r1,336
	ctx.r9.s64 = ctx.r1.s64 + 336;
	// addi r8,r1,304
	ctx.r8.s64 = ctx.r1.s64 + 304;
	// li r30,0
	ctx.r30.s64 = 0;
	// lvx128 v12,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mr r28,r10
	ctx.r28.u64 = ctx.r10.u64;
	// lvx128 v11,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v10,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v0,v11,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v9,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v12,v11,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v13,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrglw v11,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw128 v127,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrglw128 v126,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw128 v125,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrglw128 v124,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
loc_82577374:
	// lwz r7,0(r27)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// addi r10,r1,192
	ctx.r10.s64 = ctx.r1.s64 + 192;
	// li r9,8
	ctx.r9.s64 = 8;
	// lwzx r29,r30,r7
	ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r7.u32);
	// rlwinm r11,r29,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 6) & 0xFFFFFFC0;
	// add r11,r11,r26
	ctx.r11.u64 = ctx.r11.u64 + ctx.r26.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82577390:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82577390
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82577390;
	// addi r5,r1,192
	ctx.r5.s64 = ctx.r1.s64 + 192;
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// addi r3,r1,224
	ctx.r3.s64 = ctx.r1.s64 + 224;
	// addi r11,r1,240
	ctx.r11.s64 = ctx.r1.s64 + 240;
	// addi r8,r1,352
	ctx.r8.s64 = ctx.r1.s64 + 352;
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,416
	ctx.r10.s64 = ctx.r1.s64 + 416;
	// vmsum4fp128 v11,v0,v125
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v125.f32), 0xFF));
	// lvx128 v13,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v12,v0,v127
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32), 0xFF));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v10,v0,v126
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v126.f32), 0xFF));
	// vmsum4fp128 v9,v0,v124
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v124.f32), 0xFF));
	// lvx128 v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v8,v13,v127
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v127.f32), 0xFF));
	// vmsum4fp128 v7,v13,v125
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v125.f32), 0xFF));
	// vmsum4fp128 v6,v13,v126
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v126.f32), 0xFF));
	// vmsum4fp128 v5,v13,v124
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v124.f32), 0xFF));
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v4,v0,v127
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32), 0xFF));
	// addi r11,r1,352
	ctx.r11.s64 = ctx.r1.s64 + 352;
	// vmsum4fp128 v3,v0,v125
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v125.f32), 0xFF));
	// vmsum4fp128 v2,v0,v126
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v126.f32), 0xFF));
	// vmsum4fp128 v0,v0,v124
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v124.f32), 0xFF));
	// vmsum4fp128 v1,v13,v127
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v127.f32), 0xFF));
	// vmsum4fp128 v31,v13,v125
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v125.f32), 0xFF));
	// vmsum4fp128 v30,v13,v126
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v126.f32), 0xFF));
	// vmsum4fp128 v13,v13,v124
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v124.f32), 0xFF));
	// vmrghw v12,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v11,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v10,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v29,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v29.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v9,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v8,v4,v3
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v0,v2,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw v28,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v28.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v7,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// stvx v29,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,368
	ctx.r7.s64 = ctx.r1.s64 + 368;
	// vmrghw v27,v8,v0
	simde_mm_store_si128((simde__m128i*)ctx.v27.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v13,v30,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// stvx v28,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v28.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,384
	ctx.r6.s64 = ctx.r1.s64 + 384;
	// vmrghw v26,v7,v13
	simde_mm_store_si128((simde__m128i*)ctx.v26.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// stvx v27,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v27.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,400
	ctx.r5.s64 = ctx.r1.s64 + 400;
	// stvx v26,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v26.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82577464:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82577464
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82577464;
	// addi r31,r1,416
	ctx.r31.s64 = ctx.r1.s64 + 416;
	// stw r22,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r22.u32);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stw r24,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r24.u32);
	// li r5,16
	ctx.r5.s64 = 16;
	// stw r23,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r23.u32);
	// addi r4,r31,48
	ctx.r4.s64 = ctx.r31.s64 + 48;
	// bl 0x82a02e70
	ctx.lr = 0x82577498;
	sub_82A02E70(ctx, base);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// ld r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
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
	// bl 0x82577790
	ctx.lr = 0x825774BC;
	sub_82577790(ctx, base);
	// addi r28,r28,-1
	ctx.r28.s64 = ctx.r28.s64 + -1;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// bne cr6,0x82577374
	if (!cr6.eq) goto loc_82577374;
	// b 0x82577778
	goto loc_82577778;
loc_825774D0:
	// lwz r9,40(r25)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r25.u32 + 40);
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// addi r3,r1,272
	ctx.r3.s64 = ctx.r1.s64 + 272;
	// addi r11,r11,-17812
	ctx.r11.s64 = ctx.r11.s64 + -17812;
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r10,r10,-25284
	ctx.r10.s64 = ctx.r10.s64 + -25284;
	// stwx r3,r8,r11
	REX_STORE_U32(ctx.r8.u32 + ctx.r11.u32, ctx.r3.u32);
	// lwz r7,4(r25)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r25.u32 + 4);
	// lwz r6,40(r25)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r25.u32 + 40);
	// lwz r30,20(r24)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r24.u32 + 20);
	// rlwinm r5,r6,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// lwz r4,0(r7)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// lwzx r29,r5,r10
	ctx.r29.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r10.u32);
	// lhz r3,30(r4)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r4.u32 + 30);
	// extsh r28,r3
	ctx.r28.s64 = ctx.r3.s16;
	// ble cr6,0x82577568
	if (!cr6.gt) goto loc_82577568;
loc_8257751C:
	// cmpwi cr6,r31,-1
	cr6.Compare<i32>(ctx.r31.s32, -1, xer);
	// beq cr6,0x82577540
	if (cr6.eq) goto loc_82577540;
	// lwz r11,20(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 20);
	// cmplw cr6,r31,r11
	cr6.Compare<u32>(ctx.r31.u32, ctx.r11.u32, xer);
	// bge cr6,0x82577540
	if (!cr6.lt) goto loc_82577540;
	// lwz r10,32(r24)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r24.u32 + 32);
	// rlwinm r9,r31,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r9,r10
	ctx.r3.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
	// b 0x82577544
	goto loc_82577544;
loc_82577540:
	// li r3,0
	ctx.r3.s64 = 0;
loc_82577544:
	// lhz r8,64(r3)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r3.u32 + 64);
	// cmplw cr6,r8,r28
	cr6.Compare<u32>(ctx.r8.u32, ctx.r28.u32, xer);
	// bne cr6,0x8257755c
	if (!cr6.eq) goto loc_8257755C;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mtctr r29
	ctr.u64 = ctx.r29.u64;
	// bctrl 
	ctx.lr = 0x8257755C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_8257755C:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpw cr6,r31,r30
	cr6.Compare<i32>(ctx.r31.s32, ctx.r30.s32, xer);
	// blt cr6,0x8257751c
	if (cr6.lt) goto loc_8257751C;
loc_82577568:
	// lwz r10,272(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 272);
	// li r29,0
	ctx.r29.s64 = 0;
	// lhz r7,68(r10)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r10.u32 + 68);
	// extsh r27,r7
	ctx.r27.s64 = ctx.r7.s16;
	// cmpwi cr6,r27,0
	cr6.Compare<i32>(ctx.r27.s32, 0, xer);
	// ble cr6,0x82577778
	if (!cr6.gt) goto loc_82577778;
	// addi r6,r1,336
	ctx.r6.s64 = ctx.r1.s64 + 336;
	// addi r5,r1,320
	ctx.r5.s64 = ctx.r1.s64 + 320;
	// addi r4,r1,304
	ctx.r4.s64 = ctx.r1.s64 + 304;
	// addi r3,r1,288
	ctx.r3.s64 = ctx.r1.s64 + 288;
	// li r28,70
	ctx.r28.s64 = 70;
	// lvx128 v127,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v126,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v125,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v125.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v124,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v124.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_825775A4:
	// cmpwi cr6,r29,0
	cr6.Compare<i32>(ctx.r29.s32, 0, xer);
	// blt cr6,0x825775e8
	if (cr6.lt) goto loc_825775E8;
	// lhz r11,68(r10)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + 68);
	// extsh r9,r11
	ctx.r9.s64 = ctx.r11.s16;
	// cmpw cr6,r29,r9
	cr6.Compare<i32>(ctx.r29.s32, ctx.r9.s32, xer);
	// bge cr6,0x825775e8
	if (!cr6.lt) goto loc_825775E8;
	// lhzx r8,r10,r28
	ctx.r8.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r28.u32);
	// extsh r11,r8
	ctx.r11.s64 = ctx.r8.s16;
	// cmpwi cr6,r11,-1
	cr6.Compare<i32>(ctx.r11.s32, -1, xer);
	// beq cr6,0x825775e8
	if (cr6.eq) goto loc_825775E8;
	// lwz r7,20(r24)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r24.u32 + 20);
	// cmplw cr6,r11,r7
	cr6.Compare<u32>(ctx.r11.u32, ctx.r7.u32, xer);
	// bge cr6,0x825775e8
	if (!cr6.lt) goto loc_825775E8;
	// lwz r6,32(r24)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r24.u32 + 32);
	// rlwinm r5,r11,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r5,r6
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r6.u32);
	// b 0x825775ec
	goto loc_825775EC;
loc_825775E8:
	// li r11,0
	ctx.r11.s64 = 0;
loc_825775EC:
	// lhz r4,64(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 64);
	// subf r30,r23,r4
	ctx.r30.u64 = ctx.r4.u64 - ctx.r23.u64;
	// cmpwi cr6,r30,0
	cr6.Compare<i32>(ctx.r30.s32, 0, xer);
	// blt cr6,0x82577768
	if (cr6.lt) goto loc_82577768;
	// lwz r3,0(r25)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// lwz r9,16(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// cmpw cr6,r30,r9
	cr6.Compare<i32>(ctx.r30.s32, ctx.r9.s32, xer);
	// bge cr6,0x82577768
	if (!cr6.lt) goto loc_82577768;
	// addi r10,r1,192
	ctx.r10.s64 = ctx.r1.s64 + 192;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_82577618:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82577618
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82577618;
	// vmrghw128 v12,v125,v127
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// addi r7,r1,192
	ctx.r7.s64 = ctx.r1.s64 + 192;
	// vmrghw128 v13,v124,v126
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v126.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// addi r6,r1,208
	ctx.r6.s64 = ctx.r1.s64 + 208;
	// vmrglw128 v7,v125,v127
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// addi r5,r1,224
	ctx.r5.s64 = ctx.r1.s64 + 224;
	// vmrglw128 v11,v124,v126
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v126.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// addi r4,r1,240
	ctx.r4.s64 = ctx.r1.s64 + 240;
	// addi r3,r1,352
	ctx.r3.s64 = ctx.r1.s64 + 352;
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
	// addi r10,r1,416
	ctx.r10.s64 = ctx.r1.s64 + 416;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// addi r11,r1,352
	ctx.r11.s64 = ctx.r1.s64 + 352;
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// lvx128 v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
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
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v25,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v25.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v10,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v24,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v24.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx v25,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,368
	ctx.r8.s64 = ctx.r1.s64 + 368;
	// vmrghw v23,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v23.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// stvx v24,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v24.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,384
	ctx.r7.s64 = ctx.r1.s64 + 384;
	// vmrghw v22,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v22.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v23,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v23.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,400
	ctx.r6.s64 = ctx.r1.s64 + 400;
	// stvx v22,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v22.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_8257770C:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8257770c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8257770C;
	// addi r31,r1,416
	ctx.r31.s64 = ctx.r1.s64 + 416;
	// stw r22,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r22.u32);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stw r24,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r24.u32);
	// li r5,16
	ctx.r5.s64 = 16;
	// stw r23,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r23.u32);
	// addi r4,r31,48
	ctx.r4.s64 = ctx.r31.s64 + 48;
	// bl 0x82a02e70
	ctx.lr = 0x82577740;
	sub_82A02E70(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// ld r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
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
	// bl 0x82577790
	ctx.lr = 0x82577764;
	sub_82577790(ctx, base);
	// lwz r10,272(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 272);
loc_82577768:
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r28,r28,2
	ctx.r28.s64 = ctx.r28.s64 + 2;
	// cmpw cr6,r29,r27
	cr6.Compare<i32>(ctx.r29.s32, ctx.r27.s32, xer);
	// blt cr6,0x825775a4
	if (cr6.lt) goto loc_825775A4;
loc_82577778:
	// addi r1,r1,800
	ctx.r1.s64 = ctx.r1.s64 + 800;
	// addi r12,r1,-112
	ctx.r12.s64 = ctx.r1.s64 + -112;
	// bl 0x82a041d4
	ctx.lr = 0x82577784;
	__restvmx_119(ctx, base);
	// lfd f30,-104(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -104);
	// lfd f31,-96(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -96);
	// b 0x82a02e30
	__restgprlr_22(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826A2CB8) {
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
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x826a2d54
	if (cr6.eq) goto loc_826A2D54;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826a2d70
	ctx.lr = 0x826A2CE8;
	sub_826A2D70(ctx, base);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// addi r10,r30,256
	ctx.r10.s64 = ctx.r30.s64 + 256;
	// addi r11,r11,-1032
	ctx.r11.s64 = ctx.r11.s64 + -1032;
	// addi r9,r31,256
	ctx.r9.s64 = ctx.r31.s64 + 256;
	// addi r8,r30,272
	ctx.r8.s64 = ctx.r30.s64 + 272;
	// addi r7,r31,272
	ctx.r7.s64 = ctx.r31.s64 + 272;
	// addi r6,r30,288
	ctx.r6.s64 = ctx.r30.s64 + 288;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// addi r5,r31,288
	ctx.r5.s64 = ctx.r31.s64 + 288;
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r30,304
	ctx.r4.s64 = ctx.r30.s64 + 304;
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r31,304
	ctx.r3.s64 = ctx.r31.s64 + 304;
	// lvx128 v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v12,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v12,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v11,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lfs f0,320(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 320);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,320(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 320, temp.u32);
	// lfs f13,324(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 324);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,324(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 324, temp.u32);
	// lfs f12,328(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 328);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,328(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 328, temp.u32);
	// b 0x826a2d58
	goto loc_826A2D58;
loc_826A2D54:
	// li r3,0
	ctx.r3.s64 = 0;
loc_826A2D58:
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

DEFINE_REX_FUNC(sub_826AA308) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r10,0
	ctx.r10.s64 = 0;
	// lfs f0,-14700(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14700);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stfs f0,16(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 16, temp.u32);
	// stw r10,208(r3)
	REX_STORE_U32(ctx.r3.u32 + 208, ctx.r10.u32);
	// stw r10,212(r3)
	REX_STORE_U32(ctx.r3.u32 + 212, ctx.r10.u32);
	// lfs f13,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,20(r3)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r3.u32 + 20, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826ABE38) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stfd f31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.f31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// addi r3,r11,27168
	ctx.r3.s64 = ctx.r11.s64 + 27168;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f31,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x826a5cf8
	ctx.lr = 0x826ABE60;
	sub_826A5CF8(ctx, base);
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// addi r3,r11,27232
	ctx.r3.s64 = ctx.r11.s64 + 27232;
	// bl 0x826a5cf8
	ctx.lr = 0x826ABE70;
	sub_826A5CF8(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f31,-16(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826AE010) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lbz r11,11(r4)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r4.u32 + 11);
	// cmpwi cr6,r11,34
	cr6.Compare<i32>(ctx.r11.s32, 34, xer);
	// beq cr6,0x826ae02c
	if (cr6.eq) goto loc_826AE02C;
	// cmpwi cr6,r11,38
	cr6.Compare<i32>(ctx.r11.s32, 38, xer);
	// beq cr6,0x826ae02c
	if (cr6.eq) goto loc_826AE02C;
	// cmpwi cr6,r11,39
	cr6.Compare<i32>(ctx.r11.s32, 39, xer);
	// bne cr6,0x826ae0c4
	if (!cr6.eq) goto loc_826AE0C4;
loc_826AE02C:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lbz r11,20227(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 20227);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x826ae0ac
	if (!cr6.eq) goto loc_826AE0AC;
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// lwz r11,-18556(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -18556);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x826ae094
	if (!cr6.eq) goto loc_826AE094;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r10,27184(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 27184);
	// cmplwi cr6,r10,1
	cr6.Compare<u32>(ctx.r10.u32, 1, xer);
	// beq cr6,0x826ae094
	if (cr6.eq) goto loc_826AE094;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r9,23744(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 23744);
	// cmplwi cr6,r9,4
	cr6.Compare<u32>(ctx.r9.u32, 4, xer);
	// bne cr6,0x826ae094
	if (!cr6.eq) goto loc_826AE094;
	// lbz r8,8(r4)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r4.u32 + 8);
	// clrlwi r11,r8,25
	ctx.r11.u64 = ctx.r8.u32 & 0x7F;
	// cmpwi cr6,r11,6
	cr6.Compare<i32>(ctx.r11.s32, 6, xer);
	// beq cr6,0x826ae08c
	if (cr6.eq) goto loc_826AE08C;
	// cmpwi cr6,r11,7
	cr6.Compare<i32>(ctx.r11.s32, 7, xer);
	// bne cr6,0x826ae0a4
	if (!cr6.eq) goto loc_826AE0A4;
	// li r3,12
	ctx.r3.s64 = 12;
	// blr 
	return;
loc_826AE08C:
	// li r3,10
	ctx.r3.s64 = 10;
	// blr 
	return;
loc_826AE094:
	// lbz r7,8(r4)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r4.u32 + 8);
	// clrlwi r6,r7,25
	ctx.r6.u64 = ctx.r7.u32 & 0x7F;
	// cmplwi cr6,r6,6
	cr6.Compare<u32>(ctx.r6.u32, 6, xer);
	// beq cr6,0x826ae08c
	if (cr6.eq) goto loc_826AE08C;
loc_826AE0A4:
	// li r3,8
	ctx.r3.s64 = 8;
	// blr 
	return;
loc_826AE0AC:
	// lbz r5,8(r4)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r4.u32 + 8);
	// clrlwi r11,r5,25
	ctx.r11.u64 = ctx.r5.u32 & 0x7F;
	// cmplwi cr6,r11,2
	cr6.Compare<u32>(ctx.r11.u32, 2, xer);
	// blt cr6,0x826ae08c
	if (cr6.lt) goto loc_826AE08C;
	// cmplwi cr6,r11,12
	cr6.Compare<u32>(ctx.r11.u32, 12, xer);
	// beq cr6,0x826ae08c
	if (cr6.eq) goto loc_826AE08C;
loc_826AE0C4:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826B1FD8) {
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
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// addi r31,r11,27168
	ctx.r31.s64 = ctx.r11.s64 + 27168;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826a5aa8
	ctx.lr = 0x826B1FFC;
	sub_826A5AA8(ctx, base);
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// addi r30,r11,27232
	ctx.r30.s64 = ctx.r11.s64 + 27232;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x826a5aa8
	ctx.lr = 0x826B200C;
	sub_826A5AA8(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r11,27184(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 27184);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// beq cr6,0x826b20d4
	if (cr6.eq) goto loc_826B20D4;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r10,r1,92
	ctx.r10.s64 = ctx.r1.s64 + 92;
	// addi r9,r1,88
	ctx.r9.s64 = ctx.r1.s64 + 88;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// addi r7,r1,84
	ctx.r7.s64 = ctx.r1.s64 + 84;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r4,r1,88
	ctx.r4.s64 = ctx.r1.s64 + 88;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// addi r3,r1,92
	ctx.r3.s64 = ctx.r1.s64 + 92;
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
	// stfs f0,20(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stw r11,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r11.u32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lfs f13,23784(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23784);
	ctx.f13.f64 = f64(temp.f32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stfs f13,24(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r31,r12
	ea = (ctx.r31.u32 + ctx.r12.u32) & ~0xF;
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
	// stfs f0,20(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 20, temp.u32);
	// stw r11,28(r30)
	REX_STORE_U32(ctx.r30.u32 + 28, ctx.r11.u32);
	// stfs f13,24(r30)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r30.u32 + 24, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r30,r12
	ea = (ctx.r30.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_826B20D4:
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r4,r11,26624
	ctx.r4.s64 = ctx.r11.s64 + 26624;
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r3,r11,26496
	ctx.r3.s64 = ctx.r11.s64 + 26496;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r11,r11,25840
	ctx.r11.s64 = ctx.r11.s64 + 25840;
	// li r5,0
	ctx.r5.s64 = 0;
	// stw r10,96(r3)
	REX_STORE_U32(ctx.r3.u32 + 96, ctx.r10.u32);
	// stw r10,104(r3)
	REX_STORE_U32(ctx.r3.u32 + 104, ctx.r10.u32);
	// stw r10,100(r3)
	REX_STORE_U32(ctx.r3.u32 + 100, ctx.r10.u32);
	// stw r10,108(r3)
	REX_STORE_U32(ctx.r3.u32 + 108, ctx.r10.u32);
	// stw r11,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r11.u32);
	// bl 0x826af010
	ctx.lr = 0x826B2114;
	sub_826AF010(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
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

DEFINE_REX_FUNC(sub_826C2B78) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de0
	ctx.lr = 0x826C2B80;
	__savegprlr_22(ctx, base);
	// stfd f30,-104(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -104, ctx.f30.u64);
	// stfd f31,-96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -96, ctx.f31.u64);
	// stwu r1,-288(r1)
	ea = -288 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// stw r3,308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 308, ctx.r3.u32);
	// addi r22,r11,-4592
	ctx.r22.s64 = ctx.r11.s64 + -4592;
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// bl 0x82474170
	ctx.lr = 0x826C2BA0;
	sub_82474170(ctx, base);
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// lis r23,-32234
	ctx.r23.s64 = -2112487424;
	// addi r11,r1,108
	ctx.r11.s64 = ctx.r1.s64 + 108;
	// li r26,0
	ctx.r26.s64 = 0;
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// lfs f31,-11580(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// stfs f31,112(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// stfs f31,120(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// lfs f30,-400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f30.f64 = f64(temp.f32);
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// stfs f30,116(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, temp.u32);
	// stfs f30,124(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// addi r24,r10,24660
	ctx.r24.s64 = ctx.r10.s64 + 24660;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f0,4656(r24)
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 4656);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lfs f0,25764(r23)
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + 25764);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// lfs f0,-13360(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13360);
	ctx.f0.f64 = f64(temp.f32);
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// stfs f0,104(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// stw r26,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r26.u32);
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,160
	ctx.r8.s64 = ctx.r1.s64 + 160;
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// lvx128 v13,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x824742b8
	ctx.lr = 0x826C2C20;
	sub_824742B8(ctx, base);
	// lis r25,-32003
	ctx.r25.s64 = -2097348608;
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// lis r31,-31974
	ctx.r31.s64 = -2095448064;
	// lbz r7,-14105(r25)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r25.u32 + -14105);
	// cmplwi cr6,r7,2
	cr6.Compare<u32>(ctx.r7.u32, 2, xer);
	// bne cr6,0x826c2ca8
	if (!cr6.eq) goto loc_826C2CA8;
	// addi r11,r11,21216
	ctx.r11.s64 = ctx.r11.s64 + 21216;
	// li r30,3
	ctx.r30.s64 = 3;
	// addi r29,r11,-860
	ctx.r29.s64 = ctx.r11.s64 + -860;
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// li r27,2
	ctx.r27.s64 = 2;
	// addi r28,r11,27296
	ctx.r28.s64 = ctx.r11.s64 + 27296;
	// lwz r11,25812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 25812);
loc_826C2C54:
	// ori r11,r11,10
	ctx.r11.u64 = ctx.r11.u64 | 10;
	// lwz r10,0(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// stw r11,25812(r31)
	REX_STORE_U32(ctx.r31.u32 + 25812, ctx.r11.u32);
	// rlwinm r11,r10,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r6,r10,r11
	ctx.r6.u64 = ctx.r10.u64 + ctx.r11.u64;
	// rlwinm r11,r6,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r28
	ctx.r3.u64 = ctx.r11.u64 + ctx.r28.u64;
	// sth r27,12(r3)
	REX_STORE_U16(ctx.r3.u32 + 12, ctx.r27.u16);
	// stw r26,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r26.u32);
	// bl 0x8254c9c0
	ctx.lr = 0x826C2C84;
	sub_8254C9C0(ctx, base);
	// lwz r11,25812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 25812);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// rlwinm r11,r11,0,31,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFFFFD;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// rlwinm r11,r11,0,29,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFFFF7;
	// stw r11,25812(r31)
	REX_STORE_U32(ctx.r31.u32 + 25812, ctx.r11.u32);
	// bne cr6,0x826c2c54
	if (!cr6.eq) goto loc_826C2C54;
	// b 0x826c2cf8
	goto loc_826C2CF8;
loc_826C2CA8:
	// lwz r9,25812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 25812);
	// lis r10,-32018
	ctx.r10.s64 = -2098331648;
	// lwz r11,21216(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 21216);
	// li r4,2
	ctx.r4.s64 = 2;
	// ori r9,r9,10
	ctx.r9.u64 = ctx.r9.u64 | 10;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// addi r10,r10,27296
	ctx.r10.s64 = ctx.r10.s64 + 27296;
	// li r5,0
	ctx.r5.s64 = 0;
	// stw r9,25812(r31)
	REX_STORE_U32(ctx.r31.u32 + 25812, ctx.r9.u32);
	// rlwinm r9,r11,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r3,r11,r9
	ctx.r3.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r3,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// sth r4,12(r3)
	REX_STORE_U16(ctx.r3.u32 + 12, ctx.r4.u16);
	// stw r26,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r26.u32);
	// bl 0x8254c9c0
	ctx.lr = 0x826C2CE8;
	sub_8254C9C0(ctx, base);
	// lwz r11,25812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 25812);
	// rlwinm r11,r11,0,31,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFFFFD;
	// rlwinm r11,r11,0,29,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFFFF7;
	// stw r11,25812(r31)
	REX_STORE_U32(ctx.r31.u32 + 25812, ctx.r11.u32);
loc_826C2CF8:
	// lbz r11,-14105(r25)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r25.u32 + -14105);
	// lwz r30,308(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 308);
	// cmplwi cr6,r11,2
	cr6.Compare<u32>(ctx.r11.u32, 2, xer);
	// bne cr6,0x826c2da8
	if (!cr6.eq) goto loc_826C2DA8;
	// lwz r10,764(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 764);
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// bne cr6,0x826c2da8
	if (!cr6.eq) goto loc_826C2DA8;
	// bl 0x826c29c0
	ctx.lr = 0x826C2D18;
	sub_826C29C0(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x826c2da8
	if (cr6.eq) goto loc_826C2DA8;
	// addi r9,r1,92
	ctx.r9.s64 = ctx.r1.s64 + 92;
	// lfs f0,0(r24)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// addi r8,r1,88
	ctx.r8.s64 = ctx.r1.s64 + 88;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// lfs f0,25764(r23)
	temp.u32 = REX_LOAD_U32(ctx.r23.u32 + 25764);
	ctx.f0.f64 = f64(temp.f32);
	// addi r6,r1,84
	ctx.r6.s64 = ctx.r1.s64 + 84;
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r11,15168
	ctx.r31.s64 = ctx.r11.s64 + 15168;
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,-27392
	ctx.r11.s64 = ctx.r11.s64 + -27392;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lbz r5,32(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 32);
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// beq cr6,0x826c2d90
	if (cr6.eq) goto loc_826C2D90;
	// li r4,1
	ctx.r4.s64 = 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x8234f9a8
	ctx.lr = 0x826C2D90;
	sub_8234F9A8(ctx, base);
loc_826C2D90:
	// lbz r4,188(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 188);
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// beq cr6,0x826c2da8
	if (cr6.eq) goto loc_826C2DA8;
	// li r4,1
	ctx.r4.s64 = 1;
	// li r3,1
	ctx.r3.s64 = 1;
	// bl 0x8234f9a8
	ctx.lr = 0x826C2DA8;
	sub_8234F9A8(ctx, base);
loc_826C2DA8:
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// bl 0x82470e68
	ctx.lr = 0x826C2DB0;
	sub_82470E68(ctx, base);
	// lwz r11,40(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 40);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x826c2dc4
	if (!cr6.eq) goto loc_826C2DC4;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// b 0x826c2df0
	goto loc_826C2DF0;
loc_826C2DC4:
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,24(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 24);
	// addi r10,r10,102
	ctx.r10.s64 = ctx.r10.s64 + 102;
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,20(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r4,r11,12
	ctx.r4.s64 = ctx.r11.s64 + 12;
loc_826C2DF0:
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// bl 0x82474658
	ctx.lr = 0x826C2DF8;
	sub_82474658(ctx, base);
	// addi r1,r1,288
	ctx.r1.s64 = ctx.r1.s64 + 288;
	// lfd f30,-104(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -104);
	// lfd f31,-96(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -96);
	// b 0x82a02e30
	__restgprlr_22(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_826DC270) {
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
	ctx.lr = 0x826DC278;
	__savegprlr_17(ctx, base);
	// addi r12,r1,-128
	ctx.r12.s64 = ctx.r1.s64 + -128;
	// bl 0x82a03a78
	ctx.lr = 0x826DC280;
	__savefpr_28(ctx, base);
	// stwu r1,-848(r1)
	ea = -848 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r11,439
	ctx.r11.s64 = 439;
	// li r10,440
	ctx.r10.s64 = 440;
	// li r9,441
	ctx.r9.s64 = 441;
	// li r8,442
	ctx.r8.s64 = 442;
	// li r7,443
	ctx.r7.s64 = 443;
	// li r6,434
	ctx.r6.s64 = 434;
	// sth r11,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r11.u16);
	// mr r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	// sth r10,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r10.u16);
	// mr r25,r4
	ctx.r25.u64 = ctx.r4.u64;
	// sth r9,100(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 100, ctx.r9.u16);
	// li r3,437
	ctx.r3.s64 = 437;
	// sth r8,102(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 102, ctx.r8.u16);
	// sth r7,104(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 104, ctx.r7.u16);
	// li r5,435
	ctx.r5.s64 = 435;
	// sth r6,106(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 106, ctx.r6.u16);
	// li r4,436
	ctx.r4.s64 = 436;
	// li r11,438
	ctx.r11.s64 = 438;
	// li r10,432
	ctx.r10.s64 = 432;
	// li r9,444
	ctx.r9.s64 = 444;
	// sth r3,112(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 112, ctx.r3.u16);
	// li r8,85
	ctx.r8.s64 = 85;
	// sth r5,108(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 108, ctx.r5.u16);
	// li r7,87
	ctx.r7.s64 = 87;
	// sth r4,110(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 110, ctx.r4.u16);
	// li r6,445
	ctx.r6.s64 = 445;
	// sth r11,114(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 114, ctx.r11.u16);
	// li r22,0
	ctx.r22.s64 = 0;
	// sth r10,116(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 116, ctx.r10.u16);
	// rlwinm r23,r25,0,28,28
	ctx.r23.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 0) & 0x8;
	// sth r9,118(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 118, ctx.r9.u16);
	// sth r8,192(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 192, ctx.r8.u16);
	// mr r27,r22
	ctx.r27.u64 = ctx.r22.u64;
	// sth r7,194(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 194, ctx.r7.u16);
	// mr r21,r22
	ctx.r21.u64 = ctx.r22.u64;
	// sth r6,196(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 196, ctx.r6.u16);
	// cmplwi cr6,r23,0
	cr6.Compare<u32>(ctx.r23.u32, 0, xer);
	// mr r3,r24
	ctx.r3.u64 = ctx.r24.u64;
	// beq cr6,0x826dc330
	if (cr6.eq) goto loc_826DC330;
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// bl 0x826d5de8
	ctx.lr = 0x826DC328;
	sub_826D5DE8(ctx, base);
	// li r21,1
	ctx.r21.s64 = 1;
	// b 0x826dc36c
	goto loc_826DC36C;
loc_826DC330:
	// rlwinm r5,r25,0,27,27
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 0) & 0x10;
	// cmplwi cr6,r5,0
	cr6.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq cr6,0x826dc34c
	if (cr6.eq) goto loc_826DC34C;
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// bl 0x826d5fc0
	ctx.lr = 0x826DC344;
	sub_826D5FC0(ctx, base);
	// li r21,2
	ctx.r21.s64 = 2;
	// b 0x826dc36c
	goto loc_826DC36C;
loc_826DC34C:
	// rlwinm r4,r25,0,26,26
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 0) & 0x20;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// beq cr6,0x826dc368
	if (cr6.eq) goto loc_826DC368;
	// bl 0x826d5c00
	ctx.lr = 0x826DC360;
	sub_826D5C00(ctx, base);
	// li r21,3
	ctx.r21.s64 = 3;
	// b 0x826dc36c
	goto loc_826DC36C;
loc_826DC368:
	// bl 0x826d61a0
	ctx.lr = 0x826DC36C;
	sub_826D61A0(ctx, base);
loc_826DC36C:
	// rlwinm r3,r25,0,30,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// bne cr6,0x826dd1c4
	if (!cr6.eq) goto loc_826DD1C4;
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// rlwinm r26,r25,0,27,27
	ctx.r26.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 0) & 0x10;
	// cmplwi cr6,r26,0
	cr6.Compare<u32>(ctx.r26.u32, 0, xer);
	// lfs f30,28144(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 28144);
	ctx.f30.f64 = f64(temp.f32);
	// lfs f29,-14832(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14832);
	ctx.f29.f64 = f64(temp.f32);
	// bne cr6,0x826dc410
	if (!cr6.eq) goto loc_826DC410;
	// cmplwi cr6,r23,0
	cr6.Compare<u32>(ctx.r23.u32, 0, xer);
	// bne cr6,0x826dc410
	if (!cr6.eq) goto loc_826DC410;
	// rlwinm r11,r25,0,26,26
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 0) & 0x20;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x826dc410
	if (!cr6.eq) goto loc_826DC410;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lis r10,-32017
	ctx.r10.s64 = -2098266112;
	// addi r11,r11,-400
	ctx.r11.s64 = ctx.r11.s64 + -400;
	// addi r29,r1,96
	ctx.r29.s64 = ctx.r1.s64 + 96;
	// li r30,12
	ctx.r30.s64 = 12;
	// addi r28,r10,-17616
	ctx.r28.s64 = ctx.r10.s64 + -17616;
	// lfs f28,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f28.f64 = f64(temp.f32);
loc_826DC3C4:
	// lhz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r10,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// add r31,r11,r28
	ctx.r31.u64 = ctx.r11.u64 + ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8254a738
	ctx.lr = 0x826DC3E8;
	sub_8254A738(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// fmr f1,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f28.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x826DC3F8;
	sub_8254C9C0(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r29,r29,2
	ctx.r29.s64 = ctx.r29.s64 + 2;
	// add r27,r3,r27
	ctx.r27.u64 = ctx.r3.u64 + ctx.r27.u64;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// bne cr6,0x826dc3c4
	if (!cr6.eq) goto loc_826DC3C4;
	// b 0x826dc5d8
	goto loc_826DC5D8;
loc_826DC410:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lis r10,-32017
	ctx.r10.s64 = -2098266112;
	// addi r11,r11,-400
	ctx.r11.s64 = ctx.r11.s64 + -400;
	// mr r31,r22
	ctx.r31.u64 = ctx.r22.u64;
	// addi r28,r10,-17616
	ctx.r28.s64 = ctx.r10.s64 + -17616;
	// lfs f28,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f28.f64 = f64(temp.f32);
loc_826DC428:
	// clrldi r9,r31,32
	ctx.r9.u64 = ctx.r31.u64 & 0xFFFFFFFF;
	// addi r3,r1,560
	ctx.r3.s64 = ctx.r1.s64 + 560;
	// std r9,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r9.u64);
	// lfd f0,96(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f13,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f12,f13
	ctx.f12.f64 = f64(f32(ctx.f13.f64));
	// fmuls f11,f12,f30
	ctx.f11.f64 = f64(f32(ctx.f12.f64 * ctx.f30.f64));
	// fmuls f1,f11,f29
	ctx.f1.f64 = f64(f32(ctx.f11.f64 * ctx.f29.f64));
	// bl 0x82312358
	ctx.lr = 0x826DC44C;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,272
	ctx.r10.s64 = ctx.r1.s64 + 272;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DC45C:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dc45c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DC45C;
	// addi r7,r1,240
	ctx.r7.s64 = ctx.r1.s64 + 240;
	// addi r6,r1,208
	ctx.r6.s64 = ctx.r1.s64 + 208;
	// addi r5,r1,256
	ctx.r5.s64 = ctx.r1.s64 + 256;
	// addi r4,r1,224
	ctx.r4.s64 = ctx.r1.s64 + 224;
	// addi r3,r1,272
	ctx.r3.s64 = ctx.r1.s64 + 272;
	// lvx128 v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,288
	ctx.r11.s64 = ctx.r1.s64 + 288;
	// lvx128 v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,304
	ctx.r10.s64 = ctx.r1.s64 + 304;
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
	// addi r9,r1,320
	ctx.r9.s64 = ctx.r1.s64 + 320;
	// lvx128 v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,128
	ctx.r7.s64 = ctx.r1.s64 + 128;
	// lvx128 v8,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r11,17320(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 17320);
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r3,r28,17320
	ctx.r3.s64 = ctx.r28.s64 + 17320;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// lwz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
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
	// stvx v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,144
	ctx.r6.s64 = ctx.r1.s64 + 144;
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v11,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx v12,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,160
	ctx.r5.s64 = ctx.r1.s64 + 160;
	// vmrghw v10,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,176
	ctx.r4.s64 = ctx.r1.s64 + 176;
	// stvx v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x826DC574;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lhz r11,17350(r28)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r28.u32 + 17350);
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x826DC588;
	sub_8277F4C0(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8277f988
	ctx.lr = 0x826DC590;
	sub_8277F988(ctx, base);
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// stb r22,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r22.u8);
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
loc_826DC5A4:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x826dc5a4
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DC5A4;
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f28.f64;
	// addi r3,r28,17320
	ctx.r3.s64 = ctx.r28.s64 + 17320;
	// bl 0x8254c9c0
	ctx.lr = 0x826DC5C8;
	sub_8254C9C0(ctx, base);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// add r27,r3,r27
	ctx.r27.u64 = ctx.r3.u64 + ctx.r27.u64;
	// cmplwi cr6,r31,16
	cr6.Compare<u32>(ctx.r31.u32, 16, xer);
	// blt cr6,0x826dc428
	if (cr6.lt) goto loc_826DC428;
loc_826DC5D8:
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// cmplwi cr6,r26,0
	cr6.Compare<u32>(ctx.r26.u32, 0, xer);
	// addi r29,r11,10288
	ctx.r29.s64 = ctx.r11.s64 + 10288;
	// lfs f31,-11580(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// bne cr6,0x826dcc80
	if (!cr6.eq) goto loc_826DCC80;
	// cmplwi cr6,r23,0
	cr6.Compare<u32>(ctx.r23.u32, 0, xer);
	// beq cr6,0x826dc7f0
	if (cr6.eq) goto loc_826DC7F0;
	// bl 0x826cc478
	ctx.lr = 0x826DC5FC;
	sub_826CC478(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x826dc7f0
	if (!cr6.eq) goto loc_826DC7F0;
	// bl 0x826cc368
	ctx.lr = 0x826DC608;
	sub_826CC368(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x826dc7f0
	if (!cr6.eq) goto loc_826DC7F0;
	// bl 0x826d52b0
	ctx.lr = 0x826DC614;
	sub_826D52B0(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x826dc7f0
	if (!cr6.eq) goto loc_826DC7F0;
	// bl 0x826cc580
	ctx.lr = 0x826DC620;
	sub_826CC580(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x826dc7f0
	if (!cr6.eq) goto loc_826DC7F0;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,27184
	ctx.r11.s64 = ctx.r11.s64 + 27184;
	// lbz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplwi cr6,r10,1
	cr6.Compare<u32>(ctx.r10.u32, 1, xer);
	// bne cr6,0x826dc65c
	if (!cr6.eq) goto loc_826DC65C;
	// lhz r9,6(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// cmplwi cr6,r9,80
	cr6.Compare<u32>(ctx.r9.u32, 80, xer);
	// bne cr6,0x826dc65c
	if (!cr6.eq) goto loc_826DC65C;
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmpwi cr6,r11,1342
	cr6.Compare<i32>(ctx.r11.s32, 1342, xer);
	// blt cr6,0x826dc65c
	if (cr6.lt) goto loc_826DC65C;
	// cmpwi cr6,r11,1440
	cr6.Compare<i32>(ctx.r11.s32, 1440, xer);
	// ble cr6,0x826dcc80
	if (!cr6.gt) goto loc_826DCC80;
loc_826DC65C:
	// mr r31,r22
	ctx.r31.u64 = ctx.r22.u64;
loc_826DC660:
	// clrldi r8,r31,32
	ctx.r8.u64 = ctx.r31.u64 & 0xFFFFFFFF;
	// addi r3,r1,624
	ctx.r3.s64 = ctx.r1.s64 + 624;
	// std r8,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r8.u64);
	// lfd f10,96(r1)
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f9,f10
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = f64(ctx.f10.s64);
	// frsp f8,f9
	ctx.f8.f64 = f64(f32(ctx.f9.f64));
	// fmuls f0,f8,f30
	ctx.f0.f64 = f64(f32(ctx.f8.f64 * ctx.f30.f64));
	// fmuls f1,f0,f29
	ctx.f1.f64 = f64(f32(ctx.f0.f64 * ctx.f29.f64));
	// bl 0x82312358
	ctx.lr = 0x826DC684;
	sub_82312358(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DC694:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dc694
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DC694;
	// addi r6,r1,240
	ctx.r6.s64 = ctx.r1.s64 + 240;
	// addi r5,r1,208
	ctx.r5.s64 = ctx.r1.s64 + 208;
	// addi r4,r1,256
	ctx.r4.s64 = ctx.r1.s64 + 256;
	// addi r3,r1,224
	ctx.r3.s64 = ctx.r1.s64 + 224;
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// lvx128 v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// lvx128 v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,160
	ctx.r9.s64 = ctx.r1.s64 + 160;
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
	// addi r8,r1,176
	ctx.r8.s64 = ctx.r1.s64 + 176;
	// lvx128 v8,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,272
	ctx.r7.s64 = ctx.r1.s64 + 272;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r10,r1,560
	ctx.r10.s64 = ctx.r1.s64 + 560;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r11,r1,272
	ctx.r11.s64 = ctx.r1.s64 + 272;
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// li r9,8
	ctx.r9.s64 = 8;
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
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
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
	// stvx v7,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,288
	ctx.r6.s64 = ctx.r1.s64 + 288;
	// vmrghw v5,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// stvx v6,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,304
	ctx.r5.s64 = ctx.r1.s64 + 304;
	// vmrghw v4,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v5,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,320
	ctx.r4.s64 = ctx.r1.s64 + 320;
	// stvx v4,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DC7A8:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dc7a8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DC7A8;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r1,560
	ctx.r4.s64 = ctx.r1.s64 + 560;
	// addi r3,r28,1440
	ctx.r3.s64 = ctx.r28.s64 + 1440;
	// bl 0x8254a738
	ctx.lr = 0x826DC7CC;
	sub_8254A738(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r3,r28,1440
	ctx.r3.s64 = ctx.r28.s64 + 1440;
	// fmr f1,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f28.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x826DC7DC;
	sub_8254C9C0(ctx, base);
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// add r27,r3,r27
	ctx.r27.u64 = ctx.r3.u64 + ctx.r27.u64;
	// cmplwi cr6,r31,16
	cr6.Compare<u32>(ctx.r31.u32, 16, xer);
	// blt cr6,0x826dc660
	if (cr6.lt) goto loc_826DC660;
	// b 0x826dcc80
	goto loc_826DCC80;
loc_826DC7F0:
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// stfs f31,80(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r10,r1,88
	ctx.r10.s64 = ctx.r1.s64 + 88;
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r9,r1,84
	ctx.r9.s64 = ctx.r1.s64 + 84;
	// stfs f31,88(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r7,r1,84
	ctx.r7.s64 = ctx.r1.s64 + 84;
	// lvlx v0,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v12,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,88
	ctx.r6.s64 = ctx.r1.s64 + 88;
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// lfs f0,-7272(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -7272);
	ctx.f0.f64 = f64(temp.f32);
	// addi r11,r1,400
	ctx.r11.s64 = ctx.r1.s64 + 400;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r3,r1,84
	ctx.r3.s64 = ctx.r1.s64 + 84;
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r10,r1,88
	ctx.r10.s64 = ctx.r1.s64 + 88;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// addi r31,r1,88
	ctx.r31.s64 = ctx.r1.s64 + 88;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,80
	ctx.r30.s64 = ctx.r1.s64 + 80;
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r20,r1,96
	ctx.r20.s64 = ctx.r1.s64 + 96;
	// lvlx v0,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,416
	ctx.r7.s64 = ctx.r1.s64 + 416;
	// lvlx v13,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f0,-10312(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10312);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r4,r1,84
	ctx.r4.s64 = ctx.r1.s64 + 84;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lfs f0,-7276(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -7276);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stvx v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,432
	ctx.r6.s64 = ctx.r1.s64 + 432;
	// lvlx v12,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// lvlx v0,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stfs f31,88(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,-11112(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11112);
	ctx.f0.f64 = f64(temp.f32);
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r20
	temp.u32 = ctx.r20.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// addi r11,r1,448
	ctx.r11.s64 = ctx.r1.s64 + 448;
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// lfs f0,-13756(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + -13756);
	ctx.f0.f64 = f64(temp.f32);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r31,r1,84
	ctx.r31.s64 = ctx.r1.s64 + 84;
	// addi r30,r1,88
	ctx.r30.s64 = ctx.r1.s64 + 88;
	// addi r20,r1,80
	ctx.r20.s64 = ctx.r1.s64 + 80;
	// addi r19,r1,96
	ctx.r19.s64 = ctx.r1.s64 + 96;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r18,r1,80
	ctx.r18.s64 = ctx.r1.s64 + 80;
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r17,r1,96
	ctx.r17.s64 = ctx.r1.s64 + 96;
	// lvlx v13,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,464
	ctx.r10.s64 = ctx.r1.s64 + 464;
	// lvlx v0,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r4,r1,84
	ctx.r4.s64 = ctx.r1.s64 + 84;
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,-10508(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10508);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,480
	ctx.r9.s64 = ctx.r1.s64 + 480;
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,84
	ctx.r8.s64 = ctx.r1.s64 + 84;
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,-11724(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11724);
	ctx.f0.f64 = f64(temp.f32);
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,496
	ctx.r11.s64 = ctx.r1.s64 + 496;
	// lvlx v12,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// lvlx v11,0,r19
	temp.u32 = ctx.r19.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r30,10
	ctx.r30.s64 = 10;
	// lvlx v0,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r19,r1,88
	ctx.r19.s64 = ctx.r1.s64 + 88;
	// lvlx v13,0,r20
	temp.u32 = ctx.r20.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r20,r1,84
	ctx.r20.s64 = ctx.r1.s64 + 84;
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r31,r1,400
	ctx.r31.s64 = ctx.r1.s64 + 400;
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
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
	// lfs f0,-10512(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10512);
	ctx.f0.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r8,r1,512
	ctx.r8.s64 = ctx.r1.s64 + 512;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,528
	ctx.r7.s64 = ctx.r1.s64 + 528;
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f0,17164(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 17164);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stvx v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,544
	ctx.r6.s64 = ctx.r1.s64 + 544;
	// lvlx v0,0,r20
	temp.u32 = ctx.r20.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r19
	temp.u32 = ctx.r19.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r18
	temp.u32 = ctx.r18.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r17
	temp.u32 = ctx.r17.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_826DCAE4:
	// addi r3,r1,624
	ctx.r3.s64 = ctx.r1.s64 + 624;
	// lvx128 v1,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x823dd7d0
	ctx.lr = 0x826DCAF0;
	sub_823DD7D0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DCB00:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dcb00
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DCB00;
	// addi r4,r1,240
	ctx.r4.s64 = ctx.r1.s64 + 240;
	// addi r3,r1,208
	ctx.r3.s64 = ctx.r1.s64 + 208;
	// addi r11,r1,256
	ctx.r11.s64 = ctx.r1.s64 + 256;
	// addi r10,r1,224
	ctx.r10.s64 = ctx.r1.s64 + 224;
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// lvx128 v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,144
	ctx.r8.s64 = ctx.r1.s64 + 144;
	// lvx128 v11,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,160
	ctx.r7.s64 = ctx.r1.s64 + 160;
	// lvx128 v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v10,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v7,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v9,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,176
	ctx.r6.s64 = ctx.r1.s64 + 176;
	// lvx128 v8,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,272
	ctx.r4.s64 = ctx.r1.s64 + 272;
	// lwz r11,1040(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1040);
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r3,r28,1040
	ctx.r3.s64 = ctx.r28.s64 + 1040;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// lwz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// lvx128 v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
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
	// stvx v3,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,288
	ctx.r11.s64 = ctx.r1.s64 + 288;
	// vmrghw v1,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// stvx v2,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v2.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,304
	ctx.r10.s64 = ctx.r1.s64 + 304;
	// vmrghw v31,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v1,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,320
	ctx.r9.s64 = ctx.r1.s64 + 320;
	// stvx v31,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r5
	ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x826DCC18;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lhz r11,1070(r28)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r28.u32 + 1070);
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x826DCC2C;
	sub_8277F4C0(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8277f988
	ctx.lr = 0x826DCC34;
	sub_8277F988(ctx, base);
	// addi r10,r1,272
	ctx.r10.s64 = ctx.r1.s64 + 272;
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// stb r22,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r22.u8);
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
loc_826DCC48:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x826dcc48
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DCC48;
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f28.f64;
	// addi r3,r28,1040
	ctx.r3.s64 = ctx.r28.s64 + 1040;
	// bl 0x8254c9c0
	ctx.lr = 0x826DCC6C;
	sub_8254C9C0(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// add r27,r3,r27
	ctx.r27.u64 = ctx.r3.u64 + ctx.r27.u64;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// bne cr6,0x826dcae4
	if (!cr6.eq) goto loc_826DCAE4;
loc_826DCC80:
	// lwz r11,12600(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 12600);
	// addi r3,r28,12600
	ctx.r3.s64 = ctx.r28.s64 + 12600;
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x826DCC94;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lhz r11,12630(r28)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r28.u32 + 12630);
	// addi r10,r1,560
	ctx.r10.s64 = ctx.r1.s64 + 560;
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// addi r11,r1,208
	ctx.r11.s64 = ctx.r1.s64 + 208;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DCCAC:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dccac
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DCCAC;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x826DCCCC;
	sub_8277F4C0(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8277f988
	ctx.lr = 0x826DCCD4;
	sub_8277F988(ctx, base);
	// addi r11,r1,560
	ctx.r11.s64 = ctx.r1.s64 + 560;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// stb r22,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r22.u8);
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DCCE8:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dcce8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DCCE8;
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f28.f64;
	// addi r3,r28,12600
	ctx.r3.s64 = ctx.r28.s64 + 12600;
	// bl 0x8254c9c0
	ctx.lr = 0x826DCD0C;
	sub_8254C9C0(ctx, base);
	// cmplwi cr6,r26,0
	cr6.Compare<u32>(ctx.r26.u32, 0, xer);
	// add r27,r3,r27
	ctx.r27.u64 = ctx.r3.u64 + ctx.r27.u64;
	// bne cr6,0x826dce24
	if (!cr6.eq) goto loc_826DCE24;
	// cmplwi cr6,r23,0
	cr6.Compare<u32>(ctx.r23.u32, 0, xer);
	// bne cr6,0x826dce24
	if (!cr6.eq) goto loc_826DCE24;
	// rlwinm r4,r25,0,26,26
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 0) & 0x20;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// bne cr6,0x826dce24
	if (!cr6.eq) goto loc_826DCE24;
	// addi r29,r1,192
	ctx.r29.s64 = ctx.r1.s64 + 192;
	// li r30,3
	ctx.r30.s64 = 3;
loc_826DCD34:
	// lhz r31,0(r29)
	ctx.r31.u64 = REX_LOAD_U16(ctx.r29.u32 + 0);
	// bl 0x826cb9c8
	ctx.lr = 0x826DCD3C;
	sub_826CB9C8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x826dcd60
	if (cr6.eq) goto loc_826DCD60;
	// cmplwi cr6,r31,85
	cr6.Compare<u32>(ctx.r31.u32, 85, xer);
	// bne cr6,0x826dcd54
	if (!cr6.eq) goto loc_826DCD54;
	// li r31,86
	ctx.r31.s64 = 86;
	// b 0x826dcd60
	goto loc_826DCD60;
loc_826DCD54:
	// cmplwi cr6,r31,87
	cr6.Compare<u32>(ctx.r31.u32, 87, xer);
	// bne cr6,0x826dcd60
	if (!cr6.eq) goto loc_826DCD60;
	// li r31,88
	ctx.r31.s64 = 88;
loc_826DCD60:
	// rlwinm r11,r31,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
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
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x826DCD84;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lhz r9,30(r31)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r31.u32 + 30);
	// addi r10,r1,560
	ctx.r10.s64 = ctx.r1.s64 + 560;
	// extsh r4,r9
	ctx.r4.s64 = ctx.r9.s16;
	// addi r11,r1,208
	ctx.r11.s64 = ctx.r1.s64 + 208;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DCD9C:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dcd9c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DCD9C;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x826DCDBC;
	sub_8277F4C0(ctx, base);
	// mr r4,r21
	ctx.r4.u64 = ctx.r21.u64;
	// bl 0x8277f988
	ctx.lr = 0x826DCDC4;
	sub_8277F988(ctx, base);
	// addi r11,r1,560
	ctx.r11.s64 = ctx.r1.s64 + 560;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// stb r22,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r22.u8);
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DCDD8:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dcdd8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DCDD8;
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// fmr f1,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f28.f64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8254c9c0
	ctx.lr = 0x826DCDFC;
	sub_8254C9C0(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r29,r29,2
	ctx.r29.s64 = ctx.r29.s64 + 2;
	// add r27,r3,r27
	ctx.r27.u64 = ctx.r3.u64 + ctx.r27.u64;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// bne cr6,0x826dcd34
	if (!cr6.eq) goto loc_826DCD34;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// addi r1,r1,848
	ctx.r1.s64 = ctx.r1.s64 + 848;
	// addi r12,r1,-128
	ctx.r12.s64 = ctx.r1.s64 + -128;
	// bl 0x82a03ac4
	ctx.lr = 0x826DCE20;
	__restfpr_28(ctx, base);
	// b 0x82a02e1c
	__restgprlr_17(ctx, base);
	return;
loc_826DCE24:
	// addi r4,r1,336
	ctx.r4.s64 = ctx.r1.s64 + 336;
	// mr r3,r24
	ctx.r3.u64 = ctx.r24.u64;
	// bl 0x826d61a0
	ctx.lr = 0x826DCE30;
	sub_826D61A0(ctx, base);
	// cmplwi cr6,r23,0
	cr6.Compare<u32>(ctx.r23.u32, 0, xer);
	// beq cr6,0x826dcf88
	if (cr6.eq) goto loc_826DCF88;
	// addi r6,r1,84
	ctx.r6.s64 = ctx.r1.s64 + 84;
	// lfs f0,0(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// stfs f31,80(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// vspltisw v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_set1_epi32(int(0x0)));
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r1,336
	ctx.r11.s64 = ctx.r1.s64 + 336;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,368
	ctx.r9.s64 = ctx.r1.s64 + 368;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v0,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 57), 4));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vupkd3d128 v0,v9,4
	vTemp.s32[3] = ctx.v9.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v9.s16[1];
	vTemp.s32[2] = ctx.v9.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v9.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// vrlimi128 v12,v11,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// addi r10,r1,352
	ctx.r10.s64 = ctx.r1.s64 + 352;
	// lvx128 v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,384
	ctx.r8.s64 = ctx.r1.s64 + 384;
	// addi r7,r1,128
	ctx.r7.s64 = ctx.r1.s64 + 128;
	// vpermwi128 v9,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// vrlimi128 v13,v12,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 78), 3));
	// vpermwi128 v12,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v11,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vrlimi128 v0,v13,14,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// vmrghw v8,v12,v9
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrglw v9,v12,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v12,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v0,v8,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v13,v9,v11
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrglw v12,v8,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrglw v11,v9,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// lvx128 v9,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v8,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// addi r10,r1,336
	ctx.r10.s64 = ctx.r1.s64 + 336;
	// vmsum4fp128 v7,v10,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v6,v10,v12
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v5,v10,v11
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// lvx128 v10,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v30,v10,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v29,v10,v11
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v4,v9,v0
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v3,v9,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v2,v9,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v1,v10,v0
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v31,v10,v13
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// lvx128 v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v13,v10,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v0,v10,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v11,v10,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw v10,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v8,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v5,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrghw v30,v10,v8
	simde_mm_store_si128((simde__m128i*)ctx.v30.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v7,v4,v3
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v9,v2,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw v6,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v29,v7,v9
	simde_mm_store_si128((simde__m128i*)ctx.v29.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// stvx v30,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,144
	ctx.r6.s64 = ctx.r1.s64 + 144;
	// vmrghw v28,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v28.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v13,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// stvx v29,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,160
	ctx.r5.s64 = ctx.r1.s64 + 160;
	// vmrghw v27,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v27.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v28,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v28.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,176
	ctx.r4.s64 = ctx.r1.s64 + 176;
	// stvx v27,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v27.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DCF70:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dcf70
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DCF70;
	// b 0x826dd0e0
	goto loc_826DD0E0;
loc_826DCF88:
	// cmplwi cr6,r26,0
	cr6.Compare<u32>(ctx.r26.u32, 0, xer);
	// beq cr6,0x826dd0e0
	if (cr6.eq) goto loc_826DD0E0;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f31,80(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r10,r1,84
	ctx.r10.s64 = ctx.r1.s64 + 84;
	// stfs f31,96(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r9,r1,88
	ctx.r9.s64 = ctx.r1.s64 + 88;
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// vspltisw v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// lfs f0,-14636(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14636);
	ctx.f0.f64 = f64(temp.f32);
	// addi r6,r1,336
	ctx.r6.s64 = ctx.r1.s64 + 336;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r5,r1,352
	ctx.r5.s64 = ctx.r1.s64 + 352;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,368
	ctx.r4.s64 = ctx.r1.s64 + 368;
	// lvlx v13,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,384
	ctx.r3.s64 = ctx.r1.s64 + 384;
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v0,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 57), 4));
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vupkd3d128 v0,v9,4
	vTemp.s32[3] = ctx.v9.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v9.s16[1];
	vTemp.s32[2] = ctx.v9.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v9.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// vrlimi128 v12,v11,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvx128 v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,128
	ctx.r8.s64 = ctx.r1.s64 + 128;
	// addi r10,r1,336
	ctx.r10.s64 = ctx.r1.s64 + 336;
	// vpermwi128 v9,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// vrlimi128 v13,v12,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 78), 3));
	// vpermwi128 v12,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v11,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// li r9,8
	ctx.r9.s64 = 8;
	// vrlimi128 v0,v13,14,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// vmrghw v8,v12,v9
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrglw v9,v12,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v12,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v0,v8,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v13,v9,v11
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrglw v12,v8,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrglw v11,v9,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// lvx128 v9,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v8,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v7,v10,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v6,v10,v12
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v5,v10,v11
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// lvx128 v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v4,v9,v0
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v3,v9,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v2,v9,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v1,v10,v0
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v31,v10,v13
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v30,v10,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v29,v10,v11
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// lvx128 v10,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v13,v10,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v0,v10,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v11,v10,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw v10,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v8,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v7,v4,v3
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v26,v10,v8
	simde_mm_store_si128((simde__m128i*)ctx.v26.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v9,v2,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw v6,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v5,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrghw v25,v7,v9
	simde_mm_store_si128((simde__m128i*)ctx.v25.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v26,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v26.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,144
	ctx.r7.s64 = ctx.r1.s64 + 144;
	// vmrghw v24,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v24.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v13,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// stvx v25,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,160
	ctx.r6.s64 = ctx.r1.s64 + 160;
	// vmrghw v23,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v23.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v24,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v24.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,176
	ctx.r5.s64 = ctx.r1.s64 + 176;
	// stvx v23,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v23.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DD0CC:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dd0cc
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DD0CC;
loc_826DD0E0:
	// addi r29,r1,192
	ctx.r29.s64 = ctx.r1.s64 + 192;
	// li r30,3
	ctx.r30.s64 = 3;
loc_826DD0E8:
	// lhz r31,0(r29)
	ctx.r31.u64 = REX_LOAD_U16(ctx.r29.u32 + 0);
	// bl 0x826cb9c8
	ctx.lr = 0x826DD0F0;
	sub_826CB9C8(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x826dd114
	if (cr6.eq) goto loc_826DD114;
	// cmplwi cr6,r31,85
	cr6.Compare<u32>(ctx.r31.u32, 85, xer);
	// bne cr6,0x826dd108
	if (!cr6.eq) goto loc_826DD108;
	// li r31,86
	ctx.r31.s64 = 86;
	// b 0x826dd114
	goto loc_826DD114;
loc_826DD108:
	// cmplwi cr6,r31,87
	cr6.Compare<u32>(ctx.r31.u32, 87, xer);
	// bne cr6,0x826dd114
	if (!cr6.eq) goto loc_826DD114;
	// li r31,88
	ctx.r31.s64 = 88;
loc_826DD114:
	// rlwinm r11,r31,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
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
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x826DD138;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lhz r9,30(r31)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r31.u32 + 30);
	// addi r10,r1,560
	ctx.r10.s64 = ctx.r1.s64 + 560;
	// extsh r4,r9
	ctx.r4.s64 = ctx.r9.s16;
	// addi r11,r1,336
	ctx.r11.s64 = ctx.r1.s64 + 336;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DD150:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dd150
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DD150;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x826DD170;
	sub_8277F4C0(ctx, base);
	// mr r4,r21
	ctx.r4.u64 = ctx.r21.u64;
	// bl 0x8277f988
	ctx.lr = 0x826DD178;
	sub_8277F988(ctx, base);
	// addi r11,r1,560
	ctx.r11.s64 = ctx.r1.s64 + 560;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// stb r22,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r22.u8);
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_826DD18C:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826dd18c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_826DD18C;
	// mr r5,r21
	ctx.r5.u64 = ctx.r21.u64;
	// fmr f1,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f28.f64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8254c9c0
	ctx.lr = 0x826DD1B0;
	sub_8254C9C0(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r29,r29,2
	ctx.r29.s64 = ctx.r29.s64 + 2;
	// add r27,r3,r27
	ctx.r27.u64 = ctx.r3.u64 + ctx.r27.u64;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// bne cr6,0x826dd0e8
	if (!cr6.eq) goto loc_826DD0E8;
loc_826DD1C4:
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// addi r1,r1,848
	ctx.r1.s64 = ctx.r1.s64 + 848;
	// addi r12,r1,-128
	ctx.r12.s64 = ctx.r1.s64 + -128;
	// bl 0x82a03ac4
	ctx.lr = 0x826DD1D4;
	__restfpr_28(ctx, base);
	// b 0x82a02e1c
	__restgprlr_17(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82791BE8) {
	REX_FUNC_PROLOGUE();
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x82b5e5ac
	REX_MUSTTAIL return __imp__MmFreePhysicalMemory(ctx, base);
}

DEFINE_REX_FUNC(sub_82792040) {
	REX_FUNC_PROLOGUE();
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// b 0x82b5e1fc
	REX_MUSTTAIL return __imp__XamInputGetState(ctx, base);
}

DEFINE_REX_FUNC(sub_827922E0) {
	REX_FUNC_PROLOGUE();
	// li r7,0
	ctx.r7.s64 = 0;
	// b 0x82792230
	REX_MUSTTAIL return sub_82792230(ctx, base);
}

DEFINE_REX_FUNC(sub_827925F8) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// addi r31,r1,-96
	ctx.r31.s64 = ctx.r1.s64 + -96;
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// lwz r10,256(r13)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r13.u32 + 256);
	// lwz r10,356(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 356);
	// lwz r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8279262C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// mr r8,r8
	ctx.r8.u64 = ctx.r8.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82b5e67c
	ctx.lr = 0x8279263C;
	__imp__KeBugCheck(ctx, base);
}

DEFINE_REX_FUNC(sub_82796B70) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// std r31,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
	// addi r31,r12,-320
	ctx.r31.s64 = ctx.r12.s64 + -320;
	// std r27,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r27.u64);
	// std r22,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.r22.u64);
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-32(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, ctx.r12.u32);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// cmplwi cr6,r22,0
	cr6.Compare<u32>(ctx.r22.u32, 0, xer);
	// beq cr6,0x82796b9c
	if (cr6.eq) goto loc_82796B9C;
	// lwz r3,1408(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 1408);
	// bl 0x82b5e26c
	ctx.lr = 0x82796B9C;
	__imp__RtlLeaveCriticalSection(ctx, base);
loc_82796B9C:
	// lwz r1,0(r1)
	ctx.r1.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 0);
	// ld r31,-8(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// ld r27,-16(r1)
	ctx.r27.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// ld r22,-24(r1)
	ctx.r22.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// lwz r12,-32(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -32);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8279BC10) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x8279BC18;
	__savegprlr_27(ctx, base);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stw r31,212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 212, ctx.r31.u32);
	// bl 0x82312358
	ctx.lr = 0x8279BC2C;
	sub_82312358(ctx, base);
	// lvx128 v13,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r28,r3,16
	ctx.r28.s64 = ctx.r3.s64 + 16;
	// lvsr v0,r0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_load_si128((simde__m128i*)&kVectorShiftTableR[(temp.u32 & 0xF) * 16]));
	// addi r27,r3,32
	ctx.r27.s64 = ctx.r3.s64 + 32;
	// vperm v13,v13,v13,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, rex::ppc::simd::PermuteBytes(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// addi r3,r3,48
	ctx.r3.s64 = ctx.r3.s64 + 48;
	// li r11,4
	ctx.r11.s64 = 4;
	// li r10,8
	ctx.r10.s64 = 8;
	// lvx128 v12,r0,r28
	ea = (ctx.r28.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r9,12
	ctx.r9.s64 = 12;
	// lvx128 v11,r0,r27
	ea = (ctx.r27.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vperm v12,v12,v12,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, rex::ppc::simd::PermuteBytes(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// lvx128 v10,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r8,16
	ctx.r8.s64 = 16;
	// li r7,20
	ctx.r7.s64 = 20;
	// vperm v11,v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, rex::ppc::simd::PermuteBytes(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// stvewx v13,r0,r31
	ea = (ctx.r31.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v13.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r3,212(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// li r6,24
	ctx.r6.s64 = 24;
	// vperm v0,v10,v10,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, rex::ppc::simd::PermuteBytes(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// li r5,28
	ctx.r5.s64 = 28;
	// li r4,32
	ctx.r4.s64 = 32;
	// li r30,36
	ctx.r30.s64 = 36;
	// stvewx v13,r3,r11
	ea = (ctx.r3.u32 + ctx.r11.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v13.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// li r29,40
	ctx.r29.s64 = 40;
	// stvewx v13,r11,r10
	ea = (ctx.r11.u32 + ctx.r10.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v13.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// li r10,44
	ctx.r10.s64 = 44;
	// stvewx v13,r11,r9
	ea = (ctx.r11.u32 + ctx.r9.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v13.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// li r9,48
	ctx.r9.s64 = 48;
	// stvewx v12,r11,r8
	ea = (ctx.r11.u32 + ctx.r8.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v12.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// li r8,52
	ctx.r8.s64 = 52;
	// stvewx v12,r11,r7
	ea = (ctx.r11.u32 + ctx.r7.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v12.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// li r7,56
	ctx.r7.s64 = 56;
	// stvewx v12,r11,r6
	ea = (ctx.r11.u32 + ctx.r6.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v12.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// li r6,60
	ctx.r6.s64 = 60;
	// stvewx v12,r11,r5
	ea = (ctx.r11.u32 + ctx.r5.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v12.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// stvewx v11,r11,r4
	ea = (ctx.r11.u32 + ctx.r4.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v11.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// stvewx v11,r11,r30
	ea = (ctx.r11.u32 + ctx.r30.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v11.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// stvewx v11,r11,r29
	ea = (ctx.r11.u32 + ctx.r29.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v11.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// stvewx v11,r11,r10
	ea = (ctx.r11.u32 + ctx.r10.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v11.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// stvewx v0,r11,r9
	ea = (ctx.r11.u32 + ctx.r9.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v0.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// stvewx v0,r11,r8
	ea = (ctx.r11.u32 + ctx.r8.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v0.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// stvewx v0,r11,r7
	ea = (ctx.r11.u32 + ctx.r7.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v0.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r11,212(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// stvewx v0,r11,r6
	ea = (ctx.r11.u32 + ctx.r6.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v0.u32[3 - ((ea & 0xF) >> 2)]);
	// lwz r3,212(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 212);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827AEF58) {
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
	// lwz r11,96(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 96);
	// lwz r9,100(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 100);
	// mullw r11,r11,r4
	ctx.r11.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r4.s32);
	// lwz r10,32(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 32);
	// mullw r9,r9,r5
	ctx.r9.s64 = static_cast<i64>(ctx.r9.s32) * static_cast<i64>(ctx.r5.s32);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,104(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 104);
	// rlwinm r10,r10,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bge cr6,0x827af034
	if (!cr6.lt) goto loc_827AF034;
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// lfs f0,-13904(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -13904);
	ctx.f0.f64 = f64(temp.f32);
loc_827AEF9C:
	// lbz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// clrlwi r9,r9,28
	ctx.r9.u64 = ctx.r9.u32 & 0xF;
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lfd f13,80(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f13
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(ctx.f13.s64);
	// frsp f13,f13
	ctx.f13.f64 = f64(f32(ctx.f13.f64));
	// fmuls f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// stfs f13,0(r6)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r6.u32 + 0, temp.u32);
	// lhz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// rlwinm r9,r9,28,28,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 28) & 0xF;
	// clrlwi r9,r9,16
	ctx.r9.u64 = ctx.r9.u32 & 0xFFFF;
	// std r9,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r9.u64);
	// lfd f13,88(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f13,f13
	ctx.f13.f64 = f64(ctx.f13.s64);
	// frsp f13,f13
	ctx.f13.f64 = f64(f32(ctx.f13.f64));
	// fmuls f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// stfs f13,4(r6)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r6.u32 + 4, temp.u32);
	// lhz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// clrlwi r9,r9,28
	ctx.r9.u64 = ctx.r9.u32 & 0xF;
	// std r9,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r9.u64);
	// lfd f13,96(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f13,f13
	ctx.f13.f64 = f64(ctx.f13.s64);
	// frsp f13,f13
	ctx.f13.f64 = f64(f32(ctx.f13.f64));
	// fmuls f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// stfs f13,8(r6)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r6.u32 + 8, temp.u32);
	// lhz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// rlwinm r9,r9,20,12,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 20) & 0xFFFFF;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// clrlwi r9,r9,16
	ctx.r9.u64 = ctx.r9.u32 & 0xFFFF;
	// std r9,104(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 104, ctx.r9.u64);
	// lfd f13,104(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 104);
	// fcfid f13,f13
	ctx.f13.f64 = f64(ctx.f13.s64);
	// frsp f13,f13
	ctx.f13.f64 = f64(f32(ctx.f13.f64));
	// fmuls f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// stfs f13,12(r6)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r6.u32 + 12, temp.u32);
	// addi r6,r6,16
	ctx.r6.s64 = ctx.r6.s64 + 16;
	// blt cr6,0x827aef9c
	if (cr6.lt) goto loc_827AEF9C;
loc_827AF034:
	// lwz r11,24(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 24);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x827af050
	if (cr6.eq) goto loc_827AF050;
	// lwz r11,104(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 104);
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// subf r4,r11,r6
	ctx.r4.u64 = ctx.r6.u64 - ctx.r11.u64;
	// bl 0x827a7fb8
	ctx.lr = 0x827AF050;
	sub_827A7FB8(ctx, base);
loc_827AF050:
	// lwz r11,16(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x827af06c
	if (cr6.eq) goto loc_827AF06C;
	// lwz r11,104(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 104);
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// subf r4,r11,r6
	ctx.r4.u64 = ctx.r6.u64 - ctx.r11.u64;
	// bl 0x827a8280
	ctx.lr = 0x827AF06C;
	sub_827A8280(ctx, base);
loc_827AF06C:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_827B72C0) {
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
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x827b72f8
	if (!cr6.eq) goto loc_827B72F8;
	// lis r3,-30602
	ctx.r3.s64 = -2005532672;
	// ori r3,r3,2156
	ctx.r3.u64 = ctx.r3.u64 | 2156;
	// b 0x827b734c
	goto loc_827B734C;
loc_827B72EC:
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// cmpwi cr6,r11,13
	cr6.Compare<i32>(ctx.r11.s32, 13, xer);
	// beq cr6,0x827b7310
	if (cr6.eq) goto loc_827B7310;
loc_827B72F8:
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827b6dd0
	ctx.lr = 0x827B7304;
	sub_827B6DD0(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// bge 0x827b72ec
	if (!cr0.lt) goto loc_827B72EC;
	// b 0x827b734c
	goto loc_827B734C;
loc_827B7310:
	// lwz r3,104(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r10,4(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// stw r10,104(r31)
	REX_STORE_U32(ctx.r31.u32 + 104, ctx.r10.u32);
	// stw r11,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r11.u32);
	// bl 0x827b3d70
	ctx.lr = 0x827B732C;
	sub_827B3D70(ctx, base);
	// lwz r11,104(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq 0x827b7340
	if (cr0.eq) goto loc_827B7340;
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// b 0x827b7344
	goto loc_827B7344;
loc_827B7340:
	// li r11,1
	ctx.r11.s64 = 1;
loc_827B7344:
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r11,664(r31)
	REX_STORE_U32(ctx.r31.u32 + 664, ctx.r11.u32);
loc_827B734C:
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

DEFINE_REX_FUNC(sub_827BCF58) {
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
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// bl 0x82793178
	ctx.lr = 0x827BCF78;
	sub_82793178(ctx, base);
	// lwz r31,32(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// cmplwi r31,0
	cr0.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq 0x827bcf98
	if (cr0.eq) goto loc_827BCF98;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827bcf58
	ctx.lr = 0x827BCF8C;
	sub_827BCF58(ctx, base);
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82793178
	ctx.lr = 0x827BCF98;
	sub_82793178(ctx, base);
loc_827BCF98:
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

DEFINE_REX_FUNC(sub_827C1870) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x827C1878;
	__savegprlr_27(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// lwz r28,60(r11)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// cmplwi r28,0
	cr0.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq 0x827c1984
	if (cr0.eq) goto loc_827C1984;
loc_827C1890:
	// lwz r29,4(r28)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
	// li r30,0
	ctx.r30.s64 = 0;
	// li r31,0
	ctx.r31.s64 = 0;
loc_827C189C:
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r4,4(r28)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
	// bl 0x82a03410
	ctx.lr = 0x827C18A8;
	sub_82A03410(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne 0x827c190c
	if (!cr0.eq) goto loc_827C190C;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lwz r3,0(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8279c198
	ctx.lr = 0x827C18C0;
	sub_8279C198(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// blt 0x827c1900
	if (cr0.lt) goto loc_827C1900;
	// lwz r11,16(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 16);
	// lwz r10,84(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x827c18e8
	if (!cr6.eq) goto loc_827C18E8;
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// bne cr6,0x827c1900
	if (!cr6.eq) goto loc_827C1900;
	// mr r30,r28
	ctx.r30.u64 = ctx.r28.u64;
	// b 0x827c1900
	goto loc_827C1900;
loc_827C18E8:
	// rlwinm r11,r11,0,0,15
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFF0000;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x827c1900
	if (!cr6.eq) goto loc_827C1900;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// bne cr6,0x827c1900
	if (!cr6.eq) goto loc_827C1900;
	// mr r31,r28
	ctx.r31.u64 = ctx.r28.u64;
loc_827C1900:
	// lwz r28,40(r28)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r28.u32 + 40);
	// cmplwi r28,0
	cr0.Compare<u32>(ctx.r28.u32, 0, xer);
	// bne 0x827c189c
	if (!cr0.eq) goto loc_827C189C;
loc_827C190C:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// bne cr6,0x827c1920
	if (!cr6.eq) goto loc_827C1920;
	// mr r30,r31
	ctx.r30.u64 = ctx.r31.u64;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x827c197c
	if (cr6.eq) goto loc_827C197C;
loc_827C1920:
	// li r7,4
	ctx.r7.s64 = 4;
	// lwz r4,4(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// li r6,1
	ctx.r6.s64 = 1;
	// lwz r3,8(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 8);
	// li r5,2897
	ctx.r5.s64 = 2897;
	// bl 0x82818100
	ctx.lr = 0x827C1938;
	sub_82818100(ctx, base);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// cmpwi cr6,r29,-1
	cr6.Compare<i32>(ctx.r29.s32, -1, xer);
	// beq cr6,0x827c1990
	if (cr6.eq) goto loc_827C1990;
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r30,r30,8
	ctx.r30.s64 = ctx.r30.s64 + 8;
loc_827C194C:
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// lfd f1,0(r30)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r30.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r3,8(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 8);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x828181a0
	ctx.lr = 0x827C1964;
	sub_828181A0(ctx, base);
	// cmpwi cr6,r3,-1
	cr6.Compare<i32>(ctx.r3.s32, -1, xer);
	// beq cr6,0x827c1990
	if (cr6.eq) goto loc_827C1990;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// addi r30,r30,8
	ctx.r30.s64 = ctx.r30.s64 + 8;
	// cmplwi cr6,r31,4
	cr6.Compare<u32>(ctx.r31.u32, 4, xer);
	// blt cr6,0x827c194c
	if (cr6.lt) goto loc_827C194C;
loc_827C197C:
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// bne cr6,0x827c1890
	if (!cr6.eq) goto loc_827C1890;
loc_827C1984:
	// li r3,0
	ctx.r3.s64 = 0;
loc_827C1988:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_827C1990:
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,14
	ctx.r3.u64 = ctx.r3.u64 | 14;
	// b 0x827c1988
	goto loc_827C1988;
}

DEFINE_REX_FUNC(sub_827D6C10) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x827D6C18;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// mr r29,r7
	ctx.r29.u64 = ctx.r7.u64;
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827D6C38;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// rlwinm r11,r31,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 4) & 0xFFFFFFF0;
	// rlwinm r5,r29,4,0,27
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 4) & 0xFFFFFFF0;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// add r3,r11,r3
	ctx.r3.u64 = ctx.r11.u64 + ctx.r3.u64;
	// bl 0x82a02e70
	ctx.lr = 0x827D6C4C;
	sub_82A02E70(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827D9DF0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x827D9DF8;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r27,r6
	ctx.r27.u64 = ctx.r6.u64;
	// li r31,0
	ctx.r31.s64 = 0;
	// lhz r11,10(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 10);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// lwz r11,16(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// rlwinm r11,r11,0,0,15
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFF0000;
	// bne 0x827da070
	if (!cr0.eq) goto loc_827DA070;
	// lis r10,21592
	ctx.r10.s64 = 1415053312;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x827da018
	if (cr6.eq) goto loc_827DA018;
	// lis r10,-2
	ctx.r10.s64 = -131072;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x827d9f3c
	if (cr6.eq) goto loc_827D9F3C;
	// lis r10,-1
	ctx.r10.s64 = -65536;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x827da0e8
	if (!cr6.eq) goto loc_827DA0E8;
	// lhz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 4);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827d9efc
	if (cr6.lt) goto loc_827D9EFC;
	// beq cr6,0x827d9eb0
	if (cr6.eq) goto loc_827D9EB0;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// bge cr6,0x827da0e8
	if (!cr6.lt) goto loc_827DA0E8;
	// lhz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827d9ea4
	if (cr6.lt) goto loc_827D9EA4;
	// beq cr6,0x827d9e98
	if (cr6.eq) goto loc_827D9E98;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// blt cr6,0x827d9e8c
	if (cr6.lt) goto loc_827D9E8C;
	// bne cr6,0x827da0e8
	if (!cr6.eq) goto loc_827DA0E8;
loc_827D9E80:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,27104
	ctx.r31.s64 = ctx.r11.s64 + 27104;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9E8C:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,27464
	ctx.r31.s64 = ctx.r11.s64 + 27464;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9E98:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,27248
	ctx.r31.s64 = ctx.r11.s64 + 27248;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9EA4:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,27104
	ctx.r31.s64 = ctx.r11.s64 + 27104;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9EB0:
	// lhz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827d9ef0
	if (cr6.lt) goto loc_827D9EF0;
	// beq cr6,0x827d9ee4
	if (cr6.eq) goto loc_827D9EE4;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// blt cr6,0x827d9ed8
	if (cr6.lt) goto loc_827D9ED8;
	// bne cr6,0x827da0e8
	if (!cr6.eq) goto loc_827DA0E8;
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,27024
	ctx.r31.s64 = ctx.r11.s64 + 27024;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9ED8:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26984
	ctx.r31.s64 = ctx.r11.s64 + 26984;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9EE4:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26896
	ctx.r31.s64 = ctx.r11.s64 + 26896;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9EF0:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26984
	ctx.r31.s64 = ctx.r11.s64 + 26984;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9EFC:
	// lhz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827d9f30
	if (cr6.lt) goto loc_827D9F30;
	// beq cr6,0x827da0a4
	if (cr6.eq) goto loc_827DA0A4;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// blt cr6,0x827d9f24
	if (cr6.lt) goto loc_827D9F24;
	// bne cr6,0x827da0e8
	if (!cr6.eq) goto loc_827DA0E8;
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26792
	ctx.r31.s64 = ctx.r11.s64 + 26792;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9F24:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26696
	ctx.r31.s64 = ctx.r11.s64 + 26696;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9F30:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26656
	ctx.r31.s64 = ctx.r11.s64 + 26656;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9F3C:
	// lhz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 4);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827d9fd8
	if (cr6.lt) goto loc_827D9FD8;
	// beq cr6,0x827d9f98
	if (cr6.eq) goto loc_827D9F98;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// bge cr6,0x827da0e8
	if (!cr6.lt) goto loc_827DA0E8;
	// lhz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827d9f8c
	if (cr6.lt) goto loc_827D9F8C;
	// beq cr6,0x827d9f80
	if (cr6.eq) goto loc_827D9F80;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// blt cr6,0x827d9f74
	if (cr6.lt) goto loc_827D9F74;
	// bne cr6,0x827da0e8
	if (!cr6.eq) goto loc_827DA0E8;
	// b 0x827da0c8
	goto loc_827DA0C8;
loc_827D9F74:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26320
	ctx.r31.s64 = ctx.r11.s64 + 26320;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9F80:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26112
	ctx.r31.s64 = ctx.r11.s64 + 26112;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9F8C:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26512
	ctx.r31.s64 = ctx.r11.s64 + 26512;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9F98:
	// lhz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827d9fcc
	if (cr6.lt) goto loc_827D9FCC;
	// beq cr6,0x827d9fc0
	if (cr6.eq) goto loc_827D9FC0;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// blt cr6,0x827da0d4
	if (cr6.lt) goto loc_827DA0D4;
	// bne cr6,0x827da0e8
	if (!cr6.eq) goto loc_827DA0E8;
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26032
	ctx.r31.s64 = ctx.r11.s64 + 26032;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9FC0:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,25904
	ctx.r31.s64 = ctx.r11.s64 + 25904;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9FCC:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,25992
	ctx.r31.s64 = ctx.r11.s64 + 25992;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827D9FD8:
	// lhz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827da00c
	if (cr6.lt) goto loc_827DA00C;
	// beq cr6,0x827da0e0
	if (cr6.eq) goto loc_827DA0E0;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// blt cr6,0x827da000
	if (cr6.lt) goto loc_827DA000;
	// bne cr6,0x827da0e8
	if (!cr6.eq) goto loc_827DA0E8;
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,25800
	ctx.r31.s64 = ctx.r11.s64 + 25800;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827DA000:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,25704
	ctx.r31.s64 = ctx.r11.s64 + 25704;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827DA00C:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,25664
	ctx.r31.s64 = ctx.r11.s64 + 25664;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827DA018:
	// lhz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 4);
	// cmplwi cr6,r11,2
	cr6.Compare<u32>(ctx.r11.u32, 2, xer);
	// bne cr6,0x827da0e8
	if (!cr6.eq) goto loc_827DA0E8;
	// lhz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 2);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827da064
	if (cr6.lt) goto loc_827DA064;
	// beq cr6,0x827da058
	if (cr6.eq) goto loc_827DA058;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// blt cr6,0x827da04c
	if (cr6.lt) goto loc_827DA04C;
	// bne cr6,0x827da0e8
	if (!cr6.eq) goto loc_827DA0E8;
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,27664
	ctx.r31.s64 = ctx.r11.s64 + 27664;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827DA04C:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,27880
	ctx.r31.s64 = ctx.r11.s64 + 27880;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827DA058:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,27736
	ctx.r31.s64 = ctx.r11.s64 + 27736;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827DA064:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,27664
	ctx.r31.s64 = ctx.r11.s64 + 27664;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827DA070:
	// lis r10,-2
	ctx.r10.s64 = -131072;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x827da0b0
	if (cr6.eq) goto loc_827DA0B0;
	// lis r10,-1
	ctx.r10.s64 = -65536;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bne cr6,0x827da0e8
	if (!cr6.eq) goto loc_827DA0E8;
	// lhz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 4);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827da0a4
	if (cr6.lt) goto loc_827DA0A4;
	// beq cr6,0x827d9ed8
	if (cr6.eq) goto loc_827D9ED8;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// bge cr6,0x827da0e8
	if (!cr6.lt) goto loc_827DA0E8;
	// b 0x827d9e80
	goto loc_827D9E80;
loc_827DA0A4:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26656
	ctx.r31.s64 = ctx.r11.s64 + 26656;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827DA0B0:
	// lhz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 4);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827da0e0
	if (cr6.lt) goto loc_827DA0E0;
	// beq cr6,0x827da0d4
	if (cr6.eq) goto loc_827DA0D4;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// bge cr6,0x827da0e8
	if (!cr6.lt) goto loc_827DA0E8;
loc_827DA0C8:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,26512
	ctx.r31.s64 = ctx.r11.s64 + 26512;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827DA0D4:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,25992
	ctx.r31.s64 = ctx.r11.s64 + 25992;
	// b 0x827da0e8
	goto loc_827DA0E8;
loc_827DA0E0:
	// lis r11,-32131
	ctx.r11.s64 = -2105737216;
	// addi r31,r11,25664
	ctx.r31.s64 = ctx.r11.s64 + 25664;
loc_827DA0E8:
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// li r3,68
	ctx.r3.s64 = 68;
	// bl 0x827930e0
	ctx.lr = 0x827DA0F4;
	sub_827930E0(ctx, base);
	// cmplwi r3,0
	cr0.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq 0x827da11c
	if (cr0.eq) goto loc_827DA11C;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r7,r31
	ctx.r7.u64 = ctx.r31.u64;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x827d5d70
	ctx.lr = 0x827DA114;
	sub_827D5D70(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// b 0x827da120
	goto loc_827DA120;
loc_827DA11C:
	// li r31,0
	ctx.r31.s64 = 0;
loc_827DA120:
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x827da14c
	if (cr6.eq) goto loc_827DA14C;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827da158
	ctx.lr = 0x827DA130;
	sub_827DA158(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bge 0x827da150
	if (!cr0.lt) goto loc_827DA150;
	// bl 0x827d61f0
	ctx.lr = 0x827DA140;
	sub_827D61F0(ctx, base);
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82793178
	ctx.lr = 0x827DA14C;
	sub_82793178(ctx, base);
loc_827DA14C:
	// li r3,0
	ctx.r3.s64 = 0;
loc_827DA150:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827F5A50) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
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
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,1804(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1804);
	// addi r11,r11,418
	ctx.r11.s64 = ctx.r11.s64 + 418;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r31
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x827f5b00
	if (cr6.lt) goto loc_827F5B00;
	// bne cr6,0x827f5ad8
	if (!cr6.eq) goto loc_827F5AD8;
	// lwz r10,1808(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 1808);
	// lwz r11,1540(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1540);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r10,1808(r31)
	REX_STORE_U32(ctx.r31.u32 + 1808, ctx.r10.u32);
	// stw r11,1540(r31)
	REX_STORE_U32(ctx.r31.u32 + 1540, ctx.r11.u32);
	// bl 0x827f4920
	ctx.lr = 0x827F5A9C;
	sub_827F4920(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// blt 0x827f5aec
	if (cr0.lt) goto loc_827F5AEC;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,6204
	ctx.r4.s64 = ctx.r11.s64 + 6204;
	// bl 0x827f4850
	ctx.lr = 0x827F5AB4;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// blt 0x827f5aec
	if (cr0.lt) goto loc_827F5AEC;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,544(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 544);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827F5AD0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_827F5AD0:
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// blt 0x827f5aec
	if (cr0.lt) goto loc_827F5AEC;
loc_827F5AD8:
	// lwz r11,1804(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1804);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,1804(r31)
	REX_STORE_U32(ctx.r31.u32 + 1804, ctx.r11.u32);
	// bl 0x828126f8
	ctx.lr = 0x827F5AEC;
	sub_828126F8(ctx, base);
loc_827F5AEC:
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
loc_827F5B00:
	// lwz r11,1540(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1540);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,1540(r31)
	REX_STORE_U32(ctx.r31.u32 + 1540, ctx.r11.u32);
	// bl 0x827f4920
	ctx.lr = 0x827F5B14;
	sub_827F4920(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// blt 0x827f5aec
	if (cr0.lt) goto loc_827F5AEC;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,6204
	ctx.r4.s64 = ctx.r11.s64 + 6204;
	// bl 0x827f4850
	ctx.lr = 0x827F5B2C;
	sub_827F4850(ctx, base);
	// b 0x827f5ad0
	goto loc_827F5AD0;
}

DEFINE_REX_FUNC(sub_827FDCF0) {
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
	// addi r5,r11,10536
	ctx.r5.s64 = ctx.r11.s64 + 10536;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x827fd328
	ctx.lr = 0x827FDD1C;
	sub_827FD328(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828139c0
	ctx.lr = 0x827FDD24;
	sub_828139C0(ctx, base);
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

DEFINE_REX_FUNC(sub_82801B00) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x82801B08;
	__savegprlr_25(ctx, base);
	// stfd f31,-72(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -72, ctx.f31.u64);
	// stwu r1,-432(r1)
	ea = -432 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r11,2
	ctx.r11.s64 = 2;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r25,0
	ctx.r25.s64 = 0;
	// li r29,1
	ctx.r29.s64 = 1;
	// stw r11,120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, ctx.r11.u32);
	// li r11,3
	ctx.r11.s64 = 3;
	// lwz r4,256(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// stw r25,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r25.u32);
	// stw r25,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r25.u32);
	// stw r29,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r29.u32);
	// stw r11,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r11.u32);
	// lwz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// clrlwi r11,r11,12
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFFF;
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// beq cr6,0x82801b54
	if (cr6.eq) goto loc_82801B54;
loc_82801B4C:
	// li r3,1
	ctx.r3.s64 = 1;
	// b 0x82801d70
	goto loc_82801D70;
loc_82801B54:
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r30,r11,13464
	ctx.r30.s64 = ctx.r11.s64 + 13464;
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// addi r5,r30,-288
	ctx.r5.s64 = ctx.r30.s64 + -288;
	// addi r8,r1,192
	ctx.r8.s64 = ctx.r1.s64 + 192;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827fe4a8
	ctx.lr = 0x82801B80;
	sub_827FE4A8(ctx, base);
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// bne cr6,0x82801c10
	if (!cr6.eq) goto loc_82801C10;
	// addi r5,r30,-192
	ctx.r5.s64 = ctx.r30.s64 + -192;
	// lwz r4,256(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// addi r8,r1,192
	ctx.r8.s64 = ctx.r1.s64 + 192;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827fe4a8
	ctx.lr = 0x82801BB0;
	sub_827FE4A8(ctx, base);
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// bne cr6,0x82801c10
	if (!cr6.eq) goto loc_82801C10;
	// addi r5,r30,-96
	ctx.r5.s64 = ctx.r30.s64 + -96;
	// lwz r4,256(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// addi r8,r1,192
	ctx.r8.s64 = ctx.r1.s64 + 192;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827fe4a8
	ctx.lr = 0x82801BE0;
	sub_827FE4A8(ctx, base);
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// bne cr6,0x82801c10
	if (!cr6.eq) goto loc_82801C10;
	// li r10,1
	ctx.r10.s64 = 1;
	// lwz r4,256(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// stw r29,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r29.u32);
	// addi r8,r1,192
	ctx.r8.s64 = ctx.r1.s64 + 192;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827fe4a8
	ctx.lr = 0x82801C10;
	sub_827FE4A8(ctx, base);
loc_82801C10:
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x82801d70
	if (!cr6.eq) goto loc_82801D70;
	// lwz r11,256(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lwz r7,16(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// mr r8,r25
	ctx.r8.u64 = ctx.r25.u64;
	// lwz r9,20(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lfd f0,-14936(r10)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r10.u32 + -14936);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
loc_82801C38:
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r10,r9
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// lwz r6,4(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// rlwinm r6,r6,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r6,r6,r7
	ctx.r6.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r7.u32);
	// lwz r6,4(r6)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r6.u32 + 4);
	// rlwinm. r6,r6,0,23,23
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 0) & 0x100;
	cr0.Compare<i32>(ctx.r6.s32, 0, xer);
	// beq 0x82801b4c
	if (cr0.eq) goto loc_82801B4C;
	// lfd f13,32(r10)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r10.u32 + 32);
	// fcmpu cr6,f13,f0
	ctx.fpscr.DisableFlushMode();
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// bne cr6,0x82801b4c
	if (!cr6.eq) goto loc_82801B4C;
	// lwz r10,8(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// cmpwi cr6,r10,-1
	cr6.Compare<i32>(ctx.r10.s32, -1, xer);
	// bne cr6,0x82801b4c
	if (!cr6.eq) goto loc_82801B4C;
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplwi cr6,r8,1
	cr6.Compare<u32>(ctx.r8.u32, 1, xer);
	// blt cr6,0x82801c38
	if (cr6.lt) goto loc_82801C38;
	// lwz r11,224(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 224);
	// mr r26,r25
	ctx.r26.u64 = ctx.r25.u64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r9
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmpwi cr6,r10,-1
	cr6.Compare<i32>(ctx.r10.s32, -1, xer);
	// bne cr6,0x82801cbc
	if (!cr6.eq) goto loc_82801CBC;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm. r11,r11,0,23,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x100;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82801cbc
	if (cr0.eq) goto loc_82801CBC;
	// mr r26,r29
	ctx.r26.u64 = ctx.r29.u64;
loc_82801CBC:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// mr r29,r25
	ctx.r29.u64 = ctx.r25.u64;
	// lfd f31,-14896(r11)
	ctx.f31.u64 = REX_LOAD_U64(ctx.r11.u32 + -14896);
loc_82801CC8:
	// addi r11,r1,224
	ctx.r11.s64 = ctx.r1.s64 + 224;
	// lwz r10,256(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// add r11,r29,r11
	ctx.r11.u64 = ctx.r29.u64 + ctx.r11.u64;
	// lwz r10,8(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// lwz r27,0(r11)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,-16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -16);
	// stwx r11,r10,r29
	REX_STORE_U32(ctx.r10.u32 + ctx.r29.u32, ctx.r11.u32);
	// rlwinm r10,r27,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwzx r30,r10,r11
	ctx.r30.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// lfd f1,32(r30)
	ctx.f1.u64 = REX_LOAD_U64(ctx.r30.u32 + 32);
	// lwz r6,16(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// lwz r5,12(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// lwz r4,4(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// bl 0x828181a0
	ctx.lr = 0x82801D08;
	sub_828181A0(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// cmpwi cr6,r28,-1
	cr6.Compare<i32>(ctx.r28.s32, -1, xer);
	// beq cr6,0x82801d8c
	if (cr6.eq) goto loc_82801D8C;
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// rlwinm r10,r28,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwzx r30,r10,r11
	ctx.r30.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82817b08
	ctx.lr = 0x82801D2C;
	sub_82817B08(ctx, base);
	// cmpwi cr6,r26,0
	cr6.Compare<i32>(ctx.r26.s32, 0, xer);
	// bne cr6,0x82801d7c
	if (!cr6.eq) goto loc_82801D7C;
	// lwz r11,56(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 56);
	// cmpwi cr6,r11,-1
	cr6.Compare<i32>(ctx.r11.s32, -1, xer);
	// bne cr6,0x82801d44
	if (!cr6.eq) goto loc_82801D44;
	// stw r27,56(r30)
	REX_STORE_U32(ctx.r30.u32 + 56, ctx.r27.u32);
loc_82801D44:
	// lwz r11,60(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 60);
	// xoris r11,r11,8
	ctx.r11.u64 = ctx.r11.u64 ^ 524288;
	// stw r11,60(r30)
	REX_STORE_U32(ctx.r30.u32 + 60, ctx.r11.u32);
loc_82801D50:
	// lwz r11,256(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// add r11,r11,r29
	ctx.r11.u64 = ctx.r11.u64 + ctx.r29.u64;
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// cmpwi cr6,r29,4
	cr6.Compare<i32>(ctx.r29.s32, 4, xer);
	// stw r28,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r28.u32);
	// blt cr6,0x82801cc8
	if (cr6.lt) goto loc_82801CC8;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
loc_82801D70:
	// addi r1,r1,432
	ctx.r1.s64 = ctx.r1.s64 + 432;
	// lfd f31,-72(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -72);
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_82801D7C:
	// lfd f0,32(r30)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r30.u32 + 32);
	// fmul f0,f0,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f0.f64 * ctx.f31.f64;
	// stfd f0,32(r30)
	REX_STORE_U64(ctx.r30.u32 + 32, ctx.f0.u64);
	// b 0x82801d50
	goto loc_82801D50;
loc_82801D8C:
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,14
	ctx.r3.u64 = ctx.r3.u64 | 14;
	// b 0x82801d70
	goto loc_82801D70;
}

DEFINE_REX_FUNC(sub_828188B0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lwz r10,20(r5)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r5.u32 + 20);
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r9,r4,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwzx r10,r9,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
	// lwz r9,56(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// lwz r8,56(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 56);
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// bge cr6,0x828188dc
	if (!cr6.lt) goto loc_828188DC;
loc_828188D4:
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
loc_828188DC:
	// ble cr6,0x828188e8
	if (!cr6.gt) goto loc_828188E8;
loc_828188E0:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
loc_828188E8:
	// lwz r9,60(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// lwz r8,60(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 60);
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// blt cr6,0x828188d4
	if (cr6.lt) goto loc_828188D4;
	// bgt cr6,0x828188e0
	if (cr6.gt) goto loc_828188E0;
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r8,4(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// blt cr6,0x828188d4
	if (cr6.lt) goto loc_828188D4;
	// bgt cr6,0x828188e0
	if (cr6.gt) goto loc_828188E0;
	// lwz r9,12(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r8,12(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// blt cr6,0x828188d4
	if (cr6.lt) goto loc_828188D4;
	// bgt cr6,0x828188e0
	if (cr6.gt) goto loc_828188E0;
	// lwz r9,8(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r8,8(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// blt cr6,0x828188d4
	if (cr6.lt) goto loc_828188D4;
	// bgt cr6,0x828188e0
	if (cr6.gt) goto loc_828188E0;
	// lwz r9,16(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// lwz r8,16(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// blt cr6,0x828188d4
	if (cr6.lt) goto loc_828188D4;
	// bgt cr6,0x828188e0
	if (cr6.gt) goto loc_828188E0;
	// lwz r9,20(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// lwz r8,20(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
	// cmplw cr6,r9,r8
	cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, xer);
	// blt cr6,0x828188d4
	if (cr6.lt) goto loc_828188D4;
	// bgt cr6,0x828188e0
	if (cr6.gt) goto loc_828188E0;
	// lwz r11,24(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// lwz r10,24(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 24);
	// cmpw cr6,r11,r10
	cr6.Compare<i32>(ctx.r11.s32, ctx.r10.s32, xer);
	// blt cr6,0x828188d4
	if (cr6.lt) goto loc_828188D4;
	// li r3,1
	ctx.r3.s64 = 1;
	// bgtlr cr6
	if (cr6.gt) return;
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_828253A8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x828253B0;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x82820b58
	ctx.lr = 0x828253BC;
	sub_82820B58(ctx, base);
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// li r6,0
	ctx.r6.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x8282543c
	if (!cr6.gt) goto loc_8282543C;
	// li r7,0
	ctx.r7.s64 = 0;
loc_828253D0:
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lwzx r11,r7,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r11.u32);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r5,r10,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r10,r8,0,27,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0xFFFFFFFFFFFFFFDF;
	// lwzx r8,r5,r9
	ctx.r8.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r9.u32);
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lwz r9,4(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// rlwinm. r5,r9,0,27,27
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x10;
	cr0.Compare<i32>(ctx.r5.s32, 0, xer);
	// beq 0x82825410
	if (cr0.eq) goto loc_82825410;
	// rlwinm. r9,r9,0,22,22
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x200;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// bne 0x82825410
	if (!cr0.eq) goto loc_82825410;
	// ori r10,r10,32
	ctx.r10.u64 = ctx.r10.u64 | 32;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
loc_82825410:
	// lwz r10,4(r8)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// rlwinm. r10,r10,0,20,20
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x800;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x82825428
	if (cr0.eq) goto loc_82825428;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// ori r10,r10,32
	ctx.r10.u64 = ctx.r10.u64 | 32;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
loc_82825428:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// addi r6,r6,1
	ctx.r6.s64 = ctx.r6.s64 + 1;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// cmplw cr6,r6,r11
	cr6.Compare<u32>(ctx.r6.u32, ctx.r11.u32, xer);
	// blt cr6,0x828253d0
	if (cr6.lt) goto loc_828253D0;
loc_8282543C:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// li r26,0
	ctx.r26.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x82825734
	if (!cr6.gt) goto loc_82825734;
	// li r27,0
	ctx.r27.s64 = 0;
loc_82825450:
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// lwzx r8,r11,r27
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r27.u32);
	// lwz r10,0(r8)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// rlwinm. r11,r10,0,0,11
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFF00000;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82825720
	if (cr0.eq) goto loc_82825720;
	// lis r9,20496
	ctx.r9.s64 = 1343225856;
	// cmplw cr6,r11,r9
	cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, xer);
	// beq cr6,0x828256d8
	if (cr6.eq) goto loc_828256D8;
	// lis r9,4352
	ctx.r9.s64 = 285212672;
	// cmplw cr6,r11,r9
	cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, xer);
	// beq cr6,0x828256d8
	if (cr6.eq) goto loc_828256D8;
	// lis r9,4384
	ctx.r9.s64 = 287309824;
	// cmplw cr6,r11,r9
	cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, xer);
	// beq cr6,0x828256d8
	if (cr6.eq) goto loc_828256D8;
	// rlwinm r10,r10,0,0,3
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xF0000000;
	// lis r9,24576
	ctx.r9.s64 = 1610612736;
	// cmplw cr6,r10,r9
	cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, xer);
	// beq cr6,0x828256d8
	if (cr6.eq) goto loc_828256D8;
	// lis r10,4336
	ctx.r10.s64 = 284164096;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x8282568c
	if (cr6.eq) goto loc_8282568C;
	// lis r10,4368
	ctx.r10.s64 = 286261248;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x8282568c
	if (cr6.eq) goto loc_8282568C;
	// lis r10,4416
	ctx.r10.s64 = 289406976;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// beq cr6,0x8282568c
	if (cr6.eq) goto loc_8282568C;
	// lwz r11,12(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// li r6,0
	ctx.r6.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x82825548
	if (!cr6.gt) goto loc_82825548;
	// li r7,0
	ctx.r7.s64 = 0;
loc_828254D0:
	// lwz r11,16(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lwzx r11,r7,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r11.u32);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r10,r9
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// lwz r10,4(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// rlwinm. r10,r10,0,19,19
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x1000;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// beq 0x82825534
	if (cr0.eq) goto loc_82825534;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r4,20(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// bl 0x82819130
	ctx.lr = 0x8282550C;
	sub_82819130(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq 0x82825534
	if (cr0.eq) goto loc_82825534;
	// lwz r11,16(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwzx r11,r7,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r11.u32);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// ori r10,r10,32
	ctx.r10.u64 = ctx.r10.u64 | 32;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
loc_82825534:
	// lwz r11,12(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// addi r6,r6,1
	ctx.r6.s64 = ctx.r6.s64 + 1;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// cmplw cr6,r6,r11
	cr6.Compare<u32>(ctx.r6.u32, ctx.r11.u32, xer);
	// blt cr6,0x828254d0
	if (cr6.lt) goto loc_828254D0;
loc_82825548:
	// lwz r10,0(r8)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// lis r9,4096
	ctx.r9.s64 = 268435456;
	// rlwinm r11,r10,0,0,3
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xF0000000;
	// cmplw cr6,r11,r9
	cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, xer);
	// blt cr6,0x82825604
	if (cr6.lt) goto loc_82825604;
	// lis r9,16384
	ctx.r9.s64 = 1073741824;
	// cmplw cr6,r11,r9
	cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, xer);
	// bgt cr6,0x82825604
	if (cr6.gt) goto loc_82825604;
	// lwz r11,12(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// clrlwi r10,r10,12
	ctx.r10.u64 = ctx.r10.u32 & 0xFFFFF;
	// lwz r9,4(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// li r29,0
	ctx.r29.s64 = 0;
	// twllei r10,0
	if (ctx.r10.s32 == 0 || ctx.r10.u32 < 0u) ppc_trap(ctx, base, 0);
	// divwu r28,r9,r10
	ctx.r28.u64 = static_cast<u32>(ctx.r10.u32 ? ctx.r9.u32 / ctx.r10.u32 : 0);
	// cmplwi r11,0
	cr0.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq 0x82825720
	if (cr0.eq) goto loc_82825720;
	// li r6,0
	ctx.r6.s64 = 0;
loc_8282558C:
	// li r30,0
	ctx.r30.s64 = 0;
	// cmplwi cr6,r28,0
	cr6.Compare<u32>(ctx.r28.u32, 0, xer);
	// beq cr6,0x828255ec
	if (cr6.eq) goto loc_828255EC;
	// lwz r10,8(r8)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + 8);
	// rlwinm r5,r11,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r7,r10,r6
	ctx.r7.u64 = ctx.r10.u64 + ctx.r6.u64;
loc_828255A4:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r4,0(r7)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// bl 0x82819130
	ctx.lr = 0x828255B0;
	sub_82819130(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne 0x828255cc
	if (!cr0.eq) goto loc_828255CC;
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// add r7,r5,r7
	ctx.r7.u64 = ctx.r5.u64 + ctx.r7.u64;
	// cmplw cr6,r30,r28
	cr6.Compare<u32>(ctx.r30.u32, ctx.r28.u32, xer);
	// blt cr6,0x828255a4
	if (cr6.lt) goto loc_828255A4;
	// b 0x828255ec
	goto loc_828255EC;
loc_828255CC:
	// lwz r11,16(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwzx r11,r11,r6
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r6.u32);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// ori r10,r10,32
	ctx.r10.u64 = ctx.r10.u64 | 32;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
loc_828255EC:
	// lwz r11,12(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r6,r6,4
	ctx.r6.s64 = ctx.r6.s64 + 4;
	// cmplw cr6,r29,r11
	cr6.Compare<u32>(ctx.r29.u32, ctx.r11.u32, xer);
	// blt cr6,0x8282558c
	if (cr6.lt) goto loc_8282558C;
	// b 0x82825720
	goto loc_82825720;
loc_82825604:
	// lwz r5,4(r8)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// li r6,0
	ctx.r6.s64 = 0;
	// cmplwi r5,0
	cr0.Compare<u32>(ctx.r5.u32, 0, xer);
	// beq 0x82825720
	if (cr0.eq) goto loc_82825720;
	// lwz r7,8(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 8);
loc_82825618:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r4,0(r7)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// bl 0x82819130
	ctx.lr = 0x82825624;
	sub_82819130(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne 0x82825640
	if (!cr0.eq) goto loc_82825640;
	// addi r6,r6,1
	ctx.r6.s64 = ctx.r6.s64 + 1;
	// addi r7,r7,4
	ctx.r7.s64 = ctx.r7.s64 + 4;
	// cmplw cr6,r6,r5
	cr6.Compare<u32>(ctx.r6.u32, ctx.r5.u32, xer);
	// blt cr6,0x82825618
	if (cr6.lt) goto loc_82825618;
	// b 0x82825720
	goto loc_82825720;
loc_82825640:
	// lwz r11,12(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// li r10,0
	ctx.r10.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x82825720
	if (!cr6.gt) goto loc_82825720;
	// li r11,0
	ctx.r11.s64 = 0;
loc_82825654:
	// lwz r9,16(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// lwz r7,20(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwzx r9,r11,r9
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r9,r7
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r7.u32);
	// lwz r7,0(r9)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// ori r7,r7,32
	ctx.r7.u64 = ctx.r7.u64 | 32;
	// stw r7,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r7.u32);
	// lwz r9,12(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// cmplw cr6,r10,r9
	cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, xer);
	// blt cr6,0x82825654
	if (cr6.lt) goto loc_82825654;
	// b 0x82825720
	goto loc_82825720;
loc_8282568C:
	// lwz r11,12(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// li r10,0
	ctx.r10.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x82825720
	if (!cr6.gt) goto loc_82825720;
	// li r11,0
	ctx.r11.s64 = 0;
loc_828256A0:
	// lwz r9,16(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// lwz r7,20(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwzx r9,r11,r9
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r9,r7
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r7.u32);
	// lwz r7,0(r9)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// ori r7,r7,32
	ctx.r7.u64 = ctx.r7.u64 | 32;
	// stw r7,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r7.u32);
	// lwz r9,12(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// cmplw cr6,r10,r9
	cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, xer);
	// blt cr6,0x828256a0
	if (cr6.lt) goto loc_828256A0;
	// b 0x82825720
	goto loc_82825720;
loc_828256D8:
	// lwz r11,12(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// li r10,0
	ctx.r10.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x82825720
	if (!cr6.gt) goto loc_82825720;
	// li r11,0
	ctx.r11.s64 = 0;
loc_828256EC:
	// lwz r9,16(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// lwz r7,20(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwzx r9,r11,r9
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r9,r7
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r7.u32);
	// lwz r7,0(r9)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// ori r7,r7,32
	ctx.r7.u64 = ctx.r7.u64 | 32;
	// stw r7,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r7.u32);
	// lwz r9,12(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// cmplw cr6,r10,r9
	cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, xer);
	// blt cr6,0x828256ec
	if (cr6.lt) goto loc_828256EC;
loc_82825720:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// addi r26,r26,1
	ctx.r26.s64 = ctx.r26.s64 + 1;
	// addi r27,r27,4
	ctx.r27.s64 = ctx.r27.s64 + 4;
	// cmplw cr6,r26,r11
	cr6.Compare<u32>(ctx.r26.u32, ctx.r11.u32, xer);
	// blt cr6,0x82825450
	if (cr6.lt) goto loc_82825450;
loc_82825734:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// li r9,0
	ctx.r9.s64 = 0;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// ble cr6,0x8282578c
	if (!cr6.gt) goto loc_8282578C;
	// li r11,0
	ctx.r11.s64 = 0;
loc_82825748:
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r8,16(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lwzx r10,r10,r11
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// lwz r7,4(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// rlwinm r7,r7,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r8,r7,r8
	ctx.r8.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r8.u32);
	// lwz r8,4(r8)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// rlwinm. r8,r8,0,26,26
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0x20;
	cr0.Compare<i32>(ctx.r8.s32, 0, xer);
	// beq 0x82825778
	if (cr0.eq) goto loc_82825778;
	// lwz r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// ori r8,r8,32
	ctx.r8.u64 = ctx.r8.u64 | 32;
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
loc_82825778:
	// lwz r10,8(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r9,r10
	cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, xer);
	// blt cr6,0x82825748
	if (cr6.lt) goto loc_82825748;
loc_8282578C:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8285AC90) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r11,r11,7856
	ctx.r11.s64 = ctx.r11.s64 + 7856;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// bl 0x82808540
	ctx.lr = 0x8285ACBC;
	sub_82808540(ctx, base);
	// clrlwi. r11,r30,31
	ctx.r11.u64 = ctx.r30.u32 & 0x1;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x8285acd0
	if (cr0.eq) goto loc_8285ACD0;
	// lis r4,9345
	ctx.r4.s64 = 612433920;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82793178
	ctx.lr = 0x8285ACD0;
	sub_82793178(ctx, base);
loc_8285ACD0:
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

DEFINE_REX_FUNC(sub_8285CDD0) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x8285CDD8;
	__savegprlr_24(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r24,r5
	ctx.r24.u64 = ctx.r5.u64;
	// lis r11,15258
	ctx.r11.s64 = 999948288;
	// rlwinm r25,r24,7,0,24
	ctx.r25.u64 = __builtin_rotateleft64(ctx.r24.u32 | (ctx.r24.u64 << 32), 7) & 0xFFFFFF80;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// ori r10,r11,51696
	ctx.r10.u64 = ctx.r11.u64 | 51696;
	// mr r26,r4
	ctx.r26.u64 = ctx.r4.u64;
	// divwu r31,r10,r25
	ctx.r31.u64 = static_cast<u32>(ctx.r25.u32 ? ctx.r10.u32 / ctx.r25.u32 : 0);
	// mr r29,r6
	ctx.r29.u64 = ctx.r6.u64;
	// lwz r30,4(r28)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
	// twllei r25,0
	if (ctx.r25.s32 == 0 || ctx.r25.u32 < 0u) ppc_trap(ctx, base, 0);
	// cmpwi cr6,r31,0
	cr6.Compare<i32>(ctx.r31.s32, 0, xer);
	// bgt cr6,0x8285ce28
	if (cr6.gt) goto loc_8285CE28;
	// lwz r9,0(r28)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// li r8,70
	ctx.r8.s64 = 70;
	// stw r8,20(r9)
	REX_STORE_U32(ctx.r9.u32 + 20, ctx.r8.u32);
	// lwz r7,0(r28)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// lwz r6,0(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// mtctr r6
	ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x8285CE28;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_8285CE28:
	// cmpw cr6,r31,r29
	cr6.Compare<i32>(ctx.r31.s32, ctx.r29.s32, xer);
	// blt cr6,0x8285ce34
	if (cr6.lt) goto loc_8285CE34;
	// mr r31,r29
	ctx.r31.u64 = ctx.r29.u64;
loc_8285CE34:
	// rlwinm r5,r29,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r31,80(r30)
	REX_STORE_U32(ctx.r30.u32 + 80, ctx.r31.u32);
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x8285c9f0
	ctx.lr = 0x8285CE48;
	sub_8285C9F0(ctx, base);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// li r30,0
	ctx.r30.s64 = 0;
	// cmplwi cr6,r29,0
	cr6.Compare<u32>(ctx.r29.u32, 0, xer);
	// beq cr6,0x8285ceb0
	if (cr6.eq) goto loc_8285CEB0;
loc_8285CE58:
	// subf r11,r30,r29
	ctx.r11.u64 = ctx.r29.u64 - ctx.r30.u64;
	// cmplw cr6,r31,r11
	cr6.Compare<u32>(ctx.r31.u32, ctx.r11.u32, xer);
	// blt cr6,0x8285ce68
	if (cr6.lt) goto loc_8285CE68;
	// mr r31,r11
	ctx.r31.u64 = ctx.r11.u64;
loc_8285CE68:
	// mullw r5,r31,r24
	ctx.r5.s64 = static_cast<i64>(ctx.r31.s32) * static_cast<i64>(ctx.r24.s32);
	// rlwinm r5,r5,7,0,24
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 7) & 0xFFFFFF80;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x8285cbc8
	ctx.lr = 0x8285CE7C;
	sub_8285CBC8(ctx, base);
	// mtctr r31
	ctr.u64 = ctx.r31.u64;
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// beq cr6,0x8285cea8
	if (cr6.eq) goto loc_8285CEA8;
	// rlwinm r11,r30,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// add r30,r30,r31
	ctx.r30.u64 = ctx.r30.u64 + ctx.r31.u64;
	// add r11,r11,r27
	ctx.r11.u64 = ctx.r11.u64 + ctx.r27.u64;
loc_8285CE94:
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// add r3,r25,r3
	ctx.r3.u64 = ctx.r25.u64 + ctx.r3.u64;
	// stw r4,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r4.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x8285ce94
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_8285CE94;
loc_8285CEA8:
	// cmplw cr6,r30,r29
	cr6.Compare<u32>(ctx.r30.u32, ctx.r29.u32, xer);
	// blt cr6,0x8285ce58
	if (cr6.lt) goto loc_8285CE58;
loc_8285CEB0:
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828641D0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x828641D8;
	__savegprlr_23(ctx, base);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r23,r4
	ctx.r23.u64 = ctx.r4.u64;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// lwz r11,344(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 344);
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// beq cr6,0x82864200
	if (cr6.eq) goto loc_82864200;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r4,r11,11024
	ctx.r4.s64 = ctx.r11.s64 + 11024;
	// bl 0x827db000
	ctx.lr = 0x82864200;
	sub_827DB000(ctx, base);
loc_82864200:
	// cmplwi cr6,r30,13
	cr6.Compare<u32>(ctx.r30.u32, 13, xer);
	// beq cr6,0x82864218
	if (cr6.eq) goto loc_82864218;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,11004
	ctx.r4.s64 = ctx.r11.s64 + 11004;
	// bl 0x827db000
	ctx.lr = 0x82864218;
	sub_827DB000(ctx, base);
loc_82864218:
	// lwz r11,344(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 344);
	// li r5,13
	ctx.r5.s64 = 13;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,344(r31)
	REX_STORE_U32(ctx.r31.u32 + 344, ctx.r11.u32);
	// bl 0x827e3158
	ctx.lr = 0x82864234;
	sub_827E3158(ctx, base);
	// li r5,13
	ctx.r5.s64 = 13;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827db218
	ctx.lr = 0x82864244;
	sub_827DB218(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828640d8
	ctx.lr = 0x82864250;
	sub_828640D8(ctx, base);
	// lbz r11,96(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 96);
	// lbz r10,97(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 97);
	// rotlwi r11,r11,8
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 8);
	// lbz r8,98(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 98);
	// lbz r9,100(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 100);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lbz r10,99(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 99);
	// rotlwi r9,r9,8
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r9.u32, 8);
	// lbz r28,104(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 104);
	// rlwinm r11,r11,8,0,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xFFFFFF00;
	// lbz r29,105(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 105);
	// lbz r25,106(r1)
	ctx.r25.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 106);
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// lbz r8,101(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 101);
	// lbz r24,107(r1)
	ctx.r24.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 107);
	// rlwinm r11,r11,8,0,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xFFFFFF00;
	// lbz r26,108(r1)
	ctx.r26.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 108);
	// add r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 + ctx.r8.u64;
	// add. r30,r11,r10
	ctx.r30.u64 = ctx.r11.u64 + ctx.r10.u64;
	cr0.Compare<i32>(ctx.r30.s32, 0, xer);
	// lbz r10,103(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 103);
	// rlwinm r11,r9,8,0,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 8) & 0xFFFFFF00;
	// lbz r9,102(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 102);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r11,8,0,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xFFFFFF00;
	// add r27,r11,r10
	ctx.r27.u64 = ctx.r11.u64 + ctx.r10.u64;
	// beq 0x828642d8
	if (cr0.eq) goto loc_828642D8;
	// lis r11,32767
	ctx.r11.s64 = 2147418112;
	// ori r11,r11,65535
	ctx.r11.u64 = ctx.r11.u64 | 65535;
	// cmplw cr6,r30,r11
	cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, xer);
	// bgt cr6,0x828642d8
	if (cr6.gt) goto loc_828642D8;
	// cmplwi cr6,r27,0
	cr6.Compare<u32>(ctx.r27.u32, 0, xer);
	// beq cr6,0x828642d8
	if (cr6.eq) goto loc_828642D8;
	// cmplw cr6,r27,r11
	cr6.Compare<u32>(ctx.r27.u32, ctx.r11.u32, xer);
	// ble cr6,0x828642e8
	if (!cr6.gt) goto loc_828642E8;
loc_828642D8:
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,10976
	ctx.r4.s64 = ctx.r11.s64 + 10976;
	// bl 0x827db000
	ctx.lr = 0x828642E8;
	sub_827DB000(ctx, base);
loc_828642E8:
	// cmpwi cr6,r28,1
	cr6.Compare<i32>(ctx.r28.s32, 1, xer);
	// beq cr6,0x82864320
	if (cr6.eq) goto loc_82864320;
	// cmpwi cr6,r28,2
	cr6.Compare<i32>(ctx.r28.s32, 2, xer);
	// beq cr6,0x82864320
	if (cr6.eq) goto loc_82864320;
	// cmpwi cr6,r28,4
	cr6.Compare<i32>(ctx.r28.s32, 4, xer);
	// beq cr6,0x82864320
	if (cr6.eq) goto loc_82864320;
	// cmpwi cr6,r28,8
	cr6.Compare<i32>(ctx.r28.s32, 8, xer);
	// beq cr6,0x82864320
	if (cr6.eq) goto loc_82864320;
	// cmpwi cr6,r28,16
	cr6.Compare<i32>(ctx.r28.s32, 16, xer);
	// beq cr6,0x82864320
	if (cr6.eq) goto loc_82864320;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,10948
	ctx.r4.s64 = ctx.r11.s64 + 10948;
	// bl 0x827db000
	ctx.lr = 0x82864320;
	sub_827DB000(ctx, base);
loc_82864320:
	// cmpwi cr6,r29,0
	cr6.Compare<i32>(ctx.r29.s32, 0, xer);
	// blt cr6,0x82864340
	if (cr6.lt) goto loc_82864340;
	// cmpwi cr6,r29,1
	cr6.Compare<i32>(ctx.r29.s32, 1, xer);
	// beq cr6,0x82864340
	if (cr6.eq) goto loc_82864340;
	// cmpwi cr6,r29,5
	cr6.Compare<i32>(ctx.r29.s32, 5, xer);
	// beq cr6,0x82864340
	if (cr6.eq) goto loc_82864340;
	// cmpwi cr6,r29,6
	cr6.Compare<i32>(ctx.r29.s32, 6, xer);
	// ble cr6,0x82864350
	if (!cr6.gt) goto loc_82864350;
loc_82864340:
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,10920
	ctx.r4.s64 = ctx.r11.s64 + 10920;
	// bl 0x827db000
	ctx.lr = 0x82864350;
	sub_827DB000(ctx, base);
loc_82864350:
	// cmpwi cr6,r29,3
	cr6.Compare<i32>(ctx.r29.s32, 3, xer);
	// bne cr6,0x82864360
	if (!cr6.eq) goto loc_82864360;
	// cmpwi cr6,r28,8
	cr6.Compare<i32>(ctx.r28.s32, 8, xer);
	// bgt cr6,0x82864380
	if (cr6.gt) goto loc_82864380;
loc_82864360:
	// cmpwi cr6,r29,2
	cr6.Compare<i32>(ctx.r29.s32, 2, xer);
	// beq cr6,0x82864378
	if (cr6.eq) goto loc_82864378;
	// cmpwi cr6,r29,4
	cr6.Compare<i32>(ctx.r29.s32, 4, xer);
	// beq cr6,0x82864378
	if (cr6.eq) goto loc_82864378;
	// cmpwi cr6,r29,6
	cr6.Compare<i32>(ctx.r29.s32, 6, xer);
	// bne cr6,0x82864390
	if (!cr6.eq) goto loc_82864390;
loc_82864378:
	// cmpwi cr6,r28,8
	cr6.Compare<i32>(ctx.r28.s32, 8, xer);
	// bge cr6,0x82864390
	if (!cr6.lt) goto loc_82864390;
loc_82864380:
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,10868
	ctx.r4.s64 = ctx.r11.s64 + 10868;
	// bl 0x827db000
	ctx.lr = 0x82864390;
	sub_827DB000(ctx, base);
loc_82864390:
	// cmpwi cr6,r26,2
	cr6.Compare<i32>(ctx.r26.s32, 2, xer);
	// blt cr6,0x828643a8
	if (cr6.lt) goto loc_828643A8;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,10832
	ctx.r4.s64 = ctx.r11.s64 + 10832;
	// bl 0x827db000
	ctx.lr = 0x828643A8;
	sub_827DB000(ctx, base);
loc_828643A8:
	// cmpwi cr6,r25,0
	cr6.Compare<i32>(ctx.r25.s32, 0, xer);
	// beq cr6,0x828643c0
	if (cr6.eq) goto loc_828643C0;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,10796
	ctx.r4.s64 = ctx.r11.s64 + 10796;
	// bl 0x827db000
	ctx.lr = 0x828643C0;
	sub_827DB000(ctx, base);
loc_828643C0:
	// cmpwi cr6,r24,0
	cr6.Compare<i32>(ctx.r24.s32, 0, xer);
	// beq cr6,0x828643d8
	if (cr6.eq) goto loc_828643D8;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,10764
	ctx.r4.s64 = ctx.r11.s64 + 10764;
	// bl 0x827db000
	ctx.lr = 0x828643D8;
	sub_827DB000(ctx, base);
loc_828643D8:
	// clrlwi r11,r29,24
	ctx.r11.u64 = ctx.r29.u32 & 0xFF;
	// stw r30,440(r31)
	REX_STORE_U32(ctx.r31.u32 + 440, ctx.r30.u32);
	// clrlwi r10,r28,24
	ctx.r10.u64 = ctx.r28.u32 & 0xFF;
	// stw r27,444(r31)
	REX_STORE_U32(ctx.r31.u32 + 444, ctx.r27.u32);
	// stb r26,531(r31)
	REX_STORE_U8(ctx.r31.u32 + 531, ctx.r26.u8);
	// stb r11,534(r31)
	REX_STORE_U8(ctx.r31.u32 + 534, ctx.r11.u8);
	// stb r10,535(r31)
	REX_STORE_U8(ctx.r31.u32 + 535, ctx.r10.u8);
	// mr. r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	cr0.Compare<i32>(ctx.r9.s32, 0, xer);
	// beq 0x82864434
	if (cr0.eq) goto loc_82864434;
	// cmpwi cr6,r9,2
	cr6.Compare<i32>(ctx.r9.s32, 2, xer);
	// beq cr6,0x8286442c
	if (cr6.eq) goto loc_8286442C;
	// cmpwi cr6,r9,3
	cr6.Compare<i32>(ctx.r9.s32, 3, xer);
	// beq cr6,0x82864434
	if (cr6.eq) goto loc_82864434;
	// cmpwi cr6,r9,4
	cr6.Compare<i32>(ctx.r9.s32, 4, xer);
	// beq cr6,0x82864424
	if (cr6.eq) goto loc_82864424;
	// cmpwi cr6,r9,6
	cr6.Compare<i32>(ctx.r9.s32, 6, xer);
	// bne cr6,0x8286443c
	if (!cr6.eq) goto loc_8286443C;
	// li r11,4
	ctx.r11.s64 = 4;
	// b 0x82864438
	goto loc_82864438;
loc_82864424:
	// li r11,2
	ctx.r11.s64 = 2;
	// b 0x82864438
	goto loc_82864438;
loc_8286442C:
	// li r11,3
	ctx.r11.s64 = 3;
	// b 0x82864438
	goto loc_82864438;
loc_82864434:
	// li r11,1
	ctx.r11.s64 = 1;
loc_82864438:
	// stb r11,538(r31)
	REX_STORE_U8(ctx.r31.u32 + 538, ctx.r11.u8);
loc_8286443C:
	// lbz r11,538(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 538);
	// clrlwi r9,r10,24
	ctx.r9.u64 = ctx.r10.u32 & 0xFF;
	// mr r8,r29
	ctx.r8.u64 = ctx.r29.u64;
	// stw r24,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r24.u32);
	// mullw r11,r11,r9
	ctx.r11.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r9.s32);
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// mr r10,r25
	ctx.r10.u64 = ctx.r25.u64;
	// mr r29,r11
	ctx.r29.u64 = ctx.r11.u64;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// mullw r30,r29,r30
	ctx.r30.s64 = static_cast<i64>(ctx.r29.s32) * static_cast<i64>(ctx.r30.s32);
	// stb r11,537(r31)
	REX_STORE_U8(ctx.r31.u32 + 537, ctx.r11.u8);
	// addi r11,r30,7
	ctx.r11.s64 = ctx.r30.s64 + 7;
	// mr r7,r28
	ctx.r7.u64 = ctx.r28.u64;
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// rlwinm r11,r11,29,3,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 29) & 0x1FFFFFFF;
	// mr r4,r23
	ctx.r4.u64 = ctx.r23.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,456(r31)
	REX_STORE_U32(ctx.r31.u32 + 456, ctx.r11.u32);
	// bl 0x827e0110
	ctx.lr = 0x8286448C;
	sub_827E0110(ctx, base);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82877E78) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// addi r12,r1,-8
	ctx.r12.s64 = ctx.r1.s64 + -8;
	// bl 0x82a03a54
	ctx.lr = 0x82877E88;
	__savefpr_19(ctx, base);
	// lfs f0,0(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// lfs f11,28(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 28);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f9,4(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f9.f64 = f64(temp.f32);
	// fadds f27,f0,f11
	ctx.f27.f64 = f64(f32(ctx.f0.f64 + ctx.f11.f64));
	// lfs f10,24(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 24);
	ctx.f10.f64 = f64(temp.f32);
	// fsubs f11,f0,f11
	ctx.f11.f64 = f64(f32(ctx.f0.f64 - ctx.f11.f64));
	// fadds f0,f9,f10
	ctx.f0.f64 = f64(f32(ctx.f9.f64 + ctx.f10.f64));
	// lfs f7,8(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 8);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f8,20(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 20);
	ctx.f8.f64 = f64(temp.f32);
	// fsubs f10,f9,f10
	ctx.f10.f64 = f64(f32(ctx.f9.f64 - ctx.f10.f64));
	// fadds f9,f7,f8
	ctx.f9.f64 = f64(f32(ctx.f7.f64 + ctx.f8.f64));
	// lfs f6,16(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 16);
	ctx.f6.f64 = f64(temp.f32);
	// fsubs f8,f7,f8
	ctx.f8.f64 = f64(f32(ctx.f7.f64 - ctx.f8.f64));
	// lfs f5,12(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 12);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f13,15368(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 15368);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f7,f5,f6
	ctx.f7.f64 = f64(f32(ctx.f5.f64 + ctx.f6.f64));
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// fsubs f25,f5,f6
	ctx.f25.f64 = f64(f32(ctx.f5.f64 - ctx.f6.f64));
	// lfs f1,36(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 36);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f2,56(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 56);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f31,52(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 52);
	ctx.f31.f64 = f64(temp.f32);
	// lfs f30,40(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 40);
	ctx.f30.f64 = f64(temp.f32);
	// lfs f12,15364(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 15364);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fadds f6,f10,f11
	ctx.f6.f64 = f64(f32(ctx.f10.f64 + ctx.f11.f64));
	// lfs f4,60(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 60);
	ctx.f4.f64 = f64(temp.f32);
	// fadds f5,f9,f0
	ctx.f5.f64 = f64(f32(ctx.f9.f64 + ctx.f0.f64));
	// lfs f3,32(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 32);
	ctx.f3.f64 = f64(temp.f32);
	// fadds f24,f8,f10
	ctx.f24.f64 = f64(f32(ctx.f8.f64 + ctx.f10.f64));
	// lfs f29,48(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 48);
	ctx.f29.f64 = f64(temp.f32);
	// fadds f26,f7,f27
	ctx.f26.f64 = f64(f32(ctx.f7.f64 + ctx.f27.f64));
	// lfs f28,44(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 44);
	ctx.f28.f64 = f64(temp.f32);
	// fsubs f23,f0,f9
	ctx.f23.f64 = f64(f32(ctx.f0.f64 - ctx.f9.f64));
	// lfs f0,-11992(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11992);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f10,f27,f7
	ctx.f10.f64 = f64(f32(ctx.f27.f64 - ctx.f7.f64));
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// fadds f8,f25,f8
	ctx.f8.f64 = f64(f32(ctx.f25.f64 + ctx.f8.f64));
	// fadds f27,f1,f2
	ctx.f27.f64 = f64(f32(ctx.f1.f64 + ctx.f2.f64));
	// fsubs f2,f1,f2
	ctx.f2.f64 = f64(f32(ctx.f1.f64 - ctx.f2.f64));
	// fadds f1,f30,f31
	ctx.f1.f64 = f64(f32(ctx.f30.f64 + ctx.f31.f64));
	// fadds f7,f3,f4
	ctx.f7.f64 = f64(f32(ctx.f3.f64 + ctx.f4.f64));
	// fsubs f25,f28,f29
	ctx.f25.f64 = f64(f32(ctx.f28.f64 - ctx.f29.f64));
	// fmuls f9,f24,f0
	ctx.f9.f64 = f64(f32(ctx.f24.f64 * ctx.f0.f64));
	// fadds f24,f5,f26
	ctx.f24.f64 = f64(f32(ctx.f5.f64 + ctx.f26.f64));
	// stfs f24,0(r3)
	temp.f32 = f32(ctx.f24.f64);
	REX_STORE_U32(ctx.r3.u32 + 0, temp.u32);
	// fsubs f5,f26,f5
	ctx.f5.f64 = f64(f32(ctx.f26.f64 - ctx.f5.f64));
	// stfs f5,16(r3)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r3.u32 + 16, temp.u32);
	// fadds f26,f23,f10
	ctx.f26.f64 = f64(f32(ctx.f23.f64 + ctx.f10.f64));
	// fsubs f5,f30,f31
	ctx.f5.f64 = f64(f32(ctx.f30.f64 - ctx.f31.f64));
	// fsubs f24,f27,f1
	ctx.f24.f64 = f64(f32(ctx.f27.f64 - ctx.f1.f64));
	// fadds f31,f9,f11
	ctx.f31.f64 = f64(f32(ctx.f9.f64 + ctx.f11.f64));
	// fsubs f30,f11,f9
	ctx.f30.f64 = f64(f32(ctx.f11.f64 - ctx.f9.f64));
	// lfs f11,15360(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 15360);
	ctx.f11.f64 = f64(temp.f32);
	// fsubs f9,f3,f4
	ctx.f9.f64 = f64(f32(ctx.f3.f64 - ctx.f4.f64));
	// fsubs f3,f8,f6
	ctx.f3.f64 = f64(f32(ctx.f8.f64 - ctx.f6.f64));
	// fmuls f4,f26,f0
	ctx.f4.f64 = f64(f32(ctx.f26.f64 * ctx.f0.f64));
	// fmuls f3,f3,f11
	ctx.f3.f64 = f64(f32(ctx.f3.f64 * ctx.f11.f64));
	// fadds f26,f4,f10
	ctx.f26.f64 = f64(f32(ctx.f4.f64 + ctx.f10.f64));
	// stfs f26,8(r3)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r3.u32 + 8, temp.u32);
	// fsubs f10,f10,f4
	ctx.f10.f64 = f64(f32(ctx.f10.f64 - ctx.f4.f64));
	// stfs f10,24(r3)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r3.u32 + 24, temp.u32);
	// fmadds f10,f8,f13,f3
	ctx.f10.f64 = f64(f32(std::fma(ctx.f8.f64, ctx.f13.f64, ctx.f3.f64)));
	// fmadds f8,f6,f12,f3
	ctx.f8.f64 = f64(f32(std::fma(ctx.f6.f64, ctx.f12.f64, ctx.f3.f64)));
	// fadds f6,f30,f10
	ctx.f6.f64 = f64(f32(ctx.f30.f64 + ctx.f10.f64));
	// stfs f6,20(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 20, temp.u32);
	// fsubs f4,f30,f10
	ctx.f4.f64 = f64(f32(ctx.f30.f64 - ctx.f10.f64));
	// stfs f4,12(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 12, temp.u32);
	// fadds f3,f31,f8
	ctx.f3.f64 = f64(f32(ctx.f31.f64 + ctx.f8.f64));
	// stfs f3,4(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 4, temp.u32);
	// fsubs f10,f31,f8
	ctx.f10.f64 = f64(f32(ctx.f31.f64 - ctx.f8.f64));
	// stfs f10,28(r3)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r3.u32 + 28, temp.u32);
	// fadds f8,f28,f29
	ctx.f8.f64 = f64(f32(ctx.f28.f64 + ctx.f29.f64));
	// fadds f3,f5,f2
	ctx.f3.f64 = f64(f32(ctx.f5.f64 + ctx.f2.f64));
	// fadds f4,f2,f9
	ctx.f4.f64 = f64(f32(ctx.f2.f64 + ctx.f9.f64));
	// lfs f2,64(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 64);
	ctx.f2.f64 = f64(temp.f32);
	// fadds f6,f1,f27
	ctx.f6.f64 = f64(f32(ctx.f1.f64 + ctx.f27.f64));
	// fsubs f10,f7,f8
	ctx.f10.f64 = f64(f32(ctx.f7.f64 - ctx.f8.f64));
	// fadds f8,f8,f7
	ctx.f8.f64 = f64(f32(ctx.f8.f64 + ctx.f7.f64));
	// lfs f7,88(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 88);
	ctx.f7.f64 = f64(temp.f32);
	// fmuls f3,f3,f0
	ctx.f3.f64 = f64(f32(ctx.f3.f64 * ctx.f0.f64));
	// fadds f22,f24,f10
	ctx.f22.f64 = f64(f32(ctx.f24.f64 + ctx.f10.f64));
	// lfs f30,92(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 92);
	ctx.f30.f64 = f64(temp.f32);
	// fadds f26,f3,f9
	ctx.f26.f64 = f64(f32(ctx.f3.f64 + ctx.f9.f64));
	// lfs f1,72(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 72);
	ctx.f1.f64 = f64(temp.f32);
	// fsubs f3,f9,f3
	ctx.f3.f64 = f64(f32(ctx.f9.f64 - ctx.f3.f64));
	// lfs f31,80(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 80);
	ctx.f31.f64 = f64(temp.f32);
	// fadds f9,f6,f8
	ctx.f9.f64 = f64(f32(ctx.f6.f64 + ctx.f8.f64));
	// lfs f29,68(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 68);
	ctx.f29.f64 = f64(temp.f32);
	// fsubs f8,f8,f6
	ctx.f8.f64 = f64(f32(ctx.f8.f64 - ctx.f6.f64));
	// stfs f8,48(r3)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r3.u32 + 48, temp.u32);
	// fadds f8,f25,f5
	ctx.f8.f64 = f64(f32(ctx.f25.f64 + ctx.f5.f64));
	// lfs f28,84(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 84);
	ctx.f28.f64 = f64(temp.f32);
	// lfs f27,76(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 76);
	ctx.f27.f64 = f64(temp.f32);
	// fadds f6,f2,f30
	ctx.f6.f64 = f64(f32(ctx.f2.f64 + ctx.f30.f64));
	// stfs f9,32(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 32, temp.u32);
	// fsubs f9,f2,f30
	ctx.f9.f64 = f64(f32(ctx.f2.f64 - ctx.f30.f64));
	// fadds f5,f29,f7
	ctx.f5.f64 = f64(f32(ctx.f29.f64 + ctx.f7.f64));
	// fadds f24,f27,f31
	ctx.f24.f64 = f64(f32(ctx.f27.f64 + ctx.f31.f64));
	// fadds f25,f1,f28
	ctx.f25.f64 = f64(f32(ctx.f1.f64 + ctx.f28.f64));
	// fmuls f2,f22,f0
	ctx.f2.f64 = f64(f32(ctx.f22.f64 * ctx.f0.f64));
	// fsubs f7,f29,f7
	ctx.f7.f64 = f64(f32(ctx.f29.f64 - ctx.f7.f64));
	// fmr f23,f4
	ctx.f23.f64 = ctx.f4.f64;
	// fsubs f31,f27,f31
	ctx.f31.f64 = f64(f32(ctx.f27.f64 - ctx.f31.f64));
	// fsubs f30,f8,f4
	ctx.f30.f64 = f64(f32(ctx.f8.f64 - ctx.f4.f64));
	// fmr f29,f8
	ctx.f29.f64 = ctx.f8.f64;
	// fsubs f1,f1,f28
	ctx.f1.f64 = f64(f32(ctx.f1.f64 - ctx.f28.f64));
	// fadds f4,f24,f6
	ctx.f4.f64 = f64(f32(ctx.f24.f64 + ctx.f6.f64));
	// fadds f8,f25,f5
	ctx.f8.f64 = f64(f32(ctx.f25.f64 + ctx.f5.f64));
	// fadds f27,f2,f10
	ctx.f27.f64 = f64(f32(ctx.f2.f64 + ctx.f10.f64));
	// stfs f27,40(r3)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r3.u32 + 40, temp.u32);
	// fsubs f2,f10,f2
	ctx.f2.f64 = f64(f32(ctx.f10.f64 - ctx.f2.f64));
	// stfs f2,56(r3)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r3.u32 + 56, temp.u32);
	// fsubs f10,f6,f24
	ctx.f10.f64 = f64(f32(ctx.f6.f64 - ctx.f24.f64));
	// fsubs f28,f5,f25
	ctx.f28.f64 = f64(f32(ctx.f5.f64 - ctx.f25.f64));
	// fmuls f6,f30,f11
	ctx.f6.f64 = f64(f32(ctx.f30.f64 * ctx.f11.f64));
	// fadds f5,f7,f9
	ctx.f5.f64 = f64(f32(ctx.f7.f64 + ctx.f9.f64));
	// fadds f2,f8,f4
	ctx.f2.f64 = f64(f32(ctx.f8.f64 + ctx.f4.f64));
	// stfs f2,64(r3)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r3.u32 + 64, temp.u32);
	// fsubs f8,f4,f8
	ctx.f8.f64 = f64(f32(ctx.f4.f64 - ctx.f8.f64));
	// stfs f8,80(r3)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r3.u32 + 80, temp.u32);
	// fadds f8,f31,f1
	ctx.f8.f64 = f64(f32(ctx.f31.f64 + ctx.f1.f64));
	// fadds f2,f28,f10
	ctx.f2.f64 = f64(f32(ctx.f28.f64 + ctx.f10.f64));
	// lfs f28,128(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 128);
	ctx.f28.f64 = f64(temp.f32);
	// fmadds f4,f29,f13,f6
	ctx.f4.f64 = f64(f32(std::fma(ctx.f29.f64, ctx.f13.f64, ctx.f6.f64)));
	// lfs f29,156(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 156);
	ctx.f29.f64 = f64(temp.f32);
	// fmadds f6,f23,f12,f6
	ctx.f6.f64 = f64(f32(std::fma(ctx.f23.f64, ctx.f12.f64, ctx.f6.f64)));
	// fsubs f31,f8,f5
	ctx.f31.f64 = f64(f32(ctx.f8.f64 - ctx.f5.f64));
	// fmuls f2,f2,f0
	ctx.f2.f64 = f64(f32(ctx.f2.f64 * ctx.f0.f64));
	// fadds f30,f3,f4
	ctx.f30.f64 = f64(f32(ctx.f3.f64 + ctx.f4.f64));
	// stfs f30,52(r3)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r3.u32 + 52, temp.u32);
	// fsubs f4,f3,f4
	ctx.f4.f64 = f64(f32(ctx.f3.f64 - ctx.f4.f64));
	// stfs f4,44(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 44, temp.u32);
	// fadds f3,f26,f6
	ctx.f3.f64 = f64(f32(ctx.f26.f64 + ctx.f6.f64));
	// stfs f3,36(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 36, temp.u32);
	// fsubs f6,f26,f6
	ctx.f6.f64 = f64(f32(ctx.f26.f64 - ctx.f6.f64));
	// stfs f6,60(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 60, temp.u32);
	// lfs f30,108(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 108);
	ctx.f30.f64 = f64(temp.f32);
	// fmuls f6,f31,f11
	ctx.f6.f64 = f64(f32(ctx.f31.f64 * ctx.f11.f64));
	// lfs f31,112(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 112);
	ctx.f31.f64 = f64(temp.f32);
	// fadds f4,f2,f10
	ctx.f4.f64 = f64(f32(ctx.f2.f64 + ctx.f10.f64));
	// stfs f4,72(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 72, temp.u32);
	// fsubs f3,f10,f2
	ctx.f3.f64 = f64(f32(ctx.f10.f64 - ctx.f2.f64));
	// stfs f3,88(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 88, temp.u32);
	// fadds f2,f1,f7
	ctx.f2.f64 = f64(f32(ctx.f1.f64 + ctx.f7.f64));
	// lfs f4,120(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 120);
	ctx.f4.f64 = f64(temp.f32);
	// lfs f3,100(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 100);
	ctx.f3.f64 = f64(temp.f32);
	// lfs f1,104(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 104);
	ctx.f1.f64 = f64(temp.f32);
	// fmadds f7,f5,f12,f6
	ctx.f7.f64 = f64(f32(std::fma(ctx.f5.f64, ctx.f12.f64, ctx.f6.f64)));
	// lfs f5,96(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 96);
	ctx.f5.f64 = f64(temp.f32);
	// fmadds f8,f8,f13,f6
	ctx.f8.f64 = f64(f32(std::fma(ctx.f8.f64, ctx.f13.f64, ctx.f6.f64)));
	// lfs f6,124(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 124);
	ctx.f6.f64 = f64(temp.f32);
	// fadds f26,f5,f6
	ctx.f26.f64 = f64(f32(ctx.f5.f64 + ctx.f6.f64));
	// fmuls f10,f2,f0
	ctx.f10.f64 = f64(f32(ctx.f2.f64 * ctx.f0.f64));
	// lfs f2,116(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 116);
	ctx.f2.f64 = f64(temp.f32);
	// fadds f27,f10,f9
	ctx.f27.f64 = f64(f32(ctx.f10.f64 + ctx.f9.f64));
	// fsubs f9,f9,f10
	ctx.f9.f64 = f64(f32(ctx.f9.f64 - ctx.f10.f64));
	// fsubs f10,f5,f6
	ctx.f10.f64 = f64(f32(ctx.f5.f64 - ctx.f6.f64));
	// fadds f6,f3,f4
	ctx.f6.f64 = f64(f32(ctx.f3.f64 + ctx.f4.f64));
	// fsubs f5,f3,f4
	ctx.f5.f64 = f64(f32(ctx.f3.f64 - ctx.f4.f64));
	// fadds f4,f1,f2
	ctx.f4.f64 = f64(f32(ctx.f1.f64 + ctx.f2.f64));
	// fsubs f3,f1,f2
	ctx.f3.f64 = f64(f32(ctx.f1.f64 - ctx.f2.f64));
	// fadds f2,f30,f31
	ctx.f2.f64 = f64(f32(ctx.f30.f64 + ctx.f31.f64));
	// fsubs f1,f30,f31
	ctx.f1.f64 = f64(f32(ctx.f30.f64 - ctx.f31.f64));
	// lfs f30,172(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 172);
	ctx.f30.f64 = f64(temp.f32);
	// fadds f31,f27,f7
	ctx.f31.f64 = f64(f32(ctx.f27.f64 + ctx.f7.f64));
	// stfs f31,68(r3)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r3.u32 + 68, temp.u32);
	// fadds f31,f9,f8
	ctx.f31.f64 = f64(f32(ctx.f9.f64 + ctx.f8.f64));
	// stfs f31,84(r3)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r3.u32 + 84, temp.u32);
	// fsubs f9,f9,f8
	ctx.f9.f64 = f64(f32(ctx.f9.f64 - ctx.f8.f64));
	// stfs f9,76(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 76, temp.u32);
	// fsubs f8,f27,f7
	ctx.f8.f64 = f64(f32(ctx.f27.f64 - ctx.f7.f64));
	// stfs f8,92(r3)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r3.u32 + 92, temp.u32);
	// fadds f31,f3,f5
	ctx.f31.f64 = f64(f32(ctx.f3.f64 + ctx.f5.f64));
	// lfs f27,180(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 180);
	ctx.f27.f64 = f64(temp.f32);
	// fadds f8,f5,f10
	ctx.f8.f64 = f64(f32(ctx.f5.f64 + ctx.f10.f64));
	// fadds f7,f4,f6
	ctx.f7.f64 = f64(f32(ctx.f4.f64 + ctx.f6.f64));
	// fsubs f4,f6,f4
	ctx.f4.f64 = f64(f32(ctx.f6.f64 - ctx.f4.f64));
	// fadds f5,f2,f26
	ctx.f5.f64 = f64(f32(ctx.f2.f64 + ctx.f26.f64));
	// fsubs f9,f26,f2
	ctx.f9.f64 = f64(f32(ctx.f26.f64 - ctx.f2.f64));
	// lfs f26,168(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 168);
	ctx.f26.f64 = f64(temp.f32);
	// fmuls f6,f31,f0
	ctx.f6.f64 = f64(f32(ctx.f31.f64 * ctx.f0.f64));
	// lfs f31,176(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 176);
	ctx.f31.f64 = f64(temp.f32);
	// fadds f2,f7,f5
	ctx.f2.f64 = f64(f32(ctx.f7.f64 + ctx.f5.f64));
	// stfs f2,96(r3)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r3.u32 + 96, temp.u32);
	// fsubs f7,f5,f7
	ctx.f7.f64 = f64(f32(ctx.f5.f64 - ctx.f7.f64));
	// stfs f7,112(r3)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r3.u32 + 112, temp.u32);
	// fadds f7,f1,f3
	ctx.f7.f64 = f64(f32(ctx.f1.f64 + ctx.f3.f64));
	// fadds f4,f4,f9
	ctx.f4.f64 = f64(f32(ctx.f4.f64 + ctx.f9.f64));
	// fadds f5,f6,f10
	ctx.f5.f64 = f64(f32(ctx.f6.f64 + ctx.f10.f64));
	// fsubs f10,f10,f6
	ctx.f10.f64 = f64(f32(ctx.f10.f64 - ctx.f6.f64));
	// fsubs f3,f7,f8
	ctx.f3.f64 = f64(f32(ctx.f7.f64 - ctx.f8.f64));
	// fmuls f6,f4,f0
	ctx.f6.f64 = f64(f32(ctx.f4.f64 * ctx.f0.f64));
	// fmuls f4,f3,f11
	ctx.f4.f64 = f64(f32(ctx.f3.f64 * ctx.f11.f64));
	// fadds f2,f6,f9
	ctx.f2.f64 = f64(f32(ctx.f6.f64 + ctx.f9.f64));
	// stfs f2,104(r3)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r3.u32 + 104, temp.u32);
	// fsubs f1,f9,f6
	ctx.f1.f64 = f64(f32(ctx.f9.f64 - ctx.f6.f64));
	// stfs f1,120(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 120, temp.u32);
	// lfs f2,188(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 188);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,160(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 160);
	ctx.f1.f64 = f64(temp.f32);
	// fmadds f9,f7,f13,f4
	ctx.f9.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f13.f64, ctx.f4.f64)));
	// fmadds f8,f8,f12,f4
	ctx.f8.f64 = f64(f32(std::fma(ctx.f8.f64, ctx.f12.f64, ctx.f4.f64)));
	// fadds f7,f10,f9
	ctx.f7.f64 = f64(f32(ctx.f10.f64 + ctx.f9.f64));
	// stfs f7,116(r3)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r3.u32 + 116, temp.u32);
	// fadds f4,f5,f8
	ctx.f4.f64 = f64(f32(ctx.f5.f64 + ctx.f8.f64));
	// lfs f7,132(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 132);
	ctx.f7.f64 = f64(temp.f32);
	// fsubs f3,f5,f8
	ctx.f3.f64 = f64(f32(ctx.f5.f64 - ctx.f8.f64));
	// lfs f8,152(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 152);
	ctx.f8.f64 = f64(temp.f32);
	// fsubs f6,f10,f9
	ctx.f6.f64 = f64(f32(ctx.f10.f64 - ctx.f9.f64));
	// stfs f6,108(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 108, temp.u32);
	// fadds f25,f7,f8
	ctx.f25.f64 = f64(f32(ctx.f7.f64 + ctx.f8.f64));
	// lfs f5,136(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 136);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f6,148(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 148);
	ctx.f6.f64 = f64(temp.f32);
	// fsubs f8,f7,f8
	ctx.f8.f64 = f64(f32(ctx.f7.f64 - ctx.f8.f64));
	// stfs f4,100(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 100, temp.u32);
	// fadds f7,f5,f6
	ctx.f7.f64 = f64(f32(ctx.f5.f64 + ctx.f6.f64));
	// stfs f3,124(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 124, temp.u32);
	// fsubs f10,f28,f29
	ctx.f10.f64 = f64(f32(ctx.f28.f64 - ctx.f29.f64));
	// lfs f4,144(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 144);
	ctx.f4.f64 = f64(temp.f32);
	// fsubs f6,f5,f6
	ctx.f6.f64 = f64(f32(ctx.f5.f64 - ctx.f6.f64));
	// lfs f3,140(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 140);
	ctx.f3.f64 = f64(temp.f32);
	// fadds f9,f28,f29
	ctx.f9.f64 = f64(f32(ctx.f28.f64 + ctx.f29.f64));
	// fadds f5,f3,f4
	ctx.f5.f64 = f64(f32(ctx.f3.f64 + ctx.f4.f64));
	// lfs f28,164(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 164);
	ctx.f28.f64 = f64(temp.f32);
	// fsubs f23,f3,f4
	ctx.f23.f64 = f64(f32(ctx.f3.f64 - ctx.f4.f64));
	// lfs f29,184(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 184);
	ctx.f29.f64 = f64(temp.f32);
	// fadds f3,f7,f25
	ctx.f3.f64 = f64(f32(ctx.f7.f64 + ctx.f25.f64));
	// fadds f4,f8,f10
	ctx.f4.f64 = f64(f32(ctx.f8.f64 + ctx.f10.f64));
	// fadds f24,f6,f8
	ctx.f24.f64 = f64(f32(ctx.f6.f64 + ctx.f8.f64));
	// fsubs f22,f25,f7
	ctx.f22.f64 = f64(f32(ctx.f25.f64 - ctx.f7.f64));
	// fadds f8,f5,f9
	ctx.f8.f64 = f64(f32(ctx.f5.f64 + ctx.f9.f64));
	// fadds f25,f28,f29
	ctx.f25.f64 = f64(f32(ctx.f28.f64 + ctx.f29.f64));
	// fsubs f9,f9,f5
	ctx.f9.f64 = f64(f32(ctx.f9.f64 - ctx.f5.f64));
	// fsubs f29,f28,f29
	ctx.f29.f64 = f64(f32(ctx.f28.f64 - ctx.f29.f64));
	// fadds f7,f1,f2
	ctx.f7.f64 = f64(f32(ctx.f1.f64 + ctx.f2.f64));
	// fadds f5,f30,f31
	ctx.f5.f64 = f64(f32(ctx.f30.f64 + ctx.f31.f64));
	// fadds f28,f26,f27
	ctx.f28.f64 = f64(f32(ctx.f26.f64 + ctx.f27.f64));
	// fmuls f24,f24,f0
	ctx.f24.f64 = f64(f32(ctx.f24.f64 * ctx.f0.f64));
	// fadds f21,f3,f8
	ctx.f21.f64 = f64(f32(ctx.f3.f64 + ctx.f8.f64));
	// stfs f21,128(r3)
	temp.f32 = f32(ctx.f21.f64);
	REX_STORE_U32(ctx.r3.u32 + 128, temp.u32);
	// fsubs f8,f8,f3
	ctx.f8.f64 = f64(f32(ctx.f8.f64 - ctx.f3.f64));
	// stfs f8,144(r3)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r3.u32 + 144, temp.u32);
	// fadds f8,f23,f6
	ctx.f8.f64 = f64(f32(ctx.f23.f64 + ctx.f6.f64));
	// fadds f23,f22,f9
	ctx.f23.f64 = f64(f32(ctx.f22.f64 + ctx.f9.f64));
	// fsubs f30,f30,f31
	ctx.f30.f64 = f64(f32(ctx.f30.f64 - ctx.f31.f64));
	// fadds f3,f24,f10
	ctx.f3.f64 = f64(f32(ctx.f24.f64 + ctx.f10.f64));
	// fsubs f31,f10,f24
	ctx.f31.f64 = f64(f32(ctx.f10.f64 - ctx.f24.f64));
	// fsubs f10,f1,f2
	ctx.f10.f64 = f64(f32(ctx.f1.f64 - ctx.f2.f64));
	// fsubs f1,f8,f4
	ctx.f1.f64 = f64(f32(ctx.f8.f64 - ctx.f4.f64));
	// fsubs f6,f26,f27
	ctx.f6.f64 = f64(f32(ctx.f26.f64 - ctx.f27.f64));
	// fmr f27,f8
	ctx.f27.f64 = ctx.f8.f64;
	// fadds f8,f5,f7
	ctx.f8.f64 = f64(f32(ctx.f5.f64 + ctx.f7.f64));
	// fmuls f2,f23,f0
	ctx.f2.f64 = f64(f32(ctx.f23.f64 * ctx.f0.f64));
	// fmuls f1,f1,f11
	ctx.f1.f64 = f64(f32(ctx.f1.f64 * ctx.f11.f64));
	// fadds f26,f2,f9
	ctx.f26.f64 = f64(f32(ctx.f2.f64 + ctx.f9.f64));
	// stfs f26,136(r3)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r3.u32 + 136, temp.u32);
	// fsubs f9,f9,f2
	ctx.f9.f64 = f64(f32(ctx.f9.f64 - ctx.f2.f64));
	// stfs f9,152(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 152, temp.u32);
	// fmadds f9,f27,f13,f1
	ctx.f9.f64 = f64(f32(std::fma(ctx.f27.f64, ctx.f13.f64, ctx.f1.f64)));
	// fmadds f4,f4,f12,f1
	ctx.f4.f64 = f64(f32(std::fma(ctx.f4.f64, ctx.f12.f64, ctx.f1.f64)));
	// fadds f2,f31,f9
	ctx.f2.f64 = f64(f32(ctx.f31.f64 + ctx.f9.f64));
	// stfs f2,148(r3)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r3.u32 + 148, temp.u32);
	// fsubs f1,f31,f9
	ctx.f1.f64 = f64(f32(ctx.f31.f64 - ctx.f9.f64));
	// stfs f1,140(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 140, temp.u32);
	// fadds f9,f3,f4
	ctx.f9.f64 = f64(f32(ctx.f3.f64 + ctx.f4.f64));
	// stfs f9,132(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 132, temp.u32);
	// fsubs f9,f7,f5
	ctx.f9.f64 = f64(f32(ctx.f7.f64 - ctx.f5.f64));
	// lfs f2,216(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 216);
	ctx.f2.f64 = f64(temp.f32);
	// fsubs f4,f3,f4
	ctx.f4.f64 = f64(f32(ctx.f3.f64 - ctx.f4.f64));
	// stfs f4,156(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 156, temp.u32);
	// fsubs f1,f25,f28
	ctx.f1.f64 = f64(f32(ctx.f25.f64 - ctx.f28.f64));
	// lfs f31,196(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 196);
	ctx.f31.f64 = f64(temp.f32);
	// fadds f3,f6,f29
	ctx.f3.f64 = f64(f32(ctx.f6.f64 + ctx.f29.f64));
	// fadds f6,f30,f6
	ctx.f6.f64 = f64(f32(ctx.f30.f64 + ctx.f6.f64));
	// lfs f30,212(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 212);
	ctx.f30.f64 = f64(temp.f32);
	// fadds f7,f29,f10
	ctx.f7.f64 = f64(f32(ctx.f29.f64 + ctx.f10.f64));
	// lfs f29,204(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 204);
	ctx.f29.f64 = f64(temp.f32);
	// fadds f4,f28,f25
	ctx.f4.f64 = f64(f32(ctx.f28.f64 + ctx.f25.f64));
	// fadds f26,f1,f9
	ctx.f26.f64 = f64(f32(ctx.f1.f64 + ctx.f9.f64));
	// lfs f1,220(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 220);
	ctx.f1.f64 = f64(temp.f32);
	// fmuls f5,f3,f0
	ctx.f5.f64 = f64(f32(ctx.f3.f64 * ctx.f0.f64));
	// lfs f3,192(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 192);
	ctx.f3.f64 = f64(temp.f32);
	// fmr f22,f6
	ctx.f22.f64 = ctx.f6.f64;
	// fsubs f23,f6,f7
	ctx.f23.f64 = f64(f32(ctx.f6.f64 - ctx.f7.f64));
	// fsubs f27,f8,f4
	ctx.f27.f64 = f64(f32(ctx.f8.f64 - ctx.f4.f64));
	// stfs f27,176(r3)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r3.u32 + 176, temp.u32);
	// fadds f28,f4,f8
	ctx.f28.f64 = f64(f32(ctx.f4.f64 + ctx.f8.f64));
	// lfs f4,208(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 208);
	ctx.f4.f64 = f64(temp.f32);
	// lfs f8,200(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 200);
	ctx.f8.f64 = f64(temp.f32);
	// fmr f24,f7
	ctx.f24.f64 = ctx.f7.f64;
	// stfs f28,160(r3)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r3.u32 + 160, temp.u32);
	// fadds f6,f31,f2
	ctx.f6.f64 = f64(f32(ctx.f31.f64 + ctx.f2.f64));
	// fadds f7,f3,f1
	ctx.f7.f64 = f64(f32(ctx.f3.f64 + ctx.f1.f64));
	// fadds f25,f29,f4
	ctx.f25.f64 = f64(f32(ctx.f29.f64 + ctx.f4.f64));
	// fmuls f27,f26,f0
	ctx.f27.f64 = f64(f32(ctx.f26.f64 * ctx.f0.f64));
	// fadds f28,f5,f10
	ctx.f28.f64 = f64(f32(ctx.f5.f64 + ctx.f10.f64));
	// fsubs f5,f10,f5
	ctx.f5.f64 = f64(f32(ctx.f10.f64 - ctx.f5.f64));
	// fadds f26,f8,f30
	ctx.f26.f64 = f64(f32(ctx.f8.f64 + ctx.f30.f64));
	// fsubs f10,f3,f1
	ctx.f10.f64 = f64(f32(ctx.f3.f64 - ctx.f1.f64));
	// fsubs f3,f31,f2
	ctx.f3.f64 = f64(f32(ctx.f31.f64 - ctx.f2.f64));
	// fsubs f31,f29,f4
	ctx.f31.f64 = f64(f32(ctx.f29.f64 - ctx.f4.f64));
	// fmuls f4,f23,f11
	ctx.f4.f64 = f64(f32(ctx.f23.f64 * ctx.f11.f64));
	// fsubs f8,f8,f30
	ctx.f8.f64 = f64(f32(ctx.f8.f64 - ctx.f30.f64));
	// fadds f2,f27,f9
	ctx.f2.f64 = f64(f32(ctx.f27.f64 + ctx.f9.f64));
	// stfs f2,168(r3)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r3.u32 + 168, temp.u32);
	// fsubs f1,f9,f27
	ctx.f1.f64 = f64(f32(ctx.f9.f64 - ctx.f27.f64));
	// stfs f1,184(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 184, temp.u32);
	// fadds f1,f25,f7
	ctx.f1.f64 = f64(f32(ctx.f25.f64 + ctx.f7.f64));
	// fadds f2,f26,f6
	ctx.f2.f64 = f64(f32(ctx.f26.f64 + ctx.f6.f64));
	// fsubs f30,f6,f26
	ctx.f30.f64 = f64(f32(ctx.f6.f64 - ctx.f26.f64));
	// fsubs f9,f7,f25
	ctx.f9.f64 = f64(f32(ctx.f7.f64 - ctx.f25.f64));
	// fadds f7,f3,f10
	ctx.f7.f64 = f64(f32(ctx.f3.f64 + ctx.f10.f64));
	// fmadds f6,f22,f13,f4
	ctx.f6.f64 = f64(f32(std::fma(ctx.f22.f64, ctx.f13.f64, ctx.f4.f64)));
	// fmadds f4,f24,f12,f4
	ctx.f4.f64 = f64(f32(std::fma(ctx.f24.f64, ctx.f12.f64, ctx.f4.f64)));
	// fadds f29,f2,f1
	ctx.f29.f64 = f64(f32(ctx.f2.f64 + ctx.f1.f64));
	// stfs f29,192(r3)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r3.u32 + 192, temp.u32);
	// fsubs f2,f1,f2
	ctx.f2.f64 = f64(f32(ctx.f1.f64 - ctx.f2.f64));
	// stfs f2,208(r3)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r3.u32 + 208, temp.u32);
	// fadds f2,f31,f8
	ctx.f2.f64 = f64(f32(ctx.f31.f64 + ctx.f8.f64));
	// fadds f1,f30,f9
	ctx.f1.f64 = f64(f32(ctx.f30.f64 + ctx.f9.f64));
	// fadds f31,f5,f6
	ctx.f31.f64 = f64(f32(ctx.f5.f64 + ctx.f6.f64));
	// stfs f31,180(r3)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r3.u32 + 180, temp.u32);
	// fsubs f6,f5,f6
	ctx.f6.f64 = f64(f32(ctx.f5.f64 - ctx.f6.f64));
	// stfs f6,172(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 172, temp.u32);
	// fmuls f6,f1,f0
	ctx.f6.f64 = f64(f32(ctx.f1.f64 * ctx.f0.f64));
	// lfs f31,240(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 240);
	ctx.f31.f64 = f64(temp.f32);
	// fsubs f1,f2,f7
	ctx.f1.f64 = f64(f32(ctx.f2.f64 - ctx.f7.f64));
	// lfs f30,236(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 236);
	ctx.f30.f64 = f64(temp.f32);
	// fadds f8,f8,f3
	ctx.f8.f64 = f64(f32(ctx.f8.f64 + ctx.f3.f64));
	// lfs f3,228(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 228);
	ctx.f3.f64 = f64(temp.f32);
	// fadds f5,f28,f4
	ctx.f5.f64 = f64(f32(ctx.f28.f64 + ctx.f4.f64));
	// stfs f5,164(r3)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r3.u32 + 164, temp.u32);
	// fsubs f4,f28,f4
	ctx.f4.f64 = f64(f32(ctx.f28.f64 - ctx.f4.f64));
	// stfs f4,188(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 188, temp.u32);
	// fadds f4,f6,f9
	ctx.f4.f64 = f64(f32(ctx.f6.f64 + ctx.f9.f64));
	// stfs f4,200(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 200, temp.u32);
	// fmuls f5,f1,f11
	ctx.f5.f64 = f64(f32(ctx.f1.f64 * ctx.f11.f64));
	// lfs f4,248(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 248);
	ctx.f4.f64 = f64(temp.f32);
	// fmuls f8,f8,f0
	ctx.f8.f64 = f64(f32(ctx.f8.f64 * ctx.f0.f64));
	// fsubs f1,f9,f6
	ctx.f1.f64 = f64(f32(ctx.f9.f64 - ctx.f6.f64));
	// lfs f6,224(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 224);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f1,216(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 216, temp.u32);
	// lfs f1,232(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 232);
	ctx.f1.f64 = f64(temp.f32);
	// fmadds f7,f7,f12,f5
	ctx.f7.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f12.f64, ctx.f5.f64)));
	// fadds f29,f8,f10
	ctx.f29.f64 = f64(f32(ctx.f8.f64 + ctx.f10.f64));
	// fmadds f9,f2,f13,f5
	ctx.f9.f64 = f64(f32(std::fma(ctx.f2.f64, ctx.f13.f64, ctx.f5.f64)));
	// lfs f5,252(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 252);
	ctx.f5.f64 = f64(temp.f32);
	// fsubs f8,f10,f8
	ctx.f8.f64 = f64(f32(ctx.f10.f64 - ctx.f8.f64));
	// lfs f2,244(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 244);
	ctx.f2.f64 = f64(temp.f32);
	// fsubs f10,f6,f5
	ctx.f10.f64 = f64(f32(ctx.f6.f64 - ctx.f5.f64));
	// fadds f28,f6,f5
	ctx.f28.f64 = f64(f32(ctx.f6.f64 + ctx.f5.f64));
	// fsubs f5,f3,f4
	ctx.f5.f64 = f64(f32(ctx.f3.f64 - ctx.f4.f64));
	// fadds f6,f3,f4
	ctx.f6.f64 = f64(f32(ctx.f3.f64 + ctx.f4.f64));
	// fsubs f3,f1,f2
	ctx.f3.f64 = f64(f32(ctx.f1.f64 - ctx.f2.f64));
	// fadds f4,f1,f2
	ctx.f4.f64 = f64(f32(ctx.f1.f64 + ctx.f2.f64));
	// fadds f2,f30,f31
	ctx.f2.f64 = f64(f32(ctx.f30.f64 + ctx.f31.f64));
	// fsubs f1,f30,f31
	ctx.f1.f64 = f64(f32(ctx.f30.f64 - ctx.f31.f64));
	// fadds f31,f29,f7
	ctx.f31.f64 = f64(f32(ctx.f29.f64 + ctx.f7.f64));
	// stfs f31,196(r3)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r3.u32 + 196, temp.u32);
	// fadds f31,f8,f9
	ctx.f31.f64 = f64(f32(ctx.f8.f64 + ctx.f9.f64));
	// stfs f31,212(r3)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r3.u32 + 212, temp.u32);
	// fsubs f9,f8,f9
	ctx.f9.f64 = f64(f32(ctx.f8.f64 - ctx.f9.f64));
	// stfs f9,204(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 204, temp.u32);
	// fsubs f8,f29,f7
	ctx.f8.f64 = f64(f32(ctx.f29.f64 - ctx.f7.f64));
	// stfs f8,220(r3)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r3.u32 + 220, temp.u32);
	// fadds f8,f5,f10
	ctx.f8.f64 = f64(f32(ctx.f5.f64 + ctx.f10.f64));
	// fadds f31,f3,f5
	ctx.f31.f64 = f64(f32(ctx.f3.f64 + ctx.f5.f64));
	// fadds f7,f4,f6
	ctx.f7.f64 = f64(f32(ctx.f4.f64 + ctx.f6.f64));
	// fadds f5,f2,f28
	ctx.f5.f64 = f64(f32(ctx.f2.f64 + ctx.f28.f64));
	// fsubs f9,f28,f2
	ctx.f9.f64 = f64(f32(ctx.f28.f64 - ctx.f2.f64));
	// fsubs f4,f6,f4
	ctx.f4.f64 = f64(f32(ctx.f6.f64 - ctx.f4.f64));
	// fmuls f6,f31,f0
	ctx.f6.f64 = f64(f32(ctx.f31.f64 * ctx.f0.f64));
	// fadds f2,f7,f5
	ctx.f2.f64 = f64(f32(ctx.f7.f64 + ctx.f5.f64));
	// stfs f2,224(r3)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r3.u32 + 224, temp.u32);
	// fsubs f7,f5,f7
	ctx.f7.f64 = f64(f32(ctx.f5.f64 - ctx.f7.f64));
	// stfs f7,240(r3)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r3.u32 + 240, temp.u32);
	// fadds f7,f1,f3
	ctx.f7.f64 = f64(f32(ctx.f1.f64 + ctx.f3.f64));
	// fadds f4,f4,f9
	ctx.f4.f64 = f64(f32(ctx.f4.f64 + ctx.f9.f64));
	// fadds f5,f6,f10
	ctx.f5.f64 = f64(f32(ctx.f6.f64 + ctx.f10.f64));
	// fsubs f10,f10,f6
	ctx.f10.f64 = f64(f32(ctx.f10.f64 - ctx.f6.f64));
	// fsubs f3,f7,f8
	ctx.f3.f64 = f64(f32(ctx.f7.f64 - ctx.f8.f64));
	// fmuls f6,f4,f0
	ctx.f6.f64 = f64(f32(ctx.f4.f64 * ctx.f0.f64));
	// fmuls f4,f3,f11
	ctx.f4.f64 = f64(f32(ctx.f3.f64 * ctx.f11.f64));
	// fadds f2,f6,f9
	ctx.f2.f64 = f64(f32(ctx.f6.f64 + ctx.f9.f64));
	// stfs f2,232(r3)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r3.u32 + 232, temp.u32);
	// fsubs f1,f9,f6
	ctx.f1.f64 = f64(f32(ctx.f9.f64 - ctx.f6.f64));
	// stfs f1,248(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 248, temp.u32);
	// fmadds f9,f7,f13,f4
	ctx.f9.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f13.f64, ctx.f4.f64)));
	// fmadds f8,f8,f12,f4
	ctx.f8.f64 = f64(f32(std::fma(ctx.f8.f64, ctx.f12.f64, ctx.f4.f64)));
	// fadds f7,f10,f9
	ctx.f7.f64 = f64(f32(ctx.f10.f64 + ctx.f9.f64));
	// stfs f7,244(r3)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r3.u32 + 244, temp.u32);
	// fsubs f6,f10,f9
	ctx.f6.f64 = f64(f32(ctx.f10.f64 - ctx.f9.f64));
	// stfs f6,236(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 236, temp.u32);
	// fadds f4,f5,f8
	ctx.f4.f64 = f64(f32(ctx.f5.f64 + ctx.f8.f64));
	// stfs f4,228(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 228, temp.u32);
	// fsubs f3,f5,f8
	ctx.f3.f64 = f64(f32(ctx.f5.f64 - ctx.f8.f64));
	// stfs f3,252(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 252, temp.u32);
	// lfs f9,0(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 0);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f10,224(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 224);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f8,192(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 192);
	ctx.f8.f64 = f64(temp.f32);
	// fadds f6,f9,f10
	ctx.f6.f64 = f64(f32(ctx.f9.f64 + ctx.f10.f64));
	// lfs f7,32(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 32);
	ctx.f7.f64 = f64(temp.f32);
	// fsubs f10,f9,f10
	ctx.f10.f64 = f64(f32(ctx.f9.f64 - ctx.f10.f64));
	// fadds f5,f7,f8
	ctx.f5.f64 = f64(f32(ctx.f7.f64 + ctx.f8.f64));
	// fmr f9,f21
	ctx.f9.f64 = ctx.f21.f64;
	// fsubs f8,f7,f8
	ctx.f8.f64 = f64(f32(ctx.f7.f64 - ctx.f8.f64));
	// lfs f7,96(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 96);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f3,64(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 64);
	ctx.f3.f64 = f64(temp.f32);
	// fadds f24,f7,f9
	ctx.f24.f64 = f64(f32(ctx.f7.f64 + ctx.f9.f64));
	// lfs f4,160(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 160);
	ctx.f4.f64 = f64(temp.f32);
	// fsubs f23,f7,f9
	ctx.f23.f64 = f64(f32(ctx.f7.f64 - ctx.f9.f64));
	// fadds f7,f3,f4
	ctx.f7.f64 = f64(f32(ctx.f3.f64 + ctx.f4.f64));
	// lfs f1,196(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 196);
	ctx.f1.f64 = f64(temp.f32);
	// fsubs f4,f3,f4
	ctx.f4.f64 = f64(f32(ctx.f3.f64 - ctx.f4.f64));
	// lfs f28,36(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 36);
	ctx.f28.f64 = f64(temp.f32);
	// lfs f31,68(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 68);
	ctx.f31.f64 = f64(temp.f32);
	// lfs f27,164(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 164);
	ctx.f27.f64 = f64(temp.f32);
	// lfs f2,4(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 4);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f30,132(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 132);
	ctx.f30.f64 = f64(temp.f32);
	// lfs f29,228(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 228);
	ctx.f29.f64 = f64(temp.f32);
	// fadds f25,f8,f10
	ctx.f25.f64 = f64(f32(ctx.f8.f64 + ctx.f10.f64));
	// lfs f26,100(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 100);
	ctx.f26.f64 = f64(temp.f32);
	// fsubs f9,f6,f24
	ctx.f9.f64 = f64(f32(ctx.f6.f64 - ctx.f24.f64));
	// fadds f6,f24,f6
	ctx.f6.f64 = f64(f32(ctx.f24.f64 + ctx.f6.f64));
	// fsubs f22,f5,f7
	ctx.f22.f64 = f64(f32(ctx.f5.f64 - ctx.f7.f64));
	// fadds f21,f4,f8
	ctx.f21.f64 = f64(f32(ctx.f4.f64 + ctx.f8.f64));
	// fadds f3,f7,f5
	ctx.f3.f64 = f64(f32(ctx.f7.f64 + ctx.f5.f64));
	// fadds f7,f28,f1
	ctx.f7.f64 = f64(f32(ctx.f28.f64 + ctx.f1.f64));
	// fadds f5,f31,f27
	ctx.f5.f64 = f64(f32(ctx.f31.f64 + ctx.f27.f64));
	// fsubs f1,f28,f1
	ctx.f1.f64 = f64(f32(ctx.f28.f64 - ctx.f1.f64));
	// fadds f8,f2,f29
	ctx.f8.f64 = f64(f32(ctx.f2.f64 + ctx.f29.f64));
	// fadds f24,f26,f30
	ctx.f24.f64 = f64(f32(ctx.f26.f64 + ctx.f30.f64));
	// fsubs f30,f26,f30
	ctx.f30.f64 = f64(f32(ctx.f26.f64 - ctx.f30.f64));
	// fadds f22,f22,f9
	ctx.f22.f64 = f64(f32(ctx.f22.f64 + ctx.f9.f64));
	// fmuls f28,f21,f0
	ctx.f28.f64 = f64(f32(ctx.f21.f64 * ctx.f0.f64));
	// fadds f21,f3,f6
	ctx.f21.f64 = f64(f32(ctx.f3.f64 + ctx.f6.f64));
	// stfs f21,0(r3)
	temp.f32 = f32(ctx.f21.f64);
	REX_STORE_U32(ctx.r3.u32 + 0, temp.u32);
	// fsubs f6,f6,f3
	ctx.f6.f64 = f64(f32(ctx.f6.f64 - ctx.f3.f64));
	// stfs f6,128(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 128, temp.u32);
	// fadds f6,f23,f4
	ctx.f6.f64 = f64(f32(ctx.f23.f64 + ctx.f4.f64));
	// fsubs f4,f31,f27
	ctx.f4.f64 = f64(f32(ctx.f31.f64 - ctx.f27.f64));
	// fadds f3,f5,f7
	ctx.f3.f64 = f64(f32(ctx.f5.f64 + ctx.f7.f64));
	// fsubs f27,f7,f5
	ctx.f27.f64 = f64(f32(ctx.f7.f64 - ctx.f5.f64));
	// fmuls f7,f22,f0
	ctx.f7.f64 = f64(f32(ctx.f22.f64 * ctx.f0.f64));
	// fadds f5,f28,f10
	ctx.f5.f64 = f64(f32(ctx.f28.f64 + ctx.f10.f64));
	// fsubs f31,f10,f28
	ctx.f31.f64 = f64(f32(ctx.f10.f64 - ctx.f28.f64));
	// fsubs f10,f2,f29
	ctx.f10.f64 = f64(f32(ctx.f2.f64 - ctx.f29.f64));
	// fsubs f2,f6,f25
	ctx.f2.f64 = f64(f32(ctx.f6.f64 - ctx.f25.f64));
	// fmr f29,f6
	ctx.f29.f64 = ctx.f6.f64;
	// fadds f6,f24,f8
	ctx.f6.f64 = f64(f32(ctx.f24.f64 + ctx.f8.f64));
	// fadds f28,f7,f9
	ctx.f28.f64 = f64(f32(ctx.f7.f64 + ctx.f9.f64));
	// stfs f28,64(r3)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r3.u32 + 64, temp.u32);
	// fsubs f9,f9,f7
	ctx.f9.f64 = f64(f32(ctx.f9.f64 - ctx.f7.f64));
	// stfs f9,192(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 192, temp.u32);
	// fsubs f9,f8,f24
	ctx.f9.f64 = f64(f32(ctx.f8.f64 - ctx.f24.f64));
	// fadds f7,f1,f10
	ctx.f7.f64 = f64(f32(ctx.f1.f64 + ctx.f10.f64));
	// fmuls f8,f2,f11
	ctx.f8.f64 = f64(f32(ctx.f2.f64 * ctx.f11.f64));
	// fadds f2,f3,f6
	ctx.f2.f64 = f64(f32(ctx.f3.f64 + ctx.f6.f64));
	// stfs f2,4(r3)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r3.u32 + 4, temp.u32);
	// fsubs f6,f6,f3
	ctx.f6.f64 = f64(f32(ctx.f6.f64 - ctx.f3.f64));
	// stfs f6,132(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 132, temp.u32);
	// fadds f6,f30,f4
	ctx.f6.f64 = f64(f32(ctx.f30.f64 + ctx.f4.f64));
	// fadds f2,f27,f9
	ctx.f2.f64 = f64(f32(ctx.f27.f64 + ctx.f9.f64));
	// fadds f27,f4,f1
	ctx.f27.f64 = f64(f32(ctx.f4.f64 + ctx.f1.f64));
	// lfs f4,200(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 200);
	ctx.f4.f64 = f64(temp.f32);
	// fmadds f3,f29,f13,f8
	ctx.f3.f64 = f64(f32(std::fma(ctx.f29.f64, ctx.f13.f64, ctx.f8.f64)));
	// fmadds f8,f25,f12,f8
	ctx.f8.f64 = f64(f32(std::fma(ctx.f25.f64, ctx.f12.f64, ctx.f8.f64)));
	// fsubs f30,f6,f7
	ctx.f30.f64 = f64(f32(ctx.f6.f64 - ctx.f7.f64));
	// fmuls f2,f2,f0
	ctx.f2.f64 = f64(f32(ctx.f2.f64 * ctx.f0.f64));
	// fadds f29,f31,f3
	ctx.f29.f64 = f64(f32(ctx.f31.f64 + ctx.f3.f64));
	// stfs f29,160(r3)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r3.u32 + 160, temp.u32);
	// fsubs f3,f31,f3
	ctx.f3.f64 = f64(f32(ctx.f31.f64 - ctx.f3.f64));
	// stfs f3,96(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 96, temp.u32);
	// fadds f3,f5,f8
	ctx.f3.f64 = f64(f32(ctx.f5.f64 + ctx.f8.f64));
	// stfs f3,32(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 32, temp.u32);
	// fsubs f8,f5,f8
	ctx.f8.f64 = f64(f32(ctx.f5.f64 - ctx.f8.f64));
	// stfs f8,224(r3)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r3.u32 + 224, temp.u32);
	// fmuls f8,f30,f11
	ctx.f8.f64 = f64(f32(ctx.f30.f64 * ctx.f11.f64));
	// fadds f5,f2,f9
	ctx.f5.f64 = f64(f32(ctx.f2.f64 + ctx.f9.f64));
	// stfs f5,68(r3)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r3.u32 + 68, temp.u32);
	// fsubs f3,f9,f2
	ctx.f3.f64 = f64(f32(ctx.f9.f64 - ctx.f2.f64));
	// stfs f3,196(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 196, temp.u32);
	// lfs f9,232(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 232);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f5,8(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 8);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f3,40(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 40);
	ctx.f3.f64 = f64(temp.f32);
	// fmadds f6,f6,f13,f8
	ctx.f6.f64 = f64(f32(std::fma(ctx.f6.f64, ctx.f13.f64, ctx.f8.f64)));
	// fadds f21,f3,f4
	ctx.f21.f64 = f64(f32(ctx.f3.f64 + ctx.f4.f64));
	// lfs f1,72(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 72);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f2,168(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 168);
	ctx.f2.f64 = f64(temp.f32);
	// fsubs f4,f3,f4
	ctx.f4.f64 = f64(f32(ctx.f3.f64 - ctx.f4.f64));
	// fmuls f27,f27,f0
	ctx.f27.f64 = f64(f32(ctx.f27.f64 * ctx.f0.f64));
	// lfs f31,136(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 136);
	ctx.f31.f64 = f64(temp.f32);
	// fadds f3,f1,f2
	ctx.f3.f64 = f64(f32(ctx.f1.f64 + ctx.f2.f64));
	// lfs f30,104(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 104);
	ctx.f30.f64 = f64(temp.f32);
	// fsubs f2,f1,f2
	ctx.f2.f64 = f64(f32(ctx.f1.f64 - ctx.f2.f64));
	// lfs f29,236(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 236);
	ctx.f29.f64 = f64(temp.f32);
	// fadds f22,f5,f9
	ctx.f22.f64 = f64(f32(ctx.f5.f64 + ctx.f9.f64));
	// lfs f28,12(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 12);
	ctx.f28.f64 = f64(temp.f32);
	// fadds f1,f30,f31
	ctx.f1.f64 = f64(f32(ctx.f30.f64 + ctx.f31.f64));
	// lfs f24,76(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 76);
	ctx.f24.f64 = f64(temp.f32);
	// fsubs f20,f30,f31
	ctx.f20.f64 = f64(f32(ctx.f30.f64 - ctx.f31.f64));
	// lfs f26,204(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 204);
	ctx.f26.f64 = f64(temp.f32);
	// fmadds f8,f7,f12,f8
	ctx.f8.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f12.f64, ctx.f8.f64)));
	// lfs f7,172(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 172);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f25,44(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 44);
	ctx.f25.f64 = f64(temp.f32);
	// lfs f23,140(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 140);
	ctx.f23.f64 = f64(temp.f32);
	// fadds f31,f27,f10
	ctx.f31.f64 = f64(f32(ctx.f27.f64 + ctx.f10.f64));
	// fsubs f30,f10,f27
	ctx.f30.f64 = f64(f32(ctx.f10.f64 - ctx.f27.f64));
	// fsubs f10,f5,f9
	ctx.f10.f64 = f64(f32(ctx.f5.f64 - ctx.f9.f64));
	// fadds f5,f3,f21
	ctx.f5.f64 = f64(f32(ctx.f3.f64 + ctx.f21.f64));
	// fadds f27,f1,f22
	ctx.f27.f64 = f64(f32(ctx.f1.f64 + ctx.f22.f64));
	// fadds f19,f2,f4
	ctx.f19.f64 = f64(f32(ctx.f2.f64 + ctx.f4.f64));
	// fsubs f9,f22,f1
	ctx.f9.f64 = f64(f32(ctx.f22.f64 - ctx.f1.f64));
	// fsubs f22,f21,f3
	ctx.f22.f64 = f64(f32(ctx.f21.f64 - ctx.f3.f64));
	// fadds f1,f31,f8
	ctx.f1.f64 = f64(f32(ctx.f31.f64 + ctx.f8.f64));
	// stfs f1,36(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 36, temp.u32);
	// fadds f3,f30,f6
	ctx.f3.f64 = f64(f32(ctx.f30.f64 + ctx.f6.f64));
	// stfs f3,164(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 164, temp.u32);
	// fsubs f1,f30,f6
	ctx.f1.f64 = f64(f32(ctx.f30.f64 - ctx.f6.f64));
	// stfs f1,100(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 100, temp.u32);
	// fadds f4,f4,f10
	ctx.f4.f64 = f64(f32(ctx.f4.f64 + ctx.f10.f64));
	// fadds f30,f5,f27
	ctx.f30.f64 = f64(f32(ctx.f5.f64 + ctx.f27.f64));
	// stfs f30,8(r3)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r3.u32 + 8, temp.u32);
	// fmuls f6,f19,f0
	ctx.f6.f64 = f64(f32(ctx.f19.f64 * ctx.f0.f64));
	// fsubs f5,f27,f5
	ctx.f5.f64 = f64(f32(ctx.f27.f64 - ctx.f5.f64));
	// stfs f5,136(r3)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r3.u32 + 136, temp.u32);
	// fadds f5,f20,f2
	ctx.f5.f64 = f64(f32(ctx.f20.f64 + ctx.f2.f64));
	// fadds f30,f22,f9
	ctx.f30.f64 = f64(f32(ctx.f22.f64 + ctx.f9.f64));
	// fsubs f8,f31,f8
	ctx.f8.f64 = f64(f32(ctx.f31.f64 - ctx.f8.f64));
	// stfs f8,228(r3)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r3.u32 + 228, temp.u32);
	// fadds f8,f28,f29
	ctx.f8.f64 = f64(f32(ctx.f28.f64 + ctx.f29.f64));
	// fadds f31,f24,f7
	ctx.f31.f64 = f64(f32(ctx.f24.f64 + ctx.f7.f64));
	// fadds f3,f25,f26
	ctx.f3.f64 = f64(f32(ctx.f25.f64 + ctx.f26.f64));
	// fsubs f1,f25,f26
	ctx.f1.f64 = f64(f32(ctx.f25.f64 - ctx.f26.f64));
	// fsubs f7,f24,f7
	ctx.f7.f64 = f64(f32(ctx.f24.f64 - ctx.f7.f64));
	// fadds f2,f6,f10
	ctx.f2.f64 = f64(f32(ctx.f6.f64 + ctx.f10.f64));
	// fsubs f6,f10,f6
	ctx.f6.f64 = f64(f32(ctx.f10.f64 - ctx.f6.f64));
	// fsubs f10,f28,f29
	ctx.f10.f64 = f64(f32(ctx.f28.f64 - ctx.f29.f64));
	// fsubs f29,f5,f4
	ctx.f29.f64 = f64(f32(ctx.f5.f64 - ctx.f4.f64));
	// fmuls f30,f30,f0
	ctx.f30.f64 = f64(f32(ctx.f30.f64 * ctx.f0.f64));
	// fsubs f21,f3,f31
	ctx.f21.f64 = f64(f32(ctx.f3.f64 - ctx.f31.f64));
	// fadds f27,f7,f1
	ctx.f27.f64 = f64(f32(ctx.f7.f64 + ctx.f1.f64));
	// fmuls f29,f29,f11
	ctx.f29.f64 = f64(f32(ctx.f29.f64 * ctx.f11.f64));
	// fadds f28,f30,f9
	ctx.f28.f64 = f64(f32(ctx.f30.f64 + ctx.f9.f64));
	// stfs f28,72(r3)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r3.u32 + 72, temp.u32);
	// fsubs f9,f9,f30
	ctx.f9.f64 = f64(f32(ctx.f9.f64 - ctx.f30.f64));
	// stfs f9,200(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 200, temp.u32);
	// lfs f30,48(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 48);
	ctx.f30.f64 = f64(temp.f32);
	// fmadds f9,f5,f13,f29
	ctx.f9.f64 = f64(f32(std::fma(ctx.f5.f64, ctx.f13.f64, ctx.f29.f64)));
	// fmadds f5,f4,f12,f29
	ctx.f5.f64 = f64(f32(std::fma(ctx.f4.f64, ctx.f12.f64, ctx.f29.f64)));
	// lfs f29,176(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 176);
	ctx.f29.f64 = f64(temp.f32);
	// fadds f4,f6,f9
	ctx.f4.f64 = f64(f32(ctx.f6.f64 + ctx.f9.f64));
	// stfs f4,168(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 168, temp.u32);
	// fsubs f9,f6,f9
	ctx.f9.f64 = f64(f32(ctx.f6.f64 - ctx.f9.f64));
	// stfs f9,104(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 104, temp.u32);
	// fadds f6,f2,f5
	ctx.f6.f64 = f64(f32(ctx.f2.f64 + ctx.f5.f64));
	// stfs f6,40(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 40, temp.u32);
	// fsubs f5,f2,f5
	ctx.f5.f64 = f64(f32(ctx.f2.f64 - ctx.f5.f64));
	// stfs f5,232(r3)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r3.u32 + 232, temp.u32);
	// fadds f6,f31,f3
	ctx.f6.f64 = f64(f32(ctx.f31.f64 + ctx.f3.f64));
	// lfs f9,108(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 108);
	ctx.f9.f64 = f64(temp.f32);
	// fadds f2,f1,f10
	ctx.f2.f64 = f64(f32(ctx.f1.f64 + ctx.f10.f64));
	// lfs f5,16(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 16);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f4,208(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 208);
	ctx.f4.f64 = f64(temp.f32);
	// lfs f1,80(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 80);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f3,144(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 144);
	ctx.f3.f64 = f64(temp.f32);
	// lfs f31,240(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 240);
	ctx.f31.f64 = f64(temp.f32);
	// fadds f26,f9,f23
	ctx.f26.f64 = f64(f32(ctx.f9.f64 + ctx.f23.f64));
	// lfs f28,112(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 112);
	ctx.f28.f64 = f64(temp.f32);
	// fmuls f27,f27,f0
	ctx.f27.f64 = f64(f32(ctx.f27.f64 * ctx.f0.f64));
	// fsubs f22,f9,f23
	ctx.f22.f64 = f64(f32(ctx.f9.f64 - ctx.f23.f64));
	// fadds f25,f30,f4
	ctx.f25.f64 = f64(f32(ctx.f30.f64 + ctx.f4.f64));
	// fsubs f4,f30,f4
	ctx.f4.f64 = f64(f32(ctx.f30.f64 - ctx.f4.f64));
	// fadds f24,f1,f29
	ctx.f24.f64 = f64(f32(ctx.f1.f64 + ctx.f29.f64));
	// fsubs f1,f1,f29
	ctx.f1.f64 = f64(f32(ctx.f1.f64 - ctx.f29.f64));
	// fmr f20,f2
	ctx.f20.f64 = ctx.f2.f64;
	// fadds f23,f26,f8
	ctx.f23.f64 = f64(f32(ctx.f26.f64 + ctx.f8.f64));
	// fsubs f9,f8,f26
	ctx.f9.f64 = f64(f32(ctx.f8.f64 - ctx.f26.f64));
	// fadds f30,f27,f10
	ctx.f30.f64 = f64(f32(ctx.f27.f64 + ctx.f10.f64));
	// fsubs f27,f10,f27
	ctx.f27.f64 = f64(f32(ctx.f10.f64 - ctx.f27.f64));
	// fadds f8,f5,f31
	ctx.f8.f64 = f64(f32(ctx.f5.f64 + ctx.f31.f64));
	// fsubs f10,f5,f31
	ctx.f10.f64 = f64(f32(ctx.f5.f64 - ctx.f31.f64));
	// fadds f7,f22,f7
	ctx.f7.f64 = f64(f32(ctx.f22.f64 + ctx.f7.f64));
	// lfs f22,152(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 152);
	ctx.f22.f64 = f64(temp.f32);
	// fadds f5,f28,f3
	ctx.f5.f64 = f64(f32(ctx.f28.f64 + ctx.f3.f64));
	// fsubs f26,f25,f24
	ctx.f26.f64 = f64(f32(ctx.f25.f64 - ctx.f24.f64));
	// fadds f31,f6,f23
	ctx.f31.f64 = f64(f32(ctx.f6.f64 + ctx.f23.f64));
	// stfs f31,12(r3)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r3.u32 + 12, temp.u32);
	// fsubs f6,f23,f6
	ctx.f6.f64 = f64(f32(ctx.f23.f64 - ctx.f6.f64));
	// stfs f6,140(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 140, temp.u32);
	// fadds f23,f21,f9
	ctx.f23.f64 = f64(f32(ctx.f21.f64 + ctx.f9.f64));
	// lfs f21,120(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 120);
	ctx.f21.f64 = f64(temp.f32);
	// fsubs f31,f28,f3
	ctx.f31.f64 = f64(f32(ctx.f28.f64 - ctx.f3.f64));
	// fadds f6,f24,f25
	ctx.f6.f64 = f64(f32(ctx.f24.f64 + ctx.f25.f64));
	// lfs f24,184(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 184);
	ctx.f24.f64 = f64(temp.f32);
	// fadds f25,f1,f4
	ctx.f25.f64 = f64(f32(ctx.f1.f64 + ctx.f4.f64));
	// fsubs f29,f7,f2
	ctx.f29.f64 = f64(f32(ctx.f7.f64 - ctx.f2.f64));
	// fmr f28,f7
	ctx.f28.f64 = ctx.f7.f64;
	// fadds f7,f5,f8
	ctx.f7.f64 = f64(f32(ctx.f5.f64 + ctx.f8.f64));
	// fadds f2,f4,f10
	ctx.f2.f64 = f64(f32(ctx.f4.f64 + ctx.f10.f64));
	// fmuls f3,f23,f0
	ctx.f3.f64 = f64(f32(ctx.f23.f64 * ctx.f0.f64));
	// lfs f23,88(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 88);
	ctx.f23.f64 = f64(temp.f32);
	// fmuls f4,f29,f11
	ctx.f4.f64 = f64(f32(ctx.f29.f64 * ctx.f11.f64));
	// fadds f29,f3,f9
	ctx.f29.f64 = f64(f32(ctx.f3.f64 + ctx.f9.f64));
	// stfs f29,76(r3)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r3.u32 + 76, temp.u32);
	// fsubs f3,f9,f3
	ctx.f3.f64 = f64(f32(ctx.f9.f64 - ctx.f3.f64));
	// stfs f3,204(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 204, temp.u32);
	// fsubs f9,f8,f5
	ctx.f9.f64 = f64(f32(ctx.f8.f64 - ctx.f5.f64));
	// lfs f29,116(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 116);
	ctx.f29.f64 = f64(temp.f32);
	// fadds f5,f6,f7
	ctx.f5.f64 = f64(f32(ctx.f6.f64 + ctx.f7.f64));
	// stfs f5,16(r3)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r3.u32 + 16, temp.u32);
	// fsubs f3,f7,f6
	ctx.f3.f64 = f64(f32(ctx.f7.f64 - ctx.f6.f64));
	// stfs f3,144(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 144, temp.u32);
	// fadds f7,f31,f1
	ctx.f7.f64 = f64(f32(ctx.f31.f64 + ctx.f1.f64));
	// lfs f31,84(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 84);
	ctx.f31.f64 = f64(temp.f32);
	// fmadds f6,f28,f13,f4
	ctx.f6.f64 = f64(f32(std::fma(ctx.f28.f64, ctx.f13.f64, ctx.f4.f64)));
	// lfs f28,248(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 248);
	ctx.f28.f64 = f64(temp.f32);
	// fmadds f5,f20,f12,f4
	ctx.f5.f64 = f64(f32(std::fma(ctx.f20.f64, ctx.f12.f64, ctx.f4.f64)));
	// fmuls f8,f25,f0
	ctx.f8.f64 = f64(f32(ctx.f25.f64 * ctx.f0.f64));
	// lfs f25,56(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 56);
	ctx.f25.f64 = f64(temp.f32);
	// fadds f1,f26,f9
	ctx.f1.f64 = f64(f32(ctx.f26.f64 + ctx.f9.f64));
	// lfs f26,216(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 216);
	ctx.f26.f64 = f64(temp.f32);
	// fsubs f3,f7,f2
	ctx.f3.f64 = f64(f32(ctx.f7.f64 - ctx.f2.f64));
	// fmuls f4,f1,f0
	ctx.f4.f64 = f64(f32(ctx.f1.f64 * ctx.f0.f64));
	// fadds f1,f27,f6
	ctx.f1.f64 = f64(f32(ctx.f27.f64 + ctx.f6.f64));
	// stfs f1,172(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 172, temp.u32);
	// fsubs f6,f27,f6
	ctx.f6.f64 = f64(f32(ctx.f27.f64 - ctx.f6.f64));
	// stfs f6,108(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 108, temp.u32);
	// fsubs f6,f30,f5
	ctx.f6.f64 = f64(f32(ctx.f30.f64 - ctx.f5.f64));
	// stfs f6,236(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 236, temp.u32);
	// fmuls f6,f3,f11
	ctx.f6.f64 = f64(f32(ctx.f3.f64 * ctx.f11.f64));
	// lfs f27,24(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 24);
	ctx.f27.f64 = f64(temp.f32);
	// fadds f1,f30,f5
	ctx.f1.f64 = f64(f32(ctx.f30.f64 + ctx.f5.f64));
	// stfs f1,44(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 44, temp.u32);
	// lfs f3,212(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 212);
	ctx.f3.f64 = f64(temp.f32);
	// lfs f1,180(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 180);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f30,148(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 148);
	ctx.f30.f64 = f64(temp.f32);
	// fadds f5,f4,f9
	ctx.f5.f64 = f64(f32(ctx.f4.f64 + ctx.f9.f64));
	// stfs f5,80(r3)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r3.u32 + 80, temp.u32);
	// fsubs f4,f9,f4
	ctx.f4.f64 = f64(f32(ctx.f9.f64 - ctx.f4.f64));
	// stfs f4,208(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 208, temp.u32);
	// fadds f5,f8,f10
	ctx.f5.f64 = f64(f32(ctx.f8.f64 + ctx.f10.f64));
	// lfs f4,20(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 20);
	ctx.f4.f64 = f64(temp.f32);
	// fsubs f8,f10,f8
	ctx.f8.f64 = f64(f32(ctx.f10.f64 - ctx.f8.f64));
	// fmadds f9,f7,f13,f6
	ctx.f9.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f13.f64, ctx.f6.f64)));
	// fmadds f7,f2,f12,f6
	ctx.f7.f64 = f64(f32(std::fma(ctx.f2.f64, ctx.f12.f64, ctx.f6.f64)));
	// lfs f6,244(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 244);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f2,52(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 52);
	ctx.f2.f64 = f64(temp.f32);
	// fadds f10,f5,f7
	ctx.f10.f64 = f64(f32(ctx.f5.f64 + ctx.f7.f64));
	// stfs f10,48(r3)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r3.u32 + 48, temp.u32);
	// fsubs f10,f4,f6
	ctx.f10.f64 = f64(f32(ctx.f4.f64 - ctx.f6.f64));
	// fadds f20,f4,f6
	ctx.f20.f64 = f64(f32(ctx.f4.f64 + ctx.f6.f64));
	// fadds f6,f2,f3
	ctx.f6.f64 = f64(f32(ctx.f2.f64 + ctx.f3.f64));
	// fsubs f4,f2,f3
	ctx.f4.f64 = f64(f32(ctx.f2.f64 - ctx.f3.f64));
	// fadds f3,f31,f1
	ctx.f3.f64 = f64(f32(ctx.f31.f64 + ctx.f1.f64));
	// fsubs f2,f31,f1
	ctx.f2.f64 = f64(f32(ctx.f31.f64 - ctx.f1.f64));
	// fadds f1,f29,f30
	ctx.f1.f64 = f64(f32(ctx.f29.f64 + ctx.f30.f64));
	// fadds f31,f8,f9
	ctx.f31.f64 = f64(f32(ctx.f8.f64 + ctx.f9.f64));
	// stfs f31,176(r3)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r3.u32 + 176, temp.u32);
	// fsubs f9,f8,f9
	ctx.f9.f64 = f64(f32(ctx.f8.f64 - ctx.f9.f64));
	// stfs f9,112(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 112, temp.u32);
	// fsubs f8,f5,f7
	ctx.f8.f64 = f64(f32(ctx.f5.f64 - ctx.f7.f64));
	// stfs f8,240(r3)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r3.u32 + 240, temp.u32);
	// fsubs f29,f29,f30
	ctx.f29.f64 = f64(f32(ctx.f29.f64 - ctx.f30.f64));
	// fsubs f31,f25,f26
	ctx.f31.f64 = f64(f32(ctx.f25.f64 - ctx.f26.f64));
	// fadds f8,f4,f10
	ctx.f8.f64 = f64(f32(ctx.f4.f64 + ctx.f10.f64));
	// fadds f7,f3,f6
	ctx.f7.f64 = f64(f32(ctx.f3.f64 + ctx.f6.f64));
	// fadds f30,f2,f4
	ctx.f30.f64 = f64(f32(ctx.f2.f64 + ctx.f4.f64));
	// fadds f5,f1,f20
	ctx.f5.f64 = f64(f32(ctx.f1.f64 + ctx.f20.f64));
	// fsubs f9,f20,f1
	ctx.f9.f64 = f64(f32(ctx.f20.f64 - ctx.f1.f64));
	// fsubs f20,f6,f3
	ctx.f20.f64 = f64(f32(ctx.f6.f64 - ctx.f3.f64));
	// fadds f3,f25,f26
	ctx.f3.f64 = f64(f32(ctx.f25.f64 + ctx.f26.f64));
	// fadds f6,f27,f28
	ctx.f6.f64 = f64(f32(ctx.f27.f64 + ctx.f28.f64));
	// fadds f4,f21,f22
	ctx.f4.f64 = f64(f32(ctx.f21.f64 + ctx.f22.f64));
	// fadds f1,f23,f24
	ctx.f1.f64 = f64(f32(ctx.f23.f64 + ctx.f24.f64));
	// fmuls f30,f30,f0
	ctx.f30.f64 = f64(f32(ctx.f30.f64 * ctx.f0.f64));
	// fadds f26,f7,f5
	ctx.f26.f64 = f64(f32(ctx.f7.f64 + ctx.f5.f64));
	// stfs f26,20(r3)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r3.u32 + 20, temp.u32);
	// fsubs f7,f5,f7
	ctx.f7.f64 = f64(f32(ctx.f5.f64 - ctx.f7.f64));
	// stfs f7,148(r3)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r3.u32 + 148, temp.u32);
	// fadds f7,f29,f2
	ctx.f7.f64 = f64(f32(ctx.f29.f64 + ctx.f2.f64));
	// fadds f25,f20,f9
	ctx.f25.f64 = f64(f32(ctx.f20.f64 + ctx.f9.f64));
	// fsubs f5,f23,f24
	ctx.f5.f64 = f64(f32(ctx.f23.f64 - ctx.f24.f64));
	// fsubs f26,f21,f22
	ctx.f26.f64 = f64(f32(ctx.f21.f64 - ctx.f22.f64));
	// fadds f2,f1,f3
	ctx.f2.f64 = f64(f32(ctx.f1.f64 + ctx.f3.f64));
	// fadds f29,f30,f10
	ctx.f29.f64 = f64(f32(ctx.f30.f64 + ctx.f10.f64));
	// fsubs f30,f10,f30
	ctx.f30.f64 = f64(f32(ctx.f10.f64 - ctx.f30.f64));
	// fsubs f10,f27,f28
	ctx.f10.f64 = f64(f32(ctx.f27.f64 - ctx.f28.f64));
	// fsubs f27,f7,f8
	ctx.f27.f64 = f64(f32(ctx.f7.f64 - ctx.f8.f64));
	// fmuls f28,f25,f0
	ctx.f28.f64 = f64(f32(ctx.f25.f64 * ctx.f0.f64));
	// fmr f25,f7
	ctx.f25.f64 = ctx.f7.f64;
	// fadds f7,f4,f6
	ctx.f7.f64 = f64(f32(ctx.f4.f64 + ctx.f6.f64));
	// fmuls f27,f27,f11
	ctx.f27.f64 = f64(f32(ctx.f27.f64 * ctx.f11.f64));
	// fadds f24,f28,f9
	ctx.f24.f64 = f64(f32(ctx.f28.f64 + ctx.f9.f64));
	// stfs f24,84(r3)
	temp.f32 = f32(ctx.f24.f64);
	REX_STORE_U32(ctx.r3.u32 + 84, temp.u32);
	// fsubs f9,f9,f28
	ctx.f9.f64 = f64(f32(ctx.f9.f64 - ctx.f28.f64));
	// stfs f9,212(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 212, temp.u32);
	// fsubs f9,f6,f4
	ctx.f9.f64 = f64(f32(ctx.f6.f64 - ctx.f4.f64));
	// fadds f28,f2,f7
	ctx.f28.f64 = f64(f32(ctx.f2.f64 + ctx.f7.f64));
	// stfs f28,24(r3)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r3.u32 + 24, temp.u32);
	// fmadds f6,f25,f13,f27
	ctx.f6.f64 = f64(f32(std::fma(ctx.f25.f64, ctx.f13.f64, ctx.f27.f64)));
	// fmadds f8,f8,f12,f27
	ctx.f8.f64 = f64(f32(std::fma(ctx.f8.f64, ctx.f12.f64, ctx.f27.f64)));
	// fsubs f27,f7,f2
	ctx.f27.f64 = f64(f32(ctx.f7.f64 - ctx.f2.f64));
	// lfs f7,92(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 92);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f27,152(r3)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r3.u32 + 152, temp.u32);
	// lfs f2,156(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 156);
	ctx.f2.f64 = f64(temp.f32);
	// fadds f4,f30,f6
	ctx.f4.f64 = f64(f32(ctx.f30.f64 + ctx.f6.f64));
	// stfs f4,180(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 180, temp.u32);
	// fadds f4,f29,f8
	ctx.f4.f64 = f64(f32(ctx.f29.f64 + ctx.f8.f64));
	// stfs f4,52(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 52, temp.u32);
	// fsubs f8,f29,f8
	ctx.f8.f64 = f64(f32(ctx.f29.f64 - ctx.f8.f64));
	// lfs f4,188(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 188);
	ctx.f4.f64 = f64(temp.f32);
	// fadds f29,f5,f31
	ctx.f29.f64 = f64(f32(ctx.f5.f64 + ctx.f31.f64));
	// stfs f8,244(r3)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r3.u32 + 244, temp.u32);
	// fadds f5,f26,f5
	ctx.f5.f64 = f64(f32(ctx.f26.f64 + ctx.f5.f64));
	// lfs f8,28(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 28);
	ctx.f8.f64 = f64(temp.f32);
	// fsubs f26,f3,f1
	ctx.f26.f64 = f64(f32(ctx.f3.f64 - ctx.f1.f64));
	// lfs f3,252(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 252);
	ctx.f3.f64 = f64(temp.f32);
	// fadds f31,f31,f10
	ctx.f31.f64 = f64(f32(ctx.f31.f64 + ctx.f10.f64));
	// lfs f1,60(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 60);
	ctx.f1.f64 = f64(temp.f32);
	// fsubs f6,f30,f6
	ctx.f6.f64 = f64(f32(ctx.f30.f64 - ctx.f6.f64));
	// stfs f6,116(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 116, temp.u32);
	// lfs f6,220(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 220);
	ctx.f6.f64 = f64(temp.f32);
	// fadds f27,f7,f4
	ctx.f27.f64 = f64(f32(ctx.f7.f64 + ctx.f4.f64));
	// lfs f30,124(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 124);
	ctx.f30.f64 = f64(temp.f32);
	// fmuls f29,f29,f0
	ctx.f29.f64 = f64(f32(ctx.f29.f64 * ctx.f0.f64));
	// fadds f28,f26,f9
	ctx.f28.f64 = f64(f32(ctx.f26.f64 + ctx.f9.f64));
	// fsubs f23,f5,f31
	ctx.f23.f64 = f64(f32(ctx.f5.f64 - ctx.f31.f64));
	// fmuls f28,f28,f0
	ctx.f28.f64 = f64(f32(ctx.f28.f64 * ctx.f0.f64));
	// fadds f24,f1,f6
	ctx.f24.f64 = f64(f32(ctx.f1.f64 + ctx.f6.f64));
	// fsubs f6,f1,f6
	ctx.f6.f64 = f64(f32(ctx.f1.f64 - ctx.f6.f64));
	// fmr f22,f5
	ctx.f22.f64 = ctx.f5.f64;
	// fadds f5,f29,f10
	ctx.f5.f64 = f64(f32(ctx.f29.f64 + ctx.f10.f64));
	// fsubs f1,f10,f29
	ctx.f1.f64 = f64(f32(ctx.f10.f64 - ctx.f29.f64));
	// fsubs f10,f8,f3
	ctx.f10.f64 = f64(f32(ctx.f8.f64 - ctx.f3.f64));
	// fadds f25,f8,f3
	ctx.f25.f64 = f64(f32(ctx.f8.f64 + ctx.f3.f64));
	// fsubs f8,f7,f4
	ctx.f8.f64 = f64(f32(ctx.f7.f64 - ctx.f4.f64));
	// fadds f26,f30,f2
	ctx.f26.f64 = f64(f32(ctx.f30.f64 + ctx.f2.f64));
	// fmuls f7,f23,f11
	ctx.f7.f64 = f64(f32(ctx.f23.f64 * ctx.f11.f64));
	// fsubs f30,f30,f2
	ctx.f30.f64 = f64(f32(ctx.f30.f64 - ctx.f2.f64));
	// fadds f4,f28,f9
	ctx.f4.f64 = f64(f32(ctx.f28.f64 + ctx.f9.f64));
	// stfs f4,88(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 88, temp.u32);
	// fsubs f3,f9,f28
	ctx.f3.f64 = f64(f32(ctx.f9.f64 - ctx.f28.f64));
	// stfs f3,216(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 216, temp.u32);
	// fadds f3,f27,f24
	ctx.f3.f64 = f64(f32(ctx.f27.f64 + ctx.f24.f64));
	// fsubs f29,f24,f27
	ctx.f29.f64 = f64(f32(ctx.f24.f64 - ctx.f27.f64));
	// fadds f2,f6,f10
	ctx.f2.f64 = f64(f32(ctx.f6.f64 + ctx.f10.f64));
	// fadds f28,f8,f6
	ctx.f28.f64 = f64(f32(ctx.f8.f64 + ctx.f6.f64));
	// fadds f4,f26,f25
	ctx.f4.f64 = f64(f32(ctx.f26.f64 + ctx.f25.f64));
	// fmadds f6,f22,f13,f7
	ctx.f6.f64 = f64(f32(std::fma(ctx.f22.f64, ctx.f13.f64, ctx.f7.f64)));
	// fsubs f9,f25,f26
	ctx.f9.f64 = f64(f32(ctx.f25.f64 - ctx.f26.f64));
	// fadds f8,f30,f8
	ctx.f8.f64 = f64(f32(ctx.f30.f64 + ctx.f8.f64));
	// fmadds f7,f31,f12,f7
	ctx.f7.f64 = f64(f32(std::fma(ctx.f31.f64, ctx.f12.f64, ctx.f7.f64)));
	// fmuls f31,f28,f0
	ctx.f31.f64 = f64(f32(ctx.f28.f64 * ctx.f0.f64));
	// fadds f28,f3,f4
	ctx.f28.f64 = f64(f32(ctx.f3.f64 + ctx.f4.f64));
	// stfs f28,28(r3)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r3.u32 + 28, temp.u32);
	// fsubs f4,f4,f3
	ctx.f4.f64 = f64(f32(ctx.f4.f64 - ctx.f3.f64));
	// stfs f4,156(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 156, temp.u32);
	// fadds f4,f1,f6
	ctx.f4.f64 = f64(f32(ctx.f1.f64 + ctx.f6.f64));
	// stfs f4,184(r3)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r3.u32 + 184, temp.u32);
	// fadds f3,f29,f9
	ctx.f3.f64 = f64(f32(ctx.f29.f64 + ctx.f9.f64));
	// fsubs f4,f8,f2
	ctx.f4.f64 = f64(f32(ctx.f8.f64 - ctx.f2.f64));
	// fsubs f1,f1,f6
	ctx.f1.f64 = f64(f32(ctx.f1.f64 - ctx.f6.f64));
	// stfs f1,120(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 120, temp.u32);
	// fadds f6,f5,f7
	ctx.f6.f64 = f64(f32(ctx.f5.f64 + ctx.f7.f64));
	// stfs f6,56(r3)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r3.u32 + 56, temp.u32);
	// fsubs f5,f5,f7
	ctx.f5.f64 = f64(f32(ctx.f5.f64 - ctx.f7.f64));
	// stfs f5,248(r3)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r3.u32 + 248, temp.u32);
	// fsubs f7,f10,f31
	ctx.f7.f64 = f64(f32(ctx.f10.f64 - ctx.f31.f64));
	// fadds f10,f31,f10
	ctx.f10.f64 = f64(f32(ctx.f31.f64 + ctx.f10.f64));
	// fmuls f0,f3,f0
	ctx.f0.f64 = f64(f32(ctx.f3.f64 * ctx.f0.f64));
	// fmuls f11,f4,f11
	ctx.f11.f64 = f64(f32(ctx.f4.f64 * ctx.f11.f64));
	// fadds f3,f0,f9
	ctx.f3.f64 = f64(f32(ctx.f0.f64 + ctx.f9.f64));
	// stfs f3,92(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 92, temp.u32);
	// fsubs f1,f9,f0
	ctx.f1.f64 = f64(f32(ctx.f9.f64 - ctx.f0.f64));
	// stfs f1,220(r3)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r3.u32 + 220, temp.u32);
	// fmadds f0,f8,f13,f11
	ctx.f0.f64 = f64(f32(std::fma(ctx.f8.f64, ctx.f13.f64, ctx.f11.f64)));
	// fmadds f13,f2,f12,f11
	ctx.f13.f64 = f64(f32(std::fma(ctx.f2.f64, ctx.f12.f64, ctx.f11.f64)));
	// fadds f12,f7,f0
	ctx.f12.f64 = f64(f32(ctx.f7.f64 + ctx.f0.f64));
	// stfs f12,188(r3)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r3.u32 + 188, temp.u32);
	// fsubs f11,f7,f0
	ctx.f11.f64 = f64(f32(ctx.f7.f64 - ctx.f0.f64));
	// stfs f11,124(r3)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r3.u32 + 124, temp.u32);
	// fadds f9,f10,f13
	ctx.f9.f64 = f64(f32(ctx.f10.f64 + ctx.f13.f64));
	// stfs f9,60(r3)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r3.u32 + 60, temp.u32);
	// fsubs f8,f10,f13
	ctx.f8.f64 = f64(f32(ctx.f10.f64 - ctx.f13.f64));
	// stfs f8,252(r3)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r3.u32 + 252, temp.u32);
	// addi r12,r1,-8
	ctx.r12.s64 = ctx.r1.s64 + -8;
	// bl 0x82a03aa0
	ctx.lr = 0x82878AD8;
	__restfpr_19(ctx, base);
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82926838) {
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
	// lwz r11,96(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 96);
	// lwz r9,100(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 100);
	// mullw r11,r11,r4
	ctx.r11.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r4.s32);
	// lwz r10,32(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 32);
	// mullw r9,r9,r5
	ctx.r9.s64 = static_cast<i64>(ctx.r9.s32) * static_cast<i64>(ctx.r5.s32);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,104(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 104);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bge cr6,0x8292692c
	if (!cr6.lt) goto loc_8292692C;
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// lfs f13,12532(r8)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 12532);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,-11960(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -11960);
	ctx.f0.f64 = f64(temp.f32);
loc_82926884:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lis r12,-64
	ctx.r12.s64 = -4194304;
	// rlwinm r9,r9,12,22,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 12) & 0x3FF;
	// ori r12,r12,0
	ctx.r12.u64 = ctx.r12.u64 | 0;
	// clrldi r9,r9,32
	ctx.r9.u64 = ctx.r9.u64 & 0xFFFFFFFF;
	// rldicr r12,r12,10,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 10) & 0xFFFFFFFFFFFFFFFF;
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lfd f12,80(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f12,f12
	ctx.fpscr.DisableFlushMode();
	ctx.f12.f64 = f64(ctx.f12.s64);
	// frsp f12,f12
	ctx.f12.f64 = f64(f32(ctx.f12.f64));
	// fmuls f12,f12,f0
	ctx.f12.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// stfs f12,0(r6)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r6.u32 + 0, temp.u32);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r9,r9,22,22,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 22) & 0x3FF;
	// clrldi r9,r9,32
	ctx.r9.u64 = ctx.r9.u64 & 0xFFFFFFFF;
	// std r9,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r9.u64);
	// lfd f12,88(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f12,f12
	ctx.f12.f64 = f64(ctx.f12.s64);
	// frsp f12,f12
	ctx.f12.f64 = f64(f32(ctx.f12.f64));
	// fmuls f12,f12,f0
	ctx.f12.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// stfs f12,4(r6)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r6.u32 + 4, temp.u32);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// and r9,r9,r12
	ctx.r9.u64 = ctx.r9.u64 & ctx.r12.u64;
	// std r9,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r9.u64);
	// lfd f12,96(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f12,f12
	ctx.f12.f64 = f64(ctx.f12.s64);
	// frsp f12,f12
	ctx.f12.f64 = f64(f32(ctx.f12.f64));
	// fmuls f12,f12,f0
	ctx.f12.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// stfs f12,8(r6)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r6.u32 + 8, temp.u32);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// rlwinm r9,r9,2,30,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0x3;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// clrldi r9,r9,32
	ctx.r9.u64 = ctx.r9.u64 & 0xFFFFFFFF;
	// std r9,104(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 104, ctx.r9.u64);
	// lfd f12,104(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 104);
	// fcfid f12,f12
	ctx.f12.f64 = f64(ctx.f12.s64);
	// frsp f12,f12
	ctx.f12.f64 = f64(f32(ctx.f12.f64));
	// fmuls f12,f12,f13
	ctx.f12.f64 = f64(f32(ctx.f12.f64 * ctx.f13.f64));
	// stfs f12,12(r6)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r6.u32 + 12, temp.u32);
	// addi r6,r6,16
	ctx.r6.s64 = ctx.r6.s64 + 16;
	// blt cr6,0x82926884
	if (cr6.lt) goto loc_82926884;
loc_8292692C:
	// lwz r11,24(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 24);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x82926948
	if (cr6.eq) goto loc_82926948;
	// lwz r11,104(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 104);
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// subf r4,r11,r6
	ctx.r4.u64 = ctx.r6.u64 - ctx.r11.u64;
	// bl 0x827a7fb8
	ctx.lr = 0x82926948;
	sub_827A7FB8(ctx, base);
loc_82926948:
	// lwz r11,16(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x82926964
	if (cr6.eq) goto loc_82926964;
	// lwz r11,104(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 104);
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// subf r4,r11,r6
	ctx.r4.u64 = ctx.r6.u64 - ctx.r11.u64;
	// bl 0x8291fd10
	ctx.lr = 0x82926964;
	sub_8291FD10(ctx, base);
loc_82926964:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8292D170) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x8292D178;
	__savegprlr_23(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// li r4,82
	ctx.r4.s64 = 82;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r28,r6
	ctx.r28.u64 = ctx.r6.u64;
	// mr r25,r7
	ctx.r25.u64 = ctx.r7.u64;
	// mr r27,r8
	ctx.r27.u64 = ctx.r8.u64;
	// mr r26,r9
	ctx.r26.u64 = ctx.r9.u64;
	// bl 0x82898138
	ctx.lr = 0x8292D1A4;
	sub_82898138(ctx, base);
	// mr r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// li r4,83
	ctx.r4.s64 = 83;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82898138
	ctx.lr = 0x8292D1B8;
	sub_82898138(ctx, base);
	// mr r23,r3
	ctx.r23.u64 = ctx.r3.u64;
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// li r4,84
	ctx.r4.s64 = 84;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82898138
	ctx.lr = 0x8292D1CC;
	sub_82898138(ctx, base);
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// stw r24,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r24.u32);
	// cmplwi cr6,r27,0
	cr6.Compare<u32>(ctx.r27.u32, 0, xer);
	// stw r23,0(r28)
	REX_STORE_U32(ctx.r28.u32 + 0, ctx.r23.u32);
	// stw r10,0(r25)
	REX_STORE_U32(ctx.r25.u32 + 0, ctx.r10.u32);
	// beq cr6,0x8292d21c
	if (cr6.eq) goto loc_8292D21C;
	// cmplwi cr6,r26,0
	cr6.Compare<u32>(ctx.r26.u32, 0, xer);
	// beq cr6,0x8292d21c
	if (cr6.eq) goto loc_8292D21C;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// lwz r9,0(r28)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// lwz r8,0(r29)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// mr r7,r31
	ctx.r7.u64 = ctx.r31.u64;
	// addi r4,r11,-11412
	ctx.r4.s64 = ctx.r11.s64 + -11412;
	// lis r11,-32072
	ctx.r11.s64 = -2101870592;
	// li r6,12
	ctx.r6.s64 = 12;
	// addi r11,r11,24440
	ctx.r11.s64 = ctx.r11.s64 + 24440;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// lwz r5,48(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// mtctr r27
	ctr.u64 = ctx.r27.u64;
	// bctrl 
	ctx.lr = 0x8292D21C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_8292D21C:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8292FE00) {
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
	// addi r31,r3,184
	ctx.r31.s64 = ctx.r3.s64 + 184;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8294bc68
	ctx.lr = 0x8292FE24;
	sub_8294BC68(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8294bce8
	ctx.lr = 0x8292FE30;
	sub_8294BCE8(ctx, base);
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

DEFINE_REX_FUNC(sub_82935618) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dd0
	ctx.lr = 0x82935620;
	__savegprlr_18(ctx, base);
	// stwu r1,-208(r1)
	ea = -208 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x829304d8
	ctx.lr = 0x8293562C;
	sub_829304D8(ctx, base);
	// li r25,1
	ctx.r25.s64 = 1;
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	// stb r25,2073(r31)
	REX_STORE_U8(ctx.r31.u32 + 2073, ctx.r25.u8);
	// lwz r10,484(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 484);
	// addi r5,r10,-1
	ctx.r5.s64 = ctx.r10.s64 + -1;
	// stw r5,484(r11)
	REX_STORE_U32(ctx.r11.u32 + 484, ctx.r5.u32);
	// lwz r3,172(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 172);
	// bl 0x8293f908
	ctx.lr = 0x82935654;
	sub_8293F908(ctx, base);
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r19,r3
	ctx.r19.u64 = ctx.r3.u64;
	// lwz r10,484(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 484);
	// addi r5,r10,-1
	ctx.r5.s64 = ctx.r10.s64 + -1;
	// stw r5,484(r11)
	REX_STORE_U32(ctx.r11.u32 + 484, ctx.r5.u32);
	// lwz r3,172(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 172);
	// bl 0x8293f908
	ctx.lr = 0x82935674;
	sub_8293F908(ctx, base);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// lwz r3,168(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 168);
	// bl 0x829557a8
	ctx.lr = 0x82935680;
	sub_829557A8(ctx, base);
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// cmpwi cr6,r3,1
	cr6.Compare<i32>(ctx.r3.s32, 1, xer);
	// addi r22,r11,20808
	ctx.r22.s64 = ctx.r11.s64 + 20808;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// addi r21,r11,-7560
	ctx.r21.s64 = ctx.r11.s64 + -7560;
	// beq cr6,0x829356b4
	if (cr6.eq) goto loc_829356B4;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,2204
	ctx.r7.s64 = 2204;
	// addi r5,r11,-7092
	ctx.r5.s64 = ctx.r11.s64 + -7092;
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x829356B4;
	sub_82892670(ctx, base);
loc_829356B4:
	// lwz r18,168(r31)
	ctx.r18.u64 = REX_LOAD_U32(ctx.r31.u32 + 168);
	// li r9,0
	ctx.r9.s64 = 0;
	// lwz r20,84(r1)
	ctx.r20.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// li r11,0
	ctx.r11.s64 = 0;
	// mr r8,r25
	ctx.r8.u64 = ctx.r25.u64;
	// lwz r10,60(r18)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r18.u32 + 60);
	// lwz r6,4(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
loc_829356D0:
	// cmplw cr6,r8,r6
	cr6.Compare<u32>(ctx.r8.u32, ctx.r6.u32, xer);
	// ble cr6,0x829356e0
	if (!cr6.gt) goto loc_829356E0;
	// li r7,0
	ctx.r7.s64 = 0;
	// b 0x829356ec
	goto loc_829356EC;
loc_829356E0:
	// lwz r9,8(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// mr r7,r25
	ctx.r7.u64 = ctx.r25.u64;
	// lwzx r9,r9,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
loc_829356EC:
	// clrlwi. r7,r7,24
	ctx.r7.u64 = ctx.r7.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r7.s32, 0, xer);
	// beq 0x82935704
	if (cr0.eq) goto loc_82935704;
	// mr r20,r9
	ctx.r20.u64 = ctx.r9.u64;
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// b 0x829356d0
	goto loc_829356D0;
loc_82935704:
	// li r3,64
	ctx.r3.s64 = 64;
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// bl 0x829521e8
	ctx.lr = 0x82935710;
	sub_829521E8(ctx, base);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x82952668
	ctx.lr = 0x82935720;
	sub_82952668(ctx, base);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935740;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935760;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935780;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829357A0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r5,r24
	ctx.r5.u64 = ctx.r24.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952668
	ctx.lr = 0x829357B0;
	sub_82952668(ctx, base);
	// li r29,0
	ctx.r29.s64 = 0;
loc_829357B4:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,2
	ctx.r6.s64 = 2;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,88(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 88);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829357D4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// cmpwi cr6,r29,4
	cr6.Compare<i32>(ctx.r29.s32, 4, xer);
	// blt cr6,0x829357b4
	if (cr6.lt) goto loc_829357B4;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// stb r25,164(r30)
	REX_STORE_U8(ctx.r30.u32 + 164, ctx.r25.u8);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82930650
	ctx.lr = 0x829357F0;
	sub_82930650(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82955218
	ctx.lr = 0x829357FC;
	sub_82955218(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952290
	ctx.lr = 0x82935804;
	sub_82952290(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82935828
	if (!cr0.eq) goto loc_82935828;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,2225
	ctx.r7.s64 = 2225;
	// addi r5,r11,-6608
	ctx.r5.s64 = ctx.r11.s64 + -6608;
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82935828;
	sub_82892670(ctx, base);
loc_82935828:
	// li r3,36
	ctx.r3.s64 = 36;
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// bl 0x829521e8
	ctx.lr = 0x82935834;
	sub_829521E8(ctx, base);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x82952668
	ctx.lr = 0x82935844;
	sub_82952668(ctx, base);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935864;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935884;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829358A4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829358C4;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952668
	ctx.lr = 0x829358D4;
	sub_82952668(ctx, base);
	// mr r5,r24
	ctx.r5.u64 = ctx.r24.u64;
	// li r4,2
	ctx.r4.s64 = 2;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952668
	ctx.lr = 0x829358E4;
	sub_82952668(ctx, base);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952668
	ctx.lr = 0x829358F4;
	sub_82952668(ctx, base);
	// li r29,0
	ctx.r29.s64 = 0;
loc_829358F8:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,88(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 88);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935918;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// li r4,2
	ctx.r4.s64 = 2;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,88(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 88);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935938;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,88(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 88);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935958;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// cmpwi cr6,r29,4
	cr6.Compare<i32>(ctx.r29.s32, 4, xer);
	// blt cr6,0x829358f8
	if (cr6.lt) goto loc_829358F8;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82930650
	ctx.lr = 0x82935970;
	sub_82930650(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82955218
	ctx.lr = 0x8293597C;
	sub_82955218(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952290
	ctx.lr = 0x82935984;
	sub_82952290(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x829359a8
	if (!cr0.eq) goto loc_829359A8;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,2244
	ctx.r7.s64 = 2244;
	// addi r5,r11,-6628
	ctx.r5.s64 = ctx.r11.s64 + -6628;
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x829359A8;
	sub_82892670(ctx, base);
loc_829359A8:
	// li r3,135
	ctx.r3.s64 = 135;
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// bl 0x829521e8
	ctx.lr = 0x829359B4;
	sub_829521E8(ctx, base);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x82952668
	ctx.lr = 0x829359C4;
	sub_82952668(ctx, base);
	// li r23,2
	ctx.r23.s64 = 2;
	// li r4,164
	ctx.r4.s64 = 164;
	// stw r23,168(r30)
	REX_STORE_U32(ctx.r30.u32 + 168, ctx.r23.u32);
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// lwz r29,428(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 428);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8290c040
	ctx.lr = 0x829359E0;
	sub_8290C040(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addic. r3,r11,4
	xer.ca = ctx.r11.u32 > 4294967291;
	ctx.r3.s64 = ctx.r11.s64 + 4;
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// stw r29,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r29.u32);
	// beq 0x82935a0c
	if (cr0.eq) goto loc_82935A0C;
	// mr r7,r31
	ctx.r7.u64 = ctx.r31.u64;
	// lwz r6,12(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x82956288
	ctx.lr = 0x82935A04;
	sub_82956288(ctx, base);
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// b 0x82935a10
	goto loc_82935A10;
loc_82935A0C:
	// li r26,0
	ctx.r26.s64 = 0;
loc_82935A10:
	// li r29,0
	ctx.r29.s64 = 0;
loc_82935A14:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,88(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 88);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935A34;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// cmpwi cr6,r29,4
	cr6.Compare<i32>(ctx.r29.s32, 4, xer);
	// blt cr6,0x82935a14
	if (cr6.lt) goto loc_82935A14;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82930650
	ctx.lr = 0x82935A4C;
	sub_82930650(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952290
	ctx.lr = 0x82935A54;
	sub_82952290(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82935a78
	if (!cr0.eq) goto loc_82935A78;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,2255
	ctx.r7.s64 = 2255;
	// addi r5,r11,-6748
	ctx.r5.s64 = ctx.r11.s64 + -6748;
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82935A78;
	sub_82892670(ctx, base);
loc_82935A78:
	// li r3,49
	ctx.r3.s64 = 49;
	// lwz r28,144(r26)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r26.u32 + 144);
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// bl 0x829521e8
	ctx.lr = 0x82935A88;
	sub_829521E8(ctx, base);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x82952668
	ctx.lr = 0x82935A98;
	sub_82952668(ctx, base);
	// mr r5,r24
	ctx.r5.u64 = ctx.r24.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952668
	ctx.lr = 0x82935AA8;
	sub_82952668(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stb r25,159(r30)
	REX_STORE_U8(ctx.r30.u32 + 159, ctx.r25.u8);
	// bl 0x82930650
	ctx.lr = 0x82935AB8;
	sub_82930650(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82955218
	ctx.lr = 0x82935AC4;
	sub_82955218(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952290
	ctx.lr = 0x82935ACC;
	sub_82952290(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82935af0
	if (!cr0.eq) goto loc_82935AF0;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,2265
	ctx.r7.s64 = 2265;
	// addi r5,r11,-7184
	ctx.r5.s64 = ctx.r11.s64 + -7184;
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82935AF0;
	sub_82892670(ctx, base);
loc_82935AF0:
	// li r3,18
	ctx.r3.s64 = 18;
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// bl 0x829521e8
	ctx.lr = 0x82935AFC;
	sub_829521E8(ctx, base);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x82952668
	ctx.lr = 0x82935B0C;
	sub_82952668(ctx, base);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935B2C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935B4C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935B6C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935B8C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952668
	ctx.lr = 0x82935B9C;
	sub_82952668(ctx, base);
	// lis r11,-32111
	ctx.r11.s64 = -2104426496;
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// stb r25,153(r30)
	REX_STORE_U8(ctx.r30.u32 + 153, ctx.r25.u8);
	// addi r6,r11,-13440
	ctx.r6.s64 = ctx.r11.s64 + -13440;
	// lwz r7,12(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r3,16(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// bl 0x8292d368
	ctx.lr = 0x82935BBC;
	sub_8292D368(ctx, base);
	// lis r11,-32111
	ctx.r11.s64 = -2104426496;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lwz r7,12(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// addi r6,r11,-13440
	ctx.r6.s64 = ctx.r11.s64 + -13440;
	// lwz r3,16(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8292d380
	ctx.lr = 0x82935BD8;
	sub_8292D380(ctx, base);
	// lfs f4,80(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f4.f64 = f64(temp.f32);
	// lfs f3,84(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	ctx.f3.f64 = f64(temp.f32);
	// li r5,2
	ctx.r5.s64 = 2;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// fmr f2,f4
	ctx.f2.f64 = ctx.f4.f64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// fmr f1,f3
	ctx.f1.f64 = ctx.f3.f64;
	// bl 0x82953270
	ctx.lr = 0x82935BF8;
	sub_82953270(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82930650
	ctx.lr = 0x82935C04;
	sub_82930650(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82955218
	ctx.lr = 0x82935C10;
	sub_82955218(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952290
	ctx.lr = 0x82935C18;
	sub_82952290(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82935c3c
	if (!cr0.eq) goto loc_82935C3C;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,2290
	ctx.r7.s64 = 2290;
	// addi r5,r11,-7108
	ctx.r5.s64 = ctx.r11.s64 + -7108;
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82935C3C;
	sub_82892670(ctx, base);
loc_82935C3C:
	// li r3,19
	ctx.r3.s64 = 19;
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// bl 0x829521e8
	ctx.lr = 0x82935C48;
	sub_829521E8(ctx, base);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x82952668
	ctx.lr = 0x82935C58;
	sub_82952668(ctx, base);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935C78;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935C98;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935CB8;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935CD8;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952668
	ctx.lr = 0x82935CE8;
	sub_82952668(ctx, base);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r5,2
	ctx.r5.s64 = 2;
	// stb r25,159(r30)
	REX_STORE_U8(ctx.r30.u32 + 159, ctx.r25.u8);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lfs f4,-6632(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6632);
	ctx.f4.f64 = f64(temp.f32);
	// fmr f3,f4
	ctx.f3.f64 = ctx.f4.f64;
	// fmr f2,f4
	ctx.f2.f64 = ctx.f4.f64;
	// fmr f1,f4
	ctx.f1.f64 = ctx.f4.f64;
	// bl 0x82953270
	ctx.lr = 0x82935D10;
	sub_82953270(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82930650
	ctx.lr = 0x82935D1C;
	sub_82930650(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82955218
	ctx.lr = 0x82935D28;
	sub_82955218(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952290
	ctx.lr = 0x82935D30;
	sub_82952290(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82935d54
	if (!cr0.eq) goto loc_82935D54;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,2304
	ctx.r7.s64 = 2304;
	// addi r5,r11,-7124
	ctx.r5.s64 = ctx.r11.s64 + -7124;
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82935D54;
	sub_82892670(ctx, base);
loc_82935D54:
	// li r3,105
	ctx.r3.s64 = 105;
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// bl 0x829521e8
	ctx.lr = 0x82935D60;
	sub_829521E8(ctx, base);
	// mr r5,r19
	ctx.r5.u64 = ctx.r19.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x82952668
	ctx.lr = 0x82935D70;
	sub_82952668(ctx, base);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,4
	ctx.r6.s64 = 4;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935D90;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935DB0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,2
	ctx.r5.s64 = 2;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935DD0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,3
	ctx.r5.s64 = 3;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935DF0;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952668
	ctx.lr = 0x82935E00;
	sub_82952668(ctx, base);
	// lwz r3,12(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// bl 0x8290c170
	ctx.lr = 0x82935E08;
	sub_8290C170(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,172(r30)
	REX_STORE_U32(ctx.r30.u32 + 172, ctx.r11.u32);
	// bl 0x82930650
	ctx.lr = 0x82935E1C;
	sub_82930650(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82955218
	ctx.lr = 0x82935E28;
	sub_82955218(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952290
	ctx.lr = 0x82935E30;
	sub_82952290(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82935e54
	if (!cr0.eq) goto loc_82935E54;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,2317
	ctx.r7.s64 = 2317;
	// addi r5,r11,-6652
	ctx.r5.s64 = ctx.r11.s64 + -6652;
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82935E54;
	sub_82892670(ctx, base);
loc_82935E54:
	// li r3,78
	ctx.r3.s64 = 78;
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// bl 0x829521e8
	ctx.lr = 0x82935E60;
	sub_829521E8(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r11,31
	ctx.r11.s64 = 31;
	// li r29,0
	ctx.r29.s64 = 0;
	// stw r23,56(r30)
	REX_STORE_U32(ctx.r30.u32 + 56, ctx.r23.u32);
	// stw r11,80(r30)
	REX_STORE_U32(ctx.r30.u32 + 80, ctx.r11.u32);
loc_82935E74:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,88(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 88);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82935E94;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// cmpwi cr6,r29,4
	cr6.Compare<i32>(ctx.r29.s32, 4, xer);
	// blt cr6,0x82935e74
	if (cr6.lt) goto loc_82935E74;
	// mr r5,r19
	ctx.r5.u64 = ctx.r19.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952668
	ctx.lr = 0x82935EB0;
	sub_82952668(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82930650
	ctx.lr = 0x82935EBC;
	sub_82930650(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82955218
	ctx.lr = 0x82935EC8;
	sub_82955218(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82952290
	ctx.lr = 0x82935ED0;
	sub_82952290(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82935ef4
	if (!cr0.eq) goto loc_82935EF4;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,2328
	ctx.r7.s64 = 2328;
	// addi r5,r11,-6672
	ctx.r5.s64 = ctx.r11.s64 + -6672;
	// mr r6,r21
	ctx.r6.u64 = ctx.r21.u64;
	// mr r4,r22
	ctx.r4.u64 = ctx.r22.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82935EF4;
	sub_82892670(ctx, base);
loc_82935EF4:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// li r4,140
	ctx.r4.s64 = 140;
	// lwz r30,428(r11)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + 428);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8290c040
	ctx.lr = 0x82935F08;
	sub_8290C040(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addic. r3,r11,4
	xer.ca = ctx.r11.u32 > 4294967291;
	ctx.r3.s64 = ctx.r11.s64 + 4;
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// stw r30,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r30.u32);
	// beq 0x82935f28
	if (cr0.eq) goto loc_82935F28;
	// lwz r4,12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// bl 0x82955438
	ctx.lr = 0x82935F20;
	sub_82955438(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// b 0x82935f2c
	goto loc_82935F2C;
loc_82935F28:
	// li r30,0
	ctx.r30.s64 = 0;
loc_82935F2C:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// stw r30,148(r26)
	REX_STORE_U32(ctx.r26.u32 + 148, ctx.r30.u32);
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x82955bd8
	ctx.lr = 0x82935F3C;
	sub_82955BD8(ctx, base);
	// lwz r29,152(r26)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r26.u32 + 152);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x82955bd8
	ctx.lr = 0x82935F4C;
	sub_82955BD8(ctx, base);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82955bd8
	ctx.lr = 0x82935F58;
	sub_82955BD8(ctx, base);
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r26
	ctx.r5.u64 = ctx.r26.u64;
	// mr r4,r18
	ctx.r4.u64 = ctx.r18.u64;
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// bl 0x82956110
	ctx.lr = 0x82935F6C;
	sub_82956110(ctx, base);
	// mr r5,r26
	ctx.r5.u64 = ctx.r26.u64;
	// mr r4,r20
	ctx.r4.u64 = ctx.r20.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8292fd00
	ctx.lr = 0x82935F7C;
	sub_8292FD00(ctx, base);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8292fd00
	ctx.lr = 0x82935F8C;
	sub_8292FD00(ctx, base);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8292fd00
	ctx.lr = 0x82935F9C;
	sub_8292FD00(ctx, base);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8292fd00
	ctx.lr = 0x82935FAC;
	sub_8292FD00(ctx, base);
	// addi r1,r1,208
	ctx.r1.s64 = ctx.r1.s64 + 208;
	// b 0x82a02e20
	__restgprlr_18(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82987A00) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82987A08;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r31,44(r3)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r3.u32 + 44);
	// addi r30,r3,40
	ctx.r30.s64 = ctx.r3.s64 + 40;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// cmplw cr6,r31,r30
	cr6.Compare<u32>(ctx.r31.u32, ctx.r30.u32, xer);
	// beq cr6,0x82987a44
	if (cr6.eq) goto loc_82987A44;
loc_82987A20:
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// addi r3,r31,-12
	ctx.r3.s64 = ctx.r31.s64 + -12;
	// bne cr6,0x82987a30
	if (!cr6.eq) goto loc_82987A30;
	// li r3,0
	ctx.r3.s64 = 0;
loc_82987A30:
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x8298e2c8
	ctx.lr = 0x82987A38;
	sub_8298E2C8(ctx, base);
	// lwz r31,4(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplw cr6,r31,r30
	cr6.Compare<u32>(ctx.r31.u32, ctx.r30.u32, xer);
	// bne cr6,0x82987a20
	if (!cr6.eq) goto loc_82987A20;
loc_82987A44:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82988828) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82988830;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// addi r29,r31,140
	ctx.r29.s64 = ctx.r31.s64 + 140;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82b5e25c
	ctx.lr = 0x8298884C;
	__imp__RtlEnterCriticalSection(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// li r31,0
	ctx.r31.s64 = 0;
	// bl 0x82987c68
	ctx.lr = 0x8298885C;
	sub_82987C68(ctx, base);
	// cmplwi cr6,r3,0
	cr6.Compare<u32>(ctx.r3.u32, 0, xer);
	// beq cr6,0x829888a0
	if (cr6.eq) goto loc_829888A0;
	// lwz r11,16(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// lbz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// clrlwi r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r10,1
	cr6.Compare<u32>(ctx.r10.u32, 1, xer);
	// bne cr6,0x829888a0
	if (!cr6.eq) goto loc_829888A0;
	// rlwinm r8,r11,0,29,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x4;
	// cmplwi cr6,r8,0
	cr6.Compare<u32>(ctx.r8.u32, 0, xer);
	// bne cr6,0x829888a0
	if (!cr6.eq) goto loc_829888A0;
	// lfs f0,20(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 20);
	ctx.f0.f64 = f64(temp.f32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stfs f0,0(r28)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r28.u32 + 0, temp.u32);
	// bl 0x82b5e26c
	ctx.lr = 0x82988894;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_829888A0:
	// lis r31,-30009
	ctx.r31.s64 = -1966669824;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// ori r31,r31,10
	ctx.r31.u64 = ctx.r31.u64 | 10;
	// bl 0x82b5e26c
	ctx.lr = 0x829888B0;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8298AC78) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// stw r4,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r4.u32);
	// addi r10,r11,-19240
	ctx.r10.s64 = ctx.r11.s64 + -19240;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r10,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r10.u32);
	// stw r11,8(r3)
	REX_STORE_U32(ctx.r3.u32 + 8, ctx.r11.u32);
	// stw r11,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r11.u32);
	// stw r11,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r11.u32);
	// stw r11,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r11.u32);
	// stw r11,24(r3)
	REX_STORE_U32(ctx.r3.u32 + 24, ctx.r11.u32);
	// stw r11,28(r3)
	REX_STORE_U32(ctx.r3.u32 + 28, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8298C3E8) {
	REX_FUNC_PROLOGUE();
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,52(r3)
	REX_STORE_U32(ctx.r3.u32 + 52, ctx.r11.u32);
	// stw r11,40(r3)
	REX_STORE_U32(ctx.r3.u32 + 40, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8298C8E8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lwz r11,308(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 308);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x8298c918
	if (cr6.eq) goto loc_8298C918;
	// li r10,0
	ctx.r10.s64 = 0;
	// lwz r9,284(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 284);
	// lhz r8,292(r3)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r3.u32 + 292);
	// rotlwi r11,r8,2
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r8.u32, 2);
	// stw r10,308(r3)
	REX_STORE_U32(ctx.r3.u32 + 308, ctx.r10.u32);
	// lwz r10,248(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 248);
	// lwzx r9,r11,r10
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// addi r7,r9,-1
	ctx.r7.s64 = ctx.r9.s64 + -1;
	// stwx r7,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r7.u32);
loc_8298C918:
	// li r4,3
	ctx.r4.s64 = 3;
	// b 0x8298bed0
	REX_MUSTTAIL return sub_8298BED0(ctx, base);
}

DEFINE_REX_FUNC(sub_8298E020) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8298E028;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// addi r30,r11,140
	ctx.r30.s64 = ctx.r11.s64 + 140;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82b5e25c
	ctx.lr = 0x8298E048;
	__imp__RtlEnterCriticalSection(ctx, base);
	// clrlwi r11,r29,31
	ctx.r11.u64 = ctx.r29.u32 & 0x1;
	// li r6,1
	ctx.r6.s64 = 1;
	// cmplwi cr6,r11,0
	cr6.Compare<u32>(ctx.r11.u32, 0, xer);
	// bne cr6,0x8298e05c
	if (!cr6.eq) goto loc_8298E05C;
	// li r6,0
	ctx.r6.s64 = 0;
loc_8298E05C:
	// li r7,0
	ctx.r7.s64 = 0;
	// lwz r3,24(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x82989030
	ctx.lr = 0x8298E070;
	sub_82989030(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82b5e26c
	ctx.lr = 0x8298E07C;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8298F7C8) {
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
	// lwz r11,304(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 304);
	// lwz r8,316(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 316);
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r7,308(r31)
	REX_STORE_U32(ctx.r31.u32 + 308, ctx.r7.u32);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// lwz r9,16(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// add r4,r10,r9
	ctx.r4.u64 = ctx.r10.u64 + ctx.r9.u64;
	// cmplw cr6,r4,r8
	cr6.Compare<u32>(ctx.r4.u32, ctx.r8.u32, xer);
	// ble cr6,0x8298f878
	if (!cr6.gt) goto loc_8298F878;
	// bl 0x82994f70
	ctx.lr = 0x8298F808;
	sub_82994F70(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// lwz r3,304(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 304);
	// ori r4,r4,1
	ctx.r4.u64 = ctx.r4.u64 | 1;
	// stw r11,316(r31)
	REX_STORE_U32(ctx.r31.u32 + 316, ctx.r11.u32);
	// bl 0x82793178
	ctx.lr = 0x8298F820;
	sub_82793178(ctx, base);
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// lwz r3,316(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 316);
	// ori r4,r4,1
	ctx.r4.u64 = ctx.r4.u64 | 1;
	// bl 0x827930e0
	ctx.lr = 0x8298F830;
	sub_827930E0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r11,0
	ctx.r11.s64 = 0;
	// cmplwi cr6,r4,0
	cr6.Compare<u32>(ctx.r4.u32, 0, xer);
	// stw r4,304(r31)
	REX_STORE_U32(ctx.r31.u32 + 304, ctx.r4.u32);
	// stw r11,308(r31)
	REX_STORE_U32(ctx.r31.u32 + 308, ctx.r11.u32);
	// stw r11,312(r31)
	REX_STORE_U32(ctx.r31.u32 + 312, ctx.r11.u32);
	// beq cr6,0x8298f894
	if (cr6.eq) goto loc_8298F894;
	// addi r6,r31,272
	ctx.r6.s64 = ctx.r31.s64 + 272;
	// stw r11,280(r31)
	REX_STORE_U32(ctx.r31.u32 + 280, ctx.r11.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,316(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 316);
	// stw r11,284(r31)
	REX_STORE_U32(ctx.r31.u32 + 284, ctx.r11.u32);
	// bl 0x82995228
	ctx.lr = 0x8298F864;
	sub_82995228(ctx, base);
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
loc_8298F878:
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// add r6,r10,r11
	ctx.r6.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r6,308(r31)
	REX_STORE_U32(ctx.r31.u32 + 308, ctx.r6.u32);
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// add r5,r10,r11
	ctx.r5.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r5,312(r31)
	REX_STORE_U32(ctx.r31.u32 + 312, ctx.r5.u32);
	// bl 0x829930d8
	ctx.lr = 0x8298F894;
	sub_829930D8(ctx, base);
loc_8298F894:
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

DEFINE_REX_FUNC(sub_82995110) {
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
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,252(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 252);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x82995180
	if (!cr6.eq) goto loc_82995180;
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// li r6,0
	ctx.r6.s64 = 0;
	// lwz r3,256(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r31,272
	ctx.r4.s64 = ctx.r31.s64 + 272;
	// lwz r10,184(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 184);
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82995150;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq cr6,0x82995188
	if (cr6.eq) goto loc_82995188;
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r8,76(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 76);
	// mtctr r8
	ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x8299516C;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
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
loc_82995180:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82993028
	ctx.lr = 0x82995188;
	sub_82993028(ctx, base);
loc_82995188:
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

DEFINE_REX_FUNC(sub_82998840) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lwz r11,8(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r11,r10,13,29,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 13) & 0x7;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x82998858
	if (!cr6.eq) goto loc_82998858;
	// b 0x829983c8
	REX_MUSTTAIL return sub_829983C8(ctx, base);
loc_82998858:
	// cmpwi cr6,r11,1
	cr6.Compare<i32>(ctx.r11.s32, 1, xer);
	// bne cr6,0x82998864
	if (!cr6.eq) goto loc_82998864;
	// b 0x82998468
	REX_MUSTTAIL return sub_82998468(ctx, base);
loc_82998864:
	// b 0x82998508
	REX_MUSTTAIL return sub_82998508(ctx, base);
}

DEFINE_REX_FUNC(sub_82999C08) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r11,r11,-14644
	ctx.r11.s64 = ctx.r11.s64 + -14644;
	// lis r10,-32252
	ctx.r10.s64 = -2113667072;
	// addi r10,r10,-14688
	ctx.r10.s64 = ctx.r10.s64 + -14688;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// lbz r11,212(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 212);
	// stw r10,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r10.u32);
	// ori r10,r11,128
	ctx.r10.u64 = ctx.r11.u64 | 128;
	// stb r10,212(r31)
	REX_STORE_U8(ctx.r31.u32 + 212, ctx.r10.u8);
loc_82999C44:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829998e0
	ctx.lr = 0x82999C4C;
	sub_829998E0(ctx, base);
	// cmpwi cr6,r3,0
	cr6.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne cr6,0x82999c44
	if (!cr6.eq) goto loc_82999C44;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82989ca0
	ctx.lr = 0x82999C5C;
	sub_82989CA0(ctx, base);
	// lwz r30,68(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 68);
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x82999c80
	if (cr6.eq) goto loc_82999C80;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82999648
	ctx.lr = 0x82999C70;
	sub_82999648(ctx, base);
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// ori r4,r4,32804
	ctx.r4.u64 = ctx.r4.u64 | 32804;
	// bl 0x82793178
	ctx.lr = 0x82999C80;
	sub_82793178(ctx, base);
loc_82999C80:
	// lwz r30,72(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 72);
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x82999ca4
	if (cr6.eq) goto loc_82999CA4;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82999648
	ctx.lr = 0x82999C94;
	sub_82999648(ctx, base);
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// ori r4,r4,32804
	ctx.r4.u64 = ctx.r4.u64 | 32804;
	// bl 0x82793178
	ctx.lr = 0x82999CA4;
	sub_82793178(ctx, base);
loc_82999CA4:
	// lwz r9,76(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 76);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x82999cbc
	if (cr6.eq) goto loc_82999CBC;
	// lhz r4,44(r31)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r31.u32 + 44);
	// lwz r3,28(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// bl 0x82995710
	ctx.lr = 0x82999CBC;
	sub_82995710(ctx, base);
loc_82999CBC:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82989d70
	ctx.lr = 0x82999CC4;
	sub_82989D70(ctx, base);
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

DEFINE_REX_FUNC(sub_8299F958) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// li r10,20
	ctx.r10.s64 = 20;
	// li r6,0
	ctx.r6.s64 = 0;
	// ld r7,16(r9)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r9.u32 + 16);
	// lhz r8,32(r9)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r9.u32 + 32);
	// divdu r10,r7,r10
	ctx.r10.u64 = ctx.r10.u64 ? ctx.r7.u64 / ctx.r10.u64 : 0;
	// lhz r11,66(r9)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r9.u32 + 66);
	// std r6,0(r5)
	REX_STORE_U64(ctx.r5.u32 + 0, ctx.r6.u64);
	// clrlwi r10,r10,16
	ctx.r10.u64 = ctx.r10.u32 & 0xFFFF;
	// add r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 + ctx.r8.u64;
	// clrlwi r10,r10,16
	ctx.r10.u64 = ctx.r10.u32 & 0xFFFF;
	// srawi r8,r10,12
	xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0xFFF) != 0);
	ctx.r8.s64 = ctx.r10.s32 >> 12;
	// addze r8,r8
	temp.s64 = ctx.r8.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r8.u32;
	ctx.r8.s64 = temp.s64;
	// rlwinm r8,r8,12,0,19
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 12) & 0xFFFFF000;
	// subf r10,r8,r10
	ctx.r10.u64 = ctx.r10.u64 - ctx.r8.u64;
	// clrlwi r7,r10,16
	ctx.r7.u64 = ctx.r10.u32 & 0xFFFF;
	// addi r10,r7,4096
	ctx.r10.s64 = ctx.r7.s64 + 4096;
	// clrlwi r10,r10,16
	ctx.r10.u64 = ctx.r10.u32 & 0xFFFF;
	// subf r8,r11,r10
	ctx.r8.u64 = ctx.r10.u64 - ctx.r11.u64;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// srawi r11,r8,12
	xer.ca = (ctx.r8.s32 < 0) & ((ctx.r8.u32 & 0xFFF) != 0);
	ctx.r11.s64 = ctx.r8.s32 >> 12;
	// addze r11,r11
	temp.s64 = ctx.r11.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r11.u32;
	ctx.r11.s64 = temp.s64;
	// srawi r3,r10,12
	xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0xFFF) != 0);
	ctx.r3.s64 = ctx.r10.s32 >> 12;
	// rlwinm r11,r11,12,0,19
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 12) & 0xFFFFF000;
	// addze r3,r3
	temp.s64 = ctx.r3.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r3.u32;
	ctx.r3.s64 = temp.s64;
	// subf r11,r11,r8
	ctx.r11.u64 = ctx.r8.u64 - ctx.r11.u64;
	// rlwinm r8,r3,12,0,19
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 12) & 0xFFFFF000;
	// clrlwi r11,r11,16
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFF;
	// subf r10,r8,r10
	ctx.r10.u64 = ctx.r10.u64 - ctx.r8.u64;
	// clrlwi r8,r4,16
	ctx.r8.u64 = ctx.r4.u32 & 0xFFFF;
	// clrlwi r10,r10,16
	ctx.r10.u64 = ctx.r10.u32 & 0xFFFF;
	// cmplw cr6,r11,r10
	cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, xer);
	// bge cr6,0x8299fa00
	if (!cr6.lt) goto loc_8299FA00;
	// cmplw cr6,r8,r11
	cr6.Compare<u32>(ctx.r8.u32, ctx.r11.u32, xer);
	// blt cr6,0x8299f9ec
	if (cr6.lt) goto loc_8299F9EC;
	// cmplw cr6,r8,r10
	cr6.Compare<u32>(ctx.r8.u32, ctx.r10.u32, xer);
	// ble cr6,0x8299fa3c
	if (!cr6.gt) goto loc_8299FA3C;
loc_8299F9EC:
	// lwz r11,356(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 356);
	// li r3,2
	ctx.r3.s64 = 2;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,356(r9)
	REX_STORE_U32(ctx.r9.u32 + 356, ctx.r11.u32);
	// blr 
	return;
loc_8299FA00:
	// cmplw cr6,r8,r11
	cr6.Compare<u32>(ctx.r8.u32, ctx.r11.u32, xer);
	// bge cr6,0x8299fa10
	if (!cr6.lt) goto loc_8299FA10;
	// cmplw cr6,r8,r10
	cr6.Compare<u32>(ctx.r8.u32, ctx.r10.u32, xer);
	// bgt cr6,0x8299f9ec
	if (cr6.gt) goto loc_8299F9EC;
loc_8299FA10:
	// cmplw cr6,r7,r10
	cr6.Compare<u32>(ctx.r7.u32, ctx.r10.u32, xer);
	// bge cr6,0x8299fa34
	if (!cr6.lt) goto loc_8299FA34;
	// cmplw cr6,r7,r8
	cr6.Compare<u32>(ctx.r7.u32, ctx.r8.u32, xer);
	// bgt cr6,0x8299fa28
	if (cr6.gt) goto loc_8299FA28;
	// cmplw cr6,r8,r10
	cr6.Compare<u32>(ctx.r8.u32, ctx.r10.u32, xer);
	// ble cr6,0x8299fa44
	if (!cr6.gt) goto loc_8299FA44;
loc_8299FA28:
	// li r3,1
	ctx.r3.s64 = 1;
loc_8299FA2C:
	// stw r6,356(r9)
	REX_STORE_U32(ctx.r9.u32 + 356, ctx.r6.u32);
	// blr 
	return;
loc_8299FA34:
	// cmplw cr6,r11,r8
	cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, xer);
	// bgt cr6,0x8299fa44
	if (cr6.gt) goto loc_8299FA44;
loc_8299FA3C:
	// cmplw cr6,r8,r7
	cr6.Compare<u32>(ctx.r8.u32, ctx.r7.u32, xer);
	// blt cr6,0x8299fa28
	if (cr6.lt) goto loc_8299FA28;
loc_8299FA44:
	// subf r11,r7,r8
	ctx.r11.u64 = ctx.r8.u64 - ctx.r7.u64;
	// ld r10,16(r9)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r9.u32 + 16);
	// mr r3,r6
	ctx.r3.u64 = ctx.r6.u64;
	// addi r11,r11,4096
	ctx.r11.s64 = ctx.r11.s64 + 4096;
	// srawi r8,r11,12
	xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0xFFF) != 0);
	ctx.r8.s64 = ctx.r11.s32 >> 12;
	// addze r8,r8
	temp.s64 = ctx.r8.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r8.u32;
	ctx.r8.s64 = temp.s64;
	// rlwinm r8,r8,12,0,19
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 12) & 0xFFFFF000;
	// subf r11,r8,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r8.u64;
	// clrlwi r11,r11,16
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFF;
	// mulli r11,r11,20
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(20));
	// extsw r11,r11
	ctx.r11.s64 = ctx.r11.s32;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// std r11,0(r5)
	REX_STORE_U64(ctx.r5.u32 + 0, ctx.r11.u64);
	// b 0x8299fa2c
	goto loc_8299FA2C;
}

DEFINE_REX_FUNC(sub_829AC778) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc4
	ctx.lr = 0x829AC780;
	__savegprlr_15(ctx, base);
	// addi r12,r1,-144
	ctx.r12.s64 = ctx.r1.s64 + -144;
	// bl 0x82a03a70
	ctx.lr = 0x829AC788;
	__savefpr_26(ctx, base);
	// stwu r1,-624(r1)
	ea = -624 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r17,r4
	ctx.r17.u64 = ctx.r4.u64;
	// fmr f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f1.f64;
	// mr r18,r3
	ctx.r18.u64 = ctx.r3.u64;
	// fmr f27,f2
	ctx.f27.f64 = ctx.f2.f64;
	// mr r16,r5
	ctx.r16.u64 = ctx.r5.u64;
	// mr r5,r17
	ctx.r5.u64 = ctx.r17.u64;
	// mr r4,r18
	ctx.r4.u64 = ctx.r18.u64;
	// mr r15,r6
	ctx.r15.u64 = ctx.r6.u64;
	// mr r24,r7
	ctx.r24.u64 = ctx.r7.u64;
	// mr r29,r8
	ctx.r29.u64 = ctx.r8.u64;
	// bl 0x829a98b0
	ctx.lr = 0x829AC7B8;
	sub_829A98B0(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r31,0
	ctx.r31.s64 = 0;
	// lfs f0,-14224(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14224);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// fadds f13,f1,f0
	ctx.f13.f64 = f64(f32(ctx.f1.f64 + ctx.f0.f64));
	// lfs f0,25672(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 25672);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// addi r20,r11,-6696
	ctx.r20.s64 = ctx.r11.s64 + -6696;
	// fdivs f26,f0,f13
	ctx.f26.f64 = f64(f32(ctx.f0.f64 / ctx.f13.f64));
loc_829AC7DC:
	// mr r7,r17
	ctx.r7.u64 = ctx.r17.u64;
	// lfsx f1,r31,r20
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r20.u32);
	ctx.f1.f64 = f64(temp.f32);
	// mr r6,r18
	ctx.r6.u64 = ctx.r18.u64;
	// fmr f2,f26
	ctx.f2.f64 = ctx.f26.f64;
	// mr r5,r15
	ctx.r5.u64 = ctx.r15.u64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// bl 0x829adc60
	ctx.lr = 0x829AC7F8;
	sub_829ADC60(ctx, base);
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// stfsx f1,r31,r11
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + ctx.r11.u32, temp.u32);
	// addi r31,r31,8
	ctx.r31.s64 = ctx.r31.s64 + 8;
	// cmpwi cr6,r31,296
	cr6.Compare<i32>(ctx.r31.s32, 296, xer);
	// blt cr6,0x829ac7dc
	if (cr6.lt) goto loc_829AC7DC;
	// addi r11,r1,132
	ctx.r11.s64 = ctx.r1.s64 + 132;
	// li r10,37
	ctx.r10.s64 = 37;
loc_829AC814:
	// lfs f0,-4(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4);
	ctx.f0.f64 = f64(temp.f32);
	// addic. r10,r10,-1
	xer.ca = ctx.r10.u32 > 0;
	ctx.r10.s64 = ctx.r10.s64 + -1;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// stfs f0,0(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// bne 0x829ac814
	if (!cr0.eq) goto loc_829AC814;
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lfs f0,-552(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -552);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// fmuls f0,f31,f0
	ctx.f0.f64 = f64(f32(ctx.f31.f64 * ctx.f0.f64));
	// lfs f13,1920(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1920);
	ctx.f13.f64 = f64(temp.f32);
	// li r11,0
	ctx.r11.s64 = 0;
	// fmuls f12,f31,f13
	ctx.f12.f64 = f64(f32(ctx.f31.f64 * ctx.f13.f64));
	// lfs f13,0(r20)
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// bge cr6,0x829ac868
	if (!cr6.lt) goto loc_829AC868;
	// mr r10,r20
	ctx.r10.u64 = ctx.r20.u64;
loc_829AC854:
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lfs f13,0(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// blt cr6,0x829ac854
	if (cr6.lt) goto loc_829AC854;
loc_829AC868:
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// mr r25,r11
	ctx.r25.u64 = ctx.r11.u64;
	// lfsx f0,r10,r9
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	ctx.f0.f64 = f64(temp.f32);
loc_829AC878:
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// lfsx f13,r10,r9
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bge cr6,0x829ac890
	if (!cr6.lt) goto loc_829AC890;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
	// mr r25,r11
	ctx.r25.u64 = ctx.r11.u64;
loc_829AC890:
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,296
	cr6.Compare<i32>(ctx.r10.s32, 296, xer);
	// bge cr6,0x829ac8b0
	if (!cr6.lt) goto loc_829AC8B0;
	// lfsx f13,r10,r20
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r20.u32);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f12
	cr6.Compare(ctx.f13.f64, ctx.f12.f64);
	// bso cr6,0x829ac8b0
	if (cr6.so) goto loc_829AC8B0;
	// ble cr6,0x829ac878
	if (!cr6.gt) goto loc_829AC878;
loc_829AC8B0:
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// fcmpu cr6,f27,f0
	cr6.Compare(ctx.f27.f64, ctx.f0.f64);
	// lfs f28,8484(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8484);
	ctx.f28.f64 = f64(temp.f32);
	// ble cr6,0x829ac8c8
	if (!cr6.gt) goto loc_829AC8C8;
	// fadds f0,f0,f27
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f27.f64));
	// fmuls f0,f0,f28
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f28.f64));
loc_829AC8C8:
	// rlwinm r31,r25,2,0,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r30,r1,128
	ctx.r30.s64 = ctx.r1.s64 + 128;
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// lfsx f31,r31,r30
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + ctx.r30.u32);
	ctx.f31.f64 = f64(temp.f32);
	// stfsx f0,r31,r30
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + ctx.r30.u32, temp.u32);
	// bl 0x829ac3f0
	ctx.lr = 0x829AC8E8;
	sub_829AC3F0(ctx, base);
	// stw r3,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r3.u32);
	// addi r6,r1,88
	ctx.r6.s64 = ctx.r1.s64 + 88;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// bl 0x829ac518
	ctx.lr = 0x829AC900;
	sub_829AC518(ctx, base);
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// bl 0x829ac660
	ctx.lr = 0x829AC918;
	sub_829AC660(ctx, base);
	// lwz r23,80(r1)
	ctx.r23.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// stfsx f31,r31,r30
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + ctx.r30.u32, temp.u32);
	// li r22,0
	ctx.r22.s64 = 0;
	// addi r19,r23,-1
	ctx.r19.s64 = ctx.r23.s64 + -1;
	// li r28,0
	ctx.r28.s64 = 0;
	// cmpwi cr6,r23,0
	cr6.Compare<i32>(ctx.r23.s32, 0, xer);
	// ble cr6,0x829aca54
	if (!cr6.gt) goto loc_829ACA54;
	// lwz r21,88(r1)
	ctx.r21.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// mr r26,r29
	ctx.r26.u64 = ctx.r29.u64;
	// addi r27,r1,96
	ctx.r27.s64 = ctx.r1.s64 + 96;
	// subf r24,r29,r24
	ctx.r24.u64 = ctx.r24.u64 - ctx.r29.u64;
loc_829AC944:
	// cmpwi cr6,r28,0
	cr6.Compare<i32>(ctx.r28.s32, 0, xer);
	// beq cr6,0x829ac95c
	if (cr6.eq) goto loc_829AC95C;
	// cmpw cr6,r28,r19
	cr6.Compare<i32>(ctx.r28.s32, ctx.r19.s32, xer);
	// beq cr6,0x829ac95c
	if (cr6.eq) goto loc_829AC95C;
	// cmpw cr6,r28,r21
	cr6.Compare<i32>(ctx.r28.s32, ctx.r21.s32, xer);
	// bne cr6,0x829aca44
	if (!cr6.eq) goto loc_829ACA44;
loc_829AC95C:
	// cmpw cr6,r28,r21
	cr6.Compare<i32>(ctx.r28.s32, ctx.r21.s32, xer);
	// bne cr6,0x829ac96c
	if (!cr6.eq) goto loc_829AC96C;
	// lwz r11,708(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 708);
	// stw r22,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r22.u32);
loc_829AC96C:
	// lwz r30,0(r27)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// addi r8,r1,128
	ctx.r8.s64 = ctx.r1.s64 + 128;
	// li r10,0
	ctx.r10.s64 = 0;
	// rlwinm r11,r30,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// cmpwi r30,0
	cr0.Compare<i32>(ctx.r30.s32, 0, xer);
	// add r9,r11,r20
	ctx.r9.u64 = ctx.r11.u64 + ctx.r20.u64;
	// lfsx f31,r11,r8
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r8.u32);
	ctx.f31.f64 = f64(temp.f32);
	// lfs f29,0(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 0);
	ctx.f29.f64 = f64(temp.f32);
	// ble 0x829ac9a4
	if (!cr0.gt) goto loc_829AC9A4;
	// lfs f0,-4(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -4);
	ctx.f0.f64 = f64(temp.f32);
	// li r10,1
	ctx.r10.s64 = 1;
	// fadds f0,f0,f29
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f29.f64));
	// fmuls f0,f0,f28
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f28.f64));
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
loc_829AC9A4:
	// addi r11,r30,1
	ctx.r11.s64 = ctx.r30.s64 + 1;
	// cmpwi cr6,r11,74
	cr6.Compare<i32>(ctx.r11.s32, 74, xer);
	// bge cr6,0x829ac9d0
	if (!cr6.lt) goto loc_829AC9D0;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r8,r1,88
	ctx.r8.s64 = ctx.r1.s64 + 88;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// lfsx f0,r11,r20
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r20.u32);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f0,f0,f29
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f29.f64));
	// fmuls f0,f0,f28
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f28.f64));
	// stfsx f0,r9,r8
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r9.u32 + ctx.r8.u32, temp.u32);
loc_829AC9D0:
	// cmpwi cr6,r10,0
	cr6.Compare<i32>(ctx.r10.s32, 0, xer);
	// ble cr6,0x829aca1c
	if (!cr6.gt) goto loc_829ACA1C;
	// addi r31,r1,88
	ctx.r31.s64 = ctx.r1.s64 + 88;
	// mr r29,r10
	ctx.r29.u64 = ctx.r10.u64;
loc_829AC9E0:
	// lfs f30,0(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f30.f64 = f64(temp.f32);
	// mr r7,r17
	ctx.r7.u64 = ctx.r17.u64;
	// mr r6,r18
	ctx.r6.u64 = ctx.r18.u64;
	// fmr f2,f26
	ctx.f2.f64 = ctx.f26.f64;
	// mr r5,r15
	ctx.r5.u64 = ctx.r15.u64;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// mr r4,r16
	ctx.r4.u64 = ctx.r16.u64;
	// bl 0x829adc60
	ctx.lr = 0x829ACA00;
	sub_829ADC60(ctx, base);
	// fcmpu cr6,f1,f31
	ctx.fpscr.DisableFlushMode();
	cr6.Compare(ctx.f1.f64, ctx.f31.f64);
	// ble cr6,0x829aca10
	if (!cr6.gt) goto loc_829ACA10;
	// fmr f29,f30
	ctx.f29.f64 = ctx.f30.f64;
	// fmr f31,f1
	ctx.f31.f64 = ctx.f1.f64;
loc_829ACA10:
	// addic. r29,r29,-1
	xer.ca = ctx.r29.u32 > 0;
	ctx.r29.s64 = ctx.r29.s64 + -1;
	cr0.Compare<i32>(ctx.r29.s32, 0, xer);
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// bne 0x829ac9e0
	if (!cr0.eq) goto loc_829AC9E0;
loc_829ACA1C:
	// stfsx f29,r24,r26
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r24.u32 + ctx.r26.u32, temp.u32);
	// cmpw cr6,r30,r25
	cr6.Compare<i32>(ctx.r30.s32, ctx.r25.s32, xer);
	// bne cr6,0x829aca38
	if (!cr6.eq) goto loc_829ACA38;
	// fcmpu cr6,f27,f31
	cr6.Compare(ctx.f27.f64, ctx.f31.f64);
	// ble cr6,0x829aca38
	if (!cr6.gt) goto loc_829ACA38;
	// fadds f0,f31,f27
	ctx.f0.f64 = f64(f32(ctx.f31.f64 + ctx.f27.f64));
	// fmuls f31,f0,f28
	ctx.f31.f64 = f64(f32(ctx.f0.f64 * ctx.f28.f64));
loc_829ACA38:
	// stfs f31,0(r26)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r26.u32 + 0, temp.u32);
	// addi r22,r22,1
	ctx.r22.s64 = ctx.r22.s64 + 1;
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
loc_829ACA44:
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// addi r27,r27,4
	ctx.r27.s64 = ctx.r27.s64 + 4;
	// cmpw cr6,r28,r23
	cr6.Compare<i32>(ctx.r28.s32, ctx.r23.s32, xer);
	// blt cr6,0x829ac944
	if (cr6.lt) goto loc_829AC944;
loc_829ACA54:
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// addi r1,r1,624
	ctx.r1.s64 = ctx.r1.s64 + 624;
	// addi r12,r1,-144
	ctx.r12.s64 = ctx.r1.s64 + -144;
	// bl 0x82a03abc
	ctx.lr = 0x829ACA64;
	__restfpr_26(ctx, base);
	// b 0x82a02e14
	__restgprlr_15(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829C2900) {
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
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
loc_829C2924:
	// lbz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// bne cr6,0x829c2924
	if (!cr6.eq) goto loc_829C2924;
	// subf r11,r10,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r10.u64;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// rotlwi r11,r11,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// cmplwi cr6,r11,18
	cr6.Compare<u32>(ctx.r11.u32, 18, xer);
	// blt cr6,0x829c2974
	if (cr6.lt) goto loc_829C2974;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// lwz r10,24068(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24068);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x829c2974
	if (cr6.eq) goto loc_829C2974;
	// lis r10,-32009
	ctx.r10.s64 = -2097741824;
	// lwz r11,24068(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24068);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r3,24072(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 24072);
	// mtctr r11
	ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829C2974;
	REX_CALL_INDIRECT_FUNC(ctr.u32);
loc_829C2974:
	// li r5,16
	ctx.r5.s64 = 16;
	// stw r31,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c2890
	ctx.lr = 0x829C2988;
	sub_829C2890(ctx, base);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lbz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplwi cr6,r10,0
	cr6.Compare<u32>(ctx.r10.u32, 0, xer);
	// beq cr6,0x829c29a4
	if (cr6.eq) goto loc_829C29A4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
loc_829C29A4:
	// cmplwi cr6,r30,0
	cr6.Compare<u32>(ctx.r30.u32, 0, xer);
	// beq cr6,0x829c29c0
	if (cr6.eq) goto loc_829C29C0;
	// li r5,16
	ctx.r5.s64 = 16;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// bl 0x82a05cd0
	ctx.lr = 0x829C29BC;
	sub_82A05CD0(ctx, base);
	// stw r3,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r3.u32);
loc_829C29C0:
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

DEFINE_REX_FUNC(sub_829C9C28) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x829C9C30;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r29,-32009
	ctx.r29.s64 = -2097741824;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// lwz r3,26088(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 26088);
	// bl 0x829c8e70
	ctx.lr = 0x829C9C48;
	sub_829C8E70(ctx, base);
	// cmplwi cr6,r31,0
	cr6.Compare<u32>(ctx.r31.u32, 0, xer);
	// bne cr6,0x829c9c60
	if (!cr6.eq) goto loc_829C9C60;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-24364
	ctx.r3.s64 = ctx.r11.s64 + -24364;
loc_829C9C58:
	// bl 0x829bd760
	ctx.lr = 0x829C9C5C;
	sub_829BD760(ctx, base);
	// b 0x829c9c98
	goto loc_829C9C98;
loc_829C9C60:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne cr6,0x829c9c78
	if (!cr6.eq) goto loc_829C9C78;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-24392
	ctx.r3.s64 = ctx.r11.s64 + -24392;
	// b 0x829c9c58
	goto loc_829C9C58;
loc_829C9C78:
	// lwz r11,76(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 76);
	// cmplw cr6,r11,r30
	cr6.Compare<u32>(ctx.r11.u32, ctx.r30.u32, xer);
	// beq cr6,0x829c9c98
	if (cr6.eq) goto loc_829C9C98;
	// lwz r3,12(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// stw r30,80(r31)
	REX_STORE_U32(ctx.r31.u32 + 80, ctx.r30.u32);
	// bl 0x82792180
	ctx.lr = 0x829C9C90;
	sub_82792180(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
	// bl 0x82791280
	ctx.lr = 0x829C9C98;
	sub_82791280(ctx, base);
loc_829C9C98:
	// lwz r3,26088(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 26088);
	// bl 0x829c8ed8
	ctx.lr = 0x829C9CA0;
	sub_829C8ED8(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829CD4E0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lwz r11,12(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// cmpwi cr6,r11,3
	cr6.Compare<i32>(ctx.r11.s32, 3, xer);
	// bnelr cr6
	if (!cr6.eq) return;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,12(r3)
	REX_STORE_U32(ctx.r3.u32 + 12, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829CF4D8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc4
	ctx.lr = 0x829CF4E0;
	__savegprlr_15(ctx, base);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// lha r31,0(r6)
	ctx.r31.s64 = i16(REX_LOAD_U16(ctx.r6.u32 + 0));
	// srawi r3,r4,1
	xer.ca = (ctx.r4.s32 < 0) & ((ctx.r4.u32 & 0x1) != 0);
	ctx.r3.s64 = ctx.r4.s32 >> 1;
	// lha r30,2(r6)
	ctx.r30.s64 = i16(REX_LOAD_U16(ctx.r6.u32 + 2));
	// mr r20,r7
	ctx.r20.u64 = ctx.r7.u64;
	// lha r21,2(r8)
	ctx.r21.s64 = i16(REX_LOAD_U16(ctx.r8.u32 + 2));
	// addze. r15,r3
	temp.s64 = ctx.r3.s64 + xer.ca;
	xer.ca = temp.u32 < ctx.r3.u32;
	ctx.r15.s64 = temp.s64;
	cr0.Compare<i32>(ctx.r15.s32, 0, xer);
	// lha r7,0(r8)
	ctx.r7.s64 = i16(REX_LOAD_U16(ctx.r8.u32 + 0));
	// li r3,0
	ctx.r3.s64 = 0;
	// ble 0x829cf720
	if (!cr0.gt) goto loc_829CF720;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lwz r17,84(r1)
	ctx.r17.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// addi r16,r11,-21016
	ctx.r16.s64 = ctx.r11.s64 + -21016;
loc_829CF514:
	// lhz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 0);
	// rlwinm. r28,r11,0,0,16
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFF8000;
	cr0.Compare<i32>(ctx.r28.s32, 0, xer);
	// bne 0x829cf738
	if (!cr0.eq) goto loc_829CF738;
	// lha r28,0(r17)
	ctx.r28.s64 = i16(REX_LOAD_U16(ctx.r17.u32 + 0));
	// extsh r11,r11
	ctx.r11.s64 = ctx.r11.s16;
	// lha r27,94(r1)
	ctx.r27.s64 = i16(REX_STACK_LOAD_U16(ctx.r1.u32 + 94));
	// mr r25,r28
	ctx.r25.u64 = ctx.r28.u64;
	// lha r26,102(r1)
	ctx.r26.s64 = i16(REX_STACK_LOAD_U16(ctx.r1.u32 + 102));
	// xor r11,r25,r11
	ctx.r11.u64 = ctx.r25.u64 ^ ctx.r11.u64;
	// clrlwi r11,r11,19
	ctx.r11.u64 = ctx.r11.u32 & 0x1FFF;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// extsh r25,r11
	ctx.r25.s64 = ctx.r11.s16;
	// mullw r11,r28,r27
	ctx.r11.s64 = static_cast<i64>(ctx.r28.s32) * static_cast<i64>(ctx.r27.s32);
	// add r11,r11,r26
	ctx.r11.u64 = ctx.r11.u64 + ctx.r26.u64;
	// clrlwi r11,r11,17
	ctx.r11.u64 = ctx.r11.u32 & 0x7FFF;
	// sth r11,0(r17)
	REX_STORE_U16(ctx.r17.u32 + 0, ctx.r11.u16);
	// lhz r28,18(r29)
	ctx.r28.u64 = REX_LOAD_U16(ctx.r29.u32 + 18);
	// rlwinm. r24,r28,0,0,16
	ctx.r24.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 0) & 0xFFFF8000;
	cr0.Compare<i32>(ctx.r24.s32, 0, xer);
	// bne 0x829cf738
	if (!cr0.eq) goto loc_829CF738;
	// extsh r11,r11
	ctx.r11.s64 = ctx.r11.s16;
	// extsh r24,r28
	ctx.r24.s64 = ctx.r28.s16;
	// mullw r27,r11,r27
	ctx.r27.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r27.s32);
	// extsh r22,r25
	ctx.r22.s64 = ctx.r25.s16;
	// xor r25,r24,r11
	ctx.r25.u64 = ctx.r24.u64 ^ ctx.r11.u64;
	// add r27,r27,r26
	ctx.r27.u64 = ctx.r27.u64 + ctx.r26.u64;
	// clrlwi r11,r25,19
	ctx.r11.u64 = ctx.r25.u32 & 0x1FFF;
	// clrlwi r27,r27,17
	ctx.r27.u64 = ctx.r27.u32 & 0x7FFF;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r23,r29,2
	ctx.r23.s64 = ctx.r29.s64 + 2;
	// extsh r29,r10
	ctx.r29.s64 = ctx.r10.s16;
	// extsh r28,r9
	ctx.r28.s64 = ctx.r9.s16;
	// li r18,16
	ctx.r18.s64 = 16;
	// sth r27,0(r17)
	REX_STORE_U16(ctx.r17.u32 + 0, ctx.r27.u16);
	// extsh r19,r11
	ctx.r19.s64 = ctx.r11.s16;
loc_829CF59C:
	// lbz r27,18(r23)
	ctx.r27.u64 = REX_LOAD_U8(ctx.r23.u32 + 18);
	// mullw r30,r29,r30
	ctx.r30.s64 = static_cast<i64>(ctx.r29.s32) * static_cast<i64>(ctx.r30.s32);
	// mullw r11,r28,r31
	ctx.r11.s64 = static_cast<i64>(ctx.r28.s32) * static_cast<i64>(ctx.r31.s32);
	// lbz r26,0(r23)
	ctx.r26.u64 = REX_LOAD_U8(ctx.r23.u32 + 0);
	// extsb r25,r27
	ctx.r25.s64 = ctx.r27.s8;
	// add r11,r11,r30
	ctx.r11.u64 = ctx.r11.u64 + ctx.r30.u64;
	// extsb r24,r26
	ctx.r24.s64 = ctx.r26.s8;
	// srawi r26,r25,4
	xer.ca = (ctx.r25.s32 < 0) & ((ctx.r25.u32 & 0xF) != 0);
	ctx.r26.s64 = ctx.r25.s32 >> 4;
	// srawi r11,r11,12
	xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0xFFF) != 0);
	ctx.r11.s64 = ctx.r11.s32 >> 12;
	// srawi r30,r24,4
	xer.ca = (ctx.r24.s32 < 0) & ((ctx.r24.u32 & 0xF) != 0);
	ctx.r30.s64 = ctx.r24.s32 >> 4;
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// mullw r30,r30,r22
	ctx.r30.s64 = static_cast<i64>(ctx.r30.s32) * static_cast<i64>(ctx.r22.s32);
	// add r30,r11,r30
	ctx.r30.u64 = ctx.r11.u64 + ctx.r30.u64;
	// cmpwi cr6,r30,32767
	cr6.Compare<i32>(ctx.r30.s32, 32767, xer);
	// bgt cr6,0x829cf5e0
	if (cr6.gt) goto loc_829CF5E0;
	// cmpwi cr6,r30,-32768
	cr6.Compare<i32>(ctx.r30.s32, -32768, xer);
	// bge cr6,0x829cf5fc
	if (!cr6.lt) goto loc_829CF5FC;
loc_829CF5E0:
	// cmpwi cr6,r30,-32768
	cr6.Compare<i32>(ctx.r30.s32, -32768, xer);
	// bge cr6,0x829cf5f0
	if (!cr6.lt) goto loc_829CF5F0;
	// li r30,-32768
	ctx.r30.s64 = -32768;
	// b 0x829cf5fc
	goto loc_829CF5FC;
loc_829CF5F0:
	// cmpwi cr6,r30,32767
	cr6.Compare<i32>(ctx.r30.s32, 32767, xer);
	// ble cr6,0x829cf5fc
	if (!cr6.gt) goto loc_829CF5FC;
	// li r30,32767
	ctx.r30.s64 = 32767;
loc_829CF5FC:
	// mullw r27,r29,r21
	ctx.r27.s64 = static_cast<i64>(ctx.r29.s32) * static_cast<i64>(ctx.r21.s32);
	// mullw r11,r28,r7
	ctx.r11.s64 = static_cast<i64>(ctx.r28.s32) * static_cast<i64>(ctx.r7.s32);
	// add r11,r11,r27
	ctx.r11.u64 = ctx.r11.u64 + ctx.r27.u64;
	// mullw r26,r19,r26
	ctx.r26.s64 = static_cast<i64>(ctx.r19.s32) * static_cast<i64>(ctx.r26.s32);
	// srawi r11,r11,12
	xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0xFFF) != 0);
	ctx.r11.s64 = ctx.r11.s32 >> 12;
	// mr r27,r31
	ctx.r27.u64 = ctx.r31.u64;
	// add r11,r11,r26
	ctx.r11.u64 = ctx.r11.u64 + ctx.r26.u64;
	// cmpwi cr6,r11,32767
	cr6.Compare<i32>(ctx.r11.s32, 32767, xer);
	// bgt cr6,0x829cf628
	if (cr6.gt) goto loc_829CF628;
	// cmpwi cr6,r11,-32768
	cr6.Compare<i32>(ctx.r11.s32, -32768, xer);
	// bge cr6,0x829cf644
	if (!cr6.lt) goto loc_829CF644;
loc_829CF628:
	// cmpwi cr6,r11,-32768
	cr6.Compare<i32>(ctx.r11.s32, -32768, xer);
	// bge cr6,0x829cf638
	if (!cr6.lt) goto loc_829CF638;
	// li r11,-32768
	ctx.r11.s64 = -32768;
	// b 0x829cf644
	goto loc_829CF644;
loc_829CF638:
	// cmpwi cr6,r11,32767
	cr6.Compare<i32>(ctx.r11.s32, 32767, xer);
	// ble cr6,0x829cf644
	if (!cr6.gt) goto loc_829CF644;
	// li r11,32767
	ctx.r11.s64 = 32767;
loc_829CF644:
	// rlwinm r24,r24,2,26,29
	ctx.r24.u64 = __builtin_rotateleft64(ctx.r24.u32 | (ctx.r24.u64 << 32), 2) & 0x3C;
	// sth r30,0(r5)
	REX_STORE_U16(ctx.r5.u32 + 0, ctx.r30.u16);
	// sth r11,0(r20)
	REX_STORE_U16(ctx.r20.u32 + 0, ctx.r11.u16);
	// mullw r27,r29,r27
	ctx.r27.s64 = static_cast<i64>(ctx.r29.s32) * static_cast<i64>(ctx.r27.s32);
	// lwzx r26,r24,r16
	ctx.r26.u64 = REX_LOAD_U32(ctx.r24.u32 + ctx.r16.u32);
	// mullw r31,r28,r30
	ctx.r31.s64 = static_cast<i64>(ctx.r28.s32) * static_cast<i64>(ctx.r30.s32);
	// add r31,r31,r27
	ctx.r31.u64 = ctx.r31.u64 + ctx.r27.u64;
	// mullw r27,r26,r22
	ctx.r27.s64 = static_cast<i64>(ctx.r26.s32) * static_cast<i64>(ctx.r22.s32);
	// mr r26,r7
	ctx.r26.u64 = ctx.r7.u64;
	// rlwinm r7,r25,2,26,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 2) & 0x3C;
	// srawi r31,r31,12
	xer.ca = (ctx.r31.s32 < 0) & ((ctx.r31.u32 & 0xFFF) != 0);
	ctx.r31.s64 = ctx.r31.s32 >> 12;
	// addi r25,r5,2
	ctx.r25.s64 = ctx.r5.s64 + 2;
	// add r31,r31,r27
	ctx.r31.u64 = ctx.r31.u64 + ctx.r27.u64;
	// addi r24,r20,2
	ctx.r24.s64 = ctx.r20.s64 + 2;
	// lwzx r7,r7,r16
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r16.u32);
	// cmpwi cr6,r31,32767
	cr6.Compare<i32>(ctx.r31.s32, 32767, xer);
	// bgt cr6,0x829cf690
	if (cr6.gt) goto loc_829CF690;
	// cmpwi cr6,r31,-32768
	cr6.Compare<i32>(ctx.r31.s32, -32768, xer);
	// bge cr6,0x829cf6ac
	if (!cr6.lt) goto loc_829CF6AC;
loc_829CF690:
	// cmpwi cr6,r31,-32768
	cr6.Compare<i32>(ctx.r31.s32, -32768, xer);
	// bge cr6,0x829cf6a0
	if (!cr6.lt) goto loc_829CF6A0;
	// li r31,-32768
	ctx.r31.s64 = -32768;
	// b 0x829cf6ac
	goto loc_829CF6AC;
loc_829CF6A0:
	// cmpwi cr6,r31,32767
	cr6.Compare<i32>(ctx.r31.s32, 32767, xer);
	// ble cr6,0x829cf6ac
	if (!cr6.gt) goto loc_829CF6AC;
	// li r31,32767
	ctx.r31.s64 = 32767;
loc_829CF6AC:
	// mullw r5,r28,r11
	ctx.r5.s64 = static_cast<i64>(ctx.r28.s32) * static_cast<i64>(ctx.r11.s32);
	// mullw r27,r29,r26
	ctx.r27.s64 = static_cast<i64>(ctx.r29.s32) * static_cast<i64>(ctx.r26.s32);
	// add r27,r5,r27
	ctx.r27.u64 = ctx.r5.u64 + ctx.r27.u64;
	// mullw r5,r19,r7
	ctx.r5.s64 = static_cast<i64>(ctx.r19.s32) * static_cast<i64>(ctx.r7.s32);
	// srawi r7,r27,12
	xer.ca = (ctx.r27.s32 < 0) & ((ctx.r27.u32 & 0xFFF) != 0);
	ctx.r7.s64 = ctx.r27.s32 >> 12;
	// add r7,r7,r5
	ctx.r7.u64 = ctx.r7.u64 + ctx.r5.u64;
	// cmpwi cr6,r7,32767
	cr6.Compare<i32>(ctx.r7.s32, 32767, xer);
	// bgt cr6,0x829cf6d4
	if (cr6.gt) goto loc_829CF6D4;
	// cmpwi cr6,r7,-32768
	cr6.Compare<i32>(ctx.r7.s32, -32768, xer);
	// bge cr6,0x829cf6f0
	if (!cr6.lt) goto loc_829CF6F0;
loc_829CF6D4:
	// cmpwi cr6,r7,-32768
	cr6.Compare<i32>(ctx.r7.s32, -32768, xer);
	// bge cr6,0x829cf6e4
	if (!cr6.lt) goto loc_829CF6E4;
	// li r7,-32768
	ctx.r7.s64 = -32768;
	// b 0x829cf6f0
	goto loc_829CF6F0;
loc_829CF6E4:
	// cmpwi cr6,r7,32767
	cr6.Compare<i32>(ctx.r7.s32, 32767, xer);
	// ble cr6,0x829cf6f0
	if (!cr6.gt) goto loc_829CF6F0;
	// li r7,32767
	ctx.r7.s64 = 32767;
loc_829CF6F0:
	// mr r27,r7
	ctx.r27.u64 = ctx.r7.u64;
	// sth r31,0(r25)
	REX_STORE_U16(ctx.r25.u32 + 0, ctx.r31.u16);
	// addic. r18,r18,-1
	xer.ca = ctx.r18.u32 > 0;
	ctx.r18.s64 = ctx.r18.s64 + -1;
	cr0.Compare<i32>(ctx.r18.s32, 0, xer);
	// mr r21,r11
	ctx.r21.u64 = ctx.r11.u64;
	// addi r5,r25,2
	ctx.r5.s64 = ctx.r25.s64 + 2;
	// addi r20,r24,2
	ctx.r20.s64 = ctx.r24.s64 + 2;
	// sth r27,0(r24)
	REX_STORE_U16(ctx.r24.u32 + 0, ctx.r27.u16);
	// bne 0x829cf59c
	if (!cr0.eq) goto loc_829CF59C;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// addi r29,r23,18
	ctx.r29.s64 = ctx.r23.s64 + 18;
	// cmpw cr6,r3,r15
	cr6.Compare<i32>(ctx.r3.s32, ctx.r15.s32, xer);
	// blt cr6,0x829cf514
	if (cr6.lt) goto loc_829CF514;
loc_829CF720:
	// sth r31,0(r6)
	REX_STORE_U16(ctx.r6.u32 + 0, ctx.r31.u16);
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// sth r30,2(r6)
	REX_STORE_U16(ctx.r6.u32 + 2, ctx.r30.u16);
	// sth r7,0(r8)
	REX_STORE_U16(ctx.r8.u32 + 0, ctx.r7.u16);
	// sth r21,2(r8)
	REX_STORE_U16(ctx.r8.u32 + 2, ctx.r21.u16);
loc_829CF734:
	// b 0x82a02e14
	__restgprlr_15(ctx, base);
	return;
loc_829CF738:
	// rlwinm r3,r3,1,0,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 1) & 0xFFFFFFFE;
	// b 0x829cf734
	goto loc_829CF734;
}

DEFINE_REX_FUNC(sub_829E5FD8) {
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
	// mr r7,r5
	ctx.r7.u64 = ctx.r5.u64;
	// rlwinm r8,r6,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// mulli r11,r6,116
	ctx.r11.s64 = static_cast<i64>(ctx.r6.u64 * static_cast<u64>(116));
	// add r3,r11,r3
	ctx.r3.u64 = ctx.r11.u64 + ctx.r3.u64;
	// lwzx r11,r8,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r7.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// mr r5,r9
	ctx.r5.u64 = ctx.r9.u64;
	// beq cr6,0x829e6014
	if (cr6.eq) goto loc_829E6014;
	// li r5,1
	ctx.r5.s64 = 1;
loc_829E6014:
	// li r4,2
	ctx.r4.s64 = 2;
	// bl 0x829e5888
	ctx.lr = 0x829E601C;
	sub_829E5888(ctx, base);
	// lwzx r10,r8,r31
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r31.u32);
	// stw r10,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r10.u32);
	// lwzx r8,r8,r7
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r7.u32);
	// stw r9,24(r3)
	REX_STORE_U32(ctx.r3.u32 + 24, ctx.r9.u32);
	// stw r9,28(r3)
	REX_STORE_U32(ctx.r3.u32 + 28, ctx.r9.u32);
	// stw r9,32(r3)
	REX_STORE_U32(ctx.r3.u32 + 32, ctx.r9.u32);
	// stw r9,36(r3)
	REX_STORE_U32(ctx.r3.u32 + 36, ctx.r9.u32);
	// stw r8,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r8.u32);
	// stw r9,40(r3)
	REX_STORE_U32(ctx.r3.u32 + 40, ctx.r9.u32);
	// stw r9,44(r3)
	REX_STORE_U32(ctx.r3.u32 + 44, ctx.r9.u32);
	// stw r9,48(r3)
	REX_STORE_U32(ctx.r3.u32 + 48, ctx.r9.u32);
	// stw r9,52(r3)
	REX_STORE_U32(ctx.r3.u32 + 52, ctx.r9.u32);
	// stw r9,56(r3)
	REX_STORE_U32(ctx.r3.u32 + 56, ctx.r9.u32);
	// stw r9,60(r3)
	REX_STORE_U32(ctx.r3.u32 + 60, ctx.r9.u32);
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

DEFINE_REX_FUNC(sub_829EEB70) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
	// li r5,-28153
	ctx.r5.s64 = -28153;
	// li r10,-30201
	ctx.r10.s64 = -30201;
	// li r11,-24057
	ctx.r11.s64 = -24057;
	// li r6,-31225
	ctx.r6.s64 = -31225;
	// li r7,24839
	ctx.r7.s64 = 24839;
	// sth r5,-14(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + -14, ctx.r5.u16);
	// li r8,20743
	ctx.r8.s64 = 20743;
	// sth r5,-12(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + -12, ctx.r5.u16);
	// li r9,18695
	ctx.r9.s64 = 18695;
	// sth r10,-10(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + -10, ctx.r10.u16);
	// sth r10,-8(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + -8, ctx.r10.u16);
	// sth r10,-6(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + -6, ctx.r10.u16);
	// sth r10,-4(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + -4, ctx.r10.u16);
	// li r10,17671
	ctx.r10.s64 = 17671;
	// sth r11,0(r3)
	REX_STORE_U16(ctx.r3.u32 + 0, ctx.r11.u16);
	// sth r11,2(r3)
	REX_STORE_U16(ctx.r3.u32 + 2, ctx.r11.u16);
	// sth r11,4(r3)
	REX_STORE_U16(ctx.r3.u32 + 4, ctx.r11.u16);
	// sth r11,6(r3)
	REX_STORE_U16(ctx.r3.u32 + 6, ctx.r11.u16);
	// addi r11,r3,8
	ctx.r11.s64 = ctx.r3.s64 + 8;
	// sth r5,-16(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + -16, ctx.r5.u16);
	// sth r5,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r5.u16);
	// clrlwi r5,r5,16
	ctx.r5.u64 = ctx.r5.u32 & 0xFFFF;
	// sth r5,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r5.u16);
	// lhz r4,-14(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + -14);
	// lhz r3,-12(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + -12);
	// lhz r5,-10(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + -10);
	// sth r4,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r4.u16);
	// sth r3,6(r11)
	REX_STORE_U16(ctx.r11.u32 + 6, ctx.r3.u16);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// lhz r4,-8(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + -8);
	// lhz r3,-6(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + -6);
	// sth r5,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r5.u16);
	// lhz r5,-4(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + -4);
	// sth r4,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r4.u16);
	// sth r3,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r3.u16);
	// sth r5,6(r11)
	REX_STORE_U16(ctx.r11.u32 + 6, ctx.r5.u16);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// sth r6,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r6.u16);
	// sth r6,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r6.u16);
	// sth r6,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r6.u16);
	// sth r6,6(r11)
	REX_STORE_U16(ctx.r11.u32 + 6, ctx.r6.u16);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// li r6,-16891
	ctx.r6.s64 = -16891;
	// sth r7,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r7.u16);
	// sth r7,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r7.u16);
	// sth r7,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r7.u16);
	// sth r7,6(r11)
	REX_STORE_U16(ctx.r11.u32 + 6, ctx.r7.u16);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// li r7,16
	ctx.r7.s64 = 16;
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// sth r8,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r8.u16);
	// sth r8,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r8.u16);
	// sth r8,6(r11)
	REX_STORE_U16(ctx.r11.u32 + 6, ctx.r8.u16);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// li r8,-15610
	ctx.r8.s64 = -15610;
	// sth r9,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r9.u16);
	// sth r9,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r9.u16);
	// sth r9,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r9.u16);
	// sth r9,6(r11)
	REX_STORE_U16(ctx.r11.u32 + 6, ctx.r9.u16);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// li r9,9222
	ctx.r9.s64 = 9222;
	// sth r10,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r10.u16);
	// sth r10,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r10.u16);
	// sth r10,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r10.u16);
	// sth r10,6(r11)
	REX_STORE_U16(ctx.r11.u32 + 6, ctx.r10.u16);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// li r10,-250
	ctx.r10.s64 = -250;
	// sth r10,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r10.u16);
	// sth r10,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r10.u16);
	// sth r10,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r10.u16);
	// sth r10,6(r11)
	REX_STORE_U16(ctx.r11.u32 + 6, ctx.r10.u16);
	// sth r10,8(r11)
	REX_STORE_U16(ctx.r11.u32 + 8, ctx.r10.u16);
	// sth r10,10(r11)
	REX_STORE_U16(ctx.r11.u32 + 10, ctx.r10.u16);
	// sth r10,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r10.u16);
	// sth r10,14(r11)
	REX_STORE_U16(ctx.r11.u32 + 14, ctx.r10.u16);
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// li r10,6150
	ctx.r10.s64 = 6150;
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// sth r8,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r8.u16);
	// sth r8,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r8.u16);
	// sth r8,6(r11)
	REX_STORE_U16(ctx.r11.u32 + 6, ctx.r8.u16);
	// sth r8,8(r11)
	REX_STORE_U16(ctx.r11.u32 + 8, ctx.r8.u16);
	// sth r8,10(r11)
	REX_STORE_U16(ctx.r11.u32 + 10, ctx.r8.u16);
	// sth r8,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r8.u16);
	// sth r8,14(r11)
	REX_STORE_U16(ctx.r11.u32 + 14, ctx.r8.u16);
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// sth r9,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r9.u16);
	// sth r9,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r9.u16);
	// sth r9,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r9.u16);
	// sth r9,6(r11)
	REX_STORE_U16(ctx.r11.u32 + 6, ctx.r9.u16);
	// sth r9,8(r11)
	REX_STORE_U16(ctx.r11.u32 + 8, ctx.r9.u16);
	// sth r9,10(r11)
	REX_STORE_U16(ctx.r11.u32 + 10, ctx.r9.u16);
	// sth r9,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r9.u16);
	// sth r9,14(r11)
	REX_STORE_U16(ctx.r11.u32 + 14, ctx.r9.u16);
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// sth r10,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r10.u16);
	// sth r10,2(r11)
	REX_STORE_U16(ctx.r11.u32 + 2, ctx.r10.u16);
	// sth r10,4(r11)
	REX_STORE_U16(ctx.r11.u32 + 4, ctx.r10.u16);
	// sth r10,6(r11)
	REX_STORE_U16(ctx.r11.u32 + 6, ctx.r10.u16);
	// sth r10,8(r11)
	REX_STORE_U16(ctx.r11.u32 + 8, ctx.r10.u16);
	// sth r10,10(r11)
	REX_STORE_U16(ctx.r11.u32 + 10, ctx.r10.u16);
	// sth r10,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r10.u16);
	// sth r10,14(r11)
	REX_STORE_U16(ctx.r11.u32 + 14, ctx.r10.u16);
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mtctr r7
	ctr.u64 = ctx.r7.u64;
loc_829EED18:
	// sth r6,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r6.u16);
	// addi r10,r10,2
	ctx.r10.s64 = ctx.r10.s64 + 2;
	// bdnz 0x829eed18
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EED18;
	// addi r10,r11,32
	ctx.r10.s64 = ctx.r11.s64 + 32;
	// li r8,-32251
	ctx.r8.s64 = -32251;
	// li r9,16
	ctx.r9.s64 = 16;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EED38:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eed38
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EED38;
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// li r8,32005
	ctx.r8.s64 = 32005;
	// li r9,16
	ctx.r9.s64 = 16;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EED58:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eed58
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EED58;
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// li r8,16645
	ctx.r8.s64 = 16645;
	// li r9,16
	ctx.r9.s64 = 16;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EED78:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eed78
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EED78;
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// li r8,14341
	ctx.r8.s64 = 14341;
	// li r9,16
	ctx.r9.s64 = 16;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EED98:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eed98
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EED98;
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// li r8,13317
	ctx.r8.s64 = 13317;
	// li r9,16
	ctx.r9.s64 = 16;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EEDB8:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eedb8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEDB8;
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// li r8,11269
	ctx.r8.s64 = 11269;
	// li r9,16
	ctx.r9.s64 = 16;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EEDD8:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eedd8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEDD8;
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// li r8,7173
	ctx.r8.s64 = 7173;
	// li r9,16
	ctx.r9.s64 = 16;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EEDF8:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eedf8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEDF8;
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// li r8,10245
	ctx.r8.s64 = 10245;
	// li r9,16
	ctx.r9.s64 = 16;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EEE18:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eee18
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEE18;
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// li r8,5125
	ctx.r8.s64 = 5125;
	// li r9,16
	ctx.r9.s64 = 16;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EEE38:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eee38
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEE38;
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// li r8,12293
	ctx.r8.s64 = 12293;
	// li r9,16
	ctx.r9.s64 = 16;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EEE58:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eee58
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEE58;
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// li r8,3077
	ctx.r8.s64 = 3077;
	// li r9,16
	ctx.r9.s64 = 16;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EEE78:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eee78
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEE78;
	// addi r10,r10,32
	ctx.r10.s64 = ctx.r10.s64 + 32;
	// li r8,8196
	ctx.r8.s64 = 8196;
	// li r9,32
	ctx.r9.s64 = 32;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EEE98:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eee98
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEE98;
	// addi r10,r10,64
	ctx.r10.s64 = ctx.r10.s64 + 64;
	// li r8,4100
	ctx.r8.s64 = 4100;
	// li r9,32
	ctx.r9.s64 = 32;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EEEB8:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eeeb8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEEB8;
	// addi r10,r10,64
	ctx.r10.s64 = ctx.r10.s64 + 64;
	// li r8,2052
	ctx.r8.s64 = 2052;
	// li r9,32
	ctx.r9.s64 = 32;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EEED8:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eeed8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEED8;
	// addi r10,r10,64
	ctx.r10.s64 = ctx.r10.s64 + 64;
	// li r8,1028
	ctx.r8.s64 = 1028;
	// li r9,32
	ctx.r9.s64 = 32;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// mtctr r9
	ctr.u64 = ctx.r9.u64;
loc_829EEEF8:
	// sth r8,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r8.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eeef8
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEEF8;
	// addi r8,r10,64
	ctx.r8.s64 = ctx.r10.s64 + 64;
	// li r9,15363
	ctx.r9.s64 = 15363;
	// li r10,64
	ctx.r10.s64 = 64;
	// mr r11,r8
	ctx.r11.u64 = ctx.r8.u64;
	// mtctr r10
	ctr.u64 = ctx.r10.u64;
loc_829EEF18:
	// sth r9,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r9.u16);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// bdnz 0x829eef18
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_829EEF18;
	// addi r3,r8,128
	ctx.r3.s64 = ctx.r8.s64 + 128;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A07CE8) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	// stfd f1,16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 16, ctx.f1.u64);
	// addi r11,r4,1022
	ctx.r11.s64 = ctx.r4.s64 + 1022;
	// stfd f1,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.f1.u64);
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// lhz r10,16(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 16);
	// andi. r10,r10,32783
	ctx.r10.u64 = ctx.r10.u64 & 32783;
	cr0.Compare<i32>(ctx.r10.s32, 0, xer);
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// sth r11,-16(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + -16, ctx.r11.u16);
	// lfd f1,-16(r1)
	ctx.f1.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A09DE0) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// addi r11,r3,1
	ctx.r11.s64 = ctx.r3.s64 + 1;
	// cmplwi cr6,r11,256
	cr6.Compare<u32>(ctx.r11.u32, 256, xer);
	// bgt cr6,0x82a09e08
	if (cr6.gt) goto loc_82A09E08;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// rlwinm r10,r3,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 1) & 0xFFFFFFFE;
	// lwz r11,13608(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 13608);
	// lwz r11,200(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 200);
	// lhzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + ctx.r10.u32);
	// and r3,r11,r4
	ctx.r3.u64 = ctx.r11.u64 & ctx.r4.u64;
	// blr 
	return;
loc_82A09E08:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A0C8B0) {
	REX_FUNC_PROLOGUE();
	PPCCRRegister cr6{};
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f13,0(r3)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r3.u32 + 0);
	// lfd f0,-14936(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -14936);
	// fcmpu cr6,f13,f0
	ctx.fpscr.DisableFlushMode();
	cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// blt cr6,0x82a0c8cc
	if (cr6.lt) goto loc_82A0C8CC;
	// li r3,1
	ctx.r3.s64 = 1;
	// bnslr cr6
	if (!cr6.so) return;
loc_82A0C8CC:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A0E7E8) {
	REX_FUNC_PROLOGUE();
	// li r7,0
	ctx.r7.s64 = 0;
	// b 0x82a0e668
	REX_MUSTTAIL return sub_82A0E668(ctx, base);
}

DEFINE_REX_FUNC(sub_82A0EB08) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr0{};
	PPCCRRegister cr6{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02ddc
	ctx.lr = 0x82A0EB10;
	__savegprlr_21(ctx, base);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r22,0
	ctx.r22.s64 = 0;
	// mr r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	// addi r3,r1,84
	ctx.r3.s64 = ctx.r1.s64 + 84;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r23,r5
	ctx.r23.u64 = ctx.r5.u64;
	// mr r21,r6
	ctx.r21.u64 = ctx.r6.u64;
	// stw r22,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r22.u32);
	// mr r31,r7
	ctx.r31.u64 = ctx.r7.u64;
	// mr r27,r8
	ctx.r27.u64 = ctx.r8.u64;
	// mr r25,r22
	ctx.r25.u64 = ctx.r22.u64;
	// bl 0x82a132c0
	ctx.lr = 0x82A0EB40;
	sub_82A132C0(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// beq 0x82a0eb60
	if (cr0.eq) goto loc_82A0EB60;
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
	ctx.lr = 0x82A0EB60;
	sub_82A08E70(ctx, base);
loc_82A0EB60:
	// rlwinm. r11,r21,0,16,16
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 0) & 0x8000;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82a0eb6c
	if (!cr0.eq) goto loc_82A0EB6C;
	// li r25,-128
	ctx.r25.s64 = -128;
loc_82A0EB6C:
	// clrlwi r11,r21,30
	ctx.r11.u64 = ctx.r21.u32 & 0x3;
	// cmplwi cr6,r11,1
	cr6.Compare<u32>(ctx.r11.u32, 1, xer);
	// blt cr6,0x82a0ebd4
	if (cr6.lt) goto loc_82A0EBD4;
	// beq cr6,0x82a0ebcc
	if (cr6.eq) goto loc_82A0EBCC;
	// cmplwi cr6,r11,3
	cr6.Compare<u32>(ctx.r11.u32, 3, xer);
	// blt cr6,0x82a0ebc4
	if (cr6.lt) goto loc_82A0EBC4;
loc_82A0EB84:
	// bl 0x82a08f90
	ctx.lr = 0x82A0EB88;
	sub_82A08F90(ctx, base);
	// li r11,-1
	ctx.r11.s64 = -1;
	// stw r22,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r22.u32);
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// bl 0x82a08f58
	ctx.lr = 0x82A0EB98;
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
	ctx.lr = 0x82A0EBBC;
	sub_82A08E08(ctx, base);
	// li r3,22
	ctx.r3.s64 = 22;
	// b 0x82a0eef8
	goto loc_82A0EEF8;
loc_82A0EBC4:
	// lis r26,-16384
	ctx.r26.s64 = -1073741824;
	// b 0x82a0ebd8
	goto loc_82A0EBD8;
loc_82A0EBCC:
	// lis r26,16384
	ctx.r26.s64 = 1073741824;
	// b 0x82a0ebd8
	goto loc_82A0EBD8;
loc_82A0EBD4:
	// lis r26,-32768
	ctx.r26.s64 = -2147483648;
loc_82A0EBD8:
	// cmpwi cr6,r31,16
	cr6.Compare<i32>(ctx.r31.s32, 16, xer);
	// beq cr6,0x82a0ec10
	if (cr6.eq) goto loc_82A0EC10;
	// cmpwi cr6,r31,32
	cr6.Compare<i32>(ctx.r31.s32, 32, xer);
	// beq cr6,0x82a0ec08
	if (cr6.eq) goto loc_82A0EC08;
	// cmpwi cr6,r31,48
	cr6.Compare<i32>(ctx.r31.s32, 48, xer);
	// beq cr6,0x82a0ec00
	if (cr6.eq) goto loc_82A0EC00;
	// cmpwi cr6,r31,64
	cr6.Compare<i32>(ctx.r31.s32, 64, xer);
	// bne cr6,0x82a0eb84
	if (!cr6.eq) goto loc_82A0EB84;
	// li r28,3
	ctx.r28.s64 = 3;
	// b 0x82a0ec14
	goto loc_82A0EC14;
loc_82A0EC00:
	// li r28,2
	ctx.r28.s64 = 2;
	// b 0x82a0ec14
	goto loc_82A0EC14;
loc_82A0EC08:
	// li r28,1
	ctx.r28.s64 = 1;
	// b 0x82a0ec14
	goto loc_82A0EC14;
loc_82A0EC10:
	// mr r28,r22
	ctx.r28.u64 = ctx.r22.u64;
loc_82A0EC14:
	// rlwinm r11,r21,0,21,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 0) & 0x700;
	// cmpwi cr6,r11,1024
	cr6.Compare<i32>(ctx.r11.s32, 1024, xer);
	// bgt cr6,0x82a0ec5c
	if (cr6.gt) goto loc_82A0EC5C;
	// beq cr6,0x82a0ec54
	if (cr6.eq) goto loc_82A0EC54;
	// cmpwi cr6,r11,0
	cr6.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq cr6,0x82a0ec54
	if (cr6.eq) goto loc_82A0EC54;
	// cmpwi cr6,r11,256
	cr6.Compare<i32>(ctx.r11.s32, 256, xer);
	// beq cr6,0x82a0ec4c
	if (cr6.eq) goto loc_82A0EC4C;
	// cmpwi cr6,r11,512
	cr6.Compare<i32>(ctx.r11.s32, 512, xer);
	// beq cr6,0x82a0eccc
	if (cr6.eq) goto loc_82A0ECCC;
	// cmpwi cr6,r11,768
	cr6.Compare<i32>(ctx.r11.s32, 768, xer);
	// bne cr6,0x82a0eb84
	if (!cr6.eq) goto loc_82A0EB84;
	// li r29,2
	ctx.r29.s64 = 2;
	// b 0x82a0ec78
	goto loc_82A0EC78;
loc_82A0EC4C:
	// li r29,4
	ctx.r29.s64 = 4;
	// b 0x82a0ec78
	goto loc_82A0EC78;
loc_82A0EC54:
	// li r29,3
	ctx.r29.s64 = 3;
	// b 0x82a0ec78
	goto loc_82A0EC78;
loc_82A0EC5C:
	// cmpwi cr6,r11,1280
	cr6.Compare<i32>(ctx.r11.s32, 1280, xer);
	// beq cr6,0x82a0ec74
	if (cr6.eq) goto loc_82A0EC74;
	// cmpwi cr6,r11,1536
	cr6.Compare<i32>(ctx.r11.s32, 1536, xer);
	// beq cr6,0x82a0eccc
	if (cr6.eq) goto loc_82A0ECCC;
	// cmpwi cr6,r11,1792
	cr6.Compare<i32>(ctx.r11.s32, 1792, xer);
	// bne cr6,0x82a0eb84
	if (!cr6.eq) goto loc_82A0EB84;
loc_82A0EC74:
	// li r29,1
	ctx.r29.s64 = 1;
loc_82A0EC78:
	// rlwinm. r11,r21,0,23,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 0) & 0x100;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// li r31,128
	ctx.r31.s64 = 128;
	// beq 0x82a0ec9c
	if (cr0.eq) goto loc_82A0EC9C;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lwz r11,-16248(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -16248);
	// andc r11,r27,r11
	ctx.r11.u64 = ctx.r27.u64 & ~ctx.r11.u64;
	// rlwinm. r11,r11,0,24,24
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// bne 0x82a0ec9c
	if (!cr0.eq) goto loc_82A0EC9C;
	// li r31,1
	ctx.r31.s64 = 1;
loc_82A0EC9C:
	// rlwinm. r11,r21,0,25,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 0) & 0x40;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82a0ecb0
	if (cr0.eq) goto loc_82A0ECB0;
	// oris r31,r31,1024
	ctx.r31.u64 = ctx.r31.u64 | 67108864;
	// oris r26,r26,1
	ctx.r26.u64 = ctx.r26.u64 | 65536;
	// ori r28,r28,4
	ctx.r28.u64 = ctx.r28.u64 | 4;
loc_82A0ECB0:
	// rlwinm. r11,r21,0,19,19
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 0) & 0x1000;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82a0ecbc
	if (cr0.eq) goto loc_82A0ECBC;
	// ori r31,r31,256
	ctx.r31.u64 = ctx.r31.u64 | 256;
loc_82A0ECBC:
	// rlwinm. r11,r21,0,26,26
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 0) & 0x20;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82a0ecd4
	if (cr0.eq) goto loc_82A0ECD4;
	// oris r31,r31,2048
	ctx.r31.u64 = ctx.r31.u64 | 134217728;
	// b 0x82a0ece0
	goto loc_82A0ECE0;
loc_82A0ECCC:
	// li r29,5
	ctx.r29.s64 = 5;
	// b 0x82a0ec78
	goto loc_82A0EC78;
loc_82A0ECD4:
	// rlwinm. r11,r21,0,27,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 0) & 0x10;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82a0ece0
	if (cr0.eq) goto loc_82A0ECE0;
	// oris r31,r31,4096
	ctx.r31.u64 = ctx.r31.u64 | 268435456;
loc_82A0ECE0:
	// bl 0x82a11930
	ctx.lr = 0x82A0ECE4;
	sub_82A11930(ctx, base);
	// cmpwi cr6,r3,-1
	cr6.Compare<i32>(ctx.r3.s32, -1, xer);
	// stw r3,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r3.u32);
	// bne cr6,0x82a0ed18
	if (!cr6.eq) goto loc_82A0ED18;
	// bl 0x82a08f90
	ctx.lr = 0x82A0ECF4;
	sub_82A08F90(ctx, base);
	// li r11,-1
	ctx.r11.s64 = -1;
	// stw r22,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r22.u32);
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// bl 0x82a08f58
	ctx.lr = 0x82A0ED04;
	sub_82A08F58(ctx, base);
	// li r11,24
	ctx.r11.s64 = 24;
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// bl 0x82a08f58
	ctx.lr = 0x82A0ED10;
	sub_82A08F58(ctx, base);
	// lwz r3,0(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x82a0eef8
	goto loc_82A0EEF8;
loc_82A0ED18:
	// li r11,1
	ctx.r11.s64 = 1;
	// li r9,0
	ctx.r9.s64 = 0;
	// mr r8,r31
	ctx.r8.u64 = ctx.r31.u64;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// stw r11,0(r24)
	REX_STORE_U32(ctx.r24.u32 + 0, ctx.r11.u32);
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r23
	ctx.r3.u64 = ctx.r23.u64;
	// bl 0x8278f070
	ctx.lr = 0x82A0ED40;
	sub_8278F070(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// cmpwi cr6,r4,-1
	cr6.Compare<i32>(ctx.r4.s32, -1, xer);
	// bne cr6,0x82a0ed60
	if (!cr6.eq) goto loc_82A0ED60;
	// bl 0x8278f5f8
	ctx.lr = 0x82A0ED50;
	sub_8278F5F8(ctx, base);
	// bl 0x82a08fc8
	ctx.lr = 0x82A0ED54;
	sub_82A08FC8(ctx, base);
loc_82A0ED54:
	// bl 0x82a08f58
	ctx.lr = 0x82A0ED58;
	sub_82A08F58(ctx, base);
	// lwz r22,0(r3)
	ctx.r22.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x82a0eef4
	goto loc_82A0EEF4;
loc_82A0ED60:
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// bl 0x82a11608
	ctx.lr = 0x82A0ED68;
	sub_82A11608(ctx, base);
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lis r11,-31910
	ctx.r11.s64 = -2091253760;
	// clrlwi r9,r10,27
	ctx.r9.u64 = ctx.r10.u32 & 0x1F;
	// srawi r10,r10,5
	xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0x1F) != 0);
	ctx.r10.s64 = ctx.r10.s32 >> 5;
	// addi r31,r11,20224
	ctx.r31.s64 = ctx.r11.s64 + 20224;
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// mulli r9,r9,44
	ctx.r9.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(44));
	// lwzx r10,r10,r31
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r31.u32);
	// ori r11,r25,1
	ctx.r11.u64 = ctx.r25.u64 | 1;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// stb r11,4(r10)
	REX_STORE_U8(ctx.r10.u32 + 4, ctx.r11.u8);
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// clrlwi r9,r10,27
	ctx.r9.u64 = ctx.r10.u32 & 0x1F;
	// srawi r10,r10,5
	xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0x1F) != 0);
	ctx.r10.s64 = ctx.r10.s32 >> 5;
	// mulli r9,r9,44
	ctx.r9.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(44));
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// andi. r29,r11,72
	ctx.r29.u64 = ctx.r11.u64 & 72;
	cr0.Compare<i32>(ctx.r29.s32, 0, xer);
	// cmpwi r29,0
	cr0.Compare<i32>(ctx.r29.s32, 0, xer);
	// lwzx r10,r10,r31
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r31.u32);
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lbz r9,40(r10)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + 40);
	// clrlwi r9,r9,31
	ctx.r9.u64 = ctx.r9.u32 & 0x1;
	// stb r9,40(r10)
	REX_STORE_U8(ctx.r10.u32 + 40, ctx.r9.u8);
	// bne 0x82a0ee68
	if (!cr0.eq) goto loc_82A0EE68;
	// rlwinm. r11,r11,0,24,24
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x80;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82a0ee68
	if (cr0.eq) goto loc_82A0EE68;
	// rlwinm. r11,r21,0,30,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 0) & 0x2;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82a0ee68
	if (cr0.eq) goto loc_82A0EE68;
	// li r5,2
	ctx.r5.s64 = 2;
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r4,-1
	ctx.r4.s64 = -1;
	// bl 0x82a0e0c8
	ctx.lr = 0x82A0EDEC;
	sub_82A0E0C8(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// cmpwi cr6,r28,-1
	cr6.Compare<i32>(ctx.r28.s32, -1, xer);
	// bne cr6,0x82a0ee14
	if (!cr6.eq) goto loc_82A0EE14;
	// bl 0x82a08f90
	ctx.lr = 0x82A0EDFC;
	sub_82A08F90(ctx, base);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// cmplwi cr6,r11,131
	cr6.Compare<u32>(ctx.r11.u32, 131, xer);
	// beq cr6,0x82a0ee68
	if (cr6.eq) goto loc_82A0EE68;
loc_82A0EE08:
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// bl 0x82a0c428
	ctx.lr = 0x82A0EE10;
	sub_82A0C428(ctx, base);
	// b 0x82a0ed54
	goto loc_82A0ED54;
loc_82A0EE14:
	// li r5,1
	ctx.r5.s64 = 1;
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// stb r22,80(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 80, ctx.r22.u8);
	// bl 0x82a0b870
	ctx.lr = 0x82A0EE28;
	sub_82A0B870(ctx, base);
	// cmpwi r3,0
	cr0.Compare<i32>(ctx.r3.s32, 0, xer);
	// bne 0x82a0ee50
	if (!cr0.eq) goto loc_82A0EE50;
	// lbz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 80);
	// cmplwi cr6,r11,26
	cr6.Compare<u32>(ctx.r11.u32, 26, xer);
	// bne cr6,0x82a0ee50
	if (!cr6.eq) goto loc_82A0EE50;
	// extsw r4,r28
	ctx.r4.s64 = ctx.r28.s32;
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// bl 0x82a130a0
	ctx.lr = 0x82A0EE48;
	sub_82A130A0(ctx, base);
	// cmpwi cr6,r3,-1
	cr6.Compare<i32>(ctx.r3.s32, -1, xer);
	// beq cr6,0x82a0ee08
	if (cr6.eq) goto loc_82A0EE08;
loc_82A0EE50:
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82a0e0c8
	ctx.lr = 0x82A0EE60;
	sub_82A0E0C8(ctx, base);
	// cmpwi cr6,r3,-1
	cr6.Compare<i32>(ctx.r3.s32, -1, xer);
	// beq cr6,0x82a0ee08
	if (cr6.eq) goto loc_82A0EE08;
loc_82A0EE68:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmpwi cr6,r29,0
	cr6.Compare<i32>(ctx.r29.s32, 0, xer);
	// clrlwi r10,r11,27
	ctx.r10.u64 = ctx.r11.u32 & 0x1F;
	// srawi r11,r11,5
	xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1F) != 0);
	ctx.r11.s64 = ctx.r11.s32 >> 5;
	// mulli r10,r10,44
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(44));
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r31
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lbz r10,40(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 40);
	// clrlwi r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	// stb r10,40(r11)
	REX_STORE_U8(ctx.r11.u32 + 40, ctx.r10.u8);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// clrlwi r10,r11,27
	ctx.r10.u64 = ctx.r11.u32 & 0x1F;
	// srawi r11,r11,5
	xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1F) != 0);
	ctx.r11.s64 = ctx.r11.s32 >> 5;
	// mulli r10,r10,44
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(44));
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r31
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lbz r10,40(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 40);
	// extsb r10,r10
	ctx.r10.s64 = ctx.r10.s8;
	// rlwinm r10,r10,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFE;
	// stb r10,40(r11)
	REX_STORE_U8(ctx.r11.u32 + 40, ctx.r10.u8);
	// bne cr6,0x82a0eef4
	if (!cr6.eq) goto loc_82A0EEF4;
	// rlwinm. r11,r21,0,28,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r21.u32 | (ctx.r21.u64 << 32), 0) & 0x8;
	cr0.Compare<i32>(ctx.r11.s32, 0, xer);
	// beq 0x82a0eef4
	if (cr0.eq) goto loc_82A0EEF4;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// clrlwi r10,r11,27
	ctx.r10.u64 = ctx.r11.u32 & 0x1F;
	// srawi r11,r11,5
	xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1F) != 0);
	ctx.r11.s64 = ctx.r11.s32 >> 5;
	// mulli r10,r10,44
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(44));
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r31
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lbz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 4);
	// ori r10,r10,32
	ctx.r10.u64 = ctx.r10.u64 | 32;
	// stb r10,4(r11)
	REX_STORE_U8(ctx.r11.u32 + 4, ctx.r10.u8);
loc_82A0EEF4:
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
loc_82A0EEF8:
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// b 0x82a02e2c
	__restgprlr_21(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82A26080) {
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
	// addi r11,r11,29632
	ctx.r11.s64 = ctx.r11.s64 + 29632;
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

DEFINE_REX_FUNC(sub_82A29F18) {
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
	// addi r11,r11,-16448
	ctx.r11.s64 = ctx.r11.s64 + -16448;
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

DEFINE_REX_FUNC(sub_82A2DE98) {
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
	// addi r11,r11,3872
	ctx.r11.s64 = ctx.r11.s64 + 3872;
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

DEFINE_REX_FUNC(sub_82A31F28) {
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
	// addi r11,r11,23008
	ctx.r11.s64 = ctx.r11.s64 + 23008;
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

DEFINE_REX_FUNC(sub_82A35F10) {
	REX_FUNC_PROLOGUE();
	PPCRegister ctr{};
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
	// addi r10,r11,-23504
	ctx.r10.s64 = ctx.r11.s64 + -23504;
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
	ctr.u64 = ctx.r9.u64;
loc_82A35F5C:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82a35f5c
	--ctr.u64;
	if (ctr.u32 != 0) goto loc_82A35F5C;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A38F80) {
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
	ctx.lr = 0x82A38F98;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,-32672
	ctx.r11.s64 = ctx.r11.s64 + -32672;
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

DEFINE_REX_FUNC(sub_82A3C0B8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32224
	ctx.r11.s64 = -2111832064;
	// addi r6,r11,-17792
	ctx.r6.s64 = ctx.r11.s64 + -17792;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// mr r5,r6
	ctx.r5.u64 = ctx.r6.u64;
	// addi r3,r11,22448
	ctx.r3.s64 = ctx.r11.s64 + 22448;
	// mr r4,r6
	ctx.r4.u64 = ctx.r6.u64;
	// b 0x824e92b0
	REX_MUSTTAIL return sub_824E92B0(ctx, base);
}

DEFINE_REX_FUNC(sub_82A3C888) {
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
	ctx.lr = 0x82A3C8A0;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r11,r11,-2492
	ctx.r11.s64 = ctx.r11.s64 + -2492;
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

DEFINE_REX_FUNC(sub_82A402C0) {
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
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,32752
	ctx.r11.s64 = ctx.r11.s64 + 32752;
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

DEFINE_REX_FUNC(sub_82A44B70) {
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
	// addi r11,r11,-13712
	ctx.r11.s64 = ctx.r11.s64 + -13712;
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

DEFINE_REX_FUNC(sub_82A49778) {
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
	// lfs f0,-4328(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4328);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-4332(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4332);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,6288
	ctx.r11.s64 = ctx.r11.s64 + 6288;
	// lfs f0,-4324(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -4324);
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

DEFINE_REX_FUNC(sub_82A4E5C8) {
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
	// lfs f0,-3712(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3712);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-3716(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3716);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,27216
	ctx.r11.s64 = ctx.r11.s64 + 27216;
	// lfs f0,-3708(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3708);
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

DEFINE_REX_FUNC(sub_82A611F8) {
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
	// li r6,2
	ctx.r6.s64 = 2;
	// addi r7,r11,18076
	ctx.r7.s64 = ctx.r11.s64 + 18076;
	// li r4,17
	ctx.r4.s64 = 17;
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
	// addi r3,r11,-29632
	ctx.r3.s64 = ctx.r11.s64 + -29632;
	// bl 0x825d2340
	ctx.lr = 0x82A61240;
	sub_825D2340(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-23032
	ctx.r3.s64 = ctx.r11.s64 + -23032;
	// bl 0x829ffb20
	ctx.lr = 0x82A6124C;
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

DEFINE_REX_FUNC(sub_82A62CC8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// lis r11,-31931
	ctx.r11.s64 = -2092630016;
	// addi r11,r11,8784
	ctx.r11.s64 = ctx.r11.s64 + 8784;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-31931
	ctx.r11.s64 = -2092630016;
	// addi r11,r11,9632
	ctx.r11.s64 = ctx.r11.s64 + 9632;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A665C8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82A665D0;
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
	// lfs f13,-3376(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3376);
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
	// lfs f13,-3380(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3380);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,-3384(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3384);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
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
	// lfs f12,-3388(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3388);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,-3396(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3396);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r11,r11,9632
	ctx.r11.s64 = ctx.r11.s64 + 9632;
	// lfs f12,-3392(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3392);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-80
	ctx.r6.s64 = ctx.r1.s64 + -80;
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
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f12,-3400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3400);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,-3404(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3404);
	ctx.f12.f64 = f64(temp.f32);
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
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f12,-3408(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3408);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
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
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,-3412(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3412);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// lfs f12,-3416(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3416);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// lfs f12,-3420(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3420);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lfs f12,-3424(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3424);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// lfs f11,-3428(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3428);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,64
	ctx.r12.s64 = 64;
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
	// lfs f11,-3432(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3432);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lfs f10,-3436(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3436);
	ctx.f10.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,80
	ctx.r12.s64 = 80;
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
	// lfs f9,-3440(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3440);
	ctx.f9.f64 = f64(temp.f32);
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
	// stfs f9,-80(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// li r12,96
	ctx.r12.s64 = 96;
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
	// lfs f9,-3444(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3444);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f9,-72(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f9,-3448(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3448);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f9,-80(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,112
	ctx.r12.s64 = 112;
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
	// lfs f9,-3452(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3452);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f9,-72(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f9,-3456(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3456);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f9,-80(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,128
	ctx.r12.s64 = 128;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f9,-3460(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3460);
	ctx.f9.f64 = f64(temp.f32);
	// addi r10,r1,-80
	ctx.r10.s64 = ctx.r1.s64 + -80;
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// stfs f9,-76(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// li r12,144
	ctx.r12.s64 = 144;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,-3464(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3464);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// li r12,160
	ctx.r12.s64 = 160;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lfs f12,-3468(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3468);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// lfs f11,-3472(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3472);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,176
	ctx.r12.s64 = 176;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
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
	// lfs f11,-3476(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3476);
	ctx.f11.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,-3480(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3480);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,192
	ctx.r12.s64 = 192;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r29,r1,-68
	ctx.r29.s64 = ctx.r1.s64 + -68;
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r27,r1,-76
	ctx.r27.s64 = ctx.r1.s64 + -76;
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,-72
	ctx.r30.s64 = ctx.r1.s64 + -72;
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f11,-3484(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3484);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r28,r1,-80
	ctx.r28.s64 = ctx.r1.s64 + -80;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,-3488(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3488);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,208
	ctx.r12.s64 = 208;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f11,-3492(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3492);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,-3496(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3496);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,224
	ctx.r12.s64 = 224;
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
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f11,-3500(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3500);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lfs f11,-3504(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3504);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lfs f11,-3508(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3508);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,240
	ctx.r12.s64 = 240;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,-68
	ctx.r30.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f11,-3512(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3512);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v0,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f11,-3516(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3516);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,256
	ctx.r12.s64 = 256;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f11,-3520(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3520);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f11,-3524(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3524);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,272
	ctx.r12.s64 = 272;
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
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f11,-3528(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3528);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f11,-3532(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3532);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,288
	ctx.r12.s64 = 288;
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
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lfs f11,-3536(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3536);
	ctx.f11.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r5,r1,-72
	ctx.r5.s64 = ctx.r1.s64 + -72;
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// addi r3,r1,-80
	ctx.r3.s64 = ctx.r1.s64 + -80;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// lfs f11,-3540(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3540);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// li r12,304
	ctx.r12.s64 = 304;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lvlx v13,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f11,-3544(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3544);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// lfs f11,-3548(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3548);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// li r12,320
	ctx.r12.s64 = 320;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f11,-3552(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3552);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f11,-3556(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3556);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,336
	ctx.r12.s64 = 336;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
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
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f11,-3560(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3560);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f11,-3564(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3564);
	ctx.f11.f64 = f64(temp.f32);
	// li r12,352
	ctx.r12.s64 = 352;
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
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lfs f11,-3568(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3568);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// lfs f11,-3572(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3572);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,368
	ctx.r12.s64 = 368;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-72
	ctx.r8.s64 = ctx.r1.s64 + -72;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f11,-3576(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3576);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r6,r1,-76
	ctx.r6.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f11,-3580(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3580);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,384
	ctx.r12.s64 = 384;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f11,-3584(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3584);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f11,-3588(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3588);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,400
	ctx.r12.s64 = 400;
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
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f11,-3592(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3592);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f11,-3596(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3596);
	ctx.f11.f64 = f64(temp.f32);
	// li r12,416
	ctx.r12.s64 = 416;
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
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,-3600(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3600);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// li r12,432
	ctx.r12.s64 = 432;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-80
	ctx.r4.s64 = ctx.r1.s64 + -80;
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-72
	ctx.r9.s64 = ctx.r1.s64 + -72;
	// lfs f11,-3604(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3604);
	ctx.f11.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r3,r1,-76
	ctx.r3.s64 = ctx.r1.s64 + -76;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,-3608(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3608);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,448
	ctx.r12.s64 = 448;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-80
	ctx.r7.s64 = ctx.r1.s64 + -80;
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-68
	ctx.r8.s64 = ctx.r1.s64 + -68;
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f11,-3612(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3612);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r6,r1,-76
	ctx.r6.s64 = ctx.r1.s64 + -76;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,-3616(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3616);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// li r12,464
	ctx.r12.s64 = 464;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-72
	ctx.r5.s64 = ctx.r1.s64 + -72;
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f11,-3620(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3620);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,-3624(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3624);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,480
	ctx.r12.s64 = 480;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f11,-3628(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3628);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r4,r1,-80
	ctx.r4.s64 = ctx.r1.s64 + -80;
	// addi r3,r1,-76
	ctx.r3.s64 = ctx.r1.s64 + -76;
	// lfs f11,-3632(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3632);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r9,r1,-72
	ctx.r9.s64 = ctx.r1.s64 + -72;
	// addi r8,r1,-68
	ctx.r8.s64 = ctx.r1.s64 + -68;
	// li r12,496
	ctx.r12.s64 = 496;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-76
	ctx.r6.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// lvlx v0,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-80
	ctx.r7.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lfs f11,-3636(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3636);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r5,r1,-72
	ctx.r5.s64 = ctx.r1.s64 + -72;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,-3640(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3640);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,512
	ctx.r12.s64 = 512;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lfs f11,-3644(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3644);
	ctx.f11.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f11,-3648(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3648);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,528
	ctx.r12.s64 = 528;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f11,-3652(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3652);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f11,-3656(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3656);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,544
	ctx.r12.s64 = 544;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f11,-3660(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3660);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r4,r1,-68
	ctx.r4.s64 = ctx.r1.s64 + -68;
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// lfs f11,-3664(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3664);
	ctx.f11.f64 = f64(temp.f32);
	// addi r10,r1,-76
	ctx.r10.s64 = ctx.r1.s64 + -76;
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// li r12,560
	ctx.r12.s64 = 560;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,-68
	ctx.r5.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// stfs f9,-76(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,576
	ctx.r12.s64 = 576;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v13,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-76
	ctx.r3.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-72
	ctx.r9.s64 = ctx.r1.s64 + -72;
	// lvlx v0,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f11,-3668(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3668);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r4,r1,-80
	ctx.r4.s64 = ctx.r1.s64 + -80;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f11,-3672(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3672);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,592
	ctx.r12.s64 = 592;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f12,-3676(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3676);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,-3680(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3680);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,608
	ctx.r12.s64 = 608;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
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
	// lfs f12,-3684(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3684);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,624
	ctx.r12.s64 = 624;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// lfs f0,-3688(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3688);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// addi r5,r1,-68
	ctx.r5.s64 = ctx.r1.s64 + -68;
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f0,-3692(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3692);
	ctx.f0.f64 = f64(temp.f32);
	// li r12,640
	ctx.r12.s64 = 640;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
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
	// li r12,656
	ctx.r12.s64 = 656;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82B42B98) {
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
	// lfs f0,23668(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23668);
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
	// lfs f0,23664(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23664);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lfs f0,23660(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23660);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,9904
	ctx.r11.s64 = ctx.r11.s64 + 9904;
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

DEFINE_REX_FUNC(sub_82B47470) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82B47478;
	__savegprlr_29(ctx, base);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r10,r1,-52
	ctx.r10.s64 = ctx.r1.s64 + -52;
	// addi r9,r1,-60
	ctx.r9.s64 = ctx.r1.s64 + -60;
	// addi r8,r1,-64
	ctx.r8.s64 = ctx.r1.s64 + -64;
	// addi r7,r1,-56
	ctx.r7.s64 = ctx.r1.s64 + -56;
	// lfs f13,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stfs f13,-56(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// addi r6,r1,-64
	ctx.r6.s64 = ctx.r1.s64 + -64;
	// addi r5,r1,-60
	ctx.r5.s64 = ctx.r1.s64 + -60;
	// addi r4,r1,-56
	ctx.r4.s64 = ctx.r1.s64 + -56;
	// addi r3,r1,-52
	ctx.r3.s64 = ctx.r1.s64 + -52;
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-64(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// addi r31,r1,-60
	ctx.r31.s64 = ctx.r1.s64 + -60;
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// addi r30,r1,-56
	ctx.r30.s64 = ctx.r1.s64 + -56;
	// addi r29,r1,-52
	ctx.r29.s64 = ctx.r1.s64 + -52;
	// lfs f12,24308(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24308);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// stfs f12,-60(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,-31344
	ctx.r11.s64 = ctx.r11.s64 + -31344;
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
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,16
	ctx.r12.s64 = 16;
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
	// stfs f13,-52(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// stfs f0,-56(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// stfs f12,-60(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// stfs f0,-64(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,32
	ctx.r12.s64 = 32;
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
	// li r12,64
	ctx.r12.s64 = 64;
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
	// li r12,80
	ctx.r12.s64 = 80;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82B57800) {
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
	ctx.lr = 0x82B57818;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31913
	ctx.r11.s64 = -2091450368;
	// addi r11,r11,31984
	ctx.r11.s64 = ctx.r11.s64 + 31984;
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

DEFINE_REX_FUNC(sub_82B57CF8) {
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
	ctx.lr = 0x82B57D10;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r11,r11,-32568
	ctx.r11.s64 = ctx.r11.s64 + -32568;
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

DEFINE_REX_FUNC(sub_82B58798) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r11,-12256
	ctx.r11.s64 = ctx.r11.s64 + -12256;
	// lis r9,-32074
	ctx.r9.s64 = -2102001664;
	// addi r3,r9,-8672
	ctx.r3.s64 = ctx.r9.s64 + -8672;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// stw r10,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// b 0x829ffb20
	REX_MUSTTAIL return sub_829FFB20(ctx, base);
}

DEFINE_REX_FUNC(sub_82B58B70) {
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
	ctx.lr = 0x82B58B88;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r11,r11,-11912
	ctx.r11.s64 = ctx.r11.s64 + -11912;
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

DEFINE_REX_FUNC(sub_82B59560) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B595C8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lis r10,-32028
	ctx.r10.s64 = -2098987008;
	// addi r11,r11,-20464
	ctx.r11.s64 = ctx.r11.s64 + -20464;
	// addi r10,r10,31008
	ctx.r10.s64 = ctx.r10.s64 + 31008;
	// stw r11,32(r10)
	REX_STORE_U32(ctx.r10.u32 + 32, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B59B08) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// li r7,3
	ctx.r7.s64 = 3;
	// addi r11,r11,15532
	ctx.r11.s64 = ctx.r11.s64 + 15532;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r11,r11,56
	ctx.r11.s64 = ctx.r11.s64 + 56;
loc_82B59B1C:
	// addi r11,r11,-12
	ctx.r11.s64 = ctx.r11.s64 + -12;
	// lwz r9,-8(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + -8);
	// cmplwi cr6,r9,0
	cr6.Compare<u32>(ctx.r9.u32, 0, xer);
	// beq cr6,0x82b59b58
	if (cr6.eq) goto loc_82B59B58;
	// lwz r10,-4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + -4);
	// stw r8,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r8.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmpwi cr6,r10,1
	cr6.Compare<i32>(ctx.r10.s32, 1, xer);
	// beq cr6,0x82b59b54
	if (cr6.eq) goto loc_82B59B54;
	// cmpwi cr6,r10,-1
	cr6.Compare<i32>(ctx.r10.s32, -1, xer);
	// bne cr6,0x82b59b58
	if (!cr6.eq) goto loc_82B59B58;
	// lwz r6,4(r9)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// cmpwi cr6,r6,-1
	cr6.Compare<i32>(ctx.r6.s32, -1, xer);
	// bne cr6,0x82b59b58
	if (!cr6.eq) goto loc_82B59B58;
loc_82B59B54:
	// stw r8,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r8.u32);
loc_82B59B58:
	// addi r7,r7,-1
	ctx.r7.s64 = ctx.r7.s64 + -1;
	// cmpwi cr6,r7,0
	cr6.Compare<i32>(ctx.r7.s32, 0, xer);
	// bge cr6,0x82b59b1c
	if (!cr6.lt) goto loc_82B59B1C;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5A830) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31932
	ctx.r10.s64 = -2092695552;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,19184(r10)
	REX_STORE_U32(ctx.r10.u32 + 19184, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5AC80) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5ACF0) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5AF50) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32021
	ctx.r10.s64 = -2098528256;
	// addi r11,r11,-16496
	ctx.r11.s64 = ctx.r11.s64 + -16496;
	// stw r11,2080(r10)
	REX_STORE_U32(ctx.r10.u32 + 2080, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5B5B0) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5B6C0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32014
	ctx.r10.s64 = -2098069504;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,11440(r10)
	REX_STORE_U32(ctx.r10.u32 + 11440, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5B9D8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-11680(r10)
	REX_STORE_U32(ctx.r10.u32 + -11680, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5BD50) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-8720(r10)
	REX_STORE_U32(ctx.r10.u32 + -8720, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5C170) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-5200(r10)
	REX_STORE_U32(ctx.r10.u32 + -5200, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5C5D8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,-26528(r10)
	REX_STORE_U32(ctx.r10.u32 + -26528, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5CA58) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,30800(r10)
	REX_STORE_U32(ctx.r10.u32 + 30800, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5CF20) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31915
	ctx.r10.s64 = -2091581440;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,-30368(r10)
	REX_STORE_U32(ctx.r10.u32 + -30368, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5D3E8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,6496(r10)
	REX_STORE_U32(ctx.r10.u32 + 6496, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5D908) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32011
	ctx.r10.s64 = -2097872896;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,1456(r10)
	REX_STORE_U32(ctx.r10.u32 + 1456, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5DD88) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// lwz r3,-16464(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + -16464);
	// b 0x82a00840
	REX_MUSTTAIL return sub_82A00840(ctx, base);
}

DEFINE_REX_FUNC(sub_82B62B88) {
	REX_FUNC_PROLOGUE();
	PPCXERRegister xer{};
	PPCCRRegister cr6{};
	PPCRegister temp{};
	u32 ea{};
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lwz r11,36(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 36);
	// lwz r6,24(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 24);
	// addi r9,r10,-10336
	ctx.r9.s64 = ctx.r10.s64 + -10336;
	// lwz r10,32(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 32);
	// lvlx v1,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// clrlwi r9,r11,28
	ctx.r9.u64 = ctx.r11.u32 & 0xF;
	// cmplwi cr6,r9,8
	cr6.Compare<u32>(ctx.r9.u32, 8, xer);
	// bgt cr6,0x82b62c04
	if (cr6.gt) goto loc_82B62C04;
	// rlwinm r7,r10,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lvlx v7,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// rlwinm r8,r10,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lvlx v0,r11,r10
	temp.u32 = ctx.r11.u32 + ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// rlwinm r5,r10,3,0,28
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r3,r10,3,0,28
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// lvlx v11,r11,r7
	temp.u32 = ctx.r11.u32 + ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// rlwinm r7,r10,1,0,30
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lvlx v13,r11,r8
	temp.u32 = ctx.r11.u32 + ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// rlwinm r8,r10,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// add r4,r10,r7
	ctx.r4.u64 = ctx.r10.u64 + ctx.r7.u64;
	// lvlx v6,r11,r5
	temp.u32 = ctx.r11.u32 + ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// add r8,r10,r8
	ctx.r8.u64 = ctx.r10.u64 + ctx.r8.u64;
	// rlwinm r5,r4,1,0,30
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 1) & 0xFFFFFFFE;
	// add r7,r10,r9
	ctx.r7.u64 = ctx.r10.u64 + ctx.r9.u64;
	// subf r4,r10,r3
	ctx.r4.u64 = ctx.r3.u64 - ctx.r10.u64;
	// lvlx v12,r11,r8
	temp.u32 = ctx.r11.u32 + ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v9,r11,r5
	temp.u32 = ctx.r11.u32 + ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,r11,r7
	temp.u32 = ctx.r11.u32 + ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v8,r11,r4
	temp.u32 = ctx.r11.u32 + ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// b 0x82b62cd0
	goto loc_82B62CD0;
loc_82B62C04:
	// li r3,16
	ctx.r3.s64 = 16;
	// lvlx v0,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r10,16
	ctx.r9.s64 = ctx.r10.s64 + 16;
	// lvlx v12,r11,r10
	temp.u32 = ctx.r11.u32 + ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r10,8
	ctx.r8.s64 = ctx.r10.s64 + 8;
	// addi r7,r10,4
	ctx.r7.s64 = ctx.r10.s64 + 4;
	// rlwinm r4,r10,1,0,30
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lvrx v13,r11,r3
	temp.u32 = ctx.r11.u32 + ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// rlwinm r3,r8,1,0,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 1) & 0xFFFFFFFE;
	// lvrx v11,r11,r9
	temp.u32 = ctx.r11.u32 + ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// rlwinm r8,r7,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// vor v7,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)));
	// rlwinm r7,r10,3,0,28
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// vor v0,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8)));
	// addi r5,r10,2
	ctx.r5.s64 = ctx.r10.s64 + 2;
	// lvlx v10,r11,r4
	temp.u32 = ctx.r11.u32 + ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvrx v9,r11,r3
	temp.u32 = ctx.r11.u32 + ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// rlwinm r3,r10,3,0,28
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// rlwinm r5,r5,3,0,28
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 3) & 0xFFFFFFF8;
	// lvrx v6,r11,r8
	temp.u32 = ctx.r11.u32 + ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// lvlx v8,r11,r9
	temp.u32 = ctx.r11.u32 + ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// rlwinm r9,r10,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lvlx v5,r11,r7
	temp.u32 = ctx.r11.u32 + ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// rlwinm r7,r10,1,0,30
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// add r9,r10,r9
	ctx.r9.u64 = ctx.r10.u64 + ctx.r9.u64;
	// vor v13,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v9.u8)));
	// rlwinm r8,r10,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r4,r10,r7
	ctx.r4.u64 = ctx.r10.u64 + ctx.r7.u64;
	// lvrx v4,r11,r5
	temp.u32 = ctx.r11.u32 + ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// add r8,r10,r8
	ctx.r8.u64 = ctx.r10.u64 + ctx.r8.u64;
	// rlwinm r7,r4,1,0,30
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 1) & 0xFFFFFFFE;
	// subf r10,r10,r3
	ctx.r10.u64 = ctx.r3.u64 - ctx.r10.u64;
	// lvlx v12,r11,r9
	temp.u32 = ctx.r11.u32 + ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r9,16
	ctx.r5.s64 = ctx.r9.s64 + 16;
	// addi r4,r8,16
	ctx.r4.s64 = ctx.r8.s64 + 16;
	// addi r3,r7,16
	ctx.r3.s64 = ctx.r7.s64 + 16;
	// lvlx v3,r11,r8
	temp.u32 = ctx.r11.u32 + ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r10,16
	ctx.r9.s64 = ctx.r10.s64 + 16;
	// lvlx v31,r11,r7
	temp.u32 = ctx.r11.u32 + ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v31.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v29,r11,r10
	temp.u32 = ctx.r11.u32 + ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v29.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvrx v11,r11,r5
	temp.u32 = ctx.r11.u32 + ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// lvrx v2,r11,r4
	temp.u32 = ctx.r11.u32 + ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// vor v12,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8)));
	// lvrx v30,r11,r3
	temp.u32 = ctx.r11.u32 + ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v30.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// vor v11,v8,v6
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)ctx.v6.u8)));
	// lvrx v28,r11,r9
	temp.u32 = ctx.r11.u32 + ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v28.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// vor v10,v3,v2
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)ctx.v2.u8)));
	// vor v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)ctx.v30.u8)));
	// vor v8,v29,v28
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)ctx.v28.u8)));
	// vor v6,v5,v4
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)ctx.v4.u8)));
loc_82B62CD0:
	// vavgub v7,v7,v0
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_avg_epu8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// li r8,16
	ctx.r8.s64 = 16;
	// vavgub v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_avg_epu8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)));
	// li r7,32
	ctx.r7.s64 = 32;
	// vavgub v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_avg_epu8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8)));
	// li r5,48
	ctx.r5.s64 = 48;
	// vavgub v12,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_avg_epu8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8)));
	// vavgub v11,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_avg_epu8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v10.u8)));
	// vavgub v10,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_avg_epu8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v9.u8)));
	// vperm v0,v7,v0,v1
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, rex::ppc::simd::PermuteBytes(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v1.u8)));
	// vavgub v9,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_avg_epu8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v8.u8)));
	// vavgub v8,v8,v6
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_avg_epu8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)ctx.v6.u8)));
	// vperm v13,v13,v12,v1
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, rex::ppc::simd::PermuteBytes(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v1.u8)));
	// vperm v12,v11,v10,v1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, rex::ppc::simd::PermuteBytes(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v1.u8)));
	// vperm v11,v9,v8,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, rex::ppc::simd::PermuteBytes(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)ctx.v1.u8)));
	// stvlx v0,0,r6
	ea = ctx.r6.u32;
	rex::ppc::simd::StoreVectorLeft(REX_RAW_ADDR(ea), ea, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// stvlx v13,r6,r8
	ea = ctx.r6.u32 + ctx.r8.u32;
	rex::ppc::simd::StoreVectorLeft(REX_RAW_ADDR(ea), ea, simde_mm_load_si128((simde__m128i*)ctx.v13.u8));
	// stvlx v12,r6,r7
	ea = ctx.r6.u32 + ctx.r7.u32;
	rex::ppc::simd::StoreVectorLeft(REX_RAW_ADDR(ea), ea, simde_mm_load_si128((simde__m128i*)ctx.v12.u8));
	// stvlx v11,r6,r5
	ea = ctx.r6.u32 + ctx.r5.u32;
	rex::ppc::simd::StoreVectorLeft(REX_RAW_ADDR(ea), ea, simde_mm_load_si128((simde__m128i*)ctx.v11.u8));
	// blr 
	return;
}

