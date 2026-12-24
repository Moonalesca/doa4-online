// Host test for src/net/np_upnp (final review R2-I1: the lease renewal; PCP / NAT-PMP plan Task 2: the second step).
// np_upnp.cpp is built with DOA4_UPNP_NO_MINIUPNPC and drives a fake router (detail::Router) and a fake gateway
// (detail::Gateway) with short timings (detail::Timing): nothing reaches the network. run_np_upnp_test.bat builds it.
#include <windows.h>
// Real time, bounded waits. (windows.h stays on line 4: posix_manifest.txt's "!np_upnp" reason names that line.)

#include <array>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <deque>
#include <functional>
#include <initializer_list>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "../../src/net/np_upnp.h"

using namespace doa4::np;
namespace pm = doa4::np::portmap;
using Clock = std::chrono::steady_clock;
using Bytes = std::vector<uint8_t>;

static int g_checks = 0, g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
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
      ++g_failures;                                                 \
    }                                                               \
  } while (0)

static int64_t Ms(Clock::time_point t0) {
  return std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - t0).count();
}
template <class F>
static bool WaitFor(F f, int ms) {
  const auto t0 = Clock::now();
  while (Ms(t0) < ms) {
    if (f()) return true;
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }
  return f();
}

// A router: every call recorded with its time; Add answers from a script (then `add_default`).
struct FakeRouter final : upnp::detail::Router {
  struct AddCall { uint16_t port; std::string lan, lease; int64_t t; };
  std::mutex mu;
  Clock::time_point t0 = Clock::now();
  std::vector<AddCall> adds;
  std::vector<uint16_t> deletes;
  int discovers = 0, forgets = 0;
  std::deque<int> add_script;
  int add_default = 0;
  upnp::detail::Igd verdict = upnp::detail::Igd::kConnected;  // what Discover answers (kPrivate: behind another router)
  std::string ext = "203.0.113.9";                             // the external address Discover gives ("" = none)
  std::string lan_text = "192.168.1.20";                       // the LAN address Discover gives
  upnp::detail::Igd Discover(std::string* lan, std::string* external) override {
    std::lock_guard<std::mutex> l(mu);
    ++discovers;
    *lan = lan_text;
    *external = ext;
    return verdict;
  }
  int Add(uint16_t port, const std::string& lan, const char* lease) override {
    std::lock_guard<std::mutex> l(mu);
    adds.push_back({port, lan, lease, Ms(t0)});
    if (!add_script.empty()) {
      const int r = add_script.front();
      add_script.pop_front();
      return r;
    }
    return add_default;
  }
  void Delete(uint16_t port) override {
    std::lock_guard<std::mutex> l(mu);
    deletes.push_back(port);
  }
  void Forget() override {
    std::lock_guard<std::mutex> l(mu);
    ++forgets;
  }
  size_t AddCount() {
    std::lock_guard<std::mutex> l(mu);
    return adds.size();
  }
  size_t DeleteCount() {
    std::lock_guard<std::mutex> l(mu);
    return deletes.size();
  }
  int Discovers() {
    std::lock_guard<std::mutex> l(mu);
    return discovers;
  }
};

// ---- the gateway (PCP / NAT-PMP): a datagram the fake delivers after a send, `delay_ms` after it, from `src` ----
struct Datagram {
  Bytes bytes;
  int delay_ms = 0;
  pm::Ipv4 src{192, 168, 1, 1};
  uint16_t src_port = pm::kServerPort;
};

// Records each Find / Open (its address, ms since t0) / Send (bytes, ms since t0) / Receive / Close / MakeNonce under
// its mutex. Each Send asks
// `answer` (called under the mutex, on the worker thread) which datagrams to deliver; nullptr = never answers. A
// datagram is delivered by the first Receive whose wait reaches its time (the fake sleeps until then); Close drops what
// was not delivered (a new exchange is a new socket). MakeNonce gives a different nonce on every call.
struct FakeGateway final : upnp::detail::Gateway {
  struct SendRec { Bytes bytes; int64_t t; };
  struct Pending { Bytes bytes; Clock::time_point due; pm::Ipv4 src; uint16_t port; };
  std::mutex mu;
  Clock::time_point t0 = Clock::now();
  bool find_ok = true, open_ok = true, send_ok = true;  // send_ok false: Send records the attempt and fails
  int early = 0;  // Receive returns 0 at once (a receive error) for the first `early` calls; -1 = every call
  pm::Ipv4 gw{192, 168, 1, 1}, self{192, 168, 1, 20};
  int finds = 0, opens = 0, closes = 0, receives = 0;
  std::string hint;
  std::vector<SendRec> sends;
  std::vector<int64_t> close_t;  // when each Close ran (ms since t0): the worker's own end of an exchange
  std::vector<pm::Ipv4> open_addr;  // the address each Open was given (final review F2)
  std::vector<int64_t> open_t;      // when each Open ran (ms since t0; final review F4)
  std::vector<pm::Nonce> made;
  std::vector<Pending> pending;
  std::function<std::vector<Datagram>(const Bytes& req)> answer;

  bool Find(const std::string& lan_hint, pm::Ipv4* g, pm::Ipv4* s) override {
    std::lock_guard<std::mutex> l(mu);
    ++finds;
    hint = lan_hint;
    if (!find_ok) return false;
    *g = gw;
    *s = self;
    return true;
  }
  bool Open(const pm::Ipv4& to) override {
    std::lock_guard<std::mutex> l(mu);
    ++opens;
    open_addr.push_back(to);
    open_t.push_back(Ms(t0));
    return open_ok;
  }
  bool Send(const uint8_t* p, size_t n) override {
    std::lock_guard<std::mutex> l(mu);
    const Bytes b(p, p + n);
    sends.push_back({b, Ms(t0)});
    if (!send_ok) return false;
    if (answer) {
      const auto now = Clock::now();
      for (const Datagram& d : answer(b)) pending.push_back({d.bytes, now + std::chrono::milliseconds(d.delay_ms), d.src, d.src_port});
    }
    return true;
  }
  size_t Receive(uint8_t* buf, size_t cap, uint32_t wait_ms, pm::Ipv4* from, uint16_t* from_port) override {
    const auto deadline = Clock::now() + std::chrono::milliseconds(wait_ms);
    Pending got;
    bool have = false;
    {
      std::lock_guard<std::mutex> l(mu);
      ++receives;
      if (early < 0 || receives <= early) return 0;  // an immediate receive error: no wait at all
      size_t best = pending.size();
      for (size_t i = 0; i < pending.size(); ++i) {
        if (pending[i].due <= deadline && (best == pending.size() || pending[i].due < pending[best].due)) best = i;
      }
      if (best < pending.size()) {
        got = pending[best];
        pending.erase(pending.begin() + std::ptrdiff_t(best));
        have = true;
      }
    }
    if (!have) {
      std::this_thread::sleep_until(deadline);
      return 0;
    }
    std::this_thread::sleep_until(got.due);
    const size_t n = got.bytes.size() < cap ? got.bytes.size() : cap;
    for (size_t i = 0; i < n; ++i) buf[i] = got.bytes[i];
    *from = got.src;
    *from_port = got.port;
    return n;
  }
  void Close() override {
    std::lock_guard<std::mutex> l(mu);
    ++closes;
    close_t.push_back(Ms(t0));
    pending.clear();
  }
  pm::Nonce MakeNonce() override {
    std::lock_guard<std::mutex> l(mu);
    pm::Nonce n{};
    for (size_t i = 0; i < n.size(); ++i) n[i] = uint8_t(0xA0 + i);
    n[11] = uint8_t(made.size() + 1);  // a different nonce on every call
    made.push_back(n);
    return n;
  }
  int Calls() {
    std::lock_guard<std::mutex> l(mu);
    return finds + opens + closes + receives + int(made.size()) + int(sends.size());
  }
  std::vector<SendRec> Sends() {
    std::lock_guard<std::mutex> l(mu);
    return sends;
  }
  size_t SendCount() {
    std::lock_guard<std::mutex> l(mu);
    return sends.size();
  }
};

// ---- packet helpers (RFC 6887 7.1, 7.2, 11.1; RFC 6886 3.2, 3.3, 3.5) ----
static uint16_t Be16(const Bytes& b, size_t at) { return uint16_t((b[at] << 8) | b[at + 1]); }
static uint32_t Be32(const Bytes& b, size_t at) {
  return (uint32_t(b[at]) << 24) | (uint32_t(b[at + 1]) << 16) | (uint32_t(b[at + 2]) << 8) | uint32_t(b[at + 3]);
}
static void Put16(Bytes& b, size_t at, uint16_t v) {
  b[at] = uint8_t(v >> 8);
  b[at + 1] = uint8_t(v);
}
static void Put32(Bytes& b, size_t at, uint32_t v) {
  b[at] = uint8_t(v >> 24);
  b[at + 1] = uint8_t(v >> 16);
  b[at + 2] = uint8_t(v >> 8);
  b[at + 3] = uint8_t(v);
}
using Addr16 = std::array<uint8_t, 16>;
static Addr16 Mapped(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
  Addr16 r{};
  r[10] = 0xFF;
  r[11] = 0xFF;
  r[12] = a;
  r[13] = b;
  r[14] = c;
  r[15] = d;
  return r;
}
static bool IsPcp(const Bytes& b) { return b.size() == 60 && b[0] == 2 && b[1] == 1; }
static bool IsPcpMap(const Bytes& b) { return IsPcp(b) && Be32(b, 4) != 0; }
static bool IsPcpDelete(const Bytes& b) { return IsPcp(b) && Be32(b, 4) == 0; }
static bool IsNatAddr(const Bytes& b) { return b.size() == 2 && b[0] == 0 && b[1] == 0; }
static bool IsNatMap(const Bytes& b) { return b.size() == 12 && b[0] == 0 && b[1] == 1; }
static bool IsNat(const Bytes& b) { return IsNatAddr(b) || IsNatMap(b); }
// b[at..] equals want
static bool Has(const Bytes& b, size_t at, std::initializer_list<uint8_t> want) {
  if (b.size() < at + want.size()) return false;
  size_t i = at;
  for (uint8_t w : want) {
    if (b[i++] != w) return false;
  }
  return true;
}
static bool SameNonce(const Bytes& b, const pm::Nonce& n) {
  if (b.size() < 36) return false;
  for (size_t i = 0; i < n.size(); ++i) {
    if (b[24 + i] != n[i]) return false;
  }
  return true;
}
// A PCP MAP reply to `req` (its nonce, protocol and internal port echoed).
static Bytes PcpReply(const Bytes& req, uint8_t result, uint32_t lifetime, uint16_t ext_port, const Addr16& addr) {
  Bytes b(60, 0);
  b[0] = 2;
  b[1] = 0x81;
  b[3] = result;
  Put32(b, 4, lifetime);
  Put32(b, 8, 1000);  // epoch
  for (size_t i = 24; i < 36; ++i) b[i] = req[i];
  b[36] = 17;
  b[40] = req[40];
  b[41] = req[41];
  Put16(b, 42, ext_port);
  for (size_t i = 0; i < 16; ++i) b[44 + i] = addr[i];
  return b;
}
static Bytes NatAddrReply(uint16_t result, const pm::Ipv4& ip) {
  Bytes b(12, 0);
  b[1] = 0x80;
  Put16(b, 2, result);
  Put32(b, 4, 1000);
  for (size_t i = 0; i < 4; ++i) b[8 + i] = ip[i];
  return b;
}
static Bytes NatMapReply(const Bytes& req, uint16_t result, uint16_t ext_port, uint32_t lifetime) {
  Bytes b(16, 0);
  b[1] = 0x81;
  Put16(b, 2, result);
  Put32(b, 4, 1000);
  b[8] = req[4];
  b[9] = req[5];
  Put16(b, 10, ext_port);
  Put32(b, 12, lifetime);
  return b;
}
static const Bytes kPcpUnsupported = {0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x2A};  // RFC 6886 3.5

