// Host test for the room carrier (src/retail/rpo_carrier.h, rpo_carrier.cpp; real online plan Task 13, rulings
// R88-R92, PR-13a..g) and the transport's carrier path (src/net/np_transport.h on_carrier / PushCarrier; the
// `transport` group, ruling R90: tests/host/np_transport_host_test.cpp is not edited). Built and run by
// run_rpo_carrier_test.bat. Every socket binds 127.0.0.1 port 0; no file is written.
//
// The fake server here is a UDP socket on 127.0.0.1:0 speaking WIRE.md W2 through rpo::wire, driven step by step by the
// test thread (it answers only what a check sends). It is a hypothesis about server/internal/udpside (Go): it sends
// COOKIE / HELLO_OK / PONG / RELAY when told to; it does not check cookies, counters or rates, and a "restart" is a new
// COOKIE from the same endpoint (the Go server keeps its port across a restart).
//
// Timing (R92(c)): the carrier's clock is the test's (CarrierConfig::now_ms, an atomic the test sets); the carrier's
// timers run on the transport's 5 ms tick. Every wall-clock wait is bounded: W() at 500 ms, Quiet() at 60 ms. The waits
// are counted at the end ("note: ... waits") so a stub run's sum can be checked against the ~120 s limit.
//
// Wrong implementations each group excludes are named at the group.

#include "../../src/net/np_transport.h"
#include "../../src/net/np_wire.h"
#include "../../src/retail/rpo_carrier.h"
#include "../../src/retail/rpo_crypto.h"
#include "../../src/retail/rpo_wire.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <mutex>
#include <optional>
#include <regex>
#include <string>
#include <thread>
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

struct MessageVector {
  const char* name;
  const char* side;
  int type;
  const char* hex;
  const char* fields;
  const char* extra;
};
struct FrameVector {
  const char* name;
  int dir;
  unsigned seq;
  int type;
  const char* key;
  const char* body;
  const char* frame;
};
#include "rpo_wire_vectors.inc"

using namespace doa4::rpo;
namespace npn = doa4::np::net;
namespace npw = doa4::np::wire;
using Endpoint = doa4::np::rules::Endpoint;
using Bytes = std::vector<uint8_t>;
using Clock = std::chrono::steady_clock;

namespace {

int g_waits = 0, g_wait_bound_ms = 0;

bool W(const std::function<bool()>& cond, int bound_ms = 500) {
  ++g_waits;
  g_wait_bound_ms += bound_ms;
  auto end = Clock::now() + std::chrono::milliseconds(bound_ms);
  while (Clock::now() < end) {
    if (cond()) return true;
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }
  return cond();
}
void Quiet(int ms = 60) {
  ++g_waits;
  g_wait_bound_ms += ms;
  std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

Bytes FromHex(const std::string& h) {
  Bytes b;
  for (size_t i = 0; i + 1 < h.size(); i += 2) b.push_back(uint8_t(std::stoi(h.substr(i, 2), nullptr, 16)));
  return b;
}

const MessageVector* Vec(const char* name) {
  for (const auto& v : kMessageVectors)
    if (std::string(v.name) == name) return &v;
  return nullptr;
}

std::array<uint8_t, 16> ExtraTicket(const MessageVector& v) {
  std::array<uint8_t, 16> t{};
  const std::string e = v.extra, key = "\"udp_ticket\":\"";
  const size_t at = e.find(key);
  if (at == std::string::npos) return t;
  const Bytes b = FromHex(e.substr(at + key.size(), 32));
  for (size_t i = 0; i < 16 && i < b.size(); ++i) t[i] = b[i];
  return t;
}

struct Lines {
  std::mutex mu;
  std::vector<std::string> v;
  Carrier::Log Sink() {
    return [this](const std::string& s) {
      std::lock_guard<std::mutex> l(mu);
      v.push_back(s);
    };
  }
  std::vector<std::string> All() {
    std::lock_guard<std::mutex> l(mu);
    return v;
  }
};
Lines g_log;  // every carrier of the run logs here (the address grep reads it at the end)

// A UDP socket on 127.0.0.1:0.
struct Udp {
  SOCKET s = INVALID_SOCKET;
  uint16_t port = 0;
  bool Open() {
    s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET) return false;
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(s, reinterpret_cast<sockaddr*>(&a), sizeof a) != 0) return false;
    int len = sizeof a;
    getsockname(s, reinterpret_cast<sockaddr*>(&a), &len);
    port = ntohs(a.sin_port);
    int big = 1 << 20;
    setsockopt(s, SOL_SOCKET, SO_RCVBUF, reinterpret_cast<const char*>(&big), sizeof big);
    return true;
  }
  ~Udp() {
    if (s != INVALID_SOCKET) closesocket(s);
  }
  void Send(uint16_t to, const Bytes& b) const {
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    a.sin_port = htons(to);
    sendto(s, reinterpret_cast<const char*>(b.data()), int(b.size()), 0, reinterpret_cast<sockaddr*>(&a), sizeof a);
  }
  // One datagram within bound_ms, or nullopt.
  std::optional<Bytes> Recv(int bound_ms, uint16_t* from = nullptr) const {
    fd_set r;
    FD_ZERO(&r);
    FD_SET(s, &r);
    timeval tv{bound_ms / 1000, (bound_ms % 1000) * 1000};
    if (select(0, &r, nullptr, nullptr, &tv) != 1) return std::nullopt;
    char buf[2048];
    sockaddr_in a{};
    int len = sizeof a;
    int n = recvfrom(s, buf, sizeof buf, 0, reinterpret_cast<sockaddr*>(&a), &len);
    if (n < 0) return std::nullopt;
    if (from) *from = ntohs(a.sin_port);
    return Bytes(buf, buf + n);
  }
  Endpoint Ep() const { return Endpoint{{127, 0, 0, 1}, port}; }
};

