// Host test for the retail online proof's meeting store (src/retail/rp_meet.h, rp_meet.cpp): records put by one Store
// and read by a second one on the same folder, the listings' order and filter, QoS data with its session, the stats
// merge and stats_empty, the two-step write seen from between its steps, the names and files a reader refuses, the
// puts the store refuses, writes that cannot finish, and one Store under several threads. Built and run by
// run_rp_meet_test.bat, which passes the folder the test may write: it must be named rp_meet_stores; the test empties
// it at its start and writes nothing elsewhere.
//
// Expected bytes and file names are written out here by hand from the format in rp_meet.h, never through the store.
// Fixtures against the likeliest wrong versions: ids with hex letters (a lowercase or decimal writer fails), sessions
// put in descending order (a listing in put order fails), filters whose first pair matches and second does not (a
// filter that tests one pair fails), a value no session holds under a key every session holds (a key-only match
// fails), a missing key asked with an empty value, QoS data of 0 bytes beside none, a second stats write that repeats
// one key of the first and leaves out the other (a replace fails), malformed files whose good lines come before the
// bad one (a reader that stops at the bad line fails), and a reader held open across a put and released after the
// second refused rename (a put without a retry fails).
//
// The section names (P1 to P15) are the properties of Task 7's brief; a failure prints its section. Round 3a adds P16
// (review I1 and m5: an open refused by an exclusive hold, released after the second refused open, then held for the
// whole call; permanent errors that must return after one try) and P17 (review I1: the reviewer's meeting, one Store
// rewriting a session in a loop while a second one searches and reads; misses after the first sighting must be 0), and
// review m1's bound in P14 (a refused call takes at least the budget and at most twice it). Task 11 cols round adds P20:
// WriteStats with a combine (two Stores adding in turn, the old value and its case handed to the combine, the hand keys
// kept, a combined value that breaks the rules refused, and the read-combine-write as one step under the lock). The
// look-around fix round adds P21 (B1: RemoveSessionsOfHost) and P22 (Task 2b fix round 1: a read that fails after a
// good open, made by a byte-range lock from a second handle, is unreadable, whole or cut at a line end).

#include "../../src/retail/rp_meet.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <exception>
#include <fstream>
#include <initializer_list>
#include <iterator>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

#include <share.h>  // _SH_DENYRW (P16: an exclusive hold, MSVC's library)
// P22: a byte-range lock from a second handle (LockFileEx), the read failure that comes after a good open
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static int g_checks = 0;
static int g_failures = 0;
static const char* g_sec = "";
#define CHECK(cond)                                                              \
  do {                                                                           \
    ++g_checks;                                                                  \
    if (!(cond)) {                                                               \
      std::printf("FAIL [%s] %s:%d: %s\n", g_sec, __FILE__, __LINE__, #cond);    \
      std::fflush(stdout);                                                       \
      ++g_failures;                                                              \
    }                                                                            \
  } while (0)

namespace fs = std::filesystem;
using namespace doa4::rp::meet;
using Bytes = std::vector<uint8_t>;
using Ids = std::vector<uint64_t>;
using Names = std::vector<std::string>;

static const uint64_t kA = 0x00090000000000ABull;  // players/00090000000000AB.txt
static const uint64_t kB = 0x00090000000000CDull;  // players/00090000000000CD.txt
static const uint64_t S1 = 0xB0000000000000C1ull;  // sessions/B0000000000000C1.txt
static const uint64_t S2 = 0x10000000000000F2ull;  // sessions/10000000000000F2.txt (below S1 and S3)
static const uint64_t S3 = 0x5E00000000000003ull;  // sessions/5E00000000000003.txt
static const uint32_t V1 = 0xFFFE0001u;            // stats/<id>/FFFE0001.txt
static const uint32_t V2 = 0x0000AB02u;            // stats/<id>/0000AB02.txt

static fs::path g_root;

// An empty folder of its own for one section.
static fs::path Fresh(const char* name) {
  const fs::path p = g_root / name;
  std::error_code ec;
  fs::remove_all(p, ec);
  fs::create_directories(p, ec);
  return p;
}
// The file's bytes, or "<absent>" when it cannot be opened.
static std::string Slurp(const fs::path& p) {
  std::ifstream f(p, std::ios::binary);
  if (!f) return "<absent>";
  return std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
}
// A file written by the test's own hand.
static void Spit(const fs::path& p, const std::string& s) {
  std::error_code ec;
  fs::create_directories(p.parent_path(), ec);
  std::ofstream f(p, std::ios::binary | std::ios::trunc);
  f.write(s.data(), std::streamsize(s.size()));
}
// The names a folder lists, sorted; empty when it is not there.
static Names List(const fs::path& dir) {
  Names out;
  std::error_code ec;
  for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
    out.push_back(it->path().filename().string());
  }
  std::sort(out.begin(), out.end());
  return out;
}
static Ids IdsOf(const std::vector<Entry>& v) {
  Ids out;
  for (const Entry& e : v) out.push_back(e.id);
  return out;
}
static std::optional<Record> R(std::initializer_list<std::pair<const std::string, std::string>> l) { return Record(l); }
static std::string Hex16(uint64_t v) {
  char b[17];
  std::snprintf(b, sizeof b, "%016llX", static_cast<unsigned long long>(v));
  return b;
}
static std::string Hex8(uint32_t v) {
  char b[9];
  std::snprintf(b, sizeof b, "%08X", v);
  return b;
}
static Record Keys(int n) {  // k0..k<n-1>, each "1"
  Record r;
  for (int i = 0; i < n; ++i) r["k" + std::to_string(i)] = "1";
  return r;
}
static double MsSince(std::chrono::steady_clock::time_point t0) {
  return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
}
// The temporary name's documented form: <final name>.<16 uppercase hex>-<decimal>.tmp
static bool TempForm(const std::string& name, const std::string& final_name) {
  const size_t f = final_name.size();
  if (name.size() < f + 1 + 16 + 1 + 1 + 4) return false;
  if (name.compare(0, f, final_name) != 0 || name[f] != '.') return false;
  for (size_t i = f + 1; i < f + 17; ++i) {
    const char c = name[i];
    if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F'))) return false;
  }
  if (name[f + 17] != '-') return false;
  const size_t end = name.size() - 4;
  if (name.compare(end, 4, ".tmp") != 0 || end <= f + 18) return false;
  for (size_t i = f + 18; i < end; ++i) {
    if (name[i] < '0' || name[i] > '9') return false;
  }
  return true;
}
// Every file below `dir` whose name ends in .tmp.
static Names TmpFiles(const fs::path& dir) {
  Names out;
  std::error_code ec;
  for (fs::recursive_directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
    const std::string n = it->path().filename().string();
    if (n.size() >= 4 && n.compare(n.size() - 4, 4, ".tmp") == 0) out.push_back(n);
  }
  return out;
}

// The sink's lines.
struct Lines {
  std::mutex mu;
  std::vector<std::string> v;
  Sink sink() {
    return [this](std::string_view l) {
      std::lock_guard<std::mutex> g(mu);
      v.emplace_back(l);
    };
  }
  int Count(const std::string& a, const std::string& b) {
    std::lock_guard<std::mutex> g(mu);
    int n = 0;
    for (const std::string& l : v) {
      if (l.find(a) != std::string::npos && l.find(b) != std::string::npos) ++n;
    }
    return n;
  }
  size_t Size() {
    std::lock_guard<std::mutex> g(mu);
    return v.size();
  }
};

static void P1() {  // a record put by one Store is read back equal by a second
  const fs::path d = Fresh("p1");
  Store a(d, false), b(d, false);
  const Record player = {{"name", "ALPHA"}, {"addr", "10.99.0.1"}, {"blank", ""}};
  CHECK(a.PutPlayer(kA, player).ok);
  CHECK(b.GetPlayer(kA) == std::optional<Record>(player));
  CHECK(Slurp(d / "players" / "00090000000000AB.txt") == "addr=10.99.0.1\nblank=\nname=ALPHA\n");
  const Record session = {{"host", "ALPHA"}, {"slots", "2"}, {"text", "a=b c"}};  // the first '=' ends the key
  CHECK(a.PutSession(S1, session).ok);
  CHECK(b.GetSession(S1) == std::optional<Record>(session));
  CHECK(b.FindSessions({}) == (std::vector<Entry>{Entry{S1, session}}));
  CHECK(Slurp(d / "sessions" / "B0000000000000C1.txt") == "_session=1\nhost=ALPHA\nslots=2\ntext=a=b c\n");
  const Record stats = {{"rating", "1500"}, {"wins", "3"}};
  CHECK(a.WriteStats(kA, V1, stats).ok);
  CHECK(b.ReadStats(kA, V1) == std::optional<Record>(stats));
  CHECK(Slurp(d / "stats" / "00090000000000AB" / "FFFE0001.txt") == "rating=1500\nwins=3\n");
  CHECK(a.PutPlayer(kB, {}).ok);  // an empty record is an empty file, and is a record
  CHECK(Slurp(d / "players" / "00090000000000CD.txt").empty());
  CHECK(b.GetPlayer(kB) == std::optional<Record>(Record{}));
  // files written by the test's own hand in the documented form are read: keys in any order
  Spit(d / "players" / "0000000000000001.txt", "z=last\na=first\n");
  CHECK(b.GetPlayer(1) == R({{"a", "first"}, {"z", "last"}}));
  Spit(d / "sessions" / "0000000000000002.txt", "x=1\n_session=1\n");
  CHECK(b.GetSession(2) == R({{"x", "1"}}));
  CHECK(!b.GetQos(2));
}

