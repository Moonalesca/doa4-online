// Phase 4's test moves on Kasumi: what the hook on the fighters' step (doa4_alpha_balance_hooks.cpp) calls first.
#pragma once

#include <cstdint>

#include <rex/ppc/context.h>

namespace doa4::phase4_test {

void BeforeFightStep(PPCContext& ctx, uint8_t* base);

}  // namespace doa4::phase4_test
