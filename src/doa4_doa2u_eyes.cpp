// DOA2U eyes (DOA2U phase 2 plan, Task 9; DOA4 Online's own code): see doa4_doa2u_eyes.h.
#include "doa4_doa2u_eyes.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <vector>

namespace doa4::doa2u_eyes {

namespace {
std::optional<Pivots> Refuse(std::string* reason, const char* text) {
  if (reason) *reason = text;
  return std::nullopt;
}
}  // namespace

std::optional<Pivots> ParseFile(std::span<const uint8_t> bytes, std::string* reason) {
  if (bytes.size() != kFileBytes) return Refuse(reason, "eyes file size is not 31 bytes");
  if (std::memcmp(bytes.data(), "D2EYE1", 6) != 0) return Refuse(reason, "eyes file magic is not D2EYE1");
  if (bytes[6] > kMaxCharacter) return Refuse(reason, "eyes file character outside 0..24");
  Pivots out;
  out.character = bytes[6];
  for (size_t k = 0; k < 6; ++k) {
    const size_t at = 7 + 4 * k;
    const uint32_t bits = uint32_t(bytes[at]) | uint32_t(bytes[at + 1]) << 8 | uint32_t(bytes[at + 2]) << 16 |
                          uint32_t(bytes[at + 3]) << 24;
    const float value = std::bit_cast<float>(bits);
    if (!std::isfinite(value)) return Refuse(reason, "eyes file value not finite");
    if (std::fabs(value) > kMaxValue) return Refuse(reason, "eyes file value outside -0.5..0.5");
    out.eye[k / 3][k % 3] = value;
  }
  return out;
}

void Correct(std::array<Matrix, 2>& eyes, const Matrix& head, const std::array<Vec3, 2>& native, const Pivots& pivots) {
  for (size_t b = 0; b < 2; ++b) {
    const Vec3& p2 = pivots.eye[b];
    double d[3];
    for (size_t i = 0; i < 3; ++i) d[i] = double(p2[i]) - double(native[b][i]);
    for (size_t j = 0; j < 3; ++j) {
      double sum = 0;
      for (size_t i = 0; i < 3; ++i) sum += d[i] * double(head[i * 4 + j]);  // row i of the head's 3x3
      if (sum != 0) eyes[b][12 + j] = float(double(eyes[b][12 + j]) + sum);  // row 3 only
    }
  }
}

EyeMorphSanitizeResult SanitizeEyeMorphApa(std::span<EyeMorphEntry> apa, uint32_t pose_count, uint32_t record_count,
                                           std::span<const Vec3> poses) {
  EyeMorphSanitizeResult result{};
  if (apa.empty() || pose_count < 2 || record_count == 0) return result;
  if (poses.size() != size_t(pose_count) * size_t(record_count)) return result;

  int32_t blink_pose = -1;
  for (const auto& entry : apa) {
    if (entry.req == 1 && entry.pose > 0 && uint32_t(entry.pose) < pose_count) {
      blink_pose = entry.pose;
      break;
    }
  }
  if (blink_pose < 0) return result;

  const size_t base_off = 0;
  const size_t blink_off = size_t(blink_pose) * size_t(record_count);
  std::vector<float> blink_dy(record_count);
  float min_dy = 0.0f;
  for (uint32_t r = 0; r < record_count; ++r) {
    const float y0 = poses[base_off + r][1];
    const float y1 = poses[blink_off + r][1];
    if (!std::isfinite(y0) || !std::isfinite(y1) || !std::isfinite(poses[base_off + r][0])) return result;
    const float dy = y1 - y0;
    blink_dy[r] = dy;
    if (dy < min_dy) min_dy = dy;
  }
  if (!(min_dy < -kMinBlinkDropMeters)) return result;

  const float lid_cut = min_dy * 0.5f;
  std::vector<uint32_t> lid_l, lid_r, lid_all;
  double sum_blink_l = 0.0, sum_blink_r = 0.0, sum_blink_all = 0.0;
  for (uint32_t r = 0; r < record_count; ++r) {
    if (!(blink_dy[r] < lid_cut)) continue;
    lid_all.push_back(r);
    sum_blink_all += double(blink_dy[r]);
    const float x = poses[base_off + r][0];
    if (x > 0.002f) {
      lid_l.push_back(r);
      sum_blink_l += double(blink_dy[r]);
    } else if (x < -0.002f) {
      lid_r.push_back(r);
      sum_blink_r += double(blink_dy[r]);
    }
  }
  const bool use_split = (sum_blink_l < -double(kMinBlinkDropMeters)) || (sum_blink_r < -double(kMinBlinkDropMeters));
  if (!use_split && !(sum_blink_all < -double(kMinBlinkDropMeters))) return result;

  for (auto& entry : apa) {
    if (entry.req < 100 || entry.pose <= 0 || uint32_t(entry.pose) >= pose_count) continue;
    const size_t pose_off = size_t(entry.pose) * size_t(record_count);
    auto ratio_for = [&](const std::vector<uint32_t>& verts, double blink_sum) -> float {
      if (verts.empty() || !(blink_sum < -double(kMinBlinkDropMeters))) return 0.0f;
      double pose_sum = 0.0;
      for (uint32_t r : verts) {
        const float y = poses[pose_off + r][1];
        if (!std::isfinite(y)) return 0.0f;
        pose_sum += double(y) - double(poses[base_off + r][1]);
      }
      return float(pose_sum / blink_sum);
    };
    const float ratio = use_split ? std::max(ratio_for(lid_l, sum_blink_l), ratio_for(lid_r, sum_blink_r))
                                  : ratio_for(lid_all, sum_blink_all);
    if (ratio >= kClosedLidRatioThreshold) {
      entry.pose = 0;
      ++result.sanitized;
      if (ratio > result.max_lid_ratio) result.max_lid_ratio = ratio;
    }
  }
  return result;
}

}  // namespace doa4::doa2u_eyes
