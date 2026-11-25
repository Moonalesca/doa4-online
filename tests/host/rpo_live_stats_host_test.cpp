// Host test for the stats decisions of the DOA ONLINE mode (src/retail/rpo_live.h "Stats through the server"; real
// online plan Task 16a, brief items 5, 6, 9, 10, R124-R130), against the fake server of rpo_fake_server.h on
// 127.0.0.1:0. Built and run by run_rpo_live_stats_test.bat. rp_live.cpp gets only wiring (R98): every decision it
// makes about a stats write or read is one of these calls.
//
// The fake's STATS_WRITE answer here is a hypothesis about the Go server's store.go ApplyWrite (:356-388): a write_id it
// applied before answers 1; a write naming another xuid than the signed-in player's answers 2 (store.go:363-365); any
// other write answers 0. It does not check the props (Go refuses bad types, wrap-around, more than 64 props: 2) and
// keeps no values.
//
// Temp folders live under %TEMP%\doa4_rpo_live_stats_test_<pid>\ and are removed at the end.

#include "rpo_fake_server.h"

#include "../../src/retail/rp_switch.h"
#include "../../src/retail/rpo_live.h"
#include "../../src/retail/rpo_stats.h"
#include "../../src/retail/rpo_unsent.h"

#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

#include <process.h>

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
namespace live = doa4::rpo::live;
namespace wire = doa4::rpo::wire;
namespace rs = doa4::rpo::stats;
using doa4::rp::Switch;
using doa4::rpo::Client;
using doa4::rpo::Unsent;
using doa4::rpo::fake::FakeServer;
using doa4::rpo::fake::Received;
using doa4::rpo::fake::Reply;
using Record = doa4::rp::meet::Record;
using Env = std::map<std::string, std::string>;
using Clock = std::chrono::steady_clock;
using Bytes = std::vector<uint8_t>;