static upnp::detail::Timing Fast() {
  upnp::detail::Timing t;
  t.renew_ms = 150;
  t.retry_ms = 60;
  t.lease_ms = 400;
  t.pm_resend1_ms = 20;
  t.pm_resend2_ms = 60;
  t.pm_give_up_ms = 150;
  t.pm_cap_ms = 200;
  t.pm_delete_wait_ms = 30;
  return t;
}
static upnp::detail::Timing FastDefaultPm() {  // UPnP's timings short, PCP / NAT-PMP's as shipped
  upnp::detail::Timing t = Fast();
  const upnp::detail::Timing d;
  t.pm_resend1_ms = d.pm_resend1_ms;
  t.pm_resend2_ms = d.pm_resend2_ms;
  t.pm_give_up_ms = d.pm_give_up_ms;
  t.pm_cap_ms = d.pm_cap_ms;
  t.pm_delete_wait_ms = d.pm_delete_wait_ms;
  return t;
}

// Every test: a fresh fake, no worker running (Shutdown unmaps and waits for the worker to end).
static void Reset(FakeRouter* r, FakeGateway* g = nullptr, const upnp::detail::Timing& t = Fast()) {
  upnp::Shutdown(2000);
  upnp::detail::SetRouterForTest(r);
  upnp::detail::SetGatewayForTest(g);
  upnp::detail::SetTimingForTest(t);
}

static const upnp::Methods kAll{true, true, true};
static const char* const kNoDeviceText =
    "No UPnP router found. Forward the UDP port on your router by hand, or play over Tailscale/ZeroTier.";

static bool WaitState(upnp::State st, int ms) {
  return WaitFor([&] { return upnp::Get().state == st; }, ms);
}
static bool EndsWith(const std::string& s, const std::string& tail) {
  return s.size() >= tail.size() && s.compare(s.size() - tail.size(), tail.size(), tail) == 0;
}
static size_t CountIf(const std::vector<FakeGateway::SendRec>& v, bool (*f)(const Bytes&)) {
  size_t n = 0;
  for (const auto& s : v) n += f(s.bytes) ? 1 : 0;
  return n;
}
// A gateway that answers every PCP MAP (not a delete) with SUCCESS: `lifetime`, `ext_port`, `addr`.
static void AnswerPcpOk(FakeGateway& g, uint32_t lifetime, uint16_t ext_port, const Addr16& addr) {
  g.answer = [=](const Bytes& req) -> std::vector<Datagram> {
    if (IsPcpMap(req)) return {Datagram{PcpReply(req, 0, lifetime, ext_port, addr)}};
    return {};
  };
}

static void TestRenewal() {
  std::printf("group: the renewal adds the same mapping again and never deletes it\n");
  FakeRouter r;
  Reset(&r);
  upnp::MapAsync(7200, upnp::Methods{});
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kOk; }, 1000));
  CHECK(WaitFor([&] { return r.AddCount() >= 3; }, 1000));  // the map and two renewals
  upnp::Unmap();
  CHECK(WaitFor([&] { return r.DeleteCount() == 1; }, 1000));
  std::lock_guard<std::mutex> l(r.mu);
  bool same = true;
  for (const auto& a : r.adds) same = same && a.port == 7200 && a.lan == "192.168.1.20" && a.lease == "3600";
  CHECK(same);
  CHECKF(r.adds.size() >= 3 && r.adds[1].t - r.adds[0].t >= 130 && r.adds[2].t - r.adds[1].t >= 130,
         "renewals at %lld / %lld ms after the map", r.adds.size() > 1 ? (long long)(r.adds[1].t - r.adds[0].t) : -1LL,
         r.adds.size() > 2 ? (long long)(r.adds[2].t - r.adds[0].t) : -1LL);
  CHECKF(r.discovers == 1, "%d router sessions opened (a successful renewal keeps the session)", r.discovers);
  // the only delete is Unmap's, after every add
  CHECK(r.deletes.size() == 1 && r.deletes[0] == 7200);
}

static void TestRenewalGivesUp() {
  std::printf("group: a failed renewal is retried until the lease ends, then gives up with lost + message\n");
  FakeRouter r;
  Reset(&r);
  const uint32_t lost0 = upnp::Get().lost;
  upnp::MapAsync(7200, upnp::Methods{});
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kOk; }, 1000));
  const auto t_map = Clock::now();
  {
    std::lock_guard<std::mutex> l(r.mu);
    r.add_default = 501;  // every renewal fails from here on (501: Action Failed)
  }
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kFailed; }, 2000));
  const int64_t gave_up_ms = Ms(t_map);
  const upnp::Result res = upnp::Get();
  CHECKF(res.lost == lost0 + 1, "lost %u -> %u", lost0, res.lost);
  CHECKF(res.message.find("UDP 7200 ran out and could not be renewed") != std::string::npos, "message '%s'", res.message.c_str());
  CHECKF(gave_up_ms >= 380 && gave_up_ms < 900, "gave up %lld ms after the map (lease 400 ms)", (long long)gave_up_ms);
  {
    std::lock_guard<std::mutex> l(r.mu);
    // attempts: at 150, then every 60 ms, the last at the lease's end (400): 150 210 270 330 390 400 -> 6 attempts,
    // each the held session's add plus a fresh session's add
    const size_t attempts = (r.adds.size() - 1) / 2;
    CHECKF(attempts >= 5 && attempts <= 7, "%zu renewal attempts (%zu adds)", attempts, r.adds.size());
    CHECKF(r.deletes.empty(), "%zu deletes during the renewals", r.deletes.size());
    bool spaced = true;  // every retry at least ~retry_ms after the previous attempt (the last may be the lease's end)
    for (size_t i = 3; i + 2 < r.adds.size(); i += 2) spaced = spaced && r.adds[i + 2].t - r.adds[i].t >= 5;
    CHECK(spaced);
  }
  // given up: the worker has ended, nothing more is tried
  const size_t n = r.AddCount();
  std::this_thread::sleep_for(std::chrono::milliseconds(400));
  CHECK(r.AddCount() == n);
  CHECK(upnp::Get().lost == lost0 + 1);
  upnp::Shutdown(2000);  // final review F4: end while r lives, so the next group's Reset never reaches a destroyed fake
}

static void TestRenewalRecovers() {
  std::printf("group: a renewal that fails once and then works keeps the mapping\n");
  FakeRouter r;
  Reset(&r);
  const uint32_t lost0 = upnp::Get().lost;
  upnp::MapAsync(7201, upnp::Methods{});
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kOk; }, 1000));
  {
    std::lock_guard<std::mutex> l(r.mu);
    r.add_script = {501, 501};  // the first renewal attempt: both of its adds fail
  }
  CHECK(WaitFor([&] { return r.AddCount() >= 5; }, 1500));  // map, failed attempt (2), retry, the next renewal
  std::this_thread::sleep_for(std::chrono::milliseconds(500));  // past the first lease's end
  const upnp::Result res = upnp::Get();
  CHECKF(res.state == upnp::State::kOk && res.lost == lost0, "state %d lost %u", int(res.state), res.lost);
  CHECK(r.DeleteCount() == 0);
  upnp::Shutdown(2000);
  CHECK(r.DeleteCount() == 1);
}

static void TestOtherPortAndPermanent() {
  std::printf("group: a map of another port replaces the old mapping; a permanent mapping is never renewed\n");
  FakeRouter r;
  Reset(&r);
  upnp::MapAsync(7200, upnp::Methods{});
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kOk; }, 1000));
  upnp::MapAsync(7202, upnp::Methods{});
  CHECK(WaitFor([&] { return r.DeleteCount() == 1; }, 1000));
  {
    std::lock_guard<std::mutex> l(r.mu);
    CHECK(r.deletes[0] == 7200);
  }
  FakeRouter p;
  Reset(&p);
  {
    std::lock_guard<std::mutex> l(p.mu);
    p.add_script = {725};  // only permanent leases
  }
  upnp::MapAsync(7203, upnp::Methods{});
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kOk; }, 1000));
  std::this_thread::sleep_for(std::chrono::milliseconds(500));
  {
    std::lock_guard<std::mutex> l(p.mu);
    CHECKF(p.adds.size() == 2 && p.adds[1].lease == "0", "%zu adds", p.adds.size());
  }
  upnp::Shutdown(2000);  // final review F4: end while p lives (its Delete + Forget land on p, not on the next fake)
}

