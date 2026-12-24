// src/net/np_online.h - the lobby (spec 5 Connecting, Handshake, Session start), on the transport's I/O thread.
// Ported from DOA2U (doa2u-release 6c35c7b, doa2u/src/online/netplay.c): handle_control 1093-1291, poll_network
// 1350-1432 and the session start 2100-2231 (fill_own_side, netplay_boot_send, boot_host_restart, netplay_boot_reply,
// boot_answer, netplay_boot_joiner_received). DOA2U's pacing, match exchange and resync stay out (Task 11).
//
// Threads. Every state change happens on the transport's I/O thread (in its on_packet / on_tick callbacks), under one
// mutex; the public calls only queue a command (applied at the next 5 ms tick) or read a snapshot. The providers are
// called on the I/O thread, except Providers::files, which runs once on a helper thread started by Start (it may take
// seconds); restart_into_session and on_peer_left are called on the I/O thread with the mutex released, and must not
// call Stop (Stop refuses on the I/O thread: joining it from itself would end the process, Task 7 review M-2).
//
// Message contract (S2a: every message type states its refusal reply):
//   Hello (lobby, token 0) -> Welcome(accept, token) or Welcome(refusal kind, text). The joiner composes its own text
//     for kBuild (rules::MismatchAdvice of its tag and the host's) and for its own unreadable/missing game files; it
//     shows the host's text otherwise.
//   A datagram of another protocol version (transport on_foreign_proto): a hosting lobby answers a Hello-type one with
//     Welcome(kProto) in its own version; a connecting joiner that receives any datagram of another version from its
//     target goes Offline with advice naming both versions. Neither side needs to read the other's body.
//   kMsgBoot (reliable, chunks + acks) -> BootReply(ok) or BootReply(not ok, why). The host restarts ONLY on BootReply
//     ok carrying the hand-off's token (never on the chunk acks); a refusal (its token, or 0 when the joiner could not
//     read the hand-off) leaves it Connected with the joiner's reason; no reply within 15 s leaves it Connected with
//     "The other player's game did not answer the session start." The joiner restarts 700 ms after its first ok
//     (DOA2U 2230: the last acks go out first) and repeats the reply every 100 ms until then. A yes that arrives after
//     the 15 s (packet token and the hand-off's token both right) still restarts the host, as long as it is Connected to
//     the same peer and no newer StartSession was made (fix round I-1b); a yes for an older boot token is ignored. A
//     joiner that cancels (Disconnect, Join, Host, the peer lost) before its restart fires deletes its hand-off (M-2).
//   Hello carrying a session token (a session process) -> a lobby answers Welcome(kSession), as a stranger reply -
//     EXCEPT a lobby that is starting a session (kStarting or a boot in flight) or restarting into one (kRestarting,
//     either role): it stays silent (final review R1-1 / R2-M4: it is about to become that session's peer, and its
//     kSession answer would end the other side's session at its start). A session process that gets Welcome(kSession)
//     from its hand-off peer before the peer's Hello keeps its Hello going for kSessionRefusalGraceMs from the first
//     one; if the peer's session Hello has not come by then, it gives up: Offline, Status::session_refused, event "The
//     other player's game did not start the session." (I-1a; the app polls the flag - Task 12 ends the session and
//     restarts offline; np_live's frame-0 limit stays the backstop).
//   Ping -> Pong (peer only). Leave / Bye: no reply (one-way, sent 3 times; a session Leave asked for before the peer
//     is seen is also kept and sent again: Lobby::SendLeave).
// Authentication: Ping, Pong, Chunk, Ack, Leave, Bye and BootReply are taken only from the peer (else kSource) with
// the peer's token (else kToken); a kGekko is the transport's to filter. Every reply to a datagram from anyone but an
// authenticated peer (Welcome, the protocol answer) is at most one per datagram, never larger than that datagram (a
// refusal text is shortened to fit; if even an empty one does not fit, nothing is sent), and at most 10 in any 1,000 ms;
// the Welcome to the joiner being accepted (or resent to the known peer) keeps the size rule but not that budget (M-4).
// A refusal of a stranger changes the event line (and writes a log/events.txt line) at most once per refusal kind per
// kStrangerEventMs (I-3).
// LAN answers: a joiner also takes the Welcome from a private address on a 7200-7215 port (the answer to its LAN
// broadcast Hello) - DOA2U's behaviour; the lobby token travels in clear, so it authenticates the path, not the person.
// The peer slot (final review R2-I3): the host's first valid Hello makes a TENTATIVE peer until its first authenticated
// Pong; a newer valid Hello from another address replaces a tentative peer (logged), never a confirmed one (kBusy).
// Connect-failure sentences (part 3.2). The joiner, while connecting, records what it heard in this attempt (reset by
// every Join, Disconnect and Host): a lobby datagram from the code's address on another port that is not a LAN answer
// (case B, shown at once - except a Punch that moves the attempt, below, which records B and shows nothing), a Punch from
// the address the Hellos go to (case C, shown kReachNoAnswerMs after the first one), and STUN's mapped address equal to
// the code's (case D, checked at each Hello). Each early sentence goes out once per attempt with one log line ("connect:
// other_port: / reach_no_answer: / own_address:"); none changes the state or the connect timeout. Every sentence and the
// end text name the code's port. At connect_timeout_ms the end text is rules::ConnectFailText of the record (B, then C,
// then D; the connect-timeout text when nothing was heard).
// Neighbour ports (melee roadmap 5 part 4): a joiner whose target is a public address (rules::IsPublicIpv4) also sends
// the existing Punch to the target's ports +1 +2 +3 -1 (rules::NeighbourPorts, never to its own address) from
// kNeighbourDelayMs after the Join, every kPunchMs, while connecting (not when the code holds its own internet address);
// a host's Reach out does the same to the reached code's ports from kNeighbourDelayMs after each press, while hosting.
// The move (once per attempt, rules::MoveOnPunch): a Punch from the code's public address on another port makes that
// port the target - the Hellos go there at once and also still to the code's address, a Welcome is taken from either, no
// sentence is shown (B is recorded for the end text). One log line per attempt or press for each ("connect: also
// punching the ports next to", "reaching out: also the ports next to", "connect: moved:").
// The host's case E (rules::kUnansweredJoinerText): its tentative peer still sends Hellos kUnansweredHelloMs or more
// after the Connected (our answers do not reach it), or never answered a ping in kPeerTimeoutMs (the drop shows E
// instead of "Connection to the other player lost."). Either
// holds that address: a Connected from it keeps E until its first Pong; a Connected from another address, and every
// Host, Join or Disconnect, ends the hold. A confirmed peer's drop, and every joiner's, keeps the old text.
// Input delay: the host decides it (auto from its ping, or its manual value) and carries it in the hand-off; the
// joiner's Hello preference is only logged/displayed.
// Swimsuits (Task 5): the joiner's Hello and the accepting Welcome carry each side's import checksum. A difference never
// refuses: the host works out rules::SuitSessionOf at the session start and the hand-off carries it to both.
// Effects: log lines, file writes (events.txt, status.txt, the hand-off) and the callbacks run on the I/O thread with
// the mutex released, in the order they were decided (M-1).
// UPnP: with net::Config::upnp, Host maps the port and so does StartInSession (the session process maps it again);
// Stop unmaps. MapAsync's methods (PCP / NAT-PMP plan, design 4.8): the host (Host, and the HOST's StartInSession) may
// use UPnP, then PCP / NAT-PMP; a joiner's session maps with UPnP only. Every kUpnpPollMs the lobby reads upnp::Get(): a
// renewal that gave up (Result::lost moved) becomes the event line, once per give-up (R2-I1; the log line keeps its
// "UPnP: " prefix for a PCP / NAT-PMP give-up too, and its message names the method). The app leaves upnp off
// with loopback. Router advice: Status::router is rules::RouterOf over that result and STUN's address, and
// Status::router_method / router_outside_port say what opened the port and its outside port; a lobby (never a session
// process) logs "[doa4][NET] router: <word> - <message>" once per change of it. A lobby also logs
// "[doa4][NET] router: outside port Q differs from the code's port S" once per change when a PCP / NAT-PMP mapping's
// outside port Q differs from STUN's port S (design 4.6, plan Deviation 13; never for UPnP, no screen text). The HOST's
// session process logs "[doa4][NET] router (session): <message>" once per change of (state, method) once the state is
// kOk or kFailed (plan Deviation 3); a joiner's session logs no router line.
#pragma once
#include <array>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "np_handoff.h"
#include "np_rules.h"
#include "np_transport.h"
#include "np_wire.h"