// The fake server: a Udp that keeps what it received, so a check can take the first datagram of a kind it wants.
struct Fake {
  Udp u;
  std::vector<Bytes> got;
  std::vector<bool> taken;
  void Pump(int ms) {
    auto end = Clock::now() + std::chrono::milliseconds(ms);
    while (true) {
      int left = int(std::chrono::duration_cast<std::chrono::milliseconds>(end - Clock::now()).count());
      if (left < 0) left = 0;
      auto d = u.Recv(left);
      if (!d) break;
      got.push_back(*d);
      taken.push_back(false);
      if (left == 0) break;
    }
  }
  static bool Is(const Bytes& b, uint8_t kind) { return b.size() >= 6 && b[5] == kind; }
  std::optional<Bytes> Take(uint8_t kind, const std::function<bool(const Bytes&)>& pred = {}, int bound_ms = 500) {
    ++g_waits;
    g_wait_bound_ms += bound_ms;
    auto end = Clock::now() + std::chrono::milliseconds(bound_ms);
    while (true) {
      for (size_t i = 0; i < got.size(); ++i)
        if (!taken[i] && Is(got[i], kind) && (!pred || pred(got[i]))) {
          taken[i] = true;
          return got[i];
        }
      int left = int(std::chrono::duration_cast<std::chrono::milliseconds>(end - Clock::now()).count());
      if (left <= 0) return std::nullopt;
      auto d = u.Recv(left);
      if (d) {
        got.push_back(*d);
        taken.push_back(false);
      }
    }
  }
  // Untaken datagrams of a kind after `ms` of listening (marks them taken).
  size_t Drain(uint8_t kind, int ms = 60, const std::function<bool(const Bytes&)>& pred = {}) {
    ++g_waits;
    g_wait_bound_ms += ms;
    Pump(ms);
    size_t n = 0;
    for (size_t i = 0; i < got.size(); ++i)
      if (!taken[i] && Is(got[i], kind) && (!pred || pred(got[i]))) {
        taken[i] = true;
        ++n;
      }
    return n;
  }
};

bool Chan(const Bytes& b, uint8_t chan) {
  auto r = wire::DecodeRelay(b);
  return r && r->chan == chan;
}

constexpr uint32_t kMe = 0x001001;  // our number (low byte not 0 or 255, WIRE.md W3)
std::array<uint8_t, 16> Ticket(uint8_t seed) {
  std::array<uint8_t, 16> t{};
  for (int i = 0; i < 16; ++i) t[i] = uint8_t(seed + i);
  return t;
}
wire::Token Tok(uint8_t b) {
  wire::Token t{};
  t.fill(b);
  return t;
}
wire::Members Room(const wire::Token& tok, std::vector<uint32_t> numbers) {
  wire::Members m;
  m.token = tok;
  for (uint32_t n : numbers) {
    wire::Member mb;
    mb.number = n;
    mb.ip = {198, 51, 100, uint8_t(n)};  // a member's endpoint: never used for RELAY, never logged
    mb.port = 40000;
    m.members.push_back(mb);
  }
  return m;
}
Bytes RelayB(const wire::Token& tok, uint32_t from, uint32_t to, uint8_t chan, Bytes payload) {
  wire::Relay r;
  r.token = tok;
  r.from = from;
  r.to = to;
  r.chan = chan;
  r.payload = std::move(payload);
  return wire::Encode(r);
}

// A fake server and a carrier pointed at it, the carrier's clock in the test's hand.
struct Rig {
  Fake fake;
  std::atomic<uint32_t> clock{100000};
  Carrier car;
  std::array<uint8_t, 16> ticket = Ticket(0x40);
  std::array<uint8_t, 16> cookie{};
  bool Up() {
    if (!fake.u.Open()) return false;
    CarrierConfig c;
    c.first_port = 0;
    c.server = fake.u.Ep();
    c.number = kMe;
    c.udp_ticket = ticket;
    c.now_ms = [this] { return clock.load(); };
    return car.Start(c, g_log.Sink());
  }
  void To(const Bytes& b) { fake.u.Send(car.port(), b); }
  // HELLO0 -> COOKIE -> HELLO1 -> HELLO_OK; true when the carrier counted the HELLO_OK.
  bool Hello(uint8_t cookie_seed = 0x90) {
    auto h0 = fake.Take(wire::kKindHello0);
    if (!h0) return false;
    for (int i = 0; i < 16; ++i) cookie[i] = uint8_t(cookie_seed + i);
    To(wire::Encode(wire::Cookie{cookie}));
    auto h1 = fake.Take(wire::kKindHello1);
    if (!h1) return false;
    auto m = wire::DecodeHello1(*h1);
    if (!m) return false;
    const uint32_t oks = car.counters().hello_oks;
    To(wire::Encode(wire::HelloOk{m->counter, {198, 51, 100, 7}, 54321}));
    return W([&] { return car.counters().hello_oks == oks + 1; });
  }
  void Set(uint32_t t) {
    clock = t;
    std::this_thread::sleep_for(std::chrono::milliseconds(15));  // three ticks read it
  }
};

