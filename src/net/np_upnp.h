// src/net/np_upnp.h - map the host's UDP port on the router (DOA2U net_upnp.c), background thread.
// Requests run in order on one background thread (started when a request arrives), so the caller never waits on router
// traffic; Get() reads the last result under a mutex. Uses miniupnpc (third_party). While a leased mapping is held the
// thread stays and renews it at RenewDelayMs(lease) after it was made (Task 9 carry 2f); it ends when no request is
// left and nothing leased is held (after Unmap, or a give-up, or a failure, or a permanent mapping).
// Renewal (final review R2-I1): AddPortMapping again with the same mapping (port, LAN address, description, lease) -
// never a delete first: a mapping is deleted only by Unmap (or when a map of ANOTHER port replaces it). A renewal that
// fails is tried again every kRetryMs, the last attempt at the lease's end (with a fresh router session after a failure);
// one that still fails there gives up: the mapping is counted gone, Result::state kFailed, Result::message says so and
// Result::lost counts it (the lobby turns it into an event line).
// The second step (PCP / NAT-PMP plan Task 2, design notes/specs/2026-11-26-doa4-natpmp-pcp-design.md 4.1-4.5): when
// the request allows it (Methods: the host's requests) and UPnP found no gateway (kNoDevice, kNotIgd) or its Add was
// refused (any code, 718 included), the same thread asks the default gateway by PCP (RFC 6887) and, when PCP answers
// that its version is not supported, by NAT-PMP (RFC 6886); never on kDown, never after a UPnP success. While it runs
// the result stays kWorking. Each exchange sends at 0, pm_resend1_ms and pm_resend2_ms and gives up pm_give_up_ms after
// its first send, the protocol as a whole capped at pm_cap_ms; replies count only from gateway:5351. A PCP / NAT-PMP
// mapping is renewed by its own method only (at half the granted lifetime, min(granted, kLeaseSeconds)) and deleted by
// one request (no retry, pm_delete_wait_ms of reply wait). A queued Unmap stops any exchange before its next send or
// within 100 ms of waiting; a MAP request already sent then gets its delete once.
// Host-tested by tests/host/np_upnp_host_test.cpp through the router and gateway seams below (fakes, short timings); the
// real router is the user's.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

#include "np_portmap_pure.h"

