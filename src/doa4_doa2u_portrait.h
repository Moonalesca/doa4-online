// DOA2U select-box portraits (DOA2U fix 5, Task 1; DOA4 Online's own code, not the DOA2U import patch's): in the
// character-select model box a DOA2U face sits lower than the same character's retail COS. 1. Fix 5 raises the face by a
// measured per-character (optionally per-costume) amount r, only for the box draw, by lowering the box's CAMERA by r on
// world y (shape V, controller ruling R1), so the face rises on screen. The pure parts live here (no SDK header, no
// guest memory): the compiled table and its lookup, the test-only override parser, the gate predicate and the camera
// arithmetic, so their host test (tests/host/doa2u_portrait_host_test.cpp) compiles alone. Task 2 wires them into the
// game; Task 5 compiled the measured table.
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

// The compiled table: the Task 4 measured raises (Task 5), rendered into doa4_doa2u_portrait.cpp by table.py --cpp.
extern const std::span<const Row> kRows;

// DOA3 select-box portrait raises, separate from DOA2U's `kRows` so DOA3 never collides with DOA2U per-key rows.
extern const std::span<const Row> kDoa3Rows;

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

// Task 2 (ruling P7): the key of one package name: NN when the name ends "<NN>-pv.tpr" with exactly two decimal digits
// (no third digit before them), e.g. "doa2u/zac00 zac00-pv.tpr" -> 0; anything else -1.
int32_t KeyFromName(std::string_view name);
// The key of a package from all its names (Package::names): the first name's KeyFromName; when any other name's key
// differs from it (-1 included) the answer is -1 and *conflict = true; else *conflict = false (conflict may be null).
// No names: -1.
int32_t KeyFromNames(std::span<const std::string> names, bool* conflict);

// DOA3 Task 6 (portrait collision guard): true iff `names` is non-empty and every entry starts with "doa2u/".
// Non-DOA2U packages (such as "doa3/...") must not inherit DOA2U's hardcoded portrait camera raise rows.
bool IsDoa2uNames(std::span<const std::string> names);

// True iff `names` is non-empty and every entry starts with "doa3/".
bool IsDoa3Names(std::span<const std::string> names);

// Task 2: the test build's instrument line. The eye midpoint `mid` (world) through the box camera: clip = (mid, 1) *
// view_proj (row-vector), ndc_y = clip.y / clip.w, eye_px = box_y + (1 - ndc_y) / 2 * box_h, depth = the view-space z
// ((mid, 1) * view, column 2), px_per_m = (eye_px(mid) - eye_px(mid + 0.01 on world y)) / 0.01. A field that is not
// finite (clip.w == 0, a NaN input) is empty; depth does not depend on clip.w.
struct EyeRow {
  std::optional<float> eye_px, ndc_y, depth, px_per_m;
};
EyeRow BoxEyeRow(const Vec3& mid, const Matrix& view, const Matrix& view_proj, float box_y, float box_h);

}  // namespace doa4::doa2u_portrait
