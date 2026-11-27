// Host test for src/net/np_gateway.cpp (PCP / NAT-PMP plan Task 3): detail::RealGateway(), the real UDP 5351 way to
// the default gateway. Loopback only: a responder bound to 127.0.0.1:5351 plays the gateway, so nothing reaches the
// router; find_answers_or_declines reads this PC's real route (no packet is sent) and prints no address.
#include <windows.h>
// (windows.h stays on line 4: posix_manifest.txt's "!np_gateway" reason names that line.)
#include <winsock2.h>
#include <ws2tcpip.h>

#include <chrono>
#include <cstdio>
#include <cstring>
#include <string>
#include <thread>

#include "../../src/net/np_upnp.h"

using namespace doa4::np;
namespace pm = doa4::np::portmap;
using Clock = std::chrono::steady_clock;

static int g_checks = 0, g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)
#define CHECKF(cond, ...)                                           \
  do {                                                              \
    ++g_checks;                                                     \
    if (!(cond)) {                                                  \
      std::printf("FAIL %s:%d: %s -- ", __FILE__, __LINE__, #cond); \
      std::printf(__VA_ARGS__);                                     \
      std::printf("\n");                                            \
      std::fflush(stdout);                                          \
      ++g_failures;                                                 \
    }                                                               \
  } while (0)

static int64_t Ms(Clock::time_point t0) {
  return std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - t0).count();
}

static const pm::Ipv4 kLoop{127, 0, 0, 1};

// A UDP socket bound to 127.0.0.1:port (0 = any free port); INVALID_SOCKET when the bind fails.
static SOCKET BindLoopback(uint16_t port) {
  SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
  if (s == INVALID_SOCKET) return s;
  BOOL excl = TRUE;  // never share the port with another program's socket
  setsockopt(s, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, reinterpret_cast<const char*>(&excl), sizeof excl);
  sockaddr_in a{};
  a.sin_family = AF_INET;
  a.sin_port = htons(port);
  a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  if (bind(s, reinterpret_cast<sockaddr*>(&a), sizeof a) != 0) {
    closesocket(s);
    return INVALID_SOCKET;
  }
  return s;
}

static uint16_t PortOf(SOCKET s) {
  sockaddr_in a{};
  int l = sizeof a;
  return getsockname(s, reinterpret_cast<sockaddr*>(&a), &l) == 0 ? ntohs(a.sin_port) : 0;
}

// One datagram on s within ms (select), its length and source; -1 = none.
static int RecvWithin(SOCKET s, uint8_t* buf, int cap, int ms, sockaddr_in* from) {
  fd_set r;
  FD_ZERO(&r);
  FD_SET(s, &r);
  timeval tv{ms / 1000, (ms % 1000) * 1000};
  if (select(0, &r, nullptr, nullptr, &tv) <= 0) return -1;
  int fl = sizeof *from;
  return recvfrom(s, reinterpret_cast<char*>(buf), cap, 0, reinterpret_cast<sockaddr*>(from), &fl);
}

static void TestExchangeOnLoopback(SOCKET responder) {
  std::printf("group: exchange_on_loopback\n");
  upnp::detail::Gateway& g = upnp::detail::RealGateway();
  CHECK(g.Open(kLoop));
  const uint8_t req[12] = {0, 1, 0, 0, 0x1C, 0x20, 0x1C, 0x20, 0, 0, 0x0E, 0x10};
  CHECK(g.Send(req, sizeof req));
  uint8_t got[64] = {};
  sockaddr_in src{};
  const int n = RecvWithin(responder, got, sizeof got, 1000, &src);
  CHECKF(n == 12 && std::memcmp(got, req, 12) == 0, "the responder got %d bytes", n);
  uint8_t reply[16];
  for (int i = 0; i < 16; ++i) reply[i] = uint8_t(0x80 + i);
  if (n > 0) sendto(responder, reinterpret_cast<const char*>(reply), 16, 0, reinterpret_cast<sockaddr*>(&src), sizeof src);
  uint8_t buf[1100] = {};
  pm::Ipv4 from{};
  uint16_t from_port = 0;
  const size_t r = g.Receive(buf, sizeof buf, 1000, &from, &from_port);
  CHECKF(r == 16 && std::memcmp(buf, reply, 16) == 0, "Receive returned %zu bytes", r);
  CHECKF(from == kLoop && from_port == pm::kServerPort, "from %u.%u.%u.%u:%u", from[0], from[1], from[2], from[3],
         unsigned(from_port));
  g.Close();
}

