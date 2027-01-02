// src/net/np_gateway.cpp - detail::RealGateway(): PCP / NAT-PMP's real way to the default gateway (PCP / NAT-PMP plan
// Task 3; design notes/specs/2026-11-26-doa4-natpmp-pcp-design.md 4.2, 4.3). See detail::Gateway in np_upnp.h.
//
// Find: the IPv4 next hop of the route to 8.8.8.8 (Windows: iphlpapi GetBestRoute, no packet is sent; with lan_hint as
// the source address, then once more without it when that fails) or the default route of /proc/net/route (POSIX,
// portmap::DefaultGatewayFromProcRoute). No gateway: no route, next hop 0.0.0.0, next hop = the destination (on-link).
// This PC's address toward it: getsockname of a UDP socket connect()ed to gateway:5351 (connect sends nothing), closed
// at once; 0.0.0.0 or the gateway's own address = no gateway.
// Open: one unconnected UDP socket on any free port (bound to 127.0.0.1 when the "gateway" is a loopback address, so a
// loopback exchange never listens on the network); Windows: SIO_UDP_CONNRESET off, as np_transport.cpp does, so an
// ICMP port unreachable from a gateway without PCP / NAT-PMP does not fail later receives with WSAECONNRESET.
// Receive: waits up to wait_ms (select / poll) for one datagram and reports its source, whoever sent it (the worker
// drops anything that is not gateway:5351). A receive error, an empty datagram or one longer than cap counts as
// nothing (POSIX reads with MSG_DONTWAIT | MSG_TRUNC) and the wait goes on to wait_ms, an error
// costing at least kErrorPauseMs, so a repeating error never spins.
// MakeNonce: Windows BCryptGenRandom (system-preferred RNG); POSIX getrandom; on failure a mix of the steady clock, the
// process id and a call counter (a nonce only has to differ between mappings).
// Wine (Proton runs the Windows exe; plan Unverified B): GetBestRoute, getsockname after a UDP connect and
// BCryptGenRandom(nullptr, ..., BCRYPT_USE_SYSTEM_PREFERRED_RNG) are implemented there (Task 3 report).
// Winsock is started by np_upnp's worker before any call; every call runs on that worker thread.
#include "np_upnp.h"

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <mstcpip.h>
#include <windows.h>
#include <iphlpapi.h>
#include <bcrypt.h>
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#if defined(__APPLE__)
#include <SystemConfiguration/SystemConfiguration.h>
#include <cstdlib>
#else
#include <sys/random.h>
#endif
#include <sys/types.h>

#include <fstream>
#include <sstream>

#include "np_posix.h"
#endif

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <string>
#include <thread>

#if defined(_WIN32) && !defined(SIO_UDP_CONNRESET)
#define SIO_UDP_CONNRESET _WSAIOW(IOC_VENDOR, 12)  // as np_transport.cpp
#endif

