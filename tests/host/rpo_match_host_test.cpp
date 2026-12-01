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
//
// Task 3 (arrival table, wait policy, give-up counter, meter line) is tested below the codec's tests: pure values in,
// pure values out, no stand-in involved.

#include "../../src/retail/rpo_match.h"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <span>
#include <string>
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

// ==== Task 3: arrival table, wait policy, give-up counter, meter line ====
// Window edges are written as literals (63, 64), never through a constant of the code under test, so a wrong constant
// cannot move the fixture with it.

static constexpr uint64_t kMatchB = 0x2122232425262728ull;
static constexpr uint64_t kMatchC = 0x3132333435363738ull;
static constexpr uint64_t kSenderB = 0x4142434445464748ull;

static mt::InputInfo Info(uint64_t match_id, uint64_t sender, uint32_t frame) {
  mt::InputInfo i;
  i.match_id = match_id;
  i.sender = sender;
  i.frame = frame;
  return i;
}

// ---- ArrivalTable ----
static void NoteFirstTimeTrueThenFalse() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 10)));
  CHECK(!t.Note(1, Info(kMatch, kSender, 10)));  // a duplicate
  CHECK(t.Has(kMatch, kSender, 10));
  CHECK(t.Note(1, Info(kMatch, kSender, 11)));
  CHECK(!t.Note(1, Info(kMatch, kSender, 10)));  // still a duplicate after the window moved
}

static void HasNeedsMatchAndSender() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 10)));
  CHECK(t.Has(kMatch, kSender, 10));
  CHECK(!t.Has(kMatchB, kSender, 10));  // another match id
  CHECK(!t.Has(kMatch, kSenderB, 10));  // another sender
  CHECK(!t.Has(kMatch, kSender, 11));   // a frame never noted, above the highest
  CHECK(!t.Has(kMatch, kSender, 9));    // a frame never noted, inside the window
}

// A new match id clears the row, and the cleared row has no highest frame (C2): match A frame 100, then match B frame
// 5 is accepted although 5 lies below A's window.
static void NewMatchIdForgetsOldFrames() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 5)));
  CHECK(t.Note(1, Info(kMatchB, kSender, 6)));
  CHECK(!t.Has(kMatchB, kSender, 5));  // frame 5 of match A does not answer for frame 5 of match B
  CHECK(!t.Has(kMatch, kSender, 5));   // nor for match A any more: A is no longer current
  CHECK(t.Has(kMatchB, kSender, 6));
  CHECK(t.Note(1, Info(kMatchB, kSender, 5)));  // B's frame 5 is new
  mt::ArrivalTable u;
  CHECK(u.Note(1, Info(kMatch, kSender, 100)));
  CHECK(u.Note(1, Info(kMatchB, kSender, 5)));
  CHECK(u.Has(kMatchB, kSender, 5));
  CHECK(!u.Has(kMatch, kSender, 100));
  CHECK(!u.Has(kMatchB, kSender, 100));
}

static void LateInputOfReplacedMatchIsIgnored() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 7)));
  CHECK(t.Note(1, Info(kMatchB, kSender, 3)));
  const uint32_t seq = t.LastNoteSeq(kSender);
  CHECK(!t.Note(1, Info(kMatch, kSender, 8)));  // a late input of A
  CHECK(t.Has(kMatchB, kSender, 3));             // B's row intact
  CHECK(!t.Has(kMatch, kSender, 8));
  CHECK(t.LastNoteSeq(kSender) == seq);
  CHECK(!t.Note(1, Info(kMatchB, kSender, 3)));  // B is still current: 3 is a duplicate
}

static void MemberCannotClearAnotherRow() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 10)));
  CHECK(t.Note(2, Info(kMatch, kSenderB, 10)));
  CHECK(t.Note(2, Info(kMatchB, kSenderB, 11)));  // member 2 moves on to match B
  CHECK(t.Has(kMatch, kSender, 10));               // member 1's row still answers
  CHECK(!t.Note(1, Info(kMatch, kSender, 10)));   // and still holds its frame (a duplicate)
  CHECK(t.Note(1, Info(kMatchB, kSender, 11)));   // B is not a replaced id for member 1
}

