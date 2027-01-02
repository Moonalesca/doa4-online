#include "rex/graphics/metal/metal_submission_gap.h"
#include <cassert>
#include <cmath>
#include <cstdio>
using namespace rex::graphics::metal;
static bool eq(double a,double b){return std::abs(a-b)<1e-10;}
int main(){
 auto g=SplitSubmissionGap(10.0,10.004,9.998);assert(g.valid&&eq(g.total,.004)&&eq(g.late,0)&&eq(g.queued,.004));
 g=SplitSubmissionGap(10.,10.004,10.001);assert(g.valid&&eq(g.total,.004)&&eq(g.late,.001)&&eq(g.queued,.003));
 g=SplitSubmissionGap(10.,10.004,10.004);assert(g.valid&&eq(g.late,.004)&&eq(g.queued,0));
 g=SplitSubmissionGap(10.,9.999,9.998);assert(g.valid&&eq(g.total,0)&&eq(g.late,0)&&eq(g.queued,0));
 assert(!SplitSubmissionGap(10.,10.004,10.01).valid&&!SplitSubmissionGap(10.,10.1,10.05).valid&&!SplitSubmissionGap(0,10,10).valid);
 assert(ClassifySubmissionGap(true,2,true,true)==SubmissionGapKind::kFrameFirst);
 assert(ClassifySubmissionGap(false,2,true,true)==SubmissionGapKind::kPacked565);
 assert(ClassifySubmissionGap(false,0,true,true)==SubmissionGapKind::k565Trigger);
 assert(ClassifySubmissionGap(false,0,false,true)==SubmissionGapKind::kOtherSize);
 assert(ClassifySubmissionGap(false,0,false,false)==SubmissionGapKind::kOther);
 puts("submission gap: queued/late/clamped/invalid timing and five exact buckets passed");
}
