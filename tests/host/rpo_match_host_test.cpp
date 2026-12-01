// Host test for the repeated-input bundle codec (src/retail/rpo_match.h; match-wait plan Task 2: each input datagram
// of a DOA ONLINE room match also carries copies of the last few). Built and run by run_rpo_match_test.bat. Pure: no
// file, no socket, no thread.
//
// Fixtures. MakeInput is a STAND-IN for the game's input builder (sub_8242F368), written from the layout in
// rpo_match.h. No captured datagram exists to check it against, so every check here that builds its input with
// MakeInput is a consistency check between the stand-in and the codec; the layout itself is first checked against the
// real game in the plan's Task 8 (first pair run). ParseInputReadsFields pins MakeInput's bytes at their offsets.
// MakeInput fills the input bytes with byte = frame * 31 + offset, so pieces differ per frame and per offset and a
// swapped length or a wrong span shows. The look-alike refusals are told apart by construction: RefusesBadPrimary has
// the primary bad and every repeat good; RefusesNonInputPiece a good primary and the MIDDLE repeat bad;
// RefusesNestedBundle a good primary and one repeat that is a PackBundle output (it documents the case; the repeat
// ParseInput branch is also killed by RefusesNonInputPiece, so no single mutant is killed by it alone). RefusesCount6
// carries six valid count-1 pieces that the lengths consume exactly (4 + 6 x 55 = 334 bytes), so only the n rule
// refuses it.

#include "../../src/retail/rpo_match.h"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <span>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace mt = doa4::rpo::match;
using mt::Bytes;

static void PutBE(Bytes& b, size_t at, uint64_t v, int width) {
  for (int i = 0; i < width; ++i) b[at + i] = static_cast<uint8_t>(v >> (8 * (width - 1 - i)));
}

// Stand-in for the game's builder (see the file comment): +0 u16 = 28*count + 23; +2 u8 = 9; +3 u64 match id;
// +11 u16 voice length = 0; +13 u64 sender; +21 u32 frame; +25 count*28 input bytes. Size = 28*count + 25.
static Bytes MakeInput(uint64_t match_id, uint64_t sender, uint32_t frame, int count) {
  Bytes b(static_cast<size_t>(28 * count + 25), 0);
  PutBE(b, 0, static_cast<uint64_t>(28 * count + 23), 2);
  b[2] = 9;
  PutBE(b, 3, match_id, 8);
  PutBE(b, 11, 0, 2);
  PutBE(b, 13, sender, 8);
  PutBE(b, 21, frame, 4);
  for (size_t off = 0; off < static_cast<size_t>(28 * count); ++off)
    b[25 + off] = static_cast<uint8_t>(frame * 31u + off);
  return b;
}

static constexpr uint64_t kMatch = 0x0102030405060708ull;
static constexpr uint64_t kSender = 0x1112131415161718ull;

static Bytes In(uint32_t frame, int count = 1) { return MakeInput(kMatch, kSender, frame, count); }

// A bundle built by hand (no PackBundle), so the refusal fixtures can carry any version, n and pieces.
static Bytes RawBundle(uint8_t version, uint8_t n, const std::vector<Bytes>& pieces) {
  Bytes b = {0xFF, 0xB1, version, n};
  for (const Bytes& p : pieces) {
    b.push_back(static_cast<uint8_t>(p.size() >> 8));
    b.push_back(static_cast<uint8_t>(p.size()));
    b.insert(b.end(), p.begin(), p.end());
  }
  return b;
}

// A good five-piece bundle: primary frame 6, repeats frames 2..5 (oldest first), counts 1, 2, 3, 4 and 1 for the
// primary. Packed by hand so that the refusal tests do not depend on PackBundle.
static std::vector<Bytes> FivePieces() { return {In(6, 1), In(2, 1), In(3, 2), In(4, 3), In(5, 4)}; }

static bool Refused(const Bytes& d) { return !mt::UnpackBundle(d).has_value(); }

// ---- ParseInput ----
static void AcceptsCounts1To4() {
  const size_t sizes[] = {53, 81, 109, 137};
  for (int c = 1; c <= 4; ++c) {
    Bytes b = In(7, c);
    CHECK(b.size() == sizes[c - 1]);
    auto info = mt::ParseInput(b);
    CHECK(info.has_value() && info->frame == 7 && info->sender == kSender && info->match_id == kMatch);
  }
}

