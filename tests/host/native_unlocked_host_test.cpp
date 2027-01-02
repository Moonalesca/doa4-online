// Host test for src/render/doa4_native_unlocked.h (doa4_native >60 FPS policy, prediction
// extraction/patching, and stateful RT analysis).
// Built and run by run_native_unlocked_test.bat (POSIX-compatible with -DREX_UNLOCKED_HOST_TEST=1).

#include "render/doa4_native_unlocked.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <vector>

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using doa4::native_render::AnalyzeFrameStatefulRts;
using doa4::native_render::BuildNativeCaptureSlot;
using doa4::native_render::BuildNativePredictedPlan;
using doa4::native_render::BuildPredRegCfProgramFromUcode;
using doa4::native_render::BuildSe3MotionRowMajor;
using doa4::native_render::ClearCmd;
using doa4::native_render::ComputeNativeTargetExtraPasses;
using doa4::native_render::ComputePredRegUsedMask;
using doa4::native_render::ComputePredRegUsedMaskFromStaticUsage;
using doa4::native_render::ComputePredRegUsedMaskFromUcode;
using doa4::native_render::DecidePredictedSlotAction;
using doa4::native_render::Draw2DCmd;
using doa4::native_render::Draw3DCmd;
using doa4::native_render::EvalSe3MotionRowMajor;
using doa4::native_render::EvaluatePredRegUsedMask;
using doa4::native_render::InvertMat4RowMajor;
using doa4::native_render::IsBoneMatrixExtrapolationSafe;
using doa4::native_render::kMaxNativeExtraPasses;
using doa4::native_render::kNativeCameraCutThreshold;
using doa4::native_render::kNativeDrawStepThreshold;
using doa4::native_render::kNextTickGuardMs;
using doa4::native_render::kNextTickGuardNs;
using doa4::native_render::kPredBoneRowsMask;
using doa4::native_render::kPredXenosRegIndices;
using doa4::native_render::kSlotGpuGuardNs;
using doa4::native_render::kSubmitStallFenceDiscardMs;
using doa4::native_render::kTickDurationNs;
using doa4::native_render::MulMat4RowMajor;
using doa4::native_render::Native3DFrameData;
using doa4::native_render::NativeBudgetConfig;
using doa4::native_render::NativeBudgetGuard;
using doa4::native_render::NativeCaptureSlot;
using doa4::native_render::NativeCmdEntry;
using doa4::native_render::NativeCmdType;
using doa4::native_render::NativeFrameBundle;
using doa4::native_render::NativePredConstPatch;
using doa4::native_render::NativePredRegCfProgram;
using doa4::native_render::NativePredictedPlan;
using doa4::native_render::NativePresentMode;
using doa4::native_render::NativePrimTopology;
using doa4::native_render::NativeSe3Motion;
using doa4::native_render::NativeSlotDecision;
using doa4::native_render::NativeSlotEvalInput;
using doa4::native_render::NativeStatefulRtScan;
using doa4::native_render::PatchDrawConstantsForFraction;
using doa4::native_render::PredictedSlotFraction;
using doa4::native_render::PredictedSlotLatestNs;
using doa4::native_render::PredictedSlotTargetNs;
using doa4::native_render::ResolveCmd;
using doa4::native_render::Se3BuildStatus;
using doa4::native_render::SetRenderTargetCmd;
using doa4::native_render::ShouldObserveImmediateFenceWallMs;
using doa4::native_render::ShouldStandDownForNativeVsync;
using doa4::native_render::ShouldStandDownPredictionForWindowState;
using doa4::native_render::XenosConstSlotRange;
using doa4::native_render::ucode_detail::StaticConstUsage;
using rex::gpu::unlocked::CameraScratch;
using rex::gpu::unlocked::DrawConsts;
using rex::gpu::unlocked::kNoPartner;
using rex::gpu::unlocked::kPredRegCount;
using rex::gpu::unlocked::PaceLimits;
using rex::gpu::unlocked::PairScratch;
using rex::gpu::unlocked::Rate;
using rex::gpu::unlocked::SlotLatest;
using rex::gpu::unlocked::SlotTarget;
using rex::gpu::unlocked::StandDown;

void FillIdentityCam(float out[16], float tx) {
  std::memset(out, 0, 16u * sizeof(float));
  out[0] = 1.0f;
  out[5] = 1.0f;
  out[10] = 1.0f;
  out[15] = 1.0f;
  out[12] = tx;
}

void WriteMat4(std::vector<float>& pool, uint32_t offset, uint32_t start_reg, const float m[16]) {
  std::memcpy(&pool[static_cast<size_t>(offset) + static_cast<size_t>(start_reg) * 4u], m,
              16u * sizeof(float));
}

bool ApproxEq(float a, float b, float eps = 1e-5f) {
  return std::fabs(a - b) <= eps;
}

void TestVsyncStanddownAndTargetExtraPasses() {
  CHECK(kMaxNativeExtraPasses == 5u);
  CHECK(kNativeCameraCutThreshold == 3.0f);
  CHECK(kNativeDrawStepThreshold == 2.0f);
  CHECK(kPredXenosRegIndices[0] == 21u);
  CHECK(kPredXenosRegIndices[3] == 24u);
  CHECK(kPredXenosRegIndices[4] == 50u);
  CHECK(kPredXenosRegIndices[19] == 65u);
  CHECK(kPredXenosRegIndices[20] == 29u);
  CHECK(kPredXenosRegIndices[23] == 32u);
  CHECK(kPredXenosRegIndices[24] == 12u);
  CHECK(kPredXenosRegIndices[27] == 15u);

  CHECK(ShouldStandDownForNativeVsync(NativePresentMode::kVsync, 60.0f) == true);
  CHECK(ShouldStandDownForNativeVsync(NativePresentMode::kVsync, 89.9f) == true);
  CHECK(ShouldStandDownForNativeVsync(NativePresentMode::kVsync, 90.0f) == false);
  CHECK(ShouldStandDownForNativeVsync(NativePresentMode::kVsync, 120.0f) == false);
  CHECK(ShouldStandDownForNativeVsync(NativePresentMode::kImmediate, 60.0f) == false);
  CHECK(ShouldStandDownForNativeVsync(NativePresentMode::kMailbox, 60.0f) == false);

  CHECK(ComputeNativeTargetExtraPasses(Rate::k60, NativePresentMode::kImmediate, 240.0f) == 0u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::k120, NativePresentMode::kImmediate, 60.0f) == 1u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::k240, NativePresentMode::kImmediate, 60.0f) == 3u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::kUnlocked, NativePresentMode::kImmediate, 60.0f) == 3u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::kUnlocked, NativePresentMode::kImmediate, 240.0f) == 3u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::kUnlocked, NativePresentMode::kImmediate, 300.0f) == 4u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::kUnlocked, NativePresentMode::kImmediate, 360.0f) == 5u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::kUnlocked, NativePresentMode::kImmediate, 500.0f) == 5u);

  // VSync-only high-Hz display clamping (including NTSC fractional 119.88 / 239.76 Hz).
  CHECK(ComputeNativeTargetExtraPasses(Rate::k240, NativePresentMode::kVsync, 120.0f) == 1u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::k240, NativePresentMode::kVsync, 119.88f) == 1u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::kUnlocked, NativePresentMode::kVsync, 119.88f) == 1u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::kUnlocked, NativePresentMode::kVsync, 120.0f) == 1u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::kUnlocked, NativePresentMode::kVsync, 144.0f) == 1u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::kUnlocked, NativePresentMode::kVsync, 180.0f) == 2u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::kUnlocked, NativePresentMode::kVsync, 239.76f) == 3u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::k240, NativePresentMode::kVsync, 239.76f) == 3u);
  CHECK(ComputeNativeTargetExtraPasses(Rate::k240, NativePresentMode::kVsync, 60.0f) == 0u);
}

void TestComputePredRegUsedMask() {
  const XenosConstSlotRange ranges[] = {{12u, 4u}, {21u, 4u}, {50u, 8u}};
  const uint32_t compacted = ComputePredRegUsedMask(ranges, 0u);
  CHECK(compacted == ((0xFu << 24u) | 0xFu | (0xFFu << 4u)));
  CHECK((compacted & (0xFFFu << 12u)) == 0u);

  const uint32_t uncompacted = ComputePredRegUsedMask({}, 33u);
  CHECK(uncompacted == ((0xFu << 24u) | 0xFu | (0xFu << 20u)));
  CHECK((uncompacted & (0xFFFFu << 4u)) == 0u);
}

void TestPredictPlanAndSharedConstOffsetNoConflict() {
  constexpr uint32_t kVec4s = 70u;
  constexpr uint32_t kFloats = kVec4s * 4u;

  Native3DFrameData prev_d3d{};
  prev_d3d.const_pool.assign(kFloats, 0.0f);
  float cam_p[16]{};
  FillIdentityCam(cam_p, 10.0f);
  cam_p[0] = 1.0f;  // c21.x
  WriteMat4(prev_d3d.const_pool, 0u, 21u, cam_p);
  Draw3DCmd d_prev{};
  d_prev.vs_handle = 1u;
  d_prev.ps_handle = 2u;
  d_prev.topology = NativePrimTopology::kTriangleList;
  d_prev.is_indexed = true;
  d_prev.index_count = 36u;
  d_prev.vs_const_offset = 0u;
  d_prev.vs_const_count = kFloats;
  prev_d3d.draws_3d.push_back(d_prev);

  Native3DFrameData cur_d3d{};
  cur_d3d.const_pool.assign(kFloats, 0.0f);
  float cam_n[16]{};
  FillIdentityCam(cam_n, 10.0f);
  cam_n[0] = 3.0f;  // c21.x moved +2.0f from tick N-1
  WriteMat4(cur_d3d.const_pool, 0u, 21u, cam_n);
  const std::vector<float> orig_pool = cur_d3d.const_pool;

  // Two distinct draws share the exact same vs_const_offset = 0 in tick N's const_pool.
  Draw3DCmd d_cur0 = d_prev;
  Draw3DCmd d_cur1 = d_prev;
  d_cur1.index_count = 999u;  // Unpaired and uses c50-53 (not c21-24), so no camera fallback.
  cur_d3d.draws_3d.push_back(d_cur0);
  cur_d3d.draws_3d.push_back(d_cur1);

  auto lookup_prev = [](const Draw3DCmd& draw, uint64_t& vs, uint64_t& ps, uint32_t& used) {
    vs = draw.vs_handle;
    ps = draw.ps_handle;
    used = 0xFu;  // c21..c24
  };
  auto lookup_cur = [](const Draw3DCmd& draw, uint64_t& vs, uint64_t& ps, uint32_t& used) {
    vs = draw.vs_handle;
    ps = draw.ps_handle;
    used = (draw.index_count == 36u) ? 0xFu : (0xFu << 4u);  // draw 1 uses c50..c53 only
  };

  NativeCaptureSlot prev_slot{};
  NativeCaptureSlot cur_slot{};
  BuildNativeCaptureSlot(1u, prev_d3d, lookup_prev, prev_slot);
  BuildNativeCaptureSlot(2u, cur_d3d, lookup_cur, cur_slot);

  PairScratch pair_scratch{};
  CameraScratch cam_scratch{};
  std::vector<DrawConsts> view_cur;
  std::vector<DrawConsts> view_prev;
  std::vector<uint32_t> cur_partners;
  NativePredictedPlan plan{};
  BuildNativePredictedPlan(cur_slot, prev_slot, nullptr, {}, 1.0, pair_scratch, cam_scratch,
                           view_cur, view_prev, cur_partners, plan);

  CHECK(plan.status == StandDown::kNone);
  CHECK(plan.draws.size() == 2u);
  CHECK(plan.draws[0].partner == 0u);
  CHECK(plan.draws[0].rows == 0xFu);
  CHECK(!plan.draws[0].camera_fallback);
  CHECK(plan.draws[1].partner == kNoPartner);
  CHECK(plan.draws[1].rows == 0u);
  CHECK(!plan.draws[1].camera_fallback);
  CHECK(plan.paired_count == 1u);
  CHECK(plan.fallback_count == 0u);
  CHECK(plan.patched_draw_count == 1u);

  NativePredConstPatch patch{};
  PatchDrawConstantsForFraction(0.5f, cur_d3d, cur_slot, prev_slot, plan, patch);
  CHECK(patch.draw_override_offset.size() == 2u);
  CHECK(patch.draw_override_offset[0] != UINT32_MAX);
  CHECK(patch.draw_override_offset[1] == UINT32_MAX);
  const float patched_c21_x =
      patch.patched_const_pool[static_cast<size_t>(patch.draw_override_offset[0]) + 21u * 4u];
  CHECK(ApproxEq(patched_c21_x, 3.0f + 0.5f * 2.0f));
  CHECK(cur_d3d.const_pool == orig_pool);
}

