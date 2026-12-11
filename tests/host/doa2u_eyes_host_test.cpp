// Host test of src/doa4_doa2u_eyes.cpp (DOA2U phase 2 plan, Task 9): the D2EYE1 file parser and the eye correction
// (ruling Q9.5). The test builds the game's native eye matrix M = R.T(p4).H itself (its own row-vector multiply in
// double, rounded to float as the guest stores it) and requires the corrected matrix to equal R.T(p2).H.
// Built by run_doa2u_eyes_test.bat; prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.

#include "../../src/doa4_doa2u_eyes.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>
#include <vector>

namespace {

namespace eyes = doa4::doa2u_eyes;
using Bytes = std::vector<uint8_t>;
using D4 = std::array<std::array<double, 4>, 4>;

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

// ---- the test's own matrix maths (double, row-vector form: v' = v.M, row 3 = translation) ----

D4 Identity() {
  D4 m{};
  for (int i = 0; i < 4; ++i) m[i][i] = 1;
  return m;
}
D4 Mul(const D4& a, const D4& b) {  // a then b: (a.b)[i][j] = sum_k a[i][k] b[k][j]
  D4 m{};
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j)
      for (int k = 0; k < 4; ++k) m[i][j] += a[i][k] * b[k][j];
  return m;
}
D4 Translation(const eyes::Vec3& p) {
  D4 m = Identity();
  for (int j = 0; j < 3; ++j) m[3][j] = p[j];
  return m;
}
// Rotation by `angle` about the unit axis (Rodrigues), as a row-vector matrix (rows 0-2 = the rotated basis).
D4 Rotation(std::array<double, 3> axis, double angle) {
  const double n = std::sqrt(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
  for (auto& a : axis) a /= n;
  const double c = std::cos(angle), s = std::sin(angle), t = 1 - c;
  const double x = axis[0], y = axis[1], z = axis[2];
  D4 m = Identity();
  m[0] = {t * x * x + c, t * x * y + s * z, t * x * z - s * y, 0};
  m[1] = {t * x * y - s * z, t * y * y + c, t * y * z + s * x, 0};
  m[2] = {t * x * z + s * y, t * y * z - s * x, t * z * z + c, 0};
  return m;
}
D4 Yaw(double a) { return Rotation({0, 1, 0}, a); }
D4 Pitch(double a) { return Rotation({1, 0, 0}, a); }
eyes::Matrix ToFloat(const D4& m) {
  eyes::Matrix f{};
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j) f[size_t(i * 4 + j)] = float(m[i][j]);
  return f;
}
bool Near(const eyes::Matrix& got, const D4& want, double tol) {
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 4; ++j)
      if (!(std::fabs(double(got[size_t(i * 4 + j)]) - want[i][j]) <= tol)) return false;
  return true;
}
bool SameBits(float a, float b) { return std::bit_cast<uint32_t>(a) == std::bit_cast<uint32_t>(b); }
// rows 0-2 and row 3 [3] bit-equal
bool UntouchedPart(const eyes::Matrix& a, const eyes::Matrix& b) {
  for (size_t k = 0; k < 12; ++k)
    if (!SameBits(a[k], b[k])) return false;
  return SameBits(a[15], b[15]);
}

// ---- fixtures ----

