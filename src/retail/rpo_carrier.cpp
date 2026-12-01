// Real online, milestone 1: the room carrier (rpo_carrier.h).
#include "rpo_carrier.h"

#include <algorithm>
#include <atomic>
#include <cassert>
#include <chrono>
#include <deque>
#include <map>
#include <mutex>
#include <utility>

#include "../net/np_transport.h"
#include "rpo_crypto.h"
#include "rpo_ping.h"

namespace doa4::rpo {
namespace {

using Endpoint = np::rules::Endpoint;
using Bytes = std::vector<uint8_t>;

void PutLe32(Bytes* b, uint32_t v) {
  for (int i = 0; i < 4; ++i) b->push_back(uint8_t(v >> (8 * i)));
}

uint32_t GetLe32(std::span<const uint8_t> b, size_t at) {
  return uint32_t(b[at]) | uint32_t(b[at + 1]) << 8 | uint32_t(b[at + 2]) << 16 | uint32_t(b[at + 3]) << 24;
}

uint32_t SteadyMs() {
  return uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::steady_clock::now().time_since_epoch())
                      .count());
}

std::string MsText(const std::optional<uint32_t>& v) { return v ? std::to_string(*v) : std::string("none"); }

}  // namespace

uint32_t HeldAgeMs(uint32_t now, uint32_t at) {
  const int32_t d = int32_t(now - at);  // F2: a stamp newer than `now` (d < 0) is age 0, never a wrapped huge age
  return d < 0 ? 0u : uint32_t(d);
}

std::array<uint8_t, 16> Hello1Mac(const std::array<uint8_t, 16>& udp_ticket, uint32_t number,
                                  const std::array<uint8_t, 16>& cookie, uint32_t counter) {
  Bytes m{'u', 'd', 'p', '-', 'h', 'e', 'l', 'l', 'o'};
  PutLe32(&m, number);
  m.insert(m.end(), cookie.begin(), cookie.end());
  PutLe32(&m, counter);
  return crypto::Mac16(udp_ticket, m);
}

std::array<uint8_t, 16> UdpPingMac(const std::array<uint8_t, 16>& udp_ticket, uint32_t number, uint32_t t_ms) {
  Bytes m{'u', 'd', 'p', '-', 'p', 'i', 'n', 'g'};
  PutLe32(&m, number);
  PutLe32(&m, t_ms);
  return crypto::Mac16(udp_ticket, m);
}

struct Carrier::Impl {
  // ---- set by Start, then read-only ----
  CarrierConfig cfg;
  Log log;
  np::net::Transport transport;
  bool started = false;
  std::atomic<bool> running{false};

  // The carrier clock. Task 24b rule 3b: every `now` handed to PathState, a SendCap or a probe's send time is read with
  // mu held, in the critical section that uses it (each caller below reads it right after taking mu).
  uint32_t Now() const { return cfg.now_ms ? cfg.now_ms() : SteadyMs(); }

  // One room member (Task 24b, F9), under mu.
  struct Member {
    Endpoint ep{};  // its MEMBERS endpoint (never formatted)
    PathState path;
    SendCap cap{kDirectCapPerMember, kDirectCapWindowMs};
    std::deque<std::pair<uint32_t, uint32_t>> probe_ids;  // (id, send time) of the last kDirectProbeIds direct probes
    RttWindow relay_rtt, direct_rtt;
    bool now_ever = false;  // rule 3b: the last now passed to this member's PathState / cap
    uint32_t last_now = 0;
    bool blocked_logged = false;  // "path <n> relay (blocked)" written in this room
    uint32_t probes = 0, answers = 0, sent = 0, received = 0;  // for the room-end line
  };