// Frame 100 then 30 (difference 70): 30 is below the window. Edges: 37 (difference 63) is inside, 36 (64) below.
static void WindowSlides() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 100)));
  CHECK(!t.Note(1, Info(kMatch, kSender, 30)));
  CHECK(!t.Has(kMatch, kSender, 30));
  CHECK(t.Has(kMatch, kSender, 100));
  CHECK(t.Note(1, Info(kMatch, kSender, 37)));
  CHECK(t.Has(kMatch, kSender, 37));
  CHECK(!t.Note(1, Info(kMatch, kSender, 36)));
  CHECK(!t.Has(kMatch, kSender, 36));
}

// Members 101..108 (each its own sender, same number) fill the table, noted in that order.
static int FillEight(mt::ArrivalTable& t) {
  int accepted = 0;
  for (uint32_t m = 101; m <= 108; ++m) accepted += t.Note(m, Info(kMatch, m, 1)) ? 1 : 0;
  return accepted;
}

static int SeenOf(const mt::ArrivalTable& t, uint32_t first, uint32_t last, uint32_t frame) {
  int seen = 0;
  for (uint32_t m = first; m <= last; ++m) seen += t.Has(kMatch, m, frame) ? 1 : 0;
  return seen;
}

// Review fix R-B: a full table evicts the row whose last accepted note is oldest.
static void NinthMemberEvictsStalestRow() {
  mt::ArrivalTable t;
  CHECK(FillEight(t) == 8);
  CHECK(SeenOf(t, 101, 108, 1) == 8);  // precondition: the table is full and every row answers
  CHECK(t.Note(109, Info(kMatch, 109, 1)));
  CHECK(t.Has(kMatch, 109, 1));
  CHECK(!t.Has(kMatch, 101, 1));  // the stalest row (101, noted first) is gone
  CHECK(t.LastNoteSeq(101) == 0);
  CHECK(SeenOf(t, 102, 108, 1) == 7);
  CHECK(t.Note(108, Info(kMatch, 108, 2)));  // an existing row still takes notes
}

// The stalest row is not the first row: 101 notes again, so 102 is evicted.
static void EvictionPicksStalestNotFirst() {
  mt::ArrivalTable t;
  CHECK(FillEight(t) == 8);
  CHECK(t.Note(101, Info(kMatch, 101, 2)));
  CHECK(t.Note(109, Info(kMatch, 109, 1)));
  CHECK(t.Has(kMatch, 101, 1) && t.Has(kMatch, 101, 2));
  CHECK(!t.Has(kMatch, 102, 1));
  CHECK(SeenOf(t, 103, 109, 1) == 7);
}

static void SenderChangeClearsRow() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 100)));
  CHECK(t.Note(1, Info(kMatch, kSenderB, 5)));  // same member, same match, a new sender: a fresh start (C2)
  CHECK(t.Has(kMatch, kSenderB, 5));
  CHECK(!t.Has(kMatch, kSender, 100));
  CHECK(!t.Has(kMatch, kSenderB, 100));  // never merged
  CHECK(t.LastNoteSeq(kSender) == 0);    // the row now belongs to the new sender
}

// 1 then 64 (difference 63): 1 still seen. A fresh table, 1 then 65 (difference 64): the window clears.
static void JumpOf64ClearsWindow() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 1)));
  CHECK(t.Note(1, Info(kMatch, kSender, 64)));
  CHECK(t.Has(kMatch, kSender, 1));
  mt::ArrivalTable u;
  CHECK(u.Note(1, Info(kMatch, kSender, 1)));
  CHECK(u.Note(1, Info(kMatch, kSender, 65)));
  CHECK(!u.Has(kMatch, kSender, 1));
  CHECK(u.Has(kMatch, kSender, 65));
  // Review fix T1: bits above bit 0 must go too. 2, 1, then 66 (a jump of exactly 64): 65 is not seen, then new.
  mt::ArrivalTable v;
  CHECK(v.Note(1, Info(kMatch, kSender, 2)));
  CHECK(v.Note(1, Info(kMatch, kSender, 1)));
  CHECK(v.Note(1, Info(kMatch, kSender, 66)));
  CHECK(!v.Has(kMatch, kSender, 65));
  CHECK(v.Note(1, Info(kMatch, kSender, 65)));
}

