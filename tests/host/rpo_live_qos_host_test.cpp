// Host test for the QoS answers under online (src/retail/rpo_live.h "QoS under online", rpo_live.cpp; real online plan
// Task 15, rulings R110-R117): PingFor's order (measured, then the server sum, then the fixed 150) and its log line,
// QosDataFor's order (hosted, the joined copy, the latest ROOM_LIST), HostedSid and KeepHostedQos (the listen), and the
// heartbeat that carries the kept data (at once after a changed datum, the cadence from it). Against the fake server
// (rpo_fake_server.h, 127.0.0.1 port 0 only) with the real client and carrier of an online start, an injected clock
// (SetClockForTest) and, for the precedence rows, the carrier's two values through SetPingsForTest (R115); one scenario
// runs the default path with the real carrier's server round trip (the fake's PONG). Built and run by
// run_rpo_live_qos_test.bat.
//
// Part 1: the process's values BEFORE any start, with no seam (#0850). Part 2: the scenarios, each its own fake and
// online start, reset at its end. Expected values are written out here (player numbers, ms, bytes), never through
// rpo_live; the heartbeats' bodies are read through rpo::wire's decoder of what the fake received.
//
// Fixtures chosen against the likeliest wrong versions (#0759, #0819): every precedence row sets the LOWER source to a
// value that would give an answer while the higher one decides (a member median 48 beside a listing with host_rtt_ms 45
// and own 30; a listing with 45 and NO own RTT; host_rtt_ms 0 with own 30; 65535 with own 30); the member medians are
// keyed by number, with another number's median present; an unknown XNADDR and our own number are asked while the seam
// answers 48 for EVERY number; the joined copy and the later ROOM_LIST name the same sid with different host_rtt_ms and
// data; the hosted sid is also listed by a search with other data.
//
// Temp folders live under %TEMP%\doa4_rpo_live_qos_test_<pid>\ and are removed at the end (only what this test made).

#include "rpo_fake_server.h"

#include "../../src/retail/rp_session.h"
#include "../../src/retail/rpo_addr.h"
#include "../../src/retail/rpo_costume_gate.h"  // Task 21 (R256): a made-up captured table before the starts
#include "../../src/retail/rpo_live.h"

#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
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
namespace session = doa4::rp::session;
using doa4::rp::Switch;
using doa4::rpo::fake::FakeServer;
using Env = std::map<std::string, std::string>;
using Clock = std::chrono::steady_clock;
using Bytes = std::vector<uint8_t>;
using Source = live::PingAnswer::Source;

static Switch Parsed(const Env& env) {
  return doa4::rp::Parse([&env](const char* name) -> std::string {
    const auto it = env.find(name);
    return it == env.end() ? std::string() : it->second;
  });
}
static std::string Hex(const doa4::rpo::crypto::Key32& k) {
  static const char kHex[] = "0123456789abcdef";
  std::string s;
  for (uint8_t b : k) {
    s += kHex[b >> 4];
    s += kHex[b & 15];
  }
  return s;
}
static Env OnlineEnv(uint16_t port, const doa4::rpo::crypto::Key32& key) {
  return {{"DOA4_RP", "online"}, {"DOA4_RPO_SERVER", "127.0.0.1:" + std::to_string(port)}, {"DOA4_RPO_KEY", Hex(key)}};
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
  std::vector<std::string> Take() {
    std::lock_guard<std::mutex> lock(mu);
    std::vector<std::string> out;
    out.swap(lines);
    return out;
  }
};

static bool WaitUntil(const std::function<bool()>& cond, int bound_ms) {
  if (bound_ms > 2000) bound_ms = 2000;
  const Clock::time_point end = Clock::now() + std::chrono::milliseconds(bound_ms);
  while (Clock::now() < end) {
    if (cond()) return true;
    std::this_thread::sleep_for(std::chrono::milliseconds(3));
  }
  return cond();
}
static void QuietMs(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms > 150 ? 150 : ms)); }

static std::atomic<uint32_t> g_now{0};
static void At(uint32_t t) { g_now = t; }
static void Frame(uint32_t t) {
  g_now = t;
  live::OnFrame(t);
}

static Lines g_log;
static fs::path g_ud;

static bool StartOnline(FakeServer& fake) {
  live::ResetForTest();
  g_log.Take();
  const live::StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), g_ud, g_log.Sink());
  return r.start == live::Start::kOnline && live::CarrierRunning();
}