  // ---- the carrier mutex ----
  mutable std::mutex mu;
  std::array<uint8_t, 16> ticket{};
  enum class Hello { kHello0Due, kWaitCookie, kWaitOk, kOk } hello = Hello::kHello0Due;
  std::array<uint8_t, 16> cookie{};
  uint32_t counter = 0;      // the last HELLO1's counter under this ticket (0: none yet)
  // F3: the first HELLO1 counter of the current epoch (since the last SetTicket and the last COOKIE); a HELLO_OK counts
  // when its counter lies in [epoch_first, counter]
  uint32_t epoch_first = 1;
  uint32_t hello_at = 0;     // when the last HELLO0 / HELLO1 left
  // F10 / G2: when the last COOKIE-triggered HELLO1 left (resends and keep-alives do not move it; SetTicket clears it):
  // the next COOKIE-triggered HELLO1 waits until kRetryMs after it
  uint32_t cookie_hello1_at = 0;
  bool cookie_hello1_ever = false;
  bool cookie_hello_due = false;  // F10: a COOKIE arrived inside the window: its HELLO1 leaves when the window ends
  // G1: a HELLO_OK of the current epoch arrived (cleared by each COOKIE and SetTicket). While it has not, the HELLO1 is
  // resent every kRetryMs, also in kOk (PING runs on); after it, the 10 s keep-alive
  bool epoch_ok = false;
  uint32_t ping_at = 0;      // when the last PING left
  bool ping_ever = false;
  RttWindow server_rtt;
  bool room = false;
  wire::Token token{};
  std::map<uint32_t, Member> members;  // without our own number
  SendCap total_cap{kDirectCapTotal, kDirectCapWindowMs};  // every direct probe to every member (F2)
  bool total_now_ever = false;  // rule 3b for the carrier-wide cap
  uint32_t total_last_now = 0;
  uint32_t probe_at = 0;
  bool probe_ever = false;
  uint32_t probe_id = 0;
  uint32_t walk_from = 0;  // P6-R23: the member number each wake's walk starts at (the next present one, wrapping)
  uint32_t ping_line_at = 0;  // the room's last "ping <n> ..." lines (or its start)
  struct HeldRelay {
    uint32_t at;
    wire::Relay relay;
  };
  std::deque<HeldRelay> held;
  CarrierCounters c;
  std::vector<std::string> pending_lines;  // lines from game-thread calls, logged by the next tick
  uint32_t full_logged_at = 0;
  bool full_ever_logged = false;
  uint32_t in_full_logged = 0, out_full_logged = 0;

  // ---- the rings ----
  std::mutex in_mu;
  std::deque<std::pair<uint32_t, Bytes>> in;  // (from, payload)
  // out_mu (ruling R95(a), F5): held across Transport::PushCarrier in DrainOut, so the game's datagrams keep their
  // order when the game thread and the I/O thread drain at once. PushCarrier makes no socket call (it queues under the
  // transport's carrier_mu and sets an event). Lock order: out_mu -> mu -> in_mu (SendFromGame's out_full count takes
  // mu under out_mu; AcceptLocked takes in_mu under mu); no path takes them in reverse. Rule: no code may call into the
  // carrier while holding the transport's carrier_mu (the transport never does: it drains its queue into a local copy
  // and sends after releasing it). Cost if wrong: the game thread waits while up to kRing pushes go out.
  struct Out {
    Endpoint to;  // the server (RELAY and the server's kinds) or a member's MEMBERS endpoint (DIRECT), F12
    Bytes bytes;
  };
  std::mutex out_mu;
  std::deque<Out> out;  // whole RELAY / DIRECT game datagrams with their destinations

  void Say(const std::string& line) const {
    if (log) log("carrier: " + line);
  }

  // Under mu: datagrams to send once mu is released (I/O thread: SendTo; game thread: PushCarrier).
  using Sends = std::vector<Out>;

  Bytes RelayBytes(uint32_t to, uint8_t chan, Bytes payload) const {  // under mu
    wire::Relay r;
    r.token = token;
    r.from = cfg.number;
    r.to = to;
    r.chan = chan;
    r.payload = std::move(payload);
    return wire::Encode(r);
  }

  Bytes DirectBytes(uint32_t to, uint8_t chan, Bytes payload) const {  // under mu; the same body as RELAY
    wire::Direct d;
    d.token = token;
    d.from = cfg.number;
    d.to = to;
    d.chan = chan;
    d.payload = std::move(payload);
    return wire::Encode(d);
  }

  void ToServer(Sends* s, Bytes b) const { s->push_back({cfg.server, std::move(b)}); }

  // Rule 3b: `now` was read under mu in this critical section; the clock is monotonic, so it is never older than the
  // last one handed to this member (an unsigned difference below 2^31). Under mu.
  static void MemberNow(Member& m, uint32_t now) {
    assert(!m.now_ever || uint32_t(now - m.last_now) < 0x80000000u);
    m.now_ever = true;
    m.last_now = now;
  }
  void TotalNow(uint32_t now) {
    assert(!total_now_ever || uint32_t(now - total_last_now) < 0x80000000u);
    total_now_ever = true;
    total_last_now = now;
  }

  // The room-end line of one member (rule 8). Under mu; into `lines`.
  static void EndLine(uint32_t n, const Member& m, std::vector<std::string>* lines) {
    lines->push_back("direct " + std::to_string(n) + ": switches " + std::to_string(m.path.Switches()) +
                     " fall-backs " + std::to_string(m.path.FallBacks()) + " probes " + std::to_string(m.probes) +
                     " answers " + std::to_string(m.answers) + " sent " + std::to_string(m.sent) + " received " +
                     std::to_string(m.received));
  }