// Router advice, part 2: Result::behind_router is true only with kOk when the gateway's verdict was private or it gave
// no outside address.
static void TestBehindRouterPrivateVerdict() {
  std::printf("group: behind_router_private_verdict\n");
  FakeRouter r;
  Reset(&r);
  {
    std::lock_guard<std::mutex> l(r.mu);
    r.verdict = upnp::detail::Igd::kPrivate;
    r.ext = "100.64.0.5";
  }
  upnp::MapAsync(7200, upnp::Methods{});
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kOk; }, 1000));
  const upnp::Result res = upnp::Get();
  CHECK(res.behind_router);
  CHECKF(res.message.find("behind another router") != std::string::npos, "message '%s'", res.message.c_str());
  upnp::Shutdown(2000);  // the leased mapping is torn down while this fake lives (never by the next group's Reset)
  CHECK(r.DeleteCount() == 1);
}

static void TestBehindRouterNoOutsideAddress() {
  std::printf("group: behind_router_no_outside_address\n");
  FakeRouter r;
  Reset(&r);
  {
    std::lock_guard<std::mutex> l(r.mu);
    r.verdict = upnp::detail::Igd::kConnected;
    r.ext = "";
  }
  upnp::MapAsync(7200, upnp::Methods{});
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kOk; }, 1000));
  CHECK(upnp::Get().behind_router);
  upnp::Shutdown(2000);  // the leased mapping is torn down while this fake lives (never by the next group's Reset)
  CHECK(r.DeleteCount() == 1);
}

static void TestPublicRouteNotBehind() {
  std::printf("group: public_route_not_behind\n");
  FakeRouter r;
  Reset(&r);
  upnp::MapAsync(7200, upnp::Methods{});
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kOk; }, 1000));
  const upnp::Result res = upnp::Get();
  CHECK(!res.behind_router);
  CHECKF(res.external_ip == "203.0.113.9", "external_ip '%s'", res.external_ip.c_str());
  upnp::Shutdown(2000);  // the leased mapping is torn down while this fake lives (never by the next group's Reset)
  CHECK(r.DeleteCount() == 1);
}

static void TestFailureAndUnmapClearBehind() {
  std::printf("group: failure_and_unmap_clear_behind\n");
  FakeRouter r;
  Reset(&r);
  {
    std::lock_guard<std::mutex> l(r.mu);
    r.verdict = upnp::detail::Igd::kPrivate;
    r.ext = "100.64.0.5";
  }
  upnp::MapAsync(7200, upnp::Methods{});
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kOk; }, 1000));
  CHECK(upnp::Get().behind_router);  // precondition: the private map set it
  {
    std::lock_guard<std::mutex> l(r.mu);
    r.add_default = 718;  // ConflictInMappingEntry: the router refuses the next map
  }
  upnp::MapAsync(7201, upnp::Methods{});  // another port: a fresh map that the router refuses
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kFailed; }, 1000));
  CHECK(!upnp::Get().behind_router);  // kWorking then kFailed both clear it (np_upnp.cpp MapAsync / DoMap)
  {
    std::lock_guard<std::mutex> l(r.mu);
    r.add_default = 0;
  }
  upnp::MapAsync(7200, upnp::Methods{});  // a private map again
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kOk; }, 1000));
  CHECK(upnp::Get().behind_router);  // precondition for the Unmap half
  upnp::Unmap();
  CHECK(WaitFor([&] { return upnp::Get().state == upnp::State::kIdle; }, 1000));
  CHECK(!upnp::Get().behind_router);  // the reset path (s.res = Result{}), not SetResult
  upnp::Shutdown(2000);  // the worker ends while this fake lives (it can still run just after kIdle; a Reset then
                         // would queue another unmap, whose Forget would reach this fake after it is gone)
}

// ================= PCP / NAT-PMP plan Task 2: the second step =================

static void TestUpnpSuccessNeverTouchesGateway() {
  std::printf("group: upnp_success_never_touches_gateway\n");
  FakeRouter r;
  FakeGateway g;
  AnswerPcpOk(g, 3600, 7200, Mapped(5, 6, 7, 8));
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 1000));
  const upnp::Result res = upnp::Get();
  CHECKF(res.method == upnp::Method::kUpnp && res.external_port == 7200, "method %d external_port %u", int(res.method),
         res.external_port);
  CHECKF(res.message == "UDP 7200 opened on the router via UPnP.", "message '%s'", res.message.c_str());
  upnp::Shutdown(2000);
  CHECKF(g.Calls() == 0, "%d gateway calls", g.Calls());
  CHECK(r.DeleteCount() == 1);  // the UPnP mapping is deleted by UPnP
}

static void TestIgdDownNeverTouchesGateway() {
  std::printf("group: igd_down_never_touches_gateway\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kDown;
  FakeGateway g;
  AnswerPcpOk(g, 3600, 7200, Mapped(5, 6, 7, 8));
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kFailed, 1000));
  const upnp::Result res = upnp::Get();
  CHECKF(res.message == "The router's internet connection is down (UPnP).", "message '%s'", res.message.c_str());
  CHECK(res.method == upnp::Method::kNone && res.external_port == 0);
  upnp::Shutdown(2000);
  CHECKF(g.Calls() == 0, "%d gateway calls", g.Calls());
}

static void TestNoDeviceThenPcpOk() {
  std::printf("group: no_device_then_pcp_ok\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  AnswerPcpOk(g, 3600, 7200, Mapped(5, 6, 7, 8));
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  const upnp::Result res = upnp::Get();
  CHECKF(res.method == upnp::Method::kPcp && res.external_port == 7200, "method %d external_port %u", int(res.method),
         res.external_port);
  CHECKF(res.message == "UDP 7200 opened on the router via PCP.", "message '%s'", res.message.c_str());
  CHECKF(res.external_ip == "5.6.7.8" && !res.behind_router, "external_ip '%s' behind %d", res.external_ip.c_str(),
         int(res.behind_router));
  CHECKF(res.lan_ip == "192.168.1.20", "lan_ip '%s'", res.lan_ip.c_str());
  const auto sends = g.Sends();
  CHECKF(sends.size() == 1 && IsPcpMap(sends[0].bytes), "%zu sends", sends.size());
  if (!sends.empty()) {
    const Bytes& b = sends[0].bytes;
    CHECK(Has(b, 4, {0x00, 0x00, 0x0E, 0x10}));  // lifetime 3600
    CHECK(Has(b, 8, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF, 0xC0, 0xA8, 0x01, 0x14}));  // client ::ffff:192.168.1.20
    std::lock_guard<std::mutex> l(g.mu);
    CHECK(g.made.size() == 1 && SameNonce(b, g.made[0]));  // bytes 24-35: the fake's nonce
    CHECK(Has(b, 40, {0x1C, 0x20, 0x1C, 0x20}));           // internal 7200, suggested 7200
  }
  upnp::Shutdown(2000);
  const auto after = g.Sends();
  CHECKF(after.size() == 2 && IsPcpDelete(after.back().bytes), "%zu sends after Shutdown", after.size());
}

static void TestRefused718ThenPcpOk() {
  std::printf("group: refused_718_then_pcp_ok\n");
  FakeRouter r;
  r.add_default = 718;
  FakeGateway g;
  AnswerPcpOk(g, 3600, 7200, Mapped(5, 6, 7, 8));
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  const upnp::Result res = upnp::Get();
  CHECKF(res.method == upnp::Method::kPcp && res.external_port == 7200, "method %d", int(res.method));
  CHECKF(res.message == "UDP 7200 opened on the router via PCP.", "message '%s'", res.message.c_str());
  CHECK(r.AddCount() == 1);
  upnp::Shutdown(2000);
  CHECK(r.DeleteCount() == 0);  // a PCP mapping is never deleted through UPnP
}

static void TestPcpUnsupportedThenNatPmpOk() {
  std::printf("group: pcp_unsupported_then_natpmp_ok\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  g.answer = [](const Bytes& req) -> std::vector<Datagram> {
    if (IsPcp(req)) return {Datagram{kPcpUnsupported}};
    if (IsNatAddr(req)) return {Datagram{NatAddrReply(0, {5, 6, 7, 8})}};
    if (IsNatMap(req) && Be32(req, 8) != 0) return {Datagram{NatMapReply(req, 0, 7200, 3600)}};
    return {};
  };
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  const upnp::Result res = upnp::Get();
  CHECKF(res.method == upnp::Method::kNatPmp && res.external_port == 7200, "method %d", int(res.method));
  CHECKF(res.message == "UDP 7200 opened on the router via NAT-PMP.", "message '%s'", res.message.c_str());
  CHECKF(res.external_ip == "5.6.7.8" && !res.behind_router, "external_ip '%s'", res.external_ip.c_str());
  const auto s = g.Sends();
  CHECKF(s.size() == 3 && IsPcpMap(s[0].bytes) && IsNatAddr(s[1].bytes) && IsNatMap(s[2].bytes), "%zu sends", s.size());
  if (s.size() == 3) {
    CHECK(s[2].bytes == (Bytes{0x00, 0x01, 0x00, 0x00, 0x1C, 0x20, 0x1C, 0x20, 0x00, 0x00, 0x0E, 0x10}));
  }
  upnp::Shutdown(2000);
}

static void TestOtherPortGranted() {
  std::printf("group: other_port_granted\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  AnswerPcpOk(g, 3600, 7300, Mapped(5, 6, 7, 8));
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  const upnp::Result res = upnp::Get();
  CHECKF(res.message == "UDP 7200 opened on the router via PCP as outside port 7300.", "message '%s'", res.message.c_str());
  CHECK(res.external_port == 7300);
  upnp::Shutdown(2000);
}

static upnp::Result MapWithPcpAddress(const Addr16& addr) {
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  AnswerPcpOk(g, 3600, 7200, addr);
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  const upnp::Result res = upnp::Get();
  upnp::Shutdown(2000);
  return res;
}

static void TestBehindRouterCarrierNat() {
  std::printf("group: behind_router_carrier_nat\n");
  const upnp::Result cgn = MapWithPcpAddress(Mapped(100, 64, 0, 5));
  CHECK(cgn.state == upnp::State::kOk && cgn.behind_router);
  CHECKF(cgn.message.find("via PCP, but it sits behind another router") != std::string::npos, "message '%s'",
         cgn.message.c_str());
  CHECKF(cgn.message == "UDP 7200 opened on the router via PCP, but it sits behind another router (no public address). "
                        "Use the LAN code, or Tailscale/ZeroTier.",
         "message '%s'", cgn.message.c_str());
  Addr16 v6{0x20, 0x01, 0x0D, 0xB8};  // 2001:db8::1 - not IPv4-mapped: no outside address
  v6[15] = 1;
  const upnp::Result six = MapWithPcpAddress(v6);
  CHECKF(six.state == upnp::State::kOk && six.behind_router && six.external_ip.empty(), "behind %d external_ip '%s'",
         int(six.behind_router), six.external_ip.c_str());
  const upnp::Result doc = MapWithPcpAddress(Mapped(203, 0, 113, 7));  // documentation blocks count as reserved
  CHECK(doc.state == upnp::State::kOk && doc.behind_router);
  const upnp::Result pub = MapWithPcpAddress(Mapped(5, 6, 7, 8));  // the control: a public address is not behind
  CHECK(pub.state == upnp::State::kOk && !pub.behind_router);
}

static upnp::Result FailWithPcpReply(uint8_t result, uint32_t lifetime) {
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  g.answer = [=](const Bytes& req) -> std::vector<Datagram> {
    if (IsPcpMap(req)) return {Datagram{PcpReply(req, result, lifetime, 7200, Mapped(5, 6, 7, 8))}};
    return {};
  };
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kFailed, 2000));
  const upnp::Result res = upnp::Get();
  upnp::Shutdown(2000);
  return res;
}

