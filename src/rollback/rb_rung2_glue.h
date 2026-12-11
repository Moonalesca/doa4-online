// Rung 2's install in the exe (plan T18, Amendment G4: G4-R1, G4-R3; ledger R404 (5), R408 B2; brief t18c-brief.md
// section 1 (b), (c)). Defined in rb_rung2_glue.cpp; called by rb_driver_glue.cpp only (rollback target only,
// dead_or_alive_4_rb).
#pragma once

#include <cstdint>

#include "rollback/rb_rung2.h"

namespace doa4::rb {

class Driver;
struct JudgeHook;

// DOA4_RB_RUNG2, DOA4_RB_RUNG2_CONTROL and DOA4_RB_RUNG2_PAD (raw getenv), parsed once (a function-local static);
// prints nothing. TheInstalled reads it before ReadConfig (the smoke and the judge decisions), MakeRung2 after.
const rung2::Rung2Config& Rung2Switches();
// The rung 2 hook, or null: off (nothing printed); refused ("[rb] rung2 refused: <why>", level 2); driver off ("[rb]
// rung2 refused: driver off", level 2). Else "[rb] rung2 on: at np=<F> pad=<j:user:0xmask|none> control=<k|none>"
// and the hook (never freed). terminate: the driver glue's Terminate (a restore that fails after a kOk load exits 71).
JudgeHook* MakeRung2(bool driver_on, void (*terminate)(uint32_t));
// After rb::Close's Driver::Close (UI thread): the totals line if not printed yet (at most once; the hook's mutex for
// at most 2000 ms, else "[rb] rung2 totals not printed: a cut still running"). hook null: nothing.
void FinishRung2(JudgeHook* hook, const Driver& d);

}  // namespace doa4::rb
