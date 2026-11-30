// Host test for the unsent stats writes file (src/retail/rpo_unsent.h, rpo_unsent.cpp; real online plan Task 16a,
// ruling R126). Built and run by run_rpo_unsent_test.bat (with rpo_identity.cpp for the temp-and-rename helper,
// rpo_addr.cpp, rpo_crypto.cpp over Monocypher, bcrypt.lib; xxHash header only).
//
// Oracle: the brief's record format, computed HERE independently of the code under test: u32 length little-endian,
// the body, u32 = the low 32 bits of XXH3_64bits(body) little-endian (Expect* below). Every file is made under this
// run's own folder %TEMP%\doa4_rpo_unsent_test\run_<pid>, removed at the end.
//
// Wrong implementations each group excludes are named at the group.

#ifndef XXH_INLINE_ALL
#define XXH_INLINE_ALL
#endif
#include <xxhash.h>

#include "../../src/retail/rpo_identity.h"
#include "../../src/retail/rpo_unsent.h"
#include "../../src/retail/rpo_wire.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>
#include <vector>

#include <algorithm>

#include <process.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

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

namespace fs = std::filesystem;
using doa4::rpo::Unsent;
using Bytes = std::vector<uint8_t>;

namespace {

fs::path g_root;

// A STATS_WRITE-shaped body of `size` bytes (at least 25): write_id = 16 bytes from `tag`, then filler from `tag`.
Bytes Body(uint8_t tag, size_t size = 40) {
  Bytes b(size);
  for (size_t i = 0; i < size; ++i) b[i] = uint8_t(tag * 7 + i * 13 + (i < 16 ? 0 : 1));
  b[0] = tag;
  return b;
}

std::array<uint8_t, 16> IdOf(const Bytes& body) {
  std::array<uint8_t, 16> id{};
  for (size_t i = 0; i < 16; ++i) id[i] = body[i];
  return id;
}

void PutLe32(Bytes* out, uint32_t v) {
  for (int i = 0; i < 4; ++i) out->push_back(uint8_t(v >> (8 * i)));
}

// The record of `body` as the brief defines it (independent of rpo_unsent.cpp).
Bytes ExpectRecord(const Bytes& body) {
  Bytes r;
  PutLe32(&r, uint32_t(body.size()));
  r.insert(r.end(), body.begin(), body.end());
  PutLe32(&r, uint32_t(XXH3_64bits(body.data(), body.size()) & 0xFFFFFFFFu));
  return r;
}

Bytes ExpectFile(const std::vector<Bytes>& bodies) {
  Bytes f;
  for (const Bytes& b : bodies) {
    const Bytes r = ExpectRecord(b);
    f.insert(f.end(), r.begin(), r.end());
  }
  return f;
}

Bytes ReadAll(const fs::path& p) {
  std::ifstream in(p, std::ios::binary);
  return Bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

void WriteAll(const fs::path& p, const Bytes& bytes) {
  std::ofstream out(p, std::ios::binary | std::ios::trunc);
  out.write(reinterpret_cast<const char*>(bytes.data()), std::streamsize(bytes.size()));
}

bool Exists(const fs::path& p) {
  std::error_code ec;
  return fs::exists(fs::symlink_status(p, ec));
}

// A fresh folder per group, under this run's root.
fs::path Dir(const std::string& name) {
  std::error_code ec;
  const fs::path d = g_root / name;
  fs::create_directories(d, ec);
  return d;
}

std::vector<Bytes> Loaded(const fs::path& file, size_t* n = nullptr) {
  Unsent u(file);
  const size_t got = u.Load();
  if (n) *n = got;
  return u.All();
}

// ---- groups ----

// Plan Step 1: append three, reload: three, equal bytes. Wrong versions: a record without its length or check, the
// check over another span (the length included) or another width (all 64 bits), big-endian fields, an append that
// rewrites or loses an earlier record, Load reading in another order.
void AppendThreeReload() {
  const fs::path f = Dir("three") / "unsent_stats.bin";
  const Bytes a = Body(1), b = Body(2, 25), c = Body(3, 300);
  {
    Unsent u(f);
    CHECK(u.Load() == 0);
    CHECK(!Exists(f));  // a Load of a missing file makes none
    CHECK(u.counters().unreadable == 0);  // fix round 1 (F1): "missing" is not "could not read"
    CHECK(u.Append(a));
    CHECK(ReadAll(f) == ExpectFile({a}));  // the first append makes the file: one whole record
    CHECK(u.Append(b));
    CHECK(u.Append(c));
    CHECK(ReadAll(f) == ExpectFile({a, b, c}));
    CHECK((u.All() == std::vector<Bytes>{a, b, c}));
  }
  size_t n = 99;
  const std::vector<Bytes> got = Loaded(f, &n);
  CHECK(n == 3);
  CHECK((got == std::vector<Bytes>{a, b, c}));
  CHECK(ReadAll(f) == ExpectFile({a, b, c}));  // a clean Load does not change the file
}

// Plan Step 1 + Review Focus 5: a file cut inside the third record loads two and is rewritten to end after the second.
// Cuts inside the length, the body and the check. Wrong versions: Load keeping the torn record, Load giving up on the
// whole file, the file left with the torn tail (a later append would then be lost behind it), a cut one byte off.
void CutThird() {
  const Bytes a = Body(11), b = Body(12, 60), c = Body(13, 100);
  const Bytes whole = ExpectFile({a, b, c});
  const size_t two = ExpectFile({a, b}).size();
  const size_t cuts[] = {two + 2, two + 4 + 50, whole.size() - 1};  // in the length, the body, the check
  int i = 0;
  for (const size_t cut : cuts) {
    const fs::path f = Dir("cut" + std::to_string(i++)) / "unsent_stats.bin";
    WriteAll(f, Bytes(whole.begin(), whole.begin() + ptrdiff_t(cut)));
    size_t n = 99;
    const std::vector<Bytes> got = Loaded(f, &n);
    CHECK(n == 2);
    CHECK((got == std::vector<Bytes>{a, b}));
    CHECK(ReadAll(f).size() == two);
    CHECK(ReadAll(f) == ExpectFile({a, b}));
  }
  {  // the repaired file takes a new record behind the second (the torn tail is gone)
    const fs::path f = Dir("cut_then_append") / "unsent_stats.bin";
    WriteAll(f, Bytes(whole.begin(), whole.begin() + ptrdiff_t(two + 30)));
    Unsent u(f);
    CHECK(u.Load() == 2);
    const Bytes d = Body(14);
    CHECK(u.Append(d));
    CHECK((Loaded(f) == std::vector<Bytes>{a, b, d}));
  }
}

// Plan Step 1: a byte flipped inside the second record loads one (its body, and separately its check). Wrong versions:
// no check, a check of the length only, Load skipping the bad record and keeping the third.
void FlipSecond() {
  const Bytes a = Body(21), b = Body(22), c = Body(23);
  const Bytes whole = ExpectFile({a, b, c});
  const size_t one = ExpectRecord(a).size();
  const size_t at[] = {one + 4 + 5, one + 4 + b.size() + 1};  // a body byte; a check byte
  int i = 0;
  for (const size_t pos : at) {
    const fs::path f = Dir("flip" + std::to_string(i++)) / "unsent_stats.bin";
    Bytes bad = whole;
    bad[pos] ^= 0x20;
    WriteAll(f, bad);
    size_t n = 99;
    const std::vector<Bytes> got = Loaded(f, &n);
    CHECK(n == 1);
    CHECK((got == std::vector<Bytes>{a}));
    CHECK(ReadAll(f) == ExpectFile({a}));
  }
}

// A length outside 25 .. wire::kMaxFrameBody is a bad record (R126: "a larger length is a bad record"; below 25 no
// STATS_WRITE body fits). Wrong versions: no bound (a huge length read as "short" and the rest kept unread), a bound one
// off at either edge.
void LengthBounds() {
  const Bytes a = Body(31);
  {
    // fix round 1 (G3): the too-long record carries its CORRECT check, so only the length bound can refuse it
    const fs::path f = Dir("len_big") / "unsent_stats.bin";
    Bytes file = ExpectFile({a});
    const Bytes big = ExpectRecord(Bytes(doa4::rpo::wire::kMaxFrameBody + 1, 0x41));
    file.insert(file.end(), big.begin(), big.end());
    WriteAll(f, file);
    CHECK(Loaded(f).size() == 1);
    CHECK(ReadAll(f) == ExpectFile({a}));
  }
  {  // the largest body is a good record
    const fs::path f = Dir("len_max") / "unsent_stats.bin";
    const Bytes m = Body(32, doa4::rpo::wire::kMaxFrameBody);
    WriteAll(f, ExpectFile({a, m}));
    CHECK(Loaded(f).size() == 2);
  }
  {  // 24 is bad, 25 is good
    const fs::path f = Dir("len_small") / "unsent_stats.bin";
    const Bytes s25 = Body(33, 25);
    Bytes s24 = Body(34, 24);
    WriteAll(f, ExpectFile({s25, s24, a}));
    CHECK((Loaded(f) == std::vector<Bytes>{s25}));
  }
  {  // Append refuses what Load would refuse
    const fs::path f = Dir("len_append") / "unsent_stats.bin";
    Unsent u(f);
    u.Load();
    CHECK(!u.Append(Body(35, 24)));
    CHECK(!u.Append(Bytes(doa4::rpo::wire::kMaxFrameBody + 1, 1)));
    CHECK(u.All().empty());
    CHECK(u.counters().bad_bodies == 2);
    CHECK(u.Append(Body(36, 25)));
  }
}

// Plan Step 1: Acked of the first leaves the others in order; the middle too. Wrong versions: Acked removing the last
// or the first whatever the id, the file not rewritten (a reload gives the acked record back), an unknown id removing
// something.
void AckedKeepsOrder() {
  const fs::path f = Dir("acked") / "unsent_stats.bin";
  const Bytes a = Body(41), b = Body(42), c = Body(43), d = Body(44);
  Unsent u(f);
  u.Load();
  for (const Bytes* x : {&a, &b, &c, &d}) CHECK(u.Append(*x));
  u.Acked(IdOf(a));
  CHECK((u.All() == std::vector<Bytes>{b, c, d}));
  CHECK((Loaded(f) == std::vector<Bytes>{b, c, d}));
  u.Acked(IdOf(c));
  CHECK((u.All() == std::vector<Bytes>{b, d}));
  CHECK(ReadAll(f) == ExpectFile({b, d}));
  std::array<uint8_t, 16> none{};
  none.fill(0xEE);
  u.Acked(none);
  CHECK((u.All() == std::vector<Bytes>{b, d}));
  CHECK(u.counters().unknown_acks == 1);
  CHECK(ReadAll(f) == ExpectFile({b, d}));
}

// Plan Step 1: the 257th Append is false (counted), and is not in the list or the file. Wrong versions: a cap of 255 or
// 257, a cap that drops the OLDEST, the 257th written to the file anyway.
void CapAt256() {
  const fs::path f = Dir("cap") / "unsent_stats.bin";
  Unsent u(f);
  u.Load();
  int ok = 0;
  for (int i = 0; i < 256; ++i) {
    Bytes b = Body(uint8_t(i), 30);
    b[1] = uint8_t(i >> 8);
    b[2] = 0xC0;
    ok += u.Append(b) ? 1 : 0;
  }
  CHECK(ok == 256);
  CHECK(u.counters().full == 0);
  Bytes extra = Body(0x77, 30);
  extra[2] = 0xD0;
  CHECK(!u.Append(extra));
  CHECK(u.counters().full == 1);
  const std::vector<Bytes> all = u.All();
  CHECK(all.size() == 256);
  CHECK(!all.empty() && all.front()[0] == 0 && all.front()[2] == 0xC0);  // the oldest is kept
  size_t n = 0;
  const std::vector<Bytes> again = Loaded(f, &n);
  CHECK(n == 256);
  CHECK(again == all);
  if (!all.empty()) u.Acked(IdOf(all.front()));  // one acked: room for one more (guarded: T1.7)
  CHECK(u.Append(extra));
  const std::vector<Bytes> after = u.All();
  CHECK(after.size() == 256 && after.back() == extra);
}

// A file holding more than 256 whole records (no run of this code writes one) loads the first 256 and is rewritten so.
void LoadCapsAt256() {
  const fs::path f = Dir("loadcap") / "unsent_stats.bin";
  std::vector<Bytes> bodies;
  for (int i = 0; i < 257; ++i) {
    Bytes b = Body(uint8_t(i), 26);
    b[1] = uint8_t(i >> 8);
    bodies.push_back(b);
  }
  WriteAll(f, ExpectFile(bodies));
  size_t n = 0;
  const std::vector<Bytes> got = Loaded(f, &n);
  CHECK(n == 256);
  bodies.pop_back();
  CHECK(got == bodies);
  CHECK(ReadAll(f) == ExpectFile(bodies));
}

// Plan Step 1: an interrupted rewrite (a leftover temp file beside the old file) loads the old file. Load removes the
// helper's own temp names (<file>.<16 lowercase hex>.tmp) only. Wrong versions: Load reading the temp, Load removing
// every *.tmp (another program's or another file's), Load keeping its own leftovers for ever.
void LeftoverTemp() {
  const fs::path d = Dir("leftover");
  const fs::path f = d / "unsent_stats.bin";
  const Bytes a = Body(51), b = Body(52);
  WriteAll(f, ExpectFile({a, b}));
  const fs::path own = d / "unsent_stats.bin.0123456789abcdef.tmp";
  // other digits than `own`: Windows names ignore case, so the same digits in upper case would be the same file
  const fs::path upper = d / "unsent_stats.bin.FEDCBA9876543210.tmp";
  const fs::path short_hex = d / "unsent_stats.bin.0123.tmp";
  const fs::path plain = d / "unsent_stats.bin.tmp";
  const fs::path other = d / "identity.0123456789abcdef.tmp";
  WriteAll(own, ExpectFile({Body(53)}));
  for (const fs::path* p : {&upper, &short_hex, &plain, &other}) WriteAll(*p, Bytes{1, 2, 3});
  size_t n = 0;
  const std::vector<Bytes> got = Loaded(f, &n);
  CHECK(n == 2);
  CHECK((got == std::vector<Bytes>{a, b}));
  CHECK(!Exists(own));
  CHECK(Exists(upper));
  CHECK(Exists(short_hex));
  CHECK(Exists(plain));
  CHECK(Exists(other));
}

// R126: a failed rewrite (through the identity saves' seam, which ReplaceFileBytes shares) keeps the in-memory records
// and the old file, logs and counts; the next change then writes the whole file. Wrong versions: Acked keeping the
// record in memory (it would be resent at once and for ever), the old file damaged, a later Append appended behind a
// file that does not hold the in-memory records (after a failed repair the new record would sit behind a torn one).
void FailedRewrite() {
  namespace detail = doa4::rpo::detail;
  const Bytes a = Body(61), b = Body(62), c = Body(63), d = Body(64);
  {  // Acked
    const fs::path f = Dir("fail_acked") / "unsent_stats.bin";
    Unsent u(f);
    u.Load();
    for (const Bytes* x : {&a, &b, &c}) u.Append(*x);
    const Bytes before = ReadAll(f);
    detail::SetSaveHookForTest([](detail::SaveStage s, const fs::path&, const fs::path&) {
      return s != detail::SaveStage::kBeforeCommit;
    });
    u.Acked(IdOf(a));
    detail::SetSaveHookForTest(nullptr);
    CHECK((u.All() == std::vector<Bytes>{b, c}));
    CHECK(ReadAll(f) == before);
    CHECK(u.counters().write_failures == 1);
    CHECK(u.Append(d));
    CHECK(ReadAll(f) == ExpectFile({b, c, d}));
  }
  {  // Load's repair
    const fs::path f = Dir("fail_repair") / "unsent_stats.bin";
    const Bytes whole = ExpectFile({a, b, c});
    const Bytes torn(whole.begin(), whole.end() - 3);
    WriteAll(f, torn);
    Unsent u(f);
    detail::SetSaveHookForTest([](detail::SaveStage, const fs::path&, const fs::path&) { return false; });
    CHECK(u.Load() == 2);
    detail::SetSaveHookForTest(nullptr);
    CHECK(ReadAll(f) == torn);
    CHECK(u.counters().write_failures == 1);
    CHECK(u.Append(d));
    CHECK((Loaded(f) == std::vector<Bytes>{a, b, d}));
  }
}

// Task 9's note (R126): on Windows a rename does not replace a read-only file: the failed-rewrite case for real. The
// old file stays; the acked record leaves the list (it may come back at the next run and get ACK 1).
void ReadOnlyTarget() {
  const fs::path f = Dir("readonly") / "unsent_stats.bin";
  const Bytes a = Body(71), b = Body(72);
  Unsent u(f);
  u.Load();
  u.Append(a);
  u.Append(b);
  const Bytes before = ReadAll(f);
  std::error_code ec;
  fs::permissions(f, fs::perms::owner_write | fs::perms::group_write | fs::perms::others_write,
                  fs::perm_options::remove, ec);
  CHECK(!ec);
  u.Acked(IdOf(a));
  CHECK((u.All() == std::vector<Bytes>{b}));
  CHECK(ReadAll(f) == before);
  CHECK(u.counters().write_failures == 1);
  fs::permissions(f, fs::perms::owner_write, fs::perm_options::add, ec);
  CHECK((Loaded(f) == std::vector<Bytes>{a, b}));  // the next run would resend a (the server answers 1)
}

// A handle on `f` with no sharing, as another process (a scanner, a sync client, a second copy) would hold it.
HANDLE Hold(const fs::path& f) {
  return CreateFileW(f.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
}

size_t CountOf(const std::vector<Bytes>& v, const Bytes& b) { return size_t(std::count(v.begin(), v.end(), b)); }

// Fix round 1, F1 (R134): a run that could not READ an existing unsent file never destroys its records. Driven with a
// real held handle (the reviewer's probe, review1/probe_unread.log): released before the first write, and still held at
// the first write; and a record this run also holds is kept once. Wrong versions: the unread file taken as empty (an
// Append in place behind unread records, an Acked or a stale-file rewrite from memory drops them), the file written while
// it still cannot be read, the earlier run's records adopted twice.
void UnreadableKept() {
  const Bytes a = Body(81), b = Body(82), c = Body(83), e = Body(84);
  const auto previous = [&](const fs::path& f) {
    Unsent u(f);
    u.Load();
    u.Append(a);
    u.Append(b);
  };
  {  // released before the first write
    const fs::path f = Dir("unread_released") / "unsent_stats.bin";
    previous(f);
    HANDLE h = Hold(f);
    CHECK(h != INVALID_HANDLE_VALUE);
    Unsent u(f);
    CHECK(u.Load() == 0);
    CHECK(u.counters().unreadable == 1);
    if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    CHECK(u.Append(c));
    CHECK((u.All() == std::vector<Bytes>{a, b, c}));  // the earlier run's records first, then this run's
    CHECK(ReadAll(f) == ExpectFile({a, b, c}));
    u.Acked(IdOf(c));
    CHECK((u.All() == std::vector<Bytes>{a, b}));
    CHECK(ReadAll(f) == ExpectFile({a, b}));
    CHECK(u.Append(e));
    const std::vector<Bytes> all = u.All();
    CHECK(CountOf(all, a) == 1 && CountOf(all, b) == 1);  // adopted once
    CHECK(ReadAll(f) == ExpectFile({a, b, e}));
  }
  {  // still held at the first write: nothing is written to the file until it can be read
    const fs::path f = Dir("unread_held") / "unsent_stats.bin";
    previous(f);
    const Bytes before = ReadAll(f);
    HANDLE h = Hold(f);
    CHECK(h != INVALID_HANDLE_VALUE);
    Unsent u(f);
    CHECK(u.Load() == 0);
    CHECK(u.Append(c));
    CHECK((u.All() == std::vector<Bytes>{c}));
    u.Acked(IdOf(c));  // acked while the file is still held
    CHECK(u.All().empty());
    CHECK(u.Append(e));
    if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    CHECK(ReadAll(f) == before);  // untouched while it could not be read
    const Bytes x = Body(85);
    CHECK(u.Append(x));
    CHECK((u.All() == std::vector<Bytes>{a, b, e, x}));
    CHECK(ReadAll(f) == ExpectFile({a, b, e, x}));
  }
  {  // a record both the file and this run hold is kept once
    const fs::path f = Dir("unread_twice") / "unsent_stats.bin";
    previous(f);
    HANDLE h = Hold(f);
    Unsent u(f);
    u.Load();
    CHECK(u.Append(b));  // the same bytes as the file's b
    if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    CHECK(u.Append(c));
    CHECK((u.All() == std::vector<Bytes>{a, b, c}));
    CHECK(ReadAll(f) == ExpectFile({a, b, c}));
  }
}

// Fix round 2 (H1, R141): a deny-read-data ACL for Everyone on the file (the re-review's P2 form): our read fails while
// the append-only open and a rename over the file stay allowed (unreadable but writable: a cloud placeholder that fails to
// download, a permission error, any POSIX build). icacls runs unelevated on a file this test made. The destructor resets
// the ACL on every exit path of the scope (a crash leaves it; the run's folder is still removed: delete is not denied).
struct DenyRead {
  fs::path f;
  int rc = -1;
  explicit DenyRead(fs::path file) : f(std::move(file)) {
    const std::wstring cmd = L"icacls \"" + f.wstring() + L"\" /deny *S-1-1-0:(RD) >nul 2>&1";
    rc = _wsystem(cmd.c_str());
  }
  ~DenyRead() {
    const std::wstring cmd = L"icacls \"" + f.wstring() + L"\" /reset >nul 2>&1";
    _wsystem(cmd.c_str());
  }
};

bool CanRead(const fs::path& f) {
  HANDLE h = CreateFileW(f.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                         OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) return false;
  CloseHandle(h);
  return true;
}

// Fix round 2 (H1): while the file cannot be READ but could be written, Append writes nothing (the earlier run's
// records are not followed by this run's) and Acked rewrites nothing (they are not replaced by this run's list). Each
// gate alone is named by one block. Wrong versions: Append's early return removed (an append in place behind unread
// records), Acked's `if (can_write)` removed (a rewrite from memory drops the earlier run's records).
void UnreadableButWritable() {
  const Bytes a = Body(101), b = Body(102), c = Body(103);
  for (const bool ack : {false, true}) {
    const fs::path f = Dir(ack ? "unread_writable_acked" : "unread_writable_append") / "unsent_stats.bin";
    {
      Unsent prev(f);
      prev.Load();
      prev.Append(a);
      prev.Append(b);
    }
    const Bytes before = ReadAll(f);
    {
      DenyRead deny(f);
      CHECK(deny.rc == 0);
      CHECK(!CanRead(f));  // precondition: the read fails ...
      Unsent u(f);
      CHECK(u.Load() == 0);
      CHECK(u.counters().unreadable == 1);
      CHECK(u.Append(c));
      CHECK((u.All() == std::vector<Bytes>{c}));
      if (ack) {
        u.Acked(IdOf(c));
        CHECK(u.All().empty());
      }
      CHECK(u.counters().write_failures == 0);  // ... and nothing failed: no write was even tried
    }
    CHECK(CanRead(f));  // the ACL is back
    CHECK(ReadAll(f) == before);
    CHECK((Loaded(f) == std::vector<Bytes>{a, b}));
  }
}

// Fix round 2 (H2, R142): adoption past the cap drops this run's newest records with one log line naming how many (they
// had been accepted by Append). 250 in the file, 10 in memory while it was held: 256 kept, 4 dropped, then the next
// write is refused full. Wrong versions: dropped silently, the file's (older) records dropped instead.
void AdoptPastCap() {
  const fs::path f = Dir("adopt_cap") / "unsent_stats.bin";
  std::vector<Bytes> old;
  for (int i = 0; i < 250; ++i) {
    Bytes x = Body(uint8_t(i), 26);
    x[1] = 0xA0;
    old.push_back(x);
  }
  WriteAll(f, ExpectFile(old));
  std::vector<std::string> lines;
  Unsent u(f, [&lines](const std::string& l) { lines.push_back(l); });
  HANDLE h = Hold(f);
  CHECK(h != INVALID_HANDLE_VALUE);
  CHECK(u.Load() == 0);
  std::vector<Bytes> mine;
  for (int i = 0; i < 10; ++i) {
    Bytes x = Body(uint8_t(i), 27);
    x[1] = 0xB0;
    mine.push_back(x);
    CHECK(u.Append(x));
  }
  if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
  const Bytes extra = Body(0xEE, 28);
  CHECK(!u.Append(extra));  // taken in now: 250 + the 6 oldest of this run's 10; the write itself is refused full
  std::vector<Bytes> want = old;
  want.insert(want.end(), mine.begin(), mine.begin() + 6);
  CHECK(u.All() == want);
  CHECK(u.counters().full == 5);  // 4 dropped at the adoption + the refused write
  size_t named = 0;
  for (const std::string& l : lines) named += l.find("4 of this run's newest") != std::string::npos ? 1 : 0;
  CHECK(named == 1);
}

// Fix round 1, G1: the in-place append fails (the file held by another handle after a good Load): the record is kept
// in memory and counted, and the next change rewrites the whole file. Wrong versions: Append false, the record lost,
// the next record appended behind a file that lacks the failed one.
void AppendInPlaceFails() {
  const fs::path f = Dir("append_fails") / "unsent_stats.bin";
  const Bytes a = Body(91), b = Body(92), c = Body(93);
  Unsent u(f);
  u.Load();
  CHECK(u.Append(a));
  HANDLE h = Hold(f);
  CHECK(h != INVALID_HANDLE_VALUE);
  CHECK(u.Append(b));
  CHECK(u.counters().write_failures == 1);
  CHECK((u.All() == std::vector<Bytes>{a, b}));
  if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
  CHECK(ReadAll(f) == ExpectFile({a}));
  CHECK(u.Append(c));
  CHECK(ReadAll(f) == ExpectFile({a, b, c}));
}

}  // namespace

int main() {
  std::error_code ec;
  g_root = fs::temp_directory_path(ec) / "doa4_rpo_unsent_test" / ("run_" + std::to_string(_getpid()));
  fs::remove_all(g_root, ec);
  fs::create_directories(g_root, ec);
  AppendThreeReload();
  CutThird();
  FlipSecond();
  LengthBounds();
  AckedKeepsOrder();
  CapAt256();
  LoadCapsAt256();
  LeftoverTemp();
  FailedRewrite();
  ReadOnlyTarget();
  UnreadableKept();
  AppendInPlaceFails();
  UnreadableButWritable();
  AdoptPastCap();
  fs::remove_all(g_root, ec);
  if (ec) {
    std::printf("FAIL cleanup: %s\n", ec.message().c_str());
    ++g_failures;
  }
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