struct Head {
  D4 m;
};
// Three heads: rotations of 35, 70 and 125 degrees about skew axes, with translations (|row 3| <= 10).
std::vector<D4> Heads() {
  std::vector<D4> out;
  const std::array<double, 3> axes[3] = {{1, 2, 3}, {-2, 1, 0.5}, {0.3, -1, 2}};
  const double angles[3] = {35, 70, 125};
  const eyes::Vec3 moves[3] = {{0.1f, 1.5f, -0.2f}, {3, -2, 4}, {-5, 7, 1}};
  for (int k = 0; k < 3; ++k) {
    D4 h = Rotation(axes[k], angles[k] * 3.14159265358979323846 / 180);
    for (int j = 0; j < 3; ++j) h[3][j] = moves[k][j];
    out.push_back(h);
  }
  return out;
}
// Look-at rotations R = Rp.Ry (the writer pre-multiplies yaw, then pitch): identity and the four corners of a
// +-0.7 rad yaw, +-0.35 rad pitch box (standing in for the clamp polygon's extremes).
std::vector<D4> LookAts() {
  std::vector<D4> out{Identity()};
  for (double y : {0.7, -0.7})
    for (double p : {0.35, -0.35}) out.push_back(Mul(Pitch(p), Yaw(y)));
  return out;
}
// DOA4's pivots (Gen Fu's rows 17 and 21) and DOA2U-like pivots; d = p2 - p4 has three non-zero distinct components
// per eye, and eye 21's p2 is not eye 17's mirrored.
const std::array<eyes::Vec3, 2> kNative = {{{0.0302f, 0.1347f, 0.0772f}, {-0.0302f, 0.1347f, 0.0772f}}};
const eyes::Pivots kPivots = {6, {{{0.0802f, 0.2147f, 0.0172f}, {-0.1002f, 0.1647f, 0.1672f}}}};

eyes::Vec3 Delta(size_t b) {
  return {kPivots.eye[b][0] - kNative[b][0], kPivots.eye[b][1] - kNative[b][1], kPivots.eye[b][2] - kNative[b][2]};
}
// The native slot as the game writes it: R.T(p4).H, rounded to float.
eyes::Matrix Native(const D4& r, const D4& h, const eyes::Vec3& p4) { return ToFloat(Mul(Mul(r, Translation(p4)), h)); }

// ---- cases ----

void CaseFixtureConditions() {
  // Each condition keeps a listed mutant separable (S5): checked here so a later edit cannot make it vacuous.
  for (size_t b = 0; b < 2; ++b) {
    const auto d = Delta(b);
    CHECK(d[0] != 0 && d[1] != 0 && d[2] != 0);
    CHECK(d[0] != d[1] && d[1] != d[2] && d[0] != d[2]);
  }
  CHECK(!(kPivots.eye[1][0] == -kPivots.eye[0][0] && kPivots.eye[1][1] == kPivots.eye[0][1] &&
          kPivots.eye[1][2] == kPivots.eye[0][2]));
  for (const auto& h : Heads()) {
    for (size_t b = 0; b < 2; ++b) {
      const auto d = Delta(b);
      double diff = 0;
      for (int j = 0; j < 3; ++j) {
        double row = 0, column = 0;
        for (int i = 0; i < 3; ++i) {
          row += d[size_t(i)] * h[i][j];
          column += d[size_t(i)] * h[j][i];
        }
        diff = std::fmax(diff, std::fabs(row - column));
      }
      CHECK(diff > 1e-3);  // d.H != d.H^T: a transposed head is caught
    }
    double t = 0;
    for (int j = 0; j < 3; ++j) t += h[3][j] * h[3][j];
    CHECK(std::sqrt(t) <= 10);
    CHECK(h[0][3] == 0 && h[1][3] == 0 && h[2][3] == 0 && h[3][3] == 1);  // affine
  }
}

void CaseEyeCentreFixedUnderRotation() {
  for (const auto& h : Heads()) {
    const eyes::Matrix head = ToFloat(h);
    for (const auto& r : LookAts()) {
      std::array<eyes::Matrix, 2> slots = {Native(r, h, kNative[0]), Native(r, h, kNative[1])};
      eyes::Correct(slots, head, kNative, kPivots);
      for (size_t b = 0; b < 2; ++b) {
        const D4 want = Mul(Mul(r, Translation(kPivots.eye[b])), h);
        CHECK(Near(slots[b], want, 1e-5));
        // row 3 = (p2, 1).H = p2.H3x3 + H row 3, whatever R is
        bool row3 = true;
        for (int j = 0; j < 3; ++j) {
          double v = h[3][j];
          for (int i = 0; i < 3; ++i) v += double(kPivots.eye[b][size_t(i)]) * h[i][j];
          row3 = row3 && std::fabs(double(slots[b][size_t(12 + j)]) - v) <= 1e-5;
        }
        CHECK(row3);
      }
    }
  }
}

