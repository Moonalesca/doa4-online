// Real online plan Task 13 Step 5: the one hand-run check of the game's C++ side against the Go server outside the wire
// vectors. NOT in the host suite (its runner, run_rpo_interop.bat, is outside run_<name>_test.bat). Needs a running
// d4ro-server (tools/rpo_server.py start --build m1-dev4) and its address, port and public key:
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

#include "../../src/retail/rp_enum.h"  // fix round 1 (R3): BuildPageResults (header-only)
#include "../../src/retail/rpo_carrier.h"
#include "../../src/retail/rpo_client.h"
#include "../../src/retail/rpo_config.h"
#include "../../src/retail/rpo_crypto.h"
#include "../../src/retail/rpo_economy.h"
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
  std::mutex mu;
  std::vector<wire::EconomyState> econ;
  std::vector<wire::MatchSettled> settled;
};

std::string Hex64(int64_t v) {
  char buf[17];
  std::snprintf(buf, sizeof(buf), "%016llx", static_cast<unsigned long long>(v));
  return buf;
}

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
    cfg.on_economy_state = [p](const wire::EconomyState& st) {
      std::lock_guard<std::mutex> l(p->mu);
      p->econ.push_back(st);
    };
    cfg.on_match_settled = [p](const wire::MatchSettled& ms) {
      std::lock_guard<std::mutex> l(p->mu);
      p->settled.push_back(ms);
    };
    p->signin = p->client.Start(cfg, p->id, Prefixed(p->who));
    if (p->signin.result != SignIn::Result::kOk) return Fail("sign-in of " + p->who);
    std::printf("signed in: %s is player %u\n", p->who.c_str(), unsigned(p->signin.number));
    if (!Wait([&] {
          std::lock_guard<std::mutex> l(p->mu);
          return !p->econ.empty();
        }, 3000)) {
      return Fail("ECONOMY_GET auto-fetch for " + p->who);
    }
    {
      std::lock_guard<std::mutex> l(p->mu);
      const auto parsed = economy::FromWire(p->econ.front());
      if (!parsed || !parsed->migrated || parsed->gp_0e != 10000 || parsed->gp_0f != 10000 ||
          parsed->zack_cash != 10000) {
        return Fail("initial ECONOMY_STATE mismatch for " + p->who);
      }
    }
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

  // Task 7 (kProto = 3): match attestation (MATCH_START + MATCH_RESULT -> MATCH_SETTLED on track 1 / view 0x0F),
  // synchronous shop buy (SyncEconomyBuy), and equip persistence (SendEconomyEquip + ECONOMY_GET).
  int64_t a_settled_gp = 0;
  int64_t b_settled_gp = 0;
  uint64_t a_cash_after_match = 0;
  {
    wire::MatchStart ms;
    ms.sid = rc.sid;
    ms.match_seq = 1;
    ms.track = 1;  // view 0x0F (Tag)
    ms.mode = 0;   // Single
    ms.rounds = 3;
    ms.team_a = {a.signin.xuid};
    ms.team_b = {b.signin.xuid};
    const std::vector<uint8_t> ms_body = wire::Encode(ms);
    for (Player* p : {&a, &b}) {
      std::vector<uint8_t> rep;
      if (!Ask(p->client, wire::kTypeMatchStart, ms_body, &type, &rep)) return Fail("MATCH_START: no reply");
      const auto k = wire::DecodeAck(rep);
      if (type != wire::kTypeAck || !k || k->status != 0) return Fail("MATCH_START refused for " + p->who);
    }
    const wire::MatchResult mr{rc.sid, 1, wire::kMatchOutcomeTeamAWin};
    if (!a.client.SendMatchResult(mr) || !b.client.SendMatchResult(mr)) return Fail("SendMatchResult");
    if (!Wait([&] {
          std::lock_guard<std::mutex> la(a.mu);
          std::lock_guard<std::mutex> lb(b.mu);
          return a.settled.size() == 1 && b.settled.size() == 1;
        }, 3000)) {
      return Fail("MATCH_SETTLED timeout");
    }
    {
      std::lock_guard<std::mutex> la(a.mu);
      std::lock_guard<std::mutex> lb(b.mu);
      if (a.settled[0].status != wire::kMatchStatusSettled || a.settled[0].track != 1 || a.settled[0].new_gp <= 10000 ||
          a.settled[0].cash_delta == 0) {
        return Fail("MATCH_SETTLED A unexpected values");
      }
      if (b.settled[0].status != wire::kMatchStatusSettled || b.settled[0].track != 1 || b.settled[0].new_gp >= 10000) {
        return Fail("MATCH_SETTLED B unexpected values");
      }
      a_settled_gp = a.settled[0].new_gp;
      b_settled_gp = b.settled[0].new_gp;
      a_cash_after_match = a.settled[0].new_cash;
    }
    std::printf("match settled: A GP=%lld cash=%llu, B GP=%lld\n", static_cast<long long>(a_settled_gp),
                static_cast<unsigned long long>(a_cash_after_match), static_cast<long long>(b_settled_gp));

    // ECONOMY_BUY (SyncEconomyBuy) + refusal + ECONOMY_EQUIP + ECONOMY_GET check.
    auto owned = economy::BuildDefaultOwned();
    owned[0x2023] |= 0x02u;
    const auto bought = a.client.SyncEconomyBuy(wire::EconomyBuy{500, 0, economy::CompressBlob(owned)});
    if (!bought || bought->zack_cash != a_cash_after_match - 500) {
      return Fail("SyncEconomyBuy failed or cash mismatch");
    }
    const auto bought_state = economy::FromWire(*bought);
    if (!bought_state || bought_state->owned != owned) return Fail("SyncEconomyBuy owned mismatch");
    if (a.client.SyncEconomyBuy(wire::EconomyBuy{economy::kMaxZackCash, 0, bought->owned_z}).has_value()) {
      return Fail("over-budget SyncEconomyBuy was not refused");
    }
    auto equip = economy::BuildDefaultEquip();
    equip[4] = 0x05u;
    if (!a.client.SendEconomyEquip(wire::EconomyEquip{economy::CompressBlob(equip)})) return Fail("SendEconomyEquip");
    std::vector<uint8_t> get_rep;
    if (!Ask(a.client, wire::kTypeEconomyGet, {}, &type, &get_rep)) return Fail("ECONOMY_GET verify failed");
    const auto es = wire::DecodeEconomyState(get_rep);
    const auto es_parsed = es ? economy::FromWire(*es) : std::nullopt;
    if (type != wire::kTypeEconomyState || !es_parsed || es_parsed->zack_cash != a_cash_after_match - 500 ||
        es_parsed->equip != equip || es_parsed->gp_0f != a_settled_gp) {
      return Fail("ECONOMY_GET did not reflect settled GP, buy cash, and equip");
    }
    std::printf("economy: SyncEconomyBuy, SendEconomyEquip, and ECONOMY_GET verified\n");
  }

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
  // Task 16b (item 10, R152): A and B write view 0x0F's rating p20000018 (a set, rp_stats.h's table) with different
  // values (A 9000, B 7000); a BOARD_READ from the game's own ask (rpo_stats.h AskFor: a by-rank create, pivot 1 -> mode
  // 0; a by-id create of B's xuid -> mode 1) gives both rows ordered by value, total 2, names their sign-in names, and the
  // page around B starting at rank 1; Boards::Put keeps each page (its view and rating prop are the ask's). Needs a fresh
  // server store (the controller's new --run-dir): another player holding 0x0F's rating would change the total.
  {
    namespace rs = doa4::rpo::stats;
    using Record = doa4::rp::meet::Record;
    // fix round 1 (R3): with the rating, view 0x0F's two columns from kTitleColumns (rp_stats.h: column 1 = p00000005,
    // a context, 4 bytes; column 2 = p20000015, int64): A 3 and 11, B 4 and 22
    namespace ps = doa4::rp::stats;
    const ps::TitleColumn* col1 = ps::FindTitleColumn(0x0F, 1);
    const ps::TitleColumn* col2 = ps::FindTitleColumn(0x0F, 2);
    if (!col1 || !col2 || col1->property != 0x00000005u || col2->property != 0x20000015u)
      return Fail("boards: view 0x0F's columns are not the table's");
    const auto write = [&](Player& p, const char* hex, const char* c1, const char* c2) {
      rs::Views mine;
      const Record rec{{"p20000018", hex}, {ps::PropertyKey(col1->property), c1}, {ps::PropertyKey(col2->property), c2}};
      const std::vector<uint8_t> w = wire::Encode(mine.Apply(p.signin.xuid, {{0x0F, rec}}));
      std::vector<uint8_t> reply;
      if (!Ask(p.client, wire::kTypeStatsWrite, w, &type, &reply)) return false;
      const auto k = wire::DecodeAck(reply);
      return type == wire::kTypeAck && k && k->status == 0;
    };
    if (!write(a, "0000000000002328", "00000003", "000000000000000b") ||
        !write(b, "0000000000001b58", "00000004", "0000000000000016"))
      return Fail("boards: the 0x0F writes");
    const auto read = [&](const rs::BoardAsk& ask, wire::BoardPage* out) {
      if (!ask.key) return false;
      wire::BoardRead q;
      q.view_id = ask.key->view;
      q.rating_prop = rs::RatingPropOf(ask.key->view).value_or(0);
      q.mode = ask.key->mode;
      q.start_rank = ask.key->start_rank;
      q.xuid = ask.key->xuid;
      q.rows = ask.key->rows;
      std::vector<uint8_t> reply;
      if (!Ask(a.client, wire::kTypeBoardRead, wire::Encode(q), &type, &reply)) return false;
      const auto bd = wire::DecodeBoard(reply);
      if (type != wire::kTypeBoard || !bd) return false;
      rs::Boards cache;
      if (!cache.Put(*ask.key, bd->page, 0)) return false;  // the server's page passes the ask's checks
      *out = bd->page;
      return true;
    };
    const std::vector<doa4::rp::stats::View> spec = {doa4::rp::stats::View{0x0F, {1, 2}}};
    const auto rating_of = [](const wire::BoardRow& r) {
      for (const wire::Prop& p : r.props) {
        if (const auto got = rs::FromWireProp(p); got && got->first == 0x20000018u) return got->second;
      }
      return std::string("<none>");
    };
    wire::BoardPage top;
    if (!read(rs::AskFor(1, 1, 10, spec), &top)) return Fail("boards: BOARD_READ mode 0");
    if (top.total != 2 || top.rows.size() != 2) return Fail("boards: mode 0 total " + std::to_string(top.total));
    if (top.rows[0].xuid != a.signin.xuid || top.rows[0].rank != 1 || top.rows[0].name != a.id.name ||
        rating_of(top.rows[0]) != Hex64(a_settled_gp))
      return Fail("boards: mode 0 row 1 is not A's settled GP");
    if (top.rows[1].xuid != b.signin.xuid || top.rows[1].rank != 2 || top.rows[1].name != b.id.name ||
        rating_of(top.rows[1]) != Hex64(b_settled_gp))
      return Fail("boards: mode 0 row 2 is not B's settled GP");
    std::printf("boards: mode 0 gives A then B, total 2, authoritative GP + names\n");
    // fix round 1 (R3): the real server's page (each row the player's whole view) through GuestRows and
    // BuildPageResults, as rp_live.cpp builds a by-rank create's results; each row's two columns read back from the
    // guest bytes by following the block's own pointers (rp_stats.h layout)
    {
      namespace se = doa4::rp::stats_enum;
      se::Request req;
      req.type = 1;
      req.pivot = 1;
      req.rows = 10;
      req.specs_count = 1;
      const std::vector<ps::View> asked = {ps::View{0x0F, {1, 2}}};
      const uint32_t at = 0x40005000, size = se::BufferSize(10, asked);
      uint32_t skipped = 0;
      const rs::GuestPage g = rs::GuestRows(top, &skipped);
      const ps::Reply res = se::BuildPageResults(req, asked, at, size, g.ids, top.total, g.rows);
      if (res.code != se::kSuccess || res.bytes.size() != size || skipped != 0)
        return Fail("boards: the guest block was not built (skipped " + std::to_string(skipped) + ")");
      const auto be32 = [&](size_t o) { return o + 4 <= res.bytes.size() ? se::detail::Be32(res.bytes, o) : 0u; };
      const auto be64 = [&](size_t o) { return (uint64_t(be32(o)) << 32) | be32(o + 4); };
      if (be32(8) != 0x0F || be32(12) != 2 || be32(16) != 2) return Fail("boards: the guest view (total, rows)");
      const size_t rows = be32(20) - at;
      const struct {
        uint64_t xuid;
        uint64_t c1, c2;
      } want[2] = {{a.signin.xuid, 3ull << 32, 11}, {b.signin.xuid, 4ull << 32, 22}};
      for (size_t i = 0; i < 2; ++i) {
        const size_t row = rows + 0x30 * i;
        if (be64(row) != want[i].xuid || be32(row + 8) != i + 1 || be32(row + 40) != 2)
          return Fail("boards: guest row " + std::to_string(i + 1));
        const size_t cols = be32(row + 44) - at;
        // column 1: id 1, type 1 (INT32 for context-ID properties per rp_stats.cpp:324), value in high 4 bytes; column 2: id 2, type 2
        if ((be32(cols) >> 16) != 1 || res.bytes[cols + 8] != 1 || be64(cols + 16) != want[i].c1 ||
            (be32(cols + 0x18) >> 16) != 2 || res.bytes[cols + 0x18 + 8] != 2 || be64(cols + 0x18 + 16) != want[i].c2)
          return Fail("boards: guest row " + std::to_string(i + 1) + "'s columns");
      }
      std::printf("boards: the page's rows reach the guest block with their columns\n");
    }
    wire::BoardPage around;
    if (!read(rs::AskFor(0, b.signin.xuid, 10, spec), &around)) return Fail("boards: BOARD_READ mode 1");
    if (around.total != 2 || around.rows.empty() || around.rows[0].rank != 1 || around.rows.size() != 2 ||
        around.rows[1].xuid != b.signin.xuid)
      return Fail("boards: mode 1 around B does not start at rank 1");
    std::printf("boards: mode 1 around B starts at rank 1\n");
  }
  for (Player* p : {&a, &b}) {
    p->carrier.Stop();
    p->client.Stop();
  }
  std::printf("interop PASSED\n");
  return 0;
}