static void P2() {  // none on an empty folder and on one without its sub-folders
  const fs::path d = Fresh("p2");
  Store s(d, false);
  CHECK(s.FindSessions({}).empty());
  CHECK(s.Players().empty());
  CHECK(!s.GetSession(S1));
  CHECK(!s.GetPlayer(kA));
  CHECK(!s.GetQos(S1));
  CHECK(!s.ReadStats(kA, V1));
  CHECK(List(d).empty());  // a read creates nothing
  std::error_code ec;
  fs::create_directories(d / "sessions", ec);
  fs::create_directories(d / "players", ec);
  CHECK(s.FindSessions({}).empty());
  CHECK(s.Players().empty());
  // the control: the same calls see a record once one is put
  CHECK(s.PutSession(S1, {{"k", "v"}}).ok);
  CHECK(s.PutPlayer(kA, {}).ok);
  CHECK(IdsOf(s.FindSessions({})) == Ids{S1});
  CHECK(IdsOf(s.Players()) == Ids{kA});
}

static void P3() {  // ascending by id, whatever the order of the puts
  const fs::path d = Fresh("p3");
  Store s(d, false);
  CHECK(s.PutSession(S1, {{"n", "1"}}).ok);
  CHECK(s.PutSession(S3, {{"n", "3"}}).ok);
  CHECK(s.PutSession(S2, {{"n", "2"}}).ok);
  CHECK(IdsOf(s.FindSessions({})) == (Ids{S2, S3, S1}));
  CHECK(s.PutPlayer(kB, {}).ok);
  CHECK(s.PutPlayer(kA, {}).ok);
  CHECK(IdsOf(s.Players()) == (Ids{kA, kB}));
  // what the folder itself lists, in its own order (for the report: a listing left unsorted is judged against this)
  std::printf("  P3: the sessions folder lists:");
  std::error_code ec;
  for (fs::directory_iterator it(d / "sessions", ec), end; !ec && it != end; it.increment(ec)) {
    std::printf(" %s", it->path().filename().string().c_str());
  }
  std::printf("\n");
}

static void P4() {  // the filter: every pair, equal values
  const fs::path d = Fresh("p4");
  Store s(d, false);
  const uint64_t X = 0xA01, Y = 0xA02, Z = 0xA03;
  CHECK(s.PutSession(X, {{"mode", "1"}, {"lang", "en"}}).ok);
  CHECK(s.PutSession(Y, {{"mode", "1"}, {"lang", "jp"}}).ok);
  CHECK(s.PutSession(Z, {{"mode", "2"}}).ok);
  CHECK(IdsOf(s.FindSessions({})) == (Ids{X, Y, Z}));
  CHECK(IdsOf(s.FindSessions({{"mode", "1"}})) == (Ids{X, Y}));
  CHECK(IdsOf(s.FindSessions({{"mode", "1"}, {"lang", "jp"}})) == Ids{Y});   // NOT X, Y (first pair only)
  CHECK(IdsOf(s.FindSessions({{"lang", "jp"}, {"mode", "2"}})).empty());     // NOT Y (first pair only)
  CHECK(IdsOf(s.FindSessions({{"mode", "3"}})).empty());                     // NOT X, Y, Z (key alone)
  CHECK(IdsOf(s.FindSessions({{"lang", "en"}})) == Ids{X});                   // Z lacks lang
  CHECK(IdsOf(s.FindSessions({{"lang", ""}})).empty());                      // a missing key is not an empty value
  CHECK(IdsOf(s.FindSessions({{"_session", "1"}})).empty());                 // the store's own keys are not the record
  CHECK(s.FindSessions({{"lang", "jp"}}) == (std::vector<Entry>{Entry{Y, {{"lang", "jp"}, {"mode", "1"}}}}));
}

static void P5() {  // RemoveSession
  const fs::path d = Fresh("p5");
  Store s(d, false), b(d, false);
  const Bytes q = {0x01, 0x02};
  CHECK(s.PutSession(S1, {{"n", "1"}}).ok);
  CHECK(s.PutQos(S1, q).ok);
  CHECK(s.PutSession(S2, {{"n", "2"}}).ok);
  CHECK(b.GetQos(S1) == std::optional<Bytes>(q));  // there is QoS data to remove
  const Removed r = s.RemoveSession(S1);
  CHECK(r.ok && r.existed);
  CHECK(!b.GetSession(S1));
  CHECK(IdsOf(b.FindSessions({})) == Ids{S2});
  CHECK(!b.GetQos(S1));
  CHECK(List(d / "sessions") == Names{"10000000000000F2.txt"});  // the file is gone, nothing left beside it
  const Removed again = s.RemoveSession(S1);
  CHECK(again.ok && !again.existed);
  const Removed never = s.RemoveSession(0x777);
  CHECK(never.ok && !never.existed);
  CHECK(s.PutQos(S3, q).ok);  // QoS data only: removed, and no session was there
  const Removed qos_only = s.RemoveSession(S3);
  CHECK(qos_only.ok && !qos_only.existed);
  CHECK(!b.GetQos(S3));
  CHECK(b.RemoveSession(S2).ok);  // through a second Store
  CHECK(s.FindSessions({}).empty());
}

static void P6() {  // a second PutSession replaces the record whole and keeps the QoS data
  const fs::path d = Fresh("p6");
  Store s(d, false), b(d, false);
  const Bytes q = {0xAB, 0x00, 0xCD};
  CHECK(s.PutSession(S1, {{"a", "1"}, {"b", "2"}}).ok);
  CHECK(s.PutQos(S1, q).ok);
  CHECK(s.PutSession(S1, {{"a", "3"}}).ok);
  CHECK(b.GetSession(S1) == R({{"a", "3"}}));  // NOT {a=3, b=2}
  CHECK(b.GetQos(S1) == std::optional<Bytes>(q));
  CHECK(s.PutSession(S2, {{"a", "1"}}).ok);
  CHECK(s.PutSession(S2, {{"c", "1"}}).ok);
  CHECK(b.GetSession(S2) == R({{"c", "1"}}));
  CHECK(!b.GetQos(S2));  // no QoS data is still none
}

static void P7() {  // QoS data
  const fs::path d = Fresh("p7");
  Store s(d, false), b(d, false);
  Bytes big(4096);
  for (size_t i = 0; i < big.size(); ++i) big[i] = uint8_t(i * 7 + 3);  // every byte value, 0x00 0x0A 0x3D 0xFF among them
  CHECK(std::count(big.begin(), big.end(), 0x00) > 0 && std::count(big.begin(), big.end(), 0x0A) > 0 &&
        std::count(big.begin(), big.end(), 0x3D) > 0 && std::count(big.begin(), big.end(), 0xFF) > 0);
  const Bytes four = {0x00, 0x0A, 0x3D, 0xFF};
  const Bytes one = {0x3D};
  const Record rec = {{"host", "A"}};
  const uint64_t QA = 0xC0000000000000A1ull, QB = 0xC0000000000000B2ull, Q0 = 0xC000000000000003ull,
                 QN = 0xC000000000000004ull, QO = 0xC000000000000005ull, Q1 = 0xC000000000000006ull;
  // PutQos before PutSession (4096 bytes)
  CHECK(s.PutQos(QA, big).ok);
  CHECK(!b.GetSession(QA));
  CHECK(b.FindSessions({}).empty());
  CHECK(s.PutSession(QA, rec).ok);
  CHECK(b.FindSessions({}) == (std::vector<Entry>{Entry{QA, rec}}));
  CHECK(b.GetQos(QA) == std::optional<Bytes>(big));
  // PutSession before PutQos (four bytes)
  CHECK(s.PutSession(QB, rec).ok);
  CHECK(s.PutQos(QB, four).ok);
  CHECK(b.GetSession(QB) == std::optional<Record>(rec));
  CHECK(b.GetQos(QB) == std::optional<Bytes>(four));
  CHECK(Slurp(d / "sessions" / "C0000000000000B2.txt") == "_qos=000A3DFF\n_session=1\nhost=A\n");
  // one byte, and 0 bytes, which is not none
  CHECK(s.PutQos(Q1, one).ok);
  CHECK(b.GetQos(Q1) == std::optional<Bytes>(one));
  CHECK(s.PutSession(Q0, rec).ok);
  CHECK(s.PutQos(Q0, Bytes{}).ok);
  const std::optional<Bytes> zero = b.GetQos(Q0);
  CHECK(zero.has_value() && zero->empty());
  CHECK(s.PutSession(QN, rec).ok);
  CHECK(!b.GetQos(QN));  // a session without QoS data: none
  CHECK(!b.GetQos(0x999));  // no file: none
  // QoS data only: not a session
  CHECK(s.PutQos(QO, one).ok);
  CHECK(!b.GetSession(QO));
  CHECK(IdsOf(b.FindSessions({})) == (Ids{Q0, QN, QA, QB}));
  CHECK(b.GetQos(QO) == std::optional<Bytes>(one));
}

static void P8() {  // the stats merge
  const fs::path d = Fresh("p8");
  Store s(d, false), b(d, false);
  CHECK(s.WriteStats(kA, V2, {{"rating", "1"}}).ok);
  CHECK(s.WriteStats(kB, V1, {{"rating", "7"}}).ok);
  CHECK(s.WriteStats(kA, V1, {{"rating", "1500"}, {"wins", "3"}}).ok);
  CHECK(s.WriteStats(kA, V1, {{"rating", "1600"}, {"losses", "1"}}).ok);
  CHECK(b.ReadStats(kA, V1) == R({{"losses", "1"}, {"rating", "1600"}, {"wins", "3"}}));  // NOT without wins
  CHECK(b.ReadStats(kA, V2) == R({{"rating", "1"}}));
  CHECK(b.ReadStats(kB, V1) == R({{"rating", "7"}}));
  CHECK(!b.ReadStats(kB, V2));
  // the merge's cap: a merge to 64 keys is written, one to 65 is refused and the view left as it was
  const uint32_t V3 = 0x00000003;
  CHECK(s.WriteStats(kA, V3, Keys(63)).ok);
  CHECK(s.WriteStats(kA, V3, {{"x", "1"}}).ok);
  const std::optional<Record> full = b.ReadStats(kA, V3);
  CHECK(full && full->size() == 64);
  const std::string before = Slurp(d / "stats" / "00090000000000AB" / "00000003.txt");
  const Status over = s.WriteStats(kA, V3, {{"y", "1"}});
  CHECK(!over.ok && !over.reason.empty());
  CHECK(Slurp(d / "stats" / "00090000000000AB" / "00000003.txt") == before);
}