namespace doa4::np::online {

enum class State : uint8_t { kOffline, kHosting, kConnecting, kConnected, kStarting, kRestarting, kInSession };
const char* StateName(State s);  // "offline", "hosting", ... "in_session" (status.txt)

struct Status {
  State state = State::kOffline;
  bool is_host = false;
  std::string my_code, code_note;   // the code and what it covers (public address / LAN only / symmetric NAT)
  std::string event, hint;          // the latest notable event; what to do next
  std::string peer_release;
  float ping_ms = 0; int ping_samples = 0;
  int delay = 2; bool delay_auto = true;   // what Start would use
  // What Auto would pick for the measured ping (rules::DelayFromRtt of the rounded RTT, or of -1 before the first Pong),
  // whatever delay_auto says (with Manual selected, `delay` is the Manual value and this is still Auto's pick). The
  // DOA4_NP_DELAY test override does not apply to it. Meaningful only when ping_samples > 0 (before that it is 8).
  // Read by the host's Online tab (online_view::View::delay_pick_line).
  int delay_auto_pick = 2;
  rules::Nat nat = rules::Nat::kNoAnswer;
  std::string upnp;                 // upnp::Result message ("UPnP off" when net::Config::upnp is off or loopback)
  // what the router did (RouterOf over the UPnP result and STUN); the view shows it to the host while hosting
  rules::RouterOutcome router = rules::RouterOutcome::kOff;
  // what opened the port (upnp::Result::method) and the router's outside port (Result::external_port, 0 = unknown):
  // the Router line's method and Q (rules::RouterLine)
  rules::RouterMethod router_method = rules::RouterMethod::kNone;
  uint16_t router_outside_port = 0;
  uint16_t port = 0;
  uint32_t dropped = 0;             // all Drop reasons summed (the diagnostics line, spec 7): transport + lobby
  bool can_start = false;           // host, connected, >= 4 ping samples (R14)
  // Additions (Task 9): the drops reason by reason (transport + lobby; their sum is `dropped`), and the kGekko
  // datagrams that arrived before SetPeer (normal at session start: NOT in `dropped`; carry 2h).
  std::array<uint32_t, size_t(wire::Drop::kCount)> drops{};
  uint32_t gekko_early = 0;
  uint16_t peer_port = 0;           // the peer's port as the socket saw it (status.txt; 0 without a peer)
  std::string peer_address;         // "a.b.c.d:port" of that peer ("" without one): the Connected line (R2-I3)
  bool session_refused = false;     // session process: the hand-off's peer answered as a lobby (I-1a); end the session
  // The kind of the latest refusal this side received (joiner, session process) or issued (host), for the harness:
  // "none" | "build" | "files" | "busy" | "proto" | "session" | "other". Set with the refusal; "none" again with the
  // next event that is not a refusal (and so with a new Host or Join). A host's busy and kSession refusals set it
  // without changing the event line (the pair's own event stays). status.txt carries it as its last line, refusal=<kind>.
  std::string refusal = "none";
  // Task 5: which swimsuit case the two sides are in (rules::SuitStatusText): with another player in the lobby, from both
  // checksums; in a session process, from the hand-off's state. "" with nobody to compare with. status.txt: suits=.
  std::string suits_text;
  // The frame-0 Leave (lockstep port Phase C fix, ledger L72), session process: a Leave asked for while the other game's
  // session process is unseen (any state but kInSession: kConnecting, or the kOffline of a refused session) is kept, sent
  // every kHelloMs while unseen and again when it comes; true while it is kept (the relaunch waits on it,
  // np::Host::leave_kept). False for a Leave asked for while seen, after a kept one went to the seen peer (its 3 sends
  // handed to the socket), and after Providers::leave_keep_ms.
  bool leave_kept = false;
  uint64_t leave_sends = 0;         // Leave datagrams handed to the socket so far (the 3 sends and a kept Leave's resends)
};

// How long a Leave asked for while the other game is unseen is kept (Status::leave_kept), from the request.
inline constexpr uint32_t kLeaveKeepMs = 10000;

// Release plan Task 3 (D3, DV4): the event text of a Host, Join or Start refused inside a DOA ONLINE room, and of the
// joiner's refusal of a host's Start there (Providers::retail_room); the user's wording, byte for byte. The Online tab's
// note (online_view::kRetailRoomText) is this string.
inline constexpr const char* kRetailRoomText =
    "Please exit the Online Lobby match if you'd like to Host or Join a Private match via Lobby Code";

// M3: refusal text when a host starts a rollback session (rollback_window > 0) and the joiner runs a plain (!DOA4_ROLLBACK)
// build. Sent in BootReply and shown as the event on both sides; no hand-off is written.
inline constexpr const char* kRollbackUnsupportedText =
    "The host enabled rollback netcode, which this build does not support.";

struct Providers {
  std::function<uint64_t()> build;  // np::BuildIdValue() (0 = unreadable: Judge refuses it); a function, so the
                                    // host test can change it after connecting
  uint32_t connect_timeout_ms = 90000;  // the game's; the host test passes 2000 (the end text: part 3.2 in the header)
  uint32_t leave_keep_ms = kLeaveKeepMs;  // the game's (the app leaves it); the host test's bound group passes less
  // the host test sets it: 127.0.0.1 counts as a public address for neighbour Punches and the move (the game never sets it)
  bool neighbours_on_loopback = false;
  // RecompLauncher started this game (issue #27; the app's launcher_): the texts shown to THIS player that tell them to
  // press Check for Updates name RecompLauncher instead. Every text the lobby SENDS keeps today's wording.
  bool updates_by_launcher = false;
  std::string release;              // DOA4_RELEASE_TAG
  std::function<std::string()> files;           // np_files Text of the game folder (may block on first use)
  std::function<std::string()> guest_settings;  // handoff::CaptureGuestSettings over rex::cvar
  // The host's netplay_worker_order text (rex::cvar), read once where the host builds the hand-off at Start
  // (handoff::WorkerOrderFromText); an empty member counts as lanes and logs nothing. Called on the I/O thread with the lobby
  // mutex held, so it may not call back into the lobby.
  std::function<std::string()> worker_order;
  // M3: true on DOA4_ROLLBACK builds; false on plain builds (forces host rollback_window to 0 and refuses incoming > 0).
  bool rollback_supported = false;
  // M3: host's desired rollback window (0..handoff::kMaxRollbackWindow) read once at Start; empty = 0 (lockstep).
  std::function<uint8_t()> rollback_window;
  std::function<std::vector<handoff::File>(std::string* error)> save_files;  // the host's save under kSavePrefix
  std::string suits;                            // this side's import checksum (suits::ImportChecksum), "" without an import
  std::filesystem::path handoff_path;           // <user data>/netplay/handoff.d4h
  std::function<void()> restart_into_session;   // after the hand-off is written; posts to the UI thread
  // Release plan Task 3 (DV4): true while this game is inside a DOA ONLINE room (the app: rpo::live::CurrentSid() != 0).
  // While it answers true, Host, Join and Start are refused (kRetailRoomText, as UpdateRefuses does) and a joiner refuses
  // the host's Start. Empty = false (a session process, a host test without the seam). Called on the I/O thread with the
  // lobby mutex held, so it may not call back into the lobby.
  std::function<bool()> retail_room;
  std::filesystem::path events_path;            // <user data>/netplay/events.txt
  std::filesystem::path test_dir;               // DOA4_NP_TEST_DIR, or empty
  std::map<std::string, std::string> test;      // the test switches the lobby reads (only with test_dir): DOA4_NP_SEED,
                                                // DOA4_NP_DELAY, DOA4_NP_TEST_BUILD_SALT, DOA4_NP_TEST_FILES_SALT
                                                // (the app fills it from the environment; host tests fill it directly)
  std::function<void(const std::string&)> log;  // game.log ([doa4][NET] ...)
  // The in-game updater (plan 1b Task 4; the app wires doa4_updater, the host test fakes; an empty member = no updater).
  // Called on the I/O thread with the lobby mutex held, so none of them may call back into the lobby.
  struct Updater {
    std::function<bool(bool confirm)> start;        // np_ctl.on "update" / "update confirm"; false = one already runs
    std::function<void(const std::string&)> refuse;  // the request was refused (online play): the updater's message
    std::function<std::string()> message;           // status.txt update=
    std::function<bool()> busy;                     // a check runs: Host and Join are refused (fix round I-1)
    std::function<bool()> restart_pending;          // this process swapped a release in: Host and Join are refused
  } updater;
};

// Timing constants (DOA2U netplay.c 57-64 where it has them).
inline constexpr uint32_t kHelloMs = 400, kPingMs = 500, kPunchMs = 300, kPeerTimeoutMs = 20000;
// neighbour Punches start this long after the Join (joiner) or each Reach out press (host), then every kPunchMs (melee
// roadmap 5 part 4)
inline constexpr uint32_t kNeighbourDelayMs = 1000;
// Part 3.2 (connect-failure sentences): case C shows this long after the first Punch from the code's address while
// connecting; a host's repeated Hello from its tentative peer this long after the Connected shows case E.
inline constexpr uint32_t kReachNoAnswerMs = 3000, kUnansweredHelloMs = 1000;
inline constexpr uint32_t kRetxMs = 150, kBootAnswerMs = 15000, kJoinerRestartMs = 700, kBootReplyRepeatMs = 100;
inline constexpr uint32_t kRxIdleResetMs = 5000;       // carry 2a: a partial transfer with no chunk for 5 s is Reset
inline constexpr uint32_t kCtlPollMs = 250, kStatusEveryMs = 1000;
inline constexpr int kUnauthRepliesPerSecond = 10;     // carry 2d
inline constexpr uint32_t kStrangerEventMs = 10000;    // fix round I-3: one stranger-refusal event per kind per 10 s
inline constexpr uint32_t kSessionRefusalGraceMs = 3000;  // final review R1-1: kSession is final only after this
inline constexpr uint32_t kUpnpPollMs = 1000;          // final review R2-I1: how often the lobby reads upnp::Get()

class Lobby {
 public:
  Lobby();
  ~Lobby();  // Stop()
  Lobby(const Lobby&) = delete;
  Lobby& operator=(const Lobby&) = delete;