static constexpr uint32_t kSelf = 0x010203;  // the fake's WELCOME number (66051)
static constexpr uint32_t kHost = 0x0A0B0C;  // 658188
static constexpr uint32_t kOther = 0x0A0B0D;  // 658189
static constexpr uint64_t kSidA = 0x8000000000000011ull;
static constexpr uint64_t kSidB = 0x8000000000000022ull;

static session::CreateRequest HostCreate() {
  session::CreateRequest c;
  c.flags = 0x1;
  c.public_slots = 2;
  c.private_slots = 1;
  return c;
}
static session::CreateRequest JoinCreate() {
  session::CreateRequest c;
  c.flags = 0x0;
  c.public_slots = 2;
  return c;
}
static session::Settings SomeSettings() {
  session::Settings s;
  s.contexts[3] = 2;
  return s;
}
static wire::RoomEntry Entry(uint64_t sid, uint32_t host, uint16_t rtt, Bytes qos) {
  wire::RoomEntry e;
  e.sid = live::SidBytes(sid);
  e.host_number = host;
  e.filled = 1;
  e.total = 2;
  e.host_rtt_ms = rtt;
  e.record = wire::EncodeRecord(session::SessionRecord(int(host), HostCreate(), 9, SomeSettings()));
  e.qos = std::move(qos);
  return e;
}
static std::array<uint8_t, 36> Xn(uint32_t n) { return doa4::rpo::XnAddrOf(n); }

// The seam's values (R115): member medians by number (or one value for every number), and own server RTT.
struct Pings {
  std::mutex mu;
  std::map<uint32_t, uint32_t> member;
  std::optional<uint32_t> every;  // a median for EVERY number
  std::optional<uint32_t> own;
  void Set(std::map<uint32_t, uint32_t> m, std::optional<uint32_t> o, std::optional<uint32_t> e = std::nullopt) {
    std::lock_guard<std::mutex> l(mu);
    member = std::move(m);
    own = o;
    every = e;
  }
};
static Pings g_p;
static void InstallSeam() {
  live::SetPingsForTest(
      [](uint32_t n) -> std::optional<uint32_t> {
        std::lock_guard<std::mutex> l(g_p.mu);
        if (g_p.every) return g_p.every;
        const auto it = g_p.member.find(n);
        return it == g_p.member.end() ? std::nullopt : std::optional<uint32_t>(it->second);
      },
      []() -> std::optional<uint32_t> {
        std::lock_guard<std::mutex> l(g_p.mu);
        return g_p.own;
      });
}

// One PingFor: the answer, and the one rpo.log line it wrote must be `line` exactly.
static bool PingIs(std::span<const uint8_t, 36> xn, uint32_t ms, Source source, const std::string& line) {
  g_log.Take();
  const live::PingAnswer a = live::PingFor(xn);
  const std::vector<std::string> got = g_log.Take();
  const bool ok = a.ms == ms && a.source == source && got.size() == 1 && got[0] == line;
  if (!ok) {
    std::printf("  PingFor gave %u %d; lines %zu: %s (want %s)\n", a.ms, int(a.source), got.size(),
                got.empty() ? "-" : got[0].c_str(), line.c_str());
  }
  return ok;
}

// A fake whose ROOM_SEARCH answer is `rooms` (set through Search); every other request its default (or scripted) answer
// while the handler is off.
struct Lister {
  std::mutex mu;
  std::vector<wire::RoomEntry> rooms;
  void On(FakeServer& fake) {
    fake.set_handler([this](const doa4::rpo::fake::Received& r) -> std::vector<doa4::rpo::fake::Reply> {
      if (r.type != wire::kTypeRoomSearch) return FakeServer::DefaultReply(r);
      std::lock_guard<std::mutex> l(mu);
      return {{wire::kTypeRoomList, wire::Encode(wire::RoomList{r.seq, rooms})}};
    });
  }
  bool Search(const std::vector<wire::RoomEntry>& list) {
    {
      std::lock_guard<std::mutex> l(mu);
      rooms = list;
    }
    At(g_now + 10);
    const uint32_t t = live::BeginSearch();
    if (t == 0 || !WaitUntil([&] { return live::Ready(t); }, 500)) return false;
    uint32_t code = 99;
    const auto got = live::FinishSearch(t, &code);
    return code == 0 && got.size() == list.size();
  }
};

