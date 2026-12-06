// The judge's install in the exe (plan T16; T16e brief Z35, Z38 and its S5 check BLK-2, m3, m9; ledger R296, R297).
// Defined in rb_judge_glue.cpp; called by rb_driver_glue.cpp only (rollback target only, dead_or_alive_4_rb).
#pragma once

#include <cstdint>

namespace doa4::rb {
class Driver;
}

namespace doa4::rb::judge {

class PointJudge;
struct JudgeOps;

// Reads the three switches once (Z31) and logs their lines; null when the judge is off or refused. driver_on and
// load_smoke are the driver's own DriverConfig values; rung2_on: DOA4_RB_RUNG2 parsed on and not refused (T18c).
// Order of refusals (each only when DOA4_RB_JUDGE=1): rung 2 on ("[rb] judge refused: rung2 on"), driver off ("[rb]
// judge refused: driver off"), the switches' refused, then PointJudge::Create's why. Each refusal is one line, level
// 2. Never freed.
PointJudge* MakeJudge(bool driver_on, bool load_smoke, bool rung2_on);
// T18c (ledger R408): the 24 bindings PointJudge gets (rb_judge_glue.cpp), also used by rung 2's hook
// (rb_rung2_glue.cpp) to hash what the judge's sample hashes.
JudgeOps MakeJudgeOps();
// After rb::Close's Driver::Close: judge->Finish(d), then, only when that Finish printed the totals (it returns true
// once: T16 fix 1 W11), Z35's "[rb] judge guest protect:" line, printed once (an atomic exchange: rb::Close runs twice
// on a window close); the logger is flushed on every route (W10). judge null: nothing.
void FinishJudge(PointJudge* judge, const Driver& d);
// DriverCut, before Driver::Cut (the cut's thread, every cut): keeps the guest view's base for Z35's counting wrapper;
// while a judge was made, every 256th call walks the A0, C0 and E0 views for watched_max (BLK-2's positive control).
void JudgeAtDriverCut(uint8_t* base);

}  // namespace doa4::rb::judge
