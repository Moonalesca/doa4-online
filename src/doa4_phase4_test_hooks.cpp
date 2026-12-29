// Phase 4's test moves on Kasumi: the hooks (what they do and why: doa4_phase4_test.h).
//
// The steps of moves of type 1 and 2 (jumping attacks), 3 (strikes) and 13 (her teleports) ask the links first. The
// packs are looked after before each step of the two fighters, from the hook on sub_82510EF8 that Alpha-152's balance
// has (doa4_alpha_balance_hooks.cpp), and stand down where it does: a netplay session, a DOA ONLINE room, vanilla.

#include "doa4_phase4_test_hooks.h"

#include <atomic>
#include <cstdint>

#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_guest.h"
#include "doa4_phase4_test.h"
#include "doa4_sdk.h"
#include "doa4_vanilla.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "net/np_session.h"
#include "retail/rpo_costume_gate.h"
#include "rollback/rb_announce.h"

extern "C" {
REX_EXTERN(__imp__sub_823FB900);
REX_EXTERN(__imp__sub_82511C40);
REX_EXTERN(__imp__sub_82512008);
REX_EXTERN(__imp__sub_82513118);
}

namespace doa4::phase4_test {

Test& Global() {
  static Test instance;
  return instance;
}

namespace {

GuestBytes Guest(uint8_t* base) {
  return GuestBytes{[base](uint32_t address) { return base[address]; },
                    [base](uint32_t address, uint8_t value) {
                      DOA4_RB_ANNOUNCE(base + address, 1);
                      base[address] = value;
                    }};
}

// The game's functions, called the way the game's own steps call them. The link register is put back after each.
Calls GameCalls(PPCContext& ctx, uint8_t* base) {
  return Calls{
      [&ctx, base](uint32_t pack) {
        const auto lr = ctx.lr;
        ctx.r3.u64 = pack;
        __imp__sub_823FB900(ctx, base);
        ctx.lr = lr;
      },
      [&ctx, base](uint32_t side, uint32_t move, uint32_t flag) {
        const auto lr = ctx.lr;
        ctx.r3.u64 = move;
        ctx.r4.u64 = side;
        ctx.r5.u64 = flag;
        sub_82504020(ctx, base);
        ctx.lr = lr;
      },
      [&ctx, base](uint32_t side, uint32_t move, uint32_t row) {
        const auto lr = ctx.lr;
        ctx.r3.u64 = side;
        ctx.r4.u64 = move;
        ctx.r5.u64 = row;
        sub_824FD2C0(ctx, base);
        ctx.lr = lr;
      }};
}

// True: a link's move has started in this step.
bool LinkStep(PPCContext& ctx, uint8_t* base) {
  if (!Global().ready()) return false;
  const auto r3 = ctx.r3;
  const uint32_t side = r3.u32 & 0xFF;
  const GuestBytes guest = Guest(base);
  if (Global().Step(guest, GameCalls(ctx, base), side)) {
    REXLOG_INFO("[doa4][PHASE4] player {}: link to move {}", side + 1,
                guest.ReadBe32(kFighters + side * kFighterStride + kMoveOffset) >> 16);
    return true;
  }
  ctx.r3 = r3;
  return false;
}

}  // namespace

void BeforeFightStep(PPCContext& ctx, uint8_t* base) {
  if (!Global().ready()) return;
  const bool online = np::Active() || rpo::gate::InRoom();
  const bool on = rex::cvar::Query<bool>("doa4_phase4_test") && !online && !vanilla::Running();
  static std::atomic<bool> warned{false};
  const GuestBytes guest = Guest(base);
  const Calls calls = GameCalls(ctx, base);
  for (uint32_t side = 0; side < kSides; ++side) {
    switch (Global().StepSide(guest, calls, side, on, online)) {
      case Result::kNothing:
        break;
      case Result::kToTest:
        REXLOG_INFO("[doa4][PHASE4] player {}: Kasumi has Phase 4's test moves", side + 1);
        break;
      case Result::kToGame:
        REXLOG_INFO("[doa4][PHASE4] player {}: Kasumi has her DOA4 moves", side + 1);
        break;
      case Result::kAnimationInUse:
        if (!warned.exchange(true)) {
          REXLOG_WARN("[doa4][PHASE4] an animation number of the test moves is in use; Kasumi keeps her DOA4 moves");
        }
        break;
    }
  }
}

}  // namespace doa4::phase4_test

REX_HOOK_RAW(sub_82511C40) {
  if (!doa4::phase4_test::LinkStep(ctx, base)) __imp__sub_82511C40(ctx, base);
}

REX_HOOK_RAW(sub_82512008) {
  if (!doa4::phase4_test::LinkStep(ctx, base)) __imp__sub_82512008(ctx, base);
}

REX_HOOK_RAW(sub_82513118) {
  if (!doa4::phase4_test::LinkStep(ctx, base)) __imp__sub_82513118(ctx, base);
}
