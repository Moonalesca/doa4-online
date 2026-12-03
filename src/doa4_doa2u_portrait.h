// DOA2U select-box portraits (DOA2U fix 5, Task 1; DOA4 Online's own code, not the DOA2U import patch's): in the
// character-select model box a DOA2U face sits lower than the same character's retail COS. 1. Fix 5 raises the face by a
// measured per-character (optionally per-costume) amount r, only for the box draw, by lowering the box's CAMERA by r on
// world y (shape V, controller ruling R1), so the face rises on screen. The pure parts live here (no SDK header, no
// guest memory): the compiled table and its lookup, the test-only override parser, the gate predicate and the camera
// arithmetic, so their host test (tests/host/doa2u_portrait_host_test.cpp) compiles alone. Task 2 wires them into the
// game; Task 5 fills the table.
// The eyes header's types (Vec3, Matrix: row-major 4x4, row-vector form, row 3 = translation) are reused, never
// re-declared.
#pragma once
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "doa4_doa2u_eyes.h"

namespace doa4::doa2u_portrait {

using doa4::doa2u_eyes::Matrix;
using doa4::doa2u_eyes::Vec3;

// One table row. character = game charId 0..24; key = the 0-based DOA2U source costume number NN from the package
// name <pfx><NN>-pv.tpr (0..99), or -1 = every costume of that character; raise_m = metres, > 0 = the face moves UP.
struct Row {
  uint8_t character;
  int32_t key;
  float raise_m;
};

// The compiled table: EMPTY in Task 1 (Task 5 fills it).
extern const std::span<const Row> kRows;

// r for (character, key): a valid key row wins over the character's -1 row; an invalid key row (non-finite, or
// std::fabs(r) > 0.20f compared in float) falls back to the character's -1 row; an invalid -1 row or no row: 0.0f;
// character > 24: 0.0f. Several rows with the same (character, key): the first in span order counts.
float RaiseFor(std::span<const Row> rows, uint8_t character, int32_t key);

// Items "c=r" or "c.k=r" separated by ','; c 0..24, k 0..99, r finite and std::fabs(r) <= 0.20f (float compare).
// Any bad item refuses the whole string: std::nullopt, and *reason = the first bad item's text (reason may be null).
// "" -> an empty vector (not nullopt). Rows come back in the string's order. Used only by a test build (Task 2).
std::optional<std::vector<Row>> ParseOverride(std::string_view text, std::string* reason);

// The raise applies only when fix 4's head move applied this frame AND the model is in the box AND r != 0.
bool RaiseApplies(bool head_moved, bool in_box, float r);

// Shape V (controller ruling R1): lower the box camera by r on world y, so the face rises on screen.
// eye[1] -= r and aim[1] -= r (x and z untouched); for BOTH view and view_proj: row3[j] += r * row1[j], j = 0..3
// (row-major: row1 = elements 4..7, row3 = elements 12..15). r == 0.0f returns before touching anything, so every
// word stays bit-equal (0.0f * x is not a no-op on -0.0f, inf or NaN). Elements other than 12..15 and eye/aim [0],[2]
// are never written.
void LowerCamera(float r, Vec3& eye, Vec3& aim, Matrix& view, Matrix& view_proj);

}  // namespace doa4::doa2u_portrait