// ---------------------------------------------------------------------------------------------------------------
// transport group (R90, PR-13a). Wrong versions: the carrier test after wire::Decode (the D4RM datagram counted
// kMagic); on_carrier reached by a 5-byte D4RM; on_packet starved; the carrier queue drained only with a gekko peer;
// a queue of 511 or 513; an over-long datagram queued.
void TransportGroup() {
  Udp src, sink;
  CHECK(src.Open() && sink.Open());
  {  // on_carrier set
    npn::Transport t;
    std::mutex mu;
    std::vector<Bytes> carrier;
    int packets = 0;
    t.on_carrier = [&](const Endpoint& from, std::span<const uint8_t> d) {
      std::lock_guard<std::mutex> l(mu);
      if (from.port == src.port) carrier.emplace_back(d.begin(), d.end());
    };
    t.on_packet = [&](const Endpoint&, const npw::Packet&) {
      std::lock_guard<std::mutex> l(mu);
      ++packets;
    };
    npn::Config c;
    c.port = 0;
    c.loopback = true;
    c.stun = false;
    std::string err;
    CHECK(t.Start(c, nullptr, &err));
    const Bytes rm = {0x44, 0x34, 0x52, 0x4D, 0x01, 0x07, 0xAA, 0xBB, 0xCC, 0xDD};
    src.Send(t.port(), rm);
    CHECK(W([&] {
      std::lock_guard<std::mutex> l(mu);
      return carrier.size() == 1;
    }));
    {
      std::lock_guard<std::mutex> l(mu);
      CHECK(carrier.size() == 1 && carrier[0] == rm && packets == 0);
    }
    uint32_t drops = 0;
    for (uint32_t d : t.stats().dropped) drops += d;
    CHECK(drops == 0);
    // a released-netplay datagram still reaches on_packet
    const Bytes ping = npw::Encode(npw::Type::kPing, 0x1234, {});
    CHECK(!ping.empty());
    src.Send(t.port(), ping);
    CHECK(W([&] {
      std::lock_guard<std::mutex> l(mu);
      return packets == 1;
    }));
    // a 5-byte datagram starting 44 34 52 4D goes the old way: wire::Decode refuses it (kShort), on_carrier not called
    src.Send(t.port(), Bytes{0x44, 0x34, 0x52, 0x4D, 0x01});
    CHECK(W([&] { return t.stats().dropped[size_t(npw::Drop::kShort)] == 1; }));
    {
      std::lock_guard<std::mutex> l(mu);
      CHECK(carrier.size() == 1 && packets == 1);
    }
    // PushCarrier from a second thread arrives at a loopback socket, bytes unchanged
    const Bytes out = {0x44, 0x34, 0x52, 0x4D, 0x01, 0x05, 1, 2, 3};
    bool pushed = false;
    std::thread([&] { pushed = t.PushCarrier(sink.Ep(), out); }).join();
    CHECK(pushed);
    uint16_t from = 0;
    auto got = sink.Recv(500, &from);
    CHECK(got && *got == out && from == t.port());
    // over 1400 bytes: refused and counted; 1400 is queued; empty is refused
    CHECK(!t.PushCarrier(sink.Ep(), Bytes(1401, 7)) && t.stats().carrier_refused == 1);
    CHECK(t.PushCarrier(sink.Ep(), Bytes(1400, 7)));
    auto big = sink.Recv(500);
    CHECK(big && big->size() == 1400);
    CHECK(!t.PushCarrier(sink.Ep(), Bytes()) && t.stats().carrier_refused == 2);
    t.Stop();
  }
  {  // on_carrier unset: a D4RM datagram goes the old way (kMagic), exactly as before
    npn::Transport t;
    int packets = 0;
    t.on_packet = [&](const Endpoint&, const npw::Packet&) { ++packets; };
    npn::Config c;
    c.port = 0;
    c.loopback = true;
    c.stun = false;
    std::string err;
    CHECK(t.Start(c, nullptr, &err));
    src.Send(t.port(), Bytes{0x44, 0x34, 0x52, 0x4D, 0x01, 0x07, 0, 0, 0, 0, 0, 0});
    CHECK(W([&] { return t.stats().dropped[size_t(npw::Drop::kMagic)] == 1; }));
    CHECK(packets == 0);
    t.Stop();
  }
  {  // 512 pushes before Start (no I/O thread: nothing drains) are queued, the 513th is refused; Start (no gekko peer
     // set) drains all 512 to the socket
    npn::Transport t;
    int ok = 0;
    for (int i = 0; i < 512; ++i) {
      Bytes d = {0x44, 0x34, 0x52, 0x4D, 0x01, 0x05, uint8_t(i), uint8_t(i >> 8)};
      ok += t.PushCarrier(sink.Ep(), d) ? 1 : 0;
    }
    CHECK(ok == 512);
    CHECK(!t.PushCarrier(sink.Ep(), Bytes{0x44, 0x34, 0x52, 0x4D, 0x01, 0x05}));
    CHECK(t.stats().carrier_refused == 1);
    npn::Config c;
    c.port = 0;
    c.loopback = true;
    c.stun = false;
    std::string err;
    CHECK(t.Start(c, nullptr, &err));
    int n = 0;
    bool in_order = true;
    while (auto d = sink.Recv(n < 512 ? 500 : 60)) {
      if (d->size() == 8 && (uint32_t((*d)[6]) | uint32_t((*d)[7]) << 8) != uint32_t(n)) in_order = false;
      ++n;
    }
    CHECK(n == 512 && in_order);
    t.Stop();
  }
}

// ---------------------------------------------------------------------------------------------------------------
// The macs against the wire vectors (R66 M3). Wrong versions: another label, field order or width; the cookie left
// out; the ticket as the message.
void MacVectors() {
  const MessageVector* h = Vec("udp_hello1");
  const MessageVector* p = Vec("udp_ping");
  CHECK(h && p);
  if (!h || !p) return;
  const Bytes hb = FromHex(h->hex), pb = FromHex(p->hex);
  auto hm = wire::DecodeHello1(hb);
  auto pm = wire::DecodeUdpPing(pb);
  CHECK(hm && pm);
  if (!hm || !pm) return;
  wire::Hello1 h1 = *hm;
  h1.mac = Hello1Mac(ExtraTicket(*h), h1.number, h1.cookie, h1.counter);
  CHECK(wire::Encode(h1) == hb);
  wire::UdpPing p1 = *pm;
  p1.mac = UdpPingMac(ExtraTicket(*p), p1.number, p1.t_ms);
  CHECK(wire::Encode(p1) == pb);
  CHECK(Hello1Mac(ExtraTicket(*h), h1.number, h1.cookie, h1.counter + 1) != hm->mac);  // the counter is in the mac
}

