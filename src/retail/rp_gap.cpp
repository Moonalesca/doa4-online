// The retail online proof's one missing game function (Task 5 round 2, rulings R40, R41: route B). The game build only.
//
// Under DOA4_RP=on the boot takes the "user 0 signed in to Live" path and calls guest 0x8299E8B0, which the recompile
// never registered (hints.toml: "Left out: ... 0x8299E8B0 (codegen merged the registered function after it ... into the
// new entry)"; build rp5a died there at f=3). The game's 16 bytes there:
//   0x8299E8B0  54AB063F  clrlwi. r11,r5,24
//   0x8299E8B4  4082000C  bne     0x8299E8C0   (sub_8299E8C0: r3 = 0x80070057, return)
//   0x8299E8B8  7CC53378  mr      r5,r6
//   0x8299E8BC  4BFFFF6C  b       0x8299E828   (sub_8299E828: builds a 48-byte object, vtable 0x82B8E5F8)
// Both exits are registered functions, so the function ends at 0x8299E8C0 and both branches are tail calls. Its only
// pointer in the image is the word at 0x8203CA6C (the pair {0x8299DFA0, 0x8299E8B0}, copied to 0x833FF208 by the static
// initialiser sub_82A393A8 and handed on by sub_82450950 to sub_8299E390).
//
// The body below is the code generator's own translation of those four instructions: a scratch regeneration with
// `0x8299E8B0 = { size = 0x10 }` added to hints.toml (np_runs/rp/t5/r2/cmp_hint.txt, "added body sub_8299E8B0"), after
// which generated/ and hints.toml were restored to the commit. generated/ is not changed by this file; sub_8299E8C0 and
// sub_8299E828 keep their own entries and bodies. Registered with the dispatcher by RegisterGap, from Install, only under
// DOA4_RP=on; under `log` and unset the address stays unregistered, as in the base build.
#include "rp_live.h"

#include <cstdint>

#include <rex/logging.h>
#include <rex/ppc/context.h>
#include <rex/system/function_dispatcher.h>
#include <rex/system/kernel_state.h>

#include "generated/default/dead_or_alive_4_init.h"

namespace {

constexpr uint32_t kGapAddress = 0x8299E8B0;

REX_FUNC(rp_sub_8299E8B0) {
  REX_FUNC_PROLOGUE();
  if (doa4::rp::live::DiagOn()) doa4::rp::live::Entry("sub_8299E8B0", ctx.r3.u32, ctx.r4.u32, uint32_t(ctx.lr));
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

}  // namespace

namespace doa4::rp::live {

void RegisterGap() {
  auto* ks = rex::system::kernel_state();
  auto* dispatcher = ks ? ks->function_dispatcher() : nullptr;
  if (!dispatcher) {
    REXLOG_INFO("[doa4][RP] function 0x{:08X} not registered: no dispatcher", kGapAddress);
    return;
  }
  if (dispatcher->GetFunction(kGapAddress)) {  // never expected: the generated code would then hold it
    REXLOG_INFO("[doa4][RP] function 0x{:08X} already registered: left as it is", kGapAddress);
    return;
  }
  const bool ok = dispatcher->SetFunction(kGapAddress, rp_sub_8299E8B0);
  REXLOG_INFO("[doa4][RP] function 0x{:08X} registered: {}", kGapAddress, ok ? "yes" : "no (SetFunction refused)");
}

}  // namespace doa4::rp::live