  // A chan 1 DIRECT probe to member n (the caps allowed it). Under mu, `now` read under it.
  void SendDirectProbe(uint32_t n, Member& m, uint32_t now, Sends* s) {
    Bytes payload;
    const uint32_t id = ++probe_id;
    PutLe32(&payload, id);
    PutLe32(&payload, now);
    s->push_back({m.ep, DirectBytes(n, kChanProbe, std::move(payload))});
    m.cap.Record(now);
    total_cap.Record(now);
    m.probe_ids.emplace_back(id, now);
    while (m.probe_ids.size() > kDirectProbeIds) m.probe_ids.pop_front();
    ++m.probes;
    ++c.direct_probes_sent;
  }

  void SendHello0Locked(uint32_t now, Sends* s) {
    ToServer(s, wire::Encode(wire::Hello0{cfg.number}));
    ++c.hello0_sent;
    hello = Hello::kWaitCookie;
    hello_at = now;
  }

  void SendHello1Locked(uint32_t now, Sends* s) {
    wire::Hello1 h;
    h.number = cfg.number;
    h.cookie = cookie;
    h.counter = ++counter;
    h.mac = Hello1Mac(ticket, cfg.number, cookie, h.counter);
    ToServer(s, wire::Encode(h));
    ++c.hello1_sent;
    if (hello != Hello::kOk) hello = Hello::kWaitOk;
    hello_at = now;
    cookie_hello_due = false;  // this HELLO1 carries the latest cookie
  }

  // Held datagrams older than kHoldMs are dropped (HeldAgeMs: a stamp newer than `now` is age 0). Under mu.
  void ExpireLocked(uint32_t now) {
    while (!held.empty() && HeldAgeMs(now, held.front().at) >= kHoldMs) {
      held.pop_front();
      ++c.held_expired;
    }
    c.held = uint32_t(held.size());
  }

  // A RELAY from a member, to us, with the room's token and a fitting payload. Under mu.
  void AcceptLocked(const wire::Relay& r, uint32_t now, Sends* s) {
    switch (r.chan) {
      case kChanGame: {
        std::lock_guard<std::mutex> l(in_mu);
        if (in.size() >= kRing) {
          ++c.in_full;
          return;
        }
        in.emplace_back(r.from, r.payload);
        ++c.delivered;
        return;
      }
      case kChanProbe:  // answered on the path it arrived on (F5): RELAY
        ToServer(s, RelayBytes(r.from, kChanAnswer, r.payload));
        ++c.probe_answers_sent;
        return;
      case kChanAnswer: {  // the relay window only; never the path state (F4)
        const uint32_t rtt = now - GetLe32(r.payload, 4);
        if (rtt > kMaxRttMs) return;
        auto it = members.find(r.from);
        if (it == members.end()) return;
        it->second.relay_rtt.Add(rtt);
        ++c.probe_answers;
        return;
      }
      default:
        return;  // PayloadFits refused every other channel before this
    }
  }

  void DirectLocked(const Endpoint& from, std::span<const uint8_t> d, uint32_t now, Sends* s,
                    std::vector<std::string>* lines);
  void OnDatagram(const Endpoint& from, std::span<const uint8_t> d);
  void OnTick();
  void Flush(const Sends& s) {  // I/O thread, mu released
    for (const Out& o : s)
      if (!o.bytes.empty()) transport.SendTo(o.to, o.bytes);
  }
  void Push(const Sends& s) {  // any thread, mu released
    for (const Out& o : s)
      if (!o.bytes.empty()) transport.PushCarrier(o.to, o.bytes);
  }
  void DrainOut() {  // any thread: the outbound ring into the transport's queue, in order, until it refuses
    std::lock_guard<std::mutex> l(out_mu);
    while (!out.empty()) {
      if (!transport.PushCarrier(out.front().to, out.front().bytes)) break;
      out.pop_front();
    }
  }
};

// ---- the I/O thread ----

