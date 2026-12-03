// DOA2U select-box portraits (DOA2U fix 5, Task 1; DOA4 Online's own code): see doa4_doa2u_portrait.h.
#include "doa4_doa2u_portrait.h"

#include <array>
#include <charconv>
#include <cmath>
#include <system_error>

namespace doa4::doa2u_portrait {

namespace {

constexpr int kMaxCharacter = 24;  // game charIds 0..24
constexpr int kMaxKey = 99;        // DOA2U source costume numbers 0..99
constexpr float kMaxRaise = 0.20f; // |r| <= 0.20 m, compared in float

// The compiled table: empty in Task 1 (Task 5 fills it).
constexpr std::array<Row, 0> kTable{};

bool ValidRaise(float r) { return std::isfinite(r) && !(std::fabs(r) > kMaxRaise); }

// A non-empty run of decimal digits whose value is <= max; nothing else (no sign, no space).
bool ParseIndex(std::string_view s, int max, int* out) {
  if (s.empty() || s.size() > 3) return false;
  int value = 0;
  for (const char ch : s) {
    if (ch < '0' || ch > '9') return false;
    value = value * 10 + (ch - '0');
  }
  if (value > max) return false;
  *out = value;
  return true;
}

std::optional<Row> ParseItem(std::string_view item) {
  const size_t eq = item.find('=');
  if (eq == std::string_view::npos) return std::nullopt;
  const std::string_view lhs = item.substr(0, eq), rhs = item.substr(eq + 1);
  const size_t dot = lhs.find('.');
  int character = 0, key = -1;
  if (dot == std::string_view::npos) {
    if (!ParseIndex(lhs, kMaxCharacter, &character)) return std::nullopt;
  } else {
    if (!ParseIndex(lhs.substr(0, dot), kMaxCharacter, &character)) return std::nullopt;
    if (!ParseIndex(lhs.substr(dot + 1), kMaxKey, &key)) return std::nullopt;
  }
  float r = 0.0f;  // an empty rhs is refused by from_chars (invalid_argument)
  const auto [end, ec] = std::from_chars(rhs.data(), rhs.data() + rhs.size(), r);
  if (ec != std::errc() || end != rhs.data() + rhs.size()) return std::nullopt;
  if (!ValidRaise(r)) return std::nullopt;
  return Row{static_cast<uint8_t>(character), key, r};
}

}  // namespace

const std::span<const Row> kRows{kTable};

float RaiseFor(std::span<const Row> rows, uint8_t character, int32_t key) {
  if (character > kMaxCharacter) return 0.0f;
  const Row* key_row = nullptr;
  const Row* all_row = nullptr;
  for (const Row& row : rows) {
    if (row.character != character) continue;
    if (!key_row && row.key == key) key_row = &row;
    if (!all_row && row.key == -1) all_row = &row;
  }
  if (key_row && ValidRaise(key_row->raise_m)) return key_row->raise_m;
  if (all_row && ValidRaise(all_row->raise_m)) return all_row->raise_m;
  return 0.0f;
}

std::optional<std::vector<Row>> ParseOverride(std::string_view text, std::string* reason) {
  std::vector<Row> rows;
  if (text.empty()) return rows;
  size_t start = 0;
  while (true) {
    const size_t comma = text.find(',', start);
    const std::string_view item =
        text.substr(start, comma == std::string_view::npos ? std::string_view::npos : comma - start);
    const std::optional<Row> row = ParseItem(item);
    if (!row) {
      if (reason) *reason = std::string(item);
      return std::nullopt;
    }
    rows.push_back(*row);
    if (comma == std::string_view::npos) break;
    start = comma + 1;
  }
  return rows;
}

bool RaiseApplies(bool head_moved, bool in_box, float r) { return head_moved && in_box && r != 0.0f; }

void LowerCamera(float r, Vec3& eye, Vec3& aim, Matrix& view, Matrix& view_proj) {
  if (r == 0.0f) return;  // every word stays bit-equal
  eye[1] -= r;
  aim[1] -= r;
  for (int j = 0; j < 4; ++j) {
    view[12 + j] += r * view[4 + j];
    view_proj[12 + j] += r * view_proj[4 + j];
  }
}

}  // namespace doa4::doa2u_portrait
