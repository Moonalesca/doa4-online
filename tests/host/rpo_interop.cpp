// Real online plan Task 13 Step 5: the one hand-run check of the game's C++ side against the Go server outside the wire
// vectors. NOT in the host suite (its runner, run_rpo_interop.bat, is outside run_<name>_test.bat). Needs a running
// d4ro-server (tools/rpo_server.py start --build m1-dev) and its address, port and public key:
//
//   rpo_interop.exe <server IPv4> <port> <server public key, 64 hex digits>
//
// Two clients sign in (two fresh identities in memory: nothing is written), each starts a room carrier (first_port 0:
// any free port, on 127.0.0.1 when the server is a loopback address), both carriers say hello until HELLO_OK; client A
// creates a room, client B joins it by its sid; each takes its MEMBERS and gives it to its carrier; a chan 0 game
// datagram crosses A -> B and B -> A through the server's RELAY; then (Task 16a) A's stats write from the game's encoder
// is sent twice with one write_id (ACK 0, then 1), read back (applied once), and a write naming B gets ACK 2. The last
// line is "interop PASSED" (exit 0) or
// "interop FAILED: <step>" (exit 1). No address is printed.

#include "../../src/retail/rpo_carrier.h"
#include "../../src/retail/rpo_client.h"
#include "../../src/retail/rpo_config.h"
#include "../../src/retail/rpo_crypto.h"
#include "../../src/retail/rpo_identity.h"
#include "../../src/retail/rpo_stats.h"
#include "../../src/retail/rpo_wire.h"

#include <chrono>
#include <optional>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace doa4::rpo;
using Clock = std::chrono::steady_clock;