static void TestPcpZeroLifetimeRefused() {
  std::printf("group: pcp_zero_lifetime_refused\n");
  const upnp::Result res = FailWithPcpReply(0, 0);
  CHECKF(res.message == std::string(kNoDeviceText) + " PCP / NAT-PMP: refused (PCP granted no lifetime).", "message '%s'",
         res.message.c_str());
  CHECK(res.method == upnp::Method::kNone && res.external_port == 0);
}

static void TestPcpNotAuthorizedNamesOldMapping() {
  std::printf("group: pcp_not_authorized_names_old_mapping\n");
  const upnp::Result held = FailWithPcpReply(2, 1234);
  CHECKF(EndsWith(held.message, " PCP / NAT-PMP: refused (PCP result 2: not authorized; an earlier mapping of this port "
                                "may still be held for up to 1234 s)."),
         "message '%s'", held.message.c_str());
  const upnp::Result none = FailWithPcpReply(2, 0);
  CHECKF(EndsWith(none.message, " PCP / NAT-PMP: refused (PCP result 2: not authorized)."), "message '%s'",
         none.message.c_str());
}

static void TestHugeLifetimeClamped() {
  std::printf("group: huge_lifetime_clamped\n");
  // 0xFFFFFFFF: a static mapping (RFC 6887 11.3); 8589935: unclamped, its RenewDelayMs wraps to 204 ms and its lease in
  // uint32 ms to 408 ms (the lifetime on which a missing clamp renews at once)
  for (const uint32_t life : {0xFFFFFFFFu, 8589935u}) {
    FakeRouter r;
    r.verdict = upnp::detail::Igd::kNoDevice;
    FakeGateway g;
    AnswerPcpOk(g, life, 7200, Mapped(5, 6, 7, 8));
    Reset(&r, &g);
    upnp::MapAsync(7200, kAll);
    CHECK(WaitState(upnp::State::kOk, 2000));
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    const auto s = g.Sends();
    CHECKF(upnp::Get().state == upnp::State::kOk && CountIf(s, IsPcpMap) == 1, "lifetime %u: %zu MAP sends within 1 s",
           life, CountIf(s, IsPcpMap));
    upnp::Shutdown(2000);
  }
}

static void TestNatPmpCapSpansBothExchanges() {
  std::printf("group: natpmp_cap_spans_both_exchanges\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  // the address reply 140 ms after its request (inside the 150 ms give-up), the map never answered: the map exchange
  // ends at NAT-PMP's start + pm_cap_ms (200), about 60 ms after the map's first send, not 150 ms after it
  g.answer = [](const Bytes& req) -> std::vector<Datagram> {
    if (IsPcp(req)) return {Datagram{kPcpUnsupported}};
    if (IsNatAddr(req)) return {Datagram{NatAddrReply(0, {5, 6, 7, 8}), 140}};
    return {};
  };
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kFailed, 2000));
  int64_t t_fail = -1;  // the map exchange's Close, stamped on the worker (fix round 1: not the test thread's poll)
  {
    // Closes: PCP, the address, the map, then the map's no-answer delete (final review F1): the map's is the third
    std::lock_guard<std::mutex> l(g.mu);
    CHECKF(g.close_t.size() == 4, "%zu Closes (PCP, address, map, no-answer delete)", g.close_t.size());
    if (g.close_t.size() >= 2) t_fail = g.close_t[g.close_t.size() - 2];
  }
  const auto s = g.Sends();
  int64_t nat_first = -1, map_first = -1;
  for (const auto& x : s) {
    if (nat_first < 0 && IsNat(x.bytes)) nat_first = x.t;
    if (map_first < 0 && IsNatMap(x.bytes)) map_first = x.t;
  }
  CHECKF(map_first >= 0, "no map sent (the address reply did not count)");
  CHECKF(nat_first >= 0 && t_fail - nat_first < 300, "failed %lld ms after NAT-PMP's first send", (long long)(t_fail - nat_first));
  CHECKF(map_first >= 0 && t_fail - map_first < 120, "the map exchange lasted %lld ms (cap left ~60)",
         (long long)(t_fail - map_first));
  CHECKF(EndsWith(upnp::Get().message, " PCP / NAT-PMP: no answer from the router."), "message '%s'", upnp::Get().message.c_str());
  upnp::Shutdown(2000);
}

static void TestNatPmpAddressRefusedNoMap() {
  std::printf("group: natpmp_address_refused_no_map\n");
  for (const bool silent : {false, true}) {
    FakeRouter r;
    r.verdict = upnp::detail::Igd::kNoDevice;
    FakeGateway g;
    g.answer = [silent](const Bytes& req) -> std::vector<Datagram> {
      if (IsPcp(req)) return {Datagram{kPcpUnsupported}};
      if (IsNatAddr(req) && !silent) return {Datagram{NatAddrReply(2, {5, 6, 7, 8})}};
      return {};
    };
    Reset(&r, &g);
    upnp::MapAsync(7200, kAll);
    CHECK(WaitState(upnp::State::kFailed, 2000));
    const std::string want = silent ? " PCP / NAT-PMP: no answer from the router."
                                    : " PCP / NAT-PMP: refused (NAT-PMP result 2: not authorized).";
    CHECKF(upnp::Get().message == kNoDeviceText + want, "message '%s'", upnp::Get().message.c_str());
    const auto s = g.Sends();
    CHECKF(CountIf(s, IsNatMap) == 0 && CountIf(s, IsNatAddr) >= 1, "%zu map sends", CountIf(s, IsNatMap));
    upnp::Shutdown(2000);
  }
}

static void TestOpenFailureIsNoAnswer() {
  std::printf("group: open_failure_is_no_answer\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  g.open_ok = false;
  AnswerPcpOk(g, 3600, 7200, Mapped(5, 6, 7, 8));
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kFailed, 2000));
  CHECKF(upnp::Get().message == std::string(kNoDeviceText) + " PCP / NAT-PMP: no answer from the router.", "message '%s'",
         upnp::Get().message.c_str());
  CHECK(g.SendCount() == 0);
  upnp::Shutdown(2000);
}

static void TestFailureAfterPcpClearsMethod() {
  std::printf("group: failure_after_pcp_clears_method\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  AnswerPcpOk(g, 3600, 7300, Mapped(5, 6, 7, 8));
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  const upnp::Result ok = upnp::Get();
  CHECK(ok.method == upnp::Method::kPcp && ok.external_port == 7300);  // precondition
  {
    std::lock_guard<std::mutex> l(r.mu);
    r.verdict = upnp::detail::Igd::kDown;
  }
  upnp::MapAsync(7201, kAll);
  CHECK(WaitState(upnp::State::kFailed, 2000));
  const upnp::Result res = upnp::Get();
  CHECKF(res.method == upnp::Method::kNone && res.external_port == 0, "method %d external_port %u", int(res.method),
         res.external_port);
  const auto s = g.Sends();
  CHECKF(s.size() == 2 && IsPcpDelete(s[1].bytes), "%zu sends (the old PCP mapping's delete)", s.size());
  upnp::Shutdown(2000);
}

static void TestNoReplyEndsWithinCap() {
  std::printf("group: no_reply_ends_within_cap (shipped timings, about 2 s)\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  Reset(&r, &g, upnp::detail::Timing{});
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kFailed, 4000));
  const int64_t t_fail = Ms(g.t0);
  CHECKF(upnp::Get().message == std::string(kNoDeviceText) + " PCP / NAT-PMP: no answer from the router.", "message '%s'",
         upnp::Get().message.c_str());
  const auto s = g.Sends();
  // the three MAP sends, then the no-answer delete (final review F1)
  CHECKF(s.size() == 4 && CountIf(s, IsPcpMap) == 3 && IsPcpDelete(s.back().bytes), "%zu sends", s.size());
  if (s.size() == 4) {
    const int64_t a = s[1].t - s[0].t, b = s[2].t - s[0].t;
    CHECKF(a >= 250 && a < 400 && b >= 750 && b < 900, "resends at %lld / %lld ms", (long long)a, (long long)b);
    CHECKF(t_fail - s[0].t >= 1740 && t_fail - s[0].t < 2300, "failed %lld ms after the first send",
           (long long)(t_fail - s[0].t));
  }
  CHECK(CountIf(s, IsNat) == 0);
  upnp::Shutdown(2000);
}

static void TestRefusedReasonInMessage() {
  std::printf("group: refused_reason_in_message\n");
  const upnp::Result res = FailWithPcpReply(8, 30);
  CHECKF(EndsWith(res.message, " PCP / NAT-PMP: refused (PCP result 8: no resources)."), "message '%s'", res.message.c_str());
}

static void TestNoGatewayFound() {
  std::printf("group: no_gateway_found\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  g.find_ok = false;
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kFailed, 2000));
  CHECKF(upnp::Get().message == std::string(kNoDeviceText) + " PCP / NAT-PMP: no gateway found.", "message '%s'",
         upnp::Get().message.c_str());
  {
    std::lock_guard<std::mutex> l(g.mu);
    CHECK(g.finds == 1 && g.opens == 0 && g.sends.empty());
    CHECKF(g.hint == "192.168.1.20", "lan hint '%s'", g.hint.c_str());
  }
  upnp::Shutdown(2000);
}