namespace {

constexpr uint32_t kNumber = 0x010203;  // the fake's default WELCOME number
constexpr uint64_t kOwn = 0x0009000000000000ull + kNumber;
constexpr uint64_t kOther = kOwn + 1;

Switch Parsed(const Env& env) {
  return doa4::rp::Parse([&env](const char* name) -> std::string {
    const auto it = env.find(name);
    return it == env.end() ? std::string() : it->second;
  });
}

std::string Hex(const doa4::rpo::crypto::Key32& k) {
  static const char kHex[] = "0123456789abcdef";
  std::string s;
  for (uint8_t b : k) {
    s += kHex[b >> 4];
    s += kHex[b & 15];
  }
  return s;
}

Env OnlineEnv(uint16_t port, const doa4::rpo::crypto::Key32& key) {
  return {{"DOA4_RP", "online"}, {"DOA4_RPO_SERVER", "127.0.0.1:" + std::to_string(port)}, {"DOA4_RPO_KEY", Hex(key)}};
}

Bytes ReadAll(const fs::path& p) {
  std::ifstream in(p, std::ios::binary);
  return Bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

uintmax_t SizeOf(const fs::path& p) {
  std::error_code ec;
  const uintmax_t n = fs::file_size(p, ec);
  return ec ? uintmax_t(-1) : n;
}

bool WaitUntil(const std::function<bool()>& cond, int bound_ms) {
  const Clock::time_point end = Clock::now() + std::chrono::milliseconds(bound_ms);
  while (Clock::now() < end) {
    if (cond()) return true;
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
  }
  return cond();
}

struct Lines {
  std::mutex mu;
  std::vector<std::string> lines;
  doa4::rpo::Log Sink() {
    return [this](const std::string& l) {
      std::lock_guard<std::mutex> lock(mu);
      lines.push_back(l);
    };
  }
  bool Holds(const std::string& part) {
    std::lock_guard<std::mutex> lock(mu);
    for (const auto& l : lines)
      if (l.find(part) != std::string::npos) return true;
    return false;
  }
  size_t Count(const std::string& part) {
    std::lock_guard<std::mutex> lock(mu);
    size_t n = 0;
    for (const auto& l : lines) n += l.find(part) != std::string::npos;
    return n;
  }
};

FakeServer::Options Opts() {
  FakeServer::Options o;
  for (int i = 0; i < 32; ++i) o.server_seed[i] = uint8_t(0xA0 + i);
  wire::View v;  // view 0x0F, Grade Points p20000018 = 9600 (calls.md 6b), as the server would hold it
  v.view_id = 0x0F;
  wire::Prop p;
  p.prop_id = 0x2018;
  p.type = 2;
  p.raw = {0x80, 0x25, 0, 0, 0, 0, 0, 0};
  v.props.push_back(p);
  o.views.push_back(v);
  return o;
}

// The Go store's decided answers to STATS_WRITE (see the header); every other request as the fake's default.
// close_first: the first write is applied and then the connection is closed before its ACK leaves.
struct GoLikeStats {
  std::mutex mu;
  std::set<std::array<uint8_t, 16>> applied;
  bool close_first = false;
  int closes = 0;
  FakeServer::Handler Handler() {
    return [this](const Received& r) -> std::vector<Reply> {
      if (r.type != wire::kTypeStatsWrite) return FakeServer::DefaultReply(r);
      const std::optional<wire::StatsWrite> w = wire::DecodeStatsWrite(r.body);
      if (!w) return {{0, {}}};  // Go closes on a malformed body
      std::lock_guard<std::mutex> l(mu);
      if (w->xuid != kOwn) return {{wire::kTypeAck, wire::Encode(wire::Ack{r.seq, 2})}};
      if (applied.count(w->write_id)) return {{wire::kTypeAck, wire::Encode(wire::Ack{r.seq, 1})}};
      applied.insert(w->write_id);
      if (close_first && closes == 0) {
        ++closes;
        return {{0, {}}};  // applied, then the connection is gone before the ACK
      }
      return {{wire::kTypeAck, wire::Encode(wire::Ack{r.seq, 0})}};
    };
  }
};

std::vector<wire::StatsWrite> WritesSeen(const FakeServer& f) {
  std::vector<wire::StatsWrite> out;
  for (const Received& r : f.received_of(wire::kTypeStatsWrite)) {
    if (auto w = wire::DecodeStatsWrite(r.body)) out.push_back(*w);
  }
  return out;
}

const wire::Prop* PropOf(const wire::StatsWrite& w, uint32_t view, uint16_t id) {
  for (const wire::View& v : w.views) {
    if (v.view_id != view) continue;
    for (const wire::Prop& p : v.props)
      if (p.prop_id == id) return &p;
  }
  return nullptr;
}

std::string Get(const std::optional<Record>& r, const std::string& key) {
  if (!r) return "<no row>";
  const auto it = r->find(key);
  return it == r->end() ? "<no key>" : it->second;
}

int g_stops = 0;
// T1.7: outside the one block that expects a stop, a stop is a counted failure, never the code's debug assert.
int g_unexpected_stops = 0;
void DefaultStops() {
  rs::detail::SetStopHookForTest([](const std::string& what) {
    ++g_unexpected_stops;
    std::printf("FAIL unexpected stop: %s\n", what.c_str());
    std::fflush(stdout);
  });
}

// ---- groups ----

// Before any start: no row for anything, nothing counted (the production initialisers, #0850).
void BeforeStart() {
  CHECK(!live::StatsRead(kOwn, 0x0F).has_value());
  const live::StatsCounters c = live::StatsCount();
  CHECK(c.queued == 0 && c.other_xuid == 0 && c.offline_not_sent == 0 && c.client_ended == 0 && c.other_reads == 0);
  CHECK(live::UnsentFile(fs::path("ud")) == fs::path("ud") / "online" / "unsent_stats.bin");
}

// Design 7.4 / 7.7, items 5, 9, 10: an online start answers own reads from the WELCOME's views (seeded before
// AtPostSetup returns), another player's read is "no row" with one line naming the asked xuid; an own write goes to
// the server (one STATS_WRITE per game write, own xuid, op from the table) and the file is empty after its ACK.
// Wrong versions: views not seeded (or seeded after the start returned), a read of any xuid answered from own rows, the
// write sent under another xuid, the in-memory row not updated, a record left in the file after ACK 0.
void OnlineReadsAndWrites(const fs::path& root) {
  const fs::path ud = root / "online1";
  FakeServer fake(Opts());
  GoLikeStats go;
  fake.set_handler(go.Handler());
  CHECK(fake.Start());
  Lines log;
  const live::StartReport rep = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink());
  CHECK(rep.start == live::Start::kOnline);
  CHECK(live::Xuid() == kOwn);
  CHECK(Get(live::StatsRead(kOwn, 0x0F), "p20000018") == "0000000000002580");
  CHECK(!live::StatsRead(kOwn, 0x0D).has_value());
  CHECK(!live::StatsRead(kOther, 0x0F).has_value());
  CHECK(log.Holds("stats: read of another player (xuid 0009000000010204): no row"));
  CHECK(live::StatsCount().other_reads == 1);

  const live::WriteOutcome a = live::StatsWrite(kOwn, {{0x0F, {{"p20000018", "00000000000026ac"}}},
                                                      {0x0D, {{"p20000015", "0000000000000001"}}}});
  CHECK(a.fate == live::WriteFate::kQueued);
  CHECK(a.reason.empty());
  CHECK(Get(live::StatsRead(kOwn, 0x0F), "p20000018") == "00000000000026ac");
  CHECK(Get(live::StatsRead(kOwn, 0x0D), "p20000015") == "0000000000000001");
  CHECK(WaitUntil([&] { return WritesSeen(fake).size() == 1; }, 3000));
  const std::vector<wire::StatsWrite> seen = WritesSeen(fake);
  CHECK(seen.size() == 1);
  if (seen.size() == 1) {
    CHECK(seen[0].xuid == kOwn);
    CHECK(seen[0].views.size() == 2);
    const wire::Prop* gp = PropOf(seen[0], 0x0F, 0x2018);  // 0x0F 0x20000018 last (rp_stats.h:237): a set
    CHECK(gp && gp->op == 0 && gp->type == 2 && gp->raw == (std::array<uint8_t, 8>{0xac, 0x26, 0, 0, 0, 0, 0, 0}));
    const wire::Prop* bp = PropOf(seen[0], 0x0D, 0x2015);  // 0x0D 0x20000015 sum (rp_stats.h:235)
    CHECK(bp && bp->op == 1);
  }
  CHECK(WaitUntil([&] { return SizeOf(live::UnsentFile(ud)) == 0; }, 3000));
  CHECK(live::StatsCount().queued == 1);
  CHECK(log.Count("stats: write queued") == 1);
  CHECK(!log.Holds("stored"));  // R127: no line says stored

  // a second sum: a new write_id, the row summed in memory
  CHECK(live::StatsWrite(kOwn, {{0x0D, {{"p20000015", "0000000000000001"}}}}).fate == live::WriteFate::kQueued);
  CHECK(Get(live::StatsRead(kOwn, 0x0D), "p20000015") == "0000000000000002");
  CHECK(WaitUntil([&] { return WritesSeen(fake).size() == 2; }, 3000));
  const std::vector<wire::StatsWrite> two = WritesSeen(fake);
  CHECK(two.size() == 2 && two[0].write_id != two[1].write_id);

  // settled item 6: another xuid is a stop (debug) and dropped, counted and logged (release); nothing changes
  g_stops = 0;
  rs::detail::SetStopHookForTest([](const std::string&) { ++g_stops; });
  const live::WriteOutcome o = live::StatsWrite(kOther, {{0x0D, {{"p20000015", "0000000000000005"}}}});
  DefaultStops();
  CHECK(o.fate == live::WriteFate::kOtherXuid);
  CHECK(!o.reason.empty());
  CHECK(g_stops == 1);
  CHECK(live::StatsCount().other_xuid == 1);
  CHECK(log.Holds("stats: write dropped: it names another player (xuid 0009000000010204)"));
  CHECK(Get(live::StatsRead(kOwn, 0x0D), "p20000015") == "0000000000000002");
  std::this_thread::sleep_for(std::chrono::milliseconds(300));
  CHECK(WritesSeen(fake).size() == 2);
  live::ResetForTest();
}

// Plan Step 1 "Resend": the fake applies a write and the connection dies before its ACK leaves; after the reconnect the
// same write_id arrives again, the fake answers 1 and the file is then empty. Wrong versions: a new write_id on the
// resend (the server would apply it twice), the record dropped at the loss, the record kept after ACK 1.
void ResendAfterLoss(const fs::path& root) {
  const fs::path ud = root / "resend";
  FakeServer fake(Opts());
  GoLikeStats go;
  go.close_first = true;
  fake.set_handler(go.Handler());
  CHECK(fake.Start());
  Lines log;
  live::SetReconnectForTest(std::array<uint32_t, 4>{100, 100, 100, 100});
  CHECK(live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink()).start ==
        live::Start::kOnline);
  CHECK(live::StatsWrite(kOwn, {{0x0D, {{"p20000012", "0000000000000001"}}}}).fate == live::WriteFate::kQueued);
  CHECK(WaitUntil([&] { return WritesSeen(fake).size() >= 2; }, 5000));
  const std::vector<Received> got = fake.received_of(wire::kTypeStatsWrite);
  CHECK(got.size() == 2);
  if (got.size() == 2) {
    CHECK(got[0].conn == 1 && got[1].conn == 2);
    CHECK(got[0].body == got[1].body);  // the same write_id and the same props
  }
  CHECK(WaitUntil([&] { return SizeOf(live::UnsentFile(ud)) == 0; }, 3000));
  const Client* c = live::ProcessClient();
  CHECK(c && c->counters().stats_resent == 1 && c->counters().stats_acked == 1);
  live::ResetForTest();
  live::SetReconnectForTest(std::nullopt);
}