namespace {

std::mutex g_mu;
Log Prefixed(const std::string& who) {
  return [who](const std::string& line) {
    std::lock_guard<std::mutex> l(g_mu);
    std::printf("  %s: %s\n", who.c_str(), line.c_str());
    std::fflush(stdout);
  };
}

bool Wait(const std::function<bool()>& cond, int bound_ms) {
  const auto end = Clock::now() + std::chrono::milliseconds(bound_ms);
  while (Clock::now() < end) {
    if (cond()) return true;
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
  return cond();
}

int Fail(const std::string& step) {
  std::printf("interop FAILED: %s\n", step.c_str());
  return 1;
}

bool HexKey(const std::string& h, crypto::Key32* out) {
  if (h.size() != 64) return false;
  const auto nib = [](char c) -> int {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
  };
  for (size_t i = 0; i < 32; ++i) {
    const int hi = nib(h[2 * i]), lo = nib(h[2 * i + 1]);
    if (hi < 0 || lo < 0) return false;
    (*out)[i] = uint8_t(hi << 4 | lo);
  }
  return true;
}

// One request with a reply, within 5 s.
bool Ask(Client& c, uint8_t type, std::vector<uint8_t> body, uint8_t* reply_type, std::vector<uint8_t>* reply) {
  const uint32_t t = c.Submit(type, std::move(body));
  if (t == 0) return false;
  bool ok = false;
  Wait([&] {
    const Client::Poll p = c.Take(t, reply_type, reply);
    if (p == Client::Poll::kWaiting) return false;
    ok = p == Client::Poll::kReply;
    return true;
  }, 5000);
  return ok;
}

struct Player {
  std::string who;
  Identity id;
  Client client;
  Carrier carrier;
  SignIn signin;
};

}  // namespace

int main(int argc, char** argv) {
  if (argc != 4) {
    std::printf("usage: rpo_interop <server IPv4> <port> <server public key hex>\n");
    return Fail("arguments");
  }
  crypto::Key32 key{};
  if (!HexKey(argv[3], &key)) return Fail("the public key is not 64 hex digits");
  const int port = std::atoi(argv[2]);
  if (port <= 0 || port > 65535) return Fail("the port");

  Player a, b;
  a.who = "A";
  b.who = "B";
  a.id.name = "INTEROPA";
  b.id.name = "INTEROPB";
  if (!crypto::OsRandom(a.id.seed) || !crypto::OsRandom(b.id.seed)) return Fail("OsRandom");
  for (Player* p : {&a, &b}) {
    ClientConfig cfg;
    cfg.host = argv[1];
    cfg.port = uint16_t(port);
    cfg.server_key = key;
    cfg.build_id = std::string(kBuildId);
    p->signin = p->client.Start(cfg, p->id, Prefixed(p->who));
    if (p->signin.result != SignIn::Result::kOk) return Fail("sign-in of " + p->who);
    std::printf("signed in: %s is player %u\n", p->who.c_str(), unsigned(p->signin.number));
    std::array<uint8_t, 4> ip{};
    uint16_t sport = 0;
    if (!p->client.server_address(&ip, &sport)) return Fail("server_address of " + p->who);
    CarrierConfig cc;
    cc.first_port = 0;
    cc.server = doa4::np::rules::Endpoint{ip, sport};
    cc.number = p->signin.number;
    cc.udp_ticket = p->client.udp_ticket();
    if (!p->carrier.Start(cc, Prefixed(p->who))) return Fail("carrier start of " + p->who);
  }
  if (!Wait([&] { return a.carrier.counters().hello_oks >= 1 && b.carrier.counters().hello_oks >= 1; }, 5000))
    return Fail("HELLO_OK for both carriers");
  std::printf("both carriers registered (HELLO_OK)\n");

  // A creates, B joins by the sid
  wire::RoomCreate rc;
  if (!crypto::OsRandom(rc.sid)) return Fail("OsRandom");
  rc.public_slots = 1;
  rc.record = wire::EncodeRecord({});
  uint8_t type = 0;
  std::vector<uint8_t> body;
  if (!Ask(a.client, wire::kTypeRoomCreate, wire::Encode(rc), &type, &body)) return Fail("ROOM_CREATE: no reply");
  const auto created = wire::DecodeRoomCreated(body);
  if (type != wire::kTypeRoomCreated || !created || created->status != 0) return Fail("ROOM_CREATE refused");
  if (!Ask(b.client, wire::kTypeRoomJoin, wire::Encode(wire::RoomJoin{rc.sid}), &type, &body))
    return Fail("ROOM_JOIN: no reply");
  const auto joined = wire::DecodeRoomJoined(body);
  if (type != wire::kTypeRoomJoined || !joined || joined->status != 0) return Fail("ROOM_JOIN refused");
  if (joined->token != created->token) return Fail("the joiner's token is not the room's");
  std::printf("room created and joined\n");
  for (Player* p : {&a, &b}) {
    wire::Members m;
    bool got = false;
    // the newest MEMBERS of a full room (both numbers in it)
    Wait([&] {
      wire::Members x;
      while (p->client.TakeMembers(&x)) {
        m = x;
        got = true;
      }
      return got && m.members.size() == 2;
    }, 3000);
    if (!got || m.members.size() != 2) return Fail("MEMBERS with two players for " + p->who);
    p->carrier.SetRoom(m);
  }

  // chan 0 each way
  const std::vector<uint8_t> ab = {'A', 't', 'o', 'B', 1, 2, 3};
  const std::vector<uint8_t> ba = {'B', 't', 'o', 'A', 4, 5, 6, 7};
  const auto cross = [](Player& from, Player& to, const std::vector<uint8_t>& bytes) {
    std::vector<uint8_t> d;
    uint32_t who = 0;
    bool ok = false;
    // a datagram can be lost before the receiver's endpoint is fresh in the server's table: resend each 200 ms
    for (int i = 0; i < 10 && !ok; ++i) {
      if (!from.carrier.SendFromGame(to.signin.number, bytes)) return false;
      ok = Wait([&] { return to.carrier.RecvForGame(&d, &who); }, 200);
    }
    return ok && who == from.signin.number && d == bytes;
  };
  if (!cross(a, b, ab)) return Fail("chan 0 A -> B");
  std::printf("chan 0 A -> B crossed\n");
  if (!cross(b, a, ba)) return Fail("chan 0 B -> A");
  std::printf("chan 0 B -> A crossed\n");
  const auto ca = a.carrier.counters(), cb = b.carrier.counters();
  std::printf("carrier A: relays %u delivered %u pongs %u; carrier B: relays %u delivered %u pongs %u\n",
              ca.relays_queued, ca.delivered, ca.pongs, cb.relays_queued, cb.delivered, cb.pongs);

  // Task 16a (item 13): a stats write from the game's own encoder (rpo_stats.h Views::Apply: an int64 sum, an int32
  // sum, a context set in view 0x0D, rp_stats.h:232-235) sent twice with the same write_id gets ACK 0 then 1; a
  // STATS_READ then shows the sums applied once (A is a new player: no stats before); a write naming B's xuid gets 2.
  {
    namespace rs = doa4::rpo::stats;
    using Record = doa4::rp::meet::Record;
    const Record written = {{"p20000012", "0000000000000003"}, {"p10000014", "00000002"}, {"p00000005", "00000000"}};
    rs::Views mine;
    const std::vector<uint8_t> w = wire::Encode(mine.Apply(a.signin.xuid, {{0x0D, written}}));
    std::vector<uint8_t> reply;
    const auto ack = [&](const std::vector<uint8_t>& body, uint8_t* out) {
      if (!Ask(a.client, wire::kTypeStatsWrite, body, &type, &reply)) return false;
      const auto k = wire::DecodeAck(reply);
      if (type != wire::kTypeAck || !k) return false;
      *out = k->status;
      return true;
    };
    uint8_t status = 99;
    if (!ack(w, &status) || status != 0) return Fail("STATS_WRITE: ACK 0 (status " + std::to_string(status) + ")");
    if (!ack(w, &status) || status != 1) return Fail("STATS_WRITE again: ACK 1 (status " + std::to_string(status) + ")");
    if (!Ask(a.client, wire::kTypeStatsRead, wire::Encode(wire::StatsRead{a.signin.xuid, {0x0D}}), &type, &reply))
      return Fail("STATS_READ: no reply");
    const auto st = wire::DecodeStats(reply);
    if (type != wire::kTypeStats || !st) return Fail("STATS_READ: not a STATS");
    rs::Views back;
    back.Seed(st->views);
    const std::optional<Record> got = back.Read(0x0D);
    if (!got || *got != written) return Fail("STATS_READ: the sums were not applied exactly once");
    std::printf("stats: ACK 0 then 1 for one write_id; read back applied once\n");
    const std::vector<uint8_t> other = wire::Encode(mine.Apply(b.signin.xuid, {{0x0D, written}}));
    if (!ack(other, &status) || status != 2) return Fail("STATS_WRITE of another xuid: ACK 2");
    std::printf("stats: a write naming another player: ACK 2\n");
  }
  for (Player* p : {&a, &b}) {
    p->carrier.Stop();
    p->client.Stop();
  }
  std::printf("interop PASSED\n");
  return 0;
}
