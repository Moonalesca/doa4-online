// src/net/np_upnp.cpp - see np_upnp.h. Ported from DOA2U net_upnp.c (doa2u-release 6c35c7b, doa2u/src/online/), with:
// a lease of 3600 s instead of a permanent one (a crashed game leaves at most an hour-long mapping; a router that only
// takes permanent leases, UPnP error 725, gets one, as miniupnpc's upnpcommands.h lists); the job queue as one worker
// thread instead of one thread per request; Shutdown capped at max_ms (the 5 s shutdown watchdog, #0321); the IGD
// verdict kept in its own variable (DOA2U compared it after AddPortMapping had overwritten it); the renewal re-adds the
// same mapping and retries (final review R2-I1). The router calls go through detail::Router (the host test's fake);
// built with DOA4_UPNP_NO_MINIUPNPC (the host test) there is no miniupnpc router. PCP / NAT-PMP plan Task 2: the second
// step (PCP, then NAT-PMP) after a UPnP failure, through detail::Gateway; the packets are np_portmap_pure's.
#include "np_upnp.h"

#include "np_rules.h"  // rules::IsPublicIpv4

#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#endif

#include <algorithm>
#include <array>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <deque>
#include <mutex>
#include <thread>

#ifndef DOA4_UPNP_NO_MINIUPNPC
#include "miniupnpc.h"
#include "upnpcommands.h"
#include "upnperrors.h"
#endif

namespace doa4::np::upnp {
namespace {

using Steady = std::chrono::steady_clock;
constexpr const char* kPermanent = "0";
constexpr int kOnlyPermanentLeases = 725;  // UPnP error OnlyPermanentLeasesSupported (upnpcommands.h)

#ifndef DOA4_UPNP_NO_MINIUPNPC
constexpr const char* kDescription = "DOA4 PC online play";

class MiniupnpcRouter final : public detail::Router {
 public:
  detail::Igd Discover(std::string* lan, std::string* external) override {
    Forget();
    int err = 0;
    UPNPDev* devlist = upnpDiscover(2000, nullptr, nullptr, UPNP_LOCAL_PORT_ANY, 0, 2, &err);
    if (!devlist) return detail::Igd::kNoDevice;
    char l[64] = {0}, wan[64] = {0}, ext[64] = {0};
    const int igd = UPNP_GetValidIGD(devlist, &urls_, &data_, l, sizeof l, wan, sizeof wan);
    freeUPNPDevlist(devlist);
    *lan = l;
    if (igd != UPNP_CONNECTED_IGD && igd != UPNP_PRIVATEIP_IGD) {
      if (igd != UPNP_NO_IGD) FreeUPNPUrls(&urls_);  // set for every non-zero answer (miniupnpc.h)
      return igd == UPNP_NO_IGD ? detail::Igd::kNotIgd : detail::Igd::kDown;
    }
    have_ = true;
    if (UPNP_GetExternalIPAddress(urls_.controlURL, data_.first.servicetype, ext) != UPNPCOMMAND_SUCCESS) ext[0] = 0;
    if (!ext[0] && wan[0]) std::snprintf(ext, sizeof ext, "%s", wan);
    *external = ext;
    return igd == UPNP_PRIVATEIP_IGD ? detail::Igd::kPrivate : detail::Igd::kConnected;
  }
  int Add(uint16_t port, const std::string& lan, const char* lease) override {
    if (!have_) return -1;
    const std::string p = std::to_string(port);
    const int r = UPNP_AddPortMapping(urls_.controlURL, data_.first.servicetype, p.c_str(), p.c_str(), lan.c_str(), kDescription,
                                      "UDP", nullptr, lease);
    return r == UPNPCOMMAND_SUCCESS ? 0 : r;
  }
  void Delete(uint16_t port) override {
    if (!have_) return;
    const std::string p = std::to_string(port);
    UPNP_DeletePortMapping(urls_.controlURL, data_.first.servicetype, p.c_str(), "UDP", nullptr);
  }
  void Forget() override {
    if (have_) FreeUPNPUrls(&urls_);
    have_ = false;
  }