// A DIRECT (kind 8), examined before the server-source test (Task 24b rule 5, F7). Under mu.
void Carrier::Impl::DirectLocked(const Endpoint& from, std::span<const uint8_t> d, uint32_t now, Sends* s,
                                 std::vector<std::string>* lines) {
  if (cfg.block_direct) {  // DOA4_RPO_BLOCK_DIRECT: dropped, answered by nothing, never counted as an answer
    ++c.direct_blocked;
    const auto x = wire::DecodeDirect(d);
    if (x && room && x->token == token) {
      auto it = members.find(x->from);
      if (it != members.end() && !it->second.blocked_logged) {
        it->second.blocked_logged = true;
        lines->push_back("path " + std::to_string(x->from) + " relay (blocked)");
      }
    }
    return;
  }
  if (d[4] != wire::kUdpVersion) {
    ++c.drop_malformed;
    return;
  }
  if (d.size() > wire::kRelayHeader + wire::kMaxGamePayload) {
    ++c.drop_payload;
    return;
  }
  const auto x = wire::DecodeDirect(d);
  if (!x) {
    ++c.drop_malformed;
    return;
  }
  if (!room) {
    ++c.drop_no_room;
    return;
  }
  if (x->token != token) {
    ++c.drop_token;
    return;
  }
  if (x->to != cfg.number) {
    ++c.drop_to;
    return;
  }
  if (x->from == cfg.number) {  // a self-echo (hairpin, loopback)
    ++c.drop_from;
    return;
  }
  auto it = members.find(x->from);
  if (it == members.end()) {  // never held: D21 holds RELAY only
    ++c.drop_from;
    return;
  }
  Member& m = it->second;
  if (!m.path.EndpointUsable()) {
    ++c.direct_drop_unusable;
    return;
  }
  if (!(from == m.ep)) {
    ++c.direct_drop_source;
    return;
  }
  if (!x->PayloadFits()) {
    ++c.drop_payload;
    return;
  }
  switch (x->chan) {
    case kChanGame: {  // F8: whatever our own path to that member is
      std::lock_guard<std::mutex> l(in_mu);
      if (in.size() >= kRing) {
        ++c.in_full;
        return;
      }
      in.emplace_back(x->from, x->payload);
      ++c.delivered;
      ++c.direct_received;
      ++m.received;
      return;
    }
    case kChanProbe:  // answered on the path it arrived on (F5): DIRECT to its MEMBERS endpoint, not capped (F14)
      s->push_back({m.ep, DirectBytes(x->from, kChanAnswer, x->payload)});
      ++c.probe_answers_sent;
      return;
    case kChanAnswer: {  // only an answer to an unanswered direct probe of ours counts (F4)
      const uint32_t id = GetLe32(x->payload, 0);
      auto p = std::find_if(m.probe_ids.begin(), m.probe_ids.end(), [id](const auto& e) { return e.first == id; });
      if (p == m.probe_ids.end()) {
        ++c.direct_drop_unsolicited;
        return;
      }
      const uint32_t sent_at = p->second;
      m.probe_ids.erase(p);  // an id counts once
      m.direct_rtt.Add(now - sent_at);  // the stored send time, not the echoed t_ms
      ++c.direct_answers;
      ++m.answers;
      MemberNow(m, now);
      const uint32_t switches = m.path.Switches();
      m.path.OnDirectAnswer(now);
      if (m.path.Switches() != switches) {
        ++c.switches;
        lines->push_back("path " + std::to_string(x->from) + " direct (3 answers)");
      }
      return;
    }
    default:
      return;  // PayloadFits refused every other channel before this
  }
}

