// Guest hooks for two-way ESC <-> in-game Options Age synchronization. See doa4_age_sync.h.
//
// sub_8251E1C8 is DOA4's Options page 13 step handler (System Voice + Age), which reads and writes
// *(u8*)(*(u32*)0x83035CC8 + 0x1F) in range 13..99 (Reset Defaults writes 17). After each call offline,
// NoteOptionsAge checks whether the byte moved away from the baseline and queues a UI-thread save.
// OnFrame runs every frame before np::OnFrame to align on profile load/save load and apply live ESC edits.

#include "doa4_age_sync.h"

#include <cstdint>
#include <optional>

#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_sdk.h"
#include "generated/default/dead_or_alive_4_funcs.h"

#include "doa4_guest.h"
#include "net/np_session.h"

REXCVAR_DECLARE(bool, doa4_bust_age_on);
REXCVAR_DECLARE(int32_t, doa4_bust_age);

extern "C" {
REX_EXTERN(__imp__sub_8251E1C8);
}

namespace doa4::age_sync {
namespace {

GuestBytes Guest(uint8_t* base) {
  return GuestBytes{[base](uint32_t a) { return base[a]; }, [base](uint32_t a, uint8_t v) { base[a] = v; }};
}

bool SessionActive() {
  static const bool offline_stand_in = np::TestSwitch("DOA4_EXTRAS_REQUEST") != nullptr;
  return np::Online() || np::Replaying() || (np::Active() && !offline_stand_in);
}

}  // namespace

void OnFrame(uint8_t* base) {
  if (!base) return;
  const bool session_active = SessionActive();
  const bool esc_on = REXCVAR_GET(doa4_bust_age_on);
  const int esc_raw = REXCVAR_GET(doa4_bust_age);
  const FrameStep step = GlobalState().ApplyFrame(Guest(base), session_active, esc_on, esc_raw);
  if (step.load == LoadOutcome::kPushedEscToGame && step.wrote_game_age) {
    REXLOG_INFO("[doa4][AGE] profile load: pushed ESC age {} -> in-game age {}", esc_raw, *step.wrote_game_age);
  } else if (step.load == LoadOutcome::kAdoptedGameToEsc && step.adopted_age) {
    REXLOG_INFO("[doa4][AGE] profile load: adopted saved in-game age {} -> ESC", *step.adopted_age);
  } else if (step.load == LoadOutcome::kAlignedDefaultToGame && step.wrote_game_age) {
    REXLOG_INFO("[doa4][AGE] profile load: aligned in-game age -> {}", *step.wrote_game_age);
  } else if (step.wrote_game_age) {
    REXLOG_INFO("[doa4][AGE] live ESC age -> in-game age {}", *step.wrote_game_age);
  }
}

}  // namespace doa4::age_sync

REX_HOOK_RAW(sub_8251E1C8) {
  __imp__sub_8251E1C8(ctx, base);
  if (doa4::np::Online() || doa4::np::Replaying()) return;
  const doa4::GuestBytes g{[base](uint32_t a) { return base[a]; }, [base](uint32_t a, uint8_t v) { base[a] = v; }};
  if (const std::optional<uint8_t> noted = doa4::age_sync::GlobalState().NoteOptionsAge(g, false)) {
    REXLOG_INFO("[doa4][AGE] in-game Options age changed -> {} (queued for ESC)", *noted);
  }
}