namespace doa4::np::upnp::detail {
namespace {

using Steady = std::chrono::steady_clock;
constexpr uint32_t kErrorPauseMs = 10;  // after a receive error, before the next look (bounded: <= wait_ms / 10 + 1)

sockaddr_in ToSockaddr(const portmap::Ipv4& ip, uint16_t port) {
  sockaddr_in a{};
  a.sin_family = AF_INET;
  a.sin_port = htons(port);
  std::memcpy(&a.sin_addr, ip.data(), 4);  // Ipv4 is in network order, byte by byte
  return a;
}

portmap::Ipv4 FromSockaddr(const sockaddr_in& a) {
  portmap::Ipv4 ip{};
  std::memcpy(ip.data(), &a.sin_addr, 4);
  return ip;
}

bool IsZero(const portmap::Ipv4& ip) { return ip == portmap::Ipv4{}; }

// This PC's address toward gw: the source address the stack picks for a UDP socket connected to gw:5351.
bool SelfToward(const portmap::Ipv4& gw, portmap::Ipv4* self) {
  const SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
  if (s == INVALID_SOCKET) return false;
  const sockaddr_in to = ToSockaddr(gw, portmap::kServerPort);
  bool ok = false;
  if (connect(s, reinterpret_cast<const sockaddr*>(&to), sizeof to) == 0) {
    sockaddr_in me{};
#if defined(_WIN32)
    int l = sizeof me;
#else
    socklen_t l = sizeof me;
#endif
    if (getsockname(s, reinterpret_cast<sockaddr*>(&me), &l) == 0 && me.sin_family == AF_INET) {
      *self = FromSockaddr(me);
      ok = !IsZero(*self) && *self != gw;
    }
  }
  closesocket(s);
  return ok;
}

#if defined(_WIN32)
bool NextHop(const std::string& lan_hint, portmap::Ipv4* gw) {
  const portmap::Ipv4 probe{8, 8, 8, 8};
  DWORD dest = 0;
  std::memcpy(&dest, probe.data(), 4);  // network order, as GetBestRoute takes it
  IN_ADDR hint{};
  DWORD src = 0;
  if (!lan_hint.empty() && inet_pton(AF_INET, lan_hint.c_str(), &hint) == 1) src = hint.s_addr;
  MIB_IPFORWARDROW row{};
  DWORD r = GetBestRoute(dest, src, &row);
  if (r != NO_ERROR && src != 0) {
    row = MIB_IPFORWARDROW{};
    r = GetBestRoute(dest, 0, &row);
  }
  if (r != NO_ERROR) return false;
  const DWORD hop = row.dwForwardNextHop;
  if (hop == 0 || hop == dest) return false;  // no next hop, or the destination is on-link
  std::memcpy(gw->data(), &hop, 4);
  return true;
}
#elif defined(__APPLE__)
bool NextHop(const std::string&, portmap::Ipv4* gw) {
  auto state = SCDynamicStoreCopyValue(nullptr, CFSTR("State:/Network/Global/IPv4"));
  if (!state) return false;
  bool valid = false;
  if (CFGetTypeID(state) == CFDictionaryGetTypeID()) {
    auto router = CFDictionaryGetValue(static_cast<CFDictionaryRef>(state), kSCPropNetIPv4Router);
    char address[INET_ADDRSTRLEN]{};
    valid = router && CFGetTypeID(router) == CFStringGetTypeID() &&
            CFStringGetCString(static_cast<CFStringRef>(router), address, sizeof(address),
                               kCFStringEncodingASCII) &&
            inet_pton(AF_INET, address, gw->data()) == 1;
  }
  CFRelease(state);
  return valid;
}
#else
bool NextHop(const std::string& lan_hint, portmap::Ipv4* gw) {
  (void)lan_hint;  // the default route of the main table; Linux picks the source address itself
  std::ifstream f("/proc/net/route");
  if (!f) return false;
  std::ostringstream text;
  text << f.rdbuf();
  const std::optional<portmap::Ipv4> g = portmap::DefaultGatewayFromProcRoute(text.str());
  if (!g) return false;
  *gw = *g;
  return true;
}
#endif

class RealGatewayImpl final : public Gateway {
 public:
  bool Find(const std::string& lan_hint, portmap::Ipv4* gateway, portmap::Ipv4* self) override {
    portmap::Ipv4 gw{}, me{};
    if (!NextHop(lan_hint, &gw) || IsZero(gw)) return false;
    if (!SelfToward(gw, &me)) return false;
    *gateway = gw;
    *self = me;
    return true;
  }

  bool Open(const portmap::Ipv4& gateway) override {
    Close();
    const SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET) return false;
    sockaddr_in local{};
    local.sin_family = AF_INET;
    local.sin_port = 0;
    local.sin_addr.s_addr = htonl(gateway[0] == 127 ? INADDR_LOOPBACK : INADDR_ANY);
    if (bind(s, reinterpret_cast<const sockaddr*>(&local), sizeof local) != 0) {
      closesocket(s);
      return false;
    }
#if defined(_WIN32)
    DWORD off = FALSE, ret = 0;
    WSAIoctl(s, SIO_UDP_CONNRESET, &off, sizeof off, nullptr, 0, &ret, nullptr, nullptr);
#endif
    sock_ = s;
    to_ = ToSockaddr(gateway, portmap::kServerPort);
    return true;
  }

  bool Send(const uint8_t* p, size_t n) override {
    if (sock_ == INVALID_SOCKET) return false;
    const auto sent = sendto(sock_, reinterpret_cast<const char*>(p), int(n), 0, reinterpret_cast<const sockaddr*>(&to_),
                             sizeof to_);
    return sent >= 0 && size_t(sent) == n;
  }