void CaseEye21UsesItsOwnPivots() {
  const D4 h = Heads()[1];
  const D4 r = LookAts()[2];
  std::array<eyes::Matrix, 2> slots = {Native(r, h, kNative[0]), Native(r, h, kNative[1])};
  eyes::Correct(slots, ToFloat(h), kNative, kPivots);
  CHECK(Near(slots[1], Mul(Mul(r, Translation(kPivots.eye[1])), h), 1e-5));
  const eyes::Vec3 mirrored = {-kPivots.eye[0][0], kPivots.eye[0][1], kPivots.eye[0][2]};
  CHECK(!Near(slots[1], Mul(Mul(r, Translation(mirrored)), h), 1e-3));
}

void CaseRows0To2Unchanged() {
  for (const auto& h : Heads()) {
    const D4 r = LookAts()[1];
    const std::array<eyes::Matrix, 2> before = {Native(r, h, kNative[0]), Native(r, h, kNative[1])};
    auto slots = before;
    eyes::Correct(slots, ToFloat(h), kNative, kPivots);
    CHECK(UntouchedPart(slots[0], before[0]));
    CHECK(UntouchedPart(slots[1], before[1]));
  }
}

void CaseZeroDeltaBytesEqual() {
  // p2 = p4: nothing moves, bit for bit, also a -0.0 in row 3 (adding +0.0 would turn it into +0.0).
  const eyes::Pivots same = {6, kNative};
  for (const auto& h : Heads()) {
    auto slot0 = Native(LookAts()[3], h, kNative[0]);
    slot0[13] = -0.0f;
    const std::array<eyes::Matrix, 2> before = {slot0, Native(LookAts()[3], h, kNative[1])};
    auto slots = before;
    eyes::Correct(slots, ToFloat(h), kNative, same);
    CHECK(std::memcmp(slots.data(), before.data(), sizeof before) == 0);
  }
}

// ---- the file ----

void PutF(Bytes& b, float f) {
  const uint32_t u = std::bit_cast<uint32_t>(f);
  for (int i = 0; i < 4; ++i) b.push_back(uint8_t(u >> (8 * i)));
}
Bytes File(const char* magic, int character, const std::array<float, 6>& v) {
  Bytes b(magic, magic + 6);
  b.push_back(uint8_t(character));
  for (float f : v) PutF(b, f);
  return b;
}
const std::array<float, 6> kValues = {0.0331f, 0.1412f, 0.0805f, -0.0297f, 0.1438f, 0.0759f};

bool RefusedWith(const Bytes& b, const std::string& want) {
  std::string reason;
  const auto got = eyes::ParseFile(b, &reason);
  const bool ok = !got && reason == want;
  if (!ok) std::printf("  refused=%d reason \"%s\", expected \"%s\"\n", int(!got), reason.c_str(), want.c_str());
  return ok;
}
bool Accepted(const Bytes& b) {
  std::string reason;
  const auto got = eyes::ParseFile(b, &reason);
  if (!got) std::printf("  refused: \"%s\"\n", reason.c_str());
  return got.has_value();
}

