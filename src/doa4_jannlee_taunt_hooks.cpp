// Guest hook for base-kit restoration of Jann Lee's CPU-only taunt (move 0x131).
// See doa4_jannlee_taunt.h.

#include <cstdint>

#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_jannlee_taunt.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "retail/rpo_live.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_823FB900);
}

// sub_823FB900 rebases every loaded fighter .bin pack (from anm.afs) in place.
// When the pack is retail janlee.bin, we let the stock rebase finish and then
// point list[26] (F+P+K taunts) and list[27] (Taunt button) at copies in our
// 4 KiB persistent guest buffer that add 88 F+P+K and 8a -> move 0x131 without
// replacing any of his existing taunts. Skipped in Xbox 360 crossplay rooms so
// fighter move tables stay 100% retail vanilla.
REX_HOOK_RAW(sub_823FB900) {
  const uint32_t pack_addr = ctx.r3.u32;
  doa4::GuestBytes guest;
  guest.read = [base](uint32_t addr) { return base[addr]; };
  guest.write = [base](uint32_t addr, uint8_t value) { DOA4_RB_ANNOUNCE(base + addr, 1); base[addr] = value; };

  const bool is_janlee =
      !doa4::rpo::live::CurrentRoomCrossplay() &&
      doa4::jannlee_taunt::GlobalPatcher().ready() &&
      doa4::jannlee_taunt::Patcher::IsRawJannLeePack(guest, pack_addr);

  __imp__sub_823FB900(ctx, base);

  if (is_janlee) {
    const bool ok = doa4::jannlee_taunt::GlobalPatcher().PatchRebasedPack(guest, pack_addr);
    if (ok) {
      REXLOG_INFO(
          "[doa4][JANNLEE] patched rebased janlee.bin at {:#010x} (added 88 F+P+K / 8a -> 0x131)",
          pack_addr);
    } else {
      REXLOG_WARN("[doa4][JANNLEE] failed to patch rebased janlee.bin at {:#010x}", pack_addr);
    }
  }
}