// ---------------------------------------------------------------------------------------------------------------
// Hello and PING. Wrong versions: no HELLO1 after a COOKIE, or one with the old cookie; a counter starting at 0 or not
// rising; the keep-alive at 9 999 ms or never; PING before HELLO_OK (R92(a)) or after SetTicket before the next
// HELLO_OK; a HELLO1 after SetTicket without HELLO0, or with the old ticket's mac or counter; ServerRttMs a mean, or a
// value before any PONG.
void HelloAndPing() {
  Rig r;
  CHECK(r.Up());
  auto h0 = r.fake.Take(wire::kKindHello0);
  CHECK(h0 && h0->size() == 64);
  CHECK(h0 && wire::DecodeHello0(*h0) && wire::DecodeHello0(*h0)->number == kMe);
  // unanswered: HELLO0 again after 1 s of the carrier's clock, not before (deviation: retry while unanswered)
  r.Set(100999);
  CHECK(r.fake.Drain(wire::kKindHello0) == 0);
  r.Set(101000);
  CHECK(r.fake.Take(wire::kKindHello0).has_value());
  // no PING before HELLO_OK, however long
  r.Set(101500);
  for (int i = 0; i < 16; ++i) r.cookie[i] = uint8_t(0x90 + i);
  r.To(wire::Encode(wire::Cookie{r.cookie}));
  auto h1 = r.fake.Take(wire::kKindHello1);
  auto m1 = h1 ? wire::DecodeHello1(*h1) : std::nullopt;
  CHECK(m1 && m1->number == kMe && m1->cookie == r.cookie && m1->counter == 1);
  CHECK(m1 && m1->mac == Hello1Mac(r.ticket, kMe, r.cookie, 1));
  r.Set(104000);  // HELLO1 unanswered for 2.5 s: repeated once (the clock jumped: counter 2), still no PING
  CHECK(r.fake.Drain(wire::kKindPing) == 0);
  CHECK(r.car.ServerRttMs() == std::nullopt);
  auto h1b = r.fake.Take(wire::kKindHello1);
  auto m1b = h1b ? wire::DecodeHello1(*h1b) : std::nullopt;
  CHECK(m1b && m1b->counter == 2);
  // HELLO_OK for an older counter: nothing changes
  r.To(wire::Encode(wire::HelloOk{1, {198, 51, 100, 7}, 54321}));
  Quiet();
  CHECK(r.car.counters().hello_oks == 0);
  r.To(wire::Encode(wire::HelloOk{2, {198, 51, 100, 7}, 54321}));
  CHECK(W([&] { return r.car.counters().hello_oks == 1; }));
  // PING at once after HELLO_OK, with its mac and the carrier's clock
  auto pg = r.fake.Take(wire::kKindPing);
  auto pm = pg ? wire::DecodeUdpPing(*pg) : std::nullopt;
  CHECK(pm && pm->number == kMe && pm->t_ms == 104000 && pm->mac == UdpPingMac(r.ticket, kMe, 104000));
  // PONG 30 ms later: ServerRttMs 30
  r.Set(104030);
  if (pm) r.To(wire::Encode(wire::UdpPong{pm->t_ms}));
  CHECK(W([&] { return r.car.ServerRttMs() == std::optional<uint32_t>(30); }));
  // PING once a second: not at 104999, at 105000
  r.Set(104999);
  CHECK(r.fake.Drain(wire::kKindPing) == 0);
  r.Set(105000);
  auto pg2 = r.fake.Take(wire::kKindPing);
  auto pm2 = pg2 ? wire::DecodeUdpPing(*pg2) : std::nullopt;
  CHECK(pm2 && pm2->t_ms == 105000);
  r.Set(105090);
  if (pm2) r.To(wire::Encode(wire::UdpPong{pm2->t_ms}));
  CHECK(W([&] { return r.car.counters().pongs == 2; }));
  CHECK(r.car.ServerRttMs() == std::optional<uint32_t>(30));  // 30, 90: the lower middle, not the mean 60
  // the keep-alive: HELLO1 10 s after the last one (104000), not before
  r.Set(113999);
  CHECK(r.fake.Drain(wire::kKindHello1) == 0);
  r.Set(114000);
  auto k = r.fake.Take(wire::kKindHello1);
  auto km = k ? wire::DecodeHello1(*k) : std::nullopt;
  CHECK(km && km->counter == 3 && km->cookie == r.cookie);
  if (km) r.To(wire::Encode(wire::HelloOk{km->counter, {198, 51, 100, 7}, 54321}));
  CHECK(W([&] { return r.car.counters().hello_oks == 2; }));
  // a fresh COOKIE mid-session (Review Focus 3, client half): HELLO1 with it at once, the counter rising
  std::array<uint8_t, 16> fresh{};
  fresh.fill(0xC5);
  r.To(wire::Encode(wire::Cookie{fresh}));
  auto c2 = r.fake.Take(wire::kKindHello1, [&](const Bytes& b) {
    auto m = wire::DecodeHello1(b);
    return m && m->cookie == fresh;
  });
  auto c2m = c2 ? wire::DecodeHello1(*c2) : std::nullopt;
  CHECK(c2m && c2m->counter == 4 && c2m->mac == Hello1Mac(r.ticket, kMe, fresh, 4));
  // SetTicket: HELLO0 again, PING stops until the next HELLO_OK, the counter restarts at 1 under the new ticket
  if (c2m) r.To(wire::Encode(wire::HelloOk{c2m->counter, {198, 51, 100, 7}, 54321}));
  CHECK(W([&] { return r.car.counters().hello_oks == 3; }));
  r.fake.Drain(wire::kKindPing);
  const auto t2 = Ticket(0x60);
  r.car.SetTicket(t2);
  CHECK(r.fake.Take(wire::kKindHello0).has_value());
  r.Set(117000);
  CHECK(r.fake.Drain(wire::kKindPing) == 0);
  r.To(wire::Encode(wire::Cookie{r.cookie}));
  auto n1 = r.fake.Take(wire::kKindHello1, [](const Bytes& b) {
    auto m = wire::DecodeHello1(b);
    return m && m->counter == 1;
  });
  auto n1m = n1 ? wire::DecodeHello1(*n1) : std::nullopt;
  CHECK(n1m && n1m->mac == Hello1Mac(t2, kMe, r.cookie, 1));
  if (n1m) r.To(wire::Encode(wire::HelloOk{1, {198, 51, 100, 7}, 54321}));
  auto pg3 = r.fake.Take(wire::kKindPing);
  auto pm3 = pg3 ? wire::DecodeUdpPing(*pg3) : std::nullopt;
  CHECK(pm3 && pm3->mac == UdpPingMac(t2, kMe, pm3->t_ms));
  r.car.Stop();
}