// Review fix T5: a frame exactly 64 behind the highest is refused and changes nothing; 63 behind and 1 behind are
// still answered after it. Every shift in rpo_match.cpp is guarded to 0..63 at the shift; a `behind > 64` mutant is
// undefined behaviour, which this test may not see on x64 without a sanitizer.
static void Frame64BehindIsRefused() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 100)));
  CHECK(t.Note(1, Info(kMatch, kSender, 37)));  // 63 behind
  CHECK(t.Note(1, Info(kMatch, kSender, 99)));  // 1 behind
  const uint32_t seq = t.LastNoteSeq(kSender);
  CHECK(!t.Note(1, Info(kMatch, kSender, 36)));  // 64 behind
  CHECK(!t.Has(kMatch, kSender, 36));
  CHECK(t.LastNoteSeq(kSender) == seq);
  CHECK(t.Has(kMatch, kSender, 37) && t.Has(kMatch, kSender, 99) && t.Has(kMatch, kSender, 100));
  CHECK(!t.Has(kMatch, kSender, 38) && !t.Has(kMatch, kSender, 98));
  CHECK(!t.Note(1, Info(kMatch, kSender, 37)));
  CHECK(t.Note(1, Info(kMatch, kSender, 98)));
}

// Review fix T4: Has looks past a row of another match and a row of another sender.
static void HasSkipsRowsOfOtherMatchOrSender() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatchB, kSender, 7)));  // first row: same sender, other match
  CHECK(t.Note(2, Info(kMatch, kSenderB, 7)));  // second row: same match, other sender
  CHECK(t.Note(3, Info(kMatch, kSender, 7)));   // third row: the wanted one
  CHECK(t.Has(kMatch, kSender, 7));
}

static void FrameBelowWindowIsFalseAndHarmless() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 100)));
  CHECK(t.Note(1, Info(kMatch, kSender, 99)));
  const uint32_t seq = t.LastNoteSeq(kSender);
  CHECK(!t.Note(1, Info(kMatch, kSender, 20)));
  CHECK(t.Has(kMatch, kSender, 100) && t.Has(kMatch, kSender, 99));
  CHECK(!t.Has(kMatch, kSender, 20));
  CHECK(t.LastNoteSeq(kSender) == seq);
  CHECK(t.Note(1, Info(kMatch, kSender, 101)));
  CHECK(!t.Note(1, Info(kMatch, kSender, 99)));  // the window was not moved by the refused frame
}

static void ClearKeepsSeqRising() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 1)));
  CHECK(t.Note(1, Info(kMatch, kSender, 2)));
  const uint32_t before = t.LastNoteSeq(kSender);
  CHECK(before > 0);
  t.Clear();
  CHECK(t.LastNoteSeq(kSender) == 0);  // no row
  CHECK(!t.Has(kMatch, kSender, 2));
  CHECK(t.Note(1, Info(kMatch, kSender, 2)));  // the row is gone, so 2 is new again
  CHECK(t.LastNoteSeq(kSender) > before);      // a value handed out before never repeats
}