static void RefusesCount5() {
  Bytes b = In(7, 5);  // MakeInput writes 28*5 + 23 = 163 and 165 bytes: size == BE16(+0) + 2 still holds
  CHECK(b.size() == 165 && b[0] == 0 && b[1] == 163);
  CHECK(!mt::ParseInput(b).has_value());
}

// +0 not of the form 28*count + 23 (52, 24 bytes past 28 short), with size == +0 + 2 kept, so only the form refuses it.
static void ParseInputRefusesLengthNotOfCountForm() {
  Bytes b = In(7, 1);
  b.push_back(0x5A);  // 54 bytes
  PutBE(b, 0, 52, 2);
  CHECK(b.size() == 54);
  CHECK(!mt::ParseInput(b).has_value());
  Bytes c = In(7, 2);  // 81 bytes; +0 = 79 is the right one
  c.push_back(0x5A);
  PutBE(c, 0, 80, 2);
  CHECK(c.size() == 82);
  CHECK(!mt::ParseInput(c).has_value());
}

static void RefusesInputWithVoice() {
  Bytes b = In(7);
  b[12] = 1;  // BE16(+11) == 1: a reader of the single byte +11 sees 0
  CHECK(!mt::ParseInput(b).has_value());
  Bytes c = In(7);
  c[11] = 1;  // BE16(+11) == 256: a reader of the single byte +12 sees 0
  CHECK(!mt::ParseInput(c).has_value());
}

static void ParseInputReadsFields() {
  Bytes b = MakeInput(0x0102030405060708ull, 0x1112131415161718ull, 0x00ABCDEFu, 1);
  // The stand-in's bytes at the layout's offsets (big-endian).
  CHECK(b[0] == 0x00 && b[1] == 0x33 && b[2] == 9);
  CHECK(b[3] == 0x01 && b[10] == 0x08 && b[11] == 0 && b[12] == 0);
  CHECK(b[13] == 0x11 && b[20] == 0x18);
  CHECK(b[21] == 0x00 && b[22] == 0xAB && b[23] == 0xCD && b[24] == 0xEF);
  auto info = mt::ParseInput(b);
  CHECK(info.has_value() && info->match_id == 0x0102030405060708ull);
  CHECK(info.has_value() && info->sender == 0x1112131415161718ull);
  CHECK(info.has_value() && info->frame == 0x00ABCDEFu);
}

static void ParseInputRefusesControl() {
  const uint32_t frames[] = {0x80000005u, 0xFFFFFFFFu, 0xFFFFFFFEu, 0xFFFFFFFCu};  // the top bit; codes -1, -2, -4
  for (uint32_t f : frames) CHECK(!mt::ParseInput(In(f)).has_value());
}

static void AcceptsFrame7FFFFFFF() {
  auto info = mt::ParseInput(In(0x7FFFFFFFu));
  CHECK(info.has_value() && info->frame == 0x7FFFFFFFu);
}

static void ParseInputRefusesWrongLength() {
  Bytes b52 = In(7);
  b52.pop_back();  // 52 bytes, +0 = 51
  CHECK(b52.size() == 52 && b52[1] == 51);
  CHECK(!mt::ParseInput(b52).has_value());
  Bytes b54 = In(7);
  b54.push_back(0x5A);  // 54 bytes, +0 = 51: past the size floor, so only size == BE16(+0) + 2 refuses it
  CHECK(b54.size() == 54 && b54[1] == 51);
  CHECK(!mt::ParseInput(b54).has_value());
}

// Count 0 (+0 = 23, 25 bytes, size == +0 + 2 kept). Documents a REDUNDANT rule: the size floor (53) refuses it before
// the count check is reached, so removing `count < 1` changes no result (review fix round 1, M3).
static void ParseInputRefusesCount0() {
  Bytes b = In(7, 0);
  CHECK(b.size() == 25 && b[0] == 0 && b[1] == 23 && b[2] == 9);
  CHECK(!mt::ParseInput(b).has_value());
}