  size_t Receive(uint8_t* buf, size_t cap, uint32_t wait_ms, portmap::Ipv4* from, uint16_t* from_port) override {
    const auto deadline = Steady::now() + std::chrono::milliseconds(wait_ms);
    if (sock_ == INVALID_SOCKET) {
      std::this_thread::sleep_until(deadline);
      return 0;
    }
    for (;;) {
      const auto now = Steady::now();
      const int64_t left_ms =
          now >= deadline ? 0 : std::chrono::duration_cast<std::chrono::milliseconds>(deadline - now).count() + 1;
      if (!Readable(left_ms)) {
        if (Steady::now() >= deadline) return 0;  // nothing within wait_ms
        PauseAfterError(deadline);                // the wait itself failed: no spin
        continue;
      }
      sockaddr_in src{};
#if defined(_WIN32)
      int sl = sizeof src;
      // a datagram longer than cap fails with WSAEMSGSIZE (the error branch below)
      const auto n = recvfrom(sock_, reinterpret_cast<char*>(buf), int(cap), 0, reinterpret_cast<sockaddr*>(&src), &sl);
#else
      socklen_t sl = sizeof src;
      // MSG_DONTWAIT: Linux can report a UDP socket readable and then drop the datagram (a bad checksum, select(2)
      // BUGS); a blocking read would then sit past wait_ms and miss a queued Unmap. EAGAIN takes the error branch.
      // MSG_TRUNC: n is the datagram's real length, so one longer than cap is refused below, as Windows refuses it
      // (np_transport.cpp's ReceiveAll does the same).
      const auto n = recvfrom(sock_, buf, cap, MSG_DONTWAIT | MSG_TRUNC, reinterpret_cast<sockaddr*>(&src), &sl);
#endif
      if (n > 0 && size_t(n) <= cap && src.sin_family == AF_INET) {
        *from = FromSockaddr(src);
        *from_port = ntohs(src.sin_port);
        return size_t(n);
      }
      // an error (WSAECONNRESET from an ICMP report, WSAEMSGSIZE, POSIX EAGAIN), a datagram longer than cap (POSIX:
      // MSG_TRUNC's length) or an empty datagram: nothing
      if (Steady::now() >= deadline) return 0;
      PauseAfterError(deadline);
    }
  }

  void Close() override {
    if (sock_ != INVALID_SOCKET) closesocket(sock_);
    sock_ = INVALID_SOCKET;
  }

  portmap::Nonce MakeNonce() override {
    portmap::Nonce n{};
#if defined(_WIN32)
    if (BCryptGenRandom(nullptr, n.data(), ULONG(n.size()), BCRYPT_USE_SYSTEM_PREFERRED_RNG) >= 0 && !IsZeroNonce(n))
      return n;
#else
#if defined(__APPLE__)
    arc4random_buf(n.data(), n.size());
    if (!IsZeroNonce(n)) return n;
#else
    if (getrandom(n.data(), n.size(), 0) == ssize_t(n.size()) && !IsZeroNonce(n)) return n;
#endif
#endif
    // fallback: the steady clock, the process id and a call counter, mixed (splitmix64)
    static std::atomic<uint64_t> calls{0};
    uint64_t x = uint64_t(Steady::now().time_since_epoch().count()) ^ (uint64_t(GetCurrentProcessId()) << 32) ^
                 (++calls * 0x9E3779B97F4A7C15ull);
    for (size_t i = 0; i < n.size(); i += 8) {
      x += 0x9E3779B97F4A7C15ull;
      uint64_t z = x;
      z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
      z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
      z ^= z >> 31;
      for (size_t j = 0; j < 8 && i + j < n.size(); ++j) n[i + j] = uint8_t(z >> (8 * j));
    }
    if (IsZeroNonce(n)) n[0] = 1;
    return n;
  }

 private:
  static bool IsZeroNonce(const portmap::Nonce& n) { return n == portmap::Nonce{}; }

  static void PauseAfterError(Steady::time_point deadline) {
    const auto until = Steady::now() + std::chrono::milliseconds(kErrorPauseMs);
    std::this_thread::sleep_until(until < deadline ? until : deadline);
  }

  // The socket has a datagram (or an error) within ms; false on a timeout or a failed wait.
  bool Readable(int64_t ms) const {
#if defined(_WIN32)
    fd_set r;
    FD_ZERO(&r);
    FD_SET(sock_, &r);
    timeval tv{long(ms / 1000), long((ms % 1000) * 1000)};
    return select(0, &r, nullptr, nullptr, &tv) > 0;
#else
    pollfd p{sock_, POLLIN, 0};
    return poll(&p, 1, int(ms)) > 0;
#endif
  }

  SOCKET sock_ = INVALID_SOCKET;
  sockaddr_in to_{};
};

}  // namespace

Gateway& RealGateway() {
  static RealGatewayImpl* g = new RealGatewayImpl;  // never freed: the worker may still use it at process exit
  return *g;
}

}  // namespace doa4::np::upnp::detail