void TestCameraCutDrawStepDampAndFallback() {
  constexpr uint32_t kVec4s = 70u;
  constexpr uint32_t kFloats = kVec4s * 4u;

  auto make_draw = [](uint32_t vs, uint32_t index_count, uint32_t const_off) {
    Draw3DCmd d{};
    d.vs_handle = vs;
    d.ps_handle = 1u;
    d.topology = NativePrimTopology::kTriangleList;
    d.is_indexed = true;
    d.index_count = index_count;
    d.vs_const_offset = const_off;
    d.vs_const_count = kFloats;
    return d;
  };
  auto meta_cam = [](const Draw3DCmd& draw, uint64_t& vs, uint64_t& ps, uint32_t& used) {
    vs = draw.vs_handle;
    ps = draw.ps_handle;
    used = (draw.vs_handle == 10u) ? 0xFu : (0xFu | (0xFu << 4u));
  };

  // 1) Camera cut: step 3.5f > 3.0f -> StandDown::kCut.
  {
    Native3DFrameData p_d3d{}, c_d3d{};
    p_d3d.const_pool.assign(kFloats, 0.0f);
    c_d3d.const_pool.assign(kFloats, 0.0f);
    float cp[16]{}, cn[16]{};
    FillIdentityCam(cp, 0.0f);
    FillIdentityCam(cn, 3.5f);
    WriteMat4(p_d3d.const_pool, 0u, 21u, cp);
    WriteMat4(c_d3d.const_pool, 0u, 21u, cn);
    p_d3d.draws_3d.push_back(make_draw(10u, 12u, 0u));
    c_d3d.draws_3d.push_back(make_draw(10u, 12u, 0u));

    NativeCaptureSlot p_slot{}, c_slot{};
    BuildNativeCaptureSlot(1u, p_d3d, meta_cam, p_slot);
    BuildNativeCaptureSlot(2u, c_d3d, meta_cam, c_slot);
    PairScratch ps{};
    CameraScratch cs{};
    std::vector<DrawConsts> vc, vp;
    std::vector<uint32_t> partners;
    NativePredictedPlan plan{};
    BuildNativePredictedPlan(c_slot, p_slot, nullptr, {}, 0.5, ps, cs, vc, vp, partners, plan);
    CHECK(plan.status == StandDown::kCut);
  }

  // 2) Draw step > 2.0f zeroes rows for that draw while keeping other draws predicted;
  //    reversing motion across N-2, N-1, N with damp = 0.5 scales delta by 0.5;
  //    unpaired draw carrying cam_n in c21..c24 gets camera_fallback == true.
  {
    Native3DFrameData p2_d3d{}, p_d3d{}, c_d3d{};
    p2_d3d.const_pool.assign(kFloats * 3u, 0.0f);
    p_d3d.const_pool.assign(kFloats * 3u, 0.0f);
    c_d3d.const_pool.assign(kFloats * 4u, 0.0f);

    float cam_p2[16]{}, cam_p[16]{}, cam_n[16]{};
    FillIdentityCam(cam_p2, 0.0f);
    FillIdentityCam(cam_p, 1.0f);
    FillIdentityCam(cam_n, 2.0f);

    // Draw 0: camera-carrying reversing bone (p2: 0, p: +1.0, n: 0.0 => dot < 0 => damp 0.5).
    // Draw 1: camera-carrying draw whose bone jumps 2.5f -> 0.0f (relative DrawStep = 2.5f > 2.0f) => rows == 0.
    // Draw 2: steady camera anchor (so cam_n is the majority camera).
    // Draw 3 (cur only): unpaired draw carrying cam_n in c21..c24 => camera_fallback == true.
    float b_p2[16]{}, b_p[16]{}, b_n[16]{}, b_jump_p[16]{}, b_jump_n[16]{};
    FillIdentityCam(b_p2, 0.0f);
    FillIdentityCam(b_p, 1.0f);
    FillIdentityCam(b_n, 0.0f);
    FillIdentityCam(b_jump_p, 2.5f);
    FillIdentityCam(b_jump_n, 0.0f);

    WriteMat4(p2_d3d.const_pool, 0u, 21u, cam_p2);
    WriteMat4(p2_d3d.const_pool, 0u, 50u, b_p2);
    WriteMat4(p2_d3d.const_pool, kFloats, 21u, cam_p2);
    WriteMat4(p2_d3d.const_pool, kFloats, 50u, b_jump_p);
    WriteMat4(p2_d3d.const_pool, kFloats * 2u, 21u, cam_p2);

    WriteMat4(p_d3d.const_pool, 0u, 21u, cam_p);
    WriteMat4(p_d3d.const_pool, 0u, 50u, b_p);
    WriteMat4(p_d3d.const_pool, kFloats, 21u, cam_p);
    WriteMat4(p_d3d.const_pool, kFloats, 50u, b_jump_p);
    WriteMat4(p_d3d.const_pool, kFloats * 2u, 21u, cam_p);

    WriteMat4(c_d3d.const_pool, 0u, 21u, cam_n);
    WriteMat4(c_d3d.const_pool, 0u, 50u, b_n);
    WriteMat4(c_d3d.const_pool, kFloats, 21u, cam_n);
    WriteMat4(c_d3d.const_pool, kFloats, 50u, b_jump_n);
    WriteMat4(c_d3d.const_pool, kFloats * 2u, 21u, cam_n);
    WriteMat4(c_d3d.const_pool, kFloats * 3u, 21u, cam_n);

    p2_d3d.draws_3d = {make_draw(20u, 10u, 0u), make_draw(21u, 20u, kFloats),
                       make_draw(10u, 30u, kFloats * 2u)};
    p_d3d.draws_3d = {make_draw(20u, 10u, 0u), make_draw(21u, 20u, kFloats),
                      make_draw(10u, 30u, kFloats * 2u)};
    c_d3d.draws_3d = {make_draw(20u, 10u, 0u), make_draw(21u, 20u, kFloats),
                      make_draw(10u, 30u, kFloats * 2u), make_draw(10u, 99u, kFloats * 3u)};

    NativeCaptureSlot p2_slot{}, p_slot{}, c_slot{};
    BuildNativeCaptureSlot(1u, p2_d3d, meta_cam, p2_slot);
    BuildNativeCaptureSlot(2u, p_d3d, meta_cam, p_slot);
    BuildNativeCaptureSlot(3u, c_d3d, meta_cam, c_slot);

    PairScratch ps{};
    CameraScratch cs{};
    std::vector<DrawConsts> vc, vp;
    std::vector<uint32_t> prev_partners = {0u, 1u, 2u};
    std::vector<uint32_t> cur_partners;
    NativePredictedPlan plan{};
    BuildNativePredictedPlan(c_slot, p_slot, &p2_slot, prev_partners, 0.5, ps, cs, vc, vp,
                             cur_partners, plan);

    CHECK(plan.status == StandDown::kNone);
    CHECK(plan.draws.size() == 4u);
    CHECK(plan.draws[0].rows == (0xFu | (0xFu << 4u)));
    CHECK(ApproxEq(plan.draws[0].group_damp[1], 0.5f));
    CHECK(ApproxEq(plan.draws[0].group_damp[0], 1.0f));
    CHECK(plan.draws[1].rows == 0u);  // jumped 2.5f > 2.0f
    CHECK(plan.draws[2].rows == 0xFu);
    CHECK(plan.draws[3].camera_fallback == true);
    CHECK(plan.draws[3].rows == 0xFu);
    CHECK(plan.paired_count == 2u);
    CHECK(plan.fallback_count == 1u);
    CHECK(plan.patched_draw_count == 3u);

    NativePredConstPatch patch{};
    PatchDrawConstantsForFraction(0.5f, c_d3d, c_slot, p_slot, plan, patch);
    CHECK(patch.draw_override_offset[0] != UINT32_MAX);
    CHECK(patch.draw_override_offset[1] == UINT32_MAX);
    CHECK(patch.draw_override_offset[2] != UINT32_MAX);
    CHECK(patch.draw_override_offset[3] != UINT32_MAX);

    // Draw 0 bone 0 (c53.x = offset 53*4 + 0): n=0, p=1, delta=-1, damp=0.5, t=0.5 -> -0.25.
    const float d0_bone_tx =
        patch.patched_const_pool[static_cast<size_t>(patch.draw_override_offset[0]) + 53u * 4u];
    CHECK(ApproxEq(d0_bone_tx, 0.0f + (0.5f * 0.5f) * (0.0f - 1.0f)));
    // Draw 3 camera fallback (c24.x = offset 24*4 + 0): cam_n=2, cam_p=1, t=0.5 -> 2.5.
    const float d3_cam_tx =
        patch.patched_const_pool[static_cast<size_t>(patch.draw_override_offset[3]) + 24u * 4u];
    CHECK(ApproxEq(d3_cam_tx, 2.0f + 0.5f * (2.0f - 1.0f)));
  }

  // 3) Mismatched `used` masks within a group across N-2, N-1, N must not cause bogus reversal
  //    damping from inactive registers that were non-zero in one tick and zeroed in another.
  //    Here cn == pn == 1 so PairByConstants pairs by occurrence even though `used` differs:
  //    - active c50.x moves steadily +0.5 -> +1.0 -> +1.5 (non-reversing, dot > 0)
  //    - inactive c51.x is used ONLY in tick N-1 with value 10.0f (0 in N-2 and N), which would
  //      contribute (0 - 10) * (10 - 0) = -100 to a naive 16-float group dot product!
  {
    Native3DFrameData p2_d3d{}, p_d3d{}, c_d3d{};
    p2_d3d.const_pool.assign(kFloats, 0.0f);
    p_d3d.const_pool.assign(kFloats, 0.0f);
    c_d3d.const_pool.assign(kFloats, 0.0f);

    float cam[16]{};
    FillIdentityCam(cam, 0.0f);
    WriteMat4(p2_d3d.const_pool, 0u, 21u, cam);
    WriteMat4(p_d3d.const_pool, 0u, 21u, cam);
    WriteMat4(c_d3d.const_pool, 0u, 21u, cam);

    p2_d3d.const_pool[50u * 4u] = 0.5f;
    p_d3d.const_pool[50u * 4u] = 1.0f;
    c_d3d.const_pool[50u * 4u] = 1.5f;
    p_d3d.const_pool[51u * 4u] = 10.0f;  // Only marked used in prev (tick N-1).

    p2_d3d.draws_3d.push_back(make_draw(30u, 12u, 0u));
    p_d3d.draws_3d.push_back(make_draw(30u, 12u, 0u));
    c_d3d.draws_3d.push_back(make_draw(30u, 12u, 0u));

    auto meta_c50_only = [](const Draw3DCmd& draw, uint64_t& vs, uint64_t& ps, uint32_t& used) {
      vs = draw.vs_handle;
      ps = draw.ps_handle;
      used = 0xFu | (1u << 4u);  // c21..c24 + c50 only
    };
    auto meta_c50_c51 = [](const Draw3DCmd& draw, uint64_t& vs, uint64_t& ps, uint32_t& used) {
      vs = draw.vs_handle;
      ps = draw.ps_handle;
      used = 0xFu | (3u << 4u);  // c21..c24 + c50 + c51
    };

    NativeCaptureSlot p2_slot{}, p_slot{}, c_slot{};
    BuildNativeCaptureSlot(1u, p2_d3d, meta_c50_only, p2_slot);
    BuildNativeCaptureSlot(2u, p_d3d, meta_c50_c51, p_slot);
    BuildNativeCaptureSlot(3u, c_d3d, meta_c50_only, c_slot);

    PairScratch ps{};
    CameraScratch cs{};
    std::vector<DrawConsts> vc, vp;
    std::vector<uint32_t> prev_partners = {0u};
    std::vector<uint32_t> cur_partners;
    NativePredictedPlan plan{};
    BuildNativePredictedPlan(c_slot, p_slot, &p2_slot, prev_partners, 0.25, ps, cs, vc, vp,
                             cur_partners, plan);

    CHECK(plan.status == StandDown::kNone);
    CHECK(plan.draws.size() == 1u);
    CHECK(plan.draws[0].rows == (0xFu | (1u << 4u)));
    CHECK(ApproxEq(plan.draws[0].group_damp[1], 1.0f));

    NativePredConstPatch patch{};
    PatchDrawConstantsForFraction(0.5f, c_d3d, c_slot, p_slot, plan, patch);
    CHECK(patch.draw_override_offset[0] != UINT32_MAX);
    const float pred_c50_x =
        patch.patched_const_pool[static_cast<size_t>(patch.draw_override_offset[0]) + 50u * 4u];
    CHECK(ApproxEq(pred_c50_x, 1.5f + 0.5f * (1.5f - 1.0f)));
  }
}

void TestAnalyzeFrameStatefulRts() {
  // 1) Full-dest resolve of 0x1000 followed by sampling 0x1000 -> NOT protected.
  // 2) Sampling 0x2000 before full-dest resolve of 0x2000 -> protected, NOT partial.
  // 3) Partial resolve into 0x3000 -> protected AND partial.
  // 4) Reading depth alias 0x4000 before resolving depth 0x4000 -> depth protected.
  {
    NativeFrameBundle b{};
    NativeStatefulRtScan scan{};

    ResolveCmd r1{};
    r1.dest_tex_addr = 0x1000u;
    r1.dest_w = 1280u;
    r1.dest_h = 720u;
    b.cmds.resolves.push_back(r1);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kResolve, 0u});

    Draw3DCmd d0{};
    d0.ps_textures[0].rt_alias = 0x1000u;  // after full resolve
    d0.ps_textures[1].rt_alias = 0x2000u;  // before full resolve
    d0.ps_textures[2].rt_alias = 0x4000u;  // depth read before resolve
    d0.ps_textures[2].is_depth_alias = true;
    b.d3d.draws_3d.push_back(d0);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kDraw3D, 0u});

    ResolveCmd r2{};
    r2.dest_tex_addr = 0x2000u;
    r2.dest_w = 1280u;
    r2.dest_h = 720u;
    b.cmds.resolves.push_back(r2);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kResolve, 1u});

    ResolveCmd r3{};
    r3.dest_tex_addr = 0x3000u;
    r3.dest_w = 1280u;
    r3.dest_h = 720u;
    r3.has_src_rect = true;
    r3.src_rect[0] = 0;
    r3.src_rect[1] = 0;
    r3.src_rect[2] = 640;
    r3.src_rect[3] = 360;
    r3.has_dest_point = true;
    r3.dest_point[0] = 64;
    r3.dest_point[1] = 32;
    b.cmds.resolves.push_back(r3);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kResolve, 2u});

    ResolveCmd r4{};
    r4.dest_tex_addr = 0x4000u;
    r4.dest_w = 1280u;
    r4.dest_h = 720u;
    r4.is_depth = true;
    b.cmds.resolves.push_back(r4);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kResolve, 3u});

    AnalyzeFrameStatefulRts(b, scan);
    CHECK(!scan.IsColorAliasProtected(0x1000u));
    CHECK(scan.IsColorAliasProtected(0x2000u));
    CHECK(!scan.IsColorAliasPartial(0x2000u));
    CHECK(scan.IsColorAliasProtected(0x3000u));
    CHECK(scan.IsColorAliasPartial(0x3000u));
    CHECK(scan.IsDepthAliasProtected(0x4000u));
    CHECK(!scan.IsDepthAliasPartial(0x4000u));
    CHECK(!scan.has_persistent_offscreen_load);
  }

  // 5a) Offscreen RT 0x5000 drawn before any clear -> protected_offscreen_rts contains 0x5000.
  {
    NativeFrameBundle b{};
    NativeStatefulRtScan scan{};
    SetRenderTargetCmd rt{};
    rt.rt_guest_addr = 0x5000u;
    rt.is_main_rt = false;
    rt.has_color_target = true;
    b.cmds.set_rts.push_back(rt);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kSetRt, 0u});
    b.cmds.draws.push_back(Draw2DCmd{});
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kDraw2D, 0u});
    AnalyzeFrameStatefulRts(b, scan);
    CHECK(scan.has_persistent_offscreen_load == true);
    CHECK(scan.IsOffscreenRtProtected(0x5000u) == true);
    CHECK(scan.protected_offscreen_rts.size() == 1u);
  }

  // 5b) Offscreen RT 0x5000 cleared before drawing -> NOT protected.
  {
    NativeFrameBundle b{};
    NativeStatefulRtScan scan{};
    SetRenderTargetCmd rt{};
    rt.rt_guest_addr = 0x5000u;
    rt.is_main_rt = false;
    rt.has_color_target = true;
    b.cmds.set_rts.push_back(rt);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kSetRt, 0u});
    ClearCmd clr{};
    clr.flags = 0x0Fu;
    b.cmds.clears.push_back(clr);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kClear, 0u});
    Draw3DCmd d3{};
    d3.ps_handle = 0x1111u;
    b.d3d.draws_3d.push_back(d3);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kDraw3D, 0u});
    AnalyzeFrameStatefulRts(b, scan);
    CHECK(scan.has_persistent_offscreen_load == false);
    CHECK(scan.IsOffscreenRtProtected(0x5000u) == false);
  }

  // 5c) Depth-only 3D draw (ps_handle == 0) or color-masked draw (write_mask == 0) or
  // cull_mode == 3 on offscreen RT does NOT flag the offscreen color RT as protected;
  // partial-rect color clear or color-writing 3D draw DOES protect it.
  {
    NativeFrameBundle b{};
    NativeStatefulRtScan scan{};
    SetRenderTargetCmd rt{};
    rt.rt_guest_addr = 0x6000u;
    rt.is_main_rt = false;
    rt.has_color_target = true;
    b.cmds.set_rts.push_back(rt);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kSetRt, 0u});

    Draw3DCmd depth_only{};
    depth_only.ps_handle = 0u;
    b.d3d.draws_3d.push_back(depth_only);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kDraw3D, 0u});

    Draw3DCmd masked{};
    masked.ps_handle = 0x2222u;
    masked.blend_key.write_mask = 0u;
    b.d3d.draws_3d.push_back(masked);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kDraw3D, 1u});

    Draw3DCmd culled{};
    culled.ps_handle = 0x2222u;
    culled.raster_key.cull_mode = 3u;
    b.d3d.draws_3d.push_back(culled);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kDraw3D, 2u});

    AnalyzeFrameStatefulRts(b, scan);
    CHECK(scan.has_persistent_offscreen_load == false);
    CHECK(scan.IsOffscreenRtProtected(0x6000u) == false);

    // Partial-rect color clear without prior full clear protects 0x6000.
    ClearCmd partial_clr{};
    partial_clr.flags = 0x0Fu;
    partial_clr.has_rect = true;
    b.cmds.clears.push_back(partial_clr);
    b.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kClear, 0u});
    AnalyzeFrameStatefulRts(b, scan);
    CHECK(scan.has_persistent_offscreen_load == true);
    CHECK(scan.IsOffscreenRtProtected(0x6000u) == true);
  }

  // 8) Resolve with color clear_flags on an un-cleared offscreen RT must protect that RT before
  //    marking it cleared so prediction does not clear/overwrite the real offscreen RT.
  {
    NativeFrameBundle br;
    NativeStatefulRtScan scan;
    SetRenderTargetCmd rt_r{};
    rt_r.is_main_rt = false;
    rt_r.has_color_target = true;
    rt_r.rt_guest_addr = 0x7000u;
    br.cmds.set_rts.push_back(rt_r);
    br.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kSetRt, 0u});
    ResolveCmd res_clr{};
    res_clr.dest_tex_addr = 0x7100u;
    res_clr.dest_w = 256u;
    res_clr.dest_h = 256u;
    res_clr.clear_flags = 1u;  // kClearColorMask
    br.cmds.resolves.push_back(res_clr);
    br.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kResolve, 0u});
    Draw2DCmd d_after{};
    d_after.blend_key.write_mask = 0xFu;
    br.cmds.draws.push_back(d_after);
    br.cmds.order.push_back(NativeCmdEntry{NativeCmdType::kDraw2D, 0u});
    AnalyzeFrameStatefulRts(br, scan);
    CHECK(scan.has_persistent_offscreen_load == true);
    CHECK(scan.IsOffscreenRtProtected(0x7000u) == true);
  }
}