static void TestReplyFromOtherSourceIgnored() {
  std::printf("group: reply_from_other_source_ignored\n");
  for (const bool good_last : {false, true}) {
    FakeRouter r;
    r.verdict = upnp::detail::Igd::kNoDevice;
    FakeGateway g;
    g.answer = [good_last](const Bytes& req) -> std::vector<Datagram> {
      if (!IsPcpMap(req)) return {};
      const Bytes ok = PcpReply(req, 0, 3600, 7200, Mapped(5, 6, 7, 8));
      std::vector<Datagram> v = {Datagram{ok, 5, {192, 168, 1, 1}, 5350}, Datagram{ok, 10, {192, 168, 1, 99}, 5351}};
      if (good_last) v.push_back(Datagram{ok, 15});
      return v;
    };
    Reset(&r, &g);
    upnp::MapAsync(7200, kAll);
    if (good_last) {
      CHECK(WaitState(upnp::State::kOk, 2000));
    } else {
      CHECK(WaitState(upnp::State::kFailed, 2000));
      CHECKF(EndsWith(upnp::Get().message, " PCP / NAT-PMP: no answer from the router."), "message '%s'",
             upnp::Get().message.c_str());
    }
    upnp::Shutdown(2000);
  }
}

static void TestShortLeaseRenewedAtHalf() {
  std::printf("group: short_lease_renewed_at_half\n");
  FakeRouter r;
  r.add_default = 718;  // UPnP refuses: a renewal that fell back to UPnP would show as a second Add
  FakeGateway g;
  AnswerPcpOk(g, 1, 7300, Mapped(5, 6, 7, 8));
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  CHECK(WaitFor([&] { return CountIf(g.Sends(), IsPcpMap) >= 3; }, 2500));  // the map and two renewals
  upnp::Unmap();
  CHECK(WaitState(upnp::State::kIdle, 1000));
  const auto s = g.Sends();
  std::vector<FakeGateway::SendRec> maps, dels;
  for (const auto& x : s) (IsPcpMap(x.bytes) ? maps : dels).push_back(x);
  pm::Nonce n0{};
  {
    std::lock_guard<std::mutex> l(g.mu);
    CHECKF(g.made.size() == 1, "%zu nonces made", g.made.size());
    if (!g.made.empty()) n0 = g.made[0];
  }
  if (maps.size() >= 3) {
    CHECKF(maps[1].t - maps[0].t >= 450 && maps[1].t - maps[0].t < 800 && maps[2].t - maps[1].t >= 450,
           "renewals at %lld / %lld ms after the map", (long long)(maps[1].t - maps[0].t), (long long)(maps[2].t - maps[0].t));
    for (size_t i = 1; i < 3; ++i) {
      CHECK(SameNonce(maps[i].bytes, n0));
      CHECK(Has(maps[i].bytes, 42, {0x1C, 0x84}));                          // suggested = the assigned port 7300
      CHECK(Has(maps[i].bytes, 54, {0xFF, 0xFF, 0x05, 0x06, 0x07, 0x08}));  // suggested address = the assigned one
      CHECK(Has(maps[i].bytes, 40, {0x1C, 0x20}));                          // internal port
    }
  }
  CHECKF(r.AddCount() == 1, "%zu UPnP adds", r.AddCount());
  CHECKF(dels.size() == 1, "%zu delete sends", dels.size());
  if (dels.size() == 1) {
    CHECK(IsPcpDelete(dels[0].bytes) && SameNonce(dels[0].bytes, n0));
    CHECK(Has(dels[0].bytes, 40, {0x1C, 0x20}));
    CHECK(Has(dels[0].bytes, 42, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0}));  // port 0, ::ffff:0.0.0.0
  }
  upnp::Shutdown(2000);
}

static void TestNatPmpRenewalSameMethod() {
  std::printf("group: natpmp_renewal_same_method\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  g.answer = [](const Bytes& req) -> std::vector<Datagram> {
    if (IsPcp(req)) return {Datagram{kPcpUnsupported}};
    if (IsNatAddr(req)) return {Datagram{NatAddrReply(0, {5, 6, 7, 8})}};
    if (IsNatMap(req) && Be32(req, 8) != 0) return {Datagram{NatMapReply(req, 0, 7300, 1)}};
    return {};
  };
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  CHECK(WaitFor([&] { return CountIf(g.Sends(), IsNatMap) >= 2; }, 2000));
  const auto s = g.Sends();
  size_t first_map = s.size();
  for (size_t i = 0; i < s.size(); ++i) {
    if (IsNatMap(s[i].bytes)) {
      first_map = i;
      break;
    }
  }
  size_t after_pcp = 0, after_addr = 0;
  const Bytes* renewal = nullptr;
  for (size_t i = first_map + 1; i < s.size(); ++i) {
    after_pcp += IsPcp(s[i].bytes) ? 1 : 0;
    after_addr += IsNatAddr(s[i].bytes) ? 1 : 0;
    if (!renewal && IsNatMap(s[i].bytes)) renewal = &s[i].bytes;
  }
  CHECKF(after_pcp == 0 && after_addr == 0, "%zu PCP and %zu address sends after the map", after_pcp, after_addr);
  CHECK(renewal && *renewal == (Bytes{0x00, 0x01, 0x00, 0x00, 0x1C, 0x20, 0x1C, 0x84, 0x00, 0x00, 0x0E, 0x10}));
  upnp::Shutdown(2000);
}