// ---------------------------------------------------------------------------------------------------------------
// Sending, and the receive rule's drops. Wrong versions: a RELAY to a non-member; our number or the member's in the
// wrong field; another token; each drop guard removed (the datagram then reaches RecvForGame) or counted under
// another reason.
void SendAndReceiveRule() {
  Rig r;
  CHECK(r.Up() && r.Hello());
  const wire::Token tok = Tok(0x21);
  r.car.SetRoom(Room(tok, {kMe, 2}));
  const Bytes game = {9, 8, 7, 6, 5};
  CHECK(r.car.SendFromGame(2, game));
  auto rl = r.fake.Take(wire::kKindRelay, [](const Bytes& b) { return Chan(b, 0); });
  auto rm = rl ? wire::DecodeRelay(*rl) : std::nullopt;
  CHECK(rm && rm->from == kMe && rm->to == 2 && rm->token == tok && rm->chan == 0 && rm->payload == game);
  CHECK(!r.car.SendFromGame(5, game));  // not a member
  CHECK(r.fake.Drain(wire::kKindRelay, 60, [](const Bytes& b) { return Chan(b, 0); }) == 0);
  // a good RELAY from the member: delivered (the positive control of every drop below)
  r.To(RelayB(tok, 2, kMe, 0, {1, 2, 3}));
  Bytes d;
  uint32_t from = 0;
  CHECK(W([&] { return r.car.RecvForGame(&d, &from); }) && from == 2 && d == (Bytes{1, 2, 3}));
  const auto one = [&](const char* what, const std::function<void()>& send, uint32_t CarrierCounters::*field) {
    const CarrierCounters before = r.car.counters();
    send();
    const bool counted = W([&] { return r.car.counters().*field == before.*field + 1; });
    const CarrierCounters after = r.car.counters();
    const bool only = after.DroppedTotal() + after.held == before.DroppedTotal() + before.held + 1;
    const bool none = !r.car.RecvForGame(&d, &from);
    if (!(counted && only && none)) std::printf("  drop row %s: counted %d only %d none %d\n", what, counted, only, none);
    CHECK(counted && only && none);
  };
  one("token", [&] { r.To(RelayB(Tok(0x22), 2, kMe, 0, {1})); }, &CarrierCounters::drop_token);
  one("to", [&] { r.To(RelayB(tok, 2, 77, 0, {1})); }, &CarrierCounters::drop_to);
  {  // a 1211-byte payload cannot be encoded by rpo::wire: built by hand
    Bytes b = RelayB(tok, 2, kMe, 0, Bytes(1210, 1));
    b.push_back(1);
    one("payload 1211 (hand-built)", [&] { r.To(b); }, &CarrierCounters::drop_payload);
  }
  one("chan 1 of 7 bytes", [&] { r.To(RelayB(tok, 2, kMe, 1, Bytes(7, 1))); }, &CarrierCounters::drop_payload);
  one("source", [&] {
    Udp rogue;
    rogue.Open();
    rogue.Send(r.car.port(), RelayB(tok, 2, kMe, 0, {1}));
  }, &CarrierCounters::drop_source);
  one("from us", [&] { r.To(RelayB(tok, kMe, kMe, 0, {1})); }, &CarrierCounters::drop_from);
  one("DIRECT", [&] {
    wire::Direct x;
    x.token = tok;
    x.from = 2;
    x.to = kMe;
    x.payload = {1};
    r.To(wire::Encode(x));
  }, &CarrierCounters::drop_kind);
  one("malformed", [&] { r.To(Bytes{0x44, 0x34, 0x52, 0x4D, 0x01, wire::kKindRelay, 1, 2}); },
      &CarrierCounters::drop_malformed);
  // an unknown `from`: held (D21), then dropped when the hold ends
  const uint32_t t0 = r.clock.load();
  one("unknown from (held)", [&] { r.To(RelayB(tok, 7, kMe, 0, {1})); }, &CarrierCounters::held);
  r.Set(t0 + 2000);
  CHECK(W([&] { return r.car.counters().held_expired == 1 && r.car.counters().held == 0; }));
  CHECK(!r.car.RecvForGame(&d, &from));
  r.car.Stop();
}

// ---------------------------------------------------------------------------------------------------------------
// The inbound ring. Wrong versions: 255 or 257 slots; the oldest dropped instead of the newest; a block.
void InboundRing() {
  Rig r;
  CHECK(r.Up() && r.Hello());
  const wire::Token tok = Tok(0x31);
  r.car.SetRoom(Room(tok, {kMe, 2}));
  for (int i = 0; i < 257; ++i) {
    r.To(RelayB(tok, 2, kMe, 0, {uint8_t(i), uint8_t(i >> 8)}));
    if (i % 64 == 63) std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }
  CHECK(W([&] {
    auto c = r.car.counters();
    return c.delivered + c.in_full == 257;
  }));
  const auto c = r.car.counters();
  CHECK(c.delivered == 256 && c.in_full == 1);
  int n = 0;
  bool order = true;
  Bytes d;
  uint32_t from = 0;
  while (r.car.RecvForGame(&d, &from)) {
    if (d.size() != 2 || (uint32_t(d[0]) | uint32_t(d[1]) << 8) != uint32_t(n)) order = false;
    ++n;
  }
  CHECK(n == 256 && order);
  r.car.Stop();
}