// Every truncation is refused without an out-of-range read (rule A4: safe on any size). The hardened runner traps on
// a read past the end, so a weakened floor (for example `d.size() < 3`, which lets a 3-12-byte prefix reach the reads
// of +11/+12) turns this test red. The full input and the full bundle are accepted, so the sweep cannot pass by
// refusing everything (review fix round 1, finding 1).
static void PrefixSweepRefusesEveryTruncation() {
  Bytes in = In(7, 1);
  CHECK(in.size() == 53 && mt::ParseInput(in).has_value());
  for (size_t n = 0; n < in.size(); ++n) {
    std::span<const uint8_t> p(in.data(), n);
    CHECK(!mt::ParseInput(p).has_value());
    CHECK(!mt::IsBundle(p));
  }
  Bytes b = RawBundle(1, 5, FivePieces());
  CHECK(b.size() == 447 && mt::UnpackBundle(b).has_value());
  for (size_t n = 0; n < b.size(); ++n) CHECK(!mt::UnpackBundle(std::span<const uint8_t>(b.data(), n)).has_value());
}

static void ParseInputRefusesOtherType() {
  Bytes b = In(7);
  b[2] = 16;
  CHECK(!mt::ParseInput(b).has_value());
}

static void ParseInputAndIsBundleSafeOnTinyInputs() {
  Bytes full = In(7);
  Bytes prefix24(full.begin(), full.begin() + 24);  // a real input's first 24 bytes: +0 = 51, +2 = 9, the frame cut
  const Bytes tiny[] = {Bytes{}, Bytes{0xFF}, Bytes{0, 0}, prefix24};
  for (const Bytes& t : tiny) {
    CHECK(!mt::ParseInput(t).has_value());
    CHECK(!mt::IsBundle(t));
  }
}

// ---- IsBundle / PackBundle ----
static void PlainInputIsNotBundle() {
  for (int c = 1; c <= 4; ++c) CHECK(!mt::IsBundle(In(7, c)));
}

static void BundleStartsWithMagicAndIsBundle() {
  Bytes p = In(9);
  std::vector<Bytes> reps = {In(8)};
  Bytes b = mt::PackBundle(p, reps);
  CHECK(b.size() == 4 + 2 * (2 + 53));
  CHECK(b.size() >= 4 && b[0] == 0xFF && b[1] == 0xB1 && b[2] == 1 && b[3] == 2);
  CHECK(mt::IsBundle(b));
}

static void IsBundleNearMiss() {
  Bytes b = mt::PackBundle(In(9), std::vector<Bytes>{In(8)});
  Bytes b0 = b;
  if (b0.size() >= 2) b0[1] = 0xB0;
  Bytes b1 = b;
  if (b1.size() >= 2) b1[0] = 0xFE;
  CHECK(mt::IsBundle(b));
  CHECK(!mt::IsBundle(b0));
  CHECK(!mt::IsBundle(b1));
}

static void PrimaryOnlyIsUnchanged() {
  Bytes p = In(9, 3);
  CHECK(mt::PackBundle(p, std::span<const Bytes>{}) == p);
}

static void RoundTripFivePieces() {
  std::vector<Bytes> f = FivePieces();  // primary frame 6; repeats frames 2, 3, 4, 5
  std::vector<Bytes> reps(f.begin() + 1, f.end());
  Bytes b = mt::PackBundle(f[0], reps);
  CHECK(b.size() == 4 + 55 + 55 + 83 + 111 + 139);
  CHECK(b == RawBundle(1, 5, f));  // the wire form: header, then the primary, then the repeats oldest first
  auto u = mt::UnpackBundle(b);
  CHECK(u.has_value() && u->primary == f[0]);
  CHECK(u.has_value() && u->repeats.size() == 4);
  for (size_t i = 0; i < 4; ++i) {
    CHECK(u.has_value() && u->repeats.size() == 4 && u->repeats[i] == f[i + 1]);
    auto info = u.has_value() && u->repeats.size() == 4 ? mt::ParseInput(u->repeats[i]) : std::nullopt;
    CHECK(info.has_value() && info->frame == 2 + i);
  }
}

// ---- UnpackBundle: accepts ----
static void AcceptsBundleOfOne() {
  Bytes p = In(9, 2);
  auto u = mt::UnpackBundle(RawBundle(1, 1, {p}));
  CHECK(u.has_value() && u->primary == p && u->repeats.empty());
}