static void LastNoteSeqRisesOnlyOnNewFrames() {
  mt::ArrivalTable t;
  CHECK(t.LastNoteSeq(kSender) == 0);
  CHECK(t.Note(1, Info(kMatch, kSender, 10)));
  const uint32_t s1 = t.LastNoteSeq(kSender);
  CHECK(s1 > 0);
  CHECK(!t.Note(1, Info(kMatch, kSender, 10)));
  CHECK(t.LastNoteSeq(kSender) == s1);  // a duplicate does not raise it
  CHECK(t.Note(1, Info(kMatch, kSender, 9)));
  const uint32_t s2 = t.LastNoteSeq(kSender);
  CHECK(s2 > s1);  // a late frame that was news raises it
  CHECK(t.Note(2, Info(kMatch, kSenderB, 10)));
  CHECK(t.LastNoteSeq(kSender) == s2);  // another sender's note does not
  CHECK(t.LastNoteSeq(kSenderB) > s2);
}

// 0xFFFFFFFF then 0xFFFFFFF0; 0xFFFFFFC0 (difference 63) inside; 0xFFFFFFBF (difference 64) below, nothing changes.
static void WindowHandlesFramesNearUint32Max() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 0xFFFFFFFFu)));
  CHECK(t.Note(1, Info(kMatch, kSender, 0xFFFFFFF0u)));
  CHECK(t.Note(1, Info(kMatch, kSender, 0xFFFFFFC0u)));
  const uint32_t seq = t.LastNoteSeq(kSender);
  CHECK(!t.Note(1, Info(kMatch, kSender, 0xFFFFFFBFu)));
  CHECK(t.Has(kMatch, kSender, 0xFFFFFFFFu));
  CHECK(t.Has(kMatch, kSender, 0xFFFFFFF0u));
  CHECK(t.Has(kMatch, kSender, 0xFFFFFFC0u));
  CHECK(!t.Has(kMatch, kSender, 0xFFFFFFBFu));
  CHECK(!t.Has(kMatch, kSender, 0u));
  CHECK(t.LastNoteSeq(kSender) == seq);
}

static void LowFrames() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 5)));
  CHECK(t.Note(1, Info(kMatch, kSender, 3)));
  CHECK(!t.Note(1, Info(kMatch, kSender, 3)));
  CHECK(t.Has(kMatch, kSender, 3) && t.Has(kMatch, kSender, 5));
  CHECK(!t.Has(kMatch, kSender, 4));
  CHECK(t.Note(1, Info(kMatch, kSender, 0)));
  mt::ArrivalTable u;
  CHECK(u.Note(1, Info(kMatch, kSender, 0)));  // frame 0 as a first note
  CHECK(u.Has(kMatch, kSender, 0));
}

// C3: id 0 and sender 0 are ordinary values, and "no replaced id yet" is a flag, not the value 0.
static void ZeroIdsAreOrdinary() {
  mt::ArrivalTable t;
  CHECK(t.Note(0, Info(0, 0, 0)));
  CHECK(t.Has(0, 0, 0));
  CHECK(!t.Note(0, Info(0, 0, 0)));
  mt::ArrivalTable u;  // a row that never replaced an id: match id 0 is a new match, not "the replaced one"
  CHECK(u.Note(1, Info(3, kSender, 1)));
  CHECK(u.Note(1, Info(0, kSender, 1)));
  CHECK(u.Has(0, kSender, 1));
  CHECK(!u.Note(1, Info(3, kSender, 2)));  // 3 is now the replaced id
  mt::ArrivalTable v;  // the replaced id is 0: a late 0 is ignored
  CHECK(v.Note(1, Info(0, kSender, 1)));
  CHECK(v.Note(1, Info(7, kSender, 1)));
  CHECK(!v.Note(1, Info(0, kSender, 2)));
  CHECK(v.Has(7, kSender, 1));
}

// C5: two rows claim one sender.
static void LastNoteSeqTwoRowsSameSender() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 1)));
  const uint32_t a = t.LastNoteSeq(kSender);
  CHECK(t.Note(2, Info(kMatch, kSender, 2)));
  const uint32_t b = t.LastNoteSeq(kSender);
  CHECK(b > a);
  CHECK(!t.Note(1, Info(kMatch, kSender, 1)));
  CHECK(t.LastNoteSeq(kSender) == b);  // the largest among the rows, not the last row touched
  CHECK(t.LastNoteSeq(kSenderB) == 0);
  CHECK(t.Note(1, Info(kMatch, kSender, 3)));
  CHECK(t.LastNoteSeq(kSender) > b);
}

