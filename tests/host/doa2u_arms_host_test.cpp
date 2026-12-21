// Host test of src/doa4_doa2u_arms.cpp (DOA2U/DOA3 draw-time 2-bone arm proportion solver).
// Built by run_doa2u_arms_test.bat; prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
#include "../../src/doa4_doa2u_arms.h"

#include <bit>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <numbers>

namespace {
namespace arms = doa4::doa2u_arms;
namespace d2 = doa4::doa2u;

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                                                      \
  do {                                                                                   \
    ++g_checks;                                                                          \
    if (!(cond)) {                                                                       \
      ++g_failures;                                                                      \
      std::printf("FAIL line %d: %s\n", __LINE__, #cond);                                \
    }                                                                                    \
  } while (0)

bool Near(double a, double b, double tol) { return std::isfinite(a) && std::isfinite(b) && std::abs(a - b) <= tol; }

arms::Matrix Identity() { return {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}; }

arms::Matrix RotY(double rad) {
  const float c = float(std::cos(rad)), s = float(std::sin(rad));
  return {c, 0, -s, 0, 0, 1, 0, 0, s, 0, c, 0, 0, 0, 0, 1};
}

arms::Matrix RotX(double rad) {
  const float c = float(std::cos(rad)), s = float(std::sin(rad));
  return {1, 0, 0, 0, 0, c, s, 0, 0, -s, c, 0, 0, 0, 0, 1};
}

arms::Matrix RotZ(double rad) {
  const float c = float(std::cos(rad)), s = float(std::sin(rad));
  return {c, s, 0, 0, -s, c, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
}

// Column-major 4x4 multiply matching DOA4/doa2u_surface convention.
arms::Matrix Mul(const arms::Matrix& a, const arms::Matrix& b) {
  arms::Matrix out{};
  for (size_t col = 0; col < 4; ++col)
    for (size_t row = 0; row < 4; ++row)
      for (size_t k = 0; k < 4; ++k) out[col * 4 + row] += a[k * 4 + row] * b[col * 4 + k];
  return out;
}

arms::Vec3 XfPoint(const arms::Matrix& m, const arms::Vec3& v) {
  arms::Vec3 out{};
  for (size_t i = 0; i < 3; ++i)
    out[i] = m[i] * v[0] + m[4 + i] * v[1] + m[8 + i] * v[2] + m[12 + i];
  return out;
}

arms::Vec3 Col3(const arms::Matrix& m) { return {m[12], m[13], m[14]}; }

double Dist(const arms::Vec3& a, const arms::Vec3& b) {
  const double dx = double(a[0]) - b[0], dy = double(a[1]) - b[1], dz = double(a[2]) - b[2];
  return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// Build a valid DOA4-like arm rig on `chest` with shoulder angle (yaw/pitch), upper roll, elbow bend, forearm roll.
arms::SideMatrices BuildLiveArm(size_t side, const arms::Matrix& chest, const arms::SideNativePivots& d4,
                                double sh_pitch, double sh_yaw, double sh_roll, double elbow_bend, double f_roll) {
  const double sgn = arms::kSides[side].axis_sign;
  // Raw upper arm starts at chest * T(d4.shoulder) * RotZ(sh_pitch) * RotY(sh_yaw) * RotX(sh_roll)
  arms::Matrix ru = Mul(chest, Mul(RotZ(sh_pitch), Mul(RotY(sh_yaw), RotX(sh_roll))));
  const auto r0 = XfPoint(chest, d4.shoulder);
  ru[12] = r0[0];
  ru[13] = r0[1];
  ru[14] = r0[2];

  // Aligned upper arm differs from raw_upper by a pure local-X roll; twisted upper arm is half that roll.
  arms::Matrix au = Mul(ru, RotX(0.6));
  au[12] = r0[0];
  au[13] = r0[1];
  au[14] = r0[2];
  arms::Matrix u = Mul(ru, RotX(0.3));
  u[12] = r0[0];
  u[13] = r0[1];
  u[14] = r0[2];

  // Raw forearm bends forward (+Z) around local Y so elbow points backward (-Z), matching DOA4 IK.
  arms::Matrix rf = Mul(ru, RotY(-sgn * elbow_bend));
  const auto e0 = XfPoint(ru, d4.elbow);
  rf[12] = e0[0];
  rf[13] = e0[1];
  rf[14] = e0[2];

  arms::Matrix af = Mul(rf, RotX(f_roll));
  af[12] = e0[0];
  af[13] = e0[1];
  af[14] = e0[2];
  arms::Matrix f = Mul(rf, RotX(0.5 * f_roll));
  f[12] = e0[0];
  f[13] = e0[1];
  f[14] = e0[2];

  arms::Matrix h = Mul(af, RotZ(0.2));
  const auto w0 = XfPoint(rf, d4.wrist);
  h[12] = w0[0];
  h[13] = w0[1];
  h[14] = w0[2];

  return {u, ru, au, f, rf, af, h};
}

d2::Object MakeSplineObj(uint32_t so, uint32_t b1, uint32_t b2, const arms::Vec3& pivot, size_t n_w16,
                         double noise = 0.0) {
  d2::Object o{};
  o.source_object = so;
  o.bone1 = b1;
  o.bone2 = b2;
  o.kind = 1;
  o.rest.resize(n_w16 + 2);
  d2::Group g16{16, {}};
  for (size_t i = 0; i < n_w16; ++i) {
    const double px = 0.02 * double(i) - 0.03;
    const double py = -0.05 + 0.01 * double(i);
    const double pz = 0.01 * double(int(i % 3) - 1);
    o.rest[i] = {{px, py, pz}, {0, 1, 0}};
    const double err = (i == 0) ? noise : 0.0;
    d2::Record rec{{{px + pivot[0] + err, py + pivot[1], pz + pivot[2]}, {0, 1, 0}}, {uint32_t(i)}};
    g16.records.push_back(std::move(rec));
  }
  o.groups.push_back(std::move(g16));
  return o;
}

void TestDerivePivots() {
  // 1. Complete Ein surface: recovers exact DOA2U/DOA3 pivots.
  d2::Surface surf{};
  surf.objects.push_back(MakeSplineObj(5, 8, 0, {+0.1540f, +0.2331f, -0.0217f}, 12));
  surf.objects.push_back(MakeSplineObj(19, 14, 0, {-0.1540f, +0.2331f, -0.0217f}, 12));
  surf.objects.push_back(MakeSplineObj(6, 4, 8, {+0.3150f, 0.0f, 0.0f}, 10));
  surf.objects.push_back(MakeSplineObj(20, 10, 14, {-0.3150f, 0.0f, 0.0f}, 10));
  surf.objects.push_back(MakeSplineObj(16, 5, 24, {+0.2745f, 0.0f, 0.0f}, 8));
  surf.objects.push_back(MakeSplineObj(30, 11, 25, {-0.2745f, 0.0f, 0.0f}, 8));

  const auto piv = arms::DerivePivots(surf);
  CHECK(piv.has_value());
  CHECK(piv->sides[0].has_shoulder && piv->sides[0].has_elbow && piv->sides[0].has_wrist);
  CHECK(piv->sides[1].has_shoulder && piv->sides[1].has_elbow && piv->sides[1].has_wrist);
  CHECK(Near(piv->sides[0].shoulder[0], +0.1540, 1e-5));
  CHECK(Near(piv->sides[0].shoulder[1], +0.2331, 1e-5));
  CHECK(Near(piv->sides[0].shoulder[2], -0.0217, 1e-5));
  CHECK(Near(piv->sides[0].elbow[0], +0.3150, 1e-5));
  CHECK(Near(piv->sides[0].wrist[0], +0.2745, 1e-5));
  CHECK(Near(piv->sides[1].shoulder[0], -0.1540, 1e-5));
  CHECK(Near(piv->sides[1].elbow[0], -0.3150, 1e-5));
  CHECK(Near(piv->sides[1].wrist[0], -0.2745, 1e-5));

  // 2. Partial surface (like DOA3 bas01 using (5,4)/(11,10) wrist fallback, or Ryu missing shoulders): derives only present joints.
  d2::Surface partial{};
  partial.objects.push_back(MakeSplineObj(6, 4, 8, {+0.2743f, 0.0f, 0.0f}, 8));
  partial.objects.push_back(MakeSplineObj(20, 10, 14, {-0.2743f, 0.0f, 0.0f}, 8));
  partial.objects.push_back(MakeSplineObj(16, 5, 4, {+0.2743f, 0.0f, 0.0f}, 6));
  partial.objects.push_back(MakeSplineObj(30, 11, 10, {-0.2743f, 0.0f, 0.0f}, 6));
  const auto pp = arms::DerivePivots(partial);
  CHECK(pp.has_value());
  CHECK(!pp->sides[0].has_shoulder && pp->sides[0].has_elbow && pp->sides[0].has_wrist);
  CHECK(!pp->sides[1].has_shoulder && pp->sides[1].has_elbow && pp->sides[1].has_wrist);
  CHECK(Near(pp->sides[0].wrist[0], +0.2743, 1e-5));
  CHECK(Near(pp->sides[1].wrist[0], -0.2743, 1e-5));

  // 3. Noisy spread > 2mm rejected cleanly.
  d2::Surface noisy{};
  noisy.objects.push_back(MakeSplineObj(5, 8, 0, {+0.1540f, +0.2331f, -0.0217f}, 5, 0.01));
  CHECK(!arms::DerivePivots(noisy).has_value());

  // 4. Empty / non-arm surface returns nullopt.
  d2::Surface empty{};
  empty.objects.push_back(MakeSplineObj(17, 1, 0, {0.0f, +0.3000f, -0.0240f}, 10));
  CHECK(!arms::DerivePivots(empty).has_value());

  // 5. Wrong sign on Left shoulder (-X) rejected.
  d2::Surface bad_sign{};
  bad_sign.objects.push_back(MakeSplineObj(5, 8, 0, {-0.1540f, +0.2331f, -0.0217f}, 10));
  CHECK(!arms::DerivePivots(bad_sign).has_value());
}

void TestModelGuardAndSolve() {
  // Real Ein dimensions (DOA4 vs DOA2U/DOA3).
  const arms::SideNativePivots d4L{{+0.1850f, +0.2800f, -0.0300f}, {+0.2650f, 0.0f, 0.0f}, {+0.2650f, 0.0f, 0.0f}};
  const arms::SideNativePivots d4R{{-0.1850f, +0.2800f, -0.0300f}, {-0.2650f, 0.0f, 0.0f}, {-0.2650f, 0.0f, 0.0f}};
  const arms::SidePivots srcL{true, true, true, {+0.1540f, +0.2331f, -0.0217f}, {+0.3150f, 0.0f, 0.0f}, {+0.2745f, 0.0f, 0.0f}};
  const arms::SidePivots srcR{true, true, true, {-0.1540f, +0.2331f, -0.0217f}, {-0.3150f, 0.0f, 0.0f}, {-0.2745f, 0.0f, 0.0f}};

  arms::Matrix chest = Mul(RotY(0.45), RotX(-0.15));
  chest[12] = 0.25f;
  chest[13] = 1.08f;
  chest[14] = -0.10f;

  // Test across bent pose, straight T-pose (elbow_bend=0), and near-straight pose (elbow_bend=0.01).
  for (double bend : {0.0, 0.005, 0.85, 1.8}) {
    for (size_t side = 0; side < 2; ++side) {
      const auto& d4 = side == 0 ? d4L : d4R;
      const auto& src = side == 0 ? srcL : srcR;
      const auto live = BuildLiveArm(side, chest, d4, 0.25, -0.35, 0.4, bend, -0.5);
      CHECK(arms::ModelHoldsSide(chest, live, d4));

      arms::SideMatrices out{};
      CHECK(arms::SolveSide(side, chest, live, d4, src, out));

      // Shoulder root sits at exact DOA2U/DOA3 chest socket on all 3 upper-arm bones.
      const auto exp_r0 = XfPoint(chest, src.shoulder);
      CHECK(Dist(Col3(out[0]), exp_r0) < 1e-4);
      CHECK(Dist(Col3(out[1]), exp_r0) < 1e-4);
      CHECK(Dist(Col3(out[2]), exp_r0) < 1e-4);

      // Elbow sits at exact source upper-arm length along out[raw_upper]'s X axis, shared by all 3 forearm bones.
      const auto exp_e = XfPoint(out[1], src.elbow);
      CHECK(Dist(Col3(out[3]), exp_e) < 1e-4);
      CHECK(Dist(Col3(out[4]), exp_e) < 1e-4);
      CHECK(Dist(Col3(out[5]), exp_e) < 1e-4);

      // Wrist sits at exact source forearm length along out[raw_forearm]'s X axis AND matches DOA4's live wrist!
      const auto exp_w = XfPoint(out[4], src.wrist);
      CHECK(Dist(Col3(out[6]), exp_w) < 1e-4);
      CHECK(Dist(Col3(out[6]), Col3(live[6])) < 1e-4);  // Ein's longer arm reaches live wrist with 0.0mm error!

      // Hand rotation untouched (bit-equal).
      for (size_t k = 0; k < 12; ++k) CHECK(out[6][k] == live[6][k]);

      // Upper-arm and forearm roll angle (raw^T * aligned) preserved!
      auto rel_roll = [](const arms::Matrix& raw, const arms::Matrix& aligned) {
        double c = 0, s = 0;
        for (size_t i = 0; i < 3; ++i) {
          c += double(raw[4 + i]) * aligned[4 + i];
          s += double(raw[4 + i]) * aligned[8 + i];
        }
        return std::atan2(s, c);
      };
      CHECK(Near(rel_roll(out[1], out[2]), rel_roll(live[1], live[2]), 1e-4));
      CHECK(Near(rel_roll(out[4], out[5]), rel_roll(live[4], live[5]), 1e-4));
    }
  }

  // Near-straight pole continuity: a sub-2mm opposite-sign noise bend must not flip the elbow hemisphere vs straight T-pose.
  {
    const auto live_zero = BuildLiveArm(0, chest, d4L, 0.25, -0.35, 0.4, 0.0, -0.5);
    const auto live_tiny_neg = BuildLiveArm(0, chest, d4L, 0.25, -0.35, 0.4, -0.004, -0.5);
    arms::SideMatrices out_zero{}, out_tiny{};
    CHECK(arms::SolveSide(0, chest, live_zero, d4L, srcL, out_zero));
    CHECK(arms::SolveSide(0, chest, live_tiny_neg, d4L, srcL, out_tiny));
    CHECK(Dist(Col3(out_zero[4]), Col3(out_tiny[4])) < 5e-3);
  }

  // Over-extended reach (Bass throwing straight punch: DOA2U arm 35.8mm shorter than DOA4): clamps cleanly without NaN or detach.
  const arms::SideNativePivots bass4L{{+0.2040f, +0.3087f, -0.0331f}, {+0.2922f, 0.0f, 0.0f}, {+0.2922f, 0.0f, 0.0f}};
  const arms::SidePivots bass2L{true, true, true, {+0.2132f, +0.2500f, -0.0185f}, {+0.2743f, 0.0f, 0.0f}, {+0.2743f, 0.0f, 0.0f}};
  const auto bass_live = BuildLiveArm(0, chest, bass4L, 0.0, 0.0, 0.0, 0.0, 0.0);
  arms::SideMatrices bass_out{};
  CHECK(arms::ModelHoldsSide(chest, bass_live, bass4L));
  CHECK(arms::SolveSide(0, chest, bass_live, bass4L, bass2L, bass_out));
  CHECK(Dist(Col3(bass_out[4]), XfPoint(bass_out[1], bass2L.elbow)) < 1e-4);
  CHECK(Dist(Col3(bass_out[6]), XfPoint(bass_out[4], bass2L.wrist)) < 1e-4);

  // Matching dimensions (female fighter, 0mm delta) -> SolveSide returns false (exact no-op).
  const arms::SidePivots exact_match{true, true, true, d4L.shoulder, d4L.elbow, d4L.wrist};
  const auto live_match = BuildLiveArm(0, chest, d4L, 0.2, 0.1, 0.0, 0.7, 0.0);
  arms::SideMatrices dummy{};
  CHECK(!arms::SolveSide(0, chest, live_match, d4L, exact_match, dummy));

  // Model guard rejects detached shoulder, detached elbow, non-coincident aligned bone, and NaN.
  auto bad = live_match;
  bad[1][12] += 0.01f;
  CHECK(!arms::ModelHoldsSide(chest, bad, d4L));
  bad = live_match;
  bad[4][13] += 0.01f;
  CHECK(!arms::ModelHoldsSide(chest, bad, d4L));
  bad = live_match;
  bad[2][12] += 0.005f;
  CHECK(!arms::ModelHoldsSide(chest, bad, d4L));
  bad = live_match;
  bad[6][12] = std::numeric_limits<float>::quiet_NaN();
  CHECK(!arms::ModelHoldsSide(chest, bad, d4L));
}

void TestWindowAndGuard() {
  arms::Window win{};
  arms::BankWords pristine{};
  arms::BankWords moved{};
  for (size_t b = 0; b < arms::kBoneCount; ++b) {
    for (size_t k = 0; k < 16; ++k) {
      pristine[b][k] = uint32_t(0x3F800000u + b * 100u + k);
      moved[b][k] = uint32_t(0x40000000u + b * 100u + k);
    }
  }
  const uint16_t left_mask = (1u << 2) | (1u << 12) | (1u << 8) | (1u << 0) | (1u << 10) | (1u << 6) | (1u << 1);
  // Closed End counts unpaired.
  arms::BankWords restored{};
  CHECK(win.End(pristine, restored) == 0);
  CHECK(win.unpaired == 1);

  win.Begin(pristine, moved, left_mask);
  CHECK(win.open && win.stale == 0);
  // GuardBone returns pristine for moved left bone, live for untouched right bone.
  CHECK(win.GuardBone(2, moved[2]) == pristine[2]);
  CHECK(win.GuardBone(5, pristine[5]) == pristine[5]);

  // Source recovers pristine if restore was lost.
  arms::BankWords now = pristine;
  for (size_t b = 0; b < arms::kBoneCount; ++b)
    if (left_mask & (1u << b)) now[b] = moved[b];
  CHECK(win.Source(now) == pristine);

  // If the game overwrote one moved bone (bone index 0), End leaves it alone and increments rewritten.
  now[0][12] = 0xDEADBEEFu;
  const uint16_t to_write = win.End(now, restored);
  CHECK(!win.open);
  CHECK(win.rewritten == 1);
  CHECK((to_write & (1u << 0)) == 0);
  CHECK((to_write & (1u << 2)) != 0);
  CHECK(restored[2] == pristine[2]);
  CHECK(restored[0][12] == 0xDEADBEEFu);

  // WindowIndexForBone checks.
  for (size_t i = 0; i < arms::kBoneCount; ++i) {
    const auto idx = arms::WindowIndexForBone(arms::kMovedBones[i]);
    CHECK(idx.has_value() && *idx == i);
  }
  CHECK(!arms::WindowIndexForBone(0).has_value());
  CHECK(!arms::WindowIndexForBone(1).has_value());
  CHECK(!arms::WindowIndexForBone(17).has_value());
}

void TestPivotCompletionAndFallback() {
  // 1. PackPrefix parsing.
  {
    const std::vector<std::string> d2 = {"doa2u/ryu01 ryu01-pv.tpr", "doa2u/ryu01_alt ryu01-pv.tpr"};
    const std::vector<std::string> d3 = {"doa3/ryu00 ryu00-pv.tpr"};
    const std::vector<std::string> mixed = {"doa2u/ryu01 ryu01-pv.tpr", "doa3/ryu01 ryu01-pv.tpr"};
    const std::vector<std::string> bare = {"ryu01-pv.tpr"};
    const std::vector<std::string> leading = {"/ryu01-pv.tpr"};
    const std::vector<std::string> empty = {};
    CHECK(arms::PackPrefix(d2) == "doa2u");
    CHECK(arms::PackPrefix(d3) == "doa3");
    CHECK(arms::PackPrefix(mixed).empty());
    CHECK(arms::PackPrefix(bare).empty());
    CHECK(arms::PackPrefix(leading).empty());
    CHECK(arms::PackPrefix(empty).empty());
  }

  // 2. FillMissingFrom fills only missing joints and never overwrites already-derived ones.
  {
    arms::ArmPivots dst{};
    dst.sides[0].has_elbow = true;
    dst.sides[0].elbow = {+0.3000f, 0.0f, 0.0f};
    arms::ArmPivots donor{};
    donor.sides[0].has_shoulder = true;
    donor.sides[0].shoulder = {+0.1800f, +0.2600f, 0.0f};
    donor.sides[0].has_elbow = true;
    donor.sides[0].elbow = {+0.2500f, 0.0f, 0.0f};
    donor.sides[0].has_wrist = true;
    donor.sides[0].wrist = {std::numeric_limits<float>::quiet_NaN(), 0.0f, 0.0f};
    CHECK(arms::FillMissingFrom(dst, donor));
    CHECK(dst.sides[0].has_shoulder && Near(dst.sides[0].shoulder[0], +0.1800, 1e-6));
    CHECK(Near(dst.sides[0].elbow[0], +0.3000, 1e-6));  // preserved
    CHECK(!dst.sides[0].has_wrist);                     // NaN ignored
    CHECK(!arms::FillMissingFrom(dst, donor));          // idempotent
  }

  // 3. CharacterShoulderFallback returns authentic DOA2U/DOA3 Ryu shoulders only for character 4.
  {
    const auto ryu_fb = arms::CharacterShoulderFallback(4);
    CHECK(ryu_fb.has_value());
    CHECK(ryu_fb->sides[0].has_shoulder && !ryu_fb->sides[0].has_elbow && !ryu_fb->sides[0].has_wrist);
    CHECK(ryu_fb->sides[1].has_shoulder && !ryu_fb->sides[1].has_elbow && !ryu_fb->sides[1].has_wrist);
    CHECK(Near(ryu_fb->sides[0].shoulder[0], +0.1800, 1e-6));
    CHECK(Near(ryu_fb->sides[0].shoulder[1], +0.2600, 1e-6));
    CHECK(Near(ryu_fb->sides[0].shoulder[2], 0.0, 1e-6));
    CHECK(Near(ryu_fb->sides[1].shoulder[0], -0.1800, 1e-6));
    CHECK(!arms::CharacterShoulderFallback(0).has_value());
    CHECK(!arms::CharacterShoulderFallback(6).has_value());
    CHECK(!arms::CharacterShoulderFallback(0xFF).has_value());
  }

  // 4. Sibling completion within (pack, character), pack isolation, disagreement rejection, and Ryu fallback.
  {
    // doa3/ryu00 missing shoulder & wrist; doa3/ryu01 & doa3/ryu02 have all 3 joints.
    std::optional<arms::ArmPivots> d3_ryu00 = arms::ArmPivots{{{
        {false, true, false, {}, {+0.3000f, 0.0f, 0.0f}, {}},
        {false, true, false, {}, {-0.3000f, 0.0f, 0.0f}, {}},
    }}};
    std::optional<arms::ArmPivots> d3_ryu01 = arms::ArmPivots{{{
        {true, true, true, {+0.1800f, +0.2600f, 0.0f}, {+0.3000f, 0.0f, 0.0f}, {+0.2486f, 0.0f, 0.0f}},
        {true, true, true, {-0.1800f, +0.2600f, 0.0f}, {-0.3000f, 0.0f, 0.0f}, {-0.2486f, 0.0f, 0.0f}},
    }}};
    // doa2u/ryu01 & doa2u/ryu03 loaded with duplicate-hiding (no doa2u/ryu08): neither has shoulders!
    std::optional<arms::ArmPivots> d2_ryu01 = arms::ArmPivots{{{
        {false, true, true, {}, {+0.3000f, 0.0f, 0.0f}, {+0.2486f, 0.0f, 0.0f}},
        {false, true, true, {}, {-0.3000f, 0.0f, 0.0f}, {-0.2486f, 0.0f, 0.0f}},
    }}};
    // Custom pack for Ryu must NOT get DOA2U/DOA3 shoulder fallback.
    std::optional<arms::ArmPivots> custom_ryu = arms::ArmPivots{{{
        {false, true, true, {}, {+0.2650f, 0.0f, 0.0f}, {+0.2650f, 0.0f, 0.0f}},
        {false, true, true, {}, {-0.2650f, 0.0f, 0.0f}, {-0.2650f, 0.0f, 0.0f}},
    }}};
    // doa3 Bass: bas01 missing wrist gets wrist from bas00; doa2u Bass (missing wrist) stays untouched (no cross-pack).
    std::optional<arms::ArmPivots> d3_bas00 = arms::ArmPivots{{{
        {true, true, true, {+0.2132f, +0.2500f, -0.0185f}, {+0.2743f, 0.0f, 0.0f}, {+0.2743f, 0.0f, 0.0f}},
        {true, true, true, {-0.2132f, +0.2500f, -0.0185f}, {-0.2743f, 0.0f, 0.0f}, {-0.2743f, 0.0f, 0.0f}},
    }}};
    std::optional<arms::ArmPivots> d3_bas01 = arms::ArmPivots{{{
        {true, true, false, {+0.2132f, +0.2500f, -0.0185f}, {+0.2743f, 0.0f, 0.0f}, {}},
        {true, true, false, {-0.2132f, +0.2500f, -0.0185f}, {-0.2743f, 0.0f, 0.0f}, {}},
    }}};
    std::optional<arms::ArmPivots> d2_bas01 = arms::ArmPivots{{{
        {true, true, false, {+0.2132f, +0.2500f, -0.0185f}, {+0.2743f, 0.0f, 0.0f}, {}},
        {true, true, false, {-0.2132f, +0.2500f, -0.0185f}, {-0.2743f, 0.0f, 0.0f}, {}},
    }}};
    // Disagreement guard: two siblings of char 9 disagree on wrist by 10mm -> third sibling does NOT inherit wrist.
    std::optional<arms::ArmPivots> dis_a = arms::ArmPivots{{{
        {true, true, true, {+0.15f, +0.23f, 0.0f}, {+0.28f, 0.0f, 0.0f}, {+0.25f, 0.0f, 0.0f}},
        {true, true, true, {-0.15f, +0.23f, 0.0f}, {-0.28f, 0.0f, 0.0f}, {-0.25f, 0.0f, 0.0f}},
    }}};
    std::optional<arms::ArmPivots> dis_b = arms::ArmPivots{{{
        {true, true, true, {+0.15f, +0.23f, 0.0f}, {+0.28f, 0.0f, 0.0f}, {+0.26f, 0.0f, 0.0f}},
        {true, true, true, {-0.15f, +0.23f, 0.0f}, {-0.28f, 0.0f, 0.0f}, {-0.26f, 0.0f, 0.0f}},
    }}};
    std::optional<arms::ArmPivots> dis_c = arms::ArmPivots{{{
        {false, true, false, {}, {+0.28f, 0.0f, 0.0f}, {}},
        {false, true, false, {}, {-0.28f, 0.0f, 0.0f}, {}},
    }}};

    std::vector<arms::PackagePivotEntry> entries = {
        {"doa3", 4, &d3_ryu00},
        {"doa3", 4, &d3_ryu01},
        {"doa2u", 4, &d2_ryu01},
        {"custom", 4, &custom_ryu},
        {"doa3", 1, &d3_bas00},
        {"doa3", 1, &d3_bas01},
        {"doa2u", 1, &d2_bas01},
        {"doa3", 9, &dis_a},
        {"doa3", 9, &dis_b},
        {"doa3", 9, &dis_c},
    };
    const size_t completed = arms::CompletePackagePivots(entries);
    CHECK(completed == 4);  // d3_ryu00, d2_ryu01, d3_bas01, dis_c

    CHECK(d3_ryu00->sides[0].has_shoulder && d3_ryu00->sides[0].has_wrist);
    CHECK(Near(d3_ryu00->sides[0].shoulder[1], +0.2600, 1e-6));
    CHECK(Near(d3_ryu00->sides[0].wrist[0], +0.2486, 1e-6));

    CHECK(d2_ryu01->sides[0].has_shoulder && d2_ryu01->sides[1].has_shoulder);
    CHECK(Near(d2_ryu01->sides[0].shoulder[0], +0.1800, 1e-6));
    CHECK(Near(d2_ryu01->sides[0].shoulder[1], +0.2600, 1e-6));
    CHECK(Near(d2_ryu01->sides[0].shoulder[2], 0.0, 1e-6));
    CHECK(Near(d2_ryu01->sides[1].shoulder[0], -0.1800, 1e-6));

    CHECK(!custom_ryu->sides[0].has_shoulder && !custom_ryu->sides[1].has_shoulder);
    CHECK(d3_bas01->sides[0].has_wrist && Near(d3_bas01->sides[0].wrist[0], +0.2743, 1e-6));
    CHECK(!d2_bas01->sides[0].has_wrist && !d2_bas01->sides[1].has_wrist);

    CHECK(dis_c->sides[0].has_shoulder && Near(dis_c->sides[0].shoulder[0], +0.15, 1e-6));
    CHECK(!dis_c->sides[0].has_wrist && !dis_c->sides[1].has_wrist);  // disagreed by 10mm > 2mm

    // Solving Ryu's live DOA4 arm with completed DOA2U shoulders moves shoulder down 2.0 cm and forward 3.0 cm.
    const arms::SideNativePivots ryu_d4_r{{-0.1850f, +0.2800f, -0.0300f}, {-0.2650f, 0.0f, 0.0f}, {-0.2650f, 0.0f, 0.0f}};
    const arms::Matrix chest = Identity();
    const auto live_r = BuildLiveArm(1, chest, ryu_d4_r, 0.15, 0.25, 0.1, 0.7, -0.2);
    CHECK(arms::ModelHoldsSide(chest, live_r, ryu_d4_r));
    arms::SideMatrices solved_r{};
    CHECK(arms::SolveSide(1, chest, live_r, ryu_d4_r, d2_ryu01->sides[1], solved_r));
    CHECK(Near(solved_r[1][12], -0.1800, 1e-4));
    CHECK(Near(solved_r[1][13], +0.2600, 1e-4));  // 20mm lower than DOA4's +0.2800
    CHECK(Near(solved_r[1][14], 0.0000, 1e-4));   // 30mm forward of DOA4's -0.0300
    CHECK(Dist(Col3(solved_r[6]), Col3(live_r[6])) < 1e-4);
  }
}
}  // namespace

int main() {
  TestDerivePivots();
  TestModelGuardAndSolve();
  TestWindowAndGuard();
  TestPivotCompletionAndFallback();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
