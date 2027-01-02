// Guest hook for Savannah Safari (Stage 0x18, Variant 2) stampede camera shake (sub_826BFF40).
// See doa4_safari_stampede_shake.h for the exact geometry bug analysis (A.z = -24.825 vs SEG[93]
// -34.825, inverted dx/dz half-plane slope, and unclamped infinite line in sub_826C3F28).

#include <bit>
#include <cstdint>

#include <rex/memory.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>

#include "doa4_safari_stampede_shake.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "rollback/rb_announce.h"

REX_EXTERN(sub_82568B50);
REX_EXTERN(sub_8231EC78);

namespace {

namespace ss = doa4::safari_stampede_shake;

float ReadBeFloat(const uint8_t* base, uint32_t addr) noexcept {
  return std::bit_cast<float>(rex::memory::load_and_swap<uint32_t>(base + addr));
}

}  // namespace

REX_HOOK_RAW(sub_826BFF40) {
  const uint32_t cooldown = rex::memory::load_and_swap<uint32_t>(base + ss::kReactionCooldownAddr);
  const bool stage_paused = base[ss::kStagePausedAddr] != 0u;
  const ss::StepDecision decision = ss::StepCooldown(cooldown, stage_paused);

  if (decision.write_cooldown) {
    DOA4_RB_ANNOUNCE(base + ss::kReactionCooldownAddr, 4u);
    rex::memory::store_and_swap<uint32_t>(base + ss::kReactionCooldownAddr, decision.next_cooldown);
  }
  if (!decision.query_phase_five) {
    return;
  }

  const PPCContext saved_ctx = ctx;
  const uint32_t host_csr = ctx.fpscr.GetCSR();

  sub_82568B50(ctx, base);
  const bool is_phase_five = (ctx.r3.s32 != 0);

  ctx = saved_ctx;
  ctx.fpscr.SetCSR(host_csr);
  if (is_phase_five) {
    return;
  }

  const float eye_x = ReadBeFloat(base, ss::kActiveEyeXAddr);
  const float eye_y = ReadBeFloat(base, ss::kActiveEyeYAddr);
  const float eye_z = ReadBeFloat(base, ss::kActiveEyeZAddr);
  const int32_t active_view = static_cast<int32_t>(static_cast<int8_t>(base[ss::kActiveViewAddr]));
  const int32_t pattern = ss::ComputeStampedeShakePattern(eye_x, eye_y, eye_z);

  ctx.r3.s64 = active_view;
  ctx.r4.s64 = pattern;
  sub_8231EC78(ctx, base);

  ctx = saved_ctx;
  ctx.fpscr.SetCSR(host_csr);
}