// Design 7.7 "retries until acked, across restarts": a previous run's record goes first at the first sign-in, before the
// game's own new write. Wrong versions: Load after Start (the record would be missed or raced), the new write first.
void PreviousRunFirst(const fs::path& root) {
  const fs::path ud = root / "previous";
  wire::StatsWrite old;
  old.write_id.fill(0x5A);
  old.xuid = kOwn;
  wire::View v;
  v.view_id = 0x0D;
  wire::Prop p;
  p.prop_id = 0x2012;
  p.op = 1;
  p.type = 2;
  p.raw[0] = 1;
  v.props.push_back(p);
  old.views.push_back(v);
  const Bytes old_body = wire::Encode(old);
  {
    std::error_code ec;
    fs::create_directories(ud / "online", ec);
    Unsent u(live::UnsentFile(ud));
    u.Load();
    CHECK(u.Append(old_body));
  }
  FakeServer fake(Opts());
  GoLikeStats go;
  fake.set_handler(go.Handler());
  CHECK(fake.Start());
  Lines log;
  CHECK(live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink()).start ==
        live::Start::kOnline);
  CHECK(live::StatsWrite(kOwn, {{0x0D, {{"p20000012", "0000000000000001"}}}}).fate == live::WriteFate::kQueued);
  CHECK(WaitUntil([&] { return WritesSeen(fake).size() >= 2; }, 3000));
  const std::vector<Received> got = fake.received_of(wire::kTypeStatsWrite);
  CHECK(got.size() == 2);
  if (got.size() == 2) {
    CHECK(got[0].body == old_body);
    CHECK(got[1].body != old_body);
  }
  CHECK(WaitUntil([&] { return SizeOf(live::UnsentFile(ud)) == 0; }, 3000));
  CHECK(log.Holds("stats: 1 unsent write(s) from an earlier run"));
  live::ResetForTest();
}