  // Creates and starts this lobby's one Transport (bound as `transport` says) and the helper thread that computes
  // Providers::files once. The app calls it when the player first hosts or joins (spec 4: no socket or thread before).
  // A Lobby starts once (Start or StartInSession); a second start fails.
  bool Start(Providers providers, const net::Config& transport, std::string* error);
  // Stops the transport and joins the helper thread; silent (no Bye: Disconnect sends one). Any thread except the
  // I/O thread (there it logs a WARN line and does nothing).
  void Stop();
  // UI and request-file actions (any thread; applied on the I/O thread)
  // Host: `port` 0 or the bound port hosts on the lobby's socket; another port is logged and the bound one is used
  // (the socket is bound by Start from net::Config::port; a new port takes a new lobby).
  void Host(uint16_t port);
  void Join(std::string code_or_address);
  void ReachOut(std::string code);   // the host sends punches to the joiner's code (strict routers)
  void Disconnect();
  void StartSession();               // host only, when can_start
  // Final review R2-M3 (part 1: only the harness's lobby-only peer calls it): the restart into the session did not
  // happen: a lobby in kRestarting becomes a lobby again (the host Hosting, the joiner Offline) with the event "Could not
  // restart into the online session (<why>): still in the lobby."; in any other state nothing changes. As a lobby it
  // answers the other game's session Hello with kSession again, so that session process gives up after its grace.
  void RestartFailed(std::string why);
  void SetDelay(bool automatic, int frames);
  Status status() const;             // a snapshot under a mutex