static bool Join(uint64_t sid) {
  At(g_now + 10);
  const live::CreateCall j = live::BeginGameCreate(JoinCreate(), sid, SomeSettings(), 0, 0);
  if (j.ticket == 0 || !WaitUntil([&] { return live::Ready(j.ticket); }, 500)) return false;
  return live::FinishGameCreate(j.ticket) == 0 && live::CurrentSid() == sid && !live::Hosting();
}

// ---- part 1: before any start, with no seam ----
static void InitialValues() {
  CHECK(live::PingFor(Xn(kHost)) == (live::PingAnswer{150, Source::kFixed}));
  CHECK(!live::QosDataFor(kSidA).has_value() && !live::HostedSid().has_value());
  CHECK(!live::KeepHostedQos(kSidA, Bytes{1, 2, 3}));
  CHECK(live::kFixedPingMs == 150 && live::kMaxPingMs == 65535);
  CHECK(std::string(live::SourceText(Source::kMeasured)) == "measured" &&
        std::string(live::SourceText(Source::kRecent)) == "recent" &&
        std::string(live::SourceText(Source::kServerSum)) == "sum" &&
        std::string(live::SourceText(Source::kFixed)) == "fixed");
}

// ---- part 2: the scenarios ----

// PingFor's order and its line (R112, R116), every row with the lower source set to a value that would answer.
static void PingPrecedence() {
  FakeServer fake({});
  CHECK(fake.Start());
  Lister lister;
  lister.On(fake);
  CHECK(StartOnline(fake));
  InstallSeam();
  At(1000);
  CHECK(lister.Search({Entry(kSidA, kHost, 45, {0xA1})}));
  // (a) measured beats the sum: a median 48 beside a listing with 45 and own 30 (the sum would be 75)
  g_p.Set({{kHost, 48}}, 30);
  CHECK(PingIs(Xn(kHost), 48, Source::kMeasured, "qos: ping 658188 48 measured"));
  // the median is the asked number's: another number's 48 does not answer for kHost
  g_p.Set({{kOther, 48}}, 30);
  CHECK(PingIs(Xn(kHost), 75, Source::kServerSum, "qos: ping 658188 75 sum"));
  // a member with a median and no listing at all: measured
  CHECK(PingIs(Xn(kOther), 48, Source::kMeasured, "qos: ping 658189 48 measured"));
  // (b) the sum needs own RTT: a listing with 45 and NO own RTT gives the fixed 150
  g_p.Set({}, std::nullopt);
  CHECK(PingIs(Xn(kHost), 150, Source::kFixed, "qos: ping 658188 150 fixed no-own-rtt"));
  // own RTT 0 is a value: 0 + 45
  g_p.Set({}, 0);
  CHECK(PingIs(Xn(kHost), 45, Source::kServerSum, "qos: ping 658188 45 sum"));
  // a listing of ANOTHER host with 45 and own 30: no listing names kHost: fixed
  g_p.Set({}, 30);
  CHECK(lister.Search({Entry(kSidA, kOther, 45, {0xA1})}));
  CHECK(PingIs(Xn(kHost), 150, Source::kFixed, "qos: ping 658188 150 fixed not-listed"));
  CHECK(PingIs(Xn(kOther), 75, Source::kServerSum, "qos: ping 658189 75 sum"));
  // host_rtt_ms 0 (the host never reported, R21) with own 30: none, never 0 ms: fixed
  CHECK(lister.Search({Entry(kSidA, kHost, 0, {0xA1})}));
  CHECK(PingIs(Xn(kHost), 150, Source::kFixed, "qos: ping 658188 150 fixed host-rtt-0"));
  // the reasons' order (F4): with own RTT missing too, host-rtt-0 is named before no-own-rtt, and not-listed before both
  g_p.Set({}, std::nullopt);
  CHECK(PingIs(Xn(kHost), 150, Source::kFixed, "qos: ping 658188 150 fixed host-rtt-0"));
  CHECK(PingIs(Xn(kOther), 150, Source::kFixed, "qos: ping 658189 150 fixed not-listed"));
  g_p.Set({}, 30);
  // host_rtt_ms 65535 with own 30: the sum saturates at 65535
  CHECK(lister.Search({Entry(kSidA, kHost, 65535, {0xA1})}));
  CHECK(PingIs(Xn(kHost), 65535, Source::kServerSum, "qos: ping 658188 65535 sum"));
  // a measured median above 65535 is capped too
  g_p.Set({{kHost, 70000}}, 30);
  CHECK(PingIs(Xn(kHost), 65535, Source::kMeasured, "qos: ping 658188 65535 measured"));
  // an XNADDR that is no player's (all zeros; kHost's with one byte changed), while the seam answers 48 for EVERY number
  g_p.Set({}, 30, 48);
  CHECK(PingIs(std::array<uint8_t, 36>{}, 150, Source::kFixed, "qos: ping ? 150 fixed unknown"));
  std::array<uint8_t, 36> one_off = Xn(kHost);  // ("near" is a Windows macro)
  one_off[8] ^= 0x01;                            // the port's high byte
  CHECK(PingIs(one_off, 150, Source::kFixed, "qos: ping ? 150 fixed unknown"));
  // our own number, with 48 for every number and a listing naming it
  CHECK(lister.Search({Entry(kSidB, kSelf, 45, {0xB1})}));
  CHECK(PingIs(Xn(kSelf), 150, Source::kFixed, "qos: ping 66051 150 fixed self"));
  CHECK(PingIs(Xn(kHost), 48, Source::kMeasured, "qos: ping 658188 48 measured"));  // the same seam answers others
  live::SetPingsForTest({}, {});
  live::ResetForTest();
}