// Design 7.4 + item 10(a): an offline start answers the start-up reads "no row"; its writes are applied to the rows
// only, never queued; a previous run's records stay in the file for a later online start. Wrong versions: an offline
// write queued (it would be sent at the next start with the offline rows' sums), the file emptied.
void OfflineStart(const fs::path& root) {
  const fs::path ud = root / "offline";
  Bytes old_body;
  {
    wire::StatsWrite old;
    old.write_id.fill(0x6B);
    old.xuid = kOwn;
    old_body = wire::Encode(old);
    std::error_code ec;
    fs::create_directories(ud / "online", ec);
    Unsent u(live::UnsentFile(ud));
    u.Load();
    CHECK(u.Append(old_body));
  }
  const Bytes before = ReadAll(live::UnsentFile(ud));
  Lines log;
  const live::StartReport rep = live::AtPostSetup(Parsed({{"DOA4_RP", "online"}}), ud, log.Sink());  // no host
  CHECK(rep.start == live::Start::kOffline);
  const uint64_t own = live::Xuid();
  CHECK(!live::StatsRead(own, 0x0F).has_value());
  CHECK(!live::StatsRead(own, 0x0D).has_value());
  const live::WriteOutcome w = live::StatsWrite(own, {{0x0D, {{"p20000012", "0000000000000001"}}}});
  CHECK(w.fate == live::WriteFate::kOfflineStart);
  CHECK(w.reason == "offline start");
  CHECK(Get(live::StatsRead(own, 0x0D), "p20000012") == "0000000000000001");
  CHECK(live::StatsCount().offline_not_sent == 1);
  CHECK(live::StatsCount().queued == 0);
  CHECK(log.Holds("stats: write not sent (offline start)"));
  CHECK(ReadAll(live::UnsentFile(ud)) == before);
  live::ResetForTest();
  CHECK(ReadAll(live::UnsentFile(ud)) == before);
}

