// Guest-hook entry points for offline CPU random costumes (src/doa4_cpu_costumes.h).
#pragma once

#include <cstdint>

namespace doa4::cpu_costumes {

// Called from the existing REX_HOOK_RAW(sub_823F5D50) in src/doa4_ta_tag_all_hooks.cpp right after
// __imp__sub_823F5D50 returns, to re-roll Time Attack Tag opponent models without duplicating the hook.
void OnAfterTimeAttackTagSetup(uint8_t* base);

}  // namespace doa4::cpu_costumes
