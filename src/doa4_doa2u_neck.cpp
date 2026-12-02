// DOA2U necks (DOA2U fix 4 plan, Task 2; DOA4 Online's own code): see doa4_doa2u_neck.h.
#include "doa4_doa2u_neck.h"

#include <bit>
#include <cmath>
#include <cstring>

namespace doa4::doa2u_neck {

namespace {
std::optional<Row> Refuse(std::string* reason, const char* text) {
  if (reason) *reason = text;
  return std::nullopt;
}
}  // namespace

std::optional<Row> ParseFile(std::span<const uint8_t> bytes, std::string* reason) {
  if (bytes.size() != kFileBytes) return Refuse(reason, "neck file size is not 20 bytes");
  if (std::memcmp(bytes.data(), "D2NECK1", 7) != 0) return Refuse(reason, "neck file magic is not D2NECK1");
  if (bytes[7] > doa2u_eyes::kMaxCharacter) return Refuse(reason, "neck file character outside 0..24");
  Row out;
  out.character = bytes[7];
  for (size_t k = 0; k < 3; ++k) {
    const size_t at = 8 + 4 * k;
    const uint32_t bits = uint32_t(bytes[at]) | uint32_t(bytes[at + 1]) << 8 | uint32_t(bytes[at + 2]) << 16 |
                          uint32_t(bytes[at + 3]) << 24;
    const float value = std::bit_cast<float>(bits);
    if (!std::isfinite(value)) return Refuse(reason, "neck file value not finite");
    if (std::fabs(value) > doa2u_eyes::kMaxValue) return Refuse(reason, "neck file value outside -0.5..0.5");
    out.v[k] = value;
  }
  return out;
}

bool ModelHolds(const Matrix& chest, const Matrix& head, const Vec3& h4) {
  for (size_t j = 0; j < 3; ++j) {
    const float e = h4[0] * chest[0 * 4 + j] + h4[1] * chest[1 * 4 + j] + h4[2] * chest[2 * 4 + j] + chest[12 + j];
    // Written so a NaN refuses: only a difference inside the tolerance lets the loop go on.
    if (!(std::fabs(head[12 + j] - e) <= kModelTolerance)) return false;
  }
  return true;
}

Words9 Moved(const Words9& pristine, const Matrix& chest, const Vec3& h2, const Vec3& h4) {
  float d[3];
  for (size_t i = 0; i < 3; ++i) d[i] = h2[i] - h4[i];
  Words9 out = pristine;
  for (size_t j = 0; j < 3; ++j) {
    const float t = d[0] * chest[0 * 4 + j] + d[1] * chest[1 * 4 + j] + d[2] * chest[2 * 4 + j];
    if (t == 0) continue;  // never += 0.0f: that turns a -0.0 word into +0.0
    for (size_t b = 0; b < 3; ++b) out[3 * b + j] = std::bit_cast<uint32_t>(std::bit_cast<float>(out[3 * b + j]) + t);
  }
  return out;
}

Words9 Window::Source(const Words9& now) const {
  if (!open) return now;
  for (size_t k = 0; k < 9; ++k)
    if (now[k] != moved[k]) return now;
  return pristine;
}

Words9 Window::Begin(const Words9& source, const Words9& moved) {
  if (open) stale += 1;
  pristine = source;
  this->moved = moved;
  open = true;
  return moved;
}

std::optional<Words9> Window::End(const Words9& now) {
  if (!open) {
    unpaired += 1;
    return std::nullopt;
  }
  open = false;
  Words9 out = now;
  bool restored = false;
  for (size_t b = 0; b < 3; ++b) {
    bool still_moved = true;
    for (size_t w = 0; w < 3; ++w)
      if (now[3 * b + w] != moved[3 * b + w]) still_moved = false;
    if (still_moved) {
      for (size_t w = 0; w < 3; ++w) out[3 * b + w] = pristine[3 * b + w];
      restored = true;
    } else {
      rewritten += 1;
    }
  }
  if (!restored) return std::nullopt;
  return out;
}

std::array<uint32_t, 3> Window::GuardRow(size_t b, const Words9& now) const {
  bool still_moved = open;
  for (size_t w = 0; w < 3; ++w)
    if (now[3 * b + w] != moved[3 * b + w]) still_moved = false;
  const Words9& from = still_moved ? pristine : now;
  return {from[3 * b], from[3 * b + 1], from[3 * b + 2]};
}

}  // namespace doa4::doa2u_neck