// The frame is set only in the SECOND row with that match id and sender.
static void HasAnyRow() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 1)));
  CHECK(t.Note(2, Info(kMatch, kSender, 2)));
  CHECK(t.Has(kMatch, kSender, 2));
  CHECK(t.Has(kMatch, kSender, 1));
}

// C8: a row remembers ONE replaced id. A, B, C, then a late A: taken as a new match (it clears C's window).
static void OnlyOneReplacedIdIsRemembered() {
  mt::ArrivalTable t;
  CHECK(t.Note(1, Info(kMatch, kSender, 1)));
  CHECK(t.Note(1, Info(kMatchB, kSender, 1)));
  CHECK(t.Note(1, Info(kMatchC, kSender, 1)));
  CHECK(!t.Note(1, Info(kMatchB, kSender, 2)));  // B is the replaced id
  CHECK(t.Note(1, Info(kMatch, kSender, 2)));    // A is not remembered: a new match
  CHECK(t.Has(kMatch, kSender, 2));
  CHECK(!t.Has(kMatchC, kSender, 1));
  CHECK(!t.Note(1, Info(kMatchC, kSender, 3)));  // C is now the replaced id
}

// ---- ShouldWait ----
static mt::WaitInputs AllTrue() {
  mt::WaitInputs w;
  w.online_room = true;
  w.in_scope = true;
  w.state = 3;
  w.members = 2;
  w.end_armed = 0;
  w.local_is_member = true;
  w.others_ready = false;
  w.cap_ms = 16;
  return w;
}

static void AllTrueWaits() {
  CHECK(mt::ShouldWait(AllTrue()));
  mt::WaitInputs w = AllTrue();
  w.cap_ms = 1;  // the accept edge of cap_ms > 0
  CHECK(mt::ShouldWait(w));
}

// Review fix S1: every field defaults to false or 0.
static void DefaultWaitInputsDoNotWait() {
  const mt::WaitInputs w;
  CHECK(!w.online_room && !w.in_scope && !w.local_is_member && !w.others_ready);
  CHECK(w.state == 0 && w.members == 0 && w.end_armed == 0 && w.cap_ms == 0);
  CHECK(!mt::ShouldWait(w));
  const mt::MeterSecond m;
  CHECK(mt::MeterLine(m, 0, mt::Scope::kFight) ==
        "match-meter scope=fight delay=0 ticks=0 frames=0 stalls=0 waits=0 wait_us=0 wait_max_us=0 capped=0 late=0 "
        "rep_used=0 bundles_bad=0 gave_up=0");
}

static void OnlineRoomOffDoesNotWait() {
  mt::WaitInputs w = AllTrue();
  w.online_room = false;
  CHECK(!mt::ShouldWait(w));
}

static void OutOfScopeDoesNotWait() {
  mt::WaitInputs w = AllTrue();
  w.in_scope = false;
  CHECK(!mt::ShouldWait(w));
}

static void StateOneDoesNotWait() {
  mt::WaitInputs w = AllTrue();
  w.state = 1;
  CHECK(!mt::ShouldWait(w));
}

static void StateNotThreeDoesNotWait() {  // 4 and 0xFFFFFFFF kill `state >= 3` (C1)
  const uint32_t states[] = {0, 2, 4, 0xFFFFFFFFu};
  for (uint32_t s : states) {
    mt::WaitInputs w = AllTrue();
    w.state = s;
    CHECK(!mt::ShouldWait(w));
  }
}

static void ThreeMembersDoNotWait() {
  mt::WaitInputs w = AllTrue();
  w.members = 3;
  CHECK(!mt::ShouldWait(w));
}