static void TestShutdownDuringRenewalDeletes() {
  std::printf("group: shutdown_during_renewal_deletes (shipped PCP / NAT-PMP timings)\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  int maps = 0;  // worker thread only (the answer runs there)
  g.answer = [&maps](const Bytes& req) -> std::vector<Datagram> {
    if (IsPcpMap(req) && maps++ == 0) return {Datagram{PcpReply(req, 0, 1, 7200, Mapped(5, 6, 7, 8))}};
    return {};  // the renewals: silent
  };
  Reset(&r, &g, FastDefaultPm());
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  CHECK(WaitFor([&] { return CountIf(g.Sends(), IsPcpMap) >= 2; }, 2000));  // the first renewal send
  const auto t = Clock::now();
  upnp::Shutdown(2000);
  const int64_t took = Ms(t);
  CHECKF(took < 2000, "Shutdown took %lld ms", (long long)took);
  const auto s = g.Sends();
  pm::Nonce n0{};
  {
    std::lock_guard<std::mutex> l(g.mu);
    if (!g.made.empty()) n0 = g.made[0];
  }
  CHECKF(!s.empty() && IsPcpDelete(s.back().bytes) && SameNonce(s.back().bytes, n0), "%zu sends, the last no delete",
         s.size());
  std::printf("info: shutdown during a renewal took %lld ms\n", (long long)took);
}

static void TestRenewalPortChangeUpdatesResult() {
  std::printf("group: renewal_port_change_updates_result\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  int maps = 0;
  g.answer = [&maps](const Bytes& req) -> std::vector<Datagram> {
    if (!IsPcpMap(req)) return {};
    const uint16_t port = maps++ == 0 ? 7300 : 7301;
    return {Datagram{PcpReply(req, 0, 1, port, Mapped(5, 6, 7, 8))}};
  };
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  CHECK(upnp::Get().external_port == 7300);  // precondition
  CHECK(WaitFor([&] { return upnp::Get().external_port == 7301; }, 2000));
  const upnp::Result res = upnp::Get();
  CHECKF(res.state == upnp::State::kOk && res.message == "UDP 7200 opened on the router via PCP as outside port 7301.",
         "state %d message '%s'", int(res.state), res.message.c_str());
  upnp::Shutdown(2000);
}

static void TestPcpRenewalGivesUp() {
  std::printf("group: pcp_renewal_gives_up\n");
  FakeRouter r;
  r.add_default = 718;
  FakeGateway g;
  int maps = 0;
  g.answer = [&maps](const Bytes& req) -> std::vector<Datagram> {
    if (IsPcpMap(req) && maps++ == 0) return {Datagram{PcpReply(req, 0, 1, 7300, Mapped(5, 6, 7, 8))}};
    return {};
  };
  Reset(&r, &g);
  const uint32_t lost0 = upnp::Get().lost;
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  CHECK(WaitState(upnp::State::kFailed, 3000));
  const int64_t t_fail = Ms(g.t0);
  const upnp::Result res = upnp::Get();
  const auto s = g.Sends();
  // lease 1000 ms: renewal at 500 (ends 650), retries at 710 (ends 860) and 920 (ends 1070, past the lease: give-up)
  CHECKF(!s.empty() && t_fail - s[0].t >= 950 && t_fail - s[0].t < 1400, "gave up %lld ms after the map",
         s.empty() ? -1LL : (long long)(t_fail - s[0].t));
  CHECKF(res.lost == lost0 + 1, "lost %u -> %u", lost0, res.lost);
  CHECKF(res.message == "The router's mapping of UDP 7200 ran out and could not be renewed (PCP: no answer from the "
                        "router). Forward UDP 7200 by hand, or play over Tailscale/ZeroTier.",
         "message '%s'", res.message.c_str());
  CHECK(res.method == upnp::Method::kNone && res.external_port == 0);
  CHECKF(r.AddCount() == 1 && CountIf(s, IsNat) == 0, "%zu UPnP adds, %zu NAT-PMP sends", r.AddCount(), CountIf(s, IsNat));
  CHECKF(CountIf(s, IsPcpMap) >= 4, "%zu MAP sends (the map and the renewal attempts)", CountIf(s, IsPcpMap));
  upnp::Shutdown(2000);
}

static void TestNatPmpDeleteOnShutdown() {
  std::printf("group: natpmp_delete_on_shutdown (shipped PCP / NAT-PMP timings)\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  g.answer = [](const Bytes& req) -> std::vector<Datagram> {
    if (IsPcp(req)) return {Datagram{kPcpUnsupported}};
    if (IsNatAddr(req)) return {Datagram{NatAddrReply(0, {5, 6, 7, 8})}};
    if (IsNatMap(req) && Be32(req, 8) != 0) return {Datagram{NatMapReply(req, 0, 7200, 3600)}};
    return {};  // the delete: no reply (the worker waits pm_delete_wait_ms)
  };
  Reset(&r, &g, FastDefaultPm());
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  const auto t = Clock::now();
  upnp::Shutdown(2000);
  const int64_t took = Ms(t);
  CHECKF(took < 500, "Shutdown took %lld ms", (long long)took);
  CHECKF(took >= 240, "Shutdown took %lld ms (the unanswered delete waits pm_delete_wait_ms, 250)", (long long)took);
  const auto s = g.Sends();
  CHECK(!s.empty() && s.back().bytes == (Bytes{0x00, 0x01, 0x00, 0x00, 0x1C, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
  CHECK(CountIf(s, IsNatMap) == 2);
  {
    // the delete's wait is paced too (Task 2 re-review N1): every Receive returns 0 at once once the map is held, so
    // the unanswered delete's 250 ms costs one Receive call per slice (100 + 100 + 50), never a spin
    FakeRouter r2;
    r2.verdict = upnp::detail::Igd::kNoDevice;
    FakeGateway g2;
    g2.answer = g.answer;
    Reset(&r2, &g2, FastDefaultPm());
    upnp::MapAsync(7200, kAll);
    CHECK(WaitState(upnp::State::kOk, 2000));
    int before = 0;
    {
      std::lock_guard<std::mutex> l(g2.mu);
      g2.early = -1;  // the worker is between renewals (no Receive call in flight): the delete meets only early zeros
      before = g2.receives;
    }
    const auto t2 = Clock::now();
    upnp::Shutdown(2000);
    const int64_t took2 = Ms(t2);
    int calls = 0;
    {
      std::lock_guard<std::mutex> l(g2.mu);
      calls = g2.receives - before;
    }
    CHECKF(calls >= 1 && calls <= 8, "%d Receive calls in the delete's 250 ms (about 3: one per slice)", calls);
    CHECKF(took2 >= 240 && took2 < 500, "early-mode Shutdown took %lld ms", (long long)took2);
    const auto s2 = g2.Sends();
    CHECK(!s2.empty() && s2.back().bytes == (Bytes{0x00, 0x01, 0x00, 0x00, 0x1C, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                    0x00}));  // the delete went out
  }
}

static void TestUnmapDuringStepCancelsAndDeletes() {
  std::printf("group: unmap_during_step_cancels_and_deletes (shipped PCP / NAT-PMP timings)\n");
  // after the first send, and after the last resend (750 ms: nothing more to send, only the wait to 1750 ms is left)
  for (const size_t at : {size_t(1), size_t(3)}) {
    FakeRouter r;
    r.verdict = upnp::detail::Igd::kNoDevice;
    FakeGateway g;
    Reset(&r, &g, FastDefaultPm());
    upnp::MapAsync(7200, kAll);
    CHECK(WaitFor([&] { return g.SendCount() >= at; }, 2000));
    const auto t = Clock::now();
    upnp::Unmap();
    CHECKF(WaitState(upnp::State::kIdle, 300), "after send %zu: not idle within 300 ms", at);
    const int64_t took = Ms(t);
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    const auto s = g.Sends();
    pm::Nonce n0{};
    {
      std::lock_guard<std::mutex> l(g.mu);
      if (!g.made.empty()) n0 = g.made[0];
    }
    CHECKF(CountIf(s, IsPcpMap) == at && CountIf(s, IsPcpDelete) == 1, "after send %zu: %zu MAP and %zu delete sends", at,
           CountIf(s, IsPcpMap), CountIf(s, IsPcpDelete));
    CHECK(!s.empty() && IsPcpDelete(s.back().bytes) && SameNonce(s.back().bytes, n0));
    CHECK(upnp::Get().state == upnp::State::kIdle);
    std::printf("info: unmap after send %zu: idle after %lld ms\n", at, (long long)took);
    upnp::Shutdown(2000);
  }
}

static void TestShutdownDuringStepWithin2000() {
  std::printf("group: shutdown_during_step_within_2000 (shipped timings)\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  Reset(&r, &g, upnp::detail::Timing{});
  upnp::MapAsync(7200, kAll);
  CHECK(WaitFor([&] { return g.SendCount() >= 1; }, 2000));
  const auto t = Clock::now();
  upnp::Shutdown(2000);
  const int64_t took = Ms(t);
  CHECKF(took < 600, "Shutdown took %lld ms (cancel within ~100 ms; fix round 1 bound)", (long long)took);
  CHECK(upnp::Get().state == upnp::State::kIdle);
  std::printf("info: shutdown during the step took %lld ms\n", (long long)took);
}

static void TestJoinerMethodsNeverTouchGateway() {
  std::printf("group: joiner_methods_never_touch_gateway\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  AnswerPcpOk(g, 3600, 7200, Mapped(5, 6, 7, 8));
  Reset(&r, &g);
  upnp::MapAsync(7200, upnp::Methods{});
  CHECK(WaitState(upnp::State::kFailed, 1000));
  CHECKF(upnp::Get().message == kNoDeviceText, "message '%s'", upnp::Get().message.c_str());
  upnp::Shutdown(2000);
  CHECKF(g.Calls() == 0, "%d gateway calls", g.Calls());
}

static void TestOnlyNatPmpSkipsUpnp() {
  std::printf("group: only_natpmp_skips_upnp\n");
  FakeRouter r;
  FakeGateway g;
  Reset(&r, &g);
  upnp::MapAsync(7200, upnp::Methods{false, false, true});
  CHECK(WaitState(upnp::State::kFailed, 2000));
  CHECKF(upnp::Get().message == "PCP / NAT-PMP: no answer from the router. Forward UDP 7200 by hand, or play over "
                                "Tailscale/ZeroTier.",
         "message '%s'", upnp::Get().message.c_str());
  const auto s = g.Sends();
  CHECKF(!s.empty() && CountIf(s, IsNat) == s.size(), "%zu sends, %zu NAT-PMP", s.size(), CountIf(s, IsNat));
  CHECKF(r.Discovers() == 0 && r.AddCount() == 0, "%d discovers", r.Discovers());
  upnp::Shutdown(2000);
}

static void TestWorkingMessage() {
  std::printf("group: working_message\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;  // silent: the step takes pm_give_up_ms (150)
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  const upnp::Result now = upnp::Get();
  CHECKF(now.state == upnp::State::kWorking && now.message == "Asking the router to open the port...", "state %d '%s'",
         int(now.state), now.message.c_str());
  CHECK(WaitFor([&] { return g.SendCount() >= 1; }, 1000));  // UPnP has failed, the step runs: still kWorking
  CHECK(upnp::Get().state == upnp::State::kWorking);
  CHECK(WaitState(upnp::State::kFailed, 2000));
  upnp::Shutdown(2000);
}

// ================= Task 2 fix round 1 =================

static void TestEarlyReceiveIsPaced() {
  std::printf("group: early_receive_is_paced (ruling A)\n");
  {
    // every Receive returns 0 at once: the exchange still ends at its give-up, one Receive call per slice
    FakeRouter r;
    r.verdict = upnp::detail::Igd::kNoDevice;
    FakeGateway g;
    g.early = -1;
    Reset(&r, &g);
    upnp::MapAsync(7200, kAll);
    CHECK(WaitState(upnp::State::kFailed, 2000));
    CHECKF(EndsWith(upnp::Get().message, " PCP / NAT-PMP: no answer from the router."), "message '%s'",
           upnp::Get().message.c_str());
    const auto s = g.Sends();
    {
      std::lock_guard<std::mutex> l(g.mu);
      // two Closes: the exchange's, then the no-answer delete's (final review F1; the delete waits 0 ms, no Receive)
      CHECKF(g.close_t.size() == 2, "%zu Closes (the exchange and its no-answer delete)", g.close_t.size());
      const int64_t end = g.close_t.size() < 2 || s.empty() ? -1 : g.close_t[g.close_t.size() - 2] - s[0].t;
      // Fast: sends at 0 / 20 / 60, give-up at 150 -> slices 0-20, 20-60, 60-150 (90 ms: one slice) = 3 calls
      CHECKF(end >= 145 && end < 300, "the exchange ended %lld ms after its first send (give-up 150)", (long long)end);
      CHECKF(g.receives >= 2 && g.receives <= 8, "%d Receive calls in one exchange (about give-up / 100 + 3)",
             g.receives);
      CHECKF(s.size() == 4 && IsPcpDelete(s.back().bytes), "%zu sends (three MAP, then the no-answer delete)", s.size());
    }
    upnp::Shutdown(2000);  // while r and g live
  }
  {
    // two early zeros, then a reply 30 ms after the send: the early errors do not end the exchange
    FakeRouter r;
    r.verdict = upnp::detail::Igd::kNoDevice;
    FakeGateway g;
    g.early = 2;
    g.answer = [](const Bytes& req) -> std::vector<Datagram> {
      if (IsPcpMap(req)) return {Datagram{PcpReply(req, 0, 3600, 7200, Mapped(5, 6, 7, 8)), 30}};
      return {};
    };
    Reset(&r, &g);
    upnp::MapAsync(7200, kAll);
    CHECK(WaitState(upnp::State::kOk, 2000));
    upnp::Shutdown(2000);
  }
}

static void TestSendFailureIsNoAnswer() {
  std::printf("group: send_failure_is_no_answer (ruling A)\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  g.send_ok = false;
  AnswerPcpOk(g, 3600, 7200, Mapped(5, 6, 7, 8));
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kFailed, 2000));
  CHECKF(upnp::Get().message == std::string(kNoDeviceText) + " PCP / NAT-PMP: no answer from the router.", "message '%s'",
         upnp::Get().message.c_str());
  {
    std::lock_guard<std::mutex> l(g.mu);
    CHECKF(g.sends.size() == 1 && g.opens == 1 && g.closes == 1, "%zu send attempts, %d opens, %d closes",
           g.sends.size(), g.opens, g.closes);  // no further sends in that exchange, no NAT-PMP
  }
  upnp::Shutdown(2000);
}

// A mapping granted with lifetime 1 whose every renewal gets `renewal`: the give-up text names the protocol once.
static std::string RenewalGiveUpText(bool natpmp, std::function<Bytes(const Bytes& req)> renewal) {
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  int maps = 0;
  g.answer = [&maps, natpmp, renewal](const Bytes& req) -> std::vector<Datagram> {
    if (natpmp) {
      if (IsPcp(req)) return {Datagram{kPcpUnsupported}};
      if (IsNatAddr(req)) return {Datagram{NatAddrReply(0, {5, 6, 7, 8})}};
      if (!IsNatMap(req) || Be32(req, 8) == 0) return {};
      if (maps++ == 0) return {Datagram{NatMapReply(req, 0, 7200, 1)}};
      return {Datagram{renewal(req)}};
    }
    if (!IsPcpMap(req)) return {};
    if (maps++ == 0) return {Datagram{PcpReply(req, 0, 1, 7200, Mapped(5, 6, 7, 8))}};
    return {Datagram{renewal(req)}};
  };
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  CHECK(WaitState(upnp::State::kFailed, 3000));
  const std::string m = upnp::Get().message;
  upnp::Shutdown(2000);
  return m;
}

static void TestRenewalGiveUpNamesProtocolOnce() {
  std::printf("group: renewal_give_up_names_protocol_once (ruling C)\n");
  const std::string tail = " Forward UDP 7200 by hand, or play over Tailscale/ZeroTier.";
  const std::string refused =
      RenewalGiveUpText(false, [](const Bytes& req) { return PcpReply(req, 8, 30, 7200, Mapped(5, 6, 7, 8)); });
  CHECKF(refused == "The router's mapping of UDP 7200 ran out and could not be renewed (PCP result 8: no resources)." + tail,
         "message '%s'", refused.c_str());
  const std::string zero =
      RenewalGiveUpText(false, [](const Bytes& req) { return PcpReply(req, 0, 0, 7200, Mapped(5, 6, 7, 8)); });
  CHECKF(zero == "The router's mapping of UDP 7200 ran out and could not be renewed (PCP granted no lifetime)." + tail,
         "message '%s'", zero.c_str());
  const std::string nat = RenewalGiveUpText(true, [](const Bytes& req) { return NatMapReply(req, 3, 7200, 0); });
  CHECKF(nat == "The router's mapping of UDP 7200 ran out and could not be renewed (NAT-PMP result 3: network failure)." +
                    tail,
         "message '%s'", nat.c_str());
}

static void TestNotIgdThenPcpOk() {
  std::printf("group: not_igd_then_pcp_ok\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNotIgd;
  FakeGateway g;
  AnswerPcpOk(g, 3600, 7200, Mapped(5, 6, 7, 8));
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  const upnp::Result res = upnp::Get();
  CHECKF(res.method == upnp::Method::kPcp && res.message == "UDP 7200 opened on the router via PCP.", "method %d '%s'",
         int(res.method), res.message.c_str());
  upnp::Shutdown(2000);
}

static void TestUnmapDuringNatPmpMapDeletes() {
  std::printf("group: unmap_during_natpmp_map_deletes (shipped PCP / NAT-PMP timings)\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  g.answer = [](const Bytes& req) -> std::vector<Datagram> {
    if (IsPcp(req)) return {Datagram{kPcpUnsupported}};
    if (IsNatAddr(req)) return {Datagram{NatAddrReply(0, {5, 6, 7, 8})}};
    return {};  // the map: silent
  };
  Reset(&r, &g, FastDefaultPm());
  upnp::MapAsync(7200, kAll);
  CHECK(WaitFor([&] { return CountIf(g.Sends(), IsNatMap) >= 1; }, 2000));
  upnp::Unmap();
  CHECK(WaitState(upnp::State::kIdle, 300));
  std::this_thread::sleep_for(std::chrono::milliseconds(300));
  const auto s = g.Sends();
  size_t maps = 0, dels = 0;
  for (const auto& x : s) {
    if (IsNatMap(x.bytes)) (Be32(x.bytes, 8) != 0 ? maps : dels) += 1;
  }
  CHECKF(maps == 1 && dels == 1, "%zu NAT-PMP maps, %zu deletes", maps, dels);
  CHECK(!s.empty() && s.back().bytes == (Bytes{0x00, 0x01, 0x00, 0x00, 0x1C, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
  upnp::Shutdown(2000);
}

static void TestLanIpFromSelfWhenUpnpGaveNone() {
  std::printf("group: lan_ip_from_self_when_upnp_gave_none\n");
  for (const bool upnp_lan : {false, true}) {
    FakeRouter r;
    r.verdict = upnp::detail::Igd::kNoDevice;
    r.lan_text = upnp_lan ? "192.168.1.20" : "";
    FakeGateway g;
    g.self = {192, 168, 1, 33};  // differs from UPnP's LAN address, so the two sources are told apart
    AnswerPcpOk(g, 3600, 7200, Mapped(5, 6, 7, 8));
    Reset(&r, &g);
    upnp::MapAsync(7200, kAll);
    CHECK(WaitState(upnp::State::kOk, 2000));
    const std::string want = upnp_lan ? "192.168.1.20" : "192.168.1.33";
    CHECKF(upnp::Get().lan_ip == want, "lan_ip '%s' (want '%s')", upnp::Get().lan_ip.c_str(), want.c_str());
    upnp::Shutdown(2000);
  }
}

static void TestNatPmpShippedCapEndsMap() {
  std::printf("group: natpmp_shipped_cap_ends_map (shipped timings, about 2 s)\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  // the address answered at 1,500 ms (inside its 1,750 ms give-up), the map silent: the 2,000 ms NAT-PMP cap ends the
  // map exchange about 500 ms after its first send, long before that exchange's own give-up (1,750)
  g.answer = [](const Bytes& req) -> std::vector<Datagram> {
    if (IsPcp(req)) return {Datagram{kPcpUnsupported}};
    if (IsNatAddr(req)) return {Datagram{NatAddrReply(0, {5, 6, 7, 8}), 1500}};
    return {};
  };
  Reset(&r, &g, upnp::detail::Timing{});
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kFailed, 5000));
  const auto s = g.Sends();
  int64_t nat_open = -1, map_first = -1, end = -1;
  for (const auto& x : s) {
    if (map_first < 0 && IsNatMap(x.bytes)) map_first = x.t;
  }
  {
    // Closes: PCP, the address, the map, then the map's no-answer delete (final review F1): the map's is the third.
    // Opens in the same order: NAT-PMP's first is the second (the address exchange's).
    std::lock_guard<std::mutex> l(g.mu);
    CHECKF(g.close_t.size() == 4 && g.open_t.size() == 4, "%zu Closes, %zu Opens (PCP, address, map, no-answer delete)",
           g.close_t.size(), g.open_t.size());
    if (g.close_t.size() >= 2) end = g.close_t[g.close_t.size() - 2];
    if (g.open_t.size() >= 2) nat_open = g.open_t[1];
  }
  CHECKF(map_first >= 0 && nat_open >= 0, "no map sent");
  // measured from NAT-PMP's first Open (final review F4): the cap starts just before it, so load between Open and the
  // first Send no longer eats the room below 2,000. Load still widens the cap-to-Open gap and moves the right build
  // DOWN toward a smaller cap, so the floor sits midway: 1,950 leaves ~55 ms below the clean ~2,005 and ~50 ms above a
  // 1,900 ms cap (measured 1,901) (final review re-review, F4).
  CHECKF(end - nat_open >= 1950 && end - nat_open < 2150, "NAT-PMP ended %lld ms after its first Open (cap 2000)",
         (long long)(end - nat_open));
  std::printf("info: NAT-PMP ended %lld ms after its first Open (bounds 1950-2150)\n", (long long)(end - nat_open));
  CHECKF(map_first >= 0 && end - map_first < 700, "the map exchange lasted %lld ms", (long long)(end - map_first));
  CHECKF(EndsWith(upnp::Get().message, " PCP / NAT-PMP: no answer from the router."), "message '%s'", upnp::Get().message.c_str());
  upnp::Shutdown(2000);
}

// ================= final review fix 1 =================

// F1: a step that ends "no answer" after its map went out deletes what the router may have granted unseen (a reply after
// the cap, from another source, or one that parsed as kIgnore), as the cancel branch does (plan Deviation 2); a NAT-PMP
// address exchange that went unanswered sent no map, so nothing is deleted then.
static void TestNoAnswerDeletesPossibleGrant() {
  std::printf("group: no_answer_deletes_possible_grant (final review F1)\n");
  const std::string no_answer = std::string(kNoDeviceText) + " PCP / NAT-PMP: no answer from the router.";
  {
    // PCP silent: the three MAP sends, then one PCP delete (lifetime 0, the map's nonce, suggested port and address 0)
    FakeRouter r;
    r.verdict = upnp::detail::Igd::kNoDevice;
    FakeGateway g;
    Reset(&r, &g);
    upnp::MapAsync(7200, kAll);
    CHECK(WaitState(upnp::State::kFailed, 2000));
    CHECKF(upnp::Get().message == no_answer, "PCP silent: message '%s'", upnp::Get().message.c_str());
    const auto s = g.Sends();
    pm::Nonce n0{};
    {
      std::lock_guard<std::mutex> l(g.mu);
      CHECKF(g.made.size() == 1, "%zu nonces made", g.made.size());
      if (!g.made.empty()) n0 = g.made[0];
    }
    CHECKF(s.size() == 4 && CountIf(s, IsPcpMap) == 3 && CountIf(s, IsPcpDelete) == 1 && IsPcpDelete(s.back().bytes),
           "PCP silent: %zu sends, %zu MAP, %zu delete, the last a delete: %d", s.size(), CountIf(s, IsPcpMap),
           CountIf(s, IsPcpDelete), int(!s.empty() && IsPcpDelete(s.back().bytes)));
    if (!s.empty() && IsPcpDelete(s.back().bytes)) {
      const Bytes& d = s.back().bytes;
      CHECK(Has(d, 4, {0, 0, 0, 0}));  // lifetime 0
      CHECK(SameNonce(d, n0));         // the map's nonce
      CHECK(Has(d, 40, {0x1C, 0x20}));  // internal port 7200
      CHECK(Has(d, 42, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF, 0, 0, 0, 0}));  // port 0, ::ffff:0.0.0.0
    }
    upnp::Shutdown(2000);
    CHECKF(g.SendCount() == s.size(), "PCP silent: %zu sends after Shutdown (nothing held: none more)", g.SendCount());
  }
  {
    // NAT-PMP: the address answered, the map silent: the sends end with NatPmpMapRequest(7200, 0, 0)
    FakeRouter r;
    r.verdict = upnp::detail::Igd::kNoDevice;
    FakeGateway g;
    g.answer = [](const Bytes& req) -> std::vector<Datagram> {
      if (IsPcp(req)) return {Datagram{kPcpUnsupported}};
      if (IsNatAddr(req)) return {Datagram{NatAddrReply(0, {5, 6, 7, 8})}};
      return {};  // the map: silent
    };
    Reset(&r, &g);
    upnp::MapAsync(7200, kAll);
    CHECK(WaitState(upnp::State::kFailed, 2000));
    CHECKF(upnp::Get().message == no_answer, "NAT-PMP map silent: message '%s'", upnp::Get().message.c_str());
    const auto s = g.Sends();
    size_t maps = 0, dels = 0;
    for (const auto& x : s) {
      if (IsNatMap(x.bytes)) (Be32(x.bytes, 8) != 0 ? maps : dels) += 1;
    }
    CHECKF(maps >= 1 && dels == 1, "NAT-PMP map silent: %zu maps, %zu deletes", maps, dels);
    CHECK(!s.empty() && s.back().bytes == (Bytes{0x00, 0x01, 0x00, 0x00, 0x1C, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
    upnp::Shutdown(2000);
  }
  {
    // NAT-PMP address silent: no map was sent, so no delete at all
    FakeRouter r;
    r.verdict = upnp::detail::Igd::kNoDevice;
    FakeGateway g;
    g.answer = [](const Bytes& req) -> std::vector<Datagram> {
      if (IsPcp(req)) return {Datagram{kPcpUnsupported}};
      return {};  // the address: silent
    };
    Reset(&r, &g);
    upnp::MapAsync(7200, kAll);
    CHECK(WaitState(upnp::State::kFailed, 2000));
    CHECKF(upnp::Get().message == no_answer, "NAT-PMP address silent: message '%s'", upnp::Get().message.c_str());
    const auto s = g.Sends();
    CHECKF(CountIf(s, IsNatMap) == 0 && CountIf(s, IsPcpDelete) == 0 && CountIf(s, IsNatAddr) == 3 && s.size() == 4,
           "NAT-PMP address silent: %zu sends, %zu NAT-PMP map or delete, %zu PCP deletes", s.size(), CountIf(s, IsNatMap),
           CountIf(s, IsPcpDelete));
    upnp::Shutdown(2000);
  }
}

// F2: every Open of a step (each exchange) and of the held mapping's delete gets the gateway address Find gave, never
// this PC's own address.
static void TestOpenGetsGatewayAddress() {
  std::printf("group: open_gets_gateway_address (final review F2)\n");
  FakeRouter r;
  r.verdict = upnp::detail::Igd::kNoDevice;
  FakeGateway g;
  const pm::Ipv4 gw{10, 1, 2, 254};
  g.gw = gw;  // what Find gives; g.self stays 192.168.1.20
  g.answer = [gw](const Bytes& req) -> std::vector<Datagram> {
    if (IsPcp(req)) return {Datagram{kPcpUnsupported, 0, gw}};
    if (IsNatAddr(req)) return {Datagram{NatAddrReply(0, {5, 6, 7, 8}), 0, gw}};
    if (IsNatMap(req) && Be32(req, 8) != 0) return {Datagram{NatMapReply(req, 0, 7200, 3600), 0, gw}};
    return {};
  };
  Reset(&r, &g);
  upnp::MapAsync(7200, kAll);
  CHECK(WaitState(upnp::State::kOk, 2000));
  upnp::Shutdown(2000);  // the held mapping's delete (SendDelete's Open)
  const auto s = g.Sends();
  CHECK(!s.empty() && s.back().bytes == (Bytes{0x00, 0x01, 0x00, 0x00, 0x1C, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}));
  std::lock_guard<std::mutex> l(g.mu);
  size_t to_gw = 0;
  for (const auto& a : g.open_addr) to_gw += a == gw ? 1 : 0;
  CHECKF(g.open_addr.size() == 4 && to_gw == 4, "%zu Opens (PCP, address, map, delete), %zu of them to 10.1.2.254",
         g.open_addr.size(), to_gw);
}

static void TestIndependentRetailAndLobbySlots() {
  std::printf("group: independent_retail_and_lobby_slots\n");
  FakeRouter r;
  FakeGateway g;
  upnp::detail::Timing t;
  t.renew_ms = 60;
  t.retry_ms = 40;
  t.lease_ms = 500;
  Reset(&r, &g, t);
  // Retail maps 7240 while Lobby stays idle.
  upnp::MapAsync(7240, kAll, upnp::Slot::kRetail);
  CHECK(WaitFor([&] { return upnp::Get(upnp::Slot::kRetail).state == upnp::State::kOk; }, 1000));
  CHECK(upnp::Get(upnp::Slot::kLobby).state == upnp::State::kIdle);
  CHECK(upnp::Get(upnp::Slot::kRetail).external_port == 7240);
  // Lobby maps 7200 independently; Retail stays kOk and neither deletes the other.
  upnp::MapAsync(7200, kAll, upnp::Slot::kLobby);
  CHECK(WaitFor([&] { return upnp::Get(upnp::Slot::kLobby).state == upnp::State::kOk; }, 1000));
  CHECK(upnp::Get(upnp::Slot::kRetail).state == upnp::State::kOk);
  CHECK(upnp::Get(upnp::Slot::kLobby).external_port == 7200);
  // Both slots renew on the shared worker.
  CHECK(WaitFor([&] {
    std::lock_guard<std::mutex> l(r.mu);
    int c7240 = 0, c7200 = 0;
    for (const auto& a : r.adds) {
      if (a.port == 7240) ++c7240;
      if (a.port == 7200) ++c7200;
    }
    return c7240 >= 2 && c7200 >= 2;
  }, 1500));
  // Unmapping Lobby deletes only 7200; Retail stays kOk and keeps 7240 mapped.
  upnp::Unmap(upnp::Slot::kLobby);
  CHECK(WaitFor([&] { return upnp::Get(upnp::Slot::kLobby).state == upnp::State::kIdle; }, 1000));
  CHECK(upnp::Get(upnp::Slot::kRetail).state == upnp::State::kOk);
  {
    std::lock_guard<std::mutex> l(r.mu);
    CHECK(r.deletes.size() == 1 && r.deletes[0] == 7200);
  }
  // Shutdown cleans up Retail (7240) too.
  upnp::Shutdown(2000);
  CHECK(upnp::Get(upnp::Slot::kRetail).state == upnp::State::kIdle);
  {
    std::lock_guard<std::mutex> l(r.mu);
    CHECK(r.deletes.size() == 2 && r.deletes[0] == 7200 && r.deletes[1] == 7240);
  }
  // Shared-port guard: if both slots map the same port, unmapping one keeps the router mapping until both unmap.
  FakeRouter r2;
  Reset(&r2, &g);
  upnp::MapAsync(7240, kAll, upnp::Slot::kRetail);
  CHECK(WaitFor([&] { return upnp::Get(upnp::Slot::kRetail).state == upnp::State::kOk; }, 1000));
  upnp::MapAsync(7240, kAll, upnp::Slot::kLobby);
  CHECK(WaitFor([&] { return upnp::Get(upnp::Slot::kLobby).state == upnp::State::kOk; }, 1000));
  upnp::Unmap(upnp::Slot::kLobby);
  CHECK(WaitFor([&] { return upnp::Get(upnp::Slot::kLobby).state == upnp::State::kIdle; }, 1000));
  {
    std::lock_guard<std::mutex> l(r2.mu);
    CHECK(r2.deletes.empty());
  }
  upnp::Shutdown(2000);
  {
    std::lock_guard<std::mutex> l(r2.mu);
    CHECK(r2.deletes.size() == 1 && r2.deletes[0] == 7240);
  }
}

int main() {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  const auto t0 = Clock::now();
  TestRenewal();
  TestRenewalGivesUp();
  TestRenewalRecovers();
  TestOtherPortAndPermanent();
  TestBehindRouterPrivateVerdict();
  TestBehindRouterNoOutsideAddress();
  TestPublicRouteNotBehind();
  TestFailureAndUnmapClearBehind();
  TestUpnpSuccessNeverTouchesGateway();
  TestIgdDownNeverTouchesGateway();
  TestNoDeviceThenPcpOk();
  TestRefused718ThenPcpOk();
  TestPcpUnsupportedThenNatPmpOk();
  TestOtherPortGranted();
  TestBehindRouterCarrierNat();
  TestPcpZeroLifetimeRefused();
  TestPcpNotAuthorizedNamesOldMapping();
  TestHugeLifetimeClamped();
  TestNatPmpCapSpansBothExchanges();
  TestNatPmpAddressRefusedNoMap();
  TestOpenFailureIsNoAnswer();
  TestFailureAfterPcpClearsMethod();
  TestNoReplyEndsWithinCap();
  TestRefusedReasonInMessage();
  TestNoGatewayFound();
  TestReplyFromOtherSourceIgnored();
  TestShortLeaseRenewedAtHalf();
  TestNatPmpRenewalSameMethod();
  TestShutdownDuringRenewalDeletes();
  TestRenewalPortChangeUpdatesResult();
  TestPcpRenewalGivesUp();
  TestNatPmpDeleteOnShutdown();
  TestUnmapDuringStepCancelsAndDeletes();
  TestShutdownDuringStepWithin2000();
  TestJoinerMethodsNeverTouchGateway();
  TestOnlyNatPmpSkipsUpnp();
  TestWorkingMessage();
  TestEarlyReceiveIsPaced();
  TestSendFailureIsNoAnswer();
  TestRenewalGiveUpNamesProtocolOnce();
  TestNotIgdThenPcpOk();
  TestUnmapDuringNatPmpMapDeletes();
  TestLanIpFromSelfWhenUpnpGaveNone();
  TestNatPmpShippedCapEndsMap();
  TestNoAnswerDeletesPossibleGrant();
  TestOpenGetsGatewayAddress();
  TestIndependentRetailAndLobbySlots();
  FakeRouter last;
  Reset(&last);
  std::printf("info: run time %lld ms\n", (long long)Ms(t0));
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  std::fflush(stdout);
  return g_failures ? 1 : 0;
}