// QosDataFor's order for a member (R110): the joined copy beats a later ROOM_LIST of the same sid, survives a later
// search that drops the sid, and ends with the room; PingFor reads the joined copy first.
static void JoinedCopy() {
  FakeServer fake({});
  CHECK(fake.Start());
  Lister lister;
  lister.On(fake);
  CHECK(StartOnline(fake));
  InstallSeam();
  g_p.Set({}, 30);
  At(2000);
  CHECK(lister.Search({Entry(kSidA, kHost, 45, {0xA1, 0xA2}), Entry(kSidB, kOther, 41, {0xB1})}));
  CHECK(live::QosDataFor(kSidA) == std::optional<Bytes>(Bytes{0xA1, 0xA2}));  // (c) before the join
  CHECK(Join(kSidA));
  CHECK(!live::HostedSid().has_value() && !live::KeepHostedQos(kSidA, Bytes{0x01}));  // a member keeps nothing (I2)
  CHECK(live::QosDataFor(kSidA) == std::optional<Bytes>(Bytes{0xA1, 0xA2}));
  // a later search names the joined sid with other data and another host_rtt_ms: the copy at the join answers
  CHECK(lister.Search({Entry(kSidA, kHost, 20, {0xC1}), Entry(kSidB, kOther, 41, {0xB1})}));
  CHECK(live::QosDataFor(kSidA) == std::optional<Bytes>(Bytes{0xA1, 0xA2}));
  CHECK(PingIs(Xn(kHost), 75, Source::kServerSum, "qos: ping 658188 75 sum"));  // 30 + the copy's 45, not 20
  // F2 (R119): the copy answers for ITS host only: kOther is named by the later list (kSidB, 41): 30 + 41, not the
  // copy's 45
  CHECK(PingIs(Xn(kOther), 71, Source::kServerSum, "qos: ping 658189 71 sum"));
  CHECK(live::QosDataFor(kSidB) == std::optional<Bytes>(Bytes{0xB1}));  // (c) for a sid not the current one
  // a later search that drops every room: the copy stays
  CHECK(lister.Search({}));
  CHECK(live::LastRoomList().empty());
  CHECK(live::QosDataFor(kSidA) == std::optional<Bytes>(Bytes{0xA1, 0xA2}));
  CHECK(PingIs(Xn(kHost), 75, Source::kServerSum, "qos: ping 658188 75 sum"));
  CHECK(!live::QosDataFor(kSidB).has_value());  // (d)
  // the room ends (the joiner's delete): the copy goes with it
  live::Report(wire::kTypeRoomDelete, kSidA);
  CHECK(live::CurrentSid() == 0);
  CHECK(!live::QosDataFor(kSidA).has_value());
  CHECK(PingIs(Xn(kHost), 150, Source::kFixed, "qos: ping 658188 150 fixed not-listed"));
  // a join with no listing of its sid: no copy; a later ROOM_LIST of it then answers (c); an empty qos is none
  CHECK(Join(kSidB));
  CHECK(!live::QosDataFor(kSidB).has_value());
  CHECK(lister.Search({Entry(kSidB, kOther, 41, {0xB2})}));
  CHECK(live::QosDataFor(kSidB) == std::optional<Bytes>(Bytes{0xB2}));
  CHECK(lister.Search({Entry(kSidB, kOther, 41, {})}));
  CHECK(!live::QosDataFor(kSidB).has_value());
  live::SetPingsForTest({}, {});
  live::ResetForTest();
}

