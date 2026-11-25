// Host test for the game's datagrams and addresses under DOA4_RP=online (src/retail/rpo_net.h, rpo_net.cpp; real online
// plan Task 14). Built and run by run_rpo_net_test.bat with rpo_addr.cpp and rp_rules.cpp. Writes no file, opens no
// socket.
//
// The fakes: a CarrierPort that records every Send and hands out queued datagrams, and guest memory as a host buffer of
// 64 KiB (GuestMemory base + size) with guest addresses inside it. Expected bytes are written out here from WIRE.md W3
// and the SDK's XSOCKADDR_IN (xsocket.h:42-50), never through rpo_addr. Player numbers whose bytes are not their own
// reverse (3, 0x010203) so a byte-order slip fails.

#include "../../src/retail/rpo_net.h"

#include <cstdio>
#include <cstring>
#include <deque>
#include <optional>
#include <set>
#include <string>
#include <utility>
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

namespace net = doa4::rpo::net;
using Bytes = std::vector<uint8_t>;

struct FakePort : net::CarrierPort {
  std::set<uint32_t> members;
  uint32_t self = 0;
  std::vector<std::pair<uint32_t, Bytes>> sent;
  std::deque<std::pair<uint32_t, Bytes>> inbox;
  int recv_calls = 0;
  bool Send(uint32_t to, std::span<const uint8_t> d) override {
    sent.emplace_back(to, Bytes(d.begin(), d.end()));
    return true;
  }
  bool Recv(Bytes* d, uint32_t* from) override {
    ++recv_calls;
    if (inbox.empty()) return false;
    *from = inbox.front().first;
    *d = inbox.front().second;
    inbox.pop_front();
    return true;
  }
  bool IsMember(uint32_t n) const override { return members.count(n) != 0; }
  uint32_t Self() const override { return self; }
};

struct Guest {
  Bytes mem = Bytes(0x10000, 0xEE);
  net::GuestMemory View() { return net::GuestMemory{mem.data(), uint32_t(mem.size())}; }
  void Put32(uint32_t at, uint32_t v) {
    mem[at] = uint8_t(v >> 24), mem[at + 1] = uint8_t(v >> 16), mem[at + 2] = uint8_t(v >> 8), mem[at + 3] = uint8_t(v);
  }
  uint32_t Get32(uint32_t at) const {
    return uint32_t(mem[at]) << 24 | uint32_t(mem[at + 1]) << 16 | uint32_t(mem[at + 2]) << 8 | mem[at + 3];
  }
  // an XSOCKADDR_IN at `at`: family 2, port, address (all big-endian)
  void Sockaddr(uint32_t at, uint32_t address, uint16_t port) {
    mem[at] = 0, mem[at + 1] = 2;
    mem[at + 2] = uint8_t(port >> 8), mem[at + 3] = uint8_t(port);
    Put32(at + 4, address);
    std::memset(&mem[at + 8], 0, 8);
  }
  Bytes Slice(uint32_t at, uint32_t n) const { return Bytes(mem.begin() + at, mem.begin() + at + n); }
};

// WIRE.md W3 for player 3 and player 0x010203, written out
static const uint8_t kX3[36] = {0x0A, 0, 0, 3, 0x0A, 0, 0, 3, 0x03, 0xE8, 0x02, 0x44, 0x34, 0, 0, 3, 0, 0, 0, 3,
                                0,    0, 0, 0, 0,    0, 0, 0, 0,    0,    0,    0,    0x01, 0, 0, 0};
static const uint8_t kX10203[36] = {0x0A, 1, 2, 3, 0x0A, 1, 2, 3, 0x03, 0xE8, 0x02, 0x44, 0x34, 1, 2, 3, 0, 1, 2, 3,
                                    0,    0, 0, 0, 0,    0, 0, 0, 0,    0,    0,    0,    0x01, 0, 0, 0};