void CaseEyesFileParseRefusals() {
  const std::string size = "eyes file size is not 31 bytes", magic = "eyes file magic is not D2EYE1",
                    character = "eyes file character outside 0..24", finite = "eyes file value not finite",
                    range = "eyes file value outside -0.5..0.5";
  // A valid file: the six floats bit-equal, read little-endian (each value's big-endian reading differs).
  const Bytes valid = File("D2EYE1", 6, kValues);
  CHECK(valid.size() == eyes::kFileBytes);
  std::string reason;
  const auto got = eyes::ParseFile(valid, &reason);
  CHECK(got.has_value());
  if (got) {
    CHECK(got->character == 6);
    for (size_t k = 0; k < 6; ++k) {
      CHECK(SameBits(got->eye[k / 3][k % 3], kValues[k]));
      CHECK(std::byteswap(std::bit_cast<uint32_t>(kValues[k])) != std::bit_cast<uint32_t>(kValues[k]));
    }
  }
  CHECK(eyes::ParseFile(valid, nullptr).has_value());  // no reason pointer is fine
  // size: 30 and 32 bytes (the parser's own check; the runtime's read_role refuses 32 first, with its own reason)
  Bytes cut = valid;
  cut.pop_back();
  CHECK(RefusedWith(cut, size));
  Bytes longer = valid;
  longer.push_back(0);
  CHECK(RefusedWith(longer, size));
  CHECK(RefusedWith(Bytes{}, size));
  // magic
  CHECK(RefusedWith(File("D2EYE2", 6, kValues), magic));
  CHECK(RefusedWith(File("d2eye1", 6, kValues), magic));
  // character: 24 accepted, 25 and 255 refused
  CHECK(Accepted(File("D2EYE1", 24, kValues)));
  CHECK(Accepted(File("D2EYE1", 0, kValues)));
  CHECK(RefusedWith(File("D2EYE1", 25, kValues), character));
  CHECK(RefusedWith(File("D2EYE1", 255, kValues), character));
  // not finite: NaN fails every comparison, so only the finite check can refuse it (first and last value)
  for (size_t at : {size_t(0), size_t(5)}) {
    auto v = kValues;
    v[at] = std::numeric_limits<float>::quiet_NaN();
    CHECK(RefusedWith(File("D2EYE1", 6, v), finite));
    v[at] = std::numeric_limits<float>::infinity();
    std::string why;
    CHECK(!eyes::ParseFile(File("D2EYE1", 6, v), &why).has_value());  // inf: refused (by either check)
  }
  // range: +-0.5 accepted, the next float beyond refused (in every position)
  for (size_t at = 0; at < 6; ++at) {
    auto v = kValues;
    v[at] = 0.5f;
    CHECK(Accepted(File("D2EYE1", 6, v)));
    v[at] = -0.5f;
    CHECK(Accepted(File("D2EYE1", 6, v)));
    v[at] = std::nextafter(0.5f, 1.0f);
    CHECK(RefusedWith(File("D2EYE1", 6, v), range));
    v[at] = std::nextafter(-0.5f, -1.0f);
    CHECK(RefusedWith(File("D2EYE1", 6, v), range));
  }
}