static void P9() {  // stats_empty
  const fs::path d = Fresh("p9");
  Store plain(d, false), empty(d, true);
  CHECK(plain.WriteStats(kA, V1, {{"rating", "5"}}).ok);
  CHECK(plain.ReadStats(kA, V1).has_value());  // the view holds values
  CHECK(!empty.ReadStats(kA, V1));
  CHECK(empty.WriteStats(kA, V1, {{"wins", "2"}}).ok);
  CHECK(!empty.ReadStats(kA, V1));
  CHECK(plain.ReadStats(kA, V1) == R({{"rating", "5"}, {"wins", "2"}}));
  CHECK(empty.PutPlayer(kA, {{"n", "1"}}).ok);  // the flag is about stats only
  CHECK(empty.GetPlayer(kA) == R({{"n", "1"}}));
}

static void P18() {  // Task 11: two writers of one view in turn (two Stores, as two copies of the game over one folder)
  const fs::path d = Fresh("p18");
  Store first(d, false), second(d, false), third(d, false);
  CHECK(first.WriteStats(kA, 0x0000000E, {{"p00000001", "00000001"}, {"p00000002", "00000002"}}).ok);
  CHECK(second.WriteStats(kA, 0x0000000E, {{"p00000002", "000000aa"}, {"p00000003", "00000003"}}).ok);
  // the first's 1 kept, the second's 2 (NOT the first's), and 3
  CHECK(third.ReadStats(kA, 0x0000000E) ==
        R({{"p00000001", "00000001"}, {"p00000002", "000000aa"}, {"p00000003", "00000003"}}));
  CHECK(Slurp(d / "stats" / "00090000000000AB" / "0000000E.txt") ==
        "p00000001=00000001\np00000002=000000aa\np00000003=00000003\n");
}

// Task 11 cols round: WriteStats with a combine. The test's own combine adds decimal values (the store knows nothing
// of hex or of which keys are summed; rp_stats SumCombine is the game's combine and has its own host test) and records
// every call, so the old value and its case as the store hands them over are checked here.
struct Call {
  std::string key, written, old;
  OldValue why;
  bool operator==(const Call&) const = default;
};
static Combine AddDecimal(std::vector<Call>* calls) {
  return [calls](const std::string& key, const std::string& written, OldValue why, const std::string& old) {
    if (calls) calls->push_back({key, written, old, why});
    if (key == "last") return written;  // a key this combine does not sum
    return why == OldValue::kHeld ? std::to_string(std::stoll(old) + std::stoll(written)) : written;
  };
}

static void P20() {
  const fs::path d = Fresh("p20");
  const fs::path vp = d / "stats" / "00090000000000AB" / "0000000C.txt";
  {  // two Stores over one folder (two copies of the game) each add 1 to the same key in turn; a third reads 2
    Store first(d, false), second(d, false), third(d, false);
    std::vector<Call> calls;
    CHECK(first.WriteStats(kA, 0x0C, {{"sum", "1"}}, nullptr, AddDecimal(&calls)).ok);
    CHECK(Slurp(vp) == "sum=1\n");
    CHECK(second.WriteStats(kA, 0x0C, {{"sum", "1"}}, nullptr, AddDecimal(&calls)).ok);
    CHECK(third.ReadStats(kA, 0x0C) == R({{"sum", "2"}}));  // NOT 1 (the last write)
    // the store handed the combine: no file at the first write, the first's value at the second
    const std::vector<Call> want = {{"sum", "1", "", OldValue::kNoFile}, {"sum", "1", "1", OldValue::kHeld}};
    CHECK(calls == want);
  }
  {  // a key the file does not hold; a key the combine does not sum; the hand keys and other keys kept
    Store s(d, false);
    Spit(vp, "rank=5\nrating=-7\nsum=2\n");
    std::vector<Call> calls;
    CHECK(s.WriteStats(kA, 0x0C, {{"last", "4"}, {"mid", "3"}, {"sum", "10"}}, nullptr, AddDecimal(&calls)).ok);
    const std::vector<Call> want = {{"last", "4", "", OldValue::kNoKey},
                                    {"mid", "3", "", OldValue::kNoKey},
                                    {"sum", "10", "2", OldValue::kHeld}};
    CHECK(calls == want);  // in key order, once per key of the record
    CHECK(Slurp(vp) == "last=4\nmid=3\nrank=5\nrating=-7\nsum=12\n");
    calls.clear();
    CHECK(s.WriteStats(kA, 0x0C, {{"last", "1"}}, nullptr, AddDecimal(&calls)).ok);
    CHECK(calls.size() == 1 && calls[0].why == OldValue::kHeld && calls[0].old == "4");
    CHECK(Slurp(vp) == "last=1\nmid=3\nrank=5\nrating=-7\nsum=12\n");  // the combine's own choice: kept as written
  }
  {  // a malformed file: the combine is told so, and the file is replaced whole as before
    Store s(d, false);
    Spit(vp, "sum=2\nBad=1\n");
    std::vector<Call> calls;
    bool replaced = false;
    CHECK(s.WriteStats(kA, 0x0C, {{"sum", "1"}}, &replaced, AddDecimal(&calls)).ok);
    CHECK(replaced);
    CHECK(calls.size() == 1 && calls[0].why == OldValue::kMalformedFile && calls[0].old.empty());
    CHECK(Slurp(vp) == "sum=1\n");
  }
  {  // a combined value that breaks the record rules: refused, nothing written
    Store s(d, false);
    const std::string before = Slurp(vp);
    const Combine bad = [](const std::string&, const std::string&, OldValue, const std::string&) {
      return std::string("a\nb");
    };
    const Status st = s.WriteStats(kA, 0x0C, {{"sum", "1"}}, nullptr, bad);
    CHECK(!st.ok && !st.reason.empty());
    CHECK(Slurp(vp) == before);
    // no combine: the record's values are stored as written (the rp11a merge)
    CHECK(s.WriteStats(kA, 0x0C, {{"sum", "9"}}, nullptr, {}).ok);
    CHECK(Slurp(vp) == "sum=9\n");
  }
  {  // the read, the combine and the write are ONE step: a second writer started from inside the first's combine (on
     // another thread, same Store) cannot finish before the first has written. If the read and the write were two steps
     // (the lock let go around the combine), the second would read 9, write 10 and finish inside the wait; the first
     // would then write its stale 9 + 1 = 10 over it: `second_done_inside` true and the file 10, not 11.
    Store s(d, false);
    std::atomic<bool> second_done{false};
    bool second_done_inside = true;
    std::thread second;
    bool started = false;
    const Combine first = [&](const std::string& key, const std::string& written, OldValue why,
                              const std::string& old) {
      if (!started) {
        started = true;
        second = std::thread([&] {
          s.WriteStats(kA, 0x0C, {{"sum", "1"}}, nullptr, AddDecimal(nullptr));
          second_done = true;
        });
        const auto t0 = std::chrono::steady_clock::now();
        while (!second_done && MsSince(t0) < 300) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        second_done_inside = second_done.load();
      }
      return AddDecimal(nullptr)(key, written, why, old);
    };
    CHECK(s.WriteStats(kA, 0x0C, {{"sum", "1"}}, nullptr, first).ok);
    if (second.joinable()) second.join();
    CHECK(started && second_done);
    CHECK(!second_done_inside);
    CHECK(s.ReadStats(kA, 0x0C) == R({{"sum", "11"}}));  // 9 + 1 + 1, NOT 10
  }
}

static void P10() {  // between the two steps of a write, every reader still sees the old record (or none)
  const fs::path d = Fresh("p10");
  Store a(d, false), b(d, false);
  int calls = 0;
  std::string temp_name;
  auto seam = [&](std::function<void(const std::string& temp_bytes)> checks) {
    TestHooks h;
    h.before_rename = [&, checks](const fs::path& temp, const fs::path& fin) {
      ++calls;
      temp_name = temp.filename().string();
      CHECK(fs::is_regular_file(temp));
      CHECK(temp.parent_path() == fin.parent_path());  // the same folder
      checks(Slurp(temp));
    };
    a.SetTestHooks(h);
  };
  // a player: none before the first write, the old record before the second
  seam([&](const std::string& tb) {
    CHECK(tb == "v=old\n");
    CHECK(!b.GetPlayer(kA));
    CHECK(b.Players().empty());
  });
  CHECK(a.PutPlayer(kA, {{"v", "old"}}).ok);
  CHECK(calls == 1);
  CHECK(TempForm(temp_name, "00090000000000AB.txt"));
  std::printf("  P10: a temporary name: %s\n", temp_name.c_str());
  CHECK(b.GetPlayer(kA) == R({{"v", "old"}}));
  seam([&](const std::string& tb) {
    CHECK(tb == "v=new\n");
    CHECK(b.GetPlayer(kA) == R({{"v", "old"}}));
    CHECK(b.Players() == (std::vector<Entry>{Entry{kA, {{"v", "old"}}}}));
  });
  CHECK(a.PutPlayer(kA, {{"v", "new"}}).ok);
  CHECK(calls == 2);
  CHECK(b.GetPlayer(kA) == R({{"v", "new"}}));
  // a session: its record, then its QoS data, then its record again
  const Bytes q = {0x10, 0x20};
  seam([&](const std::string&) {
    CHECK(!b.GetSession(S1));
    CHECK(b.FindSessions({}).empty());
  });
  CHECK(a.PutSession(S1, {{"v", "old"}}).ok);
  seam([&](const std::string&) {
    CHECK(b.GetSession(S1) == R({{"v", "old"}}));
    CHECK(!b.GetQos(S1));
  });
  CHECK(a.PutQos(S1, q).ok);
  seam([&](const std::string& tb) {
    CHECK(tb == "_qos=1020\n_session=1\nv=new\n");
    CHECK(b.GetSession(S1) == R({{"v", "old"}}));
    CHECK(b.FindSessions({}) == (std::vector<Entry>{Entry{S1, {{"v", "old"}}}}));
    CHECK(b.GetQos(S1) == std::optional<Bytes>(q));
  });
  CHECK(a.PutSession(S1, {{"v", "new"}}).ok);
  CHECK(b.GetSession(S1) == R({{"v", "new"}}));
  // a stats view
  seam([&](const std::string&) { CHECK(!b.ReadStats(kA, V1)); });
  CHECK(a.WriteStats(kA, V1, {{"v", "old"}}).ok);
  seam([&](const std::string&) { CHECK(b.ReadStats(kA, V1) == R({{"v", "old"}})); });
  CHECK(a.WriteStats(kA, V1, {{"v", "new"}}).ok);
  CHECK(b.ReadStats(kA, V1) == R({{"v", "new"}}));
  CHECK(calls == 7);  // the seam ran inside every write: 2 player puts, 3 session puts, 2 stats writes
  a.SetTestHooks({});
}