static void TestOtherSourceReported(SOCKET responder) {
  std::printf("group: other_source_reported\n");
  upnp::detail::Gateway& g = upnp::detail::RealGateway();
  CHECK(g.Open(kLoop));
  const uint8_t req[2] = {0, 0};
  CHECK(g.Send(req, sizeof req));
  uint8_t got[64];
  sockaddr_in src{};
  const int n = RecvWithin(responder, got, sizeof got, 1000, &src);  // the gateway socket's own port
  CHECKF(n == 2, "the responder got %d bytes", n);
  SOCKET other = BindLoopback(0);
  const uint16_t other_port = PortOf(other);
  CHECK(other != INVALID_SOCKET && other_port != 0 && other_port != pm::kServerPort);
  const uint8_t junk[8] = {0, 128, 0, 0, 1, 2, 3, 4};
  if (n > 0 && other != INVALID_SOCKET)
    sendto(other, reinterpret_cast<const char*>(junk), 8, 0, reinterpret_cast<sockaddr*>(&src), sizeof src);
  uint8_t buf[1100] = {};
  pm::Ipv4 from{};
  uint16_t from_port = 0;
  const size_t r = g.Receive(buf, sizeof buf, 1000, &from, &from_port);
  CHECKF(r == 8 && from == kLoop && from_port == other_port, "Receive %zu bytes from port %u (the other socket: %u)", r,
         unsigned(from_port), unsigned(other_port));
  if (other != INVALID_SOCKET) closesocket(other);
  g.Close();
}

// A datagram Receive must count as nothing (first_len bytes: 1,200 > cap = WSAEMSGSIZE on Windows, MSG_TRUNC's
// length on POSIX; or 0 bytes) arrives first, the real 16-byte reply about 100 ms later: Receive keeps waiting and
// returns the reply (fix round 1 M3: the keep-waiting branch reached without a fault double).
static void TestBadDatagramThenReply(SOCKET responder, int first_len) {
  std::printf("group: bad_datagram_then_reply (%d bytes first)\n", first_len);
  upnp::detail::Gateway& g = upnp::detail::RealGateway();
  CHECK(g.Open(kLoop));
  const uint8_t req[2] = {0, 0};
  CHECK(g.Send(req, sizeof req));
  uint8_t got[64];
  sockaddr_in src{};
  const int n = RecvWithin(responder, got, sizeof got, 1000, &src);  // the gateway socket's own port
  CHECKF(n == 2, "the responder got %d bytes", n);
  static uint8_t big[1200];
  for (int i = 0; i < 1200; ++i) big[i] = uint8_t(i);
  uint8_t reply[16];
  for (int i = 0; i < 16; ++i) reply[i] = uint8_t(0x40 + i);
  const auto t = Clock::now();
  if (n > 0) {
    sendto(responder, reinterpret_cast<const char*>(big), first_len, 0, reinterpret_cast<sockaddr*>(&src), sizeof src);
  }
  std::thread later([&] {
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    if (n > 0) sendto(responder, reinterpret_cast<const char*>(reply), 16, 0, reinterpret_cast<sockaddr*>(&src), sizeof src);
  });
  uint8_t buf[1100] = {};
  pm::Ipv4 from{};
  uint16_t from_port = 0;
  const size_t r = g.Receive(buf, sizeof buf, 1000, &from, &from_port);
  const int64_t took = Ms(t);
  later.join();
  CHECKF(r == 16 && std::memcmp(buf, reply, 16) == 0 && from == kLoop && from_port == pm::kServerPort,
         "Receive returned %zu bytes after %lld ms", r, (long long)took);
  CHECKF(took >= 80 && took < 900, "Receive took %lld ms (the reply was sent at about 100)", (long long)took);
  g.Close();
}

