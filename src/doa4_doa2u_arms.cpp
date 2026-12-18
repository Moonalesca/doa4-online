// DOA2U/DOA3 draw-time 2-bone arm proportion solver (DOA4 Online's own code): see doa4_doa2u_arms.h.
#include "doa4_doa2u_arms.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <vector>

namespace doa4::doa2u_arms {
namespace {

using DVec3 = std::array<double, 3>;
using DMat3 = std::array<double, 9>;  // column-major 3x3: col c is [c*3 + 0..2]

bool FiniteVec3(const Vec3& v) {
  return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]);
}

bool FiniteMatrix(const Matrix& m) {
  for (float v : m) {
    if (!std::isfinite(v)) return false;
  }
  return true;
}

DVec3 ToDouble(const Vec3& v) { return {double(v[0]), double(v[1]), double(v[2])}; }
DVec3 Add(const DVec3& a, const DVec3& b) { return {a[0] + b[0], a[1] + b[1], a[2] + b[2]}; }
DVec3 Sub(const DVec3& a, const DVec3& b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
DVec3 Scale(const DVec3& a, double s) { return {a[0] * s, a[1] * s, a[2] * s}; }
double Dot(const DVec3& a, const DVec3& b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
DVec3 Cross(const DVec3& a, const DVec3& b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}
double Norm(const DVec3& a) { return std::sqrt(Dot(a, a)); }

DVec3 Normalize(const DVec3& a, const DVec3& fallback) {
  const double n = Norm(a);
  if (!std::isfinite(n) || n <= 1e-12) return fallback;
  return Scale(a, 1.0 / n);
}

DVec3 Col(const Matrix& m, size_t c) {
  return {double(m[c * 4 + 0]), double(m[c * 4 + 1]), double(m[c * 4 + 2])};
}

DVec3 TransformPoint(const Matrix& m, const DVec3& p) {
  DVec3 out{};
  for (size_t i = 0; i < 3; ++i) {
    out[i] = double(m[i]) * p[0] + double(m[4 + i]) * p[1] + double(m[8 + i]) * p[2] + double(m[12 + i]);
  }
  return out;
}

// Column-major 3x3 minimal rotation Q such that Q * a == b (for unit vectors a, b).
DMat3 MinimalRotation(const DVec3& a, const DVec3& b) {
  const double c = std::clamp(Dot(a, b), -1.0, 1.0);
  if (c > 1.0 - 1e-10) {
    return {1, 0, 0, 0, 1, 0, 0, 0, 1};
  }
  if (c < -1.0 + 1e-10) {
    const DVec3 ref = (std::abs(a[1]) < 0.9) ? DVec3{0.0, 1.0, 0.0} : DVec3{1.0, 0.0, 0.0};
    const DVec3 p = Normalize(Cross(a, ref), {1.0, 0.0, 0.0});
    // 180-degree rotation around unit axis p: Q = 2 p p^T - I.
    DMat3 q{};
    for (size_t col = 0; col < 3; ++col) {
      for (size_t row = 0; row < 3; ++row) {
        q[col * 3 + row] = 2.0 * p[row] * p[col] - (col == row ? 1.0 : 0.0);
      }
    }
    return q;
  }
  const DVec3 k = Normalize(Cross(a, b), {0.0, 1.0, 0.0});
  const double s = std::sqrt(std::max(0.0, 1.0 - c * c));
  const double omc = 1.0 - c;
  // Rodrigues: Q = I + s [k]_x + (1 - c) ([k]_x)^2 = c I + (1-c) k k^T + s [k]_x.
  // Stored column-major: q[col * 3 + row].
  DMat3 q{};
  q[0] = c + omc * k[0] * k[0];
  q[1] = omc * k[1] * k[0] + s * k[2];
  q[2] = omc * k[2] * k[0] - s * k[1];

  q[3] = omc * k[0] * k[1] - s * k[2];
  q[4] = c + omc * k[1] * k[1];
  q[5] = omc * k[2] * k[1] + s * k[0];

  q[6] = omc * k[0] * k[2] + s * k[1];
  q[7] = omc * k[1] * k[2] - s * k[0];
  q[8] = c + omc * k[2] * k[2];
  return q;
}

DVec3 MulMat3Vec(const DMat3& q, const DVec3& v) {
  return {
      q[0] * v[0] + q[3] * v[1] + q[6] * v[2],
      q[1] * v[0] + q[4] * v[1] + q[7] * v[2],
      q[2] * v[0] + q[5] * v[1] + q[8] * v[2],
  };
}

// Left-multiply columns 0..2 of `src` by Q and write `translation` into column 3 (preserving row 3 = [0,0,0,1]).
Matrix ApplySwingAndTranslation(const Matrix& src, const DMat3& q, const DVec3& translation) {
  Matrix out = src;
  for (size_t col = 0; col < 3; ++col) {
    const DVec3 r = MulMat3Vec(q, Col(src, col));
    out[col * 4 + 0] = float(r[0]);
    out[col * 4 + 1] = float(r[1]);
    out[col * 4 + 2] = float(r[2]);
  }
  out[12] = float(translation[0]);
  out[13] = float(translation[1]);
  out[14] = float(translation[2]);
  return out;
}

std::optional<Vec3> DeriveJoint(const doa2u::Surface& surface, uint32_t bone1, uint32_t bone2, double expected_x_sign,
                                bool pure_x_bone) {
  std::vector<DVec3> samples;
  for (const auto& obj : surface.objects) {
    if (obj.kind != 1 || obj.bone1 != bone1 || obj.bone2 != bone2) continue;
    for (const auto& group : obj.groups) {
      if (group.weight != 16) continue;
      for (const auto& rec : group.records) {
        for (uint32_t dst : rec.destinations) {
          if (dst >= obj.rest.size()) continue;
          const DVec3 d{
              rec.value.position[0] - obj.rest[dst].position[0],
              rec.value.position[1] - obj.rest[dst].position[1],
              rec.value.position[2] - obj.rest[dst].position[2],
          };
          if (!std::isfinite(d[0]) || !std::isfinite(d[1]) || !std::isfinite(d[2])) return std::nullopt;
          samples.push_back(d);
        }
      }
    }
  }
  if (samples.size() < kMinDeriveSamples) return std::nullopt;

  DVec3 median{};
  std::vector<double> axis(samples.size());
  for (size_t c = 0; c < 3; ++c) {
    for (size_t i = 0; i < samples.size(); ++i) axis[i] = samples[i][c];
    const size_t mid = axis.size() / 2;
    std::nth_element(axis.begin(), axis.begin() + mid, axis.end());
    median[c] = axis[mid];
    if ((axis.size() & 1u) == 0u) {
      const double lo = *std::max_element(axis.begin(), axis.begin() + mid);
      median[c] = 0.5 * (lo + median[c]);
    }
    if (!std::isfinite(median[c]) || std::abs(median[c]) > double(kMaxPivotCoord)) return std::nullopt;
  }

  for (const auto& s : samples) {
    if (Norm(Sub(s, median)) > double(kDeriveSpreadTolerance)) return std::nullopt;
  }

  if (expected_x_sign * median[0] <= 0.0) return std::nullopt;
  if (pure_x_bone) {
    if (std::abs(median[0]) < double(kMinBoneLength)) return std::nullopt;
    if (std::abs(median[1]) > double(kDeriveAxisTolerance) || std::abs(median[2]) > double(kDeriveAxisTolerance)) {
      return std::nullopt;
    }
    // Canonical pure-X bone length vector (matches DOA2U/DOA3/DOA4 arm bone tables).
    return Vec3{float(median[0]), 0.0f, 0.0f};
  }
  return Vec3{float(median[0]), float(median[1]), float(median[2])};
}

bool NearVec3(const DVec3& a, const DVec3& b, double tol) {
  return std::abs(a[0] - b[0]) <= tol && std::abs(a[1] - b[1]) <= tol && std::abs(a[2] - b[2]) <= tol;
}

double MaxAbsDiff(const Vec3& a, const Vec3& b) {
  return std::max({std::abs(double(a[0]) - b[0]), std::abs(double(a[1]) - b[1]), std::abs(double(a[2]) - b[2])});
}

}  // namespace

std::optional<ArmPivots> DerivePivots(const doa2u::Surface& surface) {
  ArmPivots out{};
  for (size_t s = 0; s < 2; ++s) {
    const auto& spec = kSides[s];
    auto& dst = out.sides[s];
    if (auto sh = DeriveJoint(surface, spec.upper, 0, spec.axis_sign, false)) {
      dst.has_shoulder = true;
      dst.shoulder = *sh;
    }
    if (auto el = DeriveJoint(surface, spec.forearm, spec.upper, spec.axis_sign, true)) {
      dst.has_elbow = true;
      dst.elbow = *el;
    }
    auto wr = DeriveJoint(surface, spec.hand, spec.aligned_forearm, spec.axis_sign, true);
    if (!wr) wr = DeriveJoint(surface, spec.hand, spec.forearm, spec.axis_sign, true);
    if (wr) {
      dst.has_wrist = true;
      dst.wrist = *wr;
    }
  }
  if (!out.Any()) return std::nullopt;
  return out;
}

std::optional<size_t> WindowIndexForBone(uint32_t bone) {
  for (size_t i = 0; i < kBoneCount; ++i) {
    if (kMovedBones[i] == bone) return i;
  }
  return std::nullopt;
}

bool ModelHoldsSide(const Matrix& chest, const SideMatrices& live, const SideNativePivots& d4) {
  if (!FiniteMatrix(chest)) return false;
  if (!FiniteVec3(d4.shoulder) || !FiniteVec3(d4.elbow) || !FiniteVec3(d4.wrist)) return false;
  if (std::abs(d4.elbow[0]) < kMinBoneLength || std::abs(d4.wrist[0]) < kMinBoneLength) return false;
  for (const auto& m : live) {
    if (!FiniteMatrix(m)) return false;
  }
  const DVec3 r0 = Col(live[1], 3);  // raw_upper
  const DVec3 e0 = Col(live[4], 3);  // raw_forearm
  const DVec3 w0 = Col(live[6], 3);  // hand
  // Upper-arm trio (u, ru, au) and forearm trio (f, rf, af) must share their joint positions.
  if (!NearVec3(Col(live[0], 3), r0, kCoincidentTolerance)) return false;
  if (!NearVec3(Col(live[2], 3), r0, kCoincidentTolerance)) return false;
  if (!NearVec3(Col(live[3], 3), e0, kCoincidentTolerance)) return false;
  if (!NearVec3(Col(live[5], 3), e0, kCoincidentTolerance)) return false;

  // Verify chest -> shoulder -> elbow -> wrist matches DOA4's live pivot rows.
  if (!NearVec3(r0, TransformPoint(chest, ToDouble(d4.shoulder)), kModelTolerance)) return false;
  if (!NearVec3(e0, TransformPoint(live[1], ToDouble(d4.elbow)), kModelTolerance)) return false;
  if (!NearVec3(w0, TransformPoint(live[4], ToDouble(d4.wrist)), kModelTolerance)) return false;
  return true;
}

bool SolveSide(size_t side, const Matrix& chest, const SideMatrices& live, const SideNativePivots& d4,
               const SidePivots& src, SideMatrices& out) {
  if (side >= 2 || !src.Any()) return false;
  const Vec3 p_sh = src.has_shoulder ? src.shoulder : d4.shoulder;
  const Vec3 p_el = src.has_elbow ? src.elbow : d4.elbow;
  const Vec3 p_wr = src.has_wrist ? src.wrist : d4.wrist;

  const double max_diff = std::max({MaxAbsDiff(p_sh, d4.shoulder), MaxAbsDiff(p_el, d4.elbow), MaxAbsDiff(p_wr, d4.wrist)});
  if (max_diff <= double(kDiffThreshold)) return false;

  const double l0 = std::abs(double(p_el[0]));
  const double l1 = std::abs(double(p_wr[0]));
  if (l0 < double(kMinBoneLength) || l1 < double(kMinBoneLength)) return false;

  const DVec3 r0_old = Col(live[1], 3);
  const DVec3 e_old = Col(live[4], 3);
  const DVec3 w_old = Col(live[6], 3);

  const DVec3 u_old = Normalize(Sub(e_old, r0_old), {kSides[side].axis_sign, 0.0, 0.0});
  const DVec3 v_old = Normalize(Sub(w_old, e_old), u_old);

  const DVec3 r0_new = TransformPoint(chest, ToDouble(p_sh));
  const DVec3 delta = Sub(w_old, r0_new);
  const double d = Norm(delta);
  const DVec3 dir_d = (d > 1e-6) ? Scale(delta, 1.0 / d) : u_old;
  const double min_d = std::abs(l0 - l1) + 1e-4;
  const double max_d = l0 + l1;
  const double d_clamped = std::clamp(d, min_d, max_d);

  // Smooth bend-plane pole: use live outward elbow direction when bent, blending smoothly into -raw_upper.col2
  // (DOA4's backward elbow axis on both Left and Right arms) as the arm approaches straight extension.
  const DVec3 chord_old = Sub(w_old, r0_old);
  const double c_len = Norm(chord_old);
  DVec3 el_out{0.0, 0.0, 0.0};
  if (c_len > 1e-6) {
    const DVec3 c_dir = Scale(chord_old, 1.0 / c_len);
    const DVec3 re = Sub(e_old, r0_old);
    el_out = Sub(re, Scale(c_dir, Dot(re, c_dir)));
  }
  const DVec3 fallback_raw = Scale(Col(live[1], 2), -1.0);
  const DVec3 fallback_pole = Normalize(fallback_raw, {0.0, 0.0, -1.0});
  const double el_norm = Norm(el_out);
  DVec3 pole_hint = fallback_pole;
  if (el_norm > 0.002) {
    const DVec3 el_dir = Scale(el_out, 1.0 / el_norm);
    const double t = std::clamp((el_norm - 0.002) / 0.008, 0.0, 1.0);
    // Keep fallback in the same hemisphere as the live elbow bend before blending.
    const DVec3 fb = (Dot(el_dir, fallback_pole) < 0.0) ? Scale(fallback_pole, -1.0) : fallback_pole;
    pole_hint = Add(Scale(el_dir, t), Scale(fb, 1.0 - t));
  }
  DVec3 pole = Sub(pole_hint, Scale(dir_d, Dot(pole_hint, dir_d)));
  if (Norm(pole) <= 1e-6) {
    pole = Sub(fallback_pole, Scale(dir_d, Dot(fallback_pole, dir_d)));
  }
  if (Norm(pole) <= 1e-6) {
    const DVec3 ref = (std::abs(dir_d[1]) < 0.9) ? DVec3{0.0, 1.0, 0.0} : DVec3{1.0, 0.0, 0.0};
    pole = Cross(dir_d, ref);
  }
  pole = Normalize(pole, {0.0, 0.0, -1.0});

  const double cos_a = std::clamp((l0 * l0 + d_clamped * d_clamped - l1 * l1) / (2.0 * l0 * d_clamped), -1.0, 1.0);
  const double sin_a = std::sqrt(std::max(0.0, 1.0 - cos_a * cos_a));
  const DVec3 e_new = Add(r0_new, Scale(Add(Scale(dir_d, cos_a), Scale(pole, sin_a)), l0));
  const DVec3 w_new = Add(r0_new, Scale(dir_d, d_clamped));

  const DVec3 u_new = Normalize(Sub(e_new, r0_new), u_old);
  const DVec3 v_new = Normalize(Sub(w_new, e_new), v_old);
  const DMat3 qu = MinimalRotation(u_old, u_new);
  const DMat3 qf = MinimalRotation(v_old, v_new);

  SideMatrices solved{};
  solved[0] = ApplySwingAndTranslation(live[0], qu, r0_new);  // upper (8/14)
  solved[1] = ApplySwingAndTranslation(live[1], qu, r0_new);  // raw_upper (30/31)
  solved[2] = ApplySwingAndTranslation(live[2], qu, r0_new);  // aligned_upper (26/27)
  solved[3] = ApplySwingAndTranslation(live[3], qf, e_new);   // forearm (4/10)
  solved[4] = ApplySwingAndTranslation(live[4], qf, e_new);   // raw_forearm (28/29)
  solved[5] = ApplySwingAndTranslation(live[5], qf, e_new);   // aligned_forearm (24/25)
  solved[6] = live[6];                                        // hand (5/11): rotation untouched
  solved[6][12] = float(w_new[0]);
  solved[6][13] = float(w_new[1]);
  solved[6][14] = float(w_new[2]);

  for (const auto& m : solved) {
    if (!FiniteMatrix(m)) return false;
  }
  out = solved;
  return true;
}

Matrix WordsToMatrix(const BoneWords& w) {
  Matrix m{};
  for (size_t i = 0; i < 16; ++i) m[i] = std::bit_cast<float>(w[i]);
  return m;
}

BoneWords MatrixToWords(const Matrix& m) {
  BoneWords w{};
  for (size_t i = 0; i < 16; ++i) w[i] = std::bit_cast<uint32_t>(m[i]);
  return w;
}

BankWords Window::Source(const BankWords& now) const {
  if (!open || mask == 0) return now;
  BankWords out = now;
  for (size_t b = 0; b < kBoneCount; ++b) {
    if ((mask & (uint16_t(1u) << b)) != 0u && now[b] == moved[b]) {
      out[b] = pristine[b];
    }
  }
  return out;
}

void Window::Begin(const BankWords& source, const BankWords& moved_words, uint16_t moved_mask) {
  if (open) stale += 1;
  pristine = source;
  moved = moved_words;
  mask = moved_mask;
  open = moved_mask != 0;
}

uint16_t Window::End(const BankWords& now, BankWords& out) {
  if (!open) {
    unpaired += 1;
    return 0;
  }
  open = false;
  out = now;
  uint16_t restored_mask = 0;
  for (size_t b = 0; b < kBoneCount; ++b) {
    if ((mask & (uint16_t(1u) << b)) == 0u) continue;
    if (now[b] == moved[b]) {
      out[b] = pristine[b];
      restored_mask |= uint16_t(1u << b);
    } else {
      rewritten += 1;
    }
  }
  mask = 0;
  return restored_mask;
}

BoneWords Window::GuardBone(size_t b, const BoneWords& now_bone) const {
  if (open && b < kBoneCount && (mask & (uint16_t(1u) << b)) != 0u && now_bone == moved[b]) {
    return pristine[b];
  }
  return now_bone;
}

}  // namespace doa4::doa2u_arms