static void P11() {  // a reader takes only names of exactly the final form
  const fs::path d = Fresh("p11");
  Store s(d, false), b(d, false);
  std::string tname;
  TestHooks h;
  h.before_rename = [&](const fs::path& t, const fs::path&) { tname = t.filename().string(); };
  s.SetTestHooks(h);
  CHECK(s.PutSession(S1, {{"k", "control"}}).ok);
  const std::string session_temp = tname;
  CHECK(s.PutPlayer(kA, {{"k", "control"}}).ok);
  const std::string player_temp = tname;
  CHECK(s.WriteStats(kA, V1, {{"k", "control"}}).ok);
  const std::string view_temp = tname;
  s.SetTestHooks({});
  CHECK(TempForm(session_temp, "B0000000000000C1.txt") && TempForm(player_temp, "00090000000000AB.txt") &&
        TempForm(view_temp, "FFFE0001.txt"));
  const std::string sfx = session_temp.size() > 20 ? session_temp.substr(20) : "?";  // ".<hex>-<n>.tmp"
  const std::string vsfx = view_temp.size() > 12 ? view_temp.substr(12) : "?";
  struct Miss {
    uint64_t id;
    std::string name;
    bool folder;
  };
  // each near miss under its own id, so a reader that takes one shows it
  const std::vector<Miss> misses = {
      {0xE1, "00000000000000E1.txt" + sfx, false},  // the store's own temporary name
      {0xE2, "00000000000000e2.txt", false},        // lowercase hex
      {0xE3, "0000000000000E3.txt", false},         // 15 digits
      {0xE4, "000000000000000E4.txt", false},       // 17 digits
      {0xE5, "00000000000000E5.txt.tmp", false},
      {0xE6, "00000000000000E6.bak", false},
      {0xE7, "00000000000000E7.txt.bak", false},
      {0xE8, "00000000000000E8.TXT", false},
      {0xE9, "00000000000000E9", false},
      {0xEA, "00000000000000EA.txt", true},  // a folder with a matching name
  };
  for (const char* sub : {"sessions", "players"}) {
    const bool sessions = std::string(sub) == "sessions";
    for (const Miss& m : misses) {
      const fs::path p = d / sub / m.name;
      if (m.folder) {
        std::error_code ec;
        fs::create_directories(p, ec);
        Spit(p / "x.txt", "k=v\n");
      } else {
        Spit(p, sessions ? "_qos=00\n_session=1\nk=v\n" : "k=v\n");
      }
    }
    CHECK(List(d / sub).size() == 1 + misses.size());  // every near miss is there
  }
  CHECK(IdsOf(b.FindSessions({})) == Ids{S1});
  CHECK(IdsOf(b.Players()) == Ids{kA});
  for (const Miss& m : misses) {
    g_sec = "P11 names";
    if (b.GetSession(m.id) || b.GetQos(m.id) || b.GetPlayer(m.id)) std::printf("  P11: taken: %s\n", m.name.c_str());
    CHECK(!b.GetSession(m.id));
    CHECK(!b.GetQos(m.id));
    CHECK(!b.GetPlayer(m.id));
  }
  g_sec = "P11";
  // stats: view names, and id folders
  const fs::path sd = d / "stats" / "00090000000000AB";
  const std::vector<Miss> views = {
      {0xABE1, "0000ABE1.txt" + vsfx, false}, {0xABE2, "0000abe2.txt", false}, {0xABE3, "000ABE3.txt", false},
      {0xABE4, "00000ABE4.txt", false},       {0xABE5, "0000ABE5.txt.tmp", false}, {0xABE6, "0000ABE6.bak", false},
      {0xABE7, "0000ABE7", false},            {0xABE8, "0000ABE8.txt", true},
  };
  for (const Miss& m : views) {
    if (m.folder) {
      std::error_code ec;
      fs::create_directories(sd / m.name, ec);
    } else {
      Spit(sd / m.name, "k=v\n");
    }
  }
  CHECK(List(sd).size() == 1 + views.size());
  for (const Miss& m : views) CHECK(!b.ReadStats(kA, uint32_t(m.id)));
  Spit(d / "stats" / "00090000000000cd" / "FFFE0001.txt", "k=v\n");  // a lowercase id folder (kB)
  Spit(d / "stats" / "0009000000000EF" / "FFFE0001.txt", "k=v\n");   // 15 digits
  Spit(d / "stats" / "00090000000000E2", "k=v\n");                   // a file where an id folder goes
  CHECK(!b.ReadStats(kB, V1));
  CHECK(!b.ReadStats(0x0009000000000EFull, V1));
  CHECK(!b.ReadStats(0x00090000000000E2ull, V1));
  CHECK(b.ReadStats(kA, V1) == R({{"k", "control"}}));  // the control is still read
}

static void P12() {  // a malformed final file is none, whole, with a reason
  const fs::path d = Fresh("p12");
  Lines lines;
  Store s(d, false), b(d, false, lines.sink());
  CHECK(s.PutSession(S1, {{"k", "control"}}).ok);
  CHECK(s.PutPlayer(kA, {{"k", "control"}}).ok);
  CHECK(s.WriteStats(kA, V1, {{"k", "control"}}).ok);
  const std::string head = "_session=1\nok=1\n";  // the good lines before each defect
  std::string keys65 = "_session=1\n";
  for (int i = 0; i < 65; ++i) keys65 += "k" + std::to_string(i) + "=1\n";
  std::string huge = head;
  for (int i = 0; huge.size() <= kMaxFileBytes; ++i) huge += "h" + std::to_string(i) + "=" + std::string(1000, 'h') + "\n";
  struct Bad {
    uint64_t id;
    std::string text;
    std::string why;
  };
  const std::vector<Bad> bads = {
      {0xD1, head + "noequals\n", "no '='"},
      {0xD2, head + "\n", "no '='"},  // an empty line
      {0xD3, head + "Bad=1\n", "not 1 to 32"},
      {0xD4, head + std::string(33, 'k') + "=1\n", "not 1 to 32"},
      {0xD5, head + "=1\n", "not 1 to 32"},
      {0xD6, head + "ok=2\n", "twice"},
      {0xD7, head + "v=a" + std::string(1, char(0x09)) + "b\n", "byte 0x09"},
      {0xD8, head + "v=1" + std::string(1, char(0x0D)) + "\n", "byte 0x0D"},
      {0xD9, head + "v=" + std::string(1, char(0x80)) + "\n", "byte 0x80"},
      {0xDA, head + "v=" + std::string(1, char(0x7F)) + "\n", "byte 0x7F"},
      {0xDB, "_session=1\nok=1", "final LF"},
      {0xDC, keys65, "more than 64 keys"},
      {0xDD, head + "v=" + std::string(8193, 'v') + "\n", "longer than 8192"},
      {0xDE, huge, "1 MiB"},
      {0xDF, head + "_x=1\n", "store's own"},
      {0xE0, "_qos=0G\n" + head, "_qos"},
      {0xE1, "_qos=ab\n" + head, "_qos"},  // lowercase hex
      {0xE2, "_qos=ABC\n" + head, "_qos"},  // an odd count of digits
      {0xE3, "_session=2\nok=1\n", "_session"},
  };
  CHECK(huge.size() > kMaxFileBytes);
  for (const Bad& x : bads) Spit(d / "sessions" / (Hex16(x.id) + ".txt"), x.text);
  CHECK(List(d / "sessions").size() == 1 + bads.size());
  CHECK(IdsOf(b.FindSessions({})) == Ids{S1});  // the others still returned, none of the bad ones
  for (const Bad& x : bads) {
    g_sec = "P12 sessions";
    if (b.GetSession(x.id) || b.GetQos(x.id)) std::printf("  P12: taken: %s (%s)\n", Hex16(x.id).c_str(), x.why.c_str());
    CHECK(!b.GetSession(x.id));
    CHECK(!b.GetQos(x.id));
    const int n = lines.Count("sessions/" + Hex16(x.id) + ".txt", x.why);
    if (n == 0) std::printf("  P12: no reason line for %s naming \"%s\"\n", Hex16(x.id).c_str(), x.why.c_str());
    CHECK(n >= 1);
  }
  g_sec = "P12";
  // players and stats views: the same reader
  Spit(d / "players" / "00090000000000CD.txt", "ok=1\nnoequals\n");
  CHECK(IdsOf(b.Players()) == Ids{kA});
  CHECK(!b.GetPlayer(kB));
  CHECK(b.GetPlayer(kA) == R({{"k", "control"}}));
  CHECK(lines.Count("players/00090000000000CD.txt", "no '='") >= 1);
  Spit(d / "players" / "0000000000000003.txt", "_session=1\nok=1\n");  // a session's own key in a player's file
  CHECK(!b.GetPlayer(3));
  Spit(d / "stats" / "00090000000000AB" / "0000AB02.txt", "ok=1\nok=2\n");
  CHECK(!b.ReadStats(kA, V2));
  CHECK(b.ReadStats(kA, V1) == R({{"k", "control"}}));
  CHECK(lines.Count("stats/00090000000000AB/0000AB02.txt", "twice") >= 1);
  // the accept edges of the same rules, by hand: 64 keys, a 32-character key, an 8192-character value, 0x20 and 0x7E
  std::string keys64 = "_session=1\n";
  for (int i = 0; i < 64; ++i) keys64 += "k" + std::to_string(i) + "=1\n";
  Spit(d / "sessions" / "0000000000000F01.txt", keys64);
  Spit(d / "sessions" / "0000000000000F02.txt",
       "_session=1\n" + std::string(32, 'k') + "= ~\nv=" + std::string(8192, 'v') + "\n");
  const std::optional<Record> k64 = b.GetSession(0xF01);
  CHECK(k64 && k64->size() == 64);
  const std::optional<Record> edge = b.GetSession(0xF02);
  CHECK(edge && edge->size() == 2 && edge->count(std::string(32, 'k')) == 1 && edge->at(std::string(32, 'k')) == " ~");
}

