// DOA2U necks (DOA2U fix 4 plan, Task 2; DOA4 Online's own code, not the DOA2U import patch's): a DOA2U-costumed
// player's head is drawn at DOA2U's height. Once per frame, before the draws, palette bones 1 (head), 17 and 21 (eyes)
// get their row 3 moved by t = (h2 - h4) . C, where C = the chest's (palette bone 0) rows 0-2, h4 = the live row 1 of
// the slot's pivot table and h2 = DOA2U's row 1 from the costume's D2NECK1 file; after the draws the saved words go
// back (plan P3, P4 shape B). The pure parts live here (no SDK header, no guest memory), so their host test
// (tests/host/doa2u_neck_host_test.cpp) compiles alone; the runtime role is in src/doa2u_runtime.cpp, the draw hooks in
// src/doa4_doa2u_hooks.cpp.
// The eyes header's types and layout constants (Vec3, Matrix, kMaxCharacter, kMaxValue, kHeadSlot, kEyeSlots, the
// palettes, owners and pivot pointers) are reused, never re-declared.
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>

#include "doa4_doa2u_eyes.h"

namespace doa4::doa2u_neck {

using doa4::doa2u_eyes::Matrix;
using doa4::doa2u_eyes::Vec3;

// ---- the `neck` package file, "D2NECK1" (plan P1; Task 1's importer writes it) ----
// Exactly 20 bytes: ASCII "D2NECK1" (7), u8 character (0..24), then float32 little-endian x, y, z = DOA2U's row 1 of
// that character's pivot table (absolute, metres, the frame of the game's pivot rows).
constexpr size_t kFileBytes = 20;
// Byte offsets: the chest is palette bone 0; row 3 of a 4x4 float matrix; row 1 of a pivot table (16-byte rows).
constexpr uint32_t kChestSlot = 0, kRow3 = 48, kNeckPivotRow = 16;
// The palette-model guard's tolerance per axis, metres (ruling R2).
constexpr float kModelTolerance = 0.001f;

// ---- the game layout the runtime's draw window reads (Task 4; every other layout value comes from doa4_doa2u_eyes.h) --
// Slot s's character = the byte at kSlotCharacters + s * kSlotCharacterStride + kSlotCharacterByte (plan P5:
// sub_82354F80, recomp.3.cpp:35564-35601, copies it to 0x8302BB34 + s * 8 + 2 and picks the slot's pivot table from it).
constexpr uint32_t kSlotCharacters = 0x830ADBE8, kSlotCharacterStride = 44, kSlotCharacterByte = 7;
// The palette slots whose row 3 the window moves, in Words9 order: bones 1 (head), 17 and 21 (eyes).
constexpr std::array<uint32_t, 3> kMovedSlots = {doa2u_eyes::kHeadSlot, doa2u_eyes::kEyeSlots[0],
                                                 doa2u_eyes::kEyeSlots[1]};
// The bones whose row 3 the window moves, in Words9 order (a palette slot is 64 bytes).
constexpr std::array<uint32_t, 3> kMovedBones = {1, 17, 21};
static_assert(kMovedBones[0] * 64 == kMovedSlots[0]);
static_assert(kMovedBones[1] * 64 == kMovedSlots[1]);
static_assert(kMovedBones[2] * 64 == kMovedSlots[2]);
// The game's fill gate (A3a): panels of players 0 and 1; the partner struct of player 2 or 3 at [p & 1].
constexpr uint32_t kPanels = 0x83033B40, kPanelStride = 156, kPanelOn = 32, kPanelSlot = 33;
constexpr std::array<uint32_t, 2> kPartners = {0x830BCEB0, 0x830BC6C0};
constexpr uint32_t kPartnerOn = 4, kPartnerSlot = 8, kPartnerHidden = 85;
constexpr std::array<uint32_t, 2> kSlotHolders = {0x830B5340, 0x830B5350};  // part 0 and 1, word per slot

struct Row {
  uint8_t character = 0;
  Vec3 v{};
  bool operator==(const Row&) const = default;
};

// The parsed file, or nullopt with *reason set to the refusal (one reason per check, in this order):
//   "neck file size is not 20 bytes", "neck file magic is not D2NECK1", "neck file character outside 0..24",
//   "neck file value not finite", "neck file value outside -0.5..0.5" (per value x, y, z: finite, then range).
std::optional<Row> ParseFile(std::span<const uint8_t> bytes, std::string* reason);

// Row 3 x, y, z of bones 1, 17 and 21, as the stored float bit patterns: [0..2] bone 1, [3..5] bone 17, [6..8] bone 21.
using Words9 = std::array<uint32_t, 9>;

// The palette-model guard (P3): true only when, for each j = 0..2, |H3[j] - (sum_i h4[i] * C[i][j] + C3[j])| <=
// kModelTolerance in float (H3 = head row 3, C = chest rows 0-2, C3 = chest row 3). It reads only chest[0..2],
// [4..6], [8..10], [12..14], head[12..14] and h4: a NaN in any of those refuses; a NaN elsewhere in the two
// matrices (column 3, head rows 0-2) is never read and does not.
bool ModelHolds(const Matrix& chest, const Matrix& head, const Vec3& h4);

// The correction (P3, ruling R1): t[j] = sum_i (h2[i] - h4[i]) * C[i][j] in float, i in order 0, 1, 2; every word of
// column j gets + t[j] when t[j] != 0, and is left bit-equal otherwise (a -0.0 word stays -0.0).
Words9 Moved(const Words9& pristine, const Matrix& chest, const Vec3& h2, const Vec3& h4);

// One player's draw window (P4 shape B, ruling R4): plain data, no lock inside (the runtime holds one mutex per
// player around every use). Comparisons are bit-equal on the words.
struct Window {
  bool open = false;
  Words9 pristine{}, moved{};
  uint64_t rewritten = 0, unpaired = 0, stale = 0;
  // Open and now == moved (a lost restore left our rows): pristine; else now. The guard and Moved use this.
  Words9 Source(const Words9& now) const;
  // Open on entry (a restore was lost): stale + 1. Saves source as pristine and moved; opens. Returns moved.
  Words9 Begin(const Words9& source, const Words9& moved);
  // Closed: unpaired + 1, nullopt. Open: closes; each bone still holding its moved words gets its pristine words, a
  // bone the game rewrote keeps now's words and counts rewritten + 1. Returns the 9 words, or nullopt if none restored.
  std::optional<Words9> End(const Words9& now);
  // fix 4b: the row-3 words the draw guard compares for bone b (0..2, kMovedBones order). Open and now's three words
  // of bone b are bit-equal to moved's three: pristine's three. Otherwise (closed, or the game rewrote that bone):
  // now's three. Per bone: another bone's words never decide.
  std::array<uint32_t, 3> GuardRow(size_t b, const Words9& now) const;
};

}  // namespace doa4::doa2u_neck