void Carrier::Impl::OnDatagram(const Endpoint& from, std::span<const uint8_t> d) {
  Sends s;
  std::vector<std::string> lines;
  {
    std::lock_guard<std::mutex> l(mu);
    const uint32_t now = Now();  // rule 3b: under mu
    if (d[5] == wire::kKindDirect) {  // F7: before the server-source test
      DirectLocked(from, d, now, &s, &lines);
    } else if (!(from == cfg.server)) {
      ++c.drop_source;
      return;
    } else if (d[4] != wire::kUdpVersion) {
      ++c.drop_malformed;
      return;
    } else {
      switch (d[5]) {
        case wire::kKindCookie: {
          const auto m = wire::DecodeCookie(d);
          if (!m) {
            ++c.drop_malformed;
            return;
          }
          ++c.cookies;
          cookie = m->cookie;
          epoch_first = counter + 1;  // F3: a new epoch; the next HELLO1 is its first
          epoch_ok = false;           // G1: its HELLO1 is resent every kRetryMs until its HELLO_OK
          // the first cookie of a ticket moves the hello on; a later one (kOk) leaves PING running (F10(b), R95(b))
          if (hello == Hello::kHello0Due || hello == Hello::kWaitCookie) hello = Hello::kWaitOk;
          // F10(a): at most one COOKIE-triggered HELLO1 per kRetryMs; inside the window the HELLO1 waits for its end
          if (!cookie_hello1_ever || uint32_t(now - cookie_hello1_at) >= kRetryMs) {
            SendHello1Locked(now, &s);
            cookie_hello1_at = now;
            cookie_hello1_ever = true;
          } else {
            cookie_hello_due = true;
          }
          break;
        }
        case wire::kKindHelloOk: {
          const auto m = wire::DecodeHelloOk(d);  // ip/port: this player as the server sees it; never logged
          if (!m) {
            ++c.drop_malformed;
            return;
          }
          // F3: any HELLO1 of the current epoch counts (an answer slower than the 1 s resend is still an answer); a
          // counter from an earlier epoch (before the last SetTicket or COOKIE) or above the last sent does not
          if (counter == 0 || m->counter < epoch_first || m->counter > counter || hello == Hello::kHello0Due ||
              hello == Hello::kWaitCookie) {
            ++c.drop_kind;  // not an answer to a HELLO1 of this epoch: not ours to act on
            return;
          }
          ++c.hello_oks;
          if (hello != Hello::kOk) lines.push_back("registered with the server (hello " + std::to_string(counter) + ")");
          hello = Hello::kOk;
          epoch_ok = true;  // G1: the 10 s keep-alive from here
          break;
        }
        case wire::kKindPong: {
          const auto m = wire::DecodeUdpPong(d);
          if (!m) {
            ++c.drop_malformed;
            return;
          }
          const uint32_t rtt = now - m->t_ms;
          if (!ping_ever || rtt > kMaxRttMs) {
            ++c.drop_kind;
            return;
          }
          ++c.pongs;
          server_rtt.Add(rtt);
          break;
        }
        case wire::kKindRelay: {
          if (d.size() > wire::kRelayHeader + wire::kMaxGamePayload) {
            ++c.drop_payload;
            return;
          }
          const auto r = wire::DecodeRelay(d);
          if (!r) {
            ++c.drop_malformed;
            return;
          }
          if (!r->PayloadFits()) {
            ++c.drop_payload;
            return;
          }
          if (!room) {
            ++c.drop_no_room;
            return;
          }
          if (r->token != token) {
            ++c.drop_token;
            return;
          }
          if (r->to != cfg.number) {
            ++c.drop_to;
            return;
          }
          if (r->from == cfg.number) {
            ++c.drop_from;
            return;
          }
          if (members.count(r->from) == 0) {  // D21: not yet a member; held for a MEMBERS that names it
            ExpireLocked(now);
            if (held.size() >= kMaxHeld) {
              ++c.held_overflow;
              return;
            }
            held.push_back({now, *r});
            c.held = uint32_t(held.size());
            return;
          }
          AcceptLocked(*r, now, &s);
          break;
        }
        default:
          ++c.drop_kind;  // HELLO0, HELLO1, PING (client kinds), unknown kinds
          return;
      }
    }
  }
  for (const auto& line : lines) Say(line);
  Flush(s);
}