void TestDecidePredictedSlotActionLatencyInvariants() {
  static_assert(kNextTickGuardMs == 2.0);
  static_assert(kNextTickGuardNs == 2000000LL);
  static_assert(kTickDurationNs == 16666667LL);
  static_assert(PredictedSlotTargetNs(1000LL, 0u, 1u) == 1000LL + 8333333LL);
  static_assert(PredictedSlotLatestNs(1000LL, 0u, 1u) == 1000LL + 12500000LL);
  static_assert(DecidePredictedSlotAction(NativeSlotEvalInput{
                    .now_ns = 8333333LL,
                    .real_swap_ns = 0LL,
                    .slot_target_ns = 8333333LL,
                    .slot_latest_ns = 12500000LL,
                    .est_pred_total_ns = 1500000LL,
                }) == NativeSlotDecision::kPresentNow);

  CHECK(ApproxEq(PredictedSlotFraction(0u, 1u), 0.5f));
  CHECK(ApproxEq(PredictedSlotFraction(0u, 0u), 0.5f));
  CHECK(ApproxEq(PredictedSlotFraction(0u, 3u), 0.25f));
  CHECK(ApproxEq(PredictedSlotFraction(1u, 3u), 0.5f));
  CHECK(ApproxEq(PredictedSlotFraction(2u, 3u), 0.75f));
  CHECK(ApproxEq(PredictedSlotFraction(0u, 5u), 1.0f / 6.0f));
  CHECK(ApproxEq(PredictedSlotFraction(4u, 5u), 5.0f / 6.0f));
  CHECK(ApproxEq(PredictedSlotFraction(0u, 3u, 0.42f), 0.42f));
  CHECK(ApproxEq(PredictedSlotFraction(0u, 3u, 1.5f), 1.0f));
  CHECK(ApproxEq(PredictedSlotFraction(0u, 3u, std::numeric_limits<float>::infinity()), 1.0f));

  const PaceLimits ns_limits{1000000000LL};
  const int64_t anchor = 123456789LL;
  for (uint32_t extra = 1u; extra <= kMaxNativeExtraPasses; ++extra) {
    for (uint32_t idx = 0u; idx < extra; ++idx) {
      CHECK(PredictedSlotTargetNs(anchor, idx, extra) == SlotTarget(anchor, idx, extra, ns_limits));
      CHECK(PredictedSlotLatestNs(anchor, idx, extra) == SlotLatest(anchor, idx, extra, ns_limits));
    }
  }
  CHECK(PredictedSlotTargetNs(anchor, 0u, 0u) == SlotTarget(anchor, 0u, 0u, ns_limits));
  CHECK(PredictedSlotLatestNs(anchor, 0u, 0u) == SlotLatest(anchor, 0u, 0u, ns_limits));

  const int64_t swap_ns = 1000000000LL;
  const int64_t target_ns = PredictedSlotTargetNs(swap_ns, 0u, 1u);
  const int64_t latest_ns = PredictedSlotLatestNs(swap_ns, 0u, 1u);
  auto base_in = [&]() {
    NativeSlotEvalInput in{};
    in.now_ns = target_ns;
    in.real_swap_ns = swap_ns;
    in.slot_target_ns = target_ns;
    in.slot_latest_ns = latest_ns;
    in.est_pred_total_ns = 1500000LL;
    return in;
  };

  // Real frame pending always preempts even at exact target with ready fences.
  {
    NativeSlotEvalInput in = base_in();
    in.has_pending_real_frame = true;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kPreemptedByReal);
  }
  // Rollback cancellation always preempts.
  {
    NativeSlotEvalInput in = base_in();
    in.rollback_cancelled = true;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kPreemptedByReal);
  }
  // Pre-tick guard boundaries:
  // (a) GPU finish guard: exact fit at kTickDurationNs - kSlotGpuGuardNs - est_total passes, +1 ns cancels.
  {
    NativeSlotEvalInput in = base_in();
    in.est_pred_total_ns = 3000000LL;
    in.est_pred_cpu_ns = 1000000LL;
    in.now_ns = swap_ns + kTickDurationNs - kSlotGpuGuardNs - in.est_pred_total_ns;
    in.slot_latest_ns = in.now_ns + 1000000LL;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kPresentNow);
    in.now_ns += 1LL;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kCancelPastGuard);
  }
  // (b) UI-thread idle guard: exact fit at kTickDurationNs - kNextTickGuardNs - est_cpu passes, +1 ns cancels.
  {
    NativeSlotEvalInput in = base_in();
    in.est_pred_total_ns = 1500000LL;
    in.est_pred_cpu_ns = 1200000LL;
    in.now_ns = swap_ns + kTickDurationNs - kNextTickGuardNs - in.est_pred_cpu_ns;
    in.slot_latest_ns = in.now_ns + 1000000LL;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kPresentNow);
    in.now_ns += 1LL;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kCancelPastGuard);
  }
  // (c) 240 FPS Slot 2 (+12.50 ms) with realistic dGPU cost (0.94 ms CPU, 2.66 ms total) passes cleanly.
  {
    NativeSlotEvalInput in{};
    in.real_swap_ns = swap_ns;
    in.slot_target_ns = PredictedSlotTargetNs(swap_ns, 2u, 3u);
    in.slot_latest_ns = PredictedSlotLatestNs(swap_ns, 2u, 3u);
    in.now_ns = in.slot_target_ns;
    in.est_pred_cpu_ns = 940000LL;
    in.est_pred_total_ns = 2660000LL;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kPresentNow);
  }
  // Overflow-safe extreme estimates cancel instead of wrapping signed int64.
  {
    NativeSlotEvalInput in = base_in();
    in.est_pred_total_ns = std::numeric_limits<int64_t>::max();
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kCancelPastGuard);
    in.est_pred_total_ns = 1000000LL;
    in.est_pred_cpu_ns = std::numeric_limits<int64_t>::max();
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kCancelPastGuard);
  }
  // 1-deep fence gate: previous predicted fence still pending skips at/after slot_target_ns,
  // but an early wake before slot_target_ns still waits instead of falsely skipping.
  {
    NativeSlotEvalInput in = base_in();
    in.prev_pred_fence_pending = true;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kSkipBusyGpu);
    in.now_ns = target_ns - 1LL;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kWait);
  }
  // Before slot_target_ns -> wait.
  {
    NativeSlotEvalInput in = base_in();
    in.now_ns = target_ns - 1LL;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kWait);
  }
  // After slot_latest_ns -> skip late.
  {
    NativeSlotEvalInput in = base_in();
    in.now_ns = latest_ns + 1LL;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kSkipLate);
  }
  // Real fence pending inside [slot_target_ns, slot_latest_ns] -> wait (non-blocking retry).
  {
    NativeSlotEvalInput in = base_in();
    in.real_fence_pending = true;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kWait);
    in.now_ns = latest_ns;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kWait);
    in.now_ns = latest_ns + 1LL;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kSkipLate);
  }
  // All clear inside [slot_target_ns, slot_latest_ns] -> present now.
  {
    NativeSlotEvalInput in = base_in();
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kPresentNow);
    in.now_ns = (target_ns + latest_ns) / 2LL;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kPresentNow);
    in.now_ns = latest_ns;
    CHECK(DecidePredictedSlotAction(in) == NativeSlotDecision::kPresentNow);
  }
}