// The listen while hosting (R111): HostedSid, KeepHostedQos, QosDataFor (a), and the heartbeat that carries the data.
static void HostedData() {
  FakeServer fake({});
  CHECK(fake.Start());
  fake.HoldReplies(wire::kTypeRoomCreated);
  CHECK(StartOnline(fake));
  CHECK(!live::HostedSid().has_value());
  At(10000);
  const live::CreateCall call = live::BeginGameCreate(HostCreate(), std::nullopt, SomeSettings(), 0x0123, 0x88);
  CHECK(call.ticket != 0 && call.host);
  const Bytes d1 = {0xD1, 0xD2, 0xD3};
  // the create is held: not hosted yet; a listen now keeps nothing
  CHECK(WaitUntil([&] { return fake.held_count(wire::kTypeRoomCreated) == 1; }, 500));
  CHECK(live::CurrentSid() == call.sid && !live::HostedSid().has_value());
  CHECK(!live::KeepHostedQos(call.sid, d1));
  fake.ReleaseReplies(wire::kTypeRoomCreated);
  CHECK(WaitUntil([&] { return live::Ready(call.ticket); }, 500));
  At(10500);
  CHECK(live::FinishGameCreate(call.ticket) == 0);
  CHECK(live::HostedSid() == std::optional<uint64_t>(call.sid));
  {  // a search while hosting lists the hosted sid with other data: (a) decides, none while nothing was kept
    Lister lister;
    lister.On(fake);
    CHECK(lister.Search({Entry(call.sid, kSelf, 45, {0xEE})}));
    fake.set_handler({});
  }
  CHECK(!live::QosDataFor(call.sid).has_value());
  // refusals: another sid, no data, more than 4096 bytes; nothing kept
  CHECK(!live::KeepHostedQos(call.sid ^ 1, d1));
  CHECK(!live::KeepHostedQos(call.sid, Bytes{}));
  CHECK(!live::KeepHostedQos(call.sid, Bytes(4097, 0x5A)));
  CHECK(!live::QosDataFor(call.sid).has_value());
  Frame(10520);
  CHECK(live::Counters().heartbeats == 0);  // nothing kept: no heartbeat before +5000
  CHECK(live::KeepHostedQos(call.sid, Bytes(4096, 0x5B)));  // the codec's bound is kept
  CHECK(live::KeepHostedQos(call.sid, d1));
  CHECK(live::QosDataFor(call.sid) == std::optional<Bytes>(d1));
  // the next OnFrame sends the heartbeat at once, carrying d1
  Frame(10600);
  CHECK(live::Counters().heartbeats == 1);
  CHECK(WaitUntil([&] { return fake.received_of(wire::kTypeRoomHeartbeat).size() == 1; }, 500));
  {
    const auto got = fake.received_of(wire::kTypeRoomHeartbeat);
    const auto h = got.empty() ? std::nullopt : wire::DecodeRoomHeartbeat(got[0].body);
    CHECK(h && h->sid == live::SidBytes(call.sid) && h->qos == d1);
  }
  // the cadence counts from it: not at +4999, at +5000; every heartbeat carries the data
  Frame(15599);
  CHECK(live::Counters().heartbeats == 1);
  Frame(15600);
  CHECK(live::Counters().heartbeats == 2);
  CHECK(WaitUntil([&] { return fake.received_of(wire::kTypeRoomHeartbeat).size() == 2; }, 500));
  {
    const auto got = fake.received_of(wire::kTypeRoomHeartbeat);
    const auto h = got.size() < 2 ? std::nullopt : wire::DecodeRoomHeartbeat(got[1].body);
    CHECK(h && h->qos == d1);
  }
  // the same datum again: no heartbeat at once
  CHECK(live::KeepHostedQos(call.sid, d1));
  Frame(15700);
  CHECK(live::Counters().heartbeats == 2);
  // a changed datum: at once again
  const Bytes d2 = {0xD1, 0xD2, 0xD4};
  CHECK(live::KeepHostedQos(call.sid, d2));
  Frame(15800);
  CHECK(live::Counters().heartbeats == 3);
  CHECK(WaitUntil([&] { return fake.received_of(wire::kTypeRoomHeartbeat).size() == 3; }, 500));
  {
    const auto got = fake.received_of(wire::kTypeRoomHeartbeat);
    const auto h = got.size() < 3 ? std::nullopt : wire::DecodeRoomHeartbeat(got[2].body);
    CHECK(h && h->qos == d2);
  }
  Frame(20799);
  CHECK(live::Counters().heartbeats == 3);
  // ACK 3 on the next heartbeat: the re-create carries the kept data
  fake.AckNext(wire::kTypeRoomHeartbeat, 3);
  Frame(20800);
  CHECK(live::Counters().heartbeats == 4);
  CHECK(WaitUntil([&] { Frame(20801); return live::Counters().recreates == 1; }, 500));
  CHECK(WaitUntil([&] { return fake.received_of(wire::kTypeRoomCreate).size() == 2; }, 500));
  {
    const auto got = fake.received_of(wire::kTypeRoomCreate);
    const auto first = got.empty() ? std::nullopt : wire::DecodeRoomCreate(got[0].body);
    const auto again = got.size() < 2 ? std::nullopt : wire::DecodeRoomCreate(got[1].body);
    CHECK(first && first->qos.empty());  // the create itself carried none (the listen comes in its completion)
    CHECK(again && again->sid == live::SidBytes(call.sid) && again->qos == d2);
  }
  // the room ends (the host's delete): not hosted; the kept data is not answered for that sid any more, the latest
  // ROOM_LIST's entry for it is (c)
  live::Report(wire::kTypeRoomDelete, call.sid);
  CHECK(!live::HostedSid().has_value() && !live::KeepHostedQos(call.sid, d1));
  CHECK(live::QosDataFor(call.sid) == std::optional<Bytes>(Bytes{0xEE}));
  // a second hosted room: the at-once rule compares with what THIS room's create carried (none), not with the first
  // room's last heartbeat (d2), so keeping d2 again sends at once
  At(30000);
  const live::CreateCall second = live::BeginGameCreate(HostCreate(), std::nullopt, SomeSettings(), 0x0456, 0x99);
  CHECK(second.ticket != 0 && WaitUntil([&] { return live::Ready(second.ticket); }, 500));
  CHECK(live::FinishGameCreate(second.ticket) == 0 && live::HostedSid() == std::optional<uint64_t>(second.sid));
  CHECK(!live::QosDataFor(second.sid).has_value());  // the first room's data is not this room's
  const uint32_t before = live::Counters().heartbeats;
  CHECK(live::KeepHostedQos(second.sid, d2));
  Frame(30100);
  CHECK(live::Counters().heartbeats == before + 1);
  live::ResetForTest();
}

