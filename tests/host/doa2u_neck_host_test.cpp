// Host test of src/doa4_doa2u_neck.cpp (DOA2U fix 4 plan, Task 2): the D2NECK1 file parser, the neck correction
// t = (h2 - h4) . C (Moved), the palette-model guard (ModelHolds) and the per-player draw window (Window, shape B).
// Every expected value is written here from the plan's rules (P1, P3, P4) and the controller's rulings R1-R7, never
// computed by the code under test: the good files' bytes are literal little-endian bytes, and Moved's fixtures are
// chosen so each t[j] is one +/-1 product plus zeros (exact in float).
// Built by run_doa2u_neck_test.bat; prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.

#include "../../src/doa4_doa2u_neck.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <limits>
#include <optional>
#include <string>
#include <type_traits>
#include <vector>

namespace {

namespace neck = doa4::doa2u_neck;
namespace eyes = doa4::doa2u_eyes;
using Bytes = std::vector<uint8_t>;
using neck::Words9;

// Layout pins (ruling R5): byte offsets inside a 4x4 float matrix and the file size from P1's field list.
static_assert(neck::kRow3 == 12 * sizeof(float));
static_assert(neck::kNeckPivotRow == 1 * 16);
static_assert(neck::kChestSlot == 0);
static_assert(neck::kFileBytes == 7 + 1 + 3 * 4);
// The eyes header's types are reused, never re-declared (ruling R5).
static_assert(std::is_same_v<decltype(neck::Row{}.v), eyes::Vec3>);
static_assert(std::is_same_v<eyes::Matrix, std::array<float, 16>>);

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                         \
  do {                                                      \
    ++g_checks;                                             \
    if (!(cond)) {                                          \
      ++g_failures;                                         \
      std::printf("FAIL line %d: %s\n", __LINE__, #cond);   \
      std::fflush(stdout);                                  \
    }                                                       \
  } while (0)

uint32_t Bits(float f) { return std::bit_cast<uint32_t>(f); }
constexpr uint32_t kNegZero = 0x80000000u;
const float kNaN = std::numeric_limits<float>::quiet_NaN();
const float kInf = std::numeric_limits<float>::infinity();

// ---- D2NECK1 files ----

// The test's own writer for the refusal rows (not the code under test): magic, character, x, y, z little-endian.
Bytes NeckFile(uint8_t character, float x, float y, float z) {
  Bytes b = {'D', '2', 'N', 'E', 'C', 'K', '1', character};
  for (float v : {x, y, z}) {
    const uint32_t u = std::bit_cast<uint32_t>(v);
    for (int k = 0; k < 4; ++k) b.push_back(uint8_t(u >> (8 * k)));
  }
  return b;
}

// True when the parser refuses `bytes` with exactly `text` as its reason (the reason starts as a sentinel no
// refusal text equals, so an untouched reason fails too). Prints what it got on a mismatch.
bool RefusedWith(const Bytes& bytes, const char* text) {
  std::string reason = "<unset>";
  const auto row = neck::ParseFile(bytes, &reason);
  const bool ok = !row.has_value() && reason == text;
  if (!ok)
    std::printf("  refusal mismatch: wanted \"%s\", got %s \"%s\"\n", text, row.has_value() ? "a row," : "nullopt,",
                reason.c_str());
  return ok;
}
#define CHECK_REFUSED(bytes, text) CHECK(RefusedWith(bytes, text))

constexpr const char* kSize = "neck file size is not 20 bytes";
constexpr const char* kMagic = "neck file magic is not D2NECK1";
constexpr const char* kCharacter = "neck file character outside 0..24";
constexpr const char* kFinite = "neck file value not finite";
constexpr const char* kRange = "neck file value outside -0.5..0.5";

// Character 24, x = 0.013f (0x3C54FDF4), y = -0.111f (0xBDE353F8), z = 0.007f (0x3BE56042), little-endian.
const Bytes kGood24 = {'D',  '2',  'N',  'E',  'C',  'K',  '1',  24,   0xF4, 0xFD,
                       0x54, 0x3C, 0xF8, 0x53, 0xE3, 0xBD, 0x42, 0x60, 0xE5, 0x3B};
// Character 0, x = 0.5f (0x3F000000), y = 0.25f (0x3E800000), z = -0.5f (0xBF000000): both range edges accepted.
const Bytes kGood0 = {'D',  '2',  'N',  'E',  'C',  'K',  '1',  0,    0x00, 0x00,
                      0x00, 0x3F, 0x00, 0x00, 0x80, 0x3E, 0x00, 0x00, 0x00, 0xBF};

void CaseParseGoodFiles() {
  CHECK(kGood24.size() == 20 && kGood0.size() == 20);  // fixture precondition
  std::string reason = "<unset>";
  const auto a = neck::ParseFile(kGood24, &reason);
  CHECK(a.has_value());
  CHECK(a.has_value() && a->character == 24);
  CHECK(a.has_value() && Bits(a->v[0]) == 0x3C54FDF4u);
  CHECK(a.has_value() && Bits(a->v[1]) == 0xBDE353F8u);
  CHECK(a.has_value() && Bits(a->v[2]) == 0x3BE56042u);
  CHECK(a.has_value() && *a == (neck::Row{24, {0.013f, -0.111f, 0.007f}}));
  const auto b = neck::ParseFile(kGood0, &reason);
  CHECK(b.has_value());
  CHECK(b.has_value() && b->character == 0);
  CHECK(b.has_value() && Bits(b->v[0]) == 0x3F000000u);  // exactly 0.5f in x: accepted
  CHECK(b.has_value() && Bits(b->v[1]) == 0x3E800000u);
  CHECK(b.has_value() && Bits(b->v[2]) == 0xBF000000u);  // exactly -0.5f in z: accepted
  CHECK(neck::ParseFile(kGood24, nullptr).has_value());  // a null reason is allowed
  const neck::Row fresh;
  CHECK(fresh.character == 0);
}

void CaseParseSizeRefusals() {
  Bytes short19(kGood24.begin(), kGood24.end() - 1);
  CHECK_REFUSED(short19, kSize);
  Bytes long21 = kGood24;
  long21.push_back(0);
  CHECK_REFUSED(long21, kSize);
  CHECK_REFUSED(Bytes{}, kSize);
  // The head-chain allowlist: 44 bytes starting "D2HEAD1\0".
  Bytes allow = {'D', '2', 'H', 'E', 'A', 'D', '1', 0};
  allow.resize(44, 0x11);
  CHECK(allow.size() == 44);
  CHECK_REFUSED(allow, kSize);
  // Fails size and magic: the size reason (first in P1's order).
  Bytes bad_both(allow.begin(), allow.begin() + 19);
  CHECK_REFUSED(bad_both, kSize);
  CHECK(!neck::ParseFile(short19, nullptr).has_value());  // a null reason on a refusal
}

void CaseParseMagicRefusals() {
  Bytes neck2 = kGood24;
  neck2[6] = '2';
  CHECK_REFUSED(neck2, kMagic);
  Bytes head1 = kGood24;
  head1[2] = 'H';
  head1[3] = 'E';
  head1[4] = 'A';
  head1[5] = 'D';
  CHECK_REFUSED(head1, kMagic);
  Bytes lower = kGood24;
  lower[0] = 'd';
  CHECK_REFUSED(lower, kMagic);
  // Fails magic and character: the magic reason.
  Bytes both = kGood24;
  both[1] = '3';
  both[7] = 25;
  CHECK_REFUSED(both, kMagic);
}

void CaseParseCharacterRefusals() {
  CHECK_REFUSED(NeckFile(25, 0.1f, 0.1f, 0.1f), kCharacter);
  CHECK_REFUSED(NeckFile(255, 0.1f, 0.1f, 0.1f), kCharacter);
  CHECK_REFUSED(NeckFile(25, kNaN, 0.1f, 0.1f), kCharacter);  // character and finite: character first
  CHECK_REFUSED(NeckFile(25, 0.6f, 0.1f, 0.1f), kCharacter);  // character and range: character first
}

void CaseParseValueRefusals() {
  CHECK_REFUSED(NeckFile(3, 0.1f, kNaN, 0.1f), kFinite);    // NaN in y
  CHECK_REFUSED(NeckFile(3, 0.1f, 0.1f, kInf), kFinite);    // +Inf in z
  CHECK_REFUSED(NeckFile(3, -kInf, 0.1f, 0.1f), kFinite);   // -Inf in x
  CHECK_REFUSED(NeckFile(3, kNaN, 0.6f, 0.1f), kFinite);    // x not finite, y out of range: x's reason
  const float above = std::nextafter(0.5f, 1.0f);
  CHECK(above > 0.5f);  // fixture precondition: the first float past the edge
  CHECK_REFUSED(NeckFile(3, above, 0.1f, 0.1f), kRange);    // just past 0.5 in x
  CHECK_REFUSED(NeckFile(3, 0.1f, 0.1f, -above), kRange);   // just past -0.5 in z
  CHECK_REFUSED(NeckFile(3, 0.6f, kNaN, 0.1f), kRange);     // per value: x's range before y's finite
  CHECK_REFUSED(NeckFile(3, 0.1f, -0.6f, 0.1f), kRange);    // y out of range
}

// ---- matrices (row-major 4x4, row-vector form: row 3 = translation) ----

eyes::Matrix Mat(eyes::Vec3 r0, eyes::Vec3 r1, eyes::Vec3 r2, eyes::Vec3 r3) {
  return {r0[0], r0[1], r0[2], 0, r1[0], r1[1], r1[2], 0, r2[0], r2[1], r2[2], 0, r3[0], r3[1], r3[2], 1};
}
// Chest rotated 90 degrees about x (rows 0-2 = (1,0,0), (0,0,1), (0,-1,0)), with a row 3 Moved must ignore.
const eyes::Matrix kRotX = Mat({1, 0, 0}, {0, 0, 1}, {0, -1, 0}, {5, 6, 7});
const eyes::Matrix kIdent = Mat({1, 0, 0}, {0, 1, 0}, {0, 0, 1}, {5, 6, 7});
const eyes::Vec3 kZero = {0, 0, 0};

// Bone 1's pristine row 3 is (0, 0, 0); bones 17 and 21 hold non-zero values (ruling R7).
const Words9 kPristine = {0,          0,          0,         Bits(1.0f), Bits(2.0f),
                          Bits(0.25f), Bits(-0.5f), Bits(0.75f), Bits(3.0f)};

void CaseMovedRotatedExact() {
  const Words9 out = neck::Moved(kPristine, kRotX, {0.013f, -0.111f, 0.007f}, kZero);
  // t = d.C = (0.013, -0.007, -0.111), exactly (one +/-1 product plus zeros per column).
  CHECK(out[0] == Bits(0.013f));
  CHECK(out[1] == Bits(-0.007f));
  CHECK(out[2] == Bits(-0.111f));
  CHECK(out[3] == Bits(1.0f + 0.013f));
  CHECK(out[4] == Bits(2.0f + -0.007f));
  CHECK(out[5] == Bits(0.25f + -0.111f));
  CHECK(out[6] == Bits(-0.5f + 0.013f));
  CHECK(out[7] == Bits(0.75f + -0.007f));
  CHECK(out[8] == Bits(3.0f + -0.111f));
  // NOT C.d = (0.013, 0.007, 0.111), NOT d itself = (0.013, -0.111, 0.007).
  CHECK(!(out[0] == Bits(0.013f) && out[1] == Bits(0.007f) && out[2] == Bits(0.111f)));
  CHECK(!(out[0] == Bits(0.013f) && out[1] == Bits(-0.111f) && out[2] == Bits(0.007f)));
}

void CaseMovedNonZeroH4Exact() {
  // d = h2 - h4 = (0.25, -0.125, 0.0625) exactly; t = d.C = (0.25, -0.0625, -0.125).
  const Words9 out = neck::Moved(kPristine, kRotX, {0.5f, -0.25f, 0.125f}, {0.25f, -0.125f, 0.0625f});
  CHECK(out[0] == Bits(0.25f));
  CHECK(out[1] == Bits(-0.0625f));
  CHECK(out[2] == Bits(-0.125f));
  CHECK(out[3] == Bits(1.0f + 0.25f));
  CHECK(out[4] == Bits(2.0f + -0.0625f));
  CHECK(out[5] == Bits(0.25f + -0.125f));
  CHECK(out[6] == Bits(-0.5f + 0.25f));
  CHECK(out[7] == Bits(0.75f + -0.0625f));
  CHECK(out[8] == Bits(3.0f + -0.125f));
}

void CaseMovedZeroColumnKeepsNegativeZero() {
  // Identity chest, d = (0.02, 0, 0): t = (0.02, 0, 0); columns y and z are skipped, -0.0 words stay -0.0.
  const Words9 in = {Bits(1.5f),   kNegZero,   Bits(-2.0f), Bits(0.5f), kNegZero,
                     kNegZero,     Bits(-1.25f), Bits(4.0f),  kNegZero};
  const Words9 out = neck::Moved(in, kIdent, {0.02f, 0.0f, 0.0f}, kZero);
  CHECK(out[0] == Bits(1.5f + 0.02f));
  CHECK(out[1] == kNegZero);
  CHECK(out[2] == Bits(-2.0f));
  CHECK(out[3] == Bits(0.5f + 0.02f));
  CHECK(out[4] == kNegZero);
  CHECK(out[5] == kNegZero);
  CHECK(out[6] == Bits(-1.25f + 0.02f));
  CHECK(out[7] == Bits(4.0f));
  CHECK(out[8] == kNegZero);
}

void CaseMovedZeroDeltaBitEqual() {
  const Words9 in = {Bits(1.0f), kNegZero, Bits(0.25f), Bits(-3.0f), Bits(0.125f),
                     kNegZero,   Bits(7.0f), kNegZero, Bits(-0.375f)};
  const eyes::Vec3 h = {0.05f, -0.1f, 0.2f};
  CHECK(neck::Moved(in, kRotX, h, h) == in);
}

// ---- the palette-model guard ----

eyes::Matrix Head(eyes::Vec3 r3) { return Mat({1, 0, 0}, {0, 1, 0}, {0, 0, 1}, r3); }
eyes::Vec3 Off(int axis, float v) {
  eyes::Vec3 r = {0, 0, 0};
  r[axis] = v;
  return r;
}
const eyes::Matrix kChestAtOrigin = Mat({1, 0, 0}, {0, 1, 0}, {0, 0, 1}, {0, 0, 0});

void CaseModelHoldsTolerance() {
  CHECK(neck::kModelTolerance == 0.001f);
  for (int a = 0; a < 3; ++a) {
    for (float s : {1.0f, -1.0f}) {
      CHECK(neck::ModelHolds(kChestAtOrigin, Head(Off(a, s * 0.0009f)), kZero));   // 0.9 mm off: holds
      CHECK(!neck::ModelHolds(kChestAtOrigin, Head(Off(a, s * 0.0011f)), kZero));  // 1.1 mm off: refused
      CHECK(neck::ModelHolds(kChestAtOrigin, Head(Off(a, s * 0.001f)), kZero));     // exactly the tolerance
    }
  }
  CHECK(neck::ModelHolds(kChestAtOrigin, Head(kZero), kZero));
}

void CaseModelHoldsNaN() {
  CHECK(!neck::ModelHolds(kChestAtOrigin, Head({kNaN, 0, 0}), kZero));
  CHECK(!neck::ModelHolds(kChestAtOrigin, Head({0, 0, kNaN}), kZero));
}

void CaseModelHoldsRotatedChest() {
  // C3 = (1, 2, -0.5), h4 = (0.1, 0.2, 0.3): e = h4.C + C3 = (0.1 + 1, 2 - 0.3, 0.2 - 0.5).
  const eyes::Matrix chest = Mat({1, 0, 0}, {0, 0, 1}, {0, -1, 0}, {1.0f, 2.0f, -0.5f});
  const eyes::Vec3 h4 = {0.1f, 0.2f, 0.3f};
  CHECK(neck::ModelHolds(chest, Head({0.1f + 1.0f, 2.0f - 0.3f, 0.2f - 0.5f}), h4));
  // h4 + C3 without C = (1.1, 2.2, -0.2): y off by 0.5 and z by 0.1 from e.
  CHECK(!neck::ModelHolds(chest, Head({0.1f + 1.0f, 0.2f + 2.0f, 0.3f - 0.5f}), h4));
  // C3 alone (h4 dropped) and h4.C alone (C3 dropped).
  CHECK(!neck::ModelHolds(chest, Head({1.0f, 2.0f, -0.5f}), h4));
  CHECK(!neck::ModelHolds(chest, Head({0.1f, -0.3f, 0.2f}), h4));
}

// ---- the draw window (P4, shape B) ----

// Nine pairwise-different, non-zero words (all sets below are pairwise different too).
Words9 W(uint32_t base) {
  Words9 w{};
  for (uint32_t i = 0; i < 9; ++i) w[i] = base + 0x101u * (i + 1);
  return w;
}
const Words9 kP = W(0x3F100000u);   // pristine
const Words9 kM = W(0x40200000u);   // moved
const Words9 kN = W(0x41300000u);   // the game's own rewrite
const Words9 kP2 = W(0x3E400000u);  // a second pristine
const Words9 kM2 = W(0x42500000u);  // a second moved

Words9 Mix(const Words9& base, const Words9& from, std::initializer_list<int> words) {
  Words9 w = base;
  for (int k : words) w[k] = from[k];
  return w;
}
bool NoCounts(const neck::Window& w) { return w.rewritten == 0 && w.unpaired == 0 && w.stale == 0; }

void CaseWindowClosedAndPaired() {  // (i)
  neck::Window w;
  CHECK(!w.open && NoCounts(w));
  CHECK(w.Source(kN) == kN);
  CHECK(w.Begin(kP, kM) == kM);
  CHECK(w.open);
  CHECK(w.pristine == kP && w.moved == kM);
  const auto r = w.End(kM);
  CHECK(r.has_value() && *r == kP);
  CHECK(!w.open);
  CHECK(NoCounts(w));
}

void CaseWindowAllRewritten() {  // (ii)
  neck::Window w;
  w.Begin(kP, kM);
  CHECK(!w.End(kN).has_value());
  CHECK(w.rewritten == 3);
  CHECK(!w.open);
  CHECK(w.unpaired == 0 && w.stale == 0);
}

void CaseWindowEndWhileClosed() {  // (iii)
  neck::Window w;
  CHECK(!w.End(kN).has_value());
  CHECK(w.unpaired == 1);
  CHECK(!w.open && w.rewritten == 0 && w.stale == 0);
  CHECK(w.pristine == Words9{} && w.moved == Words9{});
}

void CaseWindowTwoBonesRewritten() {  // (iv)
  neck::Window w;
  w.Begin(kP, kM);
  const Words9 now = Mix(kM, kN, {5, 6, 7, 8});  // bone 17: z word only; bone 21: all three
  const auto r = w.End(now);
  CHECK(r.has_value());
  CHECK(r.has_value() && (*r)[0] == kP[0] && (*r)[1] == kP[1] && (*r)[2] == kP[2]);
  CHECK(r.has_value() && (*r)[3] == now[3] && (*r)[4] == now[4] && (*r)[5] == now[5]);
  CHECK(r.has_value() && (*r)[6] == now[6] && (*r)[7] == now[7] && (*r)[8] == now[8]);
  CHECK(w.rewritten == 2);
  CHECK(!w.open && w.unpaired == 0 && w.stale == 0);
}

void CaseWindowNextBeginSavesNewNow() {  // (v)
  neck::Window w;
  w.Begin(kP, kM);
  w.End(kM);
  CHECK(w.Begin(kP2, kM2) == kM2);
  CHECK(w.pristine == kP2);
  const auto r = w.End(kM2);
  CHECK(r.has_value() && *r == kP2);
  CHECK(NoCounts(w));
}

void CaseWindowLostRestoreRowsStillMoved() {  // (vi)
  neck::Window w;
  w.Begin(kP, kM);
  const Words9 src = w.Source(kM);
  CHECK(src == kP);
  CHECK(src != kM);
  CHECK(w.Begin(src, kM2) == kM2);
  CHECK(w.stale == 1);
  CHECK(w.pristine == kP);
  const auto r = w.End(kM2);
  CHECK(r.has_value() && *r == kP);
  CHECK(!w.open);
  CHECK(w.rewritten == 0 && w.unpaired == 0);
}

void CaseWindowLostRestoreRowsRebuilt() {  // (vii)
  neck::Window w;
  w.Begin(kP, kM);
  const Words9 src = w.Source(kN);
  CHECK(src == kN);
  w.Begin(src, kM2);
  CHECK(w.stale == 1);
  CHECK(w.pristine == kN);
}

void CaseWindowLostRestoreOneBoneRewritten() {  // (viii)
  neck::Window w;
  w.Begin(kP, kM);
  const Words9 now = Mix(kM, kN, {3, 4, 5});  // bone 17 rewritten, bones 1 and 21 still moved
  CHECK(w.Source(now) == now);
}

void CaseWindowLastWordDiffers() {  // (viii-b)
  neck::Window w;
  w.Begin(kP, kM);
  const Words9 now = Mix(kM, kN, {8});
  CHECK(w.Source(now) == now);
  const auto r = w.End(now);
  CHECK(r.has_value());
  CHECK(r.has_value() && (*r)[0] == kP[0] && (*r)[1] == kP[1] && (*r)[2] == kP[2]);
  CHECK(r.has_value() && (*r)[3] == kP[3] && (*r)[4] == kP[4] && (*r)[5] == kP[5]);
  CHECK(r.has_value() && (*r)[6] == now[6] && (*r)[7] == now[7] && (*r)[8] == now[8]);
  CHECK(w.rewritten == 1);
}

void CaseWindowClosedSourceIgnoresMoved() {  // (ix)
  neck::Window w;
  w.Begin(kP, kM);
  w.End(kM);
  CHECK(w.Source(kM) == kM);
}

void CaseWindowSignedZeroWordIsDifferent() {  // (x)
  Words9 m = kM;
  m[4] = 0x00000000u;  // +0.0 in the stored moved rows
  Words9 now = m;
  now[4] = kNegZero;   // -0.0 in the live rows: float-equal, not bit-equal
  neck::Window w;
  w.Begin(kP, m);
  CHECK(w.Source(now) == now);
}

// Fix round 1 (review Minor 1): a LEADING zero column. Identity chest, h4 = 0, d = (0, 0.02, -0.03): t = (0, 0.02,
// -0.03); column x is skipped (its -0.0 words stay -0.0) and columns y and z after it still move (a skip written as
// `break` leaves them).
void CaseMovedLeadingZeroColumn() {
  const Words9 in = {kNegZero, Bits(1.0f), Bits(2.0f), Bits(0.5f), Bits(-0.25f),
                     Bits(4.0f), kNegZero, Bits(0.75f), Bits(-3.0f)};
  const Words9 out = neck::Moved(in, kIdent, {0.0f, 0.02f, -0.03f}, kZero);
  CHECK(out[0] == kNegZero);
  CHECK(out[1] == Bits(1.0f + 0.02f));
  CHECK(out[2] == Bits(2.0f + -0.03f));
  CHECK(out[3] == Bits(0.5f));
  CHECK(out[4] == Bits(-0.25f + 0.02f));
  CHECK(out[5] == Bits(4.0f + -0.03f));
  CHECK(out[6] == kNegZero);
  CHECK(out[7] == Bits(0.75f + 0.02f));
  CHECK(out[8] == Bits(-3.0f + -0.03f));
}

// Fix round 1 (review Minor 2): End compares bits. Now equals moved except word 4 holds -0.0 where moved holds +0.0
// (float-equal, not bit-equal): bone 17 counts rewritten and keeps now's words; bones 1 and 21 are restored.
void CaseWindowEndSignedZeroWordIsRewritten() {
  Words9 m = kM;
  m[4] = 0x00000000u;
  Words9 now = m;
  now[4] = kNegZero;
  neck::Window w;
  w.Begin(kP, m);
  const auto r = w.End(now);
  CHECK(r.has_value());
  CHECK(r.has_value() && (*r)[0] == kP[0] && (*r)[1] == kP[1] && (*r)[2] == kP[2]);
  CHECK(r.has_value() && (*r)[3] == now[3] && (*r)[4] == kNegZero && (*r)[5] == now[5]);
  CHECK(r.has_value() && (*r)[6] == kP[6] && (*r)[7] == kP[7] && (*r)[8] == kP[8]);
  CHECK(w.rewritten == 1);
}

// ---- the draw guard's words (fix 4b Task 1): Window::GuardRow ----

static_assert(neck::kMovedBones == std::array<uint32_t, 3>{1, 17, 21});

using Row3 = std::array<uint32_t, 3>;
// Words9 order: bone 1, bone 17, bone 21 (x, y, z each). Every word of the three sets is a different bit pattern
// (checked in guard_row_closed_is_now); the expected rows below are these literals, written out.
const Words9 kGuardPristine = {0x3F000001u, 0x3F100002u, 0x3F200003u, 0x3F300004u, 0x3F400005u,
                               0x3F500006u, 0x3F600007u, 0x3F700008u, 0x3F800009u};
const Words9 kGuardMoved = {0x40000011u, 0x40100012u, 0x40200013u, 0x40300014u, 0x40400015u,
                            0x40500016u, 0x40600017u, 0x40700018u, 0x40800019u};
const Words9 kGuardOther = {0x41000021u, 0x41100022u, 0x41200023u, 0x41300024u, 0x41400025u,
                            0x41500026u, 0x41600027u, 0x41700028u, 0x41800029u};
const Row3 kPristine1 = {0x3F000001u, 0x3F100002u, 0x3F200003u};
const Row3 kPristine17 = {0x3F300004u, 0x3F400005u, 0x3F500006u};
const Row3 kPristine21 = {0x3F600007u, 0x3F700008u, 0x3F800009u};
const Row3 kMoved1 = {0x40000011u, 0x40100012u, 0x40200013u};
const Row3 kMoved17 = {0x40300014u, 0x40400015u, 0x40500016u};
const Row3 kMoved21 = {0x40600017u, 0x40700018u, 0x40800019u};
const Row3 kOther1 = {0x41000021u, 0x41100022u, 0x41200023u};
const Row3 kOther17 = {0x41300024u, 0x41400025u, 0x41500026u};
const Row3 kOther21 = {0x41600027u, 0x41700028u, 0x41800029u};

bool GuardWordsDistinct() {
  std::vector<uint32_t> all;
  for (const Words9& set : {kGuardPristine, kGuardMoved, kGuardOther}) all.insert(all.end(), set.begin(), set.end());
  for (size_t i = 0; i < all.size(); ++i)
    for (size_t k = i + 1; k < all.size(); ++k)
      if (all[i] == all[k]) return false;
  return all.size() == 27;
}

void CaseGuardRowClosedIsNow() {
  CHECK(GuardWordsDistinct());  // fixture precondition
  const neck::Window fresh;
  CHECK(!fresh.open);
  CHECK(fresh.GuardRow(0, kGuardMoved) == kMoved1);
  CHECK(fresh.GuardRow(1, kGuardMoved) == kMoved17);
  CHECK(fresh.GuardRow(2, kGuardMoved) == kMoved21);
  CHECK(fresh.GuardRow(0, kGuardOther) == kOther1);
  CHECK(fresh.GuardRow(1, kGuardOther) == kOther17);
  CHECK(fresh.GuardRow(2, kGuardOther) == kOther21);
  neck::Window w;
  w.Begin(kGuardPristine, kGuardMoved);
  w.End(kGuardMoved);
  // Closed, yet it still holds the saved words, so only `open` keeps them out of the answer.
  CHECK(!w.open && w.pristine == kGuardPristine && w.moved == kGuardMoved);
  CHECK(w.GuardRow(0, kGuardMoved) == kMoved1);
  CHECK(w.GuardRow(1, kGuardMoved) == kMoved17);
  CHECK(w.GuardRow(2, kGuardMoved) == kMoved21);
  CHECK(w.GuardRow(0, kGuardOther) == kOther1);
  CHECK(w.GuardRow(1, kGuardOther) == kOther17);
  CHECK(w.GuardRow(2, kGuardOther) == kOther21);
}

void CaseGuardRowOpenMovedIsPristine() {
  neck::Window w;
  w.Begin(kGuardPristine, kGuardMoved);
  CHECK(w.GuardRow(0, kGuardMoved) == kPristine1);
  CHECK(w.GuardRow(1, kGuardMoved) == kPristine17);
  CHECK(w.GuardRow(2, kGuardMoved) == kPristine21);
}

void CaseGuardRowRewrittenBoneIsNow() {
  // One word of bone 17 (b = 1) rewritten at a time; `want` is that bone's live row.
  struct Rewrite {
    size_t word;
    Row3 want;
  };
  const Rewrite rewrites[] = {{3, {0x41300024u, 0x40400015u, 0x40500016u}},
                              {4, {0x40300014u, 0x41400025u, 0x40500016u}},
                              {5, {0x40300014u, 0x40400015u, 0x41500026u}}};
  for (const Rewrite& r : rewrites) {
    neck::Window w;
    w.Begin(kGuardPristine, kGuardMoved);
    Words9 now = kGuardMoved;
    now[r.word] = kGuardOther[r.word];
    CHECK(w.GuardRow(1, now) == r.want);
    CHECK(w.GuardRow(0, now) == kPristine1);
    CHECK(w.GuardRow(2, now) == kPristine21);
  }
}

void CaseGuardRowComparesBits() {
  Words9 m = kGuardMoved;
  m[4] = 0x00000000u;  // +0.0 in the stored moved rows
  Words9 now = m;
  now[4] = kNegZero;   // -0.0 in the live rows: float-equal, not bit-equal
  CHECK(std::bit_cast<float>(m[4]) == std::bit_cast<float>(now[4]));  // fixture precondition
  neck::Window w;
  w.Begin(kGuardPristine, m);
  const Row3 want = {0x40300014u, 0x80000000u, 0x40500016u};
  CHECK(w.GuardRow(1, now) == want);
}

struct Case {
  const char* name;
  void (*run)();
};
const Case kCases[] = {
    {"parse_good_files", CaseParseGoodFiles},
    {"parse_size_refusals", CaseParseSizeRefusals},
    {"parse_magic_refusals", CaseParseMagicRefusals},
    {"parse_character_refusals", CaseParseCharacterRefusals},
    {"parse_value_refusals", CaseParseValueRefusals},
    {"moved_rotated_exact", CaseMovedRotatedExact},
    {"moved_nonzero_h4_exact", CaseMovedNonZeroH4Exact},
    {"moved_zero_column_keeps_negative_zero", CaseMovedZeroColumnKeepsNegativeZero},
    {"moved_zero_delta_bit_equal", CaseMovedZeroDeltaBitEqual},
    {"model_holds_tolerance", CaseModelHoldsTolerance},
    {"model_holds_nan", CaseModelHoldsNaN},
    {"model_holds_rotated_chest", CaseModelHoldsRotatedChest},
    {"window_closed_and_paired", CaseWindowClosedAndPaired},
    {"window_all_rewritten", CaseWindowAllRewritten},
    {"window_end_while_closed", CaseWindowEndWhileClosed},
    {"window_two_bones_rewritten", CaseWindowTwoBonesRewritten},
    {"window_next_begin_saves_new_now", CaseWindowNextBeginSavesNewNow},
    {"window_lost_restore_rows_still_moved", CaseWindowLostRestoreRowsStillMoved},
    {"window_lost_restore_rows_rebuilt", CaseWindowLostRestoreRowsRebuilt},
    {"window_lost_restore_one_bone_rewritten", CaseWindowLostRestoreOneBoneRewritten},
    {"window_last_word_differs", CaseWindowLastWordDiffers},
    {"window_closed_source_ignores_moved", CaseWindowClosedSourceIgnoresMoved},
    {"window_signed_zero_word_is_different", CaseWindowSignedZeroWordIsDifferent},
    {"moved_leading_zero_column", CaseMovedLeadingZeroColumn},
    {"window_end_signed_zero_word_is_rewritten", CaseWindowEndSignedZeroWordIsRewritten},
    {"guard_row_closed_is_now", CaseGuardRowClosedIsNow},
    {"guard_row_open_moved_is_pristine", CaseGuardRowOpenMovedIsPristine},
    {"guard_row_rewritten_bone_is_now", CaseGuardRowRewrittenBoneIsNow},
    {"guard_row_compares_bits", CaseGuardRowComparesBits},
};

}  // namespace

int main() {
  for (const auto& c : kCases) {
    std::printf("== %s\n", c.name);
    std::fflush(stdout);
    c.run();
  }
  if (g_failures == 0)
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  else
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