static void P13() {  // a bad put writes nothing
  const fs::path d = Fresh("p13");
  Store s(d, false), b(d, false);
  CHECK(s.PutPlayer(kA, {{"k", "before"}}).ok);
  const fs::path pa = d / "players" / "00090000000000AB.txt";
  const std::string before = Slurp(pa);
  CHECK(before == "k=before\n");
  struct Bad {
    Record r;
    std::string why;  // a word of the reason
  };
  const std::vector<Bad> bads = {
      {{{"Bad", "1"}}, "key"},
      {{{"", "1"}}, "key"},
      {{{std::string(33, 'k'), "1"}}, "key"},
      {{{"a-b", "1"}}, "key"},
      {{{"_own", "1"}}, "store's own"},
      {{{"_", "1"}}, "store's own"},
      {{{"_session", "1"}}, "store's own"},
      {{{"k", std::string(8193, 'v')}}, "8192"},
      {{{"k", "a" + std::string(1, char(0x7F))}}, "byte"},
      {{{"k", std::string(1, char(0x1F))}}, "byte"},
      {{{"k", "a" + std::string(1, char(0x0A)) + "b"}}, "byte"},
      {{{"k", "a" + std::string(1, char(0x0D)) + "b"}}, "byte"},
      {{{"k", std::string(1, char(0x80))}}, "byte"},
      {Keys(65), "64"},
  };
  for (const Bad& x : bads) {
    const Status p = s.PutPlayer(kA, x.r);
    CHECK(!p.ok && p.reason.find(x.why) != std::string::npos);
    if (p.ok || p.reason.find(x.why) == std::string::npos) std::printf("  P13: reason \"%s\" (want \"%s\")\n", p.reason.c_str(), x.why.c_str());
    CHECK(Slurp(pa) == before);
    CHECK(!s.PutPlayer(kB, x.r).ok);
    CHECK(!s.PutSession(S1, x.r).ok);
    CHECK(!s.WriteStats(kA, V1, x.r).ok);
  }
  CHECK(List(d / "players") == Names{"00090000000000AB.txt"});
  CHECK(List(d) == Names{"players"});  // no sessions or stats folder was made
  // QoS data: 4097 bytes refused, before and after the session exists
  const Bytes q4097(4097, 0x11);
  const Status qa = s.PutQos(S2, q4097);
  CHECK(!qa.ok && !qa.reason.empty());
  CHECK(List(d) == Names{"players"});
  CHECK(s.PutSession(S2, {{"k", "v"}}).ok);
  CHECK(s.PutQos(S2, Bytes{0x01}).ok);
  const std::string sbefore = Slurp(d / "sessions" / "10000000000000F2.txt");
  CHECK(!s.PutQos(S2, q4097).ok);
  CHECK(Slurp(d / "sessions" / "10000000000000F2.txt") == sbefore);
  CHECK(List(d / "sessions") == Names{"10000000000000F2.txt"});
  CHECK(s.PutQos(S2, Bytes(4096, 0x22)).ok);  // the last accepted size
  // the accept edges: a 32-character key, an 8192-character value, 0x20 and 0x7E, 64 keys, an empty value
  const std::vector<Record> goods = {{{std::string(32, 'k'), "1"}}, {{"k", std::string(8192, 'v')}}, {{"k", " ~"}},
                                     Keys(64), {{"k", ""}}, {{"a_0", "x"}}};
  for (const Record& r : goods) {
    CHECK(s.PutPlayer(kB, r).ok);
    CHECK(b.GetPlayer(kB) == std::optional<Record>(r));
  }
}

static void P14() {  // a write that cannot finish
  const fs::path d = Fresh("p14");
  const Record rec = {{"k", "1"}};
  g_sec = "P14 contract";
  // round 3a (review m1): the retry rule's numbers are the brief's (about 20 ms in all, about 1 ms apart), pinned here
  // because the bounds below are written with them
  CHECK(kRenameBudgetMs == 20 && kRenameSpacingMs == 1 && kRenameTries == 21);
  {  // the store's folder is not there
    g_sec = "P14 missing";
    const fs::path missing = d / "missing";
    Store s(missing, false);
    const Status st = s.PutPlayer(kA, rec);
    CHECK(!st.ok && !st.reason.empty());
    CHECK(!s.PutSession(S1, rec).ok);
    CHECK(!s.PutQos(S1, Bytes{1}).ok);
    CHECK(!s.WriteStats(kA, V1, rec).ok);
    CHECK(!fs::exists(missing));
  }
  {  // a file in its place
    g_sec = "P14 file";
    const fs::path file = d / "afile";
    Spit(file, "x");
    Store s(file, false);
    CHECK(!s.PutPlayer(kA, rec).ok);
    CHECK(!s.PutSession(S1, rec).ok);
    CHECK(!s.WriteStats(kA, V1, rec).ok);
    CHECK(Slurp(file) == "x");
    CHECK(!s.GetPlayer(kA) && s.Players().empty() && s.FindSessions({}).empty());
  }
  {  // a file where its sub-folder goes
    g_sec = "P14 sub";
    const fs::path root = d / "sub";
    Spit(root / "players", "x");
    Store s(root, false);
    CHECK(!s.PutPlayer(kA, rec).ok);
    CHECK(Slurp(root / "players") == "x");
    CHECK(List(root) == Names{"players"});
  }
  {  // the final file held open by a reader for the whole call
    g_sec = "P14 held";
    const fs::path root = d / "held";
    std::error_code ec;
    fs::create_directories(root, ec);
    Store s(root, false), b(root, false);
    int refused = 0;
    TestHooks h;
    h.after_failed_rename = [&](int) { ++refused; };
    s.SetTestHooks(h);
    const fs::path fp = root / "players" / "00090000000000AB.txt";
    CHECK(s.PutPlayer(kA, {{"v", "old"}}).ok);
    CHECK(refused == 0);
    const std::string old_bytes = Slurp(fp);
    Status st;
    double ms = 0;
    {
      std::ifstream hold(fp, std::ios::binary);
      CHECK(hold.is_open());
      const auto t0 = std::chrono::steady_clock::now();
      st = s.PutPlayer(kA, {{"v", "new"}});
      ms = MsSince(t0);
      CHECK(Slurp(fp) == old_bytes);
      CHECK(List(root / "players") == Names{"00090000000000AB.txt"});  // no temporary file left
    }
    std::printf("  P14: held player: %d refused tries in %.1f ms: %s\n", refused, ms, st.reason.c_str());
    CHECK(!st.ok && !st.reason.empty());
    CHECK(refused >= 2 && refused <= kRenameTries);  // tried again, a bounded number of times
    // round 3a (review m1): the contract's bound, at least the budget and at most about twice it (a put with no
    // spacing between its tries ends long before the budget; one with a longer budget ends after twice it)
    CHECK(ms >= double(kRenameBudgetMs) && ms <= 2.0 * kRenameBudgetMs);
    CHECK(b.GetPlayer(kA) == R({{"v", "old"}}));
    CHECK(s.PutPlayer(kA, {{"v", "new"}}).ok);  // the same put after the reader closed
    CHECK(b.GetPlayer(kA) == R({{"v", "new"}}));
    // a session (its QoS data kept), its removal, and a stats view
    const fs::path sp = root / "sessions" / "B0000000000000C1.txt";
    CHECK(s.PutSession(S1, {{"v", "old"}}).ok);
    CHECK(s.PutQos(S1, Bytes{0x5A}).ok);
    const std::string sold = Slurp(sp);
    {
      std::ifstream hold(sp, std::ios::binary);
      CHECK(hold.is_open());
      const Status ps = s.PutSession(S1, {{"v", "new"}});
      CHECK(!ps.ok && !ps.reason.empty());
      const Status pq = s.PutQos(S1, Bytes{0x5B});
      CHECK(!pq.ok && !pq.reason.empty());
      const auto t1 = std::chrono::steady_clock::now();
      const Removed rm = s.RemoveSession(S1);
      const double rms = MsSince(t1);
      std::printf("  P14: held removal in %.1f ms: %s\n", rms, rm.reason.c_str());
      CHECK(!rm.ok && !rm.reason.empty());
      CHECK(rms >= double(kRenameBudgetMs) && rms <= 2.0 * kRenameBudgetMs);  // review m1, the removal's retry
      CHECK(Slurp(sp) == sold);
      CHECK(List(root / "sessions") == Names{"B0000000000000C1.txt"});
    }
    CHECK(b.GetSession(S1) == R({{"v", "old"}}));
    CHECK(b.GetQos(S1) == std::optional<Bytes>(Bytes{0x5A}));
    CHECK(s.PutSession(S1, {{"v", "new"}}).ok);
    CHECK(b.GetQos(S1) == std::optional<Bytes>(Bytes{0x5A}));
    const fs::path vp = root / "stats" / "00090000000000AB" / "FFFE0001.txt";
    CHECK(s.WriteStats(kA, V1, {{"v", "old"}}).ok);
    const std::string vold = Slurp(vp);
    {
      std::ifstream hold(vp, std::ios::binary);
      CHECK(hold.is_open());
      CHECK(!s.WriteStats(kA, V1, {{"v", "new"}}).ok);
      CHECK(Slurp(vp) == vold);
      CHECK(List(vp.parent_path()) == Names{"FFFE0001.txt"});
    }
    CHECK(s.WriteStats(kA, V1, {{"v", "new"}}).ok);
    CHECK(b.ReadStats(kA, V1) == R({{"v", "new"}}));
    s.SetTestHooks({});
  }
  {  // the retry: a reader that lets go after the second refused try lets the put through
    g_sec = "P14 retry";
    const fs::path root = d / "retry";
    std::error_code ec;
    fs::create_directories(root, ec);
    Store s(root, false), b(root, false);
    const fs::path fp = root / "players" / "00090000000000AB.txt";
    CHECK(s.PutPlayer(kA, {{"v", "old"}}).ok);
    std::optional<std::ifstream> hold;
    int refused = 0;
    TestHooks h;
    h.after_failed_rename = [&](int n) {
      ++refused;
      if (n == 2) hold.reset();
    };
    s.SetTestHooks(h);
    hold.emplace(fp, std::ios::binary);
    CHECK(hold->is_open());
    const Status st = s.PutPlayer(kA, {{"v", "retried"}});
    CHECK(st.ok);
    CHECK(refused == 2);
    CHECK(b.GetPlayer(kA) == R({{"v", "retried"}}));
    // and a removal
    CHECK(s.PutSession(S1, {{"v", "1"}}).ok);
    refused = 0;
    hold.emplace(root / "sessions" / "B0000000000000C1.txt", std::ios::binary);
    CHECK(hold->is_open());
    const Removed rm = s.RemoveSession(S1);
    CHECK(rm.ok && rm.existed);
    CHECK(refused == 2);
    CHECK(!b.GetSession(S1));
    s.SetTestHooks({});
    hold.reset();
  }
}