// The default path (R115, #0850): the real carrier's server round trip from the fake's PONG, a listed host: the sum. Run
// FIRST in main, before any SetPingsForTest call, so it reads the seam's initial state (fix round 1, F3).
static void DefaultPath() {
  FakeServer fake({});
  CHECK(fake.Start());
  Lister lister;
  lister.On(fake);
  CHECK(StartOnline(fake));
  uint32_t t = 100;
  CHECK(WaitUntil([&] { Frame(t += 1); return live::Counters().rtt_reports == 1; }, 2000));  // the carrier has own RTT
  CHECK(lister.Search({Entry(kSidA, kHost, 45, {0xA1})}));
  g_log.Take();
  const live::PingAnswer a = live::PingFor(Xn(kHost));
  const auto lines = g_log.Take();
  CHECK(a.source == Source::kServerSum && a.ms >= 45 && a.ms < 45 + 100);  // loopback: own RTT a few ms
  CHECK(lines.size() == 1 && !lines.empty() && lines[0] == "qos: ping 658188 " + std::to_string(a.ms) + " sum");
  // a number no listing names and no member: fixed (the carrier measures members only)
  CHECK(PingIs(Xn(kOther), 150, Source::kFixed, "qos: ping 658189 150 fixed not-listed"));
  live::ResetForTest();
}