// Item 10(a): QueueStatsWrite false (the client thread ended: REPLACED) -> applied, counted, "not kept (client ended)".
void ClientEnded(const fs::path& root) {
  const fs::path ud = root / "ended";
  FakeServer fake(Opts());
  CHECK(fake.Start());
  Lines log;
  CHECK(live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink()).start ==
        live::Start::kOnline);
  fake.Replace();
  const Client* c = live::ProcessClient();
  CHECK(c != nullptr);
  CHECK(WaitUntil([&] { return c && !c->ThreadRunning(); }, 3000));
  const live::WriteOutcome w = live::StatsWrite(kOwn, {{0x0D, {{"p20000012", "0000000000000003"}}}});
  CHECK(w.fate == live::WriteFate::kClientEnded);
  CHECK(w.reason == "client ended");
  CHECK(Get(live::StatsRead(kOwn, 0x0D), "p20000012") == "0000000000000003");
  CHECK(live::StatsCount().client_ended == 1);
  CHECK(log.Holds("stats: write not kept (client ended)"));
  CHECK(fake.count_type(wire::kTypeStatsWrite) == 0);
  live::ResetForTest();
}

}  // namespace

int main() {
  DefaultStops();
  BeforeStart();  // first, before any reset (#0850)
  live::SetCarrierPortForTest(0);  // online starts' carriers take any free port, never 7240
  std::error_code ec;
  const fs::path root = fs::temp_directory_path(ec) / ("doa4_rpo_live_stats_test_" + std::to_string(_getpid()));
  fs::remove_all(root, ec);
  fs::create_directories(root, ec);
  OnlineReadsAndWrites(root);
  ResendAfterLoss(root);
  PreviousRunFirst(root);
  OfflineStart(root);
  ClientEnded(root);
  live::ResetForTest();
  CHECK(g_unexpected_stops == 0);
  fs::remove_all(root, ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
