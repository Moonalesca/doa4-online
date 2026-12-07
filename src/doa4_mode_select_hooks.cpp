// The hooks of PC SETTINGS and QUIT GAME on MODE SELECT (doa4_mode_select.h). The init's copy is in
// doa4_mode_select_copies.cpp (generated); the caption's draw width is in doa4_app_hooks.cpp (the sprite hook).

#include <atomic>
#include <cstdint>
#include <optional>

#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/memory.h>
#include <rex/ppc/context.h>

#include "doa4_mode_select.h"
#include "generated/default/dead_or_alive_4_init.h"
#include "net/np_session.h"

extern "C" {
REX_EXTERN(__imp__sub_8252E058);
REX_EXTERN(__imp__sub_82388170);
}

namespace {

doa4::GuestBytes GuestOf(uint8_t* base) {
  return doa4::GuestBytes{
      [base](uint32_t a) { return *(const uint8_t*)REX_RAW_ADDR(a); },
      [base](uint32_t a, uint8_t v) { *(uint8_t*)REX_RAW_ADDR(a) = v; },
  };
}

}  // namespace

// MODE SELECT's next scene for the chosen mode (r3 = the screen's state, mode at +12): -1 for any mode above 13, which
// changes nothing. For PC SETTINGS and QUIT GAME the same -1, and the app's action, outside an online session and a replay
// (both games of a session run this same confirm; neither opens a menu or closes for the other player's press).
REX_HOOK_RAW(sub_8252E058) {
  using doa4::mode_select::Action;
  const uint32_t mode = REX_LOAD_U32(ctx.r3.u32 + 12);
  const Action action = doa4::mode_select::ActionFor(mode);
  if (action == Action::kNone) {
    __imp__sub_8252E058(ctx, base);
    return;
  }
  ctx.r3.s64 = -1;
  const char* name = action == Action::kQuit ? "QUIT GAME" : "PC SETTINGS";
  if (doa4::np::Active() || doa4::np::Replaying()) {
    static std::atomic<int> s_logged{0};
    if (s_logged.fetch_add(1) < 8) REXLOG_INFO("[doa4][MODE] {} chosen in an online session or a replay: nothing done", name);
    return;
  }
  REXLOG_INFO("[doa4][MODE] {} chosen on MODE SELECT", name);
  doa4::mode_select::Run(action);
}

// The string for an id and a language (r3, r4): the two items' help lines; every other id is the game's.
REX_HOOK_RAW(sub_82388170) {
  const uint32_t id = ctx.r3.u32;
  if (id != doa4::mode_select::kPcHelp && id != doa4::mode_select::kQuitHelp) {
    __imp__sub_82388170(ctx, base);
    return;
  }
  const std::optional<uint32_t> text = doa4::mode_select::HelpString(GuestOf(base), id, ctx.r4.u32);
  if (!text) {
    __imp__sub_82388170(ctx, base);
    return;
  }
  ctx.r3.u64 = *text;
}