static void MembersNotTwoDoNotWait() {  // 4 kills `members >= 2`
  const uint32_t counts[] = {1, 4};
  for (uint32_t m : counts) {
    mt::WaitInputs w = AllTrue();
    w.members = m;
    CHECK(!mt::ShouldWait(w));
  }
}

static void EndArmedDoesNotWait() {
  const uint32_t values[] = {1, 0x100u, 0xFFFFFFFFu};  // 0x100: a reader of the low byte alone sees 0
  for (uint32_t e : values) {
    mt::WaitInputs w = AllTrue();
    w.end_armed = e;
    CHECK(!mt::ShouldWait(w));
  }
}

static void NotMemberDoesNotWait() {
  mt::WaitInputs w = AllTrue();
  w.local_is_member = false;
  CHECK(!mt::ShouldWait(w));
}

static void OthersReadyDoesNotWait() {
  mt::WaitInputs w = AllTrue();
  w.others_ready = true;
  CHECK(!mt::ShouldWait(w));
}

static void CapZeroIsOff() {
  mt::WaitInputs w = AllTrue();
  w.cap_ms = 0;
  CHECK(!mt::ShouldWait(w));
}

static void NegativeCapIsOff() {  // kills `cap_ms != 0`
  mt::WaitInputs w = AllTrue();
  w.cap_ms = -1;
  CHECK(!mt::ShouldWait(w));
}

// ---- GiveUp ----
// Every give-up below happens at a NON-ZERO note sequence (5 or 6), so "remembered 0" cannot pass (C6).
static void CappedWaits(mt::GiveUp& g, int n, uint32_t seq) {
  for (int i = 0; i < n; ++i) g.OnWaitEnd(true, seq);
}

static void GiveUpAfterEightCapped() {
  mt::GiveUp g;
  int armed = 0, just = 0;
  for (int i = 0; i < 7; ++i) {
    armed += g.Armed(5) ? 1 : 0;
    g.OnWaitEnd(true, 5);
    just += g.JustGaveUp() ? 1 : 0;  // false after each of the first 7
  }
  CHECK(armed == 7);
  CHECK(just == 0);
  CHECK(g.Armed(5));
  g.OnWaitEnd(true, 5);  // the 8th
  CHECK(!g.Armed(5));
  CHECK(g.JustGaveUp());
  CHECK(!g.JustGaveUp());  // once
  CHECK(g.Armed(6));       // a Note since: armed again
  CHECK(g.Armed(6));
  CHECK(!g.JustGaveUp());
}

static void UncappedWaitResetsCount() {
  mt::GiveUp g;
  CappedWaits(g, 7, 5);
  g.OnWaitEnd(false, 5);
  CappedWaits(g, 7, 5);
  CHECK(g.Armed(5));
  CHECK(!g.JustGaveUp());
  g.OnWaitEnd(true, 5);  // 8 in a row since the reset
  CHECK(!g.Armed(5));
}

// Review fix R-A: only a frame whose input was there in time (others_ready) resets the count.
static void InTimeFrameResetsCount() {
  mt::GiveUp g;
  CappedWaits(g, 7, 5);
  g.OnFrameWithoutWait(true);
  CappedWaits(g, 7, 5);
  CHECK(g.Armed(5));
  CHECK(!g.JustGaveUp());
  g.OnWaitEnd(true, 5);
  CHECK(!g.Armed(5));
}

static void OutOfScopeFrameDoesNotResetCount() {
  mt::GiveUp g;
  CappedWaits(g, 7, 5);
  g.OnFrameWithoutWait(false);
  CHECK(g.Armed(5));
  g.OnWaitEnd(true, 5);  // the 8th capped wait with no in-time arrival between
  CHECK(!g.Armed(5));
  CHECK(g.JustGaveUp());
}