static void P15() {  // one Store, several threads
  const fs::path d = Fresh("p15");
  Store s(d, false);
  constexpr int kThreads = 4, kIters = 40, kStatIters = 16;  // 4 x 16 = 64 stats keys, the cap
  const uint64_t kShared = 0x200;
  std::atomic<int> ready{0}, put_failures{0}, read_failures{0};
  std::mutex mu;
  std::vector<std::string> reasons;
  auto work = [&](int t) {
    ++ready;
    while (ready.load() < kThreads) std::this_thread::yield();
    const uint64_t own = 0x100 + uint64_t(t);
    const std::string tv = std::to_string(t);
    auto note = [&](const Status& st) {
      if (!st.ok) {
        ++put_failures;
        std::lock_guard<std::mutex> g(mu);
        reasons.push_back(st.reason);
      }
    };
    for (int i = 0; i < kIters; ++i) {
      const std::string iv = std::to_string(i);
      note(s.PutSession(own, {{"t", tv}, {"i", iv}}));
      note(s.PutSession(kShared, {{"t", tv}, {"i", iv}}));
      note(s.PutQos(kShared, Bytes(16, uint8_t(t))));
      note(s.PutPlayer(kA, {{"t", tv}}));
      if (i < kStatIters) note(s.WriteStats(kA, V1, {{"t" + tv + "_" + iv, iv}}));
      const std::optional<Record> g = s.GetSession(kShared);
      if (!g || g->count("t") != 1) ++read_failures;
      const std::optional<Bytes> q = s.GetQos(kShared);
      if (!q || q->size() != 16) ++read_failures;
      if (!s.GetPlayer(kA)) ++read_failures;
      if (s.FindSessions({}).empty()) ++read_failures;
      if (!s.ReadStats(kA, V1)) ++read_failures;
    }
  };
  std::vector<std::thread> threads;
  for (int t = 0; t < kThreads; ++t) threads.emplace_back(work, t);
  for (std::thread& th : threads) th.join();
  for (size_t i = 0; i < reasons.size() && i < 5; ++i) std::printf("  P15: put failed: %s\n", reasons[i].c_str());
  CHECK(put_failures.load() == 0);
  CHECK(read_failures.load() == 0);
  Lines lines;
  Store b(d, false, lines.sink());
  CHECK(IdsOf(b.FindSessions({})) == (Ids{0x100, 0x101, 0x102, 0x103, kShared}));
  for (int t = 0; t < kThreads; ++t) {
    CHECK(b.GetSession(0x100 + uint64_t(t)) == R({{"i", std::to_string(kIters - 1)}, {"t", std::to_string(t)}}));
  }
  const std::optional<Bytes> q = b.GetQos(kShared);
  CHECK(q && q->size() == 16);
  const std::optional<Record> st = b.ReadStats(kA, V1);
  if (st) std::printf("  P15: the shared view holds %zu keys (want 64)\n", st->size());
  CHECK(st && st->size() == size_t(kThreads * kStatIters));  // every merge kept: no lost update
  CHECK(b.GetPlayer(kA).has_value());
  CHECK(lines.Size() == 0);  // every file well formed
  CHECK(TmpFiles(d).empty());
}

// A handle that lets no other open read or write the file (MSVC's share mode _SH_DENYRW): what a reader meets while
// another copy's rename replaces the file, or while another process holds it exclusively.
static void HoldExclusive(std::optional<std::ifstream>& hold, const fs::path& p) {
  hold.reset();
  hold.emplace(p.c_str(), std::ios::binary, _SH_DENYRW);
}

// Task 11 fix round, S2 (R148 (1), review-stats M4): what the store tells its caller about a stats view file that does
// not parse, through the real Store on files the test writes
static void P19() {
  const fs::path d = Fresh("p19");
  Store s(d, false), empty(d, true);
  const fs::path vp = d / "stats" / "00090000000000AB" / "0000000E.txt";
  // the write: a malformed file (one bad line voids it, the hand key with it) is replaced whole and reported so
  CHECK(s.WriteStats(kA, 0x0E, {{"rating", "5"}}).ok);
  Spit(vp, "rating=5\nBad=1\n");
  bool replaced = false;
  CHECK(s.WriteStats(kA, 0x0E, {{"p20000018", "00000064"}}, &replaced).ok);
  CHECK(replaced);
  CHECK(Slurp(vp) == "p20000018=00000064\n");
  // a well-formed one is merged and not reported; a view with no file is not reported either
  replaced = true;
  CHECK(s.WriteStats(kA, 0x0E, {{"wins", "1"}}, &replaced).ok);
  CHECK(!replaced);
  CHECK(Slurp(vp) == "p20000018=00000064\nwins=1\n");
  replaced = true;
  CHECK(s.WriteStats(kA, 0x0F, {{"wins", "1"}}, &replaced).ok);
  CHECK(!replaced);
  // the read: a record, a malformed file, no file, DOA4_RP_STATS=empty and an unreadable file are five results
  StatsMiss m = StatsMiss::kMalformed;
  CHECK(s.ReadStats(kA, 0x0E, &m) == R({{"p20000018", "00000064"}, {"wins", "1"}}));
  CHECK(m == StatsMiss::kNone);
  Spit(vp, "p20000018=00000064\nwins=1");  // no final LF
  m = StatsMiss::kNone;
  CHECK(!s.ReadStats(kA, 0x0E, &m));
  CHECK(m == StatsMiss::kMalformed);
  m = StatsMiss::kNone;
  CHECK(!s.ReadStats(kA, 0x0D, &m));
  CHECK(m == StatsMiss::kNoFile);
  m = StatsMiss::kNone;
  CHECK(!s.ReadStats(0x0009000000000077ull, 0x0E, &m));  // no id folder
  CHECK(m == StatsMiss::kNoFile);
  m = StatsMiss::kNone;
  CHECK(!empty.ReadStats(kA, 0x0F, &m));  // a well-formed file there, but the switch empties every read
  CHECK(m == StatsMiss::kEmpty);
  CHECK(!s.ReadStats(kA, 0x0E));  // the parameter may be left out
  Spit(vp, "wins=1\n");
  Lines lines;
  Store r(d, false, lines.sink());
  std::optional<std::ifstream> hold;
  hold.emplace(vp.c_str(), std::ios::binary, _SH_DENYRW);
  CHECK(hold->is_open() && Slurp(vp) == "<absent>");  // precondition: the hold refuses a reader
  m = StatsMiss::kNone;
  CHECK(!r.ReadStats(kA, 0x0E, &m));
  CHECK(m == StatsMiss::kUnreadable);
  hold.reset();
  m = StatsMiss::kMalformed;
  CHECK(r.ReadStats(kA, 0x0E, &m) == R({{"wins", "1"}}) && m == StatsMiss::kNone);  // released: read again
}