void CaseSanitizeEyeMorphApa() {
  // Synthetic face eye-morph channel matching DOA2U Kasumi's geometry:
  // 6 vertices: 2 left upper lid (x > 0), 2 right upper lid (x < 0), 2 inner brows.
  // Poses:
  //   0: neutral open
  //   1: blink (both upper lids drop -24 mm)
  //   2: DOA2U Kasumi req 101 bug (both upper lids drop -24 mm + brows +9.6 mm)
  //   3: open worried brows (lids 0 mm, brows +9.6 mm)
  //   4: open angry brows (lids -2.5 mm = ~10% of blink, brows -2.2 mm)
  //   5: one-eye wink (left lid drops -24 mm, right lid 0 mm)
  constexpr uint32_t kPoses = 6, kRecs = 6;
  const std::array<eyes::Vec3, kRecs> base = {{
      {0.030f, 0.120f, 0.080f},   // left lid 0
      {0.025f, 0.120f, 0.080f},   // left lid 1
      {-0.030f, 0.120f, 0.080f},  // right lid 0
      {-0.025f, 0.120f, 0.080f},  // right lid 1
      {0.015f, 0.138f, 0.082f},   // left brow
      {-0.015f, 0.138f, 0.082f},  // right brow
  }};
  std::vector<eyes::Vec3> poses(kPoses * kRecs);
  auto put = [&](uint32_t p, float dl, float dr, float db) {
    for (uint32_t r = 0; r < kRecs; ++r) poses[p * kRecs + r] = base[r];
    poses[p * kRecs + 0][1] += dl;
    poses[p * kRecs + 1][1] += dl;
    poses[p * kRecs + 2][1] += dr;
    poses[p * kRecs + 3][1] += dr;
    poses[p * kRecs + 4][1] += db;
    poses[p * kRecs + 5][1] += db;
  };
  put(0, 0.0f, 0.0f, 0.0f);
  put(1, -0.024f, -0.024f, 0.0f);
  put(2, -0.024f, -0.024f, +0.0096f);
  put(3, 0.0f, 0.0f, +0.0096f);
  put(4, -0.0025f, -0.0025f, -0.0022f);
  put(5, -0.024f, 0.0f, 0.0f);

  // Case 1: DOA2U Kasumi / Ayane pattern (101 -> closed, 102 -> open, 103 -> open, 2 -> wink, 1 -> blink)
  std::vector<eyes::EyeMorphEntry> apa = {
      {0, 0}, {1, 1}, {2, 5}, {101, 2}, {102, 3}, {103, 4},
  };
  const auto res = eyes::SanitizeEyeMorphApa(apa, kPoses, kRecs, poses);
  CHECK(res.sanitized == 1);
  CHECK(res.max_lid_ratio > 0.99f && res.max_lid_ratio < 1.01f);
  CHECK(apa[0].pose == 0);  // neutral preserved
  CHECK(apa[1].pose == 1);  // blink preserved
  CHECK(apa[2].pose == 5);  // wink (req 2 < 100) preserved
  CHECK(apa[3].pose == 0);  // req 101 closed-eye rewritten to neutral 0
  CHECK(apa[4].pose == 3);  // req 102 open worried preserved
  CHECK(apa[5].pose == 4);  // req 103 open angry (~10% lid) preserved

  // Idempotent on second call
  const auto res2 = eyes::SanitizeEyeMorphApa(apa, kPoses, kRecs, poses);
  CHECK(res2.sanitized == 0);

  // Case 2: DOA3 Tina pattern (req 102 mapped to one-eye wink pose 5)
  std::vector<eyes::EyeMorphEntry> tina = {{0, 0}, {1, 1}, {2, 1}, {102, 5}};
  const auto res_tina = eyes::SanitizeEyeMorphApa(tina, kPoses, kRecs, poses);
  CHECK(res_tina.sanitized == 1);
  CHECK(tina[1].pose == 1);  // blink preserved
  CHECK(tina[2].pose == 1);  // req 2 preserved
  CHECK(tina[3].pose == 0);  // req 102 wink rewritten to 0

  // Case 3: No blink entry -> untouched
  std::vector<eyes::EyeMorphEntry> no_blink = {{0, 0}, {101, 2}};
  CHECK(eyes::SanitizeEyeMorphApa(no_blink, kPoses, kRecs, poses).sanitized == 0);
  CHECK(no_blink[1].pose == 2);

  // Case 4: Size mismatch -> untouched
  std::vector<eyes::EyeMorphEntry> bad = {{0, 0}, {1, 1}, {101, 2}};
  CHECK(eyes::SanitizeEyeMorphApa(bad, kPoses, kRecs, std::span<const eyes::Vec3>(poses.data(), 2)).sanitized == 0);
  CHECK(bad[2].pose == 2);
}

struct Case {
  const char* name;
  void (*run)();
};
const Case kCases[] = {
    {"fixture_conditions", CaseFixtureConditions},
    {"eye_centre_fixed_under_rotation", CaseEyeCentreFixedUnderRotation},
    {"eye_21_uses_its_own_pivots", CaseEye21UsesItsOwnPivots},
    {"rows_0_to_2_unchanged", CaseRows0To2Unchanged},
    {"zero_delta_bytes_equal", CaseZeroDeltaBytesEqual},
    {"eyes_file_parse_refusals", CaseEyesFileParseRefusals},
    {"sanitize_eye_morph_apa", CaseSanitizeEyeMorphApa},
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
