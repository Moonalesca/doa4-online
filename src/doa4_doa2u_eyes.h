// DOA2U eyes (DOA2U phase 2 plan, Task 9; DOA4 Online's own code, not the DOA2U import patch's): a DOA2U costume's
// eyes turn about DOA2U's own eye pivots. The game's eye writer sub_8241D7F0(r3 = player p, r4 = mode, r5 = slot s)
// writes each eye bone's palette slot as M = R.T(p4).H in row-vector form (row 3 = translation; Task 9 Step 0,
// np_runs/d2u2/t9/step0.md): H = the head (palette + 64), p4 = DOA4's pivot row for that eye, R = the look-at rotation
// (identity outside the look-at modes). The runtime's exit wrapper (doa2u_runtime.cpp, through doa2u_bridge.h's
// source_eyes_hook) then moves row 3 by (p2 - p4).H3x3, p2 = the package's DOA2U pivot, which gives R.T(p2).H for
// every R the writer computed (ruling Q9.5). The pure parts live here (no SDK header), so their host test
// (tests/host/doa2u_eyes_host_test.cpp) compiles alone.
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>

namespace doa4::doa2u_eyes {

// ---- the `eyes` package file, "D2EYE1" (ruling Q9.1; Task 12's importer writes it) ----
// Exactly 31 bytes: ASCII "D2EYE1" (6), u8 character (0..24), then six float32 little-endian: eye 17 x, y, z, then
// eye 21 x, y, z (metres, head space, the frame of the game's pivot table rows). Absolute DOA2U pivots, not deltas;
// no model hash (the importer writes every role file of a costume in one run; the role comparison refuses two entries
// naming one model with different eyes files).
constexpr size_t kFileBytes = 31;
constexpr int kMaxCharacter = 24;
constexpr float kMaxValue = 0.5f;  // |value| <= 0.5 m

using Vec3 = std::array<float, 3>;
using Matrix = std::array<float, 16>;  // row-major 4x4, row-vector form: row 3 = translation

struct Pivots {
  uint8_t character = 0;
  std::array<Vec3, 2> eye{};  // [0] = eye 17, [1] = eye 21
  bool operator==(const Pivots&) const = default;
};

// The parsed file, or nullopt with *reason set to the refusal (one reason per check):
//   "eyes file size is not 31 bytes", "eyes file magic is not D2EYE1", "eyes file character outside 0..24",
//   "eyes file value not finite", "eyes file value outside -0.5..0.5".
std::optional<Pivots> ParseFile(std::span<const uint8_t> bytes, std::string* reason);

// ---- the correction (ruling Q9.5) ----
// For each eye b (0 = eye 17, 1 = eye 21): d = pivots.eye[b] - native[b]; eyes[b] row 3 [j] += sum_i d[i] * head[i][j]
// for j = 0..2. Rows 0-2 and row 3 [3] are never written; a column whose sum is 0 is left bit-equal.
void Correct(std::array<Matrix, 2>& eyes, const Matrix& head, const std::array<Vec3, 2>& native, const Pivots& pivots);

// ---- the game's layout (Task 2 recon T2-eyes.md, Task 9 Step 0) ----
constexpr uint32_t kOwnerBase = 0x8321FB80;    // owner k at kOwnerBase + k * kOwnerStride (sub_82337708)
constexpr uint32_t kOwnerStride = 0x38760;
constexpr uint32_t kEyeOwners = 4;             // owners = slots s 0..3; the eye hook reads owner s only (Q9.9)
constexpr uint32_t kOwnerPlayer = 0x3873F;     // byte: the player p whose palette the owner's model uses
constexpr uint32_t kOwnerHolders = 0x38708;    // holder of part 0, part 1 at +4; [holder] = the model object
constexpr uint32_t kPalettes = 0x8302F090;     // player p's bone palette at kPalettes + p * kPaletteStride
constexpr uint32_t kPaletteStride = 2048;
constexpr uint32_t kHeadSlot = 64;             // bone 1, the head
constexpr std::array<uint32_t, 2> kEyeSlots = {1088, 1344};  // bones 17 and 21
constexpr uint32_t kPivotPointers = 0x8302BB24;  // [kPivotPointers + s * 4] = slot s's pivot table (16-byte rows)
constexpr std::array<uint32_t, 2> kPivotRows = {272, 336};   // rows 17 and 21
constexpr uint32_t kPlayers = 4;               // p in 0..3 (Step 0 (a))
// A slot's pivot table lies inside the game image: [kImageBegin, kImageEnd - kPivotTableBytes] (the image is
// 0x82000000..0x83600000: doa4.bin is 0x1600000 bytes, Task 9 review; the real tables sit at 0x82C549F0 + char*0x190
// and char 22's second one at 0x82C57808, T2-eyes.md).
constexpr uint32_t kImageBegin = 0x82000000;
constexpr uint32_t kImageEnd = 0x83600000;
constexpr uint32_t kPivotTableBytes = 0x190;     // 25 rows of 16 bytes

}  // namespace doa4::doa2u_eyes