void TestNativeBudgetGuardRampAndStepDown() {
  const double nan = std::numeric_limits<double>::quiet_NaN();
  const double inf = std::numeric_limits<double>::infinity();

  // 1) Cold start returns 1 extra pass (never jumps straight to 3 or 5), ignores non-finite/negative inputs.
  {
    NativeBudgetGuard g;
    CHECK(g.max_extra_cap() == kMaxNativeExtraPasses);
    CHECK(g.AllowedExtraPasses(0u) == 0u);
    CHECK(g.AllowedExtraPasses(3u) == 1u);
    CHECK(g.AllowedExtraPasses(5u) == 1u);
    g.ObserveRealFrame(nan, -1.0);
    g.ObservePredFrame(inf, nan, 1u);
    g.NoteRealFrameAcquireStall(nan);
    g.NoteRealFrameAcquireStall(inf);
    CHECK(g.real_est_ms() == 0.0);
    CHECK(g.pred_est_ms() == 0.0);
    CHECK(g.pred_cpu_est_ms() == 0.0);
    CHECK(g.stall_bumps() == 0u);
    CHECK(g.AllowedExtraPasses(5u) == 1u);
  }

  // 2) Fast GPU ramps cleanly to 3 and 5 extra passes.
  {
    NativeBudgetGuard g;
    g.ObserveRealFrame(0.5, 1.0);  // total = 1.5 ms
    g.ObservePredFrame(0.4, 1.2, 1u);
    CHECK(std::fabs(g.real_est_ms() - 1.5) < 1e-6);
    CHECK(std::fabs(g.pred_est_ms() - 1.2) < 1e-6);
    CHECK(std::fabs(g.pred_cpu_est_ms() - 0.4) < 1e-6);
    CHECK(std::fabs(g.EstimatedPredTotalMs() - 1.6) < 1e-6);
    CHECK(g.AllowedExtraPasses(3u) == 3u);
    CHECK(g.AllowedExtraPasses(5u) == 5u);
  }

  // 3) Heavy iGPU stands down to 0, then recovers / periodic probe fires after probe_interval skips.
  {
    NativeBudgetGuard g;
    g.ObserveRealFrame(0.0, 9.0);
    g.ObservePredFrame(0.0, 6.0, 1u);
    CHECK(g.AllowedExtraPasses(3u) == 0u);
    // Drop real to 4.0 ms; should leave headroom to run again.
    for (int i = 0; i < 40; ++i) {
      g.ObserveRealFrame(0.0, 4.0);
    }
    CHECK(g.AllowedExtraPasses(3u) >= 1u);

    // Slot-0 guard alignment: a transient 9.5 ms pred_est_ms_ with fast real_est_ms_ (3.0 ms)
    // must NOT schedule a 1-pass tick that DecidePredictedSlotAction would deterministically
    // cancel as kCancelPastGuard (8.33 + 9.5 > 16.17). Once probe_interval skips elapse, the
    // recovery probe fires and NoteSubmittedExtra resets stale pred_est_ms_ so the probe can run.
    NativeBudgetGuard gp;
    NativeBudgetConfig cfg{};
    cfg.probe_interval = 60u;
    gp = NativeBudgetGuard(cfg);
    gp.ObserveRealFrame(0.0, 3.0);
    gp.ObservePredFrame(0.0, 16.0, 1u);  // 16.0 * 0.99^60 = 8.755 > slot0_fit_ms (7.833)
    for (uint32_t i = 0u; i < 60u; ++i) {
      CHECK(gp.AllowedExtraPasses(3u) == 0u);
      gp.NoteSkipped();
    }
    CHECK(gp.skips() == 60u);
    CHECK(gp.AllowedExtraPasses(3u) == 1u);
    gp.NoteSubmittedExtra(1u);
    CHECK(gp.EstimatedPredTotalMs() <= 3.0);
    // Cold scratch-RT frame exclusion: negative pred_cpu_ms skips CPU EWMA while still observing GPU.
    NativeBudgetGuard gc;
    gc.ObserveRealFrame(1.0, 0.5);
    gc.ObservePredFrame(-1.0, 0.6, 1u);
    CHECK(std::fabs(gc.pred_est_ms() - 0.6) < 1e-6);
    CHECK(gc.pred_cpu_est_ms() == 0.0);
    gc.ObservePredFrame(1.2, 0.5, 3u);
    CHECK(std::fabs(gc.pred_cpu_est_ms() - 1.2) < 1e-6);

    // Transient CPU spike (> slot0_fit_ms) must decay via NoteSkipped and reset on recovery probe.
    NativeBudgetGuard gcpu(cfg);
    gcpu.ObserveRealFrame(1.0, 1.0);
    gcpu.ObservePredFrame(16.0, 0.8, 1u);
    const double cpu_before = gcpu.pred_cpu_est_ms();
    for (uint32_t i = 0u; i < 60u; ++i) {
      CHECK(gcpu.AllowedExtraPasses(3u) == 0u);
      gcpu.NoteSkipped();
    }
    CHECK(gcpu.pred_cpu_est_ms() < cpu_before);
    CHECK(gcpu.AllowedExtraPasses(3u) == 1u);
    gcpu.NoteSubmittedExtra(1u);
    CHECK(gcpu.pred_cpu_est_ms() <= 1.5);
    CHECK(gcpu.EstimatedPredTotalMs() <= 3.5);

    // Multi-pass final-slot guard alignment: real=0.5, pred=4.0 fits avail_multi/4.0 = 3,
    // but 240 FPS Slot 2 remaining window is 16.667/4 - 0.5 = 3.667 < 4.0, so must clamp to 2.
    NativeBudgetGuard gm;
    gm.ObserveRealFrame(0.2, 0.3);
    gm.ObservePredFrame(1.0, 3.0, 1u);
    CHECK(gm.AllowedExtraPasses(3u) == 2u);

    // Final-slot UI-CPU guard alignment (next_tick_guard_ms = 2.0 ms):
    // (a) 360 FPS Slot 4 remaining UI budget is 16.667/6 - 2.0 = 0.778 ms; pred_cpu=1.0 ms
    //     clamps 5 -> 4 (Slot 3 UI budget = 16.667/5 - 2.0 = 1.333 ms >= 1.0 ms).
    NativeBudgetGuard g360;
    g360.ObserveRealFrame(0.3, 0.5);
    g360.ObservePredFrame(1.0, 0.5, 1u);
    CHECK(g360.AllowedExtraPasses(5u) == 4u);
    // (b) 240 FPS Slot 2 remaining UI budget is 16.667/4 - 2.0 = 2.167 ms; pred_cpu=2.3 ms
    //     clamps 3 -> 2 (Slot 1 UI budget = 16.667/3 - 2.0 = 3.556 ms >= 2.3 ms).
    NativeBudgetGuard g240;
    g240.ObserveRealFrame(0.2, 0.3);
    g240.ObservePredFrame(2.3, 0.5, 1u);
    CHECK(g240.AllowedExtraPasses(3u) == 2u);
    // (c) 1-pass Slot 0 remaining UI budget is 8.333 - 2.0 = 6.333 ms; pred_cpu=6.5 ms returns 0
    //     even though total pred_cost=7.0 ms <= slot0_fit_ms (7.833 ms).
    NativeBudgetGuard g120;
    g120.ObserveRealFrame(0.2, 0.3);
    g120.ObservePredFrame(6.5, 0.5, 1u);
    CHECK(g120.AllowedExtraPasses(1u) == 0u);
  }

  // 4) Sustained misses in 16-tick window step down 5->4->3->2->1, plus single-pass late cooldown.
  {
    NativeBudgetGuard g;
    g.ObserveRealFrame(0.4, 1.1);
    g.ObservePredFrame(0.4, 1.2, 1u);
    for (uint32_t expected_cap = 4u; expected_cap >= 1u; --expected_cap) {
      const uint32_t submitted = expected_cap + 1u;
      bool stepped = false;
      for (int i = 0; i < 16; ++i) {
        g.NoteTickPacing(submitted, 0u, submitted, 0u);
        if (g.max_extra_cap() == expected_cap) {
          stepped = true;
          break;
        }
      }
      CHECK(stepped);
      CHECK(g.max_extra_cap() == expected_cap);
    }
    CHECK(g.late_bumps() == 4u);

    // Inclusive vs disjoint gpu_busy_skips check: 16 ticks of (extra=3, presented=2, late=1, busy=1)
    // means only 1 unpresented per tick (1/3), hitting step-down cleanly on tick 16, not prematurely.
    NativeBudgetGuard gb;
    gb.ObserveRealFrame(0.4, 1.1);
    gb.ObservePredFrame(0.4, 1.2, 1u);
    for (int i = 0; i < 15; ++i) {
      gb.NoteTickPacing(3u, 2u, 1u, 1u);
    }
    CHECK(gb.max_extra_cap() == 5u);
    gb.NoteTickPacing(3u, 2u, 1u, 1u);
    CHECK(gb.max_extra_cap() == 2u);

    // Single-pass late streak: 1 late tick tolerated, 2nd triggers cooldown=30, next late doubles to 60.
    NativeBudgetGuard gl;
    gl.NoteTickPacing(1u, 0u, 1u, 0u);
    CHECK(gl.cooldown() == 0u);
    gl.NoteTickPacing(1u, 0u, 1u, 0u);
    CHECK(gl.cooldown() == 30u);
    CHECK(gl.late_bumps() == 1u);
    CHECK(gl.AllowedExtraPasses(1u) == 0u);
    while (gl.cooldown() > 0u) {
      gl.NoteSkipped();
    }
    gl.NoteTickPacing(1u, 0u, 1u, 0u);
    CHECK(gl.cooldown() == 60u);
    CHECK(gl.late_bumps() == 2u);
  }

  // 5) NoteRealFrameAcquireStall steps down 5->4->3->2->1 with exponential backoff, cooldown at cap 1.
  {
    NativeBudgetGuard g;
    g.ObserveRealFrame(0.4, 1.1);
    g.ObservePredFrame(0.4, 1.2, 1u);
    g.NoteSubmittedExtra(5u);
    g.NoteRealFrameAcquireStall(1.5);  // below 2.0 ms threshold
    CHECK(g.max_extra_cap() == 5u);
    CHECK(g.stall_bumps() == 0u);

    g.NoteRealFrameAcquireStall(4.0);
    CHECK(g.max_extra_cap() == 4u);
    g.NoteSubmittedExtra(4u);
    g.NoteRealFrameAcquireStall(4.0);
    CHECK(g.max_extra_cap() == 3u);
    g.NoteSubmittedExtra(3u);
    g.NoteRealFrameAcquireStall(4.0);
    CHECK(g.max_extra_cap() == 2u);
    g.NoteSubmittedExtra(2u);
    g.NoteRealFrameAcquireStall(4.0);
    CHECK(g.max_extra_cap() == 1u);
    CHECK(g.cooldown() == 0u);
    g.NoteSubmittedExtra(1u);
    g.NoteRealFrameAcquireStall(4.0);
    CHECK(g.max_extra_cap() == 1u);
    CHECK(g.cooldown() > 0u);
    CHECK(g.stall_bumps() == 5u);
    CHECK(g.AllowedExtraPasses(5u) == 0u);

    // Verify exponential backoff duration progression: 120 -> 240 -> 480 -> 600 (clamped).
    NativeBudgetGuard gb;
    gb.NoteSubmittedExtra(5u);
    gb.NoteRealFrameAcquireStall(4.0);
    CHECK(gb.max_extra_cap() == 4u);
    for (int i = 0; i < 119; ++i) {
      gb.NoteSubmittedExtra(4u);
    }
    CHECK(gb.max_extra_cap() == 4u);
    gb.NoteSubmittedExtra(4u);
    CHECK(gb.max_extra_cap() == 5u);

    gb.NoteSubmittedExtra(5u);
    gb.NoteRealFrameAcquireStall(4.0);
    CHECK(gb.max_extra_cap() == 4u);
    for (int i = 0; i < 239; ++i) {
      gb.NoteSubmittedExtra(4u);
    }
    CHECK(gb.max_extra_cap() == 4u);
    gb.NoteSubmittedExtra(4u);
    CHECK(gb.max_extra_cap() == 5u);

    // Step down twice more (levels 2 -> 3 -> 4), verifying cap at 600 ticks.
    gb.NoteSubmittedExtra(5u);
    gb.NoteRealFrameAcquireStall(4.0);  // level 2 -> 480
    for (int i = 0; i < 480; ++i) {
      gb.NoteSubmittedExtra(4u);
    }
    CHECK(gb.max_extra_cap() == 5u);
    gb.NoteSubmittedExtra(5u);
    gb.NoteRealFrameAcquireStall(4.0);  // level 3 -> 600 (clamped from 960)
    for (int i = 0; i < 599; ++i) {
      gb.NoteSubmittedExtra(4u);
    }
    CHECK(gb.max_extra_cap() == 4u);
    gb.NoteSubmittedExtra(4u);
    CHECK(gb.max_extra_cap() == 5u);
  }

  // 6) Sustained pred_cpu_ms = 3.2 ms (> 2.5 ms) for 4 ticks steps down multi-pass cap, never below 1.
  {
    NativeBudgetGuard g;
    g.ObserveRealFrame(0.4, 1.1);
    g.ObservePredFrame(0.4, 1.0, 1u);
    for (int i = 0; i < 3; ++i) {
      g.ObservePredFrame(3.2, 1.0, 5u);
    }
    CHECK(g.max_extra_cap() == 5u);
    g.ObservePredFrame(3.2, 1.0, 5u);
    CHECK(g.max_extra_cap() == 4u);

    for (uint32_t cur = 4u; cur >= 2u; --cur) {
      for (int i = 0; i < 4; ++i) {
        g.ObservePredFrame(3.2, 1.0, cur);
      }
      CHECK(g.max_extra_cap() == cur - 1u);
    }
    for (int i = 0; i < 8; ++i) {
      g.ObservePredFrame(3.2, 1.0, 1u);
    }
    CHECK(g.max_extra_cap() == 1u);
    CHECK(g.cooldown() == 0u);
  }

  // 7) NoteRollbackDrain: 2 ignored, 3 steps down, wrap-safe subtraction, 8 at cap 1 triggers cooldown.
  {
    NativeBudgetGuard g;
    g.NoteRollbackDrain(10u, 5u);
    g.NoteRollbackDrain(20u, 5u);
    CHECK(g.max_extra_cap() == 5u);
    CHECK(g.rollback_bumps() == 0u);
    g.NoteRollbackDrain(40u, 5u);  // 40 - 10 == 30 (inclusive window) -> 3 in window
    CHECK(g.max_extra_cap() == 4u);
    CHECK(g.rollback_bumps() == 1u);

    // Wrap-safe swap subtraction across UINT32_MAX -> 1.
    const uint32_t near_max = std::numeric_limits<uint32_t>::max() - 2u;
    g.NoteRollbackDrain(near_max, 4u);
    g.NoteRollbackDrain(near_max + 2u, 4u);
    g.NoteRollbackDrain(1u, 4u);
    CHECK(g.max_extra_cap() == 3u);
    CHECK(g.rollback_bumps() == 2u);

    // Force down to cap 1, then verify 7 rollbacks do not cool down and 8th triggers cooldown=20.
    g.NoteRollbackDrain(100u, 3u);
    g.NoteRollbackDrain(101u, 3u);
    g.NoteRollbackDrain(102u, 3u);
    g.NoteRollbackDrain(103u, 2u);
    g.NoteRollbackDrain(104u, 2u);
    g.NoteRollbackDrain(105u, 2u);
    CHECK(g.max_extra_cap() == 1u);
    for (uint32_t i = 0u; i < 7u; ++i) {
      g.NoteRollbackDrain(200u + i, 5u);
      CHECK(g.cooldown() == 0u);
    }
    g.NoteRollbackDrain(207u, 5u);
    CHECK(g.cooldown() == 20u);
    CHECK(g.AllowedExtraPasses(5u) == 0u);
  }

  // 8) OnSceneEnter() resets learned estimates, caps, and cooldown cleanly.
  {
    NativeBudgetGuard g;
    g.ObserveRealFrame(0.5, 9.0);
    g.ObservePredFrame(3.2, 8.0, 5u);
    g.NoteSubmittedExtra(5u);
    g.NoteRealFrameAcquireStall(4.0);
    g.OnSceneEnter();
    CHECK(g.max_extra_cap() == kMaxNativeExtraPasses);
    CHECK(g.real_est_ms() == 0.0);
    CHECK(g.pred_est_ms() == 0.0);
    CHECK(g.pred_cpu_est_ms() == 0.0);
    CHECK(g.cooldown() == 0u);
    CHECK(g.AllowedExtraPasses(5u) == 1u);
  }
}

void FillRotYMat4(float out[16], float radians, float tx, float ty, float tz) {
  std::memset(out, 0, 16u * sizeof(float));
  const float c = std::cos(radians);
  const float s = std::sin(radians);
  out[0] = c;
  out[2] = s;
  out[5] = 1.0f;
  out[8] = -s;
  out[10] = c;
  out[12] = tx;
  out[13] = ty;
  out[14] = tz;
  out[15] = 1.0f;
}

void TestWindowFocusAndSubmitStallPolicies() {
  // Focused, visible window allows prediction; unfocused/minimized/occluded stands down.
  CHECK(ShouldStandDownPredictionForWindowState(/*focused=*/true, /*minimized=*/false,
                                                /*occluded=*/false) == false);
  CHECK(ShouldStandDownPredictionForWindowState(/*focused=*/false, /*minimized=*/false,
                                                /*occluded=*/false) == true);
  CHECK(ShouldStandDownPredictionForWindowState(/*focused=*/true, /*minimized=*/true,
                                                /*occluded=*/false) == true);
  CHECK(ShouldStandDownPredictionForWindowState(/*focused=*/true, /*minimized=*/false,
                                                /*occluded=*/true) == true);
  CHECK(ShouldStandDownPredictionForWindowState(/*focused=*/false, /*minimized=*/true,
                                                /*occluded=*/true) == true);

  // Already-signaled swapchain fence timing observation: accept fast submits, discard CPU stalls.
  CHECK(kSubmitStallFenceDiscardMs == 2.0);
  CHECK(ShouldObserveImmediateFenceWallMs(0.0) == true);
  CHECK(ShouldObserveImmediateFenceWallMs(0.15) == true);
  CHECK(ShouldObserveImmediateFenceWallMs(2.0) == true);
  CHECK(ShouldObserveImmediateFenceWallMs(2.01) == false);
  CHECK(ShouldObserveImmediateFenceWallMs(12.5) == false);
  CHECK(ShouldObserveImmediateFenceWallMs(-0.1) == false);
  CHECK(ShouldObserveImmediateFenceWallMs(std::numeric_limits<double>::quiet_NaN()) == false);
  CHECK(ShouldObserveImmediateFenceWallMs(std::numeric_limits<double>::infinity()) == false);
}

void TestComputePredRegUsedMaskFromStaticUsage() {
  // 1) Dense static skinned VS (packed == full so const_ranges would be cleared in HLSL/GLSL):
  //    reads only c29-c32 and c50-c57 (2 bones) — must NOT mark c12-15, c21-24, or c58-65!
  StaticConstUsage dense{};
  dense.ok = true;
  dense.has_const = true;
  dense.max_reg = 57u;
  for (uint32_t r = 0u; r < 12u; ++r) dense.used[r] = true;
  for (uint32_t r = 29u; r <= 32u; ++r) dense.used[r] = true;
  for (uint32_t r = 50u; r <= 57u; ++r) dense.used[r] = true;
  const uint32_t dense_mask = ComputePredRegUsedMaskFromStaticUsage(dense);
  const uint32_t expect_dense = (0xFFu << 4u) | (0xFu << 20u);
  CHECK(dense_mask == expect_dense);
  CHECK((dense_mask & 0xFu) == 0u);          // c21-24 unused
  CHECK((dense_mask & (0xFu << 24u)) == 0u); // c12-15 unused
  CHECK((dense_mask & (0xFFu << 12u)) == 0u);// c58-65 unused

  // 2) Static shader with zero float constants read (!has_const): must return 0 (NOT c12-15!).
  StaticConstUsage no_consts{};
  no_consts.ok = true;
  no_consts.has_const = false;
  CHECK(ComputePredRegUsedMaskFromStaticUsage(no_consts) == 0u);

  // 3) Dynamic constant addressing (a0/aL): matches Xenos float_dynamic_addressing -> all 28 bits.
  StaticConstUsage dyn{};
  dyn.ok = false;
  dyn.has_dynamic_const = true;
  CHECK(ComputePredRegUsedMaskFromStaticUsage(dyn) == ((1u << kPredRegCount) - 1u));

  // 4) Invalid/malformed ucode (!ok && !has_dynamic_const): safe 0 mask.
  StaticConstUsage invalid{};
  invalid.ok = false;
  invalid.has_dynamic_const = false;
  CHECK(ComputePredRegUsedMaskFromStaticUsage(invalid) == 0u);
  CHECK(ComputePredRegUsedMaskFromUcode(nullptr, 0u) == 0u);
}

