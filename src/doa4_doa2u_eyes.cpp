// DOA2U eyes (DOA2U phase 2 plan, Task 9; DOA4 Online's own code): see doa4_doa2u_eyes.h.
#include "doa4_doa2u_eyes.h"

#include <bit>
#include <cmath>
#include <cstring>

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

}  // namespace doa4::doa2u_eyes
