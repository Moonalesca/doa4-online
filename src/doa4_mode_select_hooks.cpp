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
#include "doa4_pc_settings.h"
#include "generated/default/dead_or_alive_4_init.h"
#include "net/np_session.h"

extern "C" {
REX_EXTERN(__imp__sub_8252E058);
REX_EXTERN(__imp__sub_8252F680);
REX_EXTERN(__imp__sub_82388170);
}

namespace {

doa4::GuestBytes GuestOf(uint8_t* base) {
  return doa4::GuestBytes{
      [base](uint32_t a) { return *(const uint8_t*)REX_RAW_ADDR(a); },
      [base](uint32_t a, uint8_t v) { *(uint8_t*)REX_RAW_ADDR(a) = v; },
  };
}

// The game's sound `id` at full volume (sub_82543010(id, f1 = 1.0), as MODE SELECT's own confirm).
void PlaySound(PPCContext& __restrict ctx, uint8_t* base, uint32_t id) {
  ctx.r3.u64 = id;
  ctx.f1.f64 = 1.0;
  sub_82543010(ctx, base);
}

// Opens the quit prompt: the legend "(A) Yes (B) No" in the window's own buffer, then the message window (type 3) with the
// question of the game's string 0x23 in the game's language.
void OpenQuitPrompt(PPCContext& __restrict ctx, uint8_t* base) {
  namespace ms = doa4::mode_select;
  ctx.r3.u64 = 0;
  ctx.r4.u64 = ms::kButtonA;
  ctx.r5.u64 = ms::kYesText;
  ctx.r6.u64 = ms::kButtonB;
  ctx.r7.u64 = ms::kNoText;
  sub_823B2CD0(ctx, base);
  const uint32_t legend = ctx.r3.u32;
  ctx.r3.u64 = ms::kQuitPromptText;
  ctx.r4.u64 = 255;
  sub_82388170(ctx, base);  // through the help hook, which passes the game's ids on
  const uint32_t text = ms::QuestionOf(GuestOf(base), ctx.r3.u32);
  ctx.r3.u64 = ms::kPromptType;
  ctx.r4.u64 = ms::kPromptPriority;
  ctx.r5.u64 = text;
  ctx.r6.u64 = legend;
  ctx.r7.u64 = 0;
  sub_823B26D8(ctx, base);
  ms::OpenPrompt();
}

void CloseQuitPrompt(PPCContext& __restrict ctx, uint8_t* base) {
  ctx.r3.u64 = 0;
  sub_823B29B8(ctx, base);
}

}  // namespace

// MODE SELECT's next scene for the chosen mode (r3 = the screen's state, mode at +12): -1 for any mode above 13, which
// changes nothing. For PC SETTINGS and QUIT GAME the same -1, outside an online session and a replay (both games of a session
// run this same confirm; neither opens a menu or closes for the other player's press): PC SETTINGS opens OPTIONS on its PC
// SETTINGS page (scene 6, doa4_pc_settings.h; the Esc menu when that page is not installed), QUIT GAME opens the quit
// prompt (doa4_mode_select.h).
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
  if (action == Action::kQuit) {
    if (!doa4::mode_select::PromptOpen()) {
      const uint64_t lr = ctx.lr;
      OpenQuitPrompt(ctx, base);
      ctx.lr = lr;
    }
    ctx.r3.s64 = -1;
    return;
  }
  if (doa4::pc_settings::Installed()) {
    // The game's OPTIONS screen, as SETTINGS opens it, on its PC SETTINGS page (doa4_pc_settings.h).
    doa4::pc_settings::Enter();
    ctx.r3.u64 = doa4::pc_settings::kOptionsScene;
    return;
  }
  doa4::mode_select::Run(action);  // no page: the Esc menu
}

// MODE SELECT's input for one pad slot (r5 = 0..3, called for each slot once a frame until one returns non-zero). While the
// quit prompt is up: 0 for every slot (the carousel stays where it is), and on slot 0's call the prompt reads the pads.
// Yes closes the window and asks the app to close the game; No closes the window and MODE SELECT goes on.
REX_HOOK_RAW(sub_8252F680) {
  namespace ms = doa4::mode_select;
  if (!ms::PromptOpen()) {
    __imp__sub_8252F680(ctx, base);
    return;
  }
  if (ctx.r5.u32 == 0) {
    const ms::Answer answer = ms::Poll(GuestOf(base));
    if (answer != ms::Answer::kNone) {
      const uint64_t lr = ctx.lr;
      PlaySound(ctx, base, answer == ms::Answer::kYes ? ms::kYesSound : ms::kNoSound);
      CloseQuitPrompt(ctx, base);
      ctx.lr = lr;
      if (answer == ms::Answer::kYes) {
        REXLOG_INFO("[doa4][MODE] QUIT GAME: Yes");
        ms::Run(ms::Action::kQuit);
      } else {
        REXLOG_INFO("[doa4][MODE] QUIT GAME: No");
      }
    }
  }
  ctx.r3.u64 = 0;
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