void TestBoneMatrixExtrapolationGuard() {
  constexpr float kPi = 3.14159265358979323846f;
  constexpr uint32_t kVec4s = 70u;
  constexpr uint32_t kFloats = kVec4s * 4u;

  // Direct unit checks on IsBoneMatrixExtrapolationSafe.
  float m_id[16]{};
  float m_45[16]{};
  float m_60[16]{};
  float m_90[16]{};
  float m_120[16]{};
  float m_180[16]{};
  FillRotYMat4(m_id, 0.0f, 1.0f, 0.0f, 0.0f);
  FillRotYMat4(m_45, kPi / 4.0f, 1.0f, 0.0f, 0.0f);
  FillRotYMat4(m_60, kPi / 3.0f, 1.0f, 0.0f, 0.0f);
  FillRotYMat4(m_90, kPi / 2.0f, 1.0f, 0.0f, 0.0f);
  FillRotYMat4(m_120, (2.0f * kPi) / 3.0f, 1.0f, 0.0f, 0.0f);
  FillRotYMat4(m_180, kPi, 1.0f, 0.0f, 0.0f);

  // Smooth fast kicks (45-60 deg/tick = 2700-3600 deg/s) stay smooth.
  CHECK(IsBoneMatrixExtrapolationSafe(m_45, m_id, 1.0) == true);
  CHECK(IsBoneMatrixExtrapolationSafe(m_60, m_id, 1.0) == true);
  // 90/120/180 deg wall-kick snaps & bone swaps are caught (even though DrawStep <= 2.0!).
  CHECK(IsBoneMatrixExtrapolationSafe(m_90, m_id, 1.0) == false);
  CHECK(IsBoneMatrixExtrapolationSafe(m_120, m_id, 1.0) == false);
  CHECK(IsBoneMatrixExtrapolationSafe(m_180, m_id, 1.0) == false);
  CHECK(IsBoneMatrixExtrapolationSafe(m_180, m_id, 0.5) == false);

  // Handedness flip (det_n = +1, det_p = -1) is caught.
  float m_mirror[16]{};
  std::memcpy(m_mirror, m_id, sizeof(m_mirror));
  m_mirror[0] = -1.0f;
  CHECK(IsBoneMatrixExtrapolationSafe(m_id, m_mirror, 1.0) == false);

  // Degenerate/zero non-matrix register block is ignored (does not break synthetic draws).
  float m_zero[16]{};
  m_zero[0] = 2.0f;
  CHECK(IsBoneMatrixExtrapolationSafe(m_zero, m_id, 1.0) == true);

  // Integration check in BuildNativePredictedPlan:
  // Draw 0: camera anchor (c21-24).
  // Draw 1: 4-bone skinned character (c29-32 + c50-65) doing a smooth 45 deg spin -> all rows kept.
  // Draw 2: 4-bone skinned character (c29-32 + c50-65) where bone 2 snaps 180 deg on wall kick ->
  //         ALL bone rows (c50-65) are held at tick N while world camera VP (c29-32) stays patched!
  auto make_draw = [&](uint32_t vs, uint32_t idx_cnt, uint32_t const_off) {
    Draw3DCmd d{};
    d.vs_handle = vs;
    d.ps_handle = 1u;
    d.topology = NativePrimTopology::kTriangleList;
    d.is_indexed = true;
    d.index_count = idx_cnt;
    d.vs_const_offset = const_off;
    d.vs_const_count = kFloats;
    return d;
  };
  auto meta_fn = [](const Draw3DCmd& d, uint64_t& vs, uint64_t& ps, uint32_t& used) {
    vs = d.vs_handle;
    ps = d.ps_handle;
    used = (d.vs_handle == 10u) ? 0xFu : (kPredBoneRowsMask | (0xFu << 20u));
  };

  float cam_p[16]{};
  float cam_n[16]{};
  FillIdentityCam(cam_p, 1.0f);
  FillIdentityCam(cam_n, 1.25f);

  Native3DFrameData prev_d3d{};
  Native3DFrameData cur_d3d{};
  prev_d3d.const_pool.assign(3u * kFloats, 0.0f);
  cur_d3d.const_pool.assign(3u * kFloats, 0.0f);

  // Draw 0: rigid camera anchor.
  WriteMat4(prev_d3d.const_pool, 0u, 21u, cam_p);
  WriteMat4(cur_d3d.const_pool, 0u, 21u, cam_n);
  prev_d3d.draws_3d.push_back(make_draw(10u, 36u, 0u));
  cur_d3d.draws_3d.push_back(make_draw(10u, 36u, 0u));

  // Draw 1: smooth 4-bone skinned draw (all 4 bones rotate 45 deg).
  WriteMat4(prev_d3d.const_pool, kFloats, 29u, cam_p);
  WriteMat4(cur_d3d.const_pool, kFloats, 29u, cam_n);
  for (uint32_t b = 0u; b < 4u; ++b) {
    WriteMat4(prev_d3d.const_pool, kFloats, 50u + b * 4u, m_id);
    WriteMat4(cur_d3d.const_pool, kFloats, 50u + b * 4u, m_45);
  }
  prev_d3d.draws_3d.push_back(make_draw(20u, 300u, kFloats));
  cur_d3d.draws_3d.push_back(make_draw(20u, 300u, kFloats));

  // Draw 2: 4-bone skinned wall-kick draw where bone 2 flips 180 deg (DrawStep == 2.0 <= 2.0!).
  WriteMat4(prev_d3d.const_pool, 2u * kFloats, 29u, cam_p);
  WriteMat4(cur_d3d.const_pool, 2u * kFloats, 29u, cam_n);
  for (uint32_t b = 0u; b < 4u; ++b) {
    WriteMat4(prev_d3d.const_pool, 2u * kFloats, 50u + b * 4u, m_id);
    WriteMat4(cur_d3d.const_pool, 2u * kFloats, 50u + b * 4u, (b == 2u) ? m_180 : m_45);
  }
  prev_d3d.draws_3d.push_back(make_draw(20u, 450u, 2u * kFloats));
  cur_d3d.draws_3d.push_back(make_draw(20u, 450u, 2u * kFloats));

  NativeCaptureSlot prev_slot{};
  NativeCaptureSlot cur_slot{};
  BuildNativeCaptureSlot(1u, prev_d3d, meta_fn, prev_slot);
  BuildNativeCaptureSlot(2u, cur_d3d, meta_fn, cur_slot);

  PairScratch pair_scratch{};
  CameraScratch cam_scratch{};
  std::vector<DrawConsts> view_cur;
  std::vector<DrawConsts> view_prev;
  std::vector<uint32_t> cur_partners;
  NativePredictedPlan plan{};
  BuildNativePredictedPlan(cur_slot, prev_slot, nullptr, {}, 1.0, pair_scratch, cam_scratch,
                           view_cur, view_prev, cur_partners, plan);

  CHECK(plan.status == StandDown::kNone);
  CHECK(plan.draws.size() == 3u);
  // Smooth draw keeps both bones and world camera VP.
  CHECK(plan.draws[1].rows == (kPredBoneRowsMask | (0xFu << 20u)));
  // Wall-kick 180-deg flip draw holds ALL 4 bone groups (zero vortex / joint tear) while keeping
  // c29-c32 camera VP extrapolated so character stays locked to camera.
  CHECK((plan.draws[2].rows & kPredBoneRowsMask) == 0u);
  CHECK(plan.draws[2].rows == (0xFu << 20u));

  NativePredConstPatch patch{};
  PatchDrawConstantsForFraction(0.75f, cur_d3d, cur_slot, prev_slot, plan, patch);
  CHECK(patch.draw_override_offset[2] != UINT32_MAX);
  const size_t off2 = static_cast<size_t>(patch.draw_override_offset[2]);
  // Camera VP c32.x extrapolated: 1.25 + 0.75 * 0.25 = 1.4375.
  CHECK(ApproxEq(patch.patched_const_pool[off2 + 32u * 4u], 1.4375f));
  // Bone 2 (c58.x) held at tick N (-1.0), NOT exploded to -2.5!
  CHECK(ApproxEq(patch.patched_const_pool[off2 + 58u * 4u], -1.0f));
  // Bone 0 (c50.x) also held at tick N (cos 45 deg), preventing joint tear against bone 2!
  CHECK(ApproxEq(patch.patched_const_pool[off2 + 50u * 4u], m_45[0]));
}

// Packs two 48-bit Xenos ControlFlowInstructions into 3 host uint32_t dwords (inverse of
// UnpackControlFlowInstructions).
void PackCfPair(const rex::xenos::ucode::ControlFlowInstruction& a,
                const rex::xenos::ucode::ControlFlowInstruction& b,
                uint32_t out[3]) {
  const uint64_t va = (static_cast<uint64_t>(a.dword_0) |
                       (static_cast<uint64_t>(a.dword_1) << 32u)) &
                      0x0000FFFFFFFFFFFFULL;
  const uint64_t vb = (static_cast<uint64_t>(b.dword_0) |
                       (static_cast<uint64_t>(b.dword_1) << 32u)) &
                      0x0000FFFFFFFFFFFFULL;
  out[0] = static_cast<uint32_t>(va & 0xFFFFFFFFULL);
  out[1] = static_cast<uint32_t>(((va >> 32u) & 0xFFFFULL) | ((vb & 0xFFFFULL) << 16u));
  out[2] = static_cast<uint32_t>((vb >> 16u) & 0xFFFFFFFFULL);
}

rex::xenos::ucode::ControlFlowInstruction MakeCfNop() {
  rex::xenos::ucode::ControlFlowInstruction cf{};
  cf.dword_0 = 0u;
  cf.dword_1 = 0u;
  return cf;
}

rex::xenos::ucode::ControlFlowInstruction MakeCfExec(uint32_t addr, uint32_t count, bool is_end) {
  rex::xenos::ucode::ControlFlowInstruction cf{};
  const uint32_t op = static_cast<uint32_t>(is_end ? rex::xenos::ucode::ControlFlowOpcode::kExecEnd
                                                   : rex::xenos::ucode::ControlFlowOpcode::kExec);
  cf.dword_0 = (addr & 0xFFFu) | ((count & 0x7u) << 12u);
  cf.dword_1 = (op & 0xFu) << 12u;
  return cf;
}

rex::xenos::ucode::ControlFlowInstruction MakeCfCondExecBool(uint32_t addr,
                                                             uint32_t count,
                                                             uint32_t bool_addr,
                                                             bool cond,
                                                             bool is_end) {
  rex::xenos::ucode::ControlFlowInstruction cf{};
  const uint32_t op =
      static_cast<uint32_t>(is_end ? rex::xenos::ucode::ControlFlowOpcode::kCondExecEnd
                                   : rex::xenos::ucode::ControlFlowOpcode::kCondExec);
  cf.dword_0 = (addr & 0xFFFu) | ((count & 0x7u) << 12u);
  cf.dword_1 = ((bool_addr & 0xFFu) << 2u) | ((cond ? 1u : 0u) << 10u) | ((op & 0xFu) << 12u);
  return cf;
}

rex::xenos::ucode::ControlFlowInstruction MakeCfJump(uint32_t target,
                                                     bool uncond,
                                                     bool predicated,
                                                     uint32_t bool_addr,
                                                     bool cond) {
  rex::xenos::ucode::ControlFlowInstruction cf{};
  const uint32_t op = static_cast<uint32_t>(rex::xenos::ucode::ControlFlowOpcode::kCondJmp);
  cf.dword_0 = (target & 0x1FFFu) | ((uncond ? 1u : 0u) << 13u) | ((predicated ? 1u : 0u) << 14u);
  cf.dword_1 = ((bool_addr & 0xFFu) << 2u) | ((cond ? 1u : 0u) << 10u) | ((op & 0xFu) << 12u);
  return cf;
}

void MakeAluReadTwoConsts(uint32_t reg_a, uint32_t reg_b, uint32_t out[3]) {
  // Vector ADD writing xyzw, reading const reg_a (src1) and const reg_b (src2); scalar kRetainPrev.
  const uint32_t sca_op = static_cast<uint32_t>(rex::xenos::ucode::AluScalarOpcode::kRetainPrev);
  const uint32_t vec_op = static_cast<uint32_t>(rex::xenos::ucode::AluVectorOpcode::kAdd);
  out[0] = (0xFu << 16u) | ((sca_op & 0x3Fu) << 26u);
  out[1] = 0u;
  out[2] = ((reg_b & 0xFFu) << 8u) | ((reg_a & 0xFFu) << 16u) | ((vec_op & 0x1Fu) << 24u) |
           (1u << 29u);  // src3_sel=1 (temp), src2_sel=0 (const), src1_sel=0 (const)
}

