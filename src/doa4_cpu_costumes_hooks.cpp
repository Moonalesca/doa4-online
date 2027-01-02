// Guest hooks for offline CPU random costumes in Time Attack (Single & Tag), Survival (Single & Tag),
// and Story Mode (gated by Extras -> doa4_story_random_cpu_costumes).
// Pure selection logic lives in src/doa4_cpu_costumes.h (host-tested in tests/host/cpu_costumes_host_test.cpp).
//
// Hook sites:
//   sub_823F4688(r3 = cpu_charId) -> r3 = model   Survival (Single & Tag) per-opponent costume pick
//   sub_823F5648()                                 Time Attack Single (8 opponents -> 0x830AD034[0..7])
//   sub_823F22A0()                                 Story Mode (mode 3) & Story-table Time Attack (mode 4 -> sub_823F5ED0)
//   sub_823F5D50()                                 Time Attack Tag: invoked via OnAfterTimeAttackTagSetup from the
//                                                  existing hook in src/doa4_ta_tag_all_hooks.cpp.

#include "doa4_cpu_costumes_hooks.h"

#include <cstdint>

#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_costume_filter.h"
#include "doa4_cpu_costumes.h"
#include "doa4_guest.h"
#include "doa4_sdk.h"
#include "doa4_suits_hooks.h"
#include "doa4_vanilla.h"
#include "net/np_session.h"
#include "retail/rpo_costume_gate.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_823F4688);
REX_EXTERN(__imp__sub_823F5648);
REX_EXTERN(__imp__sub_823F22A0);
}

namespace {

namespace cc = doa4::cpu_costumes;

doa4::GuestBytes Guest(uint8_t* base) {
  return doa4::GuestBytes{[base](uint32_t address) { return base[address]; },
                          [base](uint32_t address, uint8_t value) {
                            DOA4_RB_ANNOUNCE(base + address, 1);
                            base[address] = value;
                          }};
}

bool IsDoax2Costume(uint8_t character, uint8_t costume) {
  return doa4::costume_filter::LiveCatalogSnapshot()->OwnerOf(int(character), costume) ==
         doa4::costume_filter::Category::kDoax2;
}

}  // namespace

namespace doa4::cpu_costumes {

void OnAfterTimeAttackTagSetup(uint8_t* base) {
  if (!ShouldRandomize(Mode::kTimeAttack, doa4::np::Active(), doa4::vanilla::Running(), false)) return;
  const uint32_t n = RandomizeTimeAttackTag(Guest(base), doa4::suits::InstalledGuardState(),
                                            doa4::rpo::gate::HostDraw31, &IsDoax2Costume);
  REXLOG_INFO("[doa4][CPU-COSTUMES] Time Attack Tag: randomized {} opponent costumes", n);
}

}  // namespace doa4::cpu_costumes

// Survival (Single & Tag): sub_823F4688(r3 = cpu_charId) -> r3 = model.
REX_HOOK_RAW(sub_823F4688) {
  const uint8_t cpu_char = static_cast<uint8_t>(ctx.r3.u32 & 0xFFu);
  const uint32_t caller_lr = static_cast<uint32_t>(ctx.lr);
  __imp__sub_823F4688(ctx, base);
  if (!cc::ShouldRandomize(cc::Mode::kSurvival, doa4::np::Active(), doa4::vanilla::Running(), false)) return;
  const uint8_t orig_model = static_cast<uint8_t>(ctx.r3.u32 & 0xFFu);
  const bool reuse_preloaded = (caller_lr == cc::kSurvivalSingleReloadCallerLr);
  const uint8_t picked = cc::RandomizeSurvivalPick(Guest(base), cpu_char, orig_model,
                                                   doa4::suits::InstalledGuardState(), doa4::rpo::gate::HostDraw31,
                                                   &IsDoax2Costume, reuse_preloaded);
  ctx.r3.u64 = picked;
}

// Time Attack Single: sub_823F5648() populates 0x830AD034[0..7].
REX_HOOK_RAW(sub_823F5648) {
  __imp__sub_823F5648(ctx, base);
  if (!cc::ShouldRandomize(cc::Mode::kTimeAttack, doa4::np::Active(), doa4::vanilla::Running(), false)) return;
  const uint32_t n = cc::RandomizeTimeAttackSingle(Guest(base), doa4::suits::InstalledGuardState(),
                                                   doa4::rpo::gate::HostDraw31, &IsDoax2Costume);
  REXLOG_INFO("[doa4][CPU-COSTUMES] Time Attack Single: randomized {} opponent costumes", n);
}

// Story Mode (mode == 3) & Story-table Time Attack (mode == 4 -> sub_823F5ED0).
REX_HOOK_RAW(sub_823F22A0) {
  __imp__sub_823F22A0(ctx, base);
  const cc::Mode mode = cc::ModeFromByte(base[cc::kGameModeAddr]);
  const bool story_on = rex::cvar::Query<bool>("doa4_story_random_cpu_costumes");
  if (!cc::ShouldRandomize(mode, doa4::np::Active(), doa4::vanilla::Running(), story_on)) return;
  const uint32_t n = cc::RandomizeStoryOrStoryTa(Guest(base), mode, doa4::suits::InstalledGuardState(),
                                                 doa4::rpo::gate::HostDraw31, &IsDoax2Costume);
  REXLOG_INFO("[doa4][CPU-COSTUMES] {}: randomized {} opponent costumes",
              mode == cc::Mode::kStory ? "Story Mode" : "Time Attack", n);
}
