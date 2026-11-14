// The retail online proof's missing game functions (Task 5 rounds 2 and 5; rulings R40, R41, R64, R65, R67). The game
// build only.
//
// Under DOA4_RP=on the game calls addresses in its code section that the recompile never registered: rp5a died at
// 0x8299E8B0 (registered here since rp5b) and rp5e at 0x824B1E50. Round 5's census (np_runs/rp/t5/r5/census.py and
// census_table.txt: the code no registered body covers, against every reference to a code address in the image)
// found 18 such functions that something refers to; they are all registered here, in rp_gap_list.h's order. The
// census's other code pieces (58 lone return words after an unconditional exit and the fall-through of
// sub_82A04560) are referred to by nothing and stay out.
//
// Every body below is the code generator's own translation, copied line for line by np_runs/rp/t5/r5/gen_gap.py from
// a scratch regeneration outside the tree with one sized hint per member (r5/regen/hint; its control and its
// comparison with the tree: r5/cmp_control.txt, r5/cmp_hint.txt), and checked word by word against the image
// (r5/check_bodies.txt). Only the function's name (rp_sub_X for sub_X) and the diagnostics line after the prologue
// differ from the generator's text. generated/ and hints.toml are not changed by this file, and every function next
// to a member keeps its own entry and body. Registered with the dispatcher by RegisterGap, from Install, only under
// DOA4_RP=on; under `log` and unset the addresses stay unregistered, as in the base build.
//
// Log lines (game.log, under `on`): one per member, "[doa4][RP] function 0x<addr> registered: yes" (or "already
// registered: left as it is", or "registered: no (SetFunction refused)"), then "[doa4][RP] functions registered: <n>
// of 18"; with no dispatcher one line "[doa4][RP] functions not registered: no dispatcher (18 listed)". Under --diag
// (live_calls.log): each member's first kGapEntryLines entries as "diag enter sub_<addr> r3=@.. r4=@.. lr=..", and
// "diag gap entries: sub_<addr>=<n> ..." (members entered at least once) whenever the counts changed since the last
// such line, written by rp::FlushLog: every 600 frames and when the session ends.
#include "rp_live.h"
#include "rp_gap_list.h"

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <string>

#include <fmt/format.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/function_dispatcher.h>
#include <rex/system/kernel_state.h>

#include "generated/default/dead_or_alive_4_init.h"

