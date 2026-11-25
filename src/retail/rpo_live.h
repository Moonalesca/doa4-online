// Real online, milestone 1: the DOA ONLINE mode's start (plan Task 12; rulings R75-R78, PR-12a..i).
//
// Under DOA4_RP=online (rp_switch.h) the app calls rp::OnlineStart (rp_log.cpp) once from OnPostSetup right after
// SetUpSuits(), before any guest code; it calls AtPostSetup here when RunsAtPostSetup says so (kOnline, not a session
// process, rpo.log open). AtPostSetup:
// - loads or creates the identity file <user_data>/online/identity (rpo_identity.h). An error refuses the start
//   (kRefusedToStart): kUnreadable and kMalformed give "DOA ONLINE cannot start: the identity file <full path> cannot
//   be read. It was not changed.", kCannotCreate gives "DOA ONLINE cannot start: the identity file <full path> cannot
//   be created." (R75). The process then runs as the base build with the DOA ONLINE item blocked: LiftedFor is false
//   and every hook answers as the base build (Answers false), the lobby stays blocked (BlocksLobby) and the Online tab
//   shows the text.
// - starts the process's one rpo::Client (rpo_client.h) with ConfigFor(switch): the sign-in blocks for at most
//   ClientConfig::signin_wait_ms (4000), plus the resolve of a host NAME, which has no time limit (Task 10 deferred
//   minor 4; an IPv4 literal resolves at once). kOk: an online start (kOnline, empty text); the WELCOME's number is
//   written into the identity file when it differs from the file's (SaveIdentity; a failed save is logged, the start
//   stays online). kNoAnswer and kBadServer: kOffline with kNoAnswerText. kRefused: kOffline with kRefusedPrefix + the
//   client's sanitised REFUSE text (whatever its code: the start follows SignIn::Result, never the code). An empty host
//   (the built-in kServerHost of this milestone) is kNoAnswer with no connection attempt (rpo_client.h).
// - logs one line through `log`: "start: online as <name> (player <number>)", "start: offline: <text>" or
//   "start: refused: <text>".
// - an online start only (Task 13, R91): starts the process's one room carrier (rpo_carrier.h) to the server's room
//   side at the TCP connection's address and port (Client::server_address, R89), from DOA4_RPO_UDP_PORT (default 7240),
//   with the sign-in's number and Client::udp_ticket(). A carrier that does not start logs its one line; the start
//   stays kOnline. An offline or refused start makes no carrier and sends no HELLO of the carrier.
//
// The answers for the hooks (rp_live.cpp, under kOnline only), fixed for the process once AtPostSetup returns:
//   Online()  the start was kOnline ("going online needs a restart": a later loss does not change it).
//   Number()  online: the WELCOME's number; otherwise the identity file's (0 = never signed in, or no identity).
//   Xuid()    online: the WELCOME's xuid; otherwise XuidOf(Number()), or the proof's copy-1 value
//             0x0009000000000001 (rp_rules.h Xuid(1)) when the identity never signed in.
//   Name()    the identity's name (SanitiseName'd by the load); empty when the start refused.
// Hook decisions (pure, with the start as an input): SigninStateFor (user 0: 2 online, 1 offline; other users and a
// start that does not answer: no value, the SDK's own), XuidFor, NameFor.
//
// No function here runs on the game's main thread except the getters and the pure decisions (no network, no disk);
// AtPostSetup runs before guest code. Portable: no OS call outside rpo_client.cpp / rpo_identity.cpp, except CutLog's
// std::filesystem and stdio.
#pragma once

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>

#include "rp_switch.h"
#include "rpo_client.h"
#include "rpo_identity.h"