void TestBoolAwarePredRegCfProgram() {
  using namespace rex::xenos::ucode;
  // Build a synthetic Xenos VS matching DOA4's 4BONE_SKIN kCondJmp if/else-if/else chain:
  //   CF 0:  CondExecBool(b3 == true) -> ALU reading c96, c97 (unrelated lighting; NOT in 28 pred regs)
  //   CF 1:  CondJmp(b16 == false -> CF 4)  // if (b16) { 1-bone: c21..c24 } else ...
  //   CF 2:  Exec(c21..c24)                 // 2 ALUs
  //   CF 3:  JmpUncond(-> CF 12)
  //   CF 4:  CondJmp(b17 == false -> CF 7)  // else if (b17) { 2-bone: c50..57 + c29..32 } else ...
  //   CF 5:  Exec(c50..57 + c29..32)        // 6 ALUs
  //   CF 6:  JmpUncond(-> CF 12)
  //   CF 7:  CondJmp(b18 == false -> CF 10) // else if (b18) { 3-bone: c50..61 + c29..32 } else ...
  //   CF 8:  Exec(c50..57 + c29..32), CF 9: Exec(c58..61) + JmpUncond? Put merge at CF 14:
  //   Let's lay out 16 CF ops (8 pairs -> ALU starts at triple 8):
  //   CF 0:  CondExecBool(b3 == true) -> c96, c97 (1 ALU)
  //   CF 1:  CondJmp(b16 == false -> CF 4)
  //   CF 2:  Exec(c21..c24) (2 ALUs)
  //   CF 3:  JmpUncond(-> CF 14)
  //   CF 4:  CondJmp(b17 == false -> CF 7)
  //   CF 5:  Exec(c50..57 + c29..32) (6 ALUs)
  //   CF 6:  JmpUncond(-> CF 14)
  //   CF 7:  CondJmp(b18 == false -> CF 11)
  //   CF 8:  Exec(c50..57 + c29..32) (6 ALUs)
  //   CF 9:  Exec(c58..61) (2 ALUs)
  //   CF 10: JmpUncond(-> CF 14)
  //   CF 11: Exec(c50..57 + c29..32) (6 ALUs)
  //   CF 12: Exec(c58..65) (4 ALUs)
  //   CF 13: Nop
  //   CF 14: ExecEnd(c12..c15) (2 ALUs)
  //   CF 15: Nop
  std::vector<uint32_t> ucode;
  auto push_triple = [&](const uint32_t t[3]) {
    ucode.push_back(t[0]);
    ucode.push_back(t[1]);
    ucode.push_back(t[2]);
  };
  uint32_t alu_base = 8u;
  const uint32_t a_lit = alu_base; alu_base += 1u;
  const uint32_t a_1b  = alu_base; alu_base += 2u;
  const uint32_t a_2b  = alu_base; alu_base += 6u;
  const uint32_t a_b2  = alu_base; alu_base += 2u;
  const uint32_t a_b23 = alu_base; alu_base += 4u;
  const uint32_t a_shd = alu_base; alu_base += 2u;

  ControlFlowInstruction cfs[16]{};
  cfs[0]  = MakeCfCondExecBool(a_lit, 1u, 3u, true, false);
  cfs[1]  = MakeCfJump(4u, false, false, 16u, false);
  cfs[2]  = MakeCfExec(a_1b, 2u, false);
  cfs[3]  = MakeCfJump(14u, true, false, 0u, false);
  cfs[4]  = MakeCfJump(7u, false, false, 17u, false);
  cfs[5]  = MakeCfExec(a_2b, 6u, false);
  cfs[6]  = MakeCfJump(14u, true, false, 0u, false);
  cfs[7]  = MakeCfJump(11u, false, false, 18u, false);
  cfs[8]  = MakeCfExec(a_2b, 6u, false);
  cfs[9]  = MakeCfExec(a_b2, 2u, false);
  cfs[10] = MakeCfJump(14u, true, false, 0u, false);
  cfs[11] = MakeCfExec(a_2b, 6u, false);
  cfs[12] = MakeCfExec(a_b23, 4u, false);
  cfs[13] = MakeCfNop();
  cfs[14] = MakeCfExec(a_shd, 2u, true);
  cfs[15] = MakeCfNop();

  for (uint32_t p = 0u; p < 16u; p += 2u) {
    uint32_t pair[3]{};
    PackCfPair(cfs[p], cfs[p + 1u], pair);
    push_triple(pair);
  }

  uint32_t alu[3]{};
  MakeAluReadTwoConsts(96u, 97u, alu); push_triple(alu);
  // a_1b: c21..24
  MakeAluReadTwoConsts(21u, 22u, alu); push_triple(alu);
  MakeAluReadTwoConsts(23u, 24u, alu); push_triple(alu);
  // a_2b: c50..57 + c29..32
  for (uint32_t r = 50u; r < 58u; r += 2u) { MakeAluReadTwoConsts(r, r + 1u, alu); push_triple(alu); }
  MakeAluReadTwoConsts(29u, 30u, alu); push_triple(alu);
  MakeAluReadTwoConsts(31u, 32u, alu); push_triple(alu);
  // a_b2: c58..61
  MakeAluReadTwoConsts(58u, 59u, alu); push_triple(alu);
  MakeAluReadTwoConsts(60u, 61u, alu); push_triple(alu);
  // a_b23: c58..65
  for (uint32_t r = 58u; r < 66u; r += 2u) { MakeAluReadTwoConsts(r, r + 1u, alu); push_triple(alu); }
  // a_shd: c12..15
  MakeAluReadTwoConsts(12u, 13u, alu); push_triple(alu);
  MakeAluReadTwoConsts(14u, 15u, alu); push_triple(alu);

  const NativePredRegCfProgram prog =
      BuildPredRegCfProgramFromUcode(ucode.data(), static_cast<uint32_t>(ucode.size()));
  CHECK(prog.has_bool_dep == true);
  CHECK(prog.static_mask == ((1u << kPredRegCount) - 1u));
  // Unrelated lighting bool b3 must NOT be in bool_dep_mask!
  CHECK((prog.bool_dep_mask[0] & (1u << 3u)) == 0u);
  const uint32_t want_bmask = (1u << 16u) | (1u << 17u) | (1u << 18u);
  CHECK((prog.bool_dep_mask[0] & want_bmask) == want_bmask);

  const uint32_t shadow_mask = 0xFu << 24u;
  const uint32_t cam29_mask = 0xFu << 20u;

  uint32_t b_1bone[4] = {(1u << 16u) | (1u << 3u), 0u, 0u, 0u};
  CHECK(EvaluatePredRegUsedMask(prog, b_1bone) == (0xFu | shadow_mask));

  uint32_t b_2bone[4] = {(1u << 17u), 0u, 0u, 0u};
  CHECK(EvaluatePredRegUsedMask(prog, b_2bone) == ((0xFFu << 4u) | cam29_mask | shadow_mask));

  uint32_t b_3bone[4] = {(1u << 18u), 0u, 0u, 0u};
  CHECK(EvaluatePredRegUsedMask(prog, b_3bone) == ((0xFFFu << 4u) | cam29_mask | shadow_mask));

  uint32_t b_4bone[4] = {0u, 0u, 0u, 0u};
  CHECK(EvaluatePredRegUsedMask(prog, b_4bone) == (kPredBoneRowsMask | cam29_mask | shadow_mask));

  // Sub-check: p0-predicated jump conservatively unions both paths without bool dependence.
  {
    std::vector<uint32_t> p_ucode;
    auto push_t = [&](const uint32_t t[3]) {
      p_ucode.push_back(t[0]);
      p_ucode.push_back(t[1]);
      p_ucode.push_back(t[2]);
    };
    ControlFlowInstruction pcfs[4]{};
    pcfs[0] = MakeCfJump(2u, false, true, 0u, false);  // predicated jump to CF 2
    pcfs[1] = MakeCfExec(2u, 1u, true);                // c21, c22
    pcfs[2] = MakeCfExec(3u, 1u, true);                // c29, c30
    pcfs[3] = MakeCfNop();
    for (uint32_t p = 0u; p < 4u; p += 2u) {
      uint32_t pair[3]{};
      PackCfPair(pcfs[p], pcfs[p + 1u], pair);
      push_t(pair);
    }
    uint32_t a[3]{};
    MakeAluReadTwoConsts(21u, 22u, a); push_t(a);
    MakeAluReadTwoConsts(29u, 30u, a); push_t(a);
    const NativePredRegCfProgram p_prog =
        BuildPredRegCfProgramFromUcode(p_ucode.data(), static_cast<uint32_t>(p_ucode.size()));
    CHECK(p_prog.has_bool_dep == false);
    CHECK(p_prog.static_mask == (0x3u | (0x3u << 20u)));
    CHECK(EvaluatePredRegUsedMask(p_prog, b_4bone) == (0x3u | (0x3u << 20u)));
  }

  // Sub-check: dynamic-const-addressed ALU (const_0_rel_abs) conservatively marks all 28 regs.
  {
    std::vector<uint32_t> d_ucode;
    ControlFlowInstruction dcfs[2]{MakeCfExec(1u, 1u, true), MakeCfNop()};
    uint32_t pair[3]{};
    PackCfPair(dcfs[0], dcfs[1], pair);
    d_ucode.insert(d_ucode.end(), pair, pair + 3);
    uint32_t a[3]{};
    MakeAluReadTwoConsts(50u, 51u, a);
    a[1] |= (1u << 31u);  // const_0_rel_abs = 1
    d_ucode.insert(d_ucode.end(), a, a + 3);
    const NativePredRegCfProgram d_prog =
        BuildPredRegCfProgramFromUcode(d_ucode.data(), static_cast<uint32_t>(d_ucode.size()));
    CHECK(d_prog.has_dynamic_const == true);
    CHECK(d_prog.has_bool_dep == false);
    CHECK(d_prog.static_mask == ((1u << kPredRegCount) - 1u));
  }
}

void FillAxisAngleRigidRowMajor(double out[16],
                                double ax,
                                double ay,
                                double az,
                                double radians,
                                double px,
                                double py,
                                double pz,
                                double scale = 1.0) {
  const double len = std::sqrt(ax * ax + ay * ay + az * az);
  ax /= len;
  ay /= len;
  az /= len;
  const double c = std::cos(radians);
  const double s = std::sin(radians);
  const double omc = 1.0 - c;
  // Row-vector right-hand rotation around (ax, ay, az): v' = v * R.
  const double k01 = az, k02 = -ay, k12 = ax;
  // K = [[0, k01, k02], [-k01, 0, k12], [-k02, -k12, 0]]
  double K[3][3] = {{0.0, k01, k02}, {-k01, 0.0, k12}, {-k02, -k12, 0.0}};
  double R[3][3]{};
  for (int r = 0; r < 3; ++r) {
    for (int col = 0; col < 3; ++col) {
      double k2 = 0.0;
      for (int m = 0; m < 3; ++m) k2 += K[r][m] * K[m][col];
      R[r][col] = ((r == col) ? 1.0 : 0.0) + s * K[r][col] + omc * k2;
    }
  }
  std::memset(out, 0, 16u * sizeof(double));
  for (int r = 0; r < 3; ++r) {
    for (int col = 0; col < 3; ++col) out[r * 4 + col] = scale * R[r][col];
  }
  out[12] = px;
  out[13] = py;
  out[14] = pz;
  out[15] = 1.0;
}

void TransformPointRowMajor(const double m[16], const double v[3], double out[3]) {
  out[0] = v[0] * m[0] + v[1] * m[4] + v[2] * m[8] + m[12];
  out[1] = v[0] * m[1] + v[1] * m[5] + v[2] * m[9] + m[13];
  out[2] = v[0] * m[2] + v[1] * m[6] + v[2] * m[10] + m[14];
}

void TestSe3MathAndRigidBoneExtrapolation() {
  constexpr double kPi = 3.14159265358979323846;

  // 1) InvertMat4RowMajor on realistic perspective VP.
  const float vp[16] = {
      1.4f, 0.1f, 0.0f, 0.0f,   //
      0.0f, 2.1f, 0.05f, 0.05f, //
      0.1f, 0.0f, 1.01f, 1.0f,  //
      0.2f, -1.5f, 4.0f, 4.2f,  //
  };
  double inv_vp[16]{};
  CHECK(InvertMat4RowMajor(vp, inv_vp) == true);
  double vp_d[16]{};
  for (int i = 0; i < 16; ++i) vp_d[i] = vp[i];
  double prod[16]{};
  MulMat4RowMajor(vp_d, inv_vp, prod);
  for (int r = 0; r < 4; ++r) {
    for (int c = 0; c < 4; ++c) {
      CHECK(std::fabs(prod[r * 4 + c] - (r == c ? 1.0 : 0.0)) < 1e-6);
    }
  }

  // 2) 95 deg/tick whip kick around stationary world knee pivot q = (1.2, 0.7, -0.3)
  //    with non-zero bind-pose knee v_knee = (0.0, 0.5, 0.0).
  const double q_knee[3] = {1.2, 0.7, -0.3};
  const double v_knee[3] = {0.0, 0.5, 0.0};
  const double v_ankle[3] = {0.0, 0.1, 0.0};
  double rp[16]{}, rn[16]{}, r_gt[16]{};
  FillAxisAngleRigidRowMajor(rp, 0.3, 0.2, 0.93, 0.0, 0.0, 0.0, 0.0);
  FillAxisAngleRigidRowMajor(rn, 0.3, 0.2, 0.93, 95.0 * kPi / 180.0, 0.0, 0.0, 0.0);
  FillAxisAngleRigidRowMajor(r_gt, 0.3, 0.2, 0.93, 1.75 * 95.0 * kPi / 180.0, 0.0, 0.0, 0.0);
  auto pin_pivot = [&](double m[16]) {
    double cur_k[3]{};
    TransformPointRowMajor(m, v_knee, cur_k);
    m[12] = q_knee[0] - cur_k[0];
    m[13] = q_knee[1] - cur_k[1];
    m[14] = q_knee[2] - cur_k[2];
  };
  pin_pivot(rp);
  pin_pivot(rn);
  pin_pivot(r_gt);

  NativeSe3Motion motion{};
  CHECK(BuildSe3MotionRowMajor(rn, rp, motion) == Se3BuildStatus::kSe3Active);

  // t = 0 reproduces M_n; t = -1 reproduces M_p.
  double m0[16]{}, mm1[16]{}, m75[16]{};
  EvalSe3MotionRowMajor(motion, 0.0f, m0);
  EvalSe3MotionRowMajor(motion, -1.0f, mm1);
  EvalSe3MotionRowMajor(motion, 0.75f, m75);
  for (int i = 0; i < 16; ++i) {
    CHECK(std::fabs(m0[i] - rn[i]) < 1e-5);
    CHECK(std::fabs(mm1[i] - rp[i]) < 1e-5);
  }
  // Exact unit determinant at t=0.75 (NO 3.85x linear ballooning!).
  float m75_f[16]{};
  for (int i = 0; i < 16; ++i) m75_f[i] = static_cast<float>(m75[i]);
  CHECK(std::fabs(doa4::native_render::unlocked_detail::Det3x3FromMat4Rows(m75_f) - 1.0) < 1e-5);
  // Knee pivot stays pinned, ankle follows exact circular kick arc!
  double knee_75[3]{}, ankle_75[3]{}, ankle_gt[3]{};
  TransformPointRowMajor(m75, v_knee, knee_75);
  TransformPointRowMajor(m75, v_ankle, ankle_75);
  TransformPointRowMajor(r_gt, v_ankle, ankle_gt);
  for (int k = 0; k < 3; ++k) {
    CHECK(std::fabs(knee_75[k] - q_knee[k]) < 1e-5);
    CHECK(std::fabs(ankle_75[k] - ankle_gt[k]) < 1e-5);
  }

  // 3) Water reflection (det = -1 on both ticks) stays det = -1 and exact.
  double refl_p[16]{}, refl_n[16]{};
  std::memcpy(refl_p, rp, sizeof(refl_p));
  std::memcpy(refl_n, rn, sizeof(refl_n));
  for (int r = 0; r < 4; ++r) {
    refl_p[r * 4 + 1] = -refl_p[r * 4 + 1];
    refl_n[r * 4 + 1] = -refl_n[r * 4 + 1];
  }
  NativeSe3Motion refl_mot{};
  CHECK(BuildSe3MotionRowMajor(refl_n, refl_p, refl_mot) == Se3BuildStatus::kSe3Active);
  double refl_75[16]{};
  EvalSe3MotionRowMajor(refl_mot, 0.75f, refl_75);
  for (int r = 0; r < 4; ++r) {
    for (int c = 0; c < 4; ++c) {
      const double expect = (c == 1) ? -m75[r * 4 + c] : m75[r * 4 + c];
      CHECK(std::fabs(refl_75[r * 4 + c] - expect) < 1e-5);
    }
  }

  // 4) Discontinuities: 170 deg facing flip, handedness flip, 3x scale jump -> kDiscontinuity.
  double r_170[16]{}, r_scale3[16]{};
  FillAxisAngleRigidRowMajor(r_170, 0.0, 1.0, 0.0, 170.0 * kPi / 180.0, 1.0, 0.0, 0.0);
  FillAxisAngleRigidRowMajor(r_scale3, 0.0, 1.0, 0.0, 0.3, 1.0, 0.0, 0.0, 3.0);
  NativeSe3Motion bad_mot{};
  CHECK(BuildSe3MotionRowMajor(r_170, rp, bad_mot) == Se3BuildStatus::kDiscontinuity);
  CHECK(BuildSe3MotionRowMajor(refl_n, rp, bad_mot) == Se3BuildStatus::kDiscontinuity);
  CHECK(BuildSe3MotionRowMajor(r_scale3, rp, bad_mot) == Se3BuildStatus::kDiscontinuity);
}