static void P16() {  // round 3a (review I1, m5): a refused open is tried again within the budget; permanent errors are not
  const fs::path d = Fresh("p16");
  std::error_code ec;
  Store w(d, false);
  CHECK(w.PutPlayer(kA, {{"v", "p"}}).ok);
  CHECK(w.PutSession(S1, {{"v", "s"}}).ok);
  CHECK(w.PutQos(S1, Bytes{0x7E, 0x00}).ok);
  CHECK(w.WriteStats(kA, V1, {{"v", "t"}}).ok);
  const fs::path pp = d / "players" / "00090000000000AB.txt", sp = d / "sessions" / "B0000000000000C1.txt",
                 vp = d / "stats" / "00090000000000AB" / "FFFE0001.txt";
  {  // a hold released after the second refused open: every reader gets its record, and a put that reads first goes on
    g_sec = "P16 open retried";
    Lines lines;
    Store r(d, false, lines.sink());
    std::optional<std::ifstream> hold;
    int refused = 0;
    TestHooks h;
    h.after_failed_open = [&](int n) {
      ++refused;
      if (n == 2) hold.reset();
    };
    r.SetTestHooks(h);
    // precondition of each row: the hold is in place and refuses a reader (the test's own open fails)
    auto held = [&](const fs::path& p) {
      refused = 0;
      HoldExclusive(hold, p);
      return hold->is_open() && Slurp(p) == "<absent>";
    };
    CHECK(held(pp));
    CHECK(r.GetPlayer(kA) == R({{"v", "p"}}));
    CHECK(refused == 2);
    CHECK(held(pp));
    CHECK(IdsOf(r.Players()) == Ids{kA});
    CHECK(refused == 2);
    CHECK(held(sp));
    CHECK(r.GetSession(S1) == R({{"v", "s"}}));
    CHECK(refused == 2);
    CHECK(held(sp));
    CHECK(r.GetQos(S1) == std::optional<Bytes>(Bytes{0x7E, 0x00}));
    CHECK(refused == 2);
    CHECK(held(sp));
    CHECK(IdsOf(r.FindSessions({})) == Ids{S1});
    CHECK(refused == 2);
    CHECK(held(vp));
    CHECK(r.ReadStats(kA, V1) == R({{"v", "t"}}));
    CHECK(refused == 2);
    CHECK(held(sp));
    CHECK(r.PutSession(S1, {{"v", "s2"}}).ok);  // it read the old file to keep its QoS data
    CHECK(refused == 2);
    CHECK(w.GetQos(S1) == std::optional<Bytes>(Bytes{0x7E, 0x00}));
    CHECK(lines.Size() == 0);  // nothing reported unreadable
    r.SetTestHooks({});
    hold.reset();
  }
  {  // held for the whole call: none after the budget, one sink line per call; a put that must read first fails
    g_sec = "P16 open held";
    Lines lines;
    Store r(d, false, lines.sink());
    int refused = 0;
    TestHooks h;
    h.after_failed_open = [&](int) { ++refused; };
    r.SetTestHooks(h);
    std::optional<std::ifstream> hold;
    HoldExclusive(hold, sp);
    CHECK(hold->is_open() && Slurp(sp) == "<absent>");
    const auto t0 = std::chrono::steady_clock::now();
    const std::optional<Record> got = r.GetSession(S1);
    const double ms = MsSince(t0);
    std::printf("  P16: held read: %d refused opens in %.1f ms\n", refused, ms);
    CHECK(!got);
    CHECK(refused >= 2 && refused <= kRenameTries);
    CHECK(ms >= double(kRenameBudgetMs) && ms <= 2.0 * kRenameBudgetMs);
    CHECK(lines.Size() == 1 && lines.Count("sessions/B0000000000000C1.txt", "cannot be opened") == 1);
    refused = 0;
    const Status ps = r.PutSession(S1, {{"v", "x"}});
    CHECK(!ps.ok && !ps.reason.empty() && refused >= 2);
    hold.reset();
    CHECK(w.GetSession(S1) == R({{"v", "s2"}}));
    r.SetTestHooks({});
  }
  {  // permanent errors (review m5): one refused try, returned well inside the budget, no temporary file left
    g_sec = "P16 permanent";
    const fs::path root = d / "perm";
    fs::create_directories(root / "players" / "00090000000000AB.txt", ec);  // a folder in place of the final file
    fs::create_directories(root / "stats" / "00090000000000AB" / "FFFE0001.txt", ec);  // a folder in place of a view
    Store s(root, false);
    int refused = 0;
    TestHooks h;
    h.after_failed_rename = [&](int) { ++refused; };
    s.SetTestHooks(h);
    auto timed = [&](auto&& call, const char* what) {
      refused = 0;
      const auto t0 = std::chrono::steady_clock::now();
      const Status st = call();
      const double ms = MsSince(t0);
      std::printf("  P16: %s: %d refused tries in %.1f ms: %s\n", what, refused, ms, st.reason.c_str());
      CHECK(!st.ok && !st.reason.empty());
      CHECK(refused == 1);
      CHECK(ms < kRenameBudgetMs / 2.0);
    };
    timed([&] { return s.PutPlayer(kA, {{"k", "1"}}); }, "a folder in place of the player file");
    timed([&] { return s.WriteStats(kA, V1, {{"k", "1"}}); }, "a folder in place of the view");
    h.before_rename = [&](const fs::path& temp, const fs::path&) {
      std::error_code ec2;
      fs::remove_all(temp.parent_path(), ec2);  // the folder gone, with the temporary file in it
    };
    s.SetTestHooks(h);
    timed([&] { return s.PutSession(S1, {{"k", "1"}}); }, "the sessions folder removed before the rename");
    s.SetTestHooks({});
    CHECK(TmpFiles(root).empty());
  }
}

static void P17() {  // round 3a (review I1): one Store rewrites a session in a loop while a second one searches and reads
  const fs::path d = Fresh("p17");
  Lines lines;
  Store w(d, false), r(d, false, lines.sink());
  constexpr int kTries = 4000;
  std::atomic<bool> stop{false};
  std::atomic<int> writes{0}, write_failures{0};
  CHECK(w.PutSession(S1, {{"i", "0"}}).ok && w.PutQos(S1, Bytes(64, 0)).ok);
  std::thread writer([&] {
    for (int i = 1; !stop.load(); ++i) {
      if (!w.PutSession(S1, {{"i", std::to_string(i)}}).ok) ++write_failures;
      if (!w.PutQos(S1, Bytes(64, uint8_t(i))).ok) ++write_failures;
      ++writes;
    }
  });
  int find_miss = 0, get_miss = 0, qos_miss = 0;
  double longest = 0;
  const int writes_before = writes.load();
  const auto t0 = std::chrono::steady_clock::now();
  for (int i = 0; i < kTries; ++i) {
    auto t = std::chrono::steady_clock::now();
    if (r.FindSessions({}).size() != 1) ++find_miss;
    longest = std::max(longest, MsSince(t));
    t = std::chrono::steady_clock::now();
    if (!r.GetSession(S1)) ++get_miss;
    longest = std::max(longest, MsSince(t));
    t = std::chrono::steady_clock::now();
    const std::optional<Bytes> q = r.GetQos(S1);
    if (!q || q->size() != 64) ++qos_miss;
    longest = std::max(longest, MsSince(t));
  }
  const double ms = MsSince(t0);
  const int writes_during = writes.load() - writes_before;
  stop = true;
  writer.join();
  std::printf("  P17: %d searches in %.0f ms beside %d put pairs: misses find %d get %d qos %d, %zu sink lines, %d put "
              "failures, longest read %.1f ms\n",
              kTries, ms, writes_during, find_miss, get_miss, qos_miss, lines.Size(), write_failures.load(), longest);
  // precondition: the writer rewrote the file all through the reads (the RED run at 79ee88c made 286 pairs in 4000
  // searches: each rename waits for the reader's handle, so pairs are far fewer than searches)
  CHECK(writes_during >= 100);
  CHECK(find_miss == 0);
  CHECK(get_miss == 0);
  CHECK(qos_miss == 0);
  CHECK(write_failures.load() == 0);
}

// The look-around fix round, B1: RemoveSessionsOfHost removes the sessions whose record's "host" is the copy's index
// (the key rp_session.cpp SessionRecord writes, std::to_string of the index) and returns how many it removed.
// Fixtures against the likeliest wrong versions: a remover that ignores the filter (host 2's session must stay), one
// that matches by prefix ("host=11" must stay), one that matches a missing key, one that counts what it found rather
// than what it removed (a held file it cannot remove is not counted), and one that leaves the QoS data behind.
static void P21() {
  const fs::path d = Fresh("p21");
  Lines lines;
  Store s(d, false, lines.sink()), b(d, false);
  // the brief's row: two sessions of host 1 and one of host 2; remove host 1 gives 2 and leaves one
  CHECK(s.PutSession(S1, {{"host", "1"}, {"n", "a"}}).ok);
  CHECK(s.PutSession(S2, {{"host", "1"}, {"n", "b"}}).ok);
  CHECK(s.PutSession(S3, {{"host", "2"}, {"n", "c"}}).ok);
  CHECK(s.PutQos(S1, Bytes{0x01}).ok);  // a hosted session's QoS data goes with it
  CHECK(IdsOf(b.FindSessions({})) == (Ids{S2, S3, S1}));  // precondition: three sessions
  CHECK(s.RemoveSessionsOfHost(1) == 2);  // NOT 0 (no removal), NOT 3 (filter ignored)
  CHECK(IdsOf(b.FindSessions({})) == Ids{S3});
  CHECK(List(d / "sessions") == Names{"5E00000000000003.txt"});  // the QoS data of S1 is gone with its record
  CHECK(s.RemoveSessionsOfHost(1) == 0);  // nothing left of host 1
  // a prefix, a missing key and another host stay; QoS data only (no record) is not a session of anyone
  const uint64_t X = 0x00000000000000E1ull, Y = 0x00000000000000E2ull, Q = 0x00000000000000E3ull;
  CHECK(s.PutSession(X, {{"host", "11"}}).ok);
  CHECK(s.PutSession(Y, {{"n", "1"}}).ok);
  CHECK(s.PutQos(Q, Bytes{0x02}).ok);
  CHECK(s.RemoveSessionsOfHost(1) == 0);
  CHECK(IdsOf(b.FindSessions({})) == (Ids{X, Y, S3}));
  CHECK(b.GetQos(Q) == std::optional<Bytes>(Bytes{0x02}));
  // a session of host 2 removed through a second Store
  CHECK(b.RemoveSessionsOfHost(2) == 1);
  CHECK(IdsOf(b.FindSessions({})) == (Ids{X, Y}));
  // a session the store cannot remove (a handle without delete sharing: readable, not removable) is not counted, and
  // its reason goes to the sink
  CHECK(s.PutSession(S1, {{"host", "1"}}).ok);
  CHECK(s.PutSession(S2, {{"host", "1"}}).ok);
  const size_t before = lines.Size();
  {
    std::optional<std::ifstream> hold;
    const fs::path held = d / "sessions" / "B0000000000000C1.txt";
    hold.emplace(held.c_str(), std::ios::binary, _SH_DENYNO);
    CHECK(hold->is_open() && Slurp(held) == "_session=1\nhost=1\n");  // precondition: held, and still readable
    CHECK(s.RemoveSessionsOfHost(1) == 1);  // S2 only; NOT 2
    CHECK(IdsOf(b.FindSessions({})) == (Ids{X, Y, S1}));
    CHECK(lines.Size() == before + 1 && lines.Count("sessions/B0000000000000C1.txt", "cannot remove it") == 1);
  }
  CHECK(s.RemoveSessionsOfHost(1) == 1);  // released: removed now
  CHECK(IdsOf(b.FindSessions({})) == (Ids{X, Y}));
}

