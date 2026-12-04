#include "dead_or_alive_4_funcs.113.h"

DEFINE_REX_FUNC(sub_82301D70) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82301D78;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// lbz r11,-14673(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -14673);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x82301da0
	if (!ctx.cr6.eq) goto loc_82301DA0;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lhz r11,-14428(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + -14428);
	// clrlwi r30,r11,24
	ctx.r30.u64 = ctx.r11.u32 & 0xFF;
	// b 0x82301da4
	goto loc_82301DA4;
loc_82301DA0:
	// li r30,1
	ctx.r30.s64 = 1;
loc_82301DA4:
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// addi r11,r11,15168
	ctx.r11.s64 = ctx.r11.s64 + 15168;
	// lbz r10,-14681(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + -14681);
	// addi r8,r11,33
	ctx.r8.s64 = ctx.r11.s64 + 33;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// mulli r9,r10,156
	ctx.r9.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(156));
	// lbzx r7,r9,r8
	ctx.r7.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r8.u32);
	// addi r11,r11,-10128
	ctx.r11.s64 = ctx.r11.s64 + -10128;
	// mulli r5,r7,132
	ctx.r5.s64 = static_cast<i64>(ctx.r7.u64 * static_cast<u64>(132));
	// addi r6,r11,4
	ctx.r6.s64 = ctx.r11.s64 + 4;
	// lwzx r31,r5,r6
	ctx.r31.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r6.u32);
	// beq cr6,0x82301dec
	if (ctx.cr6.eq) goto loc_82301DEC;
	// rlwinm r4,r3,2,0,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwzx r4,r4,r31
	ctx.r4.u64 = REX_LOAD_U32(ctx.r4.u32 + ctx.r31.u32);
	// bl 0x82301ec8
	ctx.lr = 0x82301DEC;
	sub_82301EC8(ctx, base);
loc_82301DEC:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lhz r3,-13972(r11)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r11.u32 + -13972);
	// cmplwi cr6,r3,65535
	ctx.cr6.Compare<u32>(ctx.r3.u32, 65535, ctx.xer);
	// bne cr6,0x82301e10
	if (!ctx.cr6.eq) goto loc_82301E10;
	// addi r11,r29,36
	ctx.r11.s64 = ctx.r29.s64 + 36;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r4,r10,r31
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r31.u32);
	// bl 0x82301ec8
	ctx.lr = 0x82301E10;
	sub_82301EC8(ctx, base);
loc_82301E10:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82309C90) {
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
	// addi r31,r11,27488
	ctx.r31.s64 = ctx.r11.s64 + 27488;
	// lwz r11,1280(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1280);
	// cmpwi cr6,r11,8
	ctx.cr6.Compare<i32>(ctx.r11.s32, 8, ctx.xer);
	// beq cr6,0x82309ccc
	if (ctx.cr6.eq) goto loc_82309CCC;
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
loc_82309CCC:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8276a108
	ctx.lr = 0x82309CD4;
	sub_8276A108(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82309ce4
	if (ctx.cr6.eq) goto loc_82309CE4;
	// li r11,3
	ctx.r11.s64 = 3;
	// stw r11,1280(r31)
	REX_STORE_U32(ctx.r31.u32 + 1280, ctx.r11.u32);
loc_82309CE4:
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

DEFINE_REX_FUNC(sub_8230CB40) {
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
	// lis r11,-31969
	ctx.r11.s64 = -2095120384;
	// lis r10,1
	ctx.r10.s64 = 65536;
	// addi r31,r11,-19232
	ctx.r31.s64 = ctx.r11.s64 + -19232;
	// li r11,1
	ctx.r11.s64 = 1;
	// ori r9,r10,2300
	ctx.r9.u64 = ctx.r10.u64 | 2300;
	// stbx r11,r31,r9
	REX_STORE_U8(ctx.r31.u32 + ctx.r9.u32, ctx.r11.u8);
	// bl 0x8243c3b0
	ctx.lr = 0x8230CB70;
	sub_8243C3B0(ctx, base);
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,-16536
	ctx.r11.s64 = ctx.r11.s64 + -16536;
	// lhz r8,58(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 58);
	// lhz r6,60(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 60);
	// rotlwi r7,r8,16
	ctx.r7.u64 = __builtin_rotateleft32(ctx.r8.u32, 16);
	// or r10,r6,r7
	ctx.r10.u64 = ctx.r6.u64 | ctx.r7.u64;
	// cmplw cr6,r3,r10
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r10.u32, ctx.xer);
	// bge cr6,0x8230cba8
	if (!ctx.cr6.lt) goto loc_8230CBA8;
	// addi r5,r11,62
	ctx.r5.s64 = ctx.r11.s64 + 62;
	// rlwinm r11,r3,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 1) & 0xFFFFFFFE;
	// add r4,r3,r11
	ctx.r4.u64 = ctx.r3.u64 + ctx.r11.u64;
	// rlwinm r11,r4,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// ldx r30,r11,r5
	ctx.r30.u64 = REX_LOAD_U64(ctx.r11.u32 + ctx.r5.u32);
	// b 0x8230cbac
	goto loc_8230CBAC;
loc_8230CBA8:
	// li r30,0
	ctx.r30.s64 = 0;
loc_8230CBAC:
	// std r30,0(r31)
	REX_STORE_U64(ctx.r31.u32 + 0, ctx.r30.u64);
	// bl 0x8243d9b0
	ctx.lr = 0x8230CBB4;
	sub_8243D9B0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r5,16
	ctx.r5.s64 = 16;
	// addi r3,r31,8
	ctx.r3.s64 = ctx.r31.s64 + 8;
	// bl 0x8278ef98
	ctx.lr = 0x8230CBC4;
	sub_8278EF98(ctx, base);
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r3,r11,-32304
	ctx.r3.s64 = ctx.r11.s64 + -32304;
	// bl 0x8242bc58
	ctx.lr = 0x8230CBD4;
	sub_8242BC58(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x8230cbf0
	if (ctx.cr6.eq) goto loc_8230CBF0;
	// addi r11,r3,92
	ctx.r11.s64 = ctx.r3.s64 + 92;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8230cbf0
	if (ctx.cr6.eq) goto loc_8230CBF0;
	// lbz r11,50(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 50);
	// b 0x8230cc70
	goto loc_8230CC70;
loc_8230CBF0:
	// lwz r8,28080(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 28080);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x8230cc74
	if (ctx.cr6.eq) goto loc_8230CC74;
	// addi r10,r31,80
	ctx.r10.s64 = ctx.r31.s64 + 80;
loc_8230CC04:
	// ld r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// cmpld cr6,r30,r9
	ctx.cr6.Compare<u64>(ctx.r30.u64, ctx.r9.u64, ctx.xer);
	// beq cr6,0x8230cc24
	if (ctx.cr6.eq) goto loc_8230CC24;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,56
	ctx.r10.s64 = ctx.r10.s64 + 56;
	// cmplw cr6,r11,r8
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
	// blt cr6,0x8230cc04
	if (ctx.cr6.lt) goto loc_8230CC04;
	// b 0x8230cc74
	goto loc_8230CC74;
loc_8230CC24:
	// mulli r11,r11,56
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(56));
	// addi r10,r31,80
	ctx.r10.s64 = ctx.r31.s64 + 80;
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8230cc74
	if (ctx.cr6.eq) goto loc_8230CC74;
	// ld r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// std r11,0(r31)
	REX_STORE_U64(ctx.r31.u32 + 0, ctx.r11.u64);
	// li r11,0
	ctx.r11.s64 = 0;
	// ld r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r31,80
	ctx.r10.s64 = ctx.r31.s64 + 80;
loc_8230CC4C:
	// ld r7,0(r10)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// cmpld cr6,r9,r7
	ctx.cr6.Compare<u64>(ctx.r9.u64, ctx.r7.u64, ctx.xer);
	// beq cr6,0x8230cc8c
	if (ctx.cr6.eq) goto loc_8230CC8C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,56
	ctx.r10.s64 = ctx.r10.s64 + 56;
	// cmplw cr6,r11,r8
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
	// blt cr6,0x8230cc4c
	if (ctx.cr6.lt) goto loc_8230CC4C;
	// li r11,0
	ctx.r11.s64 = 0;
loc_8230CC6C:
	// lbz r11,54(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 54);
loc_8230CC70:
	// stb r11,72(r31)
	REX_STORE_U8(ctx.r31.u32 + 72, ctx.r11.u8);
loc_8230CC74:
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
loc_8230CC8C:
	// mulli r11,r11,56
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(56));
	// addi r10,r31,80
	ctx.r10.s64 = ctx.r31.s64 + 80;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// b 0x8230cc6c
	goto loc_8230CC6C;
}

DEFINE_REX_FUNC(sub_8232B358) {
	REX_FUNC_PROLOGUE();
	// addi r9,r3,1104
	ctx.r9.s64 = ctx.r3.s64 + 1104;
	// lwz r8,988(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 988);
	// lwz r11,4(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// stb r11,3864(r3)
	REX_STORE_U8(ctx.r3.u32 + 3864, ctx.r11.u8);
	// ble cr6,0x8232b398
	if (!ctx.cr6.gt) goto loc_8232B398;
	// cmplwi cr6,r10,2
	ctx.cr6.Compare<u32>(ctx.r10.u32, 2, ctx.xer);
	// bne cr6,0x8232b38c
	if (!ctx.cr6.eq) goto loc_8232B38C;
	// clrlwi r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	// stb r10,3864(r3)
	REX_STORE_U8(ctx.r3.u32 + 3864, ctx.r10.u8);
	// b 0x8232b398
	goto loc_8232B398;
loc_8232B38C:
	// not r7,r10
	ctx.r7.u64 = ~ctx.r10.u64;
	// clrlwi r6,r7,31
	ctx.r6.u64 = ctx.r7.u32 & 0x1;
	// stb r6,3864(r3)
	REX_STORE_U8(ctx.r3.u32 + 3864, ctx.r6.u8);
loc_8232B398:
	// lhz r5,2(r8)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r8.u32 + 2);
	// li r3,1
	ctx.r3.s64 = 1;
	// lwz r10,988(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 988);
	// extsh r4,r5
	ctx.r4.s64 = ctx.r5.s16;
	// rlwinm r11,r4,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r11,988(r9)
	REX_STORE_U32(ctx.r9.u32 + 988, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8232F8D0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x8232F8D8;
	__savegprlr_14(ctx, base);
	// addi r12,r1,-152
	ctx.r12.s64 = ctx.r1.s64 + -152;
	// bl 0x82a03a40
	ctx.lr = 0x8232F8E0;
	__savefpr_14(ctx, base);
	// stwu r1,-848(r1)
	ea = -848 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r16,r31,1104
	ctx.r16.s64 = ctx.r31.s64 + 1104;
	// li r23,0
	ctx.r23.s64 = 0;
	// lwz r10,2564(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 2564);
	// lwz r11,27120(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 27120);
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x8232f91c
	if (ctx.cr6.eq) goto loc_8232F91C;
	// stw r11,2564(r31)
	REX_STORE_U32(ctx.r31.u32 + 2564, ctx.r11.u32);
	// lwz r11,2568(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2568);
	// stb r23,2572(r31)
	REX_STORE_U8(ctx.r31.u32 + 2572, ctx.r23.u8);
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// stw r9,2568(r31)
	REX_STORE_U32(ctx.r31.u32 + 2568, ctx.r9.u32);
	// b 0x8232f928
	goto loc_8232F928;
loc_8232F91C:
	// lbz r11,2572(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 2572);
	// addi r7,r11,1
	ctx.r7.s64 = ctx.r11.s64 + 1;
	// stb r7,2572(r31)
	REX_STORE_U8(ctx.r31.u32 + 2572, ctx.r7.u8);
loc_8232F928:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r5,2572(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 2572);
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// extsb r3,r5
	ctx.r3.s64 = ctx.r5.s8;
	// lis r27,-31984
	ctx.r27.s64 = -2096103424;
	// lbz r4,6395(r11)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r11.u32 + 6395);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r24,r11,27184
	ctx.r24.s64 = ctx.r11.s64 + 27184;
	// stw r3,160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 160, ctx.r3.u32);
	// cmplwi cr6,r4,1
	ctx.cr6.Compare<u32>(ctx.r4.u32, 1, ctx.xer);
	// stw r24,132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, ctx.r24.u32);
	// bne cr6,0x8232f964
	if (!ctx.cr6.eq) goto loc_8232F964;
	// lbz r11,0(r24)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x8232f978
	if (!ctx.cr6.eq) goto loc_8232F978;
loc_8232F964:
	// lbz r11,-14021(r10)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r10.u32 + -14021);
	// cmplwi cr6,r11,11
	ctx.cr6.Compare<u32>(ctx.r11.u32, 11, ctx.xer);
	// beq cr6,0x8232f978
	if (ctx.cr6.eq) goto loc_8232F978;
	// cmplwi cr6,r11,12
	ctx.cr6.Compare<u32>(ctx.r11.u32, 12, ctx.xer);
	// bne cr6,0x8232f988
	if (!ctx.cr6.eq) goto loc_8232F988;
loc_8232F978:
	// lwz r11,5080(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 5080);
	// mr r26,r23
	ctx.r26.u64 = ctx.r23.u64;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x8232f98c
	if (!ctx.cr6.eq) goto loc_8232F98C;
loc_8232F988:
	// li r26,1
	ctx.r26.s64 = 1;
loc_8232F98C:
	// lwz r10,3812(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// stw r26,208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 208, ctx.r26.u32);
	// lbz r9,26035(r10)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + 26035);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// addi r9,r11,15168
	ctx.r9.s64 = ctx.r11.s64 + 15168;
	// stw r9,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r9.u32);
	// bne cr6,0x8232f9d4
	if (!ctx.cr6.eq) goto loc_8232F9D4;
	// lbz r8,54(r9)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r9.u32 + 54);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x8232f9d4
	if (!ctx.cr6.eq) goto loc_8232F9D4;
	// lhz r11,50(r9)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r9.u32 + 50);
	// cmplwi cr6,r11,59
	ctx.cr6.Compare<u32>(ctx.r11.u32, 59, ctx.xer);
	// beq cr6,0x8232f9cc
	if (ctx.cr6.eq) goto loc_8232F9CC;
	// cmplwi cr6,r11,236
	ctx.cr6.Compare<u32>(ctx.r11.u32, 236, ctx.xer);
	// bne cr6,0x8232f9d4
	if (!ctx.cr6.eq) goto loc_8232F9D4;
loc_8232F9CC:
	// li r11,1
	ctx.r11.s64 = 1;
	// b 0x8232f9d8
	goto loc_8232F9D8;
loc_8232F9D4:
	// mr r11,r23
	ctx.r11.u64 = ctx.r23.u64;
loc_8232F9D8:
	// mr r21,r11
	ctx.r21.u64 = ctx.r11.u64;
	// lbz r7,26063(r10)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r10.u32 + 26063);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// stw r21,216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 216, ctx.r21.u32);
	// bne cr6,0x8232fa10
	if (!ctx.cr6.eq) goto loc_8232FA10;
	// lbz r6,210(r9)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r9.u32 + 210);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x8232fa10
	if (!ctx.cr6.eq) goto loc_8232FA10;
	// lhz r11,206(r9)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r9.u32 + 206);
	// cmplwi cr6,r11,59
	ctx.cr6.Compare<u32>(ctx.r11.u32, 59, ctx.xer);
	// beq cr6,0x8232fa0c
	if (ctx.cr6.eq) goto loc_8232FA0C;
	// cmplwi cr6,r11,236
	ctx.cr6.Compare<u32>(ctx.r11.u32, 236, ctx.xer);
	// bne cr6,0x8232fa10
	if (!ctx.cr6.eq) goto loc_8232FA10;
loc_8232FA0C:
	// li r23,1
	ctx.r23.s64 = 1;
loc_8232FA10:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lbz r5,3843(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 3843);
	// lis r9,-32232
	ctx.r9.s64 = -2112356352;
	// stw r23,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r23.u32);
	// addi r17,r11,31372
	ctx.r17.s64 = ctx.r11.s64 + 31372;
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// addi r20,r11,-32604
	ctx.r20.s64 = ctx.r11.s64 + -32604;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f18,-11580(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -11580);
	ctx.f18.f64 = f64(temp.f32);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// addi r14,r11,-6380
	ctx.r14.s64 = ctx.r11.s64 + -6380;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// lfs f27,1116(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 1116);
	ctx.f27.f64 = f64(temp.f32);
	// addi r8,r11,-3464
	ctx.r8.s64 = ctx.r11.s64 + -3464;
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f25,11148(r14)
	temp.u32 = REX_LOAD_U32(ctx.r14.u32 + 11148);
	ctx.f25.f64 = f64(temp.f32);
	// addi r7,r11,29316
	ctx.r7.s64 = ctx.r11.s64 + 29316;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f21,36(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 36);
	ctx.f21.f64 = f64(temp.f32);
	// stw r8,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r8.u32);
	// addi r6,r11,-400
	ctx.r6.s64 = ctx.r11.s64 + -400;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lfs f26,-1152(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -1152);
	ctx.f26.f64 = f64(temp.f32);
	// stw r7,120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, ctx.r7.u32);
	// addi r22,r11,25856
	ctx.r22.s64 = ctx.r11.s64 + 25856;
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// lfs f16,0(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 0);
	ctx.f16.f64 = f64(temp.f32);
	// stw r6,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r6.u32);
	// addi r19,r11,-12016
	ctx.r19.s64 = ctx.r11.s64 + -12016;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stw r22,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r22.u32);
	// addi r18,r11,-3392
	ctx.r18.s64 = ctx.r11.s64 + -3392;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// stw r19,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r19.u32);
	// addi r15,r11,30928
	ctx.r15.s64 = ctx.r11.s64 + 30928;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r4,r11,10552
	ctx.r4.s64 = ctx.r11.s64 + 10552;
	// stw r4,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r4.u32);
	// beq cr6,0x82330820
	if (ctx.cr6.eq) goto loc_82330820;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8231c1c0
	ctx.lr = 0x8232FAB8;
	sub_8231C1C0(ctx, base);
	// li r9,1
	ctx.r9.s64 = 1;
	// li r5,0
	ctx.r5.s64 = 0;
	// stb r9,3838(r31)
	REX_STORE_U8(ctx.r31.u32 + 3838, ctx.r9.u8);
	// stb r9,3837(r31)
	REX_STORE_U8(ctx.r31.u32 + 3837, ctx.r9.u8);
	// stb r9,3847(r31)
	REX_STORE_U8(ctx.r31.u32 + 3847, ctx.r9.u8);
	// stb r9,3848(r31)
	REX_STORE_U8(ctx.r31.u32 + 3848, ctx.r9.u8);
	// stb r9,3850(r31)
	REX_STORE_U8(ctx.r31.u32 + 3850, ctx.r9.u8);
	// stb r5,3845(r31)
	REX_STORE_U8(ctx.r31.u32 + 3845, ctx.r5.u8);
	// stb r5,3628(r31)
	REX_STORE_U8(ctx.r31.u32 + 3628, ctx.r5.u8);
	// stb r9,3630(r31)
	REX_STORE_U8(ctx.r31.u32 + 3630, ctx.r9.u8);
	// stb r9,3849(r31)
	REX_STORE_U8(ctx.r31.u32 + 3849, ctx.r9.u8);
	// stb r5,3846(r31)
	REX_STORE_U8(ctx.r31.u32 + 3846, ctx.r5.u8);
	// stb r5,3629(r31)
	REX_STORE_U8(ctx.r31.u32 + 3629, ctx.r5.u8);
	// stb r5,3632(r31)
	REX_STORE_U8(ctx.r31.u32 + 3632, ctx.r5.u8);
	// lbz r3,0(r24)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// cmplwi cr6,r3,1
	ctx.cr6.Compare<u32>(ctx.r3.u32, 1, ctx.xer);
	// beq cr6,0x8232fb04
	if (ctx.cr6.eq) goto loc_8232FB04;
	// stb r9,3631(r31)
	REX_STORE_U8(ctx.r31.u32 + 3631, ctx.r9.u8);
	// stb r9,3629(r31)
	REX_STORE_U8(ctx.r31.u32 + 3629, ctx.r9.u8);
loc_8232FB04:
	// stb r5,2573(r31)
	REX_STORE_U8(ctx.r31.u32 + 2573, ctx.r5.u8);
	// li r30,-1
	ctx.r30.s64 = -1;
	// lbz r11,995(r16)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r16.u32 + 995);
	// stb r11,996(r16)
	REX_STORE_U8(ctx.r16.u32 + 996, ctx.r11.u8);
	// lbz r10,3862(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 3862);
	// stw r30,980(r16)
	REX_STORE_U32(ctx.r16.u32 + 980, ctx.r30.u32);
	// stb r10,995(r16)
	REX_STORE_U8(ctx.r16.u32 + 995, ctx.r10.u8);
	// lbz r8,0(r24)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x8232fb40
	if (ctx.cr6.eq) goto loc_8232FB40;
	// lhz r11,8(r24)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r24.u32 + 8);
	// rlwinm r7,r11,0,28,28
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x8;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// bne cr6,0x8232fb44
	if (!ctx.cr6.eq) goto loc_8232FB44;
loc_8232FB40:
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
loc_8232FB44:
	// addi r6,r11,1
	ctx.r6.s64 = ctx.r11.s64 + 1;
	// stw r5,168(r16)
	REX_STORE_U32(ctx.r16.u32 + 168, ctx.r5.u32);
	// stw r5,144(r16)
	REX_STORE_U32(ctx.r16.u32 + 144, ctx.r5.u32);
	// stw r30,136(r16)
	REX_STORE_U32(ctx.r16.u32 + 136, ctx.r30.u32);
	// stw r5,112(r16)
	REX_STORE_U32(ctx.r16.u32 + 112, ctx.r5.u32);
	// stw r6,984(r16)
	REX_STORE_U32(ctx.r16.u32 + 984, ctx.r6.u32);
	// stw r5,364(r16)
	REX_STORE_U32(ctx.r16.u32 + 364, ctx.r5.u32);
	// stw r5,340(r16)
	REX_STORE_U32(ctx.r16.u32 + 340, ctx.r5.u32);
	// stw r30,332(r16)
	REX_STORE_U32(ctx.r16.u32 + 332, ctx.r30.u32);
	// stw r5,308(r16)
	REX_STORE_U32(ctx.r16.u32 + 308, ctx.r5.u32);
	// stw r5,116(r16)
	REX_STORE_U32(ctx.r16.u32 + 116, ctx.r5.u32);
	// stw r5,312(r16)
	REX_STORE_U32(ctx.r16.u32 + 312, ctx.r5.u32);
	// stw r5,508(r16)
	REX_STORE_U32(ctx.r16.u32 + 508, ctx.r5.u32);
	// stw r5,504(r16)
	REX_STORE_U32(ctx.r16.u32 + 504, ctx.r5.u32);
	// stw r30,496(r16)
	REX_STORE_U32(ctx.r16.u32 + 496, ctx.r30.u32);
	// stw r5,476(r16)
	REX_STORE_U32(ctx.r16.u32 + 476, ctx.r5.u32);
	// stw r5,652(r16)
	REX_STORE_U32(ctx.r16.u32 + 652, ctx.r5.u32);
	// stw r5,648(r16)
	REX_STORE_U32(ctx.r16.u32 + 648, ctx.r5.u32);
	// stw r30,640(r16)
	REX_STORE_U32(ctx.r16.u32 + 640, ctx.r30.u32);
	// stw r5,620(r16)
	REX_STORE_U32(ctx.r16.u32 + 620, ctx.r5.u32);
	// lwz r11,3820(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x8232fbc4
	if (ctx.cr6.gt) goto loc_8232FBC4;
	// mulli r10,r11,4336
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r10,r10,r19
	ctx.r10.u64 = ctx.r10.u64 + ctx.r19.u64;
	// lbz r4,3836(r10)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r10.u32 + 3836);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x8232fbc4
	if (ctx.cr6.eq) goto loc_8232FBC4;
	// lbz r10,3839(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 3839);
	// cmpwi cr6,r10,8
	ctx.cr6.Compare<i32>(ctx.r10.s32, 8, ctx.xer);
	// bne cr6,0x8232fbc4
	if (!ctx.cr6.eq) goto loc_8232FBC4;
	// stb r5,3849(r31)
	REX_STORE_U8(ctx.r31.u32 + 3849, ctx.r5.u8);
loc_8232FBC4:
	// lis r3,0
	ctx.r3.s64 = 0;
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// ori r25,r3,56912
	ctx.r25.u64 = ctx.r3.u64 | 56912;
	// bgt cr6,0x8232fd0c
	if (ctx.cr6.gt) goto loc_8232FD0C;
	// mulli r10,r11,4336
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r10,r10,r19
	ctx.r10.u64 = ctx.r10.u64 + ctx.r19.u64;
	// lbz r8,3836(r10)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r10.u32 + 3836);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x8232fbf4
	if (ctx.cr6.eq) goto loc_8232FBF4;
	// lbz r10,3839(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 3839);
	// cmpwi cr6,r10,8
	ctx.cr6.Compare<i32>(ctx.r10.s32, 8, ctx.xer);
	// beq cr6,0x8232fc1c
	if (ctx.cr6.eq) goto loc_8232FC1C;
loc_8232FBF4:
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x8232fd0c
	if (ctx.cr6.gt) goto loc_8232FD0C;
	// mulli r11,r11,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r11,r11,r19
	ctx.r11.u64 = ctx.r11.u64 + ctx.r19.u64;
	// lbz r7,3836(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x8232fd0c
	if (ctx.cr6.eq) goto loc_8232FD0C;
	// lbz r11,3839(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// cmpwi cr6,r11,20
	ctx.cr6.Compare<i32>(ctx.r11.s32, 20, ctx.xer);
	// bne cr6,0x8232fd0c
	if (!ctx.cr6.eq) goto loc_8232FD0C;
loc_8232FC1C:
	// lwz r6,92(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// li r10,26192
	ctx.r10.s64 = 26192;
	// stb r9,3846(r31)
	REX_STORE_U8(ctx.r31.u32 + 3846, ctx.r9.u8);
loc_8232FC28:
	// mr r11,r6
	ctx.r11.u64 = ctx.r6.u64;
	// li r7,15
	ctx.r7.s64 = 15;
loc_8232FC30:
	// li r8,16
	ctx.r8.s64 = 16;
loc_8232FC34:
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// addi r8,r8,-1
	ctx.r8.s64 = ctx.r8.s64 + -1;
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// add r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 + ctx.r10.u64;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// addi r9,r9,-16
	ctx.r9.s64 = ctx.r9.s64 + -16;
	// stw r4,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r4.u32);
	// lwz r3,4(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r3,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r3.u32);
	// lwz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r4,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r4.u32);
	// lwz r3,12(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r3,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r3.u32);
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// add r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 + ctx.r10.u64;
	// stw r4,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r4.u32);
	// lwz r3,4(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r3,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r3.u32);
	// lwz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r4,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r4.u32);
	// lwz r3,12(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r3,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r3.u32);
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// add r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 + ctx.r10.u64;
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// stw r4,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r4.u32);
	// lwz r3,4(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r3,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r3.u32);
	// lwz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r4,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r4.u32);
	// lwz r3,12(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r3,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r3.u32);
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// add r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 + ctx.r10.u64;
	// addi r10,r10,64
	ctx.r10.s64 = ctx.r10.s64 + 64;
	// addi r9,r9,32
	ctx.r9.s64 = ctx.r9.s64 + 32;
	// stw r4,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r4.u32);
	// lwz r3,4(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r3,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r3.u32);
	// lwz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r4,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r4.u32);
	// lwz r3,12(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r3,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r3.u32);
	// bne cr6,0x8232fc34
	if (!ctx.cr6.eq) goto loc_8232FC34;
	// addi r7,r7,-1
	ctx.r7.s64 = ctx.r7.s64 + -1;
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// bne cr6,0x8232fc30
	if (!ctx.cr6.eq) goto loc_8232FC30;
	// addi r6,r6,512
	ctx.r6.s64 = ctx.r6.s64 + 512;
	// cmpw cr6,r10,r25
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r25.s32, ctx.xer);
	// blt cr6,0x8232fc28
	if (ctx.cr6.lt) goto loc_8232FC28;
loc_8232FD0C:
	// lwz r8,4(r17)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r17.u32 + 4);
	// lwz r7,-4(r17)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r17.u32 + -4);
	// addi r11,r8,-1
	ctx.r11.s64 = ctx.r8.s64 + -1;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x8232fd54
	if (ctx.cr6.lt) goto loc_8232FD54;
	// mr r8,r11
	ctx.r8.u64 = ctx.r11.u64;
	// mr r9,r18
	ctx.r9.u64 = ctx.r18.u64;
	// rlwinm r10,r11,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// add r10,r10,r7
	ctx.r10.u64 = ctx.r10.u64 + ctx.r7.u64;
	// stw r8,4(r17)
	REX_STORE_U32(ctx.r17.u32 + 4, ctx.r8.u32);
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8232FD40:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8232fd40
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8232FD40;
loc_8232FD54:
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8232FD64:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8232fd64
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8232FD64;
	// addi r28,r16,704
	ctx.r28.s64 = ctx.r16.s64 + 704;
	// li r9,8
	ctx.r9.s64 = 8;
	// mr r11,r18
	ctx.r11.u64 = ctx.r18.u64;
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8232FD8C:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8232fd8c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8232FD8C;
	// lwz r11,0(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 0);
	// stw r28,80(r16)
	REX_STORE_U32(ctx.r16.u32 + 80, ctx.r28.u32);
	// cmpw cr6,r8,r11
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r11.s32, ctx.xer);
	// stw r28,276(r16)
	REX_STORE_U32(ctx.r16.u32 + 276, ctx.r28.u32);
	// beq cr6,0x8232fde4
	if (ctx.cr6.eq) goto loc_8232FDE4;
	// rlwinm r11,r8,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 6) & 0xFFFFFFC0;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8232FDC8:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8232fdc8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8232FDC8;
	// addi r11,r8,1
	ctx.r11.s64 = ctx.r8.s64 + 1;
	// stw r11,4(r17)
	REX_STORE_U32(ctx.r17.u32 + 4, ctx.r11.u32);
loc_8232FDE4:
	// stb r5,3632(r31)
	REX_STORE_U8(ctx.r31.u32 + 3632, ctx.r5.u8);
	// stfs f18,968(r16)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f18.f64);
	REX_STORE_U32(ctx.r16.u32 + 968, temp.u32);
	// stb r5,1001(r16)
	REX_STORE_U8(ctx.r16.u32 + 1001, ctx.r5.u8);
	// stw r5,976(r16)
	REX_STORE_U32(ctx.r16.u32 + 976, ctx.r5.u32);
	// stb r5,994(r16)
	REX_STORE_U8(ctx.r16.u32 + 994, ctx.r5.u8);
	// lwz r11,3820(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x8232fe38
	if (ctx.cr6.gt) goto loc_8232FE38;
	// mulli r10,r11,4336
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r10,r10,r19
	ctx.r10.u64 = ctx.r10.u64 + ctx.r19.u64;
	// lbz r8,3836(r10)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r10.u32 + 3836);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x8232fe38
	if (ctx.cr6.eq) goto loc_8232FE38;
	// lbz r10,3839(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 3839);
	// cmpwi cr6,r10,20
	ctx.cr6.Compare<i32>(ctx.r10.s32, 20, ctx.xer);
	// bne cr6,0x8232fe38
	if (!ctx.cr6.eq) goto loc_8232FE38;
	// lbz r6,3862(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 3862);
	// lbz r11,3864(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 3864);
	// xor r4,r11,r6
	ctx.r4.u64 = ctx.r11.u64 ^ ctx.r6.u64;
	// stb r4,994(r16)
	REX_STORE_U8(ctx.r16.u32 + 994, ctx.r4.u8);
	// b 0x8232fe98
	goto loc_8232FE98;
loc_8232FE38:
	// lbz r10,2562(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 2562);
	// cmplwi cr6,r10,128
	ctx.cr6.Compare<u32>(ctx.r10.u32, 128, ctx.xer);
	// bge cr6,0x8232fe80
	if (!ctx.cr6.lt) goto loc_8232FE80;
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x8232fe6c
	if (ctx.cr6.gt) goto loc_8232FE6C;
	// mulli r11,r11,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r11,r11,r19
	ctx.r11.u64 = ctx.r11.u64 + ctx.r19.u64;
	// lbz r9,3836(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8232fe6c
	if (ctx.cr6.eq) goto loc_8232FE6C;
	// lbz r11,3839(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// cmpwi cr6,r11,8
	ctx.cr6.Compare<i32>(ctx.r11.s32, 8, ctx.xer);
	// beq cr6,0x8232fe80
	if (ctx.cr6.eq) goto loc_8232FE80;
loc_8232FE6C:
	// lbz r8,2498(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 2498);
	// stb r8,994(r16)
	REX_STORE_U8(ctx.r16.u32 + 994, ctx.r8.u8);
	// lbz r7,2499(r31)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r31.u32 + 2499);
	// extsb r11,r7
	ctx.r11.s64 = ctx.r7.s8;
	// b 0x8232fe94
	goto loc_8232FE94;
loc_8232FE80:
	// bl 0x8231f290
	ctx.lr = 0x8232FE84;
	sub_8231F290(ctx, base);
	// clrlwi r5,r3,31
	ctx.r5.u64 = ctx.r3.u32 & 0x1;
	// stb r5,994(r16)
	REX_STORE_U8(ctx.r16.u32 + 994, ctx.r5.u8);
	// bl 0x8231f290
	ctx.lr = 0x8232FE90;
	sub_8231F290(ctx, base);
	// clrlwi r11,r3,31
	ctx.r11.u64 = ctx.r3.u32 & 0x1;
loc_8232FE94:
	// stb r11,3864(r31)
	REX_STORE_U8(ctx.r31.u32 + 3864, ctx.r11.u8);
loc_8232FE98:
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// fmr f3,f27
	ctx.fpscr.DisableFlushMode();
	ctx.f3.f64 = ctx.f27.f64;
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// bne cr6,0x8232fee0
	if (!ctx.cr6.eq) goto loc_8232FEE0;
	// lwz r11,0(r22)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r22.u32 + 0);
	// lwz r10,88(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r9,44(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lfs f31,4(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 4);
	ctx.f31.f64 = f64(temp.f32);
	// lfs f30,12(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 12);
	ctx.f30.f64 = f64(temp.f32);
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// stfs f31,144(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, temp.u32);
	// fmr f2,f30
	ctx.f2.f64 = ctx.f30.f64;
	// stfs f30,152(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 152, temp.u32);
	// lwz r11,26288(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 26288);
	// addi r29,r11,16384
	ctx.r29.s64 = ctx.r11.s64 + 16384;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// b 0x8232ff18
	goto loc_8232FF18;
loc_8232FEE0:
	// lwz r11,88(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lfs f31,160(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 160);
	ctx.f31.f64 = f64(temp.f32);
	// lfs f30,168(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 168);
	ctx.f30.f64 = f64(temp.f32);
	// lwz r11,0(r22)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r22.u32 + 0);
	// stfs f31,144(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, temp.u32);
	// fmr f2,f30
	ctx.f2.f64 = ctx.f30.f64;
	// stfs f30,152(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 152, temp.u32);
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// lwz r8,44(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r11,26288(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 26288);
	// addis r29,r11,1
	ctx.r29.s64 = ctx.r11.s64 + 65536;
	// addi r29,r29,-16384
	ctx.r29.s64 = ctx.r29.s64 + -16384;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_8232FF18:
	// bctrl 
	ctx.lr = 0x8232FF1C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// lwz r10,4(r17)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r17.u32 + 4);
	// addi r7,r31,2432
	ctx.r7.s64 = ctx.r31.s64 + 2432;
	// stfs f1,148(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f1.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 148, temp.u32);
	// stw r29,2448(r31)
	REX_STORE_U32(ctx.r31.u32 + 2448, ctx.r29.u32);
	// addi r9,r10,-1
	ctx.r9.s64 = ctx.r10.s64 + -1;
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// lwz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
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
	// blt cr6,0x8232ff90
	if (ctx.cr6.lt) goto loc_8232FF90;
	// lwz r11,-4(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + -4);
	// rlwinm r10,r9,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 6) & 0xFFFFFFC0;
	// stw r9,4(r17)
	REX_STORE_U32(ctx.r17.u32 + 4, ctx.r9.u32);
	// li r9,8
	ctx.r9.s64 = 8;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// mr r11,r18
	ctx.r11.u64 = ctx.r18.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8232FF7C:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8232ff7c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8232FF7C;
loc_8232FF90:
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8232FFA0:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8232ffa0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8232FFA0;
	// addi r3,r1,416
	ctx.r3.s64 = ctx.r1.s64 + 416;
	// fmr f2,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f1.f64;
	// fmr f3,f30
	ctx.f3.f64 = ctx.f30.f64;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x8279b9e0
	ctx.lr = 0x8232FFC8;
	sub_8279B9E0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r5,r18
	ctx.r5.u64 = ctx.r18.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x8279b4f0
	ctx.lr = 0x8232FFD8;
	sub_8279B4F0(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82322438
	ctx.lr = 0x8232FFE0;
	sub_82322438(ctx, base);
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
	// mr r11,r18
	ctx.r11.u64 = ctx.r18.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8232FFF0:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8232fff0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8232FFF0;
	// lwz r8,4(r17)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r17.u32 + 4);
	// lwz r11,0(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 0);
	// stw r28,80(r16)
	REX_STORE_U32(ctx.r16.u32 + 80, ctx.r28.u32);
	// cmpw cr6,r8,r11
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r11.s32, ctx.xer);
	// stw r28,276(r16)
	REX_STORE_U32(ctx.r16.u32 + 276, ctx.r28.u32);
	// beq cr6,0x82330050
	if (ctx.cr6.eq) goto loc_82330050;
	// lwz r11,-4(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + -4);
	// rlwinm r10,r8,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 6) & 0xFFFFFFC0;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82330034:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82330034
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82330034;
	// addi r11,r8,1
	ctx.r11.s64 = ctx.r8.s64 + 1;
	// stw r11,4(r17)
	REX_STORE_U32(ctx.r17.u32 + 4, ctx.r11.u32);
loc_82330050:
	// cmpwi cr6,r26,0
	ctx.cr6.Compare<i32>(ctx.r26.s32, 0, ctx.xer);
	// li r26,1
	ctx.r26.s64 = 1;
	// stw r26,976(r16)
	REX_STORE_U32(ctx.r16.u32 + 976, ctx.r26.u32);
	// beq cr6,0x82330064
	if (ctx.cr6.eq) goto loc_82330064;
	// stfs f16,2492(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f16.f64);
	REX_STORE_U32(ctx.r31.u32 + 2492, temp.u32);
loc_82330064:
	// lfs f0,2492(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 2492);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f18
	ctx.cr6.Compare(ctx.f0.f64, ctx.f18.f64);
	// bso cr6,0x82330074
	if (ctx.cr6.so) goto loc_82330074;
	// ble cr6,0x8233007c
	if (!ctx.cr6.gt) goto loc_8233007C;
loc_82330074:
	// fcmpu cr6,f0,f16
	ctx.cr6.Compare(ctx.f0.f64, ctx.f16.f64);
	// ble cr6,0x82330080
	if (!ctx.cr6.gt) goto loc_82330080;
loc_8233007C:
	// stfs f16,2492(r31)
	temp.f32 = f32(ctx.f16.f64);
	REX_STORE_U32(ctx.r31.u32 + 2492, temp.u32);
loc_82330080:
	// lwz r11,5080(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 5080);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// beq cr6,0x823300c8
	if (ctx.cr6.eq) goto loc_823300C8;
	// lwz r8,2484(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 2484);
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// beq cr6,0x823300c0
	if (ctx.cr6.eq) goto loc_823300C0;
	// lbz r7,3788(r31)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r31.u32 + 3788);
	// cmplwi cr6,r7,18
	ctx.cr6.Compare<u32>(ctx.r7.u32, 18, ctx.xer);
	// bne cr6,0x823300c0
	if (!ctx.cr6.eq) goto loc_823300C0;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// lfs f0,2492(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 2492);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f16
	ctx.cr6.Compare(ctx.f0.f64, ctx.f16.f64);
	// stfs f0,-29508(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -29508, temp.u32);
	// bge cr6,0x823300c8
	if (!ctx.cr6.lt) goto loc_823300C8;
	// li r5,1
	ctx.r5.s64 = 1;
	// b 0x823300d0
	goto loc_823300D0;
loc_823300C0:
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// stfs f16,-29508(r11)
	temp.f32 = f32(ctx.f16.f64);
	REX_STORE_U32(ctx.r11.u32 + -29508, temp.u32);
loc_823300C8:
	// li r26,0
	ctx.r26.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
loc_823300D0:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r11,31432(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 31432);
	// lwz r3,276(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 276);
	// bl 0x82966fd8
	ctx.lr = 0x823300E4;
	sub_82966FD8(ctx, base);
	// lis r10,-32028
	ctx.r10.s64 = -2098987008;
	// lwz r11,3820(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// addi r28,r10,-872
	ctx.r28.s64 = ctx.r10.s64 + -872;
	// lis r10,-32028
	ctx.r10.s64 = -2098987008;
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// addi r27,r10,-864
	ctx.r27.s64 = ctx.r10.s64 + -864;
	// bgt cr6,0x8233021c
	if (ctx.cr6.gt) goto loc_8233021C;
	// mulli r10,r11,4336
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r10,r10,r19
	ctx.r10.u64 = ctx.r10.u64 + ctx.r19.u64;
	// lbz r6,3836(r10)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r10.u32 + 3836);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x823301c8
	if (ctx.cr6.eq) goto loc_823301C8;
	// lbz r10,3839(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 3839);
	// cmpwi cr6,r10,8
	ctx.cr6.Compare<i32>(ctx.r10.s32, 8, ctx.xer);
	// bne cr6,0x823301c8
	if (!ctx.cr6.eq) goto loc_823301C8;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// li r29,0
	ctx.r29.s64 = 0;
	// lwz r11,-5104(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -5104);
	// lwz r5,472(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 472);
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// beq cr6,0x82330148
	if (ctx.cr6.eq) goto loc_82330148;
	// bl 0x8243c3b0
	ctx.lr = 0x8233013C;
	sub_8243C3B0(ctx, base);
	// cmpwi cr6,r3,-1
	ctx.cr6.Compare<i32>(ctx.r3.s32, -1, ctx.xer);
	// li r9,16384
	ctx.r9.s64 = 16384;
	// beq cr6,0x8233014c
	if (ctx.cr6.eq) goto loc_8233014C;
loc_82330148:
	// li r9,0
	ctx.r9.s64 = 0;
loc_8233014C:
	// lwz r10,3812(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// lhz r11,26032(r10)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + 26032);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// addi r4,r11,-17381
	ctx.r4.s64 = ctx.r11.s64 + -17381;
	// cmplwi cr6,r4,1
	ctx.cr6.Compare<u32>(ctx.r4.u32, 1, ctx.xer);
	// bgt cr6,0x82330170
	if (ctx.cr6.gt) goto loc_82330170;
	// li r30,0
	ctx.r30.s64 = 0;
	// li r29,1
	ctx.r29.s64 = 1;
	// b 0x82330174
	goto loc_82330174;
loc_82330170:
	// lwz r30,160(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 160);
loc_82330174:
	// lhz r11,26060(r10)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + 26060);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// addi r3,r11,-17381
	ctx.r3.s64 = ctx.r11.s64 + -17381;
	// cmplwi cr6,r3,1
	ctx.cr6.Compare<u32>(ctx.r3.u32, 1, ctx.xer);
	// bgt cr6,0x8233019c
	if (ctx.cr6.gt) goto loc_8233019C;
	// li r30,1
	ctx.r30.s64 = 1;
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// addi r29,r11,-22920
	ctx.r29.s64 = ctx.r11.s64 + -22920;
	// stw r30,2468(r31)
	REX_STORE_U32(ctx.r31.u32 + 2468, ctx.r30.u32);
	// b 0x823302d0
	goto loc_823302D0;
loc_8233019C:
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// beq cr6,0x823301b4
	if (ctx.cr6.eq) goto loc_823301B4;
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// stw r30,2468(r31)
	REX_STORE_U32(ctx.r31.u32 + 2468, ctx.r30.u32);
	// addi r29,r11,-22920
	ctx.r29.s64 = ctx.r11.s64 + -22920;
	// b 0x823302d0
	goto loc_823302D0;
loc_823301B4:
	// lwz r30,2464(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 2464);
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// addi r29,r11,-22920
	ctx.r29.s64 = ctx.r11.s64 + -22920;
	// stw r30,2468(r31)
	REX_STORE_U32(ctx.r31.u32 + 2468, ctx.r30.u32);
	// b 0x823302d0
	goto loc_823302D0;
loc_823301C8:
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x8233021c
	if (ctx.cr6.gt) goto loc_8233021C;
	// mulli r11,r11,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r11,r11,r19
	ctx.r11.u64 = ctx.r11.u64 + ctx.r19.u64;
	// lbz r10,3836(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8233021c
	if (ctx.cr6.eq) goto loc_8233021C;
	// lbz r11,3839(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// cmpwi cr6,r11,20
	ctx.cr6.Compare<i32>(ctx.r11.s32, 20, ctx.xer);
	// bne cr6,0x8233021c
	if (!ctx.cr6.eq) goto loc_8233021C;
	// lwz r11,2576(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2576);
	// lis r10,-32028
	ctx.r10.s64 = -2098987008;
	// stw r30,2468(r31)
	REX_STORE_U32(ctx.r31.u32 + 2468, ctx.r30.u32);
	// srawi r9,r11,1
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1) != 0);
	ctx.r9.s64 = ctx.r11.s32 >> 1;
	// addi r10,r10,-800
	ctx.r10.s64 = ctx.r10.s64 + -800;
	// addze r8,r9
	temp.s64 = ctx.r9.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r9.u32;
	ctx.r8.s64 = temp.s64;
	// rlwinm r7,r8,1,0,30
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 1) & 0xFFFFFFFE;
	// subf r6,r7,r11
	ctx.r6.u64 = ctx.r11.u64 - ctx.r7.u64;
	// rlwinm r11,r6,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r29,r11,r10
	ctx.r29.u64 = ctx.r11.u64 + ctx.r10.u64;
	// b 0x823302d0
	goto loc_823302D0;
loc_8233021C:
	// lwz r11,2464(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2464);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bge cr6,0x8233024c
	if (!ctx.cr6.lt) goto loc_8233024C;
	// stw r11,2468(r31)
	REX_STORE_U32(ctx.r31.u32 + 2468, ctx.r11.u32);
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
	// lbz r5,0(r24)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// bne cr6,0x82330244
	if (!ctx.cr6.eq) goto loc_82330244;
	// mr r29,r27
	ctx.r29.u64 = ctx.r27.u64;
	// b 0x823302d0
	goto loc_823302D0;
loc_82330244:
	// mr r29,r28
	ctx.r29.u64 = ctx.r28.u64;
	// b 0x823302d0
	goto loc_823302D0;
loc_8233024C:
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// blt cr6,0x8233029c
	if (ctx.cr6.lt) goto loc_8233029C;
	// bl 0x8231f290
	ctx.lr = 0x82330258;
	sub_8231F290(ctx, base);
	// srawi r4,r3,1
	ctx.xer.ca = (ctx.r3.s32 < 0) & ((ctx.r3.u32 & 0x1) != 0);
	ctx.r4.s64 = ctx.r3.s32 >> 1;
	// addze r11,r4
	temp.s64 = ctx.r4.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r4.u32;
	ctx.r11.s64 = temp.s64;
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// subf r30,r10,r3
	ctx.r30.u64 = ctx.r3.u64 - ctx.r10.u64;
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// stw r30,2468(r31)
	REX_STORE_U32(ctx.r31.u32 + 2468, ctx.r30.u32);
	// bge cr6,0x82330288
	if (!ctx.cr6.lt) goto loc_82330288;
	// lbz r9,0(r24)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// bne cr6,0x82330244
	if (!ctx.cr6.eq) goto loc_82330244;
	// mr r29,r27
	ctx.r29.u64 = ctx.r27.u64;
	// b 0x823302d0
	goto loc_823302D0;
loc_82330288:
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// rlwinm r10,r30,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 3) & 0xFFFFFFF8;
	// addi r11,r11,-856
	ctx.r11.s64 = ctx.r11.s64 + -856;
	// add r29,r10,r11
	ctx.r29.u64 = ctx.r10.u64 + ctx.r11.u64;
	// b 0x823302d0
	goto loc_823302D0;
loc_8233029C:
	// lis r8,21845
	ctx.r8.s64 = 1431633920;
	// stw r11,2468(r31)
	REX_STORE_U32(ctx.r31.u32 + 2468, ctx.r11.u32);
	// lis r10,-32028
	ctx.r10.s64 = -2098987008;
	// ori r7,r8,21846
	ctx.r7.u64 = ctx.r8.u64 | 21846;
	// addi r9,r10,-856
	ctx.r9.s64 = ctx.r10.s64 + -856;
	// mulhw r10,r11,r7
	ctx.r10.s64 = (static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r7.s32)) >> 32;
	// rlwinm r8,r10,1,31,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0x1;
	// add r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 + ctx.r8.u64;
	// rlwinm r8,r10,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// add r6,r10,r8
	ctx.r6.u64 = ctx.r10.u64 + ctx.r8.u64;
	// subf r30,r6,r11
	ctx.r30.u64 = ctx.r11.u64 - ctx.r6.u64;
	// rlwinm r11,r30,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 3) & 0xFFFFFFF8;
	// add r29,r11,r9
	ctx.r29.u64 = ctx.r11.u64 + ctx.r9.u64;
loc_823302D0:
	// lwz r11,3820(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x823303d4
	if (ctx.cr6.gt) goto loc_823303D4;
	// mulli r10,r11,4336
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r10,r10,r19
	ctx.r10.u64 = ctx.r10.u64 + ctx.r19.u64;
	// lbz r5,3836(r10)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r10.u32 + 3836);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x82330328
	if (ctx.cr6.eq) goto loc_82330328;
	// lbz r10,3839(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 3839);
	// cmpwi cr6,r10,8
	ctx.cr6.Compare<i32>(ctx.r10.s32, 8, ctx.xer);
	// bne cr6,0x82330328
	if (!ctx.cr6.eq) goto loc_82330328;
	// bl 0x8231f290
	ctx.lr = 0x82330300;
	sub_8231F290(ctx, base);
	// lis r4,-28087
	ctx.r4.s64 = -1840709632;
	// ori r11,r4,9363
	ctx.r11.u64 = ctx.r4.u64 | 9363;
	// mulhw r11,r3,r11
	ctx.r11.s64 = (static_cast<i64>(ctx.r3.s32) * static_cast<i64>(ctx.r11.s32)) >> 32;
	// add r10,r11,r3
	ctx.r10.u64 = ctx.r11.u64 + ctx.r3.u64;
	// srawi r11,r10,2
	ctx.xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r10.s32 >> 2;
	// rlwinm r10,r11,1,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r9,r11,3,0,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// subf r8,r11,r9
	ctx.r8.u64 = ctx.r9.u64 - ctx.r11.u64;
	// b 0x823305e4
	goto loc_823305E4;
loc_82330328:
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x823303d4
	if (ctx.cr6.gt) goto loc_823303D4;
	// mulli r11,r11,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r11,r11,r19
	ctx.r11.u64 = ctx.r11.u64 + ctx.r19.u64;
	// lbz r7,3836(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x823303d4
	if (ctx.cr6.eq) goto loc_823303D4;
	// lbz r11,3839(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// cmpwi cr6,r11,20
	ctx.cr6.Compare<i32>(ctx.r11.s32, 20, ctx.xer);
	// bne cr6,0x823303d4
	if (!ctx.cr6.eq) goto loc_823303D4;
	// bl 0x8231f290
	ctx.lr = 0x82330354;
	sub_8231F290(ctx, base);
	// lwz r6,4(r29)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// rotlwi r10,r3,1
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r3.u32, 1);
	// lwz r9,0(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// divw r5,r3,r6
	ctx.r5.u64 = static_cast<u32>((ctx.r6.s32 && !(ctx.r3.s32 == INT32_MIN && ctx.r6.s32 == -1)) ? ctx.r3.s32 / ctx.r6.s32 : 0);
	// twllei r6,0
	if (ctx.r6.s32 == 0 || ctx.r6.u32 < 0u) ppc_trap(ctx, base, 0);
	// mullw r4,r5,r6
	ctx.r4.s64 = static_cast<i64>(ctx.r5.s32) * static_cast<i64>(ctx.r6.s32);
	// subf r11,r4,r3
	ctx.r11.u64 = ctx.r3.u64 - ctx.r4.u64;
	// addi r3,r10,-1
	ctx.r3.s64 = ctx.r10.s64 + -1;
	// andc r10,r6,r3
	ctx.r10.u64 = ctx.r6.u64 & ~ctx.r3.u64;
	// twlgei r10,-1
	if (ctx.r10.s32 == -1 || ctx.r10.u32 > 4294967295u) ppc_trap(ctx, base, 0);
	// rlwinm r10,r11,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// add r9,r10,r9
	ctx.r9.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lwz r10,8(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// rlwinm r8,r10,0,29,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x4;
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// beq cr6,0x823303ac
	if (ctx.cr6.eq) goto loc_823303AC;
	// lbz r7,3864(r31)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r31.u32 + 3864);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x823303c8
	if (ctx.cr6.eq) goto loc_823303C8;
	// li r30,0
	ctx.r30.s64 = 0;
	// stw r30,2468(r31)
	REX_STORE_U32(ctx.r31.u32 + 2468, ctx.r30.u32);
	// b 0x823305e8
	goto loc_823305E8;
loc_823303AC:
	// rlwinm r6,r10,0,30,30
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x2;
	// cmpwi cr6,r6,0
	ctx.cr6.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// beq cr6,0x823303cc
	if (ctx.cr6.eq) goto loc_823303CC;
	// lbz r5,3864(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 3864);
	// li r30,0
	ctx.r30.s64 = 0;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x823303cc
	if (ctx.cr6.eq) goto loc_823303CC;
loc_823303C8:
	// li r30,1
	ctx.r30.s64 = 1;
loc_823303CC:
	// stw r30,2468(r31)
	REX_STORE_U32(ctx.r31.u32 + 2468, ctx.r30.u32);
	// b 0x823305e8
	goto loc_823305E8;
loc_823303D4:
	// lwz r4,4(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// cmpwi cr6,r4,7
	ctx.cr6.Compare<i32>(ctx.r4.s32, 7, ctx.xer);
	// ble cr6,0x823305c0
	if (!ctx.cr6.gt) goto loc_823305C0;
	// cmpwi cr6,r26,0
	ctx.cr6.Compare<i32>(ctx.r26.s32, 0, ctx.xer);
	// beq cr6,0x82330418
	if (ctx.cr6.eq) goto loc_82330418;
	// bl 0x8231f290
	ctx.lr = 0x823303EC;
	sub_8231F290(ctx, base);
	// lis r11,-28087
	ctx.r11.s64 = -1840709632;
	// ori r10,r11,9363
	ctx.r10.u64 = ctx.r11.u64 | 9363;
	// mulhw r11,r3,r10
	ctx.r11.s64 = (static_cast<i64>(ctx.r3.s32) * static_cast<i64>(ctx.r10.s32)) >> 32;
	// add r9,r11,r3
	ctx.r9.u64 = ctx.r11.u64 + ctx.r3.u64;
	// srawi r11,r9,2
	ctx.xer.ca = (ctx.r9.s32 < 0) & ((ctx.r9.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r9.s32 >> 2;
	// rlwinm r10,r11,1,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r8,r11,3,0,28
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// subf r7,r11,r8
	ctx.r7.u64 = ctx.r8.u64 - ctx.r11.u64;
	// subf r11,r7,r3
	ctx.r11.u64 = ctx.r3.u64 - ctx.r7.u64;
	// b 0x823305e8
	goto loc_823305E8;
loc_82330418:
	// cmplw cr6,r29,r28
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r28.u32, ctx.xer);
	// beq cr6,0x82330458
	if (ctx.cr6.eq) goto loc_82330458;
	// cmplw cr6,r29,r27
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r27.u32, ctx.xer);
	// beq cr6,0x82330458
	if (ctx.cr6.eq) goto loc_82330458;
	// bl 0x8231f290
	ctx.lr = 0x8233042C;
	sub_8231F290(ctx, base);
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// addi r6,r11,-7
	ctx.r6.s64 = ctx.r11.s64 + -7;
	// rotlwi r11,r3,1
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r3.u32, 1);
	// divw r5,r3,r6
	ctx.r5.u64 = static_cast<u32>((ctx.r6.s32 && !(ctx.r3.s32 == INT32_MIN && ctx.r6.s32 == -1)) ? ctx.r3.s32 / ctx.r6.s32 : 0);
	// addi r10,r11,-1
	ctx.r10.s64 = ctx.r11.s64 + -1;
	// mullw r4,r5,r6
	ctx.r4.s64 = static_cast<i64>(ctx.r5.s32) * static_cast<i64>(ctx.r6.s32);
	// andc r9,r6,r10
	ctx.r9.u64 = ctx.r6.u64 & ~ctx.r10.u64;
	// twllei r6,0
	if (ctx.r6.s32 == 0 || ctx.r6.u32 < 0u) ppc_trap(ctx, base, 0);
	// subf r11,r4,r3
	ctx.r11.u64 = ctx.r3.u64 - ctx.r4.u64;
	// twlgei r9,-1
	if (ctx.r9.s32 == -1 || ctx.r9.u32 > 4294967295u) ppc_trap(ctx, base, 0);
	// b 0x82330484
	goto loc_82330484;
loc_82330458:
	// bl 0x8231f290
	ctx.lr = 0x8233045C;
	sub_8231F290(ctx, base);
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// addi r8,r11,-14
	ctx.r8.s64 = ctx.r11.s64 + -14;
	// rotlwi r11,r3,1
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r3.u32, 1);
	// divw r7,r3,r8
	ctx.r7.u64 = static_cast<u32>((ctx.r8.s32 && !(ctx.r3.s32 == INT32_MIN && ctx.r8.s32 == -1)) ? ctx.r3.s32 / ctx.r8.s32 : 0);
	// addi r5,r11,-1
	ctx.r5.s64 = ctx.r11.s64 + -1;
	// mullw r6,r7,r8
	ctx.r6.s64 = static_cast<i64>(ctx.r7.s32) * static_cast<i64>(ctx.r8.s32);
	// andc r4,r8,r5
	ctx.r4.u64 = ctx.r8.u64 & ~ctx.r5.u64;
	// twllei r8,0
	if (ctx.r8.s32 == 0 || ctx.r8.u32 < 0u) ppc_trap(ctx, base, 0);
	// subf r11,r6,r3
	ctx.r11.u64 = ctx.r3.u64 - ctx.r6.u64;
	// twlgei r4,-1
	if (ctx.r4.s32 == -1 || ctx.r4.u32 > 4294967295u) ppc_trap(ctx, base, 0);
loc_82330484:
	// lwz r10,3820(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// addi r11,r11,7
	ctx.r11.s64 = ctx.r11.s64 + 7;
	// cmplwi cr6,r10,4
	ctx.cr6.Compare<u32>(ctx.r10.u32, 4, ctx.xer);
	// bgt cr6,0x823304b4
	if (ctx.cr6.gt) goto loc_823304B4;
	// mulli r10,r10,4336
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(4336));
	// add r10,r10,r19
	ctx.r10.u64 = ctx.r10.u64 + ctx.r19.u64;
	// lbz r3,3836(r10)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r10.u32 + 3836);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x823304b4
	if (ctx.cr6.eq) goto loc_823304B4;
	// lbz r10,3839(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 3839);
	// cmpwi cr6,r10,8
	ctx.cr6.Compare<i32>(ctx.r10.s32, 8, ctx.xer);
	// beq cr6,0x823305e8
	if (ctx.cr6.eq) goto loc_823305E8;
loc_823304B4:
	// cmpwi cr6,r21,0
	ctx.cr6.Compare<i32>(ctx.r21.s32, 0, ctx.xer);
	// bne cr6,0x823304c4
	if (!ctx.cr6.eq) goto loc_823304C4;
	// cmpwi cr6,r23,0
	ctx.cr6.Compare<i32>(ctx.r23.s32, 0, ctx.xer);
	// beq cr6,0x823305e8
	if (ctx.cr6.eq) goto loc_823305E8;
loc_823304C4:
	// li r11,1
	ctx.r11.s64 = 1;
	// lwz r6,92(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// li r10,26192
	ctx.r10.s64 = 26192;
	// stb r11,3846(r31)
	REX_STORE_U8(ctx.r31.u32 + 3846, ctx.r11.u8);
loc_823304D4:
	// mr r11,r6
	ctx.r11.u64 = ctx.r6.u64;
	// li r7,15
	ctx.r7.s64 = 15;
loc_823304DC:
	// li r8,16
	ctx.r8.s64 = 16;
loc_823304E0:
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// addi r8,r8,-1
	ctx.r8.s64 = ctx.r8.s64 + -1;
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// add r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 + ctx.r10.u64;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// addi r9,r9,-16
	ctx.r9.s64 = ctx.r9.s64 + -16;
	// stw r5,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r5.u32);
	// lwz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r4,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r4.u32);
	// lwz r3,8(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r3,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r3.u32);
	// lwz r5,12(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r5,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r5.u32);
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// add r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 + ctx.r10.u64;
	// stw r4,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r4.u32);
	// lwz r3,4(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r3,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r3.u32);
	// lwz r5,8(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r5,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r5.u32);
	// lwz r4,12(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r4,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r4.u32);
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// lwz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// add r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 + ctx.r10.u64;
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// stw r3,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r3.u32);
	// lwz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r5,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r5.u32);
	// lwz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r4,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r4.u32);
	// lwz r3,12(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r3,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r3.u32);
	// lwz r9,3812(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// add r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 + ctx.r10.u64;
	// addi r10,r10,64
	ctx.r10.s64 = ctx.r10.s64 + 64;
	// addi r9,r9,32
	ctx.r9.s64 = ctx.r9.s64 + 32;
	// stw r5,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r5.u32);
	// lwz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r4,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r4.u32);
	// lwz r3,8(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r3,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r3.u32);
	// lwz r5,12(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stw r5,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r5.u32);
	// bne cr6,0x823304e0
	if (!ctx.cr6.eq) goto loc_823304E0;
	// addi r7,r7,-1
	ctx.r7.s64 = ctx.r7.s64 + -1;
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// bne cr6,0x823304dc
	if (!ctx.cr6.eq) goto loc_823304DC;
	// addi r6,r6,512
	ctx.r6.s64 = ctx.r6.s64 + 512;
	// cmpw cr6,r10,r25
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r25.s32, ctx.xer);
	// blt cr6,0x823304d4
	if (ctx.cr6.lt) goto loc_823304D4;
	// li r11,7
	ctx.r11.s64 = 7;
	// b 0x823305e8
	goto loc_823305E8;
loc_823305C0:
	// bl 0x8231f290
	ctx.lr = 0x823305C4;
	sub_8231F290(ctx, base);
	// rotlwi r11,r3,1
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r3.u32, 1);
	// lwz r4,4(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// addi r9,r11,-1
	ctx.r9.s64 = ctx.r11.s64 + -1;
	// divw r10,r3,r4
	ctx.r10.u64 = static_cast<u32>((ctx.r4.s32 && !(ctx.r3.s32 == INT32_MIN && ctx.r4.s32 == -1)) ? ctx.r3.s32 / ctx.r4.s32 : 0);
	// andc r7,r4,r9
	ctx.r7.u64 = ctx.r4.u64 & ~ctx.r9.u64;
	// twllei r4,0
	if (ctx.r4.s32 == 0 || ctx.r4.u32 < 0u) ppc_trap(ctx, base, 0);
	// mullw r8,r10,r4
	ctx.r8.s64 = static_cast<i64>(ctx.r10.s32) * static_cast<i64>(ctx.r4.s32);
	// twlgei r7,-1
	if (ctx.r7.s32 == -1 || ctx.r7.u32 > 4294967295u) ppc_trap(ctx, base, 0);
loc_823305E4:
	// subf r11,r8,r3
	ctx.r11.u64 = ctx.r3.u64 - ctx.r8.u64;
loc_823305E8:
	// lwz r10,3820(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// cmplwi cr6,r10,4
	ctx.cr6.Compare<u32>(ctx.r10.u32, 4, ctx.xer);
	// bgt cr6,0x82330614
	if (ctx.cr6.gt) goto loc_82330614;
	// mulli r10,r10,4336
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(4336));
	// add r10,r10,r19
	ctx.r10.u64 = ctx.r10.u64 + ctx.r19.u64;
	// lbz r6,3836(r10)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r10.u32 + 3836);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82330614
	if (ctx.cr6.eq) goto loc_82330614;
	// lbz r10,3839(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 3839);
	// cmpwi cr6,r10,8
	ctx.cr6.Compare<i32>(ctx.r10.s32, 8, ctx.xer);
	// beq cr6,0x82330680
	if (ctx.cr6.eq) goto loc_82330680;
loc_82330614:
	// lbz r8,2562(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 2562);
	// extsb r5,r8
	ctx.r5.s64 = ctx.r8.s8;
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// blt cr6,0x82330680
	if (ctx.cr6.lt) goto loc_82330680;
	// lhz r4,2500(r31)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r31.u32 + 2500);
	// mr r11,r8
	ctx.r11.u64 = ctx.r8.u64;
	// lwz r3,4(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// addi r9,r31,2498
	ctx.r9.s64 = ctx.r31.s64 + 2498;
	// extsh r8,r4
	ctx.r8.s64 = ctx.r4.s16;
	// addi r4,r11,-1
	ctx.r4.s64 = ctx.r11.s64 + -1;
	// rotlwi r11,r8,1
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r8.u32, 1);
	// divw r6,r8,r3
	ctx.r6.u64 = static_cast<u32>((ctx.r3.s32 && !(ctx.r8.s32 == INT32_MIN && ctx.r3.s32 == -1)) ? ctx.r8.s32 / ctx.r3.s32 : 0);
	// addi r5,r11,-1
	ctx.r5.s64 = ctx.r11.s64 + -1;
	// mullw r7,r6,r3
	ctx.r7.s64 = static_cast<i64>(ctx.r6.s32) * static_cast<i64>(ctx.r3.s32);
	// stb r4,2562(r31)
	REX_STORE_U8(ctx.r31.u32 + 2562, ctx.r4.u8);
	// andc r11,r3,r5
	ctx.r11.u64 = ctx.r3.u64 & ~ctx.r5.u64;
	// addi r10,r31,2502
	ctx.r10.s64 = ctx.r31.s64 + 2502;
	// twlgei r11,-1
	if (ctx.r11.s32 == -1 || ctx.r11.u32 > 4294967295u) ppc_trap(ctx, base, 0);
	// subf r11,r7,r8
	ctx.r11.u64 = ctx.r8.u64 - ctx.r7.u64;
	// twllei r3,0
	if (ctx.r3.s32 == 0 || ctx.r3.u32 < 0u) ppc_trap(ctx, base, 0);
	// li r8,15
	ctx.r8.s64 = 15;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_8233066C:
	// lwz r6,0(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// stw r6,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r6.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bdnz 0x8233066c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8233066C;
loc_82330680:
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,3872(r31)
	REX_STORE_U32(ctx.r31.u32 + 3872, ctx.r11.u32);
	// stw r9,340(r16)
	REX_STORE_U32(ctx.r16.u32 + 340, ctx.r9.u32);
	// stw r9,332(r16)
	REX_STORE_U32(ctx.r16.u32 + 332, ctx.r9.u32);
	// lbz r5,0(r24)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x823306b0
	if (ctx.cr6.eq) goto loc_823306B0;
	// lhz r10,8(r24)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r24.u32 + 8);
	// rlwinm r4,r10,0,28,28
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x8;
	// li r10,1
	ctx.r10.s64 = 1;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// bne cr6,0x823306b4
	if (!ctx.cr6.eq) goto loc_823306B4;
loc_823306B0:
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
loc_823306B4:
	// addi r3,r10,1
	ctx.r3.s64 = ctx.r10.s64 + 1;
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// stw r3,336(r16)
	REX_STORE_U32(ctx.r16.u32 + 336, ctx.r3.u32);
	// lwz r10,0(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lwzx r8,r10,r11
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// stw r8,364(r16)
	REX_STORE_U32(ctx.r16.u32 + 364, ctx.r8.u32);
	// lwz r10,0(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// add r7,r10,r11
	ctx.r7.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r6,8(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 8);
	// clrlwi r5,r6,31
	ctx.r5.u64 = ctx.r6.u32 & 0x1;
	// stw r5,2480(r31)
	REX_STORE_U32(ctx.r31.u32 + 2480, ctx.r5.u32);
	// lwz r10,0(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lfs f0,12(r4)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 12);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,4324(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4324, temp.u32);
	// stw r9,504(r16)
	REX_STORE_U32(ctx.r16.u32 + 504, ctx.r9.u32);
	// lwz r10,0(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// stw r9,496(r16)
	REX_STORE_U32(ctx.r16.u32 + 496, ctx.r9.u32);
	// stw r11,508(r16)
	REX_STORE_U32(ctx.r16.u32 + 508, ctx.r11.u32);
	// lbz r10,0(r24)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82330728
	if (ctx.cr6.eq) goto loc_82330728;
	// lhz r11,8(r24)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r24.u32 + 8);
	// rlwinm r8,r11,0,28,28
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x8;
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x8233072c
	if (!ctx.cr6.eq) goto loc_8233072C;
loc_82330728:
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
loc_8233072C:
	// addi r7,r11,1
	ctx.r7.s64 = ctx.r11.s64 + 1;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r11,r11,-25560
	ctx.r11.s64 = ctx.r11.s64 + -25560;
	// stw r7,500(r16)
	REX_STORE_U32(ctx.r16.u32 + 500, ctx.r7.u32);
	// stfs f18,108(r31)
	temp.f32 = f32(ctx.f18.f64);
	REX_STORE_U32(ctx.r31.u32 + 108, temp.u32);
	// stfs f18,52(r31)
	temp.f32 = f32(ctx.f18.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// lwz r11,1228(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 1228);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bne cr6,0x82330758
	if (!ctx.cr6.eq) goto loc_82330758;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
loc_82330758:
	// clrlwi r5,r11,24
	ctx.r5.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x82330770
	if (ctx.cr6.eq) goto loc_82330770;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-8028(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8028);
	ctx.f0.f64 = f64(temp.f32);
	// b 0x82330778
	goto loc_82330778;
loc_82330770:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-8032(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8032);
	ctx.f0.f64 = f64(temp.f32);
loc_82330778:
	// lwz r11,2468(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2468);
	// stfs f0,104(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 104, temp.u32);
	// stfs f0,48(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// stfs f18,2452(r31)
	temp.f32 = f32(ctx.f18.f64);
	REX_STORE_U32(ctx.r31.u32 + 2452, temp.u32);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// stfs f18,2456(r31)
	temp.f32 = f32(ctx.f18.f64);
	REX_STORE_U32(ctx.r31.u32 + 2456, temp.u32);
	// blt cr6,0x823307a4
	if (ctx.cr6.lt) goto loc_823307A4;
	// bne cr6,0x823307b4
	if (!ctx.cr6.eq) goto loc_823307B4;
	// lwz r4,100(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// lfs f0,1460(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 1460);
	ctx.f0.f64 = f64(temp.f32);
	// b 0x823307ac
	goto loc_823307AC;
loc_823307A4:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-12904(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12904);
	ctx.f0.f64 = f64(temp.f32);
loc_823307AC:
	// stfs f0,2456(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2456, temp.u32);
	// stfs f0,2452(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2452, temp.u32);
loc_823307B4:
	// cmpwi cr6,r21,0
	ctx.cr6.Compare<i32>(ctx.r21.s32, 0, ctx.xer);
	// beq cr6,0x823307c8
	if (ctx.cr6.eq) goto loc_823307C8;
	// stfs f26,2452(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 2452, temp.u32);
	// stfs f26,2456(r31)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r31.u32 + 2456, temp.u32);
	// b 0x823307d8
	goto loc_823307D8;
loc_823307C8:
	// cmpwi cr6,r23,0
	ctx.cr6.Compare<i32>(ctx.r23.s32, 0, ctx.xer);
	// beq cr6,0x823307d8
	if (ctx.cr6.eq) goto loc_823307D8;
	// stfs f25,2452(r31)
	temp.f32 = f32(ctx.f25.f64);
	REX_STORE_U32(ctx.r31.u32 + 2452, temp.u32);
	// stfs f25,2456(r31)
	temp.f32 = f32(ctx.f25.f64);
	REX_STORE_U32(ctx.r31.u32 + 2456, temp.u32);
loc_823307D8:
	// bl 0x8231f358
	ctx.lr = 0x823307DC;
	sub_8231F358(ctx, base);
	// lwz r11,3820(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// lfs f0,76(r20)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 76);
	ctx.f0.f64 = f64(temp.f32);
	// fmadds f13,f1,f21,f0
	ctx.f13.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f21.f64, ctx.f0.f64)));
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// stfs f13,2460(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 2460, temp.u32);
	// bgt cr6,0x82330820
	if (ctx.cr6.gt) goto loc_82330820;
	// mulli r11,r11,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r11,r11,r19
	ctx.r11.u64 = ctx.r11.u64 + ctx.r19.u64;
	// lbz r3,3836(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82330820
	if (ctx.cr6.eq) goto loc_82330820;
	// lbz r11,3839(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// cmpwi cr6,r11,18
	ctx.cr6.Compare<i32>(ctx.r11.s32, 18, ctx.xer);
	// bne cr6,0x82330820
	if (!ctx.cr6.eq) goto loc_82330820;
	// lwz r11,2484(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2484);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,2484(r31)
	REX_STORE_U32(ctx.r31.u32 + 2484, ctx.r11.u32);
loc_82330820:
	// lwz r8,4(r17)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r17.u32 + 4);
	// lwz r7,-4(r17)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r17.u32 + -4);
	// addi r11,r8,-1
	ctx.r11.s64 = ctx.r8.s64 + -1;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x82330868
	if (ctx.cr6.lt) goto loc_82330868;
	// mr r8,r11
	ctx.r8.u64 = ctx.r11.u64;
	// mr r9,r18
	ctx.r9.u64 = ctx.r18.u64;
	// rlwinm r10,r11,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// add r10,r10,r7
	ctx.r10.u64 = ctx.r10.u64 + ctx.r7.u64;
	// stw r8,4(r17)
	REX_STORE_U32(ctx.r17.u32 + 4, ctx.r8.u32);
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82330854:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82330854
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82330854;
loc_82330868:
	// addi r24,r16,704
	ctx.r24.s64 = ctx.r16.s64 + 704;
	// li r9,8
	ctx.r9.s64 = 8;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8233087C:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8233087c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8233087C;
	// addi r23,r16,896
	ctx.r23.s64 = ctx.r16.s64 + 896;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mr r10,r23
	ctx.r10.u64 = ctx.r23.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_823308A4:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x823308a4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_823308A4;
	// lwz r11,0(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 0);
	// cmpw cr6,r8,r11
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r11.s32, ctx.xer);
	// beq cr6,0x823308f4
	if (ctx.cr6.eq) goto loc_823308F4;
	// rlwinm r11,r8,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 6) & 0xFFFFFFC0;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_823308D8:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x823308d8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_823308D8;
	// addi r11,r8,1
	ctx.r11.s64 = ctx.r8.s64 + 1;
	// stw r11,4(r17)
	REX_STORE_U32(ctx.r17.u32 + 4, ctx.r11.u32);
loc_823308F4:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lwz r8,2480(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 2480);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f15,-1144(r14)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r14.u32 + -1144);
	ctx.f15.f64 = f64(temp.f32);
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// lfs f17,-14124(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14124);
	ctx.f17.f64 = f64(temp.f32);
	// lfs f19,-14120(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14120);
	ctx.f19.f64 = f64(temp.f32);
	// beq cr6,0x82330b38
	if (ctx.cr6.eq) goto loc_82330B38;
	// lwz r10,0(r22)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r22.u32 + 0);
	// fmr f3,f27
	ctx.f3.f64 = ctx.f27.f64;
	// lbz r11,3864(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 3864);
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// lwz r30,2448(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 2448);
	// mulli r11,r11,156
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(156));
	// lwz r7,44(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 44);
	// lwz r10,88(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// addi r6,r10,4
	ctx.r6.s64 = ctx.r10.s64 + 4;
	// addi r5,r10,12
	ctx.r5.s64 = ctx.r10.s64 + 12;
	// lfsx f31,r11,r6
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r6.u32);
	ctx.f31.f64 = f64(temp.f32);
	// lfsx f30,r11,r5
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r5.u32);
	ctx.f30.f64 = f64(temp.f32);
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// fmr f2,f30
	ctx.f2.f64 = ctx.f30.f64;
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x82330954;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f12,2440(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 2440);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f11,2432(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 2432);
	ctx.f11.f64 = f64(temp.f32);
	// fsubs f29,f30,f12
	ctx.f29.f64 = f64(f32(ctx.f30.f64 - ctx.f12.f64));
	// fsubs f28,f11,f31
	ctx.f28.f64 = f64(f32(ctx.f11.f64 - ctx.f31.f64));
	// fmr f1,f29
	ctx.f1.f64 = ctx.f29.f64;
	// fmr f2,f28
	ctx.f2.f64 = ctx.f28.f64;
	// bl 0x829ffda8
	ctx.lr = 0x82330970;
	sub_829FFDA8(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// fmuls f10,f29,f29
	ctx.f10.f64 = f64(f32(ctx.f29.f64 * ctx.f29.f64));
	// frsp f9,f0
	ctx.f9.f64 = f64(f32(ctx.f0.f64));
	// fmadds f1,f28,f28,f10
	ctx.f1.f64 = f64(f32(std::fma(ctx.f28.f64, ctx.f28.f64, ctx.f10.f64)));
	// fmuls f8,f9,f19
	ctx.f8.f64 = f64(f32(ctx.f9.f64 * ctx.f19.f64));
	// fctiwz f7,f8
	ctx.f7.s64 = std::isnan(ctx.f8.f64) ? i64(INT_MIN) : (ctx.f8.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f8.f64));
	// stfiwx f7,0,r4
	REX_STORE_U32(ctx.r4.u32, ctx.f7.u32);
	// bl 0x82a00128
	ctx.lr = 0x82330994;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// fmr f4,f27
	ctx.f4.f64 = ctx.f27.f64;
	// fmr f3,f15
	ctx.f3.f64 = ctx.f15.f64;
	// fmr f2,f27
	ctx.f2.f64 = ctx.f27.f64;
	// fmr f1,f18
	ctx.f1.f64 = ctx.f18.f64;
	// frsp f6,f0
	ctx.f6.f64 = f64(f32(ctx.f0.f64));
	// stfs f6,96(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// bl 0x8230f130
	ctx.lr = 0x823309B8;
	sub_8230F130(ctx, base);
	// lwz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// extsw r11,r3
	ctx.r11.s64 = ctx.r3.s32;
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lfd f5,80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// frsp f29,f4
	ctx.f29.f64 = f64(f32(ctx.f4.f64));
	// fmuls f1,f29,f17
	ctx.f1.f64 = f64(f32(ctx.f29.f64 * ctx.f17.f64));
	// bl 0x82a00208
	ctx.lr = 0x823309D8;
	sub_82A00208(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lfs f28,96(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f28.f64 = f64(temp.f32);
	// fmuls f1,f29,f17
	ctx.f1.f64 = f64(f32(ctx.f29.f64 * ctx.f17.f64));
	// frsp f3,f0
	ctx.f3.f64 = f64(f32(ctx.f0.f64));
	// fmadds f2,f3,f28,f31
	ctx.f2.f64 = f64(f32(std::fma(ctx.f3.f64, ctx.f28.f64, ctx.f31.f64)));
	// stfs f2,2432(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 2432, temp.u32);
	// bl 0x82a00130
	ctx.lr = 0x823309F4;
	sub_82A00130(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lfs f1,2432(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 2432);
	ctx.f1.f64 = f64(temp.f32);
	// fmr f3,f27
	ctx.f3.f64 = ctx.f27.f64;
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// frsp f0,f0
	ctx.f0.f64 = f64(f32(ctx.f0.f64));
	// fnmsubs f2,f0,f28,f30
	ctx.f2.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f28.f64, -ctx.f30.f64)));
	// stfs f2,2440(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 2440, temp.u32);
	// lwz r11,0(r22)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r22.u32 + 0);
	// lwz r10,44(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82330A20;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,4(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 4);
	// fmr f2,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f1.f64;
	// lfs f3,2440(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 2440);
	ctx.f3.f64 = f64(temp.f32);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// lfs f1,2432(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 2432);
	ctx.f1.f64 = f64(temp.f32);
	// stfs f2,2436(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 2436, temp.u32);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x82330a74
	if (ctx.cr6.lt) goto loc_82330A74;
	// lwz r10,-4(r17)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r17.u32 + -4);
	// rlwinm r9,r11,6,0,25
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// stw r11,4(r17)
	REX_STORE_U32(ctx.r17.u32 + 4, ctx.r11.u32);
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// mr r9,r18
	ctx.r9.u64 = ctx.r18.u64;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82330A60:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82330a60
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82330A60;
loc_82330A74:
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82330A84:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82330a84
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82330A84;
	// addi r3,r1,480
	ctx.r3.s64 = ctx.r1.s64 + 480;
	// bl 0x8279b9e0
	ctx.lr = 0x82330AA0;
	sub_8279B9E0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r5,r18
	ctx.r5.u64 = ctx.r18.u64;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x8279b4f0
	ctx.lr = 0x82330AB0;
	sub_8279B4F0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82322438
	ctx.lr = 0x82330AB8;
	sub_82322438(ctx, base);
	// mr r10,r24
	ctx.r10.u64 = ctx.r24.u64;
	// mr r11,r18
	ctx.r11.u64 = ctx.r18.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82330AC8:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82330ac8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82330AC8;
	// lwz r8,4(r17)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r17.u32 + 4);
	// lwz r11,0(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 0);
	// stw r24,80(r16)
	REX_STORE_U32(ctx.r16.u32 + 80, ctx.r24.u32);
	// cmpw cr6,r8,r11
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r11.s32, ctx.xer);
	// stw r24,276(r16)
	REX_STORE_U32(ctx.r16.u32 + 276, ctx.r24.u32);
	// beq cr6,0x82330b28
	if (ctx.cr6.eq) goto loc_82330B28;
	// lwz r11,-4(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + -4);
	// rlwinm r10,r8,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 6) & 0xFFFFFFC0;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82330B0C:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82330b0c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82330B0C;
	// addi r11,r8,1
	ctx.r11.s64 = ctx.r8.s64 + 1;
	// stw r11,4(r17)
	REX_STORE_U32(ctx.r17.u32 + 4, ctx.r11.u32);
loc_82330B28:
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r11,976(r16)
	REX_STORE_U32(ctx.r16.u32 + 976, ctx.r11.u32);
	// stb r11,998(r16)
	REX_STORE_U8(ctx.r16.u32 + 998, ctx.r11.u8);
	// b 0x82330b40
	goto loc_82330B40;
loc_82330B38:
	// li r8,0
	ctx.r8.s64 = 0;
	// stb r8,998(r16)
	REX_STORE_U8(ctx.r16.u32 + 998, ctx.r8.u8);
loc_82330B40:
	// lwz r6,100(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// addi r21,r16,196
	ctx.r21.s64 = ctx.r16.s64 + 196;
	// lwz r7,2468(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 2468);
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// lfs f22,164(r6)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 164);
	ctx.f22.f64 = f64(temp.f32);
	// bge cr6,0x82330b98
	if (!ctx.cr6.lt) goto loc_82330B98;
	// lfs f13,2456(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 2456);
	ctx.f13.f64 = f64(temp.f32);
	// fabs f0,f13
	ctx.f0.u64 = ctx.f13.u64 & ~0x8000000000000000;
	// fcmpu cr6,f0,f25
	ctx.cr6.Compare(ctx.f0.f64, ctx.f25.f64);
	// bge cr6,0x82330b98
	if (!ctx.cr6.lt) goto loc_82330B98;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lfs f0,13804(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 13804);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f22
	ctx.cr6.Compare(ctx.f0.f64, ctx.f22.f64);
	// ble cr6,0x82330b98
	if (!ctx.cr6.gt) goto loc_82330B98;
	// bl 0x8231f290
	ctx.lr = 0x82330B7C;
	sub_8231F290(ctx, base);
	// clrlwi r5,r3,31
	ctx.r5.u64 = ctx.r3.u32 & 0x1;
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// beq cr6,0x82330b90
	if (ctx.cr6.eq) goto loc_82330B90;
	// fmr f0,f25
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f25.f64;
	// b 0x82330b94
	goto loc_82330B94;
loc_82330B90:
	// fmr f0,f26
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f26.f64;
loc_82330B94:
	// stfs f0,2456(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2456, temp.u32);
loc_82330B98:
	// lwz r4,120(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	// addi r22,r31,2452
	ctx.r22.s64 = ctx.r31.s64 + 2452;
	// lfs f4,11168(r14)
	temp.u32 = REX_LOAD_U32(ctx.r14.u32 + 11168);
	ctx.f4.f64 = f64(temp.f32);
	// fmr f2,f18
	ctx.f2.f64 = ctx.f18.f64;
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// lfs f1,2456(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 2456);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f14,-6120(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + -6120);
	ctx.f14.f64 = f64(temp.f32);
	// fmr f3,f14
	ctx.f3.f64 = ctx.f14.f64;
	// bl 0x8230f130
	ctx.lr = 0x82330BBC;
	sub_8230F130(ctx, base);
	// lwz r11,92(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// addi r9,r1,240
	ctx.r9.s64 = ctx.r1.s64 + 240;
	// addi r8,r1,256
	ctx.r8.s64 = ctx.r1.s64 + 256;
	// lwz r7,3820(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// addi r3,r11,16
	ctx.r3.s64 = ctx.r11.s64 + 16;
	// addi r10,r11,528
	ctx.r10.s64 = ctx.r11.s64 + 528;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// cmplwi cr6,r7,4
	ctx.cr6.Compare<u32>(ctx.r7.u32, 4, ctx.xer);
	// lwz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r3,12(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r6,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r6.u32);
	// stw r5,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r5.u32);
	// lwz r6,4(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r4,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r4.u32);
	// lwz r5,8(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// lwz r4,12(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// stw r3,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r3.u32);
	// stw r11,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r11.u32);
	// stw r6,4(r8)
	REX_STORE_U32(ctx.r8.u32 + 4, ctx.r6.u32);
	// stw r5,8(r8)
	REX_STORE_U32(ctx.r8.u32 + 8, ctx.r5.u32);
	// stw r4,12(r8)
	REX_STORE_U32(ctx.r8.u32 + 12, ctx.r4.u32);
	// bgt cr6,0x82330c3c
	if (ctx.cr6.gt) goto loc_82330C3C;
	// mulli r11,r7,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r7.u64 * static_cast<u64>(4336));
	// add r11,r11,r19
	ctx.r11.u64 = ctx.r11.u64 + ctx.r19.u64;
	// lbz r3,3836(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82330c3c
	if (ctx.cr6.eq) goto loc_82330C3C;
	// lbz r11,3839(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// b 0x82330c40
	goto loc_82330C40;
loc_82330C3C:
	// li r11,0
	ctx.r11.s64 = 0;
loc_82330C40:
	// lwz r10,2468(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 2468);
	// cmpwi cr6,r10,1
	ctx.cr6.Compare<i32>(ctx.r10.s32, 1, ctx.xer);
	// bgt cr6,0x82330dc0
	if (ctx.cr6.gt) goto loc_82330DC0;
	// lbz r9,3841(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 3841);
	// cmplwi cr6,r9,3
	ctx.cr6.Compare<u32>(ctx.r9.u32, 3, ctx.xer);
	// beq cr6,0x82330dc0
	if (ctx.cr6.eq) goto loc_82330DC0;
	// cmpwi cr6,r11,16
	ctx.cr6.Compare<i32>(ctx.r11.s32, 16, ctx.xer);
	// bne cr6,0x82330c80
	if (!ctx.cr6.eq) goto loc_82330C80;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lbz r11,-12077(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -12077);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82330dc0
	if (!ctx.cr6.eq) goto loc_82330DC0;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lbz r11,-12169(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -12169);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82330dc0
	if (!ctx.cr6.eq) goto loc_82330DC0;
loc_82330C80:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,48(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 48);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-12432(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12432);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bso cr6,0x82330c98
	if (ctx.cr6.so) goto loc_82330C98;
	// ble cr6,0x82330cb8
	if (!ctx.cr6.gt) goto loc_82330CB8;
loc_82330C98:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-14368(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14368);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bso cr6,0x82330cac
	if (ctx.cr6.so) goto loc_82330CAC;
	// bge cr6,0x82330cb8
	if (!ctx.cr6.lt) goto loc_82330CB8;
loc_82330CAC:
	// li r28,10
	ctx.r28.s64 = 10;
	// li r27,30
	ctx.r27.s64 = 30;
	// b 0x82330cc0
	goto loc_82330CC0;
loc_82330CB8:
	// li r28,6
	ctx.r28.s64 = 6;
	// li r27,18
	ctx.r27.s64 = 18;
loc_82330CC0:
	// extsw r6,r28
	ctx.r6.s64 = ctx.r28.s32;
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r26,r1,244
	ctx.r26.s64 = ctx.r1.s64 + 244;
	// std r6,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r6.u64);
	// lfd f12,80(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f11,f12
	ctx.f11.f64 = f64(ctx.f12.s64);
	// frsp f10,f11
	ctx.f10.f64 = f64(f32(ctx.f11.f64));
loc_82330CDC:
	// fmr f11,f18
	ctx.fpscr.DisableFlushMode();
	ctx.f11.f64 = ctx.f18.f64;
	// li r25,0
	ctx.r25.s64 = 0;
	// fmr f12,f18
	ctx.f12.f64 = ctx.f18.f64;
	// cmpw cr6,r28,r27
	ctx.cr6.Compare<i32>(ctx.r28.s32, ctx.r27.s32, ctx.xer);
	// fmr f13,f18
	ctx.f13.f64 = ctx.f18.f64;
	// bge cr6,0x82330d58
	if (!ctx.cr6.lt) goto loc_82330D58;
	// mr r30,r28
	ctx.r30.u64 = ctx.r28.u64;
	// subf r25,r28,r27
	ctx.r25.u64 = ctx.r27.u64 - ctx.r28.u64;
loc_82330CFC:
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8231e3e0
	ctx.lr = 0x82330D0C;
	sub_8231E3E0(ctx, base);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r5,r1,176
	ctx.r5.s64 = ctx.r1.s64 + 176;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x8231e3e0
	ctx.lr = 0x82330D20;
	sub_8231E3E0(ctx, base);
	// lfs f9,144(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f8,176(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 176);
	ctx.f8.f64 = f64(temp.f32);
	// cmpw cr6,r30,r27
	ctx.cr6.Compare<i32>(ctx.r30.s32, ctx.r27.s32, ctx.xer);
	// lfs f6,148(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 148);
	ctx.f6.f64 = f64(temp.f32);
	// fsubs f7,f9,f8
	ctx.f7.f64 = f64(f32(ctx.f9.f64 - ctx.f8.f64));
	// lfs f5,180(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 180);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f3,152(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 152);
	ctx.f3.f64 = f64(temp.f32);
	// fsubs f4,f6,f5
	ctx.f4.f64 = f64(f32(ctx.f6.f64 - ctx.f5.f64));
	// lfs f2,184(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 184);
	ctx.f2.f64 = f64(temp.f32);
	// fsubs f1,f3,f2
	ctx.f1.f64 = f64(f32(ctx.f3.f64 - ctx.f2.f64));
	// fadds f13,f7,f13
	ctx.f13.f64 = f64(f32(ctx.f7.f64 + ctx.f13.f64));
	// fadds f12,f4,f12
	ctx.f12.f64 = f64(f32(ctx.f4.f64 + ctx.f12.f64));
	// fadds f11,f1,f11
	ctx.f11.f64 = f64(f32(ctx.f1.f64 + ctx.f11.f64));
	// blt cr6,0x82330cfc
	if (ctx.cr6.lt) goto loc_82330CFC;
loc_82330D58:
	// extsw r11,r25
	ctx.r11.s64 = ctx.r25.s32;
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f9,f0
	ctx.f9.f64 = f64(ctx.f0.s64);
	// frsp f8,f9
	ctx.f8.f64 = f64(f32(ctx.f9.f64));
	// fdivs f0,f16,f8
	ctx.f0.f64 = f64(f32(ctx.f16.f64 / ctx.f8.f64));
	// fmuls f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// fmuls f12,f12,f0
	ctx.f12.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// fmuls f0,f11,f0
	ctx.f0.f64 = f64(f32(ctx.f11.f64 * ctx.f0.f64));
	// bl 0x8231e3e0
	ctx.lr = 0x82330D8C;
	sub_8231E3E0(ctx, base);
	// lfs f7,144(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	ctx.f7.f64 = f64(temp.f32);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// lfs f5,148(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 148);
	ctx.f5.f64 = f64(temp.f32);
	// fmadds f6,f13,f10,f7
	ctx.f6.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f10.f64, ctx.f7.f64)));
	// lfs f3,152(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 152);
	ctx.f3.f64 = f64(temp.f32);
	// fmadds f4,f12,f10,f5
	ctx.f4.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f10.f64, ctx.f5.f64)));
	// fmadds f2,f0,f10,f3
	ctx.f2.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f10.f64, ctx.f3.f64)));
	// stfs f6,-4(r26)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r26.u32 + -4, temp.u32);
	// stfs f4,0(r26)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r26.u32 + 0, temp.u32);
	// cmpwi cr6,r29,2
	ctx.cr6.Compare<i32>(ctx.r29.s32, 2, ctx.xer);
	// stfs f2,4(r26)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r26.u32 + 4, temp.u32);
	// addi r26,r26,16
	ctx.r26.s64 = ctx.r26.s64 + 16;
	// blt cr6,0x82330cdc
	if (ctx.cr6.lt) goto loc_82330CDC;
loc_82330DC0:
	// lfs f13,256(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 256);
	ctx.f13.f64 = f64(temp.f32);
	// lwz r9,100(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// lfs f12,240(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 240);
	ctx.f12.f64 = f64(temp.f32);
	// lbz r10,3843(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 3843);
	// fsubs f1,f13,f12
	ctx.f1.f64 = f64(f32(ctx.f13.f64 - ctx.f12.f64));
	// lfs f0,0(r22)
	temp.u32 = REX_LOAD_U32(ctx.r22.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f11,f13,f12
	ctx.f11.f64 = f64(f32(ctx.f13.f64 + ctx.f12.f64));
	// lfs f13,264(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 264);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,248(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 248);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// fsubs f10,f13,f12
	ctx.f10.f64 = f64(f32(ctx.f13.f64 - ctx.f12.f64));
	// lfs f26,160(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 160);
	ctx.f26.f64 = f64(temp.f32);
	// fadds f9,f13,f12
	ctx.f9.f64 = f64(f32(ctx.f13.f64 + ctx.f12.f64));
	// lfs f13,0(r20)
	temp.u32 = REX_LOAD_U32(ctx.r20.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// lis r19,-32003
	ctx.r19.s64 = -2097348608;
	// addi r20,r11,23748
	ctx.r20.s64 = ctx.r11.s64 + 23748;
	// fmadds f8,f1,f0,f11
	ctx.f8.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f0.f64, ctx.f11.f64)));
	// fmadds f7,f10,f0,f9
	ctx.f7.f64 = f64(f32(std::fma(ctx.f10.f64, ctx.f0.f64, ctx.f9.f64)));
	// fmuls f0,f8,f13
	ctx.f0.f64 = f64(f32(ctx.f8.f64 * ctx.f13.f64));
	// stfs f0,72(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 72, temp.u32);
	// fmuls f13,f7,f13
	ctx.f13.f64 = f64(f32(ctx.f7.f64 * ctx.f13.f64));
	// stfs f13,80(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 80, temp.u32);
	// bne cr6,0x82330f00
	if (!ctx.cr6.eq) goto loc_82330F00;
	// lwz r8,136(r21)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r21.u32 + 136);
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// ble cr6,0x82330f00
	if (!ctx.cr6.gt) goto loc_82330F00;
	// lbz r7,-13977(r19)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r19.u32 + -13977);
	// lbz r6,3859(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 3859);
	// lbzx r5,r7,r20
	ctx.r5.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r20.u32);
	// cmplw cr6,r6,r5
	ctx.cr6.Compare<u32>(ctx.r6.u32, ctx.r5.u32, ctx.xer);
	// bne cr6,0x82330f00
	if (!ctx.cr6.eq) goto loc_82330F00;
	// addi r30,r31,16
	ctx.r30.s64 = ctx.r31.s64 + 16;
	// lfs f5,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f5.f64 = f64(temp.f32);
	// fsubs f30,f13,f5
	ctx.f30.f64 = f64(f32(ctx.f13.f64 - ctx.f5.f64));
	// lfs f6,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f6.f64 = f64(temp.f32);
	// fsubs f31,f6,f0
	ctx.f31.f64 = f64(f32(ctx.f6.f64 - ctx.f0.f64));
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// bl 0x829ffda8
	ctx.lr = 0x82330E60;
	sub_829FFDA8(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// fmuls f4,f30,f30
	ctx.f4.f64 = f64(f32(ctx.f30.f64 * ctx.f30.f64));
	// frsp f3,f0
	ctx.f3.f64 = f64(f32(ctx.f0.f64));
	// fmadds f1,f31,f31,f4
	ctx.f1.f64 = f64(f32(std::fma(ctx.f31.f64, ctx.f31.f64, ctx.f4.f64)));
	// fmuls f2,f3,f19
	ctx.f2.f64 = f64(f32(ctx.f3.f64 * ctx.f19.f64));
	// fctiwz f0,f2
	ctx.f0.s64 = std::isnan(ctx.f2.f64) ? i64(INT_MIN) : (ctx.f2.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f2.f64));
	// stfiwx f0,0,r4
	REX_STORE_U32(ctx.r4.u32, ctx.f0.u32);
	// bl 0x82a00128
	ctx.lr = 0x82330E84;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// fmr f3,f26
	ctx.f3.f64 = ctx.f26.f64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// fmr f2,f27
	ctx.f2.f64 = ctx.f27.f64;
	// fmr f1,f18
	ctx.f1.f64 = ctx.f18.f64;
	// lfs f4,7696(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 7696);
	ctx.f4.f64 = f64(temp.f32);
	// frsp f13,f0
	ctx.f13.f64 = f64(f32(ctx.f0.f64));
	// stfs f13,96(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// bl 0x8230f130
	ctx.lr = 0x82330EAC;
	sub_8230F130(ctx, base);
	// lwz r3,80(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// extsw r11,r3
	ctx.r11.s64 = ctx.r3.s32;
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lfd f12,80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f11,f12
	ctx.f11.f64 = f64(ctx.f12.s64);
	// frsp f31,f11
	ctx.f31.f64 = f64(f32(ctx.f11.f64));
	// fmuls f1,f31,f17
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f17.f64));
	// bl 0x82a00208
	ctx.lr = 0x82330ECC;
	sub_82A00208(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lfs f10,72(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 72);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f30,96(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f30.f64 = f64(temp.f32);
	// fmuls f1,f31,f17
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f17.f64));
	// frsp f9,f0
	ctx.f9.f64 = f64(f32(ctx.f0.f64));
	// fmadds f8,f9,f30,f10
	ctx.f8.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f30.f64, ctx.f10.f64)));
	// stfs f8,0(r30)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r30.u32 + 0, temp.u32);
	// bl 0x82a00130
	ctx.lr = 0x82330EEC;
	sub_82A00130(ctx, base);
	// frsp f6,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f6.f64 = f64(f32(ctx.f1.f64));
	// lfs f7,80(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 80);
	ctx.f7.f64 = f64(temp.f32);
	// fnmsubs f5,f6,f30,f7
	ctx.f5.f64 = f64(f32(-std::fma(ctx.f6.f64, ctx.f30.f64, -ctx.f7.f64)));
	// stfs f5,24(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// b 0x82330f0c
	goto loc_82330F0C;
loc_82330F00:
	// addi r30,r31,16
	ctx.r30.s64 = ctx.r31.s64 + 16;
	// stfs f13,24(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// stfs f0,0(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 0, temp.u32);
loc_82330F0C:
	// lwz r28,112(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	// lfs f1,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f2,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f2.f64 = f64(temp.f32);
	// fmr f3,f27
	ctx.f3.f64 = ctx.f27.f64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// lwz r10,44(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82330F30;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r29,92(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// fmr f28,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f28.f64 = ctx.f1.f64;
	// lfs f0,36(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 36);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,548(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 548);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bgt cr6,0x82330f4c
	if (ctx.cr6.gt) goto loc_82330F4C;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
loc_82330F4C:
	// lwz r25,120(r1)
	ctx.r25.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	// lfs f13,-6372(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + -6372);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f12,f28,f13
	ctx.f12.f64 = f64(f32(ctx.f28.f64 + ctx.f13.f64));
	// fcmpu cr6,f12,f0
	ctx.cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// bge cr6,0x82330f68
	if (!ctx.cr6.lt) goto loc_82330F68;
	// fsubs f0,f0,f12
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f12.f64));
	// b 0x82330f6c
	goto loc_82330F6C;
loc_82330F68:
	// fmr f0,f18
	ctx.f0.f64 = ctx.f18.f64;
loc_82330F6C:
	// fmuls f29,f0,f25
	ctx.f29.f64 = f64(f32(ctx.f0.f64 * ctx.f25.f64));
	// lfs f31,2460(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 2460);
	ctx.f31.f64 = f64(temp.f32);
	// addi r9,r31,3676
	ctx.r9.s64 = ctx.r31.s64 + 3676;
	// mr r3,r21
	ctx.r3.u64 = ctx.r21.u64;
	// fadds f4,f31,f29
	ctx.f4.f64 = f64(f32(ctx.f31.f64 + ctx.f29.f64));
	// fadds f3,f4,f28
	ctx.f3.f64 = f64(f32(ctx.f4.f64 + ctx.f28.f64));
	// stfs f3,4(r30)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r30.u32 + 4, temp.u32);
	// stw r31,100(r21)
	REX_STORE_U32(ctx.r21.u32 + 100, ctx.r31.u32);
	// stw r9,104(r21)
	REX_STORE_U32(ctx.r21.u32 + 104, ctx.r9.u32);
	// lfs f2,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f2.f64 = f64(temp.f32);
	// stfs f2,64(r21)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r21.u32 + 64, temp.u32);
	// lfs f1,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// stfs f1,68(r21)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r21.u32 + 68, temp.u32);
	// lfs f0,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,72(r21)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r21.u32 + 72, temp.u32);
	// bl 0x8232ca30
	ctx.lr = 0x82330FAC;
	sub_8232CA30(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x823310e8
	if (ctx.cr6.eq) goto loc_823310E8;
	// lbz r8,994(r16)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r16.u32 + 994);
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// bne cr6,0x82330fcc
	if (!ctx.cr6.eq) goto loc_82330FCC;
	// lfs f13,64(r21)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r21.u32 + 64);
	ctx.f13.f64 = f64(temp.f32);
	// fneg f12,f13
	ctx.f12.u64 = ctx.f13.u64 ^ 0x8000000000000000;
	// stfs f12,64(r21)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r21.u32 + 64, temp.u32);
loc_82330FCC:
	// lwz r11,4(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 4);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x82331010
	if (ctx.cr6.lt) goto loc_82331010;
	// lwz r10,-4(r17)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r17.u32 + -4);
	// rlwinm r9,r11,6,0,25
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// mr r7,r18
	ctx.r7.u64 = ctx.r18.u64;
	// stw r11,4(r17)
	REX_STORE_U32(ctx.r17.u32 + 4, ctx.r11.u32);
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// mr r11,r7
	ctx.r11.u64 = ctx.r7.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82330FFC:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82330ffc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82330FFC;
loc_82331010:
	// lwz r11,80(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 80);
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82331044
	if (!ctx.cr6.eq) goto loc_82331044;
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8233102C:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8233102c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8233102C;
	// b 0x8233105c
	goto loc_8233105C;
loc_82331044:
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82331048:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82331048
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82331048;
loc_8233105C:
	// addi r4,r1,280
	ctx.r4.s64 = ctx.r1.s64 + 280;
	// lfs f11,64(r21)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r21.u32 + 64);
	ctx.f11.f64 = f64(temp.f32);
	// mr r5,r18
	ctx.r5.u64 = ctx.r18.u64;
	// lfs f10,68(r21)
	temp.u32 = REX_LOAD_U32(ctx.r21.u32 + 68);
	ctx.f10.f64 = f64(temp.f32);
	// addi r3,r1,400
	ctx.r3.s64 = ctx.r1.s64 + 400;
	// lfs f9,72(r21)
	temp.u32 = REX_LOAD_U32(ctx.r21.u32 + 72);
	ctx.f9.f64 = f64(temp.f32);
	// stfs f11,280(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 280, temp.u32);
	// stfs f10,284(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 284, temp.u32);
	// stfs f9,288(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 288, temp.u32);
	// bl 0x8279b450
	ctx.lr = 0x82331084;
	sub_8279B450(ctx, base);
	// lwz r7,100(r21)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r21.u32 + 100);
	// lfs f0,404(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 404);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,408(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 408);
	ctx.f13.f64 = f64(temp.f32);
	// lwz r8,4(r17)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r17.u32 + 4);
	// lfs f8,400(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 400);
	ctx.f8.f64 = f64(temp.f32);
	// lwz r11,0(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 0);
	// cmpw cr6,r8,r11
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r11.s32, ctx.xer);
	// stfs f8,0(r7)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r7.u32 + 0, temp.u32);
	// lwz r6,100(r21)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r21.u32 + 100);
	// stfs f0,4(r6)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r6.u32 + 4, temp.u32);
	// lwz r5,100(r21)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r21.u32 + 100);
	// stfs f13,8(r5)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r5.u32 + 8, temp.u32);
	// beq cr6,0x8233124c
	if (ctx.cr6.eq) goto loc_8233124C;
	// lwz r11,-4(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + -4);
	// rlwinm r10,r8,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 6) & 0xFFFFFFC0;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_823310D0:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x823310d0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_823310D0;
	// b 0x82331244
	goto loc_82331244;
loc_823310E8:
	// lbz r3,998(r16)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r16.u32 + 998);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x8233124c
	if (ctx.cr6.eq) goto loc_8233124C;
	// lwz r11,4(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 4);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x82331138
	if (ctx.cr6.lt) goto loc_82331138;
	// lwz r10,-4(r17)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r17.u32 + -4);
	// rlwinm r9,r11,6,0,25
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// stw r11,4(r17)
	REX_STORE_U32(ctx.r17.u32 + 4, ctx.r11.u32);
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// mr r9,r18
	ctx.r9.u64 = ctx.r18.u64;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82331124:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82331124
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82331124;
loc_82331138:
	// mr r11,r23
	ctx.r11.u64 = ctx.r23.u64;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82331148:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82331148
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82331148;
	// mr r5,r18
	ctx.r5.u64 = ctx.r18.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r18
	ctx.r3.u64 = ctx.r18.u64;
	// bl 0x8279b820
	ctx.lr = 0x8233116C;
	sub_8279B820(ctx, base);
	// lwz r11,100(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 100);
	// addi r4,r1,296
	ctx.r4.s64 = ctx.r1.s64 + 296;
	// mr r5,r18
	ctx.r5.u64 = ctx.r18.u64;
	// addi r3,r1,368
	ctx.r3.s64 = ctx.r1.s64 + 368;
	// lfs f0,8(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f7,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,296(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 296, temp.u32);
	// stfs f0,304(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 304, temp.u32);
	// stfs f13,300(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 300, temp.u32);
	// bl 0x8279b450
	ctx.lr = 0x82331198;
	sub_8279B450(ctx, base);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_823311A8:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x823311a8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_823311A8;
	// addi r4,r1,312
	ctx.r4.s64 = ctx.r1.s64 + 312;
	// lfs f6,368(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 368);
	ctx.f6.f64 = f64(temp.f32);
	// mr r5,r18
	ctx.r5.u64 = ctx.r18.u64;
	// lfs f5,372(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 372);
	ctx.f5.f64 = f64(temp.f32);
	// addi r3,r1,384
	ctx.r3.s64 = ctx.r1.s64 + 384;
	// lfs f4,376(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 376);
	ctx.f4.f64 = f64(temp.f32);
	// stfs f6,312(r1)
	temp.f32 = f32(ctx.f6.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 312, temp.u32);
	// stfs f5,316(r1)
	temp.f32 = f32(ctx.f5.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 316, temp.u32);
	// stfs f4,320(r1)
	temp.f32 = f32(ctx.f4.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 320, temp.u32);
	// bl 0x8279b450
	ctx.lr = 0x823311E4;
	sub_8279B450(ctx, base);
	// lwz r3,100(r21)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r21.u32 + 100);
	// lfs f0,388(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 388);
	ctx.f0.f64 = f64(temp.f32);
	// lwz r11,0(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + 0);
	// lfs f13,392(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 392);
	ctx.f13.f64 = f64(temp.f32);
	// lwz r8,4(r17)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r17.u32 + 4);
	// lfs f3,384(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 384);
	ctx.f3.f64 = f64(temp.f32);
	// cmpw cr6,r8,r11
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r11.s32, ctx.xer);
	// stfs f3,0(r3)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r3.u32 + 0, temp.u32);
	// lwz r11,100(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 100);
	// stfs f0,4(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// lwz r10,100(r21)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r21.u32 + 100);
	// stfs f13,8(r10)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r10.u32 + 8, temp.u32);
	// beq cr6,0x8233124c
	if (ctx.cr6.eq) goto loc_8233124C;
	// lwz r11,-4(r17)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r17.u32 + -4);
	// rlwinm r10,r8,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 6) & 0xFFFFFFC0;
	// li r9,8
	ctx.r9.s64 = 8;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// mr r10,r18
	ctx.r10.u64 = ctx.r18.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82331230:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82331230
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82331230;
loc_82331244:
	// addi r11,r8,1
	ctx.r11.s64 = ctx.r8.s64 + 1;
	// stw r11,4(r17)
	REX_STORE_U32(ctx.r17.u32 + 4, ctx.r11.u32);
loc_8233124C:
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// lfs f2,52(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 52);
	ctx.f2.f64 = f64(temp.f32);
	// addi r30,r16,392
	ctx.r30.s64 = ctx.r16.s64 + 392;
	// addi r11,r30,16
	ctx.r11.s64 = ctx.r30.s64 + 16;
	// addi r10,r30,20
	ctx.r10.s64 = ctx.r30.s64 + 20;
	// lfs f30,-13840(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -13840);
	ctx.f30.f64 = f64(temp.f32);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// fmuls f1,f2,f30
	ctx.f1.f64 = f64(f32(ctx.f2.f64 * ctx.f30.f64));
	// stfs f1,0(r11)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// stw r11,48(r30)
	REX_STORE_U32(ctx.r30.u32 + 48, ctx.r11.u32);
	// lfs f0,3728(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 3728);
	ctx.f0.f64 = f64(temp.f32);
	// stw r10,52(r30)
	REX_STORE_U32(ctx.r30.u32 + 52, ctx.r10.u32);
	// fmuls f13,f0,f30
	ctx.f13.f64 = f64(f32(ctx.f0.f64 * ctx.f30.f64));
	// stfs f13,0(r10)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r10.u32 + 0, temp.u32);
	// fmr f12,f1
	ctx.f12.f64 = ctx.f1.f64;
	// stfs f12,28(r30)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r30.u32 + 28, temp.u32);
	// bl 0x8232e490
	ctx.lr = 0x82331290;
	sub_8232E490(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// lfs f20,-14832(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14832);
	ctx.f20.f64 = f64(temp.f32);
	// beq cr6,0x823312dc
	if (ctx.cr6.eq) goto loc_823312DC;
	// lbz r8,994(r16)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r16.u32 + 994);
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// bne cr6,0x823312c0
	if (!ctx.cr6.eq) goto loc_823312C0;
	// lwz r7,48(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 48);
	// lfs f11,28(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 28);
	ctx.f11.f64 = f64(temp.f32);
	// fneg f10,f11
	ctx.f10.u64 = ctx.f11.u64 ^ 0x8000000000000000;
	// stfs f10,0(r7)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r7.u32 + 0, temp.u32);
	// b 0x823312cc
	goto loc_823312CC;
loc_823312C0:
	// lwz r6,48(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 48);
	// lfs f9,28(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 28);
	ctx.f9.f64 = f64(temp.f32);
	// stfs f9,0(r6)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r6.u32 + 0, temp.u32);
loc_823312CC:
	// lwz r5,48(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 48);
	// lfs f8,0(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// fmuls f7,f8,f20
	ctx.f7.f64 = f64(f32(ctx.f8.f64 * ctx.f20.f64));
	// stfs f7,52(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 52, temp.u32);
loc_823312DC:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lbz r4,3837(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 3837);
	// bl 0x8231b678
	ctx.lr = 0x823312E8;
	sub_8231B678(ctx, base);
	// addi r27,r31,48
	ctx.r27.s64 = ctx.r31.s64 + 48;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f6,4324(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4324);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f5,44(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 44);
	ctx.f5.f64 = f64(temp.f32);
	// fmuls f13,f6,f5
	ctx.f13.f64 = f64(f32(ctx.f6.f64 * ctx.f5.f64));
	// lfs f0,0(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f12,-8036(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8036);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f12
	ctx.cr6.Compare(ctx.f0.f64, ctx.f12.f64);
	// bge cr6,0x82331314
	if (!ctx.cr6.lt) goto loc_82331314;
	// fmr f12,f18
	ctx.f12.f64 = ctx.f18.f64;
	// b 0x8233131c
	goto loc_8233131C;
loc_82331314:
	// lfs f12,0(r14)
	temp.u32 = REX_LOAD_U32(ctx.r14.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// fmsubs f12,f0,f30,f12
	ctx.f12.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f30.f64, -ctx.f12.f64)));
loc_8233131C:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-8040(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8040);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmuls f0,f12,f0
	ctx.f0.f64 = f64(f32(ctx.f12.f64 * ctx.f0.f64));
	// lfd f12,-14936(r11)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r11.u32 + -14936);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f11,-14904(r11)
	ctx.f11.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// fsel f0,f0,f0,f12
	ctx.f0.f64 = ctx.f0.f64 >= 0.0 ? ctx.f0.f64 : ctx.f12.f64;
	// lfs f24,-23180(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -23180);
	ctx.f24.f64 = f64(temp.f32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// fcmpu cr6,f13,f24
	ctx.cr6.Compare(ctx.f13.f64, ctx.f24.f64);
	// lfs f23,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f23.f64 = f64(temp.f32);
	// fsubs f4,f0,f16
	ctx.f4.f64 = f64(f32(ctx.f0.f64 - ctx.f16.f64));
	// fsel f0,f4,f11,f0
	ctx.f0.f64 = ctx.f4.f64 >= 0.0 ? ctx.f11.f64 : ctx.f0.f64;
	// blt cr6,0x823313ec
	if (ctx.cr6.lt) goto loc_823313EC;
	// fcmpu cr6,f13,f22
	ctx.cr6.Compare(ctx.f13.f64, ctx.f22.f64);
	// addi r11,r31,16
	ctx.r11.s64 = ctx.r31.s64 + 16;
	// bge cr6,0x82331394
	if (!ctx.cr6.lt) goto loc_82331394;
	// fsubs f3,f13,f24
	ctx.f3.f64 = f64(f32(ctx.f13.f64 - ctx.f24.f64));
	// fsubs f2,f31,f16
	ctx.f2.f64 = f64(f32(ctx.f31.f64 - ctx.f16.f64));
	// fsubs f1,f16,f0
	ctx.f1.f64 = f64(f32(ctx.f16.f64 - ctx.f0.f64));
	// fnmsubs f13,f3,f23,f16
	ctx.f13.f64 = f64(f32(-std::fma(ctx.f3.f64, ctx.f23.f64, -ctx.f16.f64)));
	// fmuls f10,f1,f31
	ctx.f10.f64 = f64(f32(ctx.f1.f64 * ctx.f31.f64));
	// fmadds f9,f13,f2,f16
	ctx.f9.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f2.f64, ctx.f16.f64)));
	// fmadds f8,f9,f0,f10
	ctx.f8.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f0.f64, ctx.f10.f64)));
	// fadds f7,f8,f29
	ctx.f7.f64 = f64(f32(ctx.f8.f64 + ctx.f29.f64));
	// fadds f6,f7,f28
	ctx.f6.f64 = f64(f32(ctx.f7.f64 + ctx.f28.f64));
	// stfs f6,4(r11)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// b 0x823313ec
	goto loc_823313EC;
loc_82331394:
	// fcmpu cr6,f13,f26
	ctx.cr6.Compare(ctx.f13.f64, ctx.f26.f64);
	// bge cr6,0x823313cc
	if (!ctx.cr6.lt) goto loc_823313CC;
	// fsubs f5,f13,f22
	ctx.f5.f64 = f64(f32(ctx.f13.f64 - ctx.f22.f64));
	// lwz r4,104(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// fsubs f4,f16,f0
	ctx.f4.f64 = f64(f32(ctx.f16.f64 - ctx.f0.f64));
	// lfs f13,24392(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 24392);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f3,f16,f5
	ctx.f3.f64 = f64(f32(ctx.f16.f64 - ctx.f5.f64));
	// fmuls f2,f4,f31
	ctx.f2.f64 = f64(f32(ctx.f4.f64 * ctx.f31.f64));
	// fmadds f1,f3,f21,f13
	ctx.f1.f64 = f64(f32(std::fma(ctx.f3.f64, ctx.f21.f64, ctx.f13.f64)));
	// fmadds f0,f1,f0,f2
	ctx.f0.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f0.f64, ctx.f2.f64)));
	// fadds f13,f0,f29
	ctx.f13.f64 = f64(f32(ctx.f0.f64 + ctx.f29.f64));
	// fadds f10,f13,f28
	ctx.f10.f64 = f64(f32(ctx.f13.f64 + ctx.f28.f64));
	// stfs f10,4(r11)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// b 0x823313ec
	goto loc_823313EC;
loc_823313CC:
	// lwz r3,104(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// fsubs f9,f16,f0
	ctx.f9.f64 = f64(f32(ctx.f16.f64 - ctx.f0.f64));
	// lfs f13,24392(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 24392);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f8,f0,f13
	ctx.f8.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// fmadds f7,f9,f31,f8
	ctx.f7.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f31.f64, ctx.f8.f64)));
	// fadds f6,f7,f29
	ctx.f6.f64 = f64(f32(ctx.f7.f64 + ctx.f29.f64));
	// fadds f5,f6,f28
	ctx.f5.f64 = f64(f32(ctx.f6.f64 + ctx.f28.f64));
	// stfs f5,4(r11)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
loc_823313EC:
	// lwz r11,3820(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x8233141c
	if (ctx.cr6.gt) goto loc_8233141C;
	// lwz r10,128(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	// mulli r11,r11,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lbz r9,3836(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8233141c
	if (ctx.cr6.eq) goto loc_8233141C;
	// lbz r11,3839(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// cmpwi cr6,r11,8
	ctx.cr6.Compare<i32>(ctx.r11.s32, 8, ctx.xer);
	// beq cr6,0x823314a8
	if (ctx.cr6.eq) goto loc_823314A8;
loc_8233141C:
	// lfs f0,0(r22)
	temp.u32 = REX_LOAD_U32(ctx.r22.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f18
	ctx.cr6.Compare(ctx.f0.f64, ctx.f18.f64);
	// beq cr6,0x823314a8
	if (ctx.cr6.eq) goto loc_823314A8;
	// fcmpu cr6,f0,f18
	ctx.cr6.Compare(ctx.f0.f64, ctx.f18.f64);
	// li r11,0
	ctx.r11.s64 = 0;
	// fabs f0,f0
	ctx.f0.u64 = ctx.f0.u64 & ~0x8000000000000000;
	// fsel f0,f0,f0,f12
	ctx.f0.f64 = ctx.f0.f64 >= 0.0 ? ctx.f0.f64 : ctx.f12.f64;
	// fsubs f4,f0,f16
	ctx.f4.f64 = f64(f32(ctx.f0.f64 - ctx.f16.f64));
	// fsel f30,f4,f11,f0
	ctx.f30.f64 = ctx.f4.f64 >= 0.0 ? ctx.f11.f64 : ctx.f0.f64;
	// blt cr6,0x82331448
	if (ctx.cr6.lt) goto loc_82331448;
	// li r11,1
	ctx.r11.s64 = 1;
loc_82331448:
	// lwz r10,0(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// rlwinm r11,r11,9,0,22
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 9) & 0xFFFFFE00;
	// addi r7,r29,24
	ctx.r7.s64 = ctx.r29.s64 + 24;
	// fmr f3,f27
	ctx.f3.f64 = ctx.f27.f64;
	// addi r6,r29,16
	ctx.r6.s64 = ctx.r29.s64 + 16;
	// addi r5,r29,20
	ctx.r5.s64 = ctx.r29.s64 + 20;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// lwz r8,44(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 44);
	// lfsx f2,r11,r7
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
	ctx.f2.f64 = f64(temp.f32);
	// lfsx f1,r11,r6
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r6.u32);
	ctx.f1.f64 = f64(temp.f32);
	// lfsx f31,r11,r5
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r5.u32);
	ctx.f31.f64 = f64(temp.f32);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x8233147C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// fsubs f0,f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f31.f64 - ctx.f1.f64));
	// fcmpu cr6,f0,f25
	ctx.cr6.Compare(ctx.f0.f64, ctx.f25.f64);
	// bge cr6,0x823314a8
	if (!ctx.cr6.lt) goto loc_823314A8;
	// fsubs f0,f0,f25
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f25.f64));
	// addi r11,r31,16
	ctx.r11.s64 = ctx.r31.s64 + 16;
	// lfs f3,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f3.f64 = f64(temp.f32);
	// fmadds f2,f0,f30,f3
	ctx.f2.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f30.f64, ctx.f3.f64)));
	// stfs f2,4(r11)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// lfs f1,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// fmadds f0,f0,f30,f1
	ctx.f0.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f30.f64, ctx.f1.f64)));
	// stfs f0,4(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
loc_823314A8:
	// lis r26,-31997
	ctx.r26.s64 = -2096955392;
	// lfs f0,14864(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 14864);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f16
	ctx.cr6.Compare(ctx.f0.f64, ctx.f16.f64);
	// bge cr6,0x823314c8
	if (!ctx.cr6.lt) goto loc_823314C8;
	// addi r11,r31,16
	ctx.r11.s64 = ctx.r31.s64 + 16;
	// lfs f13,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f12,f13,f21
	ctx.f12.f64 = f64(f32(ctx.f13.f64 - ctx.f21.f64));
	// stfs f12,4(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
loc_823314C8:
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// addi r29,r31,16
	ctx.r29.s64 = ctx.r31.s64 + 16;
	// fmr f3,f27
	ctx.f3.f64 = ctx.f27.f64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// lfs f2,8(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 8);
	ctx.f2.f64 = f64(temp.f32);
	// lwz r4,44(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// lfs f1,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// mtctr r4
	ctx.ctr.u64 = ctx.r4.u64;
	// bctrl 
	ctx.lr = 0x823314EC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f21,32(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 32);
	ctx.f21.f64 = f64(temp.f32);
	// fadds f0,f1,f21
	ctx.f0.f64 = f64(f32(ctx.f1.f64 + ctx.f21.f64));
	// lfs f11,4(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 4);
	ctx.f11.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f11
	ctx.cr6.Compare(ctx.f0.f64, ctx.f11.f64);
	// ble cr6,0x82331504
	if (!ctx.cr6.gt) goto loc_82331504;
	// stfs f0,4(r29)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r29.u32 + 4, temp.u32);
loc_82331504:
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// lfs f2,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f1,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// fmr f3,f27
	ctx.f3.f64 = ctx.f27.f64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// lwz r11,44(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82331524;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// fadds f0,f1,f21
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64 + ctx.f21.f64));
	// lfs f10,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f10.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f10
	ctx.cr6.Compare(ctx.f0.f64, ctx.f10.f64);
	// ble cr6,0x82331538
	if (!ctx.cr6.gt) goto loc_82331538;
	// stfs f0,4(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
loc_82331538:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lbz r4,3837(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 3837);
	// bl 0x8231b678
	ctx.lr = 0x82331544;
	sub_8231B678(ctx, base);
	// lfs f11,4324(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4324);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f9,44(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 44);
	ctx.f9.f64 = f64(temp.f32);
	// lwz r9,104(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// fmuls f27,f11,f9
	ctx.f27.f64 = f64(f32(ctx.f11.f64 * ctx.f9.f64));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,13796(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 13796);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f25,-12820(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12820);
	ctx.f25.f64 = f64(temp.f32);
	// fcmpu cr6,f27,f0
	ctx.cr6.Compare(ctx.f27.f64, ctx.f0.f64);
	// ble cr6,0x823315a0
	if (!ctx.cr6.gt) goto loc_823315A0;
	// lwz r10,88(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lbz r3,1(r10)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r10.u32 + 1);
	// bl 0x8231e500
	ctx.lr = 0x82331574;
	sub_8231E500(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82331594
	if (ctx.cr6.eq) goto loc_82331594;
	// lbz r3,157(r10)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r10.u32 + 157);
	// bl 0x8231e500
	ctx.lr = 0x82331584;
	sub_8231E500(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82331594
	if (ctx.cr6.eq) goto loc_82331594;
	// fmr f0,f25
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f25.f64;
	// b 0x82331600
	goto loc_82331600;
loc_82331594:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-8044(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8044);
	ctx.f0.f64 = f64(temp.f32);
	// b 0x82331600
	goto loc_82331600;
loc_823315A0:
	// fcmpu cr6,f27,f22
	ctx.cr6.Compare(ctx.f27.f64, ctx.f22.f64);
	// bge cr6,0x823315e0
	if (!ctx.cr6.lt) goto loc_823315E0;
	// lwz r10,88(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lbz r3,1(r10)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r10.u32 + 1);
	// bl 0x8231e500
	ctx.lr = 0x823315B4;
	sub_8231E500(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x823315d8
	if (ctx.cr6.eq) goto loc_823315D8;
	// lbz r3,157(r10)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r10.u32 + 157);
	// bl 0x8231e500
	ctx.lr = 0x823315C4;
	sub_8231E500(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x823315d8
	if (ctx.cr6.eq) goto loc_823315D8;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-8048(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8048);
	ctx.f0.f64 = f64(temp.f32);
	// b 0x82331600
	goto loc_82331600;
loc_823315D8:
	// lfs f0,0(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// b 0x82331600
	goto loc_82331600;
loc_823315E0:
	// fcmpu cr6,f27,f26
	ctx.cr6.Compare(ctx.f27.f64, ctx.f26.f64);
	// ble cr6,0x82331604
	if (!ctx.cr6.gt) goto loc_82331604;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-14340(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14340);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f27,f0
	ctx.cr6.Compare(ctx.f27.f64, ctx.f0.f64);
	// bge cr6,0x82331604
	if (!ctx.cr6.lt) goto loc_82331604;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-8052(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8052);
	ctx.f0.f64 = f64(temp.f32);
loc_82331600:
	// stfs f0,104(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 104, temp.u32);
loc_82331604:
	// lfs f0,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lwz r10,132(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 132);
	// lfs f13,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lfs f8,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// li r23,2
	ctx.r23.s64 = 2;
	// lfs f6,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f6.f64 = f64(temp.f32);
	// fsubs f10,f8,f0
	ctx.f10.f64 = f64(f32(ctx.f8.f64 - ctx.f0.f64));
	// lfs f12,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f12.f64 = f64(temp.f32);
	// fsubs f9,f6,f13
	ctx.f9.f64 = f64(f32(ctx.f6.f64 - ctx.f13.f64));
	// lfs f7,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f7.f64 = f64(temp.f32);
	// lbz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + 0);
	// fsubs f8,f7,f12
	ctx.f8.f64 = f64(f32(ctx.f7.f64 - ctx.f12.f64));
	// addi r25,r11,25984
	ctx.r25.s64 = ctx.r11.s64 + 25984;
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// fmuls f10,f10,f11
	ctx.f10.f64 = f64(f32(ctx.f10.f64 * ctx.f11.f64));
	// fmuls f9,f9,f11
	ctx.f9.f64 = f64(f32(ctx.f9.f64 * ctx.f11.f64));
	// fmuls f11,f8,f11
	ctx.f11.f64 = f64(f32(ctx.f8.f64 * ctx.f11.f64));
	// fadds f31,f10,f0
	ctx.f31.f64 = f64(f32(ctx.f10.f64 + ctx.f0.f64));
	// fadds f30,f9,f13
	ctx.f30.f64 = f64(f32(ctx.f9.f64 + ctx.f13.f64));
	// fadds f28,f11,f12
	ctx.f28.f64 = f64(f32(ctx.f11.f64 + ctx.f12.f64));
	// beq cr6,0x8233178c
	if (ctx.cr6.eq) goto loc_8233178C;
	// fsubs f1,f31,f0
	ctx.f1.f64 = f64(f32(ctx.f31.f64 - ctx.f0.f64));
	// fsubs f2,f30,f13
	ctx.f2.f64 = f64(f32(ctx.f30.f64 - ctx.f13.f64));
	// bl 0x829ffda8
	ctx.lr = 0x82331668;
	sub_829FFDA8(ctx, base);
	// lfs f0,0(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// frsp f5,f1
	ctx.f5.f64 = f64(f32(ctx.f1.f64));
	// fsubs f0,f31,f0
	ctx.f0.f64 = f64(f32(ctx.f31.f64 - ctx.f0.f64));
	// lfs f13,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f13,f30,f13
	ctx.f13.f64 = f64(f32(ctx.f30.f64 - ctx.f13.f64));
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmuls f4,f5,f19
	ctx.f4.f64 = f64(f32(ctx.f5.f64 * ctx.f19.f64));
	// fmuls f2,f0,f0
	ctx.f2.f64 = f64(f32(ctx.f0.f64 * ctx.f0.f64));
	// fctiwz f3,f4
	ctx.f3.s64 = std::isnan(ctx.f4.f64) ? i64(INT_MIN) : (ctx.f4.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f4.f64));
	// stfiwx f3,0,r8
	REX_STORE_U32(ctx.r8.u32, ctx.f3.u32);
	// fmadds f1,f13,f13,f2
	ctx.f1.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f13.f64, ctx.f2.f64)));
	// bl 0x82a00128
	ctx.lr = 0x82331698;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// addi r6,r1,96
	ctx.r6.s64 = ctx.r1.s64 + 96;
	// addi r5,r1,104
	ctx.r5.s64 = ctx.r1.s64 + 104;
	// lfs f2,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f2.f64 = f64(temp.f32);
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// lfs f1,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// frsp f29,f0
	ctx.f29.f64 = f64(f32(ctx.f0.f64));
	// bl 0x82557a30
	ctx.lr = 0x823316BC;
	sub_82557A30(ctx, base);
	// bl 0x823127b0
	ctx.lr = 0x823316C0;
	sub_823127B0(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x8233178c
	if (ctx.cr6.eq) goto loc_8233178C;
	// li r11,0
	ctx.r11.s64 = 0;
	// lwz r30,80(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lfs f1,0(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f0,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f1,176(r1)
	temp.f32 = f32(ctx.f1.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, temp.u32);
	// stfs f0,180(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// stw r11,200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 200, ctx.r11.u32);
	// stfs f18,188(r1)
	temp.f32 = f32(ctx.f18.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 188, temp.u32);
	// stw r11,204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 204, ctx.r11.u32);
	// stfs f18,184(r1)
	temp.f32 = f32(ctx.f18.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, temp.u32);
	// lwz r11,0(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// stw r30,192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 192, ctx.r30.u32);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x8233170c
	if (!ctx.cr6.eq) goto loc_8233170C;
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r7,196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, ctx.r7.u32);
	// b 0x82331710
	goto loc_82331710;
loc_8233170C:
	// stw r23,196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, ctx.r23.u32);
loc_82331710:
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r6,r1,176
	ctx.r6.s64 = ctx.r1.s64 + 176;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r1,124
	ctx.r4.s64 = ctx.r1.s64 + 124;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x825564c0
	ctx.lr = 0x8233172C;
	sub_825564C0(ctx, base);
	// lfs f13,124(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 124);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f29
	ctx.cr6.Compare(ctx.f13.f64, ctx.f29.f64);
	// bge cr6,0x8233178c
	if (!ctx.cr6.lt) goto loc_8233178C;
	// bl 0x823127b0
	ctx.lr = 0x8233173C;
	sub_823127B0(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x8233178c
	if (!ctx.cr6.eq) goto loc_8233178C;
	// extsw r6,r30
	ctx.r6.s64 = ctx.r30.s32;
	// lfs f30,0(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f30.f64 = f64(temp.f32);
	// std r6,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r6.u64);
	// lfd f12,80(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f11,f12
	ctx.f11.f64 = f64(ctx.f12.s64);
	// frsp f31,f11
	ctx.f31.f64 = f64(f32(ctx.f11.f64));
	// fmuls f1,f31,f17
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f17.f64));
	// bl 0x82a00130
	ctx.lr = 0x82331764;
	sub_82A00130(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lfs f10,124(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 124);
	ctx.f10.f64 = f64(temp.f32);
	// fmuls f1,f31,f17
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f17.f64));
	// lfs f29,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f29.f64 = f64(temp.f32);
	// frsp f9,f0
	ctx.f9.f64 = f64(f32(ctx.f0.f64));
	// fmadds f31,f9,f10,f30
	ctx.f31.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f10.f64, ctx.f30.f64)));
	// bl 0x82a00208
	ctx.lr = 0x82331780;
	sub_82A00208(ctx, base);
	// frsp f7,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f7.f64 = f64(f32(ctx.f1.f64));
	// lfs f8,124(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 124);
	ctx.f8.f64 = f64(temp.f32);
	// fmadds f30,f7,f8,f29
	ctx.f30.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f8.f64, ctx.f29.f64)));
loc_8233178C:
	// lwz r5,100(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// lwz r4,92(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// addi r28,r4,4
	ctx.r28.s64 = ctx.r4.s64 + 4;
	// mr r22,r4
	ctx.r22.u64 = ctx.r4.u64;
	// lfs f26,84(r5)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 84);
	ctx.f26.f64 = f64(temp.f32);
	// fmr f29,f26
	ctx.f29.f64 = ctx.f26.f64;
loc_823317A4:
	// mr r30,r28
	ctx.r30.u64 = ctx.r28.u64;
	// li r29,15
	ctx.r29.s64 = 15;
loc_823317AC:
	// lfs f0,0(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f0,f0,f28
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f28.f64));
	// lfs f13,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f13,f13,f30
	ctx.f13.f64 = f64(f32(ctx.f13.f64 - ctx.f30.f64));
	// lfs f12,-4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + -4);
	ctx.f12.f64 = f64(temp.f32);
	// fsubs f12,f12,f31
	ctx.f12.f64 = f64(f32(ctx.f12.f64 - ctx.f31.f64));
	// fmuls f6,f0,f0
	ctx.f6.f64 = f64(f32(ctx.f0.f64 * ctx.f0.f64));
	// fmadds f5,f13,f13,f6
	ctx.f5.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f13.f64, ctx.f6.f64)));
	// fmadds f1,f12,f12,f5
	ctx.f1.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f12.f64, ctx.f5.f64)));
	// bl 0x82a00128
	ctx.lr = 0x823317D4;
	sub_82A00128(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// fcmpu cr6,f29,f0
	ctx.cr6.Compare(ctx.f29.f64, ctx.f0.f64);
	// ble cr6,0x823317e4
	if (!ctx.cr6.gt) goto loc_823317E4;
	// fmr f29,f0
	ctx.f29.f64 = ctx.f0.f64;
loc_823317E4:
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r30,r30,16
	ctx.r30.s64 = ctx.r30.s64 + 16;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x823317ac
	if (!ctx.cr6.eq) goto loc_823317AC;
	// addi r28,r28,512
	ctx.r28.s64 = ctx.r28.s64 + 512;
	// addi r3,r22,1028
	ctx.r3.s64 = ctx.r22.s64 + 1028;
	// cmpw cr6,r28,r3
	ctx.cr6.Compare<i32>(ctx.r28.s32, ctx.r3.s32, ctx.xer);
	// blt cr6,0x823317a4
	if (ctx.cr6.lt) goto loc_823317A4;
	// lwz r10,120(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	// li r17,0
	ctx.r17.s64 = 0;
	// mr r30,r17
	ctx.r30.u64 = ctx.r17.u64;
	// lfs f0,148(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 148);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f29,f0
	ctx.cr6.Compare(ctx.f29.f64, ctx.f0.f64);
	// bge cr6,0x8233184c
	if (!ctx.cr6.lt) goto loc_8233184C;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f4,104(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 104);
	ctx.f4.f64 = f64(temp.f32);
	// lfs f0,-9256(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9256);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f4,f0
	ctx.cr6.Compare(ctx.f4.f64, ctx.f0.f64);
	// bge cr6,0x82331834
	if (!ctx.cr6.lt) goto loc_82331834;
	// stfs f0,104(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 104, temp.u32);
loc_82331834:
	// lfs f3,0(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 0);
	ctx.f3.f64 = f64(temp.f32);
	// fcmpu cr6,f3,f0
	ctx.cr6.Compare(ctx.f3.f64, ctx.f0.f64);
	// bge cr6,0x8233184c
	if (!ctx.cr6.lt) goto loc_8233184C;
	// li r15,1
	ctx.r15.s64 = 1;
	// mr r30,r15
	ctx.r30.u64 = ctx.r15.u64;
	// b 0x82331850
	goto loc_82331850;
loc_8233184C:
	// li r15,1
	ctx.r15.s64 = 1;
loc_82331850:
	// fcmpu cr6,f29,f23
	ctx.cr6.Compare(ctx.f29.f64, ctx.f23.f64);
	// bge cr6,0x82331880
	if (!ctx.cr6.lt) goto loc_82331880;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f2,104(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 104);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f0,-9260(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9260);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f2,f0
	ctx.cr6.Compare(ctx.f2.f64, ctx.f0.f64);
	// bge cr6,0x82331870
	if (!ctx.cr6.lt) goto loc_82331870;
	// stfs f0,104(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 104, temp.u32);
loc_82331870:
	// lfs f1,0(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	ctx.cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// bge cr6,0x82331880
	if (!ctx.cr6.lt) goto loc_82331880;
	// mr r30,r15
	ctx.r30.u64 = ctx.r15.u64;
loc_82331880:
	// lwz r11,2468(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2468);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bge cr6,0x82331944
	if (!ctx.cr6.lt) goto loc_82331944;
	// lfs f0,2456(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 2456);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f28,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f28.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f16
	ctx.cr6.Compare(ctx.f0.f64, ctx.f16.f64);
	// beq cr6,0x823318fc
	if (ctx.cr6.eq) goto loc_823318FC;
	// fcmpu cr6,f0,f28
	ctx.cr6.Compare(ctx.f0.f64, ctx.f28.f64);
	// beq cr6,0x823318fc
	if (ctx.cr6.eq) goto loc_823318FC;
	// fcmpu cr6,f27,f24
	ctx.cr6.Compare(ctx.f27.f64, ctx.f24.f64);
	// blt cr6,0x823318b8
	if (ctx.cr6.lt) goto loc_823318B8;
	// lfs f13,0(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f25
	ctx.cr6.Compare(ctx.f13.f64, ctx.f25.f64);
	// bge cr6,0x823318fc
	if (!ctx.cr6.lt) goto loc_823318FC;
loc_823318B8:
	// fcmpu cr6,f0,f18
	ctx.cr6.Compare(ctx.f0.f64, ctx.f18.f64);
	// bne cr6,0x823318e8
	if (!ctx.cr6.eq) goto loc_823318E8;
	// bl 0x8231f290
	ctx.lr = 0x823318C4;
	sub_8231F290(ctx, base);
	// clrlwi r10,r3,31
	ctx.r10.u64 = ctx.r3.u32 & 0x1;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq cr6,0x823318dc
	if (ctx.cr6.eq) goto loc_823318DC;
	// fmr f0,f16
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f16.f64;
	// stfs f0,2456(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2456, temp.u32);
	// b 0x823318fc
	goto loc_823318FC;
loc_823318DC:
	// fmr f0,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f28.f64;
	// stfs f0,2456(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 2456, temp.u32);
	// b 0x823318fc
	goto loc_823318FC;
loc_823318E8:
	// fcmpu cr6,f0,f18
	ctx.cr6.Compare(ctx.f0.f64, ctx.f18.f64);
	// bge cr6,0x823318f8
	if (!ctx.cr6.lt) goto loc_823318F8;
	// stfs f28,2456(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 2456, temp.u32);
	// b 0x823318fc
	goto loc_823318FC;
loc_823318F8:
	// stfs f16,2456(r31)
	temp.f32 = f32(ctx.f16.f64);
	REX_STORE_U32(ctx.r31.u32 + 2456, temp.u32);
loc_823318FC:
	// lwz r16,88(r1)
	ctx.r16.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lbz r11,55(r16)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r16.u32 + 55);
	// cmplwi cr6,r11,10
	ctx.cr6.Compare<u32>(ctx.r11.u32, 10, ctx.xer);
	// beq cr6,0x8233191c
	if (ctx.cr6.eq) goto loc_8233191C;
	// cmplwi cr6,r11,11
	ctx.cr6.Compare<u32>(ctx.r11.u32, 11, ctx.xer);
	// beq cr6,0x8233191c
	if (ctx.cr6.eq) goto loc_8233191C;
	// cmplwi cr6,r11,12
	ctx.cr6.Compare<u32>(ctx.r11.u32, 12, ctx.xer);
	// bne cr6,0x82331920
	if (!ctx.cr6.eq) goto loc_82331920;
loc_8233191C:
	// stfs f16,2456(r31)
	temp.f32 = f32(ctx.f16.f64);
	REX_STORE_U32(ctx.r31.u32 + 2456, temp.u32);
loc_82331920:
	// lbz r11,211(r16)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r16.u32 + 211);
	// cmplwi cr6,r11,10
	ctx.cr6.Compare<u32>(ctx.r11.u32, 10, ctx.xer);
	// beq cr6,0x8233193c
	if (ctx.cr6.eq) goto loc_8233193C;
	// cmplwi cr6,r11,11
	ctx.cr6.Compare<u32>(ctx.r11.u32, 11, ctx.xer);
	// beq cr6,0x8233193c
	if (ctx.cr6.eq) goto loc_8233193C;
	// cmplwi cr6,r11,12
	ctx.cr6.Compare<u32>(ctx.r11.u32, 12, ctx.xer);
	// bne cr6,0x82331948
	if (!ctx.cr6.eq) goto loc_82331948;
loc_8233193C:
	// stfs f28,2456(r31)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + 2456, temp.u32);
	// b 0x82331948
	goto loc_82331948;
loc_82331944:
	// lwz r16,88(r1)
	ctx.r16.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
loc_82331948:
	// lwz r11,3820(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// lwz r18,128(r1)
	ctx.r18.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x82331990
	if (ctx.cr6.gt) goto loc_82331990;
	// mulli r11,r11,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// lbz r9,3836(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x82331990
	if (ctx.cr6.eq) goto loc_82331990;
	// lbz r11,3839(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// cmpwi cr6,r11,8
	ctx.cr6.Compare<i32>(ctx.r11.s32, 8, ctx.xer);
	// bne cr6,0x82331990
	if (!ctx.cr6.eq) goto loc_82331990;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f12,104(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 104);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f0,-14364(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14364);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	ctx.cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// bge cr6,0x82331990
	if (!ctx.cr6.lt) goto loc_82331990;
	// stfs f0,104(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 104, temp.u32);
loc_82331990:
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// beq cr6,0x823319a0
	if (ctx.cr6.eq) goto loc_823319A0;
	// fmr f3,f15
	ctx.f3.f64 = ctx.f15.f64;
	// b 0x823319a4
	goto loc_823319A4;
loc_823319A0:
	// fmr f3,f14
	ctx.f3.f64 = ctx.f14.f64;
loc_823319A4:
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// lfs f1,104(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 104);
	ctx.f1.f64 = f64(temp.f32);
	// fmr f4,f20
	ctx.f4.f64 = ctx.f20.f64;
	// fmr f2,f18
	ctx.f2.f64 = ctx.f18.f64;
	// bl 0x8230f130
	ctx.lr = 0x823319B8;
	sub_8230F130(ctx, base);
	// lbz r11,1(r16)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r16.u32 + 1);
	// fmr f27,f16
	ctx.fpscr.DisableFlushMode();
	ctx.f27.f64 = ctx.f16.f64;
	// cmplwi cr6,r11,9
	ctx.cr6.Compare<u32>(ctx.r11.u32, 9, ctx.xer);
	// beq cr6,0x82331a04
	if (ctx.cr6.eq) goto loc_82331A04;
	// lbz r10,157(r16)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r16.u32 + 157);
	// cmplwi cr6,r10,9
	ctx.cr6.Compare<u32>(ctx.r10.u32, 9, ctx.xer);
	// beq cr6,0x82331a04
	if (ctx.cr6.eq) goto loc_82331A04;
	// cmplwi cr6,r11,8
	ctx.cr6.Compare<u32>(ctx.r11.u32, 8, ctx.xer);
	// beq cr6,0x82331a04
	if (ctx.cr6.eq) goto loc_82331A04;
	// cmplwi cr6,r10,8
	ctx.cr6.Compare<u32>(ctx.r10.u32, 8, ctx.xer);
	// beq cr6,0x82331a04
	if (ctx.cr6.eq) goto loc_82331A04;
	// cmplwi cr6,r11,17
	ctx.cr6.Compare<u32>(ctx.r11.u32, 17, ctx.xer);
	// beq cr6,0x82331a04
	if (ctx.cr6.eq) goto loc_82331A04;
	// cmplwi cr6,r10,17
	ctx.cr6.Compare<u32>(ctx.r10.u32, 17, ctx.xer);
	// beq cr6,0x82331a04
	if (ctx.cr6.eq) goto loc_82331A04;
	// cmplwi cr6,r11,18
	ctx.cr6.Compare<u32>(ctx.r11.u32, 18, ctx.xer);
	// beq cr6,0x82331a04
	if (ctx.cr6.eq) goto loc_82331A04;
	// cmplwi cr6,r10,18
	ctx.cr6.Compare<u32>(ctx.r10.u32, 18, ctx.xer);
	// bne cr6,0x82331a0c
	if (!ctx.cr6.eq) goto loc_82331A0C;
loc_82331A04:
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lfs f27,-31816(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -31816);
	ctx.f27.f64 = f64(temp.f32);
loc_82331A0C:
	// lbz r6,2496(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 2496);
	// mr r30,r17
	ctx.r30.u64 = ctx.r17.u64;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82331a20
	if (ctx.cr6.eq) goto loc_82331A20;
	// mr r30,r15
	ctx.r30.u64 = ctx.r15.u64;
loc_82331A20:
	// lwz r5,208(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 208);
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// bne cr6,0x82331b30
	if (!ctx.cr6.eq) goto loc_82331B30;
	// clrlwi r4,r30,24
	ctx.r4.u64 = ctx.r30.u32 & 0xFF;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8232f610
	ctx.lr = 0x82331A38;
	sub_8232F610(ctx, base);
	// mr r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	// cmpwi cr6,r24,0
	ctx.cr6.Compare<i32>(ctx.r24.s32, 0, ctx.xer);
	// beq cr6,0x82331b34
	if (ctx.cr6.eq) goto loc_82331B34;
	// lfs f0,14864(r26)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 14864);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f16
	ctx.cr6.Compare(ctx.f0.f64, ctx.f16.f64);
	// bso cr6,0x82331b30
	if (ctx.cr6.so) goto loc_82331B30;
	// blt cr6,0x82331b30
	if (ctx.cr6.lt) goto loc_82331B30;
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// addi r11,r11,-30384
	ctx.r11.s64 = ctx.r11.s64 + -30384;
	// lbz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// extsb r4,r10
	ctx.r4.s64 = ctx.r10.s8;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// blt cr6,0x82331ac8
	if (ctx.cr6.lt) goto loc_82331AC8;
loc_82331A70:
	// addi r11,r16,1
	ctx.r11.s64 = ctx.r16.s64 + 1;
loc_82331A74:
	// lbz r3,31(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 31);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82331aa8
	if (ctx.cr6.eq) goto loc_82331AA8;
	// lbz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + 0);
	// lbz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// extsb r7,r9
	ctx.r7.s64 = ctx.r9.s8;
	// cmpw cr6,r7,r8
	ctx.cr6.Compare<i32>(ctx.r7.s32, ctx.r8.s32, ctx.xer);
	// bne cr6,0x82331aa8
	if (!ctx.cr6.eq) goto loc_82331AA8;
	// lhz r6,2(r10)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r10.u32 + 2);
	// lhz r5,47(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 47);
	// extsh r4,r6
	ctx.r4.s64 = ctx.r6.s16;
	// cmpw cr6,r4,r5
	ctx.cr6.Compare<i32>(ctx.r4.s32, ctx.r5.s32, ctx.xer);
	// beq cr6,0x82331b28
	if (ctx.cr6.eq) goto loc_82331B28;
loc_82331AA8:
	// addi r11,r11,156
	ctx.r11.s64 = ctx.r11.s64 + 156;
	// addi r3,r16,313
	ctx.r3.s64 = ctx.r16.s64 + 313;
	// cmpw cr6,r11,r3
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r3.s32, ctx.xer);
	// blt cr6,0x82331a74
	if (ctx.cr6.lt) goto loc_82331A74;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// lbz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r10.u32 + 0);
	// cmplwi cr6,r11,128
	ctx.cr6.Compare<u32>(ctx.r11.u32, 128, ctx.xer);
	// blt cr6,0x82331a70
	if (ctx.cr6.lt) goto loc_82331A70;
loc_82331AC8:
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_82331ACC:
	// cntlzw r10,r11
	ctx.r10.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r24,r10,27,31,31
	ctx.r24.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// cmpwi cr6,r24,0
	ctx.cr6.Compare<i32>(ctx.r24.s32, 0, ctx.xer);
	// beq cr6,0x82331b34
	if (ctx.cr6.eq) goto loc_82331B34;
	// bl 0x8231f290
	ctx.lr = 0x82331AE0;
	sub_8231F290(ctx, base);
	// lis r9,26214
	ctx.r9.s64 = 1717960704;
	// ori r8,r9,26215
	ctx.r8.u64 = ctx.r9.u64 | 26215;
	// mulhw r7,r3,r8
	ctx.r7.s64 = (static_cast<i64>(ctx.r3.s32) * static_cast<i64>(ctx.r8.s32)) >> 32;
	// srawi r11,r7,1
	ctx.xer.ca = (ctx.r7.s32 < 0) & ((ctx.r7.u32 & 0x1) != 0);
	ctx.r11.s64 = ctx.r7.s32 >> 1;
	// rlwinm r10,r11,1,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// subf r5,r6,r3
	ctx.r5.u64 = ctx.r3.u64 - ctx.r6.u64;
	// cmpwi cr6,r5,2
	ctx.cr6.Compare<i32>(ctx.r5.s32, 2, ctx.xer);
	// bgt cr6,0x82331b30
	if (ctx.cr6.gt) goto loc_82331B30;
	// mr r24,r15
	ctx.r24.u64 = ctx.r15.u64;
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// beq cr6,0x82331b20
	if (ctx.cr6.eq) goto loc_82331B20;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_82331B20:
	// stb r11,2496(r31)
	REX_STORE_U8(ctx.r31.u32 + 2496, ctx.r11.u8);
	// b 0x82331b34
	goto loc_82331B34;
loc_82331B28:
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// b 0x82331acc
	goto loc_82331ACC;
loc_82331B30:
	// mr r24,r17
	ctx.r24.u64 = ctx.r17.u64;
loc_82331B34:
	// lwz r30,132(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 132);
	// mr r27,r17
	ctx.r27.u64 = ctx.r17.u64;
	// lbz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// beq cr6,0x82331bb0
	if (ctx.cr6.eq) goto loc_82331BB0;
	// lwz r11,3820(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x82331b78
	if (ctx.cr6.gt) goto loc_82331B78;
	// mulli r11,r11,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// lbz r3,3836(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82331b78
	if (ctx.cr6.eq) goto loc_82331B78;
	// lbz r11,3839(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// cmpwi cr6,r11,8
	ctx.cr6.Compare<i32>(ctx.r11.s32, 8, ctx.xer);
	// beq cr6,0x82331bb0
	if (ctx.cr6.eq) goto loc_82331BB0;
loc_82331B78:
	// lwz r11,3812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// lbz r8,26036(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 26036);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x82331b94
	if (ctx.cr6.eq) goto loc_82331B94;
	// lwz r7,216(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 216);
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// bne cr6,0x82331bac
	if (!ctx.cr6.eq) goto loc_82331BAC;
loc_82331B94:
	// lbz r6,26064(r11)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r11.u32 + 26064);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82331bb0
	if (ctx.cr6.eq) goto loc_82331BB0;
	// lwz r5,116(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// beq cr6,0x82331bb0
	if (ctx.cr6.eq) goto loc_82331BB0;
loc_82331BAC:
	// mr r27,r15
	ctx.r27.u64 = ctx.r15.u64;
loc_82331BB0:
	// lwz r11,3820(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x82331c40
	if (ctx.cr6.gt) goto loc_82331C40;
	// mulli r11,r11,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// lbz r4,3836(r11)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x82331c40
	if (ctx.cr6.eq) goto loc_82331C40;
	// lbz r11,3839(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// cmpwi cr6,r11,18
	ctx.cr6.Compare<i32>(ctx.r11.s32, 18, ctx.xer);
	// bne cr6,0x82331c40
	if (!ctx.cr6.eq) goto loc_82331C40;
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// beq cr6,0x82331ca0
	if (ctx.cr6.eq) goto loc_82331CA0;
	// lwz r11,3812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// lbz r3,26036(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 26036);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82331c0c
	if (ctx.cr6.eq) goto loc_82331C0C;
	// lbz r8,26101(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 26101);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x82331c0c
	if (!ctx.cr6.eq) goto loc_82331C0C;
	// lwz r7,216(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 216);
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// beq cr6,0x82331c30
	if (ctx.cr6.eq) goto loc_82331C30;
loc_82331C0C:
	// lbz r6,26064(r11)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r11.u32 + 26064);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82331c40
	if (ctx.cr6.eq) goto loc_82331C40;
	// lbz r5,26137(r11)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r11.u32 + 26137);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x82331c40
	if (!ctx.cr6.eq) goto loc_82331C40;
	// lwz r4,116(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// bne cr6,0x82331c40
	if (!ctx.cr6.eq) goto loc_82331C40;
loc_82331C30:
	// lwz r3,3872(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 3872);
	// cmpwi cr6,r3,7
	ctx.cr6.Compare<i32>(ctx.r3.s32, 7, ctx.xer);
	// bne cr6,0x82331c40
	if (!ctx.cr6.eq) goto loc_82331C40;
	// mr r27,r15
	ctx.r27.u64 = ctx.r15.u64;
loc_82331C40:
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// beq cr6,0x82331ca0
	if (ctx.cr6.eq) goto loc_82331CA0;
	// lwz r11,0(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// stfs f18,224(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f18.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 224, temp.u32);
	// stfs f18,348(r1)
	temp.f32 = f32(ctx.f18.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 348, temp.u32);
	// stw r17,228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 228, ctx.r17.u32);
	// stfs f18,344(r1)
	temp.f32 = f32(ctx.f18.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 344, temp.u32);
	// stw r17,360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 360, ctx.r17.u32);
	// stfs f31,336(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 336, temp.u32);
	// stw r17,364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 364, ctx.r17.u32);
	// stfs f30,340(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 340, temp.u32);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x82331c7c
	if (!ctx.cr6.eq) goto loc_82331C7C;
	// stw r23,356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 356, ctx.r23.u32);
	// b 0x82331c84
	goto loc_82331C84;
loc_82331C7C:
	// li r11,4
	ctx.r11.s64 = 4;
	// stw r11,356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 356, ctx.r11.u32);
loc_82331C84:
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r6,r1,336
	ctx.r6.s64 = ctx.r1.s64 + 336;
	// addi r5,r1,224
	ctx.r5.s64 = ctx.r1.s64 + 224;
	// addi r4,r1,228
	ctx.r4.s64 = ctx.r1.s64 + 228;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x825558b8
	ctx.lr = 0x82331C9C;
	sub_825558B8(ctx, base);
	// lbz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
loc_82331CA0:
	// fcmpu cr6,f27,f29
	ctx.fpscr.DisableFlushMode();
	ctx.cr6.Compare(ctx.f27.f64, ctx.f29.f64);
	// ble cr6,0x82331ea0
	if (!ctx.cr6.gt) goto loc_82331EA0;
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// beq cr6,0x82331ea0
	if (ctx.cr6.eq) goto loc_82331EA0;
	// lbz r9,2572(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 2572);
	// extsb r8,r9
	ctx.r8.s64 = ctx.r9.s8;
	// cmpwi cr6,r8,2
	ctx.cr6.Compare<i32>(ctx.r8.s32, 2, ctx.xer);
	// bge cr6,0x82331ea0
	if (!ctx.cr6.lt) goto loc_82331EA0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stb r15,3843(r31)
	REX_STORE_U8(ctx.r31.u32 + 3843, ctx.r15.u8);
	// bl 0x8232f8d0
	ctx.lr = 0x82331CD0;
	sub_8232F8D0(ctx, base);
	// addi r29,r31,16
	ctx.r29.s64 = ctx.r31.s64 + 16;
	// lfs f13,24(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f10,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f9,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f9.f64 = f64(temp.f32);
	// fsubs f9,f9,f13
	ctx.f9.f64 = f64(f32(ctx.f9.f64 - ctx.f13.f64));
	// lfs f12,4324(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4324);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f0,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f10,f10,f0
	ctx.f10.f64 = f64(f32(ctx.f10.f64 - ctx.f0.f64));
	// lfs f11,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f8,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f8.f64 = f64(temp.f32);
	// fsubs f8,f8,f11
	ctx.f8.f64 = f64(f32(ctx.f8.f64 - ctx.f11.f64));
	// fmuls f9,f9,f12
	ctx.f9.f64 = f64(f32(ctx.f9.f64 * ctx.f12.f64));
	// fmuls f10,f10,f12
	ctx.f10.f64 = f64(f32(ctx.f10.f64 * ctx.f12.f64));
	// fmuls f12,f8,f12
	ctx.f12.f64 = f64(f32(ctx.f8.f64 * ctx.f12.f64));
	// fadds f30,f9,f13
	ctx.f30.f64 = f64(f32(ctx.f9.f64 + ctx.f13.f64));
	// fadds f31,f10,f0
	ctx.f31.f64 = f64(f32(ctx.f10.f64 + ctx.f0.f64));
	// fadds f28,f12,f11
	ctx.f28.f64 = f64(f32(ctx.f12.f64 + ctx.f11.f64));
	// fsubs f2,f30,f13
	ctx.f2.f64 = f64(f32(ctx.f30.f64 - ctx.f13.f64));
	// fsubs f1,f31,f0
	ctx.f1.f64 = f64(f32(ctx.f31.f64 - ctx.f0.f64));
	// bl 0x829ffda8
	ctx.lr = 0x82331D20;
	sub_829FFDA8(ctx, base);
	// lfs f0,0(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// frsp f7,f1
	ctx.f7.f64 = f64(f32(ctx.f1.f64));
	// fsubs f0,f31,f0
	ctx.f0.f64 = f64(f32(ctx.f31.f64 - ctx.f0.f64));
	// lfs f13,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f13,f30,f13
	ctx.f13.f64 = f64(f32(ctx.f30.f64 - ctx.f13.f64));
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// fmuls f6,f7,f19
	ctx.f6.f64 = f64(f32(ctx.f7.f64 * ctx.f19.f64));
	// fmuls f4,f0,f0
	ctx.f4.f64 = f64(f32(ctx.f0.f64 * ctx.f0.f64));
	// fctiwz f5,f6
	ctx.f5.s64 = std::isnan(ctx.f6.f64) ? i64(INT_MIN) : (ctx.f6.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f6.f64));
	// stfiwx f5,0,r7
	REX_STORE_U32(ctx.r7.u32, ctx.f5.u32);
	// fmadds f1,f13,f13,f4
	ctx.f1.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f13.f64, ctx.f4.f64)));
	// bl 0x82a00128
	ctx.lr = 0x82331D50;
	sub_82A00128(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// addi r6,r1,112
	ctx.r6.s64 = ctx.r1.s64 + 112;
	// addi r5,r1,132
	ctx.r5.s64 = ctx.r1.s64 + 132;
	// lfs f2,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f2.f64 = f64(temp.f32);
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// lfs f1,0(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// lwz r3,112(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	// frsp f29,f0
	ctx.f29.f64 = f64(f32(ctx.f0.f64));
	// bl 0x82557a30
	ctx.lr = 0x82331D74;
	sub_82557A30(ctx, base);
	// bl 0x823127b0
	ctx.lr = 0x82331D78;
	sub_823127B0(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82331e38
	if (ctx.cr6.eq) goto loc_82331E38;
	// lwz r30,80(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lfs f3,0(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f3.f64 = f64(temp.f32);
	// lwz r11,0(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// lfs f2,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f2.f64 = f64(temp.f32);
	// stfs f3,176(r1)
	temp.f32 = f32(ctx.f3.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, temp.u32);
	// stw r17,200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 200, ctx.r17.u32);
	// stfs f2,180(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// stw r17,204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 204, ctx.r17.u32);
	// stfs f18,188(r1)
	temp.f32 = f32(ctx.f18.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 188, temp.u32);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// stfs f18,184(r1)
	temp.f32 = f32(ctx.f18.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, temp.u32);
	// stw r30,192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 192, ctx.r30.u32);
	// stw r15,196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, ctx.r15.u32);
	// beq cr6,0x82331dbc
	if (ctx.cr6.eq) goto loc_82331DBC;
	// stw r23,196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, ctx.r23.u32);
loc_82331DBC:
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r6,r1,176
	ctx.r6.s64 = ctx.r1.s64 + 176;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r1,108
	ctx.r4.s64 = ctx.r1.s64 + 108;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x825564c0
	ctx.lr = 0x82331DD8;
	sub_825564C0(ctx, base);
	// lfs f1,108(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	ctx.f1.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f29
	ctx.cr6.Compare(ctx.f1.f64, ctx.f29.f64);
	// bge cr6,0x82331e38
	if (!ctx.cr6.lt) goto loc_82331E38;
	// bl 0x823127b0
	ctx.lr = 0x82331DE8;
	sub_823127B0(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82331e38
	if (!ctx.cr6.eq) goto loc_82331E38;
	// extsw r6,r30
	ctx.r6.s64 = ctx.r30.s32;
	// lfs f30,0(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 0);
	ctx.f30.f64 = f64(temp.f32);
	// std r6,216(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 216, ctx.r6.u64);
	// lfd f0,216(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 216);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f31,f13
	ctx.f31.f64 = f64(f32(ctx.f13.f64));
	// fmuls f1,f31,f17
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f17.f64));
	// bl 0x82a00130
	ctx.lr = 0x82331E10;
	sub_82A00130(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lfs f12,108(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	ctx.f12.f64 = f64(temp.f32);
	// fmuls f1,f31,f17
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f17.f64));
	// lfs f29,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f29.f64 = f64(temp.f32);
	// frsp f11,f0
	ctx.f11.f64 = f64(f32(ctx.f0.f64));
	// fmadds f31,f11,f12,f30
	ctx.f31.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f12.f64, ctx.f30.f64)));
	// bl 0x82a00208
	ctx.lr = 0x82331E2C;
	sub_82A00208(ctx, base);
	// frsp f9,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f9.f64 = f64(f32(ctx.f1.f64));
	// lfs f10,108(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	ctx.f10.f64 = f64(temp.f32);
	// fmadds f30,f9,f10,f29
	ctx.f30.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f10.f64, ctx.f29.f64)));
loc_82331E38:
	// fmr f29,f26
	ctx.fpscr.DisableFlushMode();
	ctx.f29.f64 = ctx.f26.f64;
	// addi r28,r22,4
	ctx.r28.s64 = ctx.r22.s64 + 4;
loc_82331E40:
	// mr r30,r28
	ctx.r30.u64 = ctx.r28.u64;
	// li r29,15
	ctx.r29.s64 = 15;
loc_82331E48:
	// lfs f0,0(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f0,f0,f28
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f28.f64));
	// lfs f13,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f13,f13,f30
	ctx.f13.f64 = f64(f32(ctx.f13.f64 - ctx.f30.f64));
	// lfs f12,-4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + -4);
	ctx.f12.f64 = f64(temp.f32);
	// fsubs f12,f12,f31
	ctx.f12.f64 = f64(f32(ctx.f12.f64 - ctx.f31.f64));
	// fmuls f8,f0,f0
	ctx.f8.f64 = f64(f32(ctx.f0.f64 * ctx.f0.f64));
	// fmadds f7,f13,f13,f8
	ctx.f7.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f13.f64, ctx.f8.f64)));
	// fmadds f1,f12,f12,f7
	ctx.f1.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f12.f64, ctx.f7.f64)));
	// bl 0x82a00128
	ctx.lr = 0x82331E70;
	sub_82A00128(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// fcmpu cr6,f29,f0
	ctx.cr6.Compare(ctx.f29.f64, ctx.f0.f64);
	// ble cr6,0x82331e80
	if (!ctx.cr6.gt) goto loc_82331E80;
	// fmr f29,f0
	ctx.f29.f64 = ctx.f0.f64;
loc_82331E80:
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r30,r30,16
	ctx.r30.s64 = ctx.r30.s64 + 16;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x82331e48
	if (!ctx.cr6.eq) goto loc_82331E48;
	// addi r28,r28,512
	ctx.r28.s64 = ctx.r28.s64 + 512;
	// addi r5,r22,1028
	ctx.r5.s64 = ctx.r22.s64 + 1028;
	// cmpw cr6,r28,r5
	ctx.cr6.Compare<i32>(ctx.r28.s32, ctx.r5.s32, ctx.xer);
	// blt cr6,0x82331e40
	if (ctx.cr6.lt) goto loc_82331E40;
loc_82331EA0:
	// lbz r4,35(r16)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r16.u32 + 35);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// bne cr6,0x82331eb8
	if (!ctx.cr6.eq) goto loc_82331EB8;
	// lbz r3,191(r16)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r16.u32 + 191);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82331ef4
	if (ctx.cr6.eq) goto loc_82331EF4;
loc_82331EB8:
	// lbz r11,3843(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 3843);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82331ef4
	if (!ctx.cr6.eq) goto loc_82331EF4;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r11,-14021(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -14021);
	// cmplwi cr6,r11,15
	ctx.cr6.Compare<u32>(ctx.r11.u32, 15, ctx.xer);
	// beq cr6,0x82331edc
	if (ctx.cr6.eq) goto loc_82331EDC;
	// cmplwi cr6,r11,16
	ctx.cr6.Compare<u32>(ctx.r11.u32, 16, ctx.xer);
	// bne cr6,0x82331eec
	if (!ctx.cr6.eq) goto loc_82331EEC;
loc_82331EDC:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r10,-13249(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + -13249);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x82331ef4
	if (!ctx.cr6.eq) goto loc_82331EF4;
loc_82331EEC:
	// mr r10,r15
	ctx.r10.u64 = ctx.r15.u64;
	// b 0x82331ef8
	goto loc_82331EF8;
loc_82331EF4:
	// mr r10,r17
	ctx.r10.u64 = ctx.r17.u64;
loc_82331EF8:
	// lwz r11,168(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 168);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82331f14
	if (ctx.cr6.eq) goto loc_82331F14;
	// lhz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// mr r11,r15
	ctx.r11.u64 = ctx.r15.u64;
	// cmplwi cr6,r9,12
	ctx.cr6.Compare<u32>(ctx.r9.u32, 12, ctx.xer);
	// blt cr6,0x82331f18
	if (ctx.cr6.lt) goto loc_82331F18;
loc_82331F14:
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_82331F18:
	// extsb r8,r11
	ctx.r8.s64 = ctx.r11.s8;
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// bne cr6,0x82331f30
	if (!ctx.cr6.eq) goto loc_82331F30;
	// lwz r7,136(r21)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r21.u32 + 136);
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// ble cr6,0x82331f68
	if (!ctx.cr6.gt) goto loc_82331F68;
loc_82331F30:
	// fcmpu cr6,f27,f29
	ctx.cr6.Compare(ctx.f27.f64, ctx.f29.f64);
	// ble cr6,0x82331f44
	if (!ctx.cr6.gt) goto loc_82331F44;
	// lbz r6,2574(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 2574);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x82331f68
	if (!ctx.cr6.eq) goto loc_82331F68;
loc_82331F44:
	// cmpwi cr6,r24,0
	ctx.cr6.Compare<i32>(ctx.r24.s32, 0, ctx.xer);
	// bne cr6,0x82331f68
	if (!ctx.cr6.eq) goto loc_82331F68;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x82331f68
	if (!ctx.cr6.eq) goto loc_82331F68;
	// cmpwi cr6,r27,0
	ctx.cr6.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// bne cr6,0x82331f68
	if (!ctx.cr6.eq) goto loc_82331F68;
	// lbz r5,2573(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 2573);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x82332238
	if (ctx.cr6.eq) goto loc_82332238;
loc_82331F68:
	// lwz r9,3820(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// cmplwi cr6,r9,4
	ctx.cr6.Compare<u32>(ctx.r9.u32, 4, ctx.xer);
	// bgt cr6,0x82331fbc
	if (ctx.cr6.gt) goto loc_82331FBC;
	// mulli r11,r9,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(4336));
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// lbz r4,3836(r11)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x82331fbc
	if (ctx.cr6.eq) goto loc_82331FBC;
	// lbz r11,3839(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// cmpwi cr6,r11,8
	ctx.cr6.Compare<i32>(ctx.r11.s32, 8, ctx.xer);
	// bne cr6,0x82331fbc
	if (!ctx.cr6.eq) goto loc_82331FBC;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// lwz r11,-10204(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -10204);
	// lwz r10,-10796(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + -10796);
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x82331fbc
	if (!ctx.cr6.eq) goto loc_82331FBC;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r3,-13998(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + -13998);
	// cmplwi cr6,r3,4
	ctx.cr6.Compare<u32>(ctx.r3.u32, 4, ctx.xer);
	// beq cr6,0x82332238
	if (ctx.cr6.eq) goto loc_82332238;
loc_82331FBC:
	// lwz r11,160(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 160);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x82332238
	if (!ctx.cr6.eq) goto loc_82332238;
	// cmplwi cr6,r9,4
	ctx.cr6.Compare<u32>(ctx.r9.u32, 4, ctx.xer);
	// bgt cr6,0x82331fec
	if (ctx.cr6.gt) goto loc_82331FEC;
	// mulli r11,r9,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(4336));
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// lbz r10,3836(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82331fec
	if (ctx.cr6.eq) goto loc_82331FEC;
	// lbz r10,3839(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 3839);
	// b 0x82331ff0
	goto loc_82331FF0;
loc_82331FEC:
	// mr r10,r17
	ctx.r10.u64 = ctx.r17.u64;
loc_82331FF0:
	// addi r11,r1,240
	ctx.r11.s64 = ctx.r1.s64 + 240;
	// cmpwi cr6,r10,8
	ctx.cr6.Compare<i32>(ctx.r10.s32, 8, ctx.xer);
	// std r17,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r17.u64);
	// std r17,8(r11)
	REX_STORE_U64(ctx.r11.u32 + 8, ctx.r17.u64);
	// std r17,16(r11)
	REX_STORE_U64(ctx.r11.u32 + 16, ctx.r17.u64);
	// std r17,24(r11)
	REX_STORE_U64(ctx.r11.u32 + 24, ctx.r17.u64);
	// std r17,32(r11)
	REX_STORE_U64(ctx.r11.u32 + 32, ctx.r17.u64);
	// sth r15,242(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 242, ctx.r15.u16);
	// bne cr6,0x8233208c
	if (!ctx.cr6.eq) goto loc_8233208C;
	// cmplwi cr6,r9,4
	ctx.cr6.Compare<u32>(ctx.r9.u32, 4, ctx.xer);
	// bgt cr6,0x82332180
	if (ctx.cr6.gt) goto loc_82332180;
	// mulli r11,r9,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(4336));
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// lbz r9,3836(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x82332180
	if (ctx.cr6.eq) goto loc_82332180;
	// li r7,8
	ctx.r7.s64 = 8;
	// stb r15,3121(r11)
	REX_STORE_U8(ctx.r11.u32 + 3121, ctx.r15.u8);
	// addi r8,r1,240
	ctx.r8.s64 = ctx.r1.s64 + 240;
	// addi r10,r11,3080
	ctx.r10.s64 = ctx.r11.s64 + 3080;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// li r9,10
	ctx.r9.s64 = 10;
	// stb r7,3120(r11)
	REX_STORE_U8(ctx.r11.u32 + 3120, ctx.r7.u8);
	// bne cr6,0x8233206c
	if (!ctx.cr6.eq) goto loc_8233206C;
	// mr r8,r17
	ctx.r8.u64 = ctx.r17.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82332058:
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82332058
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82332058;
	// sth r17,3082(r11)
	REX_STORE_U16(ctx.r11.u32 + 3082, ctx.r17.u16);
	// b 0x82332180
	goto loc_82332180;
loc_8233206C:
	// addi r11,r1,240
	ctx.r11.s64 = ctx.r1.s64 + 240;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82332074:
	// lwz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r6,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r6.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82332074
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82332074;
	// b 0x82332180
	goto loc_82332180;
loc_8233208C:
	// cmpwi cr6,r10,16
	ctx.cr6.Compare<i32>(ctx.r10.s32, 16, ctx.xer);
	// bne cr6,0x8233210c
	if (!ctx.cr6.eq) goto loc_8233210C;
	// cmplwi cr6,r9,4
	ctx.cr6.Compare<u32>(ctx.r9.u32, 4, ctx.xer);
	// bgt cr6,0x82332180
	if (ctx.cr6.gt) goto loc_82332180;
	// mulli r11,r9,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(4336));
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// lbz r5,3836(r11)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x82332180
	if (ctx.cr6.eq) goto loc_82332180;
	// li r3,16
	ctx.r3.s64 = 16;
	// stb r15,3121(r11)
	REX_STORE_U8(ctx.r11.u32 + 3121, ctx.r15.u8);
	// addi r4,r1,240
	ctx.r4.s64 = ctx.r1.s64 + 240;
	// addi r10,r11,3080
	ctx.r10.s64 = ctx.r11.s64 + 3080;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// li r9,10
	ctx.r9.s64 = 10;
	// stb r3,3120(r11)
	REX_STORE_U8(ctx.r11.u32 + 3120, ctx.r3.u8);
	// bne cr6,0x823320ec
	if (!ctx.cr6.eq) goto loc_823320EC;
	// mr r8,r17
	ctx.r8.u64 = ctx.r17.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_823320D8:
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x823320d8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_823320D8;
	// sth r17,3082(r11)
	REX_STORE_U16(ctx.r11.u32 + 3082, ctx.r17.u16);
	// b 0x82332180
	goto loc_82332180;
loc_823320EC:
	// addi r11,r1,240
	ctx.r11.s64 = ctx.r1.s64 + 240;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_823320F4:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x823320f4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_823320F4;
	// b 0x82332180
	goto loc_82332180;
loc_8233210C:
	// cmplwi cr6,r9,4
	ctx.cr6.Compare<u32>(ctx.r9.u32, 4, ctx.xer);
	// bgt cr6,0x82332180
	if (ctx.cr6.gt) goto loc_82332180;
	// mulli r11,r9,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(4336));
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// lbz r8,3836(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x82332180
	if (ctx.cr6.eq) goto loc_82332180;
	// li r6,18
	ctx.r6.s64 = 18;
	// stb r15,3121(r11)
	REX_STORE_U8(ctx.r11.u32 + 3121, ctx.r15.u8);
	// addi r7,r1,240
	ctx.r7.s64 = ctx.r1.s64 + 240;
	// addi r10,r11,3080
	ctx.r10.s64 = ctx.r11.s64 + 3080;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// li r9,10
	ctx.r9.s64 = 10;
	// stb r6,3120(r11)
	REX_STORE_U8(ctx.r11.u32 + 3120, ctx.r6.u8);
	// bne cr6,0x82332164
	if (!ctx.cr6.eq) goto loc_82332164;
	// mr r8,r17
	ctx.r8.u64 = ctx.r17.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82332150:
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82332150
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82332150;
	// sth r17,3082(r11)
	REX_STORE_U16(ctx.r11.u32 + 3082, ctx.r17.u16);
	// b 0x82332180
	goto loc_82332180;
loc_82332164:
	// addi r11,r1,240
	ctx.r11.s64 = ctx.r1.s64 + 240;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8233216C:
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r5,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r5.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x8233216c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8233216C;
loc_82332180:
	// stfs f16,2492(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f16.f64);
	REX_STORE_U32(ctx.r31.u32 + 2492, temp.u32);
	// cmpwi cr6,r24,0
	ctx.cr6.Compare<i32>(ctx.r24.s32, 0, ctx.xer);
	// beq cr6,0x82332190
	if (ctx.cr6.eq) goto loc_82332190;
	// stfs f21,2492(r31)
	temp.f32 = f32(ctx.f21.f64);
	REX_STORE_U32(ctx.r31.u32 + 2492, temp.u32);
loc_82332190:
	// lwz r11,3820(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3820);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x82332230
	if (ctx.cr6.gt) goto loc_82332230;
	// mulli r10,r11,4336
	ctx.r10.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r10,r10,r18
	ctx.r10.u64 = ctx.r10.u64 + ctx.r18.u64;
	// lbz r4,3836(r10)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r10.u32 + 3836);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x82332230
	if (ctx.cr6.eq) goto loc_82332230;
	// lbz r10,3839(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 3839);
	// cmpwi cr6,r10,20
	ctx.cr6.Compare<i32>(ctx.r10.s32, 20, ctx.xer);
	// bne cr6,0x82332230
	if (!ctx.cr6.eq) goto loc_82332230;
	// lbz r9,3840(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 3840);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// bgt cr6,0x82332230
	if (ctx.cr6.gt) goto loc_82332230;
	// mulli r11,r11,4336
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(4336));
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// lbz r3,3836(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 3836);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82332230
	if (ctx.cr6.eq) goto loc_82332230;
	// cmpwi cr6,r9,21
	ctx.cr6.Compare<i32>(ctx.r9.s32, 21, ctx.xer);
	// bne cr6,0x82332204
	if (!ctx.cr6.eq) goto loc_82332204;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lbz r10,6395(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 6395);
	// cmplwi cr6,r10,3
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3, ctx.xer);
	// beq cr6,0x823321fc
	if (ctx.cr6.eq) goto loc_823321FC;
	// cmplwi cr6,r10,2
	ctx.cr6.Compare<u32>(ctx.r10.u32, 2, ctx.xer);
	// bne cr6,0x82332204
	if (!ctx.cr6.eq) goto loc_82332204;
loc_823321FC:
	// cmplwi cr6,r10,2
	ctx.cr6.Compare<u32>(ctx.r10.u32, 2, ctx.xer);
	// bne cr6,0x82332230
	if (!ctx.cr6.eq) goto loc_82332230;
loc_82332204:
	// mr r7,r9
	ctx.r7.u64 = ctx.r9.u64;
	// stb r15,3121(r11)
	REX_STORE_U8(ctx.r11.u32 + 3121, ctx.r15.u8);
	// addi r10,r11,3080
	ctx.r10.s64 = ctx.r11.s64 + 3080;
	// mr r8,r17
	ctx.r8.u64 = ctx.r17.u64;
	// li r9,10
	ctx.r9.s64 = 10;
	// stb r7,3120(r11)
	REX_STORE_U8(ctx.r11.u32 + 3120, ctx.r7.u8);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82332220:
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82332220
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82332220;
	// sth r17,3082(r11)
	REX_STORE_U16(ctx.r11.u32 + 3082, ctx.r17.u16);
loc_82332230:
	// stb r17,2573(r31)
	REX_STORE_U8(ctx.r31.u32 + 2573, ctx.r17.u8);
	// stb r15,2574(r31)
	REX_STORE_U8(ctx.r31.u32 + 2574, ctx.r15.u8);
loc_82332238:
	// lbz r6,3843(r31)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + 3843);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82332280
	if (ctx.cr6.eq) goto loc_82332280;
	// lbz r5,-13977(r19)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r19.u32 + -13977);
	// lbz r4,3859(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 3859);
	// lbzx r3,r5,r20
	ctx.r3.u64 = REX_LOAD_U8(ctx.r5.u32 + ctx.r20.u32);
	// cmplw cr6,r3,r4
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r4.u32, ctx.xer);
	// bne cr6,0x8233227c
	if (!ctx.cr6.eq) goto loc_8233227C;
	// lwz r11,3812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 3812);
	// lbz r9,1(r16)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r16.u32 + 1);
	// lbz r8,26092(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 26092);
	// cmplw cr6,r9,r8
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
	// bne cr6,0x8233227c
	if (!ctx.cr6.eq) goto loc_8233227C;
	// lbz r7,26128(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 26128);
	// lbz r5,157(r16)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r16.u32 + 157);
	// cmplw cr6,r5,r7
	ctx.cr6.Compare<u32>(ctx.r5.u32, ctx.r7.u32, ctx.xer);
	// beq cr6,0x82332280
	if (ctx.cr6.eq) goto loc_82332280;
loc_8233227C:
	// stb r15,3846(r31)
	REX_STORE_U8(ctx.r31.u32 + 3846, ctx.r15.u8);
loc_82332280:
	// addi r1,r1,848
	ctx.r1.s64 = ctx.r1.s64 + 848;
	// addi r12,r1,-152
	ctx.r12.s64 = ctx.r1.s64 + -152;
	// bl 0x82a03a8c
	ctx.lr = 0x8233228C;
	__restfpr_14(ctx, base);
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_824EF6F0) {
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
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// addi r11,r11,11724
	ctx.r11.s64 = ctx.r11.s64 + 11724;
	// lbz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x824ef724
	if (ctx.cr6.eq) goto loc_824EF724;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r10,31428(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 31428);
	// subf r11,r11,r10
	ctx.r11.u64 = ctx.r10.u64 - ctx.r11.u64;
	// b 0x824ef728
	goto loc_824EF728;
loc_824EF724:
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
loc_824EF728:
	// lis r9,27670
	ctx.r9.s64 = 1813381120;
	// ori r8,r9,49517
	ctx.r8.u64 = ctx.r9.u64 | 49517;
	// mulhwu r10,r11,r8
	ctx.r10.u64 = (static_cast<u64>(ctx.r11.u32) * static_cast<u64>(ctx.r8.u32)) >> 32;
	// subf r7,r10,r11
	ctx.r7.u64 = ctx.r11.u64 - ctx.r10.u64;
	// rlwinm r9,r7,31,1,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 31) & 0x7FFFFFFF;
	// add r6,r9,r10
	ctx.r6.u64 = ctx.r9.u64 + ctx.r10.u64;
	// rlwinm r5,r6,26,6,31
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 26) & 0x3FFFFFF;
	// mulli r4,r5,90
	ctx.r4.s64 = static_cast<i64>(ctx.r5.u64 * static_cast<u64>(90));
	// subf r3,r4,r11
	ctx.r3.u64 = ctx.r11.u64 - ctx.r4.u64;
	// clrldi r11,r3,32
	ctx.r11.u64 = ctx.r3.u64 & 0xFFFFFFFF;
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// lfd f0,88(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f12,24640(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24640);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// frsp f0,f13
	ctx.f0.f64 = f64(f32(ctx.f13.f64));
	// lfd f13,-10208(r11)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r11.u32 + -10208);
	// fres f13,f13
	ctx.f13.f64 = f64(f32(1.0 / ctx.f13.f64));
	// fcmpu cr6,f0,f12
	ctx.cr6.Compare(ctx.f0.f64, ctx.f12.f64);
	// bge cr6,0x824ef784
	if (!ctx.cr6.lt) goto loc_824EF784;
	// fmuls f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// b 0x824ef794
	goto loc_824EF794;
loc_824EF784:
	// fsubs f12,f0,f12
	ctx.f12.f64 = f64(f32(ctx.f0.f64 - ctx.f12.f64));
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// fnmsubs f0,f12,f13,f0
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f12.f64, ctx.f13.f64, -ctx.f0.f64)));
loc_824EF794:
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// fmuls f11,f0,f1
	ctx.f11.f64 = f64(f32(ctx.f0.f64 * ctx.f1.f64));
	// li r8,0
	ctx.r8.s64 = 0;
	// li r10,2
	ctx.r10.s64 = 2;
	// lis r3,22
	ctx.r3.s64 = 1441792;
	// addi r9,r1,88
	ctx.r9.s64 = ctx.r1.s64 + 88;
	// lfs f0,-2224(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2224);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// stw r8,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r8.u32);
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// stb r10,116(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 116, ctx.r10.u8);
	// lis r10,-32233
	ctx.r10.s64 = -2112421888;
	// lbz r6,119(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 119);
	// li r5,36
	ctx.r5.s64 = 36;
	// li r4,257
	ctx.r4.s64 = 257;
	// lfs f0,-2320(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2320);
	ctx.f0.f64 = f64(temp.f32);
	// ori r11,r3,172
	ctx.r11.u64 = ctx.r3.u64 | 172;
	// stfs f0,112(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// ori r8,r6,12
	ctx.r8.u64 = ctx.r6.u64 | 12;
	// lfs f0,-9508(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -9508);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f10,f11,f0
	ctx.f10.f64 = f64(f32(ctx.f11.f64 * ctx.f0.f64));
	// sth r5,96(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 96, ctx.r5.u16);
	// sth r4,98(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 98, ctx.r4.u16);
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// li r11,255
	ctx.r11.s64 = 255;
	// stb r8,119(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 119, ctx.r8.u8);
	// stb r11,81(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 81, ctx.r11.u8);
	// stb r11,82(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 82, ctx.r11.u8);
	// stb r11,83(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 83, ctx.r11.u8);
	// fctiwz f9,f10
	ctx.f9.s64 = std::isnan(ctx.f10.f64) ? i64(INT_MIN) : (ctx.f10.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f10.f64));
	// stfiwx f9,0,r9
	REX_STORE_U32(ctx.r9.u32, ctx.f9.u32);
	// lwz r10,88(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// cmpwi cr6,r10,255
	ctx.cr6.Compare<i32>(ctx.r10.s32, 255, ctx.xer);
	// bgt cr6,0x824ef820
	if (ctx.cr6.gt) goto loc_824EF820;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_824EF820:
	// stb r11,80(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 80, ctx.r11.u8);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// li r6,64
	ctx.r6.s64 = 64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lfs f0,-6364(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6364);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,120(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stb r6,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r6.u8);
	// stfs f0,124(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// lwz r5,80(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// stw r5,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r5.u32);
	// bl 0x823bb340
	ctx.lr = 0x824EF84C;
	sub_823BB340(ctx, base);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// lis r4,22
	ctx.r4.s64 = 1441792;
	// li r10,96
	ctx.r10.s64 = 96;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lfs f0,-1472(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -1472);
	ctx.f0.f64 = f64(temp.f32);
	// ori r11,r4,173
	ctx.r11.u64 = ctx.r4.u64 | 173;
	// stfs f0,112(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// stb r10,117(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 117, ctx.r10.u8);
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// bl 0x823bb340
	ctx.lr = 0x824EF874;
	sub_823BB340(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82504020) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x82504028;
	__savegprlr_23(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// addi r29,r11,7608
	ctx.r29.s64 = ctx.r11.s64 + 7608;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mulli r30,r28,156
	ctx.r30.s64 = static_cast<i64>(ctx.r28.u64 * static_cast<u64>(156));
	// addi r27,r11,15168
	ctx.r27.s64 = ctx.r11.s64 + 15168;
	// addi r11,r29,63
	ctx.r11.s64 = ctx.r29.s64 + 63;
	// mr r25,r3
	ctx.r25.u64 = ctx.r3.u64;
	// mr r24,r5
	ctx.r24.u64 = ctx.r5.u64;
	// add r31,r30,r27
	ctx.r31.u64 = ctx.r30.u64 + ctx.r27.u64;
	// lbzx r26,r30,r11
	ctx.r26.u64 = REX_LOAD_U8(ctx.r30.u32 + ctx.r11.u32);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// cmplwi cr6,r26,1
	ctx.cr6.Compare<u32>(ctx.r26.u32, 1, ctx.xer);
	// addi r23,r11,6424
	ctx.r23.s64 = ctx.r11.s64 + 6424;
	// beq cr6,0x82504164
	if (ctx.cr6.eq) goto loc_82504164;
	// mulli r10,r28,592
	ctx.r10.s64 = static_cast<i64>(ctx.r28.u64 * static_cast<u64>(592));
	// addi r9,r23,57
	ctx.r9.s64 = ctx.r23.s64 + 57;
	// lbzx r8,r10,r9
	ctx.r8.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r9.u32);
	// cmplwi cr6,r8,3
	ctx.cr6.Compare<u32>(ctx.r8.u32, 3, ctx.xer);
	// bge cr6,0x82504108
	if (!ctx.cr6.lt) goto loc_82504108;
	// li r4,5
	ctx.r4.s64 = 5;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82501870
	ctx.lr = 0x82504088;
	sub_82501870(ctx, base);
	// clrlwi r7,r3,24
	ctx.r7.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// bne cr6,0x82504108
	if (!ctx.cr6.eq) goto loc_82504108;
	// addi r6,r29,55
	ctx.r6.s64 = ctx.r29.s64 + 55;
	// lbzx r10,r30,r6
	ctx.r10.u64 = REX_LOAD_U8(ctx.r30.u32 + ctx.r6.u32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x825040c8
	if (!ctx.cr6.eq) goto loc_825040C8;
	// addi r5,r29,50
	ctx.r5.s64 = ctx.r29.s64 + 50;
	// lhzx r11,r30,r5
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + ctx.r5.u32);
	// cmplwi cr6,r11,50
	ctx.cr6.Compare<u32>(ctx.r11.u32, 50, ctx.xer);
	// beq cr6,0x825040bc
	if (ctx.cr6.eq) goto loc_825040BC;
	// cmplwi cr6,r11,51
	ctx.cr6.Compare<u32>(ctx.r11.u32, 51, ctx.xer);
	// bne cr6,0x825040c8
	if (!ctx.cr6.eq) goto loc_825040C8;
loc_825040BC:
	// addi r4,r29,28
	ctx.r4.s64 = ctx.r29.s64 + 28;
	// lwzx r3,r30,r4
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r4.u32);
	// b 0x82504100
	goto loc_82504100;
loc_825040C8:
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// bne cr6,0x825040f4
	if (!ctx.cr6.eq) goto loc_825040F4;
	// addi r10,r29,50
	ctx.r10.s64 = ctx.r29.s64 + 50;
	// lhzx r9,r30,r10
	ctx.r9.u64 = REX_LOAD_U16(ctx.r30.u32 + ctx.r10.u32);
	// cmplwi cr6,r9,56
	ctx.cr6.Compare<u32>(ctx.r9.u32, 56, ctx.xer);
	// bne cr6,0x825040f4
	if (!ctx.cr6.eq) goto loc_825040F4;
	// addi r8,r29,28
	ctx.r8.s64 = ctx.r29.s64 + 28;
	// lwzx r7,r30,r8
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r8.u32);
	// clrlwi r6,r7,16
	ctx.r6.u64 = ctx.r7.u32 & 0xFFFF;
	// stw r6,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r6.u32);
	// b 0x82504108
	goto loc_82504108;
loc_825040F4:
	// addi r5,r29,20
	ctx.r5.s64 = ctx.r29.s64 + 20;
	// lwzx r4,r30,r5
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r5.u32);
	// addi r3,r4,-32768
	ctx.r3.s64 = ctx.r4.s64 + -32768;
loc_82504100:
	// clrlwi r11,r3,16
	ctx.r11.u64 = ctx.r3.u32 & 0xFFFF;
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_82504108:
	// cmplwi cr6,r26,1
	ctx.cr6.Compare<u32>(ctx.r26.u32, 1, ctx.xer);
	// beq cr6,0x82504164
	if (ctx.cr6.eq) goto loc_82504164;
	// mulli r10,r28,592
	ctx.r10.s64 = static_cast<i64>(ctx.r28.u64 * static_cast<u64>(592));
	// addi r9,r23,57
	ctx.r9.s64 = ctx.r23.s64 + 57;
	// lbzx r8,r10,r9
	ctx.r8.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r9.u32);
	// cmplwi cr6,r8,3
	ctx.cr6.Compare<u32>(ctx.r8.u32, 3, ctx.xer);
	// bge cr6,0x82504164
	if (!ctx.cr6.lt) goto loc_82504164;
	// addi r7,r29,55
	ctx.r7.s64 = ctx.r29.s64 + 55;
	// lbzx r6,r30,r7
	ctx.r6.u64 = REX_LOAD_U8(ctx.r30.u32 + ctx.r7.u32);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x82504164
	if (!ctx.cr6.eq) goto loc_82504164;
	// addi r5,r29,107
	ctx.r5.s64 = ctx.r29.s64 + 107;
	// lbzx r11,r30,r5
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + ctx.r5.u32);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// beq cr6,0x82504154
	if (ctx.cr6.eq) goto loc_82504154;
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// beq cr6,0x82504154
	if (ctx.cr6.eq) goto loc_82504154;
	// cmplwi cr6,r11,5
	ctx.cr6.Compare<u32>(ctx.r11.u32, 5, ctx.xer);
	// bne cr6,0x82504164
	if (!ctx.cr6.eq) goto loc_82504164;
loc_82504154:
	// addi r4,r29,28
	ctx.r4.s64 = ctx.r29.s64 + 28;
	// lwzx r3,r30,r4
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r4.u32);
	// clrlwi r11,r3,16
	ctx.r11.u64 = ctx.r3.u32 & 0xFFFF;
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_82504164:
	// lbz r10,33(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 33);
	// li r9,-1
	ctx.r9.s64 = -1;
	// li r26,0
	ctx.r26.s64 = 0;
	// stb r24,63(r31)
	REX_STORE_U8(ctx.r31.u32 + 63, ctx.r24.u8);
	// addi r8,r27,50
	ctx.r8.s64 = ctx.r27.s64 + 50;
	// sth r25,50(r31)
	REX_STORE_U16(ctx.r31.u32 + 50, ctx.r25.u16);
	// addi r7,r27,152
	ctx.r7.s64 = ctx.r27.s64 + 152;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// stb r10,152(r31)
	REX_STORE_U8(ctx.r31.u32 + 152, ctx.r10.u8);
	// li r29,1
	ctx.r29.s64 = 1;
	// addi r10,r11,-10128
	ctx.r10.s64 = ctx.r11.s64 + -10128;
	// sth r9,52(r31)
	REX_STORE_U16(ctx.r31.u32 + 52, ctx.r9.u16);
	// stb r26,54(r31)
	REX_STORE_U8(ctx.r31.u32 + 54, ctx.r26.u8);
	// li r4,1
	ctx.r4.s64 = 1;
	// lhzx r11,r30,r8
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + ctx.r8.u32);
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// lbzx r6,r30,r7
	ctx.r6.u64 = REX_LOAD_U8(ctx.r30.u32 + ctx.r7.u32);
	// rotlwi r9,r11,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// mulli r5,r6,132
	ctx.r5.s64 = static_cast<i64>(ctx.r6.u64 * static_cast<u64>(132));
	// lwzx r10,r5,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r10.u32);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r11,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lbz r9,4(r10)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + 4);
	// stb r29,64(r31)
	REX_STORE_U8(ctx.r31.u32 + 64, ctx.r29.u8);
	// stb r9,55(r31)
	REX_STORE_U8(ctx.r31.u32 + 55, ctx.r9.u8);
	// bl 0x825055d0
	ctx.lr = 0x825041D0;
	sub_825055D0(ctx, base);
	// clrlwi r8,r3,24
	ctx.r8.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// bne cr6,0x825041e8
	if (!ctx.cr6.eq) goto loc_825041E8;
	// mulli r7,r28,592
	ctx.r7.s64 = static_cast<i64>(ctx.r28.u64 * static_cast<u64>(592));
	// addi r6,r23,56
	ctx.r6.s64 = ctx.r23.s64 + 56;
	// stbx r29,r7,r6
	REX_STORE_U8(ctx.r7.u32 + ctx.r6.u32, ctx.r29.u8);
loc_825041E8:
	// mulli r5,r28,592
	ctx.r5.s64 = static_cast<i64>(ctx.r28.u64 * static_cast<u64>(592));
	// addi r4,r23,60
	ctx.r4.s64 = ctx.r23.s64 + 60;
	// stbx r26,r5,r4
	REX_STORE_U8(ctx.r5.u32 + ctx.r4.u32, ctx.r26.u8);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8250F810) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8250F818;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// clrlwi r31,r3,24
	ctx.r31.u64 = ctx.r3.u32 & 0xFF;
	// addi r30,r11,6424
	ctx.r30.s64 = ctx.r11.s64 + 6424;
	// li r10,3
	ctx.r10.s64 = 3;
	// addi r11,r30,57
	ctx.r11.s64 = ctx.r30.s64 + 57;
	// mulli r29,r31,592
	ctx.r29.s64 = static_cast<i64>(ctx.r31.u64 * static_cast<u64>(592));
	// stbx r10,r29,r11
	REX_STORE_U8(ctx.r29.u32 + ctx.r11.u32, ctx.r10.u8);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8250f690
	ctx.lr = 0x8250F840;
	sub_8250F690(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x82504020
	ctx.lr = 0x8250F84C;
	sub_82504020(ctx, base);
	// li r9,1
	ctx.r9.s64 = 1;
	// addi r8,r30,25
	ctx.r8.s64 = ctx.r30.s64 + 25;
	// lis r10,-31988
	ctx.r10.s64 = -2096365568;
	// li r11,3
	ctx.r11.s64 = 3;
	// li r5,0
	ctx.r5.s64 = 0;
	// xori r4,r31,1
	ctx.r4.u64 = ctx.r31.u64 ^ 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// stbx r9,r29,r8
	REX_STORE_U8(ctx.r29.u32 + ctx.r8.u32, ctx.r9.u8);
	// stb r11,-29538(r10)
	REX_STORE_U8(ctx.r10.u32 + -29538, ctx.r11.u8);
	// bl 0x82504020
	ctx.lr = 0x8250F874;
	sub_82504020(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82518520) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x82518528;
	__savegprlr_24(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// clrlwi r11,r10,16
	ctx.r11.u64 = ctx.r10.u32 & 0xFFFF;
	// mulli r31,r29,156
	ctx.r31.s64 = static_cast<i64>(ctx.r29.u64 * static_cast<u64>(156));
	// cmplwi cr6,r11,17604
	ctx.cr6.Compare<u32>(ctx.r11.u32, 17604, ctx.xer);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// li r24,0
	ctx.r24.s64 = 0;
	// li r25,1
	ctx.r25.s64 = 1;
	// addi r27,r11,6424
	ctx.r27.s64 = ctx.r11.s64 + 6424;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r28,r11,15168
	ctx.r28.s64 = ctx.r11.s64 + 15168;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// addi r30,r11,5736
	ctx.r30.s64 = ctx.r11.s64 + 5736;
	// addi r11,r30,152
	ctx.r11.s64 = ctx.r30.s64 + 152;
	// add r11,r31,r11
	ctx.r11.u64 = ctx.r31.u64 + ctx.r11.u64;
	// blt cr6,0x82518588
	if (ctx.cr6.lt) goto loc_82518588;
	// mulli r9,r29,592
	ctx.r9.s64 = static_cast<i64>(ctx.r29.u64 * static_cast<u64>(592));
	// addi r8,r27,85
	ctx.r8.s64 = ctx.r27.s64 + 85;
	// addi r7,r30,54
	ctx.r7.s64 = ctx.r30.s64 + 54;
	// lbzx r6,r9,r8
	ctx.r6.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r8.u32);
	// stbx r25,r31,r7
	REX_STORE_U8(ctx.r31.u32 + ctx.r7.u32, ctx.r25.u8);
	// stb r6,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r6.u8);
	// b 0x8251859c
	goto loc_8251859C;
loc_82518588:
	// addi r5,r28,33
	ctx.r5.s64 = ctx.r28.s64 + 33;
	// addi r4,r30,54
	ctx.r4.s64 = ctx.r30.s64 + 54;
	// lbzx r3,r31,r5
	ctx.r3.u64 = REX_LOAD_U8(ctx.r31.u32 + ctx.r5.u32);
	// stbx r24,r31,r4
	REX_STORE_U8(ctx.r31.u32 + ctx.r4.u32, ctx.r24.u8);
	// stb r3,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r3.u8);
loc_8251859C:
	// lbz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// addi r9,r30,52
	ctx.r9.s64 = ctx.r30.s64 + 52;
	// addi r11,r30,50
	ctx.r11.s64 = ctx.r30.s64 + 50;
	// li r8,-1
	ctx.r8.s64 = -1;
	// mr r4,r10
	ctx.r4.u64 = ctx.r10.u64;
	// sthx r10,r31,r11
	REX_STORE_U16(ctx.r31.u32 + ctx.r11.u32, ctx.r10.u16);
	// sthx r8,r31,r9
	REX_STORE_U16(ctx.r31.u32 + ctx.r9.u32, ctx.r8.u16);
	// bl 0x82509248
	ctx.lr = 0x825185BC;
	sub_82509248(ctx, base);
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// addi r11,r30,55
	ctx.r11.s64 = ctx.r30.s64 + 55;
	// addi r7,r30,64
	ctx.r7.s64 = ctx.r30.s64 + 64;
	// lbz r6,4(r26)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r26.u32 + 4);
	// clrlwi r5,r6,24
	ctx.r5.u64 = ctx.r6.u32 & 0xFF;
	// stbx r25,r31,r7
	REX_STORE_U8(ctx.r31.u32 + ctx.r7.u32, ctx.r25.u8);
	// cmplwi cr6,r5,15
	ctx.cr6.Compare<u32>(ctx.r5.u32, 15, ctx.xer);
	// stbx r6,r31,r11
	REX_STORE_U8(ctx.r31.u32 + ctx.r11.u32, ctx.r6.u8);
	// bne cr6,0x825185f8
	if (!ctx.cr6.eq) goto loc_825185F8;
	// addi r4,r28,28
	ctx.r4.s64 = ctx.r28.s64 + 28;
	// addi r3,r30,20
	ctx.r3.s64 = ctx.r30.s64 + 20;
	// lwzx r11,r31,r4
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r4.u32);
	// clrlwi r10,r11,16
	ctx.r10.u64 = ctx.r11.u32 & 0xFFFF;
	// stwx r10,r31,r3
	REX_STORE_U32(ctx.r31.u32 + ctx.r3.u32, ctx.r10.u32);
	// b 0x825186d0
	goto loc_825186D0;
loc_825185F8:
	// addi r9,r30,73
	ctx.r9.s64 = ctx.r30.s64 + 73;
	// lbzx r11,r31,r9
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + ctx.r9.u32);
	// cmplwi cr6,r11,12
	ctx.cr6.Compare<u32>(ctx.r11.u32, 12, ctx.xer);
	// beq cr6,0x82518678
	if (ctx.cr6.eq) goto loc_82518678;
	// cmplwi cr6,r11,13
	ctx.cr6.Compare<u32>(ctx.r11.u32, 13, ctx.xer);
	// beq cr6,0x82518678
	if (ctx.cr6.eq) goto loc_82518678;
	// cmplwi cr6,r11,14
	ctx.cr6.Compare<u32>(ctx.r11.u32, 14, ctx.xer);
	// beq cr6,0x82518678
	if (ctx.cr6.eq) goto loc_82518678;
	// cmplwi cr6,r11,15
	ctx.cr6.Compare<u32>(ctx.r11.u32, 15, ctx.xer);
	// beq cr6,0x82518678
	if (ctx.cr6.eq) goto loc_82518678;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// beq cr6,0x82518660
	if (ctx.cr6.eq) goto loc_82518660;
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// beq cr6,0x82518660
	if (ctx.cr6.eq) goto loc_82518660;
	// cmplwi cr6,r11,6
	ctx.cr6.Compare<u32>(ctx.r11.u32, 6, ctx.xer);
	// beq cr6,0x82518660
	if (ctx.cr6.eq) goto loc_82518660;
	// cmplwi cr6,r11,9
	ctx.cr6.Compare<u32>(ctx.r11.u32, 9, ctx.xer);
	// beq cr6,0x82518660
	if (ctx.cr6.eq) goto loc_82518660;
	// cmplwi cr6,r11,11
	ctx.cr6.Compare<u32>(ctx.r11.u32, 11, ctx.xer);
	// beq cr6,0x82518660
	if (ctx.cr6.eq) goto loc_82518660;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82517e48
	ctx.lr = 0x82518654;
	sub_82517E48(ctx, base);
	// addi r8,r30,20
	ctx.r8.s64 = ctx.r30.s64 + 20;
	// stwx r3,r31,r8
	REX_STORE_U32(ctx.r31.u32 + ctx.r8.u32, ctx.r3.u32);
	// b 0x825186d0
	goto loc_825186D0;
loc_82518660:
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82517e48
	ctx.lr = 0x8251866C;
	sub_82517E48(ctx, base);
	// addi r7,r30,20
	ctx.r7.s64 = ctx.r30.s64 + 20;
	// stwx r3,r31,r7
	REX_STORE_U32(ctx.r31.u32 + ctx.r7.u32, ctx.r3.u32);
	// b 0x825186d0
	goto loc_825186D0;
loc_82518678:
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82517e48
	ctx.lr = 0x82518684;
	sub_82517E48(ctx, base);
	// mulli r6,r29,592
	ctx.r6.s64 = static_cast<i64>(ctx.r29.u64 * static_cast<u64>(592));
	// addi r5,r27,46
	ctx.r5.s64 = ctx.r27.s64 + 46;
	// lbzx r11,r6,r5
	ctx.r11.u64 = REX_LOAD_U8(ctx.r6.u32 + ctx.r5.u32);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// beq cr6,0x825186c0
	if (ctx.cr6.eq) goto loc_825186C0;
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// beq cr6,0x825186b4
	if (ctx.cr6.eq) goto loc_825186B4;
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// bne cr6,0x825186c4
	if (!ctx.cr6.eq) goto loc_825186C4;
	// addis r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 65536;
	// addi r3,r3,-16384
	ctx.r3.s64 = ctx.r3.s64 + -16384;
	// b 0x825186c4
	goto loc_825186C4;
loc_825186B4:
	// addis r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 65536;
	// addi r3,r3,-32768
	ctx.r3.s64 = ctx.r3.s64 + -32768;
	// b 0x825186c4
	goto loc_825186C4;
loc_825186C0:
	// addi r3,r3,16384
	ctx.r3.s64 = ctx.r3.s64 + 16384;
loc_825186C4:
	// clrlwi r4,r3,16
	ctx.r4.u64 = ctx.r3.u32 & 0xFFFF;
	// addi r3,r30,20
	ctx.r3.s64 = ctx.r30.s64 + 20;
	// stwx r4,r31,r3
	REX_STORE_U32(ctx.r31.u32 + ctx.r3.u32, ctx.r4.u32);
loc_825186D0:
	// lbz r11,12(r26)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r26.u32 + 12);
	// cmplwi cr6,r11,255
	ctx.cr6.Compare<u32>(ctx.r11.u32, 255, ctx.xer);
	// beq cr6,0x825186f8
	if (ctx.cr6.eq) goto loc_825186F8;
	// addi r10,r30,74
	ctx.r10.s64 = ctx.r30.s64 + 74;
	// addi r9,r30,79
	ctx.r9.s64 = ctx.r30.s64 + 79;
	// li r8,3
	ctx.r8.s64 = 3;
	// stbx r25,r31,r10
	REX_STORE_U8(ctx.r31.u32 + ctx.r10.u32, ctx.r25.u8);
	// stbx r8,r31,r9
	REX_STORE_U8(ctx.r31.u32 + ctx.r9.u32, ctx.r8.u8);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
loc_825186F8:
	// addi r7,r30,74
	ctx.r7.s64 = ctx.r30.s64 + 74;
	// addi r6,r30,79
	ctx.r6.s64 = ctx.r30.s64 + 79;
	// stbx r24,r31,r7
	REX_STORE_U8(ctx.r31.u32 + ctx.r7.u32, ctx.r24.u8);
	// stbx r24,r31,r6
	REX_STORE_U8(ctx.r31.u32 + ctx.r6.u32, ctx.r24.u8);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82526CF0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x82526CF8;
	__savegprlr_25(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r31,-31983
	ctx.r31.s64 = -2096037888;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r25,r4
	ctx.r25.u64 = ctx.r4.u64;
	// lwz r27,-18556(r31)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + -18556);
	// cmpwi cr6,r27,0
	ctx.cr6.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// beq cr6,0x82526d30
	if (ctx.cr6.eq) goto loc_82526D30;
	// bl 0x8243c3b0
	ctx.lr = 0x82526D18;
	sub_8243C3B0(ctx, base);
	// cmpwi cr6,r3,-1
	ctx.cr6.Compare<i32>(ctx.r3.s32, -1, ctx.xer);
	// bne cr6,0x82526d2c
	if (!ctx.cr6.eq) goto loc_82526D2C;
	// bl 0x8253e3c8
	ctx.lr = 0x82526D24;
	sub_8253E3C8(ctx, base);
	// cmpwi cr6,r3,3
	ctx.cr6.Compare<i32>(ctx.r3.s32, 3, ctx.xer);
	// bne cr6,0x82526e38
	if (!ctx.cr6.eq) goto loc_82526E38;
loc_82526D2C:
	// lwz r27,-18556(r31)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + -18556);
loc_82526D30:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x825261b8
	ctx.lr = 0x82526D38;
	sub_825261B8(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82526430
	ctx.lr = 0x82526D44;
	sub_82526430(ctx, base);
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// cmpwi cr6,r25,0
	ctx.cr6.Compare<i32>(ctx.r25.s32, 0, ctx.xer);
	// li r28,2
	ctx.r28.s64 = 2;
	// bne cr6,0x82526d58
	if (!ctx.cr6.eq) goto loc_82526D58;
	// li r28,1
	ctx.r28.s64 = 1;
loc_82526D58:
	// lbz r3,29(r30)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r30.u32 + 29);
	// li r29,0
	ctx.r29.s64 = 0;
	// cmplwi cr6,r3,25
	ctx.cr6.Compare<u32>(ctx.r3.u32, 25, ctx.xer);
	// bge cr6,0x82526d94
	if (!ctx.cr6.lt) goto loc_82526D94;
	// cmplwi cr6,r3,255
	ctx.cr6.Compare<u32>(ctx.r3.u32, 255, ctx.xer);
	// beq cr6,0x82526d84
	if (ctx.cr6.eq) goto loc_82526D84;
	// cmplwi cr6,r3,254
	ctx.cr6.Compare<u32>(ctx.r3.u32, 254, ctx.xer);
	// beq cr6,0x82526d84
	if (ctx.cr6.eq) goto loc_82526D84;
	// add r11,r3,r30
	ctx.r11.u64 = ctx.r3.u64 + ctx.r30.u64;
	// lbz r4,112(r11)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r11.u32 + 112);
	// b 0x82526d88
	goto loc_82526D88;
loc_82526D84:
	// li r4,0
	ctx.r4.s64 = 0;
loc_82526D88:
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82526b78
	ctx.lr = 0x82526D90;
	sub_82526B78(ctx, base);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
loc_82526D94:
	// cmpwi cr6,r27,0
	ctx.cr6.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// beq cr6,0x82526dc8
	if (ctx.cr6.eq) goto loc_82526DC8;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// clrlwi r4,r28,24
	ctx.r4.u64 = ctx.r28.u32 & 0xFF;
	// addi r11,r11,7344
	ctx.r11.s64 = ctx.r11.s64 + 7344;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,64(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
	// clrlwi r5,r11,16
	ctx.r5.u64 = ctx.r11.u32 & 0xFFFF;
	// bl 0x8243dbc0
	ctx.lr = 0x82526DB8;
	sub_8243DBC0(ctx, base);
	// clrlwi r5,r29,24
	ctx.r5.u64 = ctx.r29.u32 & 0xFF;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lbz r4,29(r30)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r30.u32 + 29);
	// bl 0x8243da30
	ctx.lr = 0x82526DC8;
	sub_8243DA30(ctx, base);
loc_82526DC8:
	// srawi r10,r31,1
	ctx.xer.ca = (ctx.r31.s32 < 0) & ((ctx.r31.u32 & 0x1) != 0);
	ctx.r10.s64 = ctx.r31.s32 >> 1;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// addze r9,r10
	temp.s64 = ctx.r10.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r10.u32;
	ctx.r9.s64 = temp.s64;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// rlwinm r8,r9,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// subf r3,r8,r31
	ctx.r3.u64 = ctx.r31.u64 - ctx.r8.u64;
	// bl 0x82521298
	ctx.lr = 0x82526DE4;
	sub_82521298(ctx, base);
	// lbz r5,29(r30)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r30.u32 + 29);
	// cmplwi cr6,r5,254
	ctx.cr6.Compare<u32>(ctx.r5.u32, 254, ctx.xer);
	// beq cr6,0x82526e18
	if (ctx.cr6.eq) goto loc_82526E18;
	// cmplwi cr6,r5,255
	ctx.cr6.Compare<u32>(ctx.r5.u32, 255, ctx.xer);
	// beq cr6,0x82526e18
	if (ctx.cr6.eq) goto loc_82526E18;
	// cmplwi cr6,r5,25
	ctx.cr6.Compare<u32>(ctx.r5.u32, 25, ctx.xer);
	// bge cr6,0x82526e38
	if (!ctx.cr6.lt) goto loc_82526E38;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x8252bc40
	ctx.lr = 0x82526E10;
	sub_8252BC40(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_82526E18:
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r11,r11,25264
	ctx.r11.s64 = ctx.r11.s64 + 25264;
	// addi r7,r11,24
	ctx.r7.s64 = ctx.r11.s64 + 24;
	// rlwinm r11,r31,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 3) & 0xFFFFFFF8;
	// add r6,r31,r11
	ctx.r6.u64 = ctx.r31.u64 + ctx.r11.u64;
	// rlwinm r5,r6,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// stbx r4,r5,r7
	REX_STORE_U8(ctx.r5.u32 + ctx.r7.u32, ctx.r4.u8);
loc_82526E38:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82531200) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-384(r1)
	ea = -384 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r11,194
	ctx.r11.s64 = 194;
	// li r10,195
	ctx.r10.s64 = 195;
	// li r9,196
	ctx.r9.s64 = 196;
	// li r7,198
	ctx.r7.s64 = 198;
	// li r8,197
	ctx.r8.s64 = 197;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// stw r10,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r10.u32);
	// li r6,199
	ctx.r6.s64 = 199;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// stw r9,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r9.u32);
	// stw r7,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r7.u32);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// stw r8,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r8.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// lwz r11,23752(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 23752);
	// stw r6,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r6.u32);
	// lbz r7,-14417(r10)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r10.u32 + -14417);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82531264
	if (ctx.cr6.eq) goto loc_82531264;
	// mr r9,r7
	ctx.r9.u64 = ctx.r7.u64;
loc_82531264:
	// lis r10,-32011
	ctx.r10.s64 = -2097872896;
	// rlwinm r5,r9,2,22,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0x3FC;
	// addi r10,r10,15288
	ctx.r10.s64 = ctx.r10.s64 + 15288;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// addi r4,r10,9600
	ctx.r4.s64 = ctx.r10.s64 + 9600;
	// li r11,0
	ctx.r11.s64 = 0;
	// lwzx r8,r5,r4
	ctx.r8.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r4.u32);
	// beq cr6,0x82531288
	if (ctx.cr6.eq) goto loc_82531288;
	// mr r11,r7
	ctx.r11.u64 = ctx.r7.u64;
loc_82531288:
	// rlwinm r9,r11,2,22,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0x3FC;
	// addi r6,r10,9568
	ctx.r6.s64 = ctx.r10.s64 + 9568;
	// lis r11,-32226
	ctx.r11.s64 = -2111963136;
	// li r7,66
	ctx.r7.s64 = 66;
	// addi r4,r11,32456
	ctx.r4.s64 = ctx.r11.s64 + 32456;
	// li r5,65
	ctx.r5.s64 = 65;
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// lwzx r6,r9,r6
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r6.u32);
	// bl 0x8278fb80
	ctx.lr = 0x825312AC;
	sub_8278FB80(ctx, base);
	// extsh r5,r31
	ctx.r5.s64 = ctx.r31.s16;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// rlwinm r11,r5,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// li r4,255
	ctx.r4.s64 = 255;
	// lwzx r3,r11,r3
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r3.u32);
	// bl 0x82388170
	ctx.lr = 0x825312C4;
	sub_82388170(ctx, base);
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r6,r1,112
	ctx.r6.s64 = ctx.r1.s64 + 112;
	// li r4,1
	ctx.r4.s64 = 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x823b26d8
	ctx.lr = 0x825312DC;
	sub_823B26D8(ctx, base);
	// addi r1,r1,384
	ctx.r1.s64 = ctx.r1.s64 + 384;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8253A6C0) {
	REX_FUNC_PROLOGUE();
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8253A6C8;
	__savegprlr_29(ctx, base);
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,-16536
	ctx.r11.s64 = ctx.r11.s64 + -16536;
	// lbz r10,53(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 53);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// li r10,1
	ctx.r10.s64 = 1;
	// bne cr6,0x8253a6e4
	if (!ctx.cr6.eq) goto loc_8253A6E4;
	// li r10,0
	ctx.r10.s64 = 0;
loc_8253A6E4:
	// addi r6,r11,254
	ctx.r6.s64 = ctx.r11.s64 + 254;
	// rlwinm r7,r10,1,0,30
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lis r9,-32061
	ctx.r9.s64 = -2101149696;
	// addi r31,r11,255
	ctx.r31.s64 = ctx.r11.s64 + 255;
	// rlwinm r3,r10,1,0,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r9,r9,18596
	ctx.r9.s64 = ctx.r9.s64 + 18596;
	// lbzx r7,r7,r6
	ctx.r7.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r6.u32);
	// lis r8,-32061
	ctx.r8.s64 = -2101149696;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r8,r8,18624
	ctx.r8.s64 = ctx.r8.s64 + 18624;
	// lbzx r3,r3,r31
	ctx.r3.u64 = REX_LOAD_U8(ctx.r3.u32 + ctx.r31.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// lbzx r31,r7,r9
	ctx.r31.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r9.u32);
	// rotlwi r9,r7,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r7.u32, 2);
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// lwzx r30,r9,r8
	ctx.r30.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r8.u32);
	// ble cr6,0x8253a798
	if (!ctx.cr6.gt) goto loc_8253A798;
	// lis r8,-32061
	ctx.r8.s64 = -2101149696;
	// clrlwi r3,r3,24
	ctx.r3.u64 = ctx.r3.u32 & 0xFF;
	// addi r8,r8,18728
	ctx.r8.s64 = ctx.r8.s64 + 18728;
loc_8253A738:
	// lbzx r29,r30,r6
	ctx.r29.u64 = REX_LOAD_U8(ctx.r30.u32 + ctx.r6.u32);
	// cmplw cr6,r3,r29
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r29.u32, ctx.xer);
	// beq cr6,0x8253a770
	if (ctx.cr6.eq) goto loc_8253A770;
	// lwzx r29,r9,r8
	ctx.r29.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r8.u32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lbzx r29,r29,r10
	ctx.r29.u64 = REX_LOAD_U8(ctx.r29.u32 + ctx.r10.u32);
	// cmpw cr6,r11,r29
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r29.s32, ctx.xer);
	// blt cr6,0x8253a760
	if (ctx.cr6.lt) goto loc_8253A760;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// li r11,0
	ctx.r11.s64 = 0;
loc_8253A760:
	// addi r6,r6,1
	ctx.r6.s64 = ctx.r6.s64 + 1;
	// cmpw cr6,r6,r31
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r31.s32, ctx.xer);
	// blt cr6,0x8253a738
	if (ctx.cr6.lt) goto loc_8253A738;
	// b 0x8253a798
	goto loc_8253A798;
loc_8253A770:
	// cmpw cr6,r6,r31
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r31.s32, ctx.xer);
	// bge cr6,0x8253a798
	if (!ctx.cr6.lt) goto loc_8253A798;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// blt cr6,0x8253a798
	if (ctx.cr6.lt) goto loc_8253A798;
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// addi r11,r11,18568
	ctx.r11.s64 = ctx.r11.s64 + 18568;
	// lbzx r11,r7,r11
	ctx.r11.u64 = REX_LOAD_U8(ctx.r7.u32 + ctx.r11.u32);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// cmpw cr6,r10,r11
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
	// ble cr6,0x8253a79c
	if (!ctx.cr6.gt) goto loc_8253A79C;
loc_8253A798:
	// li r10,0
	ctx.r10.s64 = 0;
loc_8253A79C:
	// lwz r9,0(r4)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// cmpw cr6,r9,r7
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r7.s32, ctx.xer);
	// bne cr6,0x8253a7bc
	if (!ctx.cr6.eq) goto loc_8253A7BC;
	// lwz r7,0(r5)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// clrlwi r6,r10,24
	ctx.r6.u64 = ctx.r10.u32 & 0xFF;
	// li r3,1
	ctx.r3.s64 = 1;
	// cmpw cr6,r7,r6
	ctx.cr6.Compare<i32>(ctx.r7.s32, ctx.r6.s32, ctx.xer);
	// beq cr6,0x8253a7c0
	if (ctx.cr6.eq) goto loc_8253A7C0;
loc_8253A7BC:
	// li r3,0
	ctx.r3.s64 = 0;
loc_8253A7C0:
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82541DE0) {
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
	// lis r31,-31974
	ctx.r31.s64 = -2095448064;
	// lis r5,28671
	ctx.r5.s64 = 1878982656;
	// li r6,5
	ctx.r6.s64 = 5;
	// ori r5,r5,65535
	ctx.r5.u64 = ctx.r5.u64 | 65535;
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r11,31432(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// lwz r3,96(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// bl 0x8277b888
	ctx.lr = 0x82541E10;
	sub_8277B888(ctx, base);
	// lwz r11,31432(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// lis r5,-28673
	ctx.r5.s64 = -1879113728;
	// li r6,5
	ctx.r6.s64 = 5;
	// ori r5,r5,65535
	ctx.r5.u64 = ctx.r5.u64 | 65535;
	// lis r4,-32768
	ctx.r4.s64 = -2147483648;
	// lwz r3,96(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// bl 0x8277b888
	ctx.lr = 0x82541E2C;
	sub_8277B888(ctx, base);
	// lwz r11,31432(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// lis r5,-4097
	ctx.r5.s64 = -268500992;
	// li r6,5
	ctx.r6.s64 = 5;
	// ori r5,r5,65535
	ctx.r5.u64 = ctx.r5.u64 | 65535;
	// lis r4,-24576
	ctx.r4.s64 = -1610612736;
	// lwz r3,96(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// bl 0x8277b888
	ctx.lr = 0x82541E48;
	sub_8277B888(ctx, base);
	// lwz r3,31432(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// bl 0x827719c0
	ctx.lr = 0x82541E50;
	sub_827719C0(ctx, base);
	// li r6,2
	ctx.r6.s64 = 2;
	// lwz r3,31432(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 31432);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x827771d0
	ctx.lr = 0x82541E64;
	sub_827771D0(ctx, base);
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

DEFINE_REX_FUNC(sub_825459B0) {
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
	// lwz r11,104(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 104);
	// li r10,-1
	ctx.r10.s64 = -1;
	// addi r9,r11,39
	ctx.r9.s64 = ctx.r11.s64 + 39;
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// stwx r10,r8,r3
	REX_STORE_U32(ctx.r8.u32 + ctx.r3.u32, ctx.r10.u32);
	// lwz r3,16(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82545a00
	if (ctx.cr6.eq) goto loc_82545A00;
loc_825459E0:
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r31,12(r3)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
	// lwz r6,88(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 88);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825459F4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x825459e0
	if (!ctx.cr6.eq) goto loc_825459E0;
loc_82545A00:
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

DEFINE_REX_FUNC(sub_82549A30) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x82549A38;
	__savegprlr_25(ctx, base);
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a03a74
	ctx.lr = 0x82549A40;
	__savefpr_27(ctx, base);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// stw r4,268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 268, ctx.r4.u32);
	// lwz r11,80(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 80);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82549e00
	if (ctx.cr6.eq) goto loc_82549E00;
	// lwz r10,84(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 84);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82549e00
	if (ctx.cr6.eq) goto loc_82549E00;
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
loc_82549A8C:
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// lfs f27,1116(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 1116);
	ctx.f27.f64 = f64(temp.f32);
	// lfs f29,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f29.f64 = f64(temp.f32);
	// blt cr6,0x82549b0c
	if (ctx.cr6.lt) goto loc_82549B0C;
	// cmpwi cr6,r3,5
	ctx.cr6.Compare<i32>(ctx.r3.s32, 5, ctx.xer);
	// bge cr6,0x82549b0c
	if (!ctx.cr6.lt) goto loc_82549B0C;
	// lbz r9,-32(r6)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r6.u32 + -32);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x82549b0c
	if (ctx.cr6.eq) goto loc_82549B0C;
	// lbz r8,-29(r6)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r6.u32 + -29);
	// cmplwi cr6,r8,3
	ctx.cr6.Compare<u32>(ctx.r8.u32, 3, ctx.xer);
	// bne cr6,0x82549b0c
	if (!ctx.cr6.eq) goto loc_82549B0C;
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
	// ble cr6,0x82549b0c
	if (!ctx.cr6.gt) goto loc_82549B0C;
	// lwz r8,0(r6)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// lwzx r11,r11,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
loc_82549AEC:
	// lhz r29,0(r11)
	ctx.r29.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// extsh r29,r29
	ctx.r29.s64 = ctx.r29.s16;
	// cmpw cr6,r8,r29
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r29.s32, ctx.xer);
	// beq cr6,0x82549b68
	if (ctx.cr6.eq) goto loc_82549B68;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// cmpw cr6,r10,r9
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x82549aec
	if (ctx.cr6.lt) goto loc_82549AEC;
loc_82549B0C:
	// addi r6,r6,4336
	ctx.r6.s64 = ctx.r6.s64 + 4336;
	// addi r8,r31,25548
	ctx.r8.s64 = ctx.r31.s64 + 25548;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// cmpw cr6,r6,r8
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r8.s32, ctx.xer);
	// blt cr6,0x82549a8c
	if (ctx.cr6.lt) goto loc_82549A8C;
	// lis r7,0
	ctx.r7.s64 = 0;
	// ori r6,r7,56926
	ctx.r6.u64 = ctx.r7.u64 | 56926;
	// lbzx r11,r31,r6
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + ctx.r6.u32);
	// extsb r3,r11
	ctx.r3.s64 = ctx.r11.s8;
	// bl 0x8231e2f0
	ctx.lr = 0x82549B34;
	sub_8231E2F0(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82549b68
	if (!ctx.cr6.eq) goto loc_82549B68;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r11,r11,26672
	ctx.r11.s64 = ctx.r11.s64 + 26672;
	// lwz r11,48(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x82549b68
	if (!ctx.cr6.eq) goto loc_82549B68;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lwz r11,5080(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 5080);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// beq cr6,0x82549b68
	if (ctx.cr6.eq) goto loc_82549B68;
	// stfs f27,104(r30)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r30.u32 + 104, temp.u32);
	// b 0x82549b6c
	goto loc_82549B6C;
loc_82549B68:
	// stfs f29,104(r30)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r30.u32 + 104, temp.u32);
loc_82549B6C:
	// addi r5,r30,128
	ctx.r5.s64 = ctx.r30.s64 + 128;
	// lwz r3,92(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 92);
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// lwz r31,80(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 80);
	// li r26,0
	ctx.r26.s64 = 0;
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// ble cr6,0x82549e00
	if (!ctx.cr6.gt) goto loc_82549E00;
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r25,1
	ctx.r25.s64 = 1;
	// lfs f28,-11580(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f28.f64 = f64(temp.f32);
	// lfd f30,-14904(r11)
	ctx.f30.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
loc_82549BA4:
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82549bdc
	if (!ctx.cr6.eq) goto loc_82549BDC;
	// bl 0x8237de98
	ctx.lr = 0x82549BB4;
	sub_8237DE98(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82549bd4
	if (!ctx.cr6.eq) goto loc_82549BD4;
	// li r3,-1
	ctx.r3.s64 = -1;
	// bl 0x8231efb8
	ctx.lr = 0x82549BC4;
	sub_8231EFB8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82549bd4
	if (!ctx.cr6.eq) goto loc_82549BD4;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// b 0x82549be8
	goto loc_82549BE8;
loc_82549BD4:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x82549be8
	goto loc_82549BE8;
loc_82549BDC:
	// li r3,0
	ctx.r3.s64 = 0;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82549BE8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_82549BE8:
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// lwz r10,28(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// and r11,r10,r3
	ctx.r11.u64 = ctx.r10.u64 & ctx.r3.u64;
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// stwx r25,r8,r31
	REX_STORE_U32(ctx.r8.u32 + ctx.r31.u32, ctx.r25.u32);
	// beq cr6,0x82549d64
	if (ctx.cr6.eq) goto loc_82549D64;
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r7,r1,92
	ctx.r7.s64 = ctx.r1.s64 + 92;
	// lwz r11,84(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 84);
	// addi r6,r1,88
	ctx.r6.s64 = ctx.r1.s64 + 88;
	// addi r5,r10,5
	ctx.r5.s64 = ctx.r10.s64 + 5;
	// stfs f28,80(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r3,r1,84
	ctx.r3.s64 = ctx.r1.s64 + 84;
	// lwz r4,32(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// rlwinm r10,r5,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// lwzx r10,r10,r11
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// add r29,r10,r11
	ctx.r29.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lfs f0,24(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 24);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,20(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 20);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f12,16(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 16);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f13,88(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f12,92(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lvlx v0,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f31,28(r29)
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 28);
	ctx.f31.f64 = f64(temp.f32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// beq cr6,0x82549cfc
	if (ctx.cr6.eq) goto loc_82549CFC;
	// lwz r7,96(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 96);
	// li r27,0
	ctx.r27.s64 = 0;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// ble cr6,0x82549cfc
	if (!ctx.cr6.gt) goto loc_82549CFC;
	// addi r28,r30,16
	ctx.r28.s64 = ctx.r30.s64 + 16;
loc_82549C94:
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// addi r6,r11,1
	ctx.r6.s64 = ctx.r11.s64 + 1;
	// rlwinm r5,r6,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r4,r5,r31
	ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r31.u32);
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// beq cr6,0x82549ce8
	if (ctx.cr6.eq) goto loc_82549CE8;
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// addi r8,r11,48
	ctx.r8.s64 = ctx.r11.s64 + 48;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// bl 0x82565d08
	ctx.lr = 0x82549CD0;
	sub_82565D08(ctx, base);
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r11,r31
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	// and r9,r10,r3
	ctx.r9.u64 = ctx.r10.u64 & ctx.r3.u64;
	// stwx r9,r11,r31
	REX_STORE_U32(ctx.r11.u32 + ctx.r31.u32, ctx.r9.u32);
loc_82549CE8:
	// lwz r8,96(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 96);
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// addi r28,r28,16
	ctx.r28.s64 = ctx.r28.s64 + 16;
	// cmplw cr6,r27,r8
	ctx.cr6.Compare<u32>(ctx.r27.u32, ctx.r8.u32, ctx.xer);
	// blt cr6,0x82549c94
	if (ctx.cr6.lt) goto loc_82549C94;
loc_82549CFC:
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// addi r7,r11,1
	ctx.r7.s64 = ctx.r11.s64 + 1;
	// rlwinm r6,r7,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r5,r6,r31
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r31.u32);
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// beq cr6,0x82549d64
	if (ctx.cr6.eq) goto loc_82549D64;
	// lfs f11,144(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 144);
	ctx.f11.f64 = f64(temp.f32);
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// lfs f10,148(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 148);
	ctx.f10.f64 = f64(temp.f32);
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// fdivs f9,f11,f10
	ctx.f9.f64 = f64(f32(ctx.f11.f64 / ctx.f10.f64));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r11,48
	ctx.r8.s64 = ctx.r11.s64 + 48;
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// fadds f1,f9,f27
	ctx.f1.f64 = f64(f32(ctx.f9.f64 + ctx.f27.f64));
	// bl 0x82565eb0
	ctx.lr = 0x82549D44;
	sub_82565EB0(ctx, base);
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// cntlzw r3,r3
	ctx.r3.u64 = ctx.r3.u32 == 0 ? 32 : __builtin_clz(ctx.r3.u32);
	// addi r4,r11,1
	ctx.r4.s64 = ctx.r11.s64 + 1;
	// rlwinm r10,r3,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 27) & 0x1;
	// rlwinm r11,r4,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r11,r31
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	// and r8,r10,r9
	ctx.r8.u64 = ctx.r10.u64 & ctx.r9.u64;
	// stwx r8,r11,r31
	REX_STORE_U32(ctx.r11.u32 + ctx.r31.u32, ctx.r8.u32);
loc_82549D64:
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// addi r7,r11,1
	ctx.r7.s64 = ctx.r11.s64 + 1;
	// rlwinm r6,r7,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r5,r6,r31
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r31.u32);
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// beq cr6,0x82549d98
	if (ctx.cr6.eq) goto loc_82549D98;
	// addi r4,r11,3
	ctx.r4.s64 = ctx.r11.s64 + 3;
	// lfs f8,104(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 104);
	ctx.f8.f64 = f64(temp.f32);
	// rlwinm r11,r4,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f7,r11,r31
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	ctx.f7.f64 = f64(temp.f32);
	// fadds f6,f7,f8
	ctx.f6.f64 = f64(f32(ctx.f7.f64 + ctx.f8.f64));
	// stfsx f6,r11,r31
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r11.u32 + ctx.r31.u32, temp.u32);
	// b 0x82549db0
	goto loc_82549DB0;
loc_82549D98:
	// addi r3,r11,3
	ctx.r3.s64 = ctx.r11.s64 + 3;
	// lfs f5,104(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 104);
	ctx.f5.f64 = f64(temp.f32);
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f4,r11,r31
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r31.u32);
	ctx.f4.f64 = f64(temp.f32);
	// fsubs f3,f4,f5
	ctx.f3.f64 = f64(f32(ctx.f4.f64 - ctx.f5.f64));
	// stfsx f3,r11,r31
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r11.u32 + ctx.r31.u32, temp.u32);
loc_82549DB0:
	// lfs f13,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f13.f64 = f64(temp.f32);
	// bl 0x824f4120
	ctx.lr = 0x82549DB8;
	sub_824F4120(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82549dc4
	if (ctx.cr6.eq) goto loc_82549DC4;
	// fmr f13,f28
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = ctx.f28.f64;
loc_82549DC4:
	// lwz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// addi r26,r26,1
	ctx.r26.s64 = ctx.r26.s64 + 1;
	// addi r11,r11,3
	ctx.r11.s64 = ctx.r11.s64 + 3;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// addi r31,r31,176
	ctx.r31.s64 = ctx.r31.s64 + 176;
	// lfs f0,0(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f2,f0,f13
	ctx.f2.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// fsel f0,f2,f0,f13
	ctx.f0.f64 = ctx.f2.f64 >= 0.0 ? ctx.f0.f64 : ctx.f13.f64;
	// fsubs f1,f0,f29
	ctx.f1.f64 = f64(f32(ctx.f0.f64 - ctx.f29.f64));
	// fsel f0,f1,f30,f0
	ctx.f0.f64 = ctx.f1.f64 >= 0.0 ? ctx.f30.f64 : ctx.f0.f64;
	// stfs f0,0(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// lwz r10,92(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 92);
	// cmplw cr6,r26,r10
	ctx.cr6.Compare<u32>(ctx.r26.u32, ctx.r10.u32, ctx.xer);
	// blt cr6,0x82549ba4
	if (ctx.cr6.lt) goto loc_82549BA4;
loc_82549E00:
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a03ac0
	ctx.lr = 0x82549E0C;
	__restfpr_27(ctx, base);
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8257FBD8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// addi r11,r11,27184
	ctx.r11.s64 = ctx.r11.s64 + 27184;
	// lfs f1,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f1.f64 = f64(temp.f32);
	// lbz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// lhz r9,6(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// bne cr6,0x8257fc40
	if (!ctx.cr6.eq) goto loc_8257FC40;
	// lbz r7,2(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 2);
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// beq cr6,0x8257fc40
	if (ctx.cr6.eq) goto loc_8257FC40;
	// lis r11,-32062
	ctx.r11.s64 = -2101215232;
	// lfs f0,28244(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 28244);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f1
	ctx.cr6.Compare(ctx.f0.f64, ctx.f1.f64);
	// bne cr6,0x8257fcc8
	if (!ctx.cr6.eq) goto loc_8257FCC8;
	// lis r11,-32062
	ctx.r11.s64 = -2101215232;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r11,28588
	ctx.r11.s64 = ctx.r11.s64 + 28588;
loc_8257FC20:
	// lhz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// cmpw cr6,r9,r6
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r6.s32, ctx.xer);
	// beq cr6,0x8257fcc0
	if (ctx.cr6.eq) goto loc_8257FCC0;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// blt cr6,0x8257fc20
	if (ctx.cr6.lt) goto loc_8257FC20;
	// blr 
	return;
loc_8257FC40:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r5,-13998(r11)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r11.u32 + -13998);
	// cmplwi cr6,r5,5
	ctx.cr6.Compare<u32>(ctx.r5.u32, 5, ctx.xer);
	// bne cr6,0x8257fc60
	if (!ctx.cr6.eq) goto loc_8257FC60;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r4,-14061(r11)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r11.u32 + -14061);
	// cmplwi cr6,r4,1
	ctx.cr6.Compare<u32>(ctx.r4.u32, 1, ctx.xer);
	// beq cr6,0x8257fc70
	if (ctx.cr6.eq) goto loc_8257FC70;
loc_8257FC60:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r3,6395(r11)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r11.u32 + 6395);
	// cmplwi cr6,r3,6
	ctx.cr6.Compare<u32>(ctx.r3.u32, 6, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
loc_8257FC70:
	// lis r11,-32062
	ctx.r11.s64 = -2101215232;
	// lfs f0,28244(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 28244);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f1
	ctx.cr6.Compare(ctx.f0.f64, ctx.f1.f64);
	// bne cr6,0x8257fcc8
	if (!ctx.cr6.eq) goto loc_8257FCC8;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r10,r11,23748
	ctx.r10.s64 = ctx.r11.s64 + 23748;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r8,-13977(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + -13977);
	// lis r11,-32062
	ctx.r11.s64 = -2101215232;
	// addi r11,r11,28572
	ctx.r11.s64 = ctx.r11.s64 + 28572;
	// lbzx r10,r8,r10
	ctx.r10.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r10.u32);
loc_8257FCA0:
	// lhz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// cmplw cr6,r10,r7
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r7.u32, ctx.xer);
	// beq cr6,0x8257fcc0
	if (ctx.cr6.eq) goto loc_8257FCC0;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// cmplwi cr6,r9,2
	ctx.cr6.Compare<u32>(ctx.r9.u32, 2, ctx.xer);
	// blt cr6,0x8257fca0
	if (ctx.cr6.lt) goto loc_8257FCA0;
	// blr 
	return;
loc_8257FCC0:
	// lfs f1,4(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f1.f64 = f64(temp.f32);
	// blr 
	return;
loc_8257FCC8:
	// fmr f1,f0
	ctx.f1.f64 = ctx.f0.f64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8258AED0) {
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
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r7,r11,-22160
	ctx.r7.s64 = ctx.r11.s64 + -22160;
	// lwz r11,2308(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 2308);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8258af1c
	if (ctx.cr6.eq) goto loc_8258AF1C;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r6,1
	ctx.r6.s64 = 1;
	// addi r11,r11,-25560
	ctx.r11.s64 = ctx.r11.s64 + -25560;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// li r4,23
	ctx.r4.s64 = 23;
	// lwz r3,60(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// bl 0x827514d8
	ctx.lr = 0x8258AF14;
	sub_827514D8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,2308(r7)
	REX_STORE_U32(ctx.r7.u32 + 2308, ctx.r11.u32);
loc_8258AF1C:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8258FA88) {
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
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,0(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lfs f0,-10228(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10228);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,4(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x8258FAC0;
	sub_8276B6A8(ctx, base);
	// li r11,20
	ctx.r11.s64 = 20;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stw r10,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r10.u32);
	// lfs f0,-236(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -236);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f0,f1,f0
	ctx.f0.f64 = f64(f32(ctx.f1.f64 + ctx.f0.f64));
	// stfs f0,20(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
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

DEFINE_REX_FUNC(sub_82596C40) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x82596C48;
	__savegprlr_25(ctx, base);
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a03a74
	ctx.lr = 0x82596C50;
	__savefpr_27(ctx, base);
	// stwu r1,-208(r1)
	ea = -208 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r10,-31983
	ctx.r10.s64 = -2096037888;
	// li r25,0
	ctx.r25.s64 = 0;
	// lis r11,-31979
	ctx.r11.s64 = -2095775744;
	// addi r27,r10,-8820
	ctx.r27.s64 = ctx.r10.s64 + -8820;
	// addi r30,r11,30112
	ctx.r30.s64 = ctx.r11.s64 + 30112;
	// mr r10,r25
	ctx.r10.u64 = ctx.r25.u64;
	// addi r11,r30,-16432
	ctx.r11.s64 = ctx.r30.s64 + -16432;
	// mr r6,r25
	ctx.r6.u64 = ctx.r25.u64;
	// addi r31,r11,52
	ctx.r31.s64 = ctx.r11.s64 + 52;
	// mr r5,r25
	ctx.r5.u64 = ctx.r25.u64;
	// stw r10,4008(r30)
	REX_STORE_U32(ctx.r30.u32 + 4008, ctx.r10.u32);
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// stw r10,0(r27)
	REX_STORE_U32(ctx.r27.u32 + 0, ctx.r10.u32);
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// mr r29,r25
	ctx.r29.u64 = ctx.r25.u64;
	// stw r6,-64(r30)
	REX_STORE_U32(ctx.r30.u32 + -64, ctx.r6.u32);
	// lis r7,-32229
	ctx.r7.s64 = -2112159744;
	// lis r8,-32227
	ctx.r8.s64 = -2112028672;
	// stw r5,-6868(r30)
	REX_STORE_U32(ctx.r30.u32 + -6868, ctx.r5.u32);
	// lis r9,-32251
	ctx.r9.s64 = -2113601536;
	// stw r4,14948(r27)
	REX_STORE_U32(ctx.r27.u32 + 14948, ctx.r4.u32);
	// lis r10,-32233
	ctx.r10.s64 = -2112421888;
	// stw r3,11692(r30)
	REX_STORE_U32(ctx.r30.u32 + 11692, ctx.r3.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r29,4012(r30)
	REX_STORE_U32(ctx.r30.u32 + 4012, ctx.r29.u32);
	// lfs f31,28128(r7)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 28128);
	ctx.f31.f64 = f64(temp.f32);
	// mr r28,r25
	ctx.r28.u64 = ctx.r25.u64;
	// lfs f27,20308(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 20308);
	ctx.f27.f64 = f64(temp.f32);
	// li r26,1
	ctx.r26.s64 = 1;
	// lfs f28,1060(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 1060);
	ctx.f28.f64 = f64(temp.f32);
	// lfs f29,22020(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 22020);
	ctx.f29.f64 = f64(temp.f32);
	// lfs f30,-14768(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14768);
	ctx.f30.f64 = f64(temp.f32);
loc_82596CD4:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r25,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r25.u32);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82596cf0
	if (ctx.cr6.eq) goto loc_82596CF0;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// b 0x82596d9c
	goto loc_82596D9C;
loc_82596CF0:
	// lwz r11,-4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82596d9c
	if (ctx.cr6.eq) goto loc_82596D9C;
	// addi r10,r11,-1
	ctx.r10.s64 = ctx.r11.s64 + -1;
	// cmplwi cr6,r28,12
	ctx.cr6.Compare<u32>(ctx.r28.u32, 12, ctx.xer);
	// stw r10,-4(r31)
	REX_STORE_U32(ctx.r31.u32 + -4, ctx.r10.u32);
	// bge cr6,0x82596d18
	if (!ctx.cr6.lt) goto loc_82596D18;
	// addi r6,r6,1
	ctx.r6.s64 = ctx.r6.s64 + 1;
	// stw r6,-64(r30)
	REX_STORE_U32(ctx.r30.u32 + -64, ctx.r6.u32);
	// b 0x82596d5c
	goto loc_82596D5C;
loc_82596D18:
	// cmplwi cr6,r28,24
	ctx.cr6.Compare<u32>(ctx.r28.u32, 24, ctx.xer);
	// bge cr6,0x82596d2c
	if (!ctx.cr6.lt) goto loc_82596D2C;
	// addi r5,r5,1
	ctx.r5.s64 = ctx.r5.s64 + 1;
	// stw r5,-6868(r30)
	REX_STORE_U32(ctx.r30.u32 + -6868, ctx.r5.u32);
	// b 0x82596d5c
	goto loc_82596D5C;
loc_82596D2C:
	// cmplwi cr6,r28,36
	ctx.cr6.Compare<u32>(ctx.r28.u32, 36, ctx.xer);
	// bge cr6,0x82596d40
	if (!ctx.cr6.lt) goto loc_82596D40;
	// addi r4,r4,1
	ctx.r4.s64 = ctx.r4.s64 + 1;
	// stw r4,14948(r27)
	REX_STORE_U32(ctx.r27.u32 + 14948, ctx.r4.u32);
	// b 0x82596d5c
	goto loc_82596D5C;
loc_82596D40:
	// cmplwi cr6,r28,48
	ctx.cr6.Compare<u32>(ctx.r28.u32, 48, ctx.xer);
	// bge cr6,0x82596d54
	if (!ctx.cr6.lt) goto loc_82596D54;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// stw r3,11692(r30)
	REX_STORE_U32(ctx.r30.u32 + 11692, ctx.r3.u32);
	// b 0x82596d5c
	goto loc_82596D5C;
loc_82596D54:
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// stw r29,4012(r30)
	REX_STORE_U32(ctx.r30.u32 + 4012, ctx.r29.u32);
loc_82596D5C:
	// addi r11,r31,-36
	ctx.r11.s64 = ctx.r31.s64 + -36;
	// lfs f13,-28(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -28);
	ctx.f13.f64 = f64(temp.f32);
	// addi r10,r31,-52
	ctx.r10.s64 = ctx.r31.s64 + -52;
	// lfs f11,-32(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -32);
	ctx.f11.f64 = f64(temp.f32);
	// fmuls f10,f13,f31
	ctx.f10.f64 = f64(f32(ctx.f13.f64 * ctx.f31.f64));
	// stw r26,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r26.u32);
	// fsubs f9,f11,f27
	ctx.f9.f64 = f64(f32(ctx.f11.f64 - ctx.f27.f64));
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vaddfp v0,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// lfs f0,0(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f12,f0,f31
	ctx.f12.f64 = f64(f32(ctx.f0.f64 * ctx.f31.f64));
	// stfs f10,-28(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + -28, temp.u32);
	// stfs f12,0(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// stfs f9,-32(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + -32, temp.u32);
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82596D9C:
	// lwz r11,-4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// cmplwi cr6,r11,20
	ctx.cr6.Compare<u32>(ctx.r11.u32, 20, ctx.xer);
	// ble cr6,0x82596db0
	if (!ctx.cr6.gt) goto loc_82596DB0;
	// stfs f28,-12(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r31.u32 + -12, temp.u32);
	// b 0x82596df0
	goto loc_82596DF0;
loc_82596DB0:
	// clrldi r9,r11,32
	ctx.r9.u64 = ctx.r11.u64 & 0xFFFFFFFF;
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lfd f8,80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f7,f8
	ctx.f7.f64 = f64(ctx.f8.s64);
	// frsp f6,f7
	ctx.f6.f64 = f64(f32(ctx.f7.f64));
	// fmuls f5,f6,f30
	ctx.f5.f64 = f64(f32(ctx.f6.f64 * ctx.f30.f64));
	// stfs f5,-12(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + -12, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x82596DD0;
	sub_8276B6A8(ctx, base);
	// lfs f4,-12(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -12);
	ctx.f4.f64 = f64(temp.f32);
	// fmadds f3,f1,f29,f4
	ctx.f3.f64 = f64(f32(std::fma(ctx.f1.f64, ctx.f29.f64, ctx.f4.f64)));
	// lwz r6,-64(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + -64);
	// lwz r5,-6868(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + -6868);
	// stfs f3,-12(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + -12, temp.u32);
	// lwz r4,14948(r27)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r27.u32 + 14948);
	// lwz r3,11692(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 11692);
	// lwz r29,4012(r30)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32 + 4012);
loc_82596DF0:
	// lwz r11,-8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -8);
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// lwz r10,-4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// cmplwi cr6,r28,60
	ctx.cr6.Compare<u32>(ctx.r28.u32, 60, ctx.xer);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// std r10,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r10.u64);
	// lfd f2,88(r1)
	ctx.f2.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// lfd f1,96(r1)
	ctx.f1.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f0,f2
	ctx.f0.f64 = f64(ctx.f2.s64);
	// fcfid f13,f1
	ctx.f13.f64 = f64(ctx.f1.s64);
	// frsp f12,f0
	ctx.f12.f64 = f64(f32(ctx.f0.f64));
	// frsp f11,f13
	ctx.f11.f64 = f64(f32(ctx.f13.f64));
	// fdivs f10,f11,f12
	ctx.f10.f64 = f64(f32(ctx.f11.f64 / ctx.f12.f64));
	// stfs f10,16(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// addi r31,r31,80
	ctx.r31.s64 = ctx.r31.s64 + 80;
	// blt cr6,0x82596cd4
	if (ctx.cr6.lt) goto loc_82596CD4;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lwz r9,4008(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 4008);
	// addi r11,r30,4016
	ctx.r11.s64 = ctx.r30.s64 + 4016;
	// li r8,3
	ctx.r8.s64 = 3;
	// addi r11,r11,36
	ctx.r11.s64 = ctx.r11.s64 + 36;
	// lfs f0,-10264(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -10264);
	ctx.f0.f64 = f64(temp.f32);
loc_82596E48:
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r25,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r25.u32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82596e64
	if (ctx.cr6.eq) goto loc_82596E64;
	// addi r7,r10,-1
	ctx.r7.s64 = ctx.r10.s64 + -1;
	// stw r7,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// b 0x82596e80
	goto loc_82596E80;
loc_82596E64:
	// lwz r10,-4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + -4);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82596e80
	if (ctx.cr6.eq) goto loc_82596E80;
	// addi r6,r10,-1
	ctx.r6.s64 = ctx.r10.s64 + -1;
	// stw r26,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r26.u32);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// stw r6,-4(r11)
	REX_STORE_U32(ctx.r11.u32 + -4, ctx.r6.u32);
loc_82596E80:
	// lwz r10,-4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + -4);
	// cmplwi cr6,r10,30
	ctx.cr6.Compare<u32>(ctx.r10.u32, 30, ctx.xer);
	// ble cr6,0x82596e94
	if (!ctx.cr6.gt) goto loc_82596E94;
	// stfs f28,-16(r11)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r11.u32 + -16, temp.u32);
	// b 0x82596eb0
	goto loc_82596EB0;
loc_82596E94:
	// clrldi r5,r10,32
	ctx.r5.u64 = ctx.r10.u64 & 0xFFFFFFFF;
	// std r5,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r5.u64);
	// lfd f9,96(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f9.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f8,f9
	ctx.f8.f64 = f64(ctx.f9.s64);
	// frsp f7,f8
	ctx.f7.f64 = f64(f32(ctx.f8.f64));
	// fmuls f6,f7,f0
	ctx.f6.f64 = f64(f32(ctx.f7.f64 * ctx.f0.f64));
	// stfs f6,-16(r11)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r11.u32 + -16, temp.u32);
loc_82596EB0:
	// lwz r4,-8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + -8);
	// clrldi r3,r10,32
	ctx.r3.u64 = ctx.r10.u64 & 0xFFFFFFFF;
	// addi r8,r8,-1
	ctx.r8.s64 = ctx.r8.s64 + -1;
	// mr r10,r4
	ctx.r10.u64 = ctx.r4.u64;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// std r3,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r3.u64);
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfd f5,88(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// lfd f3,80(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// frsp f1,f4
	ctx.f1.f64 = f64(f32(ctx.f4.f64));
	// frsp f13,f2
	ctx.f13.f64 = f64(f32(ctx.f2.f64));
	// fdivs f12,f1,f13
	ctx.f12.f64 = f64(f32(ctx.f1.f64 / ctx.f13.f64));
	// stfs f12,16(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// addi r11,r11,64
	ctx.r11.s64 = ctx.r11.s64 + 64;
	// bne cr6,0x82596e48
	if (!ctx.cr6.eq) goto loc_82596E48;
	// lwz r8,0(r27)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// li r7,2
	ctx.r7.s64 = 2;
	// stw r9,4008(r30)
	REX_STORE_U32(ctx.r30.u32 + 4008, ctx.r9.u32);
	// addi r11,r30,28
	ctx.r11.s64 = ctx.r30.s64 + 28;
loc_82596F04:
	// addi r10,r11,4
	ctx.r10.s64 = ctx.r11.s64 + 4;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// stw r25,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r25.u32);
	// beq cr6,0x82596f28
	if (ctx.cr6.eq) goto loc_82596F28;
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
	// stw r26,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r26.u32);
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
loc_82596F28:
	// lwz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r7,r7,-1
	ctx.r7.s64 = ctx.r7.s64 + -1;
	// lwz r3,-4(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + -4);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// std r4,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r4.u64);
	// std r3,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r3.u64);
	// lfd f11,96(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// lfd f9,88(r1)
	ctx.f9.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f8,f9
	ctx.f8.f64 = f64(ctx.f9.s64);
	// frsp f0,f10
	ctx.f0.f64 = f64(f32(ctx.f10.f64));
	// frsp f13,f8
	ctx.f13.f64 = f64(f32(ctx.f8.f64));
	// fmuls f7,f0,f28
	ctx.f7.f64 = f64(f32(ctx.f0.f64 * ctx.f28.f64));
	// fdivs f6,f0,f13
	ctx.f6.f64 = f64(f32(ctx.f0.f64 / ctx.f13.f64));
	// stfs f6,16(r11)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// addi r11,r11,48
	ctx.r11.s64 = ctx.r11.s64 + 48;
	// fdivs f5,f7,f13
	ctx.f5.f64 = f64(f32(ctx.f7.f64 / ctx.f13.f64));
	// stfs f5,-12(r10)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r10.u32 + -12, temp.u32);
	// bne cr6,0x82596f04
	if (!ctx.cr6.eq) goto loc_82596F04;
	// stw r8,0(r27)
	REX_STORE_U32(ctx.r27.u32 + 0, ctx.r8.u32);
	// addi r1,r1,208
	ctx.r1.s64 = ctx.r1.s64 + 208;
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a03ac0
	ctx.lr = 0x82596F84;
	__restfpr_27(ctx, base);
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_825B8AF8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// addi r11,r5,4
	ctx.r11.s64 = ctx.r5.s64 + 4;
	// addi r10,r5,5
	ctx.r10.s64 = ctx.r5.s64 + 5;
	// addi r8,r5,6
	ctx.r8.s64 = ctx.r5.s64 + 6;
	// rlwinm r9,r11,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// rlwinm r7,r10,4,0,27
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// rlwinm r6,r8,4,0,27
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r5,r1,-48
	ctx.r5.s64 = ctx.r1.s64 + -48;
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// lvx128 v0,r9,r3
	ea = (ctx.r9.u32 + ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r7,r3
	ea = (ctx.r7.u32 + ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v12,r6,r3
	ea = (ctx.r6.u32 + ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v13,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vsubfp v12,v12,v0
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r3,r1,-32
	ctx.r3.s64 = ctx.r1.s64 + -32;
	// vmsum3fp128 v10,v13,v13
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// vmsum3fp128 v11,v13,v12
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v12.f32), 0xEF));
	// vmsum3fp128 v9,v12,v12
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32), 0xEF));
	// stvx v10,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f9,-32(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + -32);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f13,-48(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + -48);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f0,f13,f13
	ctx.f0.f64 = f64(f32(ctx.f13.f64 * ctx.f13.f64));
	// lfs f10,-16(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + -16);
	ctx.f10.f64 = f64(temp.f32);
	// fmsubs f12,f10,f9,f0
	ctx.f12.f64 = f64(f32(std::fma(ctx.f10.f64, ctx.f9.f64, -ctx.f0.f64)));
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	ctx.cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// bne cr6,0x825b8b74
	if (!ctx.cr6.eq) goto loc_825B8B74;
loc_825B8B6C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_825B8B74:
	// lvx128 v8,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// vsubfp v0,v8,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r10,r1,-52
	ctx.r10.s64 = ctx.r1.s64 + -52;
	// addi r9,r1,-56
	ctx.r9.s64 = ctx.r1.s64 + -56;
	// stfs f0,-64(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// addi r8,r1,-60
	ctx.r8.s64 = ctx.r1.s64 + -60;
	// stfs f0,-60(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// addi r7,r1,-64
	ctx.r7.s64 = ctx.r1.s64 + -64;
	// fneg f13,f13
	ctx.f13.u64 = ctx.f13.u64 ^ 0x8000000000000000;
	// lfs f11,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f11.f64 = f64(temp.f32);
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// addi r6,r1,-64
	ctx.r6.s64 = ctx.r1.s64 + -64;
	// fdivs f12,f11,f12
	ctx.f12.f64 = f64(f32(ctx.f11.f64 / ctx.f12.f64));
	// addi r5,r1,-60
	ctx.r5.s64 = ctx.r1.s64 + -60;
	// addi r4,r1,-56
	ctx.r4.s64 = ctx.r1.s64 + -56;
	// addi r3,r1,-52
	ctx.r3.s64 = ctx.r1.s64 + -52;
	// vmsum3fp128 v7,v0,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32), 0xEF));
	// vmsum3fp128 v6,v0,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// stvx v7,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,-32
	ctx.r11.s64 = ctx.r1.s64 + -32;
	// stvx v6,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f8,-16(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + -16);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f8,-56(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// lfs f7,-32(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + -32);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,-52(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r10,r1,-16
	ctx.r10.s64 = ctx.r1.s64 + -16;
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
	// stfs f10,-64(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// stfs f0,-56(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// stfs f13,-60(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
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
	// lvlx v7,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// vmsum3fp128 v5,v0,v12
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32), 0xEF));
	// stvx v5,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f6,-16(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + -16);
	ctx.f6.f64 = f64(temp.f32);
	// fmuls f10,f6,f12
	ctx.f10.f64 = f64(f32(ctx.f6.f64 * ctx.f12.f64));
	// fcmpu cr6,f10,f0
	ctx.cr6.Compare(ctx.f10.f64, ctx.f0.f64);
	// blt cr6,0x825b8b6c
	if (ctx.cr6.lt) goto loc_825B8B6C;
	// addi r9,r1,-64
	ctx.r9.s64 = ctx.r1.s64 + -64;
	// stfs f13,-64(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -64, temp.u32);
	// addi r8,r1,-56
	ctx.r8.s64 = ctx.r1.s64 + -56;
	// stfs f0,-60(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -60, temp.u32);
	// addi r7,r1,-52
	ctx.r7.s64 = ctx.r1.s64 + -52;
	// stfs f0,-52(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -52, temp.u32);
	// addi r6,r1,-60
	ctx.r6.s64 = ctx.r1.s64 + -60;
	// stfs f9,-56(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -56, temp.u32);
	// addi r5,r1,-16
	ctx.r5.s64 = ctx.r1.s64 + -16;
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvlx v10,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v10,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// vrlimi128 v13,v12,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 78), 3));
	// vmsum3fp128 v4,v0,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32), 0xEF));
	// stvx v4,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f5,-16(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + -16);
	ctx.f5.f64 = f64(temp.f32);
	// fmuls f13,f5,f12
	ctx.f13.f64 = f64(f32(ctx.f5.f64 * ctx.f12.f64));
	// fcmpu cr6,f13,f0
	ctx.cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// blt cr6,0x825b8b6c
	if (ctx.cr6.lt) goto loc_825B8B6C;
	// fadds f4,f13,f10
	ctx.f4.f64 = f64(f32(ctx.f13.f64 + ctx.f10.f64));
	// fcmpu cr6,f4,f11
	ctx.cr6.Compare(ctx.f4.f64, ctx.f11.f64);
	// bgt cr6,0x825b8cac
	if (ctx.cr6.gt) goto loc_825B8CAC;
	// li r11,1
	ctx.r11.s64 = 1;
	// bns cr6,0x825b8cb0
	if (!ctx.cr6.so) goto loc_825B8CB0;
loc_825B8CAC:
	// li r11,0
	ctx.r11.s64 = 0;
loc_825B8CB0:
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_825D86E8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x825D86F0;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r31,r6
	ctx.r31.u64 = ctx.r6.u64;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x825d87c0
	if (!ctx.cr6.eq) goto loc_825D87C0;
	// li r3,6
	ctx.r3.s64 = 6;
	// bl 0x825d2438
	ctx.lr = 0x825D870C;
	sub_825D2438(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825d8874
	if (ctx.cr6.eq) goto loc_825D8874;
	// addi r9,r31,18
	ctx.r9.s64 = ctx.r31.s64 + 18;
	// cmplw cr6,r31,r9
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r9.u32, ctx.xer);
	// bge cr6,0x825d8874
	if (!ctx.cr6.lt) goto loc_825D8874;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// rlwinm r10,r31,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,-6856
	ctx.r11.s64 = ctx.r11.s64 + -6856;
	// subf r30,r31,r9
	ctx.r30.u64 = ctx.r9.u64 - ctx.r31.u64;
	// add r31,r10,r11
	ctx.r31.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// lis r26,-31984
	ctx.r26.s64 = -2096103424;
	// addi r28,r11,-30960
	ctx.r28.s64 = ctx.r11.s64 + -30960;
	// lis r11,-31931
	ctx.r11.s64 = -2092630016;
	// addi r27,r11,-1344
	ctx.r27.s64 = ctx.r11.s64 + -1344;
loc_825D8748:
	// lbz r11,7995(r26)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r26.u32 + 7995);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x825d876c
	if (!ctx.cr6.eq) goto loc_825D876C;
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,36(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 36);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825D876C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_825D876C:
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lvx128 v1,r0,r28
	ea = (ctx.r28.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,76(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 76);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x825D8790;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lwz r6,0(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,40(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 40);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x825D87A8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x825d8748
	if (!ctx.cr6.eq) goto loc_825D8748;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
loc_825D87C0:
	// li r3,7
	ctx.r3.s64 = 7;
	// bl 0x825d2438
	ctx.lr = 0x825D87C8;
	sub_825D2438(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825d8874
	if (ctx.cr6.eq) goto loc_825D8874;
	// addi r9,r31,21
	ctx.r9.s64 = ctx.r31.s64 + 21;
	// cmplw cr6,r31,r9
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r9.u32, ctx.xer);
	// bge cr6,0x825d8874
	if (!ctx.cr6.lt) goto loc_825D8874;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// rlwinm r10,r31,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,-6712
	ctx.r11.s64 = ctx.r11.s64 + -6712;
	// subf r30,r31,r9
	ctx.r30.u64 = ctx.r9.u64 - ctx.r31.u64;
	// add r31,r10,r11
	ctx.r31.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// lis r26,-31984
	ctx.r26.s64 = -2096103424;
	// addi r28,r11,-30960
	ctx.r28.s64 = ctx.r11.s64 + -30960;
	// lis r11,-31931
	ctx.r11.s64 = -2092630016;
	// addi r27,r11,-1344
	ctx.r27.s64 = ctx.r11.s64 + -1344;
loc_825D8804:
	// lbz r4,7995(r26)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r26.u32 + 7995);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// bne cr6,0x825d8828
	if (!ctx.cr6.eq) goto loc_825D8828;
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,36(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825D8828;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_825D8828:
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lvx128 v1,r0,r28
	ea = (ctx.r28.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,76(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 76);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825D884C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,40(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 40);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825D8864;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x825d8804
	if (!ctx.cr6.eq) goto loc_825D8804;
loc_825D8874:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_825E0438) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,15168
	ctx.r11.s64 = ctx.r11.s64 + 15168;
	// lfs f0,160(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 160);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// fadds f13,f0,f13
	ctx.f13.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// lfs f0,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// fmuls f12,f13,f0
	ctx.f12.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// lfs f0,25824(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 25824);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	ctx.cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// ble cr6,0x825e050c
	if (!ctx.cr6.gt) goto loc_825E050C;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lfs f0,15544(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 15544);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-14348(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14348);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bgt cr6,0x825e04d0
	if (ctx.cr6.gt) goto loc_825E04D0;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// lfs f13,-3468(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3468);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// blt cr6,0x825e04d0
	if (ctx.cr6.lt) goto loc_825E04D0;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lis r10,26214
	ctx.r10.s64 = 1717960704;
	// ori r9,r10,26215
	ctx.r9.u64 = ctx.r10.u64 | 26215;
	// lwz r11,27136(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 27136);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// rlwinm r11,r11,0,16,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFE;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// mulhw r8,r11,r9
	ctx.r8.s64 = (static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r9.s32)) >> 32;
	// srawi r10,r8,2
	ctx.xer.ca = (ctx.r8.s32 < 0) & ((ctx.r8.u32 & 0x3) != 0);
	ctx.r10.s64 = ctx.r8.s32 >> 2;
	// rlwinm r9,r10,1,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0x1;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r7,r10,r9
	ctx.r7.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r6,r7,1,0,30
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 1) & 0xFFFFFFFE;
	// subf r3,r6,r11
	ctx.r3.u64 = ctx.r11.u64 - ctx.r6.u64;
	// blr 
	return;
loc_825E04D0:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lis r4,26214
	ctx.r4.s64 = 1717960704;
	// ori r3,r4,26215
	ctx.r3.u64 = ctx.r4.u64 | 26215;
	// lwz r11,27136(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 27136);
	// addi r5,r11,2
	ctx.r5.s64 = ctx.r11.s64 + 2;
	// rlwinm r11,r5,0,16,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0xFFFE;
	// mulhw r10,r11,r3
	ctx.r10.s64 = (static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r3.s32)) >> 32;
	// srawi r10,r10,2
	ctx.xer.ca = (ctx.r10.s32 < 0) & ((ctx.r10.u32 & 0x3) != 0);
	ctx.r10.s64 = ctx.r10.s32 >> 2;
	// rlwinm r9,r10,1,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0x1;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r9,r10,r9
	ctx.r9.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r8,r9,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// subf r3,r8,r11
	ctx.r3.u64 = ctx.r11.u64 - ctx.r8.u64;
	// blr 
	return;
loc_825E050C:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lis r7,26214
	ctx.r7.s64 = 1717960704;
	// ori r6,r7,26215
	ctx.r6.u64 = ctx.r7.u64 | 26215;
	// lwz r11,27136(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 27136);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// mulhw r5,r11,r6
	ctx.r5.s64 = (static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r6.s32)) >> 32;
	// srawi r10,r5,2
	ctx.xer.ca = (ctx.r5.s32 < 0) & ((ctx.r5.u32 & 0x3) != 0);
	ctx.r10.s64 = ctx.r5.s32 >> 2;
	// rlwinm r9,r10,1,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0x1;
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r4,r10,r9
	ctx.r4.u64 = ctx.r10.u64 + ctx.r9.u64;
	// rlwinm r3,r4,1,0,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 1) & 0xFFFFFFFE;
	// subf r3,r3,r11
	ctx.r3.u64 = ctx.r11.u64 - ctx.r3.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_825E7ED0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x825E7ED8;
	__savegprlr_26(ctx, base);
	// stfd f31,-64(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -64, ctx.f31.u64);
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a03f64
	ctx.lr = 0x825E7EE4;
	__savevmx_124(ctx, base);
	// stwu r1,-432(r1)
	ea = -432 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r31,r11,12496
	ctx.r31.s64 = ctx.r11.s64 + 12496;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// addi r3,r1,208
	ctx.r3.s64 = ctx.r1.s64 + 208;
	// addi r4,r31,16
	ctx.r4.s64 = ctx.r31.s64 + 16;
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lwz r11,36(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x825E7F14;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// addi r4,r31,16
	ctx.r4.s64 = ctx.r31.s64 + 16;
	// lwz r10,44(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825E7F2C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lvx128 v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vaddfp v12,v0,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vpermwi128 v10,v0,7
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xF8));
	// vspltw v9,v0,3
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x0));
	// addi r9,r1,208
	ctx.r9.s64 = ctx.r1.s64 + 208;
	// vspltisw v11,0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_set1_epi32(int(0x0)));
	// vupkd3d128 v13,v11,4
	vTemp.s32[3] = ctx.v11.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v11.s16[1];
	vTemp.s32[2] = ctx.v11.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v11.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v13 = vTemp;
	// lvx128 v4,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vpermwi128 v8,v13,254
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x1));
	// vmulfp128 v0,v0,v12
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vpermwi128 v7,v12,155
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x64));
	// vpermwi128 v6,v12,99
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x9C));
	// vmulfp128 v12,v10,v7
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v7.f32)));
	// vmulfp128 v10,v9,v6
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v6.f32)));
	// vpermwi128 v9,v0,64
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xBF));
	// vpermwi128 v0,v0,164
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x5B));
	// vsubfp v9,v8,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vaddfp v8,v12,v10
	simde_mm_store_ps(ctx.v8.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vsubfp v7,v12,v10
	simde_mm_store_ps(ctx.v7.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vupkd3d128 v12,v11,4
	vTemp.s32[3] = ctx.v11.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v11.s16[1];
	vTemp.s32[2] = ctx.v11.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v11.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v12 = vTemp;
	// vpermwi128 v6,v12,174
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x51));
	// vsubfp v0,v9,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vpermwi128 v9,v8,66
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), 0xBD));
	// vsldoi v8,v7,v8,8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)ctx.v8.u8), 8));
	// vrlimi128 v9,v7,6,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 6));
	// vpermwi128 v7,v12,186
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x45));
	// vpermwi128 v11,v8,136
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), 0x77));
	// vpermwi128 v8,v12,234
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x15));
	// vrlimi128 v12,v4,14,0
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 228), 14));
	// vrlimi128 v0,v13,1,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 57), 1));
	// vpermwi128 v13,v13,171
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x54));
	// vor v10,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vrlimi128 v0,v9,6,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 6));
	// vpermwi128 v5,v10,7
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0xF8));
	// vrlimi128 v11,v10,3,0
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 228), 3));
	// vmrglw v10,v9,v5
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v9,v8,v6
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v5,v7,v12
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrglw v6,v8,v6
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrglw v7,v7,v12
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v12,v9,v5
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrglw v9,v9,v5
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v8,v6,v7
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrglw v7,v6,v7
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmsum4fp128 v6,v0,v12
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v5,v0,v8
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v2,v10,v8
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v4,v0,v9
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v1,v10,v9
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v0,v0,v7
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v10,v10,v7
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v31,v11,v12
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v30,v11,v8
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v29,v11,v9
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v12,v13,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v8,v13,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v9,v13,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v11,v11,v7
	simde_mm_store_ps(ctx.v11.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v13,v13,v7
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmrghw v7,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v6,v3,v2
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v0,v4,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v10,v1,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw128 v127,v7,v0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// addi r8,r1,144
	ctx.r8.s64 = ctx.r1.s64 + 144;
	// vmrghw128 v126,v6,v10
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// addi r10,r1,240
	ctx.r10.s64 = ctx.r1.s64 + 240;
	// vmrghw v5,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// vmrghw v11,v29,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmrghw v12,v12,v8
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v13,v9,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx128 v127,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,160
	ctx.r7.s64 = ctx.r1.s64 + 160;
	// vmrghw128 v125,v5,v11
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw128 v124,v12,v13
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// stvx128 v126,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,176
	ctx.r6.s64 = ctx.r1.s64 + 176;
	// stvx128 v125,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v125.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,192
	ctx.r5.s64 = ctx.r1.s64 + 192;
	// stvx128 v124,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v124.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_825E807C:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x825e807c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_825E807C;
	// addi r31,r1,240
	ctx.r31.s64 = ctx.r1.s64 + 240;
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
	ctx.lr = 0x825E80B8;
	sub_823121E0(ctx, base);
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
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
	ctx.lr = 0x825E80D0;
	sub_82A02E70(ctx, base);
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// ld r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// addi r3,r1,240
	ctx.r3.s64 = ctx.r1.s64 + 240;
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
	ctx.lr = 0x825E80F4;
	sub_82311FA8(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_825E8104:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x825e8104
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_825E8104;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// addi r11,r11,-21040
	ctx.r11.s64 = ctx.r11.s64 + -21040;
	// addi r7,r1,108
	ctx.r7.s64 = ctx.r1.s64 + 108;
	// addi r6,r1,104
	ctx.r6.s64 = ctx.r1.s64 + 104;
	// addi r5,r1,100
	ctx.r5.s64 = ctx.r1.s64 + 100;
	// addi r4,r1,108
	ctx.r4.s64 = ctx.r1.s64 + 108;
	// lfs f12,8(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f12.f64 = f64(temp.f32);
	// addi r3,r1,100
	ctx.r3.s64 = ctx.r1.s64 + 100;
	// lfs f13,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// fneg f10,f12
	ctx.f10.u64 = ctx.f12.u64 ^ 0x8000000000000000;
	// fneg f11,f13
	ctx.f11.u64 = ctx.f13.u64 ^ 0x8000000000000000;
	// addi r9,r1,108
	ctx.r9.s64 = ctx.r1.s64 + 108;
	// addi r31,r1,100
	ctx.r31.s64 = ctx.r1.s64 + 100;
	// stfs f10,104(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// addi r27,r1,104
	ctx.r27.s64 = ctx.r1.s64 + 104;
	// stfs f11,96(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// addi r11,r1,104
	ctx.r11.s64 = ctx.r1.s64 + 104;
	// addi r26,r1,96
	ctx.r26.s64 = ctx.r1.s64 + 96;
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// lvlx v8,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,192
	ctx.r6.s64 = ctx.r1.s64 + 192;
	// lvlx v7,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,176
	ctx.r5.s64 = ctx.r1.s64 + 176;
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v7,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// vrlimi128 v0,v8,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// stfs f12,104(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// addi r8,r1,124
	ctx.r8.s64 = ctx.r1.s64 + 124;
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// stfs f11,108(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,160
	ctx.r4.s64 = ctx.r1.s64 + 160;
	// lvlx v11,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lvlx v5,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lvlx v6,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v5,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v5.f32), 57), 4));
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// vrlimi128 v12,v6,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v6.f32), 57), 4));
	// stfs f12,104(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// addi r10,r10,6456
	ctx.r10.s64 = ctx.r10.s64 + 6456;
	// stfs f13,108(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r11,-31824
	ctx.r9.s64 = ctx.r11.s64 + -31824;
	// lvlx v3,0,r26
	temp.u32 = ctx.r26.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lvlx v4,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// rlwinm r11,r30,10,0,21
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 10) & 0xFFFFFC00;
	// lvlx v9,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v10,v4,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// vrlimi128 v9,v3,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v3.f32), 57), 4));
	// lvx128 v2,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stfs f10,96(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r3,r10,64
	ctx.r3.s64 = ctx.r10.s64 + 64;
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// vmsum3fp128 v30,v0,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// lfs f9,-780(r9)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -780);
	ctx.f9.f64 = f64(temp.f32);
	// stfs f13,96(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stfs f9,96(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r10,68
	ctx.r7.s64 = ctx.r10.s64 + 68;
	// lvx128 v3,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vaddfp v12,v12,v10
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32)));
	// lvx128 v1,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r10,72
	ctx.r6.s64 = ctx.r10.s64 + 72;
	// lvx128 v31,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v31.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r4,0
	ctx.r4.s64 = 0;
	// vspltw v0,v13,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0xFF));
	// addi r10,r1,224
	ctx.r10.s64 = ctx.r1.s64 + 224;
	// vmulfp128 v0,v12,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v30,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmaddcfp128 v13,v125,v13,v124
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v124.f32)));
	// vmaddfp128 v13,v12,v126,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v126.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddcfp128 v0,v127,v0,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v0.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// lfs f6,224(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 224);
	ctx.f6.f64 = f64(temp.f32);
	// stvx v0,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfsx f9,r11,r3
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r3.u32);
	ctx.f9.f64 = f64(temp.f32);
	// lfsx f8,r11,r7
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
	ctx.f8.f64 = f64(temp.f32);
	// lfsx f7,r11,r6
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + ctx.r6.u32);
	ctx.f7.f64 = f64(temp.f32);
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// stfs f9,112(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// stfs f8,116(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, temp.u32);
	// stfs f7,120(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stw r4,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r4.u32);
	// addi r8,r1,112
	ctx.r8.s64 = ctx.r1.s64 + 112;
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// lfs f9,4788(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4788);
	ctx.f9.f64 = f64(temp.f32);
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vmaddfp v13,v2,v13,v3
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v2.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v3.f32)));
	// vmaddfp v13,v12,v1,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v1.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp v0,v0,v31,v13
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v31.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmsum3fp128 v29,v0,v0
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stvx v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v29,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f5,128(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	ctx.f5.f64 = f64(temp.f32);
	// fsubs f4,f5,f6
	ctx.f4.f64 = f64(f32(ctx.f5.f64 - ctx.f6.f64));
	// fcmpu cr6,f4,f9
	ctx.cr6.Compare(ctx.f4.f64, ctx.f9.f64);
	// bgt cr6,0x825e8428
	if (ctx.cr6.gt) goto loc_825E8428;
	// lfs f31,112(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f31.f64 = f64(temp.f32);
	// fcmpu cr6,f11,f31
	ctx.cr6.Compare(ctx.f11.f64, ctx.f31.f64);
	// bge cr6,0x825e8428
	if (!ctx.cr6.lt) goto loc_825E8428;
	// fcmpu cr6,f31,f13
	ctx.cr6.Compare(ctx.f31.f64, ctx.f13.f64);
	// bge cr6,0x825e8428
	if (!ctx.cr6.lt) goto loc_825E8428;
	// lfs f13,120(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f10,f13
	ctx.cr6.Compare(ctx.f10.f64, ctx.f13.f64);
	// bge cr6,0x825e8428
	if (!ctx.cr6.lt) goto loc_825E8428;
	// fcmpu cr6,f13,f12
	ctx.cr6.Compare(ctx.f13.f64, ctx.f12.f64);
	// bge cr6,0x825e8428
	if (!ctx.cr6.lt) goto loc_825E8428;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f12,116(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f13,-11528(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11528);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f13
	ctx.cr6.Compare(ctx.f12.f64, ctx.f13.f64);
	// ble cr6,0x825e8428
	if (!ctx.cr6.gt) goto loc_825E8428;
	// lfs f13,0(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f13
	ctx.cr6.Compare(ctx.f12.f64, ctx.f13.f64);
	// bge cr6,0x825e8428
	if (!ctx.cr6.lt) goto loc_825E8428;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// beq cr6,0x825e83dc
	if (ctx.cr6.eq) goto loc_825E83DC;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,104(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// addi r5,r1,108
	ctx.r5.s64 = ctx.r1.s64 + 108;
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// addi r4,r1,100
	ctx.r4.s64 = ctx.r1.s64 + 100;
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lfs f3,216(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 216);
	ctx.f3.f64 = f64(temp.f32);
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// lfs f1,208(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 208);
	ctx.f1.f64 = f64(temp.f32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// addi r11,r1,104
	ctx.r11.s64 = ctx.r1.s64 + 104;
	// stfs f13,96(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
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
	// lvlx v11,0,r11
	temp.u32 = ctx.r11.u32;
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
	// vmaddcfp128 v13,v125,v13,v124
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v124.f32)));
	// vmaddfp128 v13,v12,v126,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v126.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmaddfp128 v13,v0,v127,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,112(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f2,120(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	ctx.f2.f64 = f64(temp.f32);
	// fsubs f1,f0,f1
	ctx.f1.f64 = f64(f32(ctx.f0.f64 - ctx.f1.f64));
	// fsubs f2,f2,f3
	ctx.f2.f64 = f64(f32(ctx.f2.f64 - ctx.f3.f64));
	// bl 0x829ffda8
	ctx.lr = 0x825E83C4;
	sub_829FFDA8(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-14120(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14120);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f12,f13,f0
	ctx.f12.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// fctiwz f11,f12
	ctx.f11.s64 = std::isnan(ctx.f12.f64) ? i64(INT_MIN) : (ctx.f12.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f12.f64));
	// stfiwx f11,0,r28
	REX_STORE_U32(ctx.r28.u32, ctx.f11.u32);
loc_825E83DC:
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// lfs f0,-21024(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -21024);
	ctx.f0.f64 = f64(temp.f32);
	// fneg f10,f0
	ctx.f10.u64 = ctx.f0.u64 ^ 0x8000000000000000;
	// fcmpu cr6,f10,f31
	ctx.cr6.Compare(ctx.f10.f64, ctx.f31.f64);
	// bge cr6,0x825e8410
	if (!ctx.cr6.lt) goto loc_825E8410;
	// fcmpu cr6,f31,f0
	ctx.cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// bge cr6,0x825e8410
	if (!ctx.cr6.lt) goto loc_825E8410;
	// li r3,4
	ctx.r3.s64 = 4;
	// addi r1,r1,432
	ctx.r1.s64 = ctx.r1.s64 + 432;
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a041fc
	ctx.lr = 0x825E8408;
	__restvmx_124(ctx, base);
	// lfd f31,-64(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
loc_825E8410:
	// li r3,5
	ctx.r3.s64 = 5;
	// addi r1,r1,432
	ctx.r1.s64 = ctx.r1.s64 + 432;
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a041fc
	ctx.lr = 0x825E8420;
	__restvmx_124(ctx, base);
	// lfd f31,-64(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
loc_825E8428:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,432
	ctx.r1.s64 = ctx.r1.s64 + 432;
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a041fc
	ctx.lr = 0x825E8438;
	__restvmx_124(ctx, base);
	// lfd f31,-64(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82630670) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82630678;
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
	ctx.lr = 0x8263069C;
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
	ctx.lr = 0x826306BC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r3,1636(r31)
	REX_STORE_U32(ctx.r31.u32 + 1636, ctx.r3.u32);
	// addi r11,r11,-9776
	ctx.r11.s64 = ctx.r11.s64 + -9776;
	// stw r11,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r11.u32);
loc_826306D0:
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
loc_826306E4:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826306e4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826306E4;
	// addi r8,r8,112
	ctx.r8.s64 = ctx.r8.s64 + 112;
	// cmpw cr6,r8,r30
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r30.s32, ctx.xer);
	// blt cr6,0x826306d0
	if (ctx.cr6.lt) goto loc_826306D0;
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
	// addi r6,r9,14920
	ctx.r6.s64 = ctx.r9.s64 + 14920;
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
	ctx.lr = 0x82630770;
	sub_825D8BB0(ctx, base);
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82637118) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82637120;
	__savegprlr_29(ctx, base);
	// stfd f31,-40(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -40, ctx.f31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r11,r11,26672
	ctx.r11.s64 = ctx.r11.s64 + 26672;
	// lwz r11,56(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x8263718c
	if (!ctx.cr6.eq) goto loc_8263718C;
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// addi r30,r11,10564
	ctx.r30.s64 = ctx.r11.s64 + 10564;
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// li r31,14
	ctx.r31.s64 = 14;
	// addi r29,r11,-21416
	ctx.r29.s64 = ctx.r11.s64 + -21416;
	// lfs f31,-400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
loc_82637158:
	// bl 0x8245ef00
	ctx.lr = 0x8263715C;
	sub_8245EF00(ctx, base);
	// lhz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r29
	ctx.r3.u64 = ctx.r11.u64 + ctx.r29.u64;
	// bl 0x8254c9c0
	ctx.lr = 0x8263717C;
	sub_8254C9C0(ctx, base);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r30,r30,2
	ctx.r30.s64 = ctx.r30.s64 + 2;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x82637158
	if (!ctx.cr6.eq) goto loc_82637158;
loc_8263718C:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lfd f31,-40(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -40);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82639898) {
	REX_FUNC_PROLOGUE();
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x826398b0
	if (ctx.cr6.eq) goto loc_826398B0;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// b 0x82639df0
	REX_MUSTTAIL return sub_82639DF0(ctx, base);
loc_826398B0:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82639E90) {
	REX_FUNC_PROLOGUE();
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82639ea8
	if (ctx.cr6.eq) goto loc_82639EA8;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// b 0x82639f28
	REX_MUSTTAIL return sub_82639F28(ctx, base);
loc_82639EA8:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8263A060) {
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
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x82639f28
	ctx.lr = 0x8263A080;
	sub_82639F28(ctx, base);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// addi r10,r31,160
	ctx.r10.s64 = ctx.r31.s64 + 160;
	// addi r9,r11,-7208
	ctx.r9.s64 = ctx.r11.s64 + -7208;
	// addi r11,r30,160
	ctx.r11.s64 = ctx.r30.s64 + 160;
	// li r8,16
	ctx.r8.s64 = 16;
	// stw r9,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r9.u32);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_8263A09C:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8263a09c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8263A09C;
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

DEFINE_REX_FUNC(sub_8263C680) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8263C688;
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
	// addi r11,r11,-5744
	ctx.r11.s64 = ctx.r11.s64 + -5744;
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
	// li r4,77
	ctx.r4.s64 = 77;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// bl 0x8254ead0
	ctx.lr = 0x8263C6CC;
	sub_8254EAD0(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r11,r11,-5408
	ctx.r11.s64 = ctx.r11.s64 + -5408;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r5,r11,24
	ctx.r5.s64 = ctx.r11.s64 + 24;
	// li r7,0
	ctx.r7.s64 = 0;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// li r4,297
	ctx.r4.s64 = 297;
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// stwx r28,r31,r5
	REX_STORE_U32(ctx.r31.u32 + ctx.r5.u32, ctx.r28.u32);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// bl 0x8254ead0
	ctx.lr = 0x8263C6FC;
	sub_8254EAD0(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r11,r11,-5072
	ctx.r11.s64 = ctx.r11.s64 + -5072;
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
	// li r4,323
	ctx.r4.s64 = 323;
	// bl 0x8254ead0
	ctx.lr = 0x8263C72C;
	sub_8254EAD0(ctx, base);
	// lis r11,-32020
	ctx.r11.s64 = -2098462720;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r11,r11,-4736
	ctx.r11.s64 = ctx.r11.s64 + -4736;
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
	// li r4,101
	ctx.r4.s64 = 101;
	// stwx r28,r31,r3
	REX_STORE_U32(ctx.r31.u32 + ctx.r3.u32, ctx.r28.u32);
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// bl 0x8254ead0
	ctx.lr = 0x8263C75C;
	sub_8254EAD0(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82641B20) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stfd f29,-40(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -40, ctx.f29.u64);
	// stfd f30,-32(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -32, ctx.f30.u64);
	// stfd f31,-24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -24, ctx.f31.u64);
	// stwu r1,-272(r1)
	ea = -272 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,92(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f29,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f29.f64 = f64(temp.f32);
	// bne cr6,0x82641be8
	if (!ctx.cr6.eq) goto loc_82641BE8;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r10,128(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 128);
	// lfs f10,104(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 104);
	ctx.f10.f64 = f64(temp.f32);
	// lfs f4,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f4.f64 = f64(temp.f32);
	// lfs f6,16(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 16);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f11,96(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 96);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f0,14864(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 14864);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f9,112(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 112);
	ctx.f9.f64 = f64(temp.f32);
	// fmadds f1,f10,f0,f4
	ctx.f1.f64 = f64(f32(std::fma(ctx.f10.f64, ctx.f0.f64, ctx.f4.f64)));
	// lfs f2,32(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 32);
	ctx.f2.f64 = f64(temp.f32);
	// fmadds f3,f11,f0,f6
	ctx.f3.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f0.f64, ctx.f6.f64)));
	// fmadds f10,f9,f0,f2
	ctx.f10.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f0.f64, ctx.f2.f64)));
	// lfs f13,100(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 100);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f5,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f5.f64 = f64(temp.f32);
	// lfs f12,-14064(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14064);
	ctx.f12.f64 = f64(temp.f32);
	// addic. r11,r10,-1
	ctx.xer.ca = ctx.r10.u32 > 0;
	ctx.r11.s64 = ctx.r10.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// lfs f11,36(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 36);
	ctx.f11.f64 = f64(temp.f32);
	// fnmsubs f6,f0,f12,f13
	ctx.f6.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f12.f64, -ctx.f13.f64)));
	// lfs f9,40(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 40);
	ctx.f9.f64 = f64(temp.f32);
	// fmadds f5,f13,f0,f5
	ctx.f5.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f0.f64, ctx.f5.f64)));
	// lfs f8,116(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 116);
	ctx.f8.f64 = f64(temp.f32);
	// lfs f7,120(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 120);
	ctx.f7.f64 = f64(temp.f32);
	// fmadds f8,f8,f0,f11
	ctx.f8.f64 = f64(f32(std::fma(ctx.f8.f64, ctx.f0.f64, ctx.f11.f64)));
	// fmadds f7,f7,f0,f9
	ctx.f7.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f0.f64, ctx.f9.f64)));
	// stfs f3,16(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// stfs f1,24(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// stw r11,128(r31)
	REX_STORE_U32(ctx.r31.u32 + 128, ctx.r11.u32);
	// stfs f10,32(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 32, temp.u32);
	// stfs f8,36(r31)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// stfs f7,40(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 40, temp.u32);
	// stfs f6,100(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 100, temp.u32);
	// stfs f5,20(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
	// bge 0x82641d48
	if (!ctx.cr0.lt) goto loc_82641D48;
	// li r9,3
	ctx.r9.s64 = 3;
	// stw r9,92(r31)
	REX_STORE_U32(ctx.r31.u32 + 92, ctx.r9.u32);
	// b 0x82641d48
	goto loc_82641D48;
loc_82641BE8:
	// lwz r11,308(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 308);
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// bne cr6,0x82641c9c
	if (!ctx.cr6.eq) goto loc_82641C9C;
	// lwz r8,128(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 128);
	// lfs f4,312(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 312);
	ctx.f4.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// extsw r7,r8
	ctx.r7.s64 = ctx.r8.s32;
	// lfs f0,-12920(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12920);
	ctx.f0.f64 = f64(temp.f32);
	// std r7,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r7.u64);
	// lfd f3,80(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// frsp f1,f2
	ctx.f1.f64 = f64(f32(ctx.f2.f64));
	// fdivs f31,f1,f4
	ctx.f31.f64 = f64(f32(ctx.f1.f64 / ctx.f4.f64));
	// fmuls f1,f31,f0
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f0.f64));
	// bl 0x82a00130
	ctx.lr = 0x82641C24;
	sub_82A00130(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmuls f30,f31,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f30.f64 = f64(f32(ctx.f31.f64 * ctx.f31.f64));
	// fmr f0,f1
	ctx.f0.f64 = ctx.f1.f64;
	// stfs f29,292(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 292, temp.u32);
	// lfs f13,-11688(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11688);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// fmuls f1,f31,f13
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f13.f64));
	// lfs f13,-23180(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -23180);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmuls f13,f30,f13
	ctx.f13.f64 = f64(f32(ctx.f30.f64 * ctx.f13.f64));
	// frsp f12,f0
	ctx.f12.f64 = f64(f32(ctx.f0.f64));
	// lfs f31,-14832(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14832);
	ctx.f31.f64 = f64(temp.f32);
	// fmuls f11,f13,f31
	ctx.f11.f64 = f64(f32(ctx.f13.f64 * ctx.f31.f64));
	// fmuls f10,f11,f12
	ctx.f10.f64 = f64(f32(ctx.f11.f64 * ctx.f12.f64));
	// stfs f10,288(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 288, temp.u32);
	// bl 0x82a00130
	ctx.lr = 0x82641C64;
	sub_82A00130(ctx, base);
	// lis r11,-32069
	ctx.r11.s64 = -2101673984;
	// frsp f7,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f7.f64 = f64(f32(ctx.f1.f64));
	// lwz r6,128(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 128);
	// lfs f0,30604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 30604);
	ctx.f0.f64 = f64(temp.f32);
	// addic. r11,r6,-1
	ctx.xer.ca = ctx.r6.u32 > 0;
	ctx.r11.s64 = ctx.r6.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// fmuls f9,f30,f0
	ctx.f9.f64 = f64(f32(ctx.f30.f64 * ctx.f0.f64));
	// stw r11,128(r31)
	REX_STORE_U32(ctx.r31.u32 + 128, ctx.r11.u32);
	// fmuls f8,f9,f31
	ctx.f8.f64 = f64(f32(ctx.f9.f64 * ctx.f31.f64));
	// fmuls f6,f8,f7
	ctx.f6.f64 = f64(f32(ctx.f8.f64 * ctx.f7.f64));
	// stfs f6,296(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 296, temp.u32);
	// bge 0x82641d48
	if (!ctx.cr0.lt) goto loc_82641D48;
	// li r5,0
	ctx.r5.s64 = 0;
	// stw r5,308(r31)
	REX_STORE_U32(ctx.r31.u32 + 308, ctx.r5.u32);
	// b 0x82641d48
	goto loc_82641D48;
loc_82641C9C:
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// bne cr6,0x82641d48
	if (!ctx.cr6.eq) goto loc_82641D48;
	// lwz r4,128(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 128);
	// lfs f5,312(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 312);
	ctx.f5.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// extsw r3,r4
	ctx.r3.s64 = ctx.r4.s32;
	// lfs f0,-12916(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12916);
	ctx.f0.f64 = f64(temp.f32);
	// std r3,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
	// lfd f4,80(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// frsp f2,f3
	ctx.f2.f64 = f64(f32(ctx.f3.f64));
	// fdivs f31,f2,f5
	ctx.f31.f64 = f64(f32(ctx.f2.f64 / ctx.f5.f64));
	// fmuls f1,f31,f0
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f0.f64));
	// bl 0x82a00130
	ctx.lr = 0x82641CD4;
	sub_82A00130(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmuls f30,f31,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f30.f64 = f64(f32(ctx.f31.f64 * ctx.f31.f64));
	// fmr f0,f1
	ctx.f0.f64 = ctx.f1.f64;
	// stfs f29,292(r31)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r31.u32 + 292, temp.u32);
	// lfs f13,-11692(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11692);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// fmuls f1,f31,f13
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f13.f64));
	// lfs f13,29464(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29464);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmuls f13,f30,f13
	ctx.f13.f64 = f64(f32(ctx.f30.f64 * ctx.f13.f64));
	// frsp f12,f0
	ctx.f12.f64 = f64(f32(ctx.f0.f64));
	// lfs f31,-14832(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14832);
	ctx.f31.f64 = f64(temp.f32);
	// fmuls f11,f13,f31
	ctx.f11.f64 = f64(f32(ctx.f13.f64 * ctx.f31.f64));
	// fmuls f10,f11,f12
	ctx.f10.f64 = f64(f32(ctx.f11.f64 * ctx.f12.f64));
	// stfs f10,288(r31)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r31.u32 + 288, temp.u32);
	// bl 0x82a00130
	ctx.lr = 0x82641D14;
	sub_82A00130(ctx, base);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// frsp f7,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f7.f64 = f64(f32(ctx.f1.f64));
	// lwz r10,128(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 128);
	// lfs f0,-20480(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -20480);
	ctx.f0.f64 = f64(temp.f32);
	// addic. r11,r10,-1
	ctx.xer.ca = ctx.r10.u32 > 0;
	ctx.r11.s64 = ctx.r10.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// fmuls f9,f30,f0
	ctx.f9.f64 = f64(f32(ctx.f30.f64 * ctx.f0.f64));
	// stw r11,128(r31)
	REX_STORE_U32(ctx.r31.u32 + 128, ctx.r11.u32);
	// fmuls f8,f9,f31
	ctx.f8.f64 = f64(f32(ctx.f9.f64 * ctx.f31.f64));
	// fmuls f6,f8,f7
	ctx.f6.f64 = f64(f32(ctx.f8.f64 * ctx.f7.f64));
	// stfs f6,296(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 296, temp.u32);
	// bge 0x82641d48
	if (!ctx.cr0.lt) goto loc_82641D48;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r9,308(r31)
	REX_STORE_U32(ctx.r31.u32 + 308, ctx.r9.u32);
loc_82641D48:
	// addi r8,r31,288
	ctx.r8.s64 = ctx.r31.s64 + 288;
	// addi r3,r1,160
	ctx.r3.s64 = ctx.r1.s64 + 160;
	// lvx128 v1,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x823dd7d0
	ctx.lr = 0x82641D58;
	sub_823DD7D0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82641D68:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82641d68
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82641D68;
	// addi r6,r1,144
	ctx.r6.s64 = ctx.r1.s64 + 144;
	// addi r5,r1,128
	ctx.r5.s64 = ctx.r1.s64 + 128;
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// lvx128 v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r11,-20464
	ctx.r10.s64 = ctx.r11.s64 + -20464;
	// lvx128 v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v9,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,8
	ctx.r11.s64 = 8;
	// lvx128 v8,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82641DA8:
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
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
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,84(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f29,f0
	ctx.cr6.Compare(ctx.f29.f64, ctx.f0.f64);
	// ble cr6,0x82641ddc
	if (!ctx.cr6.gt) goto loc_82641DDC;
	// fmr f29,f0
	ctx.f29.f64 = ctx.f0.f64;
loc_82641DDC:
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// addi r10,r10,16
	ctx.r10.s64 = ctx.r10.s64 + 16;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82641da8
	if (!ctx.cr6.eq) goto loc_82641DA8;
	// fneg f5,f29
	ctx.f5.u64 = ctx.f29.u64 ^ 0x8000000000000000;
	// stfs f5,304(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 304, temp.u32);
	// addi r1,r1,272
	ctx.r1.s64 = ctx.r1.s64 + 272;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f29,-40(r1)
	ctx.f29.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -40);
	// lfd f30,-32(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -32);
	// lfd f31,-24(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8265BD18) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x8265BD20;
	__savegprlr_26(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// addi r29,r11,27824
	ctx.r29.s64 = ctx.r11.s64 + 27824;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// lwz r11,-4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + -4);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8265bd70
	if (!ctx.cr6.eq) goto loc_8265BD70;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// addi r5,r29,-4
	ctx.r5.s64 = ctx.r29.s64 + -4;
	// addi r31,r11,6736
	ctx.r31.s64 = ctx.r11.s64 + 6736;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r4,r31,-4552
	ctx.r4.s64 = ctx.r31.s64 + -4552;
	// addi r30,r11,-25560
	ctx.r30.s64 = ctx.r11.s64 + -25560;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8242a6a0
	ctx.lr = 0x8265BD60;
	sub_8242A6A0(ctx, base);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8242a700
	ctx.lr = 0x8265BD70;
	sub_8242A700(ctx, base);
loc_8265BD70:
	// lwz r11,8(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 8);
	// lwz r11,40(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 40);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8265bd88
	if (!ctx.cr6.eq) goto loc_8265BD88;
	// li r28,0
	ctx.r28.s64 = 0;
	// b 0x8265bdb0
	goto loc_8265BDB0;
loc_8265BD88:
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
	// lwz r10,2948(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 2948);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r28,r11,12
	ctx.r28.s64 = ctx.r11.s64 + 12;
loc_8265BDB0:
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// lwz r30,48(r27)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r27.u32 + 48);
	// addi r31,r11,-22160
	ctx.r31.s64 = ctx.r11.s64 + -22160;
	// lwz r11,2368(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2368);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8265bdd0
	if (ctx.cr6.eq) goto loc_8265BDD0;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x8265be24
	goto loc_8265BE24;
loc_8265BDD0:
	// lwz r11,2516(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2516);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8265bdf8
	if (ctx.cr6.eq) goto loc_8265BDF8;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// rlwinm r8,r30,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,21528
	ctx.r11.s64 = ctx.r11.s64 + 21528;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwzx r7,r8,r11
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r11.u32);
	// lwzx r4,r7,r31
	ctx.r4.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r31.u32);
	// bl 0x82768738
	ctx.lr = 0x8265BDF8;
	sub_82768738(ctx, base);
loc_8265BDF8:
	// lwz r11,2520(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 2520);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8265be20
	if (ctx.cr6.eq) goto loc_8265BE20;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// rlwinm r6,r30,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,21800
	ctx.r11.s64 = ctx.r11.s64 + 21800;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwzx r5,r6,r11
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r11.u32);
	// lwzx r4,r5,r31
	ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r31.u32);
	// bl 0x827687a8
	ctx.lr = 0x8265BE20;
	sub_827687A8(ctx, base);
loc_8265BE20:
	// li r11,1
	ctx.r11.s64 = 1;
loc_8265BE24:
	// cntlzw r4,r11
	ctx.r4.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// lwz r11,12(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 12);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// rlwinm r10,r4,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 27) & 0x1;
	// stw r10,28(r11)
	REX_STORE_U32(ctx.r11.u32 + 28, ctx.r10.u32);
	// lwz r5,0(r29)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lwz r4,-4(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + -4);
	// bl 0x827686a0
	ctx.lr = 0x8265BE44;
	sub_827686A0(ctx, base);
	// lis r10,-31912
	ctx.r10.s64 = -2091384832;
	// lwz r11,-7984(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + -7984);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// lis r9,-31912
	ctx.r9.s64 = -2091384832;
	// addi r9,r9,-8000
	ctx.r9.s64 = ctx.r9.s64 + -8000;
	// bne cr6,0x8265bec8
	if (!ctx.cr6.eq) goto loc_8265BEC8;
	// lis r8,-32232
	ctx.r8.s64 = -2112356352;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// addi r7,r1,92
	ctx.r7.s64 = ctx.r1.s64 + 92;
	// addi r6,r1,88
	ctx.r6.s64 = ctx.r1.s64 + 88;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lfs f0,-11580(r8)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r8,-32229
	ctx.r8.s64 = -2112159744;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r4,r1,84
	ctx.r4.s64 = ctx.r1.s64 + 84;
	// stw r11,-7984(r10)
	REX_STORE_U32(ctx.r10.u32 + -7984, ctx.r11.u32);
	// lfs f0,23636(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 23636);
	ctx.f0.f64 = f64(temp.f32);
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lfs f13,-8664(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -8664);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,88(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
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
	// vor v1,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x8265becc
	goto loc_8265BECC;
loc_8265BEC8:
	// lvx128 v1,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8265BECC:
	// lwz r11,8(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 8);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// lwz r4,-4(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + -4);
	// addi r3,r11,1056
	ctx.r3.s64 = ctx.r11.s64 + 1056;
	// bl 0x82715708
	ctx.lr = 0x8265BEE0;
	sub_82715708(ctx, base);
	// lwz r3,4(r26)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r26.u32 + 4);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x8265bf0c
	if (ctx.cr6.eq) goto loc_8265BF0C;
	// rotlwi r3,r3,0
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r3.u32, 0);
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8265BF04;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
loc_8265BF0C:
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82669890) {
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
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r11,r11,15152
	ctx.r11.s64 = ctx.r11.s64 + 15152;
	// addi r10,r31,48
	ctx.r10.s64 = ctx.r31.s64 + 48;
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,26256
	ctx.r11.s64 = ctx.r11.s64 + 26256;
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vsubfp v0,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// lvx128 v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f31,-11580(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// vmsum3fp128 v12,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stvx v12,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,96(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// ble cr6,0x826698fc
	if (!ctx.cr6.gt) goto loc_826698FC;
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r8,72(r31)
	REX_STORE_U32(ctx.r31.u32 + 72, ctx.r8.u32);
	// b 0x82669904
	goto loc_82669904;
loc_826698FC:
	// li r7,0
	ctx.r7.s64 = 0;
	// stw r7,72(r31)
	REX_STORE_U32(ctx.r31.u32 + 72, ctx.r7.u32);
loc_82669904:
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// lfs f13,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f11,4(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f11.f64 = f64(temp.f32);
	// addi r30,r31,16
	ctx.r30.s64 = ctx.r31.s64 + 16;
	// lfs f0,-24724(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24724);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fadds f13,f13,f0
	ctx.f13.f64 = f64(f32(ctx.f13.f64 + ctx.f0.f64));
	// lfd f12,-14936(r11)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r11.u32 + -14936);
	// fsubs f10,f13,f11
	ctx.f10.f64 = f64(f32(ctx.f13.f64 - ctx.f11.f64));
	// fsel f9,f10,f12,f13
	ctx.f9.f64 = ctx.f10.f64 >= 0.0 ? ctx.f12.f64 : ctx.f13.f64;
	// stfs f9,0(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// lfs f8,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// fadds f0,f0,f8
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f8.f64));
	// lfs f7,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f7.f64 = f64(temp.f32);
	// fsubs f6,f0,f7
	ctx.f6.f64 = f64(f32(ctx.f0.f64 - ctx.f7.f64));
	// fsel f5,f6,f12,f0
	ctx.f5.f64 = ctx.f6.f64 >= 0.0 ? ctx.f12.f64 : ctx.f0.f64;
	// stfs f5,0(r30)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r30.u32 + 0, temp.u32);
	// fmr f4,f5
	ctx.f4.f64 = ctx.f5.f64;
	// fcmpu cr6,f4,f31
	ctx.cr6.Compare(ctx.f4.f64, ctx.f31.f64);
	// bne cr6,0x82669978
	if (!ctx.cr6.eq) goto loc_82669978;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lfs f0,-252(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -252);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// bl 0x8276b5f0
	ctx.lr = 0x82669968;
	sub_8276B5F0(ctx, base);
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// lfs f0,10316(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10316);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f3,f1,f0
	ctx.f3.f64 = f64(f32(ctx.f1.f64 + ctx.f0.f64));
	// stfs f3,20(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 20, temp.u32);
loc_82669978:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82674110
	ctx.lr = 0x82669984;
	sub_82674110(ctx, base);
	// stfs f1,8(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f31,-32(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -32);
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82675B98) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82675BA0;
	__savegprlr_29(ctx, base);
	// lis r10,-32067
	ctx.r10.s64 = -2101542912;
	// lis r11,-31923
	ctx.r11.s64 = -2092105728;
	// addi r4,r10,-16520
	ctx.r4.s64 = ctx.r10.s64 + -16520;
	// lis r10,-31923
	ctx.r10.s64 = -2092105728;
	// lis r7,-32251
	ctx.r7.s64 = -2113601536;
	// addi r6,r10,4512
	ctx.r6.s64 = ctx.r10.s64 + 4512;
	// li r30,0
	ctx.r30.s64 = 0;
	// addi r11,r11,2512
	ctx.r11.s64 = ctx.r11.s64 + 2512;
	// lis r10,-31923
	ctx.r10.s64 = -2092105728;
	// lfs f9,-240(r7)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -240);
	ctx.f9.f64 = f64(temp.f32);
	// mr r8,r30
	ctx.r8.u64 = ctx.r30.u64;
	// addi r11,r11,36
	ctx.r11.s64 = ctx.r11.s64 + 36;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// addi r31,r10,3568
	ctx.r31.s64 = ctx.r10.s64 + 3568;
	// li r5,1
	ctx.r5.s64 = 1;
loc_82675BDC:
	// addi r10,r31,8
	ctx.r10.s64 = ctx.r31.s64 + 8;
	// lfsx f0,r9,r31
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + ctx.r31.u32);
	ctx.f0.f64 = f64(temp.f32);
	// addi r7,r6,4
	ctx.r7.s64 = ctx.r6.s64 + 4;
	// stfs f0,-8(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -8, temp.u32);
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// lfsx f13,r9,r6
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + ctx.r6.u32);
	ctx.f13.f64 = f64(temp.f32);
	// addi r29,r6,8
	ctx.r29.s64 = ctx.r6.s64 + 8;
	// lfsx f12,r9,r7
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + ctx.r7.u32);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f0,-4(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -4);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f10,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f0,-4(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -4, temp.u32);
	// stfs f10,0(r11)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// lfsx f11,r9,r29
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + ctx.r29.u32);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f13,4(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// stfs f12,8(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 8, temp.u32);
	// stfs f11,12(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 12, temp.u32);
	// stw r5,-12(r11)
	REX_STORE_U32(ctx.r11.u32 + -12, ctx.r5.u32);
	// lwz r10,40(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 40);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x82675c34
	if (!ctx.cr6.eq) goto loc_82675C34;
	// mr r10,r30
	ctx.r10.u64 = ctx.r30.u64;
	// b 0x82675c60
	goto loc_82675C60;
loc_82675C34:
	// lwz r10,0(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lwz r10,0(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lwz r7,20(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
	// add r7,r7,r10
	ctx.r7.u64 = ctx.r7.u64 + ctx.r10.u64;
	// lwz r7,24(r7)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + 24);
	// add r7,r7,r8
	ctx.r7.u64 = ctx.r7.u64 + ctx.r8.u64;
	// rlwinm r7,r7,4,0,27
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 4) & 0xFFFFFFF0;
	// add r7,r7,r10
	ctx.r7.u64 = ctx.r7.u64 + ctx.r10.u64;
	// lwz r7,4132(r7)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + 4132);
	// add r10,r7,r10
	ctx.r10.u64 = ctx.r7.u64 + ctx.r10.u64;
	// addi r10,r10,12
	ctx.r10.s64 = ctx.r10.s64 + 12;
loc_82675C60:
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// lfs f0,0(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,16(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// stw r10,44(r11)
	REX_STORE_U32(ctx.r11.u32 + 44, ctx.r10.u32);
	// stfs f9,20(r11)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// stw r30,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r30.u32);
	// stw r5,48(r11)
	REX_STORE_U32(ctx.r11.u32 + 48, ctx.r5.u32);
	// addi r9,r9,16
	ctx.r9.s64 = ctx.r9.s64 + 16;
	// addi r4,r4,4
	ctx.r4.s64 = ctx.r4.s64 + 4;
	// addi r11,r11,176
	ctx.r11.s64 = ctx.r11.s64 + 176;
	// cmpwi cr6,r8,6
	ctx.cr6.Compare<i32>(ctx.r8.s32, 6, ctx.xer);
	// blt cr6,0x82675bdc
	if (ctx.cr6.lt) goto loc_82675BDC;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8267CA98) {
	REX_FUNC_PROLOGUE();
	// std r30,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r30.u64);
	// std r31,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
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
loc_8267CAC8:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x8267cb38
	if (ctx.cr6.lt) goto loc_8267CB38;
	// cmpwi cr6,r3,5
	ctx.cr6.Compare<i32>(ctx.r3.s32, 5, ctx.xer);
	// bge cr6,0x8267cb38
	if (!ctx.cr6.lt) goto loc_8267CB38;
	// lbz r11,-32(r6)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r6.u32 + -32);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8267cb38
	if (ctx.cr6.eq) goto loc_8267CB38;
	// lbz r10,-29(r6)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r6.u32 + -29);
	// cmplwi cr6,r10,3
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3, ctx.xer);
	// bne cr6,0x8267cb38
	if (!ctx.cr6.eq) goto loc_8267CB38;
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
	// ble cr6,0x8267cb38
	if (!ctx.cr6.gt) goto loc_8267CB38;
	// lwz r8,0(r6)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// lwzx r11,r11,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
loc_8267CB18:
	// lhz r30,0(r11)
	ctx.r30.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// extsh r30,r30
	ctx.r30.s64 = ctx.r30.s16;
	// cmpw cr6,r8,r30
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r30.s32, ctx.xer);
	// beq cr6,0x8267cb64
	if (ctx.cr6.eq) goto loc_8267CB64;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// cmpw cr6,r10,r9
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x8267cb18
	if (ctx.cr6.lt) goto loc_8267CB18;
loc_8267CB38:
	// addi r6,r6,4336
	ctx.r6.s64 = ctx.r6.s64 + 4336;
	// addi r11,r31,25548
	ctx.r11.s64 = ctx.r31.s64 + 25548;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// cmpw cr6,r6,r11
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x8267cac8
	if (ctx.cr6.lt) goto loc_8267CAC8;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,27964(r10)
	REX_STORE_U32(ctx.r10.u32 + 27964, ctx.r11.u32);
	// ld r30,-16(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// ld r31,-8(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
loc_8267CB64:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r10,27964(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 27964);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// stw r10,27964(r11)
	REX_STORE_U32(ctx.r11.u32 + 27964, ctx.r10.u32);
	// ld r30,-16(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// ld r31,-8(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82688148) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82688150;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// addi r11,r11,-25744
	ctx.r11.s64 = ctx.r11.s64 + -25744;
	// li r30,8
	ctx.r30.s64 = 8;
	// addi r31,r11,8
	ctx.r31.s64 = ctx.r11.s64 + 8;
loc_82688168:
	// lwz r11,40(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 40);
	// lwz r10,-8(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + -8);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// lwz r9,36(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// add r11,r9,r11
	ctx.r11.u64 = ctx.r9.u64 + ctx.r11.u64;
	// lwz r8,32(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmplw cr6,r10,r8
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r8.u32, ctx.xer);
	// blt cr6,0x82688194
	if (ctx.cr6.lt) goto loc_82688194;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x826881a0
	goto loc_826881A0;
loc_82688194:
	// lwz r7,44(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// rlwinm r6,r10,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r7,r6
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r6.u32);
loc_826881A0:
	// lwz r10,-4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// lwz r5,20(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmplw cr6,r10,r5
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r5.u32, ctx.xer);
	// blt cr6,0x826881b8
	if (ctx.cr6.lt) goto loc_826881B8;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x826881c4
	goto loc_826881C4;
loc_826881B8:
	// lwz r4,32(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// rlwinm r3,r10,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r4,r3
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + ctx.r3.u32);
loc_826881C4:
	// lwz r10,28(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x826881f0
	if (ctx.cr6.eq) goto loc_826881F0;
	// lwz r8,24(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// cmplw cr6,r9,r8
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
	// bge cr6,0x826881f0
	if (!ctx.cr6.lt) goto loc_826881F0;
	// rlwinm r9,r9,6,0,25
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 6) & 0xFFFFFFC0;
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// b 0x826881f4
	goto loc_826881F4;
loc_826881F0:
	// li r11,0
	ctx.r11.s64 = 0;
loc_826881F4:
	// addi r3,r11,48
	ctx.r3.s64 = ctx.r11.s64 + 48;
	// lwz r5,8(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// lwz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// bl 0x8249bb70
	ctx.lr = 0x82688204;
	sub_8249BB70(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,20
	ctx.r31.s64 = ctx.r31.s64 + 20;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x82688168
	if (!ctx.cr6.eq) goto loc_82688168;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8268E080) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x8268E088;
	__savegprlr_27(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r11,27184(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 27184);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x8268e0b8
	if (!ctx.cr6.eq) goto loc_8268E0B8;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lfs f0,6380(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 6380);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lfs f13,1060(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1060);
	ctx.f13.f64 = f64(temp.f32);
	// li r11,1
	ctx.r11.s64 = 1;
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// blt cr6,0x8268e0bc
	if (ctx.cr6.lt) goto loc_8268E0BC;
loc_8268E0B8:
	// li r11,0
	ctx.r11.s64 = 0;
loc_8268E0BC:
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// lis r30,-32067
	ctx.r30.s64 = -2101542912;
	// stw r11,28008(r10)
	REX_STORE_U32(ctx.r10.u32 + 28008, ctx.r11.u32);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lwz r31,-29672(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + -29672);
	// lbz r10,7995(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 7995);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x8268e0ec
	if (!ctx.cr6.eq) goto loc_8268E0EC;
	// cmplwi cr6,r31,200
	ctx.cr6.Compare<u32>(ctx.r31.u32, 200, ctx.xer);
	// bge cr6,0x8268e0ec
	if (!ctx.cr6.lt) goto loc_8268E0EC;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// stw r31,-29672(r30)
	REX_STORE_U32(ctx.r30.u32 + -29672, ctx.r31.u32);
loc_8268E0EC:
	// bl 0x8268c9b8
	ctx.lr = 0x8268E0F0;
	sub_8268C9B8(ctx, base);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// li r8,0
	ctx.r8.s64 = 0;
	// lwz r11,28788(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 28788);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x8268e13c
	if (!ctx.cr6.eq) goto loc_8268E13C;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r10,r11,-23780
	ctx.r10.s64 = ctx.r11.s64 + -23780;
	// lbz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + 0);
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// li r9,1
	ctx.r9.s64 = 1;
	// beq cr6,0x8268e120
	if (ctx.cr6.eq) goto loc_8268E120;
	// li r9,0
	ctx.r9.s64 = 0;
loc_8268E120:
	// lbz r7,1(r10)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r10.u32 + 1);
	// li r11,1
	ctx.r11.s64 = 1;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// beq cr6,0x8268e134
	if (ctx.cr6.eq) goto loc_8268E134;
	// li r11,0
	ctx.r11.s64 = 0;
loc_8268E134:
	// add. r6,r11,r9
	ctx.r6.u64 = ctx.r11.u64 + ctx.r9.u64;
	ctx.cr0.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// beq 0x8268e148
	if (ctx.cr0.eq) goto loc_8268E148;
loc_8268E13C:
	// cmplwi cr6,r31,50
	ctx.cr6.Compare<u32>(ctx.r31.u32, 50, ctx.xer);
	// ble cr6,0x8268e148
	if (!ctx.cr6.gt) goto loc_8268E148;
	// li r8,1
	ctx.r8.s64 = 1;
loc_8268E148:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// stw r8,27960(r11)
	REX_STORE_U32(ctx.r11.u32 + 27960, ctx.r8.u32);
	// beq cr6,0x8268e1dc
	if (ctx.cr6.eq) goto loc_8268E1DC;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,-29672(r30)
	REX_STORE_U32(ctx.r30.u32 + -29672, ctx.r11.u32);
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// addi r9,r11,-17352
	ctx.r9.s64 = ctx.r11.s64 + -17352;
	// lwz r11,5640(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 5640);
	// cmpwi cr6,r11,68
	ctx.cr6.Compare<i32>(ctx.r11.s32, 68, ctx.xer);
	// bgt cr6,0x8268e1dc
	if (ctx.cr6.gt) goto loc_8268E1DC;
	// lwz r10,5644(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 5644);
	// cmpwi cr6,r10,68
	ctx.cr6.Compare<i32>(ctx.r10.s32, 68, ctx.xer);
	// blt cr6,0x8268e1dc
	if (ctx.cr6.lt) goto loc_8268E1DC;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// subfic r8,r11,68
	ctx.xer.ca = ctx.r11.u32 <= 68;
	ctx.r8.u64 = static_cast<u64>(68) - ctx.r11.u64;
	// lbz r10,-13998(r10)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + -13998);
	// cmplwi cr6,r10,4
	ctx.cr6.Compare<u32>(ctx.r10.u32, 4, ctx.xer);
	// beq cr6,0x8268e1ac
	if (ctx.cr6.eq) goto loc_8268E1AC;
	// cmplwi cr6,r10,6
	ctx.cr6.Compare<u32>(ctx.r10.u32, 6, ctx.xer);
	// bne cr6,0x8268e1cc
	if (!ctx.cr6.eq) goto loc_8268E1CC;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r5,-14106(r11)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r11.u32 + -14106);
	// cmplwi cr6,r5,4
	ctx.cr6.Compare<u32>(ctx.r5.u32, 4, ctx.xer);
	// bne cr6,0x8268e1cc
	if (!ctx.cr6.eq) goto loc_8268E1CC;
loc_8268E1AC:
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lbz r11,-12169(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -12169);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8268e1dc
	if (!ctx.cr6.eq) goto loc_8268E1DC;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lbz r11,-12077(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -12077);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8268e1dc
	if (!ctx.cr6.eq) goto loc_8268E1DC;
loc_8268E1CC:
	// addi r10,r9,2862
	ctx.r10.s64 = ctx.r9.s64 + 2862;
	// mulli r11,r8,28
	ctx.r11.s64 = static_cast<i64>(ctx.r8.u64 * static_cast<u64>(28));
	// li r9,0
	ctx.r9.s64 = 0;
	// sthx r9,r11,r10
	REX_STORE_U16(ctx.r11.u32 + ctx.r10.u32, ctx.r9.u16);
loc_8268E1DC:
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// addi r29,r11,-20096
	ctx.r29.s64 = ctx.r11.s64 + -20096;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r27,27984(r11)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r11.u32 + 27984);
	// cmpwi cr6,r27,0
	ctx.cr6.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// beq cr6,0x8268e1fc
	if (ctx.cr6.eq) goto loc_8268E1FC;
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// addi r29,r11,-20048
	ctx.r29.s64 = ctx.r11.s64 + -20048;
loc_8268E1FC:
	// lis r11,-31921
	ctx.r11.s64 = -2091974656;
	// vspltisw v11,0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// addi r11,r11,-29184
	ctx.r11.s64 = ctx.r11.s64 + -29184;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// li r28,3
	ctx.r28.s64 = 3;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31922
	ctx.r11.s64 = -2092040192;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r11,r11,-19600
	ctx.r11.s64 = ctx.r11.s64 + -19600;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vspltisw v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x1)));
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// vcfsx v10,v0,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v0.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// lvx128 v12,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// lvx128 v13,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v12,v13,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vmsum3fp128 v0,v12,v12
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32), 0xEF));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v9,v0,v10
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vcmpeqfp v11,v0,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vmulfp128 v8,v13,v13
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v10,v9,v8,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v10.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v13,v13,v10,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v13,v12,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v11,v13,v0,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8268E284:
	// lwz r31,4(r29)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x8268e2b4
	if (ctx.cr6.eq) goto loc_8268E2B4;
	// li r30,0
	ctx.r30.s64 = 0;
loc_8268E294:
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// add r3,r30,r11
	ctx.r3.u64 = ctx.r30.u64 + ctx.r11.u64;
	// bl 0x8268cae0
	ctx.lr = 0x8268E2A4;
	sub_8268CAE0(ctx, base);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r30,r30,176
	ctx.r30.s64 = ctx.r30.s64 + 176;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x8268e294
	if (!ctx.cr6.eq) goto loc_8268E294;
loc_8268E2B4:
	// addi r28,r28,-1
	ctx.r28.s64 = ctx.r28.s64 + -1;
	// addi r29,r29,16
	ctx.r29.s64 = ctx.r29.s64 + 16;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x8268e284
	if (!ctx.cr6.eq) goto loc_8268E284;
	// cmpwi cr6,r27,0
	ctx.cr6.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// beq cr6,0x8268e2d8
	if (ctx.cr6.eq) goto loc_8268E2D8;
	// bl 0x82690508
	ctx.lr = 0x8268E2D0;
	sub_82690508(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_8268E2D8:
	// bl 0x8268f268
	ctx.lr = 0x8268E2DC;
	sub_8268F268(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8269F448) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	PPCVRegister vTemp{};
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
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a03f5c
	ctx.lr = 0x8269F464;
	__savevmx_123(ctx, base);
	// stwu r1,-352(r1)
	ea = -352 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lfs f0,24(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,28(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 28);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bge cr6,0x8269f818
	if (!ctx.cr6.lt) goto loc_8269F818;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r30,r11,-5900
	ctx.r30.s64 = ctx.r11.s64 + -5900;
	// lfs f31,-5680(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + -5680);
	ctx.f31.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// blt cr6,0x8269f818
	if (ctx.cr6.lt) goto loc_8269F818;
	// lwz r11,40(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// lwz r10,44(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// li r7,0
	ctx.r7.s64 = 0;
	// rlwinm r9,r11,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r5,36(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// li r6,0
	ctx.r6.s64 = 0;
	// lwzx r4,r9,r10
	ctx.r4.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r10.u32);
	// bl 0x82698ff0
	ctx.lr = 0x8269F4B4;
	sub_82698FF0(ctx, base);
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// lfs f0,12(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 12);
	ctx.f0.f64 = f64(temp.f32);
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// lfs f13,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// addi r6,r1,84
	ctx.r6.s64 = ctx.r1.s64 + 84;
	// stfs f13,84(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r5,r1,92
	ctx.r5.s64 = ctx.r1.s64 + 92;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// vspltisw128 v123,0
	simde_mm_store_si128((simde__m128i*)ctx.v123.u32, simde_mm_set1_epi32(int(0x0)));
	// stfs f31,92(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// lis r11,-32018
	ctx.r11.s64 = -2098331648;
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vupkd3d128 v12,v123,4
	vTemp.s32[3] = ctx.v123.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[1];
	vTemp.s32[2] = ctx.v123.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v12 = vTemp;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f1,104(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 104);
	ctx.f1.f64 = f64(temp.f32);
	// vor128 v127,v123,v123
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v123.u8));
	// vor128 v126,v123,v123
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_load_si128((simde__m128i*)ctx.v123.u8));
	// vor128 v125,v123,v123
	simde_mm_store_si128((simde__m128i*)ctx.v125.u8, simde_mm_load_si128((simde__m128i*)ctx.v123.u8));
	// vpermwi128 v124,v12,171
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x54));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vrlimi128 v127,v0,8,0
	simde_mm_store_ps(ctx.v127.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 228), 8));
	// vrlimi128 v126,v0,4,0
	simde_mm_store_ps(ctx.v126.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 228), 4));
	// vrlimi128 v125,v0,2,0
	simde_mm_store_ps(ctx.v125.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 228), 2));
	// bl 0x82312288
	ctx.lr = 0x8269F52C;
	sub_82312288(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8269F53C:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8269f53c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8269F53C;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// lfs f12,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f12.f64 = f64(temp.f32);
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// lfs f11,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// addi r10,r1,160
	ctx.r10.s64 = ctx.r1.s64 + 160;
	// lfs f0,-27984(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + -27984);
	ctx.f0.f64 = f64(temp.f32);
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// stfs f12,92(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// stfs f11,80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvx128 v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// lvx128 v11,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,92
	ctx.r6.s64 = ctx.r1.s64 + 92;
	// lvx128 v10,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v9,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stfs f31,84(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// vmrglw v10,v9,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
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
	// vmsum4fp128 v8,v126,v0
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v3,v126,v11
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v7,v126,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v4,v126,v12
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v2,v125,v0
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v125,v11
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v1,v125,v12
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v31,v125,v13
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v125.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v29,v124,v0
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v124.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v12,v124,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v124.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v28,v124,v13
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v124.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v27,v124,v11
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v124.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmrghw v0,v10,v6
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v13,v9,v5
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v10,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v11,v8,v4
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v9,v2,v1
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw v8,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v13,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvlx v10,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vmrghw v7,v29,v12
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v12,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// lvlx v8,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vmrghw v11,v28,v27
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v27.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vrlimi128 v10,v8,4,3
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v9,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vmrghw v11,v7,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// lvlx v7,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v9,v7,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vor v8,v10,v10
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_load_si128((simde__m128i*)ctx.v10.u8));
	// vupkd3d128 v10,v123,4
	vTemp.s32[3] = ctx.v123.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[1];
	vTemp.s32[2] = ctx.v123.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v10 = vTemp;
	// vrlimi128 v8,v9,3,2
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// vpermwi128 v9,v10,234
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x15));
	// vpermwi128 v7,v10,186
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x45));
	// vpermwi128 v6,v10,174
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x51));
	// vrlimi128 v10,v8,14,0
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 228), 14));
	// vmrghw v8,v9,v6
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrglw v6,v9,v6
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v5,v7,v10
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrglw v7,v7,v10
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v10,v8,v5
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v9,v6,v7
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrglw v8,v8,v5
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrglw v7,v6,v7
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmsum4fp128 v6,v0,v10
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v5,v0,v9
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v4,v0,v8
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmsum4fp128 v0,v0,v7
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v3,v13,v10
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v2,v13,v9
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmrghw v0,v4,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmsum4fp128 v1,v13,v8
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// vmsum4fp128 v13,v13,v7
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// addi r10,r1,176
	ctx.r10.s64 = ctx.r1.s64 + 176;
	// vmsum4fp128 v31,v12,v8
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// vmsum4fp128 v30,v12,v7
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v29,v12,v10
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v12,v12,v9
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v9,v11,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32), 0xFF));
	// vmsum4fp128 v10,v11,v10
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v10.f32), 0xFF));
	// vmsum4fp128 v28,v11,v7
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32), 0xFF));
	// vmsum4fp128 v8,v11,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v8.f32), 0xFF));
	// vmrghw v11,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v7,v3,v2
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v13,v1,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v6,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// stvx v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// vmrghw v12,v29,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v10,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v9,v7,v13
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v0,v8,v28
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v28.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v8,v12,v6
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v6.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v7,v10,v0
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// stvx v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,144
	ctx.r8.s64 = ctx.r1.s64 + 144;
	// stvx v8,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,160
	ctx.r7.s64 = ctx.r1.s64 + 160;
	// stvx v7,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8269F720:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8269f720
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8269F720;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f10,28(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 28);
	ctx.f10.f64 = f64(temp.f32);
	// fres f13,f10
	ctx.f13.f64 = f64(f32(1.0 / ctx.f10.f64));
	// lfs f9,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// addi r10,r10,29464
	ctx.r10.s64 = ctx.r10.s64 + 29464;
	// lfd f12,-14936(r11)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r11.u32 + -14936);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f11,-14904(r11)
	ctx.f11.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r11,r11,-400
	ctx.r11.s64 = ctx.r11.s64 + -400;
	// lfs f0,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fnmsubs f13,f13,f9,f0
	ctx.f13.f64 = f64(f32(-std::fma(ctx.f13.f64, ctx.f9.f64, -ctx.f0.f64)));
	// fsel f13,f13,f13,f12
	ctx.f13.f64 = ctx.f13.f64 >= 0.0 ? ctx.f13.f64 : ctx.f12.f64;
	// lfs f12,-4804(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -4804);
	ctx.f12.f64 = f64(temp.f32);
	// fsubs f8,f13,f0
	ctx.f8.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// fsel f13,f8,f11,f13
	ctx.f13.f64 = ctx.f8.f64 >= 0.0 ? ctx.f11.f64 : ctx.f13.f64;
	// fcmpu cr6,f13,f12
	ctx.cr6.Compare(ctx.f13.f64, ctx.f12.f64);
	// bge cr6,0x8269f78c
	if (!ctx.cr6.lt) goto loc_8269F78C;
	// lfs f0,-5364(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -5364);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// b 0x8269f7a4
	goto loc_8269F7A4;
loc_8269F78C:
	// lfs f12,1460(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1460);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f12
	ctx.cr6.Compare(ctx.f13.f64, ctx.f12.f64);
	// blt cr6,0x8269f7a4
	if (ctx.cr6.lt) goto loc_8269F7A4;
	// fsubs f7,f13,f12
	ctx.f7.f64 = f64(f32(ctx.f13.f64 - ctx.f12.f64));
	// lfs f13,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fnmsubs f0,f7,f13,f0
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f7.f64, ctx.f13.f64, -ctx.f0.f64)));
loc_8269F7A4:
	// lis r10,-32018
	ctx.r10.s64 = -2098331648;
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// li r3,2
	ctx.r3.s64 = 2;
	// lfs f6,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f6.f64 = f64(temp.f32);
	// addi r30,r10,-15920
	ctx.r30.s64 = ctx.r10.s64 + -15920;
	// fmuls f31,f6,f0
	ctx.f31.f64 = f64(f32(ctx.f6.f64 * ctx.f0.f64));
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// li r9,0
	ctx.r9.s64 = 0;
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// li r5,0
	ctx.r5.s64 = 0;
	// rlwinm r11,r8,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// addi r4,r1,176
	ctx.r4.s64 = ctx.r1.s64 + 176;
	// add r11,r11,r30
	ctx.r11.u64 = ctx.r11.u64 + ctx.r30.u64;
	// sth r3,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r3.u16);
	// stw r9,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r9.u32);
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r30
	ctx.r3.u64 = ctx.r11.u64 + ctx.r30.u64;
	// bl 0x8254a738
	ctx.lr = 0x8269F7F8;
	sub_8254A738(ctx, base);
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r6,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r30
	ctx.r3.u64 = ctx.r11.u64 + ctx.r30.u64;
	// bl 0x8254c9c0
	ctx.lr = 0x8269F818;
	sub_8254C9C0(ctx, base);
loc_8269F818:
	// addi r1,r1,352
	ctx.r1.s64 = ctx.r1.s64 + 352;
	// addi r12,r1,-32
	ctx.r12.s64 = ctx.r1.s64 + -32;
	// bl 0x82a041f4
	ctx.lr = 0x8269F824;
	__restvmx_123(ctx, base);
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

DEFINE_REX_FUNC(sub_826D5C00) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// addi r12,r1,-16
	ctx.r12.s64 = ctx.r1.s64 + -16;
	// bl 0x82a03f64
	ctx.lr = 0x826D5C14;
	__savevmx_124(ctx, base);
	// stwu r1,-320(r1)
	ea = -320 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r10,48(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 48);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f0,324(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 324);
	ctx.f0.f64 = f64(temp.f32);
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// extsw r9,r10
	ctx.r9.s64 = ctx.r10.s32;
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// lfs f13,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f13,80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// vupkd3d128 v127,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v127 = vTemp;
	// std r9,160(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 160, ctx.r9.u64);
	// stfs f13,88(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// stfs f13,92(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// vpermwi128 v126,v127,234
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x15));
	// vpermwi128 v125,v127,186
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x45));
	// vpermwi128 v124,v127,174
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x51));
	// lfs f12,-6332(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6332);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lfs f13,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32226
	ctx.r11.s64 = -2111963136;
	// fmuls f11,f0,f13
	ctx.f11.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// lfd f13,160(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 160);
	// fcfid f10,f13
	ctx.f10.f64 = f64(ctx.f13.s64);
	// frsp f13,f10
	ctx.f13.f64 = f64(f32(ctx.f10.f64));
	// fnmsubs f9,f13,f0,f11
	ctx.f9.f64 = f64(f32(-std::fma(ctx.f13.f64, ctx.f0.f64, -ctx.f11.f64)));
	// stfs f9,84(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lfs f0,17524(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 17524);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmsubs f8,f13,f12,f0
	ctx.f8.f64 = f64(f32(std::fma(ctx.f13.f64, ctx.f12.f64, -ctx.f0.f64)));
	// lfs f0,-14832(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14832);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f1,f8,f0
	ctx.f1.f64 = f64(f32(ctx.f8.f64 * ctx.f0.f64));
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v127,v0,14,0
	simde_mm_store_ps(ctx.v127.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 228), 14));
	// bl 0x82312358
	ctx.lr = 0x826D5CB0;
	sub_82312358(ctx, base);
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_826D5CBC:
	// ld r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r3.u32 + 0);
	// addi r3,r3,8
	ctx.r3.s64 = ctx.r3.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826d5cbc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826D5CBC;
	// vmrghw128 v12,v125,v127
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// addi r6,r1,96
	ctx.r6.s64 = ctx.r1.s64 + 96;
	// vmrghw128 v13,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r5,r1,112
	ctx.r5.s64 = ctx.r1.s64 + 112;
	// vmrglw128 v7,v125,v127
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// vmrglw128 v11,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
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
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// lvx128 v10,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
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
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v11,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// vmrghw v10,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// stvx v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826D5DB0:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826d5db0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826D5DB0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,320
	ctx.r1.s64 = ctx.r1.s64 + 320;
	// addi r12,r1,-16
	ctx.r12.s64 = ctx.r1.s64 + -16;
	// bl 0x82a041fc
	ctx.lr = 0x826D5DD4;
	__restvmx_124(ctx, base);
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826F55D0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r11,r11,30372
	ctx.r11.s64 = ctx.r11.s64 + 30372;
	// li r9,11
	ctx.r9.s64 = 11;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826F55E8:
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x826f55e8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826F55E8;
	// lbz r10,0(r4)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r4.u32 + 0);
	// clrlwi r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lbz r9,0(r4)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r4.u32 + 0);
	// rlwinm r10,r9,31,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 31) & 0x1;
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// lbz r8,0(r4)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r4.u32 + 0);
	// rlwinm r10,r8,30,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 30) & 0x1;
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lbz r7,0(r4)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r4.u32 + 0);
	// rlwinm r10,r7,29,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 29) & 0x1;
	// stw r10,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lbz r6,0(r4)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r4.u32 + 0);
	// rlwinm r10,r6,28,4,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 28) & 0xFFFFFFF;
	// stw r10,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r10.u32);
	// lbz r5,1(r4)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r4.u32 + 1);
	// clrlwi r10,r5,31
	ctx.r10.u64 = ctx.r5.u32 & 0x1;
	// stw r10,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r10.u32);
	// lbz r3,1(r4)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r4.u32 + 1);
	// rlwinm r10,r3,31,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 31) & 0x1;
	// stw r10,24(r11)
	REX_STORE_U32(ctx.r11.u32 + 24, ctx.r10.u32);
	// lbz r10,1(r4)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r4.u32 + 1);
	// rlwinm r10,r10,30,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 30) & 0x1;
	// stw r10,28(r11)
	REX_STORE_U32(ctx.r11.u32 + 28, ctx.r10.u32);
	// lbz r9,1(r4)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r4.u32 + 1);
	// rlwinm r10,r9,29,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 29) & 0x1;
	// stw r10,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r10.u32);
	// lbz r8,1(r4)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r4.u32 + 1);
	// rlwinm r10,r8,28,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 28) & 0x1;
	// stw r10,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r10.u32);
	// lbz r7,1(r4)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r4.u32 + 1);
	// rlwinm r10,r7,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 27) & 0x1;
	// stw r10,40(r11)
	REX_STORE_U32(ctx.r11.u32 + 40, ctx.r10.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_826F9808) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x826F9810;
	__savegprlr_27(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r31,r11,32576
	ctx.r31.s64 = ctx.r11.s64 + 32576;
	// li r11,7200
	ctx.r11.s64 = 7200;
	// li r29,4
	ctx.r29.s64 = 4;
	// stw r11,-18840(r10)
	REX_STORE_U32(ctx.r10.u32 + -18840, ctx.r11.u32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r30,r11,30452
	ctx.r30.s64 = ctx.r11.s64 + 30452;
loc_826F9834:
	// lwz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x826f9854
	if (!ctx.cr6.eq) goto loc_826F9854;
	// lwz r11,320(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 320);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x826f9854
	if (!ctx.cr6.eq) goto loc_826F9854;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826fba78
	ctx.lr = 0x826F9854;
	sub_826FBA78(ctx, base);
loc_826F9854:
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// bne cr6,0x826f9868
	if (!ctx.cr6.eq) goto loc_826F9868;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826fbb08
	ctx.lr = 0x826F9868;
	sub_826FBB08(ctx, base);
loc_826F9868:
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r9,20(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x826F987C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r31,r31,336
	ctx.r31.s64 = ctx.r31.s64 + 336;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x826f9834
	if (!ctx.cr6.eq) goto loc_826F9834;
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// li r28,0
	ctx.r28.s64 = 0;
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// bne cr6,0x826f98c0
	if (!ctx.cr6.eq) goto loc_826F98C0;
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// addi r11,r11,-31616
	ctx.r11.s64 = ctx.r11.s64 + -31616;
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x826f98c0
	if (!ctx.cr6.eq) goto loc_826F98C0;
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r10,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r10.u32);
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
	// stw r10,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r10.u32);
loc_826F98C0:
	// bl 0x826ff6a0
	ctx.lr = 0x826F98C4;
	sub_826FF6A0(ctx, base);
	// lis r29,-31984
	ctx.r29.s64 = -2096103424;
	// lis r27,-31974
	ctx.r27.s64 = -2095448064;
	// lbz r8,7995(r29)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r29.u32 + 7995);
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// beq cr6,0x826f9948
	if (ctx.cr6.eq) goto loc_826F9948;
	// lwz r11,24504(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 24504);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// beq cr6,0x826f9948
	if (ctx.cr6.eq) goto loc_826F9948;
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// li r30,5
	ctx.r30.s64 = 5;
	// addi r11,r11,-7664
	ctx.r11.s64 = ctx.r11.s64 + -7664;
	// addi r31,r11,112
	ctx.r31.s64 = ctx.r11.s64 + 112;
loc_826F98F4:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r7,-4(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmplw cr6,r11,r7
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r7.u32, ctx.xer);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// blt cr6,0x826f9938
	if (ctx.cr6.lt) goto loc_826F9938;
	// stw r28,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r28.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x826F9914;
	sub_8276B6A8(ctx, base);
	// lfs f0,-16(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -16);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -20);
	ctx.f13.f64 = f64(temp.f32);
	// fmadds f12,f0,f1,f13
	ctx.f12.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f1.f64, ctx.f13.f64)));
	// stfs f12,4(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// bl 0x8276b6a8
	ctx.lr = 0x826F9928;
	sub_8276B6A8(ctx, base);
	// lfs f11,-8(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -8);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f10,-12(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + -12);
	ctx.f10.f64 = f64(temp.f32);
	// fmadds f9,f11,f1,f10
	ctx.f9.f64 = f64(f32(std::fma(ctx.f11.f64, ctx.f1.f64, ctx.f10.f64)));
	// stfs f9,8(r31)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
loc_826F9938:
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,144
	ctx.r31.s64 = ctx.r31.s64 + 144;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x826f98f4
	if (!ctx.cr6.eq) goto loc_826F98F4;
loc_826F9948:
	// bl 0x826fbeb8
	ctx.lr = 0x826F994C;
	sub_826FBEB8(ctx, base);
	// bl 0x826fdac8
	ctx.lr = 0x826F9950;
	sub_826FDAC8(ctx, base);
	// bl 0x82700968
	ctx.lr = 0x826F9954;
	sub_82700968(ctx, base);
	// lbz r10,7995(r29)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r29.u32 + 7995);
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// beq cr6,0x826f99f8
	if (ctx.cr6.eq) goto loc_826F99F8;
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// li r30,8
	ctx.r30.s64 = 8;
	// addi r11,r11,-528
	ctx.r11.s64 = ctx.r11.s64 + -528;
	// lis r29,-31997
	ctx.r29.s64 = -2096955392;
	// lfs f13,48(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 48);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,32(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 32);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,48(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 48, temp.u32);
	// lfs f13,52(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 52);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,36(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 36);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,52(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 52, temp.u32);
	// lfs f13,56(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 56);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,40(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 40);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,56(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 56, temp.u32);
	// lfs f0,44(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 44);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,60(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 60);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,60(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 60, temp.u32);
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// addi r11,r11,-464
	ctx.r11.s64 = ctx.r11.s64 + -464;
	// addi r31,r11,80
	ctx.r31.s64 = ctx.r11.s64 + 80;
loc_826F99BC:
	// lfs f0,14864(r29)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r29.u32 + 14864);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f2,20(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 20);
	ctx.f2.f64 = f64(temp.f32);
	// lfs f7,24(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f7.f64 = f64(temp.f32);
	// fmadds f6,f7,f0,f2
	ctx.f6.f64 = f64(f32(std::fma(ctx.f7.f64, ctx.f0.f64, ctx.f2.f64)));
	// lfs f8,0(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// fadds f1,f6,f8
	ctx.f1.f64 = f64(f32(ctx.f6.f64 + ctx.f8.f64));
	// stfs f1,0(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// bl 0x82a005d8
	ctx.lr = 0x826F99DC;
	sub_82A005D8(ctx, base);
	// frsp f5,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f5.f64 = f64(f32(ctx.f1.f64));
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// fabs f4,f5
	ctx.f4.u64 = ctx.f5.u64 & ~0x8000000000000000;
	// stfs f4,0(r31)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// addi r31,r31,128
	ctx.r31.s64 = ctx.r31.s64 + 128;
	// bne cr6,0x826f99bc
	if (!ctx.cr6.eq) goto loc_826F99BC;
loc_826F99F8:
	// lwz r11,24504(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 24504);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x826f9a0c
	if (!ctx.cr6.eq) goto loc_826F9A0C;
	// bl 0x82719bf8
	ctx.lr = 0x826F9A08;
	sub_82719BF8(ctx, base);
	// bl 0x8271a898
	ctx.lr = 0x826F9A0C;
	sub_8271A898(ctx, base);
loc_826F9A0C:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r10,r10,-14512
	ctx.r10.s64 = ctx.r10.s64 + -14512;
	// lfs f0,-16824(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -16824);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// fctiwz f3,f0
	ctx.f3.s64 = std::isnan(ctx.f0.f64) ? i64(INT_MIN) : (ctx.f0.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfiwx f3,0,r5
	REX_STORE_U32(ctx.r5.u32, ctx.f3.u32);
	// addi r11,r11,-15968
	ctx.r11.s64 = ctx.r11.s64 + -15968;
	// li r4,-99
	ctx.r4.s64 = -99;
	// li r3,0
	ctx.r3.s64 = 0;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r11,r11,23488
	ctx.r11.s64 = ctx.r11.s64 + 23488;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,-14524(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14524);
	ctx.f0.f64 = f64(temp.f32);
	// li r10,2
	ctx.r10.s64 = 2;
	// stfs f0,36(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 36, temp.u32);
	// stw r10,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r10.u32);
	// lwz r5,80(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// bl 0x824597d0
	ctx.lr = 0x826F9A74;
	sub_824597D0(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8270B508) {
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
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8270B538;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r9,r30,32
	ctx.r9.s64 = ctx.r30.s64 + 32;
	// stw r30,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
	// addi r8,r30,16
	ctx.r8.s64 = ctx.r30.s64 + 16;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// lfs f0,-10312(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10312);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32226
	ctx.r11.s64 = -2111963136;
	// lfs f13,17524(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 17524);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// fmuls f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f13.f64));
	// stfs f0,16(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 16, temp.u32);
	// lfs f31,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// stfs f31,12(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 12, temp.u32);
	// lvx128 v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v12,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32), 0xEF));
	// stvx v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f1,80(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82a005c8
	ctx.lr = 0x8270B584;
	sub_82A005C8(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// stfs f31,24(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 24, temp.u32);
	// stfs f31,44(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 44, temp.u32);
	// stfs f31,64(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 64, temp.u32);
	// stfs f31,84(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 84, temp.u32);
	// stfs f13,8(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f31,-32(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -32);
	// ld r30,-24(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82711018) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// li r12,-48
	ctx.r12.s64 = -48;
	// stvx128 v126,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,-32
	ctx.r12.s64 = -32;
	// stvx128 v127,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,30564(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 30564);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x82711054
	if (!ctx.cr6.eq) goto loc_82711054;
loc_8271104C:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x827111ec
	goto loc_827111EC;
loc_82711054:
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r10,r10,15168
	ctx.r10.s64 = ctx.r10.s64 + 15168;
	// mulli r9,r11,156
	ctx.r9.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(156));
	// addi r8,r10,32
	ctx.r8.s64 = ctx.r10.s64 + 32;
	// lbzx r7,r9,r8
	ctx.r7.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r8.u32);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x8271104c
	if (ctx.cr6.eq) goto loc_8271104C;
	// addi r6,r10,35
	ctx.r6.s64 = ctx.r10.s64 + 35;
	// lbzx r5,r9,r6
	ctx.r5.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r6.u32);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x8271104c
	if (!ctx.cr6.eq) goto loc_8271104C;
	// rlwinm r9,r11,5,0,26
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 5) & 0xFFFFFFE0;
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lis r8,-32232
	ctx.r8.s64 = -2112356352;
	// vspltisw v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x1)));
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// vspltisw v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_set1_epi32(int(0x0)));
	// add r5,r9,r10
	ctx.r5.u64 = ctx.r9.u64 + ctx.r10.u64;
	// addi r11,r11,6456
	ctx.r11.s64 = ctx.r11.s64 + 6456;
	// rlwinm r10,r5,5,0,26
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 5) & 0xFFFFFFE0;
	// vcfsx v11,v0,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v11.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v0.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// lfs f0,-11580(r8)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// addi r4,r11,4
	ctx.r4.s64 = ctx.r11.s64 + 4;
	// addi r3,r11,8
	ctx.r3.s64 = ctx.r11.s64 + 8;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r8,r11,16
	ctx.r8.s64 = ctx.r11.s64 + 16;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r7,r11,20
	ctx.r7.s64 = ctx.r11.s64 + 20;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r6,r11,24
	ctx.r6.s64 = ctx.r11.s64 + 24;
	// lfsx f1,r10,r11
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	ctx.f1.f64 = f64(temp.f32);
	// lfsx f11,r10,r4
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r4.u32);
	ctx.f11.f64 = f64(temp.f32);
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// lfsx f2,r10,r3
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r3.u32);
	ctx.f2.f64 = f64(temp.f32);
	// lfsx f13,r10,r8
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r8.u32);
	ctx.f13.f64 = f64(temp.f32);
	// lfsx f10,r10,r7
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r7.u32);
	ctx.f10.f64 = f64(temp.f32);
	// lfsx f12,r10,r6
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + ctx.r6.u32);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f13,96(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// stfs f12,104(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// stfs f1,112(r1)
	temp.f32 = f32(ctx.f1.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, temp.u32);
	// stfs f11,116(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, temp.u32);
	// stfs f2,120(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// stfs f10,100(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f13,80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f12,80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f2,80(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvx128 v126,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp128 v127,v126,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v127.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stfs f0,80(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// stfs f1,80(r1)
	temp.f32 = f32(ctx.f1.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// vmsum3fp128 v0,v127,v127
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v127.f32), 0xEF));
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
	// stvx v12,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32069
	ctx.r11.s64 = -2101673984;
	// lwz r10,26424(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 26424);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82711164;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f8,128(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	ctx.f8.f64 = f64(temp.f32);
	// addi r8,r1,112
	ctx.r8.s64 = ctx.r1.s64 + 112;
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// lfs f0,1116(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 1116);
	ctx.f0.f64 = f64(temp.f32);
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// fadds f9,f1,f0
	ctx.f9.f64 = f64(f32(ctx.f1.f64 + ctx.f0.f64));
	// lfs f0,-11016(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11016);
	ctx.f0.f64 = f64(temp.f32);
	// stvx128 v126,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// fdivs f7,f0,f8
	ctx.f7.f64 = f64(f32(ctx.f0.f64 / ctx.f8.f64));
	// stfs f9,116(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, temp.u32);
	// lis r10,-32067
	ctx.r10.s64 = -2101542912;
	// stfs f7,80(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// cmpwi cr6,r11,10
	ctx.cr6.Compare<i32>(ctx.r11.s32, 10, ctx.xer);
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lfs f0,18928(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 18928);
	ctx.f0.f64 = f64(temp.f32);
	// vmulfp128 v13,v127,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,100(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// beq cr6,0x827111d0
	if (ctx.cr6.eq) goto loc_827111D0;
	// cmpwi cr6,r11,11
	ctx.cr6.Compare<i32>(ctx.r11.s32, 11, ctx.xer);
	// beq cr6,0x827111d0
	if (ctx.cr6.eq) goto loc_827111D0;
	// cmpwi cr6,r11,12
	ctx.cr6.Compare<i32>(ctx.r11.s32, 12, ctx.xer);
	// bne cr6,0x827111e8
	if (!ctx.cr6.eq) goto loc_827111E8;
loc_827111D0:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// li r5,15
	ctx.r5.s64 = 15;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// lfs f1,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x8270fa28
	ctx.lr = 0x827111E8;
	sub_8270FA28(ctx, base);
loc_827111E8:
	// li r3,1
	ctx.r3.s64 = 1;
loc_827111EC:
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// li r0,-48
	ctx.r0.s64 = -48;
	// lvx128 v126,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r0,-32
	ctx.r0.s64 = -32;
	// lvx128 v127,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// ld r31,-16(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82728B78) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82728B80;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r11,r11,-24584
	ctx.r11.s64 = ctx.r11.s64 + -24584;
	// lis r10,-32234
	ctx.r10.s64 = -2112487424;
	// li r27,0
	ctx.r27.s64 = 0;
	// addi r10,r10,-10416
	ctx.r10.s64 = ctx.r10.s64 + -10416;
	// li r28,0
	ctx.r28.s64 = 0;
	// lbzx r11,r11,r30
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r30.u32);
	// rotlwi r11,r11,2
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82728c44
	if (ctx.cr6.eq) goto loc_82728C44;
	// lis r9,-31974
	ctx.r9.s64 = -2095448064;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// addi r10,r10,15168
	ctx.r10.s64 = ctx.r10.s64 + 15168;
	// lbz r9,-4934(r9)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r9.u32 + -4934);
	// addi r7,r10,33
	ctx.r7.s64 = ctx.r10.s64 + 33;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// mulli r8,r9,156
	ctx.r8.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(156));
	// lbzx r31,r8,r7
	ctx.r31.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r7.u32);
	// addi r10,r10,-5520
	ctx.r10.s64 = ctx.r10.s64 + -5520;
	// lbzx r6,r31,r10
	ctx.r6.u64 = REX_LOAD_U8(ctx.r31.u32 + ctx.r10.u32);
	// extsb r29,r6
	ctx.r29.s64 = ctx.r6.s8;
	// lbzx r5,r29,r11
	ctx.r5.u64 = REX_LOAD_U8(ctx.r29.u32 + ctx.r11.u32);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x82728c44
	if (ctx.cr6.eq) goto loc_82728C44;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82728cf8
	ctx.lr = 0x82728BF4;
	sub_82728CF8(ctx, base);
	// rlwinm r11,r31,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 3) & 0xFFFFFFF8;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// add r11,r31,r11
	ctx.r11.u64 = ctx.r31.u64 + ctx.r11.u64;
	// addi r10,r10,-5592
	ctx.r10.s64 = ctx.r10.s64 + -5592;
	// add r4,r11,r29
	ctx.r4.u64 = ctx.r11.u64 + ctx.r29.u64;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// rlwinm r3,r4,1,0,30
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 1) & 0xFFFFFFFE;
	// lhzx r10,r3,r10
	ctx.r10.u64 = REX_LOAD_U16(ctx.r3.u32 + ctx.r10.u32);
	// extsh r31,r10
	ctx.r31.s64 = ctx.r10.s16;
	// cmpw cr6,r11,r31
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r31.s32, ctx.xer);
	// bgt cr6,0x82728c44
	if (ctx.cr6.gt) goto loc_82728C44;
loc_82728C20:
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// add r27,r11,r27
	ctx.r27.u64 = ctx.r11.u64 + ctx.r27.u64;
	// bl 0x82728cf8
	ctx.lr = 0x82728C34;
	sub_82728CF8(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// add r9,r11,r27
	ctx.r9.u64 = ctx.r11.u64 + ctx.r27.u64;
	// cmpw cr6,r9,r31
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r31.s32, ctx.xer);
	// ble cr6,0x82728c20
	if (!ctx.cr6.gt) goto loc_82728C20;
loc_82728C44:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8272F7A0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8272F7A8;
	__savegprlr_29(ctx, base);
	// stfd f30,-48(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -48, ctx.f30.u64);
	// stfd f31,-40(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -40, ctx.f31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// addi r31,r11,-5020
	ctx.r31.s64 = ctx.r11.s64 + -5020;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,8(r31)
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-14768(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14768);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// fadds f31,f0,f13
	ctx.f31.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f31,8(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// lfs f30,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f30.f64 = f64(temp.f32);
	// fcmpu cr6,f31,f30
	ctx.cr6.Compare(ctx.f31.f64, ctx.f30.f64);
	// ble cr6,0x8272f7e8
	if (!ctx.cr6.gt) goto loc_8272F7E8;
	// fmr f31,f30
	ctx.f31.f64 = ctx.f30.f64;
	// stfs f31,8(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
loc_8272F7E8:
	// bl 0x82388268
	ctx.lr = 0x8272F7EC;
	sub_82388268(ctx, base);
	// lis r10,-31990
	ctx.r10.s64 = -2096496640;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r30,r10,-23896
	ctx.r30.s64 = ctx.r10.s64 + -23896;
	// lis r10,-32056
	ctx.r10.s64 = -2100822016;
	// cmpwi cr6,r11,-1
	ctx.cr6.Compare<i32>(ctx.r11.s32, -1, ctx.xer);
	// addi r29,r10,-29032
	ctx.r29.s64 = ctx.r10.s64 + -29032;
	// beq cr6,0x8272f81c
	if (ctx.cr6.eq) goto loc_8272F81C;
	// lwz r10,16(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// lwz r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stfs f31,20(r30)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r30.u32 + 20, temp.u32);
	// stw r11,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r11.u32);
	// bl 0x823bb470
	ctx.lr = 0x8272F81C;
	sub_823BB470(ctx, base);
loc_8272F81C:
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmpwi cr6,r10,-1
	ctx.cr6.Compare<i32>(ctx.r10.s32, -1, ctx.xer);
	// beq cr6,0x8272f840
	if (ctx.cr6.eq) goto loc_8272F840;
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// fsubs f0,f30,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f30.f64 - ctx.f31.f64));
	// lwz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stfs f0,20(r30)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r30.u32 + 20, temp.u32);
	// stw r10,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r10.u32);
	// bl 0x823bb470
	ctx.lr = 0x8272F840;
	sub_823BB470(ctx, base);
loc_8272F840:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lfd f30,-48(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -48);
	// lfd f31,-40(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -40);
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82733838) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x82733840;
	__savegprlr_25(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r26,r4
	ctx.r26.u64 = ctx.r4.u64;
	// mr r25,r3
	ctx.r25.u64 = ctx.r3.u64;
	// clrlwi r29,r26,16
	ctx.r29.u64 = ctx.r26.u32 & 0xFFFF;
	// mr r27,r5
	ctx.r27.u64 = ctx.r5.u64;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// beq cr6,0x82733974
	if (ctx.cr6.eq) goto loc_82733974;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// addi r30,r11,30576
	ctx.r30.s64 = ctx.r11.s64 + 30576;
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
	// lhz r11,6(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 6);
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// beq cr6,0x82733898
	if (ctx.cr6.eq) goto loc_82733898;
	// clrlwi r11,r11,16
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFF;
	// addi r10,r30,6
	ctx.r10.s64 = ctx.r30.s64 + 6;
loc_8273387C:
	// cmplw cr6,r11,r29
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r29.u32, ctx.xer);
	// bgt cr6,0x82733898
	if (ctx.cr6.gt) goto loc_82733898;
	// mr r31,r10
	ctx.r31.u64 = ctx.r10.u64;
	// addi r10,r31,6
	ctx.r10.s64 = ctx.r31.s64 + 6;
	// lhz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + 0);
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// bne cr6,0x8273387c
	if (!ctx.cr6.eq) goto loc_8273387C;
loc_82733898:
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// lhz r28,4(r31)
	ctx.r28.u64 = REX_LOAD_U16(ctx.r31.u32 + 4);
	// bl 0x82732a90
	ctx.lr = 0x827338A4;
	sub_82732A90(ctx, base);
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// lhz r4,2(r31)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r31.u32 + 2);
	// li r6,5
	ctx.r6.s64 = 5;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82733368
	ctx.lr = 0x827338BC;
	sub_82733368(ctx, base);
	// cmpwi cr6,r27,0
	ctx.cr6.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// beq cr6,0x82733974
	if (ctx.cr6.eq) goto loc_82733974;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// mr r7,r26
	ctx.r7.u64 = ctx.r26.u64;
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f0
	ctx.cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// ble cr6,0x82733948
	if (!ctx.cr6.gt) goto loc_82733948;
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f0,24100(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24100);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f0,f1,f0
	ctx.f0.f64 = f64(f32(ctx.f1.f64 * ctx.f0.f64));
	// fctidz f13,f0
	ctx.f13.s64 = std::isnan(ctx.f0.f64) ? i64(0x8000000000000000ULL) : (ctx.f0.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f0.f64));
	// stfd f13,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.f13.u64);
	// lhz r11,86(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 86);
	// cmplw cr6,r29,r11
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
	// subf r11,r11,r29
	ctx.r11.u64 = ctx.r29.u64 - ctx.r11.u64;
	// bgt cr6,0x82733900
	if (ctx.cr6.gt) goto loc_82733900;
	// li r11,1
	ctx.r11.s64 = 1;
loc_82733900:
	// clrlwi r7,r11,16
	ctx.r7.u64 = ctx.r11.u32 & 0xFFFF;
	// mr r8,r7
	ctx.r8.u64 = ctx.r7.u64;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x82733948
	if (ctx.cr6.eq) goto loc_82733948;
	// lhz r11,6(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 6);
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// beq cr6,0x82733944
	if (ctx.cr6.eq) goto loc_82733944;
	// clrlwi r11,r11,16
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFF;
	// addi r10,r30,6
	ctx.r10.s64 = ctx.r30.s64 + 6;
loc_82733928:
	// cmplw cr6,r11,r8
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
	// bgt cr6,0x82733944
	if (ctx.cr6.gt) goto loc_82733944;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// addi r10,r9,6
	ctx.r10.s64 = ctx.r9.s64 + 6;
	// lhz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + 0);
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// bne cr6,0x82733928
	if (!ctx.cr6.eq) goto loc_82733928;
loc_82733944:
	// lhz r28,4(r9)
	ctx.r28.u64 = REX_LOAD_U16(ctx.r9.u32 + 4);
loc_82733948:
	// clrlwi r5,r7,16
	ctx.r5.u64 = ctx.r7.u32 & 0xFFFF;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x82733974
	if (ctx.cr6.eq) goto loc_82733974;
	// xori r3,r25,1
	ctx.r3.u64 = ctx.r25.u64 ^ 1;
	// bl 0x82732a90
	ctx.lr = 0x8273395C;
	sub_82732A90(ctx, base);
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,5
	ctx.r6.s64 = 5;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x82733368
	ctx.lr = 0x82733974;
	sub_82733368(ctx, base);
loc_82733974:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8273E5B8) {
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
	// bl 0x82749a48
	ctx.lr = 0x8273E5C8;
	sub_82749A48(ctx, base);
	// bl 0x8273eae8
	ctx.lr = 0x8273E5CC;
	sub_8273EAE8(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8273F560) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x8273F568;
	__savegprlr_25(ctx, base);
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a03a6c
	ctx.lr = 0x8273F570;
	__savefpr_25(ctx, base);
	// stwu r1,-352(r1)
	ea = -352 + ctx.r1.u32;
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
	ctx.lr = 0x8273F5C4;
	sub_826A23C8(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r29,3
	ctx.r29.s64 = 3;
	// li r25,2
	ctx.r25.s64 = 2;
	// li r7,45
	ctx.r7.s64 = 45;
	// lfs f0,-9036(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9036);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r6,50
	ctx.r6.s64 = 50;
	// li r5,8
	ctx.r5.s64 = 8;
	// stw r29,116(r4)
	REX_STORE_U32(ctx.r4.u32 + 116, ctx.r29.u32);
	// li r10,80
	ctx.r10.s64 = 80;
	// stfs f0,44(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 44, temp.u32);
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// lfs f13,-10904(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10904);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stfs f13,84(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 84, temp.u32);
	// stw r25,36(r4)
	REX_STORE_U32(ctx.r4.u32 + 36, ctx.r25.u32);
	// addi r28,r11,-28180
	ctx.r28.s64 = ctx.r11.s64 + -28180;
	// stw r31,76(r4)
	REX_STORE_U32(ctx.r4.u32 + 76, ctx.r31.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r7,40(r4)
	REX_STORE_U32(ctx.r4.u32 + 40, ctx.r7.u32);
	// stw r6,80(r4)
	REX_STORE_U32(ctx.r4.u32 + 80, ctx.r6.u32);
	// lfs f31,16600(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 16600);
	ctx.f31.f64 = f64(temp.f32);
	// lfs f12,-12988(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12988);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// stfs f31,48(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 48, temp.u32);
	// stfs f12,88(r4)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r4.u32 + 88, temp.u32);
	// stw r5,68(r4)
	REX_STORE_U32(ctx.r4.u32 + 68, ctx.r5.u32);
	// stw r31,108(r4)
	REX_STORE_U32(ctx.r4.u32 + 108, ctx.r31.u32);
	// lfs f25,22280(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 22280);
	ctx.f25.f64 = f64(temp.f32);
	// stw r10,72(r4)
	REX_STORE_U32(ctx.r4.u32 + 72, ctx.r10.u32);
	// lfs f26,-1004(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -1004);
	ctx.f26.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stw r31,112(r4)
	REX_STORE_U32(ctx.r4.u32 + 112, ctx.r31.u32);
	// stfs f30,64(r4)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r4.u32 + 64, temp.u32);
	// stfs f31,104(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 104, temp.u32);
	// stfs f26,56(r4)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r4.u32 + 56, temp.u32);
	// lfs f29,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f29.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f29,96(r4)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r4.u32 + 96, temp.u32);
	// stfs f25,60(r4)
	temp.f32 = f32(ctx.f25.f64);
	REX_STORE_U32(ctx.r4.u32 + 60, temp.u32);
	// stfs f31,100(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 100, temp.u32);
	// lfs f11,-14792(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14792);
	ctx.f11.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f11,52(r4)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r4.u32 + 52, temp.u32);
	// lfs f10,-14804(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14804);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f10,92(r4)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r4.u32 + 92, temp.u32);
	// stfs f31,12(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 12, temp.u32);
	// stfs f31,20(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 20, temp.u32);
	// lfs f9,-14776(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14776);
	ctx.f9.f64 = f64(temp.f32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// stfs f9,16(r4)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r4.u32 + 16, temp.u32);
	// addi r26,r11,19748
	ctx.r26.s64 = ctx.r11.s64 + 19748;
	// lfs f12,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f0,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f11,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,0(r4)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r4.u32 + 0, temp.u32);
	// lfs f13,-26112(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + -26112);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f13,f12,f13
	ctx.f13.f64 = f64(f32(ctx.f12.f64 + ctx.f13.f64));
	// stfs f13,4(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 4, temp.u32);
	// stfs f0,8(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 8, temp.u32);
	// bl 0x826a2468
	ctx.lr = 0x8273F6C0;
	sub_826A2468(ctx, base);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x826a23c8
	ctx.lr = 0x8273F6CC;
	sub_826A23C8(ctx, base);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r11,r11,-32500
	ctx.r11.s64 = ctx.r11.s64 + -32500;
	// li r27,1
	ctx.r27.s64 = 1;
	// lfs f13,-8732(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -8732);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r9,5
	ctx.r9.s64 = 5;
	// li r8,18
	ctx.r8.s64 = 18;
	// stw r25,116(r4)
	REX_STORE_U32(ctx.r4.u32 + 116, ctx.r25.u32);
	// stw r29,24(r4)
	REX_STORE_U32(ctx.r4.u32 + 24, ctx.r29.u32);
	// lfs f0,-104(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -104);
	ctx.f0.f64 = f64(temp.f32);
	// stw r27,28(r4)
	REX_STORE_U32(ctx.r4.u32 + 28, ctx.r27.u32);
	// li r7,26
	ctx.r7.s64 = 26;
	// lfs f12,-8684(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -8684);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,84(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 84, temp.u32);
	// fmuls f10,f30,f0
	ctx.f10.f64 = f64(f32(ctx.f30.f64 * ctx.f0.f64));
	// stfs f0,44(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 44, temp.u32);
	// stw r9,36(r4)
	REX_STORE_U32(ctx.r4.u32 + 36, ctx.r9.u32);
	// stw r31,76(r4)
	REX_STORE_U32(ctx.r4.u32 + 76, ctx.r31.u32);
	// lfs f13,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// stw r8,40(r4)
	REX_STORE_U32(ctx.r4.u32 + 40, ctx.r8.u32);
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// lfs f28,-14760(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14760);
	ctx.f28.f64 = f64(temp.f32);
	// lis r10,-32009
	ctx.r10.s64 = -2097741824;
	// stw r31,80(r4)
	REX_STORE_U32(ctx.r4.u32 + 80, ctx.r31.u32);
	// stfs f12,48(r4)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r4.u32 + 48, temp.u32);
	// stfs f31,88(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 88, temp.u32);
	// stw r27,68(r4)
	REX_STORE_U32(ctx.r4.u32 + 68, ctx.r27.u32);
	// stw r31,108(r4)
	REX_STORE_U32(ctx.r4.u32 + 108, ctx.r31.u32);
	// stw r7,72(r4)
	REX_STORE_U32(ctx.r4.u32 + 72, ctx.r7.u32);
	// lfs f27,-25028(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -25028);
	ctx.f27.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stw r31,112(r4)
	REX_STORE_U32(ctx.r4.u32 + 112, ctx.r31.u32);
	// stfs f10,64(r4)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r4.u32 + 64, temp.u32);
	// stfs f31,104(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 104, temp.u32);
	// stfs f26,56(r4)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r4.u32 + 56, temp.u32);
	// stfs f29,96(r4)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r4.u32 + 96, temp.u32);
	// stfs f25,60(r4)
	temp.f32 = f32(ctx.f25.f64);
	REX_STORE_U32(ctx.r4.u32 + 60, temp.u32);
	// stfs f31,100(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 100, temp.u32);
	// stfs f28,52(r4)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r4.u32 + 52, temp.u32);
	// stfs f27,92(r4)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r4.u32 + 92, temp.u32);
	// lfs f11,-9016(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -9016);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f31,12(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 12, temp.u32);
	// stfs f11,16(r4)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r4.u32 + 16, temp.u32);
	// stfs f31,20(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 20, temp.u32);
	// lfs f9,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f9.f64 = f64(temp.f32);
	// lfs f0,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f13,f9,f13
	ctx.f13.f64 = f64(f32(ctx.f9.f64 + ctx.f13.f64));
	// lfs f8,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f8,0(r4)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r4.u32 + 0, temp.u32);
	// stfs f13,4(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 4, temp.u32);
	// stfs f0,8(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 8, temp.u32);
	// bl 0x826a2468
	ctx.lr = 0x8273F7A8;
	sub_826A2468(ctx, base);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x826a23c8
	ctx.lr = 0x8273F7B4;
	sub_826A23C8(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r6,40
	ctx.r6.s64 = 40;
	// li r5,90
	ctx.r5.s64 = 90;
	// lfs f0,-10924(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10924);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r29,116(r4)
	REX_STORE_U32(ctx.r4.u32 + 116, ctx.r29.u32);
	// stw r27,28(r4)
	REX_STORE_U32(ctx.r4.u32 + 28, ctx.r27.u32);
	// stfs f0,44(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 44, temp.u32);
	// lfs f0,-26116(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + -26116);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-14180(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14180);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// stfs f13,84(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 84, temp.u32);
	// stw r29,36(r4)
	REX_STORE_U32(ctx.r4.u32 + 36, ctx.r29.u32);
	// stw r31,76(r4)
	REX_STORE_U32(ctx.r4.u32 + 76, ctx.r31.u32);
	// stw r6,40(r4)
	REX_STORE_U32(ctx.r4.u32 + 40, ctx.r6.u32);
	// stw r31,80(r4)
	REX_STORE_U32(ctx.r4.u32 + 80, ctx.r31.u32);
	// lfs f26,31236(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 31236);
	ctx.f26.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,48(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 48, temp.u32);
	// stfs f26,88(r4)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r4.u32 + 88, temp.u32);
	// stw r27,68(r4)
	REX_STORE_U32(ctx.r4.u32 + 68, ctx.r27.u32);
	// stw r31,108(r4)
	REX_STORE_U32(ctx.r4.u32 + 108, ctx.r31.u32);
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// stw r5,72(r4)
	REX_STORE_U32(ctx.r4.u32 + 72, ctx.r5.u32);
	// stw r31,112(r4)
	REX_STORE_U32(ctx.r4.u32 + 112, ctx.r31.u32);
	// stfs f30,64(r4)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r4.u32 + 64, temp.u32);
	// lfs f0,-8720(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8720);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f31,104(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 104, temp.u32);
	// stfs f0,56(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 56, temp.u32);
	// stfs f29,96(r4)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r4.u32 + 96, temp.u32);
	// stfs f31,100(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 100, temp.u32);
	// lfs f13,-8692(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8692);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,60(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 60, temp.u32);
	// stfs f28,52(r4)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r4.u32 + 52, temp.u32);
	// stfs f27,92(r4)
	temp.f32 = f32(ctx.f27.f64);
	REX_STORE_U32(ctx.r4.u32 + 92, temp.u32);
	// lfs f0,0(r26)
	temp.u32 = REX_LOAD_U32(ctx.r26.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f31,12(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 12, temp.u32);
	// stfs f0,16(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 16, temp.u32);
	// stfs f31,20(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 20, temp.u32);
	// lfs f7,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f7.f64 = f64(temp.f32);
	// lfs f13,-13756(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -13756);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f13,f7,f13
	ctx.f13.f64 = f64(f32(ctx.f7.f64 + ctx.f13.f64));
	// lfs f6,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f6,0(r4)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r4.u32 + 0, temp.u32);
	// stfs f13,4(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 4, temp.u32);
	// stfs f0,8(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 8, temp.u32);
	// bl 0x826a2468
	ctx.lr = 0x8273F880;
	sub_826A2468(ctx, base);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x826a23c8
	ctx.lr = 0x8273F88C;
	sub_826A23C8(ctx, base);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// li r3,60
	ctx.r3.s64 = 60;
	// li r10,130
	ctx.r10.s64 = 130;
	// lfs f0,29348(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29348);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r29,116(r4)
	REX_STORE_U32(ctx.r4.u32 + 116, ctx.r29.u32);
	// stw r27,28(r4)
	REX_STORE_U32(ctx.r4.u32 + 28, ctx.r27.u32);
	// stfs f0,44(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 44, temp.u32);
	// lfs f0,-16428(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + -16428);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f5,f30,f0
	ctx.f5.f64 = f64(f32(ctx.f30.f64 * ctx.f0.f64));
	// lfs f13,-9632(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9632);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// stfs f13,84(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 84, temp.u32);
	// stw r29,36(r4)
	REX_STORE_U32(ctx.r4.u32 + 36, ctx.r29.u32);
	// stw r31,76(r4)
	REX_STORE_U32(ctx.r4.u32 + 76, ctx.r31.u32);
	// lfs f13,0(r28)
	temp.u32 = REX_LOAD_U32(ctx.r28.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// stw r3,40(r4)
	REX_STORE_U32(ctx.r4.u32 + 40, ctx.r3.u32);
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// stw r31,80(r4)
	REX_STORE_U32(ctx.r4.u32 + 80, ctx.r31.u32);
	// stfs f26,88(r4)
	temp.f32 = f32(ctx.f26.f64);
	REX_STORE_U32(ctx.r4.u32 + 88, temp.u32);
	// lfs f12,-20304(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -20304);
	ctx.f12.f64 = f64(temp.f32);
	// li r11,20
	ctx.r11.s64 = 20;
	// stfs f12,48(r4)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r4.u32 + 48, temp.u32);
	// stw r31,108(r4)
	REX_STORE_U32(ctx.r4.u32 + 108, ctx.r31.u32);
	// stw r11,68(r4)
	REX_STORE_U32(ctx.r4.u32 + 68, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stw r10,72(r4)
	REX_STORE_U32(ctx.r4.u32 + 72, ctx.r10.u32);
	// stw r31,112(r4)
	REX_STORE_U32(ctx.r4.u32 + 112, ctx.r31.u32);
	// stfs f5,64(r4)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r4.u32 + 64, temp.u32);
	// stfs f31,104(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 104, temp.u32);
	// stfs f29,96(r4)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r4.u32 + 96, temp.u32);
	// lfs f0,-8696(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8696);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32227
	ctx.r11.s64 = -2112028672;
	// stfs f0,56(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 56, temp.u32);
	// stfs f13,60(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 60, temp.u32);
	// stfs f31,100(r4)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r4.u32 + 100, temp.u32);
	// stfs f28,52(r4)
	temp.f32 = f32(ctx.f28.f64);
	REX_STORE_U32(ctx.r4.u32 + 52, temp.u32);
	// lfs f0,20308(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20308);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f27,92(r4)
	temp.f32 = f32(ctx.f27.f64);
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
	// lfs f4,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f4.f64 = f64(temp.f32);
	// lfs f0,8(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 8);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f3,0(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 0);
	ctx.f3.f64 = f64(temp.f32);
	// stfs f3,0(r4)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r4.u32 + 0, temp.u32);
	// stfs f0,8(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 8, temp.u32);
	// lfs f13,-8712(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -8712);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f13,f4,f13
	ctx.f13.f64 = f64(f32(ctx.f4.f64 + ctx.f13.f64));
	// stfs f13,4(r4)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r4.u32 + 4, temp.u32);
	// bl 0x826a2468
	ctx.lr = 0x8273F960;
	sub_826A2468(ctx, base);
	// addi r1,r1,352
	ctx.r1.s64 = ctx.r1.s64 + 352;
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a03ab8
	ctx.lr = 0x8273F96C;
	__restfpr_25(ctx, base);
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82756920) {
	REX_FUNC_PROLOGUE();
	// lbz r11,11448(r3)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + 11448);
	// clrlwi r3,r11,27
	ctx.r3.u64 = ctx.r11.u32 & 0x1F;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82756A40) {
	REX_FUNC_PROLOGUE();
	// lwz r10,11644(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 11644);
	// addi r11,r3,16
	ctx.r11.s64 = ctx.r3.s64 + 16;
	// li r12,1
	ctx.r12.s64 = 1;
	// rlwimi r10,r4,0,29,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0x7) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFFF8);
	// rldicr r12,r12,35,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 35) & 0xFFFFFFFFFFFFFFFF;
	// stw r10,11644(r3)
	REX_STORE_U32(ctx.r3.u32 + 11644, ctx.r10.u32);
	// ld r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r11.u32 + 24);
	// or r10,r10,r12
	ctx.r10.u64 = ctx.r10.u64 | ctx.r12.u64;
	// std r10,24(r11)
	REX_STORE_U64(ctx.r11.u32 + 24, ctx.r10.u64);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82756E00) {
	REX_FUNC_PROLOGUE();
	// lwz r10,11636(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 11636);
	// addi r11,r3,16
	ctx.r11.s64 = ctx.r3.s64 + 16;
	// li r12,1
	ctx.r12.s64 = 1;
	// rlwimi r10,r4,20,9,11
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 20) & 0x700000) | (ctx.r10.u64 & 0xFFFFFFFFFF8FFFFF);
	// rldicr r12,r12,37,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 37) & 0xFFFFFFFFFFFFFFFF;
	// stw r10,11636(r3)
	REX_STORE_U32(ctx.r3.u32 + 11636, ctx.r10.u32);
	// ld r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r11.u32 + 24);
	// or r10,r10,r12
	ctx.r10.u64 = ctx.r10.u64 | ctx.r12.u64;
	// std r10,24(r11)
	REX_STORE_U64(ctx.r11.u32 + 24, ctx.r10.u64);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82757218) {
	REX_FUNC_PROLOGUE();
	// lwz r11,12536(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 12536);
	// stw r4,11956(r3)
	REX_STORE_U32(ctx.r3.u32 + 11956, ctx.r4.u32);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x8275722c
	if (!ctx.cr6.eq) goto loc_8275722C;
	// li r4,0
	ctx.r4.s64 = 0;
loc_8275722C:
	// lwz r10,11548(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 11548);
	// addi r11,r3,16
	ctx.r11.s64 = ctx.r3.s64 + 16;
	// li r12,1
	ctx.r12.s64 = 1;
	// rlwimi r10,r4,0,28,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 0) & 0xF) | (ctx.r10.u64 & 0xFFFFFFFFFFFFFFF0);
	// rldicr r12,r12,59,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 59) & 0xFFFFFFFFFFFFFFFF;
	// stw r10,11548(r3)
	REX_STORE_U32(ctx.r3.u32 + 11548, ctx.r10.u32);
	// ld r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r11.u32 + 24);
	// or r10,r10,r12
	ctx.r10.u64 = ctx.r10.u64 | ctx.r12.u64;
	// std r10,24(r11)
	REX_STORE_U64(ctx.r11.u32 + 24, ctx.r10.u64);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82757D08) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// stw r4,28(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 28, ctx.r4.u32);
	// addi r11,r3,16
	ctx.r11.s64 = ctx.r3.s64 + 16;
	// li r12,1
	ctx.r12.s64 = 1;
	// rldicr r12,r12,60,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 60) & 0xFFFFFFFFFFFFFFFF;
	// lfs f0,28(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 28);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,11780(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 11780, temp.u32);
	// ld r10,32(r11)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r11.u32 + 32);
	// or r10,r10,r12
	ctx.r10.u64 = ctx.r10.u64 | ctx.r12.u64;
	// std r10,32(r11)
	REX_STORE_U64(ctx.r11.u32 + 32, ctx.r10.u64);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_827592D0) {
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
	// mr r7,r4
	ctx.r7.u64 = ctx.r4.u64;
	// lis r8,16384
	ctx.r8.s64 = 1073741824;
	// rlwinm r10,r7,12,20,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 12) & 0xFFF;
	// clrlwi r9,r7,3
	ctx.r9.u64 = ctx.r7.u32 & 0x1FFFFFFF;
	// addi r10,r10,512
	ctx.r10.s64 = ctx.r10.s64 + 512;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// rlwinm r10,r10,0,19,19
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x1000;
	// lis r4,-16384
	ctx.r4.s64 = -1073741824;
	// add r9,r10,r9
	ctx.r9.u64 = ctx.r10.u64 + ctx.r9.u64;
	// addi r10,r7,12
	ctx.r10.s64 = ctx.r7.s64 + 12;
	// subf r3,r8,r9
	ctx.r3.u64 = ctx.r9.u64 - ctx.r8.u64;
	// oris r9,r5,33024
	ctx.r9.u64 = ctx.r5.u64 | 2164260864;
	// lwz r5,8(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mr r31,r8
	ctx.r31.u64 = ctx.r8.u64;
	// stw r6,8(r7)
	REX_STORE_U32(ctx.r7.u32 + 8, ctx.r6.u32);
	// clrlwi r8,r5,3
	ctx.r8.u64 = ctx.r5.u32 & 0x1FFFFFFF;
	// stw r4,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r4.u32);
	// addi r4,r3,16
	ctx.r4.s64 = ctx.r3.s64 + 16;
	// stw r9,4(r7)
	REX_STORE_U32(ctx.r7.u32 + 4, ctx.r9.u32);
	// rlwinm r9,r5,12,20,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 12) & 0xFFF;
	// addi r9,r9,512
	ctx.r9.s64 = ctx.r9.s64 + 512;
	// stw r4,0(r7)
	REX_STORE_U32(ctx.r7.u32 + 0, ctx.r4.u32);
	// rlwinm r9,r9,0,19,19
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x1000;
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// stw r7,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r7.u32);
	// add r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 + ctx.r8.u64;
	// subf r6,r31,r9
	ctx.r6.u64 = ctx.r9.u64 - ctx.r31.u64;
	// eieio 
	std::atomic_thread_fence(std::memory_order_seq_cst);
	// bl 0x8275c6a0
	ctx.lr = 0x82759354;
	sub_8275C6A0(ctx, base);
	// stw r3,0(r5)
	REX_MM_STORE_U32(ctx.r5.u32 + 0, ctx.r3.u32);
	// eieio 
	std::atomic_thread_fence(std::memory_order_seq_cst);
	// addi r4,r6,16
	ctx.r4.s64 = ctx.r6.s64 + 16;
	// mr r3,r6
	ctx.r3.u64 = ctx.r6.u64;
	// bl 0x8275c6a0
	ctx.lr = 0x82759368;
	sub_8275C6A0(ctx, base);
	// addi r3,r7,16
	ctx.r3.s64 = ctx.r7.s64 + 16;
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

DEFINE_REX_FUNC(sub_82761730) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r4,24(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 24, ctx.r4.u64);
	// std r5,32(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 32, ctx.r5.u64);
	// std r6,40(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 40, ctx.r6.u64);
	// std r7,48(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 48, ctx.r7.u64);
	// std r8,56(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 56, ctx.r8.u64);
	// std r9,64(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 64, ctx.r9.u64);
	// std r10,72(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 72, ctx.r10.u64);
	// stwu r1,-368(r1)
	ea = -368 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// addi r10,r1,392
	ctx.r10.s64 = ctx.r1.s64 + 392;
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// li r4,260
	ctx.r4.s64 = 260;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lwz r6,80(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// bl 0x82b5e5ec
	ctx.lr = 0x82761778;
	__imp___vsnprintf(ctx, base);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x82b5e69c
	ctx.lr = 0x82761780;
	__imp__DbgPrint(ctx, base);
	// addi r1,r1,368
	ctx.r1.s64 = ctx.r1.s64 + 368;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82764748) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82764750;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r31,r3,772
	ctx.r31.s64 = ctx.r3.s64 + 772;
	// addi r11,r11,-20784
	ctx.r11.s64 = ctx.r11.s64 + -20784;
	// li r30,63
	ctx.r30.s64 = 63;
	// lis r29,-32256
	ctx.r29.s64 = -2113929216;
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
loc_8276476C:
	// addi r31,r31,-12
	ctx.r31.s64 = ctx.r31.s64 + -12;
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq 0x827647a0
	if (ctx.cr0.eq) goto loc_827647A0;
	// lwz r11,1336(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 1336);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x827647a0
	if (ctx.cr0.eq) goto loc_827647A0;
	// lwz r11,16(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x827647a0
	if (ctx.cr0.eq) goto loc_827647A0;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827647A0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_827647A0:
	// addic. r30,r30,-1
	ctx.xer.ca = ctx.r30.u32 > 0;
	ctx.r30.s64 = ctx.r30.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// bge 0x8276476c
	if (!ctx.cr0.lt) goto loc_8276476C;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82768238) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82768240;
	__savegprlr_28(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r10,1
	ctx.r10.s64 = 1;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// mr r7,r6
	ctx.r7.u64 = ctx.r6.u64;
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// stw r10,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r10.u32);
	// cmplwi cr6,r29,6
	ctx.cr6.Compare<u32>(ctx.r29.u32, 6, ctx.xer);
	// stw r11,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r11.u32);
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// stw r11,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r11.u32);
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// stw r11,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r11.u32);
	// stw r11,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r11.u32);
	// bgt cr6,0x827682e4
	if (ctx.cr6.gt) goto loc_827682E4;
	// lis r12,-32137
	ctx.r12.s64 = -2106130432;
	// addi r12,r12,-32100
	ctx.r12.s64 = ctx.r12.s64 + -32100;
	// rlwinm r0,r29,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r29.u32) {
	case 0:
		goto loc_827682B8;
	case 1:
		goto loc_827682C0;
	case 2:
		goto loc_827682E4;
	case 3:
		goto loc_827682C8;
	case 4:
		goto loc_827682D0;
	case 5:
		goto loc_827682D8;
	case 6:
		goto loc_827682E0;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_827682B8:
	// stw r10,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r10.u32);
	// b 0x827682e4
	goto loc_827682E4;
loc_827682C0:
	// stw r10,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r10.u32);
	// b 0x827682e4
	goto loc_827682E4;
loc_827682C8:
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// b 0x827682e4
	goto loc_827682E4;
loc_827682D0:
	// stw r10,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r10.u32);
	// b 0x827682e4
	goto loc_827682E4;
loc_827682D8:
	// stw r10,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r10.u32);
	// b 0x827682e4
	goto loc_827682E4;
loc_827682E0:
	// stw r10,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r10.u32);
loc_827682E4:
	// cmplwi cr6,r28,1
	ctx.cr6.Compare<u32>(ctx.r28.u32, 1, ctx.xer);
	// blt cr6,0x827682f8
	if (ctx.cr6.lt) goto loc_827682F8;
	// bne cr6,0x827682fc
	if (!ctx.cr6.eq) goto loc_827682FC;
	// stw r10,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r10.u32);
	// b 0x827682fc
	goto loc_827682FC;
loc_827682F8:
	// stw r10,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r10.u32);
loc_827682FC:
	// addi r11,r7,581
	ctx.r11.s64 = ctx.r7.s64 + 581;
	// rlwinm r30,r11,2,0,29
	ctx.r30.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r30,r31
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r31.u32);
	// cmpw cr6,r29,r10
	ctx.cr6.Compare<i32>(ctx.r29.s32, ctx.r10.s32, ctx.xer);
	// bne cr6,0x82768324
	if (!ctx.cr6.eq) goto loc_82768324;
	// addi r9,r7,585
	ctx.r9.s64 = ctx.r7.s64 + 585;
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r6,r8,r31
	ctx.r6.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r31.u32);
	// cmpw cr6,r28,r6
	ctx.cr6.Compare<i32>(ctx.r28.s32, ctx.r6.s32, ctx.xer);
	// beq cr6,0x8276836c
	if (ctx.cr6.eq) goto loc_8276836C;
loc_82768324:
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// bne cr6,0x82768338
	if (!ctx.cr6.eq) goto loc_82768338;
	// li r6,3
	ctx.r6.s64 = 3;
	// li r4,3
	ctx.r4.s64 = 3;
	// b 0x82768348
	goto loc_82768348;
loc_82768338:
	// addi r5,r7,-1
	ctx.r5.s64 = ctx.r7.s64 + -1;
	// li r6,8
	ctx.r6.s64 = 8;
	// rlwinm r11,r5,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 3) & 0xFFFFFFF8;
	// addi r4,r11,6
	ctx.r4.s64 = ctx.r11.s64 + 6;
loc_82768348:
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r11,r11,-25560
	ctx.r11.s64 = ctx.r11.s64 + -25560;
	// lwz r3,60(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// bl 0x82751530
	ctx.lr = 0x8276835C;
	sub_82751530(ctx, base);
	// addi r4,r7,585
	ctx.r4.s64 = ctx.r7.s64 + 585;
	// stwx r29,r30,r31
	REX_STORE_U32(ctx.r30.u32 + ctx.r31.u32, ctx.r29.u32);
	// rlwinm r3,r4,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// stwx r28,r3,r31
	REX_STORE_U32(ctx.r3.u32 + ctx.r31.u32, ctx.r28.u32);
loc_8276836C:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82771FD0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x82771FD8;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// lwz r11,96(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 96);
	// addi r3,r11,16
	ctx.r3.s64 = ctx.r11.s64 + 16;
	// bl 0x82b5e25c
	ctx.lr = 0x82771FEC;
	__imp__RtlEnterCriticalSection(ctx, base);
	// lwz r11,96(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 96);
	// lwz r10,12(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r27,288(r10)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r10.u32 + 288);
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// beq cr6,0x827720fc
	if (ctx.cr6.eq) goto loc_827720FC;
	// li r26,3
	ctx.r26.s64 = 3;
loc_82772004:
	// mr r31,r27
	ctx.r31.u64 = ctx.r27.u64;
	// lwz r27,288(r27)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r27.u32 + 288);
	// lwz r9,28(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// cmpwi cr6,r9,2
	ctx.cr6.Compare<i32>(ctx.r9.s32, 2, ctx.xer);
	// bne cr6,0x827720f4
	if (!ctx.cr6.eq) goto loc_827720F4;
	// lwz r8,16(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// cmpwi cr6,r8,-1
	ctx.cr6.Compare<i32>(ctx.r8.s32, -1, ctx.xer);
	// bne cr6,0x8277203c
	if (!ctx.cr6.eq) goto loc_8277203C;
	// lwz r3,96(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 96);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,4(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// b 0x827720f0
	goto loc_827720F0;
loc_8277203C:
	// lwz r30,504(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 504);
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x827720f4
	if (ctx.cr6.eq) goto loc_827720F4;
	// lwz r5,0(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,8(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 8);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82772060;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r10,80(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// rlwinm r9,r10,0,29,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x4;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x827720f4
	if (ctx.cr6.eq) goto loc_827720F4;
	// addi r28,r31,304
	ctx.r28.s64 = ctx.r31.s64 + 304;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82986cd0
	ctx.lr = 0x8277207C;
	sub_82986CD0(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bge cr6,0x8277209c
	if (!ctx.cr6.lt) goto loc_8277209C;
	// lwz r3,96(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 96);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,4(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 4);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// b 0x827720f0
	goto loc_827720F0;
loc_8277209C:
	// lwz r6,0(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r5,0(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x827720B0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x827720d4
	if (ctx.cr6.lt) goto loc_827720D4;
	// stw r26,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r26.u32);
	// lwz r4,16(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// cmpwi cr6,r4,1
	ctx.cr6.Compare<i32>(ctx.r4.s32, 1, ctx.xer);
	// bne cr6,0x827720f4
	if (!ctx.cr6.eq) goto loc_827720F4;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8276d610
	ctx.lr = 0x827720D0;
	sub_8276D610(ctx, base);
	// b 0x827720f4
	goto loc_827720F4;
loc_827720D4:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82986cf0
	ctx.lr = 0x827720DC;
	sub_82986CF0(ctx, base);
	// lwz r3,96(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 96);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_827720F0:
	// bctrl 
	ctx.lr = 0x827720F4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_827720F4:
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x82772004
	if (!ctx.cr6.eq) goto loc_82772004;
loc_827720FC:
	// lwz r11,96(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 96);
	// addi r3,r11,16
	ctx.r3.s64 = ctx.r11.s64 + 16;
	// bl 0x82b5e26c
	ctx.lr = 0x82772108;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8277AAD8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dd8
	ctx.lr = 0x8277AAE0;
	__savegprlr_20(ctx, base);
	// stfd f30,-120(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -120, ctx.f30.u64);
	// stfd f31,-112(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -112, ctx.f31.u64);
	// stwu r1,-608(r1)
	ea = -608 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// stw r7,660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 660, ctx.r7.u32);
	// mr r27,r5
	ctx.r27.u64 = ctx.r5.u64;
	// mr r31,r6
	ctx.r31.u64 = ctx.r6.u64;
	// addi r3,r28,16
	ctx.r3.s64 = ctx.r28.s64 + 16;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// stw r28,628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 628, ctx.r28.u32);
	// stw r27,644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 644, ctx.r27.u32);
	// stw r31,652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 652, ctx.r31.u32);
	// bl 0x82b5e25c
	ctx.lr = 0x8277AB14;
	__imp__RtlEnterCriticalSection(ctx, base);
	// lwz r8,8(r28)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r7,r30,232
	ctx.r7.s64 = ctx.r30.s64 + 232;
	// stw r30,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r30.u32);
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// addi r10,r31,220
	ctx.r10.s64 = ctx.r31.s64 + 220;
	// li r9,8
	ctx.r9.s64 = 8;
	// mr r11,r7
	ctx.r11.u64 = ctx.r7.u64;
	// stw r8,8(r28)
	REX_STORE_U32(ctx.r28.u32 + 8, ctx.r8.u32);
	// lwz r6,12(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// lwz r5,16(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// stw r6,500(r31)
	REX_STORE_U32(ctx.r31.u32 + 500, ctx.r6.u32);
	// lwz r4,8(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// stw r5,268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 268, ctx.r5.u32);
	// stw r4,496(r31)
	REX_STORE_U32(ctx.r31.u32 + 496, ctx.r4.u32);
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// stw r3,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r3.u32);
	// lwz r8,228(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 228);
	// stw r8,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r8.u32);
	// lwz r6,4(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// stw r27,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r27.u32);
	// stw r6,512(r31)
	REX_STORE_U32(ctx.r31.u32 + 512, ctx.r6.u32);
	// lwz r5,140(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 140);
	// stw r5,156(r31)
	REX_STORE_U32(ctx.r31.u32 + 156, ctx.r5.u32);
	// lwz r4,144(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 144);
	// stw r4,160(r31)
	REX_STORE_U32(ctx.r31.u32 + 160, ctx.r4.u32);
	// lwz r3,276(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 276);
	// stw r3,256(r31)
	REX_STORE_U32(ctx.r31.u32 + 256, ctx.r3.u32);
	// lfs f0,32(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 32);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,36(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// lfs f13,36(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 36);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,40(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 40, temp.u32);
	// lwz r8,40(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 40);
	// stw r8,44(r31)
	REX_STORE_U32(ctx.r31.u32 + 44, ctx.r8.u32);
	// lwz r6,272(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 272);
	// stw r29,48(r31)
	REX_STORE_U32(ctx.r31.u32 + 48, ctx.r29.u32);
	// stw r6,252(r31)
	REX_STORE_U32(ctx.r31.u32 + 252, ctx.r6.u32);
	// lfs f12,220(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 220);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,216(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 216, temp.u32);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8277ABB4:
	// lwz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r5,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r5.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x8277abb4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8277ABB4;
	// lwz r4,324(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 324);
	// lfs f11,0(r7)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,0(r4)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r4.u32 + 0, temp.u32);
	// lwz r3,324(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 324);
	// lfs f10,236(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 236);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f10,4(r3)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r3.u32 + 4, temp.u32);
	// lwz r11,324(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 324);
	// lfs f9,240(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 240);
	ctx.f9.f64 = f64(temp.f32);
	// stfs f9,8(r11)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r11.u32 + 8, temp.u32);
	// lwz r10,324(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 324);
	// lfs f8,244(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 244);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f8,12(r10)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r10.u32 + 12, temp.u32);
	// lwz r9,324(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 324);
	// lfs f7,248(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 248);
	ctx.f7.f64 = f64(temp.f32);
	// stfs f7,16(r9)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r9.u32 + 16, temp.u32);
	// lwz r8,324(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 324);
	// lfs f6,252(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 252);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f6,20(r8)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r8.u32 + 20, temp.u32);
	// lwz r7,324(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 324);
	// lfs f5,256(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 256);
	ctx.f5.f64 = f64(temp.f32);
	// stfs f5,24(r7)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r7.u32 + 24, temp.u32);
	// lwz r6,324(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 324);
	// lfs f4,260(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 260);
	ctx.f4.f64 = f64(temp.f32);
	// stfs f4,28(r6)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r6.u32 + 28, temp.u32);
	// lwz r5,48(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 48);
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// beq cr6,0x8277ac50
	if (ctx.cr6.eq) goto loc_8277AC50;
	// lwz r3,52(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 52);
	// addi r4,r31,80
	ctx.r4.s64 = ctx.r31.s64 + 80;
	// stw r3,64(r31)
	REX_STORE_U32(ctx.r31.u32 + 64, ctx.r3.u32);
	// lwz r11,52(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 52);
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x8277ac64
	goto loc_8277AC64;
loc_8277AC50:
	// addi r11,r30,64
	ctx.r11.s64 = ctx.r30.s64 + 64;
	// stw r29,64(r31)
	REX_STORE_U32(ctx.r31.u32 + 64, ctx.r29.u32);
	// addi r10,r31,80
	ctx.r10.s64 = ctx.r31.s64 + 80;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8277AC64:
	// lwz r11,88(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r9,80(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 80);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x8277ac94
	if (ctx.cr6.eq) goto loc_8277AC94;
	// lwz r10,652(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 652);
	// lwz r7,84(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// addi r8,r10,112
	ctx.r8.s64 = ctx.r10.s64 + 112;
	// stw r7,96(r10)
	REX_STORE_U32(ctx.r10.u32 + 96, ctx.r7.u32);
	// lwz r11,84(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 84);
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x8277acac
	goto loc_8277ACAC;
loc_8277AC94:
	// addi r6,r11,96
	ctx.r6.s64 = ctx.r11.s64 + 96;
	// lwz r11,652(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 652);
	// addi r5,r11,112
	ctx.r5.s64 = ctx.r11.s64 + 112;
	// stw r29,96(r11)
	REX_STORE_U32(ctx.r11.u32 + 96, ctx.r29.u32);
	// lvx128 v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_8277ACAC:
	// lwz r25,88(r1)
	ctx.r25.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r31,652(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 652);
	// lwz r4,112(r25)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r25.u32 + 112);
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// beq cr6,0x8277acd8
	if (ctx.cr6.eq) goto loc_8277ACD8;
	// lwz r3,116(r25)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r25.u32 + 116);
	// stw r3,128(r31)
	REX_STORE_U32(ctx.r31.u32 + 128, ctx.r3.u32);
	// lwz r11,116(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 116);
	// lfs f3,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f3.f64 = f64(temp.f32);
	// stfs f3,132(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 132, temp.u32);
	// b 0x8277ace4
	goto loc_8277ACE4;
loc_8277ACD8:
	// stw r29,128(r31)
	REX_STORE_U32(ctx.r31.u32 + 128, ctx.r29.u32);
	// lfs f2,120(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 120);
	ctx.f2.f64 = f64(temp.f32);
	// stfs f2,132(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 132, temp.u32);
loc_8277ACE4:
	// lwz r11,268(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 268);
	// addi r27,r31,504
	ctx.r27.s64 = ctx.r31.s64 + 504;
	// lwz r3,496(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 496);
	// addi r4,r1,276
	ctx.r4.s64 = ctx.r1.s64 + 276;
	// clrlwi r26,r11,16
	ctx.r26.u64 = ctx.r11.u32 & 0xFFFF;
	// stw r11,508(r31)
	REX_STORE_U32(ctx.r31.u32 + 508, ctx.r11.u32);
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,4(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x8277AD0C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r8,276(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 276);
	// rlwinm r7,r8,0,30,30
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// bne cr6,0x8277ad58
	if (!ctx.cr6.eq) goto loc_8277AD58;
loc_8277AD1C:
	// lwz r30,628(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 628);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r6,0(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r5,4(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 4);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x8277AD38;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r3,r30,16
	ctx.r3.s64 = ctx.r30.s64 + 16;
	// bl 0x82b5e26c
	ctx.lr = 0x8277AD40;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// ori r3,r3,16389
	ctx.r3.u64 = ctx.r3.u64 | 16389;
	// addi r1,r1,608
	ctx.r1.s64 = ctx.r1.s64 + 608;
	// lfd f30,-120(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -120);
	// lfd f31,-112(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -112);
	// b 0x82a02e28
	__restgprlr_20(ctx, base);
	return;
loc_8277AD58:
	// lis r21,-31974
	ctx.r21.s64 = -2095448064;
	// lwz r30,31432(r21)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r21.u32 + 31432);
	// lwz r11,96(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 96);
	// addi r3,r11,16
	ctx.r3.s64 = ctx.r11.s64 + 16;
	// bl 0x82b5e25c
	ctx.lr = 0x8277AD6C;
	__imp__RtlEnterCriticalSection(ctx, base);
	// mr r28,r29
	ctx.r28.u64 = ctx.r29.u64;
	// addi r30,r30,420
	ctx.r30.s64 = ctx.r30.s64 + 420;
loc_8277AD74:
	// lwz r4,0(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x8277ada8
	if (ctx.cr6.eq) goto loc_8277ADA8;
	// rotlwi r3,r4,0
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r4.u32, 0);
	// addi r4,r1,264
	ctx.r4.s64 = ctx.r1.s64 + 264;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8277AD98;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r9,264(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 264);
	// rlwinm r8,r9,0,30,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x8277af10
	if (ctx.cr6.eq) goto loc_8277AF10;
loc_8277ADA8:
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// cmpwi cr6,r28,32
	ctx.cr6.Compare<i32>(ctx.r28.s32, 32, ctx.xer);
	// blt cr6,0x8277ad74
	if (ctx.cr6.lt) goto loc_8277AD74;
	// lwz r11,31432(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 31432);
	// lwz r11,96(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// addi r3,r11,16
	ctx.r3.s64 = ctx.r11.s64 + 16;
	// bl 0x82b5e26c
	ctx.lr = 0x8277ADC8;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// lwz r3,12(r25)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r25.u32 + 12);
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8277ADE8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x8277b4d0
	if (ctx.cr6.lt) goto loc_8277B4D0;
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r20,0(r27)
	ctx.r20.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x829fde88
	ctx.lr = 0x8277AE00;
	sub_829FDE88(ctx, base);
	// addi r11,r1,385
	ctx.r11.s64 = ctx.r1.s64 + 385;
	// mr r9,r29
	ctx.r9.u64 = ctx.r29.u64;
	// stw r3,516(r31)
	REX_STORE_U32(ctx.r31.u32 + 516, ctx.r3.u32);
	// li r10,19
	ctx.r10.s64 = 19;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_8277AE14:
	// stb r9,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r9.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// bdnz 0x8277ae14
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8277AE14;
	// mr r9,r20
	ctx.r9.u64 = ctx.r20.u64;
	// stw r3,400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 400, ctx.r3.u32);
	// li r23,3
	ctx.r23.s64 = 3;
	// srawi r8,r9,16
	ctx.xer.ca = (ctx.r9.s32 < 0) & ((ctx.r9.u32 & 0xFFFF) != 0);
	ctx.r8.s64 = ctx.r9.s32 >> 16;
	// li r7,-1
	ctx.r7.s64 = -1;
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// sth r9,396(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 396, ctx.r9.u16);
	// stb r23,384(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 384, ctx.r23.u8);
	// sth r8,394(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 394, ctx.r8.u16);
	// sth r7,398(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 398, ctx.r7.u16);
	// beq cr6,0x8277ad1c
	if (ctx.cr6.eq) goto loc_8277AD1C;
	// addi r10,r31,304
	ctx.r10.s64 = ctx.r31.s64 + 304;
	// addi r11,r1,384
	ctx.r11.s64 = ctx.r1.s64 + 384;
	// li r9,20
	ctx.r9.s64 = 20;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8277AE5C:
	// lbz r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stb r4,0(r10)
	REX_STORE_U8(ctx.r10.u32 + 0, ctx.r4.u8);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// bdnz 0x8277ae5c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8277AE5C;
	// li r26,2
	ctx.r26.s64 = 2;
	// li r30,1
	ctx.r30.s64 = 1;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// addi r22,r11,22020
	ctx.r22.s64 = ctx.r11.s64 + 22020;
	// stw r26,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r26.u32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stw r30,376(r31)
	REX_STORE_U32(ctx.r31.u32 + 376, ctx.r30.u32);
	// lfs f1,208(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 208);
	ctx.f1.f64 = f64(temp.f32);
	// stfs f1,524(r31)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r31.u32 + 524, temp.u32);
	// addi r11,r11,-400
	ctx.r11.s64 = ctx.r11.s64 + -400;
	// lfs f0,212(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 212);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,528(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 528, temp.u32);
	// lfs f13,216(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 216);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,532(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 532, temp.u32);
	// lfs f12,224(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 224);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,536(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 536, temp.u32);
	// lfs f11,212(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 212);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f12,208(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 208);
	ctx.f12.f64 = f64(temp.f32);
	// lfs f0,216(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 216);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f11
	ctx.cr6.Compare(ctx.f12.f64, ctx.f11.f64);
	// lfs f30,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f30.f64 = f64(temp.f32);
	// lfs f31,31936(r22)
	temp.u32 = REX_LOAD_U32(ctx.r22.u32 + 31936);
	ctx.f31.f64 = f64(temp.f32);
	// bgt cr6,0x8277afa8
	if (ctx.cr6.gt) goto loc_8277AFA8;
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// lfs f13,12680(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 12680);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f10,f12,f13
	ctx.f10.f64 = f64(f32(ctx.f12.f64 * ctx.f13.f64));
	// fcmpu cr6,f10,f13
	ctx.cr6.Compare(ctx.f10.f64, ctx.f13.f64);
	// bge cr6,0x8277aee4
	if (!ctx.cr6.lt) goto loc_8277AEE4;
	// fmr f12,f30
	ctx.f12.f64 = ctx.f30.f64;
loc_8277AEE4:
	// fmuls f9,f11,f13
	ctx.f9.f64 = f64(f32(ctx.f11.f64 * ctx.f13.f64));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f10,-14908(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14908);
	ctx.f10.f64 = f64(temp.f32);
	// fcmpu cr6,f9,f10
	ctx.cr6.Compare(ctx.f9.f64, ctx.f10.f64);
	// ble cr6,0x8277af00
	if (!ctx.cr6.gt) goto loc_8277AF00;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f11,-14912(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14912);
	ctx.f11.f64 = f64(temp.f32);
loc_8277AF00:
	// fcmpu cr6,f0,f30
	ctx.cr6.Compare(ctx.f0.f64, ctx.f30.f64);
	// ble cr6,0x8277af5c
	if (!ctx.cr6.gt) goto loc_8277AF5C;
	// fmr f0,f30
	ctx.f0.f64 = ctx.f30.f64;
	// b 0x8277af68
	goto loc_8277AF68;
loc_8277AF10:
	// lwz r11,31432(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 31432);
	// lwz r11,96(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// addi r3,r11,16
	ctx.r3.s64 = ctx.r11.s64 + 16;
	// bl 0x82b5e26c
	ctx.lr = 0x8277AF20;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// lwz r30,628(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 628);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r7,0(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r6,4(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 4);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x8277AF3C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r3,r30,16
	ctx.r3.s64 = ctx.r30.s64 + 16;
	// bl 0x82b5e26c
	ctx.lr = 0x8277AF44;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// ori r3,r3,16389
	ctx.r3.u64 = ctx.r3.u64 | 16389;
	// addi r1,r1,608
	ctx.r1.s64 = ctx.r1.s64 + 608;
	// lfd f30,-120(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -120);
	// lfd f31,-112(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -112);
	// b 0x82a02e28
	__restgprlr_20(ctx, base);
	return;
loc_8277AF5C:
	// fcmpu cr6,f0,f31
	ctx.cr6.Compare(ctx.f0.f64, ctx.f31.f64);
	// bge cr6,0x8277af68
	if (!ctx.cr6.lt) goto loc_8277AF68;
	// fmr f0,f31
	ctx.f0.f64 = ctx.f31.f64;
loc_8277AF68:
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// fmuls f8,f12,f13
	ctx.f8.f64 = f64(f32(ctx.f12.f64 * ctx.f13.f64));
	// fmuls f7,f11,f13
	ctx.f7.f64 = f64(f32(ctx.f11.f64 * ctx.f13.f64));
	// stfs f0,476(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 476, temp.u32);
	// stfs f0,484(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 484, temp.u32);
	// lfs f0,84(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 84);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f31,456(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 456, temp.u32);
	// lfs f13,-14916(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14916);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f30,460(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 460, temp.u32);
	// stfs f8,464(r31)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r31.u32 + 464, temp.u32);
	// stfs f30,468(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 468, temp.u32);
	// stfs f7,472(r31)
	temp.f32 = f32(ctx.f7.f64);
	REX_STORE_U32(ctx.r31.u32 + 472, temp.u32);
	// stfs f13,480(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 480, temp.u32);
	// stfs f30,488(r31)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r31.u32 + 488, temp.u32);
	// stfs f31,492(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 492, temp.u32);
	// stfs f0,408(r31)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + 408, temp.u32);
loc_8277AFA8:
	// lfs f6,220(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 220);
	ctx.f6.f64 = f64(temp.f32);
	// stfs f6,412(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 412, temp.u32);
	// lwz r3,280(r25)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r25.u32 + 280);
	// stw r3,260(r31)
	REX_STORE_U32(ctx.r31.u32 + 260, ctx.r3.u32);
	// lwz r11,280(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 280);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// bne cr6,0x8277aff4
	if (!ctx.cr6.eq) goto loc_8277AFF4;
	// lwz r10,284(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 284);
	// stw r10,264(r31)
	REX_STORE_U32(ctx.r31.u32 + 264, ctx.r10.u32);
	// lwz r9,288(r25)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r25.u32 + 288);
	// stw r9,268(r31)
	REX_STORE_U32(ctx.r31.u32 + 268, ctx.r9.u32);
	// lfs f5,292(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 292);
	ctx.f5.f64 = f64(temp.f32);
	// stfs f5,272(r31)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r31.u32 + 272, temp.u32);
	// lfs f4,296(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 296);
	ctx.f4.f64 = f64(temp.f32);
	// stfs f4,276(r31)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r31.u32 + 276, temp.u32);
	// lfs f3,300(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 300);
	ctx.f3.f64 = f64(temp.f32);
	// stfs f3,280(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 280, temp.u32);
	// lfs f2,304(r25)
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + 304);
	ctx.f2.f64 = f64(temp.f32);
	// stfs f2,284(r31)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r31.u32 + 284, temp.u32);
loc_8277AFF4:
	// addi r10,r31,172
	ctx.r10.s64 = ctx.r31.s64 + 172;
	// addi r11,r25,160
	ctx.r11.s64 = ctx.r25.s64 + 160;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
loc_8277B000:
	// lfs f1,-4(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4);
	ctx.f1.f64 = f64(temp.f32);
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
	// stfs f1,-4(r10)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r10.u32 + -4, temp.u32);
	// lfs f0,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// stfs f0,0(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + 0, temp.u32);
	// lfs f13,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,4(r10)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r10.u32 + 4, temp.u32);
	// lfs f12,8(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,8(r10)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r10.u32 + 8, temp.u32);
	// lfs f11,12(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 12);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,12(r10)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r10.u32 + 12, temp.u32);
	// lfs f10,16(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 16);
	ctx.f10.f64 = f64(temp.f32);
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// stfs f10,16(r10)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r10.u32 + 16, temp.u32);
	// addi r10,r10,24
	ctx.r10.s64 = ctx.r10.s64 + 24;
	// bne cr6,0x8277b000
	if (!ctx.cr6.eq) goto loc_8277B000;
	// lwz r8,136(r25)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r25.u32 + 136);
	// li r27,4
	ctx.r27.s64 = 4;
	// li r28,5
	ctx.r28.s64 = 5;
	// stw r8,152(r31)
	REX_STORE_U32(ctx.r31.u32 + 152, ctx.r8.u32);
	// lwz r7,148(r25)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r25.u32 + 148);
	// stw r7,164(r31)
	REX_STORE_U32(ctx.r31.u32 + 164, ctx.r7.u32);
	// lwz r6,124(r25)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r25.u32 + 124);
	// stw r6,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r6.u32);
	// lwz r5,128(r25)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r25.u32 + 128);
	// stw r5,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r5.u32);
	// lwz r4,124(r25)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r25.u32 + 124);
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// bne cr6,0x8277b214
	if (!ctx.cr6.eq) goto loc_8277B214;
	// lwz r3,0(r20)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r20.u32 + 0);
	// li r24,6
	ctx.r24.s64 = 6;
	// addi r10,r1,304
	ctx.r10.s64 = ctx.r1.s64 + 304;
	// stfs f30,308(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 308, temp.u32);
	// stfs f31,316(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 316, temp.u32);
	// stb r29,304(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 304, ctx.r29.u8);
	// stfs f31,324(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 324, temp.u32);
	// stb r29,305(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 305, ctx.r29.u8);
	// stfs f31,332(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 332, temp.u32);
	// stb r29,312(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 312, ctx.r29.u8);
	// lwz r11,20(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 20);
	// stfs f31,340(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 340, temp.u32);
	// stfs f31,348(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 348, temp.u32);
	// stb r30,313(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 313, ctx.r30.u8);
	// stb r29,320(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 320, ctx.r29.u8);
	// addi r4,r1,376
	ctx.r4.s64 = ctx.r1.s64 + 376;
	// stb r26,321(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 321, ctx.r26.u8);
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// stb r29,328(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 328, ctx.r29.u8);
	// stb r23,329(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 329, ctx.r23.u8);
	// stb r29,336(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 336, ctx.r29.u8);
	// stb r27,337(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 337, ctx.r27.u8);
	// stb r29,344(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 344, ctx.r29.u8);
	// stb r28,345(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 345, ctx.r28.u8);
	// stb r24,376(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 376, ctx.r24.u8);
	// stw r10,380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 380, ctx.r10.u32);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8277B0E8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// addi r8,r1,352
	ctx.r8.s64 = ctx.r1.s64 + 352;
	// lwz r11,644(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 644);
	// addi r7,r1,208
	ctx.r7.s64 = ctx.r1.s64 + 208;
	// stfs f31,212(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 212, temp.u32);
	// stfs f31,220(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 220, temp.u32);
	// stb r29,208(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 208, ctx.r29.u8);
	// stfs f31,228(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 228, temp.u32);
	// stb r29,209(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 209, ctx.r29.u8);
	// stfs f31,236(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 236, temp.u32);
	// stb r29,216(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 216, ctx.r29.u8);
	// stfs f31,244(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 244, temp.u32);
	// stb r30,217(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 217, ctx.r30.u8);
	// stfs f31,252(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 252, temp.u32);
	// stb r29,224(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 224, ctx.r29.u8);
	// stb r26,225(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 225, ctx.r26.u8);
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// stb r29,232(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 232, ctx.r29.u8);
	// stb r23,233(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 233, ctx.r23.u8);
	// stb r29,240(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 240, ctx.r29.u8);
	// stb r27,241(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 241, ctx.r27.u8);
	// stb r29,248(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 248, ctx.r29.u8);
	// stb r28,249(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 249, ctx.r28.u8);
	// stb r30,256(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 256, ctx.r30.u8);
	// stw r9,260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 260, ctx.r9.u32);
	// stw r8,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r8.u32);
	// stb r24,352(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 352, ctx.r24.u8);
	// stw r7,356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 356, ctx.r7.u32);
	// bne cr6,0x8277b16c
	if (!ctx.cr6.eq) goto loc_8277B16C;
	// lwz r11,31432(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 31432);
	// lwz r6,284(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 284);
	// stw r6,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r6.u32);
	// b 0x8277b198
	goto loc_8277B198;
loc_8277B16C:
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// bne cr6,0x8277b198
	if (!ctx.cr6.eq) goto loc_8277B198;
	// lwz r5,4(r25)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r25.u32 + 4);
	// lwz r11,31432(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 31432);
	// cmpwi cr6,r5,3
	ctx.cr6.Compare<i32>(ctx.r5.s32, 3, ctx.xer);
	// bne cr6,0x8277b190
	if (!ctx.cr6.eq) goto loc_8277B190;
	// lwz r4,288(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 288);
	// stw r4,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r4.u32);
	// b 0x8277b198
	goto loc_8277B198;
loc_8277B190:
	// lwz r3,280(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 280);
	// stw r3,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r3.u32);
loc_8277B198:
	// stb r29,448(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 448, ctx.r29.u8);
	// addi r11,r1,449
	ctx.r11.s64 = ctx.r1.s64 + 449;
	// mr r10,r29
	ctx.r10.u64 = ctx.r29.u64;
	// li r9,27
	ctx.r9.s64 = 27;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8277B1AC:
	// stb r10,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r10.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// bdnz 0x8277b1ac
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8277B1AC;
	// addi r11,r1,256
	ctx.r11.s64 = ctx.r1.s64 + 256;
	// stw r29,460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 460, ctx.r29.u32);
	// addi r4,r1,272
	ctx.r4.s64 = ctx.r1.s64 + 272;
	// stb r24,457(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 457, ctx.r24.u8);
	// addi r3,r1,448
	ctx.r3.s64 = ctx.r1.s64 + 448;
	// stb r30,449(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 449, ctx.r30.u8);
	// stw r11,464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 464, ctx.r11.u32);
	// bl 0x829678d8
	ctx.lr = 0x8277B1D8;
	sub_829678D8(ctx, base);
	// lwz r11,272(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 272);
	// stfs f30,212(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 212, temp.u32);
	// stfs f30,220(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 220, temp.u32);
	// addi r4,r1,256
	ctx.r4.s64 = ctx.r1.s64 + 256;
	// stfs f30,228(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 228, temp.u32);
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// stfs f30,236(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 236, temp.u32);
	// stfs f30,244(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 244, temp.u32);
	// stw r11,520(r31)
	REX_STORE_U32(ctx.r31.u32 + 520, ctx.r11.u32);
	// stfs f30,252(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 252, temp.u32);
	// lwz r10,0(r20)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r20.u32 + 0);
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// lwz r9,48(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 48);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// b 0x8277b43c
	goto loc_8277B43C;
loc_8277B214:
	// addi r7,r1,360
	ctx.r7.s64 = ctx.r1.s64 + 360;
	// lwz r10,31432(r21)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r21.u32 + 31432);
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// stfs f31,116(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, temp.u32);
	// stfs f31,124(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stb r29,112(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 112, ctx.r29.u8);
	// stfs f31,132(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, temp.u32);
	// stb r29,113(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 113, ctx.r29.u8);
	// stfs f31,140(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, temp.u32);
	// stb r29,120(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 120, ctx.r29.u8);
	// stw r7,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r7.u32);
	// stfs f31,148(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 148, temp.u32);
	// lwz r11,644(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 644);
	// stfs f31,156(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 156, temp.u32);
	// stfs f31,164(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 164, temp.u32);
	// stb r30,121(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 121, ctx.r30.u8);
	// stfs f31,172(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 172, temp.u32);
	// stb r29,128(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 128, ctx.r29.u8);
	// stfs f31,180(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// stb r26,129(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 129, ctx.r26.u8);
	// stfs f31,188(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 188, temp.u32);
	// stb r29,136(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 136, ctx.r29.u8);
	// stfs f31,196(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, temp.u32);
	// stb r23,137(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 137, ctx.r23.u8);
	// stfs f31,204(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 204, temp.u32);
	// stb r29,144(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 144, ctx.r29.u8);
	// stb r27,145(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 145, ctx.r27.u8);
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// stb r29,152(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 152, ctx.r29.u8);
	// stb r28,153(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 153, ctx.r28.u8);
	// stb r30,160(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 160, ctx.r30.u8);
	// stb r29,161(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 161, ctx.r29.u8);
	// stb r30,168(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 168, ctx.r30.u8);
	// stb r30,169(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 169, ctx.r30.u8);
	// stb r30,176(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 176, ctx.r30.u8);
	// stb r26,177(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 177, ctx.r26.u8);
	// stb r30,184(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 184, ctx.r30.u8);
	// stb r23,185(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 185, ctx.r23.u8);
	// stb r30,192(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 192, ctx.r30.u8);
	// stb r27,193(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 193, ctx.r27.u8);
	// stb r30,200(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 200, ctx.r30.u8);
	// stb r28,201(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 201, ctx.r28.u8);
	// stb r26,288(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 288, ctx.r26.u8);
	// stw r8,292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 292, ctx.r8.u32);
	// bne cr6,0x8277b2d4
	if (!ctx.cr6.eq) goto loc_8277B2D4;
	// lwz r6,284(r10)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r10.u32 + 284);
	// stw r6,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r6.u32);
	// b 0x8277b2fc
	goto loc_8277B2FC;
loc_8277B2D4:
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// bne cr6,0x8277b2fc
	if (!ctx.cr6.eq) goto loc_8277B2FC;
	// lwz r5,4(r25)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r25.u32 + 4);
	// cmpwi cr6,r5,3
	ctx.cr6.Compare<i32>(ctx.r5.s32, 3, ctx.xer);
	// bne cr6,0x8277b2f4
	if (!ctx.cr6.eq) goto loc_8277B2F4;
	// lwz r4,288(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 288);
	// stw r4,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r4.u32);
	// b 0x8277b2fc
	goto loc_8277B2FC;
loc_8277B2F4:
	// lwz r3,280(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 280);
	// stw r3,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r3.u32);
loc_8277B2FC:
	// li r24,6
	ctx.r24.s64 = 6;
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// addi r8,r1,368
	ctx.r8.s64 = ctx.r1.s64 + 368;
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// stb r24,360(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 360, ctx.r24.u8);
	// stw r9,364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 364, ctx.r9.u32);
	// stw r8,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r8.u32);
	// bne cr6,0x8277b328
	if (!ctx.cr6.eq) goto loc_8277B328;
	// lwz r7,284(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 284);
	// stw r7,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r7.u32);
	// b 0x8277b350
	goto loc_8277B350;
loc_8277B328:
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// bne cr6,0x8277b350
	if (!ctx.cr6.eq) goto loc_8277B350;
	// lwz r6,4(r25)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r25.u32 + 4);
	// cmpwi cr6,r6,3
	ctx.cr6.Compare<i32>(ctx.r6.s32, 3, ctx.xer);
	// bne cr6,0x8277b348
	if (!ctx.cr6.eq) goto loc_8277B348;
	// lwz r5,288(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 288);
	// stw r5,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r5.u32);
	// b 0x8277b350
	goto loc_8277B350;
loc_8277B348:
	// lwz r4,280(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 280);
	// stw r4,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r4.u32);
loc_8277B350:
	// addi r3,r1,160
	ctx.r3.s64 = ctx.r1.s64 + 160;
	// stb r24,368(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 368, ctx.r24.u8);
	// stb r29,416(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 416, ctx.r29.u8);
	// addi r11,r1,417
	ctx.r11.s64 = ctx.r1.s64 + 417;
	// mr r9,r29
	ctx.r9.u64 = ctx.r29.u64;
	// li r10,27
	ctx.r10.s64 = 27;
	// stw r3,372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 372, ctx.r3.u32);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_8277B370:
	// stb r9,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r9.u8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// bdnz 0x8277b370
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8277B370;
	// addi r11,r1,288
	ctx.r11.s64 = ctx.r1.s64 + 288;
	// stb r26,424(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 424, ctx.r26.u8);
	// addi r4,r1,280
	ctx.r4.s64 = ctx.r1.s64 + 280;
	// stw r29,428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 428, ctx.r29.u32);
	// addi r3,r1,416
	ctx.r3.s64 = ctx.r1.s64 + 416;
	// stb r24,425(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 425, ctx.r24.u8);
	// stb r29,426(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 426, ctx.r29.u8);
	// stb r26,417(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 417, ctx.r26.u8);
	// stw r11,432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 432, ctx.r11.u32);
	// bl 0x829678d8
	ctx.lr = 0x8277B3A4;
	sub_829678D8(ctx, base);
	// lwz r11,280(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 280);
	// lwz r10,148(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 148);
	// cmpwi cr6,r10,1
	ctx.cr6.Compare<i32>(ctx.r10.s32, 1, ctx.xer);
	// stw r11,520(r31)
	REX_STORE_U32(ctx.r31.u32 + 520, ctx.r11.u32);
	// bne cr6,0x8277b3f0
	if (!ctx.cr6.eq) goto loc_8277B3F0;
	// lfs f0,0(r22)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r22.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,116(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, temp.u32);
	// stfs f0,124(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stfs f0,132(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, temp.u32);
	// stfs f0,140(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, temp.u32);
	// stfs f0,148(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 148, temp.u32);
	// stfs f0,156(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 156, temp.u32);
	// stfs f0,164(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 164, temp.u32);
	// stfs f0,172(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 172, temp.u32);
	// stfs f0,180(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// stfs f0,188(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 188, temp.u32);
	// stfs f0,196(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, temp.u32);
	// stfs f0,204(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 204, temp.u32);
	// b 0x8277b420
	goto loc_8277B420;
loc_8277B3F0:
	// stfs f30,116(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, temp.u32);
	// stfs f31,124(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// stfs f30,132(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, temp.u32);
	// stfs f30,140(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, temp.u32);
	// stfs f30,148(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 148, temp.u32);
	// stfs f31,156(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 156, temp.u32);
	// stfs f31,164(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 164, temp.u32);
	// stfs f30,172(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 172, temp.u32);
	// stfs f30,180(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, temp.u32);
	// stfs f30,188(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 188, temp.u32);
	// stfs f31,196(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, temp.u32);
	// stfs f30,204(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 204, temp.u32);
loc_8277B420:
	// lwz r9,0(r20)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r20.u32 + 0);
	// addi r4,r1,288
	ctx.r4.s64 = ctx.r1.s64 + 288;
	// stw r11,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r11.u32);
	// mr r3,r20
	ctx.r3.u64 = ctx.r20.u64;
	// stw r11,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r11.u32);
	// lwz r8,48(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 48);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_8277B43C:
	// bctrl 
	ctx.lr = 0x8277B440;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r7,660(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 660);
	// lwz r11,628(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 628);
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// beq cr6,0x8277b4a8
	if (ctx.cr6.eq) goto loc_8277B4A8;
	// lwz r6,4(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r6,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r6.u32);
	// lwz r31,4(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmpwi cr6,r31,-2
	ctx.cr6.Compare<i32>(ctx.r31.s32, -2, ctx.xer);
	// bne cr6,0x8277b484
	if (!ctx.cr6.eq) goto loc_8277B484;
	// addi r3,r11,16
	ctx.r3.s64 = ctx.r11.s64 + 16;
	// stw r29,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r29.u32);
	// bl 0x82b5e26c
	ctx.lr = 0x8277B470;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,608
	ctx.r1.s64 = ctx.r1.s64 + 608;
	// lfd f30,-120(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -120);
	// lfd f31,-112(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -112);
	// b 0x82a02e28
	__restgprlr_20(ctx, base);
	return;
loc_8277B484:
	// addi r5,r31,1
	ctx.r5.s64 = ctx.r31.s64 + 1;
	// addi r3,r11,16
	ctx.r3.s64 = ctx.r11.s64 + 16;
	// stw r5,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r5.u32);
	// bl 0x82b5e26c
	ctx.lr = 0x8277B494;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,608
	ctx.r1.s64 = ctx.r1.s64 + 608;
	// lfd f30,-120(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -120);
	// lfd f31,-112(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -112);
	// b 0x82a02e28
	__restgprlr_20(ctx, base);
	return;
loc_8277B4A8:
	// lwz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// addi r3,r11,16
	ctx.r3.s64 = ctx.r11.s64 + 16;
	// stw r4,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r4.u32);
	// lwz r31,4(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// bl 0x82b5e26c
	ctx.lr = 0x8277B4BC;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,608
	ctx.r1.s64 = ctx.r1.s64 + 608;
	// lfd f30,-120(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -120);
	// lfd f31,-112(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -112);
	// b 0x82a02e28
	__restgprlr_20(ctx, base);
	return;
loc_8277B4D0:
	// lwz r30,628(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 628);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8277B4EC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r3,r30,16
	ctx.r3.s64 = ctx.r30.s64 + 16;
	// bl 0x82b5e26c
	ctx.lr = 0x8277B4F4;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// li r3,-1
	ctx.r3.s64 = -1;
	// addi r1,r1,608
	ctx.r1.s64 = ctx.r1.s64 + 608;
	// lfd f30,-120(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -120);
	// lfd f31,-112(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -112);
	// b 0x82a02e28
	__restgprlr_20(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827F0100) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x827F0108;
	__savegprlr_26(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// lwz r11,92(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 92);
	// rlwinm. r11,r11,0,28,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x8;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x827f01d8
	if (!ctx.cr0.eq) goto loc_827F01D8;
	// li r10,0
	ctx.r10.s64 = 0;
	// li r28,0
	ctx.r28.s64 = 0;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r26,r29,160
	ctx.r26.s64 = ctx.r29.s64 + 160;
loc_827F012C:
	// lbzx r9,r26,r11
	ctx.r9.u64 = REX_LOAD_U8(ctx.r26.u32 + ctx.r11.u32);
	// cmplwi r9,0
	ctx.cr0.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq 0x827f0140
	if (ctx.cr0.eq) goto loc_827F0140;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// mr r28,r11
	ctx.r28.u64 = ctx.r11.u64;
loc_827F0140:
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmplwi cr6,r11,16
	ctx.cr6.Compare<u32>(ctx.r11.u32, 16, ctx.xer);
	// blt cr6,0x827f012c
	if (ctx.cr6.lt) goto loc_827F012C;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x827f01d8
	if (ctx.cr6.eq) goto loc_827F01D8;
	// addi r11,r28,1
	ctx.r11.s64 = ctx.r28.s64 + 1;
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x827f01d8
	if (ctx.cr6.eq) goto loc_827F01D8;
	// lwz r11,64(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 64);
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// addi r4,r10,1088
	ctx.r4.s64 = ctx.r10.s64 + 1088;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// subfic r11,r11,0
	ctx.xer.ca = ctx.r11.u32 <= 0;
	ctx.r11.u64 = static_cast<u64>(0) - ctx.r11.u64;
	// subfe r11,r11,r11
	temp.u8 = (~ctx.r11.u32 + ctx.r11.u32 < ~ctx.r11.u32) | (~ctx.r11.u32 + ctx.r11.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r11.u64 = ~ctx.r11.u64 + ctx.r11.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// clrlwi r11,r11,30
	ctx.r11.u64 = ctx.r11.u32 & 0x3;
	// addi r11,r11,111
	ctx.r11.s64 = ctx.r11.s64 + 111;
	// extsb r30,r11
	ctx.r30.s64 = ctx.r11.s8;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// bl 0x827ebbc8
	ctx.lr = 0x827F0198;
	sub_827EBBC8(ctx, base);
	// li r31,0
	ctx.r31.s64 = 0;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// beq cr6,0x827f01d8
	if (ctx.cr6.eq) goto loc_827F01D8;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r27,r11,1040
	ctx.r27.s64 = ctx.r11.s64 + 1040;
loc_827F01AC:
	// lbzx r11,r26,r31
	ctx.r11.u64 = REX_LOAD_U8(ctx.r26.u32 + ctx.r31.u32);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne 0x827f01cc
	if (!ctx.cr0.eq) goto loc_827F01CC;
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x827ebbc8
	ctx.lr = 0x827F01CC;
	sub_827EBBC8(ctx, base);
loc_827F01CC:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmplw cr6,r31,r28
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r28.u32, ctx.xer);
	// blt cr6,0x827f01ac
	if (ctx.cr6.lt) goto loc_827F01AC;
loc_827F01D8:
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_827F7B68) {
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
	// addi r4,r10,7152
	ctx.r4.s64 = ctx.r10.s64 + 7152;
	// mr r5,r11
	ctx.r5.u64 = ctx.r11.u64;
	// bl 0x827f4850
	ctx.lr = 0x827F7B8C;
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

DEFINE_REX_FUNC(sub_827F9648) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// addi r4,r11,6648
	ctx.r4.s64 = ctx.r11.s64 + 6648;
	// bl 0x827f4850
	ctx.lr = 0x827F9664;
	sub_827F4850(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_827FC880) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x827FC888;
	__savegprlr_23(ctx, base);
	// stwu r1,-416(r1)
	ea = -416 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r7,r1,188
	ctx.r7.s64 = ctx.r1.s64 + 188;
	// addi r6,r1,132
	ctx.r6.s64 = ctx.r1.s64 + 132;
	// addi r5,r1,180
	ctx.r5.s64 = ctx.r1.s64 + 180;
	// lwz r10,256(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r9,20(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r10,16(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// lwz r11,320(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 320);
	// lwz r10,0(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r4,r10,r9
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827FC8C4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,256(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r7,188(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 188);
	// lwz r5,12(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r10,324(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 324);
	// lwz r4,16(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x827FC8F4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,128(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	// lis r29,15
	ctx.r29.s64 = 983040;
	// li r24,0
	ctx.r24.s64 = 0;
	// cmplw cr6,r11,r29
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r29.u32, ctx.xer);
	// bne cr6,0x827fc92c
	if (!ctx.cr6.eq) goto loc_827FC92C;
	// lwz r11,132(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 132);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x827fc92c
	if (!ctx.cr6.eq) goto loc_827FC92C;
	// lwz r11,1808(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1808);
	// mr r28,r24
	ctx.r28.u64 = ctx.r24.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x827fc930
	if (!ctx.cr6.gt) goto loc_827FC930;
loc_827FC92C:
	// li r28,1
	ctx.r28.s64 = 1;
loc_827FC930:
	// li r7,0
	ctx.r7.s64 = 0;
	// lwz r4,180(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 180);
	// li r6,32
	ctx.r6.s64 = 32;
	// addi r5,r1,240
	ctx.r5.s64 = ctx.r1.s64 + 240;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4ac8
	ctx.lr = 0x827FC948;
	sub_827F4AC8(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// li r23,38
	ctx.r23.s64 = 38;
	// addi r25,r11,5960
	ctx.r25.s64 = ctx.r11.s64 + 5960;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// cmpwi cr6,r28,0
	ctx.cr6.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// addi r26,r11,6036
	ctx.r26.s64 = ctx.r11.s64 + 6036;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r27,r11,6240
	ctx.r27.s64 = ctx.r11.s64 + 6240;
	// beq cr6,0x827fca18
	if (ctx.cr6.eq) goto loc_827FCA18;
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x827fca18
	if (!ctx.cr6.gt) goto loc_827FCA18;
loc_827FC97C:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4920
	ctx.lr = 0x827FC984;
	sub_827F4920(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// mr r7,r30
	ctx.r7.u64 = ctx.r30.u64;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// addi r5,r1,240
	ctx.r5.s64 = ctx.r1.s64 + 240;
	// li r4,31
	ctx.r4.s64 = 31;
	// addi r3,r1,209
	ctx.r3.s64 = ctx.r1.s64 + 209;
	// bl 0x827a1ea0
	ctx.lr = 0x827FC9A4;
	sub_827A1EA0(ctx, base);
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// stb r23,208(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 208, ctx.r23.u8);
	// li r4,32
	ctx.r4.s64 = 32;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x827a1ea0
	ctx.lr = 0x827FC9BC;
	sub_827A1EA0(ctx, base);
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4850
	ctx.lr = 0x827FC9CC;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,472(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 472);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827FC9EC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// bl 0x827f4850
	ctx.lr = 0x827FCA00;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827fc97c
	if (ctx.cr6.lt) goto loc_827FC97C;
loc_827FCA18:
	// lwz r11,256(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// addi r6,r1,176
	ctx.r6.s64 = ctx.r1.s64 + 176;
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r5,r1,184
	ctx.r5.s64 = ctx.r1.s64 + 184;
	// lwz r9,20(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r10,328(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 328);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r4,r11,r9
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x827FCA4C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,256(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 256);
	// addi r7,r1,192
	ctx.r7.s64 = ctx.r1.s64 + 192;
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r6,128(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,332(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 332);
	// lwz r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// clrlwi r5,r9,12
	ctx.r5.u64 = ctx.r9.u32 & 0xFFFFF;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x827FCA80;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// li r10,32
	ctx.r10.s64 = 32;
	// stw r24,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r24.u32);
	// addi r9,r1,272
	ctx.r9.s64 = ctx.r1.s64 + 272;
	// stw r24,108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, ctx.r24.u32);
	// addi r8,r1,192
	ctx.r8.s64 = ctx.r1.s64 + 192;
	// stw r24,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r24.u32);
	// addi r7,r1,176
	ctx.r7.s64 = ctx.r1.s64 + 176;
	// stw r24,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r24.u32);
	// addi r6,r1,184
	ctx.r6.s64 = ctx.r1.s64 + 184;
	// stw r24,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r24.u32);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827fada0
	ctx.lr = 0x827FCAC0;
	sub_827FADA0(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r4,128(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	// cmplw cr6,r4,r29
	ctx.cr6.Compare<u32>(ctx.r4.u32, ctx.r29.u32, ctx.xer);
	// beq cr6,0x827fcae4
	if (ctx.cr6.eq) goto loc_827FCAE4;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4bc0
	ctx.lr = 0x827FCADC;
	sub_827F4BC0(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
loc_827FCAE4:
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r29,r11,6012
	ctx.r29.s64 = ctx.r11.s64 + 6012;
	// ble cr6,0x827fcb94
	if (!ctx.cr6.gt) goto loc_827FCB94;
loc_827FCAFC:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4920
	ctx.lr = 0x827FCB04;
	sub_827F4920(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// mr r7,r30
	ctx.r7.u64 = ctx.r30.u64;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// addi r5,r1,272
	ctx.r5.s64 = ctx.r1.s64 + 272;
	// li r4,32
	ctx.r4.s64 = 32;
	// addi r3,r1,304
	ctx.r3.s64 = ctx.r1.s64 + 304;
	// bl 0x827a1ea0
	ctx.lr = 0x827FCB24;
	sub_827A1EA0(ctx, base);
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// li r4,32
	ctx.r4.s64 = 32;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x827a1ea0
	ctx.lr = 0x827FCB38;
	sub_827A1EA0(ctx, base);
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4850
	ctx.lr = 0x827FCB48;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r4,r1,304
	ctx.r4.s64 = ctx.r1.s64 + 304;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,404(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 404);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827FCB68;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// bl 0x827f4850
	ctx.lr = 0x827FCB7C;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827fcafc
	if (ctx.cr6.lt) goto loc_827FCAFC;
loc_827FCB94:
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x827fcc28
	if (!ctx.cr6.gt) goto loc_827FCC28;
loc_827FCBA4:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4920
	ctx.lr = 0x827FCBAC;
	sub_827F4920(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// li r4,32
	ctx.r4.s64 = 32;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x827a1ea0
	ctx.lr = 0x827FCBC8;
	sub_827A1EA0(ctx, base);
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4850
	ctx.lr = 0x827FCBD8;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,420(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 420);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827FCBFC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// bl 0x827f4850
	ctx.lr = 0x827FCC10;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827fcba4
	if (ctx.cr6.lt) goto loc_827FCBA4;
loc_827FCC28:
	// cmpwi cr6,r28,0
	ctx.cr6.Compare<i32>(ctx.r28.s32, 0, ctx.xer);
	// beq cr6,0x827fcd88
	if (ctx.cr6.eq) goto loc_827FCD88;
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x827fccd0
	if (!ctx.cr6.gt) goto loc_827FCCD0;
loc_827FCC40:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4920
	ctx.lr = 0x827FCC48;
	sub_827F4920(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,32
	ctx.r4.s64 = 32;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x827a1ea0
	ctx.lr = 0x827FCC64;
	sub_827A1EA0(ctx, base);
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4850
	ctx.lr = 0x827FCC74;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// clrlwi. r11,r30,31
	ctx.r11.u64 = ctx.r30.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bne 0x827fcc98
	if (!ctx.cr0.eq) goto loc_827FCC98;
	// lwz r11,428(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 428);
	// b 0x827fcc9c
	goto loc_827FCC9C;
loc_827FCC98:
	// lwz r11,432(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 432);
loc_827FCC9C:
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827FCCA4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x827fceb8
	if (ctx.cr6.lt) goto loc_827FCEB8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// bl 0x827f4850
	ctx.lr = 0x827FCCB8;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827fcc40
	if (ctx.cr6.lt) goto loc_827FCC40;
loc_827FCCD0:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4c68
	ctx.lr = 0x827FCCD8;
	sub_827F4C68(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// li r4,32
	ctx.r4.s64 = 32;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// addi r3,r1,208
	ctx.r3.s64 = ctx.r1.s64 + 208;
	// bl 0x827ea448
	ctx.lr = 0x827FCCF0;
	sub_827EA448(ctx, base);
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,1
	ctx.r6.s64 = 1;
	// lwz r5,128(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 128);
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4fa8
	ctx.lr = 0x827FCD08;
	sub_827F4FA8(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,1
	ctx.r5.s64 = 1;
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f50e0
	ctx.lr = 0x827FCD24;
	sub_827F50E0(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r5,132(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 132);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x827fcd88
	if (ctx.cr6.eq) goto loc_827FCD88;
	// rlwinm r11,r5,0,8,15
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0xFF0000;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// xori r30,r11,1
	ctx.r30.u64 = ctx.r11.u64 ^ 1;
	// cmpwi r30,0
	ctx.cr0.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// beq 0x827fcd68
	if (ctx.cr0.eq) goto loc_827FCD68;
	// mr r4,r5
	ctx.r4.u64 = ctx.r5.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4d28
	ctx.lr = 0x827FCD5C;
	sub_827F4D28(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r5,132(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 132);
loc_827FCD68:
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,1
	ctx.r7.s64 = 1;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4e28
	ctx.lr = 0x827FCD80;
	sub_827F4E28(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
loc_827FCD88:
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x827fce1c
	if (!ctx.cr6.gt) goto loc_827FCE1C;
loc_827FCD98:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4920
	ctx.lr = 0x827FCDA0;
	sub_827F4920(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// li r4,32
	ctx.r4.s64 = 32;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x827a1ea0
	ctx.lr = 0x827FCDBC;
	sub_827A1EA0(ctx, base);
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4850
	ctx.lr = 0x827FCDCC;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,424(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 424);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827FCDF0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// bl 0x827f4850
	ctx.lr = 0x827FCE04;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827fcd98
	if (ctx.cr6.lt) goto loc_827FCD98;
loc_827FCE1C:
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x827fceb4
	if (!ctx.cr6.gt) goto loc_827FCEB4;
loc_827FCE2C:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827f4920
	ctx.lr = 0x827FCE34;
	sub_827F4920(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// mr r7,r30
	ctx.r7.u64 = ctx.r30.u64;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// addi r5,r1,240
	ctx.r5.s64 = ctx.r1.s64 + 240;
	// li r4,31
	ctx.r4.s64 = 31;
	// addi r3,r1,209
	ctx.r3.s64 = ctx.r1.s64 + 209;
	// bl 0x827a1ea0
	ctx.lr = 0x827FCE54;
	sub_827A1EA0(ctx, base);
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// stb r23,208(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 208, ctx.r23.u8);
	// li r4,32
	ctx.r4.s64 = 32;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x827a1ea0
	ctx.lr = 0x827FCE6C;
	sub_827A1EA0(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,444(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 444);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x827FCE88;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// bl 0x827f4850
	ctx.lr = 0x827FCE9C;
	sub_827F4850(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt 0x827fceb8
	if (ctx.cr0.lt) goto loc_827FCEB8;
	// lwz r11,1812(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1812);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x827fce2c
	if (ctx.cr6.lt) goto loc_827FCE2C;
loc_827FCEB4:
	// li r3,0
	ctx.r3.s64 = 0;
loc_827FCEB8:
	// addi r1,r1,416
	ctx.r1.s64 = ctx.r1.s64 + 416;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828448F8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x82844900;
	__savegprlr_23(ctx, base);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,344(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 344);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8284491c
	if (ctx.cr6.eq) goto loc_8284491C;
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x82844c08
	goto loc_82844C08;
loc_8284491C:
	// li r24,0
	ctx.r24.s64 = 0;
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// mr r23,r24
	ctx.r23.u64 = ctx.r24.u64;
	// mr r25,r24
	ctx.r25.u64 = ctx.r24.u64;
	// mr r9,r24
	ctx.r9.u64 = ctx.r24.u64;
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_82844938:
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82844938
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82844938;
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// stw r24,536(r31)
	REX_STORE_U32(ctx.r31.u32 + 536, ctx.r24.u32);
	// stw r24,540(r31)
	REX_STORE_U32(ctx.r31.u32 + 540, ctx.r24.u32);
	// addi r9,r31,504
	ctx.r9.s64 = ctx.r31.s64 + 504;
	// mr r8,r24
	ctx.r8.u64 = ctx.r24.u64;
	// li r10,8
	ctx.r10.s64 = 8;
	// std r24,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r24.u64);
	// std r24,8(r11)
	REX_STORE_U64(ctx.r11.u32 + 8, ctx.r24.u64);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_82844968:
	// stw r8,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r8.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bdnz 0x82844968
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82844968;
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// mr r26,r24
	ctx.r26.u64 = ctx.r24.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x82844b08
	if (!ctx.cr6.gt) goto loc_82844B08;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r28,r24
	ctx.r28.u64 = ctx.r24.u64;
	// addi r27,r11,22064
	ctx.r27.s64 = ctx.r11.s64 + 22064;
loc_82844990:
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r10,16(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lwzx r30,r11,r28
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r28.u32);
	// lwz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm. r10,r11,0,26,26
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x20;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82844a68
	if (ctx.cr0.eq) goto loc_82844A68;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r4,108(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// lwz r11,112(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 112);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x828449CC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// lwz r4,108(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,116(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 116);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x828449E8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmplwi cr6,r29,11
	ctx.cr6.Compare<u32>(ctx.r29.u32, 11, ctx.xer);
	// beq cr6,0x82844a34
	if (ctx.cr6.eq) goto loc_82844A34;
	// cmplwi cr6,r29,13
	ctx.cr6.Compare<u32>(ctx.r29.u32, 13, ctx.xer);
	// bne cr6,0x82844af4
	if (!ctx.cr6.eq) goto loc_82844AF4;
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x82844af4
	if (!ctx.cr6.eq) goto loc_82844AF4;
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82844af4
	if (ctx.cr6.eq) goto loc_82844AF4;
	// cmpwi cr6,r25,0
	ctx.cr6.Compare<i32>(ctx.r25.s32, 0, ctx.xer);
	// bne cr6,0x82844af4
	if (!ctx.cr6.eq) goto loc_82844AF4;
	// li r5,4528
	ctx.r5.s64 = 4528;
	// lwz r4,96(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 96);
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82829748
	ctx.lr = 0x82844A28;
	sub_82829748(ctx, base);
	// li r25,1
	ctx.r25.s64 = 1;
	// li r23,1
	ctx.r23.s64 = 1;
	// b 0x82844af4
	goto loc_82844AF4;
loc_82844A34:
	// cmplwi cr6,r3,4
	ctx.cr6.Compare<u32>(ctx.r3.u32, 4, ctx.xer);
	// bge cr6,0x82844af4
	if (!ctx.cr6.lt) goto loc_82844AF4;
	// lwz r8,96(r30)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r30.u32 + 96);
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// lwz r10,16(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stwx r8,r11,r7
	REX_STORE_U32(ctx.r11.u32 + ctx.r7.u32, ctx.r8.u32);
	// rlwinm r11,r10,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// li r10,1
	ctx.r10.s64 = 1;
	// stwx r10,r11,r9
	REX_STORE_U32(ctx.r11.u32 + ctx.r9.u32, ctx.r10.u32);
	// b 0x82844af4
	goto loc_82844AF4;
loc_82844A68:
	// rlwinm. r10,r11,0,27,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x10;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82844af4
	if (ctx.cr0.eq) goto loc_82844AF4;
	// rlwinm. r11,r11,0,22,22
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x200;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x82844af4
	if (!ctx.cr0.eq) goto loc_82844AF4;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r4,108(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// lwz r11,112(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 112);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82844A90;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// lwz r4,108(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 108);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,116(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 116);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82844AAC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmplwi cr6,r29,6
	ctx.cr6.Compare<u32>(ctx.r29.u32, 6, ctx.xer);
	// beq cr6,0x82844acc
	if (ctx.cr6.eq) goto loc_82844ACC;
	// cmplwi cr6,r29,11
	ctx.cr6.Compare<u32>(ctx.r29.u32, 11, ctx.xer);
	// bne cr6,0x82844af4
	if (!ctx.cr6.eq) goto loc_82844AF4;
	// cmplwi cr6,r3,2
	ctx.cr6.Compare<u32>(ctx.r3.u32, 2, ctx.xer);
	// bge cr6,0x82844af4
	if (!ctx.cr6.lt) goto loc_82844AF4;
	// addi r10,r3,134
	ctx.r10.s64 = ctx.r3.s64 + 134;
	// b 0x82844ad8
	goto loc_82844AD8;
loc_82844ACC:
	// cmplwi cr6,r3,8
	ctx.cr6.Compare<u32>(ctx.r3.u32, 8, ctx.xer);
	// bge cr6,0x82844af4
	if (!ctx.cr6.lt) goto loc_82844AF4;
	// addi r10,r3,126
	ctx.r10.s64 = ctx.r3.s64 + 126;
loc_82844AD8:
	// rlwinm r10,r10,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lwzx r9,r10,r31
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r31.u32);
	// cmplw cr6,r9,r11
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x82844af4
	if (!ctx.cr6.lt) goto loc_82844AF4;
	// stwx r11,r10,r31
	REX_STORE_U32(ctx.r10.u32 + ctx.r31.u32, ctx.r11.u32);
loc_82844AF4:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// addi r26,r26,1
	ctx.r26.s64 = ctx.r26.s64 + 1;
	// addi r28,r28,4
	ctx.r28.s64 = ctx.r28.s64 + 4;
	// cmplw cr6,r26,r11
	ctx.cr6.Compare<u32>(ctx.r26.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x82844990
	if (ctx.cr6.lt) goto loc_82844990;
loc_82844B08:
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r27,r24
	ctx.r27.u64 = ctx.r24.u64;
	// addi r29,r11,22024
	ctx.r29.s64 = ctx.r11.s64 + 22024;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// li r26,1
	ctx.r26.s64 = 1;
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
	// addi r28,r11,21960
	ctx.r28.s64 = ctx.r11.s64 + 21960;
loc_82844B24:
	// rlwinm r11,r30,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// mr r9,r24
	ctx.r9.u64 = ctx.r24.u64;
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// li r11,4
	ctx.r11.s64 = 4;
loc_82844B38:
	// lwz r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addic. r11,r11,-1
	ctx.xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// cntlzw r8,r8
	ctx.r8.u64 = ctx.r8.u32 == 0 ? 32 : __builtin_clz(ctx.r8.u32);
	// rlwinm r8,r8,27,31,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 27) & 0x1;
	// xori r8,r8,1
	ctx.r8.u64 = ctx.r8.u64 ^ 1;
	// add r9,r8,r9
	ctx.r9.u64 = ctx.r8.u64 + ctx.r9.u64;
	// bne 0x82844b38
	if (!ctx.cr0.eq) goto loc_82844B38;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x82844bc8
	if (!ctx.cr6.eq) goto loc_82844BC8;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x82844b80
	if (!ctx.cr6.eq) goto loc_82844B80;
	// li r5,4530
	ctx.r5.s64 = 4530;
	// lwz r4,80(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82829748
	ctx.lr = 0x82844B7C;
	sub_82829748(ctx, base);
	// li r23,1
	ctx.r23.s64 = 1;
loc_82844B80:
	// li r27,1
	ctx.r27.s64 = 1;
loc_82844B84:
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplwi cr6,r30,4
	ctx.cr6.Compare<u32>(ctx.r30.u32, 4, ctx.xer);
	// blt cr6,0x82844b24
	if (ctx.cr6.lt) goto loc_82844B24;
	// cmpwi cr6,r26,0
	ctx.cr6.Compare<i32>(ctx.r26.s32, 0, ctx.xer);
	// bne cr6,0x82844bb4
	if (!ctx.cr6.eq) goto loc_82844BB4;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// li r5,4538
	ctx.r5.s64 = 4538;
	// addi r6,r11,21900
	ctx.r6.s64 = ctx.r11.s64 + 21900;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82829748
	ctx.lr = 0x82844BB0;
	sub_82829748(ctx, base);
	// li r23,1
	ctx.r23.s64 = 1;
loc_82844BB4:
	// cmpwi cr6,r23,0
	ctx.cr6.Compare<i32>(ctx.r23.s32, 0, ctx.xer);
	// beq cr6,0x82844c04
	if (ctx.cr6.eq) goto loc_82844C04;
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// ori r3,r3,16389
	ctx.r3.u64 = ctx.r3.u64 | 16389;
	// b 0x82844c08
	goto loc_82844C08;
loc_82844BC8:
	// cmplwi cr6,r9,4
	ctx.cr6.Compare<u32>(ctx.r9.u32, 4, ctx.xer);
	// beq cr6,0x82844bf4
	if (ctx.cr6.eq) goto loc_82844BF4;
	// rlwinm r11,r30,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// mr r7,r30
	ctx.r7.u64 = ctx.r30.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// li r5,4529
	ctx.r5.s64 = 4529;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwzx r4,r11,r10
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// bl 0x82829748
	ctx.lr = 0x82844BF0;
	sub_82829748(ctx, base);
	// li r23,1
	ctx.r23.s64 = 1;
loc_82844BF4:
	// cmpwi cr6,r27,0
	ctx.cr6.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// beq cr6,0x82844b84
	if (ctx.cr6.eq) goto loc_82844B84;
	// mr r26,r24
	ctx.r26.u64 = ctx.r24.u64;
	// b 0x82844b84
	goto loc_82844B84;
loc_82844C04:
	// mr r3,r24
	ctx.r3.u64 = ctx.r24.u64;
loc_82844C08:
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8285E668) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x8285E670;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// rlwinm r10,r4,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r11,r6,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r28,r8
	ctx.r28.u64 = ctx.r8.u64;
	// add r31,r10,r3
	ctx.r31.u64 = ctx.r10.u64 + ctx.r3.u64;
	// add r30,r11,r5
	ctx.r30.u64 = ctx.r11.u64 + ctx.r5.u64;
	// mr r29,r7
	ctx.r29.u64 = ctx.r7.u64;
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// ble cr6,0x8285e6b8
	if (!ctx.cr6.gt) goto loc_8285E6B8;
loc_8285E694:
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// bl 0x82a02e70
	ctx.lr = 0x8285E6AC;
	sub_82A02E70(ctx, base);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// bgt cr6,0x8285e694
	if (ctx.cr6.gt) goto loc_8285E694;
loc_8285E6B8:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82861C58) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x82861C60;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r28,36(r31)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
loc_82861C6C:
	// lwz r11,100(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 100);
	// lwz r9,52(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
	// lwz r10,108(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 108);
	// subf r9,r11,r9
	ctx.r9.u64 = ctx.r9.u64 - ctx.r11.u64;
	// subf. r26,r10,r9
	ctx.r26.u64 = ctx.r9.u64 - ctx.r10.u64;
	ctx.cr0.Compare<i32>(ctx.r26.s32, 0, ctx.xer);
	// bne 0x82861c9c
	if (!ctx.cr0.eq) goto loc_82861C9C;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82861cac
	if (!ctx.cr6.eq) goto loc_82861CAC;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x82861cac
	if (!ctx.cr6.eq) goto loc_82861CAC;
	// mr r26,r28
	ctx.r26.u64 = ctx.r28.u64;
	// b 0x82861d60
	goto loc_82861D60;
loc_82861C9C:
	// cmpwi cr6,r26,-1
	ctx.cr6.Compare<i32>(ctx.r26.s32, -1, ctx.xer);
	// bne cr6,0x82861cac
	if (!ctx.cr6.eq) goto loc_82861CAC;
	// li r26,-2
	ctx.r26.s64 = -2;
	// b 0x82861d60
	goto loc_82861D60;
loc_82861CAC:
	// lwz r10,36(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// add r10,r28,r10
	ctx.r10.u64 = ctx.r28.u64 + ctx.r10.u64;
	// addi r10,r10,-262
	ctx.r10.s64 = ctx.r10.s64 + -262;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// blt cr6,0x82861d60
	if (ctx.cr6.lt) goto loc_82861D60;
	// lwz r3,48(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// add r4,r3,r28
	ctx.r4.u64 = ctx.r3.u64 + ctx.r28.u64;
	// bl 0x82a02e70
	ctx.lr = 0x82861CD0;
	sub_82A02E70(ctx, base);
	// lwz r9,100(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 100);
	// lwz r8,104(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 104);
	// subf r9,r28,r9
	ctx.r9.u64 = ctx.r9.u64 - ctx.r28.u64;
	// lwz r7,84(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// lwz r11,68(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 68);
	// subf r8,r28,r8
	ctx.r8.u64 = ctx.r8.u64 - ctx.r28.u64;
	// subf r7,r28,r7
	ctx.r7.u64 = ctx.r7.u64 - ctx.r28.u64;
	// lwz r10,60(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// stw r9,100(r31)
	REX_STORE_U32(ctx.r31.u32 + 100, ctx.r9.u32);
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// stw r8,104(r31)
	REX_STORE_U32(ctx.r31.u32 + 104, ctx.r8.u32);
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// stw r7,84(r31)
	REX_STORE_U32(ctx.r31.u32 + 84, ctx.r7.u32);
loc_82861D04:
	// addi r10,r10,-2
	ctx.r10.s64 = ctx.r10.s64 + -2;
	// lhz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r10.u32 + 0);
	// cmplw cr6,r9,r28
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r28.u32, ctx.xer);
	// subf r9,r28,r9
	ctx.r9.u64 = ctx.r9.u64 - ctx.r28.u64;
	// bge cr6,0x82861d1c
	if (!ctx.cr6.lt) goto loc_82861D1C;
	// li r9,0
	ctx.r9.s64 = 0;
loc_82861D1C:
	// addic. r11,r11,-1
	ctx.xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// sth r9,0(r10)
	REX_STORE_U16(ctx.r10.u32 + 0, ctx.r9.u16);
	// bne 0x82861d04
	if (!ctx.cr0.eq) goto loc_82861D04;
	// lwz r11,56(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 56);
	// rlwinm r10,r28,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 1) & 0xFFFFFFFE;
	// mr r9,r28
	ctx.r9.u64 = ctx.r28.u64;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
loc_82861D38:
	// addi r11,r11,-2
	ctx.r11.s64 = ctx.r11.s64 + -2;
	// lhz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// cmplw cr6,r10,r28
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r28.u32, ctx.xer);
	// subf r10,r28,r10
	ctx.r10.u64 = ctx.r10.u64 - ctx.r28.u64;
	// bge cr6,0x82861d50
	if (!ctx.cr6.lt) goto loc_82861D50;
	// li r10,0
	ctx.r10.s64 = 0;
loc_82861D50:
	// addic. r9,r9,-1
	ctx.xer.ca = ctx.r9.u32 > 0;
	ctx.r9.s64 = ctx.r9.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// sth r10,0(r11)
	REX_STORE_U16(ctx.r11.u32 + 0, ctx.r10.u16);
	// bne 0x82861d38
	if (!ctx.cr0.eq) goto loc_82861D38;
	// add r26,r26,r28
	ctx.r26.u64 = ctx.r26.u64 + ctx.r28.u64;
loc_82861D60:
	// lwz r30,0(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82861e5c
	if (ctx.cr6.eq) goto loc_82861E5C;
	// lwz r10,100(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 100);
	// lwz r11,108(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 108);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,48(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// add r27,r11,r10
	ctx.r27.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// mr r29,r11
	ctx.r29.u64 = ctx.r11.u64;
	// cmplw cr6,r29,r26
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r26.u32, ctx.xer);
	// ble cr6,0x82861d98
	if (!ctx.cr6.gt) goto loc_82861D98;
	// mr r29,r26
	ctx.r29.u64 = ctx.r26.u64;
loc_82861D98:
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x82861da8
	if (!ctx.cr6.eq) goto loc_82861DA8;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x82861e00
	goto loc_82861E00;
loc_82861DA8:
	// subf r11,r29,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r29.u64;
	// lwz r10,28(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
	// stw r11,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r11.u32);
	// lwz r11,24(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 24);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x82861dd4
	if (!ctx.cr6.eq) goto loc_82861DD4;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// lwz r4,0(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r3,48(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 48);
	// bl 0x82873e88
	ctx.lr = 0x82861DD0;
	sub_82873E88(ctx, base);
	// stw r3,48(r30)
	REX_STORE_U32(ctx.r30.u32 + 48, ctx.r3.u32);
loc_82861DD4:
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// lwz r4,0(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x82a02e70
	ctx.lr = 0x82861DE4;
	sub_82A02E70(ctx, base);
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// add r10,r10,r29
	ctx.r10.u64 = ctx.r10.u64 + ctx.r29.u64;
	// stw r10,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r10.u32);
	// lwz r10,8(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// add r10,r29,r10
	ctx.r10.u64 = ctx.r29.u64 + ctx.r10.u64;
	// stw r10,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r10.u32);
loc_82861E00:
	// lwz r10,108(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 108);
	// add r9,r10,r11
	ctx.r9.u64 = ctx.r10.u64 + ctx.r11.u64;
	// cmplwi cr6,r9,3
	ctx.cr6.Compare<u32>(ctx.r9.u32, 3, ctx.xer);
	// stw r9,108(r31)
	REX_STORE_U32(ctx.r31.u32 + 108, ctx.r9.u32);
	// blt cr6,0x82861e44
	if (ctx.cr6.lt) goto loc_82861E44;
	// lwz r10,48(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// lwz r11,100(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 100);
	// lwz r8,80(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r7,76(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 76);
	// lbz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// stw r10,64(r31)
	REX_STORE_U32(ctx.r31.u32 + 64, ctx.r10.u32);
	// lbz r11,1(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 1);
	// slw r8,r10,r8
	ctx.r8.u64 = ctx.r8.u8 & 0x20 ? 0 : (ctx.r10.u32 << (ctx.r8.u8 & 0x3F));
	// xor r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 ^ ctx.r11.u64;
	// and r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 & ctx.r7.u64;
	// stw r11,64(r31)
	REX_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
loc_82861E44:
	// cmplwi cr6,r9,262
	ctx.cr6.Compare<u32>(ctx.r9.u32, 262, ctx.xer);
	// bge cr6,0x82861e5c
	if (!ctx.cr6.lt) goto loc_82861E5C;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82861c6c
	if (!ctx.cr6.eq) goto loc_82861C6C;
loc_82861E5C:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8286F750) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de0
	ctx.lr = 0x8286F758;
	__savegprlr_22(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// mr r22,r4
	ctx.r22.u64 = ctx.r4.u64;
	// lwz r30,372(r29)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r29.u32 + 372);
	// stw r29,32(r30)
	REX_STORE_U32(ctx.r30.u32 + 32, ctx.r29.u32);
	// stw r22,12(r30)
	REX_STORE_U32(ctx.r30.u32 + 12, ctx.r22.u32);
	// lwz r11,324(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 324);
	// lwz r10,332(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 332);
	// cntlzw r9,r11
	ctx.r9.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// rlwinm r24,r9,27,31,31
	ctx.r24.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 27) & 0x1;
	// bne cr6,0x8286f7b0
	if (!ctx.cr6.eq) goto loc_8286F7B0;
	// cmpwi cr6,r24,0
	ctx.cr6.Compare<i32>(ctx.r24.s32, 0, ctx.xer);
	// beq cr6,0x8286f7a0
	if (ctx.cr6.eq) goto loc_8286F7A0;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// addi r8,r11,-4872
	ctx.r8.s64 = ctx.r11.s64 + -4872;
	// stw r8,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r8.u32);
	// b 0x8286f800
	goto loc_8286F800;
loc_8286F7A0:
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// addi r7,r11,-4384
	ctx.r7.s64 = ctx.r11.s64 + -4384;
	// stw r7,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r7.u32);
	// b 0x8286f800
	goto loc_8286F800;
loc_8286F7B0:
	// cmpwi cr6,r24,0
	ctx.cr6.Compare<i32>(ctx.r24.s32, 0, ctx.xer);
	// beq cr6,0x8286f7c8
	if (ctx.cr6.eq) goto loc_8286F7C8;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// addi r6,r11,-3704
	ctx.r6.s64 = ctx.r11.s64 + -3704;
	// stw r6,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r6.u32);
	// b 0x8286f800
	goto loc_8286F800;
loc_8286F7C8:
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// lwz r4,64(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 64);
	// addi r5,r11,-3448
	ctx.r5.s64 = ctx.r11.s64 + -3448;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// stw r5,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r5.u32);
	// bne cr6,0x8286f800
	if (!ctx.cr6.eq) goto loc_8286F800;
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// li r5,1000
	ctx.r5.s64 = 1000;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8286F7FC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,64(r30)
	REX_STORE_U32(ctx.r30.u32 + 64, ctx.r3.u32);
loc_8286F800:
	// cmpwi cr6,r22,0
	ctx.cr6.Compare<i32>(ctx.r22.s32, 0, ctx.xer);
	// beq cr6,0x8286f818
	if (ctx.cr6.eq) goto loc_8286F818;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// addi r9,r11,-2472
	ctx.r9.s64 = ctx.r11.s64 + -2472;
	// stw r9,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r9.u32);
	// b 0x8286f824
	goto loc_8286F824;
loc_8286F818:
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// addi r8,r11,-2608
	ctx.r8.s64 = ctx.r11.s64 + -2608;
	// stw r8,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r8.u32);
loc_8286F824:
	// lwz r7,252(r29)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r29.u32 + 252);
	// li r25,0
	ctx.r25.s64 = 0;
	// mr r26,r25
	ctx.r26.u64 = ctx.r25.u64;
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// ble cr6,0x8286f928
	if (!ctx.cr6.gt) goto loc_8286F928;
	// addi r27,r30,36
	ctx.r27.s64 = ctx.r30.s64 + 36;
	// addi r28,r29,256
	ctx.r28.s64 = ctx.r29.s64 + 256;
	// li r23,50
	ctx.r23.s64 = 50;
loc_8286F844:
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// cmpwi cr6,r24,0
	ctx.cr6.Compare<i32>(ctx.r24.s32, 0, ctx.xer);
	// stw r25,0(r27)
	REX_STORE_U32(ctx.r27.u32 + 0, ctx.r25.u32);
	// beq cr6,0x8286f868
	if (ctx.cr6.eq) goto loc_8286F868;
	// lwz r6,332(r29)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r29.u32 + 332);
	// cmpwi cr6,r6,0
	ctx.cr6.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// bne cr6,0x8286f910
	if (!ctx.cr6.eq) goto loc_8286F910;
	// lwz r31,20(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// b 0x8286f870
	goto loc_8286F870;
loc_8286F868:
	// lwz r31,24(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// stw r31,52(r30)
	REX_STORE_U32(ctx.r30.u32 + 52, ctx.r31.u32);
loc_8286F870:
	// cmpwi cr6,r22,0
	ctx.cr6.Compare<i32>(ctx.r22.s32, 0, ctx.xer);
	// beq cr6,0x8286f8f4
	if (ctx.cr6.eq) goto loc_8286F8F4;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// blt cr6,0x8286f888
	if (ctx.cr6.lt) goto loc_8286F888;
	// cmpwi cr6,r31,4
	ctx.cr6.Compare<i32>(ctx.r31.s32, 4, ctx.xer);
	// blt cr6,0x8286f8ac
	if (ctx.cr6.lt) goto loc_8286F8AC;
loc_8286F888:
	// lwz r5,0(r29)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stw r23,20(r5)
	REX_STORE_U32(ctx.r5.u32 + 20, ctx.r23.u32);
	// lwz r4,0(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// stw r31,24(r4)
	REX_STORE_U32(ctx.r4.u32 + 24, ctx.r31.u32);
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8286F8AC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_8286F8AC:
	// addi r9,r31,23
	ctx.r9.s64 = ctx.r31.s64 + 23;
	// rlwinm r31,r9,2,0,29
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r8,r31,r30
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r30.u32);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x8286f8e0
	if (!ctx.cr6.eq) goto loc_8286F8E0;
	// lwz r7,4(r29)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// li r5,1028
	ctx.r5.s64 = 1028;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r6,0(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x8286F8DC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stwx r3,r31,r30
	REX_STORE_U32(ctx.r31.u32 + ctx.r30.u32, ctx.r3.u32);
loc_8286F8E0:
	// li r5,1028
	ctx.r5.s64 = 1028;
	// lwzx r3,r31,r30
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r30.u32);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82a03370
	ctx.lr = 0x8286F8F0;
	sub_82A03370(ctx, base);
	// b 0x8286f910
	goto loc_8286F910;
loc_8286F8F4:
	// addi r4,r31,19
	ctx.r4.s64 = ctx.r31.s64 + 19;
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// rlwinm r11,r4,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r4,r24
	ctx.r4.u64 = ctx.r24.u64;
	// add r6,r11,r30
	ctx.r6.u64 = ctx.r11.u64 + ctx.r30.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8286d578
	ctx.lr = 0x8286F910;
	sub_8286D578(ctx, base);
loc_8286F910:
	// lwz r3,252(r29)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 252);
	// addi r26,r26,1
	ctx.r26.s64 = ctx.r26.s64 + 1;
	// addi r28,r28,4
	ctx.r28.s64 = ctx.r28.s64 + 4;
	// addi r27,r27,4
	ctx.r27.s64 = ctx.r27.s64 + 4;
	// cmpw cr6,r26,r3
	ctx.cr6.Compare<i32>(ctx.r26.s32, ctx.r3.s32, ctx.xer);
	// blt cr6,0x8286f844
	if (ctx.cr6.lt) goto loc_8286F844;
loc_8286F928:
	// stw r25,56(r30)
	REX_STORE_U32(ctx.r30.u32 + 56, ctx.r25.u32);
	// stw r25,60(r30)
	REX_STORE_U32(ctx.r30.u32 + 60, ctx.r25.u32);
	// stw r25,24(r30)
	REX_STORE_U32(ctx.r30.u32 + 24, ctx.r25.u32);
	// stw r25,28(r30)
	REX_STORE_U32(ctx.r30.u32 + 28, ctx.r25.u32);
	// lwz r11,200(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 200);
	// stw r25,72(r30)
	REX_STORE_U32(ctx.r30.u32 + 72, ctx.r25.u32);
	// stw r11,68(r30)
	REX_STORE_U32(ctx.r30.u32 + 68, ctx.r11.u32);
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e30
	__restgprlr_22(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82880BA0) {
	REX_FUNC_PROLOGUE();
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lwz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_TAIL_INDIRECT_FUNC(ctx.ctr.u32);
}

DEFINE_REX_FUNC(sub_82881668) {
	REX_FUNC_PROLOGUE();
	// cmplwi cr6,r4,3
	ctx.cr6.Compare<u32>(ctx.r4.u32, 3, ctx.xer);
	// bne cr6,0x828816b8
	if (!ctx.cr6.eq) goto loc_828816B8;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// bge cr6,0x82881684
	if (!ctx.cr6.lt) goto loc_82881684;
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// ori r3,r3,16389
	ctx.r3.u64 = ctx.r3.u64 | 16389;
	// blr 
	return;
loc_82881684:
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// li r10,0
	ctx.r10.s64 = 0;
	// lwz r11,4(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// cmplwi r9,0
	ctx.cr0.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq 0x828816b8
	if (ctx.cr0.eq) goto loc_828816B8;
loc_82881698:
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// clrlwi r8,r8,20
	ctx.r8.u64 = ctx.r8.u32 & 0xFFF;
	// cmplw cr6,r8,r5
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r5.u32, ctx.xer);
	// beq cr6,0x828816c0
	if (ctx.cr6.eq) goto loc_828816C0;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// blt cr6,0x82881698
	if (ctx.cr6.lt) goto loc_82881698;
loc_828816B8:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
loc_828816C0:
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// li r3,0
	ctx.r3.s64 = 0;
	// rlwinm r10,r11,24,24,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 24) & 0xF0;
	// rlwinm r11,r11,16,28,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xF;
	// or r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 | ctx.r11.u64;
	// stb r11,0(r6)
	REX_STORE_U8(ctx.r6.u32 + 0, ctx.r11.u8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82884338) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82884340;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r4,r11,21668
	ctx.r4.s64 = ctx.r11.s64 + 21668;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82882d40
	ctx.lr = 0x8288435C;
	sub_82882D40(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r29,r11,-15424
	ctx.r29.s64 = ctx.r11.s64 + -15424;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x82883750
	ctx.lr = 0x82884370;
	sub_82883750(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r28,r11,-21936
	ctx.r28.s64 = ctx.r11.s64 + -21936;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x82882d40
	ctx.lr = 0x82884384;
	sub_82882D40(ctx, base);
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,0(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// addi r4,r11,21648
	ctx.r4.s64 = ctx.r11.s64 + 21648;
	// bl 0x82882d40
	ctx.lr = 0x82884398;
	sub_82882D40(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x82883750
	ctx.lr = 0x828843A4;
	sub_82883750(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x82882d40
	ctx.lr = 0x828843B0;
	sub_82882D40(ctx, base);
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,21636
	ctx.r4.s64 = ctx.r11.s64 + 21636;
	// bl 0x82882d40
	ctx.lr = 0x828843C0;
	sub_82882D40(ctx, base);
	// lwz r5,4(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// lwz r3,4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// addi r4,r30,8
	ctx.r4.s64 = ctx.r30.s64 + 8;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x828843D8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bge 0x828843f0
	if (!ctx.cr0.lt) goto loc_828843F0;
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x828843f0
	if (ctx.cr6.lt) goto loc_828843F0;
	// stw r3,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r3.u32);
loc_828843F0:
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r11,21632
	ctx.r4.s64 = ctx.r11.s64 + 21632;
	// bl 0x82882d40
	ctx.lr = 0x82884400;
	sub_82882D40(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x82883750
	ctx.lr = 0x8288440C;
	sub_82883750(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x82882d40
	ctx.lr = 0x82884418;
	sub_82882D40(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8288B5F8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x8288B600;
	__savegprlr_14(ctx, base);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r15,r4
	ctx.r15.u64 = ctx.r4.u64;
	// stw r7,292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 292, ctx.r7.u32);
	// mr r17,r3
	ctx.r17.u64 = ctx.r3.u64;
	// mr r16,r6
	ctx.r16.u64 = ctx.r6.u64;
	// mullw r19,r15,r5
	ctx.r19.s64 = static_cast<i64>(ctx.r15.s32) * static_cast<i64>(ctx.r5.s32);
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// ble cr6,0x8288b7c8
	if (!ctx.cr6.gt) goto loc_8288B7C8;
	// li r18,0
	ctx.r18.s64 = 0;
	// mr r14,r5
	ctx.r14.u64 = ctx.r5.u64;
loc_8288B628:
	// li r25,0
	ctx.r25.s64 = 0;
	// li r24,0
	ctx.r24.s64 = 0;
	// li r22,0
	ctx.r22.s64 = 0;
	// cmpwi cr6,r17,0
	ctx.cr6.Compare<i32>(ctx.r17.s32, 0, ctx.xer);
	// ble cr6,0x8288b7bc
	if (!ctx.cr6.gt) goto loc_8288B7BC;
	// rlwinm r21,r19,2,0,29
	ctx.r21.u64 = __builtin_rotateleft64(ctx.r19.u32 | (ctx.r19.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r20,r15,-4
	ctx.r20.s64 = ctx.r15.s64 + -4;
loc_8288B644:
	// mullw r11,r22,r19
	ctx.r11.s64 = static_cast<i64>(ctx.r22.s32) * static_cast<i64>(ctx.r19.s32);
	// add r11,r11,r18
	ctx.r11.u64 = ctx.r11.u64 + ctx.r18.u64;
	// cmpwi cr6,r22,0
	ctx.cr6.Compare<i32>(ctx.r22.s32, 0, ctx.xer);
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r31,r11,r16
	ctx.r31.u64 = ctx.r11.u64 + ctx.r16.u64;
	// add r30,r21,r31
	ctx.r30.u64 = ctx.r21.u64 + ctx.r31.u64;
	// add r29,r21,r30
	ctx.r29.u64 = ctx.r21.u64 + ctx.r30.u64;
	// add r28,r21,r29
	ctx.r28.u64 = ctx.r21.u64 + ctx.r29.u64;
	// beq cr6,0x8288b674
	if (ctx.cr6.eq) goto loc_8288B674;
	// rlwinm r11,r19,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r19.u32 | (ctx.r19.u64 << 32), 3) & 0xFFFFFFF8;
	// subf r25,r11,r31
	ctx.r25.u64 = ctx.r31.u64 - ctx.r11.u64;
	// add r24,r21,r25
	ctx.r24.u64 = ctx.r21.u64 + ctx.r25.u64;
loc_8288B674:
	// lwz r11,292(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 292);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8288b694
	if (ctx.cr6.eq) goto loc_8288B694;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82889c98
	ctx.lr = 0x8288B694;
	sub_82889C98(ctx, base);
loc_8288B694:
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828f3e38
	ctx.lr = 0x8288B6A8;
	sub_828F3E38(ctx, base);
	// cmpwi cr6,r22,0
	ctx.cr6.Compare<i32>(ctx.r22.s32, 0, ctx.xer);
	// beq cr6,0x8288b6c4
	if (ctx.cr6.eq) goto loc_8288B6C4;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// mr r4,r24
	ctx.r4.u64 = ctx.r24.u64;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x828f4220
	ctx.lr = 0x8288B6C4;
	sub_828F4220(ctx, base);
loc_8288B6C4:
	// addi r25,r25,8
	ctx.r25.s64 = ctx.r25.s64 + 8;
	// addi r24,r24,8
	ctx.r24.s64 = ctx.r24.s64 + 8;
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// addi r30,r30,16
	ctx.r30.s64 = ctx.r30.s64 + 16;
	// addi r29,r29,16
	ctx.r29.s64 = ctx.r29.s64 + 16;
	// addi r28,r28,16
	ctx.r28.s64 = ctx.r28.s64 + 16;
	// cmpwi cr6,r20,0
	ctx.cr6.Compare<i32>(ctx.r20.s32, 0, ctx.xer);
	// ble cr6,0x8288b794
	if (!ctx.cr6.gt) goto loc_8288B794;
	// addi r11,r20,-1
	ctx.r11.s64 = ctx.r20.s64 + -1;
	// addi r27,r31,-8
	ctx.r27.s64 = ctx.r31.s64 + -8;
	// rlwinm r11,r11,30,2,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 30) & 0x3FFFFFFF;
	// addi r26,r30,-8
	ctx.r26.s64 = ctx.r30.s64 + -8;
	// addi r23,r11,1
	ctx.r23.s64 = ctx.r11.s64 + 1;
loc_8288B6F8:
	// lwz r11,292(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 292);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8288b718
	if (ctx.cr6.eq) goto loc_8288B718;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82889c98
	ctx.lr = 0x8288B718;
	sub_82889C98(ctx, base);
loc_8288B718:
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828f3e38
	ctx.lr = 0x8288B72C;
	sub_828F3E38(ctx, base);
	// cmpwi cr6,r22,0
	ctx.cr6.Compare<i32>(ctx.r22.s32, 0, ctx.xer);
	// bne cr6,0x8288b740
	if (!ctx.cr6.eq) goto loc_8288B740;
	// mr r4,r26
	ctx.r4.u64 = ctx.r26.u64;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// b 0x8288b768
	goto loc_8288B768;
loc_8288B740:
	// mr r6,r26
	ctx.r6.u64 = ctx.r26.u64;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// mr r4,r24
	ctx.r4.u64 = ctx.r24.u64;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x828f47f8
	ctx.lr = 0x8288B754;
	sub_828F47F8(ctx, base);
	// addi r11,r17,-4
	ctx.r11.s64 = ctx.r17.s64 + -4;
	// cmpw cr6,r22,r11
	ctx.cr6.Compare<i32>(ctx.r22.s32, ctx.r11.s32, ctx.xer);
	// bne cr6,0x8288b76c
	if (!ctx.cr6.eq) goto loc_8288B76C;
	// addi r4,r28,-8
	ctx.r4.s64 = ctx.r28.s64 + -8;
	// addi r3,r29,-8
	ctx.r3.s64 = ctx.r29.s64 + -8;
loc_8288B768:
	// bl 0x828f4190
	ctx.lr = 0x8288B76C;
	sub_828F4190(ctx, base);
loc_8288B76C:
	// addic. r23,r23,-1
	ctx.xer.ca = ctx.r23.u32 > 0;
	ctx.r23.s64 = ctx.r23.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r23.s32, 0, ctx.xer);
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// addi r27,r27,16
	ctx.r27.s64 = ctx.r27.s64 + 16;
	// addi r30,r30,16
	ctx.r30.s64 = ctx.r30.s64 + 16;
	// addi r26,r26,16
	ctx.r26.s64 = ctx.r26.s64 + 16;
	// addi r29,r29,16
	ctx.r29.s64 = ctx.r29.s64 + 16;
	// addi r28,r28,16
	ctx.r28.s64 = ctx.r28.s64 + 16;
	// addi r25,r25,16
	ctx.r25.s64 = ctx.r25.s64 + 16;
	// addi r24,r24,16
	ctx.r24.s64 = ctx.r24.s64 + 16;
	// bne 0x8288b6f8
	if (!ctx.cr0.eq) goto loc_8288B6F8;
loc_8288B794:
	// cmpwi cr6,r22,0
	ctx.cr6.Compare<i32>(ctx.r22.s32, 0, ctx.xer);
	// beq cr6,0x8288b7b0
	if (ctx.cr6.eq) goto loc_8288B7B0;
	// addi r6,r30,-8
	ctx.r6.s64 = ctx.r30.s64 + -8;
	// addi r5,r31,-8
	ctx.r5.s64 = ctx.r31.s64 + -8;
	// mr r4,r24
	ctx.r4.u64 = ctx.r24.u64;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x828f4220
	ctx.lr = 0x8288B7B0;
	sub_828F4220(ctx, base);
loc_8288B7B0:
	// addi r22,r22,4
	ctx.r22.s64 = ctx.r22.s64 + 4;
	// cmpw cr6,r22,r17
	ctx.cr6.Compare<i32>(ctx.r22.s32, ctx.r17.s32, ctx.xer);
	// blt cr6,0x8288b644
	if (ctx.cr6.lt) goto loc_8288B644;
loc_8288B7BC:
	// addic. r14,r14,-1
	ctx.xer.ca = ctx.r14.u32 > 0;
	ctx.r14.s64 = ctx.r14.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r14.s32, 0, ctx.xer);
	// add r18,r18,r15
	ctx.r18.u64 = ctx.r18.u64 + ctx.r15.u64;
	// bne 0x8288b628
	if (!ctx.cr0.eq) goto loc_8288B628;
loc_8288B7C8:
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828984F8) {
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
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8289853c
	if (ctx.cr6.eq) goto loc_8289853C;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,268
	ctx.r7.s64 = 268;
	// addi r6,r11,29536
	ctx.r6.s64 = ctx.r11.s64 + 29536;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r5,r11,29500
	ctx.r5.s64 = ctx.r11.s64 + 29500;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r4,r11,20808
	ctx.r4.s64 = ctx.r11.s64 + 20808;
	// bl 0x82892670
	ctx.lr = 0x82898534;
	sub_82892670(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x82898540
	goto loc_82898540;
loc_8289853C:
	// li r3,32
	ctx.r3.s64 = 32;
loc_82898540:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8289AB98) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x8289ABA0;
	__savegprlr_25(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r28,r11,20808
	ctx.r28.s64 = ctx.r11.s64 + 20808;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r25,r6
	ctx.r25.u64 = ctx.r6.u64;
	// rlwinm r26,r30,30,2,31
	ctx.r26.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 30) & 0x3FFFFFFF;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// addi r27,r11,31008
	ctx.r27.s64 = ctx.r11.s64 + 31008;
	// bne cr6,0x8289abec
	if (!ctx.cr6.eq) goto loc_8289ABEC;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,493
	ctx.r7.s64 = 493;
	// addi r5,r11,30992
	ctx.r5.s64 = ctx.r11.s64 + 30992;
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x8289ABEC;
	sub_82892670(ctx, base);
loc_8289ABEC:
	// mr r5,r26
	ctx.r5.u64 = ctx.r26.u64;
	// lwz r3,24(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x828fe788
	ctx.lr = 0x8289ABFC;
	sub_828FE788(ctx, base);
	// mr. r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8289ac1c
	if (ctx.cr0.eq) goto loc_8289AC1C;
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// stw r10,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r10.u32);
	// stw r9,0(r25)
	REX_STORE_U32(ctx.r25.u32 + 0, ctx.r9.u32);
	// b 0x8289acac
	goto loc_8289ACAC;
loc_8289AC1C:
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8289a8b0
	ctx.lr = 0x8289AC2C;
	sub_8289A8B0(ctx, base);
	// mr. r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// bne 0x8289ac58
	if (!ctx.cr0.eq) goto loc_8289AC58;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,521
	ctx.r7.s64 = 521;
	// addi r5,r11,31176
	ctx.r5.s64 = ctx.r11.s64 + 31176;
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x8289AC50;
	sub_82892670(ctx, base);
	// li r3,16
	ctx.r3.s64 = 16;
	// b 0x8289acb0
	goto loc_8289ACB0;
loc_8289AC58:
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// lwz r4,0(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r3,20(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// bl 0x828fe2f0
	ctx.lr = 0x8289AC68;
	sub_828FE2F0(ctx, base);
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// lwz r5,8(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// lwz r4,4(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// lwz r3,24(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// bl 0x828fe6c8
	ctx.lr = 0x8289AC7C;
	sub_828FE6C8(ctx, base);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bgt cr6,0x8289aca4
	if (ctx.cr6.gt) goto loc_8289ACA4;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,535
	ctx.r7.s64 = 535;
	// addi r5,r11,31260
	ctx.r5.s64 = ctx.r11.s64 + 31260;
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x8289ACA4;
	sub_82892670(ctx, base);
loc_8289ACA4:
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// stw r11,0(r25)
	REX_STORE_U32(ctx.r25.u32 + 0, ctx.r11.u32);
loc_8289ACAC:
	// li r3,0
	ctx.r3.s64 = 0;
loc_8289ACB0:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828A9A08) {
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
	// mr r31,r5
	ctx.r31.u64 = ctx.r5.u64;
	// bl 0x828a12b8
	ctx.lr = 0x828A9A20;
	sub_828A12B8(ctx, base);
	// rlwinm r11,r31,5,22,26
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 5) & 0x3E0;
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lis r12,-3073
	ctx.r12.s64 = -201392128;
	// rlwinm r11,r11,0,25,23
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFFFFFFFF7F;
	// ori r12,r12,64671
	ctx.r12.u64 = ctx.r12.u64 | 64671;
	// oris r11,r11,512
	ctx.r11.u64 = ctx.r11.u64 | 33554432;
	// and r10,r10,r12
	ctx.r10.u64 = ctx.r10.u64 & ctx.r12.u64;
	// ori r11,r11,7296
	ctx.r11.u64 = ctx.r11.u64 | 7296;
	// or r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 | ctx.r10.u64;
	// stw r11,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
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

DEFINE_REX_FUNC(sub_828AD448) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dcc
	ctx.lr = 0x828AD450;
	__savegprlr_17(ctx, base);
	// stwu r1,-320(r1)
	ea = -320 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r18,r4
	ctx.r18.u64 = ctx.r4.u64;
	// li r17,0
	ctx.r17.s64 = 0;
	// mr r19,r3
	ctx.r19.u64 = ctx.r3.u64;
	// mr r8,r17
	ctx.r8.u64 = ctx.r17.u64;
	// lwz r11,20(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 20);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ad48c
	if (ctx.cr0.eq) goto loc_828AD48C;
	// lwz r11,28(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 28);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ad484
	if (ctx.cr0.eq) goto loc_828AD484;
	// addi r9,r18,32
	ctx.r9.s64 = ctx.r18.s64 + 32;
	// b 0x828ad530
	goto loc_828AD530;
loc_828AD484:
	// addi r9,r18,24
	ctx.r9.s64 = ctx.r18.s64 + 24;
	// b 0x828ad530
	goto loc_828AD530;
loc_828AD48C:
	// addi r9,r18,16
	ctx.r9.s64 = ctx.r18.s64 + 16;
	// b 0x828ad530
	goto loc_828AD530;
loc_828AD494:
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r7,16(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// clrlwi r7,r7,2
	ctx.r7.u64 = ctx.r7.u32 & 0x3FFFFFFF;
	// stw r7,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r7.u32);
	// rlwinm. r6,r10,0,25,25
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x40;
	ctx.cr0.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// bne 0x828ad4b4
	if (!ctx.cr0.eq) goto loc_828AD4B4;
	// mr r10,r17
	ctx.r10.u64 = ctx.r17.u64;
	// b 0x828ad4dc
	goto loc_828AD4DC;
loc_828AD4B4:
	// rlwinm r10,r10,25,25,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r10,30
	ctx.cr6.Compare<u32>(ctx.r10.u32, 30, ctx.xer);
	// beq cr6,0x828ad4d4
	if (ctx.cr6.eq) goto loc_828AD4D4;
	// cmplwi cr6,r10,54
	ctx.cr6.Compare<u32>(ctx.r10.u32, 54, ctx.xer);
	// beq cr6,0x828ad4d4
	if (ctx.cr6.eq) goto loc_828AD4D4;
	// cmplwi cr6,r10,55
	ctx.cr6.Compare<u32>(ctx.r10.u32, 55, ctx.xer);
	// mr r10,r17
	ctx.r10.u64 = ctx.r17.u64;
	// bne cr6,0x828ad4d8
	if (!ctx.cr6.eq) goto loc_828AD4D8;
loc_828AD4D4:
	// li r10,1
	ctx.r10.s64 = 1;
loc_828AD4D8:
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
loc_828AD4DC:
	// clrlwi. r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828ad4e8
	if (ctx.cr0.eq) goto loc_828AD4E8;
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
loc_828AD4E8:
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r11,32(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828ad4fc
	if (ctx.cr0.eq) goto loc_828AD4FC;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828AD4FC:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x828ad494
	if (!ctx.cr6.eq) goto loc_828AD494;
	// addi r10,r18,32
	ctx.r10.s64 = ctx.r18.s64 + 32;
	// cmplw cr6,r9,r10
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x828ad548
	if (ctx.cr6.eq) goto loc_828AD548;
	// addi r11,r18,24
	ctx.r11.s64 = ctx.r18.s64 + 24;
	// cmplw cr6,r9,r11
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x828ad52c
	if (ctx.cr6.eq) goto loc_828AD52C;
	// lwz r9,28(r18)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r18.u32 + 28);
	// clrlwi. r9,r9,31
	ctx.r9.u64 = ctx.r9.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// beq 0x828ad530
	if (ctx.cr0.eq) goto loc_828AD530;
loc_828AD52C:
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
loc_828AD530:
	// lwz r11,4(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828ad540
	if (ctx.cr0.eq) goto loc_828AD540;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828AD540:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x828ad494
	if (!ctx.cr6.eq) goto loc_828AD494;
loc_828AD548:
	// lwz r11,20(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 20);
	// b 0x828ad564
	goto loc_828AD564;
loc_828AD550:
	// lwz r9,16(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// rlwinm r10,r11,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// oris r9,r9,49136
	ctx.r9.u64 = ctx.r9.u64 | 3220176896;
	// stw r9,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r9.u32);
	// lwz r11,32(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 32);
loc_828AD564:
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828ad570
	if (ctx.cr0.eq) goto loc_828AD570;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828AD570:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x828ad550
	if (!ctx.cr6.eq) goto loc_828AD550;
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// bgt cr6,0x828ad604
	if (ctx.cr6.gt) goto loc_828AD604;
	// lwz r11,36(r19)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r19.u32 + 36);
	// not r11,r11
	ctx.r11.u64 = ~ctx.r11.u64;
	// rlwinm. r11,r11,31,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 31) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828ad604
	if (!ctx.cr0.eq) goto loc_828AD604;
	// addi r31,r18,24
	ctx.r31.s64 = ctx.r18.s64 + 24;
	// addi r4,r18,32
	ctx.r4.s64 = ctx.r18.s64 + 32;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828ab480
	ctx.lr = 0x828AD5A0;
	sub_828AB480(ctx, base);
	// lwz r31,4(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// b 0x828ad5ec
	goto loc_828AD5EC;
loc_828AD5A8:
	// li r5,1023
	ctx.r5.s64 = 1023;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x828ac2e0
	ctx.lr = 0x828AD5B8;
	sub_828AC2E0(ctx, base);
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm r10,r11,0,18,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x3F80;
	// addi r10,r10,-13440
	ctx.r10.s64 = ctx.r10.s64 + -13440;
	// cntlzw r10,r10
	ctx.r10.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm. r10,r10,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828ad5e4
	if (ctx.cr0.eq) goto loc_828AD5E4;
	// rlwinm. r11,r11,9,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 9) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828ad5e4
	if (!ctx.cr0.eq) goto loc_828AD5E4;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x828bb4e8
	ctx.lr = 0x828AD5E4;
	sub_828BB4E8(ctx, base);
loc_828AD5E4:
	// rlwinm r11,r31,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r31,32(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
loc_828AD5EC:
	// clrlwi. r11,r31,31
	ctx.r11.u64 = ctx.r31.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ad5f8
	if (ctx.cr0.eq) goto loc_828AD5F8;
	// mr r31,r17
	ctx.r31.u64 = ctx.r17.u64;
loc_828AD5F8:
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x828ad5a8
	if (!ctx.cr6.eq) goto loc_828AD5A8;
	// b 0x828ae240
	goto loc_828AE240;
loc_828AD604:
	// lwz r11,20(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 20);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828ad614
	if (ctx.cr0.eq) goto loc_828AD614;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828AD614:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x828ad668
	if (ctx.cr6.eq) goto loc_828AD668;
	// lis r10,-32009
	ctx.r10.s64 = -2097741824;
	// addi r8,r10,-14584
	ctx.r8.s64 = ctx.r10.s64 + -14584;
loc_828AD624:
	// addi r10,r11,4
	ctx.r10.s64 = ctx.r11.s64 + 4;
	// b 0x828ad630
	goto loc_828AD630;
loc_828AD62C:
	// addi r10,r9,8
	ctx.r10.s64 = ctx.r9.s64 + 8;
loc_828AD630:
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// cmplwi r9,0
	ctx.cr0.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne 0x828ad62c
	if (!ctx.cr0.eq) goto loc_828AD62C;
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// rlwinm r9,r11,0,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// rlwinm r10,r10,0,0,21
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFC00;
	// stw r10,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r10.u32);
	// lwz r11,32(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 32);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828ad660
	if (ctx.cr0.eq) goto loc_828AD660;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828AD660:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x828ad624
	if (!ctx.cr6.eq) goto loc_828AD624;
loc_828AD668:
	// addi r11,r1,148
	ctx.r11.s64 = ctx.r1.s64 + 148;
	// mr r9,r17
	ctx.r9.u64 = ctx.r17.u64;
	// li r10,6
	ctx.r10.s64 = 6;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_828AD678:
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bdnz 0x828ad678
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_828AD678;
	// mr r4,r18
	ctx.r4.u64 = ctx.r18.u64;
	// stw r17,172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 172, ctx.r17.u32);
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// stw r17,176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, ctx.r17.u32);
	// stw r19,180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, ctx.r19.u32);
	// stw r17,144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, ctx.r17.u32);
	// stw r19,184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, ctx.r19.u32);
	// bl 0x828abf68
	ctx.lr = 0x828AD6A4;
	sub_828ABF68(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// beq 0x828ad718
	if (ctx.cr0.eq) goto loc_828AD718;
loc_828AD6AC:
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r30,24(r31)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// addi r10,r11,32
	ctx.r10.s64 = ctx.r11.s64 + 32;
	// lwz r11,4(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// b 0x828ad6d0
	goto loc_828AD6D0;
loc_828AD6C0:
	// addi r9,r11,-28
	ctx.r9.s64 = ctx.r11.s64 + -28;
	// cmplw cr6,r31,r9
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r9.u32, ctx.xer);
	// beq cr6,0x828ad73c
	if (ctx.cr6.eq) goto loc_828AD73C;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
loc_828AD6D0:
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r11,r11,28
	ctx.r11.s64 = ctx.r11.s64 + 28;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x828ad6c0
	if (!ctx.cr6.eq) goto loc_828AD6C0;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828AD6E4:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828ad70c
	if (!ctx.cr0.eq) goto loc_828AD70C;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x828a9f00
	ctx.lr = 0x828AD6F8;
	sub_828A9F00(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ad70c
	if (ctx.cr0.eq) goto loc_828AD70C;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x828abc08
	ctx.lr = 0x828AD70C;
	sub_828ABC08(ctx, base);
loc_828AD70C:
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x828ad6ac
	if (!ctx.cr6.eq) goto loc_828AD6AC;
loc_828AD718:
	// addi r30,r18,84
	ctx.r30.s64 = ctx.r18.s64 + 84;
	// li r29,5
	ctx.r29.s64 = 5;
loc_828AD720:
	// lwz r31,0(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmplwi r31,0
	ctx.cr0.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq 0x828ad790
	if (ctx.cr0.eq) goto loc_828AD790;
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// addi r10,r11,32
	ctx.r10.s64 = ctx.r11.s64 + 32;
	// lwz r11,4(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// b 0x828ad754
	goto loc_828AD754;
loc_828AD73C:
	// li r11,1
	ctx.r11.s64 = 1;
	// b 0x828ad6e4
	goto loc_828AD6E4;
loc_828AD744:
	// addi r9,r11,-28
	ctx.r9.s64 = ctx.r11.s64 + -28;
	// cmplw cr6,r31,r9
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r9.u32, ctx.xer);
	// beq cr6,0x828ad8d0
	if (ctx.cr6.eq) goto loc_828AD8D0;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
loc_828AD754:
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r11,r11,28
	ctx.r11.s64 = ctx.r11.s64 + 28;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x828ad744
	if (!ctx.cr6.eq) goto loc_828AD744;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828AD768:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828ad790
	if (!ctx.cr0.eq) goto loc_828AD790;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x828a9f00
	ctx.lr = 0x828AD77C;
	sub_828A9F00(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ad790
	if (ctx.cr0.eq) goto loc_828AD790;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x828abc08
	ctx.lr = 0x828AD790;
	sub_828ABC08(ctx, base);
loc_828AD790:
	// addic. r29,r29,-1
	ctx.xer.ca = ctx.r29.u32 > 0;
	ctx.r29.s64 = ctx.r29.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// bne 0x828ad720
	if (!ctx.cr0.eq) goto loc_828AD720;
	// addi r30,r18,32
	ctx.r30.s64 = ctx.r18.s64 + 32;
	// mr r23,r17
	ctx.r23.u64 = ctx.r17.u64;
	// lwz r11,4(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828ad918
	if (!ctx.cr0.eq) goto loc_828AD918;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
loc_828AD7B4:
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r31,r11,-32
	ctx.r31.s64 = ctx.r11.s64 + -32;
loc_828AD7BC:
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x828ad8d8
	if (!ctx.cr6.eq) goto loc_828AD8D8;
	// addi r22,r18,24
	ctx.r22.s64 = ctx.r18.s64 + 24;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r24,r22,4
	ctx.r24.s64 = ctx.r22.s64 + 4;
	// addi r11,r22,-28
	ctx.r11.s64 = ctx.r22.s64 + -28;
	// ori r20,r24,1
	ctx.r20.u64 = ctx.r24.u64 | 1;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// stw r20,0(r22)
	REX_STORE_U32(ctx.r22.u32 + 0, ctx.r20.u32);
	// stw r11,0(r24)
	REX_STORE_U32(ctx.r24.u32 + 0, ctx.r11.u32);
	// bl 0x828ab410
	ctx.lr = 0x828AD7EC;
	sub_828AB410(ctx, base);
	// lwz r11,48(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 48);
	// rlwinm. r11,r11,9,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 9) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ad858
	if (ctx.cr0.eq) goto loc_828AD858;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x828a9e78
	ctx.lr = 0x828AD800;
	sub_828A9E78(ctx, base);
	// mr. r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// beq 0x828ad858
	if (ctx.cr0.eq) goto loc_828AD858;
	// rlwinm r11,r31,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r9,0(r24)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r24.u32 + 0);
	// mr r5,r23
	ctx.r5.u64 = ctx.r23.u64;
	// addi r11,r11,28
	ctx.r11.s64 = ctx.r11.s64 + 28;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r10,r11,4
	ctx.r10.s64 = ctx.r11.s64 + 4;
	// addi r8,r11,-28
	ctx.r8.s64 = ctx.r11.s64 + -28;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// lwz r9,0(r24)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r24.u32 + 0);
	// rlwinm r9,r9,0,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r10,28(r9)
	REX_STORE_U32(ctx.r9.u32 + 28, ctx.r10.u32);
	// stw r20,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r20.u32);
	// stw r8,0(r24)
	REX_STORE_U32(ctx.r24.u32 + 0, ctx.r8.u32);
	// bl 0x828ac2e0
	ctx.lr = 0x828AD844;
	sub_828AC2E0(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// bl 0x828ace30
	ctx.lr = 0x828AD858;
	sub_828ACE30(ctx, base);
loc_828AD858:
	// lwz r11,144(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	// mr r21,r17
	ctx.r21.u64 = ctx.r17.u64;
	// subf r11,r17,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r17.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm. r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828ae240
	if (!ctx.cr0.eq) goto loc_828AE240;
loc_828AD870:
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x828acad0
	ctx.lr = 0x828AD87C;
	sub_828ACAD0(ctx, base);
	// mr r25,r3
	ctx.r25.u64 = ctx.r3.u64;
	// cmplwi cr6,r21,0
	ctx.cr6.Compare<u32>(ctx.r21.u32, 0, ctx.xer);
	// beq cr6,0x828adc4c
	if (ctx.cr6.eq) goto loc_828ADC4C;
	// lwz r10,8(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// rlwinm r11,r10,25,25,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// blt cr6,0x828ad8a4
	if (ctx.cr6.lt) goto loc_828AD8A4;
	// cmplwi cr6,r11,30
	ctx.cr6.Compare<u32>(ctx.r11.u32, 30, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x828ad8a8
	if (!ctx.cr6.gt) goto loc_828AD8A8;
loc_828AD8A4:
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828AD8A8:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828adc4c
	if (ctx.cr0.eq) goto loc_828ADC4C;
	// rlwinm. r11,r10,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828ad920
	if (!ctx.cr0.eq) goto loc_828AD920;
	// rlwinm. r11,r10,7,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 7) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828ad920
	if (!ctx.cr0.eq) goto loc_828AD920;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x828aabc0
	ctx.lr = 0x828AD8C8;
	sub_828AABC0(ctx, base);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// b 0x828ad924
	goto loc_828AD924;
loc_828AD8D0:
	// li r11,1
	ctx.r11.s64 = 1;
	// b 0x828ad768
	goto loc_828AD768;
loc_828AD8D8:
	// mr r5,r23
	ctx.r5.u64 = ctx.r23.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x828ac2e0
	ctx.lr = 0x828AD8E8;
	sub_828AC2E0(ctx, base);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,148
	ctx.r3.s64 = ctx.r1.s64 + 148;
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// bl 0x828a9578
	ctx.lr = 0x828AD8F8;
	sub_828A9578(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x828ace30
	ctx.lr = 0x828AD908;
	sub_828ACE30(ctx, base);
	// rlwinm r11,r31,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r11,28(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828ad7b4
	if (ctx.cr0.eq) goto loc_828AD7B4;
loc_828AD918:
	// mr r31,r17
	ctx.r31.u64 = ctx.r17.u64;
	// b 0x828ad7bc
	goto loc_828AD7BC;
loc_828AD920:
	// li r29,-1
	ctx.r29.s64 = -1;
loc_828AD924:
	// cmplw cr6,r21,r29
	ctx.cr6.Compare<u32>(ctx.r21.u32, ctx.r29.u32, ctx.xer);
	// blt cr6,0x828adc4c
	if (ctx.cr6.lt) goto loc_828ADC4C;
	// lwz r8,4(r25)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r25.u32 + 4);
	// mr r9,r17
	ctx.r9.u64 = ctx.r17.u64;
	// mr r30,r17
	ctx.r30.u64 = ctx.r17.u64;
loc_828AD938:
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x828ad9a0
	if (ctx.cr6.eq) goto loc_828AD9A0;
	// lwz r11,16(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// subf r10,r17,r11
	ctx.r10.u64 = ctx.r11.u64 - ctx.r17.u64;
	// cntlzw r10,r10
	ctx.r10.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm r10,r10,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// xori r10,r10,1
	ctx.r10.u64 = ctx.r10.u64 ^ 1;
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq 0x828ad998
	if (ctx.cr0.eq) goto loc_828AD998;
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmplw cr6,r10,r18
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r18.u32, ctx.xer);
	// bne cr6,0x828ad998
	if (!ctx.cr6.eq) goto loc_828AD998;
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// rlwinm r10,r10,0,18,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x3F80;
	// addi r10,r10,-13568
	ctx.r10.s64 = ctx.r10.s64 + -13568;
	// cntlzw r10,r10
	ctx.r10.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm. r10,r10,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne 0x828ad998
	if (!ctx.cr0.eq) goto loc_828AD998;
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// rlwinm r10,r10,12,22,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 12) & 0x3FF;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// blt cr6,0x828ad998
	if (ctx.cr6.lt) goto loc_828AD998;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
loc_828AD998:
	// lwz r8,8(r8)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r8.u32 + 8);
	// b 0x828ad938
	goto loc_828AD938;
loc_828AD9A0:
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x828ad9fc
	if (ctx.cr6.eq) goto loc_828AD9FC;
	// add r11,r29,r9
	ctx.r11.u64 = ctx.r29.u64 + ctx.r9.u64;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmplw cr6,r11,r23
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r23.u32, ctx.xer);
	// bgt cr6,0x828adc4c
	if (ctx.cr6.gt) goto loc_828ADC4C;
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// rlwinm r11,r11,12,22,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 12) & 0x3FF;
	// b 0x828ad9f0
	goto loc_828AD9F0;
loc_828AD9C4:
	// rlwinm r11,r30,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r11,28(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828ad9dc
	if (ctx.cr0.eq) goto loc_828AD9DC;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
	// b 0x828ad9e4
	goto loc_828AD9E4;
loc_828AD9DC:
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r11,r11,-32
	ctx.r11.s64 = ctx.r11.s64 + -32;
loc_828AD9E4:
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
	// rlwinm r11,r10,12,22,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 12) & 0x3FF;
loc_828AD9F0:
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// beq cr6,0x828ad9c4
	if (ctx.cr6.eq) goto loc_828AD9C4;
	// b 0x828ada20
	goto loc_828ADA20;
loc_828AD9FC:
	// lwz r11,0(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 0);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ada10
	if (ctx.cr0.eq) goto loc_828ADA10;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
	// b 0x828ada1c
	goto loc_828ADA1C;
loc_828ADA10:
	// lwz r11,0(r22)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r22.u32 + 0);
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r11,r11,-32
	ctx.r11.s64 = ctx.r11.s64 + -32;
loc_828ADA1C:
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
loc_828ADA20:
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r22
	ctx.r5.u64 = ctx.r22.u64;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa5e8
	ctx.lr = 0x828ADA34;
	sub_828AA5E8(ctx, base);
	// mr r31,r17
	ctx.r31.u64 = ctx.r17.u64;
loc_828ADA38:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa6b0
	ctx.lr = 0x828ADA40;
	sub_828AA6B0(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ada4c
	if (ctx.cr0.eq) goto loc_828ADA4C;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
loc_828ADA4C:
	// cmplw cr6,r31,r29
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r29.u32, ctx.xer);
	// bge cr6,0x828ada6c
	if (!ctx.cr6.lt) goto loc_828ADA6C;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa8a0
	ctx.lr = 0x828ADA5C;
	sub_828AA8A0(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828ada38
	if (!ctx.cr0.eq) goto loc_828ADA38;
	// cmplw cr6,r29,r31
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r31.u32, ctx.xer);
	// bgt cr6,0x828adc4c
	if (ctx.cr6.gt) goto loc_828ADC4C;
loc_828ADA6C:
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// addi r10,r1,84
	ctx.r10.s64 = ctx.r1.s64 + 84;
	// addi r11,r11,-28
	ctx.r11.s64 = ctx.r11.s64 + -28;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// ori r11,r10,1
	ctx.r11.u64 = ctx.r10.u64 | 1;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// bl 0x828acef8
	ctx.lr = 0x828ADA98;
	sub_828ACEF8(ctx, base);
	// lwz r11,84(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828adc4c
	if (!ctx.cr0.eq) goto loc_828ADC4C;
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addic. r26,r11,-32
	ctx.xer.ca = ctx.r11.u32 > 31;
	ctx.r26.s64 = ctx.r11.s64 + -32;
	ctx.cr0.Compare<i32>(ctx.r26.s32, 0, ctx.xer);
	// beq 0x828adc4c
	if (ctx.cr0.eq) goto loc_828ADC4C;
	// mr r28,r26
	ctx.r28.u64 = ctx.r26.u64;
loc_828ADAB8:
	// lwz r11,8(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
	// rlwinm r11,r11,25,25,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// blt cr6,0x828adad4
	if (ctx.cr6.lt) goto loc_828ADAD4;
	// cmplwi cr6,r11,102
	ctx.cr6.Compare<u32>(ctx.r11.u32, 102, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x828adad8
	if (!ctx.cr6.gt) goto loc_828ADAD8;
loc_828ADAD4:
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828ADAD8:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828adb08
	if (!ctx.cr0.eq) goto loc_828ADB08;
	// rlwinm r11,r28,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r11,28(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828adaf8
	if (ctx.cr0.eq) goto loc_828ADAF8;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
	// b 0x828adb00
	goto loc_828ADB00;
loc_828ADAF8:
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r11,r11,-32
	ctx.r11.s64 = ctx.r11.s64 + -32;
loc_828ADB00:
	// mr r28,r11
	ctx.r28.u64 = ctx.r11.u64;
	// b 0x828adab8
	goto loc_828ADAB8;
loc_828ADB08:
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r22
	ctx.r5.u64 = ctx.r22.u64;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// mr r30,r28
	ctx.r30.u64 = ctx.r28.u64;
	// bl 0x828aa5e8
	ctx.lr = 0x828ADB20;
	sub_828AA5E8(ctx, base);
	// mr r27,r17
	ctx.r27.u64 = ctx.r17.u64;
loc_828ADB24:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa768
	ctx.lr = 0x828ADB30;
	sub_828AA768(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828adbc0
	if (ctx.cr0.eq) goto loc_828ADBC0;
	// lwz r4,96(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x828adb48
	if (!ctx.cr6.eq) goto loc_828ADB48;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
loc_828ADB48:
	// addi r3,r1,100
	ctx.r3.s64 = ctx.r1.s64 + 100;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// bl 0x828aa4c8
	ctx.lr = 0x828ADB54;
	sub_828AA4C8(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r3,r1,100
	ctx.r3.s64 = ctx.r1.s64 + 100;
	// bl 0x828a95f8
	ctx.lr = 0x828ADB60;
	sub_828A95F8(ctx, base);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,100
	ctx.r3.s64 = ctx.r1.s64 + 100;
	// bl 0x828a95f8
	ctx.lr = 0x828ADB6C;
	sub_828A95F8(ctx, base);
loc_828ADB6C:
	// rlwinm r11,r30,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r11,28(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828adb84
	if (ctx.cr0.eq) goto loc_828ADB84;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
	// b 0x828adb8c
	goto loc_828ADB8C;
loc_828ADB84:
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r11,r11,-32
	ctx.r11.s64 = ctx.r11.s64 + -32;
loc_828ADB8C:
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x828adbd8
	if (ctx.cr6.eq) goto loc_828ADBD8;
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// rlwinm r11,r11,25,25,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// blt cr6,0x828adbb4
	if (ctx.cr6.lt) goto loc_828ADBB4;
	// cmplwi cr6,r11,102
	ctx.cr6.Compare<u32>(ctx.r11.u32, 102, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x828adbb8
	if (!ctx.cr6.gt) goto loc_828ADBB8;
loc_828ADBB4:
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828ADBB8:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828adb6c
	if (ctx.cr0.eq) goto loc_828ADB6C;
loc_828ADBC0:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa8a0
	ctx.lr = 0x828ADBC8;
	sub_828AA8A0(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828adb24
	if (!ctx.cr0.eq) goto loc_828ADB24;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x828adc24
	if (!ctx.cr6.eq) goto loc_828ADC24;
loc_828ADBD8:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa8a0
	ctx.lr = 0x828ADBE0;
	sub_828AA8A0(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828adbd8
	if (!ctx.cr0.eq) goto loc_828ADBD8;
	// lwz r11,96(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r11,28(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828adc04
	if (ctx.cr0.eq) goto loc_828ADC04;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
	// b 0x828adc0c
	goto loc_828ADC0C;
loc_828ADC04:
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r11,r11,-32
	ctx.r11.s64 = ctx.r11.s64 + -32;
loc_828ADC0C:
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm. r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828adc1c
	if (!ctx.cr0.eq) goto loc_828ADC1C;
	// li r30,1
	ctx.r30.s64 = 1;
loc_828ADC1C:
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x828add48
	if (ctx.cr6.eq) goto loc_828ADD48;
loc_828ADC24:
	// lwz r11,84(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828adc38
	if (ctx.cr0.eq) goto loc_828ADC38;
	// mr r4,r17
	ctx.r4.u64 = ctx.r17.u64;
	// b 0x828adc44
	goto loc_828ADC44;
loc_828ADC38:
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r4,r11,-32
	ctx.r4.s64 = ctx.r11.s64 + -32;
loc_828ADC44:
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x829182d8
	ctx.lr = 0x828ADC4C;
	sub_829182D8(ctx, base);
loc_828ADC4C:
	// lwz r11,8(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// mr r30,r17
	ctx.r30.u64 = ctx.r17.u64;
	// rlwinm r11,r11,25,25,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// blt cr6,0x828adc6c
	if (ctx.cr6.lt) goto loc_828ADC6C;
	// cmplwi cr6,r11,81
	ctx.cr6.Compare<u32>(ctx.r11.u32, 81, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x828adc70
	if (!ctx.cr6.gt) goto loc_828ADC70;
loc_828ADC6C:
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828ADC70:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828adcc0
	if (ctx.cr0.eq) goto loc_828ADCC0;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x828acad0
	ctx.lr = 0x828ADC84;
	sub_828ACAD0(ctx, base);
	// mr. r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// beq 0x828adcc0
	if (ctx.cr0.eq) goto loc_828ADCC0;
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// rlwinm r11,r11,25,25,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// blt cr6,0x828adca8
	if (ctx.cr6.lt) goto loc_828ADCA8;
	// cmplwi cr6,r11,30
	ctx.cr6.Compare<u32>(ctx.r11.u32, 30, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x828adcac
	if (!ctx.cr6.gt) goto loc_828ADCAC;
loc_828ADCA8:
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828ADCAC:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828adcc0
	if (ctx.cr0.eq) goto loc_828ADCC0;
	// mr r11,r25
	ctx.r11.u64 = ctx.r25.u64;
	// mr r25,r30
	ctx.r25.u64 = ctx.r30.u64;
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
loc_828ADCC0:
	// rlwinm r11,r25,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r25.u32 | (ctx.r25.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r10,0(r24)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r24.u32 + 0);
	// mr r5,r23
	ctx.r5.u64 = ctx.r23.u64;
	// addi r31,r11,28
	ctx.r31.s64 = ctx.r11.s64 + 28;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// addi r11,r31,4
	ctx.r11.s64 = ctx.r31.s64 + 4;
	// addi r9,r31,-28
	ctx.r9.s64 = ctx.r31.s64 + -28;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// lwz r10,0(r24)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r24.u32 + 0);
	// rlwinm r10,r10,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r11,28(r10)
	REX_STORE_U32(ctx.r10.u32 + 28, ctx.r11.u32);
	// stw r20,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r20.u32);
	// stw r9,0(r24)
	REX_STORE_U32(ctx.r24.u32 + 0, ctx.r9.u32);
	// bl 0x828ac2e0
	ctx.lr = 0x828ADCFC;
	sub_828AC2E0(ctx, base);
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x828adff8
	if (ctx.cr6.eq) goto loc_828ADFF8;
	// rlwinm r11,r30,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 0) & 0xFFFFFFFE;
	// mr r5,r23
	ctx.r5.u64 = ctx.r23.u64;
	// addi r10,r11,28
	ctx.r10.s64 = ctx.r11.s64 + 28;
	// addi r11,r31,4
	ctx.r11.s64 = ctx.r31.s64 + 4;
	// addi r9,r10,4
	ctx.r9.s64 = ctx.r10.s64 + 4;
	// addi r8,r10,-28
	ctx.r8.s64 = ctx.r10.s64 + -28;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r7,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r7.u32);
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r7,r7,0,0,30
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r9,28(r7)
	REX_STORE_U32(ctx.r7.u32 + 28, ctx.r9.u32);
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// bl 0x828ac2e0
	ctx.lr = 0x828ADD44;
	sub_828AC2E0(ctx, base);
	// b 0x828ae024
	goto loc_828AE024;
loc_828ADD48:
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// mr r5,r22
	ctx.r5.u64 = ctx.r22.u64;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa5e8
	ctx.lr = 0x828ADD5C;
	sub_828AA5E8(ctx, base);
	// lwz r11,16(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 16);
	// mr r31,r26
	ctx.r31.u64 = ctx.r26.u64;
	// rlwinm r29,r11,12,22,31
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 12) & 0x3FF;
	// cmplw cr6,r26,r28
	ctx.cr6.Compare<u32>(ctx.r26.u32, ctx.r28.u32, ctx.xer);
	// beq cr6,0x828adddc
	if (ctx.cr6.eq) goto loc_828ADDDC;
loc_828ADD70:
	// rlwinm r11,r31,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r11,r11,28
	ctx.r11.s64 = ctx.r11.s64 + 28;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// clrlwi. r9,r10,31
	ctx.r9.u64 = ctx.r10.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq 0x828add8c
	if (ctx.cr0.eq) goto loc_828ADD8C;
	// mr r30,r17
	ctx.r30.u64 = ctx.r17.u64;
	// b 0x828add94
	goto loc_828ADD94;
loc_828ADD8C:
	// rlwinm r10,r10,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r30,r10,-32
	ctx.r30.s64 = ctx.r10.s64 + -32;
loc_828ADD94:
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// rlwinm r9,r9,0,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r10,28(r9)
	REX_STORE_U32(ctx.r9.u32 + 28, ctx.r10.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm r10,r10,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// bl 0x828aaa10
	ctx.lr = 0x828ADDC0;
	sub_828AAA10(ctx, base);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x828ac2e0
	ctx.lr = 0x828ADDD0;
	sub_828AC2E0(ctx, base);
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
	// cmplw cr6,r30,r28
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r28.u32, ctx.xer);
	// bne cr6,0x828add70
	if (!ctx.cr6.eq) goto loc_828ADD70;
loc_828ADDDC:
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa768
	ctx.lr = 0x828ADDE8;
	sub_828AA768(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828adf34
	if (ctx.cr0.eq) goto loc_828ADF34;
	// rlwinm r11,r31,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r10,96(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// addi r11,r11,28
	ctx.r11.s64 = ctx.r11.s64 + 28;
	// mr r28,r10
	ctx.r28.u64 = ctx.r10.u64;
	// lwz r9,16(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r29,r9,12,22,31
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 12) & 0x3FF;
	// clrlwi. r9,r10,31
	ctx.r9.u64 = ctx.r10.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq 0x828ade1c
	if (ctx.cr0.eq) goto loc_828ADE1C;
	// mr r30,r17
	ctx.r30.u64 = ctx.r17.u64;
	// b 0x828ade24
	goto loc_828ADE24;
loc_828ADE1C:
	// rlwinm r10,r10,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r30,r10,-32
	ctx.r30.s64 = ctx.r10.s64 + -32;
loc_828ADE24:
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// rlwinm r9,r9,0,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r10,28(r9)
	REX_STORE_U32(ctx.r9.u32 + 28, ctx.r10.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm r10,r10,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// bl 0x828aa990
	ctx.lr = 0x828ADE50;
	sub_828AA990(ctx, base);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x828ac2e0
	ctx.lr = 0x828ADE60;
	sub_828AC2E0(ctx, base);
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
	// addi r21,r21,-1
	ctx.r21.s64 = ctx.r21.s64 + -1;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x828adf4c
	if (ctx.cr6.eq) goto loc_828ADF4C;
loc_828ADE70:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm r11,r11,25,25,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// blt cr6,0x828ade8c
	if (ctx.cr6.lt) goto loc_828ADE8C;
	// cmplwi cr6,r11,102
	ctx.cr6.Compare<u32>(ctx.r11.u32, 102, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x828ade90
	if (!ctx.cr6.gt) goto loc_828ADE90;
loc_828ADE8C:
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828ADE90:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828adf2c
	if (!ctx.cr0.eq) goto loc_828ADF2C;
	// rlwinm r11,r31,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r11,r11,28
	ctx.r11.s64 = ctx.r11.s64 + 28;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// clrlwi. r9,r10,31
	ctx.r9.u64 = ctx.r10.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq 0x828adeb4
	if (ctx.cr0.eq) goto loc_828ADEB4;
	// mr r30,r17
	ctx.r30.u64 = ctx.r17.u64;
	// b 0x828adebc
	goto loc_828ADEBC;
loc_828ADEB4:
	// rlwinm r10,r10,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r30,r10,-32
	ctx.r30.s64 = ctx.r10.s64 + -32;
loc_828ADEBC:
	// rlwinm r10,r28,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r28,4(r11)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r9,r11,4
	ctx.r9.s64 = ctx.r11.s64 + 4;
	// rlwinm r28,r28,0,0,30
	ctx.r28.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r10,r10,28
	ctx.r10.s64 = ctx.r10.s64 + 28;
	// addi r7,r11,-28
	ctx.r7.s64 = ctx.r11.s64 + -28;
	// addi r6,r10,-28
	ctx.r6.s64 = ctx.r10.s64 + -28;
	// addi r5,r29,1
	ctx.r5.s64 = ctx.r29.s64 + 1;
	// stw r8,28(r28)
	REX_STORE_U32(ctx.r28.u32 + 28, ctx.r8.u32);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// lwz r28,4(r11)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// rlwinm r8,r8,0,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r28,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r28.u32);
	// lwz r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// lwz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r7,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r6,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r6.u32);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// bl 0x828ac2e0
	ctx.lr = 0x828ADF1C;
	sub_828AC2E0(ctx, base);
	// mr r28,r31
	ctx.r28.u64 = ctx.r31.u64;
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x828ade70
	if (!ctx.cr6.eq) goto loc_828ADE70;
loc_828ADF2C:
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x828adf4c
	if (ctx.cr6.eq) goto loc_828ADF4C;
loc_828ADF34:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa8a0
	ctx.lr = 0x828ADF3C;
	sub_828AA8A0(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828adddc
	if (!ctx.cr0.eq) goto loc_828ADDDC;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x828ae088
	if (!ctx.cr6.eq) goto loc_828AE088;
loc_828ADF4C:
	// mr r5,r26
	ctx.r5.u64 = ctx.r26.u64;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x828aafb0
	ctx.lr = 0x828ADF5C;
	sub_828AAFB0(ctx, base);
	// li r5,1023
	ctx.r5.s64 = 1023;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x828ac2e0
	ctx.lr = 0x828ADF6C;
	sub_828AC2E0(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x828ace30
	ctx.lr = 0x828ADF7C;
	sub_828ACE30(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x82918058
	ctx.lr = 0x828ADF90;
	sub_82918058(ctx, base);
	// lwz r11,0(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 0);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828adfa0
	if (ctx.cr0.eq) goto loc_828ADFA0;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828ADFA0:
	// mr r31,r11
	ctx.r31.u64 = ctx.r11.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x828ae058
	if (ctx.cr6.eq) goto loc_828AE058;
loc_828ADFAC:
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm r11,r11,0,18,24
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x3F80;
	// addi r11,r11,-13440
	ctx.r11.s64 = ctx.r11.s64 + -13440;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm. r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828adfd0
	if (ctx.cr0.eq) goto loc_828ADFD0;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x828aab00
	ctx.lr = 0x828ADFD0;
	sub_828AAB00(ctx, base);
loc_828ADFD0:
	// cmplw cr6,r31,r27
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r27.u32, ctx.xer);
	// beq cr6,0x828ae058
	if (ctx.cr6.eq) goto loc_828AE058;
	// rlwinm r11,r31,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r31,32(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// clrlwi. r11,r31,31
	ctx.r11.u64 = ctx.r31.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828adfec
	if (ctx.cr0.eq) goto loc_828ADFEC;
	// mr r31,r17
	ctx.r31.u64 = ctx.r17.u64;
loc_828ADFEC:
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x828adfac
	if (!ctx.cr6.eq) goto loc_828ADFAC;
	// b 0x828ae058
	goto loc_828AE058;
loc_828ADFF8:
	// lwz r11,8(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// rlwinm r11,r11,25,25,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// blt cr6,0x828ae014
	if (ctx.cr6.lt) goto loc_828AE014;
	// cmplwi cr6,r11,30
	ctx.cr6.Compare<u32>(ctx.r11.u32, 30, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// ble cr6,0x828ae018
	if (!ctx.cr6.gt) goto loc_828AE018;
loc_828AE014:
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
loc_828AE018:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ae024
	if (ctx.cr0.eq) goto loc_828AE024;
	// addi r21,r21,1
	ctx.r21.s64 = ctx.r21.s64 + 1;
loc_828AE024:
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// cmplwi cr6,r23,1023
	ctx.cr6.Compare<u32>(ctx.r23.u32, 1023, ctx.xer);
	// beq cr6,0x828ae094
	if (ctx.cr6.eq) goto loc_828AE094;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x828ace30
	ctx.lr = 0x828AE040;
	sub_828ACE30(ctx, base);
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x828ae058
	if (ctx.cr6.eq) goto loc_828AE058;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x828ace30
	ctx.lr = 0x828AE058;
	sub_828ACE30(ctx, base);
loc_828AE058:
	// lwz r11,144(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 144);
	// subf r11,r17,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r17.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm. r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ad870
	if (ctx.cr0.eq) goto loc_828AD870;
	// cmplwi cr6,r21,0
	ctx.cr6.Compare<u32>(ctx.r21.u32, 0, ctx.xer);
	// beq cr6,0x828ae240
	if (ctx.cr6.eq) goto loc_828AE240;
	// lwz r11,0(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 0);
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ae0a0
	if (ctx.cr0.eq) goto loc_828AE0A0;
	// mr r6,r17
	ctx.r6.u64 = ctx.r17.u64;
	// b 0x828ae0ac
	goto loc_828AE0AC;
loc_828AE088:
	// li r4,4800
	ctx.r4.s64 = 4800;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x82885d08
	ctx.lr = 0x828AE094;
	sub_82885D08(ctx, base);
loc_828AE094:
	// li r4,3531
	ctx.r4.s64 = 3531;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x82885d08
	ctx.lr = 0x828AE0A0;
	sub_82885D08(ctx, base);
loc_828AE0A0:
	// lwz r11,0(r22)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r22.u32 + 0);
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r6,r11,-32
	ctx.r6.s64 = ctx.r11.s64 + -32;
loc_828AE0AC:
	// mr r5,r22
	ctx.r5.u64 = ctx.r22.u64;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa5e8
	ctx.lr = 0x828AE0BC;
	sub_828AA5E8(ctx, base);
loc_828AE0BC:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa6b0
	ctx.lr = 0x828AE0C4;
	sub_828AA6B0(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ae230
	if (ctx.cr0.eq) goto loc_828AE230;
	// lwz r30,96(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x828aabc0
	ctx.lr = 0x828AE0D8;
	sub_828AABC0(ctx, base);
	// cmplwi cr6,r3,1
	ctx.cr6.Compare<u32>(ctx.r3.u32, 1, ctx.xer);
	// bne cr6,0x828ae230
	if (!ctx.cr6.eq) goto loc_828AE230;
	// addi r11,r1,88
	ctx.r11.s64 = ctx.r1.s64 + 88;
	// addi r10,r1,92
	ctx.r10.s64 = ctx.r1.s64 + 92;
	// addi r11,r11,-28
	ctx.r11.s64 = ctx.r11.s64 + -28;
	// addi r5,r1,88
	ctx.r5.s64 = ctx.r1.s64 + 88;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// stw r11,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r11.u32);
	// ori r11,r10,1
	ctx.r11.u64 = ctx.r10.u64 | 1;
	// stw r11,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r11.u32);
	// bl 0x828acef8
	ctx.lr = 0x828AE10C;
	sub_828ACEF8(ctx, base);
	// lwz r29,92(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// clrlwi. r11,r29,31
	ctx.r11.u64 = ctx.r29.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828ae230
	if (!ctx.cr0.eq) goto loc_828AE230;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// beq cr6,0x828ae230
	if (ctx.cr6.eq) goto loc_828AE230;
	// rlwinm r11,r29,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r31,r11,28
	ctx.r31.s64 = ctx.r11.s64 + 28;
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne 0x828ae13c
	if (!ctx.cr0.eq) goto loc_828AE13C;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x828ae20c
	if (!ctx.cr6.eq) goto loc_828AE20C;
loc_828AE13C:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r3,r1,100
	ctx.r3.s64 = ctx.r1.s64 + 100;
	// bl 0x828aa4c8
	ctx.lr = 0x828AE148;
	sub_828AA4C8(ctx, base);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// addi r3,r1,100
	ctx.r3.s64 = ctx.r1.s64 + 100;
	// bl 0x828a9d18
	ctx.lr = 0x828AE154;
	sub_828A9D18(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// addi r3,r1,100
	ctx.r3.s64 = ctx.r1.s64 + 100;
	// lwz r4,96(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// bl 0x828a95f8
	ctx.lr = 0x828AE164;
	sub_828A95F8(ctx, base);
	// clrlwi. r11,r28,24
	ctx.r11.u64 = ctx.r28.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ae208
	if (ctx.cr0.eq) goto loc_828AE208;
	// lwz r7,4(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwinm r11,r30,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r10,r31,4
	ctx.r10.s64 = ctx.r31.s64 + 4;
	// rlwinm r7,r7,0,0,30
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r11,r11,28
	ctx.r11.s64 = ctx.r11.s64 + 28;
	// addi r8,r31,-28
	ctx.r8.s64 = ctx.r31.s64 + -28;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// stw r9,28(r7)
	REX_STORE_U32(ctx.r7.u32 + 28, ctx.r9.u32);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// lwz r7,4(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// rlwinm r9,r9,0,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r7,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r7.u32);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r9,r9,0,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r10,28(r9)
	REX_STORE_U32(ctx.r9.u32 + 28, ctx.r10.u32);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// bl 0x828aafb0
	ctx.lr = 0x828AE1CC;
	sub_828AAFB0(ctx, base);
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// rlwinm r5,r11,12,22,31
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 12) & 0x3FF;
	// bl 0x828ac2e0
	ctx.lr = 0x828AE1E0;
	sub_828AC2E0(ctx, base);
	// lwz r11,96(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// bne cr6,0x828ae1f0
	if (!ctx.cr6.eq) goto loc_828AE1F0;
	// stw r29,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r29.u32);
loc_828AE1F0:
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x82918058
	ctx.lr = 0x828AE204;
	sub_82918058(ctx, base);
	// b 0x828ae230
	goto loc_828AE230;
loc_828AE208:
	// lwz r29,92(r1)
	ctx.r29.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
loc_828AE20C:
	// clrlwi. r11,r29,31
	ctx.r11.u64 = ctx.r29.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828ae21c
	if (ctx.cr0.eq) goto loc_828AE21C;
	// mr r4,r17
	ctx.r4.u64 = ctx.r17.u64;
	// b 0x828ae228
	goto loc_828AE228;
loc_828AE21C:
	// lwz r11,88(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r4,r11,-32
	ctx.r4.s64 = ctx.r11.s64 + -32;
loc_828AE228:
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x829182d8
	ctx.lr = 0x828AE230;
	sub_829182D8(ctx, base);
loc_828AE230:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x828aa8a0
	ctx.lr = 0x828AE238;
	sub_828AA8A0(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828ae0bc
	if (!ctx.cr0.eq) goto loc_828AE0BC;
loc_828AE240:
	// addi r1,r1,320
	ctx.r1.s64 = ctx.r1.s64 + 320;
	// b 0x82a02e1c
	__restgprlr_17(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82951F98) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lfs f1,-24772(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24772);
	ctx.f1.f64 = f64(temp.f32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829524B0) {
	REX_FUNC_PROLOGUE();
	// addi r11,r4,58
	ctx.r11.s64 = ctx.r4.s64 + 58;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r3
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r3.u32);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x829524cc
	if (ctx.cr0.eq) goto loc_829524CC;
	// lwz r11,80(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 80);
	// b 0x829524d8
	goto loc_829524D8;
loc_829524CC:
	// addi r11,r4,20
	ctx.r11.s64 = ctx.r4.s64 + 20;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r3
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r3.u32);
loc_829524D8:
	// lis r10,-32253
	ctx.r10.s64 = -2113732608;
	// mulli r11,r11,12
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(12));
	// addi r10,r10,30208
	ctx.r10.s64 = ctx.r10.s64 + 30208;
	// addi r10,r10,7
	ctx.r10.s64 = ctx.r10.s64 + 7;
	// lbzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// beq cr6,0x82952504
	if (ctx.cr6.eq) goto loc_82952504;
	// addi r11,r11,-2
	ctx.r11.s64 = ctx.r11.s64 + -2;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r11,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// blr 
	return;
loc_82952504:
	// li r3,2
	ctx.r3.s64 = 2;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82953920) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// addi r3,r11,15240
	ctx.r3.s64 = ctx.r11.s64 + 15240;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82953C38) {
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
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// bl 0x82953170
	ctx.lr = 0x82953C58;
	sub_82953170(ctx, base);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r11,r11,15832
	ctx.r11.s64 = ctx.r11.s64 + 15832;
	// li r9,0
	ctx.r9.s64 = 0;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// stw r10,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r10.u32);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// lwz r11,228(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 228);
	// stw r10,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r10.u32);
	// ori r11,r11,24
	ctx.r11.u64 = ctx.r11.u64 | 24;
	// stw r9,168(r31)
	REX_STORE_U32(ctx.r31.u32 + 168, ctx.r9.u32);
	// stw r11,228(r31)
	REX_STORE_U32(ctx.r31.u32 + 228, ctx.r11.u32);
	// lwz r3,1712(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 1712);
	// bl 0x829300a0
	ctx.lr = 0x82953C90;
	sub_829300A0(ctx, base);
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

DEFINE_REX_FUNC(sub_82955F20) {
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
	// bl 0x82955438
	ctx.lr = 0x82955F38;
	sub_82955438(ctx, base);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r11,r11,17104
	ctx.r11.s64 = ctx.r11.s64 + 17104;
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

DEFINE_REX_FUNC(sub_829600A8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x829600B0;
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
	ctx.lr = 0x829600D0;
	sub_8290C040(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addic. r3,r11,4
	ctx.xer.ca = ctx.r11.u32 > 4294967291;
	ctx.r3.s64 = ctx.r11.s64 + 4;
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// stw r31,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r31.u32);
	// beq 0x829600f4
	if (ctx.cr0.eq) goto loc_829600F4;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x82951dc0
	ctx.lr = 0x829600F0;
	sub_82951DC0(ctx, base);
	// b 0x829600f8
	goto loc_829600F8;
loc_829600F4:
	// li r3,0
	ctx.r3.s64 = 0;
loc_829600F8:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82962998) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x829629A0;
	__savegprlr_24(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r24,r4
	ctx.r24.u64 = ctx.r4.u64;
	// li r30,0
	ctx.r30.s64 = 0;
	// li r25,0
	ctx.r25.s64 = 0;
	// li r26,0
	ctx.r26.s64 = 0;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829629C8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// addi r27,r11,31240
	ctx.r27.s64 = ctx.r11.s64 + 31240;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// addi r29,r11,30208
	ctx.r29.s64 = ctx.r11.s64 + 30208;
	// ble 0x82962a20
	if (!ctx.cr0.gt) goto loc_82962A20;
	// lwz r11,236(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 236);
	// addi r10,r29,6
	ctx.r10.s64 = ctx.r29.s64 + 6;
	// lwz r11,80(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 80);
	// mulli r11,r11,12
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(12));
	// lbzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x82962a10
	if (ctx.cr0.eq) goto loc_82962A10;
	// lbz r10,159(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 159);
	// li r26,1
	ctx.r26.s64 = 1;
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq 0x82962a10
	if (ctx.cr0.eq) goto loc_82962A10;
	// li r25,1
	ctx.r25.s64 = 1;
loc_82962A10:
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r30,r11,r27
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r27.u32);
	// cmpwi cr6,r30,-1
	ctx.cr6.Compare<i32>(ctx.r30.s32, -1, ctx.xer);
	// beq cr6,0x82962b5c
	if (ctx.cr6.eq) goto loc_82962B5C;
loc_82962A20:
	// lis r11,-32072
	ctx.r11.s64 = -2101870592;
	// addi r28,r11,31312
	ctx.r28.s64 = ctx.r11.s64 + 31312;
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// mulli r11,r11,52
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(52));
	// lwzx r11,r11,r28
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r28.u32);
	// rlwinm. r11,r11,31,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 31) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82962ae4
	if (ctx.cr0.eq) goto loc_82962AE4;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82962A50;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// bgt cr6,0x82962a74
	if (ctx.cr6.gt) goto loc_82962A74;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,76(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82962A6C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82962ae4
	if (ctx.cr0.eq) goto loc_82962AE4;
loc_82962A74:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,76(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82962A88;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// addi r10,r29,6
	ctx.r10.s64 = ctx.r29.s64 + 6;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r9,r11,58
	ctx.r9.s64 = ctx.r11.s64 + 58;
	// rlwinm r9,r9,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r9,r31
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r31.u32);
	// lwz r9,80(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 80);
	// mulli r9,r9,12
	ctx.r9.s64 = static_cast<i64>(ctx.r9.u64 * static_cast<u64>(12));
	// lbzx r10,r9,r10
	ctx.r10.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r10.u32);
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq 0x82962ad4
	if (ctx.cr0.eq) goto loc_82962AD4;
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// addi r26,r26,1
	ctx.r26.s64 = ctx.r26.s64 + 1;
	// lbz r11,158(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 158);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x82962ad4
	if (ctx.cr0.eq) goto loc_82962AD4;
	// addi r25,r25,1
	ctx.r25.s64 = ctx.r25.s64 + 1;
loc_82962AD4:
	// mulli r11,r30,5
	ctx.r11.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(5));
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r30,r11,r27
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r27.u32);
loc_82962AE4:
	// cmpwi cr6,r30,-1
	ctx.cr6.Compare<i32>(ctx.r30.s32, -1, ctx.xer);
	// beq cr6,0x82962b5c
	if (ctx.cr6.eq) goto loc_82962B5C;
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// mulli r11,r11,52
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(52));
	// lwzx r11,r11,r28
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r28.u32);
	// rlwinm. r11,r11,31,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 31) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82962b5c
	if (ctx.cr0.eq) goto loc_82962B5C;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82962B14;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi cr6,r3,2
	ctx.cr6.Compare<i32>(ctx.r3.s32, 2, ctx.xer);
	// ble cr6,0x82962b5c
	if (!ctx.cr6.gt) goto loc_82962B5C;
	// lwz r11,244(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 244);
	// addi r10,r29,6
	ctx.r10.s64 = ctx.r29.s64 + 6;
	// lwz r11,80(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 80);
	// mulli r11,r11,12
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(12));
	// lbzx r10,r11,r10
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq 0x82962b4c
	if (ctx.cr0.eq) goto loc_82962B4C;
	// lbz r11,161(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 161);
	// addi r26,r26,1
	ctx.r26.s64 = ctx.r26.s64 + 1;
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x82962b4c
	if (ctx.cr0.eq) goto loc_82962B4C;
	// addi r25,r25,1
	ctx.r25.s64 = ctx.r25.s64 + 1;
loc_82962B4C:
	// mulli r11,r30,5
	ctx.r11.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(5));
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r30,r11,r27
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r27.u32);
loc_82962B5C:
	// cmpwi cr6,r25,0
	ctx.cr6.Compare<i32>(ctx.r25.s32, 0, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bgt cr6,0x82962b6c
	if (ctx.cr6.gt) goto loc_82962B6C;
	// li r11,0
	ctx.r11.s64 = 0;
loc_82962B6C:
	// stb r11,0(r24)
	REX_STORE_U8(ctx.r24.u32 + 0, ctx.r11.u8);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r11,24(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82962B84;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82962b94
	if (ctx.cr0.eq) goto loc_82962B94;
	// cmpwi cr6,r26,0
	ctx.cr6.Compare<i32>(ctx.r26.s32, 0, ctx.xer);
	// bgt cr6,0x82962ba8
	if (ctx.cr6.gt) goto loc_82962BA8;
loc_82962B94:
	// lbz r11,0(r24)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x82962bac
	if (ctx.cr0.eq) goto loc_82962BAC;
	// cmpw cr6,r25,r26
	ctx.cr6.Compare<i32>(ctx.r25.s32, ctx.r26.s32, ctx.xer);
	// bge cr6,0x82962bac
	if (!ctx.cr6.lt) goto loc_82962BAC;
loc_82962BA8:
	// li r30,-1
	ctx.r30.s64 = -1;
loc_82962BAC:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82977620) {
	REX_FUNC_PROLOGUE();
	// addi r3,r3,16
	ctx.r3.s64 = ctx.r3.s64 + 16;
	// b 0x82974b58
	REX_MUSTTAIL return sub_82974B58(ctx, base);
}

DEFINE_REX_FUNC(sub_82977708) {
	REX_FUNC_PROLOGUE();
	// addi r3,r3,4
	ctx.r3.s64 = ctx.r3.s64 + 4;
	// b 0x8296eb90
	REX_MUSTTAIL return sub_8296EB90(ctx, base);
}

DEFINE_REX_FUNC(sub_829779A0) {
	REX_FUNC_PROLOGUE();
	// addi r3,r3,-4
	ctx.r3.s64 = ctx.r3.s64 + -4;
	// b 0x82975598
	REX_MUSTTAIL return sub_82975598(ctx, base);
}

DEFINE_REX_FUNC(sub_82977D50) {
	REX_FUNC_PROLOGUE();
	// addi r3,r3,-16
	ctx.r3.s64 = ctx.r3.s64 + -16;
	// b 0x82977a18
	REX_MUSTTAIL return sub_82977A18(ctx, base);
}

DEFINE_REX_FUNC(sub_8297CF70) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x8297CF78;
	__savegprlr_14(ctx, base);
	// addi r20,r3,8
	ctx.r20.s64 = ctx.r3.s64 + 8;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r23,r3,4
	ctx.r23.s64 = ctx.r3.s64 + 4;
	// lfs f13,44(r3)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 44);
	ctx.f13.f64 = f64(temp.f32);
	// addi r24,r3,13
	ctx.r24.s64 = ctx.r3.s64 + 13;
	// addi r17,r3,28
	ctx.r17.s64 = ctx.r3.s64 + 28;
	// addi r18,r3,24
	ctx.r18.s64 = ctx.r3.s64 + 24;
	// lwz r10,0(r20)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r20.u32 + 0);
	// addi r19,r3,20
	ctx.r19.s64 = ctx.r3.s64 + 20;
	// lwz r4,0(r23)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r23.u32 + 0);
	// addi r22,r3,48
	ctx.r22.s64 = ctx.r3.s64 + 48;
	// lbz r11,0(r24)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// addi r27,r3,52
	ctx.r27.s64 = ctx.r3.s64 + 52;
	// lwz r9,0(r17)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r17.u32 + 0);
	// subf r25,r10,r4
	ctx.r25.u64 = ctx.r4.u64 - ctx.r10.u64;
	// lwz r31,0(r18)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r18.u32 + 0);
	// mullw r8,r11,r10
	ctx.r8.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r10.s32);
	// lwz r5,0(r19)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r19.u32 + 0);
	// lfs f12,0(r22)
	temp.u32 = REX_LOAD_U32(ctx.r22.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// subf r4,r9,r31
	ctx.r4.u64 = ctx.r31.u64 - ctx.r9.u64;
	// rlwinm r6,r9,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r10,r8,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 1) & 0xFFFFFFFE;
	// add r30,r6,r5
	ctx.r30.u64 = ctx.r6.u64 + ctx.r5.u64;
	// add r6,r10,r7
	ctx.r6.u64 = ctx.r10.u64 + ctx.r7.u64;
	// stw r4,-208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + -208, ctx.r4.u32);
	// dcbt r0,r6
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r10,r1,-208
	ctx.r10.s64 = ctx.r1.s64 + -208;
	// addi r9,r3,40
	ctx.r9.s64 = ctx.r3.s64 + 40;
	// rldicr r7,r8,32,63
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u64, 32) & 0xFFFFFFFFFFFFFFFF;
	// addi r21,r3,36
	ctx.r21.s64 = ctx.r3.s64 + 36;
	// addi r8,r1,-208
	ctx.r8.s64 = ctx.r1.s64 + -208;
	// lvlx v13,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vcfsx v11,v13,0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v11.f32, simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// std r7,-200(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -200, ctx.r7.u64);
	// lfd f0,-200(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -200);
	// fcfid f0,f0
	ctx.f0.f64 = f64(ctx.f0.s64);
	// addi r31,r1,-200
	ctx.r31.s64 = ctx.r1.s64 + -200;
	// addi r29,r1,-208
	ctx.r29.s64 = ctx.r1.s64 + -208;
	// lvlx v0,0,r21
	temp.u32 = ctx.r21.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r9,4
	ctx.r9.s64 = 4;
	// vsubfp v12,v12,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r7,r1,-200
	ctx.r7.s64 = ctx.r1.s64 + -200;
	// vspltw v13,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// li r28,4
	ctx.r28.s64 = 4;
	// li r5,0
	ctx.r5.s64 = 0;
	// fmul f12,f12,f0
	ctx.fpscr.DisableFlushModeUnconditional();
	ctx.f12.f64 = ctx.f12.f64 * ctx.f0.f64;
	// fmul f11,f13,f0
	ctx.f11.f64 = ctx.f13.f64 * ctx.f0.f64;
	// lfd f13,-14904(r10)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r10.u32 + -14904);
	// addi r10,r1,-176
	ctx.r10.s64 = ctx.r1.s64 + -176;
	// fdiv f13,f13,f0
	ctx.f13.f64 = ctx.f13.f64 / ctx.f0.f64;
	// fctidz f10,f12
	ctx.f10.s64 = std::isnan(ctx.f12.f64) ? i64(0x8000000000000000ULL) : (ctx.f12.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f12.f64));
	// stfd f10,0(r8)
	REX_STORE_U64(ctx.r8.u32 + 0, ctx.f10.u64);
	// fctidz f9,f11
	ctx.f9.s64 = std::isnan(ctx.f11.f64) ? i64(0x8000000000000000ULL) : (ctx.f11.f64 >= 0x1p63) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f11.f64));
	// stfd f9,0(r31)
	REX_STORE_U64(ctx.r31.u32 + 0, ctx.f9.u64);
	// lvlx v10,r29,r9
	temp.u32 = ctx.r29.u32 + ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// ld r31,-208(r1)
	ctx.r31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -208);
	// lvlx v9,r7,r28
	temp.u32 = ctx.r7.u32 + ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// ld r26,-200(r1)
	ctx.r26.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -200);
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrefp v0,v11
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_load_ps(ctx.v11.f32)));
	// vspltw v8,v10,0
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0xFF));
	// cmpdi cr6,r31,0
	ctx.cr6.Compare<i64>(ctx.r31.s64, 0, ctx.xer);
	// vspltw v9,v9,0
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), 0xFF));
	// vmulfp128 v0,v12,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vspltw v7,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// bge cr6,0x8297d128
	if (!ctx.cr6.lt) goto loc_8297D128;
loc_8297D08C:
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// ble cr6,0x8297d128
	if (!ctx.cr6.gt) goto loc_8297D128;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8297d10c
	if (ctx.cr6.eq) goto loc_8297D10C;
	// vspltisb v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_set1_epi8(char(0x1)));
	// mr r8,r6
	ctx.r8.u64 = ctx.r6.u64;
	// vspltisw v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_set1_epi32(int(0x0)));
	// mr r9,r27
	ctx.r9.u64 = ctx.r27.u64;
	// mr r7,r30
	ctx.r7.u64 = ctx.r30.u64;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// vsr v0,v8,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, rex::ppc::simd::ShiftRightBits(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// vsubfp v12,v12,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vcfux v0,v0,31
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(rex::ppc::simd::Convert<f32, u32>(simde_mm_load_si128((simde__m128i*)ctx.v0.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x30000000)))));
	// vsldoi v12,v13,v12,4
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8), 12));
	// vmulfp128 v0,v0,v12
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vsldoi v10,v0,v13,8
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8), 8));
loc_8297D0CC:
	// mr r29,r9
	ctx.r29.u64 = ctx.r9.u64;
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vupkhsh v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.s32, simde_mm_cvtepi16_epi32(simde_mm_unpackhi_epi64(simde_mm_load_si128((simde__m128i*)ctx.v0.s16), simde_mm_load_si128((simde__m128i*)ctx.v0.s16))));
	// mr r28,r7
	ctx.r28.u64 = ctx.r7.u64;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// addi r8,r8,2
	ctx.r8.s64 = ctx.r8.s64 + 2;
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r7,1024
	ctx.r7.s64 = ctx.r7.s64 + 1024;
	// vspltw v0,v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0xFF));
	// vcfsx v12,v11,15
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v11.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x38000000)))));
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// vrlimi128 v0,v12,8,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 228), 8));
	// vmsum3fp128 v0,v0,v10
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32), 0xEF));
	// stvewx v0,r0,r28
	ea = (ctx.r28.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v0.u32[3 - ((ea & 0xF) >> 2)]);
	// bne cr6,0x8297d0cc
	if (!ctx.cr6.eq) goto loc_8297D0CC;
loc_8297D10C:
	// add r31,r26,r31
	ctx.r31.u64 = ctx.r26.u64 + ctx.r31.u64;
	// vaddfp v13,v13,v7
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32)));
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// vadduwm v8,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_add_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r4,r4,-1
	ctx.r4.s64 = ctx.r4.s64 + -1;
	// cmpdi cr6,r31,0
	ctx.cr6.Compare<i64>(ctx.r31.s64, 0, ctx.xer);
	// blt cr6,0x8297d08c
	if (ctx.cr6.lt) goto loc_8297D08C;
loc_8297D128:
	// sradi r9,r31,63
	ctx.xer.ca = (ctx.r31.s64 < 0) & ((ctx.r31.u64 & 0x7FFFFFFFFFFFFFFF) != 0);
	ctx.r9.s64 = ctx.r31.s64 >> 63;
	// addi r28,r25,-1
	ctx.r28.s64 = ctx.r25.s64 + -1;
	// sradi r8,r31,32
	ctx.xer.ca = (ctx.r31.s64 < 0) & ((ctx.r31.u64 & 0xFFFFFFFF) != 0);
	ctx.r8.s64 = ctx.r31.s64 >> 32;
	// extsw r29,r28
	ctx.r29.s64 = ctx.r28.s32;
	// subf r10,r9,r8
	ctx.r10.u64 = ctx.r8.u64 - ctx.r9.u64;
	// cmpd cr6,r10,r29
	ctx.cr6.Compare<i64>(ctx.r10.s64, ctx.r29.s64, ctx.xer);
	// bge cr6,0x8297d234
	if (!ctx.cr6.lt) goto loc_8297D234;
loc_8297D144:
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// beq cr6,0x8297d380
	if (ctx.cr6.eq) goto loc_8297D380;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8297d1e8
	if (ctx.cr6.eq) goto loc_8297D1E8;
	// vspltisb v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_set1_epi8(char(0x1)));
	// extsw r9,r10
	ctx.r9.s64 = ctx.r10.s32;
	// vspltisw v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_set1_epi32(int(0x0)));
	// mr r7,r30
	ctx.r7.u64 = ctx.r30.u64;
	// addi r8,r9,1
	ctx.r8.s64 = ctx.r9.s64 + 1;
	// mullw r9,r9,r11
	ctx.r9.s64 = static_cast<i64>(ctx.r9.s32) * static_cast<i64>(ctx.r11.s32);
	// vsr v0,v8,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, rex::ppc::simd::ShiftRightBits(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// vsubfp v12,v12,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vcfux v0,v0,31
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(rex::ppc::simd::Convert<f32, u32>(simde_mm_load_si128((simde__m128i*)ctx.v0.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x30000000)))));
	// mullw r8,r8,r11
	ctx.r8.s64 = static_cast<i64>(ctx.r8.s32) * static_cast<i64>(ctx.r11.s32);
	// vsldoi v12,v13,v12,4
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8), 12));
	// vmulfp128 v0,v0,v12
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32)));
	// rlwinm r8,r8,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 1) & 0xFFFFFFFE;
	// rlwinm r9,r9,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// add r8,r8,r6
	ctx.r8.u64 = ctx.r8.u64 + ctx.r6.u64;
	// add r9,r9,r6
	ctx.r9.u64 = ctx.r9.u64 + ctx.r6.u64;
	// vsldoi v11,v0,v13,8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_alignr_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8), 8));
loc_8297D19C:
	// mr r16,r9
	ctx.r16.u64 = ctx.r9.u64;
	// mr r15,r8
	ctx.r15.u64 = ctx.r8.u64;
	// mr r14,r7
	ctx.r14.u64 = ctx.r7.u64;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// addi r9,r9,2
	ctx.r9.s64 = ctx.r9.s64 + 2;
	// lvlx v0,0,r16
	temp.u32 = ctx.r16.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r8,2
	ctx.r8.s64 = ctx.r8.s64 + 2;
	// vupkhsh v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.s32, simde_mm_cvtepi16_epi32(simde_mm_unpackhi_epi64(simde_mm_load_si128((simde__m128i*)ctx.v0.s16), simde_mm_load_si128((simde__m128i*)ctx.v0.s16))));
	// lvlx v12,0,r15
	temp.u32 = ctx.r15.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vupkhsh v12,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.s32, simde_mm_cvtepi16_epi32(simde_mm_unpackhi_epi64(simde_mm_load_si128((simde__m128i*)ctx.v12.s16), simde_mm_load_si128((simde__m128i*)ctx.v12.s16))));
	// addi r7,r7,1024
	ctx.r7.s64 = ctx.r7.s64 + 1024;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// vcfsx v0,v0,15
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v0.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x38000000)))));
	// vcfsx v12,v12,15
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v12.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x38000000)))));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// vrlimi128 v0,v12,8,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 228), 8));
	// vmsum3fp128 v0,v0,v11
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v11.f32), 0xEF));
	// stvewx v0,r0,r14
	ea = (ctx.r14.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v0.u32[3 - ((ea & 0xF) >> 2)]);
	// bne cr6,0x8297d19c
	if (!ctx.cr6.eq) goto loc_8297D19C;
loc_8297D1E8:
	// add r31,r26,r31
	ctx.r31.u64 = ctx.r26.u64 + ctx.r31.u64;
	// vaddfp v13,v13,v7
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32)));
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// vadduwm v8,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_add_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// sradi r10,r31,32
	ctx.xer.ca = (ctx.r31.s64 < 0) & ((ctx.r31.u64 & 0xFFFFFFFF) != 0);
	ctx.r10.s64 = ctx.r31.s64 >> 32;
	// addi r4,r4,-1
	ctx.r4.s64 = ctx.r4.s64 + -1;
	// extsw r7,r10
	ctx.r7.s64 = ctx.r10.s32;
	// mullw r9,r7,r11
	ctx.r9.s64 = static_cast<i64>(ctx.r7.s32) * static_cast<i64>(ctx.r11.s32);
	// rlwinm r9,r9,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// add r9,r9,r6
	ctx.r9.u64 = ctx.r9.u64 + ctx.r6.u64;
	// xor r8,r9,r5
	ctx.r8.u64 = ctx.r9.u64 ^ ctx.r5.u64;
	// rlwinm r7,r8,0,0,24
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0xFFFFFF80;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x8297d228
	if (ctx.cr6.eq) goto loc_8297D228;
	// li r5,128
	ctx.r5.s64 = 128;
	// dcbt r5,r9
loc_8297D228:
	// mr r5,r9
	ctx.r5.u64 = ctx.r9.u64;
	// cmpd cr6,r10,r29
	ctx.cr6.Compare<i64>(ctx.r10.s64, ctx.r29.s64, ctx.xer);
	// blt cr6,0x8297d144
	if (ctx.cr6.lt) goto loc_8297D144;
loc_8297D234:
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// beq cr6,0x8297d380
	if (ctx.cr6.eq) goto loc_8297D380;
	// cmpd cr6,r10,r29
	ctx.cr6.Compare<i64>(ctx.r10.s64, ctx.r29.s64, ctx.xer);
	// bne cr6,0x8297d368
	if (!ctx.cr6.eq) goto loc_8297D368;
	// mullw r4,r28,r11
	ctx.r4.s64 = static_cast<i64>(ctx.r28.s32) * static_cast<i64>(ctx.r11.s32);
	// rlwinm r9,r4,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// add r4,r9,r6
	ctx.r4.u64 = ctx.r9.u64 + ctx.r6.u64;
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// li r7,0
	ctx.r7.s64 = 0;
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// lfs f0,-14928(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -14928);
	ctx.f0.f64 = f64(temp.f32);
	// blt cr6,0x8297d314
	if (ctx.cr6.lt) goto loc_8297D314;
	// addi r9,r11,-4
	ctx.r9.s64 = ctx.r11.s64 + -4;
	// addi r8,r27,8
	ctx.r8.s64 = ctx.r27.s64 + 8;
	// rlwinm r7,r9,30,2,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 30) & 0x3FFFFFFF;
	// addi r9,r4,4
	ctx.r9.s64 = ctx.r4.s64 + 4;
	// addi r5,r7,1
	ctx.r5.s64 = ctx.r7.s64 + 1;
	// rlwinm r7,r5,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
loc_8297D280:
	// lhz r29,-4(r9)
	ctx.r29.u64 = REX_LOAD_U16(ctx.r9.u32 + -4);
	// addi r5,r5,-1
	ctx.r5.s64 = ctx.r5.s64 + -1;
	// extsh r29,r29
	ctx.r29.s64 = ctx.r29.s16;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// std r29,-200(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -200, ctx.r29.u64);
	// lfd f8,-200(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -200);
	// fcfid f7,f8
	ctx.f7.f64 = f64(ctx.f8.s64);
	// frsp f6,f7
	ctx.f6.f64 = f64(f32(ctx.f7.f64));
	// fmuls f5,f6,f0
	ctx.f5.f64 = f64(f32(ctx.f6.f64 * ctx.f0.f64));
	// stfs f5,-8(r8)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r8.u32 + -8, temp.u32);
	// lhz r29,-2(r9)
	ctx.r29.u64 = REX_LOAD_U16(ctx.r9.u32 + -2);
	// extsh r29,r29
	ctx.r29.s64 = ctx.r29.s16;
	// std r29,-208(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -208, ctx.r29.u64);
	// lfd f4,-208(r1)
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -208);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// frsp f2,f3
	ctx.f2.f64 = f64(f32(ctx.f3.f64));
	// fmuls f1,f2,f0
	ctx.f1.f64 = f64(f32(ctx.f2.f64 * ctx.f0.f64));
	// stfs f1,-4(r8)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r8.u32 + -4, temp.u32);
	// lhz r29,0(r9)
	ctx.r29.u64 = REX_LOAD_U16(ctx.r9.u32 + 0);
	// extsh r29,r29
	ctx.r29.s64 = ctx.r29.s16;
	// std r29,-192(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -192, ctx.r29.u64);
	// lfd f12,-192(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -192);
	// fcfid f11,f12
	ctx.f11.f64 = f64(ctx.f12.s64);
	// frsp f10,f11
	ctx.f10.f64 = f64(f32(ctx.f11.f64));
	// fmuls f9,f10,f0
	ctx.f9.f64 = f64(f32(ctx.f10.f64 * ctx.f0.f64));
	// stfs f9,0(r8)
	temp.f32 = f32(ctx.f9.f64);
	REX_STORE_U32(ctx.r8.u32 + 0, temp.u32);
	// lhz r29,2(r9)
	ctx.r29.u64 = REX_LOAD_U16(ctx.r9.u32 + 2);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// extsh r29,r29
	ctx.r29.s64 = ctx.r29.s16;
	// std r29,-176(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -176, ctx.r29.u64);
	// lfd f8,-176(r1)
	ctx.f8.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -176);
	// fcfid f7,f8
	ctx.f7.f64 = f64(ctx.f8.s64);
	// frsp f6,f7
	ctx.f6.f64 = f64(f32(ctx.f7.f64));
	// fmuls f5,f6,f0
	ctx.f5.f64 = f64(f32(ctx.f6.f64 * ctx.f0.f64));
	// stfs f5,4(r8)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r8.u32 + 4, temp.u32);
	// addi r8,r8,16
	ctx.r8.s64 = ctx.r8.s64 + 16;
	// bne cr6,0x8297d280
	if (!ctx.cr6.eq) goto loc_8297D280;
loc_8297D314:
	// cmplw cr6,r7,r11
	ctx.cr6.Compare<u32>(ctx.r7.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x8297d380
	if (!ctx.cr6.lt) goto loc_8297D380;
	// rlwinm r8,r7,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// rlwinm r9,r7,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 1) & 0xFFFFFFFE;
	// add r5,r8,r27
	ctx.r5.u64 = ctx.r8.u64 + ctx.r27.u64;
	// add r8,r9,r4
	ctx.r8.u64 = ctx.r9.u64 + ctx.r4.u64;
	// subf r9,r7,r11
	ctx.r9.u64 = ctx.r11.u64 - ctx.r7.u64;
loc_8297D330:
	// lhz r7,0(r8)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r8.u32 + 0);
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
	// addi r8,r8,2
	ctx.r8.s64 = ctx.r8.s64 + 2;
	// extsh r7,r7
	ctx.r7.s64 = ctx.r7.s16;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// std r7,-176(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -176, ctx.r7.u64);
	// lfd f4,-176(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f4.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -176);
	// fcfid f3,f4
	ctx.f3.f64 = f64(ctx.f4.s64);
	// frsp f2,f3
	ctx.f2.f64 = f64(f32(ctx.f3.f64));
	// fmuls f1,f2,f0
	ctx.f1.f64 = f64(f32(ctx.f2.f64 * ctx.f0.f64));
	// stfs f1,0(r5)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r5.u32 + 0, temp.u32);
	// addi r5,r5,4
	ctx.r5.s64 = ctx.r5.s64 + 4;
	// bne cr6,0x8297d330
	if (!ctx.cr6.eq) goto loc_8297D330;
	// b 0x8297d380
	goto loc_8297D380;
loc_8297D368:
	// extsw r9,r25
	ctx.r9.s64 = ctx.r25.s32;
	// cmpd cr6,r10,r9
	ctx.cr6.Compare<i64>(ctx.r10.s64, ctx.r9.s64, ctx.xer);
	// ble cr6,0x8297d380
	if (!ctx.cr6.gt) goto loc_8297D380;
	// subf r5,r9,r10
	ctx.r5.u64 = ctx.r10.u64 - ctx.r9.u64;
	// rldicr r9,r5,32,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r5.u64, 32) & 0xFFFFFFFF00000000;
	// add r31,r9,r31
	ctx.r31.u64 = ctx.r9.u64 + ctx.r31.u64;
loc_8297D380:
	// extsw r4,r10
	ctx.r4.s64 = ctx.r10.s32;
	// stvewx v13,r0,r21
	ea = (ctx.r21.u32) & ~0x3;
	REX_STORE_U32(ea, ctx.v13.u32[3 - ((ea & 0xF) >> 2)]);
	// rldicr r9,r10,32,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u64, 32) & 0xFFFFFFFF00000000;
	// lbz r8,0(r24)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r24.u32 + 0);
	// mullw r11,r4,r11
	ctx.r11.s64 = static_cast<i64>(ctx.r4.s32) * static_cast<i64>(ctx.r11.s32);
	// rlwinm r11,r11,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r10,r11,r6
	ctx.r10.u64 = ctx.r11.u64 + ctx.r6.u64;
	// subf r11,r9,r31
	ctx.r11.u64 = ctx.r31.u64 - ctx.r9.u64;
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// rotlwi r6,r8,1
	ctx.r6.u64 = __builtin_rotateleft32(ctx.r8.u32, 1);
	// subf r7,r9,r10
	ctx.r7.u64 = ctx.r10.u64 - ctx.r9.u64;
	// twllei r6,0
	if (ctx.r6.s32 == 0 || ctx.r6.u32 < 0u) ppc_trap(ctx, base, 0);
	// divwu r10,r7,r6
	ctx.r10.u64 = static_cast<u32>(ctx.r6.u32 ? ctx.r7.u32 / ctx.r6.u32 : 0);
	// std r11,-176(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -176, ctx.r11.u64);
	// lwz r11,0(r23)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r23.u32 + 0);
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// lfd f0,-176(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -176);
	// fcfid f12,f0
	ctx.f12.f64 = f64(ctx.f0.s64);
	// fmul f0,f12,f13
	ctx.f0.f64 = ctx.f12.f64 * ctx.f13.f64;
	// frsp f11,f0
	ctx.f11.f64 = f64(f32(ctx.f0.f64));
	// stfs f11,0(r22)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r22.u32 + 0, temp.u32);
	// bge cr6,0x8297d3dc
	if (!ctx.cr6.lt) goto loc_8297D3DC;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_8297D3DC:
	// lwz r8,0(r19)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r19.u32 + 0);
	// lwz r9,0(r18)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r18.u32 + 0);
	// subf r5,r8,r30
	ctx.r5.u64 = ctx.r30.u64 - ctx.r8.u64;
	// stw r11,0(r20)
	REX_STORE_U32(ctx.r20.u32 + 0, ctx.r11.u32);
	// rlwinm r8,r5,30,2,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 30) & 0x3FFFFFFF;
	// cmplw cr6,r8,r9
	ctx.cr6.Compare<u32>(ctx.r8.u32, ctx.r9.u32, ctx.xer);
	// bge cr6,0x8297d400
	if (!ctx.cr6.lt) goto loc_8297D400;
	// stw r8,0(r17)
	REX_STORE_U32(ctx.r17.u32 + 0, ctx.r8.u32);
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
loc_8297D400:
	// stw r9,0(r17)
	REX_STORE_U32(ctx.r17.u32 + 0, ctx.r9.u32);
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829ACFC8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x829ACFD0;
	__savegprlr_27(ctx, base);
	// addi r12,r1,-48
	ctx.r12.s64 = ctx.r1.s64 + -48;
	// bl 0x82a03a74
	ctx.lr = 0x829ACFD8;
	__savefpr_27(ctx, base);
	// stwu r1,-608(r1)
	ea = -608 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// fmr f28,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f28.f64 = ctx.f1.f64;
	// mr r31,r6
	ctx.r31.u64 = ctx.r6.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r29,r7
	ctx.r29.u64 = ctx.r7.u64;
	// mr r28,r8
	ctx.r28.u64 = ctx.r8.u64;
	// lfs f27,8484(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8484);
	ctx.f27.f64 = f64(temp.f32);
	// mr r27,r9
	ctx.r27.u64 = ctx.r9.u64;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// ble cr6,0x829ad044
	if (!ctx.cr6.gt) goto loc_829AD044;
	// lis r7,-32252
	ctx.r7.s64 = -2113667072;
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// subf r9,r10,r5
	ctx.r9.u64 = ctx.r5.u64 - ctx.r10.u64;
	// lfs f13,-29016(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -29016);
	ctx.f13.f64 = f64(temp.f32);
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// lfs f0,-9284(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -9284);
	ctx.f0.f64 = f64(temp.f32);
loc_829AD024:
	// lfsx f12,r9,r11
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	ctx.f12.f64 = f64(temp.f32);
	// addic. r10,r10,-1
	ctx.xer.ca = ctx.r10.u32 > 0;
	ctx.r10.s64 = ctx.r10.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// fmadds f12,f12,f0,f13
	ctx.f12.f64 = f64(f32(std::fma(ctx.f12.f64, ctx.f0.f64, ctx.f13.f64)));
	// fadds f12,f12,f27
	ctx.f12.f64 = f64(f32(ctx.f12.f64 + ctx.f27.f64));
	// fctiwz f12,f12
	ctx.f12.s64 = std::isnan(ctx.f12.f64) ? i64(INT_MIN) : (ctx.f12.f64 >= f64(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f12.f64));
	// stfiwx f12,0,r11
	REX_STORE_U32(ctx.r11.u32, ctx.f12.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bne 0x829ad024
	if (!ctx.cr0.eq) goto loc_829AD024;
loc_829AD044:
	// addi r4,r1,108
	ctx.r4.s64 = ctx.r1.s64 + 108;
	// addi r3,r1,104
	ctx.r3.s64 = ctx.r1.s64 + 104;
	// bl 0x829a93d8
	ctx.lr = 0x829AD050;
	sub_829A93D8(ctx, base);
	// lwz r9,104(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// stfs f28,96(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f28.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lwz r7,108(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 108);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r11,1
	ctx.r11.s64 = 1;
	// cmpwi cr6,r7,1
	ctx.cr6.Compare<i32>(ctx.r7.s32, 1, ctx.xer);
	// lfs f0,0(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f0,f28,f0
	ctx.f0.f64 = f64(f32(ctx.f28.f64 - ctx.f0.f64));
	// fmuls f13,f0,f0
	ctx.f13.f64 = f64(f32(ctx.f0.f64 * ctx.f0.f64));
	// ble cr6,0x829ad0e0
	if (!ctx.cr6.gt) goto loc_829AD0E0;
	// addi r8,r9,4
	ctx.r8.s64 = ctx.r9.s64 + 4;
loc_829AD07C:
	// lfs f0,0(r8)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f0,f28,f0
	ctx.f0.f64 = f64(f32(ctx.f28.f64 - ctx.f0.f64));
	// fmuls f0,f0,f0
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f0.f64));
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bge cr6,0x829ad098
	if (!ctx.cr6.lt) goto loc_829AD098;
	// fmr f13,f0
	ctx.f13.f64 = ctx.f0.f64;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
loc_829AD098:
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// cmpw cr6,r11,r7
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r7.s32, ctx.xer);
	// blt cr6,0x829ad07c
	if (ctx.cr6.lt) goto loc_829AD07C;
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// blt cr6,0x829ad0e0
	if (ctx.cr6.lt) goto loc_829AD0E0;
	// rlwinm r11,r10,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r8,r7,-1
	ctx.r8.s64 = ctx.r7.s64 + -1;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// cmplw cr6,r10,r8
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r8.u32, ctx.xer);
	// lfs f0,-4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f31,f13,f0
	ctx.f31.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// bge cr6,0x829ad0f4
	if (!ctx.cr6.lt) goto loc_829AD0F4;
	// lfs f13,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f0,f13,f0
	ctx.f0.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// fmuls f31,f0,f27
	ctx.f31.f64 = f64(f32(ctx.f0.f64 * ctx.f27.f64));
	// b 0x829ad0f4
	goto loc_829AD0F4;
loc_829AD0E0:
	// rlwinm r11,r10,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lfs f0,4(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f31,f0,f13
	ctx.f31.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
loc_829AD0F4:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// lfs f29,-11932(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11932);
	ctx.f29.f64 = f64(temp.f32);
	// ble cr6,0x829ad120
	if (!ctx.cr6.gt) goto loc_829AD120;
	// mr r10,r30
	ctx.r10.u64 = ctx.r30.u64;
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
loc_829AD10C:
	// lfs f0,0(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// addic. r11,r11,-1
	ctx.xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// fadds f29,f29,f0
	ctx.f29.f64 = f64(f32(ctx.f29.f64 + ctx.f0.f64));
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bne 0x829ad10c
	if (!ctx.cr0.eq) goto loc_829AD10C;
loc_829AD120:
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lfs f0,-552(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -552);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// fmuls f0,f31,f0
	ctx.f0.f64 = f64(f32(ctx.f31.f64 * ctx.f0.f64));
	// lfs f13,-24772(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24772);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,100(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// lfs f13,-12012(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12012);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// fsubs f2,f28,f0
	ctx.f2.f64 = f64(f32(ctx.f28.f64 - ctx.f0.f64));
	// fmuls f1,f31,f13
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f13.f64));
	// lfs f30,6420(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 6420);
	ctx.f30.f64 = f64(temp.f32);
	// fcmpu cr6,f2,f30
	ctx.cr6.Compare(ctx.f2.f64, ctx.f30.f64);
	// bge cr6,0x829ad15c
	if (!ctx.cr6.lt) goto loc_829AD15C;
	// fmr f2,f30
	ctx.f2.f64 = ctx.f30.f64;
loc_829AD15C:
	// fadds f3,f0,f28
	ctx.f3.f64 = f64(f32(ctx.f0.f64 + ctx.f28.f64));
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lfs f28,-12692(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12692);
	ctx.f28.f64 = f64(temp.f32);
	// fcmpu cr6,f3,f28
	ctx.cr6.Compare(ctx.f3.f64, ctx.f28.f64);
	// ble cr6,0x829ad174
	if (!ctx.cr6.gt) goto loc_829AD174;
	// fmr f3,f28
	ctx.f3.f64 = ctx.f28.f64;
loc_829AD174:
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// fmr f4,f29
	ctx.f4.f64 = ctx.f29.f64;
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// mr r8,r30
	ctx.r8.u64 = ctx.r30.u64;
	// mr r7,r31
	ctx.r7.u64 = ctx.r31.u64;
	// addi r6,r1,100
	ctx.r6.s64 = ctx.r1.s64 + 100;
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// bl 0x829addc0
	ctx.lr = 0x829AD194;
	sub_829ADDC0(ctx, base);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f0,10408(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10408);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fmuls f0,f31,f0
	ctx.f0.f64 = f64(f32(ctx.f31.f64 * ctx.f0.f64));
	// lfs f13,-14372(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14372);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f1,f31,f13
	ctx.f1.f64 = f64(f32(ctx.f31.f64 * ctx.f13.f64));
	// lfs f13,96(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f2,f13,f0
	ctx.f2.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// fcmpu cr6,f2,f30
	ctx.cr6.Compare(ctx.f2.f64, ctx.f30.f64);
	// bge cr6,0x829ad1c0
	if (!ctx.cr6.lt) goto loc_829AD1C0;
	// fmr f2,f30
	ctx.f2.f64 = ctx.f30.f64;
loc_829AD1C0:
	// fadds f3,f0,f13
	ctx.f3.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// fcmpu cr6,f3,f28
	ctx.cr6.Compare(ctx.f3.f64, ctx.f28.f64);
	// ble cr6,0x829ad1d0
	if (!ctx.cr6.gt) goto loc_829AD1D0;
	// fmr f3,f28
	ctx.f3.f64 = ctx.f28.f64;
loc_829AD1D0:
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// fmr f4,f29
	ctx.f4.f64 = ctx.f29.f64;
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// mr r8,r30
	ctx.r8.u64 = ctx.r30.u64;
	// mr r7,r31
	ctx.r7.u64 = ctx.r31.u64;
	// addi r6,r1,100
	ctx.r6.s64 = ctx.r1.s64 + 100;
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// bl 0x829addc0
	ctx.lr = 0x829AD1F0;
	sub_829ADDC0(ctx, base);
	// lfs f0,100(r1)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f0,f0,f27
	ctx.f0.f64 = f64(f32(ctx.f0.f64 * ctx.f27.f64));
	// stfs f29,0(r29)
	temp.f32 = f32(ctx.f29.f64);
	REX_STORE_U32(ctx.r29.u32 + 0, temp.u32);
	// li r3,0
	ctx.r3.s64 = 0;
	// fdivs f0,f0,f29
	ctx.f0.f64 = f64(f32(ctx.f0.f64 / ctx.f29.f64));
	// stfs f0,0(r27)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r27.u32 + 0, temp.u32);
	// lfs f0,96(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,0(r28)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r28.u32 + 0, temp.u32);
	// addi r1,r1,608
	ctx.r1.s64 = ctx.r1.s64 + 608;
	// addi r12,r1,-48
	ctx.r12.s64 = ctx.r1.s64 + -48;
	// bl 0x82a03ac0
	ctx.lr = 0x829AD21C;
	__restfpr_27(ctx, base);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829BEEC0) {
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
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// addi r31,r11,-13584
	ctx.r31.s64 = ctx.r11.s64 + -13584;
	// addi r11,r31,12
	ctx.r11.s64 = ctx.r31.s64 + 12;
	// addi r10,r31,12
	ctx.r10.s64 = ctx.r31.s64 + 12;
	// addi r9,r31,12
	ctx.r9.s64 = ctx.r31.s64 + 12;
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x829bef20
	if (!ctx.cr6.eq) goto loc_829BEF20;
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x829bef14
	if (ctx.cr6.eq) goto loc_829BEF14;
	// bl 0x829c8dd0
	ctx.lr = 0x829BEF0C;
	sub_829C8DD0(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
loc_829BEF14:
	// lis r10,-32009
	ctx.r10.s64 = -2097741824;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,-13580(r10)
	REX_STORE_U32(ctx.r10.u32 + -13580, ctx.r11.u32);
loc_829BEF20:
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

DEFINE_REX_FUNC(sub_829C2138) {
	REX_FUNC_PROLOGUE();
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lwz r11,96(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 96);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beqlr 
	if (ctx.cr0.eq) return;
	// lwz r3,4(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,402
	ctx.r4.s64 = 402;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_TAIL_INDIRECT_FUNC(ctx.ctr.u32);
}

DEFINE_REX_FUNC(sub_829C3D48) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x829C3D50;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r28,-32009
	ctx.r28.s64 = -2097741824;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,24372(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 24372);
	// bl 0x829c8e70
	ctx.lr = 0x829C3D64;
	sub_829C8E70(ctx, base);
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x829c3d80
	if (!ctx.cr6.eq) goto loc_829C3D80;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-28016
	ctx.r3.s64 = ctx.r11.s64 + -28016;
loc_829C3D74:
	// bl 0x829bd760
	ctx.lr = 0x829C3D78;
	sub_829BD760(ctx, base);
	// li r31,-1
	ctx.r31.s64 = -1;
	// b 0x829c3dcc
	goto loc_829C3DCC;
loc_829C3D80:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x829c3d98
	if (!ctx.cr6.eq) goto loc_829C3D98;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-28056
	ctx.r3.s64 = ctx.r11.s64 + -28056;
	// b 0x829c3d74
	goto loc_829C3D74;
loc_829C3D98:
	// lis r11,2
	ctx.r11.s64 = 131072;
	// addis r30,r31,2
	ctx.r30.s64 = ctx.r31.s64 + 131072;
	// ori r11,r11,24
	ctx.r11.u64 = ctx.r11.u64 | 24;
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r30,r30,8
	ctx.r30.s64 = ctx.r30.s64 + 8;
	// li r4,1
	ctx.r4.s64 = 1;
	// stdx r29,r31,r11
	REX_STORE_U64(ctx.r31.u32 + ctx.r11.u32, ctx.r29.u64);
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// stw r29,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r29.u32);
	// bl 0x829672b8
	ctx.lr = 0x829C3DC0;
	sub_829672B8(ctx, base);
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// bl 0x82967210
	ctx.lr = 0x829C3DC8;
	sub_82967210(ctx, base);
	// mr r31,r29
	ctx.r31.u64 = ctx.r29.u64;
loc_829C3DCC:
	// lwz r3,24372(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 24372);
	// bl 0x829c8ed8
	ctx.lr = 0x829C3DD4;
	sub_829C8ED8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829C7C20) {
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
	// bl 0x829bd7c0
	ctx.lr = 0x829C7C38;
	sub_829BD7C0(ctx, base);
	// bl 0x829bd8a8
	ctx.lr = 0x829C7C3C;
	sub_829BD8A8(ctx, base);
	// lis r30,-32009
	ctx.r30.s64 = -2097741824;
	// lwz r31,25772(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 25772);
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// bne cr6,0x829c7c60
	if (!ctx.cr6.eq) goto loc_829C7C60;
	// lis r11,-31911
	ctx.r11.s64 = -2091319296;
	// li r5,1728
	ctx.r5.s64 = 1728;
	// addi r3,r11,-27008
	ctx.r3.s64 = ctx.r11.s64 + -27008;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82a03370
	ctx.lr = 0x829C7C60;
	sub_82A03370(ctx, base);
loc_829C7C60:
	// addi r11,r31,1
	ctx.r11.s64 = ctx.r31.s64 + 1;
	// stw r11,25772(r30)
	REX_STORE_U32(ctx.r30.u32 + 25772, ctx.r11.u32);
	// bl 0x829bd8b8
	ctx.lr = 0x829C7C6C;
	sub_829BD8B8(ctx, base);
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

DEFINE_REX_FUNC(sub_829CB1B8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x829CB1C0;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// lwz r31,4(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// lwz r29,20(r30)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32 + 20);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c7218
	ctx.lr = 0x829CB1D8;
	sub_829C7218(ctx, base);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c7220
	ctx.lr = 0x829CB1E4;
	sub_829C7220(ctx, base);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c7238
	ctx.lr = 0x829CB1F0;
	sub_829C7238(ctx, base);
	// lbz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// beq cr6,0x829cb20c
	if (ctx.cr6.eq) goto loc_829CB20C;
	// cmpwi cr6,r11,3
	ctx.cr6.Compare<i32>(ctx.r11.s32, 3, ctx.xer);
	// bne cr6,0x829cb228
	if (!ctx.cr6.eq) goto loc_829CB228;
loc_829CB20C:
	// lbz r11,108(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 108);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x829cb228
	if (!ctx.cr6.eq) goto loc_829CB228;
	// li r4,-1
	ctx.r4.s64 = -1;
	// lwz r3,4(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// bl 0x829c71c8
	ctx.lr = 0x829CB224;
	sub_829C71C8(ctx, base);
	// b 0x829cb324
	goto loc_829CB324;
loc_829CB228:
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// lwz r5,80(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 80);
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r11,24(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CB248;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,80(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 80);
	// lwz r10,84(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// cmpw cr6,r10,r11
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
	// bge cr6,0x829cb264
	if (!ctx.cr6.lt) goto loc_829CB264;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-23552
	ctx.r3.s64 = ctx.r11.s64 + -23552;
	// bl 0x829bdad0
	ctx.lr = 0x829CB264;
	sub_829BDAD0(ctx, base);
loc_829CB264:
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r11,32(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CB280;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c71d0
	ctx.lr = 0x829CB28C;
	sub_829C71D0(ctx, base);
	// subf r4,r28,r26
	ctx.r4.u64 = ctx.r26.u64 - ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r4,144(r30)
	REX_STORE_U32(ctx.r30.u32 + 144, ctx.r4.u32);
	// bl 0x829c71c8
	ctx.lr = 0x829CB29C;
	sub_829C71C8(ctx, base);
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c71d8
	ctx.lr = 0x829CB2A8;
	sub_829C71D8(ctx, base);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c71a8
	ctx.lr = 0x829CB2B4;
	sub_829C71A8(ctx, base);
	// lbz r11,2(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 2);
	// cmplwi cr6,r11,2
	ctx.cr6.Compare<u32>(ctx.r11.u32, 2, ctx.xer);
	// bne cr6,0x829cb310
	if (!ctx.cr6.eq) goto loc_829CB310;
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r11,20(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CB2D4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r11,24(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CB2F4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r11,32(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x829CB310;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_829CB310:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c7328
	ctx.lr = 0x829CB318;
	sub_829C7328(ctx, base);
	// lwz r11,76(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 76);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,76(r30)
	REX_STORE_U32(ctx.r30.u32 + 76, ctx.r11.u32);
loc_829CB324:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829D7170) {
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
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x829e4188
	ctx.lr = 0x829D718C;
	sub_829E4188(ctx, base);
	// lwz r8,8216(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 8216);
	// li r31,0
	ctx.r31.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r4,r8,384
	ctx.r4.s64 = ctx.r8.s64 + 384;
	// lwz r11,376(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 376);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x829d7218
	if (!ctx.cr6.gt) goto loc_829D7218;
	// mr r7,r11
	ctx.r7.u64 = ctx.r11.u64;
loc_829D71AC:
	// lwz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// beq cr6,0x829d71c0
	if (ctx.cr6.eq) goto loc_829D71C0;
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// bne cr6,0x829d71e4
	if (!ctx.cr6.eq) goto loc_829D71E4;
loc_829D71C0:
	// lwz r11,88(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 88);
	// cmpwi cr6,r11,-1
	ctx.cr6.Compare<i32>(ctx.r11.s32, -1, ctx.xer);
	// bne cr6,0x829d71e4
	if (!ctx.cr6.eq) goto loc_829D71E4;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// bl 0x829d70e8
	ctx.lr = 0x829D71D8;
	sub_829D70E8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x829d71e4
	if (ctx.cr6.eq) goto loc_829D71E4;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
loc_829D71E4:
	// addi r7,r7,-1
	ctx.r7.s64 = ctx.r7.s64 + -1;
	// addi r4,r4,232
	ctx.r4.s64 = ctx.r4.s64 + 232;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// bne cr6,0x829d71ac
	if (!ctx.cr6.eq) goto loc_829D71AC;
	// cmpwi cr6,r9,1
	ctx.cr6.Compare<i32>(ctx.r9.s32, 1, ctx.xer);
	// bne cr6,0x829d7218
	if (!ctx.cr6.eq) goto loc_829D7218;
	// lwz r10,124(r8)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + 124);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x829d7218
	if (!ctx.cr6.eq) goto loc_829D7218;
	// lwz r9,128(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 128);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x829d7218
	if (!ctx.cr6.eq) goto loc_829D7218;
	// li r31,0
	ctx.r31.s64 = 0;
loc_829D7218:
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x829e4198
	ctx.lr = 0x829D7220;
	sub_829E4198(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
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

DEFINE_REX_FUNC(sub_829DE9A8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x829DE9B0;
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
	// bl 0x829de8a8
	ctx.lr = 0x829DE9C4;
	sub_829DE8A8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x829de9d8
	if (ctx.cr6.eq) goto loc_829DE9D8;
	// addi r11,r30,743
	ctx.r11.s64 = ctx.r30.s64 + 743;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// stwx r29,r10,r31
	REX_STORE_U32(ctx.r10.u32 + ctx.r31.u32, ctx.r29.u32);
loc_829DE9D8:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829E0DF0) {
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
	// bl 0x829d06c8
	ctx.lr = 0x829E0E08;
	sub_829D06C8(ctx, base);
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// beq cr6,0x829e0e30
	if (ctx.cr6.eq) goto loc_829E0E30;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-13212
	ctx.r3.s64 = ctx.r11.s64 + -13212;
	// bl 0x829d46e0
	ctx.lr = 0x829E0E1C;
	sub_829D46E0(ctx, base);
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
loc_829E0E30:
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829e0720
	ctx.lr = 0x829E0E3C;
	sub_829E0720(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829e0ba8
	ctx.lr = 0x829E0E44;
	sub_829E0BA8(ctx, base);
	// li r11,4
	ctx.r11.s64 = 4;
	// stw r11,1256(r31)
	REX_STORE_U32(ctx.r31.u32 + 1256, ctx.r11.u32);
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

DEFINE_REX_FUNC(sub_829E3328) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x829E3330;
	__savegprlr_29(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// li r11,0
	ctx.r11.s64 = 0;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r1,84
	ctx.r4.s64 = ctx.r1.s64 + 84;
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// lwz r29,8284(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 8284);
	// bl 0x829e2dc8
	ctx.lr = 0x829E3354;
	sub_829E2DC8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x829e339c
	if (!ctx.cr6.eq) goto loc_829E339C;
	// lwz r5,80(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// addi r6,r1,88
	ctx.r6.s64 = ctx.r1.s64 + 88;
	// lwz r4,84(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r5,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r5.u32);
	// lwz r10,60(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 60);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x829E337C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r4,88(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// bl 0x829e2e18
	ctx.lr = 0x829E3388;
	sub_829E2E18(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x829e339c
	if (!ctx.cr6.eq) goto loc_829E339C;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829e2e28
	ctx.lr = 0x829E3398;
	sub_829E2E28(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
loc_829E339C:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829E6F70) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x829E6F78;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// beq cr6,0x829e6ff4
	if (ctx.cr6.eq) goto loc_829E6FF4;
	// lis r11,-32099
	ctx.r11.s64 = -2103640064;
	// addi r5,r11,32560
	ctx.r5.s64 = ctx.r11.s64 + 32560;
	// bl 0x829e6ce0
	ctx.lr = 0x829E6F9C;
	sub_829E6CE0(ctx, base);
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// lis r11,-32099
	ctx.r11.s64 = -2103640064;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r5,r11,32664
	ctx.r5.s64 = ctx.r11.s64 + 32664;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r10,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r10.u32);
	// bl 0x829e6ce0
	ctx.lr = 0x829E6FB8;
	sub_829E6CE0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lis r10,-32098
	ctx.r10.s64 = -2103574528;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r5,r10,-32752
	ctx.r5.s64 = ctx.r10.s64 + -32752;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r11,4(r29)
	REX_STORE_U32(ctx.r29.u32 + 4, ctx.r11.u32);
	// bl 0x829e6ce0
	ctx.lr = 0x829E6FD4;
	sub_829E6CE0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lis r10,-32098
	ctx.r10.s64 = -2103574528;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r5,r10,-32648
	ctx.r5.s64 = ctx.r10.s64 + -32648;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// stw r11,8(r29)
	REX_STORE_U32(ctx.r29.u32 + 8, ctx.r11.u32);
	// bl 0x829e6ce0
	ctx.lr = 0x829E6FF0;
	sub_829E6CE0(ctx, base);
	// stw r3,12(r29)
	REX_STORE_U32(ctx.r29.u32 + 12, ctx.r3.u32);
loc_829E6FF4:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829EFF58) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lwz r11,664(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 664);
	// lwz r8,672(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 672);
	// lwz r7,476(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 476);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// lwz r6,480(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 480);
	// beq cr6,0x829f0034
	if (ctx.cr6.eq) goto loc_829F0034;
	// lwz r9,656(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 656);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x829f0034
	if (ctx.cr6.eq) goto loc_829F0034;
	// lwz r10,660(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 660);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x829f0034
	if (ctx.cr6.eq) goto loc_829F0034;
	// clrlwi r5,r11,25
	ctx.r5.u64 = ctx.r11.u32 & 0x7F;
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// bne cr6,0x829f0034
	if (!ctx.cr6.eq) goto loc_829F0034;
	// clrlwi r4,r9,25
	ctx.r4.u64 = ctx.r9.u32 & 0x7F;
	// cmpwi cr6,r4,0
	ctx.cr6.Compare<i32>(ctx.r4.s32, 0, ctx.xer);
	// bne cr6,0x829f0034
	if (!ctx.cr6.eq) goto loc_829F0034;
	// clrlwi r5,r10,25
	ctx.r5.u64 = ctx.r10.u32 & 0x7F;
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// bne cr6,0x829f0034
	if (!ctx.cr6.eq) goto loc_829F0034;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// beq cr6,0x829f0034
	if (ctx.cr6.eq) goto loc_829F0034;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x829f0034
	if (ctx.cr6.eq) goto loc_829F0034;
	// cmplw cr6,r9,r10
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x829f0034
	if (ctx.cr6.eq) goto loc_829F0034;
	// lhz r4,670(r3)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r3.u32 + 670);
	// extsh r10,r4
	ctx.r10.s64 = ctx.r4.s16;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// ble cr6,0x829f0034
	if (!ctx.cr6.gt) goto loc_829F0034;
	// lhz r11,668(r3)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r3.u32 + 668);
	// extsh r11,r11
	ctx.r11.s64 = ctx.r11.s16;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x829f0034
	if (!ctx.cr6.gt) goto loc_829F0034;
	// cmpwi cr6,r10,16384
	ctx.cr6.Compare<i32>(ctx.r10.s32, 16384, ctx.xer);
	// bgt cr6,0x829f0034
	if (ctx.cr6.gt) goto loc_829F0034;
	// cmpwi cr6,r11,16384
	ctx.cr6.Compare<i32>(ctx.r11.s32, 16384, ctx.xer);
	// bgt cr6,0x829f0034
	if (ctx.cr6.gt) goto loc_829F0034;
	// clrlwi r10,r10,25
	ctx.r10.u64 = ctx.r10.u32 & 0x7F;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x829f0034
	if (!ctx.cr6.eq) goto loc_829F0034;
	// clrlwi r9,r11,25
	ctx.r9.u64 = ctx.r11.u32 & 0x7F;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x829f0034
	if (!ctx.cr6.eq) goto loc_829F0034;
	// lwz r8,656(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 656);
	// addi r11,r3,688
	ctx.r11.s64 = ctx.r3.s64 + 688;
	// lwz r7,660(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 660);
	// lwz r6,664(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 664);
	// lwz r5,668(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 668);
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// stw r7,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r7.u32);
	// stw r6,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r6.u32);
	// stw r5,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r5.u32);
	// blr 
	return;
loc_829F0034:
	// addi r4,r7,15
	ctx.r4.s64 = ctx.r7.s64 + 15;
	// stw r8,696(r3)
	REX_STORE_U32(ctx.r3.u32 + 696, ctx.r8.u32);
	// addi r9,r6,15
	ctx.r9.s64 = ctx.r6.s64 + 15;
	// srawi r7,r4,4
	ctx.xer.ca = (ctx.r4.s32 < 0) & ((ctx.r4.u32 & 0xF) != 0);
	ctx.r7.s64 = ctx.r4.s32 >> 4;
	// addze r6,r7
	temp.s64 = ctx.r7.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r7.u32;
	ctx.r6.s64 = temp.s64;
	// rlwinm r11,r6,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r5,r11,127
	ctx.r5.s64 = ctx.r11.s64 + 127;
	// srawi r4,r5,7
	ctx.xer.ca = (ctx.r5.s32 < 0) & ((ctx.r5.u32 & 0x7F) != 0);
	ctx.r4.s64 = ctx.r5.s32 >> 7;
	// addze r10,r4
	temp.s64 = ctx.r4.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r4.u32;
	ctx.r10.s64 = temp.s64;
	// srawi r11,r11,1
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1) != 0);
	ctx.r11.s64 = ctx.r11.s32 >> 1;
	// rlwinm r4,r10,7,0,24
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 7) & 0xFFFFFF80;
	// addze r11,r11
	temp.s64 = ctx.r11.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r11.u32;
	ctx.r11.s64 = temp.s64;
	// addi r7,r11,127
	ctx.r7.s64 = ctx.r11.s64 + 127;
	// srawi r6,r7,7
	ctx.xer.ca = (ctx.r7.s32 < 0) & ((ctx.r7.u32 & 0x7F) != 0);
	ctx.r6.s64 = ctx.r7.s32 >> 7;
	// sth r4,702(r3)
	REX_STORE_U16(ctx.r3.u32 + 702, ctx.r4.u16);
	// addze r11,r6
	temp.s64 = ctx.r6.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r6.u32;
	ctx.r11.s64 = temp.s64;
	// srawi r5,r9,4
	ctx.xer.ca = (ctx.r9.s32 < 0) & ((ctx.r9.u32 & 0xF) != 0);
	ctx.r5.s64 = ctx.r9.s32 >> 4;
	// rlwinm r6,r11,7,0,24
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 7) & 0xFFFFFF80;
	// addze r9,r5
	temp.s64 = ctx.r5.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r5.u32;
	ctx.r9.s64 = temp.s64;
	// mullw r4,r9,r10
	ctx.r4.s64 = static_cast<i64>(ctx.r9.s32) * static_cast<i64>(ctx.r10.s32);
	// sth r6,700(r3)
	REX_STORE_U16(ctx.r3.u32 + 700, ctx.r6.u16);
	// rlwinm r10,r4,11,0,20
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 11) & 0xFFFFF800;
	// rlwinm r9,r9,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 4) & 0xFFFFFFF0;
	// add r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 + ctx.r8.u64;
	// srawi r8,r9,1
	ctx.xer.ca = (ctx.r9.s32 < 0) & ((ctx.r9.u32 & 0x1) != 0);
	ctx.r8.s64 = ctx.r9.s32 >> 1;
	// addze r7,r8
	temp.s64 = ctx.r8.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r8.u32;
	ctx.r7.s64 = temp.s64;
	// mullw r6,r7,r11
	ctx.r6.s64 = static_cast<i64>(ctx.r7.s32) * static_cast<i64>(ctx.r11.s32);
	// stw r10,688(r3)
	REX_STORE_U32(ctx.r3.u32 + 688, ctx.r10.u32);
	// rlwinm r11,r6,7,0,24
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 7) & 0xFFFFFF80;
	// add r5,r11,r10
	ctx.r5.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r5,692(r3)
	REX_STORE_U32(ctx.r3.u32 + 692, ctx.r5.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(__restvmx_85) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// li r11,-688
	ctx.r11.s64 = -688;
	// lvx128 v85,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v85.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-672
	ctx.r11.s64 = -672;
	// lvx128 v86,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v86.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-656
	ctx.r11.s64 = -656;
	// lvx128 v87,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v87.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-640
	ctx.r11.s64 = -640;
	// lvx128 v88,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v88.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-624
	ctx.r11.s64 = -624;
	// lvx128 v89,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v89.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-608
	ctx.r11.s64 = -608;
	// lvx128 v90,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v90.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-592
	ctx.r11.s64 = -592;
	// lvx128 v91,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v91.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-576
	ctx.r11.s64 = -576;
	// lvx128 v92,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v92.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-560
	ctx.r11.s64 = -560;
	// lvx128 v93,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v93.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-544
	ctx.r11.s64 = -544;
	// lvx128 v94,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v94.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-528
	ctx.r11.s64 = -528;
	// lvx128 v95,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v95.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-512
	ctx.r11.s64 = -512;
	// lvx128 v96,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v96.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-496
	ctx.r11.s64 = -496;
	// lvx128 v97,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v97.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-480
	ctx.r11.s64 = -480;
	// lvx128 v98,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v98.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-464
	ctx.r11.s64 = -464;
	// lvx128 v99,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v99.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-448
	ctx.r11.s64 = -448;
	// lvx128 v100,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v100.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-432
	ctx.r11.s64 = -432;
	// lvx128 v101,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v101.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-416
	ctx.r11.s64 = -416;
	// lvx128 v102,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v102.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-400
	ctx.r11.s64 = -400;
	// lvx128 v103,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v103.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-384
	ctx.r11.s64 = -384;
	// lvx128 v104,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v104.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-368
	ctx.r11.s64 = -368;
	// lvx128 v105,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v105.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-352
	ctx.r11.s64 = -352;
	// lvx128 v106,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v106.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-336
	ctx.r11.s64 = -336;
	// lvx128 v107,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v107.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-320
	ctx.r11.s64 = -320;
	// lvx128 v108,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v108.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-304
	ctx.r11.s64 = -304;
	// lvx128 v109,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v109.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-288
	ctx.r11.s64 = -288;
	// lvx128 v110,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v110.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-272
	ctx.r11.s64 = -272;
	// lvx128 v111,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v111.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-256
	ctx.r11.s64 = -256;
	// lvx128 v112,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v112.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-240
	ctx.r11.s64 = -240;
	// lvx128 v113,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v113.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-224
	ctx.r11.s64 = -224;
	// lvx128 v114,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v114.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-208
	ctx.r11.s64 = -208;
	// lvx128 v115,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v115.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-192
	ctx.r11.s64 = -192;
	// lvx128 v116,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v116.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-176
	ctx.r11.s64 = -176;
	// lvx128 v117,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v117.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-160
	ctx.r11.s64 = -160;
	// lvx128 v118,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v118.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-144
	ctx.r11.s64 = -144;
	// lvx128 v119,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v119.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-128
	ctx.r11.s64 = -128;
	// lvx128 v120,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v120.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-112
	ctx.r11.s64 = -112;
	// lvx128 v121,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v121.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,-96
	ctx.r11.s64 = -96;
	// lvx128 v122,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v122.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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

DEFINE_REX_FUNC(sub_82A162D8) {
	REX_FUNC_PROLOGUE();
	// addi r11,r4,11
	ctx.r11.s64 = ctx.r4.s64 + 11;
	// rlwinm r11,r11,4,0,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// lbzx r11,r11,r3
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r3.u32);
	// extsb r3,r11
	ctx.r3.s64 = ctx.r11.s8;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A17608) {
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
	ctx.lr = 0x82A17620;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31969
	ctx.r11.s64 = -2095120384;
	// addi r11,r11,-19240
	ctx.r11.s64 = ctx.r11.s64 + -19240;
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

DEFINE_REX_FUNC(sub_82A189C0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-26976
	ctx.r3.s64 = ctx.r11.s64 + -26976;
	// b 0x829ffb20
	REX_MUSTTAIL return sub_829FFB20(ctx, base);
}

DEFINE_REX_FUNC(sub_82A18F10) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r11,15100
	ctx.r11.s64 = ctx.r11.s64 + 15100;
	// lis r9,-32074
	ctx.r9.s64 = -2102001664;
	// addi r3,r9,-25944
	ctx.r3.s64 = ctx.r9.s64 + -25944;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r10,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// stw r10,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r10.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r10,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,24(r11)
	REX_STORE_U32(ctx.r11.u32 + 24, ctx.r10.u32);
	// stw r10,28(r11)
	REX_STORE_U32(ctx.r11.u32 + 28, ctx.r10.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r10,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r10.u32);
	// stw r10,40(r11)
	REX_STORE_U32(ctx.r11.u32 + 40, ctx.r10.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r10,44(r11)
	REX_STORE_U32(ctx.r11.u32 + 44, ctx.r10.u32);
	// b 0x829ffb20
	REX_MUSTTAIL return sub_829FFB20(ctx, base);
}

DEFINE_REX_FUNC(sub_82A1BB58) {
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
	// addi r11,r11,-20896
	ctx.r11.s64 = ctx.r11.s64 + -20896;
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

DEFINE_REX_FUNC(sub_82A1F360) {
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
	// addi r11,r11,-3488
	ctx.r11.s64 = ctx.r11.s64 + -3488;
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

DEFINE_REX_FUNC(sub_82A22E18) {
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
	// addi r11,r11,14560
	ctx.r11.s64 = ctx.r11.s64 + 14560;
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

DEFINE_REX_FUNC(sub_82A26B08) {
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
	// addi r11,r11,-32768
	ctx.r11.s64 = ctx.r11.s64 + -32768;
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

DEFINE_REX_FUNC(sub_82A2A998) {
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
	// addi r11,r11,-13120
	ctx.r11.s64 = ctx.r11.s64 + -13120;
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

DEFINE_REX_FUNC(sub_82A2E918) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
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
	// lfs f0,-32604(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -32604);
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
	// addi r11,r11,6944
	ctx.r11.s64 = ctx.r11.s64 + 6944;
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

DEFINE_REX_FUNC(sub_82A32BD8) {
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
	// addi r11,r11,27328
	ctx.r11.s64 = ctx.r11.s64 + 27328;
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

DEFINE_REX_FUNC(sub_82A36830) {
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
	ctx.lr = 0x82A36848;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31937
	ctx.r11.s64 = -2093023232;
	// addi r11,r11,17928
	ctx.r11.s64 = ctx.r11.s64 + 17928;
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

DEFINE_REX_FUNC(sub_82A371C8) {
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
	ctx.lr = 0x82A371E0;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31937
	ctx.r11.s64 = -2093023232;
	// addi r11,r11,29196
	ctx.r11.s64 = ctx.r11.s64 + 29196;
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

DEFINE_REX_FUNC(sub_82A38AB8) {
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
	ctx.lr = 0x82A38AD0;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,-32744
	ctx.r11.s64 = ctx.r11.s64 + -32744;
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

DEFINE_REX_FUNC(sub_82A3BDA0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lfs f0,21452(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21452);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lfs f13,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// lfs f12,-2964(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2964);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// fnmsubs f0,f0,f13,f12
	ctx.f0.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f13.f64, -ctx.f12.f64)));
	// stfs f0,-2800(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -2800, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A3D1A0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// lfs f0,-2376(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2376);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-6088(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6088);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,-1624(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -1624, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A3ED78) {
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
	ctx.lr = 0x82A3ED90;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r11,r11,2868
	ctx.r11.s64 = ctx.r11.s64 + 2868;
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

DEFINE_REX_FUNC(sub_82A43670) {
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
	// lfs f0,-4884(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4884);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-4888(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4888);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,-19248
	ctx.r11.s64 = ctx.r11.s64 + -19248;
	// lfs f0,-4880(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -4880);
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

DEFINE_REX_FUNC(sub_82A47EF0) {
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
	// lfs f0,-4508(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4508);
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
	// addi r11,r11,-432
	ctx.r11.s64 = ctx.r11.s64 + -432;
	// lfs f0,-4504(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -4504);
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

DEFINE_REX_FUNC(sub_82A4CAF0) {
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
	// addi r11,r11,19984
	ctx.r11.s64 = ctx.r11.s64 + 19984;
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

DEFINE_REX_FUNC(sub_82A56478) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82A56480;
	__savegprlr_28(ctx, base);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// addi r10,r11,-11580
	ctx.r10.s64 = ctx.r11.s64 + -11580;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// addi r7,r1,-80
	ctx.r7.s64 = ctx.r1.s64 + -80;
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// lfs f0,0(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lfs f13,-2972(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2972);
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
	// lfs f11,19332(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 19332);
	ctx.f11.f64 = f64(temp.f32);
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// lfs f12,-2976(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2976);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-31932
	ctx.r11.s64 = -2092695552;
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,14976
	ctx.r11.s64 = ctx.r11.s64 + 14976;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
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
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,19324(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 19324);
	ctx.f12.f64 = f64(temp.f32);
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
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
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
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
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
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
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82A9F050) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82A9F058;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31924
	ctx.r11.s64 = -2092171264;
	// li r29,1
	ctx.r29.s64 = 1;
	// addi r11,r11,-4592
	ctx.r11.s64 = ctx.r11.s64 + -4592;
	// li r27,-1
	ctx.r27.s64 = -1;
	// addi r31,r11,36
	ctx.r31.s64 = ctx.r11.s64 + 36;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// li r30,0
	ctx.r30.s64 = 0;
	// addi r28,r11,-5080
	ctx.r28.s64 = ctx.r11.s64 + -5080;
loc_82A9F07C:
	// lis r11,-32171
	ctx.r11.s64 = -2108358656;
	// stw r27,-4(r31)
	REX_STORE_U32(ctx.r31.u32 + -4, ctx.r27.u32);
	// li r5,14
	ctx.r5.s64 = 14;
	// stw r30,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r30.u32);
	// addi r6,r11,16312
	ctx.r6.s64 = ctx.r11.s64 + 16312;
	// stw r30,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
	// li r4,64
	ctx.r4.s64 = 64;
	// stw r30,-32(r31)
	REX_STORE_U32(ctx.r31.u32 + -32, ctx.r30.u32);
	// addi r3,r31,28
	ctx.r3.s64 = ctx.r31.s64 + 28;
	// stw r30,-28(r31)
	REX_STORE_U32(ctx.r31.u32 + -28, ctx.r30.u32);
	// stw r30,-24(r31)
	REX_STORE_U32(ctx.r31.u32 + -24, ctx.r30.u32);
	// stw r30,-20(r31)
	REX_STORE_U32(ctx.r31.u32 + -20, ctx.r30.u32);
	// stw r30,-16(r31)
	REX_STORE_U32(ctx.r31.u32 + -16, ctx.r30.u32);
	// stw r30,-12(r31)
	REX_STORE_U32(ctx.r31.u32 + -12, ctx.r30.u32);
	// stw r30,-8(r31)
	REX_STORE_U32(ctx.r31.u32 + -8, ctx.r30.u32);
	// stw r28,-36(r31)
	REX_STORE_U32(ctx.r31.u32 + -36, ctx.r28.u32);
	// bl 0x822f0000
	ctx.lr = 0x82A9F0C0;
	sub_822F0000(ctx, base);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// stw r30,928(r31)
	REX_STORE_U32(ctx.r31.u32 + 928, ctx.r30.u32);
	// stw r30,1020(r31)
	REX_STORE_U32(ctx.r31.u32 + 1020, ctx.r30.u32);
	// addi r31,r31,1104
	ctx.r31.s64 = ctx.r31.s64 + 1104;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// bge cr6,0x82a9f07c
	if (!ctx.cr6.lt) goto loc_82A9F07C;
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-20312
	ctx.r3.s64 = ctx.r11.s64 + -20312;
	// bl 0x829ffb20
	ctx.lr = 0x82A9F0E4;
	sub_829FFB20(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82AAB1D0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r11,-7524
	ctx.r10.s64 = ctx.r11.s64 + -7524;
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// addi r9,r11,-28352
	ctx.r9.s64 = ctx.r11.s64 + -28352;
	// lis r11,-31926
	ctx.r11.s64 = -2092302336;
	// addi r11,r11,28480
	ctx.r11.s64 = ctx.r11.s64 + 28480;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r10.u32);
	// stw r10,24(r11)
	REX_STORE_U32(ctx.r11.u32 + 24, ctx.r10.u32);
	// stw r10,28(r11)
	REX_STORE_U32(ctx.r11.u32 + 28, ctx.r10.u32);
	// stw r10,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r10.u32);
	// stw r10,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r10.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r10,96(r11)
	REX_STORE_U32(ctx.r11.u32 + 96, ctx.r10.u32);
	// stw r10,100(r11)
	REX_STORE_U32(ctx.r11.u32 + 100, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,124(r11)
	REX_STORE_U32(ctx.r11.u32 + 124, ctx.r10.u32);
	// stw r9,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r9.u32);
	// li r12,80
	ctx.r12.s64 = 80;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,64
	ctx.r12.s64 = 64;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82AAECE0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31924
	ctx.r11.s64 = -2092171264;
	// lis r9,-32232
	ctx.r9.s64 = -2112356352;
	// addi r11,r11,624
	ctx.r11.s64 = ctx.r11.s64 + 624;
	// li r10,10
	ctx.r10.s64 = 10;
	// addi r11,r11,44
	ctx.r11.s64 = ctx.r11.s64 + 44;
	// lfs f0,-11580(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
loc_82AAECF8:
	// stfs f0,-8(r11)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -8, temp.u32);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stfs f0,-12(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -12, temp.u32);
	// stfs f0,0(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// stfs f0,-4(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -4, temp.u32);
	// stfs f0,8(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 8, temp.u32);
	// stfs f0,4(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 4, temp.u32);
	// stfs f0,16(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// stfs f0,12(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 12, temp.u32);
	// stfs f0,24(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
	// stfs f0,20(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// stfs f0,32(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 32, temp.u32);
	// stfs f0,28(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 28, temp.u32);
	// addi r11,r11,80
	ctx.r11.s64 = ctx.r11.s64 + 80;
	// bge cr6,0x82aaecf8
	if (!ctx.cr6.lt) goto loc_82AAECF8;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82AAFDD8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82AAFDE0;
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
	// lfs f10,11116(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 11116);
	ctx.f10.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f10,-80(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// lfs f13,-2916(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2916);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,-3204(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3204);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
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
	// lfs f11,11112(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 11112);
	ctx.f11.f64 = f64(temp.f32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r11,-31923
	ctx.r11.s64 = -2092105728;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// addi r11,r11,-21664
	ctx.r11.s64 = ctx.r11.s64 + -21664;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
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
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f11,11108(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11108);
	ctx.f11.f64 = f64(temp.f32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,16
	ctx.r12.s64 = 16;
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
	// stfs f10,-68(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f11,-76(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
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
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f10,11104(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11104);
	ctx.f10.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// lfs f9,11100(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11100);
	ctx.f9.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f8,11096(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11096);
	ctx.f8.f64 = f64(temp.f32);
	// stfs f9,-72(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f8,-80(r1)
	temp.f32 = f32(ctx.f8.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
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
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-80
	ctx.r31.s64 = ctx.r1.s64 + -80;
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
	// stfs f9,-72(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f9,11092(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11092);
	ctx.f9.f64 = f64(temp.f32);
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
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
	// stfs f9,-80(r1)
	temp.f32 = f32(ctx.f9.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,80
	ctx.r12.s64 = 80;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,96
	ctx.r12.s64 = 96;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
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
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f10,11088(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11088);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r5,r1,-68
	ctx.r5.s64 = ctx.r1.s64 + -68;
	// addi r4,r1,-72
	ctx.r4.s64 = ctx.r1.s64 + -72;
	// addi r3,r1,-76
	ctx.r3.s64 = ctx.r1.s64 + -76;
	// li r12,112
	ctx.r12.s64 = 112;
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
	// lfs f12,11084(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11084);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f9,11080(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11080);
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
	// lvlx v12,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// lvlx v11,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// lvlx v0,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// lvlx v13,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,11076(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11076);
	ctx.f12.f64 = f64(temp.f32);
	// addi r10,r1,-80
	ctx.r10.s64 = ctx.r1.s64 + -80;
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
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
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,11072(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11072);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,160
	ctx.r12.s64 = 160;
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
	// lfs f11,11068(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11068);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,176
	ctx.r12.s64 = 176;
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
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r9,r1,-80
	ctx.r9.s64 = ctx.r1.s64 + -80;
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f10,11064(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11064);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// li r12,192
	ctx.r12.s64 = 192;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v12,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lvlx v0,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-72
	ctx.r31.s64 = ctx.r1.s64 + -72;
	// lvlx v13,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r30,r1,-68
	ctx.r30.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f11,11060(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11060);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r29,r1,-80
	ctx.r29.s64 = ctx.r1.s64 + -80;
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r28,r1,-76
	ctx.r28.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// li r12,208
	ctx.r12.s64 = 208;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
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
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r7,r1,-68
	ctx.r7.s64 = ctx.r1.s64 + -68;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,224
	ctx.r12.s64 = 224;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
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
	// lfs f11,11056(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11056);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f11,-72(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,11052(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11052);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r12,240
	ctx.r12.s64 = 240;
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
	// lvlx v11,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f11,-68(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f11,11048(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11048);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v13,v0,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 78), 3));
	// li r12,256
	ctx.r12.s64 = 256;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f10,11044(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11044);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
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
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// li r12,272
	ctx.r12.s64 = 272;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,-72
	ctx.r9.s64 = ctx.r1.s64 + -72;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-72
	ctx.r4.s64 = ctx.r1.s64 + -72;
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
	// stfs f10,-72(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r3,r1,-68
	ctx.r3.s64 = ctx.r1.s64 + -68;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,288
	ctx.r12.s64 = 288;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-80
	ctx.r7.s64 = ctx.r1.s64 + -80;
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r6,r1,-80
	ctx.r6.s64 = ctx.r1.s64 + -80;
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f10,11040(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11040);
	ctx.f10.f64 = f64(temp.f32);
	// stfs f10,-76(r1)
	temp.f32 = f32(ctx.f10.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// li r12,304
	ctx.r12.s64 = 304;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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
	// lvlx v0,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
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
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,320
	ctx.r12.s64 = 320;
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
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,11036(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11036);
	ctx.f12.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f11,11032(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11032);
	ctx.f11.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// li r12,336
	ctx.r12.s64 = 336;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f11,-80(r1)
	temp.f32 = f32(ctx.f11.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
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
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f0,11028(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 11028);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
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
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,368
	ctx.r12.s64 = 368;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82B222F0) {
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
	// lfs f13,4788(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4788);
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
	// lfs f13,20696(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20696);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lvlx v4,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-36
	ctx.r4.s64 = ctx.r1.s64 + -36;
	// stfs f13,-48(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// vrlimi128 v11,v4,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v4.f32), 57), 4));
	// stfs f0,-36(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// addi r3,r1,-48
	ctx.r3.s64 = ctx.r1.s64 + -48;
	// stfs f0,-40(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-44(r1)
	temp.f32 = f32(ctx.f0.f64);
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
	// lvlx v2,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f13,-48(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// vrlimi128 v9,v2,4,3
	simde_mm_store_ps(ctx.v9.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v2.f32), 57), 4));
	// lfs f13,-14688(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14688);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-36(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -36, temp.u32);
	// vrlimi128 v10,v9,3,2
	simde_mm_store_ps(ctx.v10.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 78), 3));
	// lfs f13,20692(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20692);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-40(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -40, temp.u32);
	// lfs f13,20688(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20688);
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
	// vrlimi128 v8,v13,3,2
	simde_mm_store_ps(ctx.v8.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r11,r11,-19264
	ctx.r11.s64 = ctx.r11.s64 + -19264;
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

DEFINE_REX_FUNC(sub_82B28880) {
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
	// lfs f13,21808(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21808);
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
	// lfs f0,21796(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21796);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,21804(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 21804);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r11,-17168
	ctx.r3.s64 = ctx.r11.s64 + -17168;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// lfs f0,21800(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 21800);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,-9040
	ctx.r11.s64 = ctx.r11.s64 + -9040;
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
	// addi r9,r9,9604
	ctx.r9.s64 = ctx.r9.s64 + 9604;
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
	ctx.lr = 0x82B28974;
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

DEFINE_REX_FUNC(sub_82B2D9F8) {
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
	// li r4,67
	ctx.r4.s64 = 67;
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
	// addi r5,r11,-12880
	ctx.r5.s64 = ctx.r11.s64 + -12880;
	// lis r11,-31916
	ctx.r11.s64 = -2091646976;
	// addi r3,r11,-17728
	ctx.r3.s64 = ctx.r11.s64 + -17728;
	// bl 0x825d21f8
	ctx.lr = 0x82B2DA40;
	sub_825D21F8(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-15200
	ctx.r3.s64 = ctx.r11.s64 + -15200;
	// bl 0x829ffb20
	ctx.lr = 0x82B2DA4C;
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

DEFINE_REX_FUNC(sub_82B2E968) {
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
	// li r4,47
	ctx.r4.s64 = 47;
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
	// addi r5,r11,-9840
	ctx.r5.s64 = ctx.r11.s64 + -9840;
	// lis r11,-31917
	ctx.r11.s64 = -2091712512;
	// addi r3,r11,30592
	ctx.r3.s64 = ctx.r11.s64 + 30592;
	// bl 0x825d21f8
	ctx.lr = 0x82B2E9B0;
	sub_825D21F8(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-14288
	ctx.r3.s64 = ctx.r11.s64 + -14288;
	// bl 0x829ffb20
	ctx.lr = 0x82B2E9BC;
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

DEFINE_REX_FUNC(sub_82B30710) {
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
	// li r4,201
	ctx.r4.s64 = 201;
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
	// addi r5,r11,-4000
	ctx.r5.s64 = ctx.r11.s64 + -4000;
	// lis r11,-31916
	ctx.r11.s64 = -2091646976;
	// addi r3,r11,-29920
	ctx.r3.s64 = ctx.r11.s64 + -29920;
	// bl 0x825d21f8
	ctx.lr = 0x82B30758;
	sub_825D21F8(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-12536
	ctx.r3.s64 = ctx.r11.s64 + -12536;
	// bl 0x829ffb20
	ctx.lr = 0x82B30764;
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

DEFINE_REX_FUNC(sub_82B35C88) {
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
	// lfs f13,-6516(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6516);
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
	// lfs f0,23284(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23284);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,23292(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 23292);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r11,-11144
	ctx.r3.s64 = ctx.r11.s64 + -11144;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// lfs f0,23288(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 23288);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,7600
	ctx.r11.s64 = ctx.r11.s64 + 7600;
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
	// addi r9,r9,13804
	ctx.r9.s64 = ctx.r9.s64 + 13804;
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
	ctx.lr = 0x82B35D7C;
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

DEFINE_REX_FUNC(sub_82B3A5D0) {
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
	// lfs f0,23560(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23560);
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
	// lfs f0,23556(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23556);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lfs f0,23552(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23552);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,22384
	ctx.r11.s64 = ctx.r11.s64 + 22384;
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

DEFINE_REX_FUNC(sub_82B3E850) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82B3E858;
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
	// lfs f13,-11016(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11016);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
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
	// lfs f12,10380(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10380);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32049
	ctx.r11.s64 = -2100363264;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,-29544(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -29544);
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
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-72
	ctx.r7.s64 = ctx.r1.s64 + -72;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f13,-10244(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -10244);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// addi r11,r11,-19072
	ctx.r11.s64 = ctx.r11.s64 + -19072;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f13,24088(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24088);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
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
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f13,24084(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24084);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f13,18828(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 18828);
	ctx.f13.f64 = f64(temp.f32);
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
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f13,24080(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24080);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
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
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// addi r8,r1,-80
	ctx.r8.s64 = ctx.r1.s64 + -80;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// lfs f12,-32604(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -32604);
	ctx.f12.f64 = f64(temp.f32);
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r31,r1,-80
	ctx.r31.s64 = ctx.r1.s64 + -80;
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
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
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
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
	// lvlx v11,0,r10
	temp.u32 = ctx.r10.u32;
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
	// li r12,80
	ctx.r12.s64 = 80;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltisw v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_set1_epi32(int(0x0)));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,192
	ctx.r12.s64 = 192;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,208
	ctx.r12.s64 = 208;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,144
	ctx.r12.s64 = 144;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82B57758) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31913
	ctx.r11.s64 = -2091450368;
	// lis r9,-32214
	ctx.r9.s64 = -2111176704;
	// addi r10,r11,25584
	ctx.r10.s64 = ctx.r11.s64 + 25584;
	// li r11,79
	ctx.r11.s64 = 79;
	// addi r9,r9,5252
	ctx.r9.s64 = ctx.r9.s64 + 5252;
loc_82B5776C:
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,80
	ctx.r10.s64 = ctx.r10.s64 + 80;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bge cr6,0x82b5776c
	if (!ctx.cr6.lt) goto loc_82B5776C;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B57840) {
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
	// lis r11,-31913
	ctx.r11.s64 = -2091450368;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,32000
	ctx.r11.s64 = ctx.r11.s64 + 32000;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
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

DEFINE_REX_FUNC(sub_82B58A50) {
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
	ctx.lr = 0x82B58A68;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r11,r11,-11928
	ctx.r11.s64 = ctx.r11.s64 + -11928;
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

DEFINE_REX_FUNC(sub_82B59358) {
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
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// addi r11,r11,-6904
	ctx.r11.s64 = ctx.r11.s64 + -6904;
	// addi r3,r11,4
	ctx.r3.s64 = ctx.r11.s64 + 4;
	// bl 0x82b5e27c
	ctx.lr = 0x82B59374;
	__imp__RtlInitializeCriticalSection(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-8336
	ctx.r3.s64 = ctx.r11.s64 + -8336;
	// bl 0x829ffb20
	ctx.lr = 0x82B59380;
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

DEFINE_REX_FUNC(sub_82B5A0B8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,7136
	ctx.r11.s64 = ctx.r11.s64 + 7136;
	// lwz r10,12(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// b 0x82444330
	REX_MUSTTAIL return sub_82444330(ctx, base);
}

DEFINE_REX_FUNC(sub_82B5A2D8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r11,r11,-3096
	ctx.r11.s64 = ctx.r11.s64 + -3096;
	// addi r3,r11,24
	ctx.r3.s64 = ctx.r11.s64 + 24;
	// b 0x824bbe70
	REX_MUSTTAIL return sub_824BBE70(ctx, base);
}

DEFINE_REX_FUNC(sub_82B5A458) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32022
	ctx.r10.s64 = -2098593792;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-7472(r10)
	REX_STORE_U32(ctx.r10.u32 + -7472, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5A608) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31931
	ctx.r10.s64 = -2092630016;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,-29632(r10)
	REX_STORE_U32(ctx.r10.u32 + -29632, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5A9C8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31931
	ctx.r10.s64 = -2092630016;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,384(r10)
	REX_STORE_U32(ctx.r10.u32 + 384, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5ADE8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// lis r9,-32214
	ctx.r9.s64 = -2111176704;
	// addi r11,r11,-5936
	ctx.r11.s64 = ctx.r11.s64 + -5936;
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r11,r11,40
	ctx.r11.s64 = ctx.r11.s64 + 40;
	// addi r9,r9,-11264
	ctx.r9.s64 = ctx.r9.s64 + -11264;
loc_82B5AE00:
	// addi r11,r11,-20
	ctx.r11.s64 = ctx.r11.s64 + -20;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// bge cr6,0x82b5ae00
	if (!ctx.cr6.lt) goto loc_82B5AE00;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5B900) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-12400(r10)
	REX_STORE_U32(ctx.r10.u32 + -12400, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5BC60) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-9520(r10)
	REX_STORE_U32(ctx.r10.u32 + -9520, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5C080) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-6000(r10)
	REX_STORE_U32(ctx.r10.u32 + -6000, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5C4D0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,-18176(r10)
	REX_STORE_U32(ctx.r10.u32 + -18176, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5C950) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,11712(r10)
	REX_STORE_U32(ctx.r10.u32 + 11712, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5CE18) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,26944(r10)
	REX_STORE_U32(ctx.r10.u32 + 26944, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5D2E0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,-7040(r10)
	REX_STORE_U32(ctx.r10.u32 + -7040, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5D7C8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// lis r9,-32214
	ctx.r9.s64 = -2111176704;
	// addi r11,r11,-1104
	ctx.r11.s64 = ctx.r11.s64 + -1104;
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r11,r11,160
	ctx.r11.s64 = ctx.r11.s64 + 160;
	// addi r9,r9,-12800
	ctx.r9.s64 = ctx.r9.s64 + -12800;
loc_82B5D7E0:
	// addi r11,r11,-80
	ctx.r11.s64 = ctx.r11.s64 + -80;
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// bge cr6,0x82b5d7e0
	if (!ctx.cr6.lt) goto loc_82B5D7E0;
	// blr 
	return;
}