// Nobody on 127.0.0.1:5351: the send draws an ICMP port unreachable. Receive must count it as nothing and wait out
// its wait_ms, twice in a row (no error that repeats at once).
static void TestConnresetCountsAsNothing() {
  std::printf("group: connreset_counts_as_nothing\n");
  upnp::detail::Gateway& g = upnp::detail::RealGateway();
  CHECK(g.Open(kLoop));
  const uint8_t req[12] = {0, 1, 0, 0, 0x1C, 0x20, 0x1C, 0x20, 0, 0, 0x0E, 0x10};
  CHECK(g.Send(req, sizeof req));
  std::this_thread::sleep_for(std::chrono::milliseconds(50));  // the ICMP report is back before the first Receive
  for (int round = 1; round <= 2; ++round) {
    uint8_t buf[1100];
    pm::Ipv4 from{};
    uint16_t from_port = 0;
    const auto t = Clock::now();
    const size_t r = g.Receive(buf, sizeof buf, 200, &from, &from_port);
    const int64_t took = Ms(t);
    CHECKF(r == 0, "round %d: Receive returned %zu", round, r);
    CHECKF(took >= 150 && took < 450, "round %d: Receive took %lld ms (wait 200)", round, (long long)took);
    std::printf("info: round %d: Receive returned %zu after %lld ms\n", round, r, (long long)took);
    CHECK(g.Send(req, sizeof req));  // another report for the second round
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
  }
  g.Close();
}

static void TestNonceDiffers() {
  std::printf("group: nonce_differs\n");
  upnp::detail::Gateway& g = upnp::detail::RealGateway();
  const pm::Nonce a = g.MakeNonce(), b = g.MakeNonce();
  const pm::Nonce zero{};
  CHECK(a != b);
  CHECK(a != zero && b != zero);
}

static void TestFindAnswersOrDeclines() {
  std::printf("group: find_answers_or_declines\n");
  upnp::detail::Gateway& g = upnp::detail::RealGateway();
  const pm::Ipv4 zero{};
  pm::Ipv4 gw{}, self{};
  const bool found = g.Find("", &gw, &self);
  CHECKF(!found || (gw != zero && self != zero && gw != self), "found, with a zero or equal address");
  std::printf("info: Find(\"\") %s\n", found ? "found a gateway and this PC's address toward it" : "found no gateway");
  // a hint that is no address of this PC: the hint is dropped (Windows: the second GetBestRoute), same answer
  pm::Ipv4 gw2{}, self2{};
  const bool found2 = g.Find("192.0.2.77", &gw2, &self2);
  CHECKF(found2 == found && (!found || (gw2 == gw && self2 == self)), "Find with a foreign hint answered differently");
  pm::Ipv4 gw3{}, self3{};
  const bool found3 = g.Find("not an address", &gw3, &self3);
  CHECKF(found3 == found && (!found || (gw3 == gw && self3 == self)), "Find with a bad hint answered differently");
  if (found) {
    // production's hint: UPnP's LAN address, i.e. this PC's own address (fix round 1 M6)
    pm::Ipv4 gw4{}, self4{};
    const bool found4 = g.Find(pm::Ipv4Text(self), &gw4, &self4);
    CHECKF(found4 && gw4 == gw && self4 == self, "Find with this PC's own address as the hint answered differently");
  }
}

int main() {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  const auto t0 = Clock::now();
  WSADATA w;
  CHECK(WSAStartup(MAKEWORD(2, 2), &w) == 0);
  SOCKET responder = BindLoopback(pm::kServerPort);
  if (responder == INVALID_SOCKET) {
    std::printf("SKIP: 5351 busy\n");
    ++g_checks;
    ++g_failures;  // never a silent pass
  } else {
    TestExchangeOnLoopback(responder);
    TestOtherSourceReported(responder);
    TestBadDatagramThenReply(responder, 1200);
    TestBadDatagramThenReply(responder, 0);
    closesocket(responder);
    TestConnresetCountsAsNothing();
  }
  TestNonceDiffers();
  TestFindAnswersOrDeclines();
  WSACleanup();
  std::printf("info: run time %lld ms\n", (long long)Ms(t0));
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  std::fflush(stdout);
  return g_failures ? 1 : 0;
}