// A second handle that lets readers open the file (read and write sharing, no delete sharing) and holds an exclusive
// byte-range lock on [from, from + length): a read that overlaps it fails after a good open (ERROR_LOCK_VIOLATION).
struct RangeLock {
  HANDLE h = INVALID_HANDLE_VALUE;
  OVERLAPPED o{};
  uint64_t length = 0;
  bool locked = false;
  RangeLock(const fs::path& p, uint64_t from, uint64_t len) : length(len) {
    h = CreateFileW(p.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
                    FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    o.Offset = DWORD(from);
    o.OffsetHigh = DWORD(from >> 32);
    locked = LockFileEx(h, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0, DWORD(len), DWORD(len >> 32), &o) != 0;
  }
  ~RangeLock() {
    if (locked) UnlockFileEx(h, 0, DWORD(length), DWORD(length >> 32), &o);
    if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
  }
};

// The look-around fix round, Task 2b fix round 1 (I1, ruling R-h): a read that fails after a good open is unreadable,
// never parsed. Before the fix the reader handed the parser what it had read: nothing (an empty record, kOk), or the
// lines before the failure (a partial record, kOk). Fixtures: the whole file locked from a second handle after the open
// (the read gets 0 bytes), and a file whose first 65536 bytes (the reader's first chunk) end at a line end with the
// rest locked (the read gets those lines, then fails). The refusals assert their own reason (a write would fail at the
// rename anyway under this hold: the holder gives no delete sharing).
static void P22() {
  const fs::path d = Fresh("p22");
  Lines lines;
  Store s(d, false, lines.sink());
  const fs::path vp = d / "stats" / "00090000000000AB" / "0000000E.txt";
  const std::string view_bytes = "rating=5\nwins=1\n";
  CHECK(s.WriteStats(kA, 0x0E, {{"wins", "1"}, {"rating", "5"}}).ok);
  CHECK(Slurp(vp) == view_bytes);
  StatsMiss m = StatsMiss::kUnreadable;
  CHECK(s.ReadStats(kA, 0x0E, &m) == R({{"rating", "5"}, {"wins", "1"}}) && m == StatsMiss::kNone);  // control
  {
    RangeLock lock(vp, 0, 1u << 20);
    CHECK(lock.locked);  // precondition: the lock is held
    const size_t before = lines.Size();
    m = StatsMiss::kNone;
    const std::optional<Record> got = s.ReadStats(kA, 0x0E, &m);
    CHECK(!got);  // NOT an empty record
    CHECK(m == StatsMiss::kUnreadable);
    if (got) std::printf("  P22: whole lock read %zu keys\n", got->size());
    CHECK(lines.Size() == before + 1 && lines.Count("stats/00090000000000AB/0000000E.txt", "cannot be read") == 1);
    // the merge refuses to write over a file it could not read, by that reason
    const Status w = s.WriteStats(kA, 0x0E, {{"wins", "2"}});
    CHECK(!w.ok && w.reason.find("cannot read it to merge into it") != std::string::npos);
    if (!w.ok) std::printf("  P22: write under the lock: %s\n", w.reason.c_str());
  }
  CHECK(Slurp(vp) == view_bytes);  // unchanged
  m = StatsMiss::kUnreadable;
  CHECK(s.ReadStats(kA, 0x0E, &m) == R({{"rating", "5"}, {"wins", "1"}}) && m == StatsMiss::kNone);  // released
  // a player's and a session's file, locked whole: none, and a put that must keep the session's QoS data refuses
  CHECK(s.PutPlayer(kB, {{"name", "B"}}).ok);
  CHECK(s.PutSession(S1, {{"host", "1"}}).ok);
  CHECK(s.PutQos(S1, Bytes{0x07}).ok);
  {
    RangeLock lp(d / "players" / "00090000000000CD.txt", 0, 1u << 20), ls(d / "sessions" / "B0000000000000C1.txt", 0, 1u << 20);
    CHECK(lp.locked && ls.locked);
    CHECK(!s.GetPlayer(kB));  // NOT an empty record
    CHECK(IdsOf(s.Players()).empty());  // NOT {kB} with an empty record
    CHECK(!s.GetQos(S1));
    const Status p = s.PutSession(S1, {{"host", "1"}, {"n", "2"}});
    CHECK(!p.ok && p.reason.find("cannot read it to keep its QoS data") != std::string::npos);
    const Status q = s.PutQos(S1, Bytes{0x08});
    CHECK(!q.ok && q.reason.find("cannot read it to keep its record") != std::string::npos);
  }
  CHECK(s.GetPlayer(kB) == R({{"name", "B"}}));
  CHECK(s.GetSession(S1) == R({{"host", "1"}}) && s.GetQos(S1) == std::optional<Bytes>(Bytes{0x07}));
  // a partial read cut at a line end: 8 lines of 8192 bytes fill the reader's first 65536-byte chunk exactly; 2 more
  // lines follow, locked, so the second chunk's read fails
  const uint64_t kC = 0x00090000000000EFull;
  const fs::path cp = d / "stats" / "00090000000000EF" / "0000000E.txt";
  std::string big;
  for (int i = 0; i < 10; ++i) big += "k" + std::to_string(i) + "=" + std::string(8188, char('a' + i)) + "\n";
  Spit(cp, big);
  CHECK(big.size() == 10 * 8192u && big[65535] == '\n');  // precondition: the chunk ends at a line end
  m = StatsMiss::kUnreadable;
  const std::optional<Record> whole = s.ReadStats(kC, 0x0E, &m);
  CHECK(whole && whole->size() == 10 && m == StatsMiss::kNone);  // control: all 10 keys without the lock
  {
    RangeLock lock(cp, 65536, 1u << 20);
    CHECK(lock.locked);
    m = StatsMiss::kNone;
    const std::optional<Record> got = s.ReadStats(kC, 0x0E, &m);
    CHECK(!got);  // NOT the first 8 keys
    CHECK(m == StatsMiss::kUnreadable);
    if (got) std::printf("  P22: partial lock read %zu keys\n", got->size());
  }
  // final review m7 (#0867): the third outcome of I1, a partial read cut in the MIDDLE of a line: 10 lines of 8000
  // bytes, so the reader's first 65536-byte chunk ends inside line 9; the rest locked, so the second chunk's read
  // fails. Unreadable (retried), as a short read, never kMalformed ("no final LF" is what a parse of the 65536 bytes
  // would say): a reader that parses before its size check fails here only.
  const uint64_t kD = 0x00090000000000F1ull;
  const fs::path mp = d / "stats" / "00090000000000F1" / "0000000E.txt";
  std::string cut;
  for (int i = 0; i < 10; ++i) cut += "k" + std::to_string(i) + "=" + std::string(7996, char('a' + i)) + "\n";
  Spit(mp, cut);
  CHECK(cut.size() == 10 * 8000u && cut[65535] != '\n' && cut.rfind('\n', 65535) == 63999u);  // precondition: mid-line
  m = StatsMiss::kUnreadable;
  const std::optional<Record> all = s.ReadStats(kD, 0x0E, &m);
  CHECK(all && all->size() == 10 && m == StatsMiss::kNone);  // control: all 10 keys without the lock
  {
    RangeLock lock(mp, 65536, 1u << 20);
    CHECK(lock.locked);
    const size_t before = lines.Size();
    m = StatsMiss::kNone;
    const std::optional<Record> got = s.ReadStats(kD, 0x0E, &m);
    CHECK(!got);  // NOT a record
    CHECK(m == StatsMiss::kUnreadable);  // NOT kMalformed
    if (got || m != StatsMiss::kUnreadable) std::printf("  P22: mid-line lock read miss %d\n", int(m));
    CHECK(lines.Size() == before + 1 && lines.Count("stats/00090000000000F1/0000000E.txt", "cannot be read") == 1 &&
          lines.Count("stats/00090000000000F1/0000000E.txt", "malformed") == 0);
  }
}

static void Run(const char* name, void (*fn)()) {
  g_sec = name;
  try {
    fn();
  } catch (const std::exception& e) {
    std::printf("  %s threw: %s\n", name, e.what());
    const bool threw = true;
    CHECK(!threw);
  } catch (...) {
    const bool threw = true;
    CHECK(!threw);
  }
}

int main(int argc, char** argv) {
  if (argc != 2 || fs::path(argv[1]).filename() != "rp_meet_stores") {
    std::printf("usage: rp_meet_host_test <folder named rp_meet_stores>\n");
    return 2;
  }
  g_root = fs::path(argv[1]);
  std::error_code ec;
  fs::remove_all(g_root, ec);
  fs::create_directories(g_root, ec);
  CHECK(fs::is_directory(g_root) && List(g_root).empty());
  Run("P1", P1);
  Run("P2", P2);
  Run("P3", P3);
  Run("P4", P4);
  Run("P5", P5);
  Run("P6", P6);
  Run("P7", P7);
  Run("P8", P8);
  Run("P9", P9);
  Run("P10", P10);
  Run("P11", P11);
  Run("P12", P12);
  Run("P13", P13);
  Run("P14", P14);
  Run("P15", P15);
  Run("P16", P16);
  Run("P17", P17);
  Run("P18", P18);
  Run("P19", P19);
  Run("P20", P20);
  Run("P21", P21);
  Run("P22", P22);

  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