// ---------------------------------------------------------------------------------------------------------------
// Probes. Wrong versions: PingMs from 1 or 2 answers; a mean; a probe period other than 250 ms; a probe not answered,
// or answered with chan 1 or another payload; SetRoom with the same token clearing the ping entries, or a new token
// keeping them (PR-13g).
void Probes() {
  Rig r;
  CHECK(r.Up() && r.Hello());
  const wire::Token tok = Tok(0x41);
  const uint32_t c0 = 200000;
  r.Set(c0);
  r.fake.Drain(wire::kKindPing);
  r.car.SetRoom(Room(tok, {kMe, 2}));
  const auto probe = [&](uint32_t want_t) -> std::optional<Bytes> {
    auto p = r.fake.Take(wire::kKindRelay, [](const Bytes& b) { return Chan(b, 1); });
    auto m = p ? wire::DecodeRelay(*p) : std::nullopt;
    if (!m || m->to != 2 || m->from != kMe || m->token != tok || m->payload.size() != 8) return std::nullopt;
    const uint32_t t = uint32_t(m->payload[4]) | uint32_t(m->payload[5]) << 8 | uint32_t(m->payload[6]) << 16 |
                       uint32_t(m->payload[7]) << 24;
    if (t != want_t) return std::nullopt;
    return m->payload;
  };
  const auto answer = [&](const Bytes& payload, uint32_t n_before) {
    r.To(RelayB(tok, 2, kMe, 2, payload));
    return W([&] { return r.car.counters().probe_answers == n_before + 1; });
  };
  auto p1 = probe(c0);
  CHECK(p1.has_value());
  r.Set(c0 + 40);
  CHECK(p1 && answer(*p1, 0));
  r.Set(c0 + 249);
  CHECK(r.fake.Drain(wire::kKindRelay, 60, [](const Bytes& b) { return Chan(b, 1); }) == 0);
  r.Set(c0 + 250);
  auto p2 = probe(c0 + 250);
  CHECK(p2.has_value());
  r.Set(c0 + 310);
  CHECK(p2 && answer(*p2, 1));
  CHECK(r.car.PingMs(2) == std::nullopt);  // two answers
  r.Set(c0 + 500);
  auto p3 = probe(c0 + 500);
  CHECK(p3.has_value());
  r.Set(c0 + 550);
  CHECK(p3 && answer(*p3, 2));
  CHECK(r.car.PingMs(2) == std::optional<uint32_t>(50));  // 40, 60, 50
  // a member's probe is answered with chan 2, its payload echoed
  const Bytes theirs = {1, 2, 3, 4, 5, 6, 7, 8};
  r.To(RelayB(tok, 2, kMe, 1, theirs));
  auto ans = r.fake.Take(wire::kKindRelay, [](const Bytes& b) { return Chan(b, 2); });
  auto am = ans ? wire::DecodeRelay(*ans) : std::nullopt;
  CHECK(am && am->from == kMe && am->to == 2 && am->token == tok && am->payload == theirs);
  // MEMBERS again with the same token: the entry stays; without the member: it goes; a new token clears it
  r.car.SetRoom(Room(tok, {kMe, 2}));
  CHECK(r.car.PingMs(2) == std::optional<uint32_t>(50));
  r.car.SetRoom(Room(tok, {kMe, 2, 3}));
  CHECK(r.car.PingMs(2) == std::optional<uint32_t>(50));
  r.car.SetRoom(Room(Tok(0x42), {kMe, 2, 3}));
  CHECK(r.car.PingMs(2) == std::nullopt);
  r.car.Stop();
  Rig q;  // the same token without the member forgets it
  CHECK(q.Up() && q.Hello());
  q.Set(300000);
  q.car.SetRoom(Room(tok, {kMe, 2}));
  for (uint32_t i = 0; i < 3; ++i) {
    q.Set(300000 + 250 * i);
    auto p = q.fake.Take(wire::kKindRelay, [](const Bytes& b) { return Chan(b, 1); });
    auto m = p ? wire::DecodeRelay(*p) : std::nullopt;
    q.Set(300000 + 250 * i + 20);
    if (m) q.To(RelayB(tok, 2, kMe, 2, m->payload));
    W([&] { return q.car.counters().probe_answers == i + 1; });
  }
  CHECK(q.car.PingMs(2) == std::optional<uint32_t>(20));
  q.car.SetRoom(Room(tok, {kMe, 3}));
  CHECK(q.car.PingMs(2) == std::nullopt);
  q.car.Stop();
}

