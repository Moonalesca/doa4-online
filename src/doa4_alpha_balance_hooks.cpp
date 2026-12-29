// Alpha-152's Dimensions balance: the hook (what it does and why: doa4_alpha_balance.h).
//
// sub_82510EF8 steps the two fighters of a fight. It runs only while a fight is on, when the packs of the slots it
// uses are loaded. The balance stands down where both PCs must hold the same moveset (a netplay
// session, a DOA ONLINE room) and with "Vanilla DoA4 content only"; a pack that has it then gets DOA4's values back.

#include <atomic>
#include <cstdint>

#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_alpha_balance.h"
#include "doa4_guest.h"
#include "doa4_phase4_test_hooks.h"
#include "doa4_sdk.h"
#include "doa4_vanilla.h"
#include "net/np_session.h"
#include "retail/rpo_costume_gate.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_82510EF8);
}

REX_HOOK_RAW(sub_82510EF8) {
  namespace ab = doa4::alpha_balance;
  static std::atomic<bool> warned{false};
  const doa4::GuestBytes guest{[base](uint32_t address) { return base[address]; },
                               [base](uint32_t address, uint8_t value) {
                                 DOA4_RB_ANNOUNCE(base + address, 1);
                                 base[address] = value;
                               }};
  const bool on = rex::cvar::Query<bool>("doa4_alpha152_balance") && !doa4::np::Active() &&
                  !doa4::rpo::gate::InRoom() && !doa4::vanilla::Running();
  for (uint32_t side = 0; side < ab::kSides; ++side) {
    switch (ab::StepSide(guest, side, on)) {
      case ab::Result::kNothing:
        break;
      case ab::Result::kToDimensions:
        REXLOG_INFO("[doa4][ALPHA152] balance: player {} has her Dimensions balance (mode {})", side + 1,
                    base[ab::kGameModeAddr]);
        break;
      case ab::Result::kToDoa4:
        REXLOG_INFO("[doa4][ALPHA152] balance: player {} has her DOA4 moveset (mode {})", side + 1,
                    base[ab::kGameModeAddr]);
        break;
      case ab::Result::kUnknownPack:
        if (!warned.exchange(true)) {
          REXLOG_WARN("[doa4][ALPHA152] balance: her moveset file is not the expected one; left as it is");
        }
        break;
    }
  }
  doa4::phase4_test::BeforeFightStep(ctx, base);  // the game's function takes no arguments
  __imp__sub_82510EF8(ctx, base);
}