// ---- UnpackBundle: one refusal per rule ----
static void RefusesTruncatedHeader() {
  CHECK(Refused(Bytes{}));
  CHECK(Refused(Bytes{0xFF}));
  CHECK(Refused(Bytes{0xFF, 0xB1, 0x01}));
}

static void RefusesWrongMagic() {
  CHECK(Refused(In(9)));  // a plain input
  Bytes b = RawBundle(1, 5, FivePieces());
  CHECK(!Refused(b));  // the same bundle with the right magic is accepted
  b[1] = 0xB0;
  CHECK(Refused(b));
}

static void RefusesVersion2() {
  Bytes b = RawBundle(2, 5, FivePieces());
  CHECK(Refused(b));
}

static void RefusesVersion0And255() {
  CHECK(Refused(RawBundle(0, 5, FivePieces())));
  CHECK(Refused(RawBundle(255, 5, FivePieces())));
}

static void RefusesCount0() {
  CHECK(Refused(RawBundle(1, 0, {})));  // exactly 4 bytes: nothing left over, no piece
}

static void RefusesCount6() {
  std::vector<Bytes> six = {In(7), In(2), In(3), In(4), In(5), In(6)};
  Bytes b = RawBundle(1, 6, six);
  CHECK(b.size() == 334);
  CHECK(Refused(b));
}

static void RefusesTrailingByte() {
  Bytes b = RawBundle(1, 5, FivePieces());
  b.push_back(0);
  CHECK(Refused(b));
}

static void RefusesShortPiece() {
  Bytes b = RawBundle(1, 5, FivePieces());
  b.pop_back();  // the last piece's length (53) now runs one byte past the end
  CHECK(Refused(b));
}

static void RefusesTruncatedLengthField() {
  CHECK(Refused(Bytes{0xFF, 0xB1, 0x01, 0x01, 0x00}));  // a valid header and one byte of the first length field
}

static void RefusesRepeatOfOtherSender() {
  std::vector<Bytes> f = FivePieces();
  f[4] = MakeInput(kMatch, kSender + 1, 5, 4);  // the newest repeat: a check of only the first repeat misses it
  CHECK(Refused(RawBundle(1, 5, f)));
}

static void RefusesRepeatOfOtherMatch() {
  std::vector<Bytes> f = FivePieces();
  f[4] = MakeInput(kMatch + 1, kSender, 5, 4);
  CHECK(Refused(RawBundle(1, 5, f)));
}

static void RefusesNestedBundle() {
  std::vector<Bytes> f = FivePieces();
  f[2] = mt::PackBundle(In(3), std::vector<Bytes>{In(1)});
  CHECK(mt::IsBundle(f[2]));
  CHECK(Refused(RawBundle(1, 5, f)));
}

static void RefusesNonInputPiece() {
  std::vector<Bytes> f = FivePieces();
  f[2][2] = 16;  // the MIDDLE repeat (frame 3)
  CHECK(Refused(RawBundle(1, 5, f)));
}

static void RefusesBadPrimary() {
  std::vector<Bytes> f = FivePieces();
  f[0][2] = 16;  // the primary; every repeat good
  CHECK(Refused(RawBundle(1, 5, f)));
}

int main() {
  AcceptsCounts1To4();
  RefusesCount5();
  ParseInputRefusesLengthNotOfCountForm();
  RefusesInputWithVoice();
  ParseInputReadsFields();
  ParseInputRefusesControl();
  AcceptsFrame7FFFFFFF();
  ParseInputRefusesWrongLength();
  ParseInputRefusesOtherType();
  ParseInputRefusesCount0();
  ParseInputAndIsBundleSafeOnTinyInputs();
  PrefixSweepRefusesEveryTruncation();
  PlainInputIsNotBundle();
  BundleStartsWithMagicAndIsBundle();
  IsBundleNearMiss();
  PrimaryOnlyIsUnchanged();
  RoundTripFivePieces();
  AcceptsBundleOfOne();
  RefusesTruncatedHeader();
  RefusesWrongMagic();
  RefusesVersion2();
  RefusesVersion0And255();
  RefusesCount0();
  RefusesCount6();
  RefusesTrailingByte();
  RefusesShortPiece();
  RefusesTruncatedLengthField();
  RefusesRepeatOfOtherSender();
  RefusesRepeatOfOtherMatch();
  RefusesNestedBundle();
  RefusesNonInputPiece();
  RefusesBadPrimary();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
