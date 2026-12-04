#include "dead_or_alive_4_funcs.116.h"

DEFINE_REX_FUNC(sub_82302120) {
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
	// andi. r11,r3,1807
	ctx.r11.u64 = ctx.r3.u64 & 1807;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// li r11,2
	ctx.r11.s64 = 2;
	// bne cr6,0x82302144
	if (!ctx.cr6.eq) goto loc_82302144;
	// li r11,1
	ctx.r11.s64 = 1;
loc_82302144:
	// lbz r10,6(r4)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r4.u32 + 6);
	// clrlwi r31,r11,24
	ctx.r31.u64 = ctx.r11.u32 & 0xFF;
	// and r9,r10,r31
	ctx.r9.u64 = ctx.r10.u64 & ctx.r31.u64;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x82302168
	if (ctx.cr6.eq) goto loc_82302168;
	// li r3,1
	ctx.r3.s64 = 1;
	// bl 0x82302300
	ctx.lr = 0x82302160;
	sub_82302300(ctx, base);
	// li r8,0
	ctx.r8.s64 = 0;
	// stb r8,6(r4)
	REX_STORE_U8(ctx.r4.u32 + 6, ctx.r8.u8);
loc_82302168:
	// lbz r7,6(r4)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r4.u32 + 6);
	// or r6,r7,r31
	ctx.r6.u64 = ctx.r7.u64 | ctx.r31.u64;
	// stb r6,6(r4)
	REX_STORE_U8(ctx.r4.u32 + 6, ctx.r6.u8);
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

DEFINE_REX_FUNC(sub_82306E78) {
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
	// bl 0x8230c540
	ctx.lr = 0x82306E90;
	sub_8230C540(ctx, base);
	// lis r11,-32224
	ctx.r11.s64 = -2111832064;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r6,r11,-17792
	ctx.r6.s64 = ctx.r11.s64 + -17792;
	// li r5,1
	ctx.r5.s64 = 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82306df0
	ctx.lr = 0x82306EA8;
	sub_82306DF0(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r10,255
	ctx.r10.s64 = 255;
	// li r9,26
	ctx.r9.s64 = 26;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stb r11,45(r31)
	REX_STORE_U8(ctx.r31.u32 + 45, ctx.r11.u8);
	// stb r10,44(r31)
	REX_STORE_U8(ctx.r31.u32 + 44, ctx.r10.u8);
	// stb r9,46(r31)
	REX_STORE_U8(ctx.r31.u32 + 46, ctx.r9.u8);
	// stb r11,47(r31)
	REX_STORE_U8(ctx.r31.u32 + 47, ctx.r11.u8);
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

DEFINE_REX_FUNC(sub_82309E48) {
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
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x8230a050
	if (ctx.cr6.eq) goto loc_8230A050;
	// bl 0x82769768
	ctx.lr = 0x82309E70;
	sub_82769768(ctx, base);
	// lwz r10,120(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 120);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x8230a050
	if (!ctx.cr6.eq) goto loc_8230A050;
	// lwz r9,124(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 124);
	// cmplwi cr6,r9,1245
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1245, ctx.xer);
	// bne cr6,0x82309ed4
	if (!ctx.cr6.eq) goto loc_82309ED4;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// stw r31,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// addi r30,r31,608
	ctx.r30.s64 = ctx.r31.s64 + 608;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,0(r8)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// bl 0x8230bae8
	ctx.lr = 0x82309EA0;
	sub_8230BAE8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x8230a050
	if (ctx.cr6.eq) goto loc_8230A050;
	// lis r11,-32224
	ctx.r11.s64 = -2111832064;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,-16580
	ctx.r4.s64 = ctx.r11.s64 + -16580;
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// addi r5,r11,1
	ctx.r5.s64 = ctx.r11.s64 + 1;
	// bl 0x8278fb80
	ctx.lr = 0x82309EC0;
	sub_8278FB80(ctx, base);
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// li r5,3
	ctx.r5.s64 = 3;
	// lwz r4,8(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8230c340
	ctx.lr = 0x82309ED4;
	sub_8230C340(ctx, base);
loc_82309ED4:
	// lwz r7,1276(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 1276);
	// cmpwi cr6,r7,1
	ctx.cr6.Compare<i32>(ctx.r7.s32, 1, ctx.xer);
	// beq cr6,0x82309f38
	if (ctx.cr6.eq) goto loc_82309F38;
	// lwz r6,124(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 124);
	// cmplwi cr6,r6,1167
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1167, ctx.xer);
	// beq cr6,0x82309f04
	if (ctx.cr6.eq) goto loc_82309F04;
	// lwz r5,548(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 548);
	// cmpwi cr6,r5,0
	ctx.cr6.Compare<i32>(ctx.r5.s32, 0, ctx.xer);
	// beq cr6,0x82309f38
	if (ctx.cr6.eq) goto loc_82309F38;
	// lwz r4,20(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// bne cr6,0x82309f38
	if (!ctx.cr6.eq) goto loc_82309F38;
loc_82309F04:
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stw r31,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// addi r30,r31,608
	ctx.r30.s64 = ctx.r31.s64 + 608;
	// lwz r4,0(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8230bae8
	ctx.lr = 0x82309F1C;
	sub_8230BAE8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x8230a050
	if (ctx.cr6.eq) goto loc_8230A050;
	// addi r6,r31,436
	ctx.r6.s64 = ctx.r31.s64 + 436;
	// lwz r4,8(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// li r5,2
	ctx.r5.s64 = 2;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8230c340
	ctx.lr = 0x82309F38;
	sub_8230C340(ctx, base);
loc_82309F38:
	// lwz r11,1276(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 1276);
	// cmplwi cr6,r11,5
	ctx.cr6.Compare<u32>(ctx.r11.u32, 5, ctx.xer);
	// bgt cr6,0x8230a050
	if (ctx.cr6.gt) goto loc_8230A050;
	// lis r12,-32207
	ctx.r12.s64 = -2110717952;
	// addi r12,r12,-24740
	ctx.r12.s64 = ctx.r12.s64 + -24740;
	// rlwinm r0,r11,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r11.u32) {
	case 0:
		goto loc_82309F74;
	case 1:
		goto loc_82309F80;
	case 2:
		goto loc_82309F8C;
	case 3:
		goto loc_82309F98;
	case 4:
		goto loc_82309FA4;
	case 5:
		goto loc_8230A038;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_82309F74:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8230a168
	ctx.lr = 0x82309F7C;
	sub_8230A168(ctx, base);
	// b 0x8230a050
	goto loc_8230A050;
loc_82309F80:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8230a340
	ctx.lr = 0x82309F88;
	sub_8230A340(ctx, base);
	// b 0x8230a050
	goto loc_8230A050;
loc_82309F8C:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8230a508
	ctx.lr = 0x82309F94;
	sub_8230A508(ctx, base);
	// b 0x8230a050
	goto loc_8230A050;
loc_82309F98:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8230a8d0
	ctx.lr = 0x82309FA0;
	sub_8230A8D0(ctx, base);
	// b 0x8230a050
	goto loc_8230A050;
loc_82309FA4:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lis r10,16
	ctx.r10.s64 = 1048576;
	// rlwinm r11,r11,0,8,11
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xF00000;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x82309fd0
	if (ctx.cr6.eq) goto loc_82309FD0;
	// lis r9,64
	ctx.r9.s64 = 4194304;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x8230a050
	if (!ctx.cr6.eq) goto loc_8230A050;
	// li r8,6
	ctx.r8.s64 = 6;
	// stw r8,1276(r31)
	REX_STORE_U32(ctx.r31.u32 + 1276, ctx.r8.u32);
	// b 0x8230a050
	goto loc_8230A050;
loc_82309FD0:
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r7,15
	ctx.r7.s64 = 983040;
	// addi r11,r11,15776
	ctx.r11.s64 = ctx.r11.s64 + 15776;
	// ori r6,r7,140
	ctx.r6.u64 = ctx.r7.u64 | 140;
	// lis r5,15
	ctx.r5.s64 = 983040;
	// ori r4,r5,140
	ctx.r4.u64 = ctx.r5.u64 | 140;
	// lwzx r10,r11,r6
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r6.u32);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// stwx r10,r11,r4
	REX_STORE_U32(ctx.r11.u32 + ctx.r4.u32, ctx.r10.u32);
	// bge cr6,0x8230a020
	if (!ctx.cr6.lt) goto loc_8230A020;
	// lis r3,15
	ctx.r3.s64 = 983040;
	// li r10,0
	ctx.r10.s64 = 0;
	// ori r9,r3,140
	ctx.r9.u64 = ctx.r3.u64 | 140;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,6
	ctx.r7.s64 = 6;
	// stwx r10,r11,r9
	REX_STORE_U32(ctx.r11.u32 + ctx.r9.u32, ctx.r10.u32);
	// stw r8,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r8.u32);
	// stw r7,1276(r31)
	REX_STORE_U32(ctx.r31.u32 + 1276, ctx.r7.u32);
	// b 0x8230a050
	goto loc_8230A050;
loc_8230A020:
	// bne cr6,0x8230a02c
	if (!ctx.cr6.eq) goto loc_8230A02C;
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r8,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r8.u32);
loc_8230A02C:
	// li r7,6
	ctx.r7.s64 = 6;
	// stw r7,1276(r31)
	REX_STORE_U32(ctx.r31.u32 + 1276, ctx.r7.u32);
	// b 0x8230a050
	goto loc_8230A050;
loc_8230A038:
	// lwz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rlwinm r5,r6,0,16,19
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 0) & 0xF000;
	// cmplwi cr6,r5,16384
	ctx.cr6.Compare<u32>(ctx.r5.u32, 16384, ctx.xer);
	// bne cr6,0x8230a050
	if (!ctx.cr6.eq) goto loc_8230A050;
	// li r4,6
	ctx.r4.s64 = 6;
	// stw r4,1276(r31)
	REX_STORE_U32(ctx.r31.u32 + 1276, ctx.r4.u32);
loc_8230A050:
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

DEFINE_REX_FUNC(sub_8232EE48) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// cmpwi cr6,r4,1
	ctx.cr6.Compare<i32>(ctx.r4.s32, 1, ctx.xer);
	// addi r10,r11,-400
	ctx.r10.s64 = ctx.r11.s64 + -400;
	// lfs f1,0(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// bge cr6,0x8232ee60
	if (!ctx.cr6.lt) goto loc_8232EE60;
	// li r4,1
	ctx.r4.s64 = 1;
loc_8232EE60:
	// cmpw cr6,r3,r4
	ctx.cr6.Compare<i32>(ctx.r3.s32, ctx.r4.s32, ctx.xer);
	// ble cr6,0x8232ee6c
	if (!ctx.cr6.gt) goto loc_8232EE6C;
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
loc_8232EE6C:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bge cr6,0x8232ee78
	if (!ctx.cr6.lt) goto loc_8232EE78;
	// li r3,0
	ctx.r3.s64 = 0;
loc_8232EE78:
	// cmpwi cr6,r7,1
	ctx.cr6.Compare<i32>(ctx.r7.s32, 1, ctx.xer);
	// bge cr6,0x8232ee84
	if (!ctx.cr6.lt) goto loc_8232EE84;
	// li r7,1
	ctx.r7.s64 = 1;
loc_8232EE84:
	// cmpw cr6,r6,r7
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r7.s32, ctx.xer);
	// ble cr6,0x8232ee90
	if (!ctx.cr6.gt) goto loc_8232EE90;
	// mr r6,r7
	ctx.r6.u64 = ctx.r7.u64;
loc_8232EE90:
	// cmpwi cr6,r6,0
	ctx.cr6.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// bge cr6,0x8232ee9c
	if (!ctx.cr6.lt) goto loc_8232EE9C;
	// li r6,0
	ctx.r6.s64 = 0;
loc_8232EE9C:
	// cmpwi cr6,r7,1
	ctx.cr6.Compare<i32>(ctx.r7.s32, 1, ctx.xer);
	// bne cr6,0x8232eebc
	if (!ctx.cr6.eq) goto loc_8232EEBC;
	// extsw r11,r6
	ctx.r11.s64 = ctx.r6.s32;
	// std r11,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r11.u64);
	// lfd f0,-16(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f0,f13
	ctx.f0.f64 = f64(f32(ctx.f13.f64));
	// b 0x8232eeec
	goto loc_8232EEEC;
loc_8232EEBC:
	// extsw r9,r6
	ctx.r9.s64 = ctx.r6.s32;
	// extsw r8,r7
	ctx.r8.s64 = ctx.r7.s32;
	// std r9,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r9.u64);
	// std r8,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r8.u64);
	// lfd f12,-16(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f11,f12
	ctx.f11.f64 = f64(ctx.f12.s64);
	// lfd f10,-8(r1)
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// fcfid f9,f10
	ctx.f9.f64 = f64(ctx.f10.s64);
	// frsp f8,f11
	ctx.f8.f64 = f64(f32(ctx.f11.f64));
	// frsp f7,f9
	ctx.f7.f64 = f64(f32(ctx.f9.f64));
	// fsubs f6,f8,f1
	ctx.f6.f64 = f64(f32(ctx.f8.f64 - ctx.f1.f64));
	// fdivs f0,f6,f7
	ctx.f0.f64 = f64(f32(ctx.f6.f64 / ctx.f7.f64));
loc_8232EEEC:
	// extsw r7,r3
	ctx.r7.s64 = ctx.r3.s32;
	// extsw r6,r4
	ctx.r6.s64 = ctx.r4.s32;
	// cmplwi cr6,r5,3
	ctx.cr6.Compare<u32>(ctx.r5.u32, 3, ctx.xer);
	// std r7,-8(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -8, ctx.r7.u64);
	// std r6,-16(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -16, ctx.r6.u64);
	// lfd f5,-8(r1)
	ctx.f5.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8);
	// fcfid f4,f5
	ctx.f4.f64 = f64(ctx.f5.s64);
	// lfd f3,-16(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// frsp f13,f4
	ctx.f13.f64 = f64(f32(ctx.f4.f64));
	// frsp f12,f2
	ctx.f12.f64 = f64(f32(ctx.f2.f64));
	// fadds f11,f13,f0
	ctx.f11.f64 = f64(f32(ctx.f13.f64 + ctx.f0.f64));
	// fdivs f0,f11,f12
	ctx.f0.f64 = f64(f32(ctx.f11.f64 / ctx.f12.f64));
	// bgtlr cr6
	if (ctx.cr6.gt) return;
	// lis r12,-32205
	ctx.r12.s64 = -2110586880;
	// addi r12,r12,-4292
	ctx.r12.s64 = ctx.r12.s64 + -4292;
	// rlwinm r0,r5,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r5.u32) {
	case 0:
		goto loc_8232EF4C;
	case 1:
		goto loc_8232EF54;
	case 2:
		goto loc_8232EF5C;
	case 3:
		goto loc_8232EF68;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_8232EF4C:
	// fmr f1,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f0.f64;
	// blr 
	return;
loc_8232EF54:
	// fmuls f1,f0,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = f64(f32(ctx.f0.f64 * ctx.f0.f64));
	// blr 
	return;
loc_8232EF5C:
	// fsubs f0,f1,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64 - ctx.f0.f64));
	// fnmsubs f1,f0,f0,f1
	ctx.f1.f64 = f64(f32(-std::fma(ctx.f0.f64, ctx.f0.f64, -ctx.f1.f64)));
	// blr 
	return;
loc_8232EF68:
	// fsubs f0,f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f1.f64));
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f13,29316(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29316);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bge cr6,0x8232ef88
	if (!ctx.cr6.lt) goto loc_8232EF88;
	// lfs f1,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f1.f64 = f64(temp.f32);
	// blr 
	return;
loc_8232EF88:
	// lfs f13,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bge cr6,0x8232efb0
	if (!ctx.cr6.lt) goto loc_8232EFB0;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lfs f11,164(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 164);
	ctx.f11.f64 = f64(temp.f32);
	// fmuls f13,f0,f0
	ctx.f13.f64 = f64(f32(ctx.f0.f64 * ctx.f0.f64));
	// lfs f12,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f12.f64 = f64(temp.f32);
	// fmadds f10,f0,f12,f11
	ctx.f10.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f12.f64, ctx.f11.f64)));
	// fnmsubs f1,f10,f13,f1
	ctx.f1.f64 = f64(f32(-std::fma(ctx.f10.f64, ctx.f13.f64, -ctx.f1.f64)));
	// blr 
	return;
loc_8232EFB0:
	// fcmpu cr6,f0,f1
	ctx.cr6.Compare(ctx.f0.f64, ctx.f1.f64);
	// bge cr6,0x8232efdc
	if (!ctx.cr6.lt) goto loc_8232EFDC;
	// fmuls f13,f0,f0
	ctx.f13.f64 = f64(f32(ctx.f0.f64 * ctx.f0.f64));
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lfs f12,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f12.f64 = f64(temp.f32);
	// fmuls f9,f13,f0
	ctx.f9.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// lfs f0,164(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 164);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f8,f13,f0
	ctx.f8.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// fmsubs f7,f9,f12,f8
	ctx.f7.f64 = f64(f32(std::fma(ctx.f9.f64, ctx.f12.f64, -ctx.f8.f64)));
	// fadds f1,f7,f1
	ctx.f1.f64 = f64(f32(ctx.f7.f64 + ctx.f1.f64));
	// blr 
	return;
loc_8232EFDC:
	// fmr f1,f13
	ctx.f1.f64 = ctx.f13.f64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82349E50) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x82349E58;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,3
	ctx.r11.s64 = 196608;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// ori r10,r11,34656
	ctx.r10.u64 = ctx.r11.u64 | 34656;
	// lis r11,-31966
	ctx.r11.s64 = -2094923776;
	// mullw r10,r4,r10
	ctx.r10.s64 = static_cast<i64>(ctx.r4.s32) * static_cast<i64>(ctx.r10.s32);
	// addi r11,r11,-1152
	ctx.r11.s64 = ctx.r11.s64 + -1152;
	// mr r31,r5
	ctx.r31.u64 = ctx.r5.u64;
	// mr r26,r6
	ctx.r26.u64 = ctx.r6.u64;
	// add r28,r10,r11
	ctx.r28.u64 = ctx.r10.u64 + ctx.r11.u64;
	// bl 0x82354c38
	ctx.lr = 0x82349E84;
	sub_82354C38(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// rlwinm r9,r30,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,15528
	ctx.r11.s64 = ctx.r11.s64 + 15528;
	// lfsx f13,r9,r11
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f0,-5900(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -5900);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f13,f0
	ctx.cr6.Compare(ctx.f13.f64, ctx.f0.f64);
	// bge cr6,0x82349ea8
	if (!ctx.cr6.lt) goto loc_82349EA8;
	// li r3,0
	ctx.r3.s64 = 0;
loc_82349EA8:
	// clrlwi r8,r3,24
	ctx.r8.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x8234a030
	if (ctx.cr6.eq) goto loc_8234A030;
	// lis r7,3
	ctx.r7.s64 = 196608;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// ori r6,r7,34588
	ctx.r6.u64 = ctx.r7.u64 | 34588;
	// lwz r11,5092(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 5092);
	// lwzx r5,r28,r6
	ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32 + ctx.r6.u32);
	// cmplw cr6,r5,r11
	ctx.cr6.Compare<u32>(ctx.r5.u32, ctx.r11.u32, ctx.xer);
	// bne cr6,0x8234a030
	if (!ctx.cr6.eq) goto loc_8234A030;
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// clrlwi r3,r4,31
	ctx.r3.u64 = ctx.r4.u32 & 0x1;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82349efc
	if (!ctx.cr6.eq) goto loc_82349EFC;
	// mr r8,r26
	ctx.r8.u64 = ctx.r26.u64;
	// lwz r7,8(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// lwz r6,4(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// addi r3,r28,16
	ctx.r3.s64 = ctx.r28.s64 + 16;
	// lbz r4,3(r28)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r28.u32 + 3);
	// bl 0x823391d0
	ctx.lr = 0x82349EFC;
	sub_823391D0(ctx, base);
loc_82349EFC:
	// lbz r29,10(r28)
	ctx.r29.u64 = REX_LOAD_U8(ctx.r28.u32 + 10);
	// addi r27,r28,17664
	ctx.r27.s64 = ctx.r28.s64 + 17664;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// ble cr6,0x82349f3c
	if (!ctx.cr6.gt) goto loc_82349F3C;
loc_82349F0C:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r8,r26
	ctx.r8.u64 = ctx.r26.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r6,8(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// rlwinm r7,r11,0,25,25
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x40;
	// lwz r5,4(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x82344de0
	ctx.lr = 0x82349F2C;
	sub_82344DE0(ctx, base);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r27,r27,172
	ctx.r27.s64 = ctx.r27.s64 + 172;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// bgt cr6,0x82349f0c
	if (ctx.cr6.gt) goto loc_82349F0C;
loc_82349F3C:
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rlwinm r9,r10,0,30,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x2;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x82349f68
	if (!ctx.cr6.eq) goto loc_82349F68;
	// mr r8,r26
	ctx.r8.u64 = ctx.r26.u64;
	// lwz r7,8(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// lwz r6,4(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// addi r3,r28,14352
	ctx.r3.s64 = ctx.r28.s64 + 14352;
	// lbz r4,4(r28)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r28.u32 + 4);
	// bl 0x8233d648
	ctx.lr = 0x82349F68;
	sub_8233D648(ctx, base);
loc_82349F68:
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rlwinm r7,r8,0,26,26
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0x20;
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// bne cr6,0x82349fb0
	if (!ctx.cr6.eq) goto loc_82349FB0;
	// lbz r29,9(r28)
	ctx.r29.u64 = REX_LOAD_U8(ctx.r28.u32 + 9);
	// addi r27,r28,17344
	ctx.r27.s64 = ctx.r28.s64 + 17344;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// ble cr6,0x82349fb0
	if (!ctx.cr6.gt) goto loc_82349FB0;
loc_82349F88:
	// mr r7,r26
	ctx.r7.u64 = ctx.r26.u64;
	// lwz r6,8(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r5,4(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// bl 0x82343a98
	ctx.lr = 0x82349FA0;
	sub_82343A98(ctx, base);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r27,r27,20
	ctx.r27.s64 = ctx.r27.s64 + 20;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// bgt cr6,0x82349f88
	if (ctx.cr6.gt) goto loc_82349F88;
loc_82349FB0:
	// lwz r6,8(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmpwi cr6,r6,0
	ctx.cr6.Compare<i32>(ctx.r6.s32, 0, ctx.xer);
	// beq cr6,0x8234a030
	if (ctx.cr6.eq) goto loc_8234A030;
	// li r30,0
	ctx.r30.s64 = 0;
	// addi r31,r28,20100
	ctx.r31.s64 = ctx.r28.s64 + 20100;
loc_82349FC4:
	// lwz r11,-4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82349ff8
	if (ctx.cr6.eq) goto loc_82349FF8;
	// mr r6,r26
	ctx.r6.u64 = ctx.r26.u64;
	// lwz r7,0(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// lwz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lhz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// bl 0x8233a0b8
	ctx.lr = 0x82349FE8;
	sub_8233A0B8(ctx, base);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r31,r31,8
	ctx.r31.s64 = ctx.r31.s64 + 8;
	// cmpwi cr6,r30,4
	ctx.cr6.Compare<i32>(ctx.r30.s32, 4, ctx.xer);
	// blt cr6,0x82349fc4
	if (ctx.cr6.lt) goto loc_82349FC4;
loc_82349FF8:
	// lis r5,3
	ctx.r5.s64 = 196608;
	// li r30,0
	ctx.r30.s64 = 0;
	// addi r31,r28,20132
	ctx.r31.s64 = ctx.r28.s64 + 20132;
	// ori r29,r5,29104
	ctx.r29.u64 = ctx.r5.u64 | 29104;
loc_8234A008:
	// lwz r3,-4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x8234a030
	if (ctx.cr6.eq) goto loc_8234A030;
	// add r4,r28,r29
	ctx.r4.u64 = ctx.r28.u64 + ctx.r29.u64;
	// lwz r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// bl 0x82344940
	ctx.lr = 0x8234A020;
	sub_82344940(ctx, base);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r31,r31,8
	ctx.r31.s64 = ctx.r31.s64 + 8;
	// cmpwi cr6,r30,16
	ctx.cr6.Compare<i32>(ctx.r30.s32, 16, ctx.xer);
	// blt cr6,0x8234a008
	if (ctx.cr6.lt) goto loc_8234A008;
loc_8234A030:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8235A338) {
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
	// lwz r11,36(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 36);
	// lwz r31,36(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// lwz r3,32(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmplwi cr6,r31,8
	ctx.cr6.Compare<u32>(ctx.r31.u32, 8, ctx.xer);
	// ble cr6,0x8235a3b8
	if (!ctx.cr6.gt) goto loc_8235A3B8;
	// addi r31,r31,-8
	ctx.r31.s64 = ctx.r31.s64 + -8;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x8235a38c
	if (ctx.cr6.eq) goto loc_8235A38C;
loc_8235A368:
	// li r11,384
	ctx.r11.s64 = 384;
	// dcbt r11,r3
	// lwz r10,220(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 220);
	// dcbt r0,r10
	// bl 0x8235cfe8
	ctx.lr = 0x8235A37C;
	sub_8235CFE8(ctx, base);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r3,r3,48
	ctx.r3.s64 = ctx.r3.s64 + 48;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x8235a368
	if (!ctx.cr6.eq) goto loc_8235A368;
loc_8235A38C:
	// li r31,8
	ctx.r31.s64 = 8;
loc_8235A390:
	// bl 0x8235cfe8
	ctx.lr = 0x8235A394;
	sub_8235CFE8(ctx, base);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r3,r3,48
	ctx.r3.s64 = ctx.r3.s64 + 48;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x8235a390
	if (!ctx.cr6.eq) goto loc_8235A390;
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
loc_8235A3B8:
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x8235a3d4
	if (ctx.cr6.eq) goto loc_8235A3D4;
loc_8235A3C0:
	// bl 0x8235cfe8
	ctx.lr = 0x8235A3C4;
	sub_8235CFE8(ctx, base);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r3,r3,48
	ctx.r3.s64 = ctx.r3.s64 + 48;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x8235a3c0
	if (!ctx.cr6.eq) goto loc_8235A3C0;
loc_8235A3D4:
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

DEFINE_REX_FUNC(sub_82367840) {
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
	// stwu r1,-288(r1)
	ea = -288 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// vspltisw v4,0
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_set1_epi32(int(0x0)));
	// std r8,344(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 344, ctx.r8.u64);
	// addi r8,r1,192
	ctx.r8.s64 = ctx.r1.s64 + 192;
	// std r7,336(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 336, ctx.r7.u64);
	// std r6,328(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 328, ctx.r6.u64);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// std r5,320(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 320, ctx.r5.u64);
	// addi r11,r1,192
	ctx.r11.s64 = ctx.r1.s64 + 192;
	// vupkd3d128 v0,v4,4
	vTemp.s32[3] = ctx.v4.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v4.s16[1];
	vTemp.s32[2] = ctx.v4.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v4.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// std r9,352(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 352, ctx.r9.u64);
	// std r10,360(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 360, ctx.r10.u64);
	// li r9,8
	ctx.r9.s64 = 8;
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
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
	// addi r7,r1,208
	ctx.r7.s64 = ctx.r1.s64 + 208;
	// stvx v12,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,224
	ctx.r6.s64 = ctx.r1.s64 + 224;
	// stvx v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,240
	ctx.r5.s64 = ctx.r1.s64 + 240;
	// stvx v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_823678B8:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x823678b8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_823678B8;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x82367908
	if (ctx.cr6.eq) goto loc_82367908;
	// lwz r11,80(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 80);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x82367908
	if (ctx.cr6.lt) goto loc_82367908;
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// add r11,r11,r4
	ctx.r11.u64 = ctx.r11.u64 + ctx.r4.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_823678F4:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x823678f4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_823678F4;
loc_82367908:
	// addi r8,r1,352
	ctx.r8.s64 = ctx.r1.s64 + 352;
	// addi r7,r1,320
	ctx.r7.s64 = ctx.r1.s64 + 320;
	// addi r6,r1,368
	ctx.r6.s64 = ctx.r1.s64 + 368;
	// addi r5,r1,336
	ctx.r5.s64 = ctx.r1.s64 + 336;
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// lvx128 v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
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
	// addi r10,r1,160
	ctx.r10.s64 = ctx.r1.s64 + 160;
	// vmrglw v7,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,192
	ctx.r9.s64 = ctx.r1.s64 + 192;
	// lvx128 v8,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,192
	ctx.r11.s64 = ctx.r1.s64 + 192;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v5,v9,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v3,v9,v13
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v31,v9,v12
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v7,v10,v0
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v2,v10,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v29,v8,v12
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v30,v8,v0
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v28,v8,v13
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v10,v11
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// lvx128 v10,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v27,v10,v0
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vupkd3d128 v0,v4,4
	vTemp.s32[3] = ctx.v4.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v4.s16[1];
	vTemp.s32[2] = ctx.v4.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v4.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// vmsum4fp128 v26,v10,v13
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// vmsum4fp128 v25,v10,v11
	simde_mm_store_ps(ctx.v25.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmrghw v10,v5,v31
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v9,v3,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v13,v7,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v7,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrghw v30,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v30.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vpermwi128 v9,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vmrghw v8,v28,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v11,v6,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vpermwi128 v6,v0,171
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x54));
	// vmrghw v29,v7,v8
	simde_mm_store_si128((simde__m128i*)ctx.v29.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vpermwi128 v8,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// stvx v9,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,208
	ctx.r8.s64 = ctx.r1.s64 + 208;
	// vpermwi128 v7,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmrghw v31,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v12,v27,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v13,v26,v25
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.u32), simde_mm_load_si128((simde__m128i*)ctx.v26.u32)));
	// stvx v8,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,224
	ctx.r7.s64 = ctx.r1.s64 + 224;
	// vmrghw v28,v12,v13
	simde_mm_store_si128((simde__m128i*)ctx.v28.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// stvx v7,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,240
	ctx.r6.s64 = ctx.r1.s64 + 240;
	// stvx v6,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82367A1C:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82367a1c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82367A1C;
	// addi r4,r30,64
	ctx.r4.s64 = ctx.r30.s64 + 64;
	// vspltisw v12,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_set1_epi32(int(0x1)));
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// addi r7,r1,144
	ctx.r7.s64 = ctx.r1.s64 + 144;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// vcfsx v9,v12,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v12.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r10,r1,104
	ctx.r10.s64 = ctx.r1.s64 + 104;
	// lvx128 v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,100
	ctx.r9.s64 = ctx.r1.s64 + 100;
	// vmsum3fp128 v0,v11,v11
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v11.f32), 0xEF));
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r8,r1,108
	ctx.r8.s64 = ctx.r1.s64 + 108;
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// lfs f13,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,104(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// vrsqrtefp v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vmulfp128 v8,v0,v9
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vcmpeqfp v10,v0,v4
	simde_mm_store_ps(ctx.v10.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v4.f32)));
	// vmulfp128 v7,v13,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v9,v8,v7,v9
	simde_mm_store_ps(ctx.v9.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v7.f32)), simde_mm_load_ps(ctx.v9.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v13,v13,v9,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v13.f32)));
	// vmulfp128 v13,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v10,v13,v0,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vpermwi128 v11,v10,135
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x78));
	// lvlx v0,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vpermwi128 v10,v10,99
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), 0x9C));
	// lvlx v9,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,112
	ctx.r6.s64 = ctx.r1.s64 + 112;
	// lvlx v13,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v9,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lvlx v8,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v8,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vpermwi128 v13,v0,99
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x9C));
	// vpermwi128 v0,v0,135
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x78));
	// vmulfp128 v13,v13,v11
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vnmsubfp v13,v0,v10,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v13.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vor v6,v13,v13
	simde_mm_store_si128((simde__m128i*)ctx.v6.u8, simde_mm_load_si128((simde__m128i*)ctx.v13.u8));
	// stvx v6,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f12,112(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f12.f64 = f64(temp.f32);
	// fcmpu cr6,f12,f0
	ctx.cr6.Compare(ctx.f12.f64, ctx.f0.f64);
	// bne cr6,0x82367b74
	if (!ctx.cr6.eq) goto loc_82367B74;
	// lfs f11,116(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	ctx.f11.f64 = f64(temp.f32);
	// fcmpu cr6,f11,f0
	ctx.cr6.Compare(ctx.f11.f64, ctx.f0.f64);
	// bne cr6,0x82367b74
	if (!ctx.cr6.eq) goto loc_82367B74;
	// lfs f10,120(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	ctx.f10.f64 = f64(temp.f32);
	// fcmpu cr6,f10,f0
	ctx.cr6.Compare(ctx.f10.f64, ctx.f0.f64);
	// bne cr6,0x82367b74
	if (!ctx.cr6.eq) goto loc_82367B74;
	// addi r5,r1,100
	ctx.r5.s64 = ctx.r1.s64 + 100;
	// stfs f0,108(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 108, temp.u32);
	// addi r4,r1,104
	ctx.r4.s64 = ctx.r1.s64 + 104;
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// stfs f0,104(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// addi r11,r1,108
	ctx.r11.s64 = ctx.r1.s64 + 108;
	// stfs f13,100(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v9,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v9,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lvlx v8,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v8,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vpermwi128 v13,v0,135
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x78));
	// vpermwi128 v9,v0,99
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x9C));
	// vmulfp128 v0,v10,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v0,v11,v9,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v9.f32)), simde_mm_load_ps(ctx.v0.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vpermwi128 v13,v0,99
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x9C));
	// vor v5,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vpermwi128 v0,v0,135
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x78));
	// vmulfp128 v6,v13,v11
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32)));
	// stvx v5,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// vnmsubfp v6,v0,v10,v6
	simde_mm_store_ps(ctx.v6.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v6.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// stvx v6,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82367b8c
	goto loc_82367B8C;
loc_82367B74:
	// vpermwi128 v0,v13,135
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x78));
	// addi r8,r1,128
	ctx.r8.s64 = ctx.r1.s64 + 128;
	// vpermwi128 v13,v13,99
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x9C));
	// vmulfp128 v5,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v5.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vnmsubfp v5,v11,v13,v5
	simde_mm_store_ps(ctx.v5.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32)), simde_mm_load_ps(ctx.v5.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// stvx v5,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82367B8C:
	// vmsum3fp128 v0,v6,v6
	simde_mm_store_ps(ctx.v0.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v6.f32), 0xEF));
	// vcfsx v8,v12,1
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v12.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// vmsum3fp128 v13,v5,v5
	simde_mm_store_ps(ctx.v13.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v5.f32), 0xEF));
	// vcfsx v7,v12,1
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v12.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// addi r6,r30,48
	ctx.r6.s64 = ctx.r30.s64 + 48;
	// li r9,8
	ctx.r9.s64 = 8;
	// vrsqrtefp v12,v0
	simde_mm_store_ps(ctx.v12.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v0.f32))));
	// vrsqrtefp v11,v13
	simde_mm_store_ps(ctx.v11.f32, simde_mm_div_ps(simde_mm_set1_ps(1), simde_mm_sqrt_ps(simde_mm_load_ps(ctx.v13.f32))));
	// vcmpeqfp v10,v0,v4
	simde_mm_store_ps(ctx.v10.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v4.f32)));
	// vcmpeqfp v9,v13,v4
	simde_mm_store_ps(ctx.v9.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v4.f32)));
	// vmulfp128 v4,v0,v8
	simde_mm_store_ps(ctx.v4.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32)));
	// vmulfp128 v3,v13,v7
	simde_mm_store_ps(ctx.v3.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v7.f32)));
	// vmulfp128 v2,v12,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vmulfp128 v1,v11,v11
	simde_mm_store_ps(ctx.v1.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vnmsubfp v8,v4,v2,v8
	simde_mm_store_ps(ctx.v8.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v2.f32)), simde_mm_load_ps(ctx.v8.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vnmsubfp v7,v3,v1,v7
	simde_mm_store_ps(ctx.v7.f32, simde_mm_xor_ps(simde_mm_sub_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v1.f32)), simde_mm_load_ps(ctx.v7.f32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x80000000)))));
	// vmaddfp v12,v12,v8,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v12.f32)));
	// vmrglw v8,v31,v29
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmaddfp v11,v11,v7,v11
	simde_mm_store_ps(ctx.v11.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v7.f32)), simde_mm_load_ps(ctx.v11.f32)));
	// vmrglw v7,v30,v28
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v28.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmulfp128 v12,v6,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vmulfp128 v6,v5,v11
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vmrghw v11,v30,v28
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v28.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// lvx128 v5,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v5.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsel v10,v12,v0,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v12.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// vmrghw v12,v31,v29
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vsel v9,v6,v13,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v6.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8))));
	// stvx v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// stfs f0,124(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, temp.u32);
	// addi r5,r1,112
	ctx.r5.s64 = ctx.r1.s64 + 112;
	// stfs f0,156(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 156, temp.u32);
	// vmrglw v13,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v9,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vor v4,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// stfs f0,140(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, temp.u32);
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// vor v3,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// vor v2,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// addi r10,r1,160
	ctx.r10.s64 = ctx.r1.s64 + 160;
	// vor v1,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// lvx128 v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vor v31,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v31.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// lvx128 v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vor v30,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v30.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// stvx v5,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vor v29,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v29.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// stfs f13,172(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 172, temp.u32);
	// vor v28,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v28.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vmrghw v0,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmrghw v12,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// addi r8,r1,160
	ctx.r8.s64 = ctx.r1.s64 + 160;
	// vmrglw v11,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmsum4fp128 v7,v2,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v2.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v5,v29,v13
	simde_mm_store_ps(ctx.v5.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v29.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// lwz r10,140(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 140);
	// vmsum4fp128 v8,v4,v0
	simde_mm_store_ps(ctx.v8.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v4.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// addi r11,r1,192
	ctx.r11.s64 = ctx.r1.s64 + 192;
	// vmsum4fp128 v6,v31,v0
	simde_mm_store_ps(ctx.v6.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v31.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v4,v3,v12
	simde_mm_store_ps(ctx.v4.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// lvx128 v9,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v2,v30,v12
	simde_mm_store_ps(ctx.v2.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v30.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v31,v10,v0
	simde_mm_store_ps(ctx.v31.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v30,v10,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmsum4fp128 v3,v1,v11
	simde_mm_store_ps(ctx.v3.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v1.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v29,v10,v13
	simde_mm_store_ps(ctx.v29.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v1,v28,v11
	simde_mm_store_ps(ctx.v1.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v28.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v10,v10,v11
	simde_mm_store_ps(ctx.v10.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v28,v9,v0
	simde_mm_store_ps(ctx.v28.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), 0xFF));
	// vmsum4fp128 v27,v9,v13
	simde_mm_store_ps(ctx.v27.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), 0xFF));
	// vmsum4fp128 v26,v9,v11
	simde_mm_store_ps(ctx.v26.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), 0xFF));
	// vmsum4fp128 v12,v9,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), 0xFF));
	// vmrghw v0,v8,v4
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v11,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v8,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v13,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v9,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v10,v29,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v25,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v25.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// addi r7,r1,192
	ctx.r7.s64 = ctx.r1.s64 + 192;
	// vmrghw v24,v11,v9
	simde_mm_store_si128((simde__m128i*)ctx.v24.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v23,v8,v10
	simde_mm_store_si128((simde__m128i*)ctx.v23.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// stvx v25,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,208
	ctx.r6.s64 = ctx.r1.s64 + 208;
	// vmrghw v22,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v22.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v24,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v24.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,224
	ctx.r5.s64 = ctx.r1.s64 + 224;
	// stvx v23,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v23.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,240
	ctx.r4.s64 = ctx.r1.s64 + 240;
	// stvx v22,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v22.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82367D0C:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82367d0c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82367D0C;
	// lwz r31,140(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 140);
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// ld r4,8(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 8);
	// ld r5,16(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 16);
	// ld r6,24(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 24);
	// ld r7,32(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 32);
	// ld r8,40(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 40);
	// ld r9,48(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 48);
	// ld r10,56(r11)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r11.u32 + 56);
	// bl 0x823121e0
	ctx.lr = 0x82367D4C;
	sub_823121E0(ctx, base);
	// addi r10,r1,176
	ctx.r10.s64 = ctx.r1.s64 + 176;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// li r5,16
	ctx.r5.s64 = 16;
	// addi r4,r31,48
	ctx.r4.s64 = ctx.r31.s64 + 48;
	// stvx v1,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82a02e70
	ctx.lr = 0x82367D64;
	sub_82A02E70(ctx, base);
	// addi r4,r1,176
	ctx.r4.s64 = ctx.r1.s64 + 176;
	// ld r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// addi r3,r1,192
	ctx.r3.s64 = ctx.r1.s64 + 192;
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
	ctx.lr = 0x82367D88;
	sub_82311FA8(ctx, base);
	// lwz r10,140(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 140);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// addi r10,r10,64
	ctx.r10.s64 = ctx.r10.s64 + 64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82367D9C:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82367d9c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82367D9C;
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

DEFINE_REX_FUNC(sub_823BAAA8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x823BAAB0;
	__savegprlr_26(ctx, base);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r10,-32009
	ctx.r10.s64 = -2097741824;
	// lwz r11,-24748(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + -24748);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x823bb06c
	if (ctx.cr6.eq) goto loc_823BB06C;
	// li r26,0
	ctx.r26.s64 = 0;
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// stw r11,-24748(r10)
	REX_STORE_U32(ctx.r10.u32 + -24748, ctx.r11.u32);
	// lis r11,4660
	ctx.r11.s64 = 305397760;
	// ori r9,r11,22136
	ctx.r9.u64 = ctx.r11.u64 | 22136;
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// addi r11,r11,-9736
	ctx.r11.s64 = ctx.r11.s64 + -9736;
	// lwz r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// ble cr6,0x823baaf4
	if (!ctx.cr6.gt) goto loc_823BAAF4;
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stwx r9,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r9.u32);
loc_823BAAF4:
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// addi r11,r11,-9700
	ctx.r11.s64 = ctx.r11.s64 + -9700;
	// lwz r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// ble cr6,0x823bab10
	if (!ctx.cr6.gt) goto loc_823BAB10;
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// stwx r9,r11,r10
	REX_STORE_U32(ctx.r11.u32 + ctx.r10.u32, ctx.r9.u32);
loc_823BAB10:
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// li r6,4
	ctx.r6.s64 = 4;
	// addi r31,r11,-9660
	ctx.r31.s64 = ctx.r11.s64 + -9660;
	// li r5,4096
	ctx.r5.s64 = 4096;
	// li r4,-1
	ctx.r4.s64 = -1;
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,20(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,28(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,36(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,44(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stw r3,48(r31)
	REX_STORE_U32(ctx.r31.u32 + 48, ctx.r3.u32);
	// bl 0x82791b50
	ctx.lr = 0x823BAB58;
	sub_82791B50(ctx, base);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// stw r29,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r29.u32);
	// beq cr6,0x823baba0
	if (ctx.cr6.eq) goto loc_823BABA0;
	// addi r11,r31,4
	ctx.r11.s64 = ctx.r31.s64 + 4;
loc_823BAB6C:
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// ble cr6,0x823bab88
	if (!ctx.cr6.gt) goto loc_823BAB88;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// add r29,r10,r29
	ctx.r29.u64 = ctx.r10.u64 + ctx.r29.u64;
	// stw r29,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r29.u32);
	// b 0x823bab8c
	goto loc_823BAB8C;
loc_823BAB88:
	// stw r26,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r26.u32);
loc_823BAB8C:
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// addi r9,r31,44
	ctx.r9.s64 = ctx.r31.s64 + 44;
	// cmpw cr6,r11,r9
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x823bab6c
	if (ctx.cr6.lt) goto loc_823BAB6C;
	// lwz r29,0(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
loc_823BABA0:
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// addi r28,r11,-9304
	ctx.r28.s64 = ctx.r11.s64 + -9304;
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// addi r30,r11,-28232
	ctx.r30.s64 = ctx.r11.s64 + -28232;
	// lwz r27,0(r28)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// lwz r3,4(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x823babe8
	if (ctx.cr6.eq) goto loc_823BABE8;
	// bl 0x824021d8
	ctx.lr = 0x823BABC4;
	sub_824021D8(ctx, base);
	// lwz r3,4(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// bl 0x82402148
	ctx.lr = 0x823BABCC;
	sub_82402148(ctx, base);
	// lwz r3,4(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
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
	ctx.lr = 0x823BABE8;
	sub_82791BD8(ctx, base);
loc_823BABE8:
	// lhz r8,0(r30)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r30.u32 + 0);
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x823bac14
	if (ctx.cr6.eq) goto loc_823BAC14;
	// mr r10,r27
	ctx.r10.u64 = ctx.r27.u64;
loc_823BABFC:
	// stw r26,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r26.u32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lhz r7,0(r30)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r30.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// cmpw cr6,r11,r7
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r7.s32, ctx.xer);
	// blt cr6,0x823babfc
	if (ctx.cr6.lt) goto loc_823BABFC;
loc_823BAC14:
	// li r4,0
	ctx.r4.s64 = 0;
	// stw r29,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r29.u32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x823b8800
	ctx.lr = 0x823BAC24;
	sub_823B8800(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// lwz r4,4(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// bl 0x823b8498
	ctx.lr = 0x823BAC30;
	sub_823B8498(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x823b8908
	ctx.lr = 0x823BAC38;
	sub_823B8908(ctx, base);
	// lwz r3,12(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// lwz r29,8(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// lwz r31,4(r28)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x823bac74
	if (ctx.cr6.eq) goto loc_823BAC74;
	// bl 0x824021d8
	ctx.lr = 0x823BAC50;
	sub_824021D8(ctx, base);
	// lwz r3,12(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// bl 0x82402148
	ctx.lr = 0x823BAC58;
	sub_82402148(ctx, base);
	// lwz r3,12(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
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
	ctx.lr = 0x823BAC74;
	sub_82791BD8(ctx, base);
loc_823BAC74:
	// lhz r6,8(r30)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r30.u32 + 8);
	// mr r11,r26
	ctx.r11.u64 = ctx.r26.u64;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x823baca0
	if (ctx.cr6.eq) goto loc_823BACA0;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
loc_823BAC88:
	// stw r26,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r26.u32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lhz r5,8(r30)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r30.u32 + 8);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// cmpw cr6,r11,r5
	ctx.cr6.Compare<i32>(ctx.r11.s32, ctx.r5.s32, ctx.xer);
	// blt cr6,0x823bac88
	if (ctx.cr6.lt) goto loc_823BAC88;
loc_823BACA0:
	// li r4,1
	ctx.r4.s64 = 1;
	// stw r29,12(r30)
	REX_STORE_U32(ctx.r30.u32 + 12, ctx.r29.u32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x823b8800
	ctx.lr = 0x823BACB0;
	sub_823B8800(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
	// lwz r4,12(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// bl 0x823b8498
	ctx.lr = 0x823BACBC;
	sub_823B8498(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
	// bl 0x823b8908
	ctx.lr = 0x823BACC4;
	sub_823B8908(ctx, base);
	// li r31,2
	ctx.r31.s64 = 2;
loc_823BACC8:
	// cmpwi cr6,r31,-1
	ctx.cr6.Compare<i32>(ctx.r31.s32, -1, ctx.xer);
	// beq cr6,0x823bacd8
	if (ctx.cr6.eq) goto loc_823BACD8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x823b86d8
	ctx.lr = 0x823BACD8;
	sub_823B86D8(ctx, base);
loc_823BACD8:
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// cmpwi cr6,r31,29
	ctx.cr6.Compare<i32>(ctx.r31.s32, 29, ctx.xer);
	// blt cr6,0x823bacc8
	if (ctx.cr6.lt) goto loc_823BACC8;
	// lis r11,-32057
	ctx.r11.s64 = -2100887552;
	// lis r10,-31995
	ctx.r10.s64 = -2096824320;
	// addi r30,r11,32008
	ctx.r30.s64 = ctx.r11.s64 + 32008;
	// addi r31,r10,-27056
	ctx.r31.s64 = ctx.r10.s64 + -27056;
	// mr r10,r26
	ctx.r10.u64 = ctx.r26.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,48
	ctx.r3.s64 = 48;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// stw r10,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
	// lis r10,-32057
	ctx.r10.s64 = -2100887552;
	// lhz r6,508(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 508);
	// lhz r5,504(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 504);
	// lwz r9,-29440(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + -29440);
	// subf r10,r5,r6
	ctx.r10.u64 = ctx.r6.u64 - ctx.r5.u64;
	// extsh r10,r10
	ctx.r10.s64 = ctx.r10.s16;
	// sth r10,4(r31)
	REX_STORE_U16(ctx.r31.u32 + 4, ctx.r10.u16);
	// sth r10,6(r31)
	REX_STORE_U16(ctx.r31.u32 + 6, ctx.r10.u16);
	// lhz r8,510(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 510);
	// lhz r7,506(r11)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r11.u32 + 506);
	// extsh r6,r8
	ctx.r6.s64 = ctx.r8.s16;
	// extsh r5,r7
	ctx.r5.s64 = ctx.r7.s16;
	// subf r11,r5,r6
	ctx.r11.u64 = ctx.r6.u64 - ctx.r5.u64;
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x823BAD48;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// clrlwi r10,r3,16
	ctx.r10.u64 = ctx.r3.u32 & 0xFFFF;
	// rlwinm r4,r3,18,14,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 18) & 0x3FFFC;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// rlwinm r8,r10,1,0,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// add r3,r10,r8
	ctx.r3.u64 = ctx.r10.u64 + ctx.r8.u64;
	// lwzx r9,r4,r30
	ctx.r9.u64 = REX_LOAD_U32(ctx.r4.u32 + ctx.r30.u32);
	// rlwinm r10,r3,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// lhz r7,4(r10)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r10.u32 + 4);
	// lhz r6,0(r10)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r10.u32 + 0);
	// li r10,32
	ctx.r10.s64 = 32;
	// subf r5,r6,r7
	ctx.r5.u64 = ctx.r7.u64 - ctx.r6.u64;
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// mr r10,r26
	ctx.r10.u64 = ctx.r26.u64;
	// stw r10,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r10.u32);
	// sth r5,6(r31)
	REX_STORE_U16(ctx.r31.u32 + 6, ctx.r5.u16);
	// lhz r10,508(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 508);
	// lhz r9,504(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 504);
	// li r11,32
	ctx.r11.s64 = 32;
	// subf r8,r9,r10
	ctx.r8.u64 = ctx.r10.u64 - ctx.r9.u64;
	// sth r11,16(r31)
	REX_STORE_U16(ctx.r31.u32 + 16, ctx.r11.u16);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// sth r8,18(r31)
	REX_STORE_U16(ctx.r31.u32 + 18, ctx.r8.u16);
	// bl 0x823bb078
	ctx.lr = 0x823BADA8;
	sub_823BB078(ctx, base);
	// lis r10,-32226
	ctx.r10.s64 = -2111963136;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lfs f0,31944(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 31944);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-31995
	ctx.r10.s64 = -2096824320;
	// lhz r7,1458(r11)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r11.u32 + 1458);
	// lhz r6,1454(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 1454);
	// extsh r5,r7
	ctx.r5.s64 = ctx.r7.s16;
	// lhz r4,66(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 66);
	// extsh r3,r6
	ctx.r3.s64 = ctx.r6.s16;
	// stfs f0,-27572(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + -27572, temp.u32);
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// extsh r9,r4
	ctx.r9.s64 = ctx.r4.s16;
	// lfs f13,-11580(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-31992
	ctx.r10.s64 = -2096627712;
	// stfs f13,-26040(r10)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r10.u32 + -26040, temp.u32);
	// lis r10,-31993
	ctx.r10.s64 = -2096693248;
	// stfs f13,-26972(r10)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r10.u32 + -26972, temp.u32);
	// lis r10,-31992
	ctx.r10.s64 = -2096627712;
	// stfs f0,-26036(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + -26036, temp.u32);
	// lhz r10,62(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 62);
	// subf r11,r3,r5
	ctx.r11.u64 = ctx.r5.u64 - ctx.r3.u64;
	// extsh r8,r10
	ctx.r8.s64 = ctx.r10.s16;
	// extsw r7,r11
	ctx.r7.s64 = ctx.r11.s32;
	// subf r10,r8,r9
	ctx.r10.u64 = ctx.r9.u64 - ctx.r8.u64;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// extsw r6,r10
	ctx.r6.s64 = ctx.r10.s32;
	// std r7,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r7.u64);
	// std r6,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r6.u64);
	// lfd f12,80(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f11,f12
	ctx.f11.f64 = f64(ctx.f12.s64);
	// lfd f10,88(r1)
	ctx.f10.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// frsp f9,f11
	ctx.f9.f64 = f64(f32(ctx.f11.f64));
	// lfs f12,-14576(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14576);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// fsubs f8,f9,f12
	ctx.f8.f64 = f64(f32(ctx.f9.f64 - ctx.f12.f64));
	// mr r30,r26
	ctx.r30.u64 = ctx.r26.u64;
	// fcfid f6,f10
	ctx.f6.f64 = f64(ctx.f10.s64);
	// lis r28,1
	ctx.r28.s64 = 65536;
	// lfs f12,28908(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 28908);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-31990
	ctx.r11.s64 = -2096496640;
	// fsubs f7,f12,f8
	ctx.f7.f64 = f64(f32(ctx.f12.f64 - ctx.f8.f64));
	// frsp f5,f6
	ctx.f5.f64 = f64(f32(ctx.f6.f64));
	// fneg f11,f7
	ctx.f11.u64 = ctx.f7.u64 ^ 0x8000000000000000;
	// stfs f11,-24124(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + -24124, temp.u32);
	// lis r11,-31992
	ctx.r11.s64 = -2096627712;
	// fsubs f4,f12,f5
	ctx.f4.f64 = f64(f32(ctx.f12.f64 - ctx.f5.f64));
	// addi r31,r11,-24632
	ctx.r31.s64 = ctx.r11.s64 + -24632;
	// lis r11,-31990
	ctx.r11.s64 = -2096496640;
	// mr r29,r31
	ctx.r29.u64 = ctx.r31.u64;
	// stfs f0,-23848(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -23848, temp.u32);
	// lis r11,-31993
	ctx.r11.s64 = -2096693248;
	// fneg f0,f4
	ctx.f0.u64 = ctx.f4.u64 ^ 0x8000000000000000;
	// stfs f13,-26220(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + -26220, temp.u32);
	// lis r11,-31990
	ctx.r11.s64 = -2096496640;
	// stfs f0,-24020(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -24020, temp.u32);
loc_823BAE84:
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// clrlwi r3,r30,16
	ctx.r3.u64 = ctx.r30.u32 & 0xFFFF;
	// bl 0x823bed68
	ctx.lr = 0x823BAE90;
	sub_823BED68(ctx, base);
	// lhz r5,104(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 104);
	// lwz r9,100(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// extsh r4,r5
	ctx.r4.s64 = ctx.r5.s16;
	// lhz r3,106(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 106);
	// cmplw cr6,r30,r28
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r28.u32, ctx.xer);
	// srawi r10,r4,5
	ctx.xer.ca = (ctx.r4.s32 < 0) & ((ctx.r4.u32 & 0x1F) != 0);
	ctx.r10.s64 = ctx.r4.s32 >> 5;
	// extsh r11,r3
	ctx.r11.s64 = ctx.r3.s16;
	// addze r8,r10
	temp.s64 = ctx.r10.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r10.u32;
	ctx.r8.s64 = temp.s64;
	// srawi r7,r11,5
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1F) != 0);
	ctx.r7.s64 = ctx.r11.s32 >> 5;
	// clrlwi r6,r8,24
	ctx.r6.u64 = ctx.r8.u32 & 0xFF;
	// addze r5,r7
	temp.s64 = ctx.r7.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r7.u32;
	ctx.r5.s64 = temp.s64;
	// rlwimi r9,r6,11,16,20
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 11) & 0xF800) | (ctx.r9.u64 & 0xFFFFFFFFFFFF07FF);
	// clrlwi r11,r5,24
	ctx.r11.u64 = ctx.r5.u32 & 0xFF;
	// andi. r3,r9,63551
	ctx.r3.u64 = ctx.r9.u64 & 63551;
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// rlwimi r3,r11,6,21,25
	ctx.r3.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0x7C0) | (ctx.r3.u64 & 0xFFFFFFFFFFFFF83F);
	// sth r3,0(r29)
	REX_STORE_U16(ctx.r29.u32 + 0, ctx.r3.u16);
	// addi r29,r29,2
	ctx.r29.s64 = ctx.r29.s64 + 2;
	// blt cr6,0x823bae84
	if (ctx.cr6.lt) goto loc_823BAE84;
	// lis r9,1
	ctx.r9.s64 = 65536;
	// lis r10,-31990
	ctx.r10.s64 = -2096496640;
	// ori r8,r9,65530
	ctx.r8.u64 = ctx.r9.u64 | 65530;
	// lhzx r11,r31,r8
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + ctx.r8.u32);
	// sth r11,-24120(r10)
	REX_STORE_U16(ctx.r10.u32 + -24120, ctx.r11.u16);
	// bl 0x823bff10
	ctx.lr = 0x823BAEF4;
	sub_823BFF10(ctx, base);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// mr r8,r26
	ctx.r8.u64 = ctx.r26.u64;
	// lwz r11,3872(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 3872);
	// clrlwi r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	// lis r11,-32056
	ctx.r11.s64 = -2100822016;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// addi r11,r11,-28592
	ctx.r11.s64 = ctx.r11.s64 + -28592;
	// lhz r9,134(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 134);
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
	// blt cr6,0x823baf20
	if (ctx.cr6.lt) goto loc_823BAF20;
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
loc_823BAF20:
	// cmpw cr6,r9,r8
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r8.s32, ctx.xer);
	// bge cr6,0x823baf2c
	if (!ctx.cr6.lt) goto loc_823BAF2C;
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
loc_823BAF2C:
	// lhz r9,146(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 146);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// sth r8,132(r11)
	REX_STORE_U16(ctx.r11.u32 + 132, ctx.r8.u16);
	// addi r8,r9,-1
	ctx.r8.s64 = ctx.r9.s64 + -1;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// blt cr6,0x823baf48
	if (ctx.cr6.lt) goto loc_823BAF48;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
loc_823BAF48:
	// cmpw cr6,r8,r9
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x823baf54
	if (ctx.cr6.lt) goto loc_823BAF54;
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
loc_823BAF54:
	// lhz r9,230(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 230);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// sth r8,144(r11)
	REX_STORE_U16(ctx.r11.u32 + 144, ctx.r8.u16);
	// addi r8,r9,-1
	ctx.r8.s64 = ctx.r9.s64 + -1;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// blt cr6,0x823baf70
	if (ctx.cr6.lt) goto loc_823BAF70;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
loc_823BAF70:
	// cmpw cr6,r8,r9
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x823baf7c
	if (ctx.cr6.lt) goto loc_823BAF7C;
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
loc_823BAF7C:
	// lhz r9,158(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 158);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// sth r8,228(r11)
	REX_STORE_U16(ctx.r11.u32 + 228, ctx.r8.u16);
	// addi r8,r9,-1
	ctx.r8.s64 = ctx.r9.s64 + -1;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// blt cr6,0x823baf98
	if (ctx.cr6.lt) goto loc_823BAF98;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
loc_823BAF98:
	// cmpw cr6,r8,r9
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x823bafa4
	if (ctx.cr6.lt) goto loc_823BAFA4;
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
loc_823BAFA4:
	// lhz r9,62(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 62);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// sth r8,156(r11)
	REX_STORE_U16(ctx.r11.u32 + 156, ctx.r8.u16);
	// addi r8,r9,-1
	ctx.r8.s64 = ctx.r9.s64 + -1;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// blt cr6,0x823bafc0
	if (ctx.cr6.lt) goto loc_823BAFC0;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
loc_823BAFC0:
	// cmpw cr6,r8,r9
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x823bafcc
	if (ctx.cr6.lt) goto loc_823BAFCC;
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
loc_823BAFCC:
	// lhz r9,122(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 122);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// sth r8,60(r11)
	REX_STORE_U16(ctx.r11.u32 + 60, ctx.r8.u16);
	// addi r8,r9,-1
	ctx.r8.s64 = ctx.r9.s64 + -1;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// blt cr6,0x823bafe8
	if (ctx.cr6.lt) goto loc_823BAFE8;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
loc_823BAFE8:
	// cmpw cr6,r8,r9
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x823baff4
	if (ctx.cr6.lt) goto loc_823BAFF4;
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
loc_823BAFF4:
	// lhz r9,26(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 26);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// sth r8,120(r11)
	REX_STORE_U16(ctx.r11.u32 + 120, ctx.r8.u16);
	// addi r8,r9,-1
	ctx.r8.s64 = ctx.r9.s64 + -1;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// blt cr6,0x823bb010
	if (ctx.cr6.lt) goto loc_823BB010;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
loc_823BB010:
	// cmpw cr6,r8,r9
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x823bb01c
	if (ctx.cr6.lt) goto loc_823BB01C;
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
loc_823BB01C:
	// lhz r9,74(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 74);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// sth r8,24(r11)
	REX_STORE_U16(ctx.r11.u32 + 24, ctx.r8.u16);
	// addi r8,r9,-1
	ctx.r8.s64 = ctx.r9.s64 + -1;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// blt cr6,0x823bb038
	if (ctx.cr6.lt) goto loc_823BB038;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
loc_823BB038:
	// cmpw cr6,r8,r9
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x823bb044
	if (ctx.cr6.lt) goto loc_823BB044;
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
loc_823BB044:
	// lhz r9,314(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 314);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// sth r8,72(r11)
	REX_STORE_U16(ctx.r11.u32 + 72, ctx.r8.u16);
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
	// bge cr6,0x823bb05c
	if (!ctx.cr6.lt) goto loc_823BB05C;
	// mr r10,r26
	ctx.r10.u64 = ctx.r26.u64;
loc_823BB05C:
	// cmpw cr6,r9,r10
	ctx.cr6.Compare<i32>(ctx.r9.s32, ctx.r10.s32, ctx.xer);
	// bge cr6,0x823bb068
	if (!ctx.cr6.lt) goto loc_823BB068;
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
loc_823BB068:
	// sth r10,312(r11)
	REX_STORE_U16(ctx.r11.u32 + 312, ctx.r10.u16);
loc_823BB06C:
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_823EEF30) {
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
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// li r30,0
	ctx.r30.s64 = 0;
	// addi r11,r11,-9240
	ctx.r11.s64 = ctx.r11.s64 + -9240;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// addi r10,r11,182
	ctx.r10.s64 = ctx.r11.s64 + 182;
	// addi r11,r11,6
	ctx.r11.s64 = ctx.r11.s64 + 6;
loc_823EEF5C:
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// stb r30,0(r11)
	REX_STORE_U8(ctx.r11.u32 + 0, ctx.r30.u8);
	// stb r30,0(r10)
	REX_STORE_U8(ctx.r10.u32 + 0, ctx.r30.u8);
	// addi r11,r11,44
	ctx.r11.s64 = ctx.r11.s64 + 44;
	// clrlwi r9,r9,24
	ctx.r9.u64 = ctx.r9.u32 & 0xFF;
	// addi r10,r10,16
	ctx.r10.s64 = ctx.r10.s64 + 16;
	// cmplwi cr6,r9,4
	ctx.cr6.Compare<u32>(ctx.r9.u32, 4, ctx.xer);
	// blt cr6,0x823eef5c
	if (ctx.cr6.lt) goto loc_823EEF5C;
	// bl 0x823e4410
	ctx.lr = 0x823EEF80;
	sub_823E4410(ctx, base);
	// bl 0x823e8af8
	ctx.lr = 0x823EEF84;
	sub_823E8AF8(ctx, base);
	// bl 0x823e45f8
	ctx.lr = 0x823EEF88;
	sub_823E45F8(ctx, base);
	// bl 0x823e4b90
	ctx.lr = 0x823EEF8C;
	sub_823E4B90(ctx, base);
	// bl 0x823e4c48
	ctx.lr = 0x823EEF90;
	sub_823E4C48(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r10,-3953(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + -3953);
	// addi r8,r10,1
	ctx.r8.s64 = ctx.r10.s64 + 1;
	// clrlwi r10,r8,24
	ctx.r10.u64 = ctx.r8.u32 & 0xFF;
	// cmplwi cr6,r10,17
	ctx.cr6.Compare<u32>(ctx.r10.u32, 17, ctx.xer);
	// stb r10,-3953(r11)
	REX_STORE_U8(ctx.r11.u32 + -3953, ctx.r10.u8);
	// blt cr6,0x823eefb4
	if (ctx.cr6.lt) goto loc_823EEFB4;
	// mr r10,r30
	ctx.r10.u64 = ctx.r30.u64;
	// stb r10,-3953(r11)
	REX_STORE_U8(ctx.r11.u32 + -3953, ctx.r10.u8);
loc_823EEFB4:
	// bl 0x823e7c20
	ctx.lr = 0x823EEFB8;
	sub_823E7C20(ctx, base);
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r31,-31997
	ctx.r31.s64 = -2096955392;
	// addi r11,r11,23748
	ctx.r11.s64 = ctx.r11.s64 + 23748;
	// lbz r6,-13977(r10)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r10.u32 + -13977);
	// lbzx r5,r6,r11
	ctx.r5.u64 = REX_LOAD_U8(ctx.r6.u32 + ctx.r11.u32);
	// cmplwi cr6,r5,19
	ctx.cr6.Compare<u32>(ctx.r5.u32, 19, ctx.xer);
	// bne cr6,0x823eeff8
	if (!ctx.cr6.eq) goto loc_823EEFF8;
	// lbz r4,23744(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 23744);
	// cmplwi cr6,r4,9
	ctx.cr6.Compare<u32>(ctx.r4.u32, 9, ctx.xer);
	// beq cr6,0x823eeff8
	if (ctx.cr6.eq) goto loc_823EEFF8;
	// lis r11,-32768
	ctx.r11.s64 = -2147483648;
	// lis r10,-32058
	ctx.r10.s64 = -2100953088;
	// ori r11,r11,33
	ctx.r11.u64 = ctx.r11.u64 | 33;
	// stw r11,23828(r10)
	REX_STORE_U32(ctx.r10.u32 + 23828, ctx.r11.u32);
	// b 0x823ef008
	goto loc_823EF008;
loc_823EEFF8:
	// cmpwi cr6,r3,-1
	ctx.cr6.Compare<i32>(ctx.r3.s32, -1, ctx.xer);
	// beq cr6,0x823ef008
	if (ctx.cr6.eq) goto loc_823EF008;
	// lis r11,-32058
	ctx.r11.s64 = -2100953088;
	// stw r3,23828(r11)
	REX_STORE_U32(ctx.r11.u32 + 23828, ctx.r3.u32);
loc_823EF008:
	// bl 0x823e84f0
	ctx.lr = 0x823EF00C;
	sub_823E84F0(ctx, base);
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// lwz r11,-18556(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -18556);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x823ef058
	if (ctx.cr6.eq) goto loc_823EF058;
	// lbz r3,23744(r31)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r31.u32 + 23744);
	// cmplwi cr6,r3,5
	ctx.cr6.Compare<u32>(ctx.r3.u32, 5, ctx.xer);
	// bne cr6,0x823ef058
	if (!ctx.cr6.eq) goto loc_823EF058;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r11,23750(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 23750);
	// cmplwi cr6,r11,6
	ctx.cr6.Compare<u32>(ctx.r11.u32, 6, ctx.xer);
	// bne cr6,0x823ef058
	if (!ctx.cr6.eq) goto loc_823EF058;
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r11,r11,-16536
	ctx.r11.s64 = ctx.r11.s64 + -16536;
	// lbz r10,42(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 42);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x823ef058
	if (!ctx.cr6.eq) goto loc_823EF058;
	// lis r10,-31989
	ctx.r10.s64 = -2096431104;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// stw r11,-11268(r10)
	REX_STORE_U32(ctx.r10.u32 + -11268, ctx.r11.u32);
loc_823EF058:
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

DEFINE_REX_FUNC(sub_823FADD0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x823FADD8;
	__savegprlr_24(ctx, base);
	// stfd f31,-80(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -80, ctx.f31.u64);
	// stwu r1,-224(r1)
	ea = -224 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// fmr f31,f1
	ctx.f31.f64 = ctx.f1.f64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// lwz r28,24(r31)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// addi r8,r1,128
	ctx.r8.s64 = ctx.r1.s64 + 128;
	// lwz r27,28(r31)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// lwz r26,32(r31)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// lwz r25,36(r31)
	ctx.r25.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// lwz r24,24(r30)
	ctx.r24.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// stw r28,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r28.u32);
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// lwz r28,28(r30)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stw r27,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r27.u32);
	// stw r26,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r26.u32);
	// lwz r27,32(r30)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r30.u32 + 32);
	// stw r25,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r25.u32);
	// lwz r26,36(r30)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r30.u32 + 36);
	// stw r24,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r24.u32);
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// stw r28,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r28.u32);
	// lwz r25,28(r31)
	ctx.r25.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// lwz r28,32(r31)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// stw r27,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r27.u32);
	// stw r26,12(r10)
	REX_STORE_U32(ctx.r10.u32 + 12, ctx.r26.u32);
	// lwz r27,36(r31)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// mr r10,r24
	ctx.r10.u64 = ctx.r24.u64;
	// stw r11,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// stw r25,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r25.u32);
	// lwz r11,28(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
	// stw r28,8(r9)
	REX_STORE_U32(ctx.r9.u32 + 8, ctx.r28.u32);
	// lwz r26,32(r30)
	ctx.r26.u64 = REX_LOAD_U32(ctx.r30.u32 + 32);
	// lwz r28,36(r30)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r30.u32 + 36);
	// stw r27,12(r9)
	REX_STORE_U32(ctx.r9.u32 + 12, ctx.r27.u32);
	// stw r10,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r10.u32);
	// stw r11,4(r8)
	REX_STORE_U32(ctx.r8.u32 + 4, ctx.r11.u32);
	// stw r26,8(r8)
	REX_STORE_U32(ctx.r8.u32 + 8, ctx.r26.u32);
	// stw r28,12(r8)
	REX_STORE_U32(ctx.r8.u32 + 12, ctx.r28.u32);
	// bl 0x823fb058
	ctx.lr = 0x823FAE98;
	sub_823FB058(ctx, base);
	// lfs f0,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f13,f31,f0
	ctx.f13.f64 = f64(f32(ctx.f31.f64 - ctx.f0.f64));
	// stfs f13,4(r31)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// lfs f12,4(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 4);
	ctx.f12.f64 = f64(temp.f32);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// addi r7,r29,16
	ctx.r7.s64 = ctx.r29.s64 + 16;
	// fsubs f11,f31,f12
	ctx.f11.f64 = f64(f32(ctx.f31.f64 - ctx.f12.f64));
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// stfs f11,4(r30)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r30.u32 + 4, temp.u32);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// bl 0x823fb058
	ctx.lr = 0x823FAECC;
	sub_823FB058(ctx, base);
	// rlwinm r11,r28,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 1) & 0xFFFFFFFE;
	// add r11,r11,r3
	ctx.r11.u64 = ctx.r11.u64 + ctx.r3.u64;
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// bgt cr6,0x823fb048
	if (ctx.cr6.gt) goto loc_823FB048;
	// lis r12,-32192
	ctx.r12.s64 = -2109734912;
	// addi r12,r12,-20748
	ctx.r12.s64 = ctx.r12.s64 + -20748;
	// rlwinm r0,r11,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r11.u32) {
	case 0:
		goto loc_823FAF04;
	case 1:
		goto loc_823FAF58;
	case 2:
		goto loc_823FAFAC;
	case 3:
		goto loc_823FB000;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_823FAF04:
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r7,8(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r6,12(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r5,0(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r9,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r9.u32);
	// lwz r4,4(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r8,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r8.u32);
	// lwz r3,8(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// stw r7,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r7.u32);
	// lwz r11,12(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// stw r6,36(r31)
	REX_STORE_U32(ctx.r31.u32 + 36, ctx.r6.u32);
	// stw r5,24(r30)
	REX_STORE_U32(ctx.r30.u32 + 24, ctx.r5.u32);
	// stw r4,28(r30)
	REX_STORE_U32(ctx.r30.u32 + 28, ctx.r4.u32);
	// stw r3,32(r30)
	REX_STORE_U32(ctx.r30.u32 + 32, ctx.r3.u32);
	// stw r11,36(r30)
	REX_STORE_U32(ctx.r30.u32 + 36, ctx.r11.u32);
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// lfd f31,-80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
loc_823FAF58:
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r7,8(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r6,12(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r5,0(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r9,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r9.u32);
	// lwz r4,4(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r8,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r8.u32);
	// lwz r3,8(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// stw r7,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r7.u32);
	// lwz r11,12(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// stw r6,36(r31)
	REX_STORE_U32(ctx.r31.u32 + 36, ctx.r6.u32);
	// stw r5,24(r30)
	REX_STORE_U32(ctx.r30.u32 + 24, ctx.r5.u32);
	// stw r4,28(r30)
	REX_STORE_U32(ctx.r30.u32 + 28, ctx.r4.u32);
	// stw r3,32(r30)
	REX_STORE_U32(ctx.r30.u32 + 32, ctx.r3.u32);
	// stw r11,36(r30)
	REX_STORE_U32(ctx.r30.u32 + 36, ctx.r11.u32);
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// lfd f31,-80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
loc_823FAFAC:
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r7,8(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r6,12(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r5,0(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r9,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r9.u32);
	// lwz r4,4(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r8,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r8.u32);
	// lwz r3,8(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// stw r7,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r7.u32);
	// lwz r11,12(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// stw r6,36(r31)
	REX_STORE_U32(ctx.r31.u32 + 36, ctx.r6.u32);
	// stw r5,24(r30)
	REX_STORE_U32(ctx.r30.u32 + 24, ctx.r5.u32);
	// stw r4,28(r30)
	REX_STORE_U32(ctx.r30.u32 + 28, ctx.r4.u32);
	// stw r3,32(r30)
	REX_STORE_U32(ctx.r30.u32 + 32, ctx.r3.u32);
	// stw r11,36(r30)
	REX_STORE_U32(ctx.r30.u32 + 36, ctx.r11.u32);
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// lfd f31,-80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
loc_823FB000:
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r7,8(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r6,12(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r5,0(r10)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// stw r9,24(r31)
	REX_STORE_U32(ctx.r31.u32 + 24, ctx.r9.u32);
	// lwz r4,4(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r8,28(r31)
	REX_STORE_U32(ctx.r31.u32 + 28, ctx.r8.u32);
	// lwz r3,8(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// stw r7,32(r31)
	REX_STORE_U32(ctx.r31.u32 + 32, ctx.r7.u32);
	// lwz r11,12(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// stw r6,36(r31)
	REX_STORE_U32(ctx.r31.u32 + 36, ctx.r6.u32);
	// stw r5,24(r30)
	REX_STORE_U32(ctx.r30.u32 + 24, ctx.r5.u32);
	// stw r4,28(r30)
	REX_STORE_U32(ctx.r30.u32 + 28, ctx.r4.u32);
	// stw r3,32(r30)
	REX_STORE_U32(ctx.r30.u32 + 32, ctx.r3.u32);
	// stw r11,36(r30)
	REX_STORE_U32(ctx.r30.u32 + 36, ctx.r11.u32);
loc_823FB048:
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// lfd f31,-80(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82415E50) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dcc
	ctx.lr = 0x82415E58;
	__savegprlr_17(ctx, base);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// li r17,255
	ctx.r17.s64 = 255;
	// rlwinm r10,r3,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 1) & 0xFFFFFFFE;
	// mulli r9,r3,612
	ctx.r9.s64 = static_cast<i64>(ctx.r3.u64 * static_cast<u64>(612));
	// lfs f0,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// rlwinm r8,r3,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r7,r11,-22520
	ctx.r7.s64 = ctx.r11.s64 + -22520;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r6,r11,-23920
	ctx.r6.s64 = ctx.r11.s64 + -23920;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r5,r11,-23148
	ctx.r5.s64 = ctx.r11.s64 + -23148;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// sthx r17,r10,r6
	REX_STORE_U16(ctx.r10.u32 + ctx.r6.u32, ctx.r17.u16);
	// add r6,r9,r7
	ctx.r6.u64 = ctx.r9.u64 + ctx.r7.u64;
	// addi r4,r11,-20020
	ctx.r4.s64 = ctx.r11.s64 + -20020;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// stbx r17,r5,r3
	REX_STORE_U8(ctx.r5.u32 + ctx.r3.u32, ctx.r17.u8);
	// li r5,100
	ctx.r5.s64 = 100;
	// addi r31,r11,-23780
	ctx.r31.s64 = ctx.r11.s64 + -23780;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r30,r11,25996
	ctx.r30.s64 = ctx.r11.s64 + 25996;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r29,r11,-18624
	ctx.r29.s64 = ctx.r11.s64 + -18624;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r28,r11,-23316
	ctx.r28.s64 = ctx.r11.s64 + -23316;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r27,r11,-18900
	ctx.r27.s64 = ctx.r11.s64 + -18900;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r26,r11,-15952
	ctx.r26.s64 = ctx.r11.s64 + -15952;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r25,r11,-23404
	ctx.r25.s64 = ctx.r11.s64 + -23404;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r24,r11,-23496
	ctx.r24.s64 = ctx.r11.s64 + -23496;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// stbx r5,r25,r3
	REX_STORE_U8(ctx.r25.u32 + ctx.r3.u32, ctx.r5.u8);
	// addi r23,r11,-20064
	ctx.r23.s64 = ctx.r11.s64 + -20064;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// stbx r5,r24,r3
	REX_STORE_U8(ctx.r24.u32 + ctx.r3.u32, ctx.r5.u8);
	// addi r22,r11,-23848
	ctx.r22.s64 = ctx.r11.s64 + -23848;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r21,r11,-15808
	ctx.r21.s64 = ctx.r11.s64 + -15808;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// stfsx f0,r8,r22
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r8.u32 + ctx.r22.u32, temp.u32);
	// addi r20,r11,-19228
	ctx.r20.s64 = ctx.r11.s64 + -19228;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r19,r11,-19220
	ctx.r19.s64 = ctx.r11.s64 + -19220;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// addi r18,r11,-19252
	ctx.r18.s64 = ctx.r11.s64 + -19252;
	// li r11,0
	ctx.r11.s64 = 0;
	// stwx r6,r8,r18
	REX_STORE_U32(ctx.r8.u32 + ctx.r18.u32, ctx.r6.u32);
	// li r8,3
	ctx.r8.s64 = 3;
	// sthx r11,r10,r30
	REX_STORE_U16(ctx.r10.u32 + ctx.r30.u32, ctx.r11.u16);
	// sthx r11,r10,r29
	REX_STORE_U16(ctx.r10.u32 + ctx.r29.u32, ctx.r11.u16);
	// addi r10,r7,196
	ctx.r10.s64 = ctx.r7.s64 + 196;
	// stbx r11,r4,r3
	REX_STORE_U8(ctx.r4.u32 + ctx.r3.u32, ctx.r11.u8);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stbx r11,r31,r3
	REX_STORE_U8(ctx.r31.u32 + ctx.r3.u32, ctx.r11.u8);
	// add r9,r9,r10
	ctx.r9.u64 = ctx.r9.u64 + ctx.r10.u64;
	// stbx r11,r28,r3
	REX_STORE_U8(ctx.r28.u32 + ctx.r3.u32, ctx.r11.u8);
	// stbx r11,r27,r3
	REX_STORE_U8(ctx.r27.u32 + ctx.r3.u32, ctx.r11.u8);
	// stbx r11,r26,r3
	REX_STORE_U8(ctx.r26.u32 + ctx.r3.u32, ctx.r11.u8);
	// stbx r11,r23,r3
	REX_STORE_U8(ctx.r23.u32 + ctx.r3.u32, ctx.r11.u8);
	// stbx r11,r21,r3
	REX_STORE_U8(ctx.r21.u32 + ctx.r3.u32, ctx.r11.u8);
	// stbx r11,r20,r3
	REX_STORE_U8(ctx.r20.u32 + ctx.r3.u32, ctx.r11.u8);
	// stbx r11,r19,r3
	REX_STORE_U8(ctx.r19.u32 + ctx.r3.u32, ctx.r11.u8);
	// rlwinm r11,r3,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 1) & 0xFFFFFFFE;
	// add r5,r3,r11
	ctx.r5.u64 = ctx.r3.u64 + ctx.r11.u64;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// rlwinm r10,r5,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r11,r11,-23044
	ctx.r11.s64 = ctx.r11.s64 + -23044;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// li r10,1
	ctx.r10.s64 = 1;
loc_82415F7C:
	// addi r4,r9,-196
	ctx.r4.s64 = ctx.r9.s64 + -196;
	// stw r7,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r7.u32);
	// addi r8,r8,-1
	ctx.r8.s64 = ctx.r8.s64 + -1;
	// stb r10,4(r9)
	REX_STORE_U8(ctx.r9.u32 + 4, ctx.r10.u8);
	// addi r9,r9,204
	ctx.r9.s64 = ctx.r9.s64 + 204;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// stw r4,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r4.u32);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// bne cr6,0x82415f7c
	if (!ctx.cr6.eq) goto loc_82415F7C;
	// b 0x82a02e1c
	__restgprlr_17(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82425998) {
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
	// bl 0x82a03a74
	ctx.lr = 0x824259B0;
	__savefpr_27(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// extsw r11,r5
	ctx.r11.s64 = ctx.r5.s32;
	// fmr f30,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f30.f64 = ctx.f1.f64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f31,-14124(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14124);
	ctx.f31.f64 = f64(temp.f32);
	// lfd f0,80(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f13,f0
	ctx.f13.f64 = f64(ctx.f0.s64);
	// frsp f29,f13
	ctx.f29.f64 = f64(f32(ctx.f13.f64));
	// fmuls f1,f29,f31
	ctx.f1.f64 = f64(f32(ctx.f29.f64 * ctx.f31.f64));
	// bl 0x82a00208
	ctx.lr = 0x824259E4;
	sub_82A00208(ctx, base);
	// extsw r10,r30
	ctx.r10.s64 = ctx.r30.s32;
	// frsp f12,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f12.f64 = f64(f32(ctx.f1.f64));
	// std r10,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// fmuls f28,f12,f30
	ctx.f28.f64 = f64(f32(ctx.f12.f64 * ctx.f30.f64));
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f27,f10
	ctx.f27.f64 = f64(f32(ctx.f10.f64));
	// fmuls f1,f27,f31
	ctx.f1.f64 = f64(f32(ctx.f27.f64 * ctx.f31.f64));
	// bl 0x82a00208
	ctx.lr = 0x82425A08;
	sub_82A00208(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// fmuls f1,f29,f31
	ctx.f1.f64 = f64(f32(ctx.f29.f64 * ctx.f31.f64));
	// frsp f9,f0
	ctx.f9.f64 = f64(f32(ctx.f0.f64));
	// fmuls f8,f9,f28
	ctx.f8.f64 = f64(f32(ctx.f9.f64 * ctx.f28.f64));
	// stfs f8,0(r31)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r31.u32 + 0, temp.u32);
	// bl 0x82a00130
	ctx.lr = 0x82425A20;
	sub_82A00130(ctx, base);
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// fmuls f1,f27,f31
	ctx.f1.f64 = f64(f32(ctx.f27.f64 * ctx.f31.f64));
	// frsp f7,f0
	ctx.f7.f64 = f64(f32(ctx.f0.f64));
	// fmuls f6,f7,f30
	ctx.f6.f64 = f64(f32(ctx.f7.f64 * ctx.f30.f64));
	// stfs f6,4(r31)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// bl 0x82a00130
	ctx.lr = 0x82425A38;
	sub_82A00130(ctx, base);
	// frsp f5,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f5.f64 = f64(f32(ctx.f1.f64));
	// fmuls f4,f5,f28
	ctx.f4.f64 = f64(f32(ctx.f5.f64 * ctx.f28.f64));
	// fneg f3,f4
	ctx.f3.u64 = ctx.f4.u64 ^ 0x8000000000000000;
	// stfs f3,8(r31)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// addi r12,r1,-24
	ctx.r12.s64 = ctx.r1.s64 + -24;
	// bl 0x82a03ac0
	ctx.lr = 0x82425A54;
	__restfpr_27(ctx, base);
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

DEFINE_REX_FUNC(sub_8242CB10) {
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
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r11,r11,-32304
	ctx.r11.s64 = ctx.r11.s64 + -32304;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r4,10
	ctx.r4.s64 = 10;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,6336(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 6336);
	// mulli r11,r11,62
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(62));
	// addi r5,r11,26
	ctx.r5.s64 = ctx.r11.s64 + 26;
	// bl 0x8242ba28
	ctx.lr = 0x8242CB48;
	sub_8242BA28(ctx, base);
	// addi r3,r31,21
	ctx.r3.s64 = ctx.r31.s64 + 21;
	// bl 0x8242c8c0
	ctx.lr = 0x8242CB50;
	sub_8242C8C0(ctx, base);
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

DEFINE_REX_FUNC(sub_8242EA40) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r10,r11,-32304
	ctx.r10.s64 = ctx.r11.s64 + -32304;
	// mr r11,r7
	ctx.r11.u64 = ctx.r7.u64;
	// mr r9,r7
	ctx.r9.u64 = ctx.r7.u64;
	// li r8,8
	ctx.r8.s64 = 8;
	// stw r11,7156(r10)
	REX_STORE_U32(ctx.r10.u32 + 7156, ctx.r11.u32);
	// addi r11,r10,6704
	ctx.r11.s64 = ctx.r10.s64 + 6704;
	// stw r11,7152(r10)
	REX_STORE_U32(ctx.r10.u32 + 7152, ctx.r11.u32);
	// addi r11,r10,6744
	ctx.r11.s64 = ctx.r10.s64 + 6744;
loc_8242EA68:
	// cmplwi cr6,r9,7
	ctx.cr6.Compare<u32>(ctx.r9.u32, 7, ctx.xer);
	// sth r7,-32(r11)
	REX_STORE_U16(ctx.r11.u32 + -32, ctx.r7.u16);
	// std r7,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r7.u64);
	// stw r7,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r7.u32);
	// stw r7,-40(r11)
	REX_STORE_U32(ctx.r11.u32 + -40, ctx.r7.u32);
	// bge cr6,0x8242ea88
	if (!ctx.cr6.lt) goto loc_8242EA88;
	// addi r6,r11,16
	ctx.r6.s64 = ctx.r11.s64 + 16;
	// stw r6,-40(r11)
	REX_STORE_U32(ctx.r11.u32 + -40, ctx.r6.u32);
loc_8242EA88:
	// addi r8,r8,-1
	ctx.r8.s64 = ctx.r8.s64 + -1;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// addi r11,r11,56
	ctx.r11.s64 = ctx.r11.s64 + 56;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x8242ea68
	if (!ctx.cr6.eq) goto loc_8242EA68;
	// stw r7,7160(r10)
	REX_STORE_U32(ctx.r10.u32 + 7160, ctx.r7.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82431880) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82431888;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r10,22(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 22);
	// cmplwi cr6,r10,8
	ctx.cr6.Compare<u32>(ctx.r10.u32, 8, ctx.xer);
	// bgt cr6,0x82431ca0
	if (ctx.cr6.gt) goto loc_82431CA0;
	// lis r12,-32189
	ctx.r12.s64 = -2109538304;
	// addi r12,r12,6328
	ctx.r12.s64 = ctx.r12.s64 + 6328;
	// rlwinm r0,r10,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r0,r12,r0
	ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.r10.u32) {
	case 0:
		goto loc_824318DC;
	case 1:
		goto loc_82431934;
	case 2:
		goto loc_82431A04;
	case 3:
		goto loc_82431A4C;
	case 4:
		goto loc_82431A88;
	case 5:
		goto loc_82431C10;
	case 6:
		goto loc_82431C10;
	case 7:
		goto loc_82431C7C;
	case 8:
		goto loc_82431C7C;
	default:
		__builtin_trap(); // Switch case out of range
	}
loc_824318DC:
	// lwz r11,148(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 148);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x82431ca0
	if (ctx.cr6.eq) goto loc_82431CA0;
	// lwz r10,26(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 26);
	// lwz r9,156(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 156);
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// bne cr6,0x82431ca0
	if (!ctx.cr6.eq) goto loc_82431CA0;
	// li r29,0
	ctx.r29.s64 = 0;
	// lwz r11,144(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 144);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// stw r29,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r29.u32);
	// beq cr6,0x82431924
	if (ctx.cr6.eq) goto loc_82431924;
	// addi r8,r11,-3
	ctx.r8.s64 = ctx.r11.s64 + -3;
	// cmplwi cr6,r8,4
	ctx.cr6.Compare<u32>(ctx.r8.u32, 4, ctx.xer);
	// bgt cr6,0x82431ca0
	if (ctx.cr6.gt) goto loc_82431CA0;
	// stw r29,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r29.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82431924:
	// li r7,2
	ctx.r7.s64 = 2;
	// stw r7,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r7.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82431934:
	// lwz r11,144(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 144);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x824319b0
	if (!ctx.cr6.eq) goto loc_824319B0;
	// addi r6,r30,13
	ctx.r6.s64 = ctx.r30.s64 + 13;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r31,8
	ctx.r11.s64 = ctx.r31.s64 + 8;
	// ld r4,0(r6)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r6.u32 + 0);
loc_82431950:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// cmpld cr6,r5,r4
	ctx.cr6.Compare<u64>(ctx.r5.u64, ctx.r4.u64, ctx.xer);
	// beq cr6,0x82431998
	if (ctx.cr6.eq) goto loc_82431998;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// cmplwi cr6,r10,16
	ctx.cr6.Compare<u32>(ctx.r10.u32, 16, ctx.xer);
	// blt cr6,0x82431950
	if (ctx.cr6.lt) goto loc_82431950;
	// std r4,136(r31)
	REX_STORE_U64(ctx.r31.u32 + 136, ctx.r4.u64);
	// li r11,3
	ctx.r11.s64 = 3;
	// lwz r10,26(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 26);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// rotlwi r6,r10,0
	ctx.r6.u64 = __builtin_rotateleft32(ctx.r10.u32, 0);
	// stw r11,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r11.u32);
	// stw r10,156(r31)
	REX_STORE_U32(ctx.r31.u32 + 156, ctx.r10.u32);
	// bl 0x82431ca8
	ctx.lr = 0x82431990;
	sub_82431CA8(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82431998:
	// li r5,6
	ctx.r5.s64 = 6;
	// lwz r6,26(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 26);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82431ca8
	ctx.lr = 0x824319A8;
	sub_82431CA8(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_824319B0:
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// bne cr6,0x824319e4
	if (!ctx.cr6.eq) goto loc_824319E4;
	// addi r9,r30,13
	ctx.r9.s64 = ctx.r30.s64 + 13;
	// ld r4,136(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 136);
	// ld r8,0(r9)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r9.u32 + 0);
	// cmpld cr6,r8,r4
	ctx.cr6.Compare<u64>(ctx.r8.u64, ctx.r4.u64, ctx.xer);
	// bne cr6,0x824319e4
	if (!ctx.cr6.eq) goto loc_824319E4;
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r6,156(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 156);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82431ca8
	ctx.lr = 0x824319DC;
	sub_82431CA8(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_824319E4:
	// addi r7,r30,13
	ctx.r7.s64 = ctx.r30.s64 + 13;
	// lwz r6,26(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 26);
	// li r5,3
	ctx.r5.s64 = 3;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// ld r4,0(r7)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r7.u32 + 0);
	// bl 0x82431ca8
	ctx.lr = 0x824319FC;
	sub_82431CA8(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82431A04:
	// lwz r6,144(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 144);
	// cmplwi cr6,r6,3
	ctx.cr6.Compare<u32>(ctx.r6.u32, 3, ctx.xer);
	// bne cr6,0x82431ca0
	if (!ctx.cr6.eq) goto loc_82431CA0;
	// addi r5,r30,13
	ctx.r5.s64 = ctx.r30.s64 + 13;
	// ld r4,136(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 136);
	// ld r3,0(r5)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r5.u32 + 0);
	// cmpld cr6,r3,r4
	ctx.cr6.Compare<u64>(ctx.r3.u64, ctx.r4.u64, ctx.xer);
	// bne cr6,0x82431ca0
	if (!ctx.cr6.eq) goto loc_82431CA0;
	// li r29,0
	ctx.r29.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r29,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r29.u32);
	// lwz r6,26(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 26);
	// bl 0x82431ca8
	ctx.lr = 0x82431A3C;
	sub_82431CA8(ctx, base);
	// stw r29,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r29.u32);
	// stw r29,168(r31)
	REX_STORE_U32(ctx.r31.u32 + 168, ctx.r29.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82431A4C:
	// lwz r11,144(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 144);
	// cmplwi cr6,r11,2
	ctx.cr6.Compare<u32>(ctx.r11.u32, 2, ctx.xer);
	// bne cr6,0x82431ca0
	if (!ctx.cr6.eq) goto loc_82431CA0;
	// addi r10,r30,13
	ctx.r10.s64 = ctx.r30.s64 + 13;
	// ld r9,136(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 136);
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// cmpld cr6,r9,r8
	ctx.cr6.Compare<u64>(ctx.r9.u64, ctx.r8.u64, ctx.xer);
	// bne cr6,0x82431ca0
	if (!ctx.cr6.eq) goto loc_82431CA0;
	// li r29,0
	ctx.r29.s64 = 0;
	// li r7,3
	ctx.r7.s64 = 3;
	// stw r29,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r29.u32);
	// stw r29,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r29.u32);
	// stw r7,164(r31)
	REX_STORE_U32(ctx.r31.u32 + 164, ctx.r7.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82431A88:
	// lwz r6,144(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 144);
	// cmplwi cr6,r6,2
	ctx.cr6.Compare<u32>(ctx.r6.u32, 2, ctx.xer);
	// bne cr6,0x82431bf8
	if (!ctx.cr6.eq) goto loc_82431BF8;
	// addi r5,r30,13
	ctx.r5.s64 = ctx.r30.s64 + 13;
	// ld r11,136(r31)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r31.u32 + 136);
	// ld r4,0(r5)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r5.u32 + 0);
	// cmpld cr6,r11,r4
	ctx.cr6.Compare<u64>(ctx.r11.u64, ctx.r4.u64, ctx.xer);
	// bne cr6,0x82431bf8
	if (!ctx.cr6.eq) goto loc_82431BF8;
	// li r29,0
	ctx.r29.s64 = 0;
	// std r11,0(r31)
	REX_STORE_U64(ctx.r31.u32 + 0, ctx.r11.u64);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r11
	ctx.r4.u64 = ctx.r11.u64;
	// stw r29,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r29.u32);
	// stw r29,164(r31)
	REX_STORE_U32(ctx.r31.u32 + 164, ctx.r29.u32);
	// std r29,136(r31)
	REX_STORE_U64(ctx.r31.u32 + 136, ctx.r29.u64);
	// lwz r6,26(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 26);
	// bl 0x82431ca8
	ctx.lr = 0x82431AD0;
	sub_82431CA8(ctx, base);
	// bl 0x8243c3b0
	ctx.lr = 0x82431AD4;
	sub_8243C3B0(ctx, base);
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// bne cr6,0x82431b50
	if (!ctx.cr6.eq) goto loc_82431B50;
	// lis r28,-32227
	ctx.r28.s64 = -2112028672;
	// stw r29,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r29.u32);
	// lwz r3,22500(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 22500);
	// mtctr r3
	ctx.ctr.u64 = ctx.r3.u64;
	// bctrl 
	ctx.lr = 0x82431AF0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// ld r29,0(r31)
	ctx.r29.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// bl 0x8243c3b0
	ctx.lr = 0x82431AFC;
	sub_8243C3B0(ctx, base);
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// addi r30,r11,-16536
	ctx.r30.s64 = ctx.r11.s64 + -16536;
	// bne cr6,0x82431b2c
	if (!ctx.cr6.eq) goto loc_82431B2C;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// addi r3,r30,54
	ctx.r3.s64 = ctx.r30.s64 + 54;
	// bl 0x824324f0
	ctx.lr = 0x82431B1C;
	sub_824324F0(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82431b2c
	if (ctx.cr6.eq) goto loc_82431B2C;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82437440
	ctx.lr = 0x82431B2C;
	sub_82437440(ctx, base);
loc_82431B2C:
	// lwz r11,22500(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 22500);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82431B38;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r3,r30,54
	ctx.r3.s64 = ctx.r30.s64 + 54;
	// bl 0x8243e678
	ctx.lr = 0x82431B44;
	sub_8243E678(ctx, base);
	// stw r3,152(r31)
	REX_STORE_U32(ctx.r31.u32 + 152, ctx.r3.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82431B50:
	// li r10,6
	ctx.r10.s64 = 6;
	// addi r30,r31,172
	ctx.r30.s64 = ctx.r31.s64 + 172;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,30
	ctx.r5.s64 = 30;
	// li r4,8
	ctx.r4.s64 = 8;
	// stw r10,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r10.u32);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8242ba28
	ctx.lr = 0x82431B74;
	sub_8242BA28(ctx, base);
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// ld r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// li r7,34
	ctx.r7.s64 = 34;
	// lwz r8,156(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 156);
	// addi r6,r31,175
	ctx.r6.s64 = ctx.r31.s64 + 175;
	// li r5,7
	ctx.r5.s64 = 7;
	// addi r11,r11,-16536
	ctx.r11.s64 = ctx.r11.s64 + -16536;
	// stb r7,193(r31)
	REX_STORE_U8(ctx.r31.u32 + 193, ctx.r7.u8);
	// std r9,0(r6)
	REX_STORE_U64(ctx.r6.u32 + 0, ctx.r9.u64);
	// stw r5,194(r31)
	REX_STORE_U32(ctx.r31.u32 + 194, ctx.r5.u32);
	// stw r8,198(r31)
	REX_STORE_U32(ctx.r31.u32 + 198, ctx.r8.u32);
	// lhz r4,58(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 58);
	// lhz r10,60(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 60);
	// rotlwi r3,r4,16
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r4.u32, 16);
	// or r10,r10,r3
	ctx.r10.u64 = ctx.r10.u64 | ctx.r3.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82431bc4
	if (ctx.cr6.eq) goto loc_82431BC4;
	// addi r9,r11,62
	ctx.r9.s64 = ctx.r11.s64 + 62;
	// ld r4,0(r9)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r9.u32 + 0);
	// b 0x82431bc8
	goto loc_82431BC8;
loc_82431BC4:
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
loc_82431BC8:
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// addi r3,r11,-32304
	ctx.r3.s64 = ctx.r11.s64 + -32304;
	// bl 0x8242bc58
	ctx.lr = 0x82431BD4;
	sub_8242BC58(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// addi r4,r3,380
	ctx.r4.s64 = ctx.r3.s64 + 380;
	// bne cr6,0x82431be4
	if (!ctx.cr6.eq) goto loc_82431BE4;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
loc_82431BE4:
	// li r5,1000
	ctx.r5.s64 = 1000;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8244af20
	ctx.lr = 0x82431BF0;
	sub_8244AF20(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82431BF8:
	// addi r8,r30,13
	ctx.r8.s64 = ctx.r30.s64 + 13;
	// ld r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// ld r7,0(r8)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r8.u32 + 0);
	// cmpld cr6,r4,r7
	ctx.cr6.Compare<u64>(ctx.r4.u64, ctx.r7.u64, ctx.xer);
	// bne cr6,0x82431ca0
	if (!ctx.cr6.eq) goto loc_82431CA0;
	// b 0x82431c90
	goto loc_82431C90;
loc_82431C10:
	// lwz r11,144(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 144);
	// cmplwi cr6,r11,2
	ctx.cr6.Compare<u32>(ctx.r11.u32, 2, ctx.xer);
	// beq cr6,0x82431c2c
	if (ctx.cr6.eq) goto loc_82431C2C;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x82431ca0
	if (!ctx.cr6.eq) goto loc_82431CA0;
	// cmplwi cr6,r10,6
	ctx.cr6.Compare<u32>(ctx.r10.u32, 6, ctx.xer);
	// bne cr6,0x82431ca0
	if (!ctx.cr6.eq) goto loc_82431CA0;
loc_82431C2C:
	// addi r6,r30,13
	ctx.r6.s64 = ctx.r30.s64 + 13;
	// ld r4,136(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 136);
	// ld r5,0(r6)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r6.u32 + 0);
	// cmpld cr6,r4,r5
	ctx.cr6.Compare<u64>(ctx.r4.u64, ctx.r5.u64, ctx.xer);
	// bne cr6,0x82431ca0
	if (!ctx.cr6.eq) goto loc_82431CA0;
	// lwz r3,156(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 156);
	// lwz r11,26(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 26);
	// cmplw cr6,r11,r3
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r3.u32, ctx.xer);
	// bne cr6,0x82431ca0
	if (!ctx.cr6.eq) goto loc_82431CA0;
	// li r29,0
	ctx.r29.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r29,144(r31)
	REX_STORE_U32(ctx.r31.u32 + 144, ctx.r29.u32);
	// stw r29,148(r31)
	REX_STORE_U32(ctx.r31.u32 + 148, ctx.r29.u32);
	// lwz r6,26(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 26);
	// bl 0x82431ca8
	ctx.lr = 0x82431C6C;
	sub_82431CA8(ctx, base);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r10,164(r31)
	REX_STORE_U32(ctx.r31.u32 + 164, ctx.r10.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_82431C7C:
	// bl 0x8243c3b0
	ctx.lr = 0x82431C80;
	sub_8243C3B0(ctx, base);
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// bne cr6,0x82431ca0
	if (!ctx.cr6.eq) goto loc_82431CA0;
	// addi r9,r30,13
	ctx.r9.s64 = ctx.r30.s64 + 13;
	// ld r4,0(r9)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r9.u32 + 0);
loc_82431C90:
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r6,26(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 26);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82431ca8
	ctx.lr = 0x82431CA0;
	sub_82431CA8(ctx, base);
loc_82431CA0:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82455A78) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82455A80;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r31,r11,-25560
	ctx.r31.s64 = ctx.r11.s64 + -25560;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,56
	ctx.r4.s64 = 56;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82766248
	ctx.lr = 0x82455AA4;
	sub_82766248(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,48
	ctx.r4.s64 = 48;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82766248
	ctx.lr = 0x82455AB4;
	sub_82766248(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,60
	ctx.r4.s64 = 60;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82766248
	ctx.lr = 0x82455AC4;
	sub_82766248(ctx, base);
	// li r5,6
	ctx.r5.s64 = 6;
	// li r4,72
	ctx.r4.s64 = 72;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82766248
	ctx.lr = 0x82455AD4;
	sub_82766248(ctx, base);
	// li r5,7
	ctx.r5.s64 = 7;
	// li r4,76
	ctx.r4.s64 = 76;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82766248
	ctx.lr = 0x82455AE4;
	sub_82766248(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,96
	ctx.r4.s64 = 96;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82766248
	ctx.lr = 0x82455AF4;
	sub_82766248(ctx, base);
	// li r5,16
	ctx.r5.s64 = 16;
	// li r4,100
	ctx.r4.s64 = 100;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82766248
	ctx.lr = 0x82455B04;
	sub_82766248(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x824567a8
	ctx.lr = 0x82455B0C;
	sub_824567A8(ctx, base);
	// lwz r11,60(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 60);
	// lfs f0,32(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 32);
	ctx.f0.f64 = f64(temp.f32);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,16
	ctx.r5.s64 = 16;
	// li r4,13
	ctx.r4.s64 = 13;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stfs f0,5344(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 5344, temp.u32);
	// lfs f13,36(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 36);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,5348(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 5348, temp.u32);
	// lfs f12,40(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 40);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,5352(r11)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r11.u32 + 5352, temp.u32);
	// lfs f11,44(r30)
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 44);
	ctx.f11.f64 = f64(temp.f32);
	// stfs f11,5356(r11)
	temp.f32 = f32(ctx.f11.f64);
	REX_STORE_U32(ctx.r11.u32 + 5356, temp.u32);
	// ld r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r11.u32 + 16);
	// ori r9,r10,1024
	ctx.r9.u64 = ctx.r10.u64 | 1024;
	// std r9,16(r11)
	REX_STORE_U64(ctx.r11.u32 + 16, ctx.r9.u64);
	// bl 0x827662c0
	ctx.lr = 0x82455B50;
	sub_827662C0(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,20
	ctx.r5.s64 = 20;
	// li r4,13
	ctx.r4.s64 = 13;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x82455B64;
	sub_827662C0(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,24
	ctx.r5.s64 = 24;
	// li r4,13
	ctx.r4.s64 = 13;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x82455B78;
	sub_827662C0(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,13
	ctx.r4.s64 = 13;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x82455B8C;
	sub_827662C0(ctx, base);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,13
	ctx.r4.s64 = 13;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x827662c0
	ctx.lr = 0x82455BA0;
	sub_827662C0(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82473C90) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r10,25248(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 25248);
	// ori r10,r10,64
	ctx.r10.u64 = ctx.r10.u64 | 64;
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

DEFINE_REX_FUNC(sub_824759C8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x824759D0;
	__savegprlr_14(ctx, base);
	// ld r12,-4096(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -4096);
	// ld r12,-8192(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -8192);
	// ld r12,-12288(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -12288);
	// stwu r1,-15616(r1)
	ea = -15616 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r10,276
	ctx.r10.s64 = 276;
	// stw r3,15636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15636, ctx.r3.u32);
	// li r9,96
	ctx.r9.s64 = 96;
	// li r7,76
	ctx.r7.s64 = 76;
	// li r3,132
	ctx.r3.s64 = 132;
	// li r8,24
	ctx.r8.s64 = 24;
	// stw r10,2852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2852, ctx.r10.u32);
	// lis r10,-1
	ctx.r10.s64 = -65536;
	// stw r9,2856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2856, ctx.r9.u32);
	// lis r11,4138
	ctx.r11.s64 = 271187968;
	// ori r9,r10,768
	ctx.r9.u64 = ctx.r10.u64 | 768;
	// stw r7,2864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2864, ctx.r7.u32);
	// li r7,256
	ctx.r7.s64 = 256;
	// stw r3,2924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2924, ctx.r3.u32);
	// li r10,56
	ctx.r10.s64 = 56;
	// stw r8,2860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2860, ctx.r8.u32);
	// li r3,48
	ctx.r3.s64 = 48;
	// ori r29,r11,3584
	ctx.r29.u64 = ctx.r11.u64 | 3584;
	// stw r9,2936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2936, ctx.r9.u32);
	// lis r9,21362
	ctx.r9.s64 = 1399980032;
	// stw r7,2948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2948, ctx.r7.u32);
	// lis r7,24941
	ctx.r7.s64 = 1634533376;
	// stw r10,2968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2968, ctx.r10.u32);
	// ori r10,r9,25427
	ctx.r10.u64 = ctx.r9.u64 | 25427;
	// lis r9,4
	ctx.r9.s64 = 262144;
	// stw r3,2956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2956, ctx.r3.u32);
	// ori r3,r7,28672
	ctx.r3.u64 = ctx.r7.u64 | 28672;
	// stw r29,2848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2848, ctx.r29.u32);
	// lis r4,8944
	ctx.r4.s64 = 586153984;
	// ori r7,r9,12
	ctx.r7.u64 = ctx.r9.u64 | 12;
	// li r11,79
	ctx.r11.s64 = 79;
	// stw r10,2976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2976, ctx.r10.u32);
	// ori r8,r4,4
	ctx.r8.u64 = ctx.r4.u64 | 4;
	// li r6,212
	ctx.r6.s64 = 212;
	// stw r3,2980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2980, ctx.r3.u32);
	// li r4,72
	ctx.r4.s64 = 72;
	// lis r9,28787
	ctx.r9.s64 = 1886584832;
	// stw r7,2984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2984, ctx.r7.u32);
	// stw r11,2932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2932, ctx.r11.u32);
	// lis r7,24368
	ctx.r7.s64 = 1596981248;
	// ori r28,r9,24371
	ctx.r28.u64 = ctx.r9.u64 | 24371;
	// stw r8,2896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2896, ctx.r8.u32);
	// lis r11,3
	ctx.r11.s64 = 196608;
	// stw r6,2868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2868, ctx.r6.u32);
	// lis r3,1
	ctx.r3.s64 = 65536;
	// stw r4,2952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2952, ctx.r4.u32);
	// lis r9,26979
	ctx.r9.s64 = 1768095744;
	// li r31,0
	ctx.r31.s64 = 0;
	// li r6,28
	ctx.r6.s64 = 28;
	// stw r28,3000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3000, ctx.r28.u32);
	// li r5,1
	ctx.r5.s64 = 1;
	// lis r4,1
	ctx.r4.s64 = 65536;
	// ori r17,r7,77
	ctx.r17.u64 = ctx.r7.u64 | 77;
	// ori r11,r11,15
	ctx.r11.u64 = ctx.r11.u64 | 15;
	// stw r31,2872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2872, ctx.r31.u32);
	// ori r3,r3,1
	ctx.r3.u64 = ctx.r3.u64 | 1;
	// stw r31,2880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2880, ctx.r31.u32);
	// ori r18,r9,29295
	ctx.r18.u64 = ctx.r9.u64 | 29295;
	// stw r5,2876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2876, ctx.r5.u32);
	// lis r7,29551
	ctx.r7.s64 = 1936654336;
	// stw r31,2884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2884, ctx.r31.u32);
	// stw r6,2888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2888, ctx.r6.u32);
	// stw r31,2892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2892, ctx.r31.u32);
	// ori r19,r7,26228
	ctx.r19.u64 = ctx.r7.u64 | 26228;
	// stw r31,2900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2900, ctx.r31.u32);
	// stw r31,2904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2904, ctx.r31.u32);
	// stw r31,2908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2908, ctx.r31.u32);
	// stw r31,2912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2912, ctx.r31.u32);
	// stw r31,2916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2916, ctx.r31.u32);
	// stw r31,2920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2920, ctx.r31.u32);
	// stw r6,2928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2928, ctx.r6.u32);
	// stw r5,2940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2940, ctx.r5.u32);
	// stw r6,2944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2944, ctx.r6.u32);
	// stw r11,2960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2960, ctx.r11.u32);
	// stw r4,2964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2964, ctx.r4.u32);
	// stw r31,2972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2972, ctx.r31.u32);
	// stw r3,2988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2988, ctx.r3.u32);
	// stw r4,2992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2992, ctx.r4.u32);
	// stw r31,2996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2996, ctx.r31.u32);
	// stw r17,3004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3004, ctx.r17.u32);
	// stw r18,3008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3008, ctx.r18.u32);
	// lis r9,8232
	ctx.r9.s64 = 539492352;
	// stw r19,3012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3012, ctx.r19.u32);
	// lis r7,8280
	ctx.r7.s64 = 542638080;
	// stw r31,3068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3068, ctx.r31.u32);
	// ori r20,r9,21033
	ctx.r20.u64 = ctx.r9.u64 | 21033;
	// stw r31,3072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3072, ctx.r31.u32);
	// ori r21,r7,25199
	ctx.r21.u64 = ctx.r7.u64 | 25199;
	// stw r31,3080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3080, ctx.r31.u32);
	// lis r9,30752
	ctx.r9.s64 = 2015363072;
	// stw r5,3088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3088, ctx.r5.u32);
	// lis r7,12320
	ctx.r7.s64 = 807403520;
	// stw r31,3144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3144, ctx.r31.u32);
	// ori r22,r9,13110
	ctx.r22.u64 = ctx.r9.u64 | 13110;
	// ori r23,r7,21352
	ctx.r23.u64 = ctx.r7.u64 | 21352;
	// stw r20,3016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3016, ctx.r20.u32);
	// lis r9,24932
	ctx.r9.s64 = 1633943552;
	// stw r21,3020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3020, ctx.r21.u32);
	// lis r7,8259
	ctx.r7.s64 = 541261824;
	// ori r24,r9,25970
	ctx.r24.u64 = ctx.r9.u64 | 25970;
	// ori r25,r7,28525
	ctx.r25.u64 = ctx.r7.u64 | 28525;
	// stw r22,3024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3024, ctx.r22.u32);
	// lis r9,28777
	ctx.r9.s64 = 1885929472;
	// stw r23,3028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3028, ctx.r23.u32);
	// lis r7,29216
	ctx.r7.s64 = 1914699776;
	// ori r26,r9,27749
	ctx.r26.u64 = ctx.r9.u64 | 27749;
	// ori r27,r7,12846
	ctx.r27.u64 = ctx.r7.u64 | 12846;
	// stw r24,3032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3032, ctx.r24.u32);
	// lis r9,12334
	ctx.r9.s64 = 808321024;
	// stw r25,3036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3036, ctx.r25.u32);
	// lis r7,14649
	ctx.r7.s64 = 960036864;
	// ori r15,r9,12848
	ctx.r15.u64 = ctx.r9.u64 | 12848;
	// ori r9,r7,11825
	ctx.r9.u64 = ctx.r7.u64 | 11825;
	// stw r26,3040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3040, ctx.r26.u32);
	// lis r7,171
	ctx.r7.s64 = 11206656;
	// stw r27,3044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3044, ctx.r27.u32);
	// lis r16,-15360
	ctx.r16.s64 = -1006632960;
	// ori r7,r7,43947
	ctx.r7.u64 = ctx.r7.u64 | 43947;
	// stw r15,3048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3048, ctx.r15.u32);
	// stw r9,3052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3052, ctx.r9.u32);
	// lis r9,4098
	ctx.r9.s64 = 268566528;
	// ori r9,r9,1792
	ctx.r9.u64 = ctx.r9.u64 | 1792;
	// stw r16,3132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3132, ctx.r16.u32);
	// stw r7,3056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3056, ctx.r7.u32);
	// stw r9,3060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3060, ctx.r9.u32);
	// li r9,4
	ctx.r9.s64 = 4;
	// stw r9,3064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3064, ctx.r9.u32);
	// li r9,16648
	ctx.r9.s64 = 16648;
	// stw r9,3076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3076, ctx.r9.u32);
	// lis r9,255
	ctx.r9.s64 = 16711680;
	// ori r30,r9,255
	ctx.r30.u64 = ctx.r9.u64 | 255;
	// li r9,12368
	ctx.r9.s64 = 12368;
	// stw r30,3084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3084, ctx.r30.u32);
	// stw r9,3092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3092, ctx.r9.u32);
	// li r9,12625
	ctx.r9.s64 = 12625;
	// stw r9,3096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3096, ctx.r9.u32);
	// li r9,12882
	ctx.r9.s64 = 12882;
	// stw r9,3100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3100, ctx.r9.u32);
	// li r9,13139
	ctx.r9.s64 = 13139;
	// stw r9,3104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3104, ctx.r9.u32);
	// li r9,13396
	ctx.r9.s64 = 13396;
	// stw r9,3108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3108, ctx.r9.u32);
	// li r9,13653
	ctx.r9.s64 = 13653;
	// stw r9,3112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3112, ctx.r9.u32);
	// li r9,13910
	ctx.r9.s64 = 13910;
	// stw r9,3116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3116, ctx.r9.u32);
	// li r9,14167
	ctx.r9.s64 = 14167;
	// stw r9,3120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3120, ctx.r9.u32);
	// lis r9,85
	ctx.r9.s64 = 5570560;
	// ori r9,r9,16386
	ctx.r9.u64 = ctx.r9.u64 | 16386;
	// stw r9,3124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3124, ctx.r9.u32);
	// li r9,4608
	ctx.r9.s64 = 4608;
	// stw r9,3128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3128, ctx.r9.u32);
	// li r9,8198
	ctx.r9.s64 = 8198;
	// stw r9,3136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3136, ctx.r9.u32);
	// li r9,8704
	ctx.r9.s64 = 8704;
	// stw r9,3140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3140, ctx.r9.u32);
	// lis r9,4344
	ctx.r9.s64 = 284688384;
	// ori r9,r9,4161
	ctx.r9.u64 = ctx.r9.u64 | 4161;
	// stw r9,3148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3148, ctx.r9.u32);
	// lis r9,7967
	ctx.r9.s64 = 522125312;
	// ori r9,r9,65087
	ctx.r9.u64 = ctx.r9.u64 | 65087;
	// lis r14,4344
	ctx.r14.s64 = 284688384;
	// stw r9,3152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3152, ctx.r9.u32);
	// li r9,16384
	ctx.r9.s64 = 16384;
	// stw r29,8832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8832, ctx.r29.u32);
	// ori r14,r14,4097
	ctx.r14.u64 = ctx.r14.u64 | 4097;
	// stw r31,8856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8856, ctx.r31.u32);
	// stw r5,8860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8860, ctx.r5.u32);
	// stw r31,8864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8864, ctx.r31.u32);
	// stw r31,8868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8868, ctx.r31.u32);
	// stw r9,3156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3156, ctx.r9.u32);
	// stw r14,3160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3160, ctx.r14.u32);
	// lis r14,7967
	ctx.r14.s64 = 522125312;
	// stw r9,3168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3168, ctx.r9.u32);
	// ori r14,r14,61951
	ctx.r14.u64 = ctx.r14.u64 | 61951;
	// stw r9,3180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3180, ctx.r9.u32);
	// stw r9,3192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3192, ctx.r9.u32);
	// stw r6,8872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8872, ctx.r6.u32);
	// stw r31,8876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8876, ctx.r31.u32);
	// stw r8,8880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8880, ctx.r8.u32);
	// stw r14,3164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3164, ctx.r14.u32);
	// lis r14,4344
	ctx.r14.s64 = 284688384;
	// stw r31,8892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8892, ctx.r31.u32);
	// ori r14,r14,97
	ctx.r14.u64 = ctx.r14.u64 | 97;
	// stw r31,8896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8896, ctx.r31.u32);
	// stw r31,8900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8900, ctx.r31.u32);
	// stw r31,8904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8904, ctx.r31.u32);
	// stw r6,8912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8912, ctx.r6.u32);
	// stw r6,8928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8928, ctx.r6.u32);
	// stw r14,3172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3172, ctx.r14.u32);
	// lis r14,7967
	ctx.r14.s64 = 522125312;
	// ori r14,r14,65087
	ctx.r14.u64 = ctx.r14.u64 | 65087;
	// stw r14,3176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3176, ctx.r14.u32);
	// lis r14,4344
	ctx.r14.s64 = 284688384;
	// ori r14,r14,33
	ctx.r14.u64 = ctx.r14.u64 | 33;
	// stw r14,3184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3184, ctx.r14.u32);
	// lis r14,7967
	ctx.r14.s64 = 522125312;
	// ori r14,r14,61951
	ctx.r14.u64 = ctx.r14.u64 | 61951;
	// stw r14,3188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3188, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// stw r14,3196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3196, ctx.r14.u32);
	// lis r14,538
	ctx.r14.s64 = 35258368;
	// ori r14,r14,6656
	ctx.r14.u64 = ctx.r14.u64 | 6656;
	// stw r14,3200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3200, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// stw r14,3204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3204, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,3208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3208, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,3212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3212, ctx.r14.u32);
	// lis r14,-12032
	ctx.r14.s64 = -788529152;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,3216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3216, ctx.r14.u32);
	// li r14,332
	ctx.r14.s64 = 332;
	// stw r14,8836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8836, ctx.r14.u32);
	// li r14,528
	ctx.r14.s64 = 528;
	// stw r14,8840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8840, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,8844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8844, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,8848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8848, ctx.r14.u32);
	// li r14,268
	ctx.r14.s64 = 268;
	// stw r14,8852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8852, ctx.r14.u32);
	// lis r14,16448
	ctx.r14.s64 = 1077936128;
	// stw r14,8884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8884, ctx.r14.u32);
	// lis r14,16179
	ctx.r14.s64 = 1060306944;
	// ori r14,r14,13107
	ctx.r14.u64 = ctx.r14.u64 | 13107;
	// stw r14,8888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8888, ctx.r14.u32);
	// li r14,188
	ctx.r14.s64 = 188;
	// stw r14,8908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8908, ctx.r14.u32);
	// li r14,135
	ctx.r14.s64 = 135;
	// stw r14,8916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8916, ctx.r14.u32);
	// lis r14,-1
	ctx.r14.s64 = -65536;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,8920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8920, ctx.r14.u32);
	// li r14,2
	ctx.r14.s64 = 2;
	// stw r14,8924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8924, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,8932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8932, ctx.r14.u32);
	// li r14,128
	ctx.r14.s64 = 128;
	// stw r11,8944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8944, ctx.r11.u32);
	// li r11,76
	ctx.r11.s64 = 76;
	// stw r10,8980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8980, ctx.r10.u32);
	// lis r10,24941
	ctx.r10.s64 = 1634533376;
	// stw r14,8936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8936, ctx.r14.u32);
	// li r14,68
	ctx.r14.s64 = 68;
	// stw r4,8948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8948, ctx.r4.u32);
	// stw r31,8956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8956, ctx.r31.u32);
	// stw r11,8952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8952, ctx.r11.u32);
	// li r11,92
	ctx.r11.s64 = 92;
	// stw r4,8968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8968, ctx.r4.u32);
	// stw r14,8940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8940, ctx.r14.u32);
	// stw r31,8976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8976, ctx.r31.u32);
	// stw r3,8992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8992, ctx.r3.u32);
	// stw r11,8960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8960, ctx.r11.u32);
	// lis r11,2
	ctx.r11.s64 = 131072;
	// stw r4,8996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8996, ctx.r4.u32);
	// ori r11,r11,30
	ctx.r11.u64 = ctx.r11.u64 | 30;
	// stw r31,9000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9000, ctx.r31.u32);
	// stw r7,9020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9020, ctx.r7.u32);
	// stw r3,9028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9028, ctx.r3.u32);
	// stw r4,9032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9032, ctx.r4.u32);
	// stw r31,9036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9036, ctx.r31.u32);
	// stw r11,8964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8964, ctx.r11.u32);
	// li r11,112
	ctx.r11.s64 = 112;
	// stw r28,9040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9040, ctx.r28.u32);
	// stw r17,9044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9044, ctx.r17.u32);
	// stw r18,9048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9048, ctx.r18.u32);
	// stw r19,9052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9052, ctx.r19.u32);
	// stw r11,8972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8972, ctx.r11.u32);
	// ori r11,r10,28672
	ctx.r11.u64 = ctx.r10.u64 | 28672;
	// lis r10,4
	ctx.r10.s64 = 262144;
	// stw r20,9056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9056, ctx.r20.u32);
	// stw r21,9060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9060, ctx.r21.u32);
	// stw r22,9064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9064, ctx.r22.u32);
	// stw r23,9068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9068, ctx.r23.u32);
	// stw r11,8984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8984, ctx.r11.u32);
	// ori r11,r10,12
	ctx.r11.u64 = ctx.r10.u64 | 12;
	// lis r10,29285
	ctx.r10.s64 = 1919221760;
	// stw r24,9072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9072, ctx.r24.u32);
	// stw r25,9076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9076, ctx.r25.u32);
	// stw r26,9080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9080, ctx.r26.u32);
	// stw r27,9084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9084, ctx.r27.u32);
	// stw r11,8988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8988, ctx.r11.u32);
	// ori r11,r10,26451
	ctx.r11.u64 = ctx.r10.u64 | 26451;
	// lis r10,26721
	ctx.r10.s64 = 1751187456;
	// stw r15,9088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9088, ctx.r15.u32);
	// stw r7,9096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9096, ctx.r7.u32);
	// stw r31,9108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9108, ctx.r31.u32);
	// stw r31,9112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9112, ctx.r31.u32);
	// stw r11,9004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9004, ctx.r11.u32);
	// ori r11,r10,25711
	ctx.r11.u64 = ctx.r10.u64 | 25711;
	// lis r10,30541
	ctx.r10.s64 = 2001534976;
	// stw r31,9120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9120, ctx.r31.u32);
	// stw r30,9124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9124, ctx.r30.u32);
	// stw r5,9128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9128, ctx.r5.u32);
	// stw r11,9008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9008, ctx.r11.u32);
	// ori r11,r10,24944
	ctx.r11.u64 = ctx.r10.u64 | 24944;
	// lis r10,21353
	ctx.r10.s64 = 1399390208;
	// stw r11,9012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9012, ctx.r11.u32);
	// ori r11,r10,31333
	ctx.r11.u64 = ctx.r10.u64 | 31333;
	// li r10,3
	ctx.r10.s64 = 3;
	// stw r11,9016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9016, ctx.r11.u32);
	// lis r11,14649
	ctx.r11.s64 = 960036864;
	// stw r10,9024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9024, ctx.r10.u32);
	// ori r10,r11,11825
	ctx.r10.u64 = ctx.r11.u64 | 11825;
	// lis r11,4096
	ctx.r11.s64 = 268435456;
	// stw r10,9092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9092, ctx.r10.u32);
	// ori r10,r11,4096
	ctx.r10.u64 = ctx.r11.u64 | 4096;
	// li r11,4
	ctx.r11.s64 = 4;
	// stw r10,9100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9100, ctx.r10.u32);
	// li r10,16648
	ctx.r10.s64 = 16648;
	// stw r11,9104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9104, ctx.r11.u32);
	// li r11,12368
	ctx.r11.s64 = 12368;
	// stw r10,9116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9116, ctx.r10.u32);
	// li r10,12625
	ctx.r10.s64 = 12625;
	// stw r11,9132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9132, ctx.r11.u32);
	// li r11,12882
	ctx.r11.s64 = 12882;
	// stw r10,9136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9136, ctx.r10.u32);
	// li r10,13139
	ctx.r10.s64 = 13139;
	// stw r11,9140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9140, ctx.r11.u32);
	// li r11,13396
	ctx.r11.s64 = 13396;
	// stw r10,9144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9144, ctx.r10.u32);
	// li r10,13653
	ctx.r10.s64 = 13653;
	// stw r31,9188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9188, ctx.r31.u32);
	// lis r30,4608
	ctx.r30.s64 = 301989888;
	// stw r11,9148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9148, ctx.r11.u32);
	// li r11,13910
	ctx.r11.s64 = 13910;
	// stw r10,9152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9152, ctx.r10.u32);
	// li r10,14167
	ctx.r10.s64 = 14167;
	// stw r30,9196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9196, ctx.r30.u32);
	// stw r11,9156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9156, ctx.r11.u32);
	// li r11,24580
	ctx.r11.s64 = 24580;
	// stw r10,9160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9160, ctx.r10.u32);
	// lis r10,24586
	ctx.r10.s64 = 1611268096;
	// stw r11,9164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9164, ctx.r11.u32);
	// ori r11,r10,4608
	ctx.r11.u64 = ctx.r10.u64 | 4608;
	// lis r10,4608
	ctx.r10.s64 = 301989888;
	// stw r11,9168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9168, ctx.r11.u32);
	// ori r11,r10,1360
	ctx.r11.u64 = ctx.r10.u64 | 1360;
	// lis r10,1365
	ctx.r10.s64 = 89456640;
	// stw r11,9172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9172, ctx.r11.u32);
	// ori r11,r10,24592
	ctx.r11.u64 = ctx.r10.u64 | 24592;
	// lis r10,24598
	ctx.r10.s64 = 1612054528;
	// stw r11,9176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9176, ctx.r11.u32);
	// ori r11,r10,4608
	ctx.r11.u64 = ctx.r10.u64 | 4608;
	// lis r10,4608
	ctx.r10.s64 = 301989888;
	// stw r11,9180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9180, ctx.r11.u32);
	// ori r11,r10,1365
	ctx.r11.u64 = ctx.r10.u64 | 1365;
	// lis r10,24604
	ctx.r10.s64 = 1612447744;
	// stw r11,9184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9184, ctx.r11.u32);
	// ori r11,r10,50176
	ctx.r11.u64 = ctx.r10.u64 | 50176;
	// li r10,24610
	ctx.r10.s64 = 24610;
	// stw r11,9192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9192, ctx.r11.u32);
	// lis r11,16424
	ctx.r11.s64 = 1076363264;
	// stw r10,9200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9200, ctx.r10.u32);
	// ori r10,r11,4608
	ctx.r10.u64 = ctx.r11.u64 | 4608;
	// lis r11,8704
	ctx.r11.s64 = 570425344;
	// stw r10,9204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9204, ctx.r10.u32);
	// lis r10,19520
	ctx.r10.s64 = 1279262720;
	// stw r11,9208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9208, ctx.r11.u32);
	// li r11,108
	ctx.r11.s64 = 108;
	// stw r10,9212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9212, ctx.r10.u32);
	// lis r10,-15872
	ctx.r10.s64 = -1040187392;
	// stw r11,9216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9216, ctx.r11.u32);
	// ori r11,r10,30
	ctx.r11.u64 = ctx.r10.u64 | 30;
	// lis r10,-22464
	ctx.r10.s64 = -1472200704;
	// stw r11,9220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9220, ctx.r11.u32);
	// li r11,66
	ctx.r11.s64 = 66;
	// stw r10,9224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9224, ctx.r10.u32);
	// lis r10,-15872
	ctx.r10.s64 = -1040187392;
	// stw r11,9228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9228, ctx.r11.u32);
	// ori r11,r10,255
	ctx.r11.u64 = ctx.r10.u64 | 255;
	// lis r10,-14332
	ctx.r10.s64 = -939261952;
	// stw r11,9232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9232, ctx.r11.u32);
	// ori r11,r10,7
	ctx.r11.u64 = ctx.r10.u64 | 7;
	// lis r10,198
	ctx.r10.s64 = 12976128;
	// stw r11,9236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9236, ctx.r11.u32);
	// ori r11,r10,27648
	ctx.r11.u64 = ctx.r10.u64 | 27648;
	// lis r10,-16384
	ctx.r10.s64 = -1073741824;
	// ori r10,r10,1792
	ctx.r10.u64 = ctx.r10.u64 | 1792;
	// stw r11,9240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9240, ctx.r11.u32);
	// stw r11,9252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9252, ctx.r11.u32);
	// lis r11,-16384
	ctx.r11.s64 = -1073741824;
	// stw r10,9244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9244, ctx.r10.u32);
	// lis r10,-14332
	ctx.r10.s64 = -939261952;
	// ori r10,r10,6
	ctx.r10.u64 = ctx.r10.u64 | 6;
	// stw r10,9248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9248, ctx.r10.u32);
	// ori r10,r11,1536
	ctx.r10.u64 = ctx.r11.u64 | 1536;
	// lis r11,5124
	ctx.r11.s64 = 335806464;
	// stw r10,9256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9256, ctx.r10.u32);
	// ori r10,r11,4
	ctx.r10.u64 = ctx.r11.u64 | 4;
	// lis r11,198
	ctx.r11.s64 = 12976128;
	// stw r10,9260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9260, ctx.r10.u32);
	// ori r10,r11,27846
	ctx.r10.u64 = ctx.r11.u64 | 27846;
	// lis r11,-8192
	ctx.r11.s64 = -536870912;
	// ori r11,r11,1024
	ctx.r11.u64 = ctx.r11.u64 | 1024;
	// stw r10,9264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9264, ctx.r10.u32);
	// stw r11,9268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9268, ctx.r11.u32);
	// lis r11,1092
	ctx.r11.s64 = 71565312;
	// ori r11,r11,1283
	ctx.r11.u64 = ctx.r11.u64 | 1283;
	// stw r11,9272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9272, ctx.r11.u32);
	// stw r10,9288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9288, ctx.r10.u32);
	// lis r10,-8192
	ctx.r10.s64 = -536870912;
	// lis r11,198
	ctx.r11.s64 = 12976128;
	// stw r9,9316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9316, ctx.r9.u32);
	// ori r10,r10,256
	ctx.r10.u64 = ctx.r10.u64 | 256;
	// stw r9,9328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9328, ctx.r9.u32);
	// ori r11,r11,27756
	ctx.r11.u64 = ctx.r11.u64 | 27756;
	// stw r9,9340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9340, ctx.r9.u32);
	// lis r14,-8192
	ctx.r14.s64 = -536870912;
	// stw r9,9352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9352, ctx.r9.u32);
	// stw r9,9364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9364, ctx.r9.u32);
	// ori r14,r14,773
	ctx.r14.u64 = ctx.r14.u64 | 773;
	// stw r9,9376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9376, ctx.r9.u32);
	// stw r10,9292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9292, ctx.r10.u32);
	// lis r10,1092
	ctx.r10.s64 = 71565312;
	// stw r11,9276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9276, ctx.r11.u32);
	// ori r10,r10,512
	ctx.r10.u64 = ctx.r10.u64 | 512;
	// stw r11,9300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9300, ctx.r11.u32);
	// lis r11,-8192
	ctx.r11.s64 = -536870912;
	// stw r9,9388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9388, ctx.r9.u32);
	// stw r14,9280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9280, ctx.r14.u32);
	// lis r14,5124
	ctx.r14.s64 = 335806464;
	// stw r9,9400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9400, ctx.r9.u32);
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r9,9412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9412, ctx.r9.u32);
	// stw r10,9296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9296, ctx.r10.u32);
	// ori r10,r11,2
	ctx.r10.u64 = ctx.r11.u64 | 2;
	// lis r11,-26376
	ctx.r11.s64 = -1728577536;
	// stw r9,9424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9424, ctx.r9.u32);
	// stw r9,9436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9436, ctx.r9.u32);
	// stw r14,9284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9284, ctx.r14.u32);
	// stw r10,9304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9304, ctx.r10.u32);
	// ori r10,r11,32993
	ctx.r10.u64 = ctx.r11.u64 | 32993;
	// lis r11,7967
	ctx.r11.s64 = 522125312;
	// ori r11,r11,63112
	ctx.r11.u64 = ctx.r11.u64 | 63112;
	// stw r10,9308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9308, ctx.r10.u32);
	// lis r10,-26376
	ctx.r10.s64 = -1728577536;
	// ori r10,r10,37057
	ctx.r10.u64 = ctx.r10.u64 | 37057;
	// stw r11,9312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9312, ctx.r11.u32);
	// stw r11,9324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9324, ctx.r11.u32);
	// stw r11,9336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9336, ctx.r11.u32);
	// stw r11,9348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9348, ctx.r11.u32);
	// stw r10,9320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9320, ctx.r10.u32);
	// lis r10,-26376
	ctx.r10.s64 = -1728577536;
	// stw r11,9360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9360, ctx.r11.u32);
	// ori r10,r10,41121
	ctx.r10.u64 = ctx.r10.u64 | 41121;
	// stw r11,9372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9372, ctx.r11.u32);
	// stw r11,9384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9384, ctx.r11.u32);
	// stw r11,9396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9396, ctx.r11.u32);
	// stw r11,9408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9408, ctx.r11.u32);
	// stw r11,9420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9420, ctx.r11.u32);
	// stw r10,9332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9332, ctx.r10.u32);
	// lis r10,-26376
	ctx.r10.s64 = -1728577536;
	// stw r11,9432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9432, ctx.r11.u32);
	// ori r10,r10,45185
	ctx.r10.u64 = ctx.r10.u64 | 45185;
	// stw r11,9444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9444, ctx.r11.u32);
	// stw r10,9344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9344, ctx.r10.u32);
	// lis r10,-26376
	ctx.r10.s64 = -1728577536;
	// ori r10,r10,49249
	ctx.r10.u64 = ctx.r10.u64 | 49249;
	// stw r10,9356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9356, ctx.r10.u32);
	// lis r10,-26376
	ctx.r10.s64 = -1728577536;
	// ori r10,r10,53313
	ctx.r10.u64 = ctx.r10.u64 | 53313;
	// stw r10,9368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9368, ctx.r10.u32);
	// lis r10,-26376
	ctx.r10.s64 = -1728577536;
	// ori r10,r10,57377
	ctx.r10.u64 = ctx.r10.u64 | 57377;
	// stw r10,9380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9380, ctx.r10.u32);
	// lis r10,-26376
	ctx.r10.s64 = -1728577536;
	// ori r10,r10,61441
	ctx.r10.u64 = ctx.r10.u64 | 61441;
	// stw r10,9392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9392, ctx.r10.u32);
	// lis r10,4344
	ctx.r10.s64 = 284688384;
	// ori r10,r10,28897
	ctx.r10.u64 = ctx.r10.u64 | 28897;
	// stw r10,9404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9404, ctx.r10.u32);
	// lis r10,4344
	ctx.r10.s64 = 284688384;
	// ori r10,r10,24769
	ctx.r10.u64 = ctx.r10.u64 | 24769;
	// stw r10,9416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9416, ctx.r10.u32);
	// lis r10,4344
	ctx.r10.s64 = 284688384;
	// ori r10,r10,20641
	ctx.r10.u64 = ctx.r10.u64 | 20641;
	// stw r10,9428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9428, ctx.r10.u32);
	// lis r10,4344
	ctx.r10.s64 = 284688384;
	// ori r10,r10,16513
	ctx.r10.u64 = ctx.r10.u64 | 16513;
	// stw r10,9440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9440, ctx.r10.u32);
	// lis r14,-16368
	ctx.r14.s64 = -1072693248;
	// stw r9,9448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9448, ctx.r9.u32);
	// lis r10,4344
	ctx.r10.s64 = 284688384;
	// stw r11,9456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9456, ctx.r11.u32);
	// stw r9,9460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9460, ctx.r9.u32);
	// ori r10,r10,12385
	ctx.r10.u64 = ctx.r10.u64 | 12385;
	// stw r11,9468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9468, ctx.r11.u32);
	// stw r9,9472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9472, ctx.r9.u32);
	// stw r14,9508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9508, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// stw r11,9480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9480, ctx.r11.u32);
	// ori r14,r14,512
	ctx.r14.u64 = ctx.r14.u64 | 512;
	// stw r9,9484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9484, ctx.r9.u32);
	// stw r10,9452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9452, ctx.r10.u32);
	// lis r10,4344
	ctx.r10.s64 = 284688384;
	// stw r11,9492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9492, ctx.r11.u32);
	// ori r10,r10,8257
	ctx.r10.u64 = ctx.r10.u64 | 8257;
	// stw r9,9496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9496, ctx.r9.u32);
	// stw r31,9504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9504, ctx.r31.u32);
	// stw r14,9520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9520, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// stw r31,9516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9516, ctx.r31.u32);
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r31,9528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9528, ctx.r31.u32);
	// stw r10,9464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9464, ctx.r10.u32);
	// lis r10,4345
	ctx.r10.s64 = 284753920;
	// stw r31,9540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9540, ctx.r31.u32);
	// ori r10,r10,1
	ctx.r10.u64 = ctx.r10.u64 | 1;
	// stw r31,9552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9552, ctx.r31.u32);
	// stw r31,9564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9564, ctx.r31.u32);
	// stw r14,9532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9532, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// stw r31,9576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9576, ctx.r31.u32);
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r31,9588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9588, ctx.r31.u32);
	// stw r10,9476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9476, ctx.r10.u32);
	// lis r10,4344
	ctx.r10.s64 = 284688384;
	// stw r31,9600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9600, ctx.r31.u32);
	// ori r10,r10,33
	ctx.r10.u64 = ctx.r10.u64 | 33;
	// stw r31,9612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9612, ctx.r31.u32);
	// stw r31,9624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9624, ctx.r31.u32);
	// stw r14,9544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9544, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// stw r31,9636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9636, ctx.r31.u32);
	// ori r14,r14,1280
	ctx.r14.u64 = ctx.r14.u64 | 1280;
	// stw r10,9488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9488, ctx.r10.u32);
	// lis r10,-14321
	ctx.r10.s64 = -938541056;
	// stw r14,9556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9556, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// stw r10,9500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9500, ctx.r10.u32);
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r10,9512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9512, ctx.r10.u32);
	// stw r10,9524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9524, ctx.r10.u32);
	// stw r10,9536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9536, ctx.r10.u32);
	// stw r10,9548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9548, ctx.r10.u32);
	// stw r10,9560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9560, ctx.r10.u32);
	// stw r14,9568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9568, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// stw r10,9572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9572, ctx.r10.u32);
	// ori r14,r14,1792
	ctx.r14.u64 = ctx.r14.u64 | 1792;
	// stw r10,9584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9584, ctx.r10.u32);
	// stw r10,9596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9596, ctx.r10.u32);
	// stw r10,9608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9608, ctx.r10.u32);
	// stw r10,9620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9620, ctx.r10.u32);
	// stw r10,9632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9632, ctx.r10.u32);
	// stw r14,9580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9580, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// ori r14,r14,3840
	ctx.r14.u64 = ctx.r14.u64 | 3840;
	// stw r14,9592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9592, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// ori r14,r14,3584
	ctx.r14.u64 = ctx.r14.u64 | 3584;
	// stw r14,9604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9604, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// ori r14,r14,3328
	ctx.r14.u64 = ctx.r14.u64 | 3328;
	// stw r14,9616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9616, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// ori r14,r14,3072
	ctx.r14.u64 = ctx.r14.u64 | 3072;
	// stw r14,9628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9628, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// ori r14,r14,2816
	ctx.r14.u64 = ctx.r14.u64 | 2816;
	// stw r14,9640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9640, ctx.r14.u32);
	// stw r8,288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 288, ctx.r8.u32);
	// lis r8,16256
	ctx.r8.s64 = 1065353216;
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// stw r10,9644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9644, ctx.r10.u32);
	// stw r31,9648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9648, ctx.r31.u32);
	// ori r14,r14,2560
	ctx.r14.u64 = ctx.r14.u64 | 2560;
	// stw r10,9656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9656, ctx.r10.u32);
	// stw r31,9660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9660, ctx.r31.u32);
	// stw r8,292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 292, ctx.r8.u32);
	// li r8,144
	ctx.r8.s64 = 144;
	// stw r10,9668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9668, ctx.r10.u32);
	// stw r31,9672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9672, ctx.r31.u32);
	// stw r14,9652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9652, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// stw r29,240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 240, ctx.r29.u32);
	// stw r8,316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 316, ctx.r8.u32);
	// li r8,91
	ctx.r8.s64 = 91;
	// ori r14,r14,2304
	ctx.r14.u64 = ctx.r14.u64 | 2304;
	// stw r31,264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 264, ctx.r31.u32);
	// stw r5,268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 268, ctx.r5.u32);
	// stw r31,272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 272, ctx.r31.u32);
	// stw r31,276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 276, ctx.r31.u32);
	// stw r8,324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 324, ctx.r8.u32);
	// lis r8,-1
	ctx.r8.s64 = -65536;
	// stw r14,9664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9664, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// ori r8,r8,768
	ctx.r8.u64 = ctx.r8.u64 | 768;
	// stw r6,280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 280, ctx.r6.u32);
	// ori r14,r14,2048
	ctx.r14.u64 = ctx.r14.u64 | 2048;
	// stw r31,284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 284, ctx.r31.u32);
	// stw r31,296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 296, ctx.r31.u32);
	// stw r31,300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 300, ctx.r31.u32);
	// stw r31,304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 304, ctx.r31.u32);
	// stw r8,328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 328, ctx.r8.u32);
	// li r8,256
	ctx.r8.s64 = 256;
	// stw r14,9676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9676, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// stw r31,308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 308, ctx.r31.u32);
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r31,312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 312, ctx.r31.u32);
	// stw r6,320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 320, ctx.r6.u32);
	// stw r8,340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 340, ctx.r8.u32);
	// li r8,84
	ctx.r8.s64 = 84;
	// stw r5,332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 332, ctx.r5.u32);
	// stw r6,336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 336, ctx.r6.u32);
	// stw r14,9680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9680, ctx.r14.u32);
	// lis r14,0
	ctx.r14.s64 = 0;
	// stw r4,356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 356, ctx.r4.u32);
	// stw r8,344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 344, ctx.r8.u32);
	// li r8,48
	ctx.r8.s64 = 48;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r31,364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 364, ctx.r31.u32);
	// stw r8,348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 348, ctx.r8.u32);
	// lis r8,2
	ctx.r8.s64 = 131072;
	// stw r14,9684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9684, ctx.r14.u32);
	// lis r14,-32512
	ctx.r14.s64 = -2130706432;
	// ori r8,r8,31
	ctx.r8.u64 = ctx.r8.u64 | 31;
	// ori r14,r14,65280
	ctx.r14.u64 = ctx.r14.u64 | 65280;
	// stw r8,352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 352, ctx.r8.u32);
	// li r8,68
	ctx.r8.s64 = 68;
	// stw r14,9688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9688, ctx.r14.u32);
	// li r14,260
	ctx.r14.s64 = 260;
	// stw r8,360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 360, ctx.r8.u32);
	// lis r8,29285
	ctx.r8.s64 = 1919221760;
	// stw r14,244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 244, ctx.r14.u32);
	// li r14,72
	ctx.r14.s64 = 72;
	// ori r8,r8,26451
	ctx.r8.u64 = ctx.r8.u64 | 26451;
	// stw r14,248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 248, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r8,368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 368, ctx.r8.u32);
	// lis r8,26721
	ctx.r8.s64 = 1751187456;
	// ori r8,r8,25711
	ctx.r8.u64 = ctx.r8.u64 | 25711;
	// stw r14,252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 252, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r8,372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 372, ctx.r8.u32);
	// lis r8,30541
	ctx.r8.s64 = 2001534976;
	// stw r14,256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 256, ctx.r14.u32);
	// ori r8,r8,24944
	ctx.r8.u64 = ctx.r8.u64 | 24944;
	// li r14,224
	ctx.r14.s64 = 224;
	// stw r8,376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 376, ctx.r8.u32);
	// stw r14,260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 260, ctx.r14.u32);
	// lis r8,21089
	ctx.r8.s64 = 1382088704;
	// stw r7,384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 384, ctx.r7.u32);
	// stw r3,392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 392, ctx.r3.u32);
	// ori r8,r8,29797
	ctx.r8.u64 = ctx.r8.u64 | 29797;
	// stw r4,396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 396, ctx.r4.u32);
	// stw r31,400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 400, ctx.r31.u32);
	// stw r28,404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 404, ctx.r28.u32);
	// stw r17,408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 408, ctx.r17.u32);
	// stw r18,412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 412, ctx.r18.u32);
	// stw r8,380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 380, ctx.r8.u32);
	// li r8,3
	ctx.r8.s64 = 3;
	// stw r19,416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 416, ctx.r19.u32);
	// stw r20,420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 420, ctx.r20.u32);
	// stw r21,424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 424, ctx.r21.u32);
	// stw r22,428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 428, ctx.r22.u32);
	// stw r8,388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 388, ctx.r8.u32);
	// lis r8,12334
	ctx.r8.s64 = 808321024;
	// stw r23,432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 432, ctx.r23.u32);
	// ori r8,r8,12849
	ctx.r8.u64 = ctx.r8.u64 | 12849;
	// stw r24,436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 436, ctx.r24.u32);
	// stw r25,440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 440, ctx.r25.u32);
	// stw r26,444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 444, ctx.r26.u32);
	// stw r27,448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 448, ctx.r27.u32);
	// stw r7,460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 460, ctx.r7.u32);
	// stw r8,452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 452, ctx.r8.u32);
	// lis r8,13109
	ctx.r8.s64 = 859111424;
	// stw r31,472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 472, ctx.r31.u32);
	// ori r8,r8,11824
	ctx.r8.u64 = ctx.r8.u64 | 11824;
	// stw r31,476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 476, ctx.r31.u32);
	// stw r31,484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 484, ctx.r31.u32);
	// stw r3,488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 488, ctx.r3.u32);
	// stw r5,492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 492, ctx.r5.u32);
	// stw r31,500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 500, ctx.r31.u32);
	// stw r8,456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 456, ctx.r8.u32);
	// lis r8,4096
	ctx.r8.s64 = 268435456;
	// ori r8,r8,256
	ctx.r8.u64 = ctx.r8.u64 | 256;
	// stw r8,464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 464, ctx.r8.u32);
	// li r8,4
	ctx.r8.s64 = 4;
	// stw r8,468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 468, ctx.r8.u32);
	// li r8,3105
	ctx.r8.s64 = 3105;
	// stw r8,480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 480, ctx.r8.u32);
	// li r8,28752
	ctx.r8.s64 = 28752;
	// stw r8,496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 496, ctx.r8.u32);
	// lis r8,20481
	ctx.r8.s64 = 1342242816;
	// ori r8,r8,50176
	ctx.r8.u64 = ctx.r8.u64 | 50176;
	// stw r8,504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 504, ctx.r8.u32);
	// lis r8,8704
	ctx.r8.s64 = 570425344;
	// stw r8,508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 508, ctx.r8.u32);
	// lis r8,19480
	ctx.r8.s64 = 1276641280;
	// ori r8,r8,256
	ctx.r8.u64 = ctx.r8.u64 | 256;
	// stw r8,512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 512, ctx.r8.u32);
	// lis r8,1132
	ctx.r8.s64 = 74186752;
	// ori r8,r8,27825
	ctx.r8.u64 = ctx.r8.u64 | 27825;
	// stw r8,516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 516, ctx.r8.u32);
	// lis r8,8223
	ctx.r8.s64 = 538902528;
	// ori r8,r8,65280
	ctx.r8.u64 = ctx.r8.u64 | 65280;
	// stw r8,520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 520, ctx.r8.u32);
	// lis r8,-14334
	ctx.r8.s64 = -939393024;
	// stw r8,524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 524, ctx.r8.u32);
	// lis r8,108
	ctx.r8.s64 = 7077888;
	// ori r8,r8,27648
	ctx.r8.u64 = ctx.r8.u64 | 27648;
	// stw r8,528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 528, ctx.r8.u32);
	// lis r8,-16127
	ctx.r8.s64 = -1056899072;
	// stw r8,532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 532, ctx.r8.u32);
	// lis r8,9232
	ctx.r8.s64 = 605028352;
	// stw r8,536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 536, ctx.r8.u32);
	// lis r8,256
	ctx.r8.s64 = 16777216;
	// ori r8,r8,177
	ctx.r8.u64 = ctx.r8.u64 | 177;
	// stw r8,540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 540, ctx.r8.u32);
	// lis r8,-7680
	ctx.r8.s64 = -503316480;
	// stw r8,544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 544, ctx.r8.u32);
	// lis r8,-14079
	ctx.r8.s64 = -922681344;
	// stw r8,548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 548, ctx.r8.u32);
	// lis r8,27
	ctx.r8.s64 = 1769472;
	// ori r8,r8,27648
	ctx.r8.u64 = ctx.r8.u64 | 27648;
	// stw r8,552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 552, ctx.r8.u32);
	// lis r8,-16384
	ctx.r8.s64 = -1073741824;
	// stw r8,556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 556, ctx.r8.u32);
	// lis r8,-14321
	ctx.r8.s64 = -938541056;
	// ori r8,r8,32768
	ctx.r8.u64 = ctx.r8.u64 | 32768;
	// stw r8,560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 560, ctx.r8.u32);
	// stw r29,848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 848, ctx.r29.u32);
	// li r29,204
	ctx.r29.s64 = 204;
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r28,956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 956, ctx.r28.u32);
	// lis r28,4098
	ctx.r28.s64 = 268566528;
	// stw r31,860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 860, ctx.r31.u32);
	// lis r8,172
	ctx.r8.s64 = 11272192;
	// stw r6,876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 876, ctx.r6.u32);
	// stw r5,888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 888, ctx.r5.u32);
	// stw r29,852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 852, ctx.r29.u32);
	// li r29,48
	ctx.r29.s64 = 48;
	// stw r14,864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 864, ctx.r14.u32);
	// li r14,168
	ctx.r14.s64 = 168;
	// stw r28,1016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1016, ctx.r28.u32);
	// ori r8,r8,44032
	ctx.r8.u64 = ctx.r8.u64 | 44032;
	// li r28,4
	ctx.r28.s64 = 4;
	// stw r6,892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 892, ctx.r6.u32);
	// stw r4,912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 912, ctx.r4.u32);
	// stw r29,856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 856, ctx.r29.u32);
	// stw r29,904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 904, ctx.r29.u32);
	// lis r29,3
	ctx.r29.s64 = 196608;
	// stw r14,868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 868, ctx.r14.u32);
	// li r14,140
	ctx.r14.s64 = 140;
	// ori r29,r29,14
	ctx.r29.u64 = ctx.r29.u64 | 14;
	// stw r8,564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 564, ctx.r8.u32);
	// stw r28,1020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1020, ctx.r28.u32);
	// lis r8,-15872
	ctx.r8.s64 = -1040187392;
	// li r28,2081
	ctx.r28.s64 = 2081;
	// stw r31,920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 920, ctx.r31.u32);
	// stw r3,944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 944, ctx.r3.u32);
	// stw r14,872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 872, ctx.r14.u32);
	// li r14,87
	ctx.r14.s64 = 87;
	// stw r29,908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 908, ctx.r29.u32);
	// li r29,64
	ctx.r29.s64 = 64;
	// stw r8,568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 568, ctx.r8.u32);
	// stw r4,948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 948, ctx.r4.u32);
	// stw r31,952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 952, ctx.r31.u32);
	// stw r14,880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 880, ctx.r14.u32);
	// lis r14,-1
	ctx.r14.s64 = -65536;
	// stw r29,916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 916, ctx.r29.u32);
	// lis r29,21352
	ctx.r29.s64 = 1399324672;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r17,960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 960, ctx.r17.u32);
	// ori r29,r29,24932
	ctx.r29.u64 = ctx.r29.u64 | 24932;
	// stw r18,964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 964, ctx.r18.u32);
	// stw r19,968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 968, ctx.r19.u32);
	// stw r20,972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 972, ctx.r20.u32);
	// stw r21,976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 976, ctx.r21.u32);
	// stw r14,884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 884, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r29,924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 924, ctx.r29.u32);
	// lis r29,28535
	ctx.r29.s64 = 1870069760;
	// stw r22,980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 980, ctx.r22.u32);
	// ori r29,r29,19809
	ctx.r29.u64 = ctx.r29.u64 | 19809;
	// stw r23,984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 984, ctx.r23.u32);
	// stw r24,988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 988, ctx.r24.u32);
	// stw r14,896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 896, ctx.r14.u32);
	// li r14,80
	ctx.r14.s64 = 80;
	// stw r25,992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 992, ctx.r25.u32);
	// stw r26,996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 996, ctx.r26.u32);
	// stw r29,928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 928, ctx.r29.u32);
	// lis r29,28755
	ctx.r29.s64 = 1884487680;
	// stw r27,1000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1000, ctx.r27.u32);
	// ori r29,r29,24941
	ctx.r29.u64 = ctx.r29.u64 | 24941;
	// stw r14,900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 900, ctx.r14.u32);
	// stw r15,1004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1004, ctx.r15.u32);
	// stw r7,1012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1012, ctx.r7.u32);
	// stw r31,1024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1024, ctx.r31.u32);
	// stw r31,1028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1028, ctx.r31.u32);
	// stw r29,932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 932, ctx.r29.u32);
	// lis r29,28672
	ctx.r29.s64 = 1879048192;
	// stw r28,1032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1032, ctx.r28.u32);
	// ori r29,r29,43947
	ctx.r29.u64 = ctx.r29.u64 | 43947;
	// stw r31,1036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1036, ctx.r31.u32);
	// stw r29,936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 936, ctx.r29.u32);
	// lis r29,4
	ctx.r29.s64 = 262144;
	// ori r29,r29,12
	ctx.r29.u64 = ctx.r29.u64 | 12;
	// stw r29,940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 940, ctx.r29.u32);
	// lis r29,14649
	ctx.r29.s64 = 960036864;
	// ori r29,r29,11825
	ctx.r29.u64 = ctx.r29.u64 | 11825;
	// stw r29,1008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1008, ctx.r29.u32);
	// li r14,4099
	ctx.r14.s64 = 4099;
	// stw r3,1040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1040, ctx.r3.u32);
	// li r28,12368
	ctx.r28.s64 = 12368;
	// stw r5,1044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1044, ctx.r5.u32);
	// stw r16,1060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1060, ctx.r16.u32);
	// stw r31,1072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1072, ctx.r31.u32);
	// stw r9,1084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1084, ctx.r9.u32);
	// stw r14,1064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1064, ctx.r14.u32);
	// li r14,8704
	ctx.r14.s64 = 8704;
	// stw r28,1048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1048, ctx.r28.u32);
	// lis r28,1
	ctx.r28.s64 = 65536;
	// stw r8,1096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1096, ctx.r8.u32);
	// ori r28,r28,4098
	ctx.r28.u64 = ctx.r28.u64 | 4098;
	// stw r31,1464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1464, ctx.r31.u32);
	// stw r5,1468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1468, ctx.r5.u32);
	// stw r14,1068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1068, ctx.r14.u32);
	// lis r14,4328
	ctx.r14.s64 = 283639808;
	// stw r31,1472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1472, ctx.r31.u32);
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r31,1476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1476, ctx.r31.u32);
	// stw r28,1052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1052, ctx.r28.u32);
	// li r28,4608
	ctx.r28.s64 = 4608;
	// stw r6,1480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1480, ctx.r6.u32);
	// stw r31,1484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1484, ctx.r31.u32);
	// stw r31,1496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1496, ctx.r31.u32);
	// stw r14,1076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1076, ctx.r14.u32);
	// lis r14,7967
	ctx.r14.s64 = 522125312;
	// stw r28,1056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1056, ctx.r28.u32);
	// ori r14,r14,65531
	ctx.r14.u64 = ctx.r14.u64 | 65531;
	// stw r31,1500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1500, ctx.r31.u32);
	// stw r31,1504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1504, ctx.r31.u32);
	// stw r31,1508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1508, ctx.r31.u32);
	// stw r31,1512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1512, ctx.r31.u32);
	// stw r6,1520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1520, ctx.r6.u32);
	// stw r14,1080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1080, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// stw r5,1532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1532, ctx.r5.u32);
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r6,1536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1536, ctx.r6.u32);
	// stw r4,1556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1556, ctx.r4.u32);
	// stw r31,1564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1564, ctx.r31.u32);
	// stw r14,1088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1088, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,27648
	ctx.r14.u64 = ctx.r14.u64 | 27648;
	// stw r14,1092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1092, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r14,1440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1440, ctx.r14.u32);
	// li r14,340
	ctx.r14.s64 = 340;
	// stw r14,1444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1444, ctx.r14.u32);
	// li r14,216
	ctx.r14.s64 = 216;
	// stw r14,1448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1448, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,1452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1452, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,1456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1456, ctx.r14.u32);
	// li r14,224
	ctx.r14.s64 = 224;
	// stw r14,1460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1460, ctx.r14.u32);
	// lis r14,4848
	ctx.r14.s64 = 317718528;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,1488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1488, ctx.r14.u32);
	// lis r14,16128
	ctx.r14.s64 = 1056964608;
	// stw r14,1492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1492, ctx.r14.u32);
	// li r14,144
	ctx.r14.s64 = 144;
	// stw r14,1516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1516, ctx.r14.u32);
	// li r14,91
	ctx.r14.s64 = 91;
	// stw r14,1524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1524, ctx.r14.u32);
	// lis r14,-2
	ctx.r14.s64 = -131072;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,1528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1528, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,1540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1540, ctx.r14.u32);
	// li r14,84
	ctx.r14.s64 = 84;
	// stw r14,1544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1544, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,1548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1548, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,1552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1552, ctx.r14.u32);
	// li r14,68
	ctx.r14.s64 = 68;
	// stw r14,1560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1560, ctx.r14.u32);
	// stw r29,1656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1656, ctx.r29.u32);
	// lis r29,113
	ctx.r29.s64 = 7405568;
	// lis r14,29285
	ctx.r14.s64 = 1919221760;
	// stw r7,1584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1584, ctx.r7.u32);
	// ori r29,r29,1
	ctx.r29.u64 = ctx.r29.u64 | 1;
	// stw r3,1592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1592, ctx.r3.u32);
	// ori r14,r14,26451
	ctx.r14.u64 = ctx.r14.u64 | 26451;
	// stw r4,1596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1596, ctx.r4.u32);
	// stw r31,1600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1600, ctx.r31.u32);
	// stw r17,1608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1608, ctx.r17.u32);
	// stw r18,1612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1612, ctx.r18.u32);
	// stw r29,1664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1664, ctx.r29.u32);
	// li r29,16648
	ctx.r29.s64 = 16648;
	// stw r14,1568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1568, ctx.r14.u32);
	// lis r14,26721
	ctx.r14.s64 = 1751187456;
	// stw r19,1616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1616, ctx.r19.u32);
	// ori r14,r14,25711
	ctx.r14.u64 = ctx.r14.u64 | 25711;
	// stw r20,1620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1620, ctx.r20.u32);
	// stw r21,1624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1624, ctx.r21.u32);
	// stw r29,1680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1680, ctx.r29.u32);
	// li r29,2
	ctx.r29.s64 = 2;
	// stw r22,1628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1628, ctx.r22.u32);
	// stw r23,1632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1632, ctx.r23.u32);
	// stw r14,1572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1572, ctx.r14.u32);
	// lis r14,30541
	ctx.r14.s64 = 2001534976;
	// stw r24,1636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1636, ctx.r24.u32);
	// stw r29,1692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1692, ctx.r29.u32);
	// li r29,8
	ctx.r29.s64 = 8;
	// ori r14,r14,24944
	ctx.r14.u64 = ctx.r14.u64 | 24944;
	// stw r25,1640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1640, ctx.r25.u32);
	// stw r26,1644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1644, ctx.r26.u32);
	// stw r27,1648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1648, ctx.r27.u32);
	// stw r15,1652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1652, ctx.r15.u32);
	// stw r29,1696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1696, ctx.r29.u32);
	// li r29,656
	ctx.r29.s64 = 656;
	// stw r14,1576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1576, ctx.r14.u32);
	// lis r14,21353
	ctx.r14.s64 = 1399390208;
	// stw r7,1660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1660, ctx.r7.u32);
	// ori r14,r14,31333
	ctx.r14.u64 = ctx.r14.u64 | 31333;
	// stw r31,1668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1668, ctx.r31.u32);
	// stw r31,1672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1672, ctx.r31.u32);
	// stw r29,1704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1704, ctx.r29.u32);
	// lis r29,16
	ctx.r29.s64 = 1048576;
	// stw r31,1676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1676, ctx.r31.u32);
	// ori r29,r29,20483
	ctx.r29.u64 = ctx.r29.u64 | 20483;
	// stw r31,1684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1684, ctx.r31.u32);
	// stw r14,1580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1580, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r5,1688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1688, ctx.r5.u32);
	// stw r31,1700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1700, ctx.r31.u32);
	// stw r29,1708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1708, ctx.r29.u32);
	// lis r29,32
	ctx.r29.s64 = 2097152;
	// stw r14,1588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1588, ctx.r14.u32);
	// lis r14,30323
	ctx.r14.s64 = 1987248128;
	// ori r29,r29,4
	ctx.r29.u64 = ctx.r29.u64 | 4;
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r29,1712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1712, ctx.r29.u32);
	// li r29,12368
	ctx.r29.s64 = 12368;
	// stw r14,1604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1604, ctx.r14.u32);
	// stw r29,1716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1716, ctx.r29.u32);
	// lis r29,1
	ctx.r29.s64 = 65536;
	// ori r29,r29,12625
	ctx.r29.u64 = ctx.r29.u64 | 12625;
	// stw r29,1720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1720, ctx.r29.u32);
	// lis r29,2
	ctx.r29.s64 = 131072;
	// ori r29,r29,12882
	ctx.r29.u64 = ctx.r29.u64 | 12882;
	// stw r29,1724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1724, ctx.r29.u32);
	// lis r29,3
	ctx.r29.s64 = 196608;
	// ori r29,r29,13139
	ctx.r29.u64 = ctx.r29.u64 | 13139;
	// stw r29,1728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1728, ctx.r29.u32);
	// lis r29,4
	ctx.r29.s64 = 262144;
	// ori r29,r29,13396
	ctx.r29.u64 = ctx.r29.u64 | 13396;
	// stw r29,1732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1732, ctx.r29.u32);
	// lis r29,5
	ctx.r29.s64 = 327680;
	// ori r29,r29,13653
	ctx.r29.u64 = ctx.r29.u64 | 13653;
	// stw r29,1736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1736, ctx.r29.u32);
	// lis r29,6
	ctx.r29.s64 = 393216;
	// ori r29,r29,13910
	ctx.r29.u64 = ctx.r29.u64 | 13910;
	// stw r29,1740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1740, ctx.r29.u32);
	// lis r29,7
	ctx.r29.s64 = 458752;
	// ori r29,r29,14167
	ctx.r29.u64 = ctx.r29.u64 | 14167;
	// stw r29,1744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1744, ctx.r29.u32);
	// li r29,4109
	ctx.r29.s64 = 4109;
	// stw r28,1784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1784, ctx.r28.u32);
	// stw r28,1796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1796, ctx.r28.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// stw r8,1788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1788, ctx.r8.u32);
	// ori r14,r14,49157
	ctx.r14.u64 = ctx.r14.u64 | 49157;
	// stw r16,1800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1800, ctx.r16.u32);
	// stw r31,1824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1824, ctx.r31.u32);
	// stw r29,1748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1748, ctx.r29.u32);
	// li r29,4110
	ctx.r29.s64 = 4110;
	// stw r31,1836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1836, ctx.r31.u32);
	// stw r31,1844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1844, ctx.r31.u32);
	// stw r14,1900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1900, ctx.r14.u32);
	// stw r29,1752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1752, ctx.r29.u32);
	// li r29,4112
	ctx.r29.s64 = 4112;
	// stw r29,1756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1756, ctx.r29.u32);
	// li r29,4113
	ctx.r29.s64 = 4113;
	// stw r29,1760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1760, ctx.r29.u32);
	// li r29,4105
	ctx.r29.s64 = 4105;
	// stw r29,1764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1764, ctx.r29.u32);
	// li r29,4106
	ctx.r29.s64 = 4106;
	// stw r29,1768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1768, ctx.r29.u32);
	// li r29,4107
	ctx.r29.s64 = 4107;
	// stw r29,1772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1772, ctx.r29.u32);
	// li r29,4108
	ctx.r29.s64 = 4108;
	// stw r29,1776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1776, ctx.r29.u32);
	// lis r29,12293
	ctx.r29.s64 = 805634048;
	// ori r29,r29,8195
	ctx.r29.u64 = ctx.r29.u64 | 8195;
	// stw r29,1780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1780, ctx.r29.u32);
	// li r29,4101
	ctx.r29.s64 = 4101;
	// stw r29,1792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1792, ctx.r29.u32);
	// li r29,24582
	ctx.r29.s64 = 24582;
	// stw r29,1804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1804, ctx.r29.u32);
	// lis r29,24588
	ctx.r29.s64 = 1611399168;
	// ori r29,r29,4608
	ctx.r29.u64 = ctx.r29.u64 | 4608;
	// stw r29,1808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1808, ctx.r29.u32);
	// lis r29,8704
	ctx.r29.s64 = 570425344;
	// stw r29,1812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1812, ctx.r29.u32);
	// lis r29,1528
	ctx.r29.s64 = 100139008;
	// stw r29,1816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1816, ctx.r29.u32);
	// li r29,575
	ctx.r29.s64 = 575;
	// stw r29,1820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1820, ctx.r29.u32);
	// lis r29,1528
	ctx.r29.s64 = 100139008;
	// ori r29,r29,4096
	ctx.r29.u64 = ctx.r29.u64 | 4096;
	// stw r29,1828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1828, ctx.r29.u32);
	// li r29,1672
	ctx.r29.s64 = 1672;
	// stw r29,1832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1832, ctx.r29.u32);
	// lis r29,-14321
	ctx.r29.s64 = -938541056;
	// ori r29,r29,32830
	ctx.r29.u64 = ctx.r29.u64 | 32830;
	// stw r29,1840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1840, ctx.r29.u32);
	// lis r29,-15871
	ctx.r29.s64 = -1040121856;
	// ori r29,r29,256
	ctx.r29.u64 = ctx.r29.u64 | 256;
	// stw r29,1848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1848, ctx.r29.u32);
	// lis r29,19488
	ctx.r29.s64 = 1277165568;
	// stw r29,1852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1852, ctx.r29.u32);
	// li r29,108
	ctx.r29.s64 = 108;
	// stw r29,1856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1856, ctx.r29.u32);
	// lis r29,-15872
	ctx.r29.s64 = -1040187392;
	// ori r29,r29,200
	ctx.r29.u64 = ctx.r29.u64 | 200;
	// stw r29,1860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1860, ctx.r29.u32);
	// lis r29,-22512
	ctx.r29.s64 = -1475346432;
	// stw r29,1864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1864, ctx.r29.u32);
	// li r29,65
	ctx.r29.s64 = 65;
	// stw r29,1868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1868, ctx.r29.u32);
	// lis r29,-15872
	ctx.r29.s64 = -1040187392;
	// ori r29,r29,255
	ctx.r29.u64 = ctx.r29.u64 | 255;
	// stw r29,1872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1872, ctx.r29.u32);
	// lis r29,5152
	ctx.r29.s64 = 337641472;
	// stw r29,1876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1876, ctx.r29.u32);
	// lis r29,256
	ctx.r29.s64 = 16777216;
	// ori r28,r29,108
	ctx.r28.u64 = ctx.r29.u64 | 108;
	// lis r29,-7680
	ctx.r29.s64 = -503316480;
	// stw r28,1880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1880, ctx.r28.u32);
	// stw r29,1884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1884, ctx.r29.u32);
	// lis r29,8208
	ctx.r29.s64 = 537919488;
	// stw r28,1892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1892, ctx.r28.u32);
	// ori r29,r29,49156
	ctx.r29.u64 = ctx.r29.u64 | 49156;
	// stw r29,1888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1888, ctx.r29.u32);
	// lis r29,-7680
	ctx.r29.s64 = -503316480;
	// ori r29,r29,128
	ctx.r29.u64 = ctx.r29.u64 | 128;
	// stw r29,1896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1896, ctx.r29.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// stw r28,1904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1904, ctx.r28.u32);
	// stw r29,1908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1908, ctx.r29.u32);
	// ori r14,r14,49158
	ctx.r14.u64 = ctx.r14.u64 | 49158;
	// stw r28,1916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1916, ctx.r28.u32);
	// stw r29,1920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1920, ctx.r29.u32);
	// stw r28,1928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1928, ctx.r28.u32);
	// stw r29,1932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1932, ctx.r29.u32);
	// stw r10,1960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1960, ctx.r10.u32);
	// stw r14,1912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1912, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// stw r8,1980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1980, ctx.r8.u32);
	// ori r14,r14,49159
	ctx.r14.u64 = ctx.r14.u64 | 49159;
	// stw r8,1992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1992, ctx.r8.u32);
	// stw r31,6908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6908, ctx.r31.u32);
	// stw r6,6924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6924, ctx.r6.u32);
	// stw r5,6936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6936, ctx.r5.u32);
	// stw r6,6940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6940, ctx.r6.u32);
	// stw r14,1924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1924, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// stw r4,6960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6960, ctx.r4.u32);
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,1936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1936, ctx.r14.u32);
	// lis r14,1132
	ctx.r14.s64 = 74186752;
	// ori r14,r14,6656
	ctx.r14.u64 = ctx.r14.u64 | 6656;
	// stw r14,1940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1940, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// stw r14,1944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1944, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r14,1948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1948, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,6656
	ctx.r14.u64 = ctx.r14.u64 | 6656;
	// stw r14,1952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1952, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// stw r14,1956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1956, ctx.r14.u32);
	// lis r14,112
	ctx.r14.s64 = 7340032;
	// ori r14,r14,2560
	ctx.r14.u64 = ctx.r14.u64 | 2560;
	// stw r14,1964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1964, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// stw r14,1968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1968, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32770
	ctx.r14.u64 = ctx.r14.u64 | 32770;
	// stw r14,1972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1972, ctx.r14.u32);
	// lis r14,26
	ctx.r14.s64 = 1703936;
	// ori r14,r14,6656
	ctx.r14.u64 = ctx.r14.u64 | 6656;
	// stw r14,1976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1976, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32771
	ctx.r14.u64 = ctx.r14.u64 | 32771;
	// stw r14,1984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1984, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45056
	ctx.r14.u64 = ctx.r14.u64 | 45056;
	// stw r14,1988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1988, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r14,6896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6896, ctx.r14.u32);
	// li r14,288
	ctx.r14.s64 = 288;
	// stw r14,6900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6900, ctx.r14.u32);
	// stw r14,6904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6904, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,6912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6912, ctx.r14.u32);
	// li r14,172
	ctx.r14.s64 = 172;
	// stw r14,6916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6916, ctx.r14.u32);
	// li r14,144
	ctx.r14.s64 = 144;
	// stw r14,6920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6920, ctx.r14.u32);
	// li r14,91
	ctx.r14.s64 = 91;
	// stw r14,6928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6928, ctx.r14.u32);
	// lis r14,-2
	ctx.r14.s64 = -131072;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,6932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6932, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,6944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6944, ctx.r14.u32);
	// li r14,84
	ctx.r14.s64 = 84;
	// stw r14,6948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6948, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,6952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6952, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,6956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6956, ctx.r14.u32);
	// li r14,68
	ctx.r14.s64 = 68;
	// stw r14,6964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6964, ctx.r14.u32);
	// lis r14,29285
	ctx.r14.s64 = 1919221760;
	// stw r31,6968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6968, ctx.r31.u32);
	// stw r7,6988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6988, ctx.r7.u32);
	// ori r14,r14,26451
	ctx.r14.u64 = ctx.r14.u64 | 26451;
	// stw r3,6996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6996, ctx.r3.u32);
	// stw r4,7000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7000, ctx.r4.u32);
	// stw r31,7004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7004, ctx.r31.u32);
	// stw r17,7012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7012, ctx.r17.u32);
	// stw r18,7016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7016, ctx.r18.u32);
	// stw r14,6972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6972, ctx.r14.u32);
	// lis r14,26721
	ctx.r14.s64 = 1751187456;
	// stw r19,7020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7020, ctx.r19.u32);
	// ori r14,r14,25711
	ctx.r14.u64 = ctx.r14.u64 | 25711;
	// stw r20,7024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7024, ctx.r20.u32);
	// stw r21,7028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7028, ctx.r21.u32);
	// stw r22,7032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7032, ctx.r22.u32);
	// stw r23,7036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7036, ctx.r23.u32);
	// stw r24,7040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7040, ctx.r24.u32);
	// stw r14,6976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6976, ctx.r14.u32);
	// lis r14,30541
	ctx.r14.s64 = 2001534976;
	// stw r25,7044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7044, ctx.r25.u32);
	// ori r14,r14,24944
	ctx.r14.u64 = ctx.r14.u64 | 24944;
	// stw r26,7048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7048, ctx.r26.u32);
	// stw r27,7052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7052, ctx.r27.u32);
	// stw r15,7056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7056, ctx.r15.u32);
	// stw r7,7064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7064, ctx.r7.u32);
	// stw r31,7072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7072, ctx.r31.u32);
	// stw r14,6980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6980, ctx.r14.u32);
	// lis r14,21353
	ctx.r14.s64 = 1399390208;
	// stw r31,7076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7076, ctx.r31.u32);
	// ori r14,r14,31333
	ctx.r14.u64 = ctx.r14.u64 | 31333;
	// stw r31,7080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7080, ctx.r31.u32);
	// stw r31,7088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7088, ctx.r31.u32);
	// stw r5,7092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7092, ctx.r5.u32);
	// stw r31,7104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7104, ctx.r31.u32);
	// stw r14,6984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6984, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r14,6992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6992, ctx.r14.u32);
	// lis r14,30323
	ctx.r14.s64 = 1987248128;
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r14,7008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7008, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r14,7060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7060, ctx.r14.u32);
	// lis r14,113
	ctx.r14.s64 = 7405568;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,7068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7068, ctx.r14.u32);
	// li r14,16648
	ctx.r14.s64 = 16648;
	// stw r14,7084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7084, ctx.r14.u32);
	// li r14,2
	ctx.r14.s64 = 2;
	// stw r14,7096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7096, ctx.r14.u32);
	// li r14,8
	ctx.r14.s64 = 8;
	// stw r14,7100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7100, ctx.r14.u32);
	// li r14,656
	ctx.r14.s64 = 656;
	// stw r14,7108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7108, ctx.r14.u32);
	// lis r14,16
	ctx.r14.s64 = 1048576;
	// ori r14,r14,20484
	ctx.r14.u64 = ctx.r14.u64 | 20484;
	// stw r14,7112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7112, ctx.r14.u32);
	// lis r14,48
	ctx.r14.s64 = 3145728;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,7116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7116, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,7120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7120, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,12625
	ctx.r14.u64 = ctx.r14.u64 | 12625;
	// stw r14,7124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7124, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,12882
	ctx.r14.u64 = ctx.r14.u64 | 12882;
	// stw r14,7128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7128, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r14,r14,13139
	ctx.r14.u64 = ctx.r14.u64 | 13139;
	// stw r14,7132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7132, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,13396
	ctx.r14.u64 = ctx.r14.u64 | 13396;
	// stw r14,7136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7136, ctx.r14.u32);
	// lis r14,5
	ctx.r14.s64 = 327680;
	// ori r14,r14,13653
	ctx.r14.u64 = ctx.r14.u64 | 13653;
	// stw r14,7140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7140, ctx.r14.u32);
	// lis r14,6
	ctx.r14.s64 = 393216;
	// ori r14,r14,13910
	ctx.r14.u64 = ctx.r14.u64 | 13910;
	// stw r14,7144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7144, ctx.r14.u32);
	// lis r14,7
	ctx.r14.s64 = 458752;
	// stw r8,7192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7192, ctx.r8.u32);
	// stw r16,7204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7204, ctx.r16.u32);
	// ori r14,r14,14167
	ctx.r14.u64 = ctx.r14.u64 | 14167;
	// stw r30,7216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7216, ctx.r30.u32);
	// stw r31,7228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7228, ctx.r31.u32);
	// stw r31,7240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7240, ctx.r31.u32);
	// stw r31,7252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7252, ctx.r31.u32);
	// stw r31,7260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7260, ctx.r31.u32);
	// stw r14,7148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7148, ctx.r14.u32);
	// li r14,4111
	ctx.r14.s64 = 4111;
	// stw r8,7264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7264, ctx.r8.u32);
	// stw r14,7152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7152, ctx.r14.u32);
	// li r14,4115
	ctx.r14.s64 = 4115;
	// stw r14,7156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7156, ctx.r14.u32);
	// li r14,4118
	ctx.r14.s64 = 4118;
	// stw r14,7160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7160, ctx.r14.u32);
	// li r14,4116
	ctx.r14.s64 = 4116;
	// stw r14,7164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7164, ctx.r14.u32);
	// li r14,4119
	ctx.r14.s64 = 4119;
	// stw r14,7168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7168, ctx.r14.u32);
	// li r14,4112
	ctx.r14.s64 = 4112;
	// stw r14,7172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7172, ctx.r14.u32);
	// li r14,4113
	ctx.r14.s64 = 4113;
	// stw r14,7176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7176, ctx.r14.u32);
	// li r14,4114
	ctx.r14.s64 = 4114;
	// stw r14,7180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7180, ctx.r14.u32);
	// lis r14,12293
	ctx.r14.s64 = 805634048;
	// ori r14,r14,8196
	ctx.r14.u64 = ctx.r14.u64 | 8196;
	// stw r14,7184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7184, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,7188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7188, ctx.r14.u32);
	// li r14,4102
	ctx.r14.s64 = 4102;
	// stw r14,7196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7196, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,7200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7200, ctx.r14.u32);
	// li r14,24583
	ctx.r14.s64 = 24583;
	// stw r14,7208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7208, ctx.r14.u32);
	// lis r14,24589
	ctx.r14.s64 = 1611464704;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,7212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7212, ctx.r14.u32);
	// li r14,20499
	ctx.r14.s64 = 20499;
	// stw r14,7220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7220, ctx.r14.u32);
	// li r14,8704
	ctx.r14.s64 = 8704;
	// stw r14,7224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7224, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// ori r14,r14,4096
	ctx.r14.u64 = ctx.r14.u64 | 4096;
	// stw r14,7232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7232, ctx.r14.u32);
	// li r14,4040
	ctx.r14.s64 = 4040;
	// stw r14,7236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7236, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// stw r14,7244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7244, ctx.r14.u32);
	// li r14,1672
	ctx.r14.s64 = 1672;
	// stw r14,7248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7248, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,32830
	ctx.r14.u64 = ctx.r14.u64 | 32830;
	// stw r14,7256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7256, ctx.r14.u32);
	// lis r14,19520
	ctx.r14.s64 = 1279262720;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,7268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7268, ctx.r14.u32);
	// li r14,108
	ctx.r14.s64 = 108;
	// stw r14,7272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7272, ctx.r14.u32);
	// lis r14,-15872
	ctx.r14.s64 = -1040187392;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,7276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7276, ctx.r14.u32);
	// lis r14,5248
	ctx.r14.s64 = 343932928;
	// stw r14,7280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7280, ctx.r14.u32);
	// lis r14,256
	ctx.r14.s64 = 16777216;
	// ori r14,r14,198
	ctx.r14.u64 = ctx.r14.u64 | 198;
	// stw r14,7284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7284, ctx.r14.u32);
	// lis r14,-7680
	ctx.r14.s64 = -503316480;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,7288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7288, ctx.r14.u32);
	// lis r14,5160
	ctx.r14.s64 = 338165760;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,7292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7292, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,45510
	ctx.r14.u64 = ctx.r14.u64 | 45510;
	// stw r14,7296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7296, ctx.r14.u32);
	// lis r14,-8191
	ctx.r14.s64 = -536805376;
	// ori r14,r14,257
	ctx.r14.u64 = ctx.r14.u64 | 257;
	// stw r14,7300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7300, ctx.r14.u32);
	// lis r14,20
	ctx.r14.s64 = 1310720;
	// stw r14,7304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7304, ctx.r14.u32);
	// lis r14,283
	ctx.r14.s64 = 18546688;
	// ori r14,r14,7110
	ctx.r14.u64 = ctx.r14.u64 | 7110;
	// stw r14,7308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7308, ctx.r14.u32);
	// lis r14,-7678
	ctx.r14.s64 = -503185408;
	// ori r14,r14,513
	ctx.r14.u64 = ctx.r14.u64 | 513;
	// stw r14,7312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7312, ctx.r14.u32);
	// lis r14,5153
	ctx.r14.s64 = 337707008;
	// ori r14,r14,514
	ctx.r14.u64 = ctx.r14.u64 | 514;
	// stw r14,7316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7316, ctx.r14.u32);
	// lis r14,364
	ctx.r14.s64 = 23855104;
	// ori r14,r14,27846
	ctx.r14.u64 = ctx.r14.u64 | 27846;
	// stw r14,7320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7320, ctx.r14.u32);
	// lis r14,-7680
	ctx.r14.s64 = -503316480;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,7324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7324, ctx.r14.u32);
	// lis r14,5184
	ctx.r14.s64 = 339738624;
	// ori r14,r14,512
	ctx.r14.u64 = ctx.r14.u64 | 512;
	// stw r14,7328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7328, ctx.r14.u32);
	// lis r14,256
	ctx.r14.s64 = 16777216;
	// ori r14,r14,198
	ctx.r14.u64 = ctx.r14.u64 | 198;
	// stw r14,7332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7332, ctx.r14.u32);
	// lis r14,-7680
	ctx.r14.s64 = -503316480;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,7336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7336, ctx.r14.u32);
	// lis r14,5153
	ctx.r14.s64 = 337707008;
	// ori r14,r14,771
	ctx.r14.u64 = ctx.r14.u64 | 771;
	// stw r14,7340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7340, ctx.r14.u32);
	// lis r14,1734
	ctx.r14.s64 = 113639424;
	// ori r14,r14,50886
	ctx.r14.u64 = ctx.r14.u64 | 50886;
	// stw r14,7344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7344, ctx.r14.u32);
	// lis r14,-7679
	ctx.r14.s64 = -503250944;
	// ori r14,r14,257
	ctx.r14.u64 = ctx.r14.u64 | 257;
	// stw r14,7348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7348, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,7352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7352, ctx.r14.u32);
	// lis r14,1222
	ctx.r14.s64 = 80084992;
	// ori r14,r14,44032
	ctx.r14.u64 = ctx.r14.u64 | 44032;
	// stw r14,7356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7356, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,7360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7360, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,7364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7364, ctx.r14.u32);
	// lis r14,538
	ctx.r14.s64 = 35258368;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,7368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7368, ctx.r14.u32);
	// lis r14,-16381
	ctx.r14.s64 = -1073545216;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,7372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7372, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32773
	ctx.r14.u64 = ctx.r14.u64 | 32773;
	// stw r14,7376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7376, ctx.r14.u32);
	// lis r14,26
	ctx.r14.s64 = 1703936;
	// ori r14,r14,6656
	ctx.r14.u64 = ctx.r14.u64 | 6656;
	// stw r14,7380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7380, ctx.r14.u32);
	// lis r14,-15869
	ctx.r14.s64 = -1039990784;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,7384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7384, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32774
	ctx.r14.u64 = ctx.r14.u64 | 32774;
	// stw r14,7388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7388, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45056
	ctx.r14.u64 = ctx.r14.u64 | 45056;
	// stw r14,7392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7392, ctx.r14.u32);
	// lis r14,-16381
	ctx.r14.s64 = -1073545216;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,7396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7396, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32775
	ctx.r14.u64 = ctx.r14.u64 | 32775;
	// stw r14,7400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7400, ctx.r14.u32);
	// lis r14,26
	ctx.r14.s64 = 1703936;
	// ori r14,r14,50176
	ctx.r14.u64 = ctx.r14.u64 | 50176;
	// stw r14,7404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7404, ctx.r14.u32);
	// lis r14,-16382
	ctx.r14.s64 = -1073610752;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,7408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7408, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// std r28,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r28.u64);
	// li r28,24
	ctx.r28.s64 = 24;
	// stw r10,7436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7436, ctx.r10.u32);
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r8,7456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7456, ctx.r8.u32);
	// stw r8,7468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7468, ctx.r8.u32);
	// stw r31,588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 588, ctx.r31.u32);
	// stw r6,604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 604, ctx.r6.u32);
	// stw r28,592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 592, ctx.r28.u32);
	// stw r14,7412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7412, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// stw r31,608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 608, ctx.r31.u32);
	// ori r14,r14,45056
	ctx.r14.u64 = ctx.r14.u64 | 45056;
	// stw r31,612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 612, ctx.r31.u32);
	// stw r5,616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 616, ctx.r5.u32);
	// stw r6,620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 620, ctx.r6.u32);
	// stw r31,624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 624, ctx.r31.u32);
	// stw r31,628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 628, ctx.r31.u32);
	// stw r14,7416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7416, ctx.r14.u32);
	// lis r14,-16382
	ctx.r14.s64 = -1073610752;
	// stw r31,648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 648, ctx.r31.u32);
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r4,660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 660, ctx.r4.u32);
	// stw r31,664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 664, ctx.r31.u32);
	// stw r14,7420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7420, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32771
	ctx.r14.u64 = ctx.r14.u64 | 32771;
	// stw r14,7424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7424, ctx.r14.u32);
	// lis r14,196
	ctx.r14.s64 = 12845056;
	// ori r14,r14,50176
	ctx.r14.u64 = ctx.r14.u64 | 50176;
	// stw r14,7428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7428, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,7432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7432, ctx.r14.u32);
	// lis r14,80
	ctx.r14.s64 = 5242880;
	// ori r14,r14,40960
	ctx.r14.u64 = ctx.r14.u64 | 40960;
	// stw r14,7440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7440, ctx.r14.u32);
	// lis r14,-16384
	ctx.r14.s64 = -1073741824;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,7444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7444, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32770
	ctx.r14.u64 = ctx.r14.u64 | 32770;
	// stw r14,7448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7448, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45056
	ctx.r14.u64 = ctx.r14.u64 | 45056;
	// stw r14,7452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7452, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32772
	ctx.r14.u64 = ctx.r14.u64 | 32772;
	// stw r14,7460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7460, ctx.r14.u32);
	// lis r14,26
	ctx.r14.s64 = 1703936;
	// ori r14,r14,6656
	ctx.r14.u64 = ctx.r14.u64 | 6656;
	// stw r14,7464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7464, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r14,576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 576, ctx.r14.u32);
	// li r14,160
	ctx.r14.s64 = 160;
	// stw r14,580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 580, ctx.r14.u32);
	// li r14,108
	ctx.r14.s64 = 108;
	// stw r14,584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 584, ctx.r14.u32);
	// stw r14,596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 596, ctx.r14.u32);
	// li r14,80
	ctx.r14.s64 = 80;
	// stw r14,600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 600, ctx.r14.u32);
	// li r14,64
	ctx.r14.s64 = 64;
	// stw r14,632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 632, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// stw r14,636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 636, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// stw r14,640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 640, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 644, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 652, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 656, ctx.r14.u32);
	// lis r14,21352
	ctx.r14.s64 = 1399324672;
	// ori r14,r14,24932
	ctx.r14.u64 = ctx.r14.u64 | 24932;
	// stw r14,668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 668, ctx.r14.u32);
	// lis r14,28535
	ctx.r14.s64 = 1870069760;
	// stw r3,684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 684, ctx.r3.u32);
	// stw r31,688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 688, ctx.r31.u32);
	// ori r14,r14,19809
	ctx.r14.u64 = ctx.r14.u64 | 19809;
	// stw r31,692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 692, ctx.r31.u32);
	// stw r31,696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 696, ctx.r31.u32);
	// stw r31,704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 704, ctx.r31.u32);
	// stw r5,708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 708, ctx.r5.u32);
	// stw r31,712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 712, ctx.r31.u32);
	// stw r14,672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 672, ctx.r14.u32);
	// lis r14,29791
	ctx.r14.s64 = 1952382976;
	// stw r5,716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 716, ctx.r5.u32);
	// ori r14,r14,22348
	ctx.r14.u64 = ctx.r14.u64 | 22348;
	// stw r31,720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 720, ctx.r31.u32);
	// stw r8,744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 744, ctx.r8.u32);
	// stw r16,756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 756, ctx.r16.u32);
	// stw r31,768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 768, ctx.r31.u32);
	// stw r10,784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 784, ctx.r10.u32);
	// stw r14,676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 676, ctx.r14.u32);
	// lis r14,20480
	ctx.r14.s64 = 1342177280;
	// stw r10,796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 796, ctx.r10.u32);
	// stw r10,808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 808, ctx.r10.u32);
	// stw r8,828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 828, ctx.r8.u32);
	// stw r14,680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 680, ctx.r14.u32);
	// li r14,3105
	ctx.r14.s64 = 3105;
	// stw r14,700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 700, ctx.r14.u32);
	// li r14,656
	ctx.r14.s64 = 656;
	// stw r14,724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 724, ctx.r14.u32);
	// li r14,28752
	ctx.r14.s64 = 28752;
	// stw r14,728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 728, ctx.r14.u32);
	// li r14,4104
	ctx.r14.s64 = 4104;
	// stw r14,732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 732, ctx.r14.u32);
	// lis r14,4097
	ctx.r14.s64 = 268500992;
	// ori r14,r14,4099
	ctx.r14.u64 = ctx.r14.u64 | 4099;
	// stw r14,736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 736, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 740, ctx.r14.u32);
	// li r14,16388
	ctx.r14.s64 = 16388;
	// stw r14,748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 748, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 752, ctx.r14.u32);
	// li r14,4104
	ctx.r14.s64 = 4104;
	// stw r14,760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 760, ctx.r14.u32);
	// li r14,8704
	ctx.r14.s64 = 8704;
	// stw r14,764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 764, ctx.r14.u32);
	// lis r14,5624
	ctx.r14.s64 = 368574464;
	// ori r14,r14,4096
	ctx.r14.u64 = ctx.r14.u64 | 4096;
	// stw r14,772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 772, ctx.r14.u32);
	// lis r14,57
	ctx.r14.s64 = 3735552;
	// ori r14,r14,11912
	ctx.r14.u64 = ctx.r14.u64 | 11912;
	// stw r14,776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 776, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r14,780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 780, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,21074
	ctx.r14.u64 = ctx.r14.u64 | 21074;
	// stw r14,788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 788, ctx.r14.u32);
	// lis r14,-29951
	ctx.r14.s64 = -1962868736;
	// ori r14,r14,3087
	ctx.r14.u64 = ctx.r14.u64 | 3087;
	// stw r14,792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 792, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,34983
	ctx.r14.u64 = ctx.r14.u64 | 34983;
	// stw r14,800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 800, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,3328
	ctx.r14.u64 = ctx.r14.u64 | 3328;
	// stw r14,804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 804, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,36621
	ctx.r14.u64 = ctx.r14.u64 | 36621;
	// stw r14,812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 812, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,3584
	ctx.r14.u64 = ctx.r14.u64 | 3584;
	// stw r14,816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 816, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,32830
	ctx.r14.u64 = ctx.r14.u64 | 32830;
	// stw r14,820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 820, ctx.r14.u32);
	// lis r14,73
	ctx.r14.s64 = 4784128;
	// ori r14,r14,18688
	ctx.r14.u64 = ctx.r14.u64 | 18688;
	// stw r14,824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 824, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,49152
	ctx.r14.u64 = ctx.r14.u64 | 49152;
	// stw r14,832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 832, ctx.r14.u32);
	// lis r14,110
	ctx.r14.s64 = 7208960;
	// ori r14,r14,28160
	ctx.r14.u64 = ctx.r14.u64 | 28160;
	// stw r8,840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 840, ctx.r8.u32);
	// stw r31,1116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1116, ctx.r31.u32);
	// stw r6,1132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1132, ctx.r6.u32);
	// stw r5,1144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1144, ctx.r5.u32);
	// stw r6,1148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1148, ctx.r6.u32);
	// stw r14,836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 836, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// stw r31,1176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1176, ctx.r31.u32);
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r4,1204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1204, ctx.r4.u32);
	// stw r31,1208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1208, ctx.r31.u32);
	// stw r17,1216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1216, ctx.r17.u32);
	// stw r18,1220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1220, ctx.r18.u32);
	// stw r19,1224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1224, ctx.r19.u32);
	// stw r14,1104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1104, ctx.r14.u32);
	// li r14,224
	ctx.r14.s64 = 224;
	// stw r20,1228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1228, ctx.r20.u32);
	// stw r21,1232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1232, ctx.r21.u32);
	// stw r22,1236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1236, ctx.r22.u32);
	// stw r23,1240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1240, ctx.r23.u32);
	// stw r14,1108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1108, ctx.r14.u32);
	// li r14,108
	ctx.r14.s64 = 108;
	// stw r24,1244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1244, ctx.r24.u32);
	// stw r25,1248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1248, ctx.r25.u32);
	// stw r26,1252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1252, ctx.r26.u32);
	// stw r27,1256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1256, ctx.r27.u32);
	// stw r14,1112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1112, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r7,1268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1268, ctx.r7.u32);
	// stw r3,1272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1272, ctx.r3.u32);
	// stw r14,1120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1120, ctx.r14.u32);
	// li r14,168
	ctx.r14.s64 = 168;
	// stw r14,1124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1124, ctx.r14.u32);
	// li r14,140
	ctx.r14.s64 = 140;
	// stw r14,1128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1128, ctx.r14.u32);
	// li r14,87
	ctx.r14.s64 = 87;
	// stw r14,1136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1136, ctx.r14.u32);
	// lis r14,-2
	ctx.r14.s64 = -131072;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,1140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1140, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,1152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1152, ctx.r14.u32);
	// li r14,80
	ctx.r14.s64 = 80;
	// stw r14,1156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1156, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,1160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1160, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// stw r14,1164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1164, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// stw r14,1168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1168, ctx.r14.u32);
	// li r14,64
	ctx.r14.s64 = 64;
	// stw r14,1172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1172, ctx.r14.u32);
	// lis r14,21352
	ctx.r14.s64 = 1399324672;
	// ori r14,r14,24932
	ctx.r14.u64 = ctx.r14.u64 | 24932;
	// stw r14,1180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1180, ctx.r14.u32);
	// lis r14,28535
	ctx.r14.s64 = 1870069760;
	// ori r14,r14,19809
	ctx.r14.u64 = ctx.r14.u64 | 19809;
	// stw r14,1184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1184, ctx.r14.u32);
	// lis r14,29791
	ctx.r14.s64 = 1952382976;
	// ori r14,r14,22348
	ctx.r14.u64 = ctx.r14.u64 | 22348;
	// stw r14,1188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1188, ctx.r14.u32);
	// lis r14,20480
	ctx.r14.s64 = 1342177280;
	// ori r14,r14,43947
	ctx.r14.u64 = ctx.r14.u64 | 43947;
	// stw r14,1192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1192, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,1196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1196, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,1200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1200, ctx.r14.u32);
	// lis r14,30323
	ctx.r14.s64 = 1987248128;
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r14,1212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1212, ctx.r14.u32);
	// lis r14,12334
	ctx.r14.s64 = 808321024;
	// ori r14,r14,12600
	ctx.r14.u64 = ctx.r14.u64 | 12600;
	// stw r14,1260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1260, ctx.r14.u32);
	// lis r14,13112
	ctx.r14.s64 = 859308032;
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r14,1264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1264, ctx.r14.u32);
	// stw r16,1348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1348, ctx.r16.u32);
	// li r16,4104
	ctx.r16.s64 = 4104;
	// li r14,3105
	ctx.r14.s64 = 3105;
	// stw r31,1276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1276, ctx.r31.u32);
	// stw r31,1280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1280, ctx.r31.u32);
	// stw r31,1284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1284, ctx.r31.u32);
	// stw r31,1292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1292, ctx.r31.u32);
	// stw r16,1352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1352, ctx.r16.u32);
	// li r16,8704
	ctx.r16.s64 = 8704;
	// stw r14,1288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1288, ctx.r14.u32);
	// li r14,656
	ctx.r14.s64 = 656;
	// stw r5,1296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1296, ctx.r5.u32);
	// stw r5,1300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1300, ctx.r5.u32);
	// stw r5,1304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1304, ctx.r5.u32);
	// stw r16,1356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1356, ctx.r16.u32);
	// lis r16,1528
	ctx.r16.s64 = 100139008;
	// stw r14,1312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1312, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// ori r16,r16,4096
	ctx.r16.u64 = ctx.r16.u64 | 4096;
	// stw r31,1308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1308, ctx.r31.u32);
	// stw r8,1336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1336, ctx.r8.u32);
	// stw r31,1360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1360, ctx.r31.u32);
	// stw r31,1372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1372, ctx.r31.u32);
	// stw r14,1316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1316, ctx.r14.u32);
	// li r14,28752
	ctx.r14.s64 = 28752;
	// stw r16,1364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1364, ctx.r16.u32);
	// li r16,3720
	ctx.r16.s64 = 3720;
	// stw r10,1376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1376, ctx.r10.u32);
	// stw r10,1388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1388, ctx.r10.u32);
	// stw r10,1400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1400, ctx.r10.u32);
	// stw r14,1320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1320, ctx.r14.u32);
	// li r14,4104
	ctx.r14.s64 = 4104;
	// stw r16,1368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1368, ctx.r16.u32);
	// lis r16,108
	ctx.r16.s64 = 7077888;
	// stw r8,1420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1420, ctx.r8.u32);
	// ori r16,r16,21074
	ctx.r16.u64 = ctx.r16.u64 | 21074;
	// stw r8,1432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1432, ctx.r8.u32);
	// stw r14,1324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1324, ctx.r14.u32);
	// lis r14,4097
	ctx.r14.s64 = 268500992;
	// ori r14,r14,4099
	ctx.r14.u64 = ctx.r14.u64 | 4099;
	// stw r16,1380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1380, ctx.r16.u32);
	// lis r16,-29951
	ctx.r16.s64 = -1962868736;
	// ori r16,r16,3087
	ctx.r16.u64 = ctx.r16.u64 | 3087;
	// stw r14,1328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1328, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r16,1384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1384, ctx.r16.u32);
	// lis r16,177
	ctx.r16.s64 = 11599872;
	// ori r16,r16,34983
	ctx.r16.u64 = ctx.r16.u64 | 34983;
	// stw r14,1332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1332, ctx.r14.u32);
	// li r14,16388
	ctx.r14.s64 = 16388;
	// stw r16,1392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1392, ctx.r16.u32);
	// lis r16,-21759
	ctx.r16.s64 = -1425997824;
	// stw r14,1340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1340, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// ori r16,r16,3328
	ctx.r16.u64 = ctx.r16.u64 | 3328;
	// stw r14,1344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1344, ctx.r14.u32);
	// stw r16,1396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1396, ctx.r16.u32);
	// lis r16,198
	ctx.r16.s64 = 12976128;
	// ori r16,r16,36621
	ctx.r16.u64 = ctx.r16.u64 | 36621;
	// stw r16,1404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1404, ctx.r16.u32);
	// lis r16,-21759
	ctx.r16.s64 = -1425997824;
	// ori r16,r16,3584
	ctx.r16.u64 = ctx.r16.u64 | 3584;
	// stw r16,1408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1408, ctx.r16.u32);
	// lis r16,-14321
	ctx.r16.s64 = -938541056;
	// ori r16,r16,32830
	ctx.r16.u64 = ctx.r16.u64 | 32830;
	// stw r16,1412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1412, ctx.r16.u32);
	// lis r16,73
	ctx.r16.s64 = 4784128;
	// ori r16,r16,18688
	ctx.r16.u64 = ctx.r16.u64 | 18688;
	// stw r16,1416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1416, ctx.r16.u32);
	// lis r16,-14333
	ctx.r16.s64 = -939327488;
	// ori r16,r16,49152
	ctx.r16.u64 = ctx.r16.u64 | 49152;
	// stw r16,1424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1424, ctx.r16.u32);
	// lis r16,110
	ctx.r16.s64 = 7208960;
	// ori r16,r16,28160
	ctx.r16.u64 = ctx.r16.u64 | 28160;
	// stw r16,1428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1428, ctx.r16.u32);
	// lis r16,4138
	ctx.r16.s64 = 271187968;
	// ori r16,r16,3585
	ctx.r16.u64 = ctx.r16.u64 | 3585;
	// stw r16,13440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13440, ctx.r16.u32);
	// li r16,568
	ctx.r16.s64 = 568;
	// stw r16,13444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13444, ctx.r16.u32);
	// li r16,1452
	ctx.r16.s64 = 1452;
	// stw r16,13448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13448, ctx.r16.u32);
	// li r16,24
	ctx.r16.s64 = 24;
	// li r14,236
	ctx.r14.s64 = 236;
	// stw r31,13464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13464, ctx.r31.u32);
	// stw r5,13468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13468, ctx.r5.u32);
	// stw r31,13472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13472, ctx.r31.u32);
	// stw r31,13476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13476, ctx.r31.u32);
	// stw r16,13452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13452, ctx.r16.u32);
	// li r16,76
	ctx.r16.s64 = 76;
	// stw r14,13568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13568, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// stw r6,13480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13480, ctx.r6.u32);
	// ori r14,r14,54
	ctx.r14.u64 = ctx.r14.u64 | 54;
	// stw r31,13484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13484, ctx.r31.u32);
	// stw r31,13492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13492, ctx.r31.u32);
	// stw r16,13456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13456, ctx.r16.u32);
	// li r16,496
	ctx.r16.s64 = 496;
	// stw r31,13496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13496, ctx.r31.u32);
	// stw r31,13500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13500, ctx.r31.u32);
	// stw r14,13572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13572, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// stw r31,13504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13504, ctx.r31.u32);
	// stw r16,13460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13460, ctx.r16.u32);
	// lis r16,4848
	ctx.r16.s64 = 317718528;
	// stw r31,13508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13508, ctx.r31.u32);
	// ori r16,r16,4
	ctx.r16.u64 = ctx.r16.u64 | 4;
	// stw r31,13512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13512, ctx.r31.u32);
	// stw r14,13576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13576, ctx.r14.u32);
	// li r14,246
	ctx.r14.s64 = 246;
	// stw r6,13520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13520, ctx.r6.u32);
	// stw r6,13536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13536, ctx.r6.u32);
	// stw r31,13564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13564, ctx.r31.u32);
	// stw r16,13488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13488, ctx.r16.u32);
	// li r16,416
	ctx.r16.s64 = 416;
	// stw r14,13588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13588, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// stw r31,13584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13584, ctx.r31.u32);
	// ori r14,r14,58
	ctx.r14.u64 = ctx.r14.u64 | 58;
	// stw r31,13604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13604, ctx.r31.u32);
	// stw r31,13624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13624, ctx.r31.u32);
	// stw r16,13516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13516, ctx.r16.u32);
	// li r16,363
	ctx.r16.s64 = 363;
	// stw r14,13592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13592, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// stw r16,13524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13524, ctx.r16.u32);
	// lis r16,-2
	ctx.r16.s64 = -131072;
	// ori r16,r16,768
	ctx.r16.u64 = ctx.r16.u64 | 768;
	// stw r14,13596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13596, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r16,13528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13528, ctx.r16.u32);
	// li r16,9
	ctx.r16.s64 = 9;
	// stw r14,13608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13608, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,62
	ctx.r14.u64 = ctx.r14.u64 | 62;
	// stw r16,13532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13532, ctx.r16.u32);
	// li r16,256
	ctx.r16.s64 = 256;
	// stw r14,13612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13612, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// stw r16,13540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13540, ctx.r16.u32);
	// li r16,356
	ctx.r16.s64 = 356;
	// stw r14,13616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13616, ctx.r14.u32);
	// li r14,266
	ctx.r14.s64 = 266;
	// stw r16,13544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13544, ctx.r16.u32);
	// li r16,208
	ctx.r16.s64 = 208;
	// stw r14,13628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13628, ctx.r14.u32);
	// li r14,16
	ctx.r14.s64 = 16;
	// stw r16,13548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13548, ctx.r16.u32);
	// lis r16,2
	ctx.r16.s64 = 131072;
	// ori r16,r16,50
	ctx.r16.u64 = ctx.r16.u64 | 50;
	// stw r14,13632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13632, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// stw r16,13552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13552, ctx.r16.u32);
	// lis r16,4
	ctx.r16.s64 = 262144;
	// stw r14,13636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13636, ctx.r14.u32);
	// li r14,280
	ctx.r14.s64 = 280;
	// stw r16,13556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13556, ctx.r16.u32);
	// li r16,220
	ctx.r16.s64 = 220;
	// stw r16,13560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13560, ctx.r16.u32);
	// stw r16,13580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13580, ctx.r16.u32);
	// stw r16,13600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13600, ctx.r16.u32);
	// stw r16,13620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13620, ctx.r16.u32);
	// stw r14,13640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13640, ctx.r14.u32);
	// li r14,296
	ctx.r14.s64 = 296;
	// stw r16,13700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13700, ctx.r16.u32);
	// stw r16,13720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13720, ctx.r16.u32);
	// lis r16,17004
	ctx.r16.s64 = 1114374144;
	// stw r31,13644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13644, ctx.r31.u32);
	// ori r16,r16,25966
	ctx.r16.u64 = ctx.r16.u64 | 25966;
	// stw r31,13664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13664, ctx.r31.u32);
	// stw r14,13648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13648, ctx.r14.u32);
	// li r14,13
	ctx.r14.s64 = 13;
	// stw r4,13676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13676, ctx.r4.u32);
	// stw r31,13684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13684, ctx.r31.u32);
	// stw r31,13704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13704, ctx.r31.u32);
	// stw r16,13728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13728, ctx.r16.u32);
	// lis r16,25677
	ctx.r16.s64 = 1682767872;
	// stw r14,13652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13652, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r16,r16,29816
	ctx.r16.u64 = ctx.r16.u64 | 29816;
	// stw r31,13724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13724, ctx.r31.u32);
	// stw r4,13748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13748, ctx.r4.u32);
	// stw r31,13752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13752, ctx.r31.u32);
	// stw r14,13656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13656, ctx.r14.u32);
	// li r14,280
	ctx.r14.s64 = 280;
	// stw r16,13732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13732, ctx.r16.u32);
	// stw r16,13760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13760, ctx.r16.u32);
	// stw r16,13780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13780, ctx.r16.u32);
	// lis r16,13056
	ctx.r16.s64 = 855638016;
	// stw r14,13660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13660, ctx.r14.u32);
	// li r14,307
	ctx.r14.s64 = 307;
	// ori r16,r16,17004
	ctx.r16.u64 = ctx.r16.u64 | 17004;
	// stw r14,13668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13668, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// stw r16,13784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13784, ctx.r16.u32);
	// lis r16,25966
	ctx.r16.s64 = 1701707776;
	// ori r14,r14,49
	ctx.r14.u64 = ctx.r14.u64 | 49;
	// ori r16,r16,25678
	ctx.r16.u64 = ctx.r16.u64 | 25678;
	// stw r14,13672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13672, ctx.r14.u32);
	// li r14,320
	ctx.r14.s64 = 320;
	// stw r16,13788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13788, ctx.r16.u32);
	// lis r16,30061
	ctx.r16.s64 = 1970077696;
	// ori r16,r16,17007
	ctx.r16.u64 = ctx.r16.u64 | 17007;
	// stw r14,13680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13680, ctx.r14.u32);
	// li r14,336
	ctx.r14.s64 = 336;
	// stw r16,13792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13792, ctx.r16.u32);
	// stw r14,13688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13688, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// stw r14,13692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13692, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// stw r14,13696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13696, ctx.r14.u32);
	// li r14,350
	ctx.r14.s64 = 350;
	// stw r14,13708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13708, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,150
	ctx.r14.u64 = ctx.r14.u64 | 150;
	// stw r14,13712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13712, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// stw r14,13716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13716, ctx.r14.u32);
	// lis r14,12288
	ctx.r14.s64 = 805306368;
	// ori r14,r14,43947
	ctx.r14.u64 = ctx.r14.u64 | 43947;
	// stw r14,13736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13736, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,13740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13740, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,13744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13744, ctx.r14.u32);
	// lis r14,17004
	ctx.r14.s64 = 1114374144;
	// ori r14,r14,25966
	ctx.r14.u64 = ctx.r14.u64 | 25966;
	// stw r14,13756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13756, ctx.r14.u32);
	// lis r14,12544
	ctx.r14.s64 = 822083584;
	// ori r14,r14,17004
	ctx.r14.u64 = ctx.r14.u64 | 17004;
	// stw r14,13764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13764, ctx.r14.u32);
	// lis r14,25966
	ctx.r14.s64 = 1701707776;
	// ori r14,r14,25677
	ctx.r14.u64 = ctx.r14.u64 | 25677;
	// stw r14,13768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13768, ctx.r14.u32);
	// lis r14,29816
	ctx.r14.s64 = 1954021376;
	// ori r14,r14,12800
	ctx.r14.u64 = ctx.r14.u64 | 12800;
	// stw r14,13772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13772, ctx.r14.u32);
	// lis r14,17004
	ctx.r14.s64 = 1114374144;
	// ori r14,r14,25966
	ctx.r14.u64 = ctx.r14.u64 | 25966;
	// stw r14,13776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13776, ctx.r14.u32);
	// stw r16,13820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13820, ctx.r16.u32);
	// lis r16,28524
	ctx.r16.s64 = 1869348864;
	// lis r14,28524
	ctx.r14.s64 = 1869348864;
	// stw r5,13800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13800, ctx.r5.u32);
	// ori r16,r16,80
	ctx.r16.u64 = ctx.r16.u64 | 80;
	// stw r3,13804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13804, ctx.r3.u32);
	// ori r14,r14,171
	ctx.r14.u64 = ctx.r14.u64 | 171;
	// stw r31,13812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13812, ctx.r31.u32);
	// stw r7,13836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13836, ctx.r7.u32);
	// stw r4,13848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13848, ctx.r4.u32);
	// stw r31,13852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13852, ctx.r31.u32);
	// stw r16,13824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13824, ctx.r16.u32);
	// lis r16,28531
	ctx.r16.s64 = 1869807616;
	// stw r14,13796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13796, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r16,r16,22373
	ctx.r16.u64 = ctx.r16.u64 | 22373;
	// stw r17,13880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13880, ctx.r17.u32);
	// stw r18,13884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13884, ctx.r18.u32);
	// stw r19,13888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13888, ctx.r19.u32);
	// stw r20,13892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13892, ctx.r20.u32);
	// stw r14,13808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13808, ctx.r14.u32);
	// lis r14,20591
	ctx.r14.s64 = 1349451776;
	// stw r16,13828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13828, ctx.r16.u32);
	// lis r16,26983
	ctx.r16.s64 = 1768357888;
	// ori r14,r14,29518
	ctx.r14.u64 = ctx.r14.u64 | 29518;
	// stw r21,13896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13896, ctx.r21.u32);
	// ori r16,r16,26740
	ctx.r16.u64 = ctx.r16.u64 | 26740;
	// stw r22,13900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13900, ctx.r22.u32);
	// stw r23,13904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13904, ctx.r23.u32);
	// stw r24,13908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13908, ctx.r24.u32);
	// stw r25,13912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13912, ctx.r25.u32);
	// stw r14,13816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13816, ctx.r14.u32);
	// stw r16,13832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13832, ctx.r16.u32);
	// lis r16,1
	ctx.r16.s64 = 65536;
	// stw r26,13916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13916, ctx.r26.u32);
	// ori r16,r16,3
	ctx.r16.u64 = ctx.r16.u64 | 3;
	// stw r27,13920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13920, ctx.r27.u32);
	// stw r15,13924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13924, ctx.r15.u32);
	// stw r7,13932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13932, ctx.r7.u32);
	// stw r31,13940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13940, ctx.r31.u32);
	// stw r31,13948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13948, ctx.r31.u32);
	// stw r16,13840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13840, ctx.r16.u32);
	// lis r16,1
	ctx.r16.s64 = 65536;
	// stw r31,13956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13956, ctx.r31.u32);
	// ori r16,r16,4
	ctx.r16.u64 = ctx.r16.u64 | 4;
	// stw r5,13960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13960, ctx.r5.u32);
	// stw r5,13968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13968, ctx.r5.u32);
	// stw r31,13972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13972, ctx.r31.u32);
	// stw r16,13844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13844, ctx.r16.u32);
	// lis r16,21352
	ctx.r16.s64 = 1399324672;
	// ori r16,r16,24932
	ctx.r16.u64 = ctx.r16.u64 | 24932;
	// stw r16,13856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13856, ctx.r16.u32);
	// lis r16,28535
	ctx.r16.s64 = 1870069760;
	// ori r16,r16,19809
	ctx.r16.u64 = ctx.r16.u64 | 19809;
	// stw r16,13860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13860, ctx.r16.u32);
	// lis r16,29791
	ctx.r16.s64 = 1952382976;
	// ori r16,r16,22348
	ctx.r16.u64 = ctx.r16.u64 | 22348;
	// stw r16,13864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13864, ctx.r16.u32);
	// lis r16,20480
	ctx.r16.s64 = 1342177280;
	// ori r16,r16,28020
	ctx.r16.u64 = ctx.r16.u64 | 28020;
	// stw r16,13868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13868, ctx.r16.u32);
	// lis r16,30796
	ctx.r16.s64 = 2018246656;
	// ori r16,r16,20480
	ctx.r16.u64 = ctx.r16.u64 | 20480;
	// stw r16,13872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13872, ctx.r16.u32);
	// lis r16,30323
	ctx.r16.s64 = 1987248128;
	// ori r16,r16,24371
	ctx.r16.u64 = ctx.r16.u64 | 24371;
	// stw r16,13876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13876, ctx.r16.u32);
	// lis r16,14649
	ctx.r16.s64 = 960036864;
	// ori r16,r16,11827
	ctx.r16.u64 = ctx.r16.u64 | 11827;
	// stw r16,13928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13928, ctx.r16.u32);
	// li r16,7
	ctx.r16.s64 = 7;
	// stw r16,13936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13936, ctx.r16.u32);
	// lis r16,-32768
	ctx.r16.s64 = -2147483648;
	// stw r16,13944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13944, ctx.r16.u32);
	// li r16,3105
	ctx.r16.s64 = 3105;
	// stw r16,13952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13952, ctx.r16.u32);
	// li r16,5
	ctx.r16.s64 = 5;
	// stw r16,13964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13964, ctx.r16.u32);
	// li r16,656
	ctx.r16.s64 = 656;
	// stw r16,13976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13976, ctx.r16.u32);
	// lis r16,19
	ctx.r16.s64 = 1245184;
	// ori r16,r16,17
	ctx.r16.u64 = ctx.r16.u64 | 17;
	// stw r30,14028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14028, ctx.r30.u32);
	// li r14,25
	ctx.r14.s64 = 25;
	// stw r30,14052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14052, ctx.r30.u32);
	// stw r31,14056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14056, ctx.r31.u32);
	// stw r30,14064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14064, ctx.r30.u32);
	// stw r31,14068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14068, ctx.r31.u32);
	// stw r16,13980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13980, ctx.r16.u32);
	// lis r16,2
	ctx.r16.s64 = 131072;
	// stw r14,14116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14116, ctx.r14.u32);
	// lis r14,24634
	ctx.r14.s64 = 1614413824;
	// ori r16,r16,18
	ctx.r16.u64 = ctx.r16.u64 | 18;
	// stw r30,14088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14088, ctx.r30.u32);
	// ori r14,r14,45128
	ctx.r14.u64 = ctx.r14.u64 | 45128;
	// stw r30,14100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14100, ctx.r30.u32);
	// stw r30,14124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14124, ctx.r30.u32);
	// stw r16,13984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13984, ctx.r16.u32);
	// lis r16,1
	ctx.r16.s64 = 65536;
	// stw r14,14120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14120, ctx.r14.u32);
	// ori r16,r16,19
	ctx.r16.u64 = ctx.r16.u64 | 19;
	// stw r16,13988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13988, ctx.r16.u32);
	// li r16,20
	ctx.r16.s64 = 20;
	// stw r16,13992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13992, ctx.r16.u32);
	// lis r16,48
	ctx.r16.s64 = 3145728;
	// ori r16,r16,4117
	ctx.r16.u64 = ctx.r16.u64 | 4117;
	// stw r16,13996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13996, ctx.r16.u32);
	// li r16,28752
	ctx.r16.s64 = 28752;
	// stw r16,14000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14000, ctx.r16.u32);
	// li r16,4129
	ctx.r16.s64 = 4129;
	// stw r16,14004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14004, ctx.r16.u32);
	// lis r16,-6828
	ctx.r16.s64 = -447479808;
	// ori r16,r16,24592
	ctx.r16.u64 = ctx.r16.u64 | 24592;
	// stw r16,14008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14008, ctx.r16.u32);
	// lis r16,4118
	ctx.r16.s64 = 269877248;
	// ori r16,r16,4611
	ctx.r16.u64 = ctx.r16.u64 | 4611;
	// stw r16,14012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14012, ctx.r16.u32);
	// lis r16,4608
	ctx.r16.s64 = 301989888;
	// ori r16,r16,2
	ctx.r16.u64 = ctx.r16.u64 | 2;
	// stw r16,14016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14016, ctx.r16.u32);
	// li r16,6
	ctx.r16.s64 = 6;
	// stw r16,14020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14020, ctx.r16.u32);
	// lis r16,12311
	ctx.r16.s64 = 806813696;
	// ori r16,r16,45108
	ctx.r16.u64 = ctx.r16.u64 | 45108;
	// stw r16,14024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14024, ctx.r16.u32);
	// li r16,4122
	ctx.r16.s64 = 4122;
	// stw r16,14032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14032, ctx.r16.u32);
	// lis r16,4123
	ctx.r16.s64 = 270204928;
	// ori r16,r16,54328
	ctx.r16.u64 = ctx.r16.u64 | 54328;
	// stw r16,14036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14036, ctx.r16.u32);
	// lis r16,-11204
	ctx.r16.s64 = -734265344;
	// stw r16,14040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14040, ctx.r16.u32);
	// li r16,12
	ctx.r16.s64 = 12;
	// stw r16,14044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14044, ctx.r16.u32);
	// lis r16,16412
	ctx.r16.s64 = 1075576832;
	// ori r16,r16,45120
	ctx.r16.u64 = ctx.r16.u64 | 45120;
	// stw r16,14048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14048, ctx.r16.u32);
	// lis r16,4128
	ctx.r16.s64 = 270532608;
	// ori r16,r16,49664
	ctx.r16.u64 = ctx.r16.u64 | 49664;
	// stw r16,14060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14060, ctx.r16.u32);
	// lis r16,4129
	ctx.r16.s64 = 270598144;
	// ori r16,r16,50176
	ctx.r16.u64 = ctx.r16.u64 | 50176;
	// stw r16,14072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14072, ctx.r16.u32);
	// lis r16,8704
	ctx.r16.s64 = 570425344;
	// stw r16,14076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14076, ctx.r16.u32);
	// li r16,18
	ctx.r16.s64 = 18;
	// stw r16,14080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14080, ctx.r16.u32);
	// lis r16,24610
	ctx.r16.s64 = 1612840960;
	// ori r16,r16,45124
	ctx.r16.u64 = ctx.r16.u64 | 45124;
	// stw r16,14084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14084, ctx.r16.u32);
	// li r16,24616
	ctx.r16.s64 = 24616;
	// stw r16,14092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14092, ctx.r16.u32);
	// lis r16,24622
	ctx.r16.s64 = 1613627392;
	// ori r16,r16,4608
	ctx.r16.u64 = ctx.r16.u64 | 4608;
	// stw r16,14096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14096, ctx.r16.u32);
	// li r16,24628
	ctx.r16.s64 = 24628;
	// stw r16,14104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14104, ctx.r16.u32);
	// lis r16,8200
	ctx.r16.s64 = 537395200;
	// ori r16,r16,4608
	ctx.r16.u64 = ctx.r16.u64 | 4608;
	// stw r16,14108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14108, ctx.r16.u32);
	// lis r16,-20480
	ctx.r16.s64 = -1342177280;
	// stw r16,14112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14112, ctx.r16.u32);
	// stw r30,14136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14136, ctx.r30.u32);
	// li r14,24640
	ctx.r14.s64 = 24640;
	// stw r30,14148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14148, ctx.r30.u32);
	// stw r30,14160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14160, ctx.r30.u32);
	// stw r30,14172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14172, ctx.r30.u32);
	// stw r30,14184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14184, ctx.r30.u32);
	// li r30,16501
	ctx.r30.s64 = 16501;
	// stw r14,14128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14128, ctx.r14.u32);
	// lis r14,24646
	ctx.r14.s64 = 1615200256;
	// stw r16,14196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14196, ctx.r16.u32);
	// lis r16,1528
	ctx.r16.s64 = 100139008;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r29,14208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14208, ctx.r29.u32);
	// ori r16,r16,16384
	ctx.r16.u64 = ctx.r16.u64 | 16384;
	// stw r31,14220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14220, ctx.r31.u32);
	// stw r30,14188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14188, ctx.r30.u32);
	// lis r30,8216
	ctx.r30.s64 = 538443776;
	// stw r31,14232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14232, ctx.r31.u32);
	// ori r30,r30,4608
	ctx.r30.u64 = ctx.r30.u64 | 4608;
	// stw r31,14244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14244, ctx.r31.u32);
	// stw r14,14132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14132, ctx.r14.u32);
	// li r14,24652
	ctx.r14.s64 = 24652;
	// stw r16,14224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14224, ctx.r16.u32);
	// lis r16,1528
	ctx.r16.s64 = 100139008;
	// stw r31,14256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14256, ctx.r31.u32);
	// ori r16,r16,12288
	ctx.r16.u64 = ctx.r16.u64 | 12288;
	// stw r31,14268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14268, ctx.r31.u32);
	// stw r30,14192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14192, ctx.r30.u32);
	// lis r30,9344
	ctx.r30.s64 = 612368384;
	// stw r14,14140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14140, ctx.r14.u32);
	// lis r14,20562
	ctx.r14.s64 = 1347551232;
	// ori r30,r30,256
	ctx.r30.u64 = ctx.r30.u64 | 256;
	// stw r31,14276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14276, ctx.r31.u32);
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r16,14236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14236, ctx.r16.u32);
	// li r16,1112
	ctx.r16.s64 = 1112;
	// stw r30,14200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14200, ctx.r30.u32);
	// li r30,108
	ctx.r30.s64 = 108;
	// stw r14,14144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14144, ctx.r14.u32);
	// li r14,8209
	ctx.r14.s64 = 8209;
	// stw r16,14240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14240, ctx.r16.u32);
	// lis r16,1528
	ctx.r16.s64 = 100139008;
	// ori r16,r16,4096
	ctx.r16.u64 = ctx.r16.u64 | 4096;
	// stw r30,14204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14204, ctx.r30.u32);
	// lis r30,1528
	ctx.r30.s64 = 100139008;
	// stw r14,14152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14152, ctx.r14.u32);
	// lis r14,24663
	ctx.r14.s64 = 1616314368;
	// ori r30,r30,8192
	ctx.r30.u64 = ctx.r30.u64 | 8192;
	// ori r14,r14,45056
	ctx.r14.u64 = ctx.r14.u64 | 45056;
	// stw r16,14248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14248, ctx.r16.u32);
	// li r16,3713
	ctx.r16.s64 = 3713;
	// stw r30,14212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14212, ctx.r30.u32);
	// li r30,1672
	ctx.r30.s64 = 1672;
	// stw r14,14156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14156, ctx.r14.u32);
	// li r14,24669
	ctx.r14.s64 = 24669;
	// stw r16,14252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14252, ctx.r16.u32);
	// lis r16,1528
	ctx.r16.s64 = 100139008;
	// stw r30,14216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14216, ctx.r30.u32);
	// stw r30,14228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14228, ctx.r30.u32);
	// stw r30,14264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14264, ctx.r30.u32);
	// lis r30,-14336
	ctx.r30.s64 = -939524096;
	// stw r14,14164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14164, ctx.r14.u32);
	// lis r14,24675
	ctx.r14.s64 = 1617100800;
	// stw r16,14260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14260, ctx.r16.u32);
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r30,14272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14272, ctx.r30.u32);
	// lis r30,512
	ctx.r30.s64 = 33554432;
	// stw r14,14168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14168, ctx.r14.u32);
	// li r14,24681
	ctx.r14.s64 = 24681;
	// stw r30,14280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14280, ctx.r30.u32);
	// lis r30,-14321
	ctx.r30.s64 = -938541056;
	// ori r30,r30,3
	ctx.r30.u64 = ctx.r30.u64 | 3;
	// stw r14,14176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14176, ctx.r14.u32);
	// lis r14,24687
	ctx.r14.s64 = 1617887232;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r30,14284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14284, ctx.r30.u32);
	// lis r30,0
	ctx.r30.s64 = 0;
	// ori r30,r30,45312
	ctx.r30.u64 = ctx.r30.u64 | 45312;
	// stw r14,14180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14180, ctx.r14.u32);
	// stw r30,14288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14288, ctx.r30.u32);
	// lis r30,-32509
	ctx.r30.s64 = -2130509824;
	// ori r30,r30,12544
	ctx.r30.u64 = ctx.r30.u64 | 12544;
	// stw r10,14344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14344, ctx.r10.u32);
	// stw r10,14356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14356, ctx.r10.u32);
	// stw r10,14368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14368, ctx.r10.u32);
	// stw r10,14380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14380, ctx.r10.u32);
	// stw r8,14400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14400, ctx.r8.u32);
	// stw r30,14292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14292, ctx.r30.u32);
	// lis r30,-14329
	ctx.r30.s64 = -939065344;
	// stw r8,14412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14412, ctx.r8.u32);
	// ori r30,r30,1
	ctx.r30.u64 = ctx.r30.u64 | 1;
	// stw r30,14296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14296, ctx.r30.u32);
	// lis r30,192
	ctx.r30.s64 = 12582912;
	// ori r30,r30,27678
	ctx.r30.u64 = ctx.r30.u64 | 27678;
	// stw r30,14300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14300, ctx.r30.u32);
	// lis r30,-21759
	ctx.r30.s64 = -1425997824;
	// ori r30,r30,12547
	ctx.r30.u64 = ctx.r30.u64 | 12547;
	// stw r30,14304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14304, ctx.r30.u32);
	// lis r30,-14328
	ctx.r30.s64 = -938999808;
	// ori r30,r30,1
	ctx.r30.u64 = ctx.r30.u64 | 1;
	// stw r30,14308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14308, ctx.r30.u32);
	// lis r30,177
	ctx.r30.s64 = 11599872;
	// ori r30,r30,27648
	ctx.r30.u64 = ctx.r30.u64 | 27648;
	// stw r30,14312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14312, ctx.r30.u32);
	// lis r30,-32765
	ctx.r30.s64 = -2147287040;
	// ori r30,r30,12544
	ctx.r30.u64 = ctx.r30.u64 | 12544;
	// stw r30,14316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14316, ctx.r30.u32);
	// lis r30,-14321
	ctx.r30.s64 = -938541056;
	// ori r16,r30,1
	ctx.r16.u64 = ctx.r30.u64 | 1;
	// lis r30,13
	ctx.r30.s64 = 851968;
	// ori r30,r30,50688
	ctx.r30.u64 = ctx.r30.u64 | 50688;
	// stw r16,14320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14320, ctx.r16.u32);
	// stw r16,14332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14332, ctx.r16.u32);
	// stw r30,14324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14324, ctx.r30.u32);
	// lis r30,-21756
	ctx.r30.s64 = -1425801216;
	// ori r30,r30,12545
	ctx.r30.u64 = ctx.r30.u64 | 12545;
	// stw r30,14328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14328, ctx.r30.u32);
	// lis r30,13
	ctx.r30.s64 = 851968;
	// ori r30,r30,6912
	ctx.r30.u64 = ctx.r30.u64 | 6912;
	// stw r30,14336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14336, ctx.r30.u32);
	// lis r30,-21758
	ctx.r30.s64 = -1425932288;
	// ori r30,r30,12545
	ctx.r30.u64 = ctx.r30.u64 | 12545;
	// stw r30,14340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14340, ctx.r30.u32);
	// lis r30,108
	ctx.r30.s64 = 7077888;
	// ori r30,r30,34816
	ctx.r30.u64 = ctx.r30.u64 | 34816;
	// stw r30,14348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14348, ctx.r30.u32);
	// lis r30,-32511
	ctx.r30.s64 = -2130640896;
	// ori r30,r30,3328
	ctx.r30.u64 = ctx.r30.u64 | 3328;
	// stw r30,14352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14352, ctx.r30.u32);
	// lis r30,177
	ctx.r30.s64 = 11599872;
	// ori r30,r30,21879
	ctx.r30.u64 = ctx.r30.u64 | 21879;
	// stw r30,14360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14360, ctx.r30.u32);
	// lis r30,-21759
	ctx.r30.s64 = -1425997824;
	// ori r30,r30,3072
	ctx.r30.u64 = ctx.r30.u64 | 3072;
	// stw r30,14364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14364, ctx.r30.u32);
	// lis r30,198
	ctx.r30.s64 = 12976128;
	// ori r30,r30,21760
	ctx.r30.u64 = ctx.r30.u64 | 21760;
	// stw r30,14372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14372, ctx.r30.u32);
	// lis r30,-21759
	ctx.r30.s64 = -1425997824;
	// ori r30,r30,3584
	ctx.r30.u64 = ctx.r30.u64 | 3584;
	// stw r30,14376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14376, ctx.r30.u32);
	// lis r30,27
	ctx.r30.s64 = 1769472;
	// ori r30,r30,43605
	ctx.r30.u64 = ctx.r30.u64 | 43605;
	// stw r30,14384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14384, ctx.r30.u32);
	// lis r30,-21759
	ctx.r30.s64 = -1425997824;
	// ori r30,r30,3840
	ctx.r30.u64 = ctx.r30.u64 | 3840;
	// stw r30,14388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14388, ctx.r30.u32);
	// lis r30,-14321
	ctx.r30.s64 = -938541056;
	// ori r30,r30,32830
	ctx.r30.u64 = ctx.r30.u64 | 32830;
	// stw r30,14392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14392, ctx.r30.u32);
	// lis r30,170
	ctx.r30.s64 = 11141120;
	// ori r30,r30,43520
	ctx.r30.u64 = ctx.r30.u64 | 43520;
	// stw r30,14396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14396, ctx.r30.u32);
	// lis r30,-14333
	ctx.r30.s64 = -939327488;
	// ori r30,r30,49152
	ctx.r30.u64 = ctx.r30.u64 | 49152;
	// stw r30,14404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14404, ctx.r30.u32);
	// lis r30,176
	ctx.r30.s64 = 11534336;
	// ori r30,r30,45056
	ctx.r30.u64 = ctx.r30.u64 | 45056;
	// stw r30,14408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14408, ctx.r30.u32);
	// lis r30,-14321
	ctx.r30.s64 = -938541056;
	// ori r30,r30,4
	ctx.r30.u64 = ctx.r30.u64 | 4;
	// stw r30,14416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14416, ctx.r30.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// lis r30,27
	ctx.r30.s64 = 1769472;
	// ori r14,r14,13568
	ctx.r14.u64 = ctx.r14.u64 | 13568;
	// ori r30,r30,34816
	ctx.r30.u64 = ctx.r30.u64 | 34816;
	// stw r14,14424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14424, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// stw r30,14420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14420, ctx.r30.u32);
	// ori r14,r14,6
	ctx.r14.u64 = ctx.r14.u64 | 6;
	// stw r30,14432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14432, ctx.r30.u32);
	// lis r30,-32511
	ctx.r30.s64 = -2130640896;
	// ori r30,r30,14592
	ctx.r30.u64 = ctx.r30.u64 | 14592;
	// stw r14,14428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14428, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r30,14436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14436, ctx.r30.u32);
	// lis r30,-14321
	ctx.r30.s64 = -938541056;
	// ori r30,r30,3
	ctx.r30.u64 = ctx.r30.u64 | 3;
	// stw r14,14456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14456, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,14080
	ctx.r14.u64 = ctx.r14.u64 | 14080;
	// stw r30,14440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14440, ctx.r30.u32);
	// lis r30,108
	ctx.r30.s64 = 7077888;
	// ori r30,r30,34816
	ctx.r30.u64 = ctx.r30.u64 | 34816;
	// stw r14,14460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14460, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r30,14444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14444, ctx.r30.u32);
	// lis r30,-32511
	ctx.r30.s64 = -2130640896;
	// ori r30,r30,13056
	ctx.r30.u64 = ctx.r30.u64 | 13056;
	// stw r14,14468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14468, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,13826
	ctx.r14.u64 = ctx.r14.u64 | 13826;
	// stw r30,14448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14448, ctx.r30.u32);
	// lis r30,-14321
	ctx.r30.s64 = -938541056;
	// ori r30,r30,2
	ctx.r30.u64 = ctx.r30.u64 | 2;
	// stw r14,14472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14472, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r30,14452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14452, ctx.r30.u32);
	// stw r30,14464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14464, ctx.r30.u32);
	// stw r14,14476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14476, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r14,14480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14480, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,12803
	ctx.r14.u64 = ctx.r14.u64 | 12803;
	// stw r14,14484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14484, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,14488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14488, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,14492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14492, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,13315
	ctx.r14.u64 = ctx.r14.u64 | 13315;
	// stw r14,14496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14496, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,7
	ctx.r14.u64 = ctx.r14.u64 | 7;
	// stw r14,14500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14500, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,14504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14504, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,14338
	ctx.r14.u64 = ctx.r14.u64 | 14338;
	// stw r14,14508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14508, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14512, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,6912
	ctx.r14.u64 = ctx.r14.u64 | 6912;
	// stw r14,14516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14516, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,14520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14520, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14524, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,6912
	ctx.r14.u64 = ctx.r14.u64 | 6912;
	// stw r14,14528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14528, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,14532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14532, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14536, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,27648
	ctx.r14.u64 = ctx.r14.u64 | 27648;
	// stw r14,14540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14540, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,14544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14544, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14548, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,27648
	ctx.r14.u64 = ctx.r14.u64 | 27648;
	// stw r14,14552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14552, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,14556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14556, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,14560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14560, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,14564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14564, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,14568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14568, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,14572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14572, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,14576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14576, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,14580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14580, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// stw r14,14584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14584, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,14588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14588, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,14592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14592, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// stw r14,14596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14596, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,14600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14600, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,14604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14604, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,14608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14608, ctx.r14.u32);
	// lis r14,26
	ctx.r14.s64 = 1703936;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,14612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14612, ctx.r14.u32);
	// lis r14,-12032
	ctx.r14.s64 = -788529152;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,14616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14616, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,14620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14620, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,14624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14624, ctx.r14.u32);
	// lis r14,-12029
	ctx.r14.s64 = -788332544;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,14628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14628, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,14632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14632, ctx.r14.u32);
	// lis r14,26
	ctx.r14.s64 = 1703936;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,14636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14636, ctx.r14.u32);
	// lis r14,-12030
	ctx.r14.s64 = -788398080;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,14640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14640, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// stw r10,14656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14656, ctx.r10.u32);
	// stw r10,14668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14668, ctx.r10.u32);
	// stw r10,14680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14680, ctx.r10.u32);
	// stw r10,14692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14692, ctx.r10.u32);
	// stw r30,14740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14740, ctx.r30.u32);
	// stw r14,14644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14644, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// stw r30,14752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14752, ctx.r30.u32);
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,14648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14648, ctx.r14.u32);
	// lis r14,-12030
	ctx.r14.s64 = -788398080;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,14652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14652, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,14660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14660, ctx.r14.u32);
	// lis r14,-32512
	ctx.r14.s64 = -2130706432;
	// ori r14,r14,38656
	ctx.r14.u64 = ctx.r14.u64 | 38656;
	// stw r14,14664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14664, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r14,14672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14672, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,38400
	ctx.r14.u64 = ctx.r14.u64 | 38400;
	// stw r14,14676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14676, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,14684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14684, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,38912
	ctx.r14.u64 = ctx.r14.u64 | 38912;
	// stw r14,14688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14688, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,43605
	ctx.r14.u64 = ctx.r14.u64 | 43605;
	// stw r14,14696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14696, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,39168
	ctx.r14.u64 = ctx.r14.u64 | 39168;
	// stw r14,14700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14700, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,14704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14704, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,14708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14708, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,13568
	ctx.r14.u64 = ctx.r14.u64 | 13568;
	// stw r14,14712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14712, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,6
	ctx.r14.u64 = ctx.r14.u64 | 6;
	// stw r14,14716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14716, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,14720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14720, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,14592
	ctx.r14.u64 = ctx.r14.u64 | 14592;
	// stw r14,14724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14724, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,14728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14728, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,14732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14732, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,13056
	ctx.r14.u64 = ctx.r14.u64 | 13056;
	// stw r14,14736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14736, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,14744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14744, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,14080
	ctx.r14.u64 = ctx.r14.u64 | 14080;
	// stw r14,14748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14748, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r14,14756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14756, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,13826
	ctx.r14.u64 = ctx.r14.u64 | 13826;
	// stw r14,14760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14760, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,14764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14764, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r14,14768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14768, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,12803
	ctx.r14.u64 = ctx.r14.u64 | 12803;
	// stw r14,14772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14772, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,14776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14776, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,14780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14780, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,13315
	ctx.r14.u64 = ctx.r14.u64 | 13315;
	// stw r14,14784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14784, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,7
	ctx.r14.u64 = ctx.r14.u64 | 7;
	// stw r14,14788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14788, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,14792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14792, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,14338
	ctx.r14.u64 = ctx.r14.u64 | 14338;
	// stw r14,14796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14796, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,14800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14800, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,27648
	ctx.r14.u64 = ctx.r14.u64 | 27648;
	// stw r14,14804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14804, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,14808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14808, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,14812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14812, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,27648
	ctx.r14.u64 = ctx.r14.u64 | 27648;
	// stw r14,14816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14816, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,14820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14820, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14824, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,6912
	ctx.r14.u64 = ctx.r14.u64 | 6912;
	// stw r14,14828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14828, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,14832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14832, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14836, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,6912
	ctx.r14.u64 = ctx.r14.u64 | 6912;
	// stw r14,14840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14840, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,14844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14844, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,14848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14848, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,14852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14852, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,14856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14856, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,14860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14860, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,14864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14864, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,14868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14868, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14872, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r16,14980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14980, ctx.r16.u32);
	// stw r14,14876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14876, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,14880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14880, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14884, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,14888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14888, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,14892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14892, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14896, ctx.r14.u32);
	// lis r14,26
	ctx.r14.s64 = 1703936;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,14900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14900, ctx.r14.u32);
	// lis r14,-12030
	ctx.r14.s64 = -788398080;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,14904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14904, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14908, ctx.r14.u32);
	// lis r14,26
	ctx.r14.s64 = 1703936;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,14912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14912, ctx.r14.u32);
	// lis r14,-12029
	ctx.r14.s64 = -788332544;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,14916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14916, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14920, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,14924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14924, ctx.r14.u32);
	// lis r14,-12030
	ctx.r14.s64 = -788398080;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,14928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14928, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,14932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14932, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,14936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14936, ctx.r14.u32);
	// lis r14,-12029
	ctx.r14.s64 = -788332544;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,14940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14940, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,14944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14944, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,14948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14948, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,15104
	ctx.r14.u64 = ctx.r14.u64 | 15104;
	// stw r14,14952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14952, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,14956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14956, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r14,14960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14960, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,14851
	ctx.r14.u64 = ctx.r14.u64 | 14851;
	// stw r14,14964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14964, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,14968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14968, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,14972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14972, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,15363
	ctx.r14.u64 = ctx.r14.u64 | 15363;
	// stw r14,14976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14976, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,16105
	ctx.r14.u64 = ctx.r14.u64 | 16105;
	// stw r14,14984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14984, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// stw r16,14992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14992, ctx.r16.u32);
	// stw r10,15004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15004, ctx.r10.u32);
	// ori r14,r14,15619
	ctx.r14.u64 = ctx.r14.u64 | 15619;
	// stw r10,15016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15016, ctx.r10.u32);
	// stw r10,15028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15028, ctx.r10.u32);
	// stw r10,15040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15040, ctx.r10.u32);
	// stw r30,15088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15088, ctx.r30.u32);
	// stw r30,15100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15100, ctx.r30.u32);
	// stw r14,14988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14988, ctx.r14.u32);
	// lis r14,37
	ctx.r14.s64 = 2424832;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,14996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 14996, ctx.r14.u32);
	// lis r14,-5375
	ctx.r14.s64 = -352256000;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,15000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15000, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,15008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15008, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,38656
	ctx.r14.u64 = ctx.r14.u64 | 38656;
	// stw r14,15012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15012, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r14,15020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15020, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,38400
	ctx.r14.u64 = ctx.r14.u64 | 38400;
	// stw r14,15024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15024, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,15032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15032, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,38912
	ctx.r14.u64 = ctx.r14.u64 | 38912;
	// stw r14,15036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15036, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,43605
	ctx.r14.u64 = ctx.r14.u64 | 43605;
	// stw r14,15044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15044, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,39168
	ctx.r14.u64 = ctx.r14.u64 | 39168;
	// stw r14,15048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15048, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,15052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15052, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,15056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15056, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,13568
	ctx.r14.u64 = ctx.r14.u64 | 13568;
	// stw r14,15060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15060, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,6
	ctx.r14.u64 = ctx.r14.u64 | 6;
	// stw r14,15064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15064, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,15068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15068, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,14592
	ctx.r14.u64 = ctx.r14.u64 | 14592;
	// stw r14,15072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15072, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,15076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15076, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,15080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15080, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,13056
	ctx.r14.u64 = ctx.r14.u64 | 13056;
	// stw r14,15084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15084, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,15092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15092, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,14080
	ctx.r14.u64 = ctx.r14.u64 | 14080;
	// stw r14,15096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15096, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r14,15104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15104, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,13826
	ctx.r14.u64 = ctx.r14.u64 | 13826;
	// stw r14,15108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15108, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,15112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15112, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r14,15116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15116, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,12803
	ctx.r14.u64 = ctx.r14.u64 | 12803;
	// stw r14,15120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15120, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,15124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15124, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,15128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15128, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,13315
	ctx.r14.u64 = ctx.r14.u64 | 13315;
	// stw r14,15132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15132, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,7
	ctx.r14.u64 = ctx.r14.u64 | 7;
	// stw r14,15136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15136, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,15140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15140, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,14338
	ctx.r14.u64 = ctx.r14.u64 | 14338;
	// stw r14,15144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15144, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,15148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15148, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,27648
	ctx.r14.u64 = ctx.r14.u64 | 27648;
	// stw r14,15152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15152, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,15156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15156, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,15160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15160, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,27648
	ctx.r14.u64 = ctx.r14.u64 | 27648;
	// stw r14,15164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15164, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,15168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15168, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,15172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15172, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,6912
	ctx.r14.u64 = ctx.r14.u64 | 6912;
	// stw r14,15176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15176, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,15180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15180, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,15184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15184, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,6912
	ctx.r14.u64 = ctx.r14.u64 | 6912;
	// stw r14,15188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15188, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,15192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15192, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,15196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15196, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,15200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15200, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,15204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15204, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,15208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15208, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,15212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15212, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,15216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15216, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,15220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15220, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// stw r30,15304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15304, ctx.r30.u32);
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r30,15316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15316, ctx.r30.u32);
	// stw r14,15224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15224, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r14,15228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15228, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,15232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15232, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,15236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15236, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,15240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15240, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,15244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15244, ctx.r14.u32);
	// lis r14,26
	ctx.r14.s64 = 1703936;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,15248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15248, ctx.r14.u32);
	// lis r14,-12029
	ctx.r14.s64 = -788332544;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,15252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15252, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,15256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15256, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,15260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15260, ctx.r14.u32);
	// lis r14,-12029
	ctx.r14.s64 = -788332544;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,15264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15264, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,15268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15268, ctx.r14.u32);
	// lis r14,26
	ctx.r14.s64 = 1703936;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,15272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15272, ctx.r14.u32);
	// lis r14,-12030
	ctx.r14.s64 = -788398080;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,15276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15276, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,15280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15280, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,15284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15284, ctx.r14.u32);
	// lis r14,-12030
	ctx.r14.s64 = -788398080;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,15288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15288, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,15292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15292, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,15296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15296, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,15104
	ctx.r14.u64 = ctx.r14.u64 | 15104;
	// stw r14,15300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15300, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,15308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15308, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,16128
	ctx.r14.u64 = ctx.r14.u64 | 16128;
	// stw r14,15312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15312, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r14,15320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15320, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,15874
	ctx.r14.u64 = ctx.r14.u64 | 15874;
	// stw r14,15324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15324, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,15328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15328, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r14,15332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15332, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// stw r30,15352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15352, ctx.r30.u32);
	// stw r30,15364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15364, ctx.r30.u32);
	// ori r14,r14,14852
	ctx.r14.u64 = ctx.r14.u64 | 14852;
	// stw r16,15376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15376, ctx.r16.u32);
	// stw r16,15388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15388, ctx.r16.u32);
	// stw r16,15400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15400, ctx.r16.u32);
	// stw r10,15412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15412, ctx.r10.u32);
	// stw r10,15424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15424, ctx.r10.u32);
	// stw r14,15336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15336, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// stw r10,15436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15436, ctx.r10.u32);
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r10,15448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15448, ctx.r10.u32);
	// stw r14,15340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15340, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,15344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15344, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,15364
	ctx.r14.u64 = ctx.r14.u64 | 15364;
	// stw r14,15348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15348, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,15356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15356, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,16386
	ctx.r14.u64 = ctx.r14.u64 | 16386;
	// stw r14,15360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15360, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,16105
	ctx.r14.u64 = ctx.r14.u64 | 16105;
	// stw r14,15368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15368, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,16642
	ctx.r14.u64 = ctx.r14.u64 | 16642;
	// stw r14,15372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15372, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,16105
	ctx.r14.u64 = ctx.r14.u64 | 16105;
	// stw r14,15380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15380, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,15620
	ctx.r14.u64 = ctx.r14.u64 | 15620;
	// stw r14,15384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15384, ctx.r14.u32);
	// lis r14,37
	ctx.r14.s64 = 2424832;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,15392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15392, ctx.r14.u32);
	// lis r14,-5375
	ctx.r14.s64 = -352256000;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,15396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15396, ctx.r14.u32);
	// lis r14,37
	ctx.r14.s64 = 2424832;
	// ori r14,r14,6912
	ctx.r14.u64 = ctx.r14.u64 | 6912;
	// stw r14,15404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15404, ctx.r14.u32);
	// lis r14,-5374
	ctx.r14.s64 = -352190464;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,15408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15408, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,34816
	ctx.r14.u64 = ctx.r14.u64 | 34816;
	// stw r14,15416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15416, ctx.r14.u32);
	// lis r14,-32511
	ctx.r14.s64 = -2130640896;
	// ori r14,r14,38656
	ctx.r14.u64 = ctx.r14.u64 | 38656;
	// stw r14,15420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15420, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,21879
	ctx.r14.u64 = ctx.r14.u64 | 21879;
	// stw r14,15428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15428, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,38400
	ctx.r14.u64 = ctx.r14.u64 | 38400;
	// stw r14,15432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15432, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,21760
	ctx.r14.u64 = ctx.r14.u64 | 21760;
	// stw r14,15440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15440, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,38912
	ctx.r14.u64 = ctx.r14.u64 | 38912;
	// stw r14,15444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15444, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,43605
	ctx.r14.u64 = ctx.r14.u64 | 43605;
	// stw r14,15452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15452, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,39168
	ctx.r14.u64 = ctx.r14.u64 | 39168;
	// stw r14,15456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 15456, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r14,2304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2304, ctx.r14.u32);
	// li r14,176
	ctx.r14.s64 = 176;
	// stw r14,2308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2308, ctx.r14.u32);
	// li r14,84
	ctx.r14.s64 = 84;
	// stw r14,2312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2312, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r31,2316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2316, ctx.r31.u32);
	// stw r6,2332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2332, ctx.r6.u32);
	// stw r31,2344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2344, ctx.r31.u32);
	// stw r31,2348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2348, ctx.r31.u32);
	// stw r14,2320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2320, ctx.r14.u32);
	// li r14,116
	ctx.r14.s64 = 116;
	// stw r6,2356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2356, ctx.r6.u32);
	// stw r17,2364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2364, ctx.r17.u32);
	// stw r18,2368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2368, ctx.r18.u32);
	// stw r19,2372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2372, ctx.r19.u32);
	// stw r14,2324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2324, ctx.r14.u32);
	// li r14,88
	ctx.r14.s64 = 88;
	// stw r20,2376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2376, ctx.r20.u32);
	// stw r21,2380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2380, ctx.r21.u32);
	// stw r22,2384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2384, ctx.r22.u32);
	// stw r23,2388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2388, ctx.r23.u32);
	// stw r14,2328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2328, ctx.r14.u32);
	// li r14,35
	ctx.r14.s64 = 35;
	// stw r24,2392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2392, ctx.r24.u32);
	// stw r25,2396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2396, ctx.r25.u32);
	// stw r26,2400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2400, ctx.r26.u32);
	// stw r27,2404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2404, ctx.r27.u32);
	// stw r14,2336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2336, ctx.r14.u32);
	// lis r14,-2
	ctx.r14.s64 = -131072;
	// stw r15,2408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2408, ctx.r15.u32);
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r7,2416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2416, ctx.r7.u32);
	// stw r3,2420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2420, ctx.r3.u32);
	// stw r31,2424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2424, ctx.r31.u32);
	// stw r31,2428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2428, ctx.r31.u32);
	// stw r31,2432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2432, ctx.r31.u32);
	// stw r14,2340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2340, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r31,2440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2440, ctx.r31.u32);
	// stw r5,2444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2444, ctx.r5.u32);
	// stw r5,2452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2452, ctx.r5.u32);
	// stw r31,2456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2456, ctx.r31.u32);
	// stw r14,2352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2352, ctx.r14.u32);
	// lis r14,30323
	ctx.r14.s64 = 1987248128;
	// stw r8,2488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2488, ctx.r8.u32);
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r31,2512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2512, ctx.r31.u32);
	// stw r14,2360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2360, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r14,2412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2412, ctx.r14.u32);
	// li r14,2081
	ctx.r14.s64 = 2081;
	// stw r14,2436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2436, ctx.r14.u32);
	// li r14,2
	ctx.r14.s64 = 2;
	// stw r14,2448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2448, ctx.r14.u32);
	// li r14,656
	ctx.r14.s64 = 656;
	// stw r14,2460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2460, ctx.r14.u32);
	// lis r14,16
	ctx.r14.s64 = 1048576;
	// ori r14,r14,20483
	ctx.r14.u64 = ctx.r14.u64 | 20483;
	// stw r14,2464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2464, ctx.r14.u32);
	// lis r14,32
	ctx.r14.s64 = 2097152;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,2468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2468, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,2472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2472, ctx.r14.u32);
	// li r14,4102
	ctx.r14.s64 = 4102;
	// stw r14,2476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2476, ctx.r14.u32);
	// lis r14,12293
	ctx.r14.s64 = 805634048;
	// ori r14,r14,8195
	ctx.r14.u64 = ctx.r14.u64 | 8195;
	// stw r14,2480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2480, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,2484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2484, ctx.r14.u32);
	// li r14,4101
	ctx.r14.s64 = 4101;
	// stw r14,2492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2492, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,2496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2496, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,2500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2500, ctx.r14.u32);
	// li r14,4102
	ctx.r14.s64 = 4102;
	// stw r14,2504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2504, ctx.r14.u32);
	// li r14,8704
	ctx.r14.s64 = 8704;
	// stw r14,2508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2508, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// stw r14,2516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2516, ctx.r14.u32);
	// li r14,3655
	ctx.r14.s64 = 3655;
	// stw r31,2524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2524, ctx.r31.u32);
	// stw r31,2536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2536, ctx.r31.u32);
	// stw r31,2544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2544, ctx.r31.u32);
	// stw r8,2560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2560, ctx.r8.u32);
	// stw r31,3256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3256, ctx.r31.u32);
	// stw r14,2520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2520, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// stw r5,3260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3260, ctx.r5.u32);
	// ori r14,r14,4096
	ctx.r14.u64 = ctx.r14.u64 | 4096;
	// stw r31,3264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3264, ctx.r31.u32);
	// stw r31,3268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3268, ctx.r31.u32);
	// stw r6,3272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3272, ctx.r6.u32);
	// stw r31,3276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3276, ctx.r31.u32);
	// stw r31,3284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3284, ctx.r31.u32);
	// stw r14,2528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2528, ctx.r14.u32);
	// li r14,1672
	ctx.r14.s64 = 1672;
	// stw r31,3288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3288, ctx.r31.u32);
	// stw r31,3292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3292, ctx.r31.u32);
	// stw r31,3296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3296, ctx.r31.u32);
	// stw r31,3300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3300, ctx.r31.u32);
	// stw r14,2532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2532, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// stw r31,3304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3304, ctx.r31.u32);
	// ori r14,r14,32830
	ctx.r14.u64 = ctx.r14.u64 | 32830;
	// stw r6,3312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3312, ctx.r6.u32);
	// stw r5,3324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3324, ctx.r5.u32);
	// stw r6,3328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3328, ctx.r6.u32);
	// stw r4,3348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3348, ctx.r4.u32);
	// stw r31,3356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3356, ctx.r31.u32);
	// stw r14,2540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2540, ctx.r14.u32);
	// lis r14,-15871
	ctx.r14.s64 = -1040121856;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,2548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2548, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,2552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2552, ctx.r14.u32);
	// lis r14,197
	ctx.r14.s64 = 12910592;
	// ori r14,r14,50432
	ctx.r14.u64 = ctx.r14.u64 | 50432;
	// stw r14,2556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2556, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3584
	ctx.r14.u64 = ctx.r14.u64 | 3584;
	// stw r14,3232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3232, ctx.r14.u32);
	// li r14,276
	ctx.r14.s64 = 276;
	// stw r14,3236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3236, ctx.r14.u32);
	// li r14,96
	ctx.r14.s64 = 96;
	// stw r14,3240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3240, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,3244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3244, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,3248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3248, ctx.r14.u32);
	// li r14,212
	ctx.r14.s64 = 212;
	// stw r14,3252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3252, ctx.r14.u32);
	// lis r14,8944
	ctx.r14.s64 = 586153984;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,3280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3280, ctx.r14.u32);
	// li r14,132
	ctx.r14.s64 = 132;
	// stw r14,3308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3308, ctx.r14.u32);
	// li r14,79
	ctx.r14.s64 = 79;
	// stw r14,3316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3316, ctx.r14.u32);
	// lis r14,-1
	ctx.r14.s64 = -65536;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,3320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3320, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,3332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3332, ctx.r14.u32);
	// li r14,72
	ctx.r14.s64 = 72;
	// stw r14,3336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3336, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,3340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3340, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r14,r14,15
	ctx.r14.u64 = ctx.r14.u64 | 15;
	// stw r14,3344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3344, ctx.r14.u32);
	// li r14,56
	ctx.r14.s64 = 56;
	// stw r14,3352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3352, ctx.r14.u32);
	// lis r14,21362
	ctx.r14.s64 = 1399980032;
	// ori r14,r14,25427
	ctx.r14.u64 = ctx.r14.u64 | 25427;
	// stw r14,3360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3360, ctx.r14.u32);
	// lis r14,24941
	ctx.r14.s64 = 1634533376;
	// ori r14,r14,28672
	ctx.r14.u64 = ctx.r14.u64 | 28672;
	// stw r14,3364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3364, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// stw r3,3372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3372, ctx.r3.u32);
	// stw r4,3376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3376, ctx.r4.u32);
	// stw r31,3380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3380, ctx.r31.u32);
	// stw r17,3388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3388, ctx.r17.u32);
	// stw r18,3392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3392, ctx.r18.u32);
	// stw r14,3368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3368, ctx.r14.u32);
	// lis r14,28787
	ctx.r14.s64 = 1886584832;
	// stw r19,3396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3396, ctx.r19.u32);
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r20,3400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3400, ctx.r20.u32);
	// stw r21,3404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3404, ctx.r21.u32);
	// stw r22,3408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3408, ctx.r22.u32);
	// stw r23,3412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3412, ctx.r23.u32);
	// stw r24,3416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3416, ctx.r24.u32);
	// stw r14,3384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3384, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// stw r25,3420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3420, ctx.r25.u32);
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r26,3424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3424, ctx.r26.u32);
	// stw r27,3428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3428, ctx.r27.u32);
	// stw r15,3432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3432, ctx.r15.u32);
	// stw r7,3440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3440, ctx.r7.u32);
	// stw r31,3452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3452, ctx.r31.u32);
	// stw r14,3436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3436, ctx.r14.u32);
	// lis r14,4098
	ctx.r14.s64 = 268566528;
	// stw r31,3456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3456, ctx.r31.u32);
	// ori r14,r14,1792
	ctx.r14.u64 = ctx.r14.u64 | 1792;
	// stw r31,3464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3464, ctx.r31.u32);
	// stw r5,3472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3472, ctx.r5.u32);
	// stw r31,3528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3528, ctx.r31.u32);
	// stw r9,3540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3540, ctx.r9.u32);
	// stw r9,3552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3552, ctx.r9.u32);
	// stw r14,3444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3444, ctx.r14.u32);
	// li r14,4
	ctx.r14.s64 = 4;
	// stw r14,3448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3448, ctx.r14.u32);
	// li r14,16648
	ctx.r14.s64 = 16648;
	// stw r14,3460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3460, ctx.r14.u32);
	// lis r14,255
	ctx.r14.s64 = 16711680;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,3468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3468, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,3476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3476, ctx.r14.u32);
	// li r14,12625
	ctx.r14.s64 = 12625;
	// stw r14,3480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3480, ctx.r14.u32);
	// li r14,12882
	ctx.r14.s64 = 12882;
	// stw r14,3484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3484, ctx.r14.u32);
	// li r14,13139
	ctx.r14.s64 = 13139;
	// stw r14,3488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3488, ctx.r14.u32);
	// li r14,13396
	ctx.r14.s64 = 13396;
	// stw r14,3492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3492, ctx.r14.u32);
	// li r14,13653
	ctx.r14.s64 = 13653;
	// stw r14,3496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3496, ctx.r14.u32);
	// li r14,13910
	ctx.r14.s64 = 13910;
	// stw r14,3500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3500, ctx.r14.u32);
	// li r14,14167
	ctx.r14.s64 = 14167;
	// stw r14,3504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3504, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// ori r14,r14,16386
	ctx.r14.u64 = ctx.r14.u64 | 16386;
	// stw r14,3508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3508, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,3512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3512, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,3516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3516, ctx.r14.u32);
	// li r14,8198
	ctx.r14.s64 = 8198;
	// stw r14,3520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3520, ctx.r14.u32);
	// li r14,8704
	ctx.r14.s64 = 8704;
	// stw r14,3524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3524, ctx.r14.u32);
	// lis r14,4344
	ctx.r14.s64 = 284688384;
	// ori r14,r14,4161
	ctx.r14.u64 = ctx.r14.u64 | 4161;
	// stw r14,3532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3532, ctx.r14.u32);
	// lis r14,7967
	ctx.r14.s64 = 522125312;
	// ori r14,r14,65087
	ctx.r14.u64 = ctx.r14.u64 | 65087;
	// stw r14,3536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3536, ctx.r14.u32);
	// lis r14,4344
	ctx.r14.s64 = 284688384;
	// ori r14,r14,4097
	ctx.r14.u64 = ctx.r14.u64 | 4097;
	// stw r14,3544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3544, ctx.r14.u32);
	// lis r14,7967
	ctx.r14.s64 = 522125312;
	// ori r14,r14,61951
	ctx.r14.u64 = ctx.r14.u64 | 61951;
	// stw r14,3548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3548, ctx.r14.u32);
	// lis r14,4344
	ctx.r14.s64 = 284688384;
	// ori r14,r14,97
	ctx.r14.u64 = ctx.r14.u64 | 97;
	// stw r9,3564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3564, ctx.r9.u32);
	// stw r9,3576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3576, ctx.r9.u32);
	// stw r31,2024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2024, ctx.r31.u32);
	// stw r5,2028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2028, ctx.r5.u32);
	// stw r31,2032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2032, ctx.r31.u32);
	// stw r14,3556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3556, ctx.r14.u32);
	// lis r14,7967
	ctx.r14.s64 = 522125312;
	// stw r31,2036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2036, ctx.r31.u32);
	// ori r14,r14,65087
	ctx.r14.u64 = ctx.r14.u64 | 65087;
	// stw r6,2040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2040, ctx.r6.u32);
	// stw r31,2044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2044, ctx.r31.u32);
	// stw r31,2056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2056, ctx.r31.u32);
	// stw r31,2060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2060, ctx.r31.u32);
	// stw r31,2064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2064, ctx.r31.u32);
	// stw r14,3560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3560, ctx.r14.u32);
	// lis r14,4344
	ctx.r14.s64 = 284688384;
	// stw r31,2068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2068, ctx.r31.u32);
	// ori r14,r14,33
	ctx.r14.u64 = ctx.r14.u64 | 33;
	// stw r31,2072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2072, ctx.r31.u32);
	// stw r6,2080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2080, ctx.r6.u32);
	// stw r5,2092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2092, ctx.r5.u32);
	// stw r6,2096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2096, ctx.r6.u32);
	// stw r4,2116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2116, ctx.r4.u32);
	// stw r14,3568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3568, ctx.r14.u32);
	// lis r14,7967
	ctx.r14.s64 = 522125312;
	// stw r31,2124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2124, ctx.r31.u32);
	// ori r14,r14,61951
	ctx.r14.u64 = ctx.r14.u64 | 61951;
	// stw r14,3572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3572, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// stw r14,3580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3580, ctx.r14.u32);
	// lis r14,26
	ctx.r14.s64 = 1703936;
	// ori r14,r14,6656
	ctx.r14.u64 = ctx.r14.u64 | 6656;
	// stw r14,3584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3584, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// stw r14,3588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3588, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,3592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3592, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,3596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3596, ctx.r14.u32);
	// lis r14,-12032
	ctx.r14.s64 = -788529152;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,3600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3600, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3584
	ctx.r14.u64 = ctx.r14.u64 | 3584;
	// stw r14,2000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2000, ctx.r14.u32);
	// li r14,248
	ctx.r14.s64 = 248;
	// stw r14,2004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2004, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,2008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2008, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,2012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2012, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,2016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2016, ctx.r14.u32);
	// li r14,212
	ctx.r14.s64 = 212;
	// stw r14,2020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2020, ctx.r14.u32);
	// lis r14,8944
	ctx.r14.s64 = 586153984;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,2048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2048, ctx.r14.u32);
	// lis r14,16256
	ctx.r14.s64 = 1065353216;
	// stw r14,2052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2052, ctx.r14.u32);
	// li r14,132
	ctx.r14.s64 = 132;
	// stw r14,2076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2076, ctx.r14.u32);
	// li r14,79
	ctx.r14.s64 = 79;
	// stw r14,2084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2084, ctx.r14.u32);
	// lis r14,-1
	ctx.r14.s64 = -65536;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,2088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2088, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,2100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2100, ctx.r14.u32);
	// li r14,72
	ctx.r14.s64 = 72;
	// stw r14,2104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2104, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,2108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2108, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r14,r14,15
	ctx.r14.u64 = ctx.r14.u64 | 15;
	// stw r14,2112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2112, ctx.r14.u32);
	// li r14,56
	ctx.r14.s64 = 56;
	// stw r14,2120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2120, ctx.r14.u32);
	// lis r14,21362
	ctx.r14.s64 = 1399980032;
	// stw r3,2140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2140, ctx.r3.u32);
	// stw r4,2144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2144, ctx.r4.u32);
	// ori r14,r14,25427
	ctx.r14.u64 = ctx.r14.u64 | 25427;
	// stw r31,2148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2148, ctx.r31.u32);
	// stw r17,2156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2156, ctx.r17.u32);
	// stw r18,2160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2160, ctx.r18.u32);
	// stw r19,2164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2164, ctx.r19.u32);
	// stw r20,2168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2168, ctx.r20.u32);
	// stw r14,2128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2128, ctx.r14.u32);
	// lis r14,24941
	ctx.r14.s64 = 1634533376;
	// stw r21,2172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2172, ctx.r21.u32);
	// ori r14,r14,28672
	ctx.r14.u64 = ctx.r14.u64 | 28672;
	// stw r22,2176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2176, ctx.r22.u32);
	// stw r23,2180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2180, ctx.r23.u32);
	// stw r24,2184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2184, ctx.r24.u32);
	// stw r25,2188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2188, ctx.r25.u32);
	// stw r26,2192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2192, ctx.r26.u32);
	// stw r14,2132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2132, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// stw r27,2196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2196, ctx.r27.u32);
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// stw r15,2200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2200, ctx.r15.u32);
	// stw r7,2208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2208, ctx.r7.u32);
	// stw r31,2220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2220, ctx.r31.u32);
	// stw r31,2224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2224, ctx.r31.u32);
	// stw r31,2232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2232, ctx.r31.u32);
	// stw r14,2136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2136, ctx.r14.u32);
	// lis r14,28787
	ctx.r14.s64 = 1886584832;
	// stw r3,2236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2236, ctx.r3.u32);
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r5,2240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2240, ctx.r5.u32);
	// stw r31,2268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2268, ctx.r31.u32);
	// stw r11,2276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2276, ctx.r11.u32);
	// stw r9,2280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2280, ctx.r9.u32);
	// stw r31,2588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2588, ctx.r31.u32);
	// stw r14,2152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2152, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r14,2204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2204, ctx.r14.u32);
	// lis r14,4098
	ctx.r14.s64 = 268566528;
	// stw r14,2212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2212, ctx.r14.u32);
	// li r14,4
	ctx.r14.s64 = 4;
	// stw r14,2216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2216, ctx.r14.u32);
	// li r14,2081
	ctx.r14.s64 = 2081;
	// stw r14,2228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2228, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,2244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2244, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,4098
	ctx.r14.u64 = ctx.r14.u64 | 4098;
	// stw r14,2248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2248, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,2252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2252, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,2256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2256, ctx.r14.u32);
	// li r14,4099
	ctx.r14.s64 = 4099;
	// stw r14,2260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2260, ctx.r14.u32);
	// li r14,8704
	ctx.r14.s64 = 8704;
	// stw r14,2264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2264, ctx.r14.u32);
	// lis r14,4344
	ctx.r14.s64 = 284688384;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,2272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2272, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,2284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2284, ctx.r14.u32);
	// lis r14,1024
	ctx.r14.s64 = 67108864;
	// ori r14,r14,27648
	ctx.r14.u64 = ctx.r14.u64 | 27648;
	// stw r14,2288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2288, ctx.r14.u32);
	// lis r14,-32768
	ctx.r14.s64 = -2147483648;
	// ori r14,r14,65280
	ctx.r14.u64 = ctx.r14.u64 | 65280;
	// stw r14,2292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2292, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r14,2576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2576, ctx.r14.u32);
	// li r14,176
	ctx.r14.s64 = 176;
	// stw r14,2580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2580, ctx.r14.u32);
	// li r14,84
	ctx.r14.s64 = 84;
	// stw r14,2584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2584, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,2592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2592, ctx.r14.u32);
	// li r14,116
	ctx.r14.s64 = 116;
	// stw r14,2596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2596, ctx.r14.u32);
	// li r14,88
	ctx.r14.s64 = 88;
	// stw r6,2604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2604, ctx.r6.u32);
	// stw r31,2616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2616, ctx.r31.u32);
	// stw r31,2620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2620, ctx.r31.u32);
	// stw r6,2628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2628, ctx.r6.u32);
	// stw r14,2600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2600, ctx.r14.u32);
	// li r14,35
	ctx.r14.s64 = 35;
	// stw r17,2636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2636, ctx.r17.u32);
	// stw r18,2640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2640, ctx.r18.u32);
	// stw r19,2644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2644, ctx.r19.u32);
	// stw r20,2648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2648, ctx.r20.u32);
	// stw r14,2608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2608, ctx.r14.u32);
	// lis r14,-2
	ctx.r14.s64 = -131072;
	// stw r21,2652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2652, ctx.r21.u32);
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r22,2656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2656, ctx.r22.u32);
	// stw r23,2660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2660, ctx.r23.u32);
	// stw r24,2664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2664, ctx.r24.u32);
	// stw r25,2668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2668, ctx.r25.u32);
	// stw r26,2672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2672, ctx.r26.u32);
	// stw r14,2612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2612, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r27,2676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2676, ctx.r27.u32);
	// stw r15,2680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2680, ctx.r15.u32);
	// stw r7,2688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2688, ctx.r7.u32);
	// stw r3,2692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2692, ctx.r3.u32);
	// stw r14,2624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2624, ctx.r14.u32);
	// lis r14,30323
	ctx.r14.s64 = 1987248128;
	// stw r31,2696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2696, ctx.r31.u32);
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r31,2700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2700, ctx.r31.u32);
	// stw r31,2704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2704, ctx.r31.u32);
	// stw r31,2712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2712, ctx.r31.u32);
	// stw r5,2716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2716, ctx.r5.u32);
	// stw r5,2724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2724, ctx.r5.u32);
	// stw r14,2632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2632, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// stw r31,2728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2728, ctx.r31.u32);
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r8,2760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2760, ctx.r8.u32);
	// stw r31,2784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2784, ctx.r31.u32);
	// stw r31,2796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2796, ctx.r31.u32);
	// stw r14,2684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2684, ctx.r14.u32);
	// li r14,2081
	ctx.r14.s64 = 2081;
	// stw r14,2708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2708, ctx.r14.u32);
	// li r14,2
	ctx.r14.s64 = 2;
	// stw r14,2720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2720, ctx.r14.u32);
	// li r14,656
	ctx.r14.s64 = 656;
	// stw r14,2732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2732, ctx.r14.u32);
	// lis r14,16
	ctx.r14.s64 = 1048576;
	// ori r14,r14,20483
	ctx.r14.u64 = ctx.r14.u64 | 20483;
	// stw r14,2736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2736, ctx.r14.u32);
	// lis r14,32
	ctx.r14.s64 = 2097152;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,2740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2740, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,2744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2744, ctx.r14.u32);
	// li r14,4102
	ctx.r14.s64 = 4102;
	// stw r14,2748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2748, ctx.r14.u32);
	// lis r14,12293
	ctx.r14.s64 = 805634048;
	// ori r14,r14,8195
	ctx.r14.u64 = ctx.r14.u64 | 8195;
	// stw r14,2752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2752, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,2756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2756, ctx.r14.u32);
	// li r14,4101
	ctx.r14.s64 = 4101;
	// stw r14,2764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2764, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,2768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2768, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,2772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2772, ctx.r14.u32);
	// li r14,4102
	ctx.r14.s64 = 4102;
	// stw r14,2776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2776, ctx.r14.u32);
	// li r14,8704
	ctx.r14.s64 = 8704;
	// stw r14,2780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2780, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// stw r14,2788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2788, ctx.r14.u32);
	// li r14,3655
	ctx.r14.s64 = 3655;
	// stw r14,2792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2792, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// ori r14,r14,4096
	ctx.r14.u64 = ctx.r14.u64 | 4096;
	// stw r14,2800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2800, ctx.r14.u32);
	// li r14,1672
	ctx.r14.s64 = 1672;
	// stw r31,2808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2808, ctx.r31.u32);
	// stw r31,2816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2816, ctx.r31.u32);
	// stw r8,2832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2832, ctx.r8.u32);
	// stw r31,10280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10280, ctx.r31.u32);
	// stw r14,2804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2804, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// stw r5,10284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10284, ctx.r5.u32);
	// ori r14,r14,32830
	ctx.r14.u64 = ctx.r14.u64 | 32830;
	// stw r31,10288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10288, ctx.r31.u32);
	// stw r31,10292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10292, ctx.r31.u32);
	// stw r6,10296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10296, ctx.r6.u32);
	// stw r31,10300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10300, ctx.r31.u32);
	// stw r31,10316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10316, ctx.r31.u32);
	// stw r14,2812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2812, ctx.r14.u32);
	// lis r14,-15871
	ctx.r14.s64 = -1040121856;
	// stw r31,10320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10320, ctx.r31.u32);
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r31,10324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10324, ctx.r31.u32);
	// stw r31,10328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10328, ctx.r31.u32);
	// stw r6,10336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10336, ctx.r6.u32);
	// stw r5,10348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10348, ctx.r5.u32);
	// stw r6,10352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10352, ctx.r6.u32);
	// stw r14,2820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2820, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// stw r4,10372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10372, ctx.r4.u32);
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r31,10380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10380, ctx.r31.u32);
	// stw r14,2824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2824, ctx.r14.u32);
	// lis r14,197
	ctx.r14.s64 = 12910592;
	// ori r14,r14,50432
	ctx.r14.u64 = ctx.r14.u64 | 50432;
	// stw r14,2828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 2828, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r14,10256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10256, ctx.r14.u32);
	// li r14,340
	ctx.r14.s64 = 340;
	// stw r14,10260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10260, ctx.r14.u32);
	// li r14,192
	ctx.r14.s64 = 192;
	// stw r14,10264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10264, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,10268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10268, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,10272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10272, ctx.r14.u32);
	// li r14,224
	ctx.r14.s64 = 224;
	// stw r14,10276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10276, ctx.r14.u32);
	// lis r14,4848
	ctx.r14.s64 = 317718528;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,10304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10304, ctx.r14.u32);
	// lis r14,-16320
	ctx.r14.s64 = -1069547520;
	// stw r14,10308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10308, ctx.r14.u32);
	// lis r14,-16512
	ctx.r14.s64 = -1082130432;
	// stw r14,10312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10312, ctx.r14.u32);
	// li r14,144
	ctx.r14.s64 = 144;
	// stw r14,10332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10332, ctx.r14.u32);
	// li r14,91
	ctx.r14.s64 = 91;
	// stw r14,10340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10340, ctx.r14.u32);
	// lis r14,-2
	ctx.r14.s64 = -131072;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,10344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10344, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,10356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10356, ctx.r14.u32);
	// li r14,84
	ctx.r14.s64 = 84;
	// stw r14,10360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10360, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,10364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10364, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,10368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10368, ctx.r14.u32);
	// li r14,68
	ctx.r14.s64 = 68;
	// stw r14,10376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10376, ctx.r14.u32);
	// lis r14,29285
	ctx.r14.s64 = 1919221760;
	// ori r14,r14,26451
	ctx.r14.u64 = ctx.r14.u64 | 26451;
	// stw r14,10384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10384, ctx.r14.u32);
	// lis r14,26721
	ctx.r14.s64 = 1751187456;
	// ori r14,r14,25711
	ctx.r14.u64 = ctx.r14.u64 | 25711;
	// stw r14,10388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10388, ctx.r14.u32);
	// lis r14,30541
	ctx.r14.s64 = 2001534976;
	// ori r14,r14,24944
	ctx.r14.u64 = ctx.r14.u64 | 24944;
	// stw r14,10392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10392, ctx.r14.u32);
	// lis r14,21353
	ctx.r14.s64 = 1399390208;
	// ori r14,r14,31333
	ctx.r14.u64 = ctx.r14.u64 | 31333;
	// stw r7,10400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10400, ctx.r7.u32);
	// stw r3,10408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10408, ctx.r3.u32);
	// stw r4,10412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10412, ctx.r4.u32);
	// stw r31,10416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10416, ctx.r31.u32);
	// stw r17,10424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10424, ctx.r17.u32);
	// stw r14,10396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10396, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r18,10428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10428, ctx.r18.u32);
	// stw r19,10432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10432, ctx.r19.u32);
	// stw r20,10436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10436, ctx.r20.u32);
	// stw r21,10440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10440, ctx.r21.u32);
	// stw r14,10404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10404, ctx.r14.u32);
	// lis r14,30323
	ctx.r14.s64 = 1987248128;
	// stw r22,10444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10444, ctx.r22.u32);
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r23,10448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10448, ctx.r23.u32);
	// stw r24,10452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10452, ctx.r24.u32);
	// stw r25,10456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10456, ctx.r25.u32);
	// stw r26,10460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10460, ctx.r26.u32);
	// stw r27,10464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10464, ctx.r27.u32);
	// stw r14,10420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10420, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// stw r15,10468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10468, ctx.r15.u32);
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r7,10476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10476, ctx.r7.u32);
	// stw r31,10484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10484, ctx.r31.u32);
	// stw r31,10488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10488, ctx.r31.u32);
	// stw r31,10492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10492, ctx.r31.u32);
	// stw r31,10500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10500, ctx.r31.u32);
	// stw r14,10472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10472, ctx.r14.u32);
	// lis r14,113
	ctx.r14.s64 = 7405568;
	// stw r5,10504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10504, ctx.r5.u32);
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r31,10516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10516, ctx.r31.u32);
	// stw r14,10480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10480, ctx.r14.u32);
	// li r14,16648
	ctx.r14.s64 = 16648;
	// stw r14,10496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10496, ctx.r14.u32);
	// li r14,2
	ctx.r14.s64 = 2;
	// stw r14,10508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10508, ctx.r14.u32);
	// li r14,8
	ctx.r14.s64 = 8;
	// stw r14,10512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10512, ctx.r14.u32);
	// li r14,656
	ctx.r14.s64 = 656;
	// stw r14,10520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10520, ctx.r14.u32);
	// lis r14,16
	ctx.r14.s64 = 1048576;
	// ori r14,r14,20483
	ctx.r14.u64 = ctx.r14.u64 | 20483;
	// stw r14,10524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10524, ctx.r14.u32);
	// lis r14,48
	ctx.r14.s64 = 3145728;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,10528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10528, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,10532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10532, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,12625
	ctx.r14.u64 = ctx.r14.u64 | 12625;
	// stw r14,10536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10536, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,12882
	ctx.r14.u64 = ctx.r14.u64 | 12882;
	// stw r14,10540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10540, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r14,r14,13139
	ctx.r14.u64 = ctx.r14.u64 | 13139;
	// stw r14,10544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10544, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,13396
	ctx.r14.u64 = ctx.r14.u64 | 13396;
	// stw r14,10548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10548, ctx.r14.u32);
	// lis r14,5
	ctx.r14.s64 = 327680;
	// ori r14,r14,13653
	ctx.r14.u64 = ctx.r14.u64 | 13653;
	// stw r14,10552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10552, ctx.r14.u32);
	// lis r14,6
	ctx.r14.s64 = 393216;
	// ori r14,r14,13910
	ctx.r14.u64 = ctx.r14.u64 | 13910;
	// stw r14,10556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10556, ctx.r14.u32);
	// lis r14,7
	ctx.r14.s64 = 458752;
	// ori r14,r14,14167
	ctx.r14.u64 = ctx.r14.u64 | 14167;
	// stw r14,10560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10560, ctx.r14.u32);
	// li r14,4110
	ctx.r14.s64 = 4110;
	// stw r14,10564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10564, ctx.r14.u32);
	// li r14,4111
	ctx.r14.s64 = 4111;
	// stw r14,10568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10568, ctx.r14.u32);
	// li r14,4104
	ctx.r14.s64 = 4104;
	// stw r14,10572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10572, ctx.r14.u32);
	// li r14,4105
	ctx.r14.s64 = 4105;
	// stw r14,10576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10576, ctx.r14.u32);
	// li r14,4106
	ctx.r14.s64 = 4106;
	// ld r28,96(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// stw r8,10604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10604, ctx.r8.u32);
	// stw r31,10640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10640, ctx.r31.u32);
	// stw r31,10652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10652, ctx.r31.u32);
	// stw r31,10660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10660, ctx.r31.u32);
	// stw r14,10580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10580, ctx.r14.u32);
	// li r14,4107
	ctx.r14.s64 = 4107;
	// stw r8,10664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10664, ctx.r8.u32);
	// stw r28,10696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10696, ctx.r28.u32);
	// stw r29,10700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10700, ctx.r29.u32);
	// stw r28,10708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10708, ctx.r28.u32);
	// stw r14,10584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10584, ctx.r14.u32);
	// li r14,4108
	ctx.r14.s64 = 4108;
	// stw r29,10712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10712, ctx.r29.u32);
	// stw r28,10720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10720, ctx.r28.u32);
	// stw r29,10724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10724, ctx.r29.u32);
	// stw r28,10732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10732, ctx.r28.u32);
	// stw r14,10588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10588, ctx.r14.u32);
	// li r14,4109
	ctx.r14.s64 = 4109;
	// stw r29,10736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10736, ctx.r29.u32);
	// stw r14,10592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10592, ctx.r14.u32);
	// lis r14,12293
	ctx.r14.s64 = 805634048;
	// ori r14,r14,8195
	ctx.r14.u64 = ctx.r14.u64 | 8195;
	// stw r14,10596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10596, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,10600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10600, ctx.r14.u32);
	// li r14,4101
	ctx.r14.s64 = 4101;
	// stw r14,10608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10608, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,10612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10612, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,10616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10616, ctx.r14.u32);
	// li r14,24582
	ctx.r14.s64 = 24582;
	// stw r14,10620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10620, ctx.r14.u32);
	// lis r14,16396
	ctx.r14.s64 = 1074528256;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,10624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10624, ctx.r14.u32);
	// lis r14,8704
	ctx.r14.s64 = 570425344;
	// stw r14,10628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10628, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// ori r14,r14,4096
	ctx.r14.u64 = ctx.r14.u64 | 4096;
	// stw r14,10632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10632, ctx.r14.u32);
	// li r14,3655
	ctx.r14.s64 = 3655;
	// stw r14,10636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10636, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// stw r14,10644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10644, ctx.r14.u32);
	// li r14,2696
	ctx.r14.s64 = 2696;
	// stw r14,10648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10648, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,32830
	ctx.r14.u64 = ctx.r14.u64 | 32830;
	// stw r14,10656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10656, ctx.r14.u32);
	// lis r14,19472
	ctx.r14.s64 = 1276116992;
	// stw r14,10668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10668, ctx.r14.u32);
	// li r14,108
	ctx.r14.s64 = 108;
	// stw r14,10672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10672, ctx.r14.u32);
	// lis r14,-15872
	ctx.r14.s64 = -1040187392;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,10676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10676, ctx.r14.u32);
	// lis r14,-14327
	ctx.r14.s64 = -938934272;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,10680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10680, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,28081
	ctx.r14.u64 = ctx.r14.u64 | 28081;
	// stw r14,10684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10684, ctx.r14.u32);
	// lis r14,-21760
	ctx.r14.s64 = -1426063360;
	// ori r14,r14,65281
	ctx.r14.u64 = ctx.r14.u64 | 65281;
	// stw r14,10688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10688, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49154
	ctx.r14.u64 = ctx.r14.u64 | 49154;
	// stw r14,10692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10692, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49155
	ctx.r14.u64 = ctx.r14.u64 | 49155;
	// stw r14,10704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10704, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49156
	ctx.r14.u64 = ctx.r14.u64 | 49156;
	// stw r14,10716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10716, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49157
	ctx.r14.u64 = ctx.r14.u64 | 49157;
	// stw r14,10728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10728, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49158
	ctx.r14.u64 = ctx.r14.u64 | 49158;
	// stw r28,10744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10744, ctx.r28.u32);
	// stw r29,10748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10748, ctx.r29.u32);
	// stw r28,10756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10756, ctx.r28.u32);
	// stw r29,10760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10760, ctx.r29.u32);
	// stw r31,3640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3640, ctx.r31.u32);
	// stw r14,10740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10740, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// stw r5,3644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3644, ctx.r5.u32);
	// ori r14,r14,49159
	ctx.r14.u64 = ctx.r14.u64 | 49159;
	// stw r31,3648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3648, ctx.r31.u32);
	// stw r31,3652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3652, ctx.r31.u32);
	// stw r6,3656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3656, ctx.r6.u32);
	// stw r31,3660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3660, ctx.r31.u32);
	// stw r31,3676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3676, ctx.r31.u32);
	// stw r14,10752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10752, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// stw r31,3680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3680, ctx.r31.u32);
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r31,3684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3684, ctx.r31.u32);
	// stw r31,3688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3688, ctx.r31.u32);
	// stw r6,3696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3696, ctx.r6.u32);
	// stw r5,3708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3708, ctx.r5.u32);
	// stw r6,3712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3712, ctx.r6.u32);
	// stw r14,10764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10764, ctx.r14.u32);
	// lis r14,196
	ctx.r14.s64 = 12845056;
	// stw r4,3732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3732, ctx.r4.u32);
	// ori r14,r14,50176
	ctx.r14.u64 = ctx.r14.u64 | 50176;
	// stw r31,3740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3740, ctx.r31.u32);
	// stw r14,10768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10768, ctx.r14.u32);
	// lis r14,-15871
	ctx.r14.s64 = -1040121856;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,10772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10772, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r14,10776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10776, ctx.r14.u32);
	// lis r14,199
	ctx.r14.s64 = 13041664;
	// ori r14,r14,50944
	ctx.r14.u64 = ctx.r14.u64 | 50944;
	// stw r14,10780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10780, ctx.r14.u32);
	// lis r14,-15871
	ctx.r14.s64 = -1040121856;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,10784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10784, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r14,3616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3616, ctx.r14.u32);
	// li r14,340
	ctx.r14.s64 = 340;
	// stw r14,3620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3620, ctx.r14.u32);
	// li r14,192
	ctx.r14.s64 = 192;
	// stw r14,3624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3624, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,3628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3628, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,3632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3632, ctx.r14.u32);
	// li r14,224
	ctx.r14.s64 = 224;
	// stw r14,3636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3636, ctx.r14.u32);
	// lis r14,4848
	ctx.r14.s64 = 317718528;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,3664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3664, ctx.r14.u32);
	// lis r14,-16320
	ctx.r14.s64 = -1069547520;
	// stw r14,3668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3668, ctx.r14.u32);
	// lis r14,-16512
	ctx.r14.s64 = -1082130432;
	// stw r14,3672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3672, ctx.r14.u32);
	// li r14,144
	ctx.r14.s64 = 144;
	// stw r14,3692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3692, ctx.r14.u32);
	// li r14,91
	ctx.r14.s64 = 91;
	// stw r14,3700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3700, ctx.r14.u32);
	// lis r14,-2
	ctx.r14.s64 = -131072;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,3704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3704, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,3716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3716, ctx.r14.u32);
	// li r14,84
	ctx.r14.s64 = 84;
	// stw r14,3720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3720, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,3724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3724, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,3728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3728, ctx.r14.u32);
	// li r14,68
	ctx.r14.s64 = 68;
	// stw r14,3736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3736, ctx.r14.u32);
	// lis r14,29285
	ctx.r14.s64 = 1919221760;
	// ori r14,r14,26451
	ctx.r14.u64 = ctx.r14.u64 | 26451;
	// stw r7,3760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3760, ctx.r7.u32);
	// stw r3,3768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3768, ctx.r3.u32);
	// stw r4,3772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3772, ctx.r4.u32);
	// stw r31,3776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3776, ctx.r31.u32);
	// stw r17,3784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3784, ctx.r17.u32);
	// stw r14,3744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3744, ctx.r14.u32);
	// lis r14,26721
	ctx.r14.s64 = 1751187456;
	// stw r18,3788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3788, ctx.r18.u32);
	// ori r14,r14,25711
	ctx.r14.u64 = ctx.r14.u64 | 25711;
	// stw r19,3792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3792, ctx.r19.u32);
	// stw r20,3796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3796, ctx.r20.u32);
	// stw r21,3800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3800, ctx.r21.u32);
	// stw r22,3804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3804, ctx.r22.u32);
	// stw r23,3808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3808, ctx.r23.u32);
	// stw r14,3748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3748, ctx.r14.u32);
	// lis r14,30541
	ctx.r14.s64 = 2001534976;
	// stw r24,3812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3812, ctx.r24.u32);
	// ori r14,r14,24944
	ctx.r14.u64 = ctx.r14.u64 | 24944;
	// stw r25,3816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3816, ctx.r25.u32);
	// stw r26,3820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3820, ctx.r26.u32);
	// stw r27,3824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3824, ctx.r27.u32);
	// stw r15,3828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3828, ctx.r15.u32);
	// stw r7,3836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3836, ctx.r7.u32);
	// stw r14,3752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3752, ctx.r14.u32);
	// lis r14,21353
	ctx.r14.s64 = 1399390208;
	// stw r31,3844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3844, ctx.r31.u32);
	// ori r14,r14,31333
	ctx.r14.u64 = ctx.r14.u64 | 31333;
	// stw r31,3848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3848, ctx.r31.u32);
	// stw r31,3852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3852, ctx.r31.u32);
	// stw r31,3860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3860, ctx.r31.u32);
	// stw r5,3864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3864, ctx.r5.u32);
	// stw r31,3876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3876, ctx.r31.u32);
	// stw r14,3756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3756, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r14,3764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3764, ctx.r14.u32);
	// lis r14,30323
	ctx.r14.s64 = 1987248128;
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r14,3780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3780, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r14,3832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3832, ctx.r14.u32);
	// lis r14,113
	ctx.r14.s64 = 7405568;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,3840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3840, ctx.r14.u32);
	// li r14,16648
	ctx.r14.s64 = 16648;
	// stw r14,3856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3856, ctx.r14.u32);
	// li r14,2
	ctx.r14.s64 = 2;
	// stw r14,3868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3868, ctx.r14.u32);
	// li r14,8
	ctx.r14.s64 = 8;
	// stw r14,3872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3872, ctx.r14.u32);
	// li r14,656
	ctx.r14.s64 = 656;
	// stw r14,3880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3880, ctx.r14.u32);
	// lis r14,16
	ctx.r14.s64 = 1048576;
	// ori r14,r14,20483
	ctx.r14.u64 = ctx.r14.u64 | 20483;
	// stw r14,3884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3884, ctx.r14.u32);
	// lis r14,48
	ctx.r14.s64 = 3145728;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,3888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3888, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,3892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3892, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,12625
	ctx.r14.u64 = ctx.r14.u64 | 12625;
	// stw r14,3896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3896, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,12882
	ctx.r14.u64 = ctx.r14.u64 | 12882;
	// stw r14,3900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3900, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r14,r14,13139
	ctx.r14.u64 = ctx.r14.u64 | 13139;
	// stw r14,3904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3904, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,13396
	ctx.r14.u64 = ctx.r14.u64 | 13396;
	// stw r14,3908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3908, ctx.r14.u32);
	// lis r14,5
	ctx.r14.s64 = 327680;
	// ori r14,r14,13653
	ctx.r14.u64 = ctx.r14.u64 | 13653;
	// stw r14,3912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3912, ctx.r14.u32);
	// lis r14,6
	ctx.r14.s64 = 393216;
	// ori r14,r14,13910
	ctx.r14.u64 = ctx.r14.u64 | 13910;
	// stw r14,3916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3916, ctx.r14.u32);
	// lis r14,7
	ctx.r14.s64 = 458752;
	// ori r14,r14,14167
	ctx.r14.u64 = ctx.r14.u64 | 14167;
	// stw r14,3920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3920, ctx.r14.u32);
	// li r14,4110
	ctx.r14.s64 = 4110;
	// stw r8,3964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3964, ctx.r8.u32);
	// stw r31,4000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4000, ctx.r31.u32);
	// stw r31,4012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4012, ctx.r31.u32);
	// stw r31,4020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4020, ctx.r31.u32);
	// stw r14,3924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3924, ctx.r14.u32);
	// li r14,4111
	ctx.r14.s64 = 4111;
	// stw r8,4024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4024, ctx.r8.u32);
	// stw r28,4056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4056, ctx.r28.u32);
	// stw r29,4060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4060, ctx.r29.u32);
	// stw r28,4068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4068, ctx.r28.u32);
	// stw r14,3928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3928, ctx.r14.u32);
	// li r14,4104
	ctx.r14.s64 = 4104;
	// stw r29,4072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4072, ctx.r29.u32);
	// stw r14,3932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3932, ctx.r14.u32);
	// li r14,4105
	ctx.r14.s64 = 4105;
	// stw r14,3936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3936, ctx.r14.u32);
	// li r14,4106
	ctx.r14.s64 = 4106;
	// stw r14,3940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3940, ctx.r14.u32);
	// li r14,4107
	ctx.r14.s64 = 4107;
	// stw r14,3944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3944, ctx.r14.u32);
	// li r14,4108
	ctx.r14.s64 = 4108;
	// stw r14,3948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3948, ctx.r14.u32);
	// li r14,4109
	ctx.r14.s64 = 4109;
	// stw r14,3952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3952, ctx.r14.u32);
	// lis r14,12293
	ctx.r14.s64 = 805634048;
	// ori r14,r14,8195
	ctx.r14.u64 = ctx.r14.u64 | 8195;
	// stw r14,3956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3956, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,3960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3960, ctx.r14.u32);
	// li r14,4101
	ctx.r14.s64 = 4101;
	// stw r14,3968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3968, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,3972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3972, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,3976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3976, ctx.r14.u32);
	// li r14,24582
	ctx.r14.s64 = 24582;
	// stw r14,3980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3980, ctx.r14.u32);
	// lis r14,16396
	ctx.r14.s64 = 1074528256;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,3984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3984, ctx.r14.u32);
	// lis r14,8704
	ctx.r14.s64 = 570425344;
	// stw r14,3988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3988, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// ori r14,r14,4096
	ctx.r14.u64 = ctx.r14.u64 | 4096;
	// stw r14,3992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3992, ctx.r14.u32);
	// li r14,4040
	ctx.r14.s64 = 4040;
	// stw r14,3996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 3996, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// stw r14,4004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4004, ctx.r14.u32);
	// li r14,2696
	ctx.r14.s64 = 2696;
	// stw r14,4008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4008, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,32830
	ctx.r14.u64 = ctx.r14.u64 | 32830;
	// stw r14,4016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4016, ctx.r14.u32);
	// lis r14,19472
	ctx.r14.s64 = 1276116992;
	// stw r14,4028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4028, ctx.r14.u32);
	// li r14,108
	ctx.r14.s64 = 108;
	// stw r14,4032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4032, ctx.r14.u32);
	// lis r14,-15872
	ctx.r14.s64 = -1040187392;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,4036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4036, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,4040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4040, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,29105
	ctx.r14.u64 = ctx.r14.u64 | 29105;
	// stw r14,4044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4044, ctx.r14.u32);
	// lis r14,-21760
	ctx.r14.s64 = -1426063360;
	// ori r14,r14,65281
	ctx.r14.u64 = ctx.r14.u64 | 65281;
	// stw r14,4048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4048, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49154
	ctx.r14.u64 = ctx.r14.u64 | 49154;
	// stw r14,4052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4052, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49155
	ctx.r14.u64 = ctx.r14.u64 | 49155;
	// stw r14,4064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4064, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49156
	ctx.r14.u64 = ctx.r14.u64 | 49156;
	// stw r14,4076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4076, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// stw r28,4080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4080, ctx.r28.u32);
	// stw r29,4084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4084, ctx.r29.u32);
	// ori r14,r14,49157
	ctx.r14.u64 = ctx.r14.u64 | 49157;
	// stw r28,4092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4092, ctx.r28.u32);
	// stw r29,4096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4096, ctx.r29.u32);
	// stw r28,4104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4104, ctx.r28.u32);
	// stw r29,4108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4108, ctx.r29.u32);
	// stw r28,4116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4116, ctx.r28.u32);
	// stw r14,4088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4088, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// stw r29,4120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4120, ctx.r29.u32);
	// ori r14,r14,49158
	ctx.r14.u64 = ctx.r14.u64 | 49158;
	// stw r31,5592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5592, ctx.r31.u32);
	// stw r5,5596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5596, ctx.r5.u32);
	// stw r31,5600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5600, ctx.r31.u32);
	// stw r31,5604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5604, ctx.r31.u32);
	// stw r6,5608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5608, ctx.r6.u32);
	// stw r14,4100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4100, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// stw r31,5612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5612, ctx.r31.u32);
	// ori r14,r14,49159
	ctx.r14.u64 = ctx.r14.u64 | 49159;
	// stw r31,5620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5620, ctx.r31.u32);
	// stw r31,5628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5628, ctx.r31.u32);
	// stw r31,5632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5632, ctx.r31.u32);
	// stw r31,5636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5636, ctx.r31.u32);
	// stw r31,5640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5640, ctx.r31.u32);
	// stw r14,4112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4112, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// stw r6,5648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5648, ctx.r6.u32);
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r6,5664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5664, ctx.r6.u32);
	// stw r14,4124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4124, ctx.r14.u32);
	// lis r14,196
	ctx.r14.s64 = 12845056;
	// ori r14,r14,50176
	ctx.r14.u64 = ctx.r14.u64 | 50176;
	// stw r14,4128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4128, ctx.r14.u32);
	// lis r14,-15871
	ctx.r14.s64 = -1040121856;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,4132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4132, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r14,4136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4136, ctx.r14.u32);
	// lis r14,24
	ctx.r14.s64 = 1572864;
	// ori r14,r14,6144
	ctx.r14.u64 = ctx.r14.u64 | 6144;
	// stw r14,4140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4140, ctx.r14.u32);
	// lis r14,-15871
	ctx.r14.s64 = -1040121856;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,4144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4144, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3584
	ctx.r14.u64 = ctx.r14.u64 | 3584;
	// stw r14,5568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5568, ctx.r14.u32);
	// li r14,368
	ctx.r14.s64 = 368;
	// stw r14,5572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5572, ctx.r14.u32);
	// li r14,192
	ctx.r14.s64 = 192;
	// stw r14,5576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5576, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,5580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5580, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,5584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5584, ctx.r14.u32);
	// li r14,304
	ctx.r14.s64 = 304;
	// stw r14,5588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5588, ctx.r14.u32);
	// lis r14,8944
	ctx.r14.s64 = 586153984;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,5616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5616, ctx.r14.u32);
	// lis r14,16256
	ctx.r14.s64 = 1065353216;
	// stw r14,5624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5624, ctx.r14.u32);
	// li r14,224
	ctx.r14.s64 = 224;
	// stw r14,5644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5644, ctx.r14.u32);
	// li r14,171
	ctx.r14.s64 = 171;
	// stw r14,5652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5652, ctx.r14.u32);
	// lis r14,-1
	ctx.r14.s64 = -65536;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,5656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5656, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r14,5660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5660, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,5668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5668, ctx.r14.u32);
	// li r14,164
	ctx.r14.s64 = 164;
	// stw r14,5672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5672, ctx.r14.u32);
	// li r14,88
	ctx.r14.s64 = 88;
	// stw r14,5676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5676, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// stw r4,5684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5684, ctx.r4.u32);
	// stw r31,5692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5692, ctx.r31.u32);
	// ori r14,r14,20
	ctx.r14.u64 = ctx.r14.u64 | 20;
	// stw r4,5704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5704, ctx.r4.u32);
	// stw r31,5712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5712, ctx.r31.u32);
	// stw r4,5724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5724, ctx.r4.u32);
	// stw r31,5732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5732, ctx.r31.u32);
	// stw r4,5752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5752, ctx.r4.u32);
	// stw r14,5680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5680, ctx.r14.u32);
	// li r14,96
	ctx.r14.s64 = 96;
	// stw r31,5756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5756, ctx.r31.u32);
	// stw r3,5776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5776, ctx.r3.u32);
	// stw r4,5780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5780, ctx.r4.u32);
	// stw r31,5784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5784, ctx.r31.u32);
	// stw r14,5688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5688, ctx.r14.u32);
	// li r14,112
	ctx.r14.s64 = 112;
	// stw r31,5808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5808, ctx.r31.u32);
	// stw r17,5816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5816, ctx.r17.u32);
	// stw r18,5820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5820, ctx.r18.u32);
	// stw r19,5824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5824, ctx.r19.u32);
	// stw r14,5696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5696, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// stw r20,5828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5828, ctx.r20.u32);
	// ori r14,r14,10
	ctx.r14.u64 = ctx.r14.u64 | 10;
	// stw r21,5832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5832, ctx.r21.u32);
	// stw r22,5836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5836, ctx.r22.u32);
	// stw r23,5840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5840, ctx.r23.u32);
	// stw r24,5844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5844, ctx.r24.u32);
	// stw r25,5848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5848, ctx.r25.u32);
	// stw r14,5700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5700, ctx.r14.u32);
	// li r14,124
	ctx.r14.s64 = 124;
	// stw r14,5708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5708, ctx.r14.u32);
	// li r14,140
	ctx.r14.s64 = 140;
	// stw r14,5716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5716, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,22
	ctx.r14.u64 = ctx.r14.u64 | 22;
	// stw r14,5720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5720, ctx.r14.u32);
	// li r14,148
	ctx.r14.s64 = 148;
	// stw r14,5728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5728, ctx.r14.u32);
	// lis r14,28518
	ctx.r14.s64 = 1868955648;
	// ori r14,r14,26227
	ctx.r14.u64 = ctx.r14.u64 | 26227;
	// stw r14,5736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5736, ctx.r14.u32);
	// lis r14,25972
	ctx.r14.s64 = 1702100992;
	// ori r14,r14,22528
	ctx.r14.u64 = ctx.r14.u64 | 22528;
	// stw r14,5740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5740, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,5744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5744, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,5748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5748, ctx.r14.u32);
	// lis r14,29537
	ctx.r14.s64 = 1935736832;
	// ori r14,r14,28016
	ctx.r14.u64 = ctx.r14.u64 | 28016;
	// stw r14,5760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5760, ctx.r14.u32);
	// lis r14,18273
	ctx.r14.s64 = 1197539328;
	// ori r14,r14,30067
	ctx.r14.u64 = ctx.r14.u64 | 30067;
	// stw r14,5764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5764, ctx.r14.u32);
	// lis r14,29440
	ctx.r14.s64 = 1929379840;
	// ori r14,r14,43947
	ctx.r14.u64 = ctx.r14.u64 | 43947;
	// stw r14,5768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5768, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// stw r14,5772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5772, ctx.r14.u32);
	// lis r14,30565
	ctx.r14.s64 = 2003107840;
	// ori r14,r14,26983
	ctx.r14.u64 = ctx.r14.u64 | 26983;
	// stw r14,5788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5788, ctx.r14.u32);
	// lis r14,26740
	ctx.r14.s64 = 1752432640;
	// ori r14,r14,171
	ctx.r14.u64 = ctx.r14.u64 | 171;
	// stw r14,5792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5792, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,5796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5796, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,5800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5800, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// stw r14,5804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5804, ctx.r14.u32);
	// lis r14,28787
	ctx.r14.s64 = 1886584832;
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r14,5812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5812, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// stw r26,5852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5852, ctx.r26.u32);
	// stw r27,5856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5856, ctx.r27.u32);
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r15,5860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5860, ctx.r15.u32);
	// stw r7,5868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5868, ctx.r7.u32);
	// stw r31,5880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5880, ctx.r31.u32);
	// stw r31,5884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5884, ctx.r31.u32);
	// stw r31,5892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5892, ctx.r31.u32);
	// stw r14,5864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5864, ctx.r14.u32);
	// lis r14,4096
	ctx.r14.s64 = 268435456;
	// stw r5,5900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5900, ctx.r5.u32);
	// ori r14,r14,1792
	ctx.r14.u64 = ctx.r14.u64 | 1792;
	// stw r11,5988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5988, ctx.r11.u32);
	// stw r9,5992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5992, ctx.r9.u32);
	// stw r11,6000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6000, ctx.r11.u32);
	// stw r9,6004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6004, ctx.r9.u32);
	// stw r14,5872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5872, ctx.r14.u32);
	// li r14,4
	ctx.r14.s64 = 4;
	// stw r14,5876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5876, ctx.r14.u32);
	// li r14,16648
	ctx.r14.s64 = 16648;
	// stw r14,5888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5888, ctx.r14.u32);
	// lis r14,255
	ctx.r14.s64 = 16711680;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,5896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5896, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,5904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5904, ctx.r14.u32);
	// li r14,12625
	ctx.r14.s64 = 12625;
	// stw r14,5908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5908, ctx.r14.u32);
	// li r14,12882
	ctx.r14.s64 = 12882;
	// stw r14,5912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5912, ctx.r14.u32);
	// li r14,13139
	ctx.r14.s64 = 13139;
	// stw r14,5916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5916, ctx.r14.u32);
	// li r14,13396
	ctx.r14.s64 = 13396;
	// stw r14,5920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5920, ctx.r14.u32);
	// li r14,13653
	ctx.r14.s64 = 13653;
	// stw r14,5924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5924, ctx.r14.u32);
	// li r14,13910
	ctx.r14.s64 = 13910;
	// stw r14,5928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5928, ctx.r14.u32);
	// li r14,14167
	ctx.r14.s64 = 14167;
	// stw r14,5932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5932, ctx.r14.u32);
	// lis r14,1360
	ctx.r14.s64 = 89128960;
	// ori r14,r14,24578
	ctx.r14.u64 = ctx.r14.u64 | 24578;
	// stw r14,5936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5936, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,5940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5940, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,5944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5944, ctx.r14.u32);
	// li r14,24584
	ctx.r14.s64 = 24584;
	// stw r14,5948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5948, ctx.r14.u32);
	// lis r14,8206
	ctx.r14.s64 = 537788416;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,5952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5952, ctx.r14.u32);
	// lis r14,8704
	ctx.r14.s64 = 570425344;
	// stw r14,5956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5956, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// stw r14,5960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5960, ctx.r14.u32);
	// lis r14,172
	ctx.r14.s64 = 11272192;
	// ori r14,r14,44032
	ctx.r14.u64 = ctx.r14.u64 | 44032;
	// stw r14,5964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5964, ctx.r14.u32);
	// lis r14,-32767
	ctx.r14.s64 = -2147418112;
	// ori r14,r14,5120
	ctx.r14.u64 = ctx.r14.u64 | 5120;
	// stw r14,5968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5968, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,5972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5972, ctx.r14.u32);
	// lis r14,172
	ctx.r14.s64 = 11272192;
	// ori r14,r14,44032
	ctx.r14.u64 = ctx.r14.u64 | 44032;
	// stw r14,5976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5976, ctx.r14.u32);
	// lis r14,-32768
	ctx.r14.s64 = -2147483648;
	// ori r14,r14,5120
	ctx.r14.u64 = ctx.r14.u64 | 5120;
	// stw r14,5980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5980, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// ori r14,r14,12321
	ctx.r14.u64 = ctx.r14.u64 | 12321;
	// stw r14,5984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5984, ctx.r14.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// ori r14,r14,4129
	ctx.r14.u64 = ctx.r14.u64 | 4129;
	// stw r14,5996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5996, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// ori r14,r14,8193
	ctx.r14.u64 = ctx.r14.u64 | 8193;
	// stw r14,6008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6008, ctx.r14.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// stw r11,6012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6012, ctx.r11.u32);
	// stw r9,6016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6016, ctx.r9.u32);
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r11,6024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6024, ctx.r11.u32);
	// stw r9,6028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6028, ctx.r9.u32);
	// stw r30,6032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6032, ctx.r30.u32);
	// stw r31,6036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6036, ctx.r31.u32);
	// stw r10,6044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6044, ctx.r10.u32);
	// stw r14,6020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6020, ctx.r14.u32);
	// lis r14,-16382
	ctx.r14.s64 = -1073610752;
	// stw r31,6048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6048, ctx.r31.u32);
	// stw r16,6056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6056, ctx.r16.u32);
	// stw r10,6068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6068, ctx.r10.u32);
	// stw r31,9720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9720, ctx.r31.u32);
	// stw r14,6040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6040, ctx.r14.u32);
	// lis r14,-16381
	ctx.r14.s64 = -1073545216;
	// stw r5,9724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9724, ctx.r5.u32);
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,6052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6052, ctx.r14.u32);
	// lis r14,188
	ctx.r14.s64 = 12320768;
	// ori r14,r14,45702
	ctx.r14.u64 = ctx.r14.u64 | 45702;
	// stw r14,6060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6060, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,512
	ctx.r14.u64 = ctx.r14.u64 | 512;
	// stw r14,6064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6064, ctx.r14.u32);
	// lis r14,188
	ctx.r14.s64 = 12320768;
	// ori r14,r14,28507
	ctx.r14.u64 = ctx.r14.u64 | 28507;
	// stw r14,6072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6072, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,512
	ctx.r14.u64 = ctx.r14.u64 | 512;
	// stw r14,6076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6076, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,6080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6080, ctx.r14.u32);
	// lis r14,25
	ctx.r14.s64 = 1638400;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,6084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6084, ctx.r14.u32);
	// lis r14,-28416
	ctx.r14.s64 = -1862270976;
	// ori r14,r14,5887
	ctx.r14.u64 = ctx.r14.u64 | 5887;
	// stw r14,6088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6088, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,6092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6092, ctx.r14.u32);
	// lis r14,25
	ctx.r14.s64 = 1638400;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,6096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6096, ctx.r14.u32);
	// lis r14,-28415
	ctx.r14.s64 = -1862205440;
	// ori r14,r14,5887
	ctx.r14.u64 = ctx.r14.u64 | 5887;
	// stw r14,6100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6100, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,6104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6104, ctx.r14.u32);
	// lis r14,196
	ctx.r14.s64 = 12845056;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,6108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6108, ctx.r14.u32);
	// lis r14,-28415
	ctx.r14.s64 = -1862205440;
	// ori r14,r14,5887
	ctx.r14.u64 = ctx.r14.u64 | 5887;
	// stw r14,6112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6112, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,6116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6116, ctx.r14.u32);
	// lis r14,196
	ctx.r14.s64 = 12845056;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,6120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6120, ctx.r14.u32);
	// lis r14,-28416
	ctx.r14.s64 = -1862270976;
	// ori r14,r14,5887
	ctx.r14.u64 = ctx.r14.u64 | 5887;
	// stw r14,6124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6124, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3584
	ctx.r14.u64 = ctx.r14.u64 | 3584;
	// stw r14,9696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9696, ctx.r14.u32);
	// li r14,368
	ctx.r14.s64 = 368;
	// stw r14,9700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9700, ctx.r14.u32);
	// li r14,192
	ctx.r14.s64 = 192;
	// stw r14,9704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9704, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,9708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9708, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,9712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9712, ctx.r14.u32);
	// li r14,304
	ctx.r14.s64 = 304;
	// stw r14,9716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9716, ctx.r14.u32);
	// lis r14,8944
	ctx.r14.s64 = 586153984;
	// stw r31,9728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9728, ctx.r31.u32);
	// stw r31,9732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9732, ctx.r31.u32);
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r6,9736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9736, ctx.r6.u32);
	// stw r31,9740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9740, ctx.r31.u32);
	// stw r31,9748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9748, ctx.r31.u32);
	// stw r31,9756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9756, ctx.r31.u32);
	// stw r31,9760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9760, ctx.r31.u32);
	// stw r14,9744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9744, ctx.r14.u32);
	// lis r14,16256
	ctx.r14.s64 = 1065353216;
	// stw r31,9764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9764, ctx.r31.u32);
	// stw r31,9768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9768, ctx.r31.u32);
	// stw r6,9776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9776, ctx.r6.u32);
	// stw r6,9792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9792, ctx.r6.u32);
	// stw r14,9752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9752, ctx.r14.u32);
	// li r14,224
	ctx.r14.s64 = 224;
	// stw r4,9812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9812, ctx.r4.u32);
	// stw r31,9820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9820, ctx.r31.u32);
	// stw r4,9832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9832, ctx.r4.u32);
	// stw r31,9840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9840, ctx.r31.u32);
	// stw r14,9772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9772, ctx.r14.u32);
	// li r14,171
	ctx.r14.s64 = 171;
	// stw r4,9852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9852, ctx.r4.u32);
	// stw r31,9860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9860, ctx.r31.u32);
	// stw r4,9880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9880, ctx.r4.u32);
	// stw r31,9884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9884, ctx.r31.u32);
	// stw r14,9780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9780, ctx.r14.u32);
	// lis r14,-1
	ctx.r14.s64 = -65536;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,9784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9784, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r14,9788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9788, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,9796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9796, ctx.r14.u32);
	// li r14,164
	ctx.r14.s64 = 164;
	// stw r14,9800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9800, ctx.r14.u32);
	// li r14,88
	ctx.r14.s64 = 88;
	// stw r14,9804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9804, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,21
	ctx.r14.u64 = ctx.r14.u64 | 21;
	// stw r14,9808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9808, ctx.r14.u32);
	// li r14,96
	ctx.r14.s64 = 96;
	// stw r14,9816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9816, ctx.r14.u32);
	// li r14,112
	ctx.r14.s64 = 112;
	// stw r14,9824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9824, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r14,r14,10
	ctx.r14.u64 = ctx.r14.u64 | 10;
	// stw r14,9828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9828, ctx.r14.u32);
	// li r14,124
	ctx.r14.s64 = 124;
	// stw r14,9836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9836, ctx.r14.u32);
	// li r14,140
	ctx.r14.s64 = 140;
	// stw r14,9844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9844, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,22
	ctx.r14.u64 = ctx.r14.u64 | 22;
	// stw r14,9848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9848, ctx.r14.u32);
	// li r14,148
	ctx.r14.s64 = 148;
	// stw r14,9856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9856, ctx.r14.u32);
	// lis r14,28518
	ctx.r14.s64 = 1868955648;
	// ori r14,r14,26227
	ctx.r14.u64 = ctx.r14.u64 | 26227;
	// stw r14,9864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9864, ctx.r14.u32);
	// lis r14,25972
	ctx.r14.s64 = 1702100992;
	// ori r14,r14,22784
	ctx.r14.u64 = ctx.r14.u64 | 22784;
	// stw r14,9868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9868, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,9872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9872, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,9876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9876, ctx.r14.u32);
	// lis r14,29537
	ctx.r14.s64 = 1935736832;
	// ori r14,r14,28016
	ctx.r14.u64 = ctx.r14.u64 | 28016;
	// stw r14,9888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9888, ctx.r14.u32);
	// lis r14,18273
	ctx.r14.s64 = 1197539328;
	// ori r14,r14,30067
	ctx.r14.u64 = ctx.r14.u64 | 30067;
	// stw r14,9892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9892, ctx.r14.u32);
	// lis r14,29440
	ctx.r14.s64 = 1929379840;
	// ori r14,r14,43947
	ctx.r14.u64 = ctx.r14.u64 | 43947;
	// stw r14,9896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9896, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// stw r14,9900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9900, ctx.r14.u32);
	// lis r14,30565
	ctx.r14.s64 = 2003107840;
	// stw r3,9904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9904, ctx.r3.u32);
	// ori r14,r14,26983
	ctx.r14.u64 = ctx.r14.u64 | 26983;
	// stw r4,9908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9908, ctx.r4.u32);
	// stw r31,9912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9912, ctx.r31.u32);
	// stw r31,9936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9936, ctx.r31.u32);
	// stw r17,9944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9944, ctx.r17.u32);
	// stw r18,9948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9948, ctx.r18.u32);
	// stw r14,9916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9916, ctx.r14.u32);
	// lis r14,26740
	ctx.r14.s64 = 1752432640;
	// stw r19,9952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9952, ctx.r19.u32);
	// ori r14,r14,171
	ctx.r14.u64 = ctx.r14.u64 | 171;
	// stw r20,9956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9956, ctx.r20.u32);
	// stw r21,9960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9960, ctx.r21.u32);
	// stw r22,9964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9964, ctx.r22.u32);
	// stw r23,9968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9968, ctx.r23.u32);
	// stw r24,9972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9972, ctx.r24.u32);
	// stw r14,9920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9920, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// stw r25,9976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9976, ctx.r25.u32);
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r26,9980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9980, ctx.r26.u32);
	// stw r27,9984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9984, ctx.r27.u32);
	// stw r15,9988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9988, ctx.r15.u32);
	// stw r7,9996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9996, ctx.r7.u32);
	// stw r31,10008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10008, ctx.r31.u32);
	// stw r14,9924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9924, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// stw r31,10012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10012, ctx.r31.u32);
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r31,10020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10020, ctx.r31.u32);
	// stw r5,10028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10028, ctx.r5.u32);
	// stw r14,9928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9928, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// stw r14,9932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9932, ctx.r14.u32);
	// lis r14,28787
	ctx.r14.s64 = 1886584832;
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r14,9940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9940, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r14,9992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 9992, ctx.r14.u32);
	// lis r14,4096
	ctx.r14.s64 = 268435456;
	// ori r14,r14,1792
	ctx.r14.u64 = ctx.r14.u64 | 1792;
	// stw r14,10000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10000, ctx.r14.u32);
	// li r14,4
	ctx.r14.s64 = 4;
	// stw r14,10004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10004, ctx.r14.u32);
	// li r14,16648
	ctx.r14.s64 = 16648;
	// stw r14,10016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10016, ctx.r14.u32);
	// lis r14,255
	ctx.r14.s64 = 16711680;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,10024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10024, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,10032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10032, ctx.r14.u32);
	// li r14,12625
	ctx.r14.s64 = 12625;
	// stw r14,10036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10036, ctx.r14.u32);
	// li r14,12882
	ctx.r14.s64 = 12882;
	// stw r14,10040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10040, ctx.r14.u32);
	// li r14,13139
	ctx.r14.s64 = 13139;
	// stw r14,10044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10044, ctx.r14.u32);
	// li r14,13396
	ctx.r14.s64 = 13396;
	// stw r14,10048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10048, ctx.r14.u32);
	// li r14,13653
	ctx.r14.s64 = 13653;
	// stw r14,10052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10052, ctx.r14.u32);
	// li r14,13910
	ctx.r14.s64 = 13910;
	// stw r14,10056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10056, ctx.r14.u32);
	// li r14,14167
	ctx.r14.s64 = 14167;
	// stw r14,10060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10060, ctx.r14.u32);
	// lis r14,1360
	ctx.r14.s64 = 89128960;
	// ori r14,r14,24578
	ctx.r14.u64 = ctx.r14.u64 | 24578;
	// stw r14,10064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10064, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,10068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10068, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,10072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10072, ctx.r14.u32);
	// li r14,24584
	ctx.r14.s64 = 24584;
	// stw r14,10076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10076, ctx.r14.u32);
	// lis r14,8206
	ctx.r14.s64 = 537788416;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,10080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10080, ctx.r14.u32);
	// lis r14,8704
	ctx.r14.s64 = 570425344;
	// stw r14,10084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10084, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// stw r11,10116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10116, ctx.r11.u32);
	// stw r9,10120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10120, ctx.r9.u32);
	// stw r11,10128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10128, ctx.r11.u32);
	// stw r9,10132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10132, ctx.r9.u32);
	// stw r14,10088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10088, ctx.r14.u32);
	// lis r14,172
	ctx.r14.s64 = 11272192;
	// stw r11,10140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10140, ctx.r11.u32);
	// ori r14,r14,44032
	ctx.r14.u64 = ctx.r14.u64 | 44032;
	// stw r9,10144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10144, ctx.r9.u32);
	// stw r11,10152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10152, ctx.r11.u32);
	// stw r9,10156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10156, ctx.r9.u32);
	// stw r30,10160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10160, ctx.r30.u32);
	// stw r31,10164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10164, ctx.r31.u32);
	// stw r14,10092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10092, ctx.r14.u32);
	// lis r14,-32767
	ctx.r14.s64 = -2147418112;
	// stw r10,10172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10172, ctx.r10.u32);
	// ori r14,r14,5376
	ctx.r14.u64 = ctx.r14.u64 | 5376;
	// stw r31,10176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10176, ctx.r31.u32);
	// stw r16,10184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10184, ctx.r16.u32);
	// stw r10,10196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10196, ctx.r10.u32);
	// stw r14,10096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10096, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,10100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10100, ctx.r14.u32);
	// lis r14,172
	ctx.r14.s64 = 11272192;
	// ori r14,r14,44032
	ctx.r14.u64 = ctx.r14.u64 | 44032;
	// stw r14,10104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10104, ctx.r14.u32);
	// lis r14,-32768
	ctx.r14.s64 = -2147483648;
	// ori r14,r14,5376
	ctx.r14.u64 = ctx.r14.u64 | 5376;
	// stw r14,10108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10108, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// ori r14,r14,12321
	ctx.r14.u64 = ctx.r14.u64 | 12321;
	// stw r14,10112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10112, ctx.r14.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// ori r14,r14,4129
	ctx.r14.u64 = ctx.r14.u64 | 4129;
	// stw r14,10124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10124, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// ori r14,r14,8193
	ctx.r14.u64 = ctx.r14.u64 | 8193;
	// stw r14,10136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10136, ctx.r14.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,10148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10148, ctx.r14.u32);
	// lis r14,-16382
	ctx.r14.s64 = -1073610752;
	// stw r14,10168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10168, ctx.r14.u32);
	// lis r14,-16381
	ctx.r14.s64 = -1073545216;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,10180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10180, ctx.r14.u32);
	// lis r14,188
	ctx.r14.s64 = 12320768;
	// ori r14,r14,45702
	ctx.r14.u64 = ctx.r14.u64 | 45702;
	// stw r14,10188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10188, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,512
	ctx.r14.u64 = ctx.r14.u64 | 512;
	// stw r14,10192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10192, ctx.r14.u32);
	// lis r14,188
	ctx.r14.s64 = 12320768;
	// ori r14,r14,28507
	ctx.r14.u64 = ctx.r14.u64 | 28507;
	// stw r14,10200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10200, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,512
	ctx.r14.u64 = ctx.r14.u64 | 512;
	// stw r14,10204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10204, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,10208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10208, ctx.r14.u32);
	// lis r14,25
	ctx.r14.s64 = 1638400;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,10212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10212, ctx.r14.u32);
	// lis r14,-28416
	ctx.r14.s64 = -1862270976;
	// ori r14,r14,5887
	ctx.r14.u64 = ctx.r14.u64 | 5887;
	// stw r14,10216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10216, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,10220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10220, ctx.r14.u32);
	// lis r14,25
	ctx.r14.s64 = 1638400;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,10224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10224, ctx.r14.u32);
	// lis r14,-28415
	ctx.r14.s64 = -1862205440;
	// ori r14,r14,5887
	ctx.r14.u64 = ctx.r14.u64 | 5887;
	// stw r14,10228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10228, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,10232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10232, ctx.r14.u32);
	// lis r14,196
	ctx.r14.s64 = 12845056;
	// stw r31,10824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10824, ctx.r31.u32);
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r5,10828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10828, ctx.r5.u32);
	// stw r31,10832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10832, ctx.r31.u32);
	// stw r31,10836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10836, ctx.r31.u32);
	// stw r6,10840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10840, ctx.r6.u32);
	// stw r31,10844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10844, ctx.r31.u32);
	// stw r14,10236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10236, ctx.r14.u32);
	// lis r14,-28415
	ctx.r14.s64 = -1862205440;
	// stw r31,10868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10868, ctx.r31.u32);
	// ori r14,r14,5887
	ctx.r14.u64 = ctx.r14.u64 | 5887;
	// stw r31,10872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10872, ctx.r31.u32);
	// stw r6,10880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10880, ctx.r6.u32);
	// stw r5,10892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10892, ctx.r5.u32);
	// stw r6,10896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10896, ctx.r6.u32);
	// stw r4,10916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10916, ctx.r4.u32);
	// stw r14,10240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10240, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// stw r31,10924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10924, ctx.r31.u32);
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,10244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10244, ctx.r14.u32);
	// lis r14,196
	ctx.r14.s64 = 12845056;
	// ori r14,r14,45164
	ctx.r14.u64 = ctx.r14.u64 | 45164;
	// stw r14,10248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10248, ctx.r14.u32);
	// lis r14,-28416
	ctx.r14.s64 = -1862270976;
	// ori r14,r14,5887
	ctx.r14.u64 = ctx.r14.u64 | 5887;
	// stw r14,10252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10252, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r14,10800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10800, ctx.r14.u32);
	// li r14,348
	ctx.r14.s64 = 348;
	// stw r14,10804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10804, ctx.r14.u32);
	// li r14,240
	ctx.r14.s64 = 240;
	// stw r14,10808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10808, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,10812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10812, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,10816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10816, ctx.r14.u32);
	// li r14,224
	ctx.r14.s64 = 224;
	// stw r14,10820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10820, ctx.r14.u32);
	// lis r14,4848
	ctx.r14.s64 = 317718528;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,10848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10848, ctx.r14.u32);
	// lis r14,-16160
	ctx.r14.s64 = -1059061760;
	// stw r14,10852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10852, ctx.r14.u32);
	// lis r14,-16512
	ctx.r14.s64 = -1082130432;
	// stw r14,10856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10856, ctx.r14.u32);
	// lis r14,-16320
	ctx.r14.s64 = -1069547520;
	// stw r14,10860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10860, ctx.r14.u32);
	// lis r14,-16224
	ctx.r14.s64 = -1063256064;
	// stw r14,10864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10864, ctx.r14.u32);
	// li r14,144
	ctx.r14.s64 = 144;
	// stw r14,10876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10876, ctx.r14.u32);
	// li r14,91
	ctx.r14.s64 = 91;
	// stw r14,10884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10884, ctx.r14.u32);
	// lis r14,-2
	ctx.r14.s64 = -131072;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,10888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10888, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,10900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10900, ctx.r14.u32);
	// li r14,84
	ctx.r14.s64 = 84;
	// stw r14,10904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10904, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,10908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10908, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,10912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10912, ctx.r14.u32);
	// li r14,68
	ctx.r14.s64 = 68;
	// stw r14,10920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10920, ctx.r14.u32);
	// lis r14,29285
	ctx.r14.s64 = 1919221760;
	// ori r14,r14,26451
	ctx.r14.u64 = ctx.r14.u64 | 26451;
	// stw r14,10928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10928, ctx.r14.u32);
	// lis r14,26721
	ctx.r14.s64 = 1751187456;
	// ori r14,r14,25711
	ctx.r14.u64 = ctx.r14.u64 | 25711;
	// stw r14,10932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10932, ctx.r14.u32);
	// lis r14,30541
	ctx.r14.s64 = 2001534976;
	// ori r14,r14,24944
	ctx.r14.u64 = ctx.r14.u64 | 24944;
	// stw r14,10936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10936, ctx.r14.u32);
	// lis r14,21353
	ctx.r14.s64 = 1399390208;
	// ori r14,r14,31333
	ctx.r14.u64 = ctx.r14.u64 | 31333;
	// stw r7,10944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10944, ctx.r7.u32);
	// stw r3,10952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10952, ctx.r3.u32);
	// stw r4,10956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10956, ctx.r4.u32);
	// stw r31,10960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10960, ctx.r31.u32);
	// stw r17,10968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10968, ctx.r17.u32);
	// stw r14,10940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10940, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r18,10972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10972, ctx.r18.u32);
	// stw r19,10976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10976, ctx.r19.u32);
	// stw r20,10980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10980, ctx.r20.u32);
	// stw r21,10984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10984, ctx.r21.u32);
	// stw r14,10948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10948, ctx.r14.u32);
	// lis r14,30323
	ctx.r14.s64 = 1987248128;
	// stw r22,10988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10988, ctx.r22.u32);
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r23,10992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10992, ctx.r23.u32);
	// stw r24,10996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10996, ctx.r24.u32);
	// stw r25,11000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11000, ctx.r25.u32);
	// stw r26,11004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11004, ctx.r26.u32);
	// stw r27,11008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11008, ctx.r27.u32);
	// stw r14,10964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 10964, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// stw r15,11012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11012, ctx.r15.u32);
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r7,11020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11020, ctx.r7.u32);
	// stw r31,11028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11028, ctx.r31.u32);
	// stw r31,11032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11032, ctx.r31.u32);
	// stw r31,11036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11036, ctx.r31.u32);
	// stw r31,11044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11044, ctx.r31.u32);
	// stw r14,11016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11016, ctx.r14.u32);
	// lis r14,113
	ctx.r14.s64 = 7405568;
	// stw r5,11048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11048, ctx.r5.u32);
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r31,11060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11060, ctx.r31.u32);
	// stw r14,11024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11024, ctx.r14.u32);
	// li r14,16648
	ctx.r14.s64 = 16648;
	// stw r14,11040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11040, ctx.r14.u32);
	// li r14,2
	ctx.r14.s64 = 2;
	// stw r14,11052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11052, ctx.r14.u32);
	// li r14,10
	ctx.r14.s64 = 10;
	// stw r14,11056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11056, ctx.r14.u32);
	// li r14,656
	ctx.r14.s64 = 656;
	// stw r14,11064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11064, ctx.r14.u32);
	// lis r14,16
	ctx.r14.s64 = 1048576;
	// ori r14,r14,20484
	ctx.r14.u64 = ctx.r14.u64 | 20484;
	// stw r14,11068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11068, ctx.r14.u32);
	// lis r14,32
	ctx.r14.s64 = 2097152;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,11072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11072, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,11076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11076, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,12625
	ctx.r14.u64 = ctx.r14.u64 | 12625;
	// stw r14,11080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11080, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,12882
	ctx.r14.u64 = ctx.r14.u64 | 12882;
	// stw r14,11084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11084, ctx.r14.u32);
	// lis r14,5
	ctx.r14.s64 = 327680;
	// ori r14,r14,13139
	ctx.r14.u64 = ctx.r14.u64 | 13139;
	// stw r14,11088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11088, ctx.r14.u32);
	// lis r14,6
	ctx.r14.s64 = 393216;
	// ori r14,r14,13396
	ctx.r14.u64 = ctx.r14.u64 | 13396;
	// stw r14,11092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11092, ctx.r14.u32);
	// lis r14,7
	ctx.r14.s64 = 458752;
	// ori r14,r14,13653
	ctx.r14.u64 = ctx.r14.u64 | 13653;
	// stw r14,11096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11096, ctx.r14.u32);
	// lis r14,8
	ctx.r14.s64 = 524288;
	// ori r14,r14,13910
	ctx.r14.u64 = ctx.r14.u64 | 13910;
	// stw r14,11100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11100, ctx.r14.u32);
	// lis r14,9
	ctx.r14.s64 = 589824;
	// ori r14,r14,14167
	ctx.r14.u64 = ctx.r14.u64 | 14167;
	// stw r14,11104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11104, ctx.r14.u32);
	// li r14,14
	ctx.r14.s64 = 14;
	// stw r14,11108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11108, ctx.r14.u32);
	// li r14,4112
	ctx.r14.s64 = 4112;
	// stw r14,11112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11112, ctx.r14.u32);
	// li r14,15
	ctx.r14.s64 = 15;
	// stw r14,11116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11116, ctx.r14.u32);
	// li r14,4113
	ctx.r14.s64 = 4113;
	// stw r14,11120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11120, ctx.r14.u32);
	// li r14,4114
	ctx.r14.s64 = 4114;
	// stw r8,11156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11156, ctx.r8.u32);
	// stw r31,11192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11192, ctx.r31.u32);
	// stw r31,11204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11204, ctx.r31.u32);
	// stw r31,11216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11216, ctx.r31.u32);
	// stw r31,11224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11224, ctx.r31.u32);
	// stw r14,11124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11124, ctx.r14.u32);
	// li r14,4115
	ctx.r14.s64 = 4115;
	// stw r16,11244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11244, ctx.r16.u32);
	// stw r28,11272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11272, ctx.r28.u32);
	// stw r29,11276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11276, ctx.r29.u32);
	// stw r14,11128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11128, ctx.r14.u32);
	// li r14,4106
	ctx.r14.s64 = 4106;
	// stw r14,11132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11132, ctx.r14.u32);
	// li r14,4107
	ctx.r14.s64 = 4107;
	// stw r14,11136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11136, ctx.r14.u32);
	// li r14,4108
	ctx.r14.s64 = 4108;
	// stw r14,11140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11140, ctx.r14.u32);
	// li r14,4109
	ctx.r14.s64 = 4109;
	// stw r14,11144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11144, ctx.r14.u32);
	// lis r14,12293
	ctx.r14.s64 = 805634048;
	// ori r14,r14,8196
	ctx.r14.u64 = ctx.r14.u64 | 8196;
	// stw r14,11148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11148, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,11152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11152, ctx.r14.u32);
	// li r14,4102
	ctx.r14.s64 = 4102;
	// stw r14,11160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11160, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,11164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11164, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,11168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11168, ctx.r14.u32);
	// li r14,24583
	ctx.r14.s64 = 24583;
	// stw r14,11172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11172, ctx.r14.u32);
	// lis r14,24589
	ctx.r14.s64 = 1611464704;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,11176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11176, ctx.r14.u32);
	// lis r14,4608
	ctx.r14.s64 = 301989888;
	// stw r14,11180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11180, ctx.r14.u32);
	// li r14,4115
	ctx.r14.s64 = 4115;
	// stw r14,11184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11184, ctx.r14.u32);
	// li r14,8704
	ctx.r14.s64 = 8704;
	// stw r14,11188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11188, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// stw r14,11196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11196, ctx.r14.u32);
	// li r14,3655
	ctx.r14.s64 = 3655;
	// stw r14,11200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11200, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// ori r14,r14,4096
	ctx.r14.u64 = ctx.r14.u64 | 4096;
	// stw r14,11208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11208, ctx.r14.u32);
	// li r14,2696
	ctx.r14.s64 = 2696;
	// stw r14,11212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11212, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,32830
	ctx.r14.u64 = ctx.r14.u64 | 32830;
	// stw r14,11220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11220, ctx.r14.u32);
	// lis r14,-15871
	ctx.r14.s64 = -1040121856;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,11228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11228, ctx.r14.u32);
	// lis r14,19472
	ctx.r14.s64 = 1276116992;
	// stw r14,11232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11232, ctx.r14.u32);
	// li r14,108
	ctx.r14.s64 = 108;
	// stw r14,11236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11236, ctx.r14.u32);
	// lis r14,-15872
	ctx.r14.s64 = -1040187392;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,11240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11240, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// stw r14,11248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11248, ctx.r14.u32);
	// lis r14,-32512
	ctx.r14.s64 = -2130706432;
	// ori r14,r14,65280
	ctx.r14.u64 = ctx.r14.u64 | 65280;
	// stw r14,11252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11252, ctx.r14.u32);
	// lis r14,-14327
	ctx.r14.s64 = -938934272;
	// stw r14,11256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11256, ctx.r14.u32);
	// lis r14,111
	ctx.r14.s64 = 7274496;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,11260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11260, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// stw r14,11264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11264, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49156
	ctx.r14.u64 = ctx.r14.u64 | 49156;
	// stw r14,11268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11268, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49157
	ctx.r14.u64 = ctx.r14.u64 | 49157;
	// stw r14,11280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11280, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// stw r28,11284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11284, ctx.r28.u32);
	// ori r14,r14,49158
	ctx.r14.u64 = ctx.r14.u64 | 49158;
	// stw r29,11288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11288, ctx.r29.u32);
	// stw r28,11296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11296, ctx.r28.u32);
	// stw r29,11300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11300, ctx.r29.u32);
	// stw r28,11308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11308, ctx.r28.u32);
	// stw r29,11312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11312, ctx.r29.u32);
	// stw r14,11292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11292, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// stw r8,11372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11372, ctx.r8.u32);
	// ori r14,r14,49159
	ctx.r14.u64 = ctx.r14.u64 | 49159;
	// stw r8,11384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11384, ctx.r8.u32);
	// stw r31,8264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8264, ctx.r31.u32);
	// stw r5,8268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8268, ctx.r5.u32);
	// stw r31,8272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8272, ctx.r31.u32);
	// stw r31,8276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8276, ctx.r31.u32);
	// stw r14,11304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11304, ctx.r14.u32);
	// lis r14,5152
	ctx.r14.s64 = 337641472;
	// stw r6,8280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8280, ctx.r6.u32);
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r31,8284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8284, ctx.r31.u32);
	// stw r14,11316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11316, ctx.r14.u32);
	// li r14,198
	ctx.r14.s64 = 198;
	// stw r14,11320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11320, ctx.r14.u32);
	// lis r14,-7680
	ctx.r14.s64 = -503316480;
	// stw r14,11324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11324, ctx.r14.u32);
	// lis r14,5152
	ctx.r14.s64 = 337641472;
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r14,11328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11328, ctx.r14.u32);
	// li r14,198
	ctx.r14.s64 = 198;
	// stw r14,11332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11332, ctx.r14.u32);
	// lis r14,-7680
	ctx.r14.s64 = -503316480;
	// stw r14,11336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11336, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,11340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11340, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,11344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11344, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// stw r14,11348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11348, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r14,11352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11352, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,11356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11356, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// stw r14,11360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11360, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32770
	ctx.r14.u64 = ctx.r14.u64 | 32770;
	// stw r14,11364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11364, ctx.r14.u32);
	// lis r14,196
	ctx.r14.s64 = 12845056;
	// ori r14,r14,50176
	ctx.r14.u64 = ctx.r14.u64 | 50176;
	// stw r14,11368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11368, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32771
	ctx.r14.u64 = ctx.r14.u64 | 32771;
	// stw r14,11376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11376, ctx.r14.u32);
	// lis r14,199
	ctx.r14.s64 = 13041664;
	// ori r14,r14,50944
	ctx.r14.u64 = ctx.r14.u64 | 50944;
	// stw r14,11380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11380, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r14,8240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8240, ctx.r14.u32);
	// li r14,348
	ctx.r14.s64 = 348;
	// stw r14,8244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8244, ctx.r14.u32);
	// li r14,240
	ctx.r14.s64 = 240;
	// stw r14,8248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8248, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,8252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8252, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,8256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8256, ctx.r14.u32);
	// li r14,224
	ctx.r14.s64 = 224;
	// stw r14,8260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8260, ctx.r14.u32);
	// lis r14,4848
	ctx.r14.s64 = 317718528;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,8288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8288, ctx.r14.u32);
	// lis r14,-16160
	ctx.r14.s64 = -1059061760;
	// stw r14,8292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8292, ctx.r14.u32);
	// lis r14,-16512
	ctx.r14.s64 = -1082130432;
	// stw r31,8308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8308, ctx.r31.u32);
	// stw r31,8312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8312, ctx.r31.u32);
	// stw r6,8320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8320, ctx.r6.u32);
	// stw r5,8332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8332, ctx.r5.u32);
	// stw r6,8336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8336, ctx.r6.u32);
	// stw r14,8296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8296, ctx.r14.u32);
	// lis r14,-16320
	ctx.r14.s64 = -1069547520;
	// stw r4,8356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8356, ctx.r4.u32);
	// stw r31,8364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8364, ctx.r31.u32);
	// stw r7,8384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8384, ctx.r7.u32);
	// stw r3,8392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8392, ctx.r3.u32);
	// stw r14,8300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8300, ctx.r14.u32);
	// lis r14,-16224
	ctx.r14.s64 = -1063256064;
	// stw r4,8396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8396, ctx.r4.u32);
	// stw r31,8400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8400, ctx.r31.u32);
	// stw r17,8408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8408, ctx.r17.u32);
	// stw r18,8412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8412, ctx.r18.u32);
	// stw r14,8304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8304, ctx.r14.u32);
	// li r14,144
	ctx.r14.s64 = 144;
	// stw r19,8416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8416, ctx.r19.u32);
	// stw r20,8420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8420, ctx.r20.u32);
	// stw r21,8424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8424, ctx.r21.u32);
	// stw r22,8428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8428, ctx.r22.u32);
	// stw r14,8316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8316, ctx.r14.u32);
	// li r14,91
	ctx.r14.s64 = 91;
	// stw r23,8432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8432, ctx.r23.u32);
	// stw r24,8436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8436, ctx.r24.u32);
	// stw r25,8440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8440, ctx.r25.u32);
	// stw r26,8444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8444, ctx.r26.u32);
	// stw r14,8324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8324, ctx.r14.u32);
	// lis r14,-2
	ctx.r14.s64 = -131072;
	// stw r27,8448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8448, ctx.r27.u32);
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r15,8452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8452, ctx.r15.u32);
	// stw r7,8460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8460, ctx.r7.u32);
	// stw r31,8468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8468, ctx.r31.u32);
	// stw r31,8472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8472, ctx.r31.u32);
	// stw r31,8476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8476, ctx.r31.u32);
	// stw r14,8328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8328, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r31,8484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8484, ctx.r31.u32);
	// stw r5,8488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8488, ctx.r5.u32);
	// stw r14,8340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8340, ctx.r14.u32);
	// li r14,84
	ctx.r14.s64 = 84;
	// stw r14,8344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8344, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,8348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8348, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,8352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8352, ctx.r14.u32);
	// li r14,68
	ctx.r14.s64 = 68;
	// stw r14,8360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8360, ctx.r14.u32);
	// lis r14,29285
	ctx.r14.s64 = 1919221760;
	// ori r14,r14,26451
	ctx.r14.u64 = ctx.r14.u64 | 26451;
	// stw r14,8368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8368, ctx.r14.u32);
	// lis r14,26721
	ctx.r14.s64 = 1751187456;
	// ori r14,r14,25711
	ctx.r14.u64 = ctx.r14.u64 | 25711;
	// stw r14,8372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8372, ctx.r14.u32);
	// lis r14,30541
	ctx.r14.s64 = 2001534976;
	// ori r14,r14,24944
	ctx.r14.u64 = ctx.r14.u64 | 24944;
	// stw r14,8376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8376, ctx.r14.u32);
	// lis r14,21353
	ctx.r14.s64 = 1399390208;
	// ori r14,r14,31333
	ctx.r14.u64 = ctx.r14.u64 | 31333;
	// stw r14,8380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8380, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r14,8388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8388, ctx.r14.u32);
	// lis r14,30323
	ctx.r14.s64 = 1987248128;
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r14,8404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8404, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r14,8456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8456, ctx.r14.u32);
	// lis r14,113
	ctx.r14.s64 = 7405568;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,8464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8464, ctx.r14.u32);
	// li r14,16648
	ctx.r14.s64 = 16648;
	// stw r14,8480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8480, ctx.r14.u32);
	// li r14,2
	ctx.r14.s64 = 2;
	// stw r14,8492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8492, ctx.r14.u32);
	// li r14,10
	ctx.r14.s64 = 10;
	// stw r14,8496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8496, ctx.r14.u32);
	// li r14,656
	ctx.r14.s64 = 656;
	// stw r31,8500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8500, ctx.r31.u32);
	// stw r8,8596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8596, ctx.r8.u32);
	// stw r31,8632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8632, ctx.r31.u32);
	// stw r14,8504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8504, ctx.r14.u32);
	// lis r14,16
	ctx.r14.s64 = 1048576;
	// ori r14,r14,20484
	ctx.r14.u64 = ctx.r14.u64 | 20484;
	// stw r14,8508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8508, ctx.r14.u32);
	// lis r14,32
	ctx.r14.s64 = 2097152;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,8512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8512, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,8516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8516, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,12625
	ctx.r14.u64 = ctx.r14.u64 | 12625;
	// stw r14,8520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8520, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,12882
	ctx.r14.u64 = ctx.r14.u64 | 12882;
	// stw r14,8524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8524, ctx.r14.u32);
	// lis r14,5
	ctx.r14.s64 = 327680;
	// ori r14,r14,13139
	ctx.r14.u64 = ctx.r14.u64 | 13139;
	// stw r14,8528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8528, ctx.r14.u32);
	// lis r14,6
	ctx.r14.s64 = 393216;
	// ori r14,r14,13396
	ctx.r14.u64 = ctx.r14.u64 | 13396;
	// stw r14,8532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8532, ctx.r14.u32);
	// lis r14,7
	ctx.r14.s64 = 458752;
	// ori r14,r14,13653
	ctx.r14.u64 = ctx.r14.u64 | 13653;
	// stw r14,8536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8536, ctx.r14.u32);
	// lis r14,8
	ctx.r14.s64 = 524288;
	// ori r14,r14,13910
	ctx.r14.u64 = ctx.r14.u64 | 13910;
	// stw r14,8540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8540, ctx.r14.u32);
	// lis r14,9
	ctx.r14.s64 = 589824;
	// ori r14,r14,14167
	ctx.r14.u64 = ctx.r14.u64 | 14167;
	// stw r14,8544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8544, ctx.r14.u32);
	// li r14,14
	ctx.r14.s64 = 14;
	// stw r14,8548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8548, ctx.r14.u32);
	// li r14,4112
	ctx.r14.s64 = 4112;
	// stw r14,8552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8552, ctx.r14.u32);
	// li r14,15
	ctx.r14.s64 = 15;
	// stw r14,8556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8556, ctx.r14.u32);
	// li r14,4113
	ctx.r14.s64 = 4113;
	// stw r14,8560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8560, ctx.r14.u32);
	// li r14,4114
	ctx.r14.s64 = 4114;
	// stw r14,8564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8564, ctx.r14.u32);
	// li r14,4115
	ctx.r14.s64 = 4115;
	// stw r14,8568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8568, ctx.r14.u32);
	// li r14,4106
	ctx.r14.s64 = 4106;
	// stw r14,8572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8572, ctx.r14.u32);
	// li r14,4107
	ctx.r14.s64 = 4107;
	// stw r14,8576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8576, ctx.r14.u32);
	// li r14,4108
	ctx.r14.s64 = 4108;
	// stw r14,8580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8580, ctx.r14.u32);
	// li r14,4109
	ctx.r14.s64 = 4109;
	// stw r14,8584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8584, ctx.r14.u32);
	// lis r14,12293
	ctx.r14.s64 = 805634048;
	// ori r14,r14,8196
	ctx.r14.u64 = ctx.r14.u64 | 8196;
	// stw r14,8588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8588, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,8592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8592, ctx.r14.u32);
	// li r14,4102
	ctx.r14.s64 = 4102;
	// stw r14,8600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8600, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,8604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8604, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,8608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8608, ctx.r14.u32);
	// li r14,24583
	ctx.r14.s64 = 24583;
	// stw r14,8612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8612, ctx.r14.u32);
	// lis r14,24589
	ctx.r14.s64 = 1611464704;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,8616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8616, ctx.r14.u32);
	// lis r14,4608
	ctx.r14.s64 = 301989888;
	// stw r14,8620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8620, ctx.r14.u32);
	// li r14,4115
	ctx.r14.s64 = 4115;
	// stw r14,8624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8624, ctx.r14.u32);
	// li r14,8704
	ctx.r14.s64 = 8704;
	// stw r14,8628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8628, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// stw r14,8636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8636, ctx.r14.u32);
	// li r14,3655
	ctx.r14.s64 = 3655;
	// stw r14,8640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8640, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// stw r29,8716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8716, ctx.r29.u32);
	// stw r29,8728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8728, ctx.r29.u32);
	// ori r14,r14,4096
	ctx.r14.u64 = ctx.r14.u64 | 4096;
	// stw r29,8740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8740, ctx.r29.u32);
	// stw r29,8752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8752, ctx.r29.u32);
	// lis r29,5136
	ctx.r29.s64 = 336592896;
	// stw r28,8712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8712, ctx.r28.u32);
	// ori r29,r29,32768
	ctx.r29.u64 = ctx.r29.u64 | 32768;
	// stw r28,8724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8724, ctx.r28.u32);
	// stw r28,8736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8736, ctx.r28.u32);
	// stw r14,8648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8648, ctx.r14.u32);
	// li r14,2696
	ctx.r14.s64 = 2696;
	// stw r28,8748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8748, ctx.r28.u32);
	// lis r28,-7680
	ctx.r28.s64 = -503316480;
	// stw r31,8644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8644, ctx.r31.u32);
	// stw r29,8756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8756, ctx.r29.u32);
	// li r29,177
	ctx.r29.s64 = 177;
	// stw r31,8656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8656, ctx.r31.u32);
	// stw r14,8652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8652, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// stw r31,8664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8664, ctx.r31.u32);
	// ori r14,r14,32830
	ctx.r14.u64 = ctx.r14.u64 | 32830;
	// stw r16,8684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8684, ctx.r16.u32);
	// stw r29,8760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8760, ctx.r29.u32);
	// stw r29,8772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8772, ctx.r29.u32);
	// lis r29,-14334
	ctx.r29.s64 = -939393024;
	// stw r28,8764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8764, ctx.r28.u32);
	// ori r29,r29,32768
	ctx.r29.u64 = ctx.r29.u64 | 32768;
	// stw r28,8776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8776, ctx.r28.u32);
	// stw r14,8660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8660, ctx.r14.u32);
	// lis r14,-15871
	ctx.r14.s64 = -1040121856;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r29,8780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8780, ctx.r29.u32);
	// lis r29,177
	ctx.r29.s64 = 11599872;
	// ori r29,r29,50688
	ctx.r29.u64 = ctx.r29.u64 | 50688;
	// stw r14,8668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8668, ctx.r14.u32);
	// lis r14,19472
	ctx.r14.s64 = 1276116992;
	// stw r29,8784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8784, ctx.r29.u32);
	// lis r29,-16383
	ctx.r29.s64 = -1073676288;
	// stw r14,8672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8672, ctx.r14.u32);
	// li r14,108
	ctx.r14.s64 = 108;
	// stw r29,8788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8788, ctx.r29.u32);
	// stw r14,8676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8676, ctx.r14.u32);
	// lis r14,-15872
	ctx.r14.s64 = -1040187392;
	// stw r29,8800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8800, ctx.r29.u32);
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,8680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8680, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// stw r14,8688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8688, ctx.r14.u32);
	// lis r14,-32512
	ctx.r14.s64 = -2130706432;
	// ori r14,r14,65280
	ctx.r14.u64 = ctx.r14.u64 | 65280;
	// stw r14,8692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8692, ctx.r14.u32);
	// lis r14,-14327
	ctx.r14.s64 = -938934272;
	// stw r14,8696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8696, ctx.r14.u32);
	// lis r14,111
	ctx.r14.s64 = 7274496;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,8700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8700, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// stw r14,8704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8704, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49156
	ctx.r14.u64 = ctx.r14.u64 | 49156;
	// stw r14,8708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8708, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49157
	ctx.r14.u64 = ctx.r14.u64 | 49157;
	// stw r14,8720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8720, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49158
	ctx.r14.u64 = ctx.r14.u64 | 49158;
	// stw r14,8732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8732, ctx.r14.u32);
	// lis r14,8208
	ctx.r14.s64 = 537919488;
	// ori r14,r14,49159
	ctx.r14.u64 = ctx.r14.u64 | 49159;
	// stw r14,8744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8744, ctx.r14.u32);
	// lis r14,5136
	ctx.r14.s64 = 336592896;
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r14,8768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8768, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r14,8792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8792, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,8796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8796, ctx.r14.u32);
	// lis r29,-14333
	ctx.r29.s64 = -939327488;
	// stw r8,8812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8812, ctx.r8.u32);
	// stw r8,8824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8824, ctx.r8.u32);
	// ori r29,r29,32770
	ctx.r29.u64 = ctx.r29.u64 | 32770;
	// stw r31,6152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6152, ctx.r31.u32);
	// stw r5,6156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6156, ctx.r5.u32);
	// stw r31,6160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6160, ctx.r31.u32);
	// stw r31,6164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6164, ctx.r31.u32);
	// stw r6,6168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6168, ctx.r6.u32);
	// stw r29,8804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8804, ctx.r29.u32);
	// lis r29,109
	ctx.r29.s64 = 7143424;
	// stw r31,6180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6180, ctx.r31.u32);
	// ori r29,r29,27904
	ctx.r29.u64 = ctx.r29.u64 | 27904;
	// stw r31,6188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6188, ctx.r31.u32);
	// stw r31,6192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6192, ctx.r31.u32);
	// stw r31,6196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6196, ctx.r31.u32);
	// stw r31,6200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6200, ctx.r31.u32);
	// stw r6,6208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6208, ctx.r6.u32);
	// stw r29,8808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8808, ctx.r29.u32);
	// lis r29,-14333
	ctx.r29.s64 = -939327488;
	// stw r6,6224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6224, ctx.r6.u32);
	// ori r29,r29,32771
	ctx.r29.u64 = ctx.r29.u64 | 32771;
	// stw r4,6244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6244, ctx.r4.u32);
	// stw r31,6252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6252, ctx.r31.u32);
	// stw r4,6264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6264, ctx.r4.u32);
	// stw r31,6272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6272, ctx.r31.u32);
	// stw r29,8816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8816, ctx.r29.u32);
	// lis r29,25
	ctx.r29.s64 = 1638400;
	// ori r29,r29,6400
	ctx.r29.u64 = ctx.r29.u64 | 6400;
	// stw r29,8820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8820, ctx.r29.u32);
	// lis r29,4138
	ctx.r29.s64 = 271187968;
	// ori r29,r29,3584
	ctx.r29.u64 = ctx.r29.u64 | 3584;
	// stw r29,6128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6128, ctx.r29.u32);
	// li r29,368
	ctx.r29.s64 = 368;
	// stw r29,6132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6132, ctx.r29.u32);
	// li r29,396
	ctx.r29.s64 = 396;
	// stw r29,6136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6136, ctx.r29.u32);
	// li r29,24
	ctx.r29.s64 = 24;
	// stw r29,6140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6140, ctx.r29.u32);
	// li r29,76
	ctx.r29.s64 = 76;
	// stw r29,6144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6144, ctx.r29.u32);
	// li r29,304
	ctx.r29.s64 = 304;
	// stw r29,6148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6148, ctx.r29.u32);
	// lis r29,20480
	ctx.r29.s64 = 1342177280;
	// ori r29,r29,12544
	ctx.r29.u64 = ctx.r29.u64 | 12544;
	// stw r29,6172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6172, ctx.r29.u32);
	// lis r29,8944
	ctx.r29.s64 = 586153984;
	// ori r29,r29,4
	ctx.r29.u64 = ctx.r29.u64 | 4;
	// stw r29,6176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6176, ctx.r29.u32);
	// lis r29,16256
	ctx.r29.s64 = 1065353216;
	// stw r29,6184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6184, ctx.r29.u32);
	// li r29,224
	ctx.r29.s64 = 224;
	// stw r29,6204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6204, ctx.r29.u32);
	// li r29,171
	ctx.r29.s64 = 171;
	// stw r29,6212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6212, ctx.r29.u32);
	// lis r29,-1
	ctx.r29.s64 = -65536;
	// ori r29,r29,768
	ctx.r29.u64 = ctx.r29.u64 | 768;
	// stw r29,6216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6216, ctx.r29.u32);
	// li r29,3
	ctx.r29.s64 = 3;
	// stw r29,6220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6220, ctx.r29.u32);
	// li r29,256
	ctx.r29.s64 = 256;
	// stw r29,6228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6228, ctx.r29.u32);
	// li r29,164
	ctx.r29.s64 = 164;
	// stw r29,6232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6232, ctx.r29.u32);
	// li r29,88
	ctx.r29.s64 = 88;
	// stw r29,6236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6236, ctx.r29.u32);
	// lis r29,2
	ctx.r29.s64 = 131072;
	// ori r29,r29,20
	ctx.r29.u64 = ctx.r29.u64 | 20;
	// stw r29,6240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6240, ctx.r29.u32);
	// li r29,96
	ctx.r29.s64 = 96;
	// stw r29,6248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6248, ctx.r29.u32);
	// li r29,112
	ctx.r29.s64 = 112;
	// stw r29,6256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6256, ctx.r29.u32);
	// lis r29,3
	ctx.r29.s64 = 196608;
	// ori r29,r29,10
	ctx.r29.u64 = ctx.r29.u64 | 10;
	// stw r29,6260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6260, ctx.r29.u32);
	// li r29,124
	ctx.r29.s64 = 124;
	// stw r29,6268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6268, ctx.r29.u32);
	// li r29,140
	ctx.r29.s64 = 140;
	// stw r29,6276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6276, ctx.r29.u32);
	// lis r29,2
	ctx.r29.s64 = 131072;
	// ori r29,r29,22
	ctx.r29.u64 = ctx.r29.u64 | 22;
	// stw r4,6284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6284, ctx.r4.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// stw r31,6292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6292, ctx.r31.u32);
	// stw r4,6312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6312, ctx.r4.u32);
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r31,6316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6316, ctx.r31.u32);
	// stw r3,6336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6336, ctx.r3.u32);
	// stw r29,6280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6280, ctx.r29.u32);
	// li r29,148
	ctx.r29.s64 = 148;
	// stw r4,6340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6340, ctx.r4.u32);
	// stw r31,6344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6344, ctx.r31.u32);
	// stw r14,6308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6308, ctx.r14.u32);
	// lis r14,29537
	ctx.r14.s64 = 1935736832;
	// stw r31,6368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6368, ctx.r31.u32);
	// stw r29,6288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6288, ctx.r29.u32);
	// lis r29,28518
	ctx.r29.s64 = 1868955648;
	// ori r14,r14,28016
	ctx.r14.u64 = ctx.r14.u64 | 28016;
	// stw r17,6376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6376, ctx.r17.u32);
	// ori r29,r29,26227
	ctx.r29.u64 = ctx.r29.u64 | 26227;
	// stw r18,6380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6380, ctx.r18.u32);
	// stw r19,6384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6384, ctx.r19.u32);
	// stw r20,6388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6388, ctx.r20.u32);
	// stw r21,6392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6392, ctx.r21.u32);
	// stw r14,6320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6320, ctx.r14.u32);
	// lis r14,18273
	ctx.r14.s64 = 1197539328;
	// stw r29,6296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6296, ctx.r29.u32);
	// lis r29,25972
	ctx.r29.s64 = 1702100992;
	// ori r14,r14,30067
	ctx.r14.u64 = ctx.r14.u64 | 30067;
	// stw r22,6396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6396, ctx.r22.u32);
	// ori r29,r29,22528
	ctx.r29.u64 = ctx.r29.u64 | 22528;
	// stw r23,6400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6400, ctx.r23.u32);
	// stw r24,6404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6404, ctx.r24.u32);
	// stw r25,6408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6408, ctx.r25.u32);
	// stw r26,6412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6412, ctx.r26.u32);
	// stw r14,6324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6324, ctx.r14.u32);
	// lis r14,29440
	ctx.r14.s64 = 1929379840;
	// stw r29,6300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6300, ctx.r29.u32);
	// lis r29,1
	ctx.r29.s64 = 65536;
	// ori r14,r14,43947
	ctx.r14.u64 = ctx.r14.u64 | 43947;
	// stw r27,6416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6416, ctx.r27.u32);
	// ori r29,r29,3
	ctx.r29.u64 = ctx.r29.u64 | 3;
	// stw r15,6420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6420, ctx.r15.u32);
	// stw r7,6428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6428, ctx.r7.u32);
	// stw r31,6440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6440, ctx.r31.u32);
	// stw r31,6444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6444, ctx.r31.u32);
	// stw r14,6328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6328, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// stw r29,6304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6304, ctx.r29.u32);
	// stw r29,6356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6356, ctx.r29.u32);
	// lis r29,1
	ctx.r29.s64 = 65536;
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// stw r31,6452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6452, ctx.r31.u32);
	// ori r29,r29,4
	ctx.r29.u64 = ctx.r29.u64 | 4;
	// stw r5,6460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6460, ctx.r5.u32);
	// stw r14,6332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6332, ctx.r14.u32);
	// lis r14,30565
	ctx.r14.s64 = 2003107840;
	// stw r29,6360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6360, ctx.r29.u32);
	// lis r29,2
	ctx.r29.s64 = 131072;
	// ori r14,r14,26983
	ctx.r14.u64 = ctx.r14.u64 | 26983;
	// stw r29,6364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6364, ctx.r29.u32);
	// lis r29,28787
	ctx.r29.s64 = 1886584832;
	// stw r14,6348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6348, ctx.r14.u32);
	// lis r14,26740
	ctx.r14.s64 = 1752432640;
	// ori r29,r29,24371
	ctx.r29.u64 = ctx.r29.u64 | 24371;
	// ori r14,r14,171
	ctx.r14.u64 = ctx.r14.u64 | 171;
	// stw r29,6372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6372, ctx.r29.u32);
	// lis r29,14649
	ctx.r29.s64 = 960036864;
	// stw r14,6352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6352, ctx.r14.u32);
	// ori r29,r29,11825
	ctx.r29.u64 = ctx.r29.u64 | 11825;
	// stw r29,6424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6424, ctx.r29.u32);
	// lis r29,4096
	ctx.r29.s64 = 268435456;
	// ori r29,r29,1792
	ctx.r29.u64 = ctx.r29.u64 | 1792;
	// stw r29,6432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6432, ctx.r29.u32);
	// li r29,4
	ctx.r29.s64 = 4;
	// stw r29,6436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6436, ctx.r29.u32);
	// li r29,16648
	ctx.r29.s64 = 16648;
	// stw r29,6448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6448, ctx.r29.u32);
	// lis r29,255
	ctx.r29.s64 = 16711680;
	// ori r29,r29,255
	ctx.r29.u64 = ctx.r29.u64 | 255;
	// stw r29,6456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6456, ctx.r29.u32);
	// li r29,12368
	ctx.r29.s64 = 12368;
	// stw r31,6508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6508, ctx.r31.u32);
	// lis r14,-32768
	ctx.r14.s64 = -2147483648;
	// stw r11,6584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6584, ctx.r11.u32);
	// stw r9,6588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6588, ctx.r9.u32);
	// ori r14,r14,5120
	ctx.r14.u64 = ctx.r14.u64 | 5120;
	// stw r11,6596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6596, ctx.r11.u32);
	// stw r9,6600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6600, ctx.r9.u32);
	// stw r29,6464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6464, ctx.r29.u32);
	// li r29,12625
	ctx.r29.s64 = 12625;
	// stw r11,6608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6608, ctx.r11.u32);
	// stw r14,6540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6540, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// stw r29,6468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6468, ctx.r29.u32);
	// li r29,12882
	ctx.r29.s64 = 12882;
	// stw r14,6544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6544, ctx.r14.u32);
	// lis r14,-32767
	ctx.r14.s64 = -2147418112;
	// stw r29,6472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6472, ctx.r29.u32);
	// li r29,13139
	ctx.r29.s64 = 13139;
	// ori r14,r14,5120
	ctx.r14.u64 = ctx.r14.u64 | 5120;
	// stw r29,6476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6476, ctx.r29.u32);
	// li r29,13396
	ctx.r29.s64 = 13396;
	// stw r14,6552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6552, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r29,6480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6480, ctx.r29.u32);
	// li r29,13653
	ctx.r29.s64 = 13653;
	// stw r14,6556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6556, ctx.r14.u32);
	// lis r14,-32765
	ctx.r14.s64 = -2147287040;
	// stw r29,6484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6484, ctx.r29.u32);
	// li r29,13910
	ctx.r29.s64 = 13910;
	// ori r14,r14,5120
	ctx.r14.u64 = ctx.r14.u64 | 5120;
	// stw r29,6488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6488, ctx.r29.u32);
	// li r29,14167
	ctx.r29.s64 = 14167;
	// stw r14,6564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6564, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r29,6492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6492, ctx.r29.u32);
	// lis r29,1280
	ctx.r29.s64 = 83886080;
	// ori r29,r29,24579
	ctx.r29.u64 = ctx.r29.u64 | 24579;
	// stw r14,6568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6568, ctx.r14.u32);
	// lis r14,-32766
	ctx.r14.s64 = -2147352576;
	// ori r14,r14,5120
	ctx.r14.u64 = ctx.r14.u64 | 5120;
	// stw r29,6496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6496, ctx.r29.u32);
	// lis r29,24585
	ctx.r29.s64 = 1611202560;
	// ori r29,r29,4608
	ctx.r29.u64 = ctx.r29.u64 | 4608;
	// stw r14,6576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6576, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// ori r14,r14,20513
	ctx.r14.u64 = ctx.r14.u64 | 20513;
	// stw r29,6500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6500, ctx.r29.u32);
	// lis r29,4608
	ctx.r29.s64 = 301989888;
	// ori r29,r29,1365
	ctx.r29.u64 = ctx.r29.u64 | 1365;
	// stw r14,6580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6580, ctx.r14.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// ori r14,r14,4129
	ctx.r14.u64 = ctx.r14.u64 | 4129;
	// stw r29,6504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6504, ctx.r29.u32);
	// lis r29,24591
	ctx.r29.s64 = 1611595776;
	// ori r29,r29,50176
	ctx.r29.u64 = ctx.r29.u64 | 50176;
	// stw r14,6592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6592, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// ori r14,r14,24577
	ctx.r14.u64 = ctx.r14.u64 | 24577;
	// stw r29,6512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6512, ctx.r29.u32);
	// lis r29,4608
	ctx.r29.s64 = 301989888;
	// stw r14,6604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6604, ctx.r14.u32);
	// stw r29,6516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6516, ctx.r29.u32);
	// li r29,24597
	ctx.r29.s64 = 24597;
	// stw r29,6520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6520, ctx.r29.u32);
	// lis r29,24603
	ctx.r29.s64 = 1612382208;
	// ori r29,r29,4608
	ctx.r29.u64 = ctx.r29.u64 | 4608;
	// stw r29,6524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6524, ctx.r29.u32);
	// lis r29,8704
	ctx.r29.s64 = 570425344;
	// stw r29,6528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6528, ctx.r29.u32);
	// lis r29,-14324
	ctx.r29.s64 = -938737664;
	// ori r29,r29,3
	ctx.r29.u64 = ctx.r29.u64 | 3;
	// stw r29,6532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6532, ctx.r29.u32);
	// lis r29,172
	ctx.r29.s64 = 11272192;
	// ori r29,r29,44032
	ctx.r29.u64 = ctx.r29.u64 | 44032;
	// stw r29,6536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6536, ctx.r29.u32);
	// stw r29,6548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6548, ctx.r29.u32);
	// stw r29,6560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6560, ctx.r29.u32);
	// stw r29,6572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6572, ctx.r29.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// stw r9,6612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6612, ctx.r9.u32);
	// stw r11,6620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6620, ctx.r11.u32);
	// ori r14,r14,16449
	ctx.r14.u64 = ctx.r14.u64 | 16449;
	// stw r9,6624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6624, ctx.r9.u32);
	// stw r11,6632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6632, ctx.r11.u32);
	// stw r9,6636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6636, ctx.r9.u32);
	// stw r11,6644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6644, ctx.r11.u32);
	// stw r9,6648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6648, ctx.r9.u32);
	// stw r14,6616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6616, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// stw r11,6656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6656, ctx.r11.u32);
	// ori r14,r14,8257
	ctx.r14.u64 = ctx.r14.u64 | 8257;
	// stw r9,6660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6660, ctx.r9.u32);
	// stw r11,6668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6668, ctx.r11.u32);
	// stw r9,6672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6672, ctx.r9.u32);
	// stw r31,6680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6680, ctx.r31.u32);
	// stw r10,6688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6688, ctx.r10.u32);
	// stw r14,6628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6628, ctx.r14.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// stw r31,6692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6692, ctx.r31.u32);
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r31,6704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6704, ctx.r31.u32);
	// stw r30,6712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6712, ctx.r30.u32);
	// stw r31,6716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6716, ctx.r31.u32);
	// stw r16,6724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6724, ctx.r16.u32);
	// stw r14,6640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6640, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// ori r14,r14,28769
	ctx.r14.u64 = ctx.r14.u64 | 28769;
	// stw r14,6652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6652, ctx.r14.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// ori r14,r14,12385
	ctx.r14.u64 = ctx.r14.u64 | 12385;
	// stw r14,6664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6664, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,6676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6676, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,6684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6684, ctx.r14.u32);
	// lis r14,-16382
	ctx.r14.s64 = -1073610752;
	// stw r14,6696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6696, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,6700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6700, ctx.r14.u32);
	// lis r14,-16378
	ctx.r14.s64 = -1073348608;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,6708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6708, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,6720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6720, ctx.r14.u32);
	// lis r14,188
	ctx.r14.s64 = 12320768;
	// ori r14,r14,45702
	ctx.r14.u64 = ctx.r14.u64 | 45702;
	// stw r14,6728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6728, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,1026
	ctx.r14.u64 = ctx.r14.u64 | 1026;
	// stw r14,6732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6732, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,6736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6736, ctx.r14.u32);
	// lis r14,188
	ctx.r14.s64 = 12320768;
	// ori r14,r14,28507
	ctx.r14.u64 = ctx.r14.u64 | 28507;
	// stw r14,6740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6740, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,1026
	ctx.r14.u64 = ctx.r14.u64 | 1026;
	// stw r14,6744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6744, ctx.r14.u32);
	// lis r14,-14329
	ctx.r14.s64 = -939065344;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,6748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6748, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,27665
	ctx.r14.u64 = ctx.r14.u64 | 27665;
	// stw r14,6752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6752, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,6756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6756, ctx.r14.u32);
	// lis r14,-14329
	ctx.r14.s64 = -939065344;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,6760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6760, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45329
	ctx.r14.u64 = ctx.r14.u64 | 45329;
	// stw r14,6764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6764, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r10,6796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6796, ctx.r10.u32);
	// stw r16,6808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6808, ctx.r16.u32);
	// stw r30,6820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6820, ctx.r30.u32);
	// stw r14,6768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6768, ctx.r14.u32);
	// lis r14,-14329
	ctx.r14.s64 = -939065344;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,6772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6772, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,50892
	ctx.r14.u64 = ctx.r14.u64 | 50892;
	// stw r14,6776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6776, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,6780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6780, ctx.r14.u32);
	// lis r14,-14329
	ctx.r14.s64 = -939065344;
	// stw r14,6784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6784, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,7116
	ctx.r14.u64 = ctx.r14.u64 | 7116;
	// stw r14,6788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6788, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,6792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6792, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,6977
	ctx.r14.u64 = ctx.r14.u64 | 6977;
	// stw r14,6800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6800, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,6804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6804, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,50753
	ctx.r14.u64 = ctx.r14.u64 | 50753;
	// stw r14,6812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6812, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,769
	ctx.r14.u64 = ctx.r14.u64 | 769;
	// stw r14,6816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6816, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45377
	ctx.r14.u64 = ctx.r14.u64 | 45377;
	// stw r14,6824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6824, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,770
	ctx.r14.u64 = ctx.r14.u64 | 770;
	// stw r14,6828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6828, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,6832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6832, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,27713
	ctx.r14.u64 = ctx.r14.u64 | 27713;
	// stw r14,6836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6836, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,772
	ctx.r14.u64 = ctx.r14.u64 | 772;
	// stw r14,6840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6840, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,6844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6844, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,6848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6848, ctx.r14.u32);
	// lis r14,-28925
	ctx.r14.s64 = -1895628800;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,6852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6852, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,6856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6856, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,6860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6860, ctx.r14.u32);
	// lis r14,-28926
	ctx.r14.s64 = -1895694336;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,6864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6864, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,6868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6868, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,6872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6872, ctx.r14.u32);
	// lis r14,-28927
	ctx.r14.s64 = -1895759872;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,6876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6876, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,6880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6880, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,6884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6884, ctx.r14.u32);
	// lis r14,-28928
	ctx.r14.s64 = -1895825408;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,6888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 6888, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// stw r31,7496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7496, ctx.r31.u32);
	// stw r5,7500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7500, ctx.r5.u32);
	// ori r14,r14,3584
	ctx.r14.u64 = ctx.r14.u64 | 3584;
	// stw r31,7504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7504, ctx.r31.u32);
	// stw r31,7508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7508, ctx.r31.u32);
	// stw r6,7512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7512, ctx.r6.u32);
	// stw r31,7524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7524, ctx.r31.u32);
	// stw r31,7532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7532, ctx.r31.u32);
	// stw r14,7472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7472, ctx.r14.u32);
	// li r14,368
	ctx.r14.s64 = 368;
	// stw r31,7536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7536, ctx.r31.u32);
	// stw r31,7540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7540, ctx.r31.u32);
	// stw r31,7544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7544, ctx.r31.u32);
	// stw r6,7552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7552, ctx.r6.u32);
	// stw r14,7476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7476, ctx.r14.u32);
	// li r14,396
	ctx.r14.s64 = 396;
	// stw r6,7568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7568, ctx.r6.u32);
	// stw r4,7588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7588, ctx.r4.u32);
	// stw r31,7596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7596, ctx.r31.u32);
	// stw r4,7608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7608, ctx.r4.u32);
	// stw r14,7480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7480, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r31,7616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7616, ctx.r31.u32);
	// stw r4,7628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7628, ctx.r4.u32);
	// stw r31,7636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7636, ctx.r31.u32);
	// stw r14,7484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7484, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,7488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7488, ctx.r14.u32);
	// li r14,304
	ctx.r14.s64 = 304;
	// stw r14,7492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7492, ctx.r14.u32);
	// lis r14,20480
	ctx.r14.s64 = 1342177280;
	// ori r14,r14,12544
	ctx.r14.u64 = ctx.r14.u64 | 12544;
	// stw r14,7516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7516, ctx.r14.u32);
	// lis r14,8944
	ctx.r14.s64 = 586153984;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,7520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7520, ctx.r14.u32);
	// lis r14,16256
	ctx.r14.s64 = 1065353216;
	// stw r14,7528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7528, ctx.r14.u32);
	// li r14,224
	ctx.r14.s64 = 224;
	// stw r14,7548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7548, ctx.r14.u32);
	// li r14,171
	ctx.r14.s64 = 171;
	// stw r14,7556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7556, ctx.r14.u32);
	// lis r14,-1
	ctx.r14.s64 = -65536;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,7560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7560, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r14,7564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7564, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,7572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7572, ctx.r14.u32);
	// li r14,164
	ctx.r14.s64 = 164;
	// stw r14,7576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7576, ctx.r14.u32);
	// li r14,88
	ctx.r14.s64 = 88;
	// stw r14,7580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7580, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,21
	ctx.r14.u64 = ctx.r14.u64 | 21;
	// stw r14,7584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7584, ctx.r14.u32);
	// li r14,96
	ctx.r14.s64 = 96;
	// stw r14,7592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7592, ctx.r14.u32);
	// li r14,112
	ctx.r14.s64 = 112;
	// stw r14,7600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7600, ctx.r14.u32);
	// lis r14,3
	ctx.r14.s64 = 196608;
	// ori r14,r14,10
	ctx.r14.u64 = ctx.r14.u64 | 10;
	// stw r14,7604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7604, ctx.r14.u32);
	// li r14,124
	ctx.r14.s64 = 124;
	// stw r14,7612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7612, ctx.r14.u32);
	// li r14,140
	ctx.r14.s64 = 140;
	// stw r14,7620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7620, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,22
	ctx.r14.u64 = ctx.r14.u64 | 22;
	// stw r14,7624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7624, ctx.r14.u32);
	// li r14,148
	ctx.r14.s64 = 148;
	// stw r14,7632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7632, ctx.r14.u32);
	// lis r14,28518
	ctx.r14.s64 = 1868955648;
	// ori r14,r14,26227
	ctx.r14.u64 = ctx.r14.u64 | 26227;
	// stw r14,7640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7640, ctx.r14.u32);
	// lis r14,25972
	ctx.r14.s64 = 1702100992;
	// ori r14,r14,22784
	ctx.r14.u64 = ctx.r14.u64 | 22784;
	// stw r14,7644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7644, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,7648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7648, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// stw r4,7656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7656, ctx.r4.u32);
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r31,7660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7660, ctx.r31.u32);
	// stw r3,7680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7680, ctx.r3.u32);
	// stw r4,7684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7684, ctx.r4.u32);
	// stw r31,7688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7688, ctx.r31.u32);
	// stw r31,7712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7712, ctx.r31.u32);
	// stw r14,7652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7652, ctx.r14.u32);
	// lis r14,29537
	ctx.r14.s64 = 1935736832;
	// stw r17,7720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7720, ctx.r17.u32);
	// ori r14,r14,28016
	ctx.r14.u64 = ctx.r14.u64 | 28016;
	// stw r18,7724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7724, ctx.r18.u32);
	// stw r19,7728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7728, ctx.r19.u32);
	// stw r20,7732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7732, ctx.r20.u32);
	// stw r21,7736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7736, ctx.r21.u32);
	// stw r22,7740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7740, ctx.r22.u32);
	// stw r14,7664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7664, ctx.r14.u32);
	// lis r14,18273
	ctx.r14.s64 = 1197539328;
	// stw r23,7744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7744, ctx.r23.u32);
	// ori r14,r14,30067
	ctx.r14.u64 = ctx.r14.u64 | 30067;
	// stw r24,7748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7748, ctx.r24.u32);
	// stw r25,7752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7752, ctx.r25.u32);
	// stw r26,7756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7756, ctx.r26.u32);
	// stw r27,7760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7760, ctx.r27.u32);
	// stw r15,7764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7764, ctx.r15.u32);
	// stw r14,7668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7668, ctx.r14.u32);
	// lis r14,29440
	ctx.r14.s64 = 1929379840;
	// stw r7,7772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7772, ctx.r7.u32);
	// ori r14,r14,43947
	ctx.r14.u64 = ctx.r14.u64 | 43947;
	// stw r31,7784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7784, ctx.r31.u32);
	// stw r31,7788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7788, ctx.r31.u32);
	// stw r31,7796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7796, ctx.r31.u32);
	// stw r5,7804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7804, ctx.r5.u32);
	// stw r14,7672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7672, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// stw r14,7676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7676, ctx.r14.u32);
	// lis r14,30565
	ctx.r14.s64 = 2003107840;
	// ori r14,r14,26983
	ctx.r14.u64 = ctx.r14.u64 | 26983;
	// stw r14,7692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7692, ctx.r14.u32);
	// lis r14,26740
	ctx.r14.s64 = 1752432640;
	// ori r14,r14,171
	ctx.r14.u64 = ctx.r14.u64 | 171;
	// stw r14,7696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7696, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,7700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7700, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,7704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7704, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// stw r14,7708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7708, ctx.r14.u32);
	// lis r14,28787
	ctx.r14.s64 = 1886584832;
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r14,7716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7716, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r14,7768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7768, ctx.r14.u32);
	// lis r14,4096
	ctx.r14.s64 = 268435456;
	// ori r14,r14,1792
	ctx.r14.u64 = ctx.r14.u64 | 1792;
	// stw r14,7776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7776, ctx.r14.u32);
	// li r14,4
	ctx.r14.s64 = 4;
	// stw r14,7780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7780, ctx.r14.u32);
	// li r14,16648
	ctx.r14.s64 = 16648;
	// stw r14,7792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7792, ctx.r14.u32);
	// lis r14,255
	ctx.r14.s64 = 16711680;
	// ori r14,r14,255
	ctx.r14.u64 = ctx.r14.u64 | 255;
	// stw r14,7800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7800, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,7808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7808, ctx.r14.u32);
	// li r14,12625
	ctx.r14.s64 = 12625;
	// stw r14,7812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7812, ctx.r14.u32);
	// li r14,12882
	ctx.r14.s64 = 12882;
	// stw r14,7816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7816, ctx.r14.u32);
	// li r14,13139
	ctx.r14.s64 = 13139;
	// stw r14,7820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7820, ctx.r14.u32);
	// li r14,13396
	ctx.r14.s64 = 13396;
	// stw r14,7824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7824, ctx.r14.u32);
	// li r14,13653
	ctx.r14.s64 = 13653;
	// stw r14,7828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7828, ctx.r14.u32);
	// li r14,13910
	ctx.r14.s64 = 13910;
	// stw r31,7852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7852, ctx.r31.u32);
	// stw r29,7880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7880, ctx.r29.u32);
	// stw r29,7892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7892, ctx.r29.u32);
	// stw r29,7904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7904, ctx.r29.u32);
	// stw r29,7916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7916, ctx.r29.u32);
	// stw r14,7832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7832, ctx.r14.u32);
	// li r14,14167
	ctx.r14.s64 = 14167;
	// stw r11,7928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7928, ctx.r11.u32);
	// stw r9,7932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7932, ctx.r9.u32);
	// stw r11,7940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7940, ctx.r11.u32);
	// stw r9,7944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7944, ctx.r9.u32);
	// stw r14,7836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7836, ctx.r14.u32);
	// lis r14,1280
	ctx.r14.s64 = 83886080;
	// stw r11,7952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7952, ctx.r11.u32);
	// ori r14,r14,24579
	ctx.r14.u64 = ctx.r14.u64 | 24579;
	// stw r9,7956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7956, ctx.r9.u32);
	// stw r11,7964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7964, ctx.r11.u32);
	// stw r9,7968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7968, ctx.r9.u32);
	// stw r11,7976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7976, ctx.r11.u32);
	// stw r9,7980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7980, ctx.r9.u32);
	// stw r14,7840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7840, ctx.r14.u32);
	// lis r14,24585
	ctx.r14.s64 = 1611202560;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,7844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7844, ctx.r14.u32);
	// lis r14,4608
	ctx.r14.s64 = 301989888;
	// ori r14,r14,1365
	ctx.r14.u64 = ctx.r14.u64 | 1365;
	// stw r14,7848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7848, ctx.r14.u32);
	// lis r14,24591
	ctx.r14.s64 = 1611595776;
	// ori r14,r14,50176
	ctx.r14.u64 = ctx.r14.u64 | 50176;
	// stw r14,7856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7856, ctx.r14.u32);
	// lis r14,4608
	ctx.r14.s64 = 301989888;
	// stw r14,7860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7860, ctx.r14.u32);
	// li r14,24597
	ctx.r14.s64 = 24597;
	// stw r14,7864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7864, ctx.r14.u32);
	// lis r14,24603
	ctx.r14.s64 = 1612382208;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,7868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7868, ctx.r14.u32);
	// lis r14,8704
	ctx.r14.s64 = 570425344;
	// stw r14,7872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7872, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,7876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7876, ctx.r14.u32);
	// lis r14,-32768
	ctx.r14.s64 = -2147483648;
	// ori r14,r14,5376
	ctx.r14.u64 = ctx.r14.u64 | 5376;
	// stw r14,7884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7884, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// stw r14,7888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7888, ctx.r14.u32);
	// lis r14,-32767
	ctx.r14.s64 = -2147418112;
	// ori r14,r14,5376
	ctx.r14.u64 = ctx.r14.u64 | 5376;
	// stw r14,7896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7896, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,7900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7900, ctx.r14.u32);
	// lis r14,-32765
	ctx.r14.s64 = -2147287040;
	// ori r14,r14,5376
	ctx.r14.u64 = ctx.r14.u64 | 5376;
	// stw r14,7908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7908, ctx.r14.u32);
	// lis r14,-14324
	ctx.r14.s64 = -938737664;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,7912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7912, ctx.r14.u32);
	// lis r14,-32766
	ctx.r14.s64 = -2147352576;
	// ori r14,r14,5376
	ctx.r14.u64 = ctx.r14.u64 | 5376;
	// stw r14,7920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7920, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// ori r14,r14,20513
	ctx.r14.u64 = ctx.r14.u64 | 20513;
	// stw r14,7924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7924, ctx.r14.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// ori r14,r14,4129
	ctx.r14.u64 = ctx.r14.u64 | 4129;
	// stw r14,7936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7936, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// ori r14,r14,24577
	ctx.r14.u64 = ctx.r14.u64 | 24577;
	// stw r14,7948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7948, ctx.r14.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// ori r14,r14,16449
	ctx.r14.u64 = ctx.r14.u64 | 16449;
	// stw r14,7960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7960, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// ori r14,r14,8257
	ctx.r14.u64 = ctx.r14.u64 | 8257;
	// stw r14,7972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7972, ctx.r14.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,7984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7984, ctx.r14.u32);
	// lis r14,4264
	ctx.r14.s64 = 279445504;
	// stw r11,7988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7988, ctx.r11.u32);
	// stw r9,7992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7992, ctx.r9.u32);
	// ori r14,r14,28769
	ctx.r14.u64 = ctx.r14.u64 | 28769;
	// stw r11,8000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8000, ctx.r11.u32);
	// stw r9,8004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8004, ctx.r9.u32);
	// stw r11,8012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8012, ctx.r11.u32);
	// stw r9,8016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8016, ctx.r9.u32);
	// stw r31,8024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8024, ctx.r31.u32);
	// stw r14,7996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 7996, ctx.r14.u32);
	// lis r14,-18264
	ctx.r14.s64 = -1196949504;
	// stw r10,8032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8032, ctx.r10.u32);
	// ori r14,r14,12385
	ctx.r14.u64 = ctx.r14.u64 | 12385;
	// stw r31,8036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8036, ctx.r31.u32);
	// stw r31,8048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8048, ctx.r31.u32);
	// stw r30,8056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8056, ctx.r30.u32);
	// stw r31,8060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8060, ctx.r31.u32);
	// stw r16,8068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8068, ctx.r16.u32);
	// stw r14,8008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8008, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,8020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8020, ctx.r14.u32);
	// lis r14,-16377
	ctx.r14.s64 = -1073283072;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,8028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8028, ctx.r14.u32);
	// lis r14,-16382
	ctx.r14.s64 = -1073610752;
	// stw r14,8040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8040, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,8044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8044, ctx.r14.u32);
	// lis r14,-16378
	ctx.r14.s64 = -1073348608;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,8052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8052, ctx.r14.u32);
	// lis r14,-16379
	ctx.r14.s64 = -1073414144;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,8064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8064, ctx.r14.u32);
	// lis r14,188
	ctx.r14.s64 = 12320768;
	// ori r14,r14,45702
	ctx.r14.u64 = ctx.r14.u64 | 45702;
	// stw r14,8072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8072, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,1026
	ctx.r14.u64 = ctx.r14.u64 | 1026;
	// stw r14,8076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8076, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,8080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8080, ctx.r14.u32);
	// lis r14,188
	ctx.r14.s64 = 12320768;
	// ori r14,r14,28507
	ctx.r14.u64 = ctx.r14.u64 | 28507;
	// stw r14,8084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8084, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,1026
	ctx.r14.u64 = ctx.r14.u64 | 1026;
	// stw r14,8088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8088, ctx.r14.u32);
	// lis r14,-14329
	ctx.r14.s64 = -939065344;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,8092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8092, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,27665
	ctx.r14.u64 = ctx.r14.u64 | 27665;
	// stw r14,8096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8096, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,8100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8100, ctx.r14.u32);
	// lis r14,-14329
	ctx.r14.s64 = -939065344;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,8104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8104, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45329
	ctx.r14.u64 = ctx.r14.u64 | 45329;
	// stw r14,8108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8108, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,8112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8112, ctx.r14.u32);
	// lis r14,-14329
	ctx.r14.s64 = -939065344;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,8116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8116, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,50892
	ctx.r14.u64 = ctx.r14.u64 | 50892;
	// stw r14,8120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8120, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,8124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8124, ctx.r14.u32);
	// lis r14,-14329
	ctx.r14.s64 = -939065344;
	// stw r14,8128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8128, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,7116
	ctx.r14.u64 = ctx.r14.u64 | 7116;
	// stw r10,8140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8140, ctx.r10.u32);
	// stw r16,8152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8152, ctx.r16.u32);
	// stw r30,8164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8164, ctx.r30.u32);
	// stw r31,4184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4184, ctx.r31.u32);
	// stw r14,8132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8132, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,8136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8136, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,6977
	ctx.r14.u64 = ctx.r14.u64 | 6977;
	// stw r14,8144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8144, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,8148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8148, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,50753
	ctx.r14.u64 = ctx.r14.u64 | 50753;
	// stw r14,8156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8156, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,769
	ctx.r14.u64 = ctx.r14.u64 | 769;
	// stw r14,8160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8160, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45377
	ctx.r14.u64 = ctx.r14.u64 | 45377;
	// stw r14,8168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8168, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,770
	ctx.r14.u64 = ctx.r14.u64 | 770;
	// stw r14,8172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8172, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,8176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8176, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,27713
	ctx.r14.u64 = ctx.r14.u64 | 27713;
	// stw r14,8180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8180, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,772
	ctx.r14.u64 = ctx.r14.u64 | 772;
	// stw r14,8184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8184, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,8188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8188, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,8192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8192, ctx.r14.u32);
	// lis r14,-28925
	ctx.r14.s64 = -1895628800;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,8196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8196, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,8200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8200, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,8204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8204, ctx.r14.u32);
	// lis r14,-28926
	ctx.r14.s64 = -1895694336;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,8208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8208, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,8212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8212, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,8216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8216, ctx.r14.u32);
	// lis r14,-28927
	ctx.r14.s64 = -1895759872;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,8220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8220, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,8224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8224, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,8228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8228, ctx.r14.u32);
	// lis r14,-28928
	ctx.r14.s64 = -1895825408;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,8232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 8232, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r14,4160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4160, ctx.r14.u32);
	// li r14,380
	ctx.r14.s64 = 380;
	// stw r14,4164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4164, ctx.r14.u32);
	// li r14,312
	ctx.r14.s64 = 312;
	// stw r14,4168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4168, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,4172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4172, ctx.r14.u32);
	// li r14,92
	ctx.r14.s64 = 92;
	// stw r14,4176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4176, ctx.r14.u32);
	// li r14,240
	ctx.r14.s64 = 240;
	// stw r14,4180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4180, ctx.r14.u32);
	// li r14,44
	ctx.r14.s64 = 44;
	// stw r5,4188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4188, ctx.r5.u32);
	// stw r31,4192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4192, ctx.r31.u32);
	// stw r31,4196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4196, ctx.r31.u32);
	// stw r31,4204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4204, ctx.r31.u32);
	// stw r31,4244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4244, ctx.r31.u32);
	// stw r14,4200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4200, ctx.r14.u32);
	// lis r14,4832
	ctx.r14.s64 = 316669952;
	// stw r31,4248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4248, ctx.r31.u32);
	// ori r14,r14,8
	ctx.r14.u64 = ctx.r14.u64 | 8;
	// stw r6,4256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4256, ctx.r6.u32);
	// stw r5,4268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4268, ctx.r5.u32);
	// stw r6,4272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4272, ctx.r6.u32);
	// stw r4,4292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4292, ctx.r4.u32);
	// stw r31,4300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4300, ctx.r31.u32);
	// stw r14,4208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4208, ctx.r14.u32);
	// lis r14,-16048
	ctx.r14.s64 = -1051721728;
	// stw r7,4320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4320, ctx.r7.u32);
	// stw r3,4328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4328, ctx.r3.u32);
	// stw r4,4332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4332, ctx.r4.u32);
	// stw r31,4336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4336, ctx.r31.u32);
	// stw r14,4212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4212, ctx.r14.u32);
	// lis r14,-16160
	ctx.r14.s64 = -1059061760;
	// stw r17,4344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4344, ctx.r17.u32);
	// stw r18,4348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4348, ctx.r18.u32);
	// stw r19,4352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4352, ctx.r19.u32);
	// stw r20,4356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4356, ctx.r20.u32);
	// stw r14,4216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4216, ctx.r14.u32);
	// lis r14,-16112
	ctx.r14.s64 = -1055916032;
	// stw r21,4360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4360, ctx.r21.u32);
	// stw r22,4364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4364, ctx.r22.u32);
	// stw r23,4368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4368, ctx.r23.u32);
	// stw r24,4372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4372, ctx.r24.u32);
	// stw r14,4220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4220, ctx.r14.u32);
	// lis r14,-16080
	ctx.r14.s64 = -1053818880;
	// stw r25,4376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4376, ctx.r25.u32);
	// stw r26,4380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4380, ctx.r26.u32);
	// stw r14,4224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4224, ctx.r14.u32);
	// lis r14,-16016
	ctx.r14.s64 = -1049624576;
	// stw r14,4228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4228, ctx.r14.u32);
	// lis r14,-16512
	ctx.r14.s64 = -1082130432;
	// stw r14,4232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4232, ctx.r14.u32);
	// lis r14,-16320
	ctx.r14.s64 = -1069547520;
	// stw r14,4236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4236, ctx.r14.u32);
	// lis r14,-16224
	ctx.r14.s64 = -1063256064;
	// stw r14,4240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4240, ctx.r14.u32);
	// li r14,144
	ctx.r14.s64 = 144;
	// stw r14,4252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4252, ctx.r14.u32);
	// li r14,91
	ctx.r14.s64 = 91;
	// stw r14,4260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4260, ctx.r14.u32);
	// lis r14,-2
	ctx.r14.s64 = -131072;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,4264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4264, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,4276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4276, ctx.r14.u32);
	// li r14,84
	ctx.r14.s64 = 84;
	// stw r14,4280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4280, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,4284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4284, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,4288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4288, ctx.r14.u32);
	// li r14,68
	ctx.r14.s64 = 68;
	// stw r14,4296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4296, ctx.r14.u32);
	// lis r14,29285
	ctx.r14.s64 = 1919221760;
	// ori r14,r14,26451
	ctx.r14.u64 = ctx.r14.u64 | 26451;
	// stw r14,4304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4304, ctx.r14.u32);
	// lis r14,26721
	ctx.r14.s64 = 1751187456;
	// ori r14,r14,25711
	ctx.r14.u64 = ctx.r14.u64 | 25711;
	// stw r14,4308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4308, ctx.r14.u32);
	// lis r14,30541
	ctx.r14.s64 = 2001534976;
	// ori r14,r14,24944
	ctx.r14.u64 = ctx.r14.u64 | 24944;
	// stw r14,4312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4312, ctx.r14.u32);
	// lis r14,21353
	ctx.r14.s64 = 1399390208;
	// ori r14,r14,31333
	ctx.r14.u64 = ctx.r14.u64 | 31333;
	// stw r14,4316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4316, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r14,4324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4324, ctx.r14.u32);
	// lis r14,30323
	ctx.r14.s64 = 1987248128;
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r14,4340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4340, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// stw r27,4384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4384, ctx.r27.u32);
	// stw r15,4388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4388, ctx.r15.u32);
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r7,4396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4396, ctx.r7.u32);
	// stw r31,4404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4404, ctx.r31.u32);
	// stw r31,4408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4408, ctx.r31.u32);
	// stw r31,4412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4412, ctx.r31.u32);
	// stw r31,4420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4420, ctx.r31.u32);
	// stw r14,4392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4392, ctx.r14.u32);
	// lis r14,113
	ctx.r14.s64 = 7405568;
	// stw r5,4424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4424, ctx.r5.u32);
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r31,4436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4436, ctx.r31.u32);
	// stw r14,4400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4400, ctx.r14.u32);
	// li r14,16648
	ctx.r14.s64 = 16648;
	// stw r14,4416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4416, ctx.r14.u32);
	// li r14,2
	ctx.r14.s64 = 2;
	// stw r14,4428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4428, ctx.r14.u32);
	// li r14,14
	ctx.r14.s64 = 14;
	// stw r14,4432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4432, ctx.r14.u32);
	// li r14,656
	ctx.r14.s64 = 656;
	// stw r14,4440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4440, ctx.r14.u32);
	// lis r14,16
	ctx.r14.s64 = 1048576;
	// ori r14,r14,20484
	ctx.r14.u64 = ctx.r14.u64 | 20484;
	// stw r14,4444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4444, ctx.r14.u32);
	// lis r14,32
	ctx.r14.s64 = 2097152;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,4448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4448, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,4452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4452, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,12625
	ctx.r14.u64 = ctx.r14.u64 | 12625;
	// stw r14,4456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4456, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,12882
	ctx.r14.u64 = ctx.r14.u64 | 12882;
	// stw r14,4460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4460, ctx.r14.u32);
	// lis r14,6
	ctx.r14.s64 = 393216;
	// ori r14,r14,13139
	ctx.r14.u64 = ctx.r14.u64 | 13139;
	// stw r14,4464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4464, ctx.r14.u32);
	// lis r14,8
	ctx.r14.s64 = 524288;
	// ori r14,r14,13396
	ctx.r14.u64 = ctx.r14.u64 | 13396;
	// stw r14,4468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4468, ctx.r14.u32);
	// lis r14,10
	ctx.r14.s64 = 655360;
	// ori r14,r14,13653
	ctx.r14.u64 = ctx.r14.u64 | 13653;
	// stw r14,4472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4472, ctx.r14.u32);
	// lis r14,12
	ctx.r14.s64 = 786432;
	// ori r14,r14,13910
	ctx.r14.u64 = ctx.r14.u64 | 13910;
	// stw r14,4476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4476, ctx.r14.u32);
	// lis r14,13
	ctx.r14.s64 = 851968;
	// ori r14,r14,14167
	ctx.r14.u64 = ctx.r14.u64 | 14167;
	// stw r14,4480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4480, ctx.r14.u32);
	// li r14,12
	ctx.r14.s64 = 12;
	// stw r14,4484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4484, ctx.r14.u32);
	// li r14,4114
	ctx.r14.s64 = 4114;
	// stw r14,4488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4488, ctx.r14.u32);
	// li r14,13
	ctx.r14.s64 = 13;
	// stw r14,4492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4492, ctx.r14.u32);
	// li r14,4115
	ctx.r14.s64 = 4115;
	// stw r14,4496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4496, ctx.r14.u32);
	// li r14,14
	ctx.r14.s64 = 14;
	// stw r14,4500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4500, ctx.r14.u32);
	// li r14,4116
	ctx.r14.s64 = 4116;
	// stw r14,4504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4504, ctx.r14.u32);
	// li r14,15
	ctx.r14.s64 = 15;
	// stw r14,4508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4508, ctx.r14.u32);
	// li r14,4117
	ctx.r14.s64 = 4117;
	// stw r14,4512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4512, ctx.r14.u32);
	// li r14,16
	ctx.r14.s64 = 16;
	// stw r14,4516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4516, ctx.r14.u32);
	// li r14,4118
	ctx.r14.s64 = 4118;
	// stw r14,4520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4520, ctx.r14.u32);
	// li r14,17
	ctx.r14.s64 = 17;
	// stw r14,4524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4524, ctx.r14.u32);
	// li r14,4119
	ctx.r14.s64 = 4119;
	// stw r14,4528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4528, ctx.r14.u32);
	// li r14,4120
	ctx.r14.s64 = 4120;
	// stw r14,4532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4532, ctx.r14.u32);
	// li r14,4121
	ctx.r14.s64 = 4121;
	// stw r14,4536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4536, ctx.r14.u32);
	// lis r14,12293
	ctx.r14.s64 = 805634048;
	// ori r14,r14,8196
	ctx.r14.u64 = ctx.r14.u64 | 8196;
	// stw r8,4548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4548, ctx.r8.u32);
	// stw r31,4596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4596, ctx.r31.u32);
	// stw r31,4608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4608, ctx.r31.u32);
	// stw r31,4616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4616, ctx.r31.u32);
	// stw r16,4636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4636, ctx.r16.u32);
	// stw r14,4540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4540, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r30,4648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4648, ctx.r30.u32);
	// stw r14,4544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4544, ctx.r14.u32);
	// li r14,4102
	ctx.r14.s64 = 4102;
	// stw r14,4552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4552, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,4556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4556, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,4560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4560, ctx.r14.u32);
	// li r14,24583
	ctx.r14.s64 = 24583;
	// stw r14,4564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4564, ctx.r14.u32);
	// lis r14,24589
	ctx.r14.s64 = 1611464704;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,4568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4568, ctx.r14.u32);
	// lis r14,4608
	ctx.r14.s64 = 301989888;
	// stw r14,4572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4572, ctx.r14.u32);
	// li r14,24595
	ctx.r14.s64 = 24595;
	// stw r14,4576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4576, ctx.r14.u32);
	// lis r14,4121
	ctx.r14.s64 = 270073856;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,4580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4580, ctx.r14.u32);
	// lis r14,8704
	ctx.r14.s64 = 570425344;
	// stw r14,4584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4584, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// stw r14,4588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4588, ctx.r14.u32);
	// li r14,3655
	ctx.r14.s64 = 3655;
	// stw r14,4592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4592, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// ori r14,r14,4096
	ctx.r14.u64 = ctx.r14.u64 | 4096;
	// stw r14,4600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4600, ctx.r14.u32);
	// li r14,2696
	ctx.r14.s64 = 2696;
	// stw r14,4604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4604, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,32830
	ctx.r14.u64 = ctx.r14.u64 | 32830;
	// stw r14,4612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4612, ctx.r14.u32);
	// lis r14,-15871
	ctx.r14.s64 = -1040121856;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,4620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4620, ctx.r14.u32);
	// lis r14,19472
	ctx.r14.s64 = 1276116992;
	// stw r14,4624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4624, ctx.r14.u32);
	// li r14,108
	ctx.r14.s64 = 108;
	// stw r14,4628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4628, ctx.r14.u32);
	// lis r14,-15872
	ctx.r14.s64 = -1040187392;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,4632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4632, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// stw r14,4640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4640, ctx.r14.u32);
	// lis r14,-32512
	ctx.r14.s64 = -2130706432;
	// ori r14,r14,65024
	ctx.r14.u64 = ctx.r14.u64 | 65024;
	// stw r14,4644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4644, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// stw r14,4652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4652, ctx.r14.u32);
	// lis r14,-32512
	ctx.r14.s64 = -2130706432;
	// ori r14,r14,65280
	ctx.r14.u64 = ctx.r14.u64 | 65280;
	// stw r14,4656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4656, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// stw r14,4660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4660, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,4664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4664, ctx.r14.u32);
	// lis r14,-16382
	ctx.r14.s64 = -1073610752;
	// stw r14,4668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4668, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// stw r14,4672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4672, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,4676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4676, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// stw r14,4680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4680, ctx.r14.u32);
	// lis r14,5152
	ctx.r14.s64 = 337641472;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,4684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4684, ctx.r14.u32);
	// li r14,198
	ctx.r14.s64 = 198;
	// stw r14,4688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4688, ctx.r14.u32);
	// lis r14,5152
	ctx.r14.s64 = 337641472;
	// stw r28,4692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4692, ctx.r28.u32);
	// stw r28,4704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4704, ctx.r28.u32);
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r28,4716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4716, ctx.r28.u32);
	// stw r28,4728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4728, ctx.r28.u32);
	// stw r28,4740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4740, ctx.r28.u32);
	// stw r28,4752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4752, ctx.r28.u32);
	// stw r14,4696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4696, ctx.r14.u32);
	// li r14,198
	ctx.r14.s64 = 198;
	// stw r14,4700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4700, ctx.r14.u32);
	// lis r14,5152
	ctx.r14.s64 = 337641472;
	// ori r14,r14,32770
	ctx.r14.u64 = ctx.r14.u64 | 32770;
	// stw r14,4708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4708, ctx.r14.u32);
	// li r14,198
	ctx.r14.s64 = 198;
	// stw r14,4712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4712, ctx.r14.u32);
	// lis r14,5152
	ctx.r14.s64 = 337641472;
	// ori r14,r14,32771
	ctx.r14.u64 = ctx.r14.u64 | 32771;
	// stw r14,4720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4720, ctx.r14.u32);
	// li r14,198
	ctx.r14.s64 = 198;
	// stw r14,4724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4724, ctx.r14.u32);
	// lis r14,5152
	ctx.r14.s64 = 337641472;
	// ori r14,r14,32772
	ctx.r14.u64 = ctx.r14.u64 | 32772;
	// stw r14,4732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4732, ctx.r14.u32);
	// li r14,198
	ctx.r14.s64 = 198;
	// stw r14,4736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4736, ctx.r14.u32);
	// lis r14,5152
	ctx.r14.s64 = 337641472;
	// ori r14,r14,32773
	ctx.r14.u64 = ctx.r14.u64 | 32773;
	// stw r14,4744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4744, ctx.r14.u32);
	// li r14,198
	ctx.r14.s64 = 198;
	// stw r14,4748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4748, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,4756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4756, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,4760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4760, ctx.r14.u32);
	// lis r14,-16382
	ctx.r14.s64 = -1073610752;
	// stw r14,4764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4764, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r14,4768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4768, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,4772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4772, ctx.r14.u32);
	// lis r14,-16382
	ctx.r14.s64 = -1073610752;
	// stw r14,4776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4776, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32770
	ctx.r14.u64 = ctx.r14.u64 | 32770;
	// stw r14,4780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4780, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,4784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4784, ctx.r14.u32);
	// lis r14,-16382
	ctx.r14.s64 = -1073610752;
	// stw r14,4788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4788, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32771
	ctx.r14.u64 = ctx.r14.u64 | 32771;
	// stw r14,4792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4792, ctx.r14.u32);
	// lis r14,177
	ctx.r14.s64 = 11599872;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,4796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4796, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// stw r14,4800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4800, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32772
	ctx.r14.u64 = ctx.r14.u64 | 32772;
	// stw r14,4804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4804, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,4808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4808, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// stw r14,4812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4812, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// ori r14,r14,32773
	ctx.r14.u64 = ctx.r14.u64 | 32773;
	// stw r14,4816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4816, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,4820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4820, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// stw r14,4824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4824, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// ori r14,r14,32774
	ctx.r14.u64 = ctx.r14.u64 | 32774;
	// stw r14,4828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4828, ctx.r14.u32);
	// lis r14,196
	ctx.r14.s64 = 12845056;
	// stw r8,4836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4836, ctx.r8.u32);
	// ori r14,r14,50176
	ctx.r14.u64 = ctx.r14.u64 | 50176;
	// stw r8,4848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4848, ctx.r8.u32);
	// stw r31,4888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4888, ctx.r31.u32);
	// stw r5,4892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4892, ctx.r5.u32);
	// stw r31,4896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4896, ctx.r31.u32);
	// stw r31,4900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4900, ctx.r31.u32);
	// stw r14,4832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4832, ctx.r14.u32);
	// lis r14,-14333
	ctx.r14.s64 = -939327488;
	// stw r31,4908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4908, ctx.r31.u32);
	// ori r14,r14,32775
	ctx.r14.u64 = ctx.r14.u64 | 32775;
	// stw r31,4948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4948, ctx.r31.u32);
	// stw r31,4952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4952, ctx.r31.u32);
	// stw r6,4960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4960, ctx.r6.u32);
	// stw r5,4972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4972, ctx.r5.u32);
	// stw r6,4976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4976, ctx.r6.u32);
	// stw r14,4840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4840, ctx.r14.u32);
	// lis r14,199
	ctx.r14.s64 = 13041664;
	// stw r4,4996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4996, ctx.r4.u32);
	// ori r14,r14,50944
	ctx.r14.u64 = ctx.r14.u64 | 50944;
	// stw r31,5004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5004, ctx.r31.u32);
	// stw r14,4844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4844, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3585
	ctx.r14.u64 = ctx.r14.u64 | 3585;
	// stw r14,4864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4864, ctx.r14.u32);
	// li r14,380
	ctx.r14.s64 = 380;
	// stw r14,4868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4868, ctx.r14.u32);
	// li r14,312
	ctx.r14.s64 = 312;
	// stw r14,4872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4872, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,4876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4876, ctx.r14.u32);
	// li r14,92
	ctx.r14.s64 = 92;
	// stw r14,4880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4880, ctx.r14.u32);
	// li r14,240
	ctx.r14.s64 = 240;
	// stw r14,4884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4884, ctx.r14.u32);
	// li r14,44
	ctx.r14.s64 = 44;
	// stw r14,4904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4904, ctx.r14.u32);
	// lis r14,4832
	ctx.r14.s64 = 316669952;
	// ori r14,r14,8
	ctx.r14.u64 = ctx.r14.u64 | 8;
	// stw r14,4912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4912, ctx.r14.u32);
	// lis r14,-16048
	ctx.r14.s64 = -1051721728;
	// stw r14,4916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4916, ctx.r14.u32);
	// lis r14,-16160
	ctx.r14.s64 = -1059061760;
	// stw r14,4920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4920, ctx.r14.u32);
	// lis r14,-16112
	ctx.r14.s64 = -1055916032;
	// stw r14,4924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4924, ctx.r14.u32);
	// lis r14,-16080
	ctx.r14.s64 = -1053818880;
	// stw r14,4928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4928, ctx.r14.u32);
	// lis r14,-16016
	ctx.r14.s64 = -1049624576;
	// stw r14,4932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4932, ctx.r14.u32);
	// lis r14,-16512
	ctx.r14.s64 = -1082130432;
	// stw r14,4936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4936, ctx.r14.u32);
	// lis r14,-16320
	ctx.r14.s64 = -1069547520;
	// stw r14,4940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4940, ctx.r14.u32);
	// lis r14,-16224
	ctx.r14.s64 = -1063256064;
	// stw r14,4944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4944, ctx.r14.u32);
	// li r14,144
	ctx.r14.s64 = 144;
	// stw r14,4956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4956, ctx.r14.u32);
	// li r14,91
	ctx.r14.s64 = 91;
	// stw r14,4964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4964, ctx.r14.u32);
	// lis r14,-2
	ctx.r14.s64 = -131072;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r14,4968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4968, ctx.r14.u32);
	// li r14,256
	ctx.r14.s64 = 256;
	// stw r14,4980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4980, ctx.r14.u32);
	// li r14,84
	ctx.r14.s64 = 84;
	// stw r14,4984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4984, ctx.r14.u32);
	// li r14,48
	ctx.r14.s64 = 48;
	// stw r14,4988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4988, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,4992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 4992, ctx.r14.u32);
	// li r14,68
	ctx.r14.s64 = 68;
	// stw r14,5000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5000, ctx.r14.u32);
	// lis r14,29285
	ctx.r14.s64 = 1919221760;
	// ori r14,r14,26451
	ctx.r14.u64 = ctx.r14.u64 | 26451;
	// stw r14,5008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5008, ctx.r14.u32);
	// lis r14,26721
	ctx.r14.s64 = 1751187456;
	// ori r14,r14,25711
	ctx.r14.u64 = ctx.r14.u64 | 25711;
	// stw r14,5012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5012, ctx.r14.u32);
	// lis r14,30541
	ctx.r14.s64 = 2001534976;
	// stw r7,5024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5024, ctx.r7.u32);
	// ori r14,r14,24944
	ctx.r14.u64 = ctx.r14.u64 | 24944;
	// stw r3,5032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5032, ctx.r3.u32);
	// stw r4,5036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5036, ctx.r4.u32);
	// stw r31,5040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5040, ctx.r31.u32);
	// stw r17,5048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5048, ctx.r17.u32);
	// stw r18,5052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5052, ctx.r18.u32);
	// stw r14,5016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5016, ctx.r14.u32);
	// lis r14,21353
	ctx.r14.s64 = 1399390208;
	// stw r19,5056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5056, ctx.r19.u32);
	// ori r14,r14,31333
	ctx.r14.u64 = ctx.r14.u64 | 31333;
	// stw r20,5060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5060, ctx.r20.u32);
	// stw r21,5064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5064, ctx.r21.u32);
	// stw r22,5068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5068, ctx.r22.u32);
	// stw r23,5072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5072, ctx.r23.u32);
	// stw r24,5076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5076, ctx.r24.u32);
	// stw r14,5020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5020, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r25,5080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5080, ctx.r25.u32);
	// stw r26,5084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5084, ctx.r26.u32);
	// stw r27,5088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5088, ctx.r27.u32);
	// stw r15,5092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5092, ctx.r15.u32);
	// stw r14,5028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5028, ctx.r14.u32);
	// lis r14,30323
	ctx.r14.s64 = 1987248128;
	// stw r7,5100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5100, ctx.r7.u32);
	// ori r14,r14,24371
	ctx.r14.u64 = ctx.r14.u64 | 24371;
	// stw r31,5108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5108, ctx.r31.u32);
	// stw r31,5112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5112, ctx.r31.u32);
	// stw r31,5116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5116, ctx.r31.u32);
	// stw r31,5124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5124, ctx.r31.u32);
	// stw r5,5128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5128, ctx.r5.u32);
	// stw r14,5044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5044, ctx.r14.u32);
	// lis r14,14649
	ctx.r14.s64 = 960036864;
	// stw r31,5140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5140, ctx.r31.u32);
	// ori r14,r14,11825
	ctx.r14.u64 = ctx.r14.u64 | 11825;
	// stw r14,5096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5096, ctx.r14.u32);
	// lis r14,113
	ctx.r14.s64 = 7405568;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,5104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5104, ctx.r14.u32);
	// li r14,16648
	ctx.r14.s64 = 16648;
	// stw r14,5120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5120, ctx.r14.u32);
	// li r14,2
	ctx.r14.s64 = 2;
	// stw r14,5132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5132, ctx.r14.u32);
	// li r14,14
	ctx.r14.s64 = 14;
	// stw r14,5136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5136, ctx.r14.u32);
	// li r14,656
	ctx.r14.s64 = 656;
	// stw r14,5144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5144, ctx.r14.u32);
	// lis r14,16
	ctx.r14.s64 = 1048576;
	// ori r14,r14,20484
	ctx.r14.u64 = ctx.r14.u64 | 20484;
	// stw r14,5148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5148, ctx.r14.u32);
	// lis r14,32
	ctx.r14.s64 = 2097152;
	// ori r14,r14,5
	ctx.r14.u64 = ctx.r14.u64 | 5;
	// stw r14,5152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5152, ctx.r14.u32);
	// li r14,12368
	ctx.r14.s64 = 12368;
	// stw r14,5156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5156, ctx.r14.u32);
	// lis r14,2
	ctx.r14.s64 = 131072;
	// ori r14,r14,12625
	ctx.r14.u64 = ctx.r14.u64 | 12625;
	// stw r14,5160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5160, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// ori r14,r14,12882
	ctx.r14.u64 = ctx.r14.u64 | 12882;
	// stw r14,5164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5164, ctx.r14.u32);
	// lis r14,6
	ctx.r14.s64 = 393216;
	// ori r14,r14,13139
	ctx.r14.u64 = ctx.r14.u64 | 13139;
	// stw r14,5168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5168, ctx.r14.u32);
	// lis r14,8
	ctx.r14.s64 = 524288;
	// ori r14,r14,13396
	ctx.r14.u64 = ctx.r14.u64 | 13396;
	// stw r14,5172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5172, ctx.r14.u32);
	// lis r14,10
	ctx.r14.s64 = 655360;
	// ori r14,r14,13653
	ctx.r14.u64 = ctx.r14.u64 | 13653;
	// stw r14,5176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5176, ctx.r14.u32);
	// lis r14,12
	ctx.r14.s64 = 786432;
	// ori r14,r14,13910
	ctx.r14.u64 = ctx.r14.u64 | 13910;
	// stw r14,5180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5180, ctx.r14.u32);
	// lis r14,13
	ctx.r14.s64 = 851968;
	// ori r14,r14,14167
	ctx.r14.u64 = ctx.r14.u64 | 14167;
	// stw r14,5184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5184, ctx.r14.u32);
	// li r14,12
	ctx.r14.s64 = 12;
	// stw r14,5188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5188, ctx.r14.u32);
	// li r14,4114
	ctx.r14.s64 = 4114;
	// stw r14,5192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5192, ctx.r14.u32);
	// li r14,13
	ctx.r14.s64 = 13;
	// stw r8,5252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5252, ctx.r8.u32);
	// stw r31,5300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5300, ctx.r31.u32);
	// stw r31,5312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5312, ctx.r31.u32);
	// stw r31,5320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5320, ctx.r31.u32);
	// stw r14,5196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5196, ctx.r14.u32);
	// li r14,4115
	ctx.r14.s64 = 4115;
	// stw r16,5340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5340, ctx.r16.u32);
	// stw r14,5200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5200, ctx.r14.u32);
	// li r14,14
	ctx.r14.s64 = 14;
	// stw r14,5204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5204, ctx.r14.u32);
	// li r14,4116
	ctx.r14.s64 = 4116;
	// stw r14,5208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5208, ctx.r14.u32);
	// li r14,15
	ctx.r14.s64 = 15;
	// stw r14,5212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5212, ctx.r14.u32);
	// li r14,4117
	ctx.r14.s64 = 4117;
	// stw r14,5216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5216, ctx.r14.u32);
	// li r14,16
	ctx.r14.s64 = 16;
	// stw r14,5220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5220, ctx.r14.u32);
	// li r14,4118
	ctx.r14.s64 = 4118;
	// stw r14,5224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5224, ctx.r14.u32);
	// li r14,17
	ctx.r14.s64 = 17;
	// stw r14,5228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5228, ctx.r14.u32);
	// li r14,4119
	ctx.r14.s64 = 4119;
	// stw r14,5232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5232, ctx.r14.u32);
	// li r14,4120
	ctx.r14.s64 = 4120;
	// stw r14,5236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5236, ctx.r14.u32);
	// li r14,4121
	ctx.r14.s64 = 4121;
	// stw r14,5240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5240, ctx.r14.u32);
	// lis r14,12293
	ctx.r14.s64 = 805634048;
	// ori r14,r14,8196
	ctx.r14.u64 = ctx.r14.u64 | 8196;
	// stw r14,5244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5244, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,5248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5248, ctx.r14.u32);
	// li r14,4102
	ctx.r14.s64 = 4102;
	// stw r14,5256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5256, ctx.r14.u32);
	// li r14,4608
	ctx.r14.s64 = 4608;
	// stw r14,5260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5260, ctx.r14.u32);
	// lis r14,-15360
	ctx.r14.s64 = -1006632960;
	// stw r14,5264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5264, ctx.r14.u32);
	// li r14,24583
	ctx.r14.s64 = 24583;
	// stw r14,5268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5268, ctx.r14.u32);
	// lis r14,24589
	ctx.r14.s64 = 1611464704;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,5272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5272, ctx.r14.u32);
	// lis r14,4608
	ctx.r14.s64 = 301989888;
	// stw r14,5276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5276, ctx.r14.u32);
	// li r14,24595
	ctx.r14.s64 = 24595;
	// stw r14,5280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5280, ctx.r14.u32);
	// lis r14,4121
	ctx.r14.s64 = 270073856;
	// ori r14,r14,4608
	ctx.r14.u64 = ctx.r14.u64 | 4608;
	// stw r14,5284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5284, ctx.r14.u32);
	// lis r14,8704
	ctx.r14.s64 = 570425344;
	// stw r14,5288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5288, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// stw r14,5292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5292, ctx.r14.u32);
	// li r14,3655
	ctx.r14.s64 = 3655;
	// stw r14,5296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5296, ctx.r14.u32);
	// lis r14,1528
	ctx.r14.s64 = 100139008;
	// ori r14,r14,4096
	ctx.r14.u64 = ctx.r14.u64 | 4096;
	// stw r14,5304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5304, ctx.r14.u32);
	// li r14,2696
	ctx.r14.s64 = 2696;
	// stw r14,5308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5308, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,32830
	ctx.r14.u64 = ctx.r14.u64 | 32830;
	// stw r14,5316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5316, ctx.r14.u32);
	// lis r14,-15871
	ctx.r14.s64 = -1040121856;
	// ori r14,r14,256
	ctx.r14.u64 = ctx.r14.u64 | 256;
	// stw r14,5324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5324, ctx.r14.u32);
	// lis r14,19472
	ctx.r14.s64 = 1276116992;
	// stw r14,5328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5328, ctx.r14.u32);
	// li r14,108
	ctx.r14.s64 = 108;
	// stw r14,5332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5332, ctx.r14.u32);
	// lis r14,-15872
	ctx.r14.s64 = -1040187392;
	// ori r14,r14,200
	ctx.r14.u64 = ctx.r14.u64 | 200;
	// stw r14,5336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5336, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// stw r14,5344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5344, ctx.r14.u32);
	// lis r14,-32512
	ctx.r14.s64 = -2130706432;
	// ori r14,r14,65024
	ctx.r14.u64 = ctx.r14.u64 | 65024;
	// stw r14,5348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5348, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// stw r28,5396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5396, ctx.r28.u32);
	// stw r28,5408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5408, ctx.r28.u32);
	// stw r28,5420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5420, ctx.r28.u32);
	// stw r28,5432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5432, ctx.r28.u32);
	// stw r14,5356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5356, ctx.r14.u32);
	// lis r14,-32512
	ctx.r14.s64 = -2130706432;
	// stw r28,5444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5444, ctx.r28.u32);
	// ori r14,r14,65280
	ctx.r14.u64 = ctx.r14.u64 | 65280;
	// stw r28,5456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5456, ctx.r28.u32);
	// lis r28,-14334
	ctx.r28.s64 = -939393024;
	// stw r30,5352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5352, ctx.r30.u32);
	// ori r28,r28,32768
	ctx.r28.u64 = ctx.r28.u64 | 32768;
	// stw r14,5360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5360, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// stw r28,5460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5460, ctx.r28.u32);
	// lis r28,177
	ctx.r28.s64 = 11599872;
	// stw r14,5364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5364, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r28,r28,50688
	ctx.r28.u64 = ctx.r28.u64 | 50688;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r28,5464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5464, ctx.r28.u32);
	// lis r28,-16382
	ctx.r28.s64 = -1073610752;
	// stw r14,5368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5368, ctx.r14.u32);
	// lis r14,-16382
	ctx.r14.s64 = -1073610752;
	// stw r28,5468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5468, ctx.r28.u32);
	// stw r14,5372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5372, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// stw r28,5480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5480, ctx.r28.u32);
	// stw r28,5492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5492, ctx.r28.u32);
	// lis r28,-14334
	ctx.r28.s64 = -939393024;
	// ori r28,r28,32771
	ctx.r28.u64 = ctx.r28.u64 | 32771;
	// stw r14,5376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5376, ctx.r14.u32);
	// lis r14,108
	ctx.r14.s64 = 7077888;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,5380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5380, ctx.r14.u32);
	// lis r14,-16383
	ctx.r14.s64 = -1073676288;
	// stw r14,5384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5384, ctx.r14.u32);
	// lis r14,5136
	ctx.r14.s64 = 336592896;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,5388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5388, ctx.r14.u32);
	// li r14,177
	ctx.r14.s64 = 177;
	// stw r14,5392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5392, ctx.r14.u32);
	// lis r14,5136
	ctx.r14.s64 = 336592896;
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r14,5400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5400, ctx.r14.u32);
	// li r14,177
	ctx.r14.s64 = 177;
	// stw r14,5404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5404, ctx.r14.u32);
	// lis r14,5136
	ctx.r14.s64 = 336592896;
	// ori r14,r14,32770
	ctx.r14.u64 = ctx.r14.u64 | 32770;
	// stw r14,5412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5412, ctx.r14.u32);
	// li r14,177
	ctx.r14.s64 = 177;
	// stw r14,5416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5416, ctx.r14.u32);
	// lis r14,5136
	ctx.r14.s64 = 336592896;
	// ori r14,r14,32771
	ctx.r14.u64 = ctx.r14.u64 | 32771;
	// stw r14,5424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5424, ctx.r14.u32);
	// li r14,177
	ctx.r14.s64 = 177;
	// stw r14,5428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5428, ctx.r14.u32);
	// lis r14,5136
	ctx.r14.s64 = 336592896;
	// ori r14,r14,32772
	ctx.r14.u64 = ctx.r14.u64 | 32772;
	// stw r14,5436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5436, ctx.r14.u32);
	// li r14,177
	ctx.r14.s64 = 177;
	// stw r14,5440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5440, ctx.r14.u32);
	// lis r14,5136
	ctx.r14.s64 = 336592896;
	// ori r14,r14,32773
	ctx.r14.u64 = ctx.r14.u64 | 32773;
	// stw r14,5448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5448, ctx.r14.u32);
	// li r14,177
	ctx.r14.s64 = 177;
	// stw r14,5452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5452, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,32769
	ctx.r14.u64 = ctx.r14.u64 | 32769;
	// stw r14,5472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5472, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,5476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5476, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// ori r14,r14,32770
	ctx.r14.u64 = ctx.r14.u64 | 32770;
	// stw r14,5484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5484, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,5488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5488, ctx.r14.u32);
	// stw r8,5540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5540, ctx.r8.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// stw r8,5552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5552, ctx.r8.u32);
	// lis r8,4138
	ctx.r8.s64 = 271187968;
	// stw r28,5496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5496, ctx.r28.u32);
	// lis r28,177
	ctx.r28.s64 = 11599872;
	// ori r8,r8,3584
	ctx.r8.u64 = ctx.r8.u64 | 3584;
	// stw r31,11416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11416, ctx.r31.u32);
	// ori r28,r28,50688
	ctx.r28.u64 = ctx.r28.u64 | 50688;
	// stw r5,11420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11420, ctx.r5.u32);
	// ori r14,r14,32772
	ctx.r14.u64 = ctx.r14.u64 | 32772;
	// stw r31,11424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11424, ctx.r31.u32);
	// stw r31,11428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11428, ctx.r31.u32);
	// stw r6,11432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11432, ctx.r6.u32);
	// stw r8,11392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11392, ctx.r8.u32);
	// li r8,368
	ctx.r8.s64 = 368;
	// stw r28,5500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5500, ctx.r28.u32);
	// lis r28,-16383
	ctx.r28.s64 = -1073676288;
	// stw r14,5508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5508, ctx.r14.u32);
	// lis r14,198
	ctx.r14.s64 = 12976128;
	// stw r31,11436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11436, ctx.r31.u32);
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r31,11444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11444, ctx.r31.u32);
	// stw r8,11396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11396, ctx.r8.u32);
	// li r8,648
	ctx.r8.s64 = 648;
	// stw r28,5504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5504, ctx.r28.u32);
	// stw r28,5516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5516, ctx.r28.u32);
	// stw r28,5528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5528, ctx.r28.u32);
	// lis r28,-14333
	ctx.r28.s64 = -939327488;
	// stw r14,5512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5512, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// stw r8,11400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11400, ctx.r8.u32);
	// li r8,24
	ctx.r8.s64 = 24;
	// ori r28,r28,32774
	ctx.r28.u64 = ctx.r28.u64 | 32774;
	// stw r31,11452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11452, ctx.r31.u32);
	// ori r14,r14,32773
	ctx.r14.u64 = ctx.r14.u64 | 32773;
	// stw r31,11456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11456, ctx.r31.u32);
	// stw r31,11460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11460, ctx.r31.u32);
	// stw r31,11464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11464, ctx.r31.u32);
	// stw r8,11404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11404, ctx.r8.u32);
	// li r8,76
	ctx.r8.s64 = 76;
	// stw r28,5532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5532, ctx.r28.u32);
	// lis r28,109
	ctx.r28.s64 = 7143424;
	// stw r14,5520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5520, ctx.r14.u32);
	// lis r14,27
	ctx.r14.s64 = 1769472;
	// ori r28,r28,27904
	ctx.r28.u64 = ctx.r28.u64 | 27904;
	// stw r6,11472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11472, ctx.r6.u32);
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r6,11488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11488, ctx.r6.u32);
	// stw r8,11408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11408, ctx.r8.u32);
	// li r8,304
	ctx.r8.s64 = 304;
	// stw r28,5536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5536, ctx.r28.u32);
	// lis r28,-14333
	ctx.r28.s64 = -939327488;
	// stw r14,5524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5524, ctx.r14.u32);
	// stw r8,11412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11412, ctx.r8.u32);
	// lis r8,8944
	ctx.r8.s64 = 586153984;
	// ori r28,r28,32775
	ctx.r28.u64 = ctx.r28.u64 | 32775;
	// ori r8,r8,4
	ctx.r8.u64 = ctx.r8.u64 | 4;
	// stw r28,5544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5544, ctx.r28.u32);
	// lis r28,25
	ctx.r28.s64 = 1638400;
	// stw r8,11440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11440, ctx.r8.u32);
	// lis r8,16256
	ctx.r8.s64 = 1065353216;
	// ori r28,r28,6400
	ctx.r28.u64 = ctx.r28.u64 | 6400;
	// stw r8,11448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11448, ctx.r8.u32);
	// li r8,224
	ctx.r8.s64 = 224;
	// stw r28,5548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 5548, ctx.r28.u32);
	// stw r8,11468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11468, ctx.r8.u32);
	// li r8,171
	ctx.r8.s64 = 171;
	// stw r8,11476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11476, ctx.r8.u32);
	// lis r8,-1
	ctx.r8.s64 = -65536;
	// ori r8,r8,768
	ctx.r8.u64 = ctx.r8.u64 | 768;
	// stw r8,11480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11480, ctx.r8.u32);
	// li r8,3
	ctx.r8.s64 = 3;
	// stw r8,11484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11484, ctx.r8.u32);
	// li r8,256
	ctx.r8.s64 = 256;
	// stw r8,11492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11492, ctx.r8.u32);
	// li r8,164
	ctx.r8.s64 = 164;
	// stw r8,11496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11496, ctx.r8.u32);
	// li r8,88
	ctx.r8.s64 = 88;
	// stw r8,11500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11500, ctx.r8.u32);
	// lis r8,2
	ctx.r8.s64 = 131072;
	// ori r8,r8,20
	ctx.r8.u64 = ctx.r8.u64 | 20;
	// stw r4,11508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11508, ctx.r4.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// stw r31,11516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11516, ctx.r31.u32);
	// lis r28,2
	ctx.r28.s64 = 131072;
	// stw r4,11528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11528, ctx.r4.u32);
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r31,11536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11536, ctx.r31.u32);
	// stw r31,11556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11556, ctx.r31.u32);
	// stw r8,11504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11504, ctx.r8.u32);
	// li r8,96
	ctx.r8.s64 = 96;
	// stw r4,11576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11576, ctx.r4.u32);
	// stw r28,11548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11548, ctx.r28.u32);
	// stw r14,11572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11572, ctx.r14.u32);
	// lis r14,29537
	ctx.r14.s64 = 1935736832;
	// stw r31,11580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11580, ctx.r31.u32);
	// stw r8,11512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11512, ctx.r8.u32);
	// li r8,112
	ctx.r8.s64 = 112;
	// ori r14,r14,28016
	ctx.r14.u64 = ctx.r14.u64 | 28016;
	// stw r3,11600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11600, ctx.r3.u32);
	// stw r4,11604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11604, ctx.r4.u32);
	// stw r31,11608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11608, ctx.r31.u32);
	// stw r28,11628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11628, ctx.r28.u32);
	// stw r8,11520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11520, ctx.r8.u32);
	// lis r8,3
	ctx.r8.s64 = 196608;
	// stw r14,11584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11584, ctx.r14.u32);
	// lis r14,18273
	ctx.r14.s64 = 1197539328;
	// ori r8,r8,10
	ctx.r8.u64 = ctx.r8.u64 | 10;
	// stw r31,11632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11632, ctx.r31.u32);
	// ori r14,r14,30067
	ctx.r14.u64 = ctx.r14.u64 | 30067;
	// stw r17,11640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11640, ctx.r17.u32);
	// stw r18,11644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11644, ctx.r18.u32);
	// stw r19,11648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11648, ctx.r19.u32);
	// stw r20,11652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11652, ctx.r20.u32);
	// stw r8,11524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11524, ctx.r8.u32);
	// li r8,124
	ctx.r8.s64 = 124;
	// stw r14,11588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11588, ctx.r14.u32);
	// lis r14,29440
	ctx.r14.s64 = 1929379840;
	// stw r21,11656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11656, ctx.r21.u32);
	// ori r14,r14,43947
	ctx.r14.u64 = ctx.r14.u64 | 43947;
	// stw r22,11660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11660, ctx.r22.u32);
	// stw r23,11664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11664, ctx.r23.u32);
	// stw r8,11532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11532, ctx.r8.u32);
	// li r8,140
	ctx.r8.s64 = 140;
	// stw r24,11668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11668, ctx.r24.u32);
	// stw r25,11672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11672, ctx.r25.u32);
	// stw r14,11592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11592, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// stw r26,11676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11676, ctx.r26.u32);
	// stw r8,11540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11540, ctx.r8.u32);
	// lis r8,2
	ctx.r8.s64 = 131072;
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// stw r27,11680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11680, ctx.r27.u32);
	// ori r8,r8,22
	ctx.r8.u64 = ctx.r8.u64 | 22;
	// stw r15,11684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11684, ctx.r15.u32);
	// stw r14,11596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11596, ctx.r14.u32);
	// lis r14,30565
	ctx.r14.s64 = 2003107840;
	// stw r8,11544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11544, ctx.r8.u32);
	// li r8,148
	ctx.r8.s64 = 148;
	// ori r14,r14,26983
	ctx.r14.u64 = ctx.r14.u64 | 26983;
	// stw r8,11552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11552, ctx.r8.u32);
	// lis r8,28518
	ctx.r8.s64 = 1868955648;
	// stw r14,11612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11612, ctx.r14.u32);
	// lis r14,26740
	ctx.r14.s64 = 1752432640;
	// ori r8,r8,26227
	ctx.r8.u64 = ctx.r8.u64 | 26227;
	// ori r14,r14,171
	ctx.r14.u64 = ctx.r14.u64 | 171;
	// stw r8,11560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11560, ctx.r8.u32);
	// lis r8,25972
	ctx.r8.s64 = 1702100992;
	// stw r14,11616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11616, ctx.r14.u32);
	// ori r8,r8,22528
	ctx.r8.u64 = ctx.r8.u64 | 22528;
	// stw r8,11564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11564, ctx.r8.u32);
	// lis r8,1
	ctx.r8.s64 = 65536;
	// ori r8,r8,3
	ctx.r8.u64 = ctx.r8.u64 | 3;
	// stw r8,11568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11568, ctx.r8.u32);
	// stw r8,11620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11620, ctx.r8.u32);
	// lis r8,1
	ctx.r8.s64 = 65536;
	// ori r8,r8,4
	ctx.r8.u64 = ctx.r8.u64 | 4;
	// stw r8,11624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11624, ctx.r8.u32);
	// lis r8,28787
	ctx.r8.s64 = 1886584832;
	// ori r8,r8,24371
	ctx.r8.u64 = ctx.r8.u64 | 24371;
	// stw r8,11636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11636, ctx.r8.u32);
	// lis r8,14649
	ctx.r8.s64 = 960036864;
	// stw r7,11692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11692, ctx.r7.u32);
	// li r28,24610
	ctx.r28.s64 = 24610;
	// stw r31,11704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11704, ctx.r31.u32);
	// ori r8,r8,11825
	ctx.r8.u64 = ctx.r8.u64 | 11825;
	// stw r31,11708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11708, ctx.r31.u32);
	// stw r31,11716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11716, ctx.r31.u32);
	// stw r5,11724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11724, ctx.r5.u32);
	// stw r31,11784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11784, ctx.r31.u32);
	// stw r28,11796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11796, ctx.r28.u32);
	// lis r28,24616
	ctx.r28.s64 = 1613234176;
	// stw r8,11688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11688, ctx.r8.u32);
	// lis r8,4096
	ctx.r8.s64 = 268435456;
	// ori r28,r28,4608
	ctx.r28.u64 = ctx.r28.u64 | 4608;
	// stw r29,11824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11824, ctx.r29.u32);
	// ori r8,r8,3840
	ctx.r8.u64 = ctx.r8.u64 | 3840;
	// stw r29,11836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11836, ctx.r29.u32);
	// stw r28,11800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11800, ctx.r28.u32);
	// stw r8,11696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11696, ctx.r8.u32);
	// li r8,4
	ctx.r8.s64 = 4;
	// stw r8,11700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11700, ctx.r8.u32);
	// li r8,16648
	ctx.r8.s64 = 16648;
	// stw r8,11712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11712, ctx.r8.u32);
	// lis r8,255
	ctx.r8.s64 = 16711680;
	// ori r8,r8,255
	ctx.r8.u64 = ctx.r8.u64 | 255;
	// stw r8,11720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11720, ctx.r8.u32);
	// li r8,12368
	ctx.r8.s64 = 12368;
	// stw r8,11728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11728, ctx.r8.u32);
	// li r8,12625
	ctx.r8.s64 = 12625;
	// stw r8,11732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11732, ctx.r8.u32);
	// li r8,12882
	ctx.r8.s64 = 12882;
	// stw r8,11736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11736, ctx.r8.u32);
	// li r8,13139
	ctx.r8.s64 = 13139;
	// stw r8,11740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11740, ctx.r8.u32);
	// li r8,13396
	ctx.r8.s64 = 13396;
	// stw r8,11744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11744, ctx.r8.u32);
	// li r8,13653
	ctx.r8.s64 = 13653;
	// stw r8,11748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11748, ctx.r8.u32);
	// li r8,13910
	ctx.r8.s64 = 13910;
	// stw r8,11752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11752, ctx.r8.u32);
	// li r8,14167
	ctx.r8.s64 = 14167;
	// stw r8,11756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11756, ctx.r8.u32);
	// li r8,24581
	ctx.r8.s64 = 24581;
	// stw r8,11760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11760, ctx.r8.u32);
	// lis r8,24587
	ctx.r8.s64 = 1611333632;
	// ori r8,r8,4608
	ctx.r8.u64 = ctx.r8.u64 | 4608;
	// stw r8,11764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11764, ctx.r8.u32);
	// lis r8,4608
	ctx.r8.s64 = 301989888;
	// ori r8,r8,1364
	ctx.r8.u64 = ctx.r8.u64 | 1364;
	// stw r8,11768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11768, ctx.r8.u32);
	// lis r8,1365
	ctx.r8.s64 = 89456640;
	// ori r8,r8,24593
	ctx.r8.u64 = ctx.r8.u64 | 24593;
	// stw r8,11772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11772, ctx.r8.u32);
	// lis r8,20503
	ctx.r8.s64 = 1343684608;
	// ori r8,r8,4608
	ctx.r8.u64 = ctx.r8.u64 | 4608;
	// stw r8,11776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11776, ctx.r8.u32);
	// lis r8,4608
	ctx.r8.s64 = 301989888;
	// ori r8,r8,341
	ctx.r8.u64 = ctx.r8.u64 | 341;
	// stw r8,11780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11780, ctx.r8.u32);
	// lis r8,24604
	ctx.r8.s64 = 1612447744;
	// ori r8,r8,50176
	ctx.r8.u64 = ctx.r8.u64 | 50176;
	// stw r8,11788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11788, ctx.r8.u32);
	// lis r8,4608
	ctx.r8.s64 = 301989888;
	// stw r8,11792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11792, ctx.r8.u32);
	// stw r8,11804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11804, ctx.r8.u32);
	// li r8,24622
	ctx.r8.s64 = 24622;
	// stw r8,11808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11808, ctx.r8.u32);
	// lis r8,8244
	ctx.r8.s64 = 540278784;
	// ori r8,r8,4608
	ctx.r8.u64 = ctx.r8.u64 | 4608;
	// stw r8,11812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11812, ctx.r8.u32);
	// lis r8,8704
	ctx.r8.s64 = 570425344;
	// stw r8,11816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11816, ctx.r8.u32);
	// lis r8,-14324
	ctx.r8.s64 = -938737664;
	// stw r8,11820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11820, ctx.r8.u32);
	// lis r8,-32764
	ctx.r8.s64 = -2147221504;
	// ori r8,r8,5120
	ctx.r8.u64 = ctx.r8.u64 | 5120;
	// stw r8,11828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11828, ctx.r8.u32);
	// lis r8,-14324
	ctx.r8.s64 = -938737664;
	// ori r8,r8,1
	ctx.r8.u64 = ctx.r8.u64 | 1;
	// stw r8,11832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11832, ctx.r8.u32);
	// lis r8,-32763
	ctx.r8.s64 = -2147155968;
	// ori r8,r8,5120
	ctx.r8.u64 = ctx.r8.u64 | 5120;
	// stw r29,11848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11848, ctx.r29.u32);
	// lis r28,-24576
	ctx.r28.s64 = -1610612736;
	// stw r11,11908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11908, ctx.r11.u32);
	// stw r9,11912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11912, ctx.r9.u32);
	// ori r28,r28,5126
	ctx.r28.u64 = ctx.r28.u64 | 5126;
	// stw r11,11920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11920, ctx.r11.u32);
	// stw r9,11924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11924, ctx.r9.u32);
	// stw r8,11840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11840, ctx.r8.u32);
	// lis r8,-14324
	ctx.r8.s64 = -938737664;
	// stw r11,11932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11932, ctx.r11.u32);
	// ori r8,r8,2
	ctx.r8.u64 = ctx.r8.u64 | 2;
	// stw r9,11936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11936, ctx.r9.u32);
	// stw r28,11864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11864, ctx.r28.u32);
	// lis r28,1100
	ctx.r28.s64 = 72089600;
	// stw r11,11944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11944, ctx.r11.u32);
	// ori r28,r28,774
	ctx.r28.u64 = ctx.r28.u64 | 774;
	// stw r9,11948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11948, ctx.r9.u32);
	// stw r11,11956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11956, ctx.r11.u32);
	// stw r8,11844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11844, ctx.r8.u32);
	// lis r8,-32761
	ctx.r8.s64 = -2147024896;
	// stw r9,11960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11960, ctx.r9.u32);
	// ori r8,r8,5120
	ctx.r8.u64 = ctx.r8.u64 | 5120;
	// stw r11,11968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11968, ctx.r11.u32);
	// stw r28,11868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11868, ctx.r28.u32);
	// lis r28,-24574
	ctx.r28.s64 = -1610481664;
	// stw r9,11972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11972, ctx.r9.u32);
	// ori r28,r28,5126
	ctx.r28.u64 = ctx.r28.u64 | 5126;
	// stw r11,11980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11980, ctx.r11.u32);
	// stw r9,11984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11984, ctx.r9.u32);
	// stw r8,11852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11852, ctx.r8.u32);
	// lis r8,5132
	ctx.r8.s64 = 336330752;
	// stw r11,11992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11992, ctx.r11.u32);
	// ori r8,r8,7
	ctx.r8.u64 = ctx.r8.u64 | 7;
	// stw r9,11996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11996, ctx.r9.u32);
	// stw r28,11888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11888, ctx.r28.u32);
	// lis r28,1164
	ctx.r28.s64 = 76283904;
	// ori r28,r28,772
	ctx.r28.u64 = ctx.r28.u64 | 772;
	// stw r8,11856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11856, ctx.r8.u32);
	// lis r8,172
	ctx.r8.s64 = 11272192;
	// ori r8,r8,44140
	ctx.r8.u64 = ctx.r8.u64 | 44140;
	// stw r28,11892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11892, ctx.r28.u32);
	// stw r8,11860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11860, ctx.r8.u32);
	// stw r8,11872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11872, ctx.r8.u32);
	// lis r8,-32767
	ctx.r8.s64 = -2147418112;
	// ori r8,r8,5140
	ctx.r8.u64 = ctx.r8.u64 | 5140;
	// stw r8,11876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11876, ctx.r8.u32);
	// lis r8,5132
	ctx.r8.s64 = 336330752;
	// ori r8,r8,5
	ctx.r8.u64 = ctx.r8.u64 | 5;
	// stw r8,11880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11880, ctx.r8.u32);
	// lis r8,172
	ctx.r8.s64 = 11272192;
	// ori r8,r8,44209
	ctx.r8.u64 = ctx.r8.u64 | 44209;
	// stw r8,11884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11884, ctx.r8.u32);
	// stw r8,11896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11896, ctx.r8.u32);
	// lis r8,-32765
	ctx.r8.s64 = -2147287040;
	// ori r8,r8,5140
	ctx.r8.u64 = ctx.r8.u64 | 5140;
	// stw r8,11900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11900, ctx.r8.u32);
	// lis r8,4264
	ctx.r8.s64 = 279445504;
	// ori r8,r8,32897
	ctx.r8.u64 = ctx.r8.u64 | 32897;
	// stw r8,11904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11904, ctx.r8.u32);
	// lis r8,-18264
	ctx.r8.s64 = -1196949504;
	// ori r8,r8,16513
	ctx.r8.u64 = ctx.r8.u64 | 16513;
	// stw r8,11916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11916, ctx.r8.u32);
	// lis r8,4264
	ctx.r8.s64 = 279445504;
	// ori r8,r8,37025
	ctx.r8.u64 = ctx.r8.u64 | 37025;
	// stw r8,11928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11928, ctx.r8.u32);
	// lis r8,-18264
	ctx.r8.s64 = -1196949504;
	// ori r8,r8,20641
	ctx.r8.u64 = ctx.r8.u64 | 20641;
	// stw r8,11940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11940, ctx.r8.u32);
	// lis r8,4264
	ctx.r8.s64 = 279445504;
	// ori r8,r8,41153
	ctx.r8.u64 = ctx.r8.u64 | 41153;
	// stw r8,11952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11952, ctx.r8.u32);
	// lis r8,-18264
	ctx.r8.s64 = -1196949504;
	// ori r8,r8,24769
	ctx.r8.u64 = ctx.r8.u64 | 24769;
	// stw r8,11964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11964, ctx.r8.u32);
	// lis r8,4264
	ctx.r8.s64 = 279445504;
	// ori r8,r8,45281
	ctx.r8.u64 = ctx.r8.u64 | 45281;
	// stw r8,11976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11976, ctx.r8.u32);
	// lis r8,-18264
	ctx.r8.s64 = -1196949504;
	// ori r8,r8,28897
	ctx.r8.u64 = ctx.r8.u64 | 28897;
	// stw r8,11988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 11988, ctx.r8.u32);
	// lis r8,4264
	ctx.r8.s64 = 279445504;
	// stw r11,12004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12004, ctx.r11.u32);
	// lis r28,-16369
	ctx.r28.s64 = -1072758784;
	// stw r9,12008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12008, ctx.r9.u32);
	// ori r8,r8,53281
	ctx.r8.u64 = ctx.r8.u64 | 53281;
	// stw r11,12016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12016, ctx.r11.u32);
	// ori r28,r28,3584
	ctx.r28.u64 = ctx.r28.u64 | 3584;
	// stw r9,12020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12020, ctx.r9.u32);
	// lis r14,188
	ctx.r14.s64 = 12320768;
	// stw r11,12028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12028, ctx.r11.u32);
	// stw r9,12032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12032, ctx.r9.u32);
	// ori r14,r14,28507
	ctx.r14.u64 = ctx.r14.u64 | 28507;
	// stw r11,12040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12040, ctx.r11.u32);
	// stw r8,12000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12000, ctx.r8.u32);
	// lis r8,-18264
	ctx.r8.s64 = -1196949504;
	// stw r28,12128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12128, ctx.r28.u32);
	// lis r28,-16371
	ctx.r28.s64 = -1072889856;
	// ori r8,r8,49249
	ctx.r8.u64 = ctx.r8.u64 | 49249;
	// stw r9,12044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12044, ctx.r9.u32);
	// ori r28,r28,3072
	ctx.r28.u64 = ctx.r28.u64 | 3072;
	// stw r11,12052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12052, ctx.r11.u32);
	// stw r9,12056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12056, ctx.r9.u32);
	// stw r11,12064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12064, ctx.r11.u32);
	// stw r9,12068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12068, ctx.r9.u32);
	// stw r8,12012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12012, ctx.r8.u32);
	// lis r8,4264
	ctx.r8.s64 = 279445504;
	// stw r28,12140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12140, ctx.r28.u32);
	// lis r28,-14321
	ctx.r28.s64 = -938541056;
	// ori r8,r8,61441
	ctx.r8.u64 = ctx.r8.u64 | 61441;
	// stw r11,12076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12076, ctx.r11.u32);
	// ori r28,r28,13
	ctx.r28.u64 = ctx.r28.u64 | 13;
	// stw r9,12080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12080, ctx.r9.u32);
	// stw r11,12088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12088, ctx.r11.u32);
	// stw r9,12092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12092, ctx.r9.u32);
	// stw r10,12096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12096, ctx.r10.u32);
	// stw r8,12024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12024, ctx.r8.u32);
	// lis r8,-18264
	ctx.r8.s64 = -1196949504;
	// stw r28,12144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12144, ctx.r28.u32);
	// lis r28,188
	ctx.r28.s64 = 12320768;
	// ori r8,r8,57409
	ctx.r8.u64 = ctx.r8.u64 | 57409;
	// stw r31,12100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12100, ctx.r31.u32);
	// ori r28,r28,45702
	ctx.r28.u64 = ctx.r28.u64 | 45702;
	// stw r16,12108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12108, ctx.r16.u32);
	// stw r31,12112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12112, ctx.r31.u32);
	// stw r31,12124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12124, ctx.r31.u32);
	// stw r30,12132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12132, ctx.r30.u32);
	// stw r8,12036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12036, ctx.r8.u32);
	// lis r8,4264
	ctx.r8.s64 = 279445504;
	// stw r28,12148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12148, ctx.r28.u32);
	// lis r28,27903
	ctx.r28.s64 = 1828651008;
	// ori r8,r8,8257
	ctx.r8.u64 = ctx.r8.u64 | 8257;
	// stw r31,12136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12136, ctx.r31.u32);
	// ori r28,r28,770
	ctx.r28.u64 = ctx.r28.u64 | 770;
	// stw r30,12156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12156, ctx.r30.u32);
	// stw r14,12160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12160, ctx.r14.u32);
	// stw r8,12048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12048, ctx.r8.u32);
	// lis r8,-18264
	ctx.r8.s64 = -1196949504;
	// stw r28,12152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12152, ctx.r28.u32);
	// ori r8,r8,4129
	ctx.r8.u64 = ctx.r8.u64 | 4129;
	// stw r28,12164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12164, ctx.r28.u32);
	// lis r28,-14329
	ctx.r28.s64 = -939065344;
	// ori r28,r28,12
	ctx.r28.u64 = ctx.r28.u64 | 12;
	// stw r8,12060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12060, ctx.r8.u32);
	// lis r8,4264
	ctx.r8.s64 = 279445504;
	// ori r8,r8,12385
	ctx.r8.u64 = ctx.r8.u64 | 12385;
	// stw r28,12168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12168, ctx.r28.u32);
	// lis r28,176
	ctx.r28.s64 = 11534336;
	// ori r28,r28,7116
	ctx.r28.u64 = ctx.r28.u64 | 7116;
	// stw r8,12072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12072, ctx.r8.u32);
	// lis r8,-18264
	ctx.r8.s64 = -1196949504;
	// ori r8,r8,1
	ctx.r8.u64 = ctx.r8.u64 | 1;
	// stw r28,12172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12172, ctx.r28.u32);
	// stw r8,12084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12084, ctx.r8.u32);
	// lis r8,-16381
	ctx.r8.s64 = -1073545216;
	// stw r8,12104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12104, ctx.r8.u32);
	// lis r8,-16382
	ctx.r8.s64 = -1073610752;
	// ori r8,r8,256
	ctx.r8.u64 = ctx.r8.u64 | 256;
	// stw r8,12116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12116, ctx.r8.u32);
	// lis r8,-14321
	ctx.r8.s64 = -938541056;
	// ori r8,r8,3
	ctx.r8.u64 = ctx.r8.u64 | 3;
	// stw r8,12120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12120, ctx.r8.u32);
	// lis r14,-14329
	ctx.r14.s64 = -939065344;
	// stw r16,12216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12216, ctx.r16.u32);
	// lis r28,27903
	ctx.r28.s64 = 1828651008;
	// stw r30,12228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12228, ctx.r30.u32);
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r8,12240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12240, ctx.r8.u32);
	// ori r28,r28,258
	ctx.r28.u64 = ctx.r28.u64 | 258;
	// stw r10,12252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12252, ctx.r10.u32);
	// stw r14,12180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12180, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// stw r28,12176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12176, ctx.r28.u32);
	// ori r14,r14,27665
	ctx.r14.u64 = ctx.r14.u64 | 27665;
	// stw r28,12188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12188, ctx.r28.u32);
	// lis r28,-14329
	ctx.r28.s64 = -939065344;
	// ori r28,r28,2
	ctx.r28.u64 = ctx.r28.u64 | 2;
	// stw r14,12184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12184, ctx.r14.u32);
	// lis r14,-14329
	ctx.r14.s64 = -939065344;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r28,12192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12192, ctx.r28.u32);
	// lis r28,176
	ctx.r28.s64 = 11534336;
	// ori r28,r28,45329
	ctx.r28.u64 = ctx.r28.u64 | 45329;
	// stw r14,12204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12204, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,50892
	ctx.r14.u64 = ctx.r14.u64 | 50892;
	// stw r28,12196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12196, ctx.r28.u32);
	// lis r28,27903
	ctx.r28.s64 = 1828651008;
	// ori r28,r28,269
	ctx.r28.u64 = ctx.r28.u64 | 269;
	// stw r14,12208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12208, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,50753
	ctx.r14.u64 = ctx.r14.u64 | 50753;
	// stw r28,12200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12200, ctx.r28.u32);
	// stw r28,12212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12212, ctx.r28.u32);
	// stw r14,12220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12220, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,1
	ctx.r14.u64 = ctx.r14.u64 | 1;
	// stw r14,12224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12224, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,45377
	ctx.r14.u64 = ctx.r14.u64 | 45377;
	// stw r14,12232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12232, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r14,12236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12236, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,27713
	ctx.r14.u64 = ctx.r14.u64 | 27713;
	// stw r14,12244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12244, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,3
	ctx.r14.u64 = ctx.r14.u64 | 3;
	// stw r14,12248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12248, ctx.r14.u32);
	// lis r14,176
	ctx.r14.s64 = 11534336;
	// ori r14,r14,6977
	ctx.r14.u64 = ctx.r14.u64 | 6977;
	// stw r14,12256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12256, ctx.r14.u32);
	// lis r14,27903
	ctx.r14.s64 = 1828651008;
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// stw r14,12260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12260, ctx.r14.u32);
	// lis r14,-14328
	ctx.r14.s64 = -938999808;
	// stw r14,12264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12264, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,12268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12268, ctx.r14.u32);
	// lis r14,-28928
	ctx.r14.s64 = -1895825408;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,12272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12272, ctx.r14.u32);
	// lis r14,-14335
	ctx.r14.s64 = -939458560;
	// stw r14,12276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12276, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,12280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12280, ctx.r14.u32);
	// lis r14,-28925
	ctx.r14.s64 = -1895628800;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,12284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12284, ctx.r14.u32);
	// lis r14,-14334
	ctx.r14.s64 = -939393024;
	// stw r14,12288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12288, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,12292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12292, ctx.r14.u32);
	// lis r14,-28926
	ctx.r14.s64 = -1895694336;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,12296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12296, ctx.r14.u32);
	// lis r14,-14332
	ctx.r14.s64 = -939261952;
	// stw r14,12300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12300, ctx.r14.u32);
	// lis r14,85
	ctx.r14.s64 = 5570560;
	// stw r14,12304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12304, ctx.r14.u32);
	// lis r14,-28927
	ctx.r14.s64 = -1895759872;
	// ori r14,r14,5632
	ctx.r14.u64 = ctx.r14.u64 | 5632;
	// stw r14,12308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12308, ctx.r14.u32);
	// lis r14,-16373
	ctx.r14.s64 = -1073020928;
	// stw r16,12312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12312, ctx.r16.u32);
	// ori r14,r14,1792
	ctx.r14.u64 = ctx.r14.u64 | 1792;
	// stw r31,12316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12316, ctx.r31.u32);
	// stw r30,12324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12324, ctx.r30.u32);
	// stw r31,12328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12328, ctx.r31.u32);
	// stw r8,12336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12336, ctx.r8.u32);
	// stw r31,12340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12340, ctx.r31.u32);
	// stw r14,12320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12320, ctx.r14.u32);
	// lis r14,-16374
	ctx.r14.s64 = -1073086464;
	// stw r31,12352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12352, ctx.r31.u32);
	// ori r14,r14,1536
	ctx.r14.u64 = ctx.r14.u64 | 1536;
	// stw r10,12360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12360, ctx.r10.u32);
	// stw r10,12372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12372, ctx.r10.u32);
	// stw r10,12384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12384, ctx.r10.u32);
	// stw r31,12440(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12440, ctx.r31.u32);
	// stw r5,12444(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12444, ctx.r5.u32);
	// stw r14,12332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12332, ctx.r14.u32);
	// lis r14,-16375
	ctx.r14.s64 = -1073152000;
	// stw r31,12448(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12448, ctx.r31.u32);
	// ori r14,r14,1280
	ctx.r14.u64 = ctx.r14.u64 | 1280;
	// stw r31,12452(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12452, ctx.r31.u32);
	// stw r6,12456(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12456, ctx.r6.u32);
	// stw r31,12460(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12460, ctx.r31.u32);
	// stw r31,12468(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12468, ctx.r31.u32);
	// stw r31,12476(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12476, ctx.r31.u32);
	// stw r14,12344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12344, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// stw r31,12480(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12480, ctx.r31.u32);
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r31,12484(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12484, ctx.r31.u32);
	// stw r31,12488(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12488, ctx.r31.u32);
	// stw r14,12348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12348, ctx.r14.u32);
	// lis r14,-16376
	ctx.r14.s64 = -1073217536;
	// ori r14,r14,1024
	ctx.r14.u64 = ctx.r14.u64 | 1024;
	// stw r14,12356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12356, ctx.r14.u32);
	// li r14,27648
	ctx.r14.s64 = 27648;
	// stw r14,12364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12364, ctx.r14.u32);
	// lis r14,-21756
	ctx.r14.s64 = -1425801216;
	// ori r14,r14,5888
	ctx.r14.u64 = ctx.r14.u64 | 5888;
	// stw r14,12368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12368, ctx.r14.u32);
	// lis r14,0
	ctx.r14.s64 = 0;
	// ori r14,r14,45312
	ctx.r14.u64 = ctx.r14.u64 | 45312;
	// stw r14,12376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12376, ctx.r14.u32);
	// lis r14,-21757
	ctx.r14.s64 = -1425866752;
	// ori r14,r14,5888
	ctx.r14.u64 = ctx.r14.u64 | 5888;
	// stw r14,12380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12380, ctx.r14.u32);
	// lis r14,0
	ctx.r14.s64 = 0;
	// ori r14,r14,50688
	ctx.r14.u64 = ctx.r14.u64 | 50688;
	// stw r14,12388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12388, ctx.r14.u32);
	// lis r14,-21758
	ctx.r14.s64 = -1425932288;
	// ori r14,r14,5888
	ctx.r14.u64 = ctx.r14.u64 | 5888;
	// stw r14,12392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12392, ctx.r14.u32);
	// lis r14,-14321
	ctx.r14.s64 = -938541056;
	// ori r14,r14,32768
	ctx.r14.u64 = ctx.r14.u64 | 32768;
	// stw r14,12396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12396, ctx.r14.u32);
	// li r14,6912
	ctx.r14.s64 = 6912;
	// stw r14,12400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12400, ctx.r14.u32);
	// lis r14,-21759
	ctx.r14.s64 = -1425997824;
	// ori r14,r14,5888
	ctx.r14.u64 = ctx.r14.u64 | 5888;
	// stw r14,12404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12404, ctx.r14.u32);
	// lis r14,4138
	ctx.r14.s64 = 271187968;
	// ori r14,r14,3584
	ctx.r14.u64 = ctx.r14.u64 | 3584;
	// stw r14,12416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12416, ctx.r14.u32);
	// li r14,368
	ctx.r14.s64 = 368;
	// stw r14,12420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12420, ctx.r14.u32);
	// li r14,648
	ctx.r14.s64 = 648;
	// stw r14,12424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12424, ctx.r14.u32);
	// li r14,24
	ctx.r14.s64 = 24;
	// stw r14,12428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12428, ctx.r14.u32);
	// li r14,76
	ctx.r14.s64 = 76;
	// stw r14,12432(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12432, ctx.r14.u32);
	// li r14,304
	ctx.r14.s64 = 304;
	// stw r14,12436(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12436, ctx.r14.u32);
	// lis r14,8944
	ctx.r14.s64 = 586153984;
	// ori r14,r14,4
	ctx.r14.u64 = ctx.r14.u64 | 4;
	// stw r14,12464(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12464, ctx.r14.u32);
	// lis r14,16256
	ctx.r14.s64 = 1065353216;
	// stw r14,12472(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12472, ctx.r14.u32);
	// li r14,224
	ctx.r14.s64 = 224;
	// stw r6,12496(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12496, ctx.r6.u32);
	// stw r6,12512(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12512, ctx.r6.u32);
	// li r6,256
	ctx.r6.s64 = 256;
	// stw r14,12492(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12492, ctx.r14.u32);
	// li r14,171
	ctx.r14.s64 = 171;
	// stw r4,12532(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12532, ctx.r4.u32);
	// stw r4,12552(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12552, ctx.r4.u32);
	// stw r4,12600(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12600, ctx.r4.u32);
	// stw r6,12516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12516, ctx.r6.u32);
	// li r6,164
	ctx.r6.s64 = 164;
	// stw r14,12500(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12500, ctx.r14.u32);
	// lis r14,-1
	ctx.r14.s64 = -65536;
	// stw r4,12628(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12628, ctx.r4.u32);
	// lis r4,30565
	ctx.r4.s64 = 2003107840;
	// ori r14,r14,768
	ctx.r14.u64 = ctx.r14.u64 | 768;
	// stw r3,12624(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12624, ctx.r3.u32);
	// ori r3,r4,26983
	ctx.r3.u64 = ctx.r4.u64 | 26983;
	// stw r31,12540(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12540, ctx.r31.u32);
	// stw r6,12520(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12520, ctx.r6.u32);
	// li r6,88
	ctx.r6.s64 = 88;
	// lis r4,26740
	ctx.r4.s64 = 1752432640;
	// stw r31,12560(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12560, ctx.r31.u32);
	// stw r31,12580(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12580, ctx.r31.u32);
	// stw r14,12504(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12504, ctx.r14.u32);
	// li r14,3
	ctx.r14.s64 = 3;
	// stw r3,12636(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12636, ctx.r3.u32);
	// ori r3,r4,171
	ctx.r3.u64 = ctx.r4.u64 | 171;
	// stw r6,12524(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12524, ctx.r6.u32);
	// lis r6,2
	ctx.r6.s64 = 131072;
	// stw r31,12604(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12604, ctx.r31.u32);
	// ori r6,r6,21
	ctx.r6.u64 = ctx.r6.u64 | 21;
	// stw r31,12632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12632, ctx.r31.u32);
	// stw r14,12508(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12508, ctx.r14.u32);
	// lis r14,1
	ctx.r14.s64 = 65536;
	// stw r3,12640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12640, ctx.r3.u32);
	// ori r14,r14,2
	ctx.r14.u64 = ctx.r14.u64 | 2;
	// stw r6,12528(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12528, ctx.r6.u32);
	// li r6,96
	ctx.r6.s64 = 96;
	// stw r14,12596(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12596, ctx.r14.u32);
	// lis r14,29537
	ctx.r14.s64 = 1935736832;
	// stw r6,12536(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12536, ctx.r6.u32);
	// li r6,112
	ctx.r6.s64 = 112;
	// ori r14,r14,28016
	ctx.r14.u64 = ctx.r14.u64 | 28016;
	// stw r6,12544(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12544, ctx.r6.u32);
	// lis r6,3
	ctx.r6.s64 = 196608;
	// stw r14,12608(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12608, ctx.r14.u32);
	// lis r14,18273
	ctx.r14.s64 = 1197539328;
	// ori r6,r6,10
	ctx.r6.u64 = ctx.r6.u64 | 10;
	// ori r14,r14,30067
	ctx.r14.u64 = ctx.r14.u64 | 30067;
	// stw r6,12548(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12548, ctx.r6.u32);
	// li r6,124
	ctx.r6.s64 = 124;
	// stw r14,12612(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12612, ctx.r14.u32);
	// lis r14,29440
	ctx.r14.s64 = 1929379840;
	// ori r14,r14,43947
	ctx.r14.u64 = ctx.r14.u64 | 43947;
	// stw r6,12556(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12556, ctx.r6.u32);
	// li r6,140
	ctx.r6.s64 = 140;
	// stw r14,12616(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12616, ctx.r14.u32);
	// lis r14,4
	ctx.r14.s64 = 262144;
	// stw r6,12564(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12564, ctx.r6.u32);
	// lis r6,2
	ctx.r6.s64 = 131072;
	// ori r14,r14,12
	ctx.r14.u64 = ctx.r14.u64 | 12;
	// ori r6,r6,22
	ctx.r6.u64 = ctx.r6.u64 | 22;
	// stw r14,12620(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12620, ctx.r14.u32);
	// stw r6,12568(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12568, ctx.r6.u32);
	// lis r6,2
	ctx.r6.s64 = 131072;
	// stw r6,12572(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12572, ctx.r6.u32);
	// li r6,148
	ctx.r6.s64 = 148;
	// stw r6,12576(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12576, ctx.r6.u32);
	// lis r6,28518
	ctx.r6.s64 = 1868955648;
	// ori r6,r6,26227
	ctx.r6.u64 = ctx.r6.u64 | 26227;
	// stw r6,12584(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12584, ctx.r6.u32);
	// lis r6,25972
	ctx.r6.s64 = 1702100992;
	// ori r6,r6,22784
	ctx.r6.u64 = ctx.r6.u64 | 22784;
	// stw r6,12588(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12588, ctx.r6.u32);
	// lis r6,1
	ctx.r6.s64 = 65536;
	// ori r6,r6,3
	ctx.r6.u64 = ctx.r6.u64 | 3;
	// stw r6,12592(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12592, ctx.r6.u32);
	// stw r6,12644(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12644, ctx.r6.u32);
	// lis r6,1
	ctx.r6.s64 = 65536;
	// ori r4,r6,4
	ctx.r4.u64 = ctx.r6.u64 | 4;
	// stw r4,12648(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12648, ctx.r4.u32);
	// lis r3,2
	ctx.r3.s64 = 131072;
	// stw r7,12716(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12716, ctx.r7.u32);
	// lis r6,28787
	ctx.r6.s64 = 1886584832;
	// stw r5,12748(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12748, ctx.r5.u32);
	// li r7,4
	ctx.r7.s64 = 4;
	// stw r31,12656(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12656, ctx.r31.u32);
	// ori r4,r6,24371
	ctx.r4.u64 = ctx.r6.u64 | 24371;
	// stw r17,12664(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12664, ctx.r17.u32);
	// li r5,12882
	ctx.r5.s64 = 12882;
	// stw r18,12668(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12668, ctx.r18.u32);
	// stw r3,12652(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12652, ctx.r3.u32);
	// lis r3,14649
	ctx.r3.s64 = 960036864;
	// stw r19,12672(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12672, ctx.r19.u32);
	// ori r6,r3,11825
	ctx.r6.u64 = ctx.r3.u64 | 11825;
	// stw r7,12724(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12724, ctx.r7.u32);
	// stw r4,12660(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12660, ctx.r4.u32);
	// lis r4,4096
	ctx.r4.s64 = 268435456;
	// li r7,12368
	ctx.r7.s64 = 12368;
	// stw r5,12760(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12760, ctx.r5.u32);
	// ori r3,r4,3840
	ctx.r3.u64 = ctx.r4.u64 | 3840;
	// stw r20,12676(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12676, ctx.r20.u32);
	// lis r4,255
	ctx.r4.s64 = 16711680;
	// stw r21,12680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12680, ctx.r21.u32);
	// stw r6,12712(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12712, ctx.r6.u32);
	// li r6,16648
	ctx.r6.s64 = 16648;
	// li r5,14167
	ctx.r5.s64 = 14167;
	// stw r22,12684(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12684, ctx.r22.u32);
	// stw r7,12752(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12752, ctx.r7.u32);
	// li r7,13653
	ctx.r7.s64 = 13653;
	// stw r3,12720(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12720, ctx.r3.u32);
	// ori r3,r4,255
	ctx.r3.u64 = ctx.r4.u64 | 255;
	// li r4,13139
	ctx.r4.s64 = 13139;
	// stw r23,12688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12688, ctx.r23.u32);
	// stw r6,12736(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12736, ctx.r6.u32);
	// li r6,12625
	ctx.r6.s64 = 12625;
	// stw r5,12780(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12780, ctx.r5.u32);
	// stw r7,12772(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12772, ctx.r7.u32);
	// stw r3,12744(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12744, ctx.r3.u32);
	// li r3,13396
	ctx.r3.s64 = 13396;
	// stw r4,12764(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12764, ctx.r4.u32);
	// li r4,24581
	ctx.r4.s64 = 24581;
	// stw r6,12756(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12756, ctx.r6.u32);
	// li r6,13910
	ctx.r6.s64 = 13910;
	// stw r24,12692(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12692, ctx.r24.u32);
	// stw r25,12696(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12696, ctx.r25.u32);
	// stw r3,12768(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12768, ctx.r3.u32);
	// lis r3,24587
	ctx.r3.s64 = 1611333632;
	// stw r4,12784(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12784, ctx.r4.u32);
	// lis r4,1365
	ctx.r4.s64 = 89456640;
	// stw r6,12776(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12776, ctx.r6.u32);
	// lis r6,4608
	ctx.r6.s64 = 301989888;
	// ori r7,r3,4608
	ctx.r7.u64 = ctx.r3.u64 | 4608;
	// stw r26,12700(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12700, ctx.r26.u32);
	// ori r5,r6,1364
	ctx.r5.u64 = ctx.r6.u64 | 1364;
	// stw r27,12704(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12704, ctx.r27.u32);
	// ori r3,r4,24593
	ctx.r3.u64 = ctx.r4.u64 | 24593;
	// stw r15,12708(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12708, ctx.r15.u32);
	// stw r31,12728(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12728, ctx.r31.u32);
	// stw r31,12732(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12732, ctx.r31.u32);
	// stw r7,12788(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12788, ctx.r7.u32);
	// lis r7,20503
	ctx.r7.s64 = 1343684608;
	// stw r5,12792(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12792, ctx.r5.u32);
	// lis r5,4608
	ctx.r5.s64 = 301989888;
	// stw r3,12796(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12796, ctx.r3.u32);
	// lis r3,24604
	ctx.r3.s64 = 1612447744;
	// ori r6,r7,4608
	ctx.r6.u64 = ctx.r7.u64 | 4608;
	// stw r31,12740(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12740, ctx.r31.u32);
	// ori r4,r5,341
	ctx.r4.u64 = ctx.r5.u64 | 341;
	// stw r31,12808(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12808, ctx.r31.u32);
	// ori r7,r3,50176
	ctx.r7.u64 = ctx.r3.u64 | 50176;
	// lis r5,24616
	ctx.r5.s64 = 1613234176;
	// stw r6,12800(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12800, ctx.r6.u32);
	// li r6,24610
	ctx.r6.s64 = 24610;
	// stw r4,12804(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12804, ctx.r4.u32);
	// ori r4,r5,4608
	ctx.r4.u64 = ctx.r5.u64 | 4608;
	// stw r7,12812(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12812, ctx.r7.u32);
	// lis r7,4608
	ctx.r7.s64 = 301989888;
	// stw r6,12820(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12820, ctx.r6.u32);
	// stw r4,12824(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12824, ctx.r4.u32);
	// stw r7,12816(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12816, ctx.r7.u32);
	// stw r7,12828(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12828, ctx.r7.u32);
	// li r3,24622
	ctx.r3.s64 = 24622;
	// stw r29,12848(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12848, ctx.r29.u32);
	// lis r7,8244
	ctx.r7.s64 = 540278784;
	// stw r29,12860(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12860, ctx.r29.u32);
	// lis r4,-14324
	ctx.r4.s64 = -938737664;
	// stw r29,12872(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12872, ctx.r29.u32);
	// ori r6,r7,4608
	ctx.r6.u64 = ctx.r7.u64 | 4608;
	// stw r11,12932(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12932, ctx.r11.u32);
	// lis r5,8704
	ctx.r5.s64 = 570425344;
	// stw r9,12936(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12936, ctx.r9.u32);
	// stw r3,12832(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12832, ctx.r3.u32);
	// lis r3,-32764
	ctx.r3.s64 = -2147221504;
	// stw r11,12944(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12944, ctx.r11.u32);
	// stw r4,12844(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12844, ctx.r4.u32);
	// ori r7,r3,5376
	ctx.r7.u64 = ctx.r3.u64 | 5376;
	// stw r6,12836(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12836, ctx.r6.u32);
	// lis r4,-32763
	ctx.r4.s64 = -2147155968;
	// lis r6,-14324
	ctx.r6.s64 = -938737664;
	// stw r5,12840(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12840, ctx.r5.u32);
	// ori r3,r4,5376
	ctx.r3.u64 = ctx.r4.u64 | 5376;
	// stw r9,12948(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12948, ctx.r9.u32);
	// ori r5,r6,1
	ctx.r5.u64 = ctx.r6.u64 | 1;
	// stw r11,12956(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12956, ctx.r11.u32);
	// stw r7,12852(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12852, ctx.r7.u32);
	// lis r7,-14324
	ctx.r7.s64 = -938737664;
	// stw r9,12960(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12960, ctx.r9.u32);
	// ori r6,r7,2
	ctx.r6.u64 = ctx.r7.u64 | 2;
	// stw r11,12968(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12968, ctx.r11.u32);
	// stw r3,12864(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12864, ctx.r3.u32);
	// lis r3,5132
	ctx.r3.s64 = 336330752;
	// stw r5,12856(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12856, ctx.r5.u32);
	// lis r5,-32761
	ctx.r5.s64 = -2147024896;
	// ori r7,r3,7
	ctx.r7.u64 = ctx.r3.u64 | 7;
	// stw r9,12972(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12972, ctx.r9.u32);
	// ori r4,r5,5376
	ctx.r4.u64 = ctx.r5.u64 | 5376;
	// stw r6,12868(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12868, ctx.r6.u32);
	// lis r5,-24576
	ctx.r5.s64 = -1610612736;
	// lis r6,172
	ctx.r6.s64 = 11272192;
	// lis r3,1100
	ctx.r3.s64 = 72089600;
	// stw r7,12880(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12880, ctx.r7.u32);
	// ori r7,r6,44140
	ctx.r7.u64 = ctx.r6.u64 | 44140;
	// stw r4,12876(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12876, ctx.r4.u32);
	// ori r4,r5,5382
	ctx.r4.u64 = ctx.r5.u64 | 5382;
	// ori r6,r3,774
	ctx.r6.u64 = ctx.r3.u64 | 774;
	// lis r5,-32767
	ctx.r5.s64 = -2147418112;
	// lis r3,5132
	ctx.r3.s64 = 336330752;
	// stw r7,12884(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12884, ctx.r7.u32);
	// stw r4,12888(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12888, ctx.r4.u32);
	// ori r4,r5,5397
	ctx.r4.u64 = ctx.r5.u64 | 5397;
	// stw r7,12896(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12896, ctx.r7.u32);
	// ori r7,r3,5
	ctx.r7.u64 = ctx.r3.u64 | 5;
	// stw r6,12892(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12892, ctx.r6.u32);
	// lis r5,-24574
	ctx.r5.s64 = -1610481664;
	// lis r6,172
	ctx.r6.s64 = 11272192;
	// lis r3,1164
	ctx.r3.s64 = 76283904;
	// stw r4,12900(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12900, ctx.r4.u32);
	// ori r4,r5,5382
	ctx.r4.u64 = ctx.r5.u64 | 5382;
	// stw r7,12904(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12904, ctx.r7.u32);
	// ori r7,r6,44209
	ctx.r7.u64 = ctx.r6.u64 | 44209;
	// ori r6,r3,772
	ctx.r6.u64 = ctx.r3.u64 | 772;
	// lis r5,-32765
	ctx.r5.s64 = -2147287040;
	// lis r3,4264
	ctx.r3.s64 = 279445504;
	// stw r4,12912(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12912, ctx.r4.u32);
	// ori r4,r5,5397
	ctx.r4.u64 = ctx.r5.u64 | 5397;
	// stw r7,12908(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12908, ctx.r7.u32);
	// stw r7,12920(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12920, ctx.r7.u32);
	// ori r7,r3,32897
	ctx.r7.u64 = ctx.r3.u64 | 32897;
	// stw r6,12916(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12916, ctx.r6.u32);
	// lis r6,-18264
	ctx.r6.s64 = -1196949504;
	// ori r5,r6,16513
	ctx.r5.u64 = ctx.r6.u64 | 16513;
	// stw r4,12924(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12924, ctx.r4.u32);
	// lis r4,4264
	ctx.r4.s64 = 279445504;
	// stw r7,12928(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12928, ctx.r7.u32);
	// lis r7,-18264
	ctx.r7.s64 = -1196949504;
	// ori r3,r4,37025
	ctx.r3.u64 = ctx.r4.u64 | 37025;
	// ori r6,r7,20641
	ctx.r6.u64 = ctx.r7.u64 | 20641;
	// stw r5,12940(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12940, ctx.r5.u32);
	// lis r5,4264
	ctx.r5.s64 = 279445504;
	// ori r4,r5,41153
	ctx.r4.u64 = ctx.r5.u64 | 41153;
	// stw r3,12952(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12952, ctx.r3.u32);
	// stw r6,12964(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12964, ctx.r6.u32);
	// stw r4,12976(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12976, ctx.r4.u32);
	// lis r3,-18264
	ctx.r3.s64 = -1196949504;
	// lis r6,4264
	ctx.r6.s64 = 279445504;
	// stw r9,12984(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12984, ctx.r9.u32);
	// lis r4,-18264
	ctx.r4.s64 = -1196949504;
	// stw r9,12996(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12996, ctx.r9.u32);
	// ori r7,r3,24769
	ctx.r7.u64 = ctx.r3.u64 | 24769;
	// stw r9,13008(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13008, ctx.r9.u32);
	// ori r5,r6,45281
	ctx.r5.u64 = ctx.r6.u64 | 45281;
	// stw r9,13020(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13020, ctx.r9.u32);
	// ori r3,r4,28897
	ctx.r3.u64 = ctx.r4.u64 | 28897;
	// stw r9,13032(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13032, ctx.r9.u32);
	// stw r9,13044(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13044, ctx.r9.u32);
	// stw r9,13056(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13056, ctx.r9.u32);
	// stw r7,12988(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12988, ctx.r7.u32);
	// lis r7,4264
	ctx.r7.s64 = 279445504;
	// stw r5,13000(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13000, ctx.r5.u32);
	// lis r5,-18264
	ctx.r5.s64 = -1196949504;
	// stw r3,13012(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13012, ctx.r3.u32);
	// lis r3,4264
	ctx.r3.s64 = 279445504;
	// ori r6,r7,53281
	ctx.r6.u64 = ctx.r7.u64 | 53281;
	// stw r9,13068(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13068, ctx.r9.u32);
	// ori r4,r5,49249
	ctx.r4.u64 = ctx.r5.u64 | 49249;
	// stw r9,13080(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13080, ctx.r9.u32);
	// ori r7,r3,61441
	ctx.r7.u64 = ctx.r3.u64 | 61441;
	// stw r9,13092(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13092, ctx.r9.u32);
	// stw r9,13104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13104, ctx.r9.u32);
	// stw r9,13116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13116, ctx.r9.u32);
	// lis r9,-16371
	ctx.r9.s64 = -1072889856;
	// stw r6,13024(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13024, ctx.r6.u32);
	// lis r6,-18264
	ctx.r6.s64 = -1196949504;
	// stw r4,13036(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13036, ctx.r4.u32);
	// lis r4,4264
	ctx.r4.s64 = 279445504;
	// stw r7,13048(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13048, ctx.r7.u32);
	// lis r7,-18264
	ctx.r7.s64 = -1196949504;
	// ori r5,r6,57409
	ctx.r5.u64 = ctx.r6.u64 | 57409;
	// stw r11,12980(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12980, ctx.r11.u32);
	// ori r3,r4,8257
	ctx.r3.u64 = ctx.r4.u64 | 8257;
	// stw r11,12992(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 12992, ctx.r11.u32);
	// ori r6,r7,4129
	ctx.r6.u64 = ctx.r7.u64 | 4129;
	// stw r11,13004(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13004, ctx.r11.u32);
	// stw r11,13016(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13016, ctx.r11.u32);
	// stw r11,13028(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13028, ctx.r11.u32);
	// stw r5,13060(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13060, ctx.r5.u32);
	// lis r5,4264
	ctx.r5.s64 = 279445504;
	// stw r3,13072(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13072, ctx.r3.u32);
	// lis r3,-18264
	ctx.r3.s64 = -1196949504;
	// stw r6,13084(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13084, ctx.r6.u32);
	// lis r6,-16381
	ctx.r6.s64 = -1073545216;
	// ori r4,r5,12385
	ctx.r4.u64 = ctx.r5.u64 | 12385;
	// stw r11,13040(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13040, ctx.r11.u32);
	// ori r7,r3,1
	ctx.r7.u64 = ctx.r3.u64 | 1;
	// stw r11,13052(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13052, ctx.r11.u32);
	// lis r5,-16382
	ctx.r5.s64 = -1073610752;
	// stw r11,13064(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13064, ctx.r11.u32);
	// lis r3,-16369
	ctx.r3.s64 = -1072758784;
	// stw r11,13076(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13076, ctx.r11.u32);
	// stw r6,13128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13128, ctx.r6.u32);
	// lis r6,-14321
	ctx.r6.s64 = -938541056;
	// stw r4,13096(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13096, ctx.r4.u32);
	// ori r4,r5,256
	ctx.r4.u64 = ctx.r5.u64 | 256;
	// stw r11,13088(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13088, ctx.r11.u32);
	// ori r5,r6,13
	ctx.r5.u64 = ctx.r6.u64 | 13;
	// stw r11,13100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13100, ctx.r11.u32);
	// stw r7,13108(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13108, ctx.r7.u32);
	// ori r7,r9,3072
	ctx.r7.u64 = ctx.r9.u64 | 3072;
	// stw r11,13112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13112, ctx.r11.u32);
	// ori r11,r3,3584
	ctx.r11.u64 = ctx.r3.u64 | 3584;
	// stw r4,13140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13140, ctx.r4.u32);
	// lis r4,188
	ctx.r4.s64 = 12320768;
	// stw r10,13120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13120, ctx.r10.u32);
	// stw r31,13124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13124, ctx.r31.u32);
	// stw r16,13132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13132, ctx.r16.u32);
	// stw r31,13136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13136, ctx.r31.u32);
	// stw r8,13144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13144, ctx.r8.u32);
	// stw r31,13148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13148, ctx.r31.u32);
	// stw r11,13152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13152, ctx.r11.u32);
	// stw r30,13156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13156, ctx.r30.u32);
	// stw r31,13160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13160, ctx.r31.u32);
	// stw r7,13164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13164, ctx.r7.u32);
	// stw r5,13168(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13168, ctx.r5.u32);
	// ori r3,r4,45702
	ctx.r3.u64 = ctx.r4.u64 | 45702;
	// stw r28,13224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13224, ctx.r28.u32);
	// lis r11,27903
	ctx.r11.s64 = 1828651008;
	// stw r28,13236(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13236, ctx.r28.u32);
	// lis r4,176
	ctx.r4.s64 = 11534336;
	// stw r30,13180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13180, ctx.r30.u32);
	// ori r11,r11,770
	ctx.r11.u64 = ctx.r11.u64 | 770;
	// stw r16,13240(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13240, ctx.r16.u32);
	// lis r9,188
	ctx.r9.s64 = 12320768;
	// stw r30,13252(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13252, ctx.r30.u32);
	// stw r3,13172(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13172, ctx.r3.u32);
	// ori r3,r4,7116
	ctx.r3.u64 = ctx.r4.u64 | 7116;
	// lis r4,-14329
	ctx.r4.s64 = -939065344;
	// stw r8,13264(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13264, ctx.r8.u32);
	// ori r7,r9,28507
	ctx.r7.u64 = ctx.r9.u64 | 28507;
	// stw r10,13276(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13276, ctx.r10.u32);
	// stw r11,13176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13176, ctx.r11.u32);
	// lis r9,-14329
	ctx.r9.s64 = -939065344;
	// stw r11,13188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13188, ctx.r11.u32);
	// lis r11,27903
	ctx.r11.s64 = 1828651008;
	// stw r3,13196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13196, ctx.r3.u32);
	// ori r3,r4,2
	ctx.r3.u64 = ctx.r4.u64 | 2;
	// ori r11,r11,258
	ctx.r11.u64 = ctx.r11.u64 | 258;
	// stw r7,13184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13184, ctx.r7.u32);
	// lis r6,-14329
	ctx.r6.s64 = -939065344;
	// ori r7,r9,3
	ctx.r7.u64 = ctx.r9.u64 | 3;
	// ori r5,r6,12
	ctx.r5.u64 = ctx.r6.u64 | 12;
	// stw r3,13216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13216, ctx.r3.u32);
	// lis r3,176
	ctx.r3.s64 = 11534336;
	// stw r11,13200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13200, ctx.r11.u32);
	// lis r6,176
	ctx.r6.s64 = 11534336;
	// stw r11,13212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13212, ctx.r11.u32);
	// lis r11,176
	ctx.r11.s64 = 11534336;
	// stw r7,13204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13204, ctx.r7.u32);
	// lis r7,-14329
	ctx.r7.s64 = -939065344;
	// ori r9,r11,45329
	ctx.r9.u64 = ctx.r11.u64 | 45329;
	// stw r5,13192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13192, ctx.r5.u32);
	// ori r11,r3,50753
	ctx.r11.u64 = ctx.r3.u64 | 50753;
	// ori r5,r6,27665
	ctx.r5.u64 = ctx.r6.u64 | 27665;
	// ori r6,r7,1
	ctx.r6.u64 = ctx.r7.u64 | 1;
	// stw r9,13220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13220, ctx.r9.u32);
	// lis r9,27903
	ctx.r9.s64 = 1828651008;
	// stw r11,13244(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13244, ctx.r11.u32);
	// lis r11,176
	ctx.r11.s64 = 11534336;
	// ori r7,r9,1
	ctx.r7.u64 = ctx.r9.u64 | 1;
	// stw r5,13208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13208, ctx.r5.u32);
	// ori r9,r11,27713
	ctx.r9.u64 = ctx.r11.u64 | 27713;
	// stw r6,13228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13228, ctx.r6.u32);
	// lis r11,176
	ctx.r11.s64 = 11534336;
	// lis r5,176
	ctx.r5.s64 = 11534336;
	// lis r6,176
	ctx.r6.s64 = 11534336;
	// ori r4,r5,50892
	ctx.r4.u64 = ctx.r5.u64 | 50892;
	// stw r7,13248(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13248, ctx.r7.u32);
	// stw r9,13268(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13268, ctx.r9.u32);
	// ori r9,r11,6977
	ctx.r9.u64 = ctx.r11.u64 | 6977;
	// lis r11,27903
	ctx.r11.s64 = 1828651008;
	// ori r5,r6,45377
	ctx.r5.u64 = ctx.r6.u64 | 45377;
	// lis r7,27903
	ctx.r7.s64 = 1828651008;
	// stw r4,13232(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13232, ctx.r4.u32);
	// lis r4,27903
	ctx.r4.s64 = 1828651008;
	// stw r9,13280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13280, ctx.r9.u32);
	// ori r9,r11,12
	ctx.r9.u64 = ctx.r11.u64 | 12;
	// lis r11,-14328
	ctx.r11.s64 = -938999808;
	// ori r3,r4,2
	ctx.r3.u64 = ctx.r4.u64 | 2;
	// stw r5,13256(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13256, ctx.r5.u32);
	// ori r6,r7,3
	ctx.r6.u64 = ctx.r7.u64 | 3;
	// lis r5,6184
	ctx.r5.s64 = 405274624;
	// stw r9,13284(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13284, ctx.r9.u32);
	// lis r9,-28928
	ctx.r9.s64 = -1895825408;
	// stw r11,13288(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13288, ctx.r11.u32);
	// lis r11,85
	ctx.r11.s64 = 5570560;
	// ori r28,r5,390
	ctx.r28.u64 = ctx.r5.u64 | 390;
	// stw r3,13260(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13260, ctx.r3.u32);
	// stw r6,13272(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13272, ctx.r6.u32);
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// li r4,256
	ctx.r4.s64 = 256;
	// stw r11,13292(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13292, ctx.r11.u32);
	// li r3,256
	ctx.r3.s64 = 256;
	// ori r9,r9,5632
	ctx.r9.u64 = ctx.r9.u64 | 5632;
	// stw r9,13296(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13296, ctx.r9.u32);
	// lis r9,-14335
	ctx.r9.s64 = -939458560;
	// stw r11,13304(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13304, ctx.r11.u32);
	// stw r11,13316(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13316, ctx.r11.u32);
	// stw r11,13328(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13328, ctx.r11.u32);
	// lis r11,-28927
	ctx.r11.s64 = -1895759872;
	// stw r8,13360(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13360, ctx.r8.u32);
	// lis r8,-16375
	ctx.r8.s64 = -1073152000;
	// stw r9,13300(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13300, ctx.r9.u32);
	// lis r9,-28925
	ctx.r9.s64 = -1895628800;
	// stw r10,13384(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13384, ctx.r10.u32);
	// ori r9,r9,5632
	ctx.r9.u64 = ctx.r9.u64 | 5632;
	// stw r10,13396(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13396, ctx.r10.u32);
	// stw r10,13408(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13408, ctx.r10.u32);
	// stw r16,13336(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13336, ctx.r16.u32);
	// stw r31,13340(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13340, ctx.r31.u32);
	// stw r30,13348(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13348, ctx.r30.u32);
	// stw r9,13308(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13308, ctx.r9.u32);
	// lis r9,-14334
	ctx.r9.s64 = -939393024;
	// stw r31,13352(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13352, ctx.r31.u32);
	// stw r31,13364(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13364, ctx.r31.u32);
	// stw r31,13376(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13376, ctx.r31.u32);
	// stw r31,104(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, ctx.r31.u32);
	// stw r9,13312(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13312, ctx.r9.u32);
	// lis r9,-28926
	ctx.r9.s64 = -1895694336;
	// ori r9,r9,5632
	ctx.r9.u64 = ctx.r9.u64 | 5632;
	// stw r9,13320(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13320, ctx.r9.u32);
	// lis r9,-14332
	ctx.r9.s64 = -939261952;
	// stw r9,13324(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13324, ctx.r9.u32);
	// ori r9,r11,5632
	ctx.r9.u64 = ctx.r11.u64 | 5632;
	// lis r11,-16373
	ctx.r11.s64 = -1073020928;
	// stw r9,13332(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13332, ctx.r9.u32);
	// ori r9,r11,1792
	ctx.r9.u64 = ctx.r11.u64 | 1792;
	// lis r11,-16374
	ctx.r11.s64 = -1073086464;
	// stw r9,13344(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13344, ctx.r9.u32);
	// ori r9,r11,1536
	ctx.r9.u64 = ctx.r11.u64 | 1536;
	// ori r11,r8,1280
	ctx.r11.u64 = ctx.r8.u64 | 1280;
	// stw r9,13356(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13356, ctx.r9.u32);
	// lis r9,-14321
	ctx.r9.s64 = -938541056;
	// stw r11,13368(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13368, ctx.r11.u32);
	// lis r11,-16376
	ctx.r11.s64 = -1073217536;
	// ori r8,r9,4
	ctx.r8.u64 = ctx.r9.u64 | 4;
	// ori r9,r11,1024
	ctx.r9.u64 = ctx.r11.u64 | 1024;
	// lis r11,-21756
	ctx.r11.s64 = -1425801216;
	// stw r8,13372(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13372, ctx.r8.u32);
	// li r8,27648
	ctx.r8.s64 = 27648;
	// stw r9,13380(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13380, ctx.r9.u32);
	// ori r9,r11,5888
	ctx.r9.u64 = ctx.r11.u64 | 5888;
	// stw r8,13388(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13388, ctx.r8.u32);
	// lis r8,0
	ctx.r8.s64 = 0;
	// stw r9,13392(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13392, ctx.r9.u32);
	// lis r9,-21757
	ctx.r9.s64 = -1425866752;
	// ori r11,r8,45312
	ctx.r11.u64 = ctx.r8.u64 | 45312;
	// ori r8,r9,5888
	ctx.r8.u64 = ctx.r9.u64 | 5888;
	// lis r9,-21758
	ctx.r9.s64 = -1425932288;
	// stw r11,13400(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13400, ctx.r11.u32);
	// lis r11,0
	ctx.r11.s64 = 0;
	// stw r8,13404(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13404, ctx.r8.u32);
	// ori r8,r9,5888
	ctx.r8.u64 = ctx.r9.u64 | 5888;
	// ori r10,r11,50688
	ctx.r10.u64 = ctx.r11.u64 | 50688;
	// lis r11,-14321
	ctx.r11.s64 = -938541056;
	// li r9,6912
	ctx.r9.s64 = 6912;
	// stw r8,13416(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13416, ctx.r8.u32);
	// lis r8,-21759
	ctx.r8.s64 = -1425997824;
	// stw r10,13412(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13412, ctx.r10.u32);
	// ori r10,r11,32768
	ctx.r10.u64 = ctx.r11.u64 | 32768;
	// ori r11,r8,5888
	ctx.r11.u64 = ctx.r8.u64 | 5888;
	// stw r9,13424(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13424, ctx.r9.u32);
	// stw r10,13420(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13420, ctx.r10.u32);
	// stw r11,13428(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 13428, ctx.r11.u32);
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r29,r11,-25560
	ctx.r29.s64 = ctx.r11.s64 + -25560;
	// lwz r27,32(r29)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r29.u32 + 32);
	// stw r27,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r27.u32);
	// bl 0x8274e6b0
	ctx.lr = 0x8247CF7C;
	sub_8274E6B0(ctx, base);
	// lis r5,11552
	ctx.r5.s64 = 757071872;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// addi r7,r1,96
	ctx.r7.s64 = ctx.r1.s64 + 96;
	// li r6,0
	ctx.r6.s64 = 0;
	// ori r5,r5,406
	ctx.r5.u64 = ctx.r5.u64 | 406;
	// li r4,256
	ctx.r4.s64 = 256;
	// lwz r30,15636(r1)
	ctx.r30.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 15636);
	// addi r9,r27,64
	ctx.r9.s64 = ctx.r27.s64 + 64;
	// li r3,256
	ctx.r3.s64 = 256;
	// stw r10,20(r30)
	REX_STORE_U32(ctx.r30.u32 + 20, ctx.r10.u32);
	// lwz r11,36(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 36);
	// stw r9,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r9.u32);
	// stw r11,100(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// bl 0x8274e6b0
	ctx.lr = 0x8247CFB4;
	sub_8274E6B0(ctx, base);
	// stw r3,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r3.u32);
	// addi r10,r30,240
	ctx.r10.s64 = ctx.r30.s64 + 240;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r31,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// li r7,1
	ctx.r7.s64 = 1;
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,256
	ctx.r5.s64 = 256;
	// li r4,256
	ctx.r4.s64 = 256;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x823b66c8
	ctx.lr = 0x8247CFE0;
	sub_823B66C8(ctx, base);
	// addi r10,r30,244
	ctx.r10.s64 = ctx.r30.s64 + 244;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r31,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// li r7,1
	ctx.r7.s64 = 1;
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,256
	ctx.r5.s64 = 256;
	// li r4,256
	ctx.r4.s64 = 256;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x823b66c8
	ctx.lr = 0x8247D008;
	sub_823B66C8(ctx, base);
	// li r10,3
	ctx.r10.s64 = 3;
	// li r9,0
	ctx.r9.s64 = 0;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// li r7,1
	ctx.r7.s64 = 1;
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,256
	ctx.r4.s64 = 256;
	// li r3,256
	ctx.r3.s64 = 256;
	// bl 0x8274e590
	ctx.lr = 0x8247D02C;
	sub_8274E590(ctx, base);
	// addi r8,r1,576
	ctx.r8.s64 = ctx.r1.s64 + 576;
	// addi r7,r1,1104
	ctx.r7.s64 = ctx.r1.s64 + 1104;
	// stw r3,252(r30)
	REX_STORE_U32(ctx.r30.u32 + 252, ctx.r3.u32);
	// addi r6,r1,13440
	ctx.r6.s64 = ctx.r1.s64 + 13440;
	// addi r5,r1,1440
	ctx.r5.s64 = ctx.r1.s64 + 1440;
	// addi r4,r1,6896
	ctx.r4.s64 = ctx.r1.s64 + 6896;
	// stw r8,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r8.u32);
	// addi r3,r1,2304
	ctx.r3.s64 = ctx.r1.s64 + 2304;
	// stw r7,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r7.u32);
	// addi r11,r1,2576
	ctx.r11.s64 = ctx.r1.s64 + 2576;
	// stw r6,120(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 120, ctx.r6.u32);
	// addi r10,r1,1440
	ctx.r10.s64 = ctx.r1.s64 + 1440;
	// addi r9,r1,10256
	ctx.r9.s64 = ctx.r1.s64 + 10256;
	// stw r5,124(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 124, ctx.r5.u32);
	// addi r8,r1,3616
	ctx.r8.s64 = ctx.r1.s64 + 3616;
	// stw r4,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r4.u32);
	// addi r7,r1,10800
	ctx.r7.s64 = ctx.r1.s64 + 10800;
	// stw r3,132(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 132, ctx.r3.u32);
	// addi r6,r1,8240
	ctx.r6.s64 = ctx.r1.s64 + 8240;
	// stw r11,136(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 136, ctx.r11.u32);
	// stw r10,140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, ctx.r10.u32);
	// addi r5,r1,4160
	ctx.r5.s64 = ctx.r1.s64 + 4160;
	// stw r9,144(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 144, ctx.r9.u32);
	// addi r4,r1,4864
	ctx.r4.s64 = ctx.r1.s64 + 4864;
	// stw r8,148(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 148, ctx.r8.u32);
	// addi r3,r1,240
	ctx.r3.s64 = ctx.r1.s64 + 240;
	// stw r7,152(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 152, ctx.r7.u32);
	// addi r11,r1,240
	ctx.r11.s64 = ctx.r1.s64 + 240;
	// stw r6,156(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 156, ctx.r6.u32);
	// addi r10,r1,240
	ctx.r10.s64 = ctx.r1.s64 + 240;
	// addi r9,r1,2848
	ctx.r9.s64 = ctx.r1.s64 + 2848;
	// stw r5,160(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 160, ctx.r5.u32);
	// addi r8,r1,8832
	ctx.r8.s64 = ctx.r1.s64 + 8832;
	// stw r4,164(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 164, ctx.r4.u32);
	// addi r7,r1,848
	ctx.r7.s64 = ctx.r1.s64 + 848;
	// stw r3,176(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 176, ctx.r3.u32);
	// addi r6,r1,2000
	ctx.r6.s64 = ctx.r1.s64 + 2000;
	// stw r11,180(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 180, ctx.r11.u32);
	// stw r10,184(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 184, ctx.r10.u32);
	// stw r9,188(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 188, ctx.r9.u32);
	// stw r8,192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 192, ctx.r8.u32);
	// stw r7,196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, ctx.r7.u32);
	// stw r6,200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 200, ctx.r6.u32);
	// addi r5,r1,3232
	ctx.r5.s64 = ctx.r1.s64 + 3232;
	// addi r4,r1,5568
	ctx.r4.s64 = ctx.r1.s64 + 5568;
	// addi r3,r1,9696
	ctx.r3.s64 = ctx.r1.s64 + 9696;
	// addi r11,r1,6128
	ctx.r11.s64 = ctx.r1.s64 + 6128;
	// addi r10,r1,7472
	ctx.r10.s64 = ctx.r1.s64 + 7472;
	// addi r9,r1,11392
	ctx.r9.s64 = ctx.r1.s64 + 11392;
	// stw r5,204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 204, ctx.r5.u32);
	// addi r8,r1,12416
	ctx.r8.s64 = ctx.r1.s64 + 12416;
	// stw r4,208(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 208, ctx.r4.u32);
	// stw r3,212(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 212, ctx.r3.u32);
	// addi r27,r1,112
	ctx.r27.s64 = ctx.r1.s64 + 112;
	// stw r11,216(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 216, ctx.r11.u32);
	// addi r26,r30,48
	ctx.r26.s64 = ctx.r30.s64 + 48;
	// stw r10,220(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 220, ctx.r10.u32);
	// li r28,14
	ctx.r28.s64 = 14;
	// stw r9,224(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 224, ctx.r9.u32);
	// stw r8,228(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 228, ctx.r8.u32);
loc_8247D11C:
	// lwz r3,0(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// bl 0x82751af0
	ctx.lr = 0x8247D124;
	sub_82751AF0(ctx, base);
	// addi r28,r28,-1
	ctx.r28.s64 = ctx.r28.s64 + -1;
	// stw r3,0(r26)
	REX_STORE_U32(ctx.r26.u32 + 0, ctx.r3.u32);
	// addi r27,r27,4
	ctx.r27.s64 = ctx.r27.s64 + 4;
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x8247d11c
	if (!ctx.cr6.eq) goto loc_8247D11C;
	// addi r27,r1,176
	ctx.r27.s64 = ctx.r1.s64 + 176;
	// addi r26,r30,104
	ctx.r26.s64 = ctx.r30.s64 + 104;
	// li r28,14
	ctx.r28.s64 = 14;
loc_8247D148:
	// lwz r3,0(r27)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// bl 0x827517e8
	ctx.lr = 0x8247D150;
	sub_827517E8(ctx, base);
	// addi r28,r28,-1
	ctx.r28.s64 = ctx.r28.s64 + -1;
	// stw r3,0(r26)
	REX_STORE_U32(ctx.r26.u32 + 0, ctx.r3.u32);
	// addi r27,r27,4
	ctx.r27.s64 = ctx.r27.s64 + 4;
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x8247d148
	if (!ctx.cr6.eq) goto loc_8247D148;
	// lis r7,42
	ctx.r7.s64 = 2752512;
	// sth r31,112(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 112, ctx.r31.u16);
	// lis r10,44
	ctx.r10.s64 = 2883584;
	// sth r31,114(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 114, ctx.r31.u16);
	// ori r6,r7,9145
	ctx.r6.u64 = ctx.r7.u64 | 9145;
	// stb r31,120(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 120, ctx.r31.u8);
	// li r11,12
	ctx.r11.s64 = 12;
	// stb r31,121(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 121, ctx.r31.u8);
	// ori r9,r10,9125
	ctx.r9.u64 = ctx.r10.u64 | 9125;
	// stb r31,122(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 122, ctx.r31.u8);
	// li r8,5
	ctx.r8.s64 = 5;
	// sth r31,124(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 124, ctx.r31.u16);
	// li r7,255
	ctx.r7.s64 = 255;
	// stb r31,132(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 132, ctx.r31.u8);
	// stw r6,116(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 116, ctx.r6.u32);
	// li r6,-1
	ctx.r6.s64 = -1;
	// addi r5,r30,160
	ctx.r5.s64 = ctx.r30.s64 + 160;
	// sth r11,126(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 126, ctx.r11.u16);
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// stw r9,128(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 128, ctx.r9.u32);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stb r8,133(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 133, ctx.r8.u8);
	// stb r31,134(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 134, ctx.r31.u8);
	// sth r7,136(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 136, ctx.r7.u16);
	// sth r31,138(r1)
	REX_STACK_STORE_U16(ctx.r1.u32 + 138, ctx.r31.u16);
	// stw r6,140(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 140, ctx.r6.u32);
	// stb r31,144(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 144, ctx.r31.u8);
	// stb r31,145(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 145, ctx.r31.u8);
	// stb r31,146(r1)
	REX_STACK_STORE_U8(ctx.r1.u32 + 146, ctx.r31.u8);
	// bl 0x823074e0
	ctx.lr = 0x8247D1E0;
	sub_823074E0(ctx, base);
	// lis r11,-32060
	ctx.r11.s64 = -2101084160;
	// addi r11,r11,15248
	ctx.r11.s64 = ctx.r11.s64 + 15248;
	// stw r11,516(r29)
	REX_STORE_U32(ctx.r29.u32 + 516, ctx.r11.u32);
	// stw r11,520(r29)
	REX_STORE_U32(ctx.r29.u32 + 520, ctx.r11.u32);
	// addi r1,r1,15616
	ctx.r1.s64 = ctx.r1.s64 + 15616;
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8285C070) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8285C088) {
	REX_FUNC_PROLOGUE();
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// mr r4,r5
	ctx.r4.u64 = ctx.r5.u64;
	// mr r5,r6
	ctx.r5.u64 = ctx.r6.u64;
	// b 0x82a03370
	REX_MUSTTAIL return sub_82A03370(ctx, base);
}

DEFINE_REX_FUNC(sub_8285C460) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x8285C468;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,332(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 332);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// bne cr6,0x8285c4e8
	if (!ctx.cr6.eq) goto loc_8285C4E8;
	// lwz r11,336(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 336);
	// li r10,1
	ctx.r10.s64 = 1;
	// lwz r9,28(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// stw r9,352(r31)
	REX_STORE_U32(ctx.r31.u32 + 352, ctx.r9.u32);
	// lwz r8,32(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// stw r8,356(r31)
	REX_STORE_U32(ctx.r31.u32 + 356, ctx.r8.u32);
	// lwz r9,12(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r7,32(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// lwz r6,36(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// twllei r9,0
	if (ctx.r9.s32 == 0 || ctx.r9.u32 < 0u) ppc_trap(ctx, base, 0);
	// divwu r5,r7,r9
	ctx.r5.u64 = static_cast<u32>(ctx.r9.u32 ? ctx.r7.u32 / ctx.r9.u32 : 0);
	// stw r10,52(r11)
	REX_STORE_U32(ctx.r11.u32 + 52, ctx.r10.u32);
	// stw r10,56(r11)
	REX_STORE_U32(ctx.r11.u32 + 56, ctx.r10.u32);
	// mullw r4,r5,r9
	ctx.r4.s64 = static_cast<i64>(ctx.r5.s32) * static_cast<i64>(ctx.r9.s32);
	// stw r10,60(r11)
	REX_STORE_U32(ctx.r11.u32 + 60, ctx.r10.u32);
	// stw r10,68(r11)
	REX_STORE_U32(ctx.r11.u32 + 68, ctx.r10.u32);
	// stw r6,64(r11)
	REX_STORE_U32(ctx.r11.u32 + 64, ctx.r6.u32);
	// subf r8,r4,r7
	ctx.r8.u64 = ctx.r7.u64 - ctx.r4.u64;
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// bne cr6,0x8285c4d0
	if (!ctx.cr6.eq) goto loc_8285C4D0;
	// mr r8,r9
	ctx.r8.u64 = ctx.r9.u64;
loc_8285C4D0:
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r8,72(r11)
	REX_STORE_U32(ctx.r11.u32 + 72, ctx.r8.u32);
	// stw r10,360(r31)
	REX_STORE_U32(ctx.r31.u32 + 360, ctx.r10.u32);
	// stw r3,364(r31)
	REX_STORE_U32(ctx.r31.u32 + 364, ctx.r3.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_8285C4E8:
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x8285c4f8
	if (!ctx.cr6.gt) goto loc_8285C4F8;
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// ble cr6,0x8285c530
	if (!ctx.cr6.gt) goto loc_8285C530;
loc_8285C4F8:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r10,26
	ctx.r10.s64 = 26;
	// li r9,4
	ctx.r9.s64 = 4;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r10,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r10.u32);
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r7,332(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 332);
	// stw r7,24(r8)
	REX_STORE_U32(ctx.r8.u32 + 24, ctx.r7.u32);
	// lwz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// stw r9,28(r6)
	REX_STORE_U32(ctx.r6.u32 + 28, ctx.r9.u32);
	// lwz r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r4,0(r5)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + 0);
	// mtctr r4
	ctx.ctr.u64 = ctx.r4.u64;
	// bctrl 
	ctx.lr = 0x8285C530;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_8285C530:
	// lwz r11,312(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 312);
	// lwz r3,28(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// rlwinm r4,r11,3,0,28
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// bl 0x8285e610
	ctx.lr = 0x8285C540;
	sub_8285E610(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lwz r10,316(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 316);
	// lwz r3,32(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
	// rlwinm r4,r10,3,0,28
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// stw r11,352(r31)
	REX_STORE_U32(ctx.r31.u32 + 352, ctx.r11.u32);
	// bl 0x8285e610
	ctx.lr = 0x8285C558;
	sub_8285E610(ctx, base);
	// li r29,0
	ctx.r29.s64 = 0;
	// lwz r9,332(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 332);
	// stw r3,356(r31)
	REX_STORE_U32(ctx.r31.u32 + 356, ctx.r3.u32);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// stw r29,360(r31)
	REX_STORE_U32(ctx.r31.u32 + 360, ctx.r29.u32);
	// ble cr6,0x8285c658
	if (!ctx.cr6.gt) goto loc_8285C658;
	// addi r28,r31,336
	ctx.r28.s64 = ctx.r31.s64 + 336;
	// li r27,13
	ctx.r27.s64 = 13;
loc_8285C578:
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r8,28(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// lwz r9,12(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// twllei r10,0
	if (ctx.r10.s32 == 0 || ctx.r10.u32 < 0u) ppc_trap(ctx, base, 0);
	// lwz r7,36(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// divwu r6,r8,r10
	ctx.r6.u64 = static_cast<u32>(ctx.r10.u32 ? ctx.r8.u32 / ctx.r10.u32 : 0);
	// mullw r30,r9,r10
	ctx.r30.s64 = static_cast<i64>(ctx.r9.s32) * static_cast<i64>(ctx.r10.s32);
	// stw r10,52(r11)
	REX_STORE_U32(ctx.r11.u32 + 52, ctx.r10.u32);
	// stw r9,56(r11)
	REX_STORE_U32(ctx.r11.u32 + 56, ctx.r9.u32);
	// stw r30,60(r11)
	REX_STORE_U32(ctx.r11.u32 + 60, ctx.r30.u32);
	// mullw r5,r6,r10
	ctx.r5.s64 = static_cast<i64>(ctx.r6.s32) * static_cast<i64>(ctx.r10.s32);
	// mullw r4,r7,r10
	ctx.r4.s64 = static_cast<i64>(ctx.r7.s32) * static_cast<i64>(ctx.r10.s32);
	// stw r4,64(r11)
	REX_STORE_U32(ctx.r11.u32 + 64, ctx.r4.u32);
	// subf r8,r5,r8
	ctx.r8.u64 = ctx.r8.u64 - ctx.r5.u64;
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// bne cr6,0x8285c5c0
	if (!ctx.cr6.eq) goto loc_8285C5C0;
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
loc_8285C5C0:
	// lwz r3,32(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// twllei r9,0
	if (ctx.r9.s32 == 0 || ctx.r9.u32 < 0u) ppc_trap(ctx, base, 0);
	// stw r8,68(r11)
	REX_STORE_U32(ctx.r11.u32 + 68, ctx.r8.u32);
	// divwu r10,r3,r9
	ctx.r10.u64 = static_cast<u32>(ctx.r9.u32 ? ctx.r3.u32 / ctx.r9.u32 : 0);
	// mullw r7,r10,r9
	ctx.r7.s64 = static_cast<i64>(ctx.r10.s32) * static_cast<i64>(ctx.r9.s32);
	// subf r10,r7,r3
	ctx.r10.u64 = ctx.r3.u64 - ctx.r7.u64;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x8285c5e4
	if (!ctx.cr6.eq) goto loc_8285C5E4;
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
loc_8285C5E4:
	// stw r10,72(r11)
	REX_STORE_U32(ctx.r11.u32 + 72, ctx.r10.u32);
	// lwz r11,360(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 360);
	// add r6,r11,r30
	ctx.r6.u64 = ctx.r11.u64 + ctx.r30.u64;
	// cmpwi cr6,r6,10
	ctx.cr6.Compare<i32>(ctx.r6.s32, 10, ctx.xer);
	// ble cr6,0x8285c614
	if (!ctx.cr6.gt) goto loc_8285C614;
	// lwz r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r27,20(r5)
	REX_STORE_U32(ctx.r5.u32 + 20, ctx.r27.u32);
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8285C614;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_8285C614:
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// ble cr6,0x8285c644
	if (!ctx.cr6.gt) goto loc_8285C644;
loc_8285C61C:
	// lwz r11,360(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 360);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r10,r11,91
	ctx.r10.s64 = ctx.r11.s64 + 91;
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// stwx r29,r9,r31
	REX_STORE_U32(ctx.r9.u32 + ctx.r31.u32, ctx.r29.u32);
	// lwz r11,360(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 360);
	// addi r8,r11,1
	ctx.r8.s64 = ctx.r11.s64 + 1;
	// stw r8,360(r31)
	REX_STORE_U32(ctx.r31.u32 + 360, ctx.r8.u32);
	// bgt cr6,0x8285c61c
	if (ctx.cr6.gt) goto loc_8285C61C;
loc_8285C644:
	// lwz r7,332(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 332);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r28,r28,4
	ctx.r28.s64 = ctx.r28.s64 + 4;
	// cmpw cr6,r29,r7
	ctx.cr6.Compare<i32>(ctx.r29.s32, ctx.r7.s32, ctx.xer);
	// blt cr6,0x8285c578
	if (ctx.cr6.lt) goto loc_8285C578;
loc_8285C658:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82869480) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dd8
	ctx.lr = 0x82869488;
	__savegprlr_20(ctx, base);
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// lwz r11,280(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 280);
	// lwz r24,448(r30)
	ctx.r24.u64 = REX_LOAD_U32(ctx.r30.u32 + 448);
	// lwz r21,416(r30)
	ctx.r21.u64 = REX_LOAD_U32(ctx.r30.u32 + 416);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x828694cc
	if (ctx.cr6.eq) goto loc_828694CC;
	// lwz r10,40(r24)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r24.u32 + 40);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x828694cc
	if (!ctx.cr6.eq) goto loc_828694CC;
	// bl 0x828693d0
	ctx.lr = 0x828694B8;
	sub_828693D0(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x828694cc
	if (!ctx.cr6.eq) goto loc_828694CC;
loc_828694C0:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// b 0x82a02e28
	__restgprlr_20(ctx, base);
	return;
loc_828694CC:
	// lwz r9,8(r24)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r24.u32 + 8);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x828696c4
	if (!ctx.cr6.eq) goto loc_828696C4;
	// lwz r11,24(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// addi r20,r24,20
	ctx.r20.s64 = ctx.r24.s64 + 20;
	// stw r30,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r30.u32);
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// li r8,5
	ctx.r8.s64 = 5;
	// mr r10,r20
	ctx.r10.u64 = ctx.r20.u64;
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// stw r7,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r7.u32);
	// lwz r6,4(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r6,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r6.u32);
	// lwz r4,12(r24)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r24.u32 + 12);
	// lwz r5,16(r24)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r24.u32 + 16);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_8286950C:
	// lwz r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// stw r3,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r3.u32);
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// bdnz 0x8286950c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8286950C;
	// lwz r11,360(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 360);
	// li r26,0
	ctx.r26.s64 = 0;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x82869680
	if (!ctx.cr6.gt) goto loc_82869680;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r29,r31
	ctx.r29.u64 = ctx.r31.u64;
	// addi r28,r30,364
	ctx.r28.s64 = ctx.r30.s64 + 364;
	// addi r23,r11,12024
	ctx.r23.s64 = ctx.r11.s64 + 12024;
	// li r22,1
	ctx.r22.s64 = 1;
loc_82869544:
	// lwz r27,0(r28)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// cmpwi cr6,r5,8
	ctx.cr6.Compare<i32>(ctx.r5.s32, 8, ctx.xer);
	// lwz r25,0(r29)
	ctx.r25.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r10,r27,84
	ctx.r10.s64 = ctx.r27.s64 + 84;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r8,r9,r30
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r30.u32);
	// lwz r11,20(r8)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + 20);
	// addi r7,r11,11
	ctx.r7.s64 = ctx.r11.s64 + 11;
	// rlwinm r6,r7,2,0,29
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r31,r6,r24
	ctx.r31.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r24.u32);
	// bge cr6,0x8286959c
	if (!ctx.cr6.lt) goto loc_8286959C;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82868a48
	ctx.lr = 0x8286957C;
	sub_82868A48(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x828694c0
	if (ctx.cr6.eq) goto loc_828694C0;
	// lwz r5,92(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
	// lwz r4,88(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// cmpwi cr6,r5,8
	ctx.cr6.Compare<i32>(ctx.r5.s32, 8, ctx.xer);
	// bge cr6,0x8286959c
	if (!ctx.cr6.lt) goto loc_8286959C;
	// mr r7,r22
	ctx.r7.u64 = ctx.r22.u64;
	// b 0x828695d0
	goto loc_828695D0;
loc_8286959C:
	// addi r3,r5,-8
	ctx.r3.s64 = ctx.r5.s64 + -8;
	// sraw r11,r4,r3
	temp.u32 = ctx.r3.u32 & 0x3F;
	if (temp.u32 > 0x1F) temp.u32 = 0x1F;
	ctx.xer.ca = (ctx.r4.s32 < 0) & (((ctx.r4.s32 >> temp.u32) << temp.u32) != ctx.r4.s32);
	if (ctx.r3.u8 & 0x20) ctx.xer.ca = ctx.r4.s32 < 0;
	ctx.r11.s64 = ctx.r4.s32 >> temp.u32;
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// addi r10,r11,36
	ctx.r10.s64 = ctx.r11.s64 + 36;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r9,r31
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r31.u32);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq cr6,0x828695cc
	if (ctx.cr6.eq) goto loc_828695CC;
	// add r8,r11,r31
	ctx.r8.u64 = ctx.r11.u64 + ctx.r31.u64;
	// subf r5,r10,r5
	ctx.r5.u64 = ctx.r5.u64 - ctx.r10.u64;
	// lbz r31,1168(r8)
	ctx.r31.u64 = REX_LOAD_U8(ctx.r8.u32 + 1168);
	// b 0x828695f0
	goto loc_828695F0;
loc_828695CC:
	// li r7,9
	ctx.r7.s64 = 9;
loc_828695D0:
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82868bb0
	ctx.lr = 0x828695DC;
	sub_82868BB0(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// blt cr6,0x828694c0
	if (ctx.cr6.lt) goto loc_828694C0;
	// lwz r4,88(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r5,92(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
loc_828695F0:
	// cmpwi cr6,r31,0
	ctx.cr6.Compare<i32>(ctx.r31.s32, 0, ctx.xer);
	// beq cr6,0x8286964c
	if (ctx.cr6.eq) goto loc_8286964C;
	// cmpw cr6,r5,r31
	ctx.cr6.Compare<i32>(ctx.r5.s32, ctx.r31.s32, ctx.xer);
	// bge cr6,0x8286961c
	if (!ctx.cr6.lt) goto loc_8286961C;
	// mr r6,r31
	ctx.r6.u64 = ctx.r31.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82868a48
	ctx.lr = 0x8286960C;
	sub_82868A48(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x828694c0
	if (ctx.cr6.eq) goto loc_828694C0;
	// lwz r4,88(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r5,92(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 92);
loc_8286961C:
	// subf r5,r31,r5
	ctx.r5.u64 = ctx.r5.u64 - ctx.r31.u64;
	// rlwinm r11,r31,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// slw r10,r22,r31
	ctx.r10.u64 = ctx.r31.u8 & 0x20 ? 0 : (ctx.r22.u32 << (ctx.r31.u8 & 0x3F));
	// addi r7,r10,-1
	ctx.r7.s64 = ctx.r10.s64 + -1;
	// lwzx r3,r11,r23
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r23.u32);
	// sraw r6,r4,r5
	temp.u32 = ctx.r5.u32 & 0x3F;
	if (temp.u32 > 0x1F) temp.u32 = 0x1F;
	ctx.xer.ca = (ctx.r4.s32 < 0) & (((ctx.r4.s32 >> temp.u32) << temp.u32) != ctx.r4.s32);
	if (ctx.r5.u8 & 0x20) ctx.xer.ca = ctx.r4.s32 < 0;
	ctx.r6.s64 = ctx.r4.s32 >> temp.u32;
	// and r31,r7,r6
	ctx.r31.u64 = ctx.r7.u64 & ctx.r6.u64;
	// cmpw cr6,r31,r3
	ctx.cr6.Compare<i32>(ctx.r31.s32, ctx.r3.s32, ctx.xer);
	// bge cr6,0x8286964c
	if (!ctx.cr6.lt) goto loc_8286964C;
	// addi r10,r23,64
	ctx.r10.s64 = ctx.r23.s64 + 64;
	// lwzx r11,r11,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
	// add r31,r11,r31
	ctx.r31.u64 = ctx.r11.u64 + ctx.r31.u64;
loc_8286964C:
	// rlwinm r10,r27,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r1,116
	ctx.r9.s64 = ctx.r1.s64 + 116;
	// addi r26,r26,1
	ctx.r26.s64 = ctx.r26.s64 + 1;
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// addi r28,r28,4
	ctx.r28.s64 = ctx.r28.s64 + 4;
	// lwzx r11,r10,r9
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// stwx r11,r10,r9
	REX_STORE_U32(ctx.r10.u32 + ctx.r9.u32, ctx.r11.u32);
	// slw r8,r11,r21
	ctx.r8.u64 = ctx.r21.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r21.u8 & 0x3F));
	// sth r8,0(r25)
	REX_STORE_U16(ctx.r25.u32 + 0, ctx.r8.u16);
	// lwz r6,360(r30)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 360);
	// cmpw cr6,r26,r6
	ctx.cr6.Compare<i32>(ctx.r26.s32, ctx.r6.s32, ctx.xer);
	// blt cr6,0x82869544
	if (ctx.cr6.lt) goto loc_82869544;
loc_82869680:
	// lwz r9,80(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// lwz r3,24(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// mr r10,r20
	ctx.r10.u64 = ctx.r20.u64;
	// stw r9,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r9.u32);
	// li r9,5
	ctx.r9.s64 = 5;
	// lwz r8,84(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// lwz r7,24(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
	// stw r8,4(r7)
	REX_STORE_U32(ctx.r7.u32 + 4, ctx.r8.u32);
	// stw r4,12(r24)
	REX_STORE_U32(ctx.r24.u32 + 12, ctx.r4.u32);
	// stw r5,16(r24)
	REX_STORE_U32(ctx.r24.u32 + 16, ctx.r5.u32);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_828696B0:
	// lwz r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r6,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r6.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x828696b0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_828696B0;
loc_828696C4:
	// lwz r11,40(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 40);
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r5,r11,-1
	ctx.r5.s64 = ctx.r11.s64 + -1;
	// stw r5,40(r24)
	REX_STORE_U32(ctx.r24.u32 + 40, ctx.r5.u32);
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
	// b 0x82a02e28
	__restgprlr_20(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8287D820) {
	REX_FUNC_PROLOGUE();
	// b 0x8287d2e8
	REX_MUSTTAIL return sub_8287D2E8(ctx, base);
}

DEFINE_REX_FUNC(sub_8287D928) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r11,r11,20384
	ctx.r11.s64 = ctx.r11.s64 + 20384;
	// lvx128 v1,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x8287d758
	REX_MUSTTAIL return sub_8287D758(ctx, base);
}

DEFINE_REX_FUNC(sub_8287E408) {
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
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r3,r30,8
	ctx.r3.s64 = ctx.r30.s64 + 8;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// bl 0x8287e168
	ctx.lr = 0x8287E430;
	sub_8287E168(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8287e168
	ctx.lr = 0x8287E440;
	sub_8287E168(ctx, base);
	// li r11,16
	ctx.r11.s64 = 16;
loc_8287E444:
	// lvx128 v0,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addic. r11,r11,-1
	ctx.xer.ca = ctx.r11.u32 > 0;
	ctx.r11.s64 = ctx.r11.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// vpermwi128 v0,v0,17
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xEE));
	// stvx v0,r0,r31
	ea = (ctx.r31.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// bne 0x8287e444
	if (!ctx.cr0.eq) goto loc_8287E444;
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

DEFINE_REX_FUNC(sub_828822A8) {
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
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lwz r3,20(r8)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r8.u32 + 20);
	// clrlwi. r10,r4,24
	ctx.r10.u64 = ctx.r4.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828823ec
	if (ctx.cr0.eq) goto loc_828823EC;
	// clrlwi. r10,r5,24
	ctx.r10.u64 = ctx.r5.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// stw r7,4(r8)
	REX_STORE_U32(ctx.r8.u32 + 4, ctx.r7.u32);
	// beq 0x82882390
	if (ctx.cr0.eq) goto loc_82882390;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// clrlwi. r9,r10,27
	ctx.r9.u64 = ctx.r10.u32 & 0x1F;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq 0x82882308
	if (ctx.cr0.eq) goto loc_82882308;
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// bne cr6,0x828822fc
	if (!ctx.cr6.eq) goto loc_828822FC;
	// lwz r9,24(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 24);
	// rlwinm r10,r10,12,27,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 12) & 0x1F;
	// lbzx r10,r10,r9
	ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + ctx.r9.u32);
	// lwz r9,8(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// rlwimi r9,r10,14,16,17
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 14) & 0xC000) | (ctx.r9.u64 & 0xFFFFFFFFFFFF3FFF);
	// stw r9,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r9.u32);
loc_828822FC:
	// mr r4,r11
	ctx.r4.u64 = ctx.r11.u64;
	// bl 0x827523c8
	ctx.lr = 0x82882304;
	sub_827523C8(ctx, base);
	// b 0x82882438
	goto loc_82882438;
loc_82882308:
	// lwz r9,8(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 8);
	// lwz r10,0(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq 0x82882380
	if (ctx.cr0.eq) goto loc_82882380;
loc_82882318:
	// clrlwi r10,r10,20
	ctx.r10.u64 = ctx.r10.u32 & 0xFFF;
	// cmplw cr6,r10,r7
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r7.u32, ctx.xer);
	// beq cr6,0x82882334
	if (ctx.cr6.eq) goto loc_82882334;
	// addi r9,r9,4
	ctx.r9.s64 = ctx.r9.s64 + 4;
	// lwz r10,0(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne 0x82882318
	if (!ctx.cr0.eq) goto loc_82882318;
loc_82882334:
	// lwz r10,0(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82882380
	if (ctx.cr6.eq) goto loc_82882380;
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// li r6,0
	ctx.r6.s64 = 0;
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// addi r4,r1,88
	ctx.r4.s64 = ctx.r1.s64 + 88;
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// stw r8,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r8.u32);
	// li r8,209
	ctx.r8.s64 = 209;
	// rlwimi r10,r8,3,20,31
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFF) | (ctx.r10.u64 & 0xFFFFFFFFFFFFF000);
	// stw r11,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r11.u32);
	// stw r10,92(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, ctx.r10.u32);
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// rlwimi r10,r11,24,20,23
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 24) & 0xF00) | (ctx.r10.u64 & 0xFFFFFFFFFFFFF0FF);
	// rlwinm r5,r10,24,24,31
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 24) & 0xFF;
	// bl 0x82752478
	ctx.lr = 0x8288237C;
	sub_82752478(ctx, base);
	// b 0x82882438
	goto loc_82882438;
loc_82882380:
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r11
	ctx.r4.u64 = ctx.r11.u64;
	// bl 0x82752420
	ctx.lr = 0x8288238C;
	sub_82752420(ctx, base);
	// b 0x82882438
	goto loc_82882438;
loc_82882390:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm. r10,r9,0,16,16
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x8000;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828823e0
	if (ctx.cr0.eq) goto loc_828823E0;
	// clrlwi r10,r9,26
	ctx.r10.u64 = ctx.r9.u32 & 0x3F;
	// cmplwi cr6,r10,63
	ctx.cr6.Compare<u32>(ctx.r10.u32, 63, ctx.xer);
	// bne cr6,0x828823e0
	if (!ctx.cr6.eq) goto loc_828823E0;
	// lbz r8,12(r8)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r8.u32 + 12);
	// lis r10,-32254
	ctx.r10.s64 = -2113798144;
	// lis r7,-241
	ctx.r7.s64 = -15794176;
	// addi r10,r10,21476
	ctx.r10.s64 = ctx.r10.s64 + 21476;
	// clrlwi r8,r8,29
	ctx.r8.u64 = ctx.r8.u32 & 0x7;
	// lis r6,-16
	ctx.r6.s64 = -1048576;
	// ori r7,r7,65535
	ctx.r7.u64 = ctx.r7.u64 | 65535;
	// ori r6,r6,65535
	ctx.r6.u64 = ctx.r6.u64 | 65535;
	// lbzx r10,r8,r10
	ctx.r10.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r10.u32);
	// rlwimi r7,r10,20,8,11
	ctx.r7.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 20) & 0xF00000) | (ctx.r7.u64 & 0xFFFFFFFFFF0FFFFF);
	// rlwimi r6,r10,16,12,15
	ctx.r6.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 16) & 0xF0000) | (ctx.r6.u64 & 0xFFFFFFFFFFF0FFFF);
	// and r10,r7,r6
	ctx.r10.u64 = ctx.r7.u64 & ctx.r6.u64;
	// and r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 & ctx.r9.u64;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
loc_828823E0:
	// mr r4,r11
	ctx.r4.u64 = ctx.r11.u64;
	// bl 0x82752578
	ctx.lr = 0x828823E8;
	sub_82752578(ctx, base);
	// b 0x82882438
	goto loc_82882438;
loc_828823EC:
	// ld r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// li r11,1
	ctx.r11.s64 = 1;
	// lwz r10,84(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// rlwinm r10,r10,20,28,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 20) & 0xF;
	// slw r11,r11,r10
	ctx.r11.u64 = ctx.r10.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r10.u8 & 0x3F));
	// andi. r11,r11,24702
	ctx.r11.u64 = ctx.r11.u64 & 24702;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x82882430
	if (ctx.cr0.eq) goto loc_82882430;
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lwz r10,0(r8)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// subf r10,r10,r11
	ctx.r10.u64 = ctx.r11.u64 - ctx.r10.u64;
	// rlwimi r10,r11,0,0,19
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFF000) | (ctx.r10.u64 & 0xFFFFFFFF00000FFF);
	// stw r10,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r10.u32);
loc_82882430:
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x82752580
	ctx.lr = 0x82882438;
	sub_82752580(ctx, base);
loc_82882438:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82891F40) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82891F48;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r4,9351
	ctx.r4.s64 = 612827136;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// subf r11,r11,r10
	ctx.r11.u64 = ctx.r10.u64 - ctx.r11.u64;
	// srawi r11,r11,2
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r11.s32 >> 2;
	// addi r11,r11,16379
	ctx.r11.s64 = ctx.r11.s64 + 16379;
	// rlwinm r29,r11,2,0,29
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x827930e0
	ctx.lr = 0x82891F74;
	sub_827930E0(ctx, base);
	// mr. r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	ctx.cr0.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// bne 0x82891f8c
	if (!ctx.cr0.eq) goto loc_82891F8C;
	// bl 0x82790420
	ctx.lr = 0x82891F80;
	sub_82790420(ctx, base);
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,14
	ctx.r3.u64 = ctx.r3.u64 | 14;
	// b 0x82891fcc
	goto loc_82891FCC;
loc_82891F8C:
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi r4,0
	ctx.cr0.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq 0x82891fbc
	if (ctx.cr0.eq) goto loc_82891FBC;
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x82891fb0
	if (ctx.cr0.eq) goto loc_82891FB0;
	// rlwinm r5,r11,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82a02e70
	ctx.lr = 0x82891FB0;
	sub_82A02E70(ctx, base);
loc_82891FB0:
	// lis r4,9351
	ctx.r4.s64 = 612827136;
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// bl 0x82793178
	ctx.lr = 0x82891FBC;
	sub_82793178(ctx, base);
loc_82891FBC:
	// add r11,r29,r30
	ctx.r11.u64 = ctx.r29.u64 + ctx.r30.u64;
	// stw r30,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r30.u32);
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r11,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r11.u32);
loc_82891FCC:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82896A50) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82896A58;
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
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// addi r30,r11,27944
	ctx.r30.s64 = ctx.r11.s64 + 27944;
	// bne cr6,0x82896a98
	if (!ctx.cr6.eq) goto loc_82896A98;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,2228
	ctx.r7.s64 = 2228;
	// addi r5,r11,28452
	ctx.r5.s64 = ctx.r11.s64 + 28452;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82896A98;
	sub_82892670(ctx, base);
loc_82896A98:
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x82896abc
	if (!ctx.cr6.eq) goto loc_82896ABC;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,2229
	ctx.r7.s64 = 2229;
	// addi r5,r11,28372
	ctx.r5.s64 = ctx.r11.s64 + 28372;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82896ABC;
	sub_82892670(ctx, base);
loc_82896ABC:
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82896ae4
	if (ctx.cr6.eq) goto loc_82896AE4;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,2232
	ctx.r7.s64 = 2232;
	// addi r5,r11,28428
	ctx.r5.s64 = ctx.r11.s64 + 28428;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82896AE4;
	sub_82892670(ctx, base);
loc_82896AE4:
	// lwz r11,20(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82896b0c
	if (ctx.cr6.eq) goto loc_82896B0C;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,2233
	ctx.r7.s64 = 2233;
	// addi r5,r11,28408
	ctx.r5.s64 = ctx.r11.s64 + 28408;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82896B0C;
	sub_82892670(ctx, base);
loc_82896B0C:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// stw r28,0(r29)
	REX_STORE_U32(ctx.r29.u32 + 0, ctx.r28.u32);
	// bl 0x82895940
	ctx.lr = 0x82896B18;
	sub_82895940(ctx, base);
	// cmplwi r3,0
	ctx.cr0.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// stw r3,16(r29)
	REX_STORE_U32(ctx.r29.u32 + 16, ctx.r3.u32);
	// bne 0x82896b40
	if (!ctx.cr0.eq) goto loc_82896B40;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,2242
	ctx.r7.s64 = 2242;
	// addi r5,r11,28388
	ctx.r5.s64 = ctx.r11.s64 + 28388;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x82896B40;
	sub_82892670(ctx, base);
loc_82896B40:
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r10,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// stw r11,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r11.u32);
	// lwz r11,16(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
	// stw r11,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r11.u32);
	// stw r10,20(r29)
	REX_STORE_U32(ctx.r29.u32 + 20, ctx.r10.u32);
	// stw r9,24(r29)
	REX_STORE_U32(ctx.r29.u32 + 24, ctx.r9.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8289FED8) {
	REX_FUNC_PROLOGUE();
	// lwz r7,4(r4)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
	// li r6,0
	ctx.r6.s64 = 0;
loc_8289FEE0:
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r11,16(r7)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 16);
	// subf r11,r6,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r6.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x8289ffac
	if (ctx.cr0.eq) goto loc_8289FFAC;
	// lwz r8,0(r7)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r7.u32 + 0);
	// rlwinm. r11,r8,0,1,1
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0x40000000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8289ff1c
	if (ctx.cr0.eq) goto loc_8289FF1C;
	// rlwinm. r11,r8,0,4,6
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0xE000000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// beq 0x8289ff20
	if (ctx.cr0.eq) goto loc_8289FF20;
loc_8289FF1C:
	// mr r11,r6
	ctx.r11.u64 = ctx.r6.u64;
loc_8289FF20:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8289ffac
	if (ctx.cr0.eq) goto loc_8289FFAC;
	// lwz r9,8(r7)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r7.u32 + 8);
loc_8289FF2C:
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8289ff88
	if (ctx.cr6.eq) goto loc_8289FF88;
	// lwz r11,16(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 16);
	// subf r11,r6,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r6.u64;
	// cntlzw r11,r11
	ctx.r11.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	// xori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 ^ 1;
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x8289ff80
	if (ctx.cr0.eq) goto loc_8289FF80;
	// lwz r10,0(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// rlwinm. r11,r10,0,1,1
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0x40000000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8289ff68
	if (ctx.cr0.eq) goto loc_8289FF68;
	// rlwinm. r11,r10,0,4,6
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xE000000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// beq 0x8289ff6c
	if (ctx.cr0.eq) goto loc_8289FF6C;
loc_8289FF68:
	// mr r11,r6
	ctx.r11.u64 = ctx.r6.u64;
loc_8289FF6C:
	// clrlwi. r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8289ff80
	if (ctx.cr0.eq) goto loc_8289FF80;
	// xor r11,r10,r8
	ctx.r11.u64 = ctx.r10.u64 ^ ctx.r8.u64;
	// rlwinm. r11,r11,0,7,18
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x1FFE000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x8289ffac
	if (ctx.cr0.eq) goto loc_8289FFAC;
loc_8289FF80:
	// lwz r9,8(r9)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// b 0x8289ff2c
	goto loc_8289FF2C;
loc_8289FF88:
	// rlwinm r11,r8,19,20,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 19) & 0xFFF;
	// cmpwi cr6,r11,4
	ctx.cr6.Compare<i32>(ctx.r11.s32, 4, ctx.xer);
	// beq cr6,0x8289ffac
	if (ctx.cr6.eq) goto loc_8289FFAC;
	// addi r11,r11,10
	ctx.r11.s64 = ctx.r11.s64 + 10;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r10,r11,r3
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r3.u32);
	// cmplw cr6,r4,r10
	ctx.cr6.Compare<u32>(ctx.r4.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x8289ffb4
	if (!ctx.cr6.eq) goto loc_8289FFB4;
	// stwx r6,r11,r3
	REX_STORE_U32(ctx.r11.u32 + ctx.r3.u32, ctx.r6.u32);
loc_8289FFAC:
	// lwz r7,8(r7)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + 8);
	// b 0x8289fee0
	goto loc_8289FEE0;
loc_8289FFB4:
	// lwz r3,32(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 32);
	// li r4,4800
	ctx.r4.s64 = 4800;
	// b 0x82885d08
	REX_MUSTTAIL return sub_82885D08(ctx, base);
}

DEFINE_REX_FUNC(sub_828AE6B8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x828AE6C0;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// addi r11,r4,9
	ctx.r11.s64 = ctx.r4.s64 + 9;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// rlwinm r30,r11,2,0,29
	ctx.r30.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// mr r5,r6
	ctx.r5.u64 = ctx.r6.u64;
	// lwzx r4,r30,r31
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r31.u32);
	// bl 0x828ae5e0
	ctx.lr = 0x828AE6E0;
	sub_828AE5E0(ctx, base);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a9b38
	ctx.lr = 0x828AE6EC;
	sub_828A9B38(ctx, base);
	// stwx r3,r30,r31
	REX_STORE_U32(ctx.r30.u32 + ctx.r31.u32, ctx.r3.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828B2BC0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dd4
	ctx.lr = 0x828B2BC8;
	__savegprlr_19(ctx, base);
	// stwu r1,-224(r1)
	ea = -224 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r26,324(r1)
	ctx.r26.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 324);
	// mr r29,r7
	ctx.r29.u64 = ctx.r7.u64;
	// mr r23,r8
	ctx.r23.u64 = ctx.r8.u64;
	// mr r28,r10
	ctx.r28.u64 = ctx.r10.u64;
	// mr r22,r6
	ctx.r22.u64 = ctx.r6.u64;
	// mr r24,r9
	ctx.r24.u64 = ctx.r9.u64;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// mr r7,r23
	ctx.r7.u64 = ctx.r23.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r25,r5
	ctx.r25.u64 = ctx.r5.u64;
	// li r21,0
	ctx.r21.s64 = 0;
	// bl 0x828b29c8
	ctx.lr = 0x828B2C08;
	sub_828B29C8(ctx, base);
	// lwz r27,332(r1)
	ctx.r27.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 332);
	// lwz r20,316(r1)
	ctx.r20.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 316);
	// lwz r19,308(r1)
	ctx.r19.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 308);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828b2c88
	if (ctx.cr0.eq) goto loc_828B2C88;
	// mr r9,r27
	ctx.r9.u64 = ctx.r27.u64;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// mr r7,r24
	ctx.r7.u64 = ctx.r24.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r22
	ctx.r5.u64 = ctx.r22.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828b29c8
	ctx.lr = 0x828B2C3C;
	sub_828B29C8(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828b2c88
	if (ctx.cr0.eq) goto loc_828B2C88;
	// lwz r10,8(r26)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r26.u32 + 8);
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq 0x828b2c7c
	if (ctx.cr0.eq) goto loc_828B2C7C;
	// lwz r11,8(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 8);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x828b2c7c
	if (ctx.cr0.eq) goto loc_828B2C7C;
	// lwz r9,0(r26)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// rlwinm. r9,r9,0,20,26
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFE0;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne 0x828b2c88
	if (!ctx.cr0.eq) goto loc_828B2C88;
	// lwz r9,0(r27)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// rlwinm. r9,r9,0,20,26
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFE0;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne 0x828b2c88
	if (!ctx.cr0.eq) goto loc_828B2C88;
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// bne cr6,0x828b2c88
	if (!ctx.cr6.eq) goto loc_828B2C88;
loc_828B2C7C:
	// stw r23,0(r19)
	REX_STORE_U32(ctx.r19.u32 + 0, ctx.r23.u32);
	// li r21,1
	ctx.r21.s64 = 1;
	// stw r24,0(r20)
	REX_STORE_U32(ctx.r20.u32 + 0, ctx.r24.u32);
loc_828B2C88:
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// mr r7,r24
	ctx.r7.u64 = ctx.r24.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r25
	ctx.r5.u64 = ctx.r25.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828b29c8
	ctx.lr = 0x828B2CA8;
	sub_828B29C8(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828b2d6c
	if (ctx.cr0.eq) goto loc_828B2D6C;
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// mr r7,r23
	ctx.r7.u64 = ctx.r23.u64;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r22
	ctx.r5.u64 = ctx.r22.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828b29c8
	ctx.lr = 0x828B2CD0;
	sub_828B29C8(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828b2d6c
	if (ctx.cr0.eq) goto loc_828B2D6C;
	// lwz r7,80(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// clrlwi. r11,r21,24
	ctx.r11.u64 = ctx.r21.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// lwz r6,96(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// beq 0x828b2d10
	if (ctx.cr0.eq) goto loc_828B2D10;
	// lwz r10,0(r26)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// rlwinm r11,r6,27,25,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 27) & 0x7F;
	// lwz r8,0(r27)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// rlwinm r9,r10,27,25,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x7F;
	// rlwinm r8,r8,27,25,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 27) & 0x7F;
	// rlwinm r10,r7,27,25,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 27) & 0x7F;
	// add r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 + ctx.r8.u64;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// bge cr6,0x828b2d6c
	if (!ctx.cr6.lt) goto loc_828B2D6C;
loc_828B2D10:
	// lwz r11,88(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r10,104(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x828b2d40
	if (ctx.cr6.eq) goto loc_828B2D40;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x828b2d40
	if (ctx.cr6.eq) goto loc_828B2D40;
	// rlwinm. r9,r7,0,20,26
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 0) & 0xFE0;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne 0x828b2d6c
	if (!ctx.cr0.eq) goto loc_828B2D6C;
	// rlwinm. r9,r6,0,20,26
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 0) & 0xFE0;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne 0x828b2d6c
	if (!ctx.cr0.eq) goto loc_828B2D6C;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x828b2d6c
	if (!ctx.cr6.eq) goto loc_828B2D6C;
loc_828B2D40:
	// lwz r9,84(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// li r21,1
	ctx.r21.s64 = 1;
	// lwz r8,100(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// stw r24,0(r19)
	REX_STORE_U32(ctx.r19.u32 + 0, ctx.r24.u32);
	// stw r23,0(r20)
	REX_STORE_U32(ctx.r20.u32 + 0, ctx.r23.u32);
	// stw r7,0(r26)
	REX_STORE_U32(ctx.r26.u32 + 0, ctx.r7.u32);
	// stw r9,4(r26)
	REX_STORE_U32(ctx.r26.u32 + 4, ctx.r9.u32);
	// stw r11,8(r26)
	REX_STORE_U32(ctx.r26.u32 + 8, ctx.r11.u32);
	// stw r6,0(r27)
	REX_STORE_U32(ctx.r27.u32 + 0, ctx.r6.u32);
	// stw r8,4(r27)
	REX_STORE_U32(ctx.r27.u32 + 4, ctx.r8.u32);
	// stw r10,8(r27)
	REX_STORE_U32(ctx.r27.u32 + 8, ctx.r10.u32);
loc_828B2D6C:
	// mr r3,r21
	ctx.r3.u64 = ctx.r21.u64;
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// b 0x82a02e24
	__restgprlr_19(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_828D9158) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x828D9160;
	__savegprlr_23(ctx, base);
	// stwu r1,-176(r1)
	ea = -176 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r23,r3
	ctx.r23.u64 = ctx.r3.u64;
	// addi r29,r4,1
	ctx.r29.s64 = ctx.r4.s64 + 1;
	// lis r11,-32114
	ctx.r11.s64 = -2104623104;
	// mr r6,r23
	ctx.r6.u64 = ctx.r23.u64;
	// addi r5,r11,-29256
	ctx.r5.s64 = ctx.r11.s64 + -29256;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x828d8bb8
	ctx.lr = 0x828D9184;
	sub_828D8BB8(ctx, base);
	// lwz r11,4(r23)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r23.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828d9194
	if (ctx.cr0.eq) goto loc_828D9194;
	// li r11,0
	ctx.r11.s64 = 0;
loc_828D9194:
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
	// li r28,-1
	ctx.r28.s64 = -1;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x828d91fc
	if (ctx.cr6.eq) goto loc_828D91FC;
loc_828D91A4:
	// addi r31,r30,40
	ctx.r31.s64 = ctx.r30.s64 + 40;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828d9038
	ctx.lr = 0x828D91B4;
	sub_828D9038(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// not r10,r11
	ctx.r10.u64 = ~ctx.r11.u64;
	// clrlwi. r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne 0x828d91cc
	if (!ctx.cr0.eq) goto loc_828D91CC;
	// stw r28,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r28.u32);
	// b 0x828d91e0
	goto loc_828D91E0;
loc_828D91CC:
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// li r4,255
	ctx.r4.s64 = 255;
	// addi r3,r11,4
	ctx.r3.s64 = ctx.r11.s64 + 4;
	// rlwinm r5,r10,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a03370
	ctx.lr = 0x828D91E0;
	sub_82A03370(ctx, base);
loc_828D91E0:
	// rlwinm r11,r30,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r30,4(r11)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// clrlwi. r11,r30,31
	ctx.r11.u64 = ctx.r30.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828d91f4
	if (ctx.cr0.eq) goto loc_828D91F4;
	// li r30,0
	ctx.r30.s64 = 0;
loc_828D91F4:
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x828d91a4
	if (!ctx.cr6.eq) goto loc_828D91A4;
loc_828D91FC:
	// lwz r11,4(r23)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r23.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828d920c
	if (ctx.cr0.eq) goto loc_828D920C;
	// li r11,0
	ctx.r11.s64 = 0;
loc_828D920C:
	// addi r31,r11,40
	ctx.r31.s64 = ctx.r11.s64 + 40;
	// li r24,1
	ctx.r24.s64 = 1;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// not r10,r11
	ctx.r10.u64 = ~ctx.r11.u64;
	// clrlwi. r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne 0x828d922c
	if (!ctx.cr0.eq) goto loc_828D922C;
	// stw r24,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r24.u32);
	// b 0x828d9240
	goto loc_828D9240;
loc_828D922C:
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,4
	ctx.r3.s64 = ctx.r11.s64 + 4;
	// rlwinm r5,r10,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a03370
	ctx.lr = 0x828D9240;
	sub_82A03370(ctx, base);
loc_828D9240:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// not r10,r11
	ctx.r10.u64 = ~ctx.r11.u64;
	// clrlwi. r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828d9254
	if (ctx.cr0.eq) goto loc_828D9254;
	// addi r31,r11,4
	ctx.r31.s64 = ctx.r11.s64 + 4;
loc_828D9254:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// ori r11,r11,4
	ctx.r11.u64 = ctx.r11.u64 | 4;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
loc_828D9260:
	// lwz r11,4(r23)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r23.u32 + 4);
	// li r29,0
	ctx.r29.s64 = 0;
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828d9274
	if (ctx.cr0.eq) goto loc_828D9274;
	// li r11,0
	ctx.r11.s64 = 0;
loc_828D9274:
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// b 0x828d9334
	goto loc_828D9334;
loc_828D927C:
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// not r10,r11
	ctx.r10.u64 = ~ctx.r11.u64;
	// clrlwi. r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne 0x828d9294
	if (!ctx.cr0.eq) goto loc_828D9294;
	// stw r28,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r28.u32);
	// b 0x828d92a8
	goto loc_828D92A8;
loc_828D9294:
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// li r4,255
	ctx.r4.s64 = 255;
	// addi r3,r11,4
	ctx.r3.s64 = ctx.r11.s64 + 4;
	// rlwinm r5,r10,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a03370
	ctx.lr = 0x828D92A8;
	sub_82A03370(ctx, base);
loc_828D92A8:
	// lwz r31,8(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
loc_828D92AC:
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x828d92cc
	if (ctx.cr6.eq) goto loc_828D92CC;
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,40
	ctx.r4.s64 = ctx.r11.s64 + 40;
	// bl 0x828d8c78
	ctx.lr = 0x828D92C4;
	sub_828D8C78(ctx, base);
	// lwz r31,12(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// b 0x828d92ac
	goto loc_828D92AC;
loc_828D92CC:
	// lwz r10,80(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lwz r9,48(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 48);
	// not r11,r10
	ctx.r11.u64 = ~ctx.r10.u64;
	// clrlwi. r8,r11,31
	ctx.r8.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// clrlwi r11,r9,13
	ctx.r11.u64 = ctx.r9.u32 & 0x7FFFF;
	// addi r9,r10,4
	ctx.r9.s64 = ctx.r10.s64 + 4;
	// bne 0x828d92ec
	if (!ctx.cr0.eq) goto loc_828D92EC;
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
loc_828D92EC:
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r31,r30,40
	ctx.r31.s64 = ctx.r30.s64 + 40;
	// rlwinm r10,r11,29,3,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 29) & 0x1FFFFFFC;
	// clrlwi r11,r11,27
	ctx.r11.u64 = ctx.r11.u32 & 0x1F;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwzx r8,r10,r9
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// slw r11,r24,r11
	ctx.r11.u64 = ctx.r11.u8 & 0x20 ? 0 : (ctx.r24.u32 << (ctx.r11.u8 & 0x3F));
	// or r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 | ctx.r8.u64;
	// stwx r11,r10,r9
	REX_STORE_U32(ctx.r10.u32 + ctx.r9.u32, ctx.r11.u32);
	// bl 0x828d8d38
	ctx.lr = 0x828D9318;
	sub_828D8D38(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828d9330
	if (!ctx.cr0.eq) goto loc_828D9330;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828d8c20
	ctx.lr = 0x828D932C;
	sub_828D8C20(ctx, base);
	// mr r29,r24
	ctx.r29.u64 = ctx.r24.u64;
loc_828D9330:
	// rlwinm r11,r30,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 0) & 0xFFFFFFFE;
loc_828D9334:
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828d9344
	if (ctx.cr0.eq) goto loc_828D9344;
	// li r11,0
	ctx.r11.s64 = 0;
loc_828D9344:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// mr r30,r11
	ctx.r30.u64 = ctx.r11.u64;
	// bne cr6,0x828d927c
	if (!ctx.cr6.eq) goto loc_828D927C;
	// clrlwi. r11,r29,24
	ctx.r11.u64 = ctx.r29.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828d9260
	if (!ctx.cr0.eq) goto loc_828D9260;
loc_828D9358:
	// lwz r11,4(r23)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r23.u32 + 4);
	// li r26,0
	ctx.r26.s64 = 0;
	// li r25,0
	ctx.r25.s64 = 0;
	// b 0x828d93e8
	goto loc_828D93E8;
loc_828D9368:
	// addi r27,r28,40
	ctx.r27.s64 = ctx.r28.s64 + 40;
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// not r10,r11
	ctx.r10.u64 = ~ctx.r11.u64;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// clrlwi. r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne 0x828d9384
	if (!ctx.cr0.eq) goto loc_828D9384;
	// mr r11,r27
	ctx.r11.u64 = ctx.r27.u64;
loc_828D9384:
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm. r11,r11,31,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 31) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828d942c
	if (ctx.cr0.eq) goto loc_828D942C;
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// not r10,r11
	ctx.r10.u64 = ~ctx.r11.u64;
	// clrlwi. r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne 0x828d93a8
	if (!ctx.cr0.eq) goto loc_828D93A8;
	// stw r24,0(r27)
	REX_STORE_U32(ctx.r27.u32 + 0, ctx.r24.u32);
	// b 0x828d93bc
	goto loc_828D93BC;
loc_828D93A8:
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,4
	ctx.r3.s64 = ctx.r11.s64 + 4;
	// rlwinm r5,r10,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82a03370
	ctx.lr = 0x828D93BC;
	sub_82A03370(ctx, base);
loc_828D93BC:
	// lwz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// not r10,r11
	ctx.r10.u64 = ~ctx.r11.u64;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// clrlwi. r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne 0x828d93d4
	if (!ctx.cr0.eq) goto loc_828D93D4;
	// mr r11,r27
	ctx.r11.u64 = ctx.r27.u64;
loc_828D93D4:
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// ori r10,r10,2
	ctx.r10.u64 = ctx.r10.u64 | 2;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
loc_828D93E0:
	// rlwinm r11,r28,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
loc_828D93E8:
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828d93f4
	if (ctx.cr0.eq) goto loc_828D93F4;
	// li r11,0
	ctx.r11.s64 = 0;
loc_828D93F4:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// mr r28,r11
	ctx.r28.u64 = ctx.r11.u64;
	// bne cr6,0x828d9368
	if (!ctx.cr6.eq) goto loc_828D9368;
	// clrlwi. r11,r25,24
	ctx.r11.u64 = ctx.r25.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828d9410
	if (ctx.cr0.eq) goto loc_828D9410;
	// clrlwi. r11,r26,24
	ctx.r11.u64 = ctx.r26.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828d9570
	if (ctx.cr0.eq) goto loc_828D9570;
loc_828D9410:
	// clrlwi. r11,r26,24
	ctx.r11.u64 = ctx.r26.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828d9358
	if (!ctx.cr0.eq) goto loc_828D9358;
	// lwz r11,4(r23)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r23.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828d95ac
	if (ctx.cr0.eq) goto loc_828D95AC;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x828d95ac
	goto loc_828D95AC;
loc_828D942C:
	// lwz r29,8(r28)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
	// mr r30,r29
	ctx.r30.u64 = ctx.r29.u64;
loc_828D9434:
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x828d9478
	if (ctx.cr6.eq) goto loc_828D9478;
	// lwz r31,4(r30)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828c4360
	ctx.lr = 0x828D944C;
	sub_828C4360(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828d945c
	if (!ctx.cr0.eq) goto loc_828D945C;
	// lwz r30,12(r30)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// b 0x828d9434
	goto loc_828D9434;
loc_828D945C:
	// lwz r11,52(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 52);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x828d9470
	if (!ctx.cr6.eq) goto loc_828D9470;
	// mr r26,r24
	ctx.r26.u64 = ctx.r24.u64;
	// stw r31,52(r28)
	REX_STORE_U32(ctx.r28.u32 + 52, ctx.r31.u32);
loc_828D9470:
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x828d93e0
	if (!ctx.cr6.eq) goto loc_828D93E0;
loc_828D9478:
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// beq cr6,0x828d93e0
	if (ctx.cr6.eq) goto loc_828D93E0;
	// lwz r8,4(r29)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// addi r11,r8,40
	ctx.r11.s64 = ctx.r8.s64 + 40;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// not r9,r10
	ctx.r9.u64 = ~ctx.r10.u64;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// clrlwi. r9,r9,31
	ctx.r9.u64 = ctx.r9.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// bne 0x828d94a0
	if (!ctx.cr0.eq) goto loc_828D94A0;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
loc_828D94A0:
	// lwz r10,0(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// rlwinm. r10,r10,31,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 31) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne 0x828d9540
	if (!ctx.cr0.eq) goto loc_828D9540;
	// lwz r10,48(r28)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32 + 48);
	// clrlwi r9,r10,13
	ctx.r9.u64 = ctx.r10.u32 & 0x7FFFF;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// not r7,r10
	ctx.r7.u64 = ~ctx.r10.u64;
	// clrlwi. r7,r7,31
	ctx.r7.u64 = ctx.r7.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// beq 0x828d94c8
	if (ctx.cr0.eq) goto loc_828D94C8;
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
loc_828D94C8:
	// addi r10,r9,1
	ctx.r10.s64 = ctx.r9.s64 + 1;
	// rlwinm r9,r10,29,3,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 29) & 0x1FFFFFFC;
	// clrlwi r10,r10,27
	ctx.r10.u64 = ctx.r10.u32 & 0x1F;
	// lwzx r11,r9,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	// srw r11,r11,r10
	ctx.r11.u64 = ctx.r10.u8 & 0x20 ? 0 : (ctx.r11.u32 >> (ctx.r10.u8 & 0x3F));
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828d9540
	if (!ctx.cr0.eq) goto loc_828D9540;
	// lwz r31,52(r8)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r8.u32 + 52);
	// cmplwi r31,0
	ctx.cr0.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq 0x828d953c
	if (ctx.cr0.eq) goto loc_828D953C;
	// lwz r9,0(r27)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r27.u32 + 0);
	// not r11,r9
	ctx.r11.u64 = ~ctx.r9.u64;
	// clrlwi r8,r11,31
	ctx.r8.u64 = ctx.r11.u32 & 0x1;
loc_828D94FC:
	// lwz r11,48(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// addi r10,r9,4
	ctx.r10.s64 = ctx.r9.s64 + 4;
	// clrlwi r11,r11,13
	ctx.r11.u64 = ctx.r11.u32 & 0x7FFFF;
	// bne cr6,0x828d9514
	if (!ctx.cr6.eq) goto loc_828D9514;
	// mr r10,r27
	ctx.r10.u64 = ctx.r27.u64;
loc_828D9514:
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// rlwinm r7,r11,29,3,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 29) & 0x1FFFFFFC;
	// clrlwi r11,r11,27
	ctx.r11.u64 = ctx.r11.u32 & 0x1F;
	// lwzx r10,r7,r10
	ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r10.u32);
	// srw r11,r10,r11
	ctx.r11.u64 = ctx.r11.u8 & 0x20 ? 0 : (ctx.r10.u32 >> (ctx.r11.u8 & 0x3F));
	// clrlwi. r11,r11,31
	ctx.r11.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x828d9548
	if (!ctx.cr0.eq) goto loc_828D9548;
	// lwz r31,52(r31)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
	// cmplwi r31,0
	ctx.cr0.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne 0x828d94fc
	if (!ctx.cr0.eq) goto loc_828D94FC;
loc_828D953C:
	// mr r25,r24
	ctx.r25.u64 = ctx.r24.u64;
loc_828D9540:
	// lwz r29,12(r29)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
	// b 0x828d9478
	goto loc_828D9478;
loc_828D9548:
	// lwz r4,52(r28)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32 + 52);
	// cmplwi r4,0
	ctx.cr0.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq 0x828d9564
	if (ctx.cr0.eq) goto loc_828D9564;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828c4360
	ctx.lr = 0x828D955C;
	sub_828C4360(ctx, base);
	// clrlwi. r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x828d9540
	if (ctx.cr0.eq) goto loc_828D9540;
loc_828D9564:
	// mr r26,r24
	ctx.r26.u64 = ctx.r24.u64;
	// stw r31,52(r28)
	REX_STORE_U32(ctx.r28.u32 + 52, ctx.r31.u32);
	// b 0x828d9540
	goto loc_828D9540;
loc_828D9570:
	// li r4,4800
	ctx.r4.s64 = 4800;
	// mr r3,r23
	ctx.r3.u64 = ctx.r23.u64;
	// bl 0x82885d08
	ctx.lr = 0x828D957C;
	sub_82885D08(ctx, base);
loc_828D957C:
	// lwz r10,52(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 52);
	// cmplwi r10,0
	ctx.cr0.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq 0x828d9598
	if (ctx.cr0.eq) goto loc_828D9598;
	// lwz r9,56(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 56);
	// stw r9,60(r11)
	REX_STORE_U32(ctx.r11.u32 + 60, ctx.r9.u32);
	// stw r11,56(r10)
	REX_STORE_U32(ctx.r10.u32 + 56, ctx.r11.u32);
	// b 0x828d95ac
	goto loc_828D95AC;
loc_828D9598:
	// lwz r10,48(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 48);
	// rlwinm. r9,r10,12,31,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 12) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq 0x828d95ac
	if (ctx.cr0.eq) goto loc_828D95AC;
	// rlwinm r10,r10,0,12,10
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFFFFEFFFFF;
	// stw r10,48(r11)
	REX_STORE_U32(ctx.r11.u32 + 48, ctx.r10.u32);
loc_828D95AC:
	// rlwinm r11,r11,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x828d95c0
	if (ctx.cr0.eq) goto loc_828D95C0;
	// li r11,0
	ctx.r11.s64 = 0;
loc_828D95C0:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x828d957c
	if (!ctx.cr6.eq) goto loc_828D957C;
	// addi r1,r1,176
	ctx.r1.s64 = ctx.r1.s64 + 176;
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8290C620) {
	REX_FUNC_PROLOGUE();
	// clrlwi r10,r5,24
	ctx.r10.u64 = ctx.r5.u32 & 0xFF;
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// cntlzw r10,r10
	ctx.r10.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// mr r8,r7
	ctx.r8.u64 = ctx.r7.u64;
	// cmpwi cr6,r11,-1
	ctx.cr6.Compare<i32>(ctx.r11.s32, -1, ctx.xer);
	// rlwinm r4,r10,27,31,31
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// mr r7,r6
	ctx.r7.u64 = ctx.r6.u64;
	// bne cr6,0x8290c658
	if (!ctx.cr6.eq) goto loc_8290C658;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,3
	ctx.r5.s64 = 3;
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_TAIL_INDIRECT_FUNC(ctx.ctr.u32);
loc_8290C658:
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// mr r6,r11
	ctx.r6.u64 = ctx.r11.u64;
	// li r5,1
	ctx.r5.s64 = 1;
	// lwz r11,12(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_TAIL_INDIRECT_FUNC(ctx.ctr.u32);
}

DEFINE_REX_FUNC(sub_8290E570) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x8290E578;
	__savegprlr_26(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r26,r6
	ctx.r26.u64 = ctx.r6.u64;
	// addi r29,r11,20808
	ctx.r29.s64 = ctx.r11.s64 + 20808;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r27,r5
	ctx.r27.u64 = ctx.r5.u64;
	// cmplwi cr6,r26,0
	ctx.cr6.Compare<u32>(ctx.r26.u32, 0, ctx.xer);
	// addi r28,r11,-29888
	ctx.r28.s64 = ctx.r11.s64 + -29888;
	// bne cr6,0x8290e5c0
	if (!ctx.cr6.eq) goto loc_8290E5C0;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r7,163
	ctx.r7.s64 = 163;
	// addi r5,r11,-20404
	ctx.r5.s64 = ctx.r11.s64 + -20404;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x8290E5C0;
	sub_82892670(ctx, base);
loc_8290E5C0:
	// lwz r11,72(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 72);
	// cmplw cr6,r30,r11
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x8290e5e8
	if (ctx.cr6.lt) goto loc_8290E5E8;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,164
	ctx.r7.s64 = 164;
	// addi r5,r11,21304
	ctx.r5.s64 = ctx.r11.s64 + 21304;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x8290E5E8;
	sub_82892670(ctx, base);
loc_8290E5E8:
	// lwz r11,84(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// mulli r30,r30,12
	ctx.r30.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(12));
	// add r11,r11,r30
	ctx.r11.u64 = ctx.r11.u64 + ctx.r30.u64;
	// lwz r11,8(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// cmplw cr6,r27,r11
	ctx.cr6.Compare<u32>(ctx.r27.u32, ctx.r11.u32, ctx.xer);
	// blt cr6,0x8290e61c
	if (ctx.cr6.lt) goto loc_8290E61C;
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// li r7,165
	ctx.r7.s64 = 165;
	// addi r5,r11,21232
	ctx.r5.s64 = ctx.r11.s64 + 21232;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82892670
	ctx.lr = 0x8290E61C;
	sub_82892670(ctx, base);
loc_8290E61C:
	// lwz r11,84(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// lwz r9,8(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// add r11,r11,r30
	ctx.r11.u64 = ctx.r11.u64 + ctx.r30.u64;
	// lwz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mullw r11,r8,r27
	ctx.r11.s64 = static_cast<i64>(ctx.r8.s32) * static_cast<i64>(ctx.r27.s32);
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r11,r9
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// stw r11,0(r26)
	REX_STORE_U32(ctx.r26.u32 + 0, ctx.r11.u32);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829136E0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x829136E8;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r6
	ctx.r29.u64 = ctx.r6.u64;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// mr r31,r5
	ctx.r31.u64 = ctx.r5.u64;
	// li r6,4
	ctx.r6.s64 = 4;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// li r4,105
	ctx.r4.s64 = 105;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x8289d958
	ctx.lr = 0x8291370C;
	sub_8289D958(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x828a1228
	ctx.lr = 0x82913718;
	sub_828A1228(ctx, base);
	// mr r8,r29
	ctx.r8.u64 = ctx.r29.u64;
	// mr r7,r29
	ctx.r7.u64 = ctx.r29.u64;
	// li r6,105
	ctx.r6.s64 = 105;
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// bl 0x82913370
	ctx.lr = 0x82913734;
	sub_82913370(ctx, base);
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x82913770
	if (ctx.cr6.eq) goto loc_82913770;
	// rlwinm r11,r28,0,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 0) & 0xFFFFFFFE;
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r10,r31,-28
	ctx.r10.s64 = ctx.r31.s64 + -28;
	// addi r11,r11,28
	ctx.r11.s64 = ctx.r11.s64 + 28;
	// ori r8,r10,1
	ctx.r8.u64 = ctx.r10.u64 | 1;
	// addi r10,r11,4
	ctx.r10.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,-28
	ctx.r11.s64 = ctx.r11.s64 + -28;
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// rlwinm r9,r9,0,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r11,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// stw r10,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
loc_82913770:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829176C8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dd0
	ctx.lr = 0x829176D0;
	__savegprlr_18(ctx, base);
	// stfd f31,-128(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -128, ctx.f31.u64);
	// stwu r1,-256(r1)
	ea = -256 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// mr r19,r3
	ctx.r19.u64 = ctx.r3.u64;
	// mulli r18,r30,28
	ctx.r18.s64 = static_cast<i64>(ctx.r30.u64 * static_cast<u64>(28));
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// add r21,r18,r11
	ctx.r21.u64 = ctx.r18.u64 + ctx.r11.u64;
	// mr r20,r6
	ctx.r20.u64 = ctx.r6.u64;
	// lwz r11,20(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 20);
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x82917728
	if (ctx.cr0.eq) goto loc_82917728;
	// rlwinm r10,r20,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r20.u32 | (ctx.r20.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// stw r10,0(r19)
	REX_STORE_U32(ctx.r19.u32 + 0, ctx.r10.u32);
	// rotlwi r10,r10,0
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r10.u32, 0);
	// stw r11,4(r19)
	REX_STORE_U32(ctx.r19.u32 + 4, ctx.r11.u32);
	// cntlzw r11,r10
	ctx.r11.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm. r11,r11,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82917f98
	if (ctx.cr0.eq) goto loc_82917F98;
loc_82917728:
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// addi r9,r1,96
	ctx.r9.s64 = ctx.r1.s64 + 96;
	// addi r8,r1,100
	ctx.r8.s64 = ctx.r1.s64 + 100;
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// addi r6,r1,104
	ctx.r6.s64 = ctx.r1.s64 + 104;
	// mr r5,r20
	ctx.r5.u64 = ctx.r20.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82910b98
	ctx.lr = 0x8291774C;
	sub_82910B98(ctx, base);
	// lwz r11,12(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 12);
	// rlwinm r29,r20,2,0,29
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r20.u32 | (ctx.r20.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r4,16(r21)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r21.u32 + 16);
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,44(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// lwz r11,24(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 24);
	// lwzx r11,r29,r11
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r11.u32);
	// rlwinm r23,r11,13,31,31
	ctx.r23.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 13) & 0x1;
	// bl 0x828a8228
	ctx.lr = 0x82917774;
	sub_828A8228(ctx, base);
	// mr r4,r20
	ctx.r4.u64 = ctx.r20.u64;
	// mr r22,r3
	ctx.r22.u64 = ctx.r3.u64;
	// bl 0x829108c8
	ctx.lr = 0x82917780;
	sub_829108C8(ctx, base);
	// mr r3,r22
	ctx.r3.u64 = ctx.r22.u64;
	// bl 0x828e2370
	ctx.lr = 0x82917788;
	sub_828E2370(ctx, base);
	// lwz r4,8(r22)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r22.u32 + 8);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// cmplwi r4,0
	ctx.cr0.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// bne 0x829177c0
	if (!ctx.cr0.eq) goto loc_829177C0;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x8289dc90
	ctx.lr = 0x829177A0;
	sub_8289DC90(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828d97c8
	ctx.lr = 0x829177AC;
	sub_828D97C8(ctx, base);
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// li r4,3502
	ctx.r4.s64 = 3502;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82885d08
	ctx.lr = 0x829177C0;
	sub_82885D08(ctx, base);
loc_829177C0:
	// lwz r11,24(r21)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r21.u32 + 24);
	// lwzx r5,r29,r11
	ctx.r5.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r11.u32);
	// rlwinm. r11,r5,0,6,6
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 0) & 0x2000000;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x829177e8
	if (!ctx.cr0.eq) goto loc_829177E8;
	// bl 0x828d9a88
	ctx.lr = 0x829177D4;
	sub_828D9A88(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r4,4502
	ctx.r4.s64 = 4502;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,24(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// bl 0x82885d08
	ctx.lr = 0x829177E8;
	sub_82885D08(ctx, base);
loc_829177E8:
	// lwz r11,36(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// li r24,0
	ctx.r24.s64 = 0;
	// rlwinm r5,r5,6,28,31
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 6) & 0xF;
	// stw r24,112(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 112, ctx.r24.u32);
	// rlwinm. r11,r11,30,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 30) & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// addi r11,r1,116
	ctx.r11.s64 = ctx.r1.s64 + 116;
	// stw r24,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r24.u32);
	// stw r24,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r24.u32);
	// beq 0x82917b70
	if (ctx.cr0.eq) goto loc_82917B70;
	// lis r10,-32072
	ctx.r10.s64 = -2101870592;
	// addi r9,r1,88
	ctx.r9.s64 = ctx.r1.s64 + 88;
	// addi r6,r10,23688
	ctx.r6.s64 = ctx.r10.s64 + 23688;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r8,r1,112
	ctx.r8.s64 = ctx.r1.s64 + 112;
	// li r7,17
	ctx.r7.s64 = 17;
	// bl 0x82910948
	ctx.lr = 0x82917828;
	sub_82910948(ctx, base);
	// lwz r11,116(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	// lwz r10,0(r22)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r22.u32 + 0);
	// li r25,1
	ctx.r25.s64 = 1;
	// clrlwi r26,r11,27
	ctx.r26.u64 = ctx.r11.u32 & 0x1F;
	// rlwinm r27,r11,27,28,31
	ctx.r27.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 27) & 0xF;
	// mr r28,r26
	ctx.r28.u64 = ctx.r26.u64;
	// cmplwi cr6,r26,16
	ctx.cr6.Compare<u32>(ctx.r26.u32, 16, ctx.xer);
	// lwz r30,28(r10)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r10.u32 + 28);
	// beq cr6,0x82917864
	if (ctx.cr6.eq) goto loc_82917864;
	// cmplwi cr6,r26,14
	ctx.cr6.Compare<u32>(ctx.r26.u32, 14, ctx.xer);
	// beq cr6,0x82917864
	if (ctx.cr6.eq) goto loc_82917864;
	// cmplwi cr6,r26,15
	ctx.cr6.Compare<u32>(ctx.r26.u32, 15, ctx.xer);
	// beq cr6,0x82917864
	if (ctx.cr6.eq) goto loc_82917864;
	// li r28,16
	ctx.r28.s64 = 16;
	// mr r30,r25
	ctx.r30.u64 = ctx.r25.u64;
loc_82917864:
	// cmplwi cr6,r30,4
	ctx.cr6.Compare<u32>(ctx.r30.u32, 4, ctx.xer);
	// ble cr6,0x82917878
	if (!ctx.cr6.gt) goto loc_82917878;
	// li r4,4801
	ctx.r4.s64 = 4801;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82885d08
	ctx.lr = 0x82917878;
	sub_82885D08(ctx, base);
loc_82917878:
	// lwz r10,528(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 528);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// ble cr6,0x829178c8
	if (!ctx.cr6.gt) goto loc_829178C8;
	// addi r10,r31,340
	ctx.r10.s64 = ctx.r31.s64 + 340;
loc_8291788C:
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// clrlwi r9,r9,27
	ctx.r9.u64 = ctx.r9.u32 & 0x1F;
	// cmplw cr6,r28,r9
	ctx.cr6.Compare<u32>(ctx.r28.u32, ctx.r9.u32, ctx.xer);
	// beq cr6,0x829178b4
	if (ctx.cr6.eq) goto loc_829178B4;
	// lwz r9,528(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 528);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,12
	ctx.r10.s64 = ctx.r10.s64 + 12;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// blt cr6,0x8291788c
	if (ctx.cr6.lt) goto loc_8291788C;
	// b 0x829178c8
	goto loc_829178C8;
loc_829178B4:
	// mulli r11,r11,12
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(12));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lwz r29,344(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 344);
	// cmplwi r29,0
	ctx.cr0.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne 0x82917a14
	if (!ctx.cr0.eq) goto loc_82917A14;
loc_829178C8:
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,107
	ctx.r4.s64 = 107;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8289d958
	ctx.lr = 0x829178DC;
	sub_8289D958(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a1228
	ctx.lr = 0x829178E8;
	sub_828A1228(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x829178fc
	if (ctx.cr0.eq) goto loc_829178FC;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_829178FC:
	// mr r8,r30
	ctx.r8.u64 = ctx.r30.u64;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,107
	ctx.r6.s64 = 107;
	// mr r5,r11
	ctx.r5.u64 = ctx.r11.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82913370
	ctx.lr = 0x82917918;
	sub_82913370(ctx, base);
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// oris r11,r11,128
	ctx.r11.u64 = ctx.r11.u64 | 8388608;
	// stw r11,8(r29)
	REX_STORE_U32(ctx.r29.u32 + 8, ctx.r11.u32);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82917934
	if (ctx.cr0.eq) goto loc_82917934;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_82917934:
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// rlwinm r10,r29,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r7,r11,-28
	ctx.r7.s64 = ctx.r11.s64 + -28;
	// addi r10,r10,28
	ctx.r10.s64 = ctx.r10.s64 + 28;
	// ori r7,r7,1
	ctx.r7.u64 = ctx.r7.u64 | 1;
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r9,r10,4
	ctx.r9.s64 = ctx.r10.s64 + 4;
	// addi r6,r10,-28
	ctx.r6.s64 = ctx.r10.s64 + -28;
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
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// oris r11,r11,2048
	ctx.r11.u64 = ctx.r11.u64 | 134217728;
	// stw r11,8(r29)
	REX_STORE_U32(ctx.r29.u32 + 8, ctx.r11.u32);
	// lwz r11,528(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 528);
	// cmplwi cr6,r11,16
	ctx.cr6.Compare<u32>(ctx.r11.u32, 16, ctx.xer);
	// bne cr6,0x82917990
	if (!ctx.cr6.eq) goto loc_82917990;
	// li r4,4800
	ctx.r4.s64 = 4800;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82885d08
	ctx.lr = 0x82917990;
	sub_82885D08(ctx, base);
loc_82917990:
	// cmplw cr6,r28,r26
	ctx.cr6.Compare<u32>(ctx.r28.u32, ctx.r26.u32, ctx.xer);
	// bne cr6,0x829179ac
	if (!ctx.cr6.eq) goto loc_829179AC;
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// beq cr6,0x829179ac
	if (ctx.cr6.eq) goto loc_829179AC;
	// li r4,4800
	ctx.r4.s64 = 4800;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82885d08
	ctx.lr = 0x829179AC;
	sub_82885D08(ctx, base);
loc_829179AC:
	// mulli r11,r11,12
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(12));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// slw r10,r25,r30
	ctx.r10.u64 = ctx.r30.u8 & 0x20 ? 0 : (ctx.r25.u32 << (ctx.r30.u8 & 0x3F));
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stw r29,344(r11)
	REX_STORE_U32(ctx.r11.u32 + 344, ctx.r29.u32);
	// lwz r11,528(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 528);
	// mulli r11,r11,12
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(12));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lwz r9,340(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 340);
	// rlwimi r9,r28,0,27,31
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r28.u32 | (ctx.r28.u64 << 32), 0) & 0x1F) | (ctx.r9.u64 & 0xFFFFFFFFFFFFFFE0);
	// stw r9,340(r11)
	REX_STORE_U32(ctx.r11.u32 + 340, ctx.r9.u32);
	// lwz r11,528(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 528);
	// mulli r11,r11,12
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(12));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lwz r9,340(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 340);
	// rlwinm r9,r9,0,27,22
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFFFFFE1F;
	// stw r9,340(r11)
	REX_STORE_U32(ctx.r11.u32 + 340, ctx.r9.u32);
	// lwz r11,528(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 528);
	// mulli r11,r11,12
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(12));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lwz r9,340(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 340);
	// rlwimi r9,r10,9,19,22
	ctx.r9.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 9) & 0x1E00) | (ctx.r9.u64 & 0xFFFFFFFFFFFFE1FF);
	// stw r9,340(r11)
	REX_STORE_U32(ctx.r11.u32 + 340, ctx.r9.u32);
	// lwz r11,528(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 528);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,528(r31)
	REX_STORE_U32(ctx.r31.u32 + 528, ctx.r11.u32);
loc_82917A14:
	// cmplwi cr6,r26,16
	ctx.cr6.Compare<u32>(ctx.r26.u32, 16, ctx.xer);
	// beq cr6,0x82917b18
	if (ctx.cr6.eq) goto loc_82917B18;
	// cmplwi cr6,r26,14
	ctx.cr6.Compare<u32>(ctx.r26.u32, 14, ctx.xer);
	// beq cr6,0x82917b18
	if (ctx.cr6.eq) goto loc_82917B18;
	// cmplwi cr6,r26,15
	ctx.cr6.Compare<u32>(ctx.r26.u32, 15, ctx.xer);
	// beq cr6,0x82917b18
	if (ctx.cr6.eq) goto loc_82917B18;
	// lwz r28,80(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,96
	ctx.r4.s64 = 96;
	// mr r6,r28
	ctx.r6.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8289d958
	ctx.lr = 0x82917A44;
	sub_8289D958(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a1228
	ctx.lr = 0x82917A50;
	sub_828A1228(ctx, base);
	// lwz r5,4(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// clrlwi. r11,r5,31
	ctx.r11.u64 = ctx.r5.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82917a64
	if (ctx.cr0.eq) goto loc_82917A64;
	// mr r5,r24
	ctx.r5.u64 = ctx.r24.u64;
loc_82917A64:
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// li r7,1
	ctx.r7.s64 = 1;
	// li r6,96
	ctx.r6.s64 = 96;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82913370
	ctx.lr = 0x82917A7C;
	sub_82913370(ctx, base);
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// rlwinm r6,r11,18,29,31
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 18) & 0x7;
	// rlwinm r5,r11,13,29,31
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 13) & 0x7;
	// rlwinm r4,r11,25,25,31
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 25) & 0x7F;
	// bl 0x8289d958
	ctx.lr = 0x82917A94;
	sub_8289D958(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// rlwimi r27,r26,4,0,27
	ctx.r27.u64 = (__builtin_rotateleft64(ctx.r26.u32 | (ctx.r26.u64 << 32), 4) & 0xFFFFFFF0) | (ctx.r27.u64 & 0xFFFFFFFF0000000F);
	// add r11,r11,r30
	ctx.r11.u64 = ctx.r11.u64 + ctx.r30.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r9,-20(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + -20);
	// stb r27,-5(r11)
	REX_STORE_U8(ctx.r11.u32 + -5, ctx.r27.u8);
	// oris r10,r9,8
	ctx.r10.u64 = ctx.r9.u64 | 524288;
	// stw r10,-20(r11)
	REX_STORE_U32(ctx.r11.u32 + -20, ctx.r10.u32);
	// bl 0x828a12b8
	ctx.lr = 0x82917ABC;
	sub_828A12B8(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x828a9b38
	ctx.lr = 0x82917AC8;
	sub_828A9B38(ctx, base);
	// stw r3,36(r30)
	REX_STORE_U32(ctx.r30.u32 + 36, ctx.r3.u32);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82917adc
	if (ctx.cr0.eq) goto loc_82917ADC;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_82917ADC:
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// rlwinm r10,r30,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 0) & 0xFFFFFFFE;
	// addi r7,r11,-28
	ctx.r7.s64 = ctx.r11.s64 + -28;
	// addi r10,r10,28
	ctx.r10.s64 = ctx.r10.s64 + 28;
	// ori r7,r7,1
	ctx.r7.u64 = ctx.r7.u64 | 1;
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r9,r10,4
	ctx.r9.s64 = ctx.r10.s64 + 4;
	// addi r6,r10,-28
	ctx.r6.s64 = ctx.r10.s64 + -28;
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
	// b 0x82917b2c
	goto loc_82917B2C;
loc_82917B18:
	// lwz r11,44(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// mr r30,r29
	ctx.r30.u64 = ctx.r29.u64;
	// cmplwi r11,0
	ctx.cr0.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x82917b2c
	if (ctx.cr0.eq) goto loc_82917B2C;
	// stw r25,24(r11)
	REX_STORE_U32(ctx.r11.u32 + 24, ctx.r25.u32);
loc_82917B2C:
	// clrlwi. r11,r23,24
	ctx.r11.u64 = ctx.r23.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82917b4c
	if (ctx.cr0.eq) goto loc_82917B4C;
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// andi. r10,r11,2340
	ctx.r10.u64 = ctx.r11.u64 & 2340;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// cmplwi cr6,r10,2340
	ctx.cr6.Compare<u32>(ctx.r10.u32, 2340, ctx.xer);
	// beq cr6,0x82917b4c
	if (ctx.cr6.eq) goto loc_82917B4C;
	// ori r11,r11,2340
	ctx.r11.u64 = ctx.r11.u64 | 2340;
	// stw r11,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r11.u32);
loc_82917B4C:
	// cmplwi cr6,r26,15
	ctx.cr6.Compare<u32>(ctx.r26.u32, 15, ctx.xer);
	// bne cr6,0x82917f18
	if (!ctx.cr6.eq) goto loc_82917F18;
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// andi. r10,r11,3510
	ctx.r10.u64 = ctx.r11.u64 & 3510;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// cmplwi cr6,r10,3510
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3510, ctx.xer);
	// beq cr6,0x82917f18
	if (ctx.cr6.eq) goto loc_82917F18;
	// ori r11,r11,3510
	ctx.r11.u64 = ctx.r11.u64 | 3510;
	// stw r11,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r11.u32);
	// b 0x82917f18
	goto loc_82917F18;
loc_82917B70:
	// addi r7,r1,88
	ctx.r7.s64 = ctx.r1.s64 + 88;
	// addi r6,r1,112
	ctx.r6.s64 = ctx.r1.s64 + 112;
	// bl 0x82910b30
	ctx.lr = 0x82917B7C;
	sub_82910B30(ctx, base);
	// lwz r9,116(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 116);
	// mr r30,r24
	ctx.r30.u64 = ctx.r24.u64;
	// clrlwi r11,r9,27
	ctx.r11.u64 = ctx.r9.u32 & 0x1F;
	// cmplwi cr6,r11,17
	ctx.cr6.Compare<u32>(ctx.r11.u32, 17, ctx.xer);
	// bne cr6,0x82917be8
	if (!ctx.cr6.eq) goto loc_82917BE8;
	// lwz r10,528(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 528);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// ble cr6,0x82917be8
	if (!ctx.cr6.gt) goto loc_82917BE8;
	// addi r10,r31,340
	ctx.r10.s64 = ctx.r31.s64 + 340;
loc_82917BA4:
	// lwz r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// clrlwi r8,r8,27
	ctx.r8.u64 = ctx.r8.u32 & 0x1F;
	// cmplwi cr6,r8,17
	ctx.cr6.Compare<u32>(ctx.r8.u32, 17, ctx.xer);
	// beq cr6,0x82917bcc
	if (ctx.cr6.eq) goto loc_82917BCC;
	// lwz r8,528(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 528);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,12
	ctx.r10.s64 = ctx.r10.s64 + 12;
	// cmplw cr6,r11,r8
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
	// blt cr6,0x82917ba4
	if (ctx.cr6.lt) goto loc_82917BA4;
	// b 0x82917be8
	goto loc_82917BE8;
loc_82917BCC:
	// mulli r11,r11,12
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(12));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// rlwinm r10,r9,0,16,16
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x8000;
	// lwz r8,340(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 340);
	// lwz r30,344(r11)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r11.u32 + 344);
	// or r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 | ctx.r8.u64;
	// stw r10,340(r11)
	REX_STORE_U32(ctx.r11.u32 + 340, ctx.r10.u32);
loc_82917BE8:
	// lwz r27,88(r1)
	ctx.r27.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lwz r28,80(r1)
	ctx.r28.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// cmpwi cr6,r27,0
	ctx.cr6.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// beq cr6,0x82917bfc
	if (ctx.cr6.eq) goto loc_82917BFC;
	// li r28,4
	ctx.r28.s64 = 4;
loc_82917BFC:
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x82917d24
	if (!ctx.cr6.eq) goto loc_82917D24;
	// lwz r29,528(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 528);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// cmplwi cr6,r29,16
	ctx.cr6.Compare<u32>(ctx.r29.u32, 16, ctx.xer);
	// bne cr6,0x82917c1c
	if (!ctx.cr6.eq) goto loc_82917C1C;
	// li r4,3529
	ctx.r4.s64 = 3529;
	// bl 0x82885d08
	ctx.lr = 0x82917C1C;
	sub_82885D08(ctx, base);
loc_82917C1C:
	// addi r11,r29,1
	ctx.r11.s64 = ctx.r29.s64 + 1;
	// lwz r10,112(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	// lwz r8,120(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 120);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,107
	ctx.r4.s64 = 107;
	// stw r11,528(r31)
	REX_STORE_U32(ctx.r31.u32 + 528, ctx.r11.u32);
	// addi r11,r29,28
	ctx.r11.s64 = ctx.r29.s64 + 28;
	// mulli r11,r11,12
	ctx.r11.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(12));
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r9,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r9.u32);
	// stw r8,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r8.u32);
	// bl 0x8289d958
	ctx.lr = 0x82917C54;
	sub_8289D958(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a1228
	ctx.lr = 0x82917C60;
	sub_828A1228(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82917c74
	if (ctx.cr0.eq) goto loc_82917C74;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_82917C74:
	// mr r8,r28
	ctx.r8.u64 = ctx.r28.u64;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,107
	ctx.r6.s64 = 107;
	// mr r5,r11
	ctx.r5.u64 = ctx.r11.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82913370
	ctx.lr = 0x82917C90;
	sub_82913370(ctx, base);
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// oris r11,r11,128
	ctx.r11.u64 = ctx.r11.u64 | 8388608;
	// stw r11,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r11.u32);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82917cac
	if (ctx.cr0.eq) goto loc_82917CAC;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_82917CAC:
	// mulli r9,r29,12
	ctx.r9.s64 = static_cast<i64>(ctx.r29.u64 * static_cast<u64>(12));
	// addi r11,r11,16
	ctx.r11.s64 = ctx.r11.s64 + 16;
	// rlwinm r10,r30,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 0) & 0xFFFFFFFE;
	// add r8,r9,r31
	ctx.r8.u64 = ctx.r9.u64 + ctx.r31.u64;
	// addi r10,r10,28
	ctx.r10.s64 = ctx.r10.s64 + 28;
	// addi r6,r11,-28
	ctx.r6.s64 = ctx.r11.s64 + -28;
	// addi r5,r10,-28
	ctx.r5.s64 = ctx.r10.s64 + -28;
	// lwz r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// ori r6,r6,1
	ctx.r6.u64 = ctx.r6.u64 | 1;
	// clrlwi. r9,r23,24
	ctx.r9.u64 = ctx.r23.u32 & 0xFF;
	ctx.cr0.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// addi r9,r10,4
	ctx.r9.s64 = ctx.r10.s64 + 4;
	// stw r7,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r7.u32);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r10,r10,0,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 0) & 0xFFFFFFFE;
	// stw r5,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r5.u32);
	// stw r6,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r6.u32);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// stw r30,344(r8)
	REX_STORE_U32(ctx.r8.u32 + 344, ctx.r30.u32);
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// oris r11,r11,2048
	ctx.r11.u64 = ctx.r11.u64 | 134217728;
	// stw r11,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r11.u32);
	// beq 0x82917d24
	if (ctx.cr0.eq) goto loc_82917D24;
	// cmpwi cr6,r27,0
	ctx.cr6.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// bne cr6,0x82917d24
	if (!ctx.cr6.eq) goto loc_82917D24;
	// lwz r11,16(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
	// andi. r10,r11,2340
	ctx.r10.u64 = ctx.r11.u64 & 2340;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// cmplwi cr6,r10,2340
	ctx.cr6.Compare<u32>(ctx.r10.u32, 2340, ctx.xer);
	// beq cr6,0x82917d24
	if (ctx.cr6.eq) goto loc_82917D24;
	// ori r11,r11,2340
	ctx.r11.u64 = ctx.r11.u64 | 2340;
	// stw r11,16(r30)
	REX_STORE_U32(ctx.r30.u32 + 16, ctx.r11.u32);
loc_82917D24:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a12b8
	ctx.lr = 0x82917D30;
	sub_828A12B8(ctx, base);
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// cmpwi cr6,r27,1
	ctx.cr6.Compare<i32>(ctx.r27.s32, 1, ctx.xer);
	// beq cr6,0x82917ed4
	if (ctx.cr6.eq) goto loc_82917ED4;
	// cmpwi cr6,r27,2
	ctx.cr6.Compare<i32>(ctx.r27.s32, 2, ctx.xer);
	// beq cr6,0x82917e98
	if (ctx.cr6.eq) goto loc_82917E98;
	// cmpwi cr6,r27,3
	ctx.cr6.Compare<i32>(ctx.r27.s32, 3, ctx.xer);
	// beq cr6,0x82917d74
	if (ctx.cr6.eq) goto loc_82917D74;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a12b8
	ctx.lr = 0x82917D58;
	sub_828A12B8(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// mr r6,r3
	ctx.r6.u64 = ctx.r3.u64;
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82917d6c
	if (ctx.cr0.eq) goto loc_82917D6C;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_82917D6C:
	// mr r5,r6
	ctx.r5.u64 = ctx.r6.u64;
	// b 0x82917f08
	goto loc_82917F08;
loc_82917D74:
	// lwz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// clrlwi. r11,r4,31
	ctx.r11.u64 = ctx.r4.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82917d84
	if (ctx.cr0.eq) goto loc_82917D84;
	// mr r4,r24
	ctx.r4.u64 = ctx.r24.u64;
loc_82917D84:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82914c88
	ctx.lr = 0x82917D8C;
	sub_82914C88(ctx, base);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r5,1
	ctx.r5.s64 = 1;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// lfs f31,-24772(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24772);
	ctx.f31.f64 = f64(temp.f32);
	// fmr f4,f31
	ctx.f4.f64 = ctx.f31.f64;
	// fmr f3,f31
	ctx.f3.f64 = ctx.f31.f64;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x829142f8
	ctx.lr = 0x82917DB8;
	sub_829142F8(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82917dc8
	if (ctx.cr0.eq) goto loc_82917DC8;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_82917DC8:
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// ld r6,88(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// mr r4,r11
	ctx.r4.u64 = ctx.r11.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829151e0
	ctx.lr = 0x82917DDC;
	sub_829151E0(ctx, base);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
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
	// lfs f1,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x829142f8
	ctx.lr = 0x82917E04;
	sub_829142F8(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82917e14
	if (ctx.cr0.eq) goto loc_82917E14;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_82917E14:
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// ld r6,88(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// mr r4,r11
	ctx.r4.u64 = ctx.r11.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82915110
	ctx.lr = 0x82917E28;
	sub_82915110(ctx, base);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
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
	// lfs f1,8488(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8488);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x829142f8
	ctx.lr = 0x82917E50;
	sub_829142F8(ctx, base);
	// ld r11,88(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// addi r4,r1,88
	ctx.r4.s64 = ctx.r1.s64 + 88;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// bl 0x828de8c8
	ctx.lr = 0x82917E64;
	sub_828DE8C8(ctx, base);
	// li r4,4
	ctx.r4.s64 = 4;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// bl 0x828a92f8
	ctx.lr = 0x82917E70;
	sub_828A92F8(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82917e80
	if (ctx.cr0.eq) goto loc_82917E80;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_82917E80:
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r11
	ctx.r4.u64 = ctx.r11.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82915020
	ctx.lr = 0x82917E94;
	sub_82915020(ctx, base);
	// b 0x82917f14
	goto loc_82917F14;
loc_82917E98:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a12b8
	ctx.lr = 0x82917EA4;
	sub_828A12B8(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// li r11,1
	ctx.r11.s64 = 1;
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// rlwimi r10,r11,26,4,6
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 26) & 0xE000000) | (ctx.r10.u64 & 0xFFFFFFFFF1FFFFFF);
	// stw r10,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r10.u32);
	// bl 0x828a92f8
	ctx.lr = 0x82917EC0;
	sub_828A92F8(ctx, base);
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// li r10,119
	ctx.r10.s64 = 119;
	// rlwimi r11,r10,6,19,26
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 6) & 0x1FE0) | (ctx.r11.u64 & 0xFFFFFFFFFFFFE01F);
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// b 0x82917ee4
	goto loc_82917EE4;
loc_82917ED4:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x828a12b8
	ctx.lr = 0x82917EE0;
	sub_828A12B8(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
loc_82917EE4:
	// li r4,2
	ctx.r4.s64 = 2;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x828a92f8
	ctx.lr = 0x82917EF0;
	sub_828A92F8(ctx, base);
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// clrlwi. r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x82917f00
	if (ctx.cr0.eq) goto loc_82917F00;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_82917F00:
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
loc_82917F08:
	// mr r4,r11
	ctx.r4.u64 = ctx.r11.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82914b78
	ctx.lr = 0x82917F14;
	sub_82914B78(ctx, base);
loc_82917F14:
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
loc_82917F18:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// add r11,r18,r11
	ctx.r11.u64 = ctx.r18.u64 + ctx.r11.u64;
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x82917f48
	if (!ctx.cr6.eq) goto loc_82917F48;
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// rlwinm r4,r11,0,15,28
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x1FFF8;
	// bl 0x828a7870
	ctx.lr = 0x82917F3C;
	sub_828A7870(ctx, base);
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// add r11,r18,r11
	ctx.r11.u64 = ctx.r18.u64 + ctx.r11.u64;
	// stw r3,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r3.u32);
loc_82917F48:
	// mr r8,r30
	ctx.r8.u64 = ctx.r30.u64;
	// lwz r7,96(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// mr r4,r21
	ctx.r4.u64 = ctx.r21.u64;
	// lwz r6,100(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,104(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	// bl 0x82910ce0
	ctx.lr = 0x82917F64;
	sub_82910CE0(ctx, base);
	// lwz r10,12(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// rlwinm r9,r20,3,0,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r20.u32 | (ctx.r20.u64 << 32), 3) & 0xFFFFFFF8;
	// add r10,r18,r10
	ctx.r10.u64 = ctx.r18.u64 + ctx.r10.u64;
	// addi r11,r31,764
	ctx.r11.s64 = ctx.r31.s64 + 764;
	// lwz r10,20(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
	// add r10,r10,r9
	ctx.r10.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lwz r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lwz r10,4(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// stw r9,0(r19)
	REX_STORE_U32(ctx.r19.u32 + 0, ctx.r9.u32);
	// stw r10,4(r19)
	REX_STORE_U32(ctx.r19.u32 + 4, ctx.r10.u32);
	// lwz r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// stw r10,0(r22)
	REX_STORE_U32(ctx.r22.u32 + 0, ctx.r10.u32);
	// stw r22,24(r11)
	REX_STORE_U32(ctx.r11.u32 + 24, ctx.r22.u32);
loc_82917F98:
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// lfd f31,-128(r1)
	ctx.fpscr.DisableFlushMode();
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -128);
	// b 0x82a02e20
	__restgprlr_18(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82969090) {
	REX_FUNC_PROLOGUE();
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// addi r3,r3,-8
	ctx.r3.s64 = ctx.r3.s64 + -8;
	// bne cr6,0x829690a0
	if (!ctx.cr6.eq) goto loc_829690A0;
	// li r3,0
	ctx.r3.s64 = 0;
loc_829690A0:
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctr 
	REX_TAIL_INDIRECT_FUNC(ctx.ctr.u32);
}

DEFINE_REX_FUNC(sub_8296A6A8) {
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
	// clrlwi r11,r4,31
	ctx.r11.u64 = ctx.r4.u32 & 0x1;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// mr r4,r5
	ctx.r4.u64 = ctx.r5.u64;
	// beq cr6,0x8296a6e4
	if (ctx.cr6.eq) goto loc_8296A6E4;
	// bl 0x8296a2d0
	ctx.lr = 0x8296A6D0;
	sub_8296A2D0(ctx, base);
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
loc_8296A6E4:
	// bl 0x82969e70
	ctx.lr = 0x8296A6E8;
	sub_82969E70(ctx, base);
	// lis r10,-32768
	ctx.r10.s64 = -2147483648;
	// ori r9,r10,16388
	ctx.r9.u64 = ctx.r10.u64 | 16388;
	// cmpw cr6,r3,r9
	ctx.cr6.Compare<i32>(ctx.r3.s32, ctx.r9.s32, ctx.xer);
	// beq cr6,0x8296a700
	if (ctx.cr6.eq) goto loc_8296A700;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x8296a738
	if (ctx.cr6.lt) goto loc_8296A738;
loc_8296A700:
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r7,88(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 88);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x8296A714;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,76(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 76);
	// lwz r6,0(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,40(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 40);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x8296A728;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x8296a738
	if (ctx.cr6.lt) goto loc_8296A738;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829716e8
	ctx.lr = 0x8296A738;
	sub_829716E8(ctx, base);
loc_8296A738:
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

DEFINE_REX_FUNC(sub_82970F90) {
	REX_FUNC_PROLOGUE();
	// lwz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// addi r10,r3,52
	ctx.r10.s64 = ctx.r3.s64 + 52;
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r9,4(r4)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
	// stw r9,4(r10)
	REX_STORE_U32(ctx.r10.u32 + 4, ctx.r9.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82971310) {
	REX_FUNC_PROLOGUE();
	// lbz r10,60(r3)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + 60);
	// clrlwi r11,r4,24
	ctx.r11.u64 = ctx.r4.u32 & 0xFF;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// blt cr6,0x8297132c
	if (ctx.cr6.lt) goto loc_8297132C;
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,87
	ctx.r3.u64 = ctx.r3.u64 | 87;
	// blr 
	return;
loc_8297132C:
	// lwz r10,36(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 36);
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// li r3,0
	ctx.r3.s64 = 0;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stb r5,5(r11)
	REX_STORE_U8(ctx.r11.u32 + 5, ctx.r5.u8);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829745E0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x829745E8;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x82b5eb8c
	ctx.lr = 0x829745F8;
	__imp__KeRaiseIrqlToDpcLevel(ctx, base);
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// addi r29,r11,-14320
	ctx.r29.s64 = ctx.r11.s64 + -14320;
	// mr r28,r13
	ctx.r28.u64 = ctx.r13.u64;
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x82974620
	if (ctx.cr6.eq) goto loc_82974620;
	// lwz r10,8(r29)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// cmplw cr6,r28,r10
	ctx.cr6.Compare<u32>(ctx.r28.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x8297463c
	if (ctx.cr6.eq) goto loc_8297463C;
loc_82974620:
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82b5e7fc
	ctx.lr = 0x82974628;
	__imp__KeAcquireSpinLockAtRaisedIrql(ctx, base);
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
	// stw r10,8(r29)
	REX_STORE_U32(ctx.r29.u32 + 8, ctx.r10.u32);
	// stb r27,12(r29)
	REX_STORE_U8(ctx.r29.u32 + 12, ctx.r27.u8);
	// lwz r11,4(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// b 0x82974640
	goto loc_82974640;
loc_8297463C:
	// lbz r27,12(r29)
	ctx.r27.u64 = REX_LOAD_U8(ctx.r29.u32 + 12);
loc_82974640:
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// stw r9,4(r29)
	REX_STORE_U32(ctx.r29.u32 + 4, ctx.r9.u32);
	// beq cr6,0x82974788
	if (ctx.cr6.eq) goto loc_82974788;
	// lbz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// lbz r8,12(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 12);
	// mr r7,r11
	ctx.r7.u64 = ctx.r11.u64;
	// cmplw cr6,r7,r8
	ctx.cr6.Compare<u32>(ctx.r7.u32, ctx.r8.u32, ctx.xer);
	// ble cr6,0x829746b4
	if (!ctx.cr6.gt) goto loc_829746B4;
	// mr r11,r13
	ctx.r11.u64 = ctx.r13.u64;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x829746a4
	if (ctx.cr6.eq) goto loc_829746A4;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bne cr6,0x829746a4
	if (!ctx.cr6.eq) goto loc_829746A4;
	// addi r11,r9,-1
	ctx.r11.s64 = ctx.r9.s64 + -1;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// stw r11,4(r29)
	REX_STORE_U32(ctx.r29.u32 + 4, ctx.r11.u32);
	// bne cr6,0x829746a4
	if (!ctx.cr6.eq) goto loc_829746A4;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stb r11,12(r29)
	REX_STORE_U8(ctx.r29.u32 + 12, ctx.r11.u8);
	// mr r31,r27
	ctx.r31.u64 = ctx.r27.u64;
	// stw r11,8(r29)
	REX_STORE_U32(ctx.r29.u32 + 8, ctx.r11.u32);
	// bl 0x82b5e7cc
	ctx.lr = 0x8297469C;
	__imp__KeReleaseSpinLockFromRaisedIrql(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82b5eb9c
	ctx.lr = 0x829746A4;
	__imp__KfLowerIrql(ctx, base);
loc_829746A4:
	// lis r3,-32761
	ctx.r3.s64 = -2147024896;
	// ori r3,r3,87
	ctx.r3.u64 = ctx.r3.u64 | 87;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_829746B4:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// stb r11,4(r31)
	REX_STORE_U8(ctx.r31.u32 + 4, ctx.r11.u8);
	// li r9,0
	ctx.r9.s64 = 0;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82974740
	if (ctx.cr6.eq) goto loc_82974740;
	// li r10,0
	ctx.r10.s64 = 0;
	// li r11,0
	ctx.r11.s64 = 0;
loc_829746D0:
	// lwz r5,4(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// lwz r4,8(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// lbzx r3,r5,r11
	ctx.r3.u64 = REX_LOAD_U8(ctx.r5.u32 + ctx.r11.u32);
	// stbx r3,r10,r4
	REX_STORE_U8(ctx.r10.u32 + ctx.r4.u32, ctx.r3.u8);
	// lwz r7,4(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// lwz r8,8(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// add r7,r7,r11
	ctx.r7.u64 = ctx.r7.u64 + ctx.r11.u64;
	// add r6,r10,r8
	ctx.r6.u64 = ctx.r10.u64 + ctx.r8.u64;
	// lbz r5,1(r7)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r7.u32 + 1);
	// stb r5,1(r6)
	REX_STORE_U8(ctx.r6.u32 + 1, ctx.r5.u8);
	// lwz r7,4(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// lwz r8,8(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// add r4,r7,r11
	ctx.r4.u64 = ctx.r7.u64 + ctx.r11.u64;
	// add r3,r10,r8
	ctx.r3.u64 = ctx.r10.u64 + ctx.r8.u64;
	// lfs f0,4(r4)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,4(r3)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r3.u32 + 4, temp.u32);
	// lwz r7,4(r30)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// lwz r8,8(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// add r7,r7,r11
	ctx.r7.u64 = ctx.r7.u64 + ctx.r11.u64;
	// add r6,r10,r8
	ctx.r6.u64 = ctx.r10.u64 + ctx.r8.u64;
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// addi r10,r10,12
	ctx.r10.s64 = ctx.r10.s64 + 12;
	// lfs f13,4(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,8(r6)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r6.u32 + 8, temp.u32);
	// lbz r5,4(r31)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r31.u32 + 4);
	// cmplw cr6,r9,r5
	ctx.cr6.Compare<u32>(ctx.r9.u32, ctx.r5.u32, ctx.xer);
	// blt cr6,0x829746d0
	if (ctx.cr6.lt) goto loc_829746D0;
loc_82974740:
	// lbz r4,4(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 4);
	// li r9,0
	ctx.r9.s64 = 0;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x82974780
	if (ctx.cr6.eq) goto loc_82974780;
	// lwz r11,8(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
	// clrlwi r8,r4,24
	ctx.r8.u64 = ctx.r4.u32 & 0xFF;
	// addi r10,r11,1
	ctx.r10.s64 = ctx.r11.s64 + 1;
loc_8297475C:
	// lbz r11,0(r10)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r10.u32 + 0);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// ble cr6,0x82974770
	if (!ctx.cr6.gt) goto loc_82974770;
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
loc_82974770:
	// addi r8,r8,-1
	ctx.r8.s64 = ctx.r8.s64 + -1;
	// addi r10,r10,12
	ctx.r10.s64 = ctx.r10.s64 + 12;
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x8297475c
	if (!ctx.cr6.eq) goto loc_8297475C;
loc_82974780:
	// stb r9,13(r31)
	REX_STORE_U8(ctx.r31.u32 + 13, ctx.r9.u8);
	// b 0x82974798
	goto loc_82974798;
loc_82974788:
	// li r11,0
	ctx.r11.s64 = 0;
	// li r10,0
	ctx.r10.s64 = 0;
	// stb r11,4(r31)
	REX_STORE_U8(ctx.r31.u32 + 4, ctx.r11.u8);
	// stb r10,13(r31)
	REX_STORE_U8(ctx.r31.u32 + 13, ctx.r10.u8);
loc_82974798:
	// lwz r9,4(r29)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
	// mr r10,r13
	ctx.r10.u64 = ctx.r13.u64;
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x829747e0
	if (ctx.cr6.eq) goto loc_829747E0;
	// lwz r11,8(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
	// cmplw cr6,r10,r11
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
	// bne cr6,0x829747e0
	if (!ctx.cr6.eq) goto loc_829747E0;
	// addi r11,r9,-1
	ctx.r11.s64 = ctx.r9.s64 + -1;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// stw r11,4(r29)
	REX_STORE_U32(ctx.r29.u32 + 4, ctx.r11.u32);
	// bne cr6,0x829747e0
	if (!ctx.cr6.eq) goto loc_829747E0;
	// lbz r31,12(r29)
	ctx.r31.u64 = REX_LOAD_U8(ctx.r29.u32 + 12);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stb r11,12(r29)
	REX_STORE_U8(ctx.r29.u32 + 12, ctx.r11.u8);
	// stw r11,8(r29)
	REX_STORE_U32(ctx.r29.u32 + 8, ctx.r11.u32);
	// bl 0x82b5e7cc
	ctx.lr = 0x829747D8;
	__imp__KeReleaseSpinLockFromRaisedIrql(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82b5eb9c
	ctx.lr = 0x829747E0;
	__imp__KfLowerIrql(ctx, base);
loc_829747E0:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82989FB0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82989FB8;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,4(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82989ffc
	if (ctx.cr6.eq) goto loc_82989FFC;
	// addi r29,r31,8
	ctx.r29.s64 = ctx.r31.s64 + 8;
loc_82989FD0:
	// lwz r3,4(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmplw cr6,r3,r29
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r29.u32, ctx.xer);
	// lwz r30,0(r3)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// beq cr6,0x82989fec
	if (ctx.cr6.eq) goto loc_82989FEC;
	// lis r4,8324
	ctx.r4.s64 = 545521664;
	// ori r4,r4,1
	ctx.r4.u64 = ctx.r4.u64 | 1;
	// bl 0x82793178
	ctx.lr = 0x82989FEC;
	sub_82793178(ctx, base);
loc_82989FEC:
	// rotlwi r10,r30,0
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r30.u32, 0);
	// stw r30,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x82989fd0
	if (!ctx.cr6.eq) goto loc_82989FD0;
loc_82989FFC:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8298ACA8) {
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
	// clrlwi r11,r4,16
	ctx.r11.u64 = ctx.r4.u32 & 0xFFFF;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// beq cr6,0x8298acfc
	if (ctx.cr6.eq) goto loc_8298ACFC;
	// clrlwi r30,r5,16
	ctx.r30.u64 = ctx.r5.u32 & 0xFFFF;
loc_8298ACD0:
	// cmplw cr6,r11,r30
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
	// beq cr6,0x8298ad18
	if (ctx.cr6.eq) goto loc_8298AD18;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8298ACEC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// clrlwi r11,r4,16
	ctx.r11.u64 = ctx.r4.u32 & 0xFFFF;
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// bne cr6,0x8298acd0
	if (!ctx.cr6.eq) goto loc_8298ACD0;
loc_8298ACFC:
	// li r3,0
	ctx.r3.s64 = 0;
loc_8298AD00:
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
loc_8298AD18:
	// li r3,1
	ctx.r3.s64 = 1;
	// b 0x8298ad00
	goto loc_8298AD00;
}

DEFINE_REX_FUNC(sub_8298E0D8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x8298E0E0;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// addi r28,r11,140
	ctx.r28.s64 = ctx.r11.s64 + 140;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82b5e25c
	ctx.lr = 0x8298E0FC;
	__imp__RtlEnterCriticalSection(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lis r10,0
	ctx.r10.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// ori r27,r10,65535
	ctx.r27.u64 = ctx.r10.u64 | 65535;
	// lwz r9,64(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x8298E118;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lbz r8,8(r3)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r3.u32 + 8);
	// clrlwi r7,r8,31
	ctx.r7.u64 = ctx.r8.u32 & 0x1;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// bne cr6,0x8298e218
	if (!ctx.cr6.eq) goto loc_8298E218;
	// lwz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,68(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 68);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x8298E13C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r4,0(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,64(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 64);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x8298E154;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lwz r3,24(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// lhz r5,15(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 15);
	// bl 0x829873e8
	ctx.lr = 0x8298E168;
	sub_829873E8(ctx, base);
	// rlwinm r10,r3,1,15,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 1) & 0x1FFFE;
	// lhzx r4,r10,r30
	ctx.r4.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r30.u32);
	// cmplwi cr6,r4,65535
	ctx.cr6.Compare<u32>(ctx.r4.u32, 65535, ctx.xer);
	// beq cr6,0x8298e218
	if (ctx.cr6.eq) goto loc_8298E218;
loc_8298E178:
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r7,76(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 76);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x8298E18C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r6,0(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,48(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 48);
	// lwz r4,0(r30)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x8298E1A8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
loc_8298E1B0:
	// lbz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// lbz r4,0(r10)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r10.u32 + 0);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// subf r8,r4,r9
	ctx.r8.u64 = ctx.r9.u64 - ctx.r4.u64;
	// beq cr6,0x8298e1d4
	if (ctx.cr6.eq) goto loc_8298E1D4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// beq cr6,0x8298e1b0
	if (ctx.cr6.eq) goto loc_8298E1B0;
loc_8298E1D4:
	// cmpwi cr6,r8,0
	ctx.cr6.Compare<i32>(ctx.r8.s32, 0, ctx.xer);
	// beq cr6,0x8298e1fc
	if (ctx.cr6.eq) goto loc_8298E1FC;
	// lhz r4,4(r30)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r30.u32 + 4);
	// cmplwi cr6,r4,65535
	ctx.cr6.Compare<u32>(ctx.r4.u32, 65535, ctx.xer);
	// bne cr6,0x8298e178
	if (!ctx.cr6.eq) goto loc_8298E178;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82b5e26c
	ctx.lr = 0x8298E1F0;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
loc_8298E1FC:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,56(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8298E214;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
loc_8298E218:
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x82b5e26c
	ctx.lr = 0x8298E220;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82995C68) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82995C70;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r29,0
	ctx.r29.s64 = 0;
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// addi r3,r11,140
	ctx.r3.s64 = ctx.r11.s64 + 140;
	// bl 0x82b5e25c
	ctx.lr = 0x82995C88;
	__imp__RtlEnterCriticalSection(ctx, base);
	// lbz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 24);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82995cdc
	if (ctx.cr6.eq) goto loc_82995CDC;
	// li r30,0
	ctx.r30.s64 = 0;
loc_82995C98:
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// rlwinm r10,r30,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r30.u32 | (ctx.r30.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r9,r10,r11
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
	// lbz r8,40(r9)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r9.u32 + 40);
	// rlwinm r7,r8,0,26,26
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0x20;
	// cmplwi cr6,r7,32
	ctx.cr6.Compare<u32>(ctx.r7.u32, 32, ctx.xer);
	// bne cr6,0x82995cc8
	if (!ctx.cr6.eq) goto loc_82995CC8;
	// lwz r6,16(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// rotlwi r4,r9,0
	ctx.r4.u64 = __builtin_rotateleft32(ctx.r9.u32, 0);
	// lwz r3,20(r6)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r6.u32 + 20);
	// bl 0x82990ef0
	ctx.lr = 0x82995CC4;
	sub_82990EF0(ctx, base);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
loc_82995CC8:
	// addi r5,r30,1
	ctx.r5.s64 = ctx.r30.s64 + 1;
	// lbz r4,24(r31)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r31.u32 + 24);
	// clrlwi r30,r5,24
	ctx.r30.u64 = ctx.r5.u32 & 0xFF;
	// cmplw cr6,r30,r4
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r4.u32, ctx.xer);
	// blt cr6,0x82995c98
	if (ctx.cr6.lt) goto loc_82995C98;
loc_82995CDC:
	// addi r30,r31,48
	ctx.r30.s64 = ctx.r31.s64 + 48;
loc_82995CE0:
	// lwz r3,4(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// cmplw cr6,r3,r30
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r30.u32, ctx.xer);
	// beq cr6,0x82995d10
	if (ctx.cr6.eq) goto loc_82995D10;
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// cmplw cr6,r11,r30
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
	// beq cr6,0x82995d10
	if (ctx.cr6.eq) goto loc_82995D10;
	// lwz r10,52(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
	// lwz r9,16(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lwz r4,12(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// lwz r3,20(r9)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r9.u32 + 20);
	// bl 0x82990ef0
	ctx.lr = 0x82995D0C;
	sub_82990EF0(ctx, base);
	// b 0x82995ce0
	goto loc_82995CE0;
loc_82995D10:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// addi r3,r11,140
	ctx.r3.s64 = ctx.r11.s64 + 140;
	// bl 0x82b5e26c
	ctx.lr = 0x82995D1C;
	__imp__RtlLeaveCriticalSection(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_8299AD50) {
	REX_FUNC_PROLOGUE();
	// lwz r11,16(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// clrlwi r10,r10,27
	ctx.r10.u64 = ctx.r10.u32 & 0x1F;
	// cmpwi cr6,r10,4
	ctx.cr6.Compare<i32>(ctx.r10.s32, 4, ctx.xer);
	// bne cr6,0x8299ad6c
	if (!ctx.cr6.eq) goto loc_8299AD6C;
	// addi r3,r11,11
	ctx.r3.s64 = ctx.r11.s64 + 11;
	// blr 
	return;
loc_8299AD6C:
	// cmpwi cr6,r10,5
	ctx.cr6.Compare<i32>(ctx.r10.s32, 5, ctx.xer);
	// addi r3,r11,15
	ctx.r3.s64 = ctx.r11.s64 + 15;
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_8299C1C0) {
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
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,56(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8299C1EC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x8299c210
	if (ctx.cr6.eq) goto loc_8299C210;
	// lwz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r8,56(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 56);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x8299C208;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x82989300
	ctx.lr = 0x8299C210;
	sub_82989300(ctx, base);
loc_8299C210:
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

DEFINE_REX_FUNC(sub_8299E548) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x8299E550;
	__savegprlr_29(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r29,0
	ctx.r29.s64 = 0;
	// lwz r11,16(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// lwz r9,36(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// lwz r8,8(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mullw r11,r8,r9
	ctx.r11.s64 = static_cast<i64>(ctx.r8.s32) * static_cast<i64>(ctx.r9.s32);
	// add r30,r11,r10
	ctx.r30.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmpwi cr6,r11,259
	ctx.cr6.Compare<i32>(ctx.r11.s32, 259, ctx.xer);
	// beq cr6,0x8299e65c
	if (ctx.cr6.eq) goto loc_8299E65C;
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
loc_8299E584:
	// cmplw cr6,r29,r11
	ctx.cr6.Compare<u32>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
	// bge cr6,0x8299e65c
	if (!ctx.cr6.lt) goto loc_8299E65C;
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// addi r4,r11,-2
	ctx.r4.s64 = ctx.r11.s64 + -2;
	// lwz r11,4(r10)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// lbz r10,40(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 40);
	// lbz r11,140(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 140);
	// mr r9,r11
	ctx.r9.u64 = ctx.r11.u64;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// beq cr6,0x8299e5b4
	if (ctx.cr6.eq) goto loc_8299E5B4;
	// stb r11,40(r31)
	REX_STORE_U8(ctx.r31.u32 + 40, ctx.r11.u8);
loc_8299E5B4:
	// lhz r11,42(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 42);
	// cmplwi cr6,r11,4096
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4096, ctx.xer);
	// ble cr6,0x8299e5c8
	if (!ctx.cr6.gt) goto loc_8299E5C8;
	// li r11,0
	ctx.r11.s64 = 0;
	// sth r11,42(r31)
	REX_STORE_U16(ctx.r31.u32 + 42, ctx.r11.u16);
loc_8299E5C8:
	// lhz r11,0(r4)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r4.u32 + 0);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// lbz r10,40(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 40);
	// rlwimi r11,r10,12,0,19
	ctx.r11.u64 = (__builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 12) & 0xFFFFF000) | (ctx.r11.u64 & 0xFFFFFFFF00000FFF);
	// clrlwi r11,r11,16
	ctx.r11.u64 = ctx.r11.u32 & 0xFFFF;
	// sth r11,0(r4)
	REX_STORE_U16(ctx.r4.u32 + 0, ctx.r11.u16);
	// lhz r10,42(r31)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r31.u32 + 42);
	// rlwimi r10,r11,0,16,19
	ctx.r10.u64 = (__builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xF000) | (ctx.r10.u64 & 0xFFFFFFFFFFFF0FFF);
	// sth r10,0(r4)
	REX_STORE_U16(ctx.r4.u32 + 0, ctx.r10.u16);
	// lhz r11,42(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 42);
	// lwz r3,44(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// sth r11,42(r31)
	REX_STORE_U16(ctx.r31.u32 + 42, ctx.r11.u16);
	// lwz r11,12(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// bl 0x829a2bb0
	ctx.lr = 0x8299E60C;
	sub_829A2BB0(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8299e3a0
	ctx.lr = 0x8299E618;
	sub_8299E3A0(ctx, base);
	// lwz r9,36(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
	// lwz r11,20(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// lwz r10,16(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// twllei r11,0
	if (ctx.r11.s32 == 0 || ctx.r11.u32 < 0u) ppc_trap(ctx, base, 0);
	// divwu r8,r9,r11
	ctx.r8.u64 = static_cast<u32>(ctx.r11.u32 ? ctx.r9.u32 / ctx.r11.u32 : 0);
	// mullw r8,r8,r11
	ctx.r8.s64 = static_cast<i64>(ctx.r8.s32) * static_cast<i64>(ctx.r11.s32);
	// subf r9,r8,r9
	ctx.r9.u64 = ctx.r9.u64 - ctx.r8.u64;
	// stw r9,36(r31)
	REX_STORE_U32(ctx.r31.u32 + 36, ctx.r9.u32);
	// lwz r7,8(r10)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// lwz r8,4(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// mullw r10,r7,r9
	ctx.r10.s64 = static_cast<i64>(ctx.r7.s32) * static_cast<i64>(ctx.r9.s32);
	// add r30,r10,r8
	ctx.r30.u64 = ctx.r10.u64 + ctx.r8.u64;
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// cmpwi cr6,r10,259
	ctx.cr6.Compare<i32>(ctx.r10.s32, 259, ctx.xer);
	// bne cr6,0x8299e584
	if (!ctx.cr6.eq) goto loc_8299E584;
loc_8299E65C:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829A9F48) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// fmr f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = ctx.f1.f64;
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// lfs f13,32496(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 32496);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bgt cr6,0x829a9f68
	if (ctx.cr6.gt) goto loc_829A9F68;
	// bso cr6,0x829a9f68
	if (ctx.cr6.so) goto loc_829A9F68;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lfs f2,-24772(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24772);
	ctx.f2.f64 = f64(temp.f32);
loc_829A9F68:
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lfs f13,-6132(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6132);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// lfs f12,-9204(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9204);
	ctx.f12.f64 = f64(temp.f32);
	// blt cr6,0x829a9fb8
	if (ctx.cr6.lt) goto loc_829A9FB8;
	// bso cr6,0x829a9fb8
	if (ctx.cr6.so) goto loc_829A9FB8;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// fsubs f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// lfs f13,8484(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8484);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// fmuls f13,f4,f13
	ctx.f13.f64 = f64(f32(ctx.f4.f64 * ctx.f13.f64));
	// fmuls f11,f13,f0
	ctx.f11.f64 = f64(f32(ctx.f13.f64 * ctx.f0.f64));
	// lfs f13,8488(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 8488);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f11,f13
	ctx.cr6.Compare(ctx.f11.f64, ctx.f13.f64);
	// bge cr6,0x829a9fac
	if (!ctx.cr6.lt) goto loc_829A9FAC;
	// fadds f0,f0,f12
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f12.f64));
loc_829A9FAC:
	// fcmpu cr6,f0,f2
	ctx.cr6.Compare(ctx.f0.f64, ctx.f2.f64);
	// ble cr6,0x829a9fb8
	if (!ctx.cr6.gt) goto loc_829A9FB8;
	// fmr f2,f0
	ctx.f2.f64 = ctx.f0.f64;
loc_829A9FB8:
	// fcmpu cr6,f3,f2
	ctx.cr6.Compare(ctx.f3.f64, ctx.f2.f64);
	// ble cr6,0x829aa018
	if (!ctx.cr6.gt) goto loc_829AA018;
	// fcmpu cr6,f3,f12
	ctx.cr6.Compare(ctx.f3.f64, ctx.f12.f64);
	// blt cr6,0x829aa018
	if (ctx.cr6.lt) goto loc_829AA018;
	// bso cr6,0x829aa018
	if (ctx.cr6.so) goto loc_829AA018;
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lfs f0,-12696(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12696);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f0,f5,f0
	ctx.f0.f64 = f64(f32(ctx.f5.f64 * ctx.f0.f64));
	// fcmpu cr6,f4,f0
	ctx.cr6.Compare(ctx.f4.f64, ctx.f0.f64);
	// bge cr6,0x829aa00c
	if (!ctx.cr6.lt) goto loc_829AA00C;
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lfs f0,-12700(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12700);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f0,f5,f0
	ctx.f0.f64 = f64(f32(ctx.f5.f64 * ctx.f0.f64));
	// fcmpu cr6,f4,f0
	ctx.cr6.Compare(ctx.f4.f64, ctx.f0.f64);
	// ble cr6,0x829aa00c
	if (!ctx.cr6.gt) goto loc_829AA00C;
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lfs f0,-6704(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6704);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lfs f13,-28924(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -28924);
	ctx.f13.f64 = f64(temp.f32);
	// fmuls f13,f3,f13
	ctx.f13.f64 = f64(f32(ctx.f3.f64 * ctx.f13.f64));
	// fmadds f2,f2,f0,f13
	ctx.f2.f64 = f64(f32(std::fma(ctx.f2.f64, ctx.f0.f64, ctx.f13.f64)));
loc_829AA00C:
	// fcmpu cr6,f2,f12
	ctx.cr6.Compare(ctx.f2.f64, ctx.f12.f64);
	// bge cr6,0x829aa018
	if (!ctx.cr6.lt) goto loc_829AA018;
	// fadds f2,f2,f12
	ctx.f2.f64 = f64(f32(ctx.f2.f64 + ctx.f12.f64));
loc_829AA018:
	// fmr f1,f2
	ctx.f1.f64 = ctx.f2.f64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829B1160) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x829B1168;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r30,-32009
	ctx.r30.s64 = -2097741824;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r4,40(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B1184;
	sub_829B8A98(ctx, base);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r4,52(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 52);
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B1194;
	sub_829B8A98(ctx, base);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r4,64(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 64);
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B11A4;
	sub_829B8A98(ctx, base);
	// lwz r11,84(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
	// li r29,0
	ctx.r29.s64 = 0;
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble 0x829b1238
	if (!ctx.cr0.gt) goto loc_829B1238;
	// mr r28,r29
	ctx.r28.u64 = ctx.r29.u64;
	// mr r27,r11
	ctx.r27.u64 = ctx.r11.u64;
loc_829B11BC:
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// lwz r4,16(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// cmplwi r4,0
	ctx.cr0.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq 0x829b11f4
	if (ctx.cr0.eq) goto loc_829B11F4;
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B11DC;
	sub_829B8A98(ctx, base);
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// stw r29,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r29.u32);
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// stw r29,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r29.u32);
loc_829B11F4:
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// lwz r4,36(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// cmplwi r4,0
	ctx.cr0.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq 0x829b122c
	if (ctx.cr0.eq) goto loc_829B122C;
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B1214;
	sub_829B8A98(ctx, base);
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// stw r29,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r29.u32);
	// lwz r11,80(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// stw r29,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r29.u32);
loc_829B122C:
	// addic. r27,r27,-1
	ctx.xer.ca = ctx.r27.u32 > 0;
	ctx.r27.s64 = ctx.r27.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// addi r28,r28,72
	ctx.r28.s64 = ctx.r28.s64 + 72;
	// bne 0x829b11bc
	if (!ctx.cr0.eq) goto loc_829B11BC;
loc_829B1238:
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r4,76(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 76);
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B1248;
	sub_829B8A98(ctx, base);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r4,80(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 80);
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B1258;
	sub_829B8A98(ctx, base);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r4,28(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B1268;
	sub_829B8A98(ctx, base);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r3,68(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
	// bl 0x829b67b8
	ctx.lr = 0x829B1274;
	sub_829B67B8(ctx, base);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r10,60(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// lwz r4,0(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// cmplwi r4,0
	ctx.cr0.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq 0x829b12ac
	if (ctx.cr0.eq) goto loc_829B12AC;
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B1290;
	sub_829B8A98(ctx, base);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r11,60(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// stw r29,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r29.u32);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r11,60(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// stw r29,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r29.u32);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
loc_829B12AC:
	// lwz r10,60(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// lwz r4,16(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// cmplwi r4,0
	ctx.cr0.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq 0x829b12e0
	if (ctx.cr0.eq) goto loc_829B12E0;
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B12C4;
	sub_829B8A98(ctx, base);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r11,60(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// stw r29,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r29.u32);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r11,60(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// stw r29,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r29.u32);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
loc_829B12E0:
	// lwz r10,60(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// lwz r4,8(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// cmplwi r4,0
	ctx.cr0.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq 0x829b1314
	if (ctx.cr0.eq) goto loc_829B1314;
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B12F8;
	sub_829B8A98(ctx, base);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r11,60(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// stw r29,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r29.u32);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
	// lwz r11,60(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
	// stw r29,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r29.u32);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
loc_829B1314:
	// lwz r10,672(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 672);
	// cmpwi r10,0
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq 0x829b1404
	if (ctx.cr0.eq) goto loc_829B1404;
	// lwz r9,696(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x829b1400
	if (ctx.cr6.eq) goto loc_829B1400;
	// cmpwi r10,0
	ctx.cr0.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// ble 0x829b13f0
	if (!ctx.cr0.gt) goto loc_829B13F0;
	// mr r28,r29
	ctx.r28.u64 = ctx.r29.u64;
	// mr r27,r10
	ctx.r27.u64 = ctx.r10.u64;
loc_829B133C:
	// lwz r10,696(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// add r10,r28,r10
	ctx.r10.u64 = ctx.r28.u64 + ctx.r10.u64;
	// lwz r4,16(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// cmplwi r4,0
	ctx.cr0.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq 0x829b1374
	if (ctx.cr0.eq) goto loc_829B1374;
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B1358;
	sub_829B8A98(ctx, base);
	// lwz r11,696(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// stw r29,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r29.u32);
	// lwz r11,696(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// stw r29,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r29.u32);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
loc_829B1374:
	// lwz r10,696(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// add r10,r28,r10
	ctx.r10.u64 = ctx.r28.u64 + ctx.r10.u64;
	// lwz r4,36(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 36);
	// cmplwi r4,0
	ctx.cr0.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq 0x829b13ac
	if (ctx.cr0.eq) goto loc_829B13AC;
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B1390;
	sub_829B8A98(ctx, base);
	// lwz r11,696(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// stw r29,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r29.u32);
	// lwz r11,696(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// stw r29,36(r11)
	REX_STORE_U32(ctx.r11.u32 + 36, ctx.r29.u32);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
loc_829B13AC:
	// lwz r10,696(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// add r10,r28,r10
	ctx.r10.u64 = ctx.r28.u64 + ctx.r10.u64;
	// lwz r4,56(r10)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32 + 56);
	// cmplwi r4,0
	ctx.cr0.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq 0x829b13e4
	if (ctx.cr0.eq) goto loc_829B13E4;
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B13C8;
	sub_829B8A98(ctx, base);
	// lwz r11,696(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// stw r29,52(r11)
	REX_STORE_U32(ctx.r11.u32 + 52, ctx.r29.u32);
	// lwz r11,696(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// add r11,r28,r11
	ctx.r11.u64 = ctx.r28.u64 + ctx.r11.u64;
	// stw r29,56(r11)
	REX_STORE_U32(ctx.r11.u32 + 56, ctx.r29.u32);
	// lwz r11,-14068(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + -14068);
loc_829B13E4:
	// addic. r27,r27,-1
	ctx.xer.ca = ctx.r27.u32 > 0;
	ctx.r27.s64 = ctx.r27.s64 + -1;
	ctx.cr0.Compare<i32>(ctx.r27.s32, 0, ctx.xer);
	// addi r28,r28,72
	ctx.r28.s64 = ctx.r28.s64 + 72;
	// bne 0x829b133c
	if (!ctx.cr0.eq) goto loc_829B133C;
loc_829B13F0:
	// lwz r4,696(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 696);
	// lwz r3,76(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// bl 0x829b8a98
	ctx.lr = 0x829B13FC;
	sub_829B8A98(ctx, base);
	// stw r29,696(r31)
	REX_STORE_U32(ctx.r31.u32 + 696, ctx.r29.u32);
loc_829B1400:
	// stw r29,672(r31)
	REX_STORE_U32(ctx.r31.u32 + 672, ctx.r29.u32);
loc_829B1404:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829C63F8) {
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
	// bl 0x829bef38
	ctx.lr = 0x829C6410;
	sub_829BEF38(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c5780
	ctx.lr = 0x829C6418;
	sub_829C5780(ctx, base);
	// bl 0x829bef48
	ctx.lr = 0x829C641C;
	sub_829BEF48(ctx, base);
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

DEFINE_REX_FUNC(sub_829C7A10) {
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
	// lwz r11,160(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 160);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x829c7a40
	if (!ctx.cr6.gt) goto loc_829C7A40;
	// bl 0x829e2058
	ctx.lr = 0x829C7A34;
	sub_829E2058(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c6f48
	ctx.lr = 0x829C7A3C;
	sub_829C6F48(ctx, base);
	// bl 0x829e2058
	ctx.lr = 0x829C7A40;
	sub_829E2058(ctx, base);
loc_829C7A40:
	// lbz r11,1(r31)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 1);
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// cmpwi cr6,r11,2
	ctx.cr6.Compare<i32>(ctx.r11.s32, 2, ctx.xer);
	// bne cr6,0x829c7a5c
	if (!ctx.cr6.eq) goto loc_829C7A5C;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c7938
	ctx.lr = 0x829C7A58;
	sub_829C7938(ctx, base);
	// b 0x829c7a6c
	goto loc_829C7A6C;
loc_829C7A5C:
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// bne cr6,0x829c7a6c
	if (!ctx.cr6.eq) goto loc_829C7A6C;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c6be8
	ctx.lr = 0x829C7A6C;
	sub_829C6BE8(ctx, base);
loc_829C7A6C:
	// lwz r11,164(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 164);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x829c7a88
	if (!ctx.cr6.gt) goto loc_829C7A88;
	// bl 0x829e2058
	ctx.lr = 0x829C7A7C;
	sub_829E2058(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829c7078
	ctx.lr = 0x829C7A84;
	sub_829C7078(ctx, base);
	// bl 0x829e2058
	ctx.lr = 0x829C7A88;
	sub_829E2058(ctx, base);
loc_829C7A88:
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

DEFINE_REX_FUNC(sub_829CC598) {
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
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// li r7,0
	ctx.r7.s64 = 0;
	// lwz r9,104(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
	// lwz r31,8(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// lwz r10,92(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 92);
	// lwz r4,72(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 72);
	// rlwinm r11,r9,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// bl 0x829cd438
	ctx.lr = 0x829CC5D4;
	sub_829CD438(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829cd4a8
	ctx.lr = 0x829CC5DC;
	sub_829CD4A8(ctx, base);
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

DEFINE_REX_FUNC(sub_829D06E0) {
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
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// bl 0x829d06c8
	ctx.lr = 0x829D06F4;
	sub_829D06C8(ctx, base);
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// beq cr6,0x829d0724
	if (ctx.cr6.eq) goto loc_829D0724;
	// li r3,-12
	ctx.r3.s64 = -12;
	// bl 0x829d3f18
	ctx.lr = 0x829D0704;
	sub_829D3F18(ctx, base);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-18340
	ctx.r3.s64 = ctx.r11.s64 + -18340;
	// bl 0x829d46e0
	ctx.lr = 0x829D0710;
	sub_829D46E0(ctx, base);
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
loc_829D0724:
	// lwz r3,4(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// cmpwi cr6,r3,2
	ctx.cr6.Compare<i32>(ctx.r3.s32, 2, ctx.xer);
	// bne cr6,0x829d077c
	if (!ctx.cr6.eq) goto loc_829D077C;
	// lwz r3,60(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 60);
	// bl 0x829de860
	ctx.lr = 0x829D0738;
	sub_829DE860(ctx, base);
	// cmpwi cr6,r3,4
	ctx.cr6.Compare<i32>(ctx.r3.s32, 4, ctx.xer);
	// beq cr6,0x829d0778
	if (ctx.cr6.eq) goto loc_829D0778;
	// cmpwi cr6,r3,6
	ctx.cr6.Compare<i32>(ctx.r3.s32, 6, ctx.xer);
	// beq cr6,0x829d0778
	if (ctx.cr6.eq) goto loc_829D0778;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bge cr6,0x829d0764
	if (!ctx.cr6.lt) goto loc_829D0764;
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
loc_829D0764:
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
loc_829D0778:
	// li r3,2
	ctx.r3.s64 = 2;
loc_829D077C:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829D4898) {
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
	// addi r3,r31,8
	ctx.r3.s64 = ctx.r31.s64 + 8;
	// bl 0x829d4878
	ctx.lr = 0x829D48B4;
	sub_829D4878(ctx, base);
	// cmpwi cr6,r3,1
	ctx.cr6.Compare<i32>(ctx.r3.s32, 1, ctx.xer);
	// bne cr6,0x829d48e8
	if (!ctx.cr6.eq) goto loc_829D48E8;
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r4,904(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 904);
	// lwz r3,900(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 900);
	// bl 0x829baa30
	ctx.lr = 0x829D48CC;
	sub_829BAA30(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x829d48ec
	if (!ctx.cr6.eq) goto loc_829D48EC;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r3,r11,-15024
	ctx.r3.s64 = ctx.r11.s64 + -15024;
	// bl 0x829d46e0
	ctx.lr = 0x829D48E0;
	sub_829D46E0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x829d39a0
	ctx.lr = 0x829D48E8;
	sub_829D39A0(ctx, base);
loc_829D48E8:
	// li r3,0
	ctx.r3.s64 = 0;
loc_829D48EC:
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

DEFINE_REX_FUNC(sub_829D8110) {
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
	// li r11,-1
	ctx.r11.s64 = -1;
	// clrlwi r4,r4,24
	ctx.r4.u64 = ctx.r4.u32 & 0xFF;
	// stw r11,0(r5)
	REX_STORE_U32(ctx.r5.u32 + 0, ctx.r11.u32);
	// bl 0x829d7ee8
	ctx.lr = 0x829D812C;
	sub_829D7EE8(ctx, base);
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x829d814c
	if (!ctx.cr6.eq) goto loc_829D814C;
loc_829D8138:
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
loc_829D814C:
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// bl 0x829d76c8
	ctx.lr = 0x829D8154;
	sub_829D76C8(ctx, base);
	// cmplwi cr6,r3,224
	ctx.cr6.Compare<u32>(ctx.r3.u32, 224, ctx.xer);
	// bne cr6,0x829d8138
	if (!ctx.cr6.eq) goto loc_829D8138;
	// lbz r10,25(r9)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r9.u32 + 25);
	// li r3,1
	ctx.r3.s64 = 1;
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

DEFINE_REX_FUNC(sub_829DAAD8) {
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
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r1,84
	ctx.r4.s64 = ctx.r1.s64 + 84;
	// addi r3,r31,16
	ctx.r3.s64 = ctx.r31.s64 + 16;
	// addi r30,r11,3464
	ctx.r30.s64 = ctx.r11.s64 + 3464;
	// bl 0x829d8eb0
	ctx.lr = 0x829DAB08;
	sub_829D8EB0(ctx, base);
	// lwz r10,96(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 96);
	// lwz r8,84(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// addi r11,r31,12
	ctx.r11.s64 = ctx.r31.s64 + 12;
	// lwz r9,80(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// li r6,1
	ctx.r6.s64 = 1;
	// subf r7,r10,r8
	ctx.r7.u64 = ctx.r8.u64 - ctx.r10.u64;
	// rotlwi r4,r7,0
	ctx.r4.u64 = __builtin_rotateleft32(ctx.r7.u32, 0);
	// stw r9,52(r31)
	REX_STORE_U32(ctx.r31.u32 + 52, ctx.r9.u32);
	// stw r7,48(r31)
	REX_STORE_U32(ctx.r31.u32 + 48, ctx.r7.u32);
	// stw r6,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r6.u32);
	// lwz r5,140(r30)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 140);
	// cmpw cr6,r5,r4
	ctx.cr6.Compare<i32>(ctx.r5.s32, ctx.r4.s32, ctx.xer);
	// bgt cr6,0x829dab5c
	if (ctx.cr6.gt) goto loc_829DAB5C;
	// addi r10,r30,104
	ctx.r10.s64 = ctx.r30.s64 + 104;
	// li r9,11
	ctx.r9.s64 = 11;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_829DAB48:
	// lwz r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r3,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r3.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x829dab48
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_829DAB48;
loc_829DAB5C:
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

DEFINE_REX_FUNC(sub_829E16E0) {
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
	// bl 0x829d3d58
	ctx.lr = 0x829E16F0;
	sub_829D3D58(ctx, base);
	// lwz r3,16(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_829E2078) {
	REX_FUNC_PROLOGUE();
	// lis r4,-256
	ctx.r4.s64 = -16777216;
	// ori r4,r4,1537
	ctx.r4.u64 = ctx.r4.u64 | 1537;
	// b 0x829e4230
	REX_MUSTTAIL return sub_829E4230(ctx, base);
}

DEFINE_REX_FUNC(sub_829E2788) {
	REX_FUNC_PROLOGUE();
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// lwz r4,8496(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 8496);
	// mr r6,r5
	ctx.r6.u64 = ctx.r5.u64;
	// mr r5,r11
	ctx.r5.u64 = ctx.r11.u64;
	// b 0x829e5cb0
	REX_MUSTTAIL return sub_829E5CB0(ctx, base);
}

DEFINE_REX_FUNC(sub_829E3248) {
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
	// mr r31,r5
	ctx.r31.u64 = ctx.r5.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x829c5fe0
	ctx.lr = 0x829E326C;
	sub_829C5FE0(ctx, base);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829e4820
	ctx.lr = 0x829E3278;
	sub_829E4820(ctx, base);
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

DEFINE_REX_FUNC(sub_829E5560) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x829E5568;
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
	// bl 0x829e4098
	ctx.lr = 0x829E557C;
	sub_829E4098(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x829e559c
	if (ctx.cr6.eq) goto loc_829E559C;
	// lis r4,-256
	ctx.r4.s64 = -16777216;
	// li r3,0
	ctx.r3.s64 = 0;
	// ori r4,r4,346
	ctx.r4.u64 = ctx.r4.u64 | 346;
	// bl 0x829e4230
	ctx.lr = 0x829E5594;
	sub_829E4230(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
loc_829E559C:
	// lwz r11,13736(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 13736);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x829e55b8
	if (ctx.cr6.eq) goto loc_829E55B8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r30,3528(r11)
	REX_STORE_U32(ctx.r11.u32 + 3528, ctx.r30.u32);
	// stw r29,3532(r11)
	REX_STORE_U32(ctx.r11.u32 + 3532, ctx.r29.u32);
	// bl 0x829e5308
	ctx.lr = 0x829E55B8;
	sub_829E5308(ctx, base);
loc_829E55B8:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_829EA6D0) {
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
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// addi r31,r11,3464
	ctx.r31.s64 = ctx.r11.s64 + 3464;
	// bl 0x829e4188
	ctx.lr = 0x829EA6F8;
	sub_829E4188(ctx, base);
	// lwz r11,360(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 360);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lwz r10,356(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 356);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// add r10,r10,r30
	ctx.r10.u64 = ctx.r10.u64 + ctx.r30.u64;
	// srawi r9,r11,5
	ctx.xer.ca = (ctx.r11.s32 < 0) & ((ctx.r11.u32 & 0x1F) != 0);
	ctx.r9.s64 = ctx.r11.s32 >> 5;
	// addze r8,r9
	temp.s64 = ctx.r9.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r9.u32;
	ctx.r8.s64 = temp.s64;
	// rlwinm r7,r8,5,0,26
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 5) & 0xFFFFFFE0;
	// stw r10,356(r31)
	REX_STORE_U32(ctx.r31.u32 + 356, ctx.r10.u32);
	// subf r9,r7,r11
	ctx.r9.u64 = ctx.r11.u64 - ctx.r7.u64;
	// addi r6,r9,91
	ctx.r6.s64 = ctx.r9.s64 + 91;
	// rlwinm r5,r6,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// stwx r10,r5,r31
	REX_STORE_U32(ctx.r5.u32 + ctx.r31.u32, ctx.r10.u32);
	// stw r11,360(r31)
	REX_STORE_U32(ctx.r31.u32 + 360, ctx.r11.u32);
	// bl 0x829e4198
	ctx.lr = 0x829EA734;
	sub_829E4198(ctx, base);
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

DEFINE_REX_FUNC(sub_829FF478) {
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
	// clrlwi r11,r4,30
	ctx.r11.u64 = ctx.r4.u32 & 0x3;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r10,r10,-16368
	ctx.r10.s64 = ctx.r10.s64 + -16368;
	// mulli r9,r11,28
	ctx.r9.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(28));
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// add r3,r9,r10
	ctx.r3.u64 = ctx.r9.u64 + ctx.r10.u64;
	// bl 0x829ff4e0
	ctx.lr = 0x829FF4A8;
	sub_829FF4E0(ctx, base);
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

DEFINE_REX_FUNC(sub_82A028A8) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x82A028B0;
	__savegprlr_24(ctx, base);
	// stwu r1,-416(r1)
	ea = -416 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r25,r4
	ctx.r25.u64 = ctx.r4.u64;
	// mr r24,r5
	ctx.r24.u64 = ctx.r5.u64;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// mr r31,r6
	ctx.r31.u64 = ctx.r6.u64;
	// mullw. r26,r25,r24
	ctx.r26.s64 = static_cast<i64>(ctx.r25.s32) * static_cast<i64>(ctx.r24.s32);
	ctx.cr0.Compare<i32>(ctx.r26.s32, 0, ctx.xer);
	// mr r30,r26
	ctx.r30.u64 = ctx.r26.u64;
	// bne 0x82a028d8
	if (!ctx.cr0.eq) goto loc_82A028D8;
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x82a02aa4
	goto loc_82A02AA4;
loc_82A028D8:
	// bl 0x82a06448
	ctx.lr = 0x82A028DC;
	sub_82A06448(ctx, base);
	// addi r11,r3,32
	ctx.r11.s64 = ctx.r3.s64 + 32;
	// cmplw cr6,r31,r11
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x82a02a64
	if (ctx.cr6.eq) goto loc_82A02A64;
	// bl 0x82a06448
	ctx.lr = 0x82A028EC;
	sub_82A06448(ctx, base);
	// addi r11,r3,64
	ctx.r11.s64 = ctx.r3.s64 + 64;
	// cmplw cr6,r31,r11
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
	// beq cr6,0x82a02a64
	if (ctx.cr6.eq) goto loc_82A02A64;
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// andi. r11,r11,268
	ctx.r11.u64 = ctx.r11.u64 & 268;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82a02910
	if (ctx.cr0.eq) goto loc_82A02910;
	// lwz r27,24(r31)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// b 0x82a02914
	goto loc_82A02914;
loc_82A02910:
	// li r27,4096
	ctx.r27.s64 = 4096;
loc_82A02914:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// andi. r11,r11,264
	ctx.r11.u64 = ctx.r11.u64 & 264;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82a02978
	if (ctx.cr0.eq) goto loc_82A02978;
	// lwz r29,4(r31)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// cmpwi r29,0
	ctx.cr0.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// beq 0x82a02978
	if (ctx.cr0.eq) goto loc_82A02978;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// blt cr6,0x82a029f8
	if (ctx.cr6.lt) goto loc_82A029F8;
	// cmplw cr6,r30,r29
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r29.u32, ctx.xer);
	// bge cr6,0x82a02944
	if (!ctx.cr6.lt) goto loc_82A02944;
	// mr r29,r30
	ctx.r29.u64 = ctx.r30.u64;
loc_82A02944:
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x82a02e70
	ctx.lr = 0x82A02954;
	sub_82A02E70(ctx, base);
	// lwz r10,4(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// subf r30,r29,r30
	ctx.r30.u64 = ctx.r30.u64 - ctx.r29.u64;
	// subf r10,r29,r10
	ctx.r10.u64 = ctx.r10.u64 - ctx.r29.u64;
	// add r11,r11,r29
	ctx.r11.u64 = ctx.r11.u64 + ctx.r29.u64;
	// add r28,r29,r28
	ctx.r28.u64 = ctx.r29.u64 + ctx.r28.u64;
	// stw r10,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r10.u32);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// b 0x82a02a48
	goto loc_82A02A48;
loc_82A02978:
	// cmplw cr6,r30,r27
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r27.u32, ctx.xer);
	// blt cr6,0x82a02a14
	if (ctx.cr6.lt) goto loc_82A02A14;
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x82a02998
	if (ctx.cr6.eq) goto loc_82A02998;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82a06660
	ctx.lr = 0x82A02990;
	sub_82A06660(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x82a02a54
	if (!ctx.cr0.eq) goto loc_82A02A54;
loc_82A02998:
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// beq cr6,0x82a029b8
	if (ctx.cr6.eq) goto loc_82A029B8;
	// divwu r11,r30,r27
	ctx.r11.u64 = static_cast<u32>(ctx.r27.u32 ? ctx.r30.u32 / ctx.r27.u32 : 0);
	// twllei r27,0
	if (ctx.r27.s32 == 0 || ctx.r27.u32 < 0u) ppc_trap(ctx, base, 0);
	// mullw r11,r11,r27
	ctx.r11.s64 = static_cast<i64>(ctx.r11.s32) * static_cast<i64>(ctx.r27.s32);
	// subf r11,r11,r30
	ctx.r11.u64 = ctx.r30.u64 - ctx.r11.u64;
	// subf r29,r11,r30
	ctx.r29.u64 = ctx.r30.u64 - ctx.r11.u64;
	// b 0x82a029bc
	goto loc_82A029BC;
loc_82A029B8:
	// mr r29,r30
	ctx.r29.u64 = ctx.r30.u64;
loc_82A029BC:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82a0bfd8
	ctx.lr = 0x82A029C4;
	sub_82A0BFD8(ctx, base);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x82a0c290
	ctx.lr = 0x82A029D0;
	sub_82A0C290(ctx, base);
	// cmpwi cr6,r3,-1
	ctx.cr6.Compare<i32>(ctx.r3.s32, -1, ctx.xer);
	// beq cr6,0x82a029f8
	if (ctx.cr6.eq) goto loc_82A029F8;
	// cmplw cr6,r3,r29
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r29.u32, ctx.xer);
	// mr r11,r29
	ctx.r11.u64 = ctx.r29.u64;
	// bgt cr6,0x82a029e8
	if (ctx.cr6.gt) goto loc_82A029E8;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
loc_82A029E8:
	// subf r30,r11,r30
	ctx.r30.u64 = ctx.r30.u64 - ctx.r11.u64;
	// add r28,r11,r28
	ctx.r28.u64 = ctx.r11.u64 + ctx.r28.u64;
	// cmplw cr6,r3,r29
	ctx.cr6.Compare<u32>(ctx.r3.u32, ctx.r29.u32, ctx.xer);
	// bge cr6,0x82a02a48
	if (!ctx.cr6.lt) goto loc_82A02A48;
loc_82A029F8:
	// lwz r11,12(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
	// subf r10,r30,r26
	ctx.r10.u64 = ctx.r26.u64 - ctx.r30.u64;
	// twllei r25,0
	if (ctx.r25.s32 == 0 || ctx.r25.u32 < 0u) ppc_trap(ctx, base, 0);
	// ori r11,r11,32
	ctx.r11.u64 = ctx.r11.u64 | 32;
	// divwu r3,r10,r25
	ctx.r3.u64 = static_cast<u32>(ctx.r25.u32 ? ctx.r10.u32 / ctx.r25.u32 : 0);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// b 0x82a02aa4
	goto loc_82A02AA4;
loc_82A02A14:
	// lbz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r28.u32 + 0);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// extsb r3,r11
	ctx.r3.s64 = ctx.r11.s8;
	// bl 0x82a07f78
	ctx.lr = 0x82A02A24;
	sub_82A07F78(ctx, base);
	// cmpwi cr6,r3,-1
	ctx.cr6.Compare<i32>(ctx.r3.s32, -1, ctx.xer);
	// beq cr6,0x82a02a54
	if (ctx.cr6.eq) goto loc_82A02A54;
	// lwz r11,24(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// cmpwi r11,0
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// mr r27,r11
	ctx.r27.u64 = ctx.r11.u64;
	// bgt 0x82a02a48
	if (ctx.cr0.gt) goto loc_82A02A48;
	// li r27,1
	ctx.r27.s64 = 1;
loc_82A02A48:
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x82a02914
	if (!ctx.cr6.eq) goto loc_82A02914;
	// b 0x82a02aa0
	goto loc_82A02AA0;
loc_82A02A54:
	// subf r11,r30,r26
	ctx.r11.u64 = ctx.r26.u64 - ctx.r30.u64;
	// twllei r25,0
	if (ctx.r25.s32 == 0 || ctx.r25.u32 < 0u) ppc_trap(ctx, base, 0);
	// divwu r3,r11,r25
	ctx.r3.u64 = static_cast<u32>(ctx.r25.u32 ? ctx.r11.u32 / ctx.r25.u32 : 0);
	// b 0x82a02aa4
	goto loc_82A02AA4;
loc_82A02A64:
	// cmplwi cr6,r30,255
	ctx.cr6.Compare<u32>(ctx.r30.u32, 255, ctx.xer);
	// mr r31,r30
	ctx.r31.u64 = ctx.r30.u64;
	// blt cr6,0x82a02a74
	if (ctx.cr6.lt) goto loc_82A02A74;
	// li r31,255
	ctx.r31.s64 = 255;
loc_82A02A74:
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82a02e70
	ctx.lr = 0x82A02A84;
	sub_82A02E70(ctx, base);
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stbx r10,r31,r11
	REX_STORE_U8(ctx.r31.u32 + ctx.r11.u32, ctx.r10.u8);
	// bl 0x82791dc0
	ctx.lr = 0x82A02A98;
	sub_82791DC0(ctx, base);
	// subf. r30,r31,r30
	ctx.r30.u64 = ctx.r30.u64 - ctx.r31.u64;
	ctx.cr0.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// bne 0x82a02a64
	if (!ctx.cr0.eq) goto loc_82A02A64;
loc_82A02AA0:
	// mr r3,r24
	ctx.r3.u64 = ctx.r24.u64;
loc_82A02AA4:
	// addi r1,r1,416
	ctx.r1.s64 = ctx.r1.s64 + 416;
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82A050B0) {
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
	// stfd f31,-32(r1)
	ctx.fpscr.DisableFlushMode();
	REX_STACK_STORE_U64(ctx.r1.u32 + -32, ctx.f31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-16377
	ctx.r11.s64 = -1073283072;
	// fmr f31,f1
	ctx.f31.f64 = ctx.f1.f64;
	// li r3,248
	ctx.r3.s64 = 248;
	// stfd f31,144(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 144, ctx.f31.u64);
	// ori r30,r11,65279
	ctx.r30.u64 = ctx.r11.u64 | 65279;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x82a07ed0
	ctx.lr = 0x82A050E4;
	sub_82A07ED0(ctx, base);
	// lhz r11,144(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 144);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// rlwinm r11,r11,0,17,27
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x7FF0;
	// cmplwi cr6,r11,32752
	ctx.cr6.Compare<u32>(ctx.r11.u32, 32752, ctx.xer);
	// bne cr6,0x82a05158
	if (!ctx.cr6.eq) goto loc_82A05158;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82a07d60
	ctx.lr = 0x82A05100;
	sub_82A07D60(ctx, base);
	// cmpwi r3,0
	ctx.cr0.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// ble 0x82a05144
	if (!ctx.cr0.gt) goto loc_82A05144;
	// cmpwi cr6,r3,2
	ctx.cr6.Compare<i32>(ctx.r3.s32, 2, ctx.xer);
	// ble cr6,0x82a0512c
	if (!ctx.cr6.gt) goto loc_82A0512C;
	// cmpwi cr6,r3,3
	ctx.cr6.Compare<i32>(ctx.r3.s32, 3, ctx.xer);
	// bne cr6,0x82a05144
	if (!ctx.cr6.eq) goto loc_82A05144;
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// li r3,19
	ctx.r3.s64 = 19;
	// bl 0x82a079d0
	ctx.lr = 0x82A05128;
	sub_82A079D0(ctx, base);
	// b 0x82a05250
	goto loc_82A05250;
loc_82A0512C:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82a07ed0
	ctx.lr = 0x82A05138;
	sub_82A07ED0(ctx, base);
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// lfd f1,12784(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f1.u64 = REX_LOAD_U64(ctx.r11.u32 + 12784);
	// b 0x82a05250
	goto loc_82A05250;
loc_82A05144:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// li r3,8
	ctx.r3.s64 = 8;
	// lfd f0,-14904(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// fadd f2,f31,f0
	ctx.f2.f64 = ctx.f31.f64 + ctx.f0.f64;
	// b 0x82a05240
	goto loc_82A05240;
loc_82A05158:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f0,-14936(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -14936);
	// fcmpu cr6,f31,f0
	ctx.cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// bne cr6,0x82a05184
	if (!ctx.cr6.eq) goto loc_82A05184;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f31,-14904(r11)
	ctx.f31.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
loc_82A05170:
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82a07ed0
	ctx.lr = 0x82A0517C;
	sub_82A07ED0(ctx, base);
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// b 0x82a05250
	goto loc_82A05250;
loc_82A05184:
	// fcmpu cr6,f31,f0
	ctx.cr6.Compare(ctx.f31.f64, ctx.f0.f64);
	// bge cr6,0x82a05194
	if (!ctx.cr6.lt) goto loc_82A05194;
	// fneg f1,f31
	ctx.f1.u64 = ctx.f31.u64 ^ 0x8000000000000000;
	// b 0x82a05198
	goto loc_82A05198;
loc_82A05194:
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
loc_82A05198:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r11,r11,-9016
	ctx.r11.s64 = ctx.r11.s64 + -9016;
	// lfd f0,-8(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -8);
	// fcmpu cr6,f1,f0
	ctx.cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// ble cr6,0x82a05200
	if (!ctx.cr6.gt) goto loc_82A05200;
	// lfd f0,0(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// fcmpu cr6,f1,f0
	ctx.cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// ble cr6,0x82a051c8
	if (!ctx.cr6.gt) goto loc_82A051C8;
	// lis r11,-32071
	ctx.r11.s64 = -2101805056;
	// lfd f2,12784(r11)
	ctx.f2.u64 = REX_LOAD_U64(ctx.r11.u32 + 12784);
loc_82A051C0:
	// li r3,17
	ctx.r3.s64 = 17;
	// b 0x82a05240
	goto loc_82A05240;
loc_82A051C8:
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x82a01f88
	ctx.lr = 0x82A051D0;
	sub_82A01F88(ctx, base);
	// lwz r11,80(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// addi r4,r11,-1
	ctx.r4.s64 = ctx.r11.s64 + -1;
	// cmpwi cr6,r4,1024
	ctx.cr6.Compare<i32>(ctx.r4.s32, 1024, ctx.xer);
	// stw r4,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r4.u32);
	// ble cr6,0x82a051f4
	if (!ctx.cr6.gt) goto loc_82A051F4;
	// addi r4,r4,-1536
	ctx.r4.s64 = ctx.r4.s64 + -1536;
	// bl 0x82a07ce8
	ctx.lr = 0x82A051EC;
	sub_82A07CE8(ctx, base);
	// fmr f2,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f1.f64;
	// b 0x82a051c0
	goto loc_82A051C0;
loc_82A051F4:
	// bl 0x82a07ce8
	ctx.lr = 0x82A051F8;
	sub_82A07CE8(ctx, base);
	// fmr f2,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f2.f64 = ctx.f1.f64;
	// b 0x82a0522c
	goto loc_82A0522C;
loc_82A05200:
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x82a01f88
	ctx.lr = 0x82A05208;
	sub_82A01F88(ctx, base);
	// lwz r4,80(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// bl 0x82a07ce8
	ctx.lr = 0x82A05210;
	sub_82A07CE8(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfd f0,-14904(r11)
	ctx.fpscr.DisableFlushMode();
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -14904);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// fdiv f0,f0,f1
	ctx.f0.f64 = ctx.f0.f64 / ctx.f1.f64;
	// fadd f13,f0,f1
	ctx.f13.f64 = ctx.f0.f64 + ctx.f1.f64;
	// lfd f0,-13568(r11)
	ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + -13568);
	// fmul f2,f13,f0
	ctx.f2.f64 = ctx.f13.f64 * ctx.f0.f64;
loc_82A0522C:
	// rlwinm. r11,r31,0,28,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 0) & 0x8;
	ctx.cr0.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq 0x82a0523c
	if (ctx.cr0.eq) goto loc_82A0523C;
	// fmr f31,f2
	ctx.f31.f64 = ctx.f2.f64;
	// b 0x82a05170
	goto loc_82A05170;
loc_82A0523C:
	// li r3,16
	ctx.r3.s64 = 16;
loc_82A05240:
	// mr r7,r31
	ctx.r7.u64 = ctx.r31.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// li r4,19
	ctx.r4.s64 = 19;
	// bl 0x82a07ad8
	ctx.lr = 0x82A05250;
	sub_82A07AD8(ctx, base);
loc_82A05250:
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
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

DEFINE_REX_FUNC(sub_82A13238) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31910
	ctx.r11.s64 = -2091253760;
	// cmpwi cr6,r4,16384
	ctx.cr6.Compare<i32>(ctx.r4.s32, 16384, ctx.xer);
	// addi r10,r11,20224
	ctx.r10.s64 = ctx.r11.s64 + 20224;
	// srawi r11,r3,5
	ctx.xer.ca = (ctx.r3.s32 < 0) & ((ctx.r3.u32 & 0x1F) != 0);
	ctx.r11.s64 = ctx.r3.s32 >> 5;
	// rlwinm r8,r11,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// clrlwi r11,r3,27
	ctx.r11.u64 = ctx.r3.u32 & 0x1F;
	// mulli r9,r11,44
	ctx.r9.s64 = static_cast<i64>(ctx.r11.u64 * static_cast<u64>(44));
	// lwzx r11,r8,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r10.u32);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lbz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + 4);
	// rlwinm r7,r7,0,0,24
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 0) & 0xFFFFFF80;
	// beq cr6,0x82a13280
	if (ctx.cr6.eq) goto loc_82A13280;
	// cmplwi cr6,r4,32768
	ctx.cr6.Compare<u32>(ctx.r4.u32, 32768, ctx.xer);
	// bne cr6,0x82a132a4
	if (!ctx.cr6.eq) goto loc_82A132A4;
	// lbz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 4);
	// clrlwi r10,r10,25
	ctx.r10.u64 = ctx.r10.u32 & 0x7F;
	// stb r10,4(r11)
	REX_STORE_U8(ctx.r11.u32 + 4, ctx.r10.u8);
	// b 0x82a132a4
	goto loc_82A132A4;
loc_82A13280:
	// lbz r6,4(r11)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r11.u32 + 4);
	// li r5,-128
	ctx.r5.s64 = -128;
	// or r6,r6,r5
	ctx.r6.u64 = ctx.r6.u64 | ctx.r5.u64;
	// stb r6,4(r11)
	REX_STORE_U8(ctx.r11.u32 + 4, ctx.r6.u8);
	// lwzx r11,r8,r10
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r10.u32);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lbz r10,40(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 40);
	// clrlwi r10,r10,31
	ctx.r10.u64 = ctx.r10.u32 & 0x1;
	// stb r10,40(r11)
	REX_STORE_U8(ctx.r11.u32 + 40, ctx.r10.u8);
loc_82A132A4:
	// cmpwi cr6,r7,0
	ctx.cr6.Compare<i32>(ctx.r7.s32, 0, ctx.xer);
	// bne cr6,0x82a132b8
	if (!ctx.cr6.eq) goto loc_82A132B8;
	// lis r3,0
	ctx.r3.s64 = 0;
	// ori r3,r3,32768
	ctx.r3.u64 = ctx.r3.u64 | 32768;
	// blr 
	return;
loc_82A132B8:
	// li r3,16384
	ctx.r3.s64 = 16384;
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A177D0) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r11,r11,30688
	ctx.r11.s64 = ctx.r11.s64 + 30688;
	// li r12,96
	ctx.r12.s64 = 96;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,80
	ctx.r12.s64 = 80;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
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

DEFINE_REX_FUNC(sub_82A19048) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r11,r11,15004
	ctx.r11.s64 = ctx.r11.s64 + 15004;
	// lis r9,-32074
	ctx.r9.s64 = -2102001664;
	// addi r3,r9,-25656
	ctx.r3.s64 = ctx.r9.s64 + -25656;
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

DEFINE_REX_FUNC(sub_82A1BD88) {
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
	// addi r11,r11,-20192
	ctx.r11.s64 = ctx.r11.s64 + -20192;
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

DEFINE_REX_FUNC(sub_82A1F590) {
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
	// addi r11,r11,-2816
	ctx.r11.s64 = ctx.r11.s64 + -2816;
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

DEFINE_REX_FUNC(sub_82A23048) {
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
	// addi r11,r11,15232
	ctx.r11.s64 = ctx.r11.s64 + 15232;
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

DEFINE_REX_FUNC(sub_82A26D38) {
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
	// addi r11,r11,-32128
	ctx.r11.s64 = ctx.r11.s64 + -32128;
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

DEFINE_REX_FUNC(sub_82A2ABD0) {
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
	// addi r11,r11,-12480
	ctx.r11.s64 = ctx.r11.s64 + -12480;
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

DEFINE_REX_FUNC(sub_82A2EAE0) {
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
	// addi r11,r11,7456
	ctx.r11.s64 = ctx.r11.s64 + 7456;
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

DEFINE_REX_FUNC(sub_82A32AF8) {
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
	// addi r11,r11,27008
	ctx.r11.s64 = ctx.r11.s64 + 27008;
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

DEFINE_REX_FUNC(sub_82A366E8) {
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
	ctx.lr = 0x82A36700;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31937
	ctx.r11.s64 = -2093023232;
	// addi r11,r11,15976
	ctx.r11.s64 = ctx.r11.s64 + 15976;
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

DEFINE_REX_FUNC(sub_82A37098) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-25400
	ctx.r3.s64 = ctx.r11.s64 + -25400;
	// b 0x829ffb20
	REX_MUSTTAIL return sub_829FFB20(ctx, base);
}

DEFINE_REX_FUNC(sub_82A37470) {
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
	ctx.lr = 0x82A37488;
	sub_829FF4F0(ctx, base);
	// frsp f0,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f0.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-31937
	ctx.r11.s64 = -2093023232;
	// addi r11,r11,29236
	ctx.r11.s64 = ctx.r11.s64 + 29236;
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

DEFINE_REX_FUNC(sub_82A390A0) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31936
	ctx.r11.s64 = -2092957696;
	// li r10,15
	ctx.r10.s64 = 15;
	// addi r8,r11,-32304
	ctx.r8.s64 = ctx.r11.s64 + -32304;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r11,r8,344
	ctx.r11.s64 = ctx.r8.s64 + 344;
loc_82A390B4:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stw r9,-160(r11)
	REX_STORE_U32(ctx.r11.u32 + -160, ctx.r9.u32);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// addi r11,r11,396
	ctx.r11.s64 = ctx.r11.s64 + 396;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bge cr6,0x82a390b4
	if (!ctx.cr6.lt) goto loc_82A390B4;
	// li r10,26
	ctx.r10.s64 = 26;
	// addi r11,r8,6496
	ctx.r11.s64 = ctx.r8.s64 + 6496;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_82A390D8:
	// std r9,0(r11)
	REX_STORE_U64(ctx.r11.u32 + 0, ctx.r9.u64);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// bdnz 0x82a390d8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A390D8;
	// stw r9,7424(r8)
	REX_STORE_U32(ctx.r8.u32 + 7424, ctx.r9.u32);
	// addi r3,r8,7168
	ctx.r3.s64 = ctx.r8.s64 + 7168;
	// b 0x8242baf0
	REX_MUSTTAIL return sub_8242BAF0(ctx, base);
}

DEFINE_REX_FUNC(sub_82A3BD18) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// lfs f0,-2908(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -2908);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// stfs f0,-2944(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -2944, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A3C5A8) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lfs f0,23632(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23632);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lfs f13,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f12,28872(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 28872);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// fmadds f0,f0,f13,f12
	ctx.f0.f64 = f64(f32(std::fma(ctx.f0.f64, ctx.f13.f64, ctx.f12.f64)));
	// stfs f0,-2576(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -2576, temp.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82A3E2E0) {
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
	ctx.lr = 0x82A3E2F8;
	sub_829FF4F0(ctx, base);
	// frsp f13,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f13.f64 = f64(f32(ctx.f1.f64));
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31934
	ctx.r11.s64 = -2092826624;
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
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

DEFINE_REX_FUNC(sub_82A42A70) {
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
	// addi r11,r11,-22320
	ctx.r11.s64 = ctx.r11.s64 + -22320;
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

DEFINE_REX_FUNC(sub_82A471F0) {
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
	// lfs f0,-4560(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4560);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-4640(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -4640);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,-3760
	ctx.r11.s64 = ctx.r11.s64 + -3760;
	// lfs f0,-4556(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -4556);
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

DEFINE_REX_FUNC(sub_82A4BDB8) {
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
	// lfs f0,-3948(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3948);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,-3952(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3952);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32024
	ctx.r11.s64 = -2098724864;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,16432
	ctx.r11.s64 = ctx.r11.s64 + 16432;
	// lfs f0,-3944(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -3944);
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

DEFINE_REX_FUNC(sub_82A55550) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31932
	ctx.r11.s64 = -2092695552;
	// addi r3,r11,13696
	ctx.r3.s64 = ctx.r11.s64 + 13696;
	// b 0x82311e68
	REX_MUSTTAIL return sub_82311E68(ctx, base);
}

DEFINE_REX_FUNC(sub_82A56250) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r8,-32232
	ctx.r8.s64 = -2112356352;
	// lis r11,-32010
	ctx.r11.s64 = -2097807360;
	// addi r8,r8,7744
	ctx.r8.s64 = ctx.r8.s64 + 7744;
	// addi r11,r11,-1440
	ctx.r11.s64 = ctx.r11.s64 + -1440;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r9,16
	ctx.r9.s64 = 16;
	// addi r10,r11,32
	ctx.r10.s64 = ctx.r11.s64 + 32;
	// lfs f0,4(r8)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// lis r8,-32212
	ctx.r8.s64 = -2111045632;
	// stw r7,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r7.u32);
	// stfs f0,16(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 16, temp.u32);
	// lfs f0,-14376(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -14376);
	ctx.f0.f64 = f64(temp.f32);
	// lis r8,-32251
	ctx.r8.s64 = -2113601536;
	// stfs f0,20(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// lfs f0,-264(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -264);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,24(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
	// stw r7,28(r11)
	REX_STORE_U32(ctx.r11.u32 + 28, ctx.r7.u32);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82A56298:
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82a56298
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82A56298;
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

DEFINE_REX_FUNC(sub_82A5FDE0) {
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
	// addi r11,r11,-28032
	ctx.r11.s64 = ctx.r11.s64 + -28032;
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

DEFINE_REX_FUNC(sub_82A65F90) {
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
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// addi r11,r11,28156
	ctx.r11.s64 = ctx.r11.s64 + 28156;
	// lfs f0,-3496(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -3496);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lfs f0,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lfs f0,10380(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 10380);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,-18176
	ctx.r11.s64 = ctx.r11.s64 + -18176;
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

DEFINE_REX_FUNC(sub_82A8AD58) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df4
	ctx.lr = 0x82A8AD60;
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
	// lfs f13,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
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
	// lfs f0,4972(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4972);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r31,r1,-80
	ctx.r31.s64 = ctx.r1.s64 + -80;
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// lfs f0,4968(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4968);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f0,4964(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4964);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lfs f0,4960(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4960);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f0,4956(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4956);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,4952(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4952);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r10,r11,25548
	ctx.r10.s64 = ctx.r11.s64 + 25548;
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// lvlx v8,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// addi r9,r11,25728
	ctx.r9.s64 = ctx.r11.s64 + 25728;
	// lvlx v7,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// addi r7,r10,8052
	ctx.r7.s64 = ctx.r10.s64 + 8052;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r8,r11,-7040
	ctx.r8.s64 = ctx.r11.s64 + -7040;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// addi r5,r1,-72
	ctx.r5.s64 = ctx.r1.s64 + -72;
	// lfs f0,4948(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4948);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f0,4944(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4944);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f0,4940(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4940);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r11,r11,26880
	ctx.r11.s64 = ctx.r11.s64 + 26880;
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
	// stw r7,80(r11)
	REX_STORE_U32(ctx.r11.u32 + 80, ctx.r7.u32);
	// li r7,24
	ctx.r7.s64 = 24;
	// stw r7,84(r11)
	REX_STORE_U32(ctx.r11.u32 + 84, ctx.r7.u32);
	// lis r7,-32251
	ctx.r7.s64 = -2113601536;
	// lfs f0,-400(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stfs f0,140(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 140, temp.u32);
	// stw r7,88(r11)
	REX_STORE_U32(ctx.r11.u32 + 88, ctx.r7.u32);
	// stfs f0,144(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 144, temp.u32);
	// stw r9,136(r11)
	REX_STORE_U32(ctx.r11.u32 + 136, ctx.r9.u32);
	// li r7,16
	ctx.r7.s64 = 16;
	// stfs f0,148(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 148, temp.u32);
	// stw r7,152(r11)
	REX_STORE_U32(ctx.r11.u32 + 152, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// addi r4,r1,-80
	ctx.r4.s64 = ctx.r1.s64 + -80;
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// stw r7,156(r11)
	REX_STORE_U32(ctx.r11.u32 + 156, ctx.r7.u32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stw r8,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r8.u32);
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-76
	ctx.r5.s64 = ctx.r1.s64 + -76;
	// lvlx v0,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f12,4936(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4936);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r31,r1,-80
	ctx.r31.s64 = ctx.r1.s64 + -80;
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// lfs f12,4932(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4932);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,4928(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4928);
	ctx.f12.f64 = f64(temp.f32);
	// addi r7,r10,8052
	ctx.r7.s64 = ctx.r10.s64 + 8052;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// lvlx v10,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lvlx v9,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-68
	ctx.r5.s64 = ctx.r1.s64 + -68;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v9,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// vrlimi128 v12,v10,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lfs f12,4924(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4924);
	ctx.f12.f64 = f64(temp.f32);
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lfs f12,4920(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4920);
	ctx.f12.f64 = f64(temp.f32);
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// li r12,336
	ctx.r12.s64 = 336;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,352
	ctx.r12.s64 = 352;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r7,368(r11)
	REX_STORE_U32(ctx.r11.u32 + 368, ctx.r7.u32);
	// li r7,24
	ctx.r7.s64 = 24;
	// lfs f12,4916(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4916);
	ctx.f12.f64 = f64(temp.f32);
	// addi r6,r1,-80
	ctx.r6.s64 = ctx.r1.s64 + -80;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stw r7,372(r11)
	REX_STORE_U32(ctx.r11.u32 + 372, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stfs f0,428(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 428, temp.u32);
	// stw r7,376(r11)
	REX_STORE_U32(ctx.r11.u32 + 376, ctx.r7.u32);
	// li r7,16
	ctx.r7.s64 = 16;
	// stfs f0,432(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 432, temp.u32);
	// stw r9,424(r11)
	REX_STORE_U32(ctx.r11.u32 + 424, ctx.r9.u32);
	// stfs f0,436(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 436, temp.u32);
	// stw r7,440(r11)
	REX_STORE_U32(ctx.r11.u32 + 440, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stw r7,444(r11)
	REX_STORE_U32(ctx.r11.u32 + 444, ctx.r7.u32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stw r8,288(r11)
	REX_STORE_U32(ctx.r11.u32 + 288, ctx.r8.u32);
	// lvlx v0,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v9,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lfs f12,4912(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4912);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f12,4908(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4908);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,4904(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4904);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v8,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lvlx v7,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v11,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r10,8052
	ctx.r7.s64 = ctx.r10.s64 + 8052;
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// lfs f12,4900(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4900);
	ctx.f12.f64 = f64(temp.f32);
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r30,r1,-80
	ctx.r30.s64 = ctx.r1.s64 + -80;
	// addi r29,r1,-76
	ctx.r29.s64 = ctx.r1.s64 + -76;
	// li r12,624
	ctx.r12.s64 = 624;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r28,r1,-72
	ctx.r28.s64 = ctx.r1.s64 + -72;
	// li r12,640
	ctx.r12.s64 = 640;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r7,656(r11)
	REX_STORE_U32(ctx.r11.u32 + 656, ctx.r7.u32);
	// li r7,24
	ctx.r7.s64 = 24;
	// lfs f12,4896(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4896);
	ctx.f12.f64 = f64(temp.f32);
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r27,r1,-68
	ctx.r27.s64 = ctx.r1.s64 + -68;
	// stw r7,660(r11)
	REX_STORE_U32(ctx.r11.u32 + 660, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stfs f0,716(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 716, temp.u32);
	// lfs f12,4892(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4892);
	ctx.f12.f64 = f64(temp.f32);
	// addi r6,r10,-4352
	ctx.r6.s64 = ctx.r10.s64 + -4352;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stw r7,664(r11)
	REX_STORE_U32(ctx.r11.u32 + 664, ctx.r7.u32);
	// li r7,16
	ctx.r7.s64 = 16;
	// stfs f0,720(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 720, temp.u32);
	// stw r9,712(r11)
	REX_STORE_U32(ctx.r11.u32 + 712, ctx.r9.u32);
	// stfs f0,724(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 724, temp.u32);
	// stw r7,728(r11)
	REX_STORE_U32(ctx.r11.u32 + 728, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stw r7,732(r11)
	REX_STORE_U32(ctx.r11.u32 + 732, ctx.r7.u32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stw r8,576(r11)
	REX_STORE_U32(ctx.r11.u32 + 576, ctx.r8.u32);
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v9,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lfs f12,4888(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4888);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f12,4884(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4884);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,4880(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4880);
	ctx.f12.f64 = f64(temp.f32);
	// mr r7,r6
	ctx.r7.u64 = ctx.r6.u64;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v12,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v8,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r27
	temp.u32 = ctx.r27.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// li r12,912
	ctx.r12.s64 = 912;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,928
	ctx.r12.s64 = 928;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r7,944(r11)
	REX_STORE_U32(ctx.r11.u32 + 944, ctx.r7.u32);
	// li r7,11
	ctx.r7.s64 = 11;
	// stw r7,948(r11)
	REX_STORE_U32(ctx.r11.u32 + 948, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stw r7,952(r11)
	REX_STORE_U32(ctx.r11.u32 + 952, ctx.r7.u32);
	// stfs f0,1004(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1004, temp.u32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f0,1008(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1008, temp.u32);
	// stfs f0,1012(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1012, temp.u32);
	// stw r9,1000(r11)
	REX_STORE_U32(ctx.r11.u32 + 1000, ctx.r9.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// addi r31,r1,-80
	ctx.r31.s64 = ctx.r1.s64 + -80;
	// lfs f12,4876(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4876);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// lfs f12,4872(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4872);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,4868(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4868);
	ctx.f12.f64 = f64(temp.f32);
	// li r7,16
	ctx.r7.s64 = 16;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stw r7,1016(r11)
	REX_STORE_U32(ctx.r11.u32 + 1016, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stw r7,1020(r11)
	REX_STORE_U32(ctx.r11.u32 + 1020, ctx.r7.u32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stw r8,864(r11)
	REX_STORE_U32(ctx.r11.u32 + 864, ctx.r8.u32);
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-76
	ctx.r5.s64 = ctx.r1.s64 + -76;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v9,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r10,-4352
	ctx.r3.s64 = ctx.r10.s64 + -4352;
	// lfs f12,4864(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4864);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r4,r1,-72
	ctx.r4.s64 = ctx.r1.s64 + -72;
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// lfs f12,4860(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4860);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,4856(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4856);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v12,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v8,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lfs f12,4852(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4852);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lvlx v7,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lfs f12,4848(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4848);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lfs f12,4844(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4844);
	ctx.f12.f64 = f64(temp.f32);
	// mr r7,r3
	ctx.r7.u64 = ctx.r3.u64;
	// li r12,1200
	ctx.r12.s64 = 1200;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,1216
	ctx.r12.s64 = 1216;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stw r7,1232(r11)
	REX_STORE_U32(ctx.r11.u32 + 1232, ctx.r7.u32);
	// li r7,11
	ctx.r7.s64 = 11;
	// stw r7,1236(r11)
	REX_STORE_U32(ctx.r11.u32 + 1236, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stfs f0,1292(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1292, temp.u32);
	// stw r7,1240(r11)
	REX_STORE_U32(ctx.r11.u32 + 1240, ctx.r7.u32);
	// li r7,16
	ctx.r7.s64 = 16;
	// stfs f0,1296(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1296, temp.u32);
	// stw r9,1288(r11)
	REX_STORE_U32(ctx.r11.u32 + 1288, ctx.r9.u32);
	// stfs f0,1300(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1300, temp.u32);
	// stw r7,1304(r11)
	REX_STORE_U32(ctx.r11.u32 + 1304, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stw r7,1308(r11)
	REX_STORE_U32(ctx.r11.u32 + 1308, ctx.r7.u32);
	// stw r8,1152(r11)
	REX_STORE_U32(ctx.r11.u32 + 1152, ctx.r8.u32);
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// addi r4,r1,-80
	ctx.r4.s64 = ctx.r1.s64 + -80;
	// addi r3,r1,-76
	ctx.r3.s64 = ctx.r1.s64 + -76;
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// lfs f12,4840(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4840);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lvlx v10,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v10,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lfs f12,4836(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4836);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,4832(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4832);
	ctx.f12.f64 = f64(temp.f32);
	// addi r7,r10,68
	ctx.r7.s64 = ctx.r10.s64 + 68;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lvlx v9,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lvlx v8,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v9,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// vrlimi128 v11,v8,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// lfs f12,4828(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4828);
	ctx.f12.f64 = f64(temp.f32);
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// lfs f12,4824(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4824);
	ctx.f12.f64 = f64(temp.f32);
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// li r12,1488
	ctx.r12.s64 = 1488;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,1504
	ctx.r12.s64 = 1504;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r7,1520(r11)
	REX_STORE_U32(ctx.r11.u32 + 1520, ctx.r7.u32);
	// li r7,31
	ctx.r7.s64 = 31;
	// lfs f12,4820(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4820);
	ctx.f12.f64 = f64(temp.f32);
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stw r7,1524(r11)
	REX_STORE_U32(ctx.r11.u32 + 1524, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stfs f0,1580(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1580, temp.u32);
	// stw r7,1528(r11)
	REX_STORE_U32(ctx.r11.u32 + 1528, ctx.r7.u32);
	// li r7,16
	ctx.r7.s64 = 16;
	// stfs f0,1584(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1584, temp.u32);
	// stw r9,1576(r11)
	REX_STORE_U32(ctx.r11.u32 + 1576, ctx.r9.u32);
	// stfs f0,1588(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1588, temp.u32);
	// stw r7,1592(r11)
	REX_STORE_U32(ctx.r11.u32 + 1592, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stw r7,1596(r11)
	REX_STORE_U32(ctx.r11.u32 + 1596, ctx.r7.u32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stw r8,1440(r11)
	REX_STORE_U32(ctx.r11.u32 + 1440, ctx.r8.u32);
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-72
	ctx.r5.s64 = ctx.r1.s64 + -72;
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// lfs f12,4816(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4816);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r3,r1,-80
	ctx.r3.s64 = ctx.r1.s64 + -80;
	// addi r31,r1,-80
	ctx.r31.s64 = ctx.r1.s64 + -80;
	// lfs f12,4812(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4812);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,4808(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4808);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r10,68
	ctx.r7.s64 = ctx.r10.s64 + 68;
	// lvlx v10,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// vrlimi128 v12,v10,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// addi r5,r1,-72
	ctx.r5.s64 = ctx.r1.s64 + -72;
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r4,r1,-68
	ctx.r4.s64 = ctx.r1.s64 + -68;
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// vrlimi128 v13,v12,3,2
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 78), 3));
	// lfs f12,4804(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4804);
	ctx.f12.f64 = f64(temp.f32);
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r29,r1,-80
	ctx.r29.s64 = ctx.r1.s64 + -80;
	// addi r28,r1,-76
	ctx.r28.s64 = ctx.r1.s64 + -76;
	// li r12,1776
	ctx.r12.s64 = 1776;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,1792
	ctx.r12.s64 = 1792;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r7,1808(r11)
	REX_STORE_U32(ctx.r11.u32 + 1808, ctx.r7.u32);
	// li r7,31
	ctx.r7.s64 = 31;
	// lfs f12,4800(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4800);
	ctx.f12.f64 = f64(temp.f32);
	// lis r6,-32212
	ctx.r6.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stw r7,1812(r11)
	REX_STORE_U32(ctx.r11.u32 + 1812, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stfs f0,1868(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1868, temp.u32);
	// lfs f12,4796(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 4796);
	ctx.f12.f64 = f64(temp.f32);
	// addi r6,r1,-68
	ctx.r6.s64 = ctx.r1.s64 + -68;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stw r7,1816(r11)
	REX_STORE_U32(ctx.r11.u32 + 1816, ctx.r7.u32);
	// li r7,16
	ctx.r7.s64 = 16;
	// stfs f0,1872(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1872, temp.u32);
	// stw r9,1864(r11)
	REX_STORE_U32(ctx.r11.u32 + 1864, ctx.r9.u32);
	// stfs f0,1876(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 1876, temp.u32);
	// stw r7,1880(r11)
	REX_STORE_U32(ctx.r11.u32 + 1880, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stw r7,1884(r11)
	REX_STORE_U32(ctx.r11.u32 + 1884, ctx.r7.u32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stw r8,1728(r11)
	REX_STORE_U32(ctx.r11.u32 + 1728, ctx.r8.u32);
	// lvlx v0,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r31,r1,-80
	ctx.r31.s64 = ctx.r1.s64 + -80;
	// lvlx v13,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v9,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// lfs f12,4792(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4792);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
	// lfs f12,4788(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4788);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,4784(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4784);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v12,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,-68
	ctx.r3.s64 = ctx.r1.s64 + -68;
	// lvlx v8,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// lvlx v11,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lfs f12,4780(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4780);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// lvlx v7,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// stfs f12,-68(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f12,4776(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4776);
	ctx.f12.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// vrlimi128 v11,v12,3,2
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 78), 3));
	// lfs f12,4772(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4772);
	ctx.f12.f64 = f64(temp.f32);
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// li r7,12
	ctx.r7.s64 = 12;
	// li r12,2064
	ctx.r12.s64 = 2064;
	// stvx v11,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,2080
	ctx.r12.s64 = 2080;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r10,2096(r11)
	REX_STORE_U32(ctx.r11.u32 + 2096, ctx.r10.u32);
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// stw r7,2100(r11)
	REX_STORE_U32(ctx.r11.u32 + 2100, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stfs f0,2156(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 2156, temp.u32);
	// stw r7,2104(r11)
	REX_STORE_U32(ctx.r11.u32 + 2104, ctx.r7.u32);
	// li r7,16
	ctx.r7.s64 = 16;
	// stfs f0,2160(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 2160, temp.u32);
	// stw r9,2152(r11)
	REX_STORE_U32(ctx.r11.u32 + 2152, ctx.r9.u32);
	// stfs f0,2164(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 2164, temp.u32);
	// stw r7,2168(r11)
	REX_STORE_U32(ctx.r11.u32 + 2168, ctx.r7.u32);
	// li r7,-1
	ctx.r7.s64 = -1;
	// stw r7,2172(r11)
	REX_STORE_U32(ctx.r11.u32 + 2172, ctx.r7.u32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stw r8,2016(r11)
	REX_STORE_U32(ctx.r11.u32 + 2016, ctx.r8.u32);
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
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
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lfs f13,4768(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4768);
	ctx.f13.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f13,4764(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4764);
	ctx.f13.f64 = f64(temp.f32);
	// lis r7,-32212
	ctx.r7.s64 = -2111045632;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f13,4760(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 4760);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// lvlx v12,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v8,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r28
	temp.u32 = ctx.r28.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// li r12,2352
	ctx.r12.s64 = 2352;
	// stvx v12,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,2368
	ctx.r12.s64 = 2368;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r10,2384(r11)
	REX_STORE_U32(ctx.r11.u32 + 2384, ctx.r10.u32);
	// li r10,12
	ctx.r10.s64 = 12;
	// stw r10,2388(r11)
	REX_STORE_U32(ctx.r11.u32 + 2388, ctx.r10.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stfs f0,2444(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 2444, temp.u32);
	// stw r10,2392(r11)
	REX_STORE_U32(ctx.r11.u32 + 2392, ctx.r10.u32);
	// li r10,16
	ctx.r10.s64 = 16;
	// stfs f0,2448(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 2448, temp.u32);
	// stw r9,2440(r11)
	REX_STORE_U32(ctx.r11.u32 + 2440, ctx.r9.u32);
	// stfs f0,2452(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 2452, temp.u32);
	// stw r10,2456(r11)
	REX_STORE_U32(ctx.r11.u32 + 2456, ctx.r10.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r10,2460(r11)
	REX_STORE_U32(ctx.r11.u32 + 2460, ctx.r10.u32);
	// stw r8,2304(r11)
	REX_STORE_U32(ctx.r11.u32 + 2304, ctx.r8.u32);
	// b 0x82a02e44
	__restgprlr_27(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82B1D3F0) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82B1D3F8;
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
	// lfs f13,-368(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -368);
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
	// lfs f13,20292(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 20292);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f12,-376(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -376);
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
	// lfs f12,-380(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -380);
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
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f12,-392(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -392);
	ctx.f12.f64 = f64(temp.f32);
	// lis r11,-31917
	ctx.r11.s64 = -2091712512;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f12,-80(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r11,r11,23984
	ctx.r11.s64 = ctx.r11.s64 + 23984;
	// lfs f12,-384(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -384);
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
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// lfs f13,-396(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -396);
	ctx.f13.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f13,-80(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f12,-72(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f13,-400(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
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
	// lfs f13,20288(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 20288);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f13,-72(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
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
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// addi r5,r1,-80
	ctx.r5.s64 = ctx.r1.s64 + -80;
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r3,r1,-72
	ctx.r3.s64 = ctx.r1.s64 + -72;
	// lfs f0,-408(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -408);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// addi r9,r1,-68
	ctx.r9.s64 = ctx.r1.s64 + -68;
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// lfs f0,-416(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -416);
	ctx.f0.f64 = f64(temp.f32);
	// li r12,48
	ctx.r12.s64 = 48;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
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
	// lvlx v11,0,r9
	temp.u32 = ctx.r9.u32;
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
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

DEFINE_REX_FUNC(sub_82B249B0) {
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
	// lis r11,-31915
	ctx.r11.s64 = -2091581440;
	// stfs f0,-24(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -24, temp.u32);
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// addi r11,r11,-31456
	ctx.r11.s64 = ctx.r11.s64 + -31456;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// stfs f0,-20(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -20, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r10,171
	ctx.r10.s64 = 171;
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

DEFINE_REX_FUNC(sub_82B26358) {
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
	// lfs f13,21284(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21284);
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
	// lfs f0,21272(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 21272);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,21280(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 21280);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r11,-18032
	ctx.r3.s64 = ctx.r11.s64 + -18032;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// lfs f0,21276(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 21276);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,-11920
	ctx.r11.s64 = ctx.r11.s64 + -11920;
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
	// addi r9,r9,8164
	ctx.r9.s64 = ctx.r9.s64 + 8164;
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
	ctx.lr = 0x82B2644C;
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

DEFINE_REX_FUNC(sub_82B2AEB0) {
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
	// lfs f13,22312(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22312);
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
	// lfs f0,22300(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22300);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f0,22308(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 22308);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r11,-16280
	ctx.r3.s64 = ctx.r11.s64 + -16280;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// lfs f0,22304(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 22304);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,-6080
	ctx.r11.s64 = ctx.r11.s64 + -6080;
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
	// addi r9,r9,11084
	ctx.r9.s64 = ctx.r9.s64 + 11084;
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
	ctx.lr = 0x82B2AFA4;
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

DEFINE_REX_FUNC(sub_82B2EEB0) {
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
	// li r4,64
	ctx.r4.s64 = 64;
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
	// addi r7,r11,7444
	ctx.r7.s64 = ctx.r11.s64 + 7444;
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// addi r5,r11,-8800
	ctx.r5.s64 = ctx.r11.s64 + -8800;
	// lis r11,-31917
	ctx.r11.s64 = -2091712512;
	// addi r3,r11,27680
	ctx.r3.s64 = ctx.r11.s64 + 27680;
	// bl 0x825d21f8
	ctx.lr = 0x82B2EEF8;
	sub_825D21F8(ctx, base);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// addi r3,r11,-13976
	ctx.r3.s64 = ctx.r11.s64 + -13976;
	// bl 0x829ffb20
	ctx.lr = 0x82B2EF04;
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

DEFINE_REX_FUNC(sub_82B30ED0) {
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
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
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
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// addi r4,r1,88
	ctx.r4.s64 = ctx.r1.s64 + 88;
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// addi r31,r1,92
	ctx.r31.s64 = ctx.r1.s64 + 92;
	// lfs f0,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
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
	// lvlx v9,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f0,92(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// lfs f0,22904(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 22904);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32074
	ctx.r11.s64 = -2102001664;
	// stfs f0,88(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// lfs f0,22900(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 22900);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r11,-12152
	ctx.r3.s64 = ctx.r11.s64 + -12152;
	// stfs f0,84(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// lfs f0,-12904(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -12904);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stfs f0,80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// addi r11,r11,-2720
	ctx.r11.s64 = ctx.r11.s64 + -2720;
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
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// addi r9,r9,12764
	ctx.r9.s64 = ctx.r9.s64 + 12764;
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
	ctx.lr = 0x82B30FBC;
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

DEFINE_REX_FUNC(sub_82B392F0) {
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
	// addi r11,r11,16256
	ctx.r11.s64 = ctx.r11.s64 + 16256;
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

DEFINE_REX_FUNC(sub_82B3BB40) {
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
	// lfs f0,23840(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23840);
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
	// lfs f0,23796(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23796);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lfs f0,23836(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23836);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32013
	ctx.r11.s64 = -2098003968;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,30592
	ctx.r11.s64 = ctx.r11.s64 + 30592;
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

DEFINE_REX_FUNC(sub_82B40DF0) {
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
	// lfs f0,24252(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 24252);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// addi r11,r11,-240
	ctx.r11.s64 = ctx.r11.s64 + -240;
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

DEFINE_REX_FUNC(sub_82B43530) {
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
	// lfs f0,23788(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23788);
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
	// lfs f0,23784(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23784);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,-28(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -28, temp.u32);
	// lfs f0,23780(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 23780);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32012
	ctx.r11.s64 = -2097938432;
	// stfs f0,-32(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// lvlx v12,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r11,13552
	ctx.r11.s64 = ctx.r11.s64 + 13552;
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

DEFINE_REX_FUNC(sub_82B49618) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x82B49620;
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
	// lis r11,-32011
	ctx.r11.s64 = -2097872896;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r31,r1,-68
	ctx.r31.s64 = ctx.r1.s64 + -68;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r11,r11,-6944
	ctx.r11.s64 = ctx.r11.s64 + -6944;
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// addi r30,r1,-76
	ctx.r30.s64 = ctx.r1.s64 + -76;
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
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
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
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r8,r1,-76
	ctx.r8.s64 = ctx.r1.s64 + -76;
	// stfs f0,-76(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// addi r29,r1,-72
	ctx.r29.s64 = ctx.r1.s64 + -72;
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// addi r28,r1,-68
	ctx.r28.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lfs f12,24444(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24444);
	ctx.f12.f64 = f64(temp.f32);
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
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// addi r4,r1,-76
	ctx.r4.s64 = ctx.r1.s64 + -76;
	// stfs f12,-76(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,32
	ctx.r12.s64 = 32;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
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
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r7,r1,-76
	ctx.r7.s64 = ctx.r1.s64 + -76;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// stfs f0,-68(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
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
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f13,-68(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -68, temp.u32);
	// lfs f13,24440(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 24440);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f0,-72(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -72, temp.u32);
	// stfs f13,-76(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -76, temp.u32);
	// stfs f0,-80(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + -80, temp.u32);
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// addi r6,r1,-72
	ctx.r6.s64 = ctx.r1.s64 + -72;
	// addi r10,r1,-68
	ctx.r10.s64 = ctx.r1.s64 + -68;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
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

DEFINE_REX_FUNC(sub_82B5A998) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31931
	ctx.r10.s64 = -2092630016;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,14352(r10)
	REX_STORE_U32(ctx.r10.u32 + 14352, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5AD08) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5AFE0) {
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
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// li r30,1
	ctx.r30.s64 = 1;
	// addi r11,r11,18776
	ctx.r11.s64 = ctx.r11.s64 + 18776;
	// addi r31,r11,3336
	ctx.r31.s64 = ctx.r11.s64 + 3336;
loc_82B5B004:
	// addi r31,r31,-1668
	ctx.r31.s64 = ctx.r31.s64 + -1668;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826131a0
	ctx.lr = 0x82B5B010;
	sub_826131A0(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// bge cr6,0x82b5b004
	if (!ctx.cr6.lt) goto loc_82B5B004;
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

DEFINE_REX_FUNC(sub_82B5C1B8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,-4960(r10)
	REX_STORE_U32(ctx.r10.u32 + -4960, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5C620) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,31728(r10)
	REX_STORE_U32(ctx.r10.u32 + 31728, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5CAB8) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,28928(r10)
	REX_STORE_U32(ctx.r10.u32 + 28928, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5CF68) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-31916
	ctx.r10.s64 = -2091646976;
	// addi r11,r11,-13464
	ctx.r11.s64 = ctx.r11.s64 + -13464;
	// stw r11,-22160(r10)
	REX_STORE_U32(ctx.r10.u32 + -22160, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5D448) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32013
	ctx.r10.s64 = -2098003968;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,7232(r10)
	REX_STORE_U32(ctx.r10.u32 + 7232, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5D980) {
	REX_FUNC_PROLOGUE();
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lis r10,-32011
	ctx.r10.s64 = -2097872896;
	// addi r11,r11,-13404
	ctx.r11.s64 = ctx.r11.s64 + -13404;
	// stw r11,1856(r10)
	REX_STORE_U32(ctx.r10.u32 + 1856, ctx.r11.u32);
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B5DE18) {
	REX_FUNC_PROLOGUE();
	// blr 
	return;
}

DEFINE_REX_FUNC(sub_82B60040) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dfc
	ctx.lr = 0x82B60048;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r4,r11,288
	ctx.r4.s64 = ctx.r11.s64 + 288;
	// addi r3,r11,1024
	ctx.r3.s64 = ctx.r11.s64 + 1024;
	// lwz r10,856(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 856);
	// lhz r31,700(r11)
	ctx.r31.u64 = REX_LOAD_U16(ctx.r11.u32 + 700);
	// rlwinm r9,r10,3,0,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// lwz r8,860(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 860);
	// extsh r31,r31
	ctx.r31.s64 = ctx.r31.s16;
	// lwz r5,688(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 688);
	// rlwinm r29,r9,1,0,30
	ctx.r29.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0xFFFFFFFE;
	// lhz r6,702(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 702);
	// rlwinm r8,r8,3,0,28
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// mullw r9,r31,r9
	ctx.r9.s64 = static_cast<i64>(ctx.r31.s32) * static_cast<i64>(ctx.r9.s32);
	// lis r10,-32071
	ctx.r10.s64 = -2101805056;
	// add r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 + ctx.r8.u64;
	// extsh r6,r6
	ctx.r6.s64 = ctx.r6.s16;
	// addi r7,r10,10456
	ctx.r7.s64 = ctx.r10.s64 + 10456;
	// add r5,r5,r9
	ctx.r5.u64 = ctx.r5.u64 + ctx.r9.u64;
	// addi r10,r4,4
	ctx.r10.s64 = ctx.r4.s64 + 4;
	// rlwinm r31,r8,1,0,30
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 1) & 0xFFFFFFFE;
	// mullw r8,r29,r6
	ctx.r8.s64 = static_cast<i64>(ctx.r29.s32) * static_cast<i64>(ctx.r6.s32);
	// stw r5,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r5.u32);
	// lwz r5,692(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 692);
	// add r9,r5,r9
	ctx.r9.u64 = ctx.r5.u64 + ctx.r9.u64;
	// add r8,r8,r31
	ctx.r8.u64 = ctx.r8.u64 + ctx.r31.u64;
	// rlwinm r6,r6,3,0,28
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// addi r30,r7,4
	ctx.r30.s64 = ctx.r7.s64 + 4;
	// stw r9,8(r10)
	REX_STORE_U32(ctx.r10.u32 + 8, ctx.r9.u32);
	// lwz r9,696(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 696);
	// add r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 + ctx.r8.u64;
	// srawi r8,r8,4
	ctx.xer.ca = (ctx.r8.s32 < 0) & ((ctx.r8.u32 & 0xF) != 0);
	ctx.r8.s64 = ctx.r8.s32 >> 4;
	// addi r5,r9,8
	ctx.r5.s64 = ctx.r9.s64 + 8;
	// stw r9,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r9.u32);
	// rlwinm r9,r8,3,25,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0x78;
	// lwz r8,16(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// stw r5,24(r10)
	REX_STORE_U32(ctx.r10.u32 + 24, ctx.r5.u32);
	// add r8,r6,r8
	ctx.r8.u64 = ctx.r6.u64 + ctx.r8.u64;
	// addi r6,r8,8
	ctx.r6.s64 = ctx.r8.s64 + 8;
	// stw r8,32(r10)
	REX_STORE_U32(ctx.r10.u32 + 32, ctx.r8.u32);
	// stw r6,40(r10)
	REX_STORE_U32(ctx.r10.u32 + 40, ctx.r6.u32);
	// lwz r5,64(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
	// lwzx r6,r9,r30
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r30.u32);
	// lwzx r11,r9,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + ctx.r7.u32);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x82B60100;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82a02e4c
	__restgprlr_29(ctx, base);
	return;
}