// A silent peer that makes ShouldWait flicker: wait frames alternate with frames that do not wait for another reason,
// for 1000 frames at one seq. Exactly 8 capped waits happen in total.
static void SilentPeerWithFlickerCostsEightWaits() {
  mt::GiveUp g;
  int waits = 0;
  for (int frame = 0; frame < 1000; ++frame) {
    if (frame % 2 == 0 && g.Armed(5)) {
      g.OnWaitEnd(true, 5);
      ++waits;
    } else {
      g.OnFrameWithoutWait(false);
    }
  }
  CHECK(waits == 8);
}

static void ResetOnNewMatch() {
  mt::GiveUp g;
  CappedWaits(g, 8, 5);
  CHECK(!g.Armed(5));
  g.Reset();
  CHECK(g.Armed(5));
  CHECK(g.Armed(0));
}

static void GiveUpAgainAfterRearm() {
  mt::GiveUp g;
  CappedWaits(g, 8, 5);
  CHECK(g.JustGaveUp());
  CHECK(g.Armed(6));
  CappedWaits(g, 7, 6);
  CHECK(g.Armed(6));
  CHECK(!g.JustGaveUp());
  g.OnWaitEnd(true, 6);
  CHECK(!g.Armed(6));
  CHECK(g.JustGaveUp());
  CHECK(!g.JustGaveUp());
  CHECK(g.Armed(7));
}

static void ArmedWithSameSeqStaysFalse() {
  mt::GiveUp g;
  CappedWaits(g, 8, 5);
  CHECK(!g.Armed(5));
  g.OnFrameWithoutWait(false);  // none of these clears given_up
  CHECK(!g.Armed(5));
  g.OnFrameWithoutWait(true);
  CHECK(!g.Armed(5));
  g.OnWaitEnd(false, 5);
  CHECK(!g.Armed(5));
}

// Review fix T2: once re-armed it stays armed even if the number falls.
static void RearmedStaysArmedWhenSeqFalls() {
  mt::GiveUp g;
  CappedWaits(g, 8, 5);
  CHECK(!g.Armed(5));
  CHECK(g.Armed(6));
  CHECK(g.Armed(5));
}

// Review fix T3: frames without a wait do not consume a pending JustGaveUp.
static void PendingSurvivesFramesWithoutWait() {
  mt::GiveUp g;
  CappedWaits(g, 8, 5);
  g.OnFrameWithoutWait(false);
  g.OnFrameWithoutWait(true);
  CHECK(g.JustGaveUp());
  CHECK(!g.JustGaveUp());
}

static void RearmNeedsGreaterSeq() {
  mt::GiveUp g;
  CappedWaits(g, 8, 5);
  CHECK(!g.Armed(5));
  CHECK(!g.Armed(4));
  CHECK(g.Armed(6));
  CappedWaits(g, 7, 6);
  CHECK(g.Armed(6));  // the count was zeroed at the give-up
  g.OnWaitEnd(true, 6);
  CHECK(!g.Armed(6));
}

static void ArmedDoesNotTouchPending() {
  mt::GiveUp g;
  CappedWaits(g, 8, 5);
  CHECK(!g.Armed(5));
  CHECK(g.Armed(6));
  CHECK(g.JustGaveUp());
  CHECK(!g.JustGaveUp());
}

static void ResetClearsCountAndPending() {
  mt::GiveUp g;
  CappedWaits(g, 5, 5);
  g.Reset();
  CappedWaits(g, 7, 5);
  CHECK(g.Armed(5));  // 7 since the Reset, not 12
  g.OnWaitEnd(true, 5);
  CHECK(!g.Armed(5));
  g.Reset();
  CHECK(!g.JustGaveUp());
  CHECK(g.Armed(0));
}