void TestFastKickSkinnedShinAndRigidBootStayGlued() {
  constexpr double kPi = 3.14159265358979323846;
  constexpr uint32_t kVec4s = 70u;
  constexpr uint32_t kFloats = kVec4s * 4u;

  // Realistic moving perspective camera VP_p -> VP_n.
  const float vp_p[16] = {
      1.40f, 0.10f, 0.00f, 0.00f, //
      0.00f, 2.10f, 0.05f, 0.05f, //
      0.10f, 0.00f, 1.01f, 1.00f, //
      0.20f, -1.50f, 4.00f, 4.20f, //
  };
  const float vp_n[16] = {
      1.38f, 0.12f, 0.01f, 0.01f, //
      0.00f, 2.10f, 0.04f, 0.04f, //
      0.12f, 0.00f, 1.01f, 1.00f, //
      0.15f, -1.52f, 3.95f, 4.15f, //
  };
  double vp_p_d[16]{}, vp_n_d[16]{}, vp_75_d[16]{};
  for (int i = 0; i < 16; ++i) {
    vp_p_d[i] = vp_p[i];
    vp_n_d[i] = vp_n[i];
    vp_75_d[i] = vp_n_d[i] + 0.75 * (vp_n_d[i] - vp_p_d[i]);
  }

  // Fast 95 deg/tick whip kick around knee pivot with large bind-pose offset so raw DrawStep > 2.0
  // (reproducing live swap=4303 step=2.08 + Spartan detached-boot scenario!).
  const double q_knee[3] = {1.2, 0.7, -0.3};
  const double v_knee[3] = {0.0, 1.4, 0.0};
  const double v_ankle[3] = {0.0, 0.9, 0.0};
  double m_shin_p_d[16]{}, m_shin_n_d[16]{}, m_snap_n_d[16]{};
  FillAxisAngleRigidRowMajor(m_shin_p_d, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0);
  FillAxisAngleRigidRowMajor(m_shin_n_d, 0.0, 0.0, 1.0, 95.0 * kPi / 180.0, 0.0, 0.0, 0.0);
  FillAxisAngleRigidRowMajor(m_snap_n_d, 0.0, 1.0, 0.0, kPi, 1.5, 0.0, 0.0);
  auto pin_pivot = [&](double m[16]) {
    double cur_k[3]{};
    TransformPointRowMajor(m, v_knee, cur_k);
    m[12] = q_knee[0] - cur_k[0];
    m[13] = q_knee[1] - cur_k[1];
    m[14] = q_knee[2] - cur_k[2];
  };
  pin_pivot(m_shin_p_d);
  pin_pivot(m_shin_n_d);

  double c_boot_p_d[16]{}, c_boot_n_d[16]{}, c_snap_p_d[16]{}, c_snap_n_d[16]{};
  MulMat4RowMajor(m_shin_p_d, vp_p_d, c_boot_p_d);
  MulMat4RowMajor(m_shin_n_d, vp_n_d, c_boot_n_d);
  MulMat4RowMajor(m_shin_p_d, vp_p_d, c_snap_p_d);
  MulMat4RowMajor(m_snap_n_d, vp_n_d, c_snap_n_d);

  auto to_f = [](const double d[16], float f[16]) {
    for (int i = 0; i < 16; ++i) f[i] = static_cast<float>(d[i]);
  };
  float m_shin_p[16]{}, m_shin_n[16]{}, c_boot_p[16]{}, c_boot_n[16]{};
  float c_snap_p[16]{}, c_snap_n[16]{};
  to_f(m_shin_p_d, m_shin_p);
  to_f(m_shin_n_d, m_shin_n);
  to_f(c_boot_p_d, c_boot_p);
  to_f(c_boot_n_d, c_boot_n);
  to_f(c_snap_p_d, c_snap_p);
  to_f(c_snap_n_d, c_snap_n);

  // Also test shadow matrix (c12-15) jumping > 2.0 on the shin draw without freezing the shin!
  // DrawStep is |n - p| / max(1, |n|), so p=10 -> n=0 yields step 10.0 > 2.0.
  float shd_p[16]{}, shd_n[16]{};
  FillIdentityCam(shd_p, 10.0f);
  FillIdentityCam(shd_n, 0.0f);

  auto make_draw = [&](uint32_t vs, uint32_t idx_cnt, uint32_t const_off) {
    Draw3DCmd d{};
    d.vs_handle = vs;
    d.ps_handle = 1u;
    d.topology = NativePrimTopology::kTriangleList;
    d.is_indexed = true;
    d.index_count = idx_cnt;
    d.vs_const_offset = const_off;
    d.vs_const_count = kFloats;
    return d;
  };
  auto meta_fn = [](const Draw3DCmd& d, uint64_t& vs, uint64_t& ps, uint32_t& used) {
    vs = d.vs_handle;
    ps = d.ps_handle;
    if (d.vs_handle == 10u) {
      used = 0xFu;  // rigid c21-24
    } else {
      used = (0xFFu << 4u) | (0xFu << 20u) | (0xFu << 24u);  // 2-bone c50-57 + c29-32 + c12-15
    }
  };

  Native3DFrameData prev_d3d{}, cur_d3d{};
  prev_d3d.const_pool.assign(5u * kFloats, 0.0f);
  cur_d3d.const_pool.assign(5u * kFloats, 0.0f);

  // Draws 0 & 1: two camera anchors so SelectCamera unambiguously picks VP.
  for (uint32_t k = 0u; k < 2u; ++k) {
    WriteMat4(prev_d3d.const_pool, k * kFloats, 21u, vp_p);
    WriteMat4(cur_d3d.const_pool, k * kFloats, 21u, vp_n);
    prev_d3d.draws_3d.push_back(make_draw(10u, 36u + k, k * kFloats));
    cur_d3d.draws_3d.push_back(make_draw(10u, 36u + k, k * kFloats));
  }
  // Draw 2: 2-bone skinned shin (c50-57 + c29-32 + jumping c12-15).
  WriteMat4(prev_d3d.const_pool, 2u * kFloats, 50u, m_shin_p);
  WriteMat4(prev_d3d.const_pool, 2u * kFloats, 54u, m_shin_p);
  WriteMat4(prev_d3d.const_pool, 2u * kFloats, 29u, vp_p);
  WriteMat4(prev_d3d.const_pool, 2u * kFloats, 12u, shd_p);
  WriteMat4(cur_d3d.const_pool, 2u * kFloats, 50u, m_shin_n);
  WriteMat4(cur_d3d.const_pool, 2u * kFloats, 54u, m_shin_n);
  WriteMat4(cur_d3d.const_pool, 2u * kFloats, 29u, vp_n);
  WriteMat4(cur_d3d.const_pool, 2u * kFloats, 12u, shd_n);
  prev_d3d.draws_3d.push_back(make_draw(20u, 300u, 2u * kFloats));
  cur_d3d.draws_3d.push_back(make_draw(20u, 300u, 2u * kFloats));

  // Draw 3: 1-bone rigid boot (c21-24 = M_boot * VP) attached to the exact same shin motion!
  WriteMat4(prev_d3d.const_pool, 3u * kFloats, 21u, c_boot_p);
  WriteMat4(cur_d3d.const_pool, 3u * kFloats, 21u, c_boot_n);
  prev_d3d.draws_3d.push_back(make_draw(10u, 222u, 3u * kFloats));
  cur_d3d.draws_3d.push_back(make_draw(10u, 222u, 3u * kFloats));

  // Draw 4: 1-bone rigid limb undergoing a 180 deg facing snap -> must hold M_n and lock to VP(t)!
  WriteMat4(prev_d3d.const_pool, 4u * kFloats, 21u, c_snap_p);
  WriteMat4(cur_d3d.const_pool, 4u * kFloats, 21u, c_snap_n);
  prev_d3d.draws_3d.push_back(make_draw(10u, 333u, 4u * kFloats));
  cur_d3d.draws_3d.push_back(make_draw(10u, 333u, 4u * kFloats));

  NativeCaptureSlot prev_slot{}, cur_slot{};
  BuildNativeCaptureSlot(1u, prev_d3d, meta_fn, prev_slot);
  BuildNativeCaptureSlot(2u, cur_d3d, meta_fn, cur_slot);

  PairScratch pair_scratch{};
  CameraScratch cam_scratch{};
  std::vector<DrawConsts> view_cur, view_prev;
  std::vector<uint32_t> cur_partners;
  NativePredictedPlan plan{};
  BuildNativePredictedPlan(cur_slot, prev_slot, nullptr, {}, 1.0, pair_scratch, cam_scratch,
                           view_cur, view_prev, cur_partners, plan);

  CHECK(plan.status == StandDown::kNone);
  // Draw 2 (shin): bones c50-57 AND camera c29-32 stay active; jumping shadow c12-15 is cleared!
  CHECK((plan.draws[2].rows & (0xFFu << 4u)) == (0xFFu << 4u));
  CHECK((plan.draws[2].rows & (0xFu << 20u)) == (0xFu << 20u));
  CHECK((plan.draws[2].rows & (0xFu << 24u)) == 0u);
  // Draw 3 (boot): c21-24 active via SE(3).
  CHECK((plan.draws[3].rows & 0xFu) == 0xFu);
  // Draw 4 (180-deg rigid snap): c21-24 still patched (camera-locked hold M_n * VP(t)!).
  CHECK((plan.draws[4].rows & 0xFu) == 0xFu);

  NativePredConstPatch patch{};
  PatchDrawConstantsForFraction(0.75f, cur_d3d, cur_slot, prev_slot, plan, patch);
  CHECK(patch.draw_override_offset[2] != UINT32_MAX);
  CHECK(patch.draw_override_offset[3] != UINT32_MAX);
  CHECK(patch.draw_override_offset[4] != UINT32_MAX);

  const float* shin_bone_75 =
      patch.patched_const_pool.data() + patch.draw_override_offset[2] + 50u * 4u;
  const float* shin_vp_75 =
      patch.patched_const_pool.data() + patch.draw_override_offset[2] + 29u * 4u;
  const float* boot_c_75 =
      patch.patched_const_pool.data() + patch.draw_override_offset[3] + 21u * 4u;
  const float* snap_c_75 =
      patch.patched_const_pool.data() + patch.draw_override_offset[4] + 21u * 4u;

  // 1) Skinned shin has det == 1.000 (NO 3.85x linear stretch!).
  CHECK(std::fabs(doa4::native_render::unlocked_detail::Det3x3FromMat4Rows(shin_bone_75) - 1.0) < 1e-4);

  // 2) Skinned shin ankle and 1-bone rigid boot ankle match in clip space to < 1e-3 (ZERO detachment!).
  auto mul_v4 = [](const float m[16], const double v[4], double out[4]) {
    for (int c = 0; c < 4; ++c) {
      out[c] = v[0] * m[0 * 4 + c] + v[1] * m[1 * 4 + c] + v[2] * m[2 * 4 + c] +
               v[3] * m[3 * 4 + c];
    }
  };
  const double va4[4] = {v_ankle[0], v_ankle[1], v_ankle[2], 1.0};
  double shin_w[4]{}, shin_clip[4]{}, boot_clip[4]{};
  mul_v4(shin_bone_75, va4, shin_w);
  mul_v4(shin_vp_75, shin_w, shin_clip);
  mul_v4(boot_c_75, va4, boot_clip);
  for (int c = 0; c < 4; ++c) {
    CHECK(std::fabs(shin_clip[c] - boot_clip[c]) < 1e-3);
  }

  // 3) 180-deg rigid snap draw equals M_snap_n * VP(0.75) (camera-locked hold, zero vortex!).
  double expect_snap_75[16]{};
  MulMat4RowMajor(m_snap_n_d, vp_75_d, expect_snap_75);
  for (int i = 0; i < 16; ++i) {
    CHECK(std::fabs(static_cast<double>(snap_c_75[i]) - expect_snap_75[i]) < 1e-3);
  }
}