namespace doa4::np::upnp {
using Methods = portmap::Methods;  // which ways MapAsync may open the port (portmap::MethodsFor)
enum class Slot : uint8_t { kLobby = 0, kRetail = 1 };
enum class Method : uint8_t { kNone, kUpnp, kPcp, kNatPmp };
enum class State : uint8_t { kIdle, kWorking, kOk, kFailed };
struct Result {
  State state = State::kIdle;
  std::string external_ip, lan_ip, message;
  uint32_t lost = 0;  // how many leased mappings ran out unrenewed in this process (each one: message says so)
  // Behind another router: true only with State::kOk, when the gateway's verdict was private or it gave no outside
  // address (the port is open on this router, but not from the internet). PCP / NAT-PMP: no outside address, or one
  // that rules::IsPublicIpv4 calls reserved (e.g. 100.64/10 of a carrier NAT).
  bool behind_router = false;
  Method method = Method::kNone;  // what opened the port (kOk only; kNone otherwise)
  uint16_t external_port = 0;     // the router's outside port (UPnP: the requested port); 0 = unknown
};

inline constexpr uint32_t kLeaseSeconds = 3600;
inline constexpr uint32_t kRetryMs = 60000;  // a failed renewal is tried again after this (R2-I1)
// When a lease of lease_s seconds is renewed, in ms after it was made: at half its length, so a failed renewal still
// leaves time for the retries before it runs out; 0 (a permanent mapping, UPnP error 725's fallback) = never.
constexpr uint32_t RenewDelayMs(uint32_t lease_s) {
  return lease_s == 0 ? 0u : uint32_t((uint64_t(lease_s) * 1000u + 1u) / 2u);
}

// Lease kLeaseSeconds; each Slot (kLobby for Private Lobby, kRetail for DOA ONLINE) tracks its own mapping, lease and
// Result on the shared background worker. Within a slot, a mapping of ANOTHER port (or of the same port held by
// PCP / NAT-PMP) is removed first. methods.upnp false = UPnP not asked (the test switch DOA4_NP_PORTMAP);
// methods.pcp / natpmp = the second step may run.
void MapAsync(uint16_t port, Methods methods, Slot slot = Slot::kLobby);
Result Get(Slot slot = Slot::kLobby);
void Unmap(Slot slot = Slot::kLobby);  // background
void Shutdown(uint32_t max_ms);        // at exit: unmap every active slot, waiting at most max_ms (2000: watchdog 5 s)

// ---- the router and gateway seams (host tests) ----
namespace detail {
enum class Igd : uint8_t { kNoDevice, kNotIgd, kDown, kConnected, kPrivate };  // miniupnpc's UPNP_GetValidIGD verdicts
struct Router {
  virtual ~Router() = default;
  // Finds the gateway and opens a session on it (held until Forget): its verdict, this PC's LAN address and the
  // external address ("" when unknown).
  virtual Igd Discover(std::string* lan, std::string* external) = 0;
  // UPNP_AddPortMapping(port -> lan:port, UDP, the description, lease seconds as text, "0" = permanent): 0 = success,
  // else the UPnP error code (725 = only permanent leases).
  virtual int Add(uint16_t port, const std::string& lan, const char* lease) = 0;
  virtual void Delete(uint16_t port) = 0;  // UPNP_DeletePortMapping
  virtual void Forget() = 0;               // drops the session (FreeUPNPUrls)
};
// PCP / NAT-PMP's way to the gateway. Called on the worker thread only, never under the worker's mutex.
struct Gateway {
  virtual ~Gateway() = default;
  // The IPv4 next hop of the default route (lan_hint: UPnP's LAN address or "", used on Windows) and this PC's
  // address toward it. false = no gateway.
  virtual bool Find(const std::string& lan_hint, portmap::Ipv4* gateway, portmap::Ipv4* self) = 0;
  virtual bool Open(const portmap::Ipv4& gateway) = 0;  // one UDP socket for one exchange (any local port)
  virtual bool Send(const uint8_t* p, size_t n) = 0;    // to gateway:5351
  // One datagram within wait_ms and its source; 0 = none (a receive error, e.g. WSAECONNRESET, counts as none). It may
  // return 0 before wait_ms is over (an error at once); the caller paces: it waits out the rest of that slice before
  // the next call, so an early 0 never becomes a busy loop. Send returning false counts as no answer for the exchange.
  virtual size_t Receive(uint8_t* buf, size_t cap, uint32_t wait_ms, portmap::Ipv4* from, uint16_t* from_port) = 0;
  virtual void Close() = 0;
  virtual portmap::Nonce MakeNonce() = 0;
};
// Lock rule (final review F8): the shared `gateway` and `timing` are set only by the test setters (SetGatewayForTest,
// SetTimingForTest) while no worker runs, and the worker reads them without mu, as it reads `router`. Plan line 66
// says otherwise; this records the practice.
struct Timing {
  uint32_t renew_ms = RenewDelayMs(kLeaseSeconds);  // UPnP: after a mapping is made or renewed
  uint32_t retry_ms = kRetryMs;
  uint32_t lease_ms = kLeaseSeconds * 1000u;  // UPnP's lease
  // PCP / NAT-PMP (design 4.3, 4.5): resends after the first send, the give-up after it, the cap per protocol (NAT-PMP's
  // two exchanges together), the delete's reply wait.
  uint32_t pm_resend1_ms = 250, pm_resend2_ms = 750, pm_give_up_ms = 1750, pm_cap_ms = 2000, pm_delete_wait_ms = 250;
};
// Only while no worker runs (between tests); nullptr = the miniupnpc router.
void SetRouterForTest(Router* router);
void SetTimingForTest(const Timing& timing);
void SetGatewayForTest(Gateway* gateway);  // only while no worker runs; nullptr = RealGateway()
Gateway& RealGateway();                    // np_gateway.cpp (Task 3); not referenced under DOA4_UPNP_NO_MINIUPNPC
}  // namespace detail
}  // namespace doa4::np::upnp
