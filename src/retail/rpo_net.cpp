// The game's datagrams and addresses under DOA4_RP=online (rpo_net.h). Pure: the host test builds this file with
// rpo_addr.cpp and rp_rules.cpp (for the proof's offline XNADDR).
#include "rpo_net.h"
#if defined(DOA4_ROLLBACK)
#include <rex/types.h>
#endif
#include "rollback/rb_announce.h"

#include <algorithm>
#include <cstring>

#include "rp_rules.h"
#include "rpo_addr.h"

namespace doa4::rpo::net {
namespace {

// [at, at + len) lies wholly inside guest memory (64-bit sum: no wrap). A null pointer is never in range.
bool In(const GuestMemory& m, uint32_t at, uint32_t len) {
  return m.base != nullptr && at != 0 && uint64_t(at) + len <= m.size;
}
uint32_t Get32(const uint8_t* p) {
  return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | uint32_t(p[3]);
}
void Put32(uint8_t* p, uint32_t v) {
  p[0] = uint8_t(v >> 24);
  p[1] = uint8_t(v >> 16);
  p[2] = uint8_t(v >> 8);
  p[3] = uint8_t(v);
}
void Put16(uint8_t* p, uint16_t v) {
  p[0] = uint8_t(v >> 8);
  p[1] = uint8_t(v);
}

// A current room member or this player: the numbers whose addresses the address answers translate.
bool Known(const CarrierPort& port, uint32_t n) { return n != 0 && (port.IsMember(n) || n == port.Self()); }

std::optional<uint32_t> SendTo(std::span<const uint32_t> a, const GuestMemory& m, CarrierPort& port) {
  if (a.size() < 7) return std::nullopt;
  const uint32_t buf = a[2], len = a[3], to = a[5];
  if (!In(m, to, kSockaddrSize)) return std::nullopt;
  const std::optional<uint32_t> n = NumberOfGameAddress(Get32(m.base + to + 4));
  if (n && port.IsMember(*n)) {
    if (len != 0 && !In(m, buf, len)) return std::nullopt;
    port.Send(*n, std::span<const uint8_t>(len != 0 ? m.base + buf : nullptr, len));
  }
  return len;  // always the length (design 7.2)
}

std::optional<uint32_t> RecvFrom(std::span<const uint32_t> a, const GuestMemory& m, CarrierPort& port,
                                 ThreadState& t) {
  if (a.size() < 7) return std::nullopt;
  const uint32_t buf = a[2], cap = a[3], from = a[5], fromlen = a[6];
  // every target is checked before a datagram is taken, so none is taken and then lost
  if ((cap != 0 && !In(m, buf, cap)) || (from != 0 && !In(m, from, kSockaddrSize)) ||
      (fromlen != 0 && !In(m, fromlen, 4))) {
    return std::nullopt;
  }
  std::vector<uint8_t> d;
  uint32_t sender = 0;
  if (!port.Recv(&d, &sender)) {
    t.would_block = true;
    return 0xFFFFFFFFu;  // -1; WSAGetLastError then answers kWouldBlock
  }
  const uint32_t n = uint32_t(std::min<size_t>(d.size(), cap));
  if (n != 0) {
    DOA4_RB_ANNOUNCE(m.base + buf, n);
    std::memcpy(m.base + buf, d.data(), n);
  }
  if (from != 0) {
    uint8_t sock[kSockaddrSize]{};
    Put16(sock, kAfInet);
    Put16(sock + 2, kGamePort);
    Put32(sock + 4, GameAddressOf(sender));
    DOA4_RB_ANNOUNCE(m.base + from, kSockaddrSize);
    std::memcpy(m.base + from, sock, kSockaddrSize);
  }
  if (fromlen != 0) {
    DOA4_RB_ANNOUNCE(m.base + fromlen, 4);
    Put32(m.base + fromlen, kSockaddrSize);
  }
  t.would_block = false;
  return n;
}

}  // namespace

std::optional<uint32_t> Answer(std::string_view name, std::span<const uint32_t> a, GuestMemory m, CarrierPort& port,
                               ThreadState& t) {
  if (name == "NetDll_WSAGetLastError") {
    if (!t.last_was_ours) return std::nullopt;
    return t.would_block ? kWouldBlock : 0u;
  }
  t.last_was_ours = false;  // every other export name
  t.would_block = false;
  if (name == "NetDll_sendto") {
    const std::optional<uint32_t> r = SendTo(a, m, port);
    t.last_was_ours = r.has_value();
    return r;
  }
  if (name == "NetDll_recvfrom") {
    const std::optional<uint32_t> r = RecvFrom(a, m, port, t);
    t.last_was_ours = r.has_value();
    return r;
  }
  if (name == "NetDll_XNetGetTitleXnAddr") {
    if (a.size() < 2 || !In(m, a[1], 36)) return std::nullopt;
    const uint32_t self = port.Self();
    const std::array<uint8_t, 36> x = self != 0 ? XnAddrOf(self) : rp::XnAddrBytes(1);
    DOA4_RB_ANNOUNCE(m.base + a[1], x.size());
    std::memcpy(m.base + a[1], x.data(), x.size());
    return rp::kXnAddrStatus;
  }
  if (name == "NetDll_XNetXnAddrToInAddr") {
    if (a.size() < 4 || !In(m, a[1], 36)) return std::nullopt;
    std::array<uint8_t, 36> x{};
    std::memcpy(x.data(), m.base + a[1], x.size());
    const std::optional<uint32_t> n = NumberOfXnAddr(std::span<const uint8_t, 36>(x));
    if (!n || !Known(port, *n)) return kSdkFailure;
    if (!In(m, a[3], 4)) return std::nullopt;
    DOA4_RB_ANNOUNCE(m.base + a[3], 4);
    Put32(m.base + a[3], GameAddressOf(*n));
    return 0u;
  }
  if (name == "NetDll_XNetInAddrToXnAddr") {
    if (a.size() < 3) return std::nullopt;
    const std::optional<uint32_t> n = NumberOfGameAddress(a[1]);
    if (!n || !Known(port, *n)) return kSdkFailure;
    if (!In(m, a[2], 36)) return std::nullopt;
    const std::array<uint8_t, 36> x = XnAddrOf(*n);
    DOA4_RB_ANNOUNCE(m.base + a[2], x.size());
    std::memcpy(m.base + a[2], x.data(), x.size());
    return 0u;
  }
  return std::nullopt;
}

bool Owns(std::string_view name) {
  return name == "NetDll_sendto" || name == "NetDll_recvfrom" || name == "NetDll_WSAGetLastError" ||
         name == "NetDll_XNetGetTitleXnAddr" || name == "NetDll_XNetXnAddrToInAddr" ||
         name == "NetDll_XNetInAddrToXnAddr";
}

Address AnswerAddress(Route route, rex::xam::LiveEndpoint) {
  if (route == Route::kBind) return Address{Kind::kUse, rex::xam::LiveEndpoint{kLoopback, 0}};
  return Address{};
}

}  // namespace doa4::rpo::net