// ---------------------------------------------------------------------------------------------------------------
// Held datagrams (D21). Wrong versions: no hold (dropped at once); delivered out of order; a hold of 1999 or 2001 ms
// (the 1999 ms check and the 2000 ms check); 31 or 33 places; a hold without a room; held datagrams kept across a
// new token.
void Held() {
  const wire::Token tok = Tok(0x51);
  Bytes d;
  uint32_t from = 0;
  {  // MEMBERS naming 2 at 1500 ms: the three, in order
    Rig r;
    CHECK(r.Up() && r.Hello());
    r.Set(400000);
    r.car.SetRoom(Room(tok, {kMe, 1}));
    for (uint8_t i = 0; i < 3; ++i) r.To(RelayB(tok, 2, kMe, 0, {uint8_t(0xA0 + i)}));
    CHECK(W([&] { return r.car.counters().held == 3; }));
    CHECK(!r.car.RecvForGame(&d, &from));
    r.Set(401500);
    r.car.SetRoom(Room(tok, {kMe, 1, 2}));
    std::vector<uint8_t> seen;
    while (r.car.RecvForGame(&d, &from)) seen.push_back(from == 2 && d.size() == 1 ? d[0] : 0);
    CHECK(seen == (std::vector<uint8_t>{0xA0, 0xA1, 0xA2}));
    CHECK(r.car.counters().held == 0 && r.car.counters().held_expired == 0);
    r.car.Stop();
  }
  {  // no MEMBERS: still held at 1999 ms, dropped at 2000 ms
    Rig r;
    CHECK(r.Up() && r.Hello());
    r.Set(400000);
    r.car.SetRoom(Room(tok, {kMe, 1}));
    for (uint8_t i = 0; i < 3; ++i) r.To(RelayB(tok, 2, kMe, 0, {i}));
    CHECK(W([&] { return r.car.counters().held == 3; }));
    r.Set(401999);
    Quiet();
    CHECK(r.car.counters().held == 3 && r.car.counters().held_expired == 0);
    r.Set(402000);
    CHECK(W([&] { return r.car.counters().held_expired == 3; }));
    r.car.SetRoom(Room(tok, {kMe, 1, 2}));
    CHECK(!r.car.RecvForGame(&d, &from) && r.car.counters().held == 0);
    r.car.Stop();
  }
  {  // MEMBERS at 1999 ms still delivers
    Rig r;
    CHECK(r.Up() && r.Hello());
    r.Set(400000);
    r.car.SetRoom(Room(tok, {kMe, 1}));
    r.To(RelayB(tok, 2, kMe, 0, {0x55}));
    CHECK(W([&] { return r.car.counters().held == 1; }));
    r.clock = 401999;  // no tick in between matters: SetRoom reads the clock itself
    r.car.SetRoom(Room(tok, {kMe, 1, 2}));
    CHECK(r.car.RecvForGame(&d, &from) && from == 2 && d == Bytes{0x55});
    r.car.Stop();
  }
  {  // 33: 32 held, 1 dropped
    Rig r;
    CHECK(r.Up() && r.Hello());
    r.car.SetRoom(Room(tok, {kMe, 1}));
    for (int i = 0; i < 33; ++i) r.To(RelayB(tok, 2, kMe, 0, {uint8_t(i)}));
    CHECK(W([&] { return r.car.counters().held + r.car.counters().held_overflow == 33; }));
    CHECK(r.car.counters().held == 32 && r.car.counters().held_overflow == 1);
    // a new token clears what is held
    r.car.SetRoom(Room(Tok(0x52), {kMe, 1, 2}));
    CHECK(!r.car.RecvForGame(&d, &from) && r.car.counters().held == 0 && r.car.counters().held_cleared == 32);
    r.car.Stop();
  }
  {  // no room: dropped at once, nothing held
    Rig r;
    CHECK(r.Up() && r.Hello());
    r.To(RelayB(tok, 2, kMe, 0, {1}));
    CHECK(W([&] { return r.car.counters().drop_no_room == 1; }));
    CHECK(r.car.counters().held == 0);
    r.car.SetRoom(Room(tok, {kMe, 2}));
    CHECK(!r.car.RecvForGame(&d, &from));
    r.car.Stop();
  }
}

// ---------------------------------------------------------------------------------------------------------------
// The room is kept (D20). Wrong versions: SetTicket or a COOKIE clearing the room or its token; a new MEMBERS not
// replacing both.
void RoomKept() {
  Rig r;
  CHECK(r.Up() && r.Hello());
  const wire::Token t1 = Tok(0x61), t2 = Tok(0x62);
  r.car.SetRoom(Room(t1, {kMe, 2}));
  r.car.SetTicket(Ticket(0x70));
  r.ticket = Ticket(0x70);
  CHECK(r.Hello(0xA0));  // the re-hello under the new ticket
  std::array<uint8_t, 16> restart{};
  restart.fill(0xEE);
  r.To(wire::Encode(wire::Cookie{restart}));  // the server restarted: a new COOKIE
  CHECK(r.fake.Take(wire::kKindHello1, [&](const Bytes& b) {
    auto m = wire::DecodeHello1(b);
    return m && m->cookie == restart;
  }).has_value());
  const Bytes g = {4, 4};
  CHECK(r.car.SendFromGame(2, g));
  auto rl = r.fake.Take(wire::kKindRelay, [](const Bytes& b) { return Chan(b, 0); });
  auto rm = rl ? wire::DecodeRelay(*rl) : std::nullopt;
  CHECK(rm && rm->token == t1 && rm->to == 2 && rm->payload == g);
  r.To(RelayB(t1, 2, kMe, 0, {6}));
  Bytes d;
  uint32_t from = 0;
  CHECK(W([&] { return r.car.RecvForGame(&d, &from); }) && from == 2 && d == Bytes{6});
  r.car.SetRoom(Room(t2, {kMe, 3}));
  CHECK(!r.car.SendFromGame(2, g));
  CHECK(r.car.SendFromGame(3, g));
  auto r3 = r.fake.Take(wire::kKindRelay, [](const Bytes& b) {
    auto m = wire::DecodeRelay(b);
    return m && m->chan == 0 && m->to == 3;
  });
  auto r3m = r3 ? wire::DecodeRelay(*r3) : std::nullopt;
  CHECK(r3m && r3m->token == t2);
  const uint32_t tk = r.car.counters().drop_token;
  r.To(RelayB(t1, 2, kMe, 0, {6}));
  CHECK(W([&] { return r.car.counters().drop_token == tk + 1; }));
  r.car.ClearRoom();
  CHECK(!r.car.SendFromGame(3, g));
  r.car.Stop();
}

