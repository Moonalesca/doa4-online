// The DOA ONLINE mode's start (rpo_live.h). No SDK: the host test builds this file with the switch, the client, the
// identity and the wire.
#include "rpo_live.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <memory>
#include <mutex>
#include <system_error>
#include <utility>

#include "rpo_addr.h"
#include "rpo_carrier.h"
#include "rpo_config.h"

namespace doa4::rpo::live {
namespace {

std::string Utf8(const std::filesystem::path& p) {
  const std::u8string u = p.u8string();
  return std::string(u.begin(), u.end());
}

// The process's start. Written by AtPostSetup (before guest code) and ResetForTest only; `start` is the flag the other
// threads read (release / acquire), every other member is written before it and not changed after it.
struct Process {
  std::atomic<int> start{-1};  // -1 = no start yet, else int(Start)
  StartReport report;
  bool online = false;
  uint32_t number = 0;
  uint64_t xuid = kNeverSignedInXuid;
  std::string name;
  Client* client = nullptr;  // made by AtPostSetup; never destroyed in the game (a guest thread may read it at exit)
  // Task 13: the room carrier, made by an ONLINE start only (an offline or refused start makes none); never destroyed
  // in the game, like `client`. Task 14 drives it from OnFrame (SetTicket, SetRoom, ClearRoom, SendFromGame...).
  Carrier* carrier = nullptr;
  std::optional<uint16_t> carrier_port_for_test;  // SetCarrierPortForTest; never set in the game
  bool carrier_fail_for_test = false;             // SetCarrierFailForTest; never set in the game
  uint32_t carrier_signins = 0;                   // Client::signins() read before the carrier's ticket (F4)
  std::atomic<uint32_t> notices_asked{0};
  std::atomic<uint32_t> notices_taken{0};
};

Process& P() {
  static Process* p = new Process;  // never destroyed: a hook may read it while the process exits
  return *p;
}

}  // namespace

// ---- pure ----

std::filesystem::path IdentityFile(const std::filesystem::path& user_data) { return user_data / "online" / "identity"; }

std::filesystem::path LogFile(const std::filesystem::path& user_data) { return user_data / "online" / "rpo.log"; }

StartReport ReportFor(const SignIn& signin) {
  switch (signin.result) {
    case SignIn::Result::kOk:
      return {Start::kOnline, ""};
    case SignIn::Result::kRefused:
      return {Start::kOffline, kRefusedPrefix + signin.refuse_text};
    case SignIn::Result::kNoAnswer:
    case SignIn::Result::kBadServer:
      break;
  }
  return {Start::kOffline, kNoAnswerText};
}

std::optional<StartReport> IdentityRefusal(IdentityError error, const std::filesystem::path& file) {
  const std::string head = "DOA ONLINE cannot start: the identity file " + Utf8(file);
  switch (error) {
    case IdentityError::kNone:
      return std::nullopt;
    case IdentityError::kCannotCreate:
      return StartReport{Start::kRefusedToStart, head + " cannot be created."};
    case IdentityError::kUnreadable:
    case IdentityError::kMalformed:
      break;
  }
  return StartReport{Start::kRefusedToStart, head + " cannot be read. It was not changed."};
}

ClientConfig ConfigFor(const rp::Switch& sw) {
  ClientConfig c;
  c.host = sw.rpo_host;
  c.port = sw.rpo_port;
  c.server_key = sw.rpo_key;
  c.build_id = std::string(kBuildId);
  return c;
}

bool RunsAtPostSetup(rp::Mode mode, bool session_process, bool log_open) {
  return mode == rp::Mode::kOnline && !session_process && log_open;
}

bool Answers(std::optional<Start> start) {
  return start == Start::kOnline || start == Start::kOffline;
}

bool LiftedFor(rp::Mode mode, bool log_open, std::optional<Start> start) {
  if (mode == rp::Mode::kOnline) return log_open && Answers(start);
  return log_open;
}

bool BlocksLobby(std::optional<Start> start) { return start.has_value(); }

std::optional<uint32_t> SigninStateFor(uint32_t user, std::optional<Start> start) {
  if (user != 0 || !Answers(start)) return std::nullopt;
  return start == Start::kOnline ? 2u : 1u;
}

std::optional<uint64_t> XuidFor(uint32_t user, std::optional<Start> start, uint64_t xuid) {
  if (user != 0 || !Answers(start)) return std::nullopt;
  return xuid;
}

std::optional<std::string> NameFor(uint32_t user, std::optional<Start> start, const std::string& name) {
  if (user != 0 || !Answers(start)) return std::nullopt;
  return name;
}

std::string TabLineFor(const TabIn& in) {
  if (!in.start) return {};
  if (*in.start != Start::kOnline) return in.report_text;
  if (in.link == Client::Link::kUp) {
    return "DOA ONLINE test: signed in as " + in.name + " (player " + std::to_string(in.number) + ")";
  }
  if (in.link == Client::Link::kDown && in.last_refuse.code != 0) return kRefusedPrefix + in.last_refuse.text;
  return kNoAnswerText;
}

void TimedText::Show(std::string text, uint64_t now_ms, uint32_t for_ms) {
  text_ = std::move(text);
  until_ms_ = now_ms + for_ms;
}

const std::string& TimedText::Text(uint64_t now_ms) const {
  static const std::string kNone;
  return now_ms < until_ms_ ? text_ : kNone;
}

bool CutLog(const std::filesystem::path& file, uintmax_t keep, std::string* why) {
  namespace fs = std::filesystem;
  std::error_code ec;
  const fs::file_status st = fs::status(file, ec);
  if (st.type() == fs::file_type::not_found) return true;
  if (ec || st.type() != fs::file_type::regular) {
    if (why) *why = "not a file";
    return false;
  }
  const uintmax_t size = fs::file_size(file, ec);
  if (ec) {
    if (why) *why = "its size cannot be read";
    return false;
  }
  if (size <= keep) return true;
  std::string tail;
  {
    std::ifstream in(file, std::ios::binary);
    if (!in) {
      if (why) *why = "cannot be opened";
      return false;
    }
    // the byte before the kept span tells whether the span starts a line
    const uintmax_t from = size - keep - 1;
    in.seekg(std::streamoff(from));
    tail.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    if (in.bad() || tail.size() != keep + 1) {
      if (why) *why = "cannot be read";
      return false;
    }
  }
  // tail[0] is the byte before the span: the first line start in the span is right after the first LF from there
  const size_t lf = tail.find('\n');
  const std::string kept = lf == std::string::npos ? std::string() : tail.substr(lf + 1);
  const fs::path tmp = file.parent_path() / (file.filename().native() + fs::path(".cut.tmp").native());
  {
    std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
    out.write(kept.data(), std::streamsize(kept.size()));
    out.flush();
    if (!out) {
      out.close();
      fs::remove(tmp, ec);
      if (why) *why = "the cut copy cannot be written";
      return false;
    }
  }
  fs::rename(tmp, file, ec);
  if (ec) {
    std::error_code ec2;
    fs::remove(tmp, ec2);
    if (why) *why = "the cut copy cannot replace it";
    return false;
  }
  return true;
}

// ---- the process's start ----

StartReport AtPostSetup(const rp::Switch& sw, const std::filesystem::path& user_data, Log log) {
  Process& p = P();
  const auto say = [&log](const std::string& line) {
    if (log) log(line);
  };
  const std::filesystem::path file = IdentityFile(user_data);
  IdentityError error = IdentityError::kNone;
  Identity id = LoadOrCreateIdentity(file, &error);
  if (const std::optional<StartReport> refused = IdentityRefusal(error, file)) {
    p.report = *refused;
    p.online = false;
    p.number = 0;
    p.xuid = kNeverSignedInXuid;
    p.name.clear();
    say("start: refused: " + refused->text);
    p.start.store(int(Start::kRefusedToStart), std::memory_order_release);
    return p.report;
  }
  if (!p.client) p.client = new Client;
  const SignIn s = p.client->Start(ConfigFor(sw), id, log);
  p.report = ReportFor(s);
  p.name = id.name;
  if (p.report.start == Start::kOnline) {
    p.online = true;
    p.number = s.number;
    p.xuid = s.xuid;
    if (id.number != s.number) {
      Identity saved = id;
      saved.number = s.number;
      if (!SaveIdentity(file, saved)) say("identity: the number " + std::to_string(s.number) + " was not saved");
    }
    say("start: online as " + p.name + " (player " + std::to_string(p.number) + ")");
    // Task 13 (R91), the kOnline branch only: the room carrier, to the server's room side at the address and port of
    // the TCP connection (R89). A carrier that does not start is its own one log line and the start stays kOnline (the
    // sign-in still serves stats and boards; Task 14 refuses room create/join without a running carrier).
    std::array<uint8_t, 4> ip{};
    uint16_t port = 0;
    if (!p.client->server_address(&ip, &port)) {
      say("carrier: not started: no server address");
    } else {
      CarrierConfig c;
      c.first_port = p.carrier_port_for_test ? *p.carrier_port_for_test : sw.rpo_udp_port;
      c.server = np::rules::Endpoint{ip, p.carrier_fail_for_test ? uint16_t(0) : port};
      c.number = s.number;
      // F4: the sign-in count BEFORE the ticket, so a re-sign-in between the two reads shows to Task 14 as a rise (at
      // worst one SetTicket with the ticket already in use, which the carrier ignores)
      p.carrier_signins = p.client->signins();
      c.udp_ticket = p.client->udp_ticket();
      c.allow_private = sw.rpo_allow_private;
      if (!p.carrier) p.carrier = new Carrier;
      p.carrier->Start(c, log);
    }
  } else {
    p.online = false;
    p.number = id.number;
    p.xuid = id.number != 0 ? XuidOf(id.number) : kNeverSignedInXuid;
    say("start: offline: " + p.report.text);
  }
  p.start.store(int(p.report.start), std::memory_order_release);
  return p.report;
}

std::optional<Start> Started() {
  const int s = P().start.load(std::memory_order_acquire);
  if (s < 0) return std::nullopt;
  return Start(s);
}

const StartReport& Report() { return P().report; }

bool Online() { return Started() == Start::kOnline && P().online; }

uint32_t Number() { return Started() ? P().number : 0; }

uint64_t Xuid() { return Started() ? P().xuid : kNeverSignedInXuid; }

const std::string& Name() {
  static const std::string kNone;
  return Started() ? P().name : kNone;
}

const Client* ProcessClient() { return Started() ? P().client : nullptr; }

std::string TabLine() {
  TabIn in;
  in.start = Started();
  if (!in.start) return {};
  const Process& p = P();
  in.report_text = p.report.text;
  in.name = p.name;
  in.number = p.number;
  if (p.client) {
    in.link = p.client->link();
    in.last_refuse = p.client->last_refuse();
  }
  return TabLineFor(in);
}

void NoteSigninUi() {
  if (Started() != Start::kOffline) return;
  P().notices_asked.fetch_add(1, std::memory_order_acq_rel);
}

bool TakeNotice(std::string* text) {
  Process& p = P();
  const uint32_t asked = p.notices_asked.load(std::memory_order_acquire);
  if (p.notices_taken.load(std::memory_order_relaxed) == asked) return false;
  p.notices_taken.store(asked, std::memory_order_relaxed);  // calls made before this tick: one notice
  if (text) *text = p.report.text;
  return true;
}

void SetCarrierPortForTest(uint16_t first_port) { P().carrier_port_for_test = first_port; }

void SetCarrierFailForTest(bool fail) { P().carrier_fail_for_test = fail; }

bool CarrierRunning() { return Started() && P().carrier && P().carrier->Running(); }

uint32_t CarrierSigninsAtStart() { return Started() ? P().carrier_signins : 0; }

void ResetForTest() {
  Process& p = P();
  if (p.carrier) {  // before the client: the carrier's log may share the test's sink
    p.carrier->Stop();
    delete p.carrier;
    p.carrier = nullptr;
  }
  if (p.client) {
    p.client->Stop();
    delete p.client;
    p.client = nullptr;
  }
  p.start.store(-1, std::memory_order_release);
  p.carrier_signins = 0;
  p.report = {};
  p.online = false;
  p.number = 0;
  p.xuid = kNeverSignedInXuid;
  p.name.clear();
  p.notices_asked.store(0);
  p.notices_taken.store(0);
}

}  // namespace doa4::rpo::live