namespace {

using doa4::rp::live::kGapAddresses;
constexpr size_t kGapCount = kGapAddresses.size();

std::array<std::atomic<uint32_t>, kGapCount> g_entries{};  // entries per member, counted under --diag only

// The diagnostics line of a member's entry: the first kGapEntryLines entries are logged, every entry is counted.
void Entered(size_t index, const char* name, const PPCContext& ctx) {
  if (!doa4::rp::live::DiagOn()) return;
  const uint32_t n = g_entries[index].fetch_add(1, std::memory_order_relaxed) + 1;
  if (n <= doa4::rp::live::kGapEntryLines) doa4::rp::live::Entry(name, ctx.r3.u32, ctx.r4.u32, uint32_t(ctx.lr));
}

// 0x82406520, 0xC bytes: r3 = r4 = 0, tail call sub_82791CC0 (its address is an argument of sub_82406458)
REX_FUNC(rp_sub_82406520) {
	REX_FUNC_PROLOGUE();
	Entered(0, "sub_82406520", ctx);
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x82791cc0
	sub_82791CC0(ctx, base);
	return;
}

// 0x82450C88, 0x18 bytes: r3 = *r3; non-zero: tail call sub_82450CA0; zero: return 0x80004003 (chosen by sub_8244FA70)
REX_FUNC(rp_sub_82450C88) {
	REX_FUNC_PROLOGUE();
	Entered(1, "sub_82450C88", ctx);
	// lwz r3,0(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x82450ca0
	if (!ctx.cr6.eq) {
		sub_82450CA0(ctx, base);
		return;
	}
	// lis r3,-32768
	ctx.r3.s64 = -2147483648;
	// ori r3,r3,16387
	ctx.r3.u64 = ctx.r3.u64 | 16387;
	// blr 
	return;
}

// 0x824B1E40, 0x10 bytes: calls vtable slot 1 of r3 (the per-child adapter of sub_824A6108, screen vtable slot 1)
REX_FUNC(rp_sub_824B1E40) {
	REX_FUNC_PROLOGUE();
	Entered(2, "sub_824B1E40", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,4(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 4);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x824B1E50, 0x10 bytes: calls vtable slot 2 of r3 (the per-child adapter of sub_824A6158, screen vtable slot 2): rp5e's FATAL
REX_FUNC(rp_sub_824B1E50) {
	REX_FUNC_PROLOGUE();
	Entered(3, "sub_824B1E50", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,8(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 8);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x827F45F0, 0x10 bytes: calls a vtable slot (+600..+644) of r3 (its address is an argument of sub_827FD328)
REX_FUNC(rp_sub_827F45F0) {
	REX_FUNC_PROLOGUE();
	Entered(4, "sub_827F45F0", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,620(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 620);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x827F4600, 0x10 bytes: calls a vtable slot (+600..+644) of r3 (its address is an argument of sub_827FD328)
REX_FUNC(rp_sub_827F4600) {
	REX_FUNC_PROLOGUE();
	Entered(5, "sub_827F4600", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,624(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 624);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x827F4610, 0x10 bytes: calls a vtable slot (+600..+644) of r3 (its address is an argument of sub_827FD328)
REX_FUNC(rp_sub_827F4610) {
	REX_FUNC_PROLOGUE();
	Entered(6, "sub_827F4610", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,628(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 628);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x827F4620, 0x10 bytes: calls a vtable slot (+600..+644) of r3 (its address is an argument of sub_827FD328)
REX_FUNC(rp_sub_827F4620) {
	REX_FUNC_PROLOGUE();
	Entered(7, "sub_827F4620", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,600(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 600);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x827F4630, 0x10 bytes: calls a vtable slot (+600..+644) of r3 (its address is an argument of sub_827FD328)
REX_FUNC(rp_sub_827F4630) {
	REX_FUNC_PROLOGUE();
	Entered(8, "sub_827F4630", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,632(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 632);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x827F4640, 0x10 bytes: calls a vtable slot (+600..+644) of r3 (its address is an argument of sub_827FD328)
REX_FUNC(rp_sub_827F4640) {
	REX_FUNC_PROLOGUE();
	Entered(9, "sub_827F4640", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,636(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 636);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x827F4650, 0x10 bytes: calls a vtable slot (+600..+644) of r3 (its address is an argument of sub_827FD328)
REX_FUNC(rp_sub_827F4650) {
	REX_FUNC_PROLOGUE();
	Entered(10, "sub_827F4650", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,608(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 608);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x827F4660, 0x10 bytes: calls a vtable slot (+600..+644) of r3 (its address is an argument of sub_827FD328)
REX_FUNC(rp_sub_827F4660) {
	REX_FUNC_PROLOGUE();
	Entered(11, "sub_827F4660", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,640(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 640);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x827F4670, 0x10 bytes: calls a vtable slot (+600..+644) of r3 (its address is an argument of sub_827FD328)
REX_FUNC(rp_sub_827F4670) {
	REX_FUNC_PROLOGUE();
	Entered(12, "sub_827F4670", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,612(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 612);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x827F4680, 0x10 bytes: calls a vtable slot (+600..+644) of r3 (its address is an argument of sub_827FD328)
REX_FUNC(rp_sub_827F4680) {
	REX_FUNC_PROLOGUE();
	Entered(13, "sub_827F4680", ctx);
	// lwz r12,0(r3)
	ctx.r12.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,644(r12)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r12.u32 + 644);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctr 
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

// 0x8287D928, 0x10 bytes: VMX: one constant vector, tail call sub_8287D758 (a variant the selector sub_8287E478 returns)
REX_FUNC(rp_sub_8287D928) {
	REX_FUNC_PROLOGUE();
	Entered(14, "sub_8287D928", ctx);
	uint32_t ea{};
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r11,r11,20384
	ctx.r11.s64 = ctx.r11.s64 + 20384;
	// lvx128 v1,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// b 0x8287d758
	sub_8287D758(ctx, base);
	return;
}

// 0x8287D938, 0x78 bytes: VMX straight-line routine, 30 instructions, one return (a variant the selector sub_8287E478 returns)
REX_FUNC(rp_sub_8287D938) {
	REX_FUNC_PROLOGUE();
	Entered(15, "sub_8287D938", ctx);
	PPCRegister temp{};
	PPCVRegister vTemp{};
	uint32_t ea{};
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// vspltisw v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r4,16
	ctx.r10.s64 = ctx.r4.s64 + 16;
	// vupkd3d128 v12,v12,4
	temp.f32 = 3.0f;
	temp.s32 += ctx.v12.s16[1];
	vTemp.f32[3] = temp.f32;
	temp.f32 = 3.0f;
	temp.s32 += ctx.v12.s16[0];
	vTemp.f32[2] = temp.f32;
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v12 = vTemp;
	// stw r11,-16(r1)
	REX_STORE_U32(ctx.r1.u32 + -16, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,-12(r1)
	REX_STORE_U32(ctx.r1.u32 + -12, ctx.r11.u32);
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r11,r11,20384
	ctx.r11.s64 = ctx.r11.s64 + 20384;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r11,r11,20544
	ctx.r11.s64 = ctx.r11.s64 + 20544;
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r11,r11,20288
	ctx.r11.s64 = ctx.r11.s64 + 20288;
	// lvx128 v7,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// lvx128 v11,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// vperm v0,v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, rex::ppc::simde_mm_perm_epi8_(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// addi r11,r11,20272
	ctx.r11.s64 = ctx.r11.s64 + 20272;
	// vcfux v11,v0,0
	ctx.fpscr.enableFlushMode();
	simde_mm_store_ps(ctx.v11.f32, rex::ppc::simde_mm_cvtepu32_ps_(simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vspltw v0,v12,3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x0));
	// vmulfp128 v13,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vperm v12,v13,v0,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, rex::ppc::simde_mm_perm_epi8_(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v7.u8)));
	// stvx v12,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v7,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// vperm v0,v13,v0,v7
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, rex::ppc::simde_mm_perm_epi8_(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)ctx.v7.u8)));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

// 0x8290C4D0, 0x18 bytes: *(r3+16)+356 == 0 ? tail call sub_8290C4E8 : return *(r3+4) (held in .rdata 0x8202AB6C)
REX_FUNC(rp_sub_8290C4D0) {
	REX_FUNC_PROLOGUE();
	Entered(16, "sub_8290C4D0", ctx);
	// lwz r11,16(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
	// lbz r11,356(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 356);
	// cmplwi r11,0
	ctx.cr0.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq 0x8290c4e8
	if (ctx.cr0.eq) {
		sub_8290C4E8(ctx, base);
		return;
	}
	// lwz r3,4(r3)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
	// blr 
	return;
}

// 0x8299E8B0, 0x10 bytes: r5 low byte != 0 ? tail call sub_8299E8C0 : r5 = r6, tail call sub_8299E828 (rp5a's FATAL; rp_gap since rp5b)
REX_FUNC(rp_sub_8299E8B0) {
	REX_FUNC_PROLOGUE();
	Entered(17, "sub_8299E8B0", ctx);
	// clrlwi. r11,r5,24
	ctx.r11.u64 = ctx.r5.u32 & 0xFF;
	ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// bne 0x8299e8c0
	if (!ctx.cr0.eq) {
		sub_8299E8C0(ctx, base);
		return;
	}
	// mr r5,r6
	ctx.r5.u64 = ctx.r6.u64;
	// b 0x8299e828
	sub_8299E828(ctx, base);
	return;
}

struct Gap {
  uint32_t address;
  PPCFunc* function;
};

constexpr std::array<Gap, kGapCount> kGaps = {{
    {0x82406520, rp_sub_82406520},
    {0x82450C88, rp_sub_82450C88},
    {0x824B1E40, rp_sub_824B1E40},
    {0x824B1E50, rp_sub_824B1E50},
    {0x827F45F0, rp_sub_827F45F0},
    {0x827F4600, rp_sub_827F4600},
    {0x827F4610, rp_sub_827F4610},
    {0x827F4620, rp_sub_827F4620},
    {0x827F4630, rp_sub_827F4630},
    {0x827F4640, rp_sub_827F4640},
    {0x827F4650, rp_sub_827F4650},
    {0x827F4660, rp_sub_827F4660},
    {0x827F4670, rp_sub_827F4670},
    {0x827F4680, rp_sub_827F4680},
    {0x8287D928, rp_sub_8287D928},
    {0x8287D938, rp_sub_8287D938},
    {0x8290C4D0, rp_sub_8290C4D0},
    {0x8299E8B0, rp_sub_8299E8B0},
}};

constexpr bool SameAddresses() {
  for (size_t i = 0; i < kGapCount; ++i) {
    if (kGaps[i].address != kGapAddresses[i]) return false;
  }
  return true;
}
static_assert(SameAddresses(), "rp_gap.cpp's table and rp_gap_list.h must hold the same addresses in the same order");

}  // namespace

namespace doa4::rp::live {

void RegisterGap() {
  auto* ks = rex::system::kernel_state();
  auto* dispatcher = ks ? ks->function_dispatcher() : nullptr;
  if (!dispatcher) {
    REXLOG_INFO("[doa4][RP] functions not registered: no dispatcher ({} listed)", kGapCount);
    return;
  }
  size_t registered = 0;
  for (const Gap& g : kGaps) {
    if (dispatcher->GetFunction(g.address)) {  // never expected: the generated code would then hold it
      REXLOG_INFO("[doa4][RP] function 0x{:08X} already registered: left as it is", g.address);
      continue;
    }
    const bool ok = dispatcher->SetFunction(g.address, g.function);
    if (ok) ++registered;
    REXLOG_INFO("[doa4][RP] function 0x{:08X} registered: {}", g.address, ok ? "yes" : "no (SetFunction refused)");
  }
  REXLOG_INFO("[doa4][RP] functions registered: {} of {}", registered, kGapCount);
}

void GapCounts() {
  if (!DiagOn()) return;
  static std::mutex mu;
  static std::array<uint32_t, kGapCount> printed{};
  std::string line;
  bool changed = false;
  {
    std::lock_guard<std::mutex> lock(mu);
    for (size_t i = 0; i < kGapCount; ++i) {
      const uint32_t n = g_entries[i].load(std::memory_order_relaxed);
      if (n != printed[i]) changed = true;
      printed[i] = n;
      if (n) line += fmt::format(" sub_{:08X}={}", kGapAddresses[i], n);
    }
  }
  if (changed) rp::LogLine("diag gap entries:" + line);
}

}  // namespace doa4::rp::live