void Carrier::Impl::OnTick() {
  Sends s;
  std::vector<std::string> lines;
  {
    std::lock_guard<std::mutex> l(mu);
    const uint32_t now = Now();  // rule 3b: under mu, used only in this critical section
    lines.swap(pending_lines);
    // F10(a): the HELLO1 of a COOKIE that came inside the window, once the window ended (it carries the latest cookie)
    if (cookie_hello_due && uint32_t(now - cookie_hello1_at) >= kRetryMs) {
      SendHello1Locked(now, &s);
      cookie_hello1_at = now;
    }
    switch (hello) {
      case Hello::kHello0Due:
        SendHello0Locked(now, &s);
        break;
      case Hello::kWaitCookie:
        if (uint32_t(now - hello_at) >= kRetryMs) SendHello0Locked(now, &s);
        break;
      case Hello::kWaitOk:
        if (uint32_t(now - hello_at) >= kRetryMs) SendHello1Locked(now, &s);
        break;
      case Hello::kOk:
        // G1: until this epoch's HELLO_OK the HELLO1 is resent every kRetryMs (the server refreshes a registration only
        // on an accepted HELLO1, never on PING); then the 10 s keep-alive
        if (uint32_t(now - hello_at) >= (epoch_ok ? kHelloEveryMs : kRetryMs)) SendHello1Locked(now, &s);
        break;
    }
    if (hello == Hello::kOk && (!ping_ever || uint32_t(now - ping_at) >= kPingEveryMs)) {
      wire::UdpPing p;
      p.number = cfg.number;
      p.t_ms = now;
      p.mac = UdpPingMac(ticket, cfg.number, now);
      ToServer(&s, wire::Encode(p));
      ++c.pings_sent;
      ping_at = now;
      ping_ever = true;
    }
    if (room && !members.empty()) {
      // Task 24b rule 4, per member on every wake: OnTick first (the fall-back); the 250 ms path probe (RELAY to the
      // server on kRelay, uncounted; DIRECT on kDirect, counted, a refusal skips it); on kRelay a due direct probe when
      // both caps allow it (a refusal leaves the slot due)
      const bool path_probe = !probe_ever || uint32_t(now - probe_at) >= kProbeEveryMs;
      TotalNow(now);
      // Fix round 1 (ruling P6-R23): the walk starts at member walk_from (or the next number after it, wrapping) so the
      // total cap's refusals do not always land on the same members. On a path-probe fire, the next walk starts at the
      // first member the total cap refused, else one further than this walk's start.
      auto first = members.lower_bound(walk_from);
      if (first == members.end()) first = members.begin();
      bool refused_any = false;
      uint32_t refused_first = 0;
      auto it = first;
      for (size_t visit = 0; visit < members.size(); ++visit, it = (std::next(it) == members.end() ? members.begin()
                                                                                                   : std::next(it))) {
        const uint32_t n = it->first;
        Member& m = it->second;
        const auto note_total_refusal = [&] {
          if (path_probe && !refused_any && !total_cap.Allow(now)) {
            refused_any = true;
            refused_first = n;
          }
        };
        MemberNow(m, now);
        const uint32_t fall_backs = m.path.FallBacks();
        m.path.OnTick(now);
        if (m.path.FallBacks() != fall_backs) {
          // Task 26 A1 (ruling P6-R29): the probes sent while DIRECT and their round trips are forgotten with the path,
          // so late answers to them neither switch back at once nor inflate PingMs(DIRECT) and the QoS answer
          m.probe_ids.clear();
          m.direct_rtt = RttWindow{};
          ++c.fall_backs;
          lines.push_back("path " + std::to_string(n) + " relay (no direct answer for 1500 ms)");
        }
        if (path_probe) {
          if (m.path.Current() == Path::kDirect) {
            if (m.cap.Allow(now) && total_cap.Allow(now)) {
              SendDirectProbe(n, m, now, &s);
            } else {
              ++c.direct_cap_refused;
              note_total_refusal();
            }
          } else {
            Bytes payload;
            PutLe32(&payload, ++probe_id);
            PutLe32(&payload, now);
            ToServer(&s, RelayBytes(n, kChanProbe, std::move(payload)));
            ++c.probes_sent;
          }
        }
        if (m.path.Current() == Path::kRelay && m.path.ShouldProbeDirect(now)) {
          if (m.cap.Allow(now) && total_cap.Allow(now)) {
            SendDirectProbe(n, m, now, &s);
            m.path.OnDirectProbeSent(now);
          } else {
            ++c.direct_cap_refused;
            note_total_refusal();
          }
        }
      }
      if (path_probe) {
        probe_at = now;
        probe_ever = true;
        auto after = std::next(first);
        walk_from = refused_any ? refused_first : (after == members.end() ? members.begin() : after)->first;
      }
    }
    if (room && uint32_t(now - ping_line_at) >= kPingLineEveryMs) {  // F13: both medians per member every 10 s
      for (const auto& [n, m] : members) {
        lines.push_back("ping " + std::to_string(n) + " relay " + MsText(m.relay_rtt.Median(PingTable::kMinAnswers)) +
                        " direct " + MsText(m.direct_rtt.Median(PingTable::kMinAnswers)) + " using " +
                        (m.path.Current() == Path::kDirect ? "direct" : "relay"));
        // Task 26 (P6-R24, rulings P6-R30 and P6-R33): the room-end line's counters so far, on a line of their own (a
        // game closed inside a room writes no room-end line; the ping line's readers are unchanged)
        lines.push_back("totals " + std::to_string(n) + ": switches " + std::to_string(m.path.Switches()) +
                        " fall-backs " + std::to_string(m.path.FallBacks()) + " probes " + std::to_string(m.probes) +
                        " answers " + std::to_string(m.answers) + " sent " + std::to_string(m.sent) + " received " +
                        std::to_string(m.received));
      }
      ping_line_at = now;
    }
    ExpireLocked(now);
    const uint32_t in_full_now = c.in_full, out_full_now = c.out_full;
    if ((in_full_now != in_full_logged || out_full_now != out_full_logged) &&
        (!full_ever_logged || uint32_t(now - full_logged_at) >= 1000)) {
      lines.push_back("queue full: " + std::to_string(in_full_now) + " incoming and " + std::to_string(out_full_now) +
                      " outgoing game datagrams dropped so far");
      in_full_logged = in_full_now;
      out_full_logged = out_full_now;
      full_logged_at = now;
      full_ever_logged = true;
    }
  }
  for (const auto& line : lines) Say(line);
  Flush(s);
  DrainOut();  // what the transport's queue refused earlier
}