// ---- MeterLine ----
static mt::MeterSecond Meter(uint32_t ticks, uint32_t frames, uint32_t stalls, uint32_t waits, uint32_t wait_us_total,
                             uint32_t wait_us_max, uint32_t capped, uint32_t late, uint32_t rep_used,
                             uint32_t bundles_bad, uint32_t gave_up) {
  mt::MeterSecond m;
  m.ticks = ticks;
  m.frames = frames;
  m.stalls = stalls;
  m.waits = waits;
  m.wait_us_total = wait_us_total;
  m.wait_us_max = wait_us_max;
  m.capped = capped;
  m.late = late;
  m.rep_used = rep_used;
  m.bundles_bad = bundles_bad;
  m.gave_up = gave_up;
  return m;
}

// Eleven values all different from each other and from the delay (C9), so two swapped fields show.
static void MeterLineFieldsInOrder() {
  CHECK(mt::MeterLine(Meter(61, 62, 3, 7, 4294967295u, 15999, 5, 9, 11, 13, 2), 4, mt::Scope::kFight) ==
        "match-meter scope=fight delay=4 ticks=61 frames=62 stalls=3 waits=7 wait_us=4294967295 wait_max_us=15999 "
        "capped=5 late=9 rep_used=11 bundles_bad=13 gave_up=2");
  CHECK(mt::MeterLine(Meter(60, 60, 0, 2, 3100, 2000, 0, 0, 1, 0, 0), 4, mt::Scope::kFight) ==
        "match-meter scope=fight delay=4 ticks=60 frames=60 stalls=0 waits=2 wait_us=3100 wait_max_us=2000 capped=0 "
        "late=0 rep_used=1 bundles_bad=0 gave_up=0");  // the brief's example (B5)
}

static void MeterLineSelectScope() {
  CHECK(mt::MeterLine(Meter(61, 62, 3, 7, 4294967295u, 15999, 5, 9, 11, 13, 2), -1, mt::Scope::kSelect) ==
        "match-meter scope=select delay=-1 ticks=61 frames=62 stalls=3 waits=7 wait_us=4294967295 "
        "wait_max_us=15999 capped=5 late=9 rep_used=11 bundles_bad=13 gave_up=2");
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
  NoteFirstTimeTrueThenFalse();
  HasNeedsMatchAndSender();
  NewMatchIdForgetsOldFrames();
  LateInputOfReplacedMatchIsIgnored();
  MemberCannotClearAnotherRow();
  WindowSlides();
  NinthMemberEvictsStalestRow();
  EvictionPicksStalestNotFirst();
  SenderChangeClearsRow();
  JumpOf64ClearsWindow();
  Frame64BehindIsRefused();
  HasSkipsRowsOfOtherMatchOrSender();
  FrameBelowWindowIsFalseAndHarmless();
  ClearKeepsSeqRising();
  LastNoteSeqRisesOnlyOnNewFrames();
  WindowHandlesFramesNearUint32Max();
  LowFrames();
  ZeroIdsAreOrdinary();
  LastNoteSeqTwoRowsSameSender();
  HasAnyRow();
  OnlyOneReplacedIdIsRemembered();
  AllTrueWaits();
  DefaultWaitInputsDoNotWait();
  OnlineRoomOffDoesNotWait();
  OutOfScopeDoesNotWait();
  StateOneDoesNotWait();
  StateNotThreeDoesNotWait();
  ThreeMembersDoNotWait();
  MembersNotTwoDoNotWait();
  EndArmedDoesNotWait();
  NotMemberDoesNotWait();
  OthersReadyDoesNotWait();
  CapZeroIsOff();
  NegativeCapIsOff();
  GiveUpAfterEightCapped();
  UncappedWaitResetsCount();
  InTimeFrameResetsCount();
  OutOfScopeFrameDoesNotResetCount();
  SilentPeerWithFlickerCostsEightWaits();
  ResetOnNewMatch();
  GiveUpAgainAfterRearm();
  ArmedWithSameSeqStaysFalse();
  RearmedStaysArmedWhenSeqFalls();
  PendingSurvivesFramesWithoutWait();
  RearmNeedsGreaterSeq();
  ArmedDoesNotTouchPending();
  ResetClearsCountAndPending();
  MeterLineFieldsInOrder();
  MeterLineSelectScope();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