void TestMirrorMatchAndPassIsolationPreventCrossPairing() {
  constexpr uint32_t kVec4s = 70u;
  constexpr uint32_t kFloats = kVec4s * 4u;

  const float vp_p[16] = {
      1.40f, 0.00f, 0.00f, 0.00f, //
      0.00f, 2.10f, 0.00f, 0.00f, //
      0.00f, 0.00f, 1.01f, 1.00f, //
      0.00f, -1.0f, 4.00f, 4.20f, //
  };
  const float vp_n[16] = {
      1.40f, 0.00f, 0.00f, 0.00f, //
      0.00f, 2.10f, 0.00f, 0.00f, //
      0.00f, 0.00f, 1.01f, 1.00f, //
      0.02f, -1.0f, 4.00f, 4.20f, //
  };

  // Reproduces Spartan-vs-Spartan wall combo: P1's left leg is stationary on the floor while
  // P2's matching leg (same vs, ps, topology, index_count!) slams violently against the wall AND
  // their draw order swaps ([P1, P2] -> [P2, P1]). Also includes a water-reflection pass copy of
  // P1's leg and a symmetric Left/Right boot swap (same tex_key, distinct ib_cache_key), plus
  // double-buffered dynamic VB address swaps (vf_slots[0].phys_addr changing every tick).
  double m_p1_d[16]{}, m_p2_p_d[16]{}, m_p2_n_d[16]{}, m_p1_refl_d[16]{};
  double m_lboot_d[16]{}, m_rboot_p_d[16]{}, m_rboot_n_d[16]{};
  FillAxisAngleRigidRowMajor(m_p1_d, 0.0, 1.0, 0.0, 0.1, -0.45, 0.50, 0.0);
  FillAxisAngleRigidRowMajor(m_p2_p_d, 0.0, 1.0, 0.0, 1.6, 0.55, 0.50, 0.0);
  FillAxisAngleRigidRowMajor(m_p2_n_d, 0.0, 0.2, 0.98, 2.0, -0.25, 0.90, 0.0);
  std::memcpy(m_p1_refl_d, m_p1_d, sizeof(m_p1_refl_d));
  for (int r = 0; r < 4; ++r) m_p1_refl_d[r * 4 + 1] = -m_p1_refl_d[r * 4 + 1];

  FillAxisAngleRigidRowMajor(m_lboot_d, 0.0, 1.0, 0.0, 0.0, -0.60, 0.08, 0.0);
  FillAxisAngleRigidRowMajor(m_rboot_p_d, 0.0, 1.0, 0.0, 0.5, 0.30, 0.08, 0.0);
  FillAxisAngleRigidRowMajor(m_rboot_n_d, 0.0, 0.0, 1.0, 1.8, -0.30, 0.55, 0.0);

  auto to_f = [](const double d[16], float f[16]) {
    for (int i = 0; i < 16; ++i) f[i] = static_cast<float>(d[i]);
  };
  float m_p1[16]{}, m_p2_p[16]{}, m_p2_n[16]{}, m_p1_refl[16]{};
  float m_lboot[16]{}, m_rboot_p[16]{}, m_rboot_n[16]{};
  to_f(m_p1_d, m_p1);
  to_f(m_p2_p_d, m_p2_p);
  to_f(m_p2_n_d, m_p2_n);
  to_f(m_p1_refl_d, m_p1_refl);
  to_f(m_lboot_d, m_lboot);
  to_f(m_rboot_p_d, m_rboot_p);
  to_f(m_rboot_n_d, m_rboot_n);

  auto make_draw = [&](uint32_t vs, uint32_t idx_cnt, uint32_t const_off, uint64_t ib_key,
                       uint64_t tex_key, uint32_t vb_phys, uint32_t rt_w, uint32_t rt_h,
                       uint8_t cull) {
    Draw3DCmd d{};
    d.vs_handle = vs;
    d.ps_handle = 1u;
    d.topology = NativePrimTopology::kTriangleList;
    d.is_indexed = true;
    d.index_count = idx_cnt;
    d.ib_cache_key = ib_key;
    d.ps_textures[0].tex_key = tex_key;
    d.vf_slots[0].phys_addr = vb_phys;
    d.guest_rt_w = rt_w;
    d.guest_rt_h = rt_h;
    d.raster_key.cull_mode = cull;
    d.vs_const_offset = const_off;
    d.vs_const_count = kFloats;
    return d;
  };
  auto meta_fn = [](const Draw3DCmd& d, uint64_t& vs, uint64_t& ps, uint32_t& used) {
    vs = d.vs_handle;
    ps = d.ps_handle;
    used = (d.vs_handle == 10u) ? 0xFu : ((0xFu << 4u) | (0xFu << 20u));
  };

  Native3DFrameData prev_d3d{}, cur_d3d{};
  prev_d3d.const_pool.assign(7u * kFloats, 0.0f);
  cur_d3d.const_pool.assign(7u * kFloats, 0.0f);

  // Draws 0 & 1: main camera anchors.
  for (uint32_t k = 0u; k < 2u; ++k) {
    WriteMat4(prev_d3d.const_pool, k * kFloats, 21u, vp_p);
    WriteMat4(cur_d3d.const_pool, k * kFloats, 21u, vp_n);
    prev_d3d.draws_3d.push_back(
        make_draw(10u, 36u + k, k * kFloats, 0x100u + k, 0x1u, 0x1000u, 1280u, 720u, 2u));
    cur_d3d.draws_3d.push_back(
        make_draw(10u, 36u + k, k * kFloats, 0x100u + k, 0x1u, 0x1000u, 1280u, 720u, 2u));
  }

  // Prev order:
  //   2: P1 water reflection leg (ib=0x1111, tex=0xAAAA, rt=640x360, cull=1)
  //   3: P1 main leg             (ib=0x1111, tex=0xAAAA, rt=1280x720, cull=2, vb=0x2000)
  //   4: P2 main leg             (ib=0x2222, tex=0xBBBB, rt=1280x720, cull=2, vb=0x3000)
  //   5: P1 Left boot            (ib=0x3333, tex=0xAAAA, rt=1280x720, cull=2, vb=0x4000)
  //   6: P1 Right boot           (ib=0x4444, tex=0xAAAA, rt=1280x720, cull=2, vb=0x5000)
  WriteMat4(prev_d3d.const_pool, 2u * kFloats, 50u, m_p1_refl);
  WriteMat4(prev_d3d.const_pool, 2u * kFloats, 29u, vp_p);
  WriteMat4(prev_d3d.const_pool, 3u * kFloats, 50u, m_p1);
  WriteMat4(prev_d3d.const_pool, 3u * kFloats, 29u, vp_p);
  WriteMat4(prev_d3d.const_pool, 4u * kFloats, 50u, m_p2_p);
  WriteMat4(prev_d3d.const_pool, 4u * kFloats, 29u, vp_p);
  WriteMat4(prev_d3d.const_pool, 5u * kFloats, 50u, m_lboot);
  WriteMat4(prev_d3d.const_pool, 5u * kFloats, 29u, vp_p);
  WriteMat4(prev_d3d.const_pool, 6u * kFloats, 50u, m_rboot_p);
  WriteMat4(prev_d3d.const_pool, 6u * kFloats, 29u, vp_p);
  prev_d3d.draws_3d.push_back(
      make_draw(20u, 507u, 2u * kFloats, 0x1111u, 0xAAAAu, 0x2000u, 640u, 360u, 1u));
  prev_d3d.draws_3d.push_back(
      make_draw(20u, 507u, 3u * kFloats, 0x1111u, 0xAAAAu, 0x2000u, 1280u, 720u, 2u));
  prev_d3d.draws_3d.push_back(
      make_draw(20u, 507u, 4u * kFloats, 0x2222u, 0xBBBBu, 0x3000u, 1280u, 720u, 2u));
  prev_d3d.draws_3d.push_back(
      make_draw(20u, 222u, 5u * kFloats, 0x3333u, 0xAAAAu, 0x4000u, 1280u, 720u, 2u));
  prev_d3d.draws_3d.push_back(
      make_draw(20u, 222u, 6u * kFloats, 0x4444u, 0xAAAAu, 0x5000u, 1280u, 720u, 2u));

  // Cur order SWAPPED (P2 before P1, R boot before L boot, and VB phys addresses double-buffered!):
  //   2: P2 main leg             -> MUST pair with prev 4!
  //   3: P1 main leg             -> MUST pair with prev 3 (stationary!)
  //   4: P1 water reflection leg -> MUST pair with prev 2 (reflection!)
  //   5: P1 Right boot           -> MUST pair with prev 6!
  //   6: P1 Left boot            -> MUST pair with prev 5 (stationary!)
  WriteMat4(cur_d3d.const_pool, 2u * kFloats, 50u, m_p2_n);
  WriteMat4(cur_d3d.const_pool, 2u * kFloats, 29u, vp_n);
  WriteMat4(cur_d3d.const_pool, 3u * kFloats, 50u, m_p1);
  WriteMat4(cur_d3d.const_pool, 3u * kFloats, 29u, vp_n);
  WriteMat4(cur_d3d.const_pool, 4u * kFloats, 50u, m_p1_refl);
  WriteMat4(cur_d3d.const_pool, 4u * kFloats, 29u, vp_n);
  WriteMat4(cur_d3d.const_pool, 5u * kFloats, 50u, m_rboot_n);
  WriteMat4(cur_d3d.const_pool, 5u * kFloats, 29u, vp_n);
  WriteMat4(cur_d3d.const_pool, 6u * kFloats, 50u, m_lboot);
  WriteMat4(cur_d3d.const_pool, 6u * kFloats, 29u, vp_n);
  cur_d3d.draws_3d.push_back(
      make_draw(20u, 507u, 2u * kFloats, 0x2222u, 0xBBBBu, 0x3800u, 1280u, 720u, 2u));
  cur_d3d.draws_3d.push_back(
      make_draw(20u, 507u, 3u * kFloats, 0x1111u, 0xAAAAu, 0x2800u, 1280u, 720u, 2u));
  cur_d3d.draws_3d.push_back(
      make_draw(20u, 507u, 4u * kFloats, 0x1111u, 0xAAAAu, 0x2800u, 640u, 360u, 1u));
  cur_d3d.draws_3d.push_back(
      make_draw(20u, 222u, 5u * kFloats, 0x4444u, 0xAAAAu, 0x5800u, 1280u, 720u, 2u));
  cur_d3d.draws_3d.push_back(
      make_draw(20u, 222u, 6u * kFloats, 0x3333u, 0xAAAAu, 0x4800u, 1280u, 720u, 2u));

  NativeCaptureSlot prev_slot{}, cur_slot{};
  BuildNativeCaptureSlot(1u, prev_d3d, meta_fn, prev_slot);
  BuildNativeCaptureSlot(2u, cur_d3d, meta_fn, cur_slot);

  PairScratch pair_scratch{};
  CameraScratch cam_scratch{};
  std::vector<DrawConsts> view_cur, view_prev;
  std::vector<uint32_t> cur_partners;
  NativePredictedPlan plan{};
  BuildNativePredictedPlan(cur_slot, prev_slot, nullptr, {}, 1.0, pair_scratch, cam_scratch,
                           view_cur, view_prev, cur_partners, plan);

  CHECK(plan.status == StandDown::kNone);
  CHECK(plan.draws[2].partner == 4u);
  CHECK(plan.draws[3].partner == 3u);
  CHECK(plan.draws[4].partner == 2u);
  CHECK(plan.draws[5].partner == 6u);
  CHECK(plan.draws[6].partner == 5u);

  // Stationary P1 main leg (draw 3) and P1 Left boot (draw 6) must NOT move at t=0.75!
  NativePredConstPatch patch{};
  PatchDrawConstantsForFraction(0.75f, cur_d3d, cur_slot, prev_slot, plan, patch);
  CHECK(patch.draw_override_offset[3] != UINT32_MAX);
  CHECK(patch.draw_override_offset[6] != UINT32_MAX);
  const float* p1_leg_75 =
      patch.patched_const_pool.data() + patch.draw_override_offset[3] + 50u * 4u;
  const float* p1_lboot_75 =
      patch.patched_const_pool.data() + patch.draw_override_offset[6] + 50u * 4u;
  for (int i = 0; i < 16; ++i) {
    CHECK(std::fabs(p1_leg_75[i] - m_p1[i]) < 1e-5f);
    CHECK(std::fabs(p1_lboot_75[i] - m_lboot[i]) < 1e-5f);
  }
}

void TestCompactedConstPoolPredictionExtractionAndPatching() {
  using doa4::native_render::BuildPredRegPackedSlots;
  using doa4::native_render::HashConstSlotRanges;
  using doa4::native_render::kInvalidPredRegSlot;
  using doa4::native_render::XenosConstSlotRange;

  // 1) BuildPredRegPackedSlots: empty -> identity Xenos register indices.
  std::array<uint16_t, rex::gpu::unlocked::kPredRegCount> id_slots{};
  BuildPredRegPackedSlots({}, id_slots);
  CHECK(id_slots[0] == 21u);
  CHECK(id_slots[4] == 50u);
  CHECK(id_slots[20] == 29u);
  CHECK(id_slots[24] == 12u);

  // Sparse compacted layout: c21-24 -> packed 0..3, c29-32 -> packed 4..7, c50-53 -> packed 8..11.
  const XenosConstSlotRange ranges[3] = {{21u, 4u}, {29u, 4u}, {50u, 4u}};
  const uint64_t layout_hash = HashConstSlotRanges(ranges);
  CHECK(layout_hash != 0u);

  std::array<uint16_t, rex::gpu::unlocked::kPredRegCount> packed_slots{};
  BuildPredRegPackedSlots(ranges, packed_slots);
  for (uint32_t i = 0u; i < 4u; ++i) {
    CHECK(packed_slots[i] == i);            // c21-24 -> 0..3
    CHECK(packed_slots[20u + i] == 4u + i); // c29-32 -> 4..7
    CHECK(packed_slots[4u + i] == 8u + i);  // c50-53 -> 8..11
    CHECK(packed_slots[8u + i] == kInvalidPredRegSlot);   // c54-57 unused
    CHECK(packed_slots[24u + i] == kInvalidPredRegSlot);  // c12-15 unused
  }

  // 2) End-to-end compacted const_pool capture -> plan -> patch at t=0.5f.
  // Draw 0: camera-bearing world draw (c21-24 at packed 0..3), Draw 1: moving skinned draw (c29-32
  // at packed 4..7, bone0 c50-53 at packed 8..11), each only 16 vec4s = 64 floats in const_pool!
  constexpr uint32_t kPackedFloats = 64u;
  auto write_packed = [](std::vector<float>& pool, uint32_t base, uint32_t slot, const float m[16]) {
    std::memcpy(pool.data() + base + slot * 4u, m, 16u * sizeof(float));
  };

  float cam_p[16]{}, cam_n[16]{}, bone_p[16]{}, bone_n[16]{};
  FillRotYMat4(cam_p, 0.0f, 0.0f, 0.0f, 0.0f);
  FillRotYMat4(cam_n, 0.0f, 0.4f, 0.0f, 0.0f);
  FillRotYMat4(bone_p, 0.0f, 1.0f, 2.0f, 3.0f);
  FillRotYMat4(bone_n, 0.0f, 1.8f, 2.0f, 3.0f);

  Native3DFrameData prev_d3d{}, cur_d3d{};
  prev_d3d.const_pool.assign(2u * kPackedFloats, 0.0f);
  cur_d3d.const_pool.assign(2u * kPackedFloats, 0.0f);
  // Write sentinel in packed slot 12 (unpredicted) to ensure patching never clobbers it.
  prev_d3d.const_pool[1u * kPackedFloats + 12u * 4u] = 7.75f;
  cur_d3d.const_pool[1u * kPackedFloats + 12u * 4u] = 7.75f;

  write_packed(prev_d3d.const_pool, 0u, 0u, cam_p);
  write_packed(prev_d3d.const_pool, kPackedFloats, 4u, cam_p);
  write_packed(prev_d3d.const_pool, kPackedFloats, 8u, bone_p);

  write_packed(cur_d3d.const_pool, 0u, 0u, cam_n);
  write_packed(cur_d3d.const_pool, kPackedFloats, 4u, cam_n);
  write_packed(cur_d3d.const_pool, kPackedFloats, 8u, bone_n);

  auto make_draw = [&](uint32_t vs_h, uint32_t off, uint64_t ib_key) {
    Draw3DCmd d{};
    d.vs_handle = vs_h;
    d.ps_handle = 0x200u;
    d.decl_hash = 0xABCDEu;
    d.index_count = 300u;
    d.is_indexed = true;
    d.ib_cache_key = ib_key;
    d.vs_const_offset = off;
    d.vs_const_count = kPackedFloats;
    d.vs_const_layout_hash = layout_hash;
    d.guest_rt_w = 1280u;
    d.guest_rt_h = 720u;
    d.vf_slots[0].vf_index = 95u;
    d.vf_slots[0].phys_addr = 0x10000u + off;
    return d;
  };
  prev_d3d.draws_3d.push_back(make_draw(10u, 0u, 0x1111u));
  prev_d3d.draws_3d.push_back(make_draw(20u, kPackedFloats, 0x2222u));
  cur_d3d.draws_3d.push_back(make_draw(10u, 0u, 0x1111u));
  cur_d3d.draws_3d.push_back(make_draw(20u, kPackedFloats, 0x2222u));

  auto meta_fn = [&](const Draw3DCmd& d, uint64_t& vs_key, uint64_t& ps_key, uint32_t& used_mask,
                     std::array<uint16_t, rex::gpu::unlocked::kPredRegCount>& out_slots) {
    vs_key = d.vs_handle;
    ps_key = d.ps_handle;
    out_slots = packed_slots;
    if (d.vs_handle == 10u) {
      used_mask = 0xFu;  // c21-24
    } else {
      used_mask = (0xFu << 4u) | (0xFu << 20u);  // c50-53 + c29-32
    }
  };

  NativeCaptureSlot prev_slot{}, cur_slot{};
  BuildNativeCaptureSlot(1u, prev_d3d, meta_fn, prev_slot);
  BuildNativeCaptureSlot(2u, cur_d3d, meta_fn, cur_slot);

  PairScratch pair_scratch{};
  CameraScratch cam_scratch{};
  std::vector<DrawConsts> view_cur, view_prev;
  std::vector<uint32_t> cur_partners;
  NativePredictedPlan plan{};
  BuildNativePredictedPlan(cur_slot, prev_slot, nullptr, {}, 1.0, pair_scratch, cam_scratch,
                           view_cur, view_prev, cur_partners, plan);
  CHECK(plan.status == StandDown::kNone);
  CHECK(plan.draws.size() == 2u);
  CHECK(plan.draws[0].partner == 0u);
  CHECK(plan.draws[1].partner == 1u);

  NativePredConstPatch patch{};
  PatchDrawConstantsForFraction(0.5f, cur_d3d, cur_slot, prev_slot, plan, patch);
  CHECK(patch.draw_override_offset[0] != UINT32_MAX);
  CHECK(patch.draw_override_offset[1] != UINT32_MAX);
  // Rigid cam draw c21-24 patched at packed slot 0..3: tx extrapolated from 0.0->0.4 at t=0.5 -> 0.6.
  const float* p_cam = patch.patched_const_pool.data() + patch.draw_override_offset[0] + 0u * 4u;
  CHECK(std::fabs(p_cam[12] - 0.6f) < 1e-4f);
  // Skinned draw: c29-32 at packed slot 4..7 (tx=0.6), bone0 c50-53 at packed slot 8..11 (tx=2.2),
  // and unpredicted sentinel at packed slot 12 preserved untouched!
  const float* p_vp = patch.patched_const_pool.data() + patch.draw_override_offset[1] + 4u * 4u;
  const float* p_bone = patch.patched_const_pool.data() + patch.draw_override_offset[1] + 8u * 4u;
  const float sentinel =
      patch.patched_const_pool[patch.draw_override_offset[1] + 12u * 4u];
  CHECK(std::fabs(p_vp[12] - 0.6f) < 1e-4f);
  CHECK(std::fabs(p_bone[12] - 2.2f) < 1e-4f);
  CHECK(std::fabs(sentinel - 7.75f) < 1e-6f);
}

}  // namespace

int main() {
  TestVsyncStanddownAndTargetExtraPasses();
  TestComputePredRegUsedMask();
  TestPredictPlanAndSharedConstOffsetNoConflict();
  TestCameraCutDrawStepDampAndFallback();
  TestAnalyzeFrameStatefulRts();
  TestDecidePredictedSlotActionLatencyInvariants();
  TestNativeBudgetGuardRampAndStepDown();
  TestWindowFocusAndSubmitStallPolicies();
  TestComputePredRegUsedMaskFromStaticUsage();
  TestBoneMatrixExtrapolationGuard();
  TestBoolAwarePredRegCfProgram();
  TestSe3MathAndRigidBoneExtrapolation();
  TestFastKickSkinnedShinAndRigidBootStayGlued();
  TestMirrorMatchAndPassIsolationPreventCrossPairing();
  TestCompactedConstPoolPredictionExtractionAndPatching();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