// ---- Carrier ----

Carrier::Carrier() : impl_(std::make_unique<Impl>()) {}

Carrier::~Carrier() { Stop(); }

bool Carrier::Start(const CarrierConfig& config, Log log) {
  Impl& m = *impl_;
  if (m.started) return false;
  m.started = true;
  m.cfg = config;
  m.log = std::move(log);
  if (config.server.port == 0 || config.number == 0) {
    m.Say("not started: no server address or no player number");
    return false;
  }
  {
    std::lock_guard<std::mutex> l(m.mu);
    m.ticket = config.udp_ticket;
  }
  np::net::Config tc;
  tc.port = config.first_port;
  tc.exact_port = false;  // R88: the walk is the transport's own (from 7240: 7240, then any free port)
  tc.loopback = config.server.ip[0] == 127;
  tc.stun = !tc.loopback;
  tc.lan_broadcast = false;
  tc.upnp = false;
  tc.log_mapped = false;  // R93 (F1): the STUN line names the NAT class, never this player's public address
  m.transport.on_carrier = [&m](const Endpoint& from, std::span<const uint8_t> d) { m.OnDatagram(from, d); };
  m.transport.on_tick = [&m](uint32_t) { m.OnTick(); };
  std::string error;
  Impl* self = &m;
  if (!m.transport.Start(tc, [self](const std::string& line) { self->Say(line); }, &error)) {
    m.Say("not started: the UDP socket could not be opened");  // the transport's error names ports: not logged
    return false;
  }
  m.running = true;
  m.Say("started (player " + std::to_string(config.number) + ")");
  return true;
}

void Carrier::Stop() {
  Impl& m = *impl_;
  if (!m.running.exchange(false)) return;
  m.transport.Stop();
}

bool Carrier::Running() const { return impl_->running.load(); }

uint16_t Carrier::port() const { return impl_->transport.port(); }

void Carrier::SetTicket(const std::array<uint8_t, 16>& ticket) {
  Impl& m = *impl_;
  std::lock_guard<std::mutex> l(m.mu);
  // F4: the ticket in use again changes nothing (a redundant call must not restart the counter at 1: the server keeps
  // the last counter it accepted for a ticket and would refuse every HELLO1 up to it)
  if (ticket == m.ticket) return;
  m.ticket = ticket;
  m.counter = 0;
  m.epoch_first = 1;
  m.cookie = {};
  m.cookie_hello_due = false;
  m.cookie_hello1_ever = false;  // G2: the first COOKIE of the new ticket gets its HELLO1 at once
  m.epoch_ok = false;
  m.hello = Impl::Hello::kHello0Due;  // the next tick sends HELLO0; PING stops until the next HELLO_OK
  m.pending_lines.push_back("new ticket: hello again");
}

void Carrier::SetRoom(const wire::Members& members) {
  Impl& m = *impl_;
  Impl::Sends s;
  {
    std::lock_guard<std::mutex> l(m.mu);
    const uint32_t now = m.Now();  // F2, rule 3b: under mu, so no held stamp and no member's last now is newer
    m.ExpireLocked(now);
    const bool same = m.room && m.token == members.token;
    std::map<uint32_t, Endpoint> next;  // our own number gets no path state and is never probed
    for (const auto& mb : members.members)
      if (mb.number != m.cfg.number) next[mb.number] = Endpoint{mb.ip, mb.port};
    if (!same) {
      m.c.held_cleared += uint32_t(m.held.size());
      m.held.clear();
      for (const auto& [n, mm] : m.members) Impl::EndLine(n, mm, &m.pending_lines);
      m.members.clear();
      m.ping_line_at = now;
    } else {
      for (auto it = m.members.begin(); it != m.members.end();) {
        if (next.count(it->first) == 0) {
          Impl::EndLine(it->first, it->second, &m.pending_lines);
          it = m.members.erase(it);
        } else {
          ++it;
        }
      }
    }
    m.room = true;
    m.token = members.token;
    for (const auto& [n, ep] : next) {
      auto [it, fresh] = m.members.try_emplace(n);
      Impl::Member& mm = it->second;
      const bool usable = EndpointUsable(ep, m.cfg.allow_private);
      if (!fresh && (!(ep == mm.ep) || usable != mm.path.EndpointUsable())) {
        mm.direct_rtt = RttWindow{};  // F9: a changed endpoint forgets the direct path's round trips and probes
        mm.probe_ids.clear();
      }
      const bool was_direct = mm.path.Current() == Path::kDirect;
      Impl::MemberNow(mm, now);
      mm.path.OnIntroduced(ep, usable, now);  // the same endpoint again changes nothing (24a)
      mm.ep = ep;
      if (was_direct && mm.path.Current() == Path::kRelay) {
        ++m.c.fall_backs;
        m.pending_lines.push_back("path " + std::to_string(n) + " relay (new endpoint)");
      }
    }
    // D21: held datagrams whose `from` is now a member, in arrival order
    std::deque<Impl::HeldRelay> keep;
    for (auto& h : m.held) {
      if (m.members.count(h.relay.from) != 0) {
        m.AcceptLocked(h.relay, now, &s);
        ++m.c.held_released;
      } else {
        keep.push_back(std::move(h));
      }
    }
    m.held.swap(keep);
    m.c.held = uint32_t(m.held.size());
    std::string names;
    for (const auto& [n, mm] : m.members) names += (names.empty() ? "" : ", ") + std::to_string(n);
    m.pending_lines.push_back(std::string(same ? "room members again: " : "room set: ") +
                              (names.empty() ? "nobody else" : "players " + names));
  }
  m.Push(s);
}

