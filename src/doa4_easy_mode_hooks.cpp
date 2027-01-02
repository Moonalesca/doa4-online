// Guest hooks for Offline Easy Mode (Team Battle AI level clamp & Story/Time Attack unlocks).
// See doa4_easy_mode.h.

#include <cstdint>

#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_easy_mode.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "net/np_session.h"

extern "C" {
REX_EXTERN(__imp__sub_823F6678);
REX_EXTERN(__imp__sub_82407FB8);
REX_EXTERN(__imp__sub_82408198);
REX_EXTERN(__imp__sub_824083F0);
REX_EXTERN(__imp__sub_82408F60);
}

namespace {

doa4::GuestBytes MakeGuestBytes(uint8_t* base) {
  doa4::GuestBytes guest;
  guest.read = [base](uint32_t addr) { return base[addr]; };
  guest.write = [base](uint32_t addr, uint8_t value) { base[addr] = value; };
  return guest;
}

}  // namespace

// Team Battle round start: clamp offline Easy AI level (0..2).
REX_HOOK_RAW(sub_823F6678) {
  __imp__sub_823F6678(ctx, base);
  if (doa4::np::Active()) return;
  doa4::easy_mode::ClampTeamBattleEasyDifficulty(MakeGuestBytes(base));
}

// Fight result achievements & unlocks: record Story/Time Attack clear flags
// before __imp__sub_82407FB8 runs (so Helena/Tengu checks see the new flag,
// and nothing is mutated across sub_82407FB8's fiber-yield wait loop).
REX_HOOK_RAW(sub_82407FB8) {
  if (!doa4::np::Active()) {
    doa4::easy_mode::RecordEasyClearFlag(MakeGuestBytes(base), ctx.r3.u8);
  }
  __imp__sub_82407FB8(ctx, base);
}

// Synchronous Story/Time Attack costume unlock check (no fiber yields).
REX_HOOK_RAW(sub_82408198) {
  if (doa4::np::Active()) {
    __imp__sub_82408198(ctx, base);
    return;
  }
  doa4::easy_mode::ScopedUnlockBypass bypass(MakeGuestBytes(base), true);
  __imp__sub_82408198(ctx, base);
}

// Synchronous Story/Time Attack character unlock check (no fiber yields).
REX_HOOK_RAW(sub_824083F0) {
  if (doa4::np::Active()) {
    __imp__sub_824083F0(ctx, base);
    return;
  }
  doa4::easy_mode::ScopedUnlockBypass bypass(MakeGuestBytes(base), false);
  __imp__sub_824083F0(ctx, base);
}

// Achievement eligibility check (ach_IsAchievementEarned): block Time Attack
// (0x09..0x0E) and Survival (0x0F..0x16) medal/win achievements on offline Easy
// while keeping Story clears (0x06/0x07), All Costumes (0x08), Collect All
// Survival Items (0x17), and character/playtime achievements unaffected.
REX_HOOK_RAW(sub_82408F60) {
  if (!doa4::np::Active() &&
      doa4::easy_mode::ShouldBlockAchievementOnEasy(MakeGuestBytes(base), ctx.r4.u32)) {
    ctx.r3.u64 = 0u;
    return;
  }
  __imp__sub_82408F60(ctx, base);
}