// ---------------------------------------------------------------------------------------------------------------
// Locks (R92(b), #0802): SetRoom 10 000 times alternating {us, 2} / {us, 3} under ONE token while RELAYs from 2, 3 and
// 9 arrive. Pass: no crash; every delivered `from` is 2 or 3; at the end delivered + dropped + held = fed (read once,
// after both threads ended and the carrier went quiet).
void Locks() {
  Rig r;
  CHECK(r.Up() && r.Hello());
  const wire::Token tok = Tok(0x71);
  r.car.SetRoom(Room(tok, {kMe, 2}));
  std::atomic<bool> feeding{true};
  std::atomic<int> fed{0};
  std::thread setter([&] {
    for (int i = 0; i < 10000; ++i) {
      r.car.SetRoom(Room(tok, {kMe, i % 2 == 0 ? 3u : 2u}));
      if (i % 16 == 0) std::this_thread::yield();
    }
  });
  std::thread feeder([&] {
    const uint32_t froms[3] = {2, 3, 9};
    for (int i = 0; i < 6000; ++i) {
      r.To(RelayB(tok, froms[i % 3], kMe, 0, {uint8_t(i)}));
      ++fed;
      if (i % 128 == 127) std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    feeding = false;
  });
  int delivered = 0;
  bool only_members = true;
  Bytes d;
  uint32_t from = 0;
  while (feeding.load()) {
    while (r.car.RecvForGame(&d, &from)) {
      ++delivered;
      if (from != 2 && from != 3) only_members = false;
    }
    std::this_thread::yield();
  }
  setter.join();
  feeder.join();
  bool balanced = W([&] {
    while (r.car.RecvForGame(&d, &from)) {
      ++delivered;
      if (from != 2 && from != 3) only_members = false;
    }
    const auto c = r.car.counters();
    return uint32_t(delivered) + c.DroppedTotal() + c.held == uint32_t(fed.load());
  });
  const auto c = r.car.counters();
  std::printf("  locks: fed %d delivered %d dropped %u held %u (in_full %u overflow %u)\n", fed.load(), delivered,
              c.DroppedTotal(), c.held, c.in_full, c.held_overflow);
  CHECK(only_members);
  CHECK(balanced);
  CHECK(delivered > 0);
  r.car.Stop();
}

// ---------------------------------------------------------------------------------------------------------------
// Start, ports, Stop. Wrong versions: a start without a server or number; two starts; a second copy that fails
// instead of taking another port (R88).
void StartAndPorts() {
  Udp srv;
  CHECK(srv.Open());
  {
    Carrier c;
    CarrierConfig cfg;
    cfg.first_port = 0;
    cfg.number = kMe;
    CHECK(!c.Start(cfg, g_log.Sink()) && !c.Running());  // no server
  }
  {
    Carrier c;
    CarrierConfig cfg;
    cfg.first_port = 0;
    cfg.server = srv.Ep();
    CHECK(!c.Start(cfg, g_log.Sink()) && !c.Running());  // no number
  }
  Carrier a, b;
  CarrierConfig cfg;
  cfg.first_port = 0;
  cfg.server = srv.Ep();
  cfg.number = kMe;
  CHECK(a.Start(cfg, g_log.Sink()) && a.Running() && a.port() != 0);
  CHECK(!a.Start(cfg, g_log.Sink()));  // starts once
  cfg.first_port = a.port();           // taken: the walk goes on to any free port
  CHECK(b.Start(cfg, g_log.Sink()) && b.port() != 0 && b.port() != a.port());
  auto h = srv.Recv(500);
  CHECK(h && wire::DecodeHello0(*h).has_value());
  a.Stop();
  b.Stop();
  CHECK(!a.Running());
  a.Stop();  // idempotent
}

// ---------------------------------------------------------------------------------------------------------------
// The log names no address and no port (item 7, design rule): a dot-separated address and the fake's ports never
// appear in any carrier line of the whole run. The needles are first shown to match a line that has them (T4.2).
void LogHasNoAddress(const std::vector<uint16_t>& ports) {
  const std::regex dotted(R"((^|[^0-9])[0-9]{1,3}\.[0-9]{1,3}\.[0-9]{1,3}\.[0-9]{1,3}([^0-9]|$))");
  CHECK(std::regex_search(std::string("x 127.0.0.1:5 y"), dotted));
  CHECK(std::regex_search(std::string("198.51.100.7"), dotted));
  std::vector<std::regex> port_res;
  for (uint16_t p : ports) port_res.emplace_back("(^|[^0-9])" + std::to_string(p) + "([^0-9]|$)");
  const std::regex probe_re("(^|[^0-9])54321([^0-9]|$)");
  CHECK(std::regex_search(std::string("port 54321."), probe_re) &&
        !std::regex_search(std::string("port 543210"), probe_re));
  const auto lines = g_log.All();
  bool registered = false;
  int addr = 0, port = 0;
  for (const auto& l : lines) {
    if (l.find("registered with the server") != std::string::npos) registered = true;
    if (std::regex_search(l, dotted)) {
      ++addr;
      std::printf("  address in a log line: %s\n", l.c_str());
    }
    for (size_t i = 0; i < port_res.size(); ++i)
      if (std::regex_search(l, port_res[i])) {
        ++port;
        std::printf("  port %u in a log line: %s\n", unsigned(ports[i]), l.c_str());
      }
  }
  std::printf("  log: %zu lines\n", lines.size());
  CHECK(registered && lines.size() > 10);
  CHECK(addr == 0);
  CHECK(port == 0);
}

}  // namespace

int main() {
  WSADATA w;
  WSAStartup(MAKEWORD(2, 2), &w);
  const auto t0 = Clock::now();
  TransportGroup();
  MacVectors();
  HelloAndPing();
  SendAndReceiveRule();
  InboundRing();
  Probes();
  Held();
  RoomKept();
  Locks();
  StartAndPorts();
  // a session whose fake port is known, for the grep (the HELLO_OK port 54321 is in every Rig's answers)
  std::vector<uint16_t> ports = {54321};
  {
    Rig r;
    CHECK(r.Up() && r.Hello());
    ports.push_back(r.fake.u.port);
    r.car.SetRoom(Room(Tok(0x81), {kMe, 2}));
    r.car.SendFromGame(2, Bytes{1});
    r.Set(r.clock.load() + 1000);
    r.car.Stop();
  }
  LogHasNoAddress(ports);
  std::printf("note: %d waits, bounds summing to %d ms; run took %lld ms\n", g_waits, g_wait_bound_ms,
              (long long)std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - t0).count());
  WSACleanup();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