void Carrier::ClearRoom() {
  Impl& m = *impl_;
  std::lock_guard<std::mutex> l(m.mu);
  if (!m.room) return;
  m.room = false;
  m.token = {};
  for (const auto& [n, mm] : m.members) Impl::EndLine(n, mm, &m.pending_lines);
  m.members.clear();
  m.c.held_cleared += uint32_t(m.held.size());
  m.held.clear();
  m.c.held = 0;
  m.pending_lines.push_back("room left");
}

bool Carrier::SendFromGame(uint32_t to_number, std::span<const uint8_t> datagram) {
  Impl& m = *impl_;
  Impl::Out o;
  bool direct = false;
  {
    std::lock_guard<std::mutex> l(m.mu);
    if (!m.room) return false;
    auto it = m.members.find(to_number);
    if (it == m.members.end()) return false;
    // F12: the path is chosen here, under mu: one DIRECT to the member's endpoint on kDirect, else one RELAY; never both
    direct = it->second.path.Current() == Path::kDirect;
    const Bytes payload(datagram.begin(), datagram.end());
    o = direct ? Impl::Out{it->second.ep, m.DirectBytes(to_number, kChanGame, payload)}
               : Impl::Out{m.cfg.server, m.RelayBytes(to_number, kChanGame, payload)};
    if (o.bytes.empty()) return true;  // 0 or over 1210 bytes: not a game datagram of WIRE.md W2; nothing sent
  }
  {
    std::lock_guard<std::mutex> l(m.out_mu);
    if (m.out.size() >= kRing) {
      std::lock_guard<std::mutex> l2(m.mu);
      ++m.c.out_full;
      return true;
    }
    m.out.push_back(std::move(o));
  }
  {
    std::lock_guard<std::mutex> l(m.mu);
    if (direct) {
      ++m.c.direct_sent;
      auto it = m.members.find(to_number);
      if (it != m.members.end()) ++it->second.sent;
    } else {
      ++m.c.relays_queued;
    }
  }
  m.DrainOut();
  return true;
}

bool Carrier::RecvForGame(std::vector<uint8_t>* datagram, uint32_t* from_number) {
  Impl& m = *impl_;
  std::lock_guard<std::mutex> l(m.in_mu);
  if (m.in.empty()) return false;
  if (from_number) *from_number = m.in.front().first;
  if (datagram) *datagram = std::move(m.in.front().second);
  m.in.pop_front();
  return true;
}

std::optional<uint32_t> Carrier::PingMs(uint32_t number) const {
  std::lock_guard<std::mutex> l(impl_->mu);
  auto it = impl_->members.find(number);
  if (it == impl_->members.end()) return std::nullopt;
  const Impl::Member& m = it->second;  // F18: the window of the path in use
  return (m.path.Current() == Path::kDirect ? m.direct_rtt : m.relay_rtt).Median(PingTable::kMinAnswers);
}

std::optional<uint32_t> Carrier::PingMs(uint32_t number, Path path) const {
  std::lock_guard<std::mutex> l(impl_->mu);
  auto it = impl_->members.find(number);
  if (it == impl_->members.end()) return std::nullopt;
  const Impl::Member& m = it->second;
  return (path == Path::kDirect ? m.direct_rtt : m.relay_rtt).Median(PingTable::kMinAnswers);
}

std::optional<uint32_t> Carrier::ServerRttMs() const {
  std::lock_guard<std::mutex> l(impl_->mu);
  return impl_->server_rtt.Median(1);
}

CarrierCounters Carrier::counters() const {
  std::lock_guard<std::mutex> l(impl_->mu);
  return impl_->c;
}

}  // namespace doa4::rpo