// rp_rules.h's copy 1 record (10.99.0.1 twice, 03 E8, CC x5 01, 10.99.0.1, 12 zeros, 01, 3 zeros)
static const uint8_t kCopy1[36] = {0x0A, 0x63, 0, 1, 0x0A, 0x63, 0, 1, 0x03, 0xE8, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 1,
                                   0x0A, 0x63, 0, 1, 0,    0,    0, 0, 0,    0,    0,    0,    0,    0,    0,    0,
                                   0x01, 0,    0, 0};

static std::optional<uint32_t> Call(const char* name, std::vector<uint32_t> args, Guest& g, FakePort& p,
                                    net::ThreadState& t) {
  return net::Answer(name, args, g.View(), p, t);
}

int main() {
  constexpr uint32_t kBuf = 0x1000, kTo = 0x2000, kFrom = 0x2100, kLen = 0x2200, kX = 0x3000, kIn = 0x3100;
  {  // sendto a member's game address: the length, and the port saw Send with the bytes
    Guest g;
    FakePort p;
    p.members = {3};
    net::ThreadState t;
    const Bytes payload = {0x11, 0x22, 0x33, 0x44, 0x55};
    std::memcpy(&g.mem[kBuf], payload.data(), payload.size());
    g.Sockaddr(kTo, 0x0A000003, 1000);
    const auto r = Call("NetDll_sendto", {0, 7, kBuf, 5, 0, kTo, 16}, g, p, t);
    CHECK(r == std::optional<uint32_t>(5));
    CHECK(p.sent.size() == 1 && p.sent[0].first == 3 && p.sent[0].second == payload);
    CHECK(t.last_was_ours && !t.would_block);
    // to 10.9.9.9 (player 0x090909, not a member): the length all the same, nothing sent
    g.Sockaddr(kTo, 0x0A090909, 1000);
    CHECK(Call("NetDll_sendto", {0, 7, kBuf, 5, 0, kTo, 16}, g, p, t) == std::optional<uint32_t>(5));
    CHECK(p.sent.size() == 1);
    // a member's number in an address outside 10/8 (127.0.0.3): not a game address, nothing sent
    g.Sockaddr(kTo, 0x7F000003, 1000);
    CHECK(Call("NetDll_sendto", {0, 7, kBuf, 5, 0, kTo, 16}, g, p, t) == std::optional<uint32_t>(5));
    CHECK(p.sent.size() == 1);
    // ourselves is not a member: not sent
    p.self = 4;
    g.Sockaddr(kTo, 0x0A000004, 1000);
    CHECK(Call("NetDll_sendto", {0, 7, kBuf, 5, 0, kTo, 16}, g, p, t) == std::optional<uint32_t>(5));
    CHECK(p.sent.size() == 1);
    // a destination pointer past guest memory: no value (the SDK's own path), nothing touched
    CHECK(!Call("NetDll_sendto", {0, 7, kBuf, 5, 0, 0xFFF8, 16}, g, p, t).has_value());
    CHECK(!t.last_was_ours);
    // a member but the buffer runs past guest memory: no value, nothing sent
    g.Sockaddr(kTo, 0x0A000003, 1000);
    CHECK(!Call("NetDll_sendto", {0, 7, 0xFFFE, 5, 0, kTo, 16}, g, p, t).has_value() && p.sent.size() == 1);
  }
  {  // recvfrom with nothing waiting: -1, then WSAGetLastError 10035; repeated, still 10035
    Guest g;
    FakePort p;
    net::ThreadState t;
    const Bytes before = g.Slice(kBuf, 64);
    CHECK(Call("NetDll_recvfrom", {0, 7, kBuf, 64, 0, kFrom, kLen}, g, p, t) == std::optional<uint32_t>(0xFFFFFFFFu));
    CHECK(g.Slice(kBuf, 64) == before && p.recv_calls == 1);
    CHECK(Call("NetDll_WSAGetLastError", {}, g, p, t) == std::optional<uint32_t>(10035));
    CHECK(Call("NetDll_WSAGetLastError", {}, g, p, t) == std::optional<uint32_t>(10035));
    // another export name in between: WSAGetLastError is not answered (the SDK's)
    CHECK(Call("NetDll_recvfrom", {0, 7, kBuf, 64, 0, kFrom, kLen}, g, p, t) == std::optional<uint32_t>(0xFFFFFFFFu));
    CHECK(!Call("NetDll_select", {0, 1, 2, 3, 4}, g, p, t).has_value());
    CHECK(!Call("NetDll_WSAGetLastError", {}, g, p, t).has_value());
    // a fresh thread state: not answered either
    net::ThreadState fresh;
    CHECK(!Call("NetDll_WSAGetLastError", {}, g, p, fresh).has_value());
    // a datagram from 3: its bytes, source 10.0.0.3 port 1000, fromlen 16; WSAGetLastError then 0
    p.inbox.push_back({3, {0xA1, 0xB2, 0xC3}});
    g.Put32(kLen, 0x99);
    CHECK(Call("NetDll_recvfrom", {0, 7, kBuf, 64, 0, kFrom, kLen}, g, p, t) == std::optional<uint32_t>(3));
    CHECK(g.Slice(kBuf, 3) == (Bytes{0xA1, 0xB2, 0xC3}) && g.mem[kBuf + 3] == 0xEE);
    CHECK(g.Slice(kFrom, 16) == (Bytes{0, 2, 0x03, 0xE8, 10, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0}));
    CHECK(g.Get32(kLen) == 16);
    CHECK(Call("NetDll_WSAGetLastError", {}, g, p, t) == std::optional<uint32_t>(0));
    // from 0x010203: source 10.1.2.3; a datagram longer than the buffer is cut to it
    p.inbox.push_back({0x010203, {1, 2, 3, 4, 5, 6}});
    CHECK(Call("NetDll_recvfrom", {0, 7, kBuf, 4, 0, kFrom, 0}, g, p, t) == std::optional<uint32_t>(4));
    CHECK(g.Slice(kBuf, 5) == (Bytes{1, 2, 3, 4, 0xEE}) && g.Slice(kFrom + 4, 4) == (Bytes{10, 1, 2, 3}));
    // a from pointer past guest memory: no value and NO datagram taken (it stays for the next call)
    p.inbox.push_back({3, {9}});
    const int calls = p.recv_calls;
    CHECK(!Call("NetDll_recvfrom", {0, 7, kBuf, 64, 0, 0xFFF8, kLen}, g, p, t).has_value());
    CHECK(p.recv_calls == calls && p.inbox.size() == 1);
  }
  {  // XNetGetTitleXnAddr: W3 of Self(); Self() 0: the proof's copy-1 record; status 0xE4
    Guest g;
    FakePort p;
    net::ThreadState t;
    p.self = 0x010203;
    CHECK(Call("NetDll_XNetGetTitleXnAddr", {0, kX}, g, p, t) == std::optional<uint32_t>(0xE4));
    CHECK(g.Slice(kX, 36) == Bytes(kX10203, kX10203 + 36));
    p.self = 0;
    CHECK(Call("NetDll_XNetGetTitleXnAddr", {0, kX}, g, p, t) == std::optional<uint32_t>(0xE4));
    CHECK(g.Slice(kX, 36) == Bytes(kCopy1, kCopy1 + 36));
    CHECK(!Call("NetDll_XNetGetTitleXnAddr", {0, 0xFFF0}, g, p, t).has_value());
  }
  {  // XNetInAddrToXnAddr / XNetXnAddrToInAddr: a member or ourselves; anything else the SDK body's 1, nothing written
    Guest g;
    FakePort p;
    net::ThreadState t;
    p.self = 0x010203;
    const Bytes untouched = g.Slice(kX, 36);
    CHECK(Call("NetDll_XNetInAddrToXnAddr", {0, 0x0A000003, kX, 0}, g, p, t) == std::optional<uint32_t>(1));
    CHECK(g.Slice(kX, 36) == untouched);  // 3 is not a member yet
    p.members = {3};
    CHECK(Call("NetDll_XNetInAddrToXnAddr", {0, 0x0A000003, kX, 0}, g, p, t) == std::optional<uint32_t>(0));
    CHECK(g.Slice(kX, 36) == Bytes(kX3, kX3 + 36));
    CHECK(Call("NetDll_XNetInAddrToXnAddr", {0, 0x0A010203, kX, 0}, g, p, t) == std::optional<uint32_t>(0));
    CHECK(g.Slice(kX, 36) == Bytes(kX10203, kX10203 + 36));  // ourselves
    CHECK(Call("NetDll_XNetInAddrToXnAddr", {0, 0x0A000005, kX, 0}, g, p, t) == std::optional<uint32_t>(1));
    CHECK(Call("NetDll_XNetInAddrToXnAddr", {0, 0x0B000003, kX, 0}, g, p, t) == std::optional<uint32_t>(1));
    // the reverse: member 3's XNADDR gives 10.0.0.3, written big-endian
    std::memcpy(&g.mem[kX], kX3, 36);
    g.Put32(kIn, 0);
    CHECK(Call("NetDll_XNetXnAddrToInAddr", {0, kX, 0, kIn}, g, p, t) == std::optional<uint32_t>(0));
    CHECK(g.Slice(kIn, 4) == (Bytes{10, 0, 0, 3}));
    p.members.clear();
    g.Put32(kIn, 0x55555555);
    CHECK(Call("NetDll_XNetXnAddrToInAddr", {0, kX, 0, kIn}, g, p, t) == std::optional<uint32_t>(1));
    CHECK(g.Get32(kIn) == 0x55555555);
    std::memcpy(&g.mem[kX], kCopy1, 36);  // the proof's record is not a player's
    p.members = {1};
    CHECK(Call("NetDll_XNetXnAddrToInAddr", {0, kX, 0, kIn}, g, p, t) == std::optional<uint32_t>(1));
    CHECK(!Call("NetDll_XNetXnAddrToInAddr", {0, 0xFFF0, 0, kIn}, g, p, t).has_value());
  }
  {  // the address hook: bind -> 127.0.0.1 port 0 for any endpoint; the other routes unchanged (no answer)
    const rex::kernel::xam::LiveEndpoint e{0x0A000003, 1000};
    const net::Address b = net::AnswerAddress(net::Route::kBind, e);
    CHECK(b.kind == net::Kind::kUse && b.endpoint.address == 0x7F000001 && b.endpoint.port == 0);
    const net::Address b0 = net::AnswerAddress(net::Route::kBind, rex::kernel::xam::LiveEndpoint{0, 7301});
    CHECK(b0.kind == net::Kind::kUse && b0.endpoint.address == 0x7F000001 && b0.endpoint.port == 0);
    CHECK(net::AnswerAddress(net::Route::kSendTo, e).kind == net::Kind::kNoAnswer);
    CHECK(net::AnswerAddress(net::Route::kRecvFrom, e).kind == net::Kind::kNoAnswer);
  }
  {  // the exports Answer owns (NetHook ends there for them under online); the rest go on to the proof's answers
    for (const char* n : {"NetDll_sendto", "NetDll_recvfrom", "NetDll_WSAGetLastError", "NetDll_XNetGetTitleXnAddr",
                          "NetDll_XNetXnAddrToInAddr", "NetDll_XNetInAddrToXnAddr"}) {
      CHECK(net::Owns(n));
    }
    for (const char* n : {"NetDll_bind", "NetDll_XNetQosListen", "NetDll_XNetQosLookup", "NetDll_select", "sendto"}) {
      CHECK(!net::Owns(n));
    }
  }
  {  // an export this file does not answer: no value, and it clears last_was_ours
    Guest g;
    FakePort p;
    net::ThreadState t{true, true};
    CHECK(!Call("NetDll_bind", {0, 7, kTo, 16}, g, p, t).has_value() && !t.last_was_ours);
  }
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
