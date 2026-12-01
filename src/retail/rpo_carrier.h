// Real online, milestone 1: the room carrier (plan Task 13; WIRE.md W2; design section 8 row 2, D20, D21). The UDP
// path between the game and the d4ro server's room side: the hello that registers this player's endpoint, the server
// round trip, and every game datagram of a room as a RELAY through the server or, once a two-way direct path to that
// member is proven (Phase 6, Task 24b), as a DIRECT to the member's own endpoint.
//
// One np::net::Transport (np_transport.h) of its own, started by Start with: port = first_port (DOA4_RPO_UDP_PORT,
// default 7240), exact_port false, loopback when the server's address is 127.x (local runs: no firewall prompt), STUN on
// when not loopback (Task 25 reads the NAT class from the transport's STUN line), lan_broadcast and upnp off (ruling
// R88). The transport's port walk is NOT changed (the released netplay's join codes depend on it): from a first_port
// above 7215 it tries first_port and then any free port, so a second copy on the same PC gets an OS-chosen port (the
// first copy holds 7240 exclusively). first_port 0 = any free port (host tests).
//
// Threads. The I/O thread (the transport's) runs on_carrier (every "D4RM" datagram) and on_tick (every 5 ms: the
// timers). The game thread calls SetTicket, SetRoom, ClearRoom, SendFromGame, RecvForGame. PingMs, ServerRttMs and
// counters() may be called from any thread. Every timer reads CarrierConfig::now_ms (ruling R92(c); default the steady
// clock in ms).
//
// Locks. One carrier mutex guards the member table, the room token, the ping tables, the held datagrams, the hello and
// PING state and the counters; it is held for each whole read or write and never across a socket call or PushCarrier
// (outgoing datagrams are collected under it and sent after it is released). The two datagram rings have their own
// mutexes; the outbound ring's is held across PushCarrier (no socket call; it keeps the order of the game's datagrams).
//
// Hello (WIRE.md W2, ruling R92(a)). At Start: HELLO0. A COOKIE from the server at any time: HELLO1 with that cookie
// and the next counter, at once, but at most one such COOKIE-triggered HELLO1 per 1 s of the carrier's clock (counted
// from the last COOKIE-triggered HELLO1 only; SetTicket clears it, G2): a COOKIE inside that window replaces the
// stored cookie and its HELLO1 leaves when the window ends (F10, R95(b): a COOKIE flood cannot exhaust the server's
// hello bucket). The counter starts at 1 for a ticket and rises by 1 with every HELLO1. An epoch begins at each
// SetTicket and each COOKIE; a HELLO_OK counts when its counter is any HELLO1 counter sent in the current epoch (F3: an
// answer slower than the 1 s resend still counts). Once the current epoch's HELLO_OK arrived: HELLO1 every 10 s
// (keep-alive; the server forgets an endpoint after 45 s). While unanswered (no COOKIE after a HELLO0, no HELLO_OK of
// the current epoch after a HELLO1, also after a COOKIE in kOk: G1) the same step is repeated every 1 s. SetTicket
// with a new ticket restarts at HELLO0 with the counter
// at 1 and stops PING until the next HELLO_OK; SetTicket with the ticket in use changes nothing (F4); a COOKIE does not
// stop PING. PING once a second after HELLO_OK (t_ms = the
// carrier's clock); ServerRttMs is the median of the last 9 PONG round trips, none before the first PONG. RTT_REPORT is
// not sent here (no TCP client): Task 14 sends ServerRttMs through Client::Post on rpo_ping.h RttReportDue.
//
// The room (D20). SetRoom(MEMBERS) takes the token and, per member (our own number left out: it gets no path state and
// is never probed), its MEMBERS endpoint, an rpo_paths PathState introduced with that endpoint (EndpointUsable with
// CarrierConfig::allow_private; the same endpoint again changes nothing, another one goes back to RELAY and forgets the
// direct round trips), a per-member direct cap (kDirectCapPerMember per kDirectCapWindowMs), the ids of the last
// kDirectProbeIds direct probes sent to it with their send times, and two round-trip windows (relay, direct). The same
// token again keeps the held datagrams and the state of members still present (a member left out is dropped with its
// state), another token clears both. The room is kept until ClearRoom or a new SetRoom: a lost server link, ROOM_GONE,
// a COOKIE or SetTicket change nothing, so a pair keeps relaying through a server restart.
//
// Paths (Phase 6, Task 24b; rulings F1-F18 of the Phase 6 pre-flight). A member is reached on its PathState's
// Current(): RELAY (wrapped through the server) or DIRECT (kind 8, the same body, to the member's MEMBERS endpoint).
// On every I/O-thread wake, per member: OnTick (the 1500 ms fall-back) first; on RELAY a direct probe (chan 1 as DIRECT)
// whenever ShouldProbeDirect says a slot is due and both the member's cap and the carrier-wide cap (kDirectCapTotal per
// kDirectCapWindowMs) allow it (a refusal leaves the slot due). Every 250 ms each member also gets the path probe: on
// RELAY a chan 1 RELAY to the server (uncounted by the caps), on DIRECT a chan 1 DIRECT (counted; a refusal skips it
// until the next 250 ms point) and then it is the only probe to that member. Members are visited in number order from a
// start that moves at every 250 ms point to the first member the total cap refused there, else one further (ruling
// P6-R23), so in a room past 8 DIRECT members the refusals rotate instead of starving the same members. Every time handed to PathState, the caps
// or a probe's send time is read from the carrier clock while the carrier mutex is held, in the critical section that
// uses it, so no `now` is older than a stamp (rpo_paths compares unsigned differences).
//
// Sending. SendFromGame(to, bytes): true when `to` is a member (the datagram is queued as chan 0, from our number, with
// the token: one DIRECT to its endpoint when its path is DIRECT, else one RELAY to the server; never both), false for a
// non-member or no room (nothing queued); the caller reports success to the game either way. A chan 1 probe carries
// u32 id, u32 t_ms; a member's chan 1 is answered with chan 2 (its payload echoed) on the path it arrived on (a DIRECT
// answer is not capped: the peer's probe rate bounds it, deviation F14). A RELAY chan 2 goes into the member's relay
// window (round trip from the echoed t_ms); a DIRECT chan 2 counts only when its id is one of the last kDirectProbeIds
// direct probes sent to that member and not yet answered (else direct_drop_unsolicited): round trip = now minus that
// probe's stored send time, into the direct window, then PathState::OnDirectAnswer (3 within 2 s: DIRECT).
// PingMs(member) = the median of the window of the path in use (Current()), none until 3 arrived in it; PingMs(member,
// path) names the window. Each window keeps the last 9; the relay window keeps its values while DIRECT. A fall-back
// to RELAY (no direct answer for 1500 ms) clears that member's outstanding direct probe ids and its direct window
// (Task 26 A1, ruling P6-R29), so a late answer to a probe sent while DIRECT neither switches back at once nor counts
// in PingMs(member, DIRECT).
//
// The receive rule (design section 8 row 2; WIRE.md W2). Only datagrams from the server's endpoint are read (others:
// kSource). COOKIE, HELLO_OK and PONG are the server's answers; any other kind but RELAY is kKind. A RELAY is taken only
// with a room (else kNoRoom), the room's token (kToken), our number as `to` (kTo), a payload that fits its channel
// (rpo::wire PayloadFits, the server's rule; else kPayload) and `from` a member. One exception (D21): a RELAY with the
// room's token and our number as `to` whose `from` is not yet a member (and is not our own number: kFrom) is HELD, at
// most kMaxHeld (32) datagrams for less than kHoldMs (2000 ms) of the carrier's clock, and delivered in arrival order
// when a SetRoom names its `from` in time; else dropped (held_expired; a 33rd: held_overflow; a new token or ClearRoom:
// held_cleared). Undecodable D4RM datagrams are kMalformed.
// A DIRECT (kind 8) is examined BEFORE the server-source test: with block_direct every one is dropped (direct_blocked;
// once per member per room the line "path <n> relay (blocked)"); else it is taken only with a room (else drop_no_room),
// the room's token (drop_token), our number as `to` (drop_to), `from` a member that is not our own number (drop_from;
// a self-echo through a hairpin is dropped), `from`'s MEMBERS endpoint usable on our side (direct_drop_unusable), the
// datagram's source equal to that endpoint (direct_drop_source) and a payload that fits its channel (drop_payload). A
// DIRECT is never held. chan 0 is delivered whatever our own path to that member is (F8).
//
// Path log lines (numbers only, never an endpoint): "path <n> direct (3 answers)", "path <n> relay (no direct answer
// for 1500 ms)", "path <n> relay (new endpoint)", "path <n> relay (blocked)"; every kPingLineEveryMs while in a room,
// per member, "ping <n> relay <ms|none> direct <ms|none> using <relay|direct>" followed by "totals <n>: switches S
// fall-backs F probes P answers A sent D received R" (the room-end line's counters so far, P6-R33: a game closed
// inside a room writes no room-end line); and when a member's state is dropped (a
// new token, ClearRoom, or a MEMBERS without it) "direct <n>: switches S fall-backs F probes P answers A sent D
// received R" (direct probes sent to it, direct answers taken from it, game datagrams sent to it and received from it
// as DIRECT).
//
// Queues: each direction a ring of kRing (256) datagrams of at most 1210 bytes; full: the new datagram is dropped, a
// counter rises, and at most one log line a second names the count. Nothing ever blocks.
//
// Logs name players by number only; no address or port of the server or of a member, and no address of this player
// (HELLO_OK's ip/port included), is ever formatted. The one port in a line is this carrier's own bound port, in the
// transport's start line, which is passed on with the transport's other lines; the transport's STUN line names the NAT
// class but not the mapped address (Config::log_mapped false, R93; Task 25 reads the class).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <vector>