 private:
  UPNPUrls urls_{};
  IGDdatas data_{};
  bool have_ = false;
};
std::string ErrorText(int r) {
  const char* s = r > 0 ? strupnperror(r) : nullptr;
  return std::to_string(r) + ": " + (s ? s : "?");
}
#else
std::string ErrorText(int r) { return std::to_string(r); }
#endif

#ifdef DOA4_UPNP_NO_MINIUPNPC
// The host test's build has no real gateway (np_gateway.cpp is not linked there): a test that sets none gets a null
// gateway that finds none, so the second step ends "no gateway found" and nothing dereferences null.
class NoGateway final : public detail::Gateway {
 public:
  bool Find(const std::string&, portmap::Ipv4*, portmap::Ipv4*) override { return false; }
  bool Open(const portmap::Ipv4&) override { return false; }
  bool Send(const uint8_t*, size_t) override { return false; }
  size_t Receive(uint8_t*, size_t, uint32_t, portmap::Ipv4*, uint16_t*) override { return 0; }
  void Close() override {}
  portmap::Nonce MakeNonce() override { return {}; }
};
#endif

struct Job {
  uint16_t port = 0;  // 0 = unmap, else map that port
  Methods methods;
};

// Shared between the callers and the worker. Allocated once and never freed: a worker still waiting on a slow router
// when the process exits must not find this destroyed by static destructors.
struct Shared {
  std::mutex mu;
  std::condition_variable cv;
  std::deque<Job> jobs;
  bool worker_running = false;  // a worker thread exists; it ends when no job is left
  Result res;
  detail::Router* router = nullptr;  // the test's; else the miniupnpc one
  detail::Gateway* gateway = nullptr;  // the test's; else the real one (np_gateway.cpp)
  detail::Timing timing;
  // ---- worker only (one worker at a time: worker_running is set and cleared under mu) ----
  bool have_session = false;  // Discover succeeded and no Forget since
  std::string lan;
  bool mapped = false;
  bool leased = false;  // mapped with a lease (not UPnP's permanent fallback): renewed by the worker
  bool retrying = false;  // a renewal failed: the next attempt is at retry_due
  Steady::time_point mapped_at{}, lease_end{}, retry_due{};
  uint16_t mapped_port = 0;
  Method method = Method::kNone;  // what holds mapped_port
  // PCP / NAT-PMP: the gateway and this PC's address toward it (Find), the outside address (0.0.0.0 = unknown), the
  // PCP nonce of the mapping (renewals and the delete reuse it), the outside port the router gave.
  portmap::Ipv4 gw{}, self{}, external_addr{};
  portmap::Nonce nonce{};
  uint16_t external_port = 0;
  // Per mapping: UPnP = timing.renew_ms / timing.lease_ms; PCP / NAT-PMP = RenewDelayMs(g) / g * 1000 with
  // g = min(granted, kLeaseSeconds) (plan Deviation 5: 2^32-1, a static mapping, must not reach uint32 ms arithmetic).
  uint32_t renew_ms = 0, lease_ms = 0;
};

Shared& S() {
  static Shared* s = new Shared;
  return *s;
}

detail::Router& R(Shared& s) {
#ifndef DOA4_UPNP_NO_MINIUPNPC
  static MiniupnpcRouter* real = new MiniupnpcRouter;
  if (!s.router) return *real;
#endif
  return *s.router;
}

// Lock rule (final review F8): `gateway` and `timing` are set only by the test setters (SetGatewayForTest,
// SetTimingForTest, under mu) while no worker runs, and are read without mu, as R() reads `router`. Plan line 66 says
// they are read under mu; this records the practice.
detail::Gateway& G(Shared& s) {
  if (s.gateway) return *s.gateway;
#ifndef DOA4_UPNP_NO_MINIUPNPC
  return detail::RealGateway();
#else
  static NoGateway* none = new NoGateway;
  return *none;
#endif
}

bool PmHeld(const Shared& s) { return s.method == Method::kPcp || s.method == Method::kNatPmp; }
const char* MethodName(Method m) { return m == Method::kPcp ? "PCP" : m == Method::kNatPmp ? "NAT-PMP" : "UPnP"; }

// Every site that ends a mapping or fails one: no method, no outside port or address, no nonce.
void ResetPm(Shared& s) {
  s.method = Method::kNone;
  s.external_port = 0;
  s.external_addr = {};
  s.nonce = {};
}

// behind: Result::behind_router; method, external_port: Result's; all three set on every call (true / non-kNone / non-0
// only from a kOk).
void SetResult(State state, const std::string* ext, const std::string* lan, const std::string& msg, bool lost = false,
               bool behind = false, Method method = Method::kNone, uint16_t external_port = 0) {
  Shared& s = S();
  std::lock_guard<std::mutex> lock(s.mu);
  s.res.state = state;
  if (ext) s.res.external_ip = *ext;
  if (lan) s.res.lan_ip = *lan;
  s.res.message = msg;
  if (lost) ++s.res.lost;
  s.res.behind_router = behind;
  s.res.method = method;
  s.res.external_port = external_port;
}

void Forget(Shared& s) {
  R(s).Forget();
  s.have_session = false;
}

// ---- PCP / NAT-PMP (design 4.3, 4.5) ----

// An unmap job (Unmap, Shutdown) is queued: the exchange in progress stops (plan Deviation 2). mu only for the look.
bool UnmapQueued(Shared& s) {
  std::lock_guard<std::mutex> lock(s.mu);
  return std::any_of(s.jobs.begin(), s.jobs.end(), [](const Job& j) { return j.port == 0; });
}

uint32_t CeilMs(Steady::duration d) {
  const int64_t us = std::chrono::duration_cast<std::chrono::microseconds>(d).count();
  return us <= 0 ? 0u : uint32_t((us + 999) / 1000);
}

// The caller paces (detail::Gateway): a Receive that returned 0 before its slice (wait_ms from slice_start) was over is
// waited out here, so an immediate receive error costs one call per slice, not a spin taking mu every turn. The slice
// is at most 100 ms, so a queued unmap is still seen within about 100 ms (task-2 fix round 1, ruling A).
void PaceSlice(Steady::time_point slice_start, uint32_t wait_ms) {
  std::this_thread::sleep_until(slice_start + std::chrono::milliseconds(wait_ms));
}

enum class Ex : uint8_t { kReply, kNone, kCancelled };

// One exchange with the gateway: Open; the request sent at 0, pm_resend1_ms and pm_resend2_ms after the first send;
// replies waited for until min(first send + pm_give_up_ms, cap_end) in Receive calls of at most 100 ms; Close. A
// datagram counts only from gateway:5351 and when counts(p, n) (its parse is not kIgnore); anything else is dropped and
// the wait goes on. Open or Send failing = no answer (no further sends). Before each send and after each Receive call a
// queued unmap stops it (kCancelled). *sent: the request went out at least once.
template <class Counts>
Ex Exchange(Shared& s, const uint8_t* req, size_t n, Steady::time_point cap_end, bool* sent, Counts counts) {
  *sent = false;
  if (Steady::now() >= cap_end) return Ex::kNone;  // the protocol's cap is spent: no request that could go unseen
  detail::Gateway& g = G(s);
  if (!g.Open(s.gw)) return Ex::kNone;
  const uint32_t at[3] = {0, s.timing.pm_resend1_ms, s.timing.pm_resend2_ms};
  Steady::time_point first{}, end{};
  size_t next = 0;  // the next of the three sends
  Ex out = Ex::kNone;
  uint8_t buf[1100];  // RFC 6887 7: the largest PCP message
  for (;;) {
    const auto now = Steady::now();
    if (next > 0 && now >= end) break;  // given up: no answer
    if (next < 3 && (next == 0 || now >= first + std::chrono::milliseconds(at[next]))) {
      if (UnmapQueued(s)) {
        out = Ex::kCancelled;
        break;
      }
      if (next == 0) {
        first = now;
        end = (std::min)(first + std::chrono::milliseconds(s.timing.pm_give_up_ms), cap_end);
      }
      if (!g.Send(req, n)) break;
      *sent = true;
      ++next;
      continue;
    }
    Steady::time_point until = end;
    if (next < 3) until = (std::min)(until, first + std::chrono::milliseconds(at[next]));
    const uint32_t wait = (std::min)(100u, CeilMs(until - now));
    portmap::Ipv4 from{};
    uint16_t from_port = 0;
    const size_t got = g.Receive(buf, sizeof buf, wait, &from, &from_port);
    if (got == 0) PaceSlice(now, wait);  // a Receive that returned early (an error) must not turn into a spin
    if (UnmapQueued(s)) {
      out = Ex::kCancelled;
      break;
    }
    if (got > 0 && from == s.gw && from_port == portmap::kServerPort && counts(buf, got)) {
      out = Ex::kReply;
      break;
    }
  }
  g.Close();
  return out;
}

// A delete: one Open / Send, at most wait_ms of Receive (any datagram from gateway:5351 ends it), Close; no retries.
void SendDelete(Shared& s, const uint8_t* req, size_t n, uint32_t wait_ms) {
  detail::Gateway& g = G(s);
  if (!g.Open(s.gw)) return;
  if (g.Send(req, n)) {
    const auto end = Steady::now() + std::chrono::milliseconds(wait_ms);
    uint8_t buf[1100];
    for (;;) {
      const auto now = Steady::now();
      if (now >= end) break;
      portmap::Ipv4 from{};
      uint16_t from_port = 0;
      const uint32_t wait = (std::min)(100u, CeilMs(end - now));
      const size_t got = g.Receive(buf, sizeof buf, wait, &from, &from_port);
      if (got == 0) PaceSlice(now, wait);
      if (got > 0 && from == s.gw && from_port == portmap::kServerPort) break;
    }
  }
  g.Close();
}

// RFC 6887 15: a delete is the MAP with lifetime 0, the same nonce, suggested port 0 and suggested address 0.0.0.0.
std::array<uint8_t, 60> PcpDeleteRequest(const Shared& s, uint16_t internal_port, const portmap::Nonce& nonce) {
  portmap::PcpMap m;
  m.client = s.self;
  m.nonce = nonce;
  m.internal_port = internal_port;
  return portmap::PcpMapRequest(m);
}

// The held PCP / NAT-PMP mapping deleted (RFC 6886 3.4: NAT-PMP map with suggested port 0 and lifetime 0).
void DeletePm(Shared& s) {
  if (s.method == Method::kPcp) {
    const auto d = PcpDeleteRequest(s, s.mapped_port, s.nonce);
    SendDelete(s, d.data(), d.size(), s.timing.pm_delete_wait_ms);
  } else {
    const auto d = portmap::NatPmpMapRequest(s.mapped_port, 0, 0);
    SendDelete(s, d.data(), d.size(), s.timing.pm_delete_wait_ms);
  }
}

// Unmap (or a map of another port, or of the same port held by PCP / NAT-PMP): the only place a mapping is deleted.
void DeleteMapping(Shared& s) {
  if (s.mapped) {
    if (PmHeld(s)) {
      DeletePm(s);
    } else if (s.have_session) {
      R(s).Delete(s.mapped_port);
    }
  }
  s.mapped = false;
  s.leased = false;
  s.retrying = false;
  ResetPm(s);
  Forget(s);
}

std::string OpenedText(Method m, uint16_t want, uint16_t q, bool behind) {
  const std::string p = std::to_string(want);
  const std::string via = std::string(" opened on the router via ") + MethodName(m);
  if (behind) {
    return "UDP " + p + via + ", but it sits behind another router (no public address). Use the LAN code, or "
                              "Tailscale/ZeroTier.";
  }
  if (q == want) return "UDP " + p + via + ".";
  return "UDP " + p + via + " as outside port " + std::to_string(q) + ".";
}

// The Result of the held PCP / NAT-PMP mapping (kOk).
void PublishPm(Shared& s) {
  const bool have = s.external_addr != portmap::Ipv4{};
  const std::string ext = have ? portmap::Ipv4Text(s.external_addr) : std::string();
  const std::string lan = s.lan.empty() ? portmap::Ipv4Text(s.self) : s.lan;
  const bool behind = !have || !rules::IsPublicIpv4(s.external_addr);
  SetResult(State::kOk, &ext, &lan, OpenedText(s.method, s.mapped_port, s.external_port, behind), /*lost=*/false, behind,
            s.method, s.external_port);
}

// A granted lifetime (seconds, > 0) as the mapping's renewal and lease (plan Deviation 5: clamped first).
void SetLease(Shared& s, uint32_t granted_s, Steady::time_point now) {
  const uint32_t g = (std::min)(granted_s, kLeaseSeconds);
  s.renew_ms = RenewDelayMs(g);
  s.lease_ms = g * 1000u;
  s.mapped_at = now;
  s.lease_end = now + std::chrono::milliseconds(s.lease_ms);
}

enum class Outcome : uint8_t { kMapped, kNoGateway, kNoAnswer, kRefused, kCancelled };
struct StepEnd {
  Outcome outcome = Outcome::kNoAnswer;
  std::string refusal;  // kRefused: ReasonText, or "<M> granted no lifetime"
};
struct Grant {
  Method method = Method::kNone;
  uint16_t external_port = 0;
  uint32_t lifetime_s = 0;
  portmap::Ipv4 addr{};  // 0.0.0.0 = unknown
  portmap::Nonce nonce{};
};

// The second step (design 4.2, 4.3): Find; PCP when asked; NAT-PMP after PCP's "unsupported version" (or directly when
// PCP is not asked). PCP silent -> no answer, NAT-PMP not tried. Each protocol capped at pm_cap_ms from its start.
StepEnd Step(Shared& s, uint16_t want, const Methods& methods, Grant* grant) {
  if (!G(s).Find(s.lan, &s.gw, &s.self)) return {Outcome::kNoGateway, {}};
  if (methods.pcp) {
    const auto start = Steady::now();
    portmap::PcpMap m;
    m.client = s.self;
    m.nonce = G(s).MakeNonce();
    m.internal_port = want;
    m.suggested_port = want;
    m.lifetime_s = kLeaseSeconds;
    const auto req = portmap::PcpMapRequest(m);
    portmap::Parsed p;
    bool sent = false;
    const Ex ex = Exchange(s, req.data(), req.size(), start + std::chrono::milliseconds(s.timing.pm_cap_ms), &sent,
                           [&](const uint8_t* b, size_t n) {
                             p = portmap::ParsePcpReply(b, n, m);
                             return p.kind != portmap::Reply::kIgnore;
                           });
    if (ex == Ex::kCancelled) {
      if (sent) {  // plan Deviation 2: a grant arriving after the stop would stay on the router unseen
        const auto d = PcpDeleteRequest(s, want, m.nonce);
        SendDelete(s, d.data(), d.size(), 0);
      }
      return {Outcome::kCancelled, {}};
    }
    if (ex == Ex::kNone) {
      // the no-answer twin of plan Deviation 2 (final review F1): the router may have granted the map while its reply
      // never counted (after the cap, from another source, parsed as kIgnore); left there it holds the port for up to
      // 3600 s and the next start meets PCP NOT_AUTHORIZED
      if (sent) {
        const auto d = PcpDeleteRequest(s, want, m.nonce);
        SendDelete(s, d.data(), d.size(), 0);
      }
      return {Outcome::kNoAnswer, {}};
    }
    if (p.kind == portmap::Reply::kOk) {
      if (p.lifetime_s == 0) return {Outcome::kRefused, "PCP granted no lifetime"};
      *grant = {Method::kPcp, p.external_port, p.lifetime_s, p.have_ip ? p.external_ip : portmap::Ipv4{}, m.nonce};
      return {Outcome::kMapped, {}};
    }
    if (p.kind == portmap::Reply::kRefused) {
      std::string why = portmap::ReasonText(portmap::Proto::kPcp, p.result);
      if (p.result == 2 && p.lifetime_s > 0) {  // plan Deviation 11
        why += "; an earlier mapping of this port may still be held for up to " + std::to_string(p.lifetime_s) + " s";
      }
      return {Outcome::kRefused, why};
    }
    // kUnsupportedVersion: a NAT-PMP server (or an older PCP)
    if (!methods.natpmp) return {Outcome::kRefused, portmap::ReasonText(portmap::Proto::kPcp, 1)};
  }
  // NAT-PMP: the public address, then the map, both under one cap
  const auto cap_end = Steady::now() + std::chrono::milliseconds(s.timing.pm_cap_ms);
  portmap::Parsed a;
  bool sent = false;
  const auto areq = portmap::NatPmpAddressRequest();
  Ex ex = Exchange(s, areq.data(), areq.size(), cap_end, &sent, [&](const uint8_t* b, size_t n) {
    a = portmap::ParseNatPmpAddressReply(b, n);
    return a.kind != portmap::Reply::kIgnore;
  });
  if (ex == Ex::kCancelled) return {Outcome::kCancelled, {}};  // no map was sent
  if (ex == Ex::kNone) return {Outcome::kNoAnswer, {}};
  if (a.kind != portmap::Reply::kOk) return {Outcome::kRefused, portmap::ReasonText(portmap::Proto::kNatPmp, a.result)};
  portmap::Parsed p;
  const auto req = portmap::NatPmpMapRequest(want, want, kLeaseSeconds);
  ex = Exchange(s, req.data(), req.size(), cap_end, &sent, [&](const uint8_t* b, size_t n) {
    p = portmap::ParseNatPmpMapReply(b, n, want);
    return p.kind != portmap::Reply::kIgnore;
  });
  if (ex == Ex::kCancelled) {
    if (sent) {
      const auto d = portmap::NatPmpMapRequest(want, 0, 0);
      SendDelete(s, d.data(), d.size(), 0);
    }
    return {Outcome::kCancelled, {}};
  }
  if (ex == Ex::kNone) {
    // the no-answer twin of plan Deviation 2 (final review F1), as for PCP above. `sent` is the map exchange's own
    // (Exchange resets it): after an unanswered address exchange no map went out, and that return above deletes nothing.
    if (sent) {
      const auto d = portmap::NatPmpMapRequest(want, 0, 0);
      SendDelete(s, d.data(), d.size(), 0);
    }
    return {Outcome::kNoAnswer, {}};
  }
  if (p.kind != portmap::Reply::kOk) return {Outcome::kRefused, portmap::ReasonText(portmap::Proto::kNatPmp, p.result)};
  if (p.lifetime_s == 0) return {Outcome::kRefused, "NAT-PMP granted no lifetime"};
  *grant = {Method::kNatPmp, p.external_port, p.lifetime_s, a.external_ip, {}};
  return {Outcome::kMapped, {}};
}

std::string OutcomeText(const StepEnd& e) {
  switch (e.outcome) {
    case Outcome::kNoGateway:
      return "no gateway found";
    case Outcome::kRefused:
      return "refused (" + e.refusal + ")";
    default:
      return "no answer from the router";
  }
}

// A PCP / NAT-PMP mapping renewed by one exchange of its own method (design 4.5; never UPnP, never the other
// protocol): PCP with the same nonce, the assigned port and address as the suggestion (plan Deviation 12); NAT-PMP the
// map alone. A failure goes the UPnP renewal's way: retried every retry_ms, given up at the lease's end.
void RenewPm(Shared& s) {
  const bool pcp = s.method == Method::kPcp;
  const auto cap_end = Steady::now() + std::chrono::milliseconds(s.timing.pm_cap_ms);
  portmap::Parsed p;
  bool sent = false;
  Ex ex;
  if (pcp) {
    portmap::PcpMap m;
    m.client = s.self;
    m.nonce = s.nonce;
    m.internal_port = s.mapped_port;
    m.suggested_port = s.external_port;
    m.lifetime_s = kLeaseSeconds;
    m.suggested_ip = s.external_addr;
    const auto req = portmap::PcpMapRequest(m);
    ex = Exchange(s, req.data(), req.size(), cap_end, &sent, [&](const uint8_t* b, size_t n) {
      p = portmap::ParsePcpReply(b, n, m);
      return p.kind != portmap::Reply::kIgnore;
    });
  } else {
    const auto req = portmap::NatPmpMapRequest(s.mapped_port, s.external_port, kLeaseSeconds);
    ex = Exchange(s, req.data(), req.size(), cap_end, &sent, [&](const uint8_t* b, size_t n) {
      p = portmap::ParseNatPmpMapReply(b, n, s.mapped_port);
      return p.kind != portmap::Reply::kIgnore;
    });
  }
  if (ex == Ex::kCancelled) return;  // still held: the queued unmap deletes it at once
  const auto now = Steady::now();
  if (ex == Ex::kReply && p.kind == portmap::Reply::kOk && p.lifetime_s > 0) {
    SetLease(s, p.lifetime_s, now);
    s.retrying = false;
    bool changed = p.external_port != s.external_port;
    if (pcp && p.have_ip && p.external_ip != s.external_addr) changed = true;
    s.external_port = p.external_port;
    if (pcp && p.have_ip) s.external_addr = p.external_ip;
    if (changed) PublishPm(s);
    return;
  }
  // the protocol named once (task-2 fix round 1, ruling C): "PCP: no answer from the router", "PCP result 8: no
  // resources" (ReasonText names it), "PCP granted no lifetime"
  const char* name = MethodName(s.method);
  std::string why;
  if (ex != Ex::kReply) {
    why = std::string(name) + ": no answer from the router";
  } else if (p.kind == portmap::Reply::kOk) {
    why = std::string(name) + " granted no lifetime";
  } else {
    const auto proto = pcp ? portmap::Proto::kPcp : portmap::Proto::kNatPmp;
    why = portmap::ReasonText(proto, p.kind == portmap::Reply::kUnsupportedVersion ? 1 : p.result);
  }
  if (now >= s.lease_end) {
    const std::string port = std::to_string(s.mapped_port);
    s.mapped = s.leased = s.retrying = false;
    ResetPm(s);
    SetResult(State::kFailed, nullptr, nullptr,
              "The router's mapping of UDP " + port + " ran out and could not be renewed (" + why +
                  "). Forward UDP " + port + " by hand, or play over Tailscale/ZeroTier.",
              /*lost=*/true);
    return;
  }
  // A failed PCP / NAT-PMP renewal keeps asking the gateway found at map time (s.gw, s.self) until it gives up, unlike
  // UPnP's Renew, which opens a new session: a network change also moves the LAN address, so re-finding the gateway
  // would renew a stale internal address (final review F6).
  // A refused renewal is retried every retry_ms (60 s), capped at the lease end, whatever lifetime the error carries
  // (plan Deviation 14, final review F7). RFC 6887 8.3 / 11.4 say SHOULD NOT; the accepted cost is one datagram a
  // minute to a refusing router until the lease ends.
  s.retrying = true;
  s.retry_due = (std::min)(now + std::chrono::milliseconds(s.timing.retry_ms), s.lease_end);
}

// A session on the gateway: "" or the failure message (the result is set by the caller).
std::string OpenSession(Shared& s, detail::Igd* igd, std::string* ext) {
  std::string lan;
  *igd = R(s).Discover(&lan, ext);
  s.lan = lan;
  switch (*igd) {
    case detail::Igd::kNoDevice:
      return "No UPnP router found. Forward the UDP port on your router by hand, or play over Tailscale/ZeroTier.";
    case detail::Igd::kNotIgd:
      R(s).Forget();
      return "A UPnP device answered but it is not an internet gateway. Forward the UDP port by hand, or play over "
             "Tailscale/ZeroTier.";
    case detail::Igd::kDown:
      R(s).Forget();
      return "The router's internet connection is down (UPnP).";
    default:
      s.have_session = true;
      return "";
  }
}

// UPnP as before (design 4.1), then the second step when `methods` allows it and UPnP found no gateway (kNoDevice,
// kNotIgd) or its Add was refused (any code); never on kDown, never after a UPnP success. While the step runs the
// result stays kWorking (MapAsync set it).
void DoMap(Shared& s, uint16_t want, const Methods& methods) {
  // another port's mapping, or this port held by PCP / NAT-PMP (plan Deviation 7): replaced (not a renewal)
  if (s.mapped && (s.mapped_port != want || PmHeld(s))) DeleteMapping(s);
  const bool step = methods.pcp || methods.natpmp;
  const std::string port = std::to_string(want);
  std::string upnp_why;                 // UPnP's failure message; the step's outcome is added to it
  const std::string* fail_ext = nullptr;  // what UPnP's failure would have written (external_ip as UPnP left it)
  const std::string* fail_lan = nullptr;
  std::string ext;
  if (methods.upnp) {
    detail::Igd igd = detail::Igd::kNoDevice;
    if (const std::string why = OpenSession(s, &igd, &ext); !why.empty()) {
      s.mapped = s.leased = s.retrying = false;
      ResetPm(s);
      if (!step || (igd != detail::Igd::kNoDevice && igd != detail::Igd::kNotIgd)) {
        SetResult(State::kFailed, nullptr, s.lan.empty() ? nullptr : &s.lan, why);
        return;
      }
      upnp_why = why;
      fail_lan = s.lan.empty() ? nullptr : &s.lan;
    } else {
      const std::string lease = std::to_string(kLeaseSeconds);
      int r = R(s).Add(want, s.lan, lease.c_str());  // never a delete first: an existing mapping of ours is refreshed
      const bool leased = r != kOnlyPermanentLeases;
      if (r == kOnlyPermanentLeases) r = R(s).Add(want, s.lan, kPermanent);
      if (r != 0) {
        s.mapped = s.leased = s.retrying = false;
        ResetPm(s);
        const std::string why = "The router refused the port mapping (" + ErrorText(r) + "). Forward UDP " + port +
                                " by hand, or play over Tailscale/ZeroTier.";
        if (!step) {
          SetResult(State::kFailed, ext.empty() ? nullptr : &ext, &s.lan, why);
          return;
        }
        upnp_why = why;
        fail_ext = ext.empty() ? nullptr : &ext;
        fail_lan = &s.lan;
      } else {
        s.mapped = true;
        s.leased = leased;
        s.retrying = false;
        s.method = Method::kUpnp;
        s.external_port = want;
        s.renew_ms = s.timing.renew_ms;
        s.lease_ms = s.timing.lease_ms;
        s.mapped_at = Steady::now();
        s.lease_end = s.mapped_at + std::chrono::milliseconds(s.lease_ms);
        s.mapped_port = want;
        if (igd == detail::Igd::kPrivate || ext.empty()) {
          SetResult(State::kOk, ext.empty() ? nullptr : &ext, &s.lan,
                    "UDP " + port + " opened on the router, but it sits behind another router (no public address). Use "
                                    "the LAN code, or Tailscale/ZeroTier.",
                    /*lost=*/false, /*behind=*/true, Method::kUpnp, want);
        } else {
          SetResult(State::kOk, &ext, &s.lan, "UDP " + port + " opened on the router via UPnP.", /*lost=*/false,
                    /*behind=*/false, Method::kUpnp, want);
        }
        return;
      }
    }
  } else {
    s.lan.clear();  // no UPnP session this time: no stale LAN hint for Find
    if (!step) {     // not reachable from portmap::MethodsFor
      SetResult(State::kFailed, nullptr, nullptr, "No way to open the port was asked (UPnP, PCP or NAT-PMP).");
      return;
    }
  }
  Grant grant;
  const StepEnd e = Step(s, want, methods, &grant);
  if (e.outcome == Outcome::kCancelled) return;  // the queued unmap resets the result
  if (e.outcome == Outcome::kMapped) {
    s.mapped = true;
    s.leased = true;  // else the worker ends with nothing renewing it
    s.retrying = false;
    s.mapped_port = want;
    s.method = grant.method;
    s.external_port = grant.external_port;
    s.external_addr = grant.addr;
    s.nonce = grant.nonce;
    SetLease(s, grant.lifetime_s, Steady::now());
    PublishPm(s);
    return;
  }
  s.mapped = s.leased = s.retrying = false;
  ResetPm(s);
  if (methods.upnp) {
    SetResult(State::kFailed, fail_ext, fail_lan, upnp_why + " PCP / NAT-PMP: " + OutcomeText(e) + ".");
  } else {  // plan Deviation 6: the test switch asked PCP / NAT-PMP only
    SetResult(State::kFailed, nullptr, nullptr,
              "PCP / NAT-PMP: " + OutcomeText(e) + ". Forward UDP " + port + " by hand, or play over Tailscale/ZeroTier.");
  }
}

// R2-I1: the same mapping added again (no delete). A failure is retried every retry_ms, the last attempt at the lease's
// end; a failure at or after the lease's end gives up. A PCP / NAT-PMP mapping: RenewPm.
void Renew(Shared& s) {
  if (PmHeld(s)) {
    RenewPm(s);
    return;
  }
  const std::string lease = std::to_string(kLeaseSeconds);
  int r = s.have_session ? R(s).Add(s.mapped_port, s.lan, lease.c_str()) : -1;
  if (r != 0) {  // the session may be stale (a router restart): a fresh one, then the same add
    Forget(s);
    detail::Igd igd;
    std::string ext;
    if (OpenSession(s, &igd, &ext).empty()) r = R(s).Add(s.mapped_port, s.lan, lease.c_str());
  }
  const auto now = Steady::now();
  if (r == 0) {
    s.retrying = false;
    s.mapped_at = now;
    s.lease_end = now + std::chrono::milliseconds(s.lease_ms);
    return;
  }
  const std::string port = std::to_string(s.mapped_port);
  if (now >= s.lease_end) {
    s.mapped = s.leased = s.retrying = false;
    ResetPm(s);
    Forget(s);
    SetResult(State::kFailed, nullptr, nullptr,
              "The router's mapping of UDP " + port + " ran out and could not be renewed (" + ErrorText(r) +
                  "). Forward UDP " + port + " by hand, or play over Tailscale/ZeroTier.",
              /*lost=*/true);
    return;
  }
  s.retrying = true;
  s.retry_due = (std::min)(now + std::chrono::milliseconds(s.timing.retry_ms), s.lease_end);
}

void Worker() {
#if defined(_WIN32)
  WSADATA w;
  const bool wsa = WSAStartup(MAKEWORD(2, 2), &w) == 0;
#endif
  Shared& s = S();
  for (;;) {
    bool renew = false;
    Job job;
    {
      std::unique_lock<std::mutex> lock(s.mu);
      bool end = false;
      for (;;) {
        if (!s.jobs.empty()) {
          job = s.jobs.front();
          s.jobs.pop_front();
          break;
        }
        if (!(s.mapped && s.leased)) {  // nothing to renew: the worker ends
          s.worker_running = false;
          s.cv.notify_all();
          end = true;
          break;
        }
        // carry 2f: renew the lease before it runs out (a job arriving first is served first; Enqueue notifies)
        const auto due = s.retrying ? s.retry_due : s.mapped_at + std::chrono::milliseconds(s.renew_ms);
        if (Steady::now() >= due) {
          renew = true;
          break;
        }
        s.cv.wait_until(lock, due);
      }
      if (end) break;
    }
    if (renew) {
      Renew(s);
    } else if (job.port == 0) {
      DeleteMapping(s);
      std::lock_guard<std::mutex> lock(s.mu);
      const uint32_t lost = s.res.lost;
      s.res = Result{};
      s.res.lost = lost;
    } else {
      DoMap(s, job.port, job.methods);
    }
  }
#if defined(_WIN32)
  if (wsa) WSACleanup();
#endif
}

void Enqueue(const Job& job) {
  Shared& s = S();
  std::lock_guard<std::mutex> lock(s.mu);
  s.jobs.push_back(job);
  s.cv.notify_all();  // a worker waiting for a lease renewal takes the job now
  if (s.worker_running) return;
  try {
    std::thread(Worker).detach();
    s.worker_running = true;
  } catch (...) {
    s.jobs.pop_back();
    if (job.port != 0) {
      s.res.state = State::kFailed;
      s.res.message = "Could not start the UPnP thread.";
      s.res.behind_router = false;  // true only with kOk (this write bypasses SetResult)
      s.res.method = Method::kNone;
      s.res.external_port = 0;
    }
  }
}

}  // namespace

void MapAsync(uint16_t port, Methods methods) {
  if (port == 0) return;
  SetResult(State::kWorking, nullptr, nullptr, "Asking the router to open the port...");
  Enqueue(Job{port, methods});
}

Result Get() {
  Shared& s = S();
  std::lock_guard<std::mutex> lock(s.mu);
  return s.res;
}

void Unmap() {
  Shared& s = S();
  {
    std::lock_guard<std::mutex> lock(s.mu);
    if (s.res.state == State::kIdle && !s.worker_running) return;  // nothing mapped, nothing in flight
  }
  Enqueue(Job{});
}

void Shutdown(uint32_t max_ms) {
  Unmap();
  Shared& s = S();
  std::unique_lock<std::mutex> lock(s.mu);
  s.cv.wait_for(lock, std::chrono::milliseconds(max_ms), [&s] { return !s.worker_running; });
}

namespace detail {
void SetRouterForTest(Router* router) {
  std::lock_guard<std::mutex> lock(S().mu);
  S().router = router;
}
void SetTimingForTest(const Timing& timing) {
  std::lock_guard<std::mutex> lock(S().mu);
  S().timing = timing;
}
void SetGatewayForTest(Gateway* gateway) {
  std::lock_guard<std::mutex> lock(S().mu);
  S().gateway = gateway;
}
}  // namespace detail

}  // namespace doa4::np::upnp