// LivePingFor + recent-peer measured RTT cache across room leave + RTT_REPORT 0-ms clamping.
static void LiveRefreshAndRecentCache() {
  FakeServer fake({});
  CHECK(fake.Start());
  Lister lister;
  lister.On(fake);
  CHECK(StartOnline(fake));
  InstallSeam();
  At(1000);
  CHECK(lister.Search({Entry(kSidA, kHost, 70, {0xA1})}));
  g_p.Set({}, 70);  // before joining: kServerSum = 140 ms (Red)
  CHECK(!live::LivePingFor(kHost).has_value());
  CHECK(PingIs(Xn(kHost), 140, Source::kServerSum, "qos: ping 658188 140 sum"));

  // Join room and push MEMBERS so kHost is a room member; carrier measures 25 ms direct RTT.
  CHECK(Join(kSidA));
  wire::Members m;
  m.sid = live::SidBytes(kSidA);
  m.members.push_back(wire::Member{kHost, 0u, "HOST", 1u, {10, 0, 0, 1}, 7240u});
  m.members.push_back(wire::Member{kSelf, 0u, "SELF", 0u, {10, 0, 0, 2}, 7240u});
  fake.PushMembers(m);
  CHECK(WaitUntil([&] { Frame(1100); return live::CurrentMembers().has_value(); }, 500));

  g_p.Set({{kHost, 25}}, 70);
  CHECK(live::LivePingFor(kHost) == std::optional<uint32_t>(25u));
  CHECK(!live::LivePingFor(kSelf).has_value());  // self is never returned
  Frame(1200);  // snapshots room member RTTs into recent_rtt cache

  // Leave room: live carrier no longer has kHost, so seam clears member ping.
  live::Report(wire::kTypeRoomDelete, kSidA);
  g_p.Set({}, 70);
  CHECK(!live::LivePingFor(kHost).has_value());

  // Re-search within TTL: PingFor returns cached 25 ms recent RTT instead of 140 ms sum!
  At(1200 + 60000);
  CHECK(lister.Search({Entry(kSidA, kHost, 70, {0xA1})}));
  CHECK(PingIs(Xn(kHost), 25, Source::kRecent, "qos: ping 658188 25 recent"));

  // After TTL expires, PingFor falls back cleanly to kServerSum (140 ms).
  At(1200 + live::kRecentPeerRttTtlMs + 1000);
  CHECK(PingIs(Xn(kHost), 140, Source::kServerSum, "qos: ping 658188 140 sum"));

  live::SetPingsForTest({}, {});
  live::ResetForTest();
}

// RTT_REPORT never sends 0 ms (which searchers treat as host-rtt-0 -> 150 ms fixed).
static void RttReportClampsSubMs() {
  FakeServer fake({});
  CHECK(fake.Start());
  CHECK(StartOnline(fake));
  uint32_t t = 5000;
  CHECK(WaitUntil([&] { Frame(t += 1); return !fake.received_of(wire::kTypeRttReport).empty(); }, 500));
  const auto reports = fake.received_of(wire::kTypeRttReport);
  CHECK(!reports.empty());
  if (!reports.empty()) {
    const auto decoded = wire::DecodeRttReport(reports[0].body);
    CHECK(decoded.has_value() && decoded->server_rtt_ms >= 1u);
  }
  live::ResetForTest();
}

int main() {
  InitialValues();
  {  // Task 21 (R256): AtPostSetup refuses an online start without a captured costume table; a made-up one (6 each)
    std::array<uint8_t, 25> table{};
    table.fill(6);
    doa4::rpo::gate::SetRetailMax(doa4::rpo::gate::CaptureRetailMax(table));
  }
  const fs::path root = fs::temp_directory_path() / ("doa4_rpo_live_qos_test_" + std::to_string(_getpid()));
  std::error_code ec;
  fs::create_directories(root, ec);
  g_ud = root / "ud";
  live::SetCarrierPortForTest(0);
  live::SetReconnectForTest(std::array<uint32_t, 4>{50, 50, 50, 50});
  live::SetClockForTest([] { return g_now.load(); });

  DefaultPath();  // first: no SetPingsForTest call before it (F3, #0850)
  PingPrecedence();
  JoinedCopy();
  HostedData();
  LiveRefreshAndRecentCache();
  RttReportClampsSubMs();

  live::SetPingsForTest({}, {});
  live::SetClockForTest({});
  live::ResetForTest();
  fs::remove_all(root, ec);
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