  // ---- the session process (after the restart) ----
  // Binds exactly h.local_port, sends Hello carrying h.session_token to h.peer every 400 ms until the peer's Hello
  // with the same token arrives FROM h.peer (a Hello with another token: Welcome kSession, counted kToken; a Hello with
  // the token from another address: counted kSource and logged, never taken - carry 2c: the hand-off's peer is the
  // address the lobby's socket saw, and the session accepts the peer only there), then SetPeer(peer, token) on the
  // transport so GekkoNet traffic flows; pings every 500 ms; a Leave or Bye from the peer calls on_peer_left(frame,
  // reason) once (I/O thread; a Bye gives frame -1, kLeft), in any state (also before the peer's Hello). The frame-0
  // limit is np_live's, not the lobby's. The transport config is used as given except port/exact_port (the caller sets
  // wifi_streaming for a session).
  // State: kConnecting until the peer's Hello, then kInSession ("seen": the peer's session process is bound and its
  // Hello came from the hand-off's peer with the token).
  bool StartInSession(Providers providers, const net::Config& transport, const handoff::Handoff& h,
                      std::function<void(int32_t frame, wire::LeaveReason reason)> on_peer_left, std::string* error);
  // Any thread; sent 3 times on the I/O thread. Asked for while the peer is unseen (any state but kInSession: kConnecting,
  // or the kOffline of a refused session), the Leave is also kept (Status::leave_kept): sent once more every kHelloMs
  // while unseen, in either state, and 3 times more when the peer becomes seen, then no longer kept; kept at most
  // Providers::leave_keep_ms from the request (the frame-0 Leave fix: an end before the other game's session process
  // binds its port still reaches it). A later Leave replaces it.
  void SendLeave(int32_t frame, wire::LeaveReason reason);
  // Task 15 G2 (a session closed by the player): queues Leave(frame, kLeft) unless a Leave is already queued, being
  // repeated or kept for an unseen peer (review M1, round 2 F10: that one keeps its frame and reason), waits until the
  // Leave's 3 sends were handed to the socket or max_wait_ms passed (a kept Leave whose 3 sends are done gets only its
  // kHelloMs resends meanwhile, so the wait runs to max_wait_ms), then stops the transport. Returns how many of the 3 sends were handed to the socket (a sendto at
  // once, or the network simulator's hold/drop when one is configured). Any thread but the I/O one.
  int QuitSession(int32_t frame, uint32_t max_wait_ms);
  net::Transport& transport();       // for the game thread's GekkoNet Send/Receive (PushGekko/PopGekko)

  struct Impl;

 private:
  std::unique_ptr<Impl> impl_;
};

// Pure helpers (exposed for the host test).
// Printable ASCII only (0x20..0x7E; anything else becomes '?'), at most `max` bytes: every text received is shown or
// logged through this (carry 2a).
std::string Sanitize(std::string_view text, size_t max = wire::kMaxText);
// The files text with 1 added (mod 2^64) to the hash of `group` (DOA4_NP_TEST_FILES_SALT); unchanged when the group is
// absent or not a hash.
std::string SaltFiles(const std::string& files, const std::string& group);

}  // namespace doa4::np::online