#include "../net/np_rules.h"
#include "rpo_paths.h"
#include "rpo_wire.h"

namespace doa4::rpo {

struct CarrierConfig {
  uint16_t first_port = 7240;      // DOA4_RPO_UDP_PORT; 0 = any free port (host tests)
  np::rules::Endpoint server;      // the server's room side: the TCP connection's IPv4 address, the same port (R89)
  uint32_t number = 0;             // our player number (the sign-in's)
  std::array<uint8_t, 16> udp_ticket{};
  bool allow_private = false;      // DOA4_RPO_ALLOW_PRIVATE: members' private/loopback endpoints usable (EndpointUsable)
  bool block_direct = false;       // DOA4_RPO_BLOCK_DIRECT: every DIRECT received is dropped (direct_blocked)
  std::function<uint32_t()> now_ms;  // every carrier timer (R92(c)); empty = the steady clock in ms
};

struct CarrierCounters {
  // receive rule drops, by reason
  uint32_t drop_malformed = 0, drop_kind = 0, drop_source = 0, drop_no_room = 0, drop_token = 0, drop_to = 0,
           drop_from = 0, drop_payload = 0;
  uint32_t held = 0;                 // held now (not a running total)
  uint32_t held_expired = 0, held_overflow = 0, held_cleared = 0;
  uint32_t held_released = 0;        // held datagrams accepted by a SetRoom naming their `from` (D21)
  uint32_t in_full = 0;              // inbound ring full: dropped
  uint32_t out_full = 0;             // outbound ring full: dropped
  uint32_t delivered = 0;            // game datagrams put in the inbound ring (RELAY and DIRECT)
  uint32_t relays_queued = 0;        // game datagrams queued as RELAY chan 0
  uint32_t hello0_sent = 0, hello1_sent = 0, cookies = 0, hello_oks = 0, pings_sent = 0, pongs = 0;
  uint32_t probes_sent = 0;          // chan 1 probes sent as RELAY
  uint32_t probe_answers_sent = 0;   // chan 2 answers sent (on either path)
  uint32_t probe_answers = 0;        // chan 2 answers taken as RELAY
  // Phase 6, Task 24b: the direct path
  uint32_t direct_sent = 0;              // game datagrams queued as DIRECT chan 0
  uint32_t direct_received = 0;          // chan 0 DIRECT datagrams delivered to the game
  uint32_t direct_probes_sent = 0;       // chan 1 probes sent as DIRECT
  uint32_t direct_answers = 0;           // chan 2 DIRECT answers taken (to a direct probe of ours)
  uint32_t direct_cap_refused = 0;       // wakes on which a due direct probe to a member was refused by a cap
  uint32_t direct_blocked = 0;           // DIRECT datagrams dropped by block_direct
  uint32_t direct_drop_source = 0;       // DIRECT whose source is not `from`'s MEMBERS endpoint
  uint32_t direct_drop_unusable = 0;     // DIRECT from a member whose MEMBERS endpoint is not usable on our side
  uint32_t direct_drop_unsolicited = 0;  // DIRECT chan 2 whose id is not an unanswered direct probe of ours
  uint32_t switches = 0;                 // a member's path went to DIRECT
  uint32_t fall_backs = 0;               // a member's path went from DIRECT back to RELAY (silence or a new endpoint)
  uint32_t DroppedTotal() const {
    return drop_malformed + drop_kind + drop_source + drop_no_room + drop_token + drop_to + drop_from + drop_payload +
           held_expired + held_overflow + held_cleared + in_full + direct_blocked + direct_drop_source +
           direct_drop_unusable + direct_drop_unsolicited;
  }
};

// WIRE.md W2's two macs (pinned against the wire vectors udp_hello1 and udp_ping, R66 M3):
// mac16(udp_ticket, "udp-hello" + number + cookie + counter) and mac16(udp_ticket, "udp-ping" + number + t_ms).
std::array<uint8_t, 16> Hello1Mac(const std::array<uint8_t, 16>& udp_ticket, uint32_t number,
                                  const std::array<uint8_t, 16>& cookie, uint32_t counter);
std::array<uint8_t, 16> UdpPingMac(const std::array<uint8_t, 16>& udp_ticket, uint32_t number, uint32_t t_ms);

// F2: the age of a held datagram stamped `at`, on the carrier clock at `now` (wrap-safe); a stamp newer than `now` (the
// signed 32-bit difference below 0) is age 0. A held datagram is dropped at age kHoldMs.
uint32_t HeldAgeMs(uint32_t now, uint32_t at);

class Carrier {
 public:
  using Log = std::function<void(const std::string&)>;
  static constexpr size_t kRing = 256;
  static constexpr size_t kMaxHeld = 32;
  static constexpr uint32_t kHoldMs = 2000;
  static constexpr uint32_t kHelloEveryMs = 10000;
  static constexpr uint32_t kRetryMs = 1000;
  static constexpr uint32_t kPingEveryMs = 1000;
  static constexpr uint32_t kProbeEveryMs = 250;
  static constexpr uint32_t kRttWindow = 9;
  static constexpr uint32_t kMaxRttMs = 60000;  // a PONG or probe answer older than this is not a round trip
  static constexpr uint8_t kChanGame = 0, kChanProbe = 1, kChanAnswer = 2;
  static constexpr size_t kDirectProbeIds = 8;         // direct probe ids kept per member for their answers
  static constexpr uint32_t kPingLineEveryMs = 10000;  // the "ping <n> ..." lines while in a room

  Carrier();
  ~Carrier();  // Stop()
  Carrier(const Carrier&) = delete;
  Carrier& operator=(const Carrier&) = delete;

  // Starts once. False (one log line, nothing running) when the transport cannot bind or the config has no server
  // (port 0) or number 0. The first HELLO0 leaves on the I/O thread's first tick.
  bool Start(const CarrierConfig& config, Log log);
  void Stop();  // joins the I/O thread; idempotent
  bool Running() const;
  uint16_t port() const;  // the bound port (0 before Start)

  void SetTicket(const std::array<uint8_t, 16>& ticket);
  void SetRoom(const wire::Members& members);
  void ClearRoom();
  bool SendFromGame(uint32_t to_number, std::span<const uint8_t> datagram);
  bool RecvForGame(std::vector<uint8_t>* datagram, uint32_t* from_number);

  std::optional<uint32_t> PingMs(uint32_t number) const;          // the window of the path in use
  std::optional<uint32_t> PingMs(uint32_t number, Path path) const;  // that path's window (logs and tests)
  std::optional<uint32_t> ServerRttMs() const;
  CarrierCounters counters() const;

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

}  // namespace doa4::rpo