namespace doa4::rpo::live {

enum class Start { kOnline, kOffline, kRefusedToStart };

struct StartReport {
  Start start = Start::kRefusedToStart;
  std::string text;  // what the player is shown; empty when online
  bool operator==(const StartReport&) const = default;
};

inline constexpr const char* kNoAnswerText =
    "DOA ONLINE is offline: the server did not answer. Restart the game to try again.";
inline constexpr const char* kRefusedPrefix = "DOA ONLINE is offline: ";
// The proof's copy-1 xuid (rp_rules.h Xuid(1) = 0x0009000000000000 + 1): Xuid() of an identity that never signed in.
inline constexpr uint64_t kNeverSignedInXuid = 0x0009000000000001ull;
// The time the start text is shown on screen after an offline start's sign-in UI call (NetOverlay).
inline constexpr uint32_t kNoticeMs = 8000;
// rpo.log is cut to its last kLogKeepBytes at each start.
inline constexpr uintmax_t kLogKeepBytes = 1024 * 1024;

// ---- pure ----
std::filesystem::path IdentityFile(const std::filesystem::path& user_data);  // <user_data>/online/identity
std::filesystem::path LogFile(const std::filesystem::path& user_data);       // <user_data>/online/rpo.log
// The start of a first sign-in's result (kOk: kOnline, ""; see the header comment).
StartReport ReportFor(const SignIn& signin);
// The refusal of an identity error (no value for kNone). `file` is shown as its full path.
std::optional<StartReport> IdentityRefusal(IdentityError error, const std::filesystem::path& file);
// The client's config from the switch: rpo_host, rpo_port, rpo_key, build id rpo_config.h kBuildId; every other field
// at the plan's defaults (signin_wait_ms 4000).
ClientConfig ConfigFor(const rp::Switch& sw);
// AtPostSetup runs: kOnline, not a session process, and rpo.log open.
bool RunsAtPostSetup(rp::Mode mode, bool session_process, bool log_open);
// The hooks answer (an online or an offline start); false before AtPostSetup and after a refused start.
bool Answers(std::optional<Start> start);
// rp::Lifted's rule: kOnline lifts once rpo.log is open AND the start answers; kLog and kOn once the log is open.
bool LiftedFor(rp::Mode mode, bool log_open, std::optional<Start> start);
// EnsureLobby returns at once: the mode started here (any start, a refused one included). Before AtPostSetup (a
// session process, rpo.log not opened, another mode) the released netplay's lobby is as before.
bool BlocksLobby(std::optional<Start> start);
std::optional<uint32_t> SigninStateFor(uint32_t user, std::optional<Start> start);
std::optional<uint64_t> XuidFor(uint32_t user, std::optional<Start> start, uint64_t xuid);
std::optional<std::string> NameFor(uint32_t user, std::optional<Start> start, const std::string& name);

// The Online tab's one line in place of Host and Join (rule 6 of the brief). Empty: no line (no start: the tab as
// before). A refused or offline start: its report text, for the whole process. An online start: while link() is kUp
// "DOA ONLINE test: signed in as <name> (player <number>)"; while it is kDown with last_refuse().code != 0 (a
// permanent REFUSE on a re-sign-in stopped the client) kRefusedPrefix + its text; otherwise (kDown without a refusal,
// and kReplaced) kNoAnswerText.
struct TabIn {
  std::optional<Start> start;
  std::string report_text;
  Client::Link link = Client::Link::kDown;
  Refusal last_refuse;
  std::string name;
  uint32_t number = 0;
};
std::string TabLineFor(const TabIn& in);

// The text shown for a given time (NetOverlay): Text(now) is the text while now < shown_at + for_ms, else empty.
class TimedText {
 public:
  void Show(std::string text, uint64_t now_ms, uint32_t for_ms);
  const std::string& Text(uint64_t now_ms) const;
  bool Up(uint64_t now_ms) const { return !Text(now_ms).empty(); }

 private:
  std::string text_;
  uint64_t until_ms_ = 0;
};

// Cuts `file` to its last `keep` bytes, from the first line start inside them (a file of `keep` bytes or fewer, or a
// missing one, is left as it is). The new content is written to a sibling temp file and renamed over the file. False
// (with `why`) when the file cannot be read or rewritten; the file is then unchanged.
bool CutLog(const std::filesystem::path& file, uintmax_t keep, std::string* why);

// ---- the process's start (AtPostSetup once; the getters from any thread) ----
StartReport AtPostSetup(const rp::Switch& sw, const std::filesystem::path& user_data, Log log);
std::optional<Start> Started();  // no value until AtPostSetup returned
const StartReport& Report();
bool Online();
uint32_t Number();
uint64_t Xuid();
const std::string& Name();
// The process's client after the start (TabLine reads link() and last_refuse()); nullptr before AtPostSetup.
const Client* ProcessClient();
std::string TabLine();  // TabLineFor over the process's state

// The notice: the stand-in's sign-in UI answer of an offline start calls NoteSigninUi (a guest thread); the app's UI
// tick calls TakeNotice, which gives the report text once per such call (true) and nothing otherwise.
void NoteSigninUi();
bool TakeNotice(std::string* text);

// TEST SEAM (tests/host/rpo_live_start_host_test.cpp only): stops the carrier and the client and returns every process
// value to its initial state (the carrier port of SetCarrierPortForTest stays). No other thread may use this file then.
void ResetForTest();
// The room carrier (Task 13): running = an online start made one and its Start succeeded (Task 14 refuses room
// create/join otherwise). CarrierSigninsAtStart = Client::signins() as read just BEFORE the carrier's ticket (F4): Task
// 14's OnFrame calls SetTicket when signins() rises above it. Both false / 0 before a start.
bool CarrierRunning();
uint32_t CarrierSigninsAtStart();

// TEST SEAM (Task 13 F7(d)): later online starts give the carrier a server port of 0, so Carrier::Start fails (its one
// log line; the start stays kOnline; no carrier runs). Never called in the game.
void SetCarrierFailForTest(bool fail);

// TEST SEAM (Task 13): the first UDP port the carrier of later online starts tries, in place of DOA4_RPO_UDP_PORT (whose
// switch accepts only 1024-65535): host tests pass 0 (any free port) so they never bind 7240. Never called in the game.
void SetCarrierPortForTest(uint16_t first_port);

}  // namespace doa4::rpo::live
