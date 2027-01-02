// Host test for the DOA ONLINE mode's start (src/retail/rpo_live.h, rpo_live.cpp; plan Task 12, rulings R75-R78,
// PR-12a..i), against the Task 10 fake server (rpo_fake_server.h, 127.0.0.1:0 only). Built and run by
// run_rpo_live_start_test.bat.
//
// Part 1, the process's values BEFORE any start or reset (the production initialisers, #0850).
// Part 2, the pure decisions: paths, ReportFor, IdentityRefusal, ConfigFor, RunsAtPostSetup, Answers, LiftedFor,
// BlocksLobby, the hook answers, TabLineFor, TimedText, CutLog.
// Part 3, AtPostSetup in one temp user folder, in sequence: an online start (the fake's number lands in the identity
// file), then a silent fake (kOffline with the no-answer text within 4.2 s, Xuid() the cached number's), a REFUSE code 2,
// a CHALLENGE signed by another key, the empty built-in host (no connection); a new folder that never signed in; the
// three identity errors (kRefusedToStart with the exact texts, the bytes unchanged, no connection); the notice.
// Part 3b (server limits Task 12): a first sign-in refused with code 3, the retry's room-now WELCOME: the number saved
// into the identity file (with a name typed meanwhile kept), the tab's room-now line and restart offer, the hooks
// offline; the same number (nothing written), a new number, a missing file (never created), a quick stop, a name race.
// Temp folders live under %TEMP%\doa4_rpo_live_start_test_<pid>\ and are removed at the end (only what this test made).

#include "rpo_fake_server.h"

#include "../../src/doa4_mod_signal.h"
#include "../../src/retail/rpo_addr.h"
#include "../../src/retail/rpo_config.h"
#include "../../src/retail/rpo_costume_gate.h"  // Task 21 (R256): a made-up captured table before the starts
#include "../../src/retail/rpo_live.h"

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <thread>
#include <map>
#include <mutex>
#include <string>
#include <system_error>
#include <vector>

#include <process.h>
#include <share.h>  // _SH_DENYNO (R199's second writer)

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

namespace fs = std::filesystem;
namespace live = doa4::rpo::live;
using doa4::rp::Mode;
using doa4::rp::Switch;
using doa4::rpo::Client;
using doa4::rpo::IdentityError;
using doa4::rpo::SignIn;
using live::Start;
using live::StartReport;
using Env = std::map<std::string, std::string>;
using Clock = std::chrono::steady_clock;

static Switch Parsed(const Env& env) {
  return doa4::rp::Parse([&env](const char* name) -> std::string {
    const auto it = env.find(name);
    return it == env.end() ? std::string() : it->second;
  });
}

static std::string Hex(const doa4::rpo::crypto::Key32& k) {
  static const char kHex[] = "0123456789abcdef";
  std::string s;
  for (uint8_t b : k) {
    s += kHex[b >> 4];
    s += kHex[b & 15];
  }
  return s;
}

static std::string ReadAll(const fs::path& p) {
  std::ifstream in(p, std::ios::binary);
  return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

static void WriteAll(const fs::path& p, const std::string& bytes) {
  std::ofstream out(p, std::ios::binary | std::ios::trunc);
  out << bytes;
}

// The fixtures' paths and folders, derived here and never through the code under test (a stub's empty path must not
// throw out of the run, T1.7): <ud>/online/identity is the identity file's place (rpo_live.h IdentityFile).
static fs::path Idf(const fs::path& ud) { return ud / "online" / "identity"; }
static void Mkdirs(const fs::path& p) {
  std::error_code ec;
  fs::create_directories(p, ec);
}
static bool IsEmptyDir(const fs::path& p) {
  std::error_code ec;
  return fs::is_directory(p, ec) && fs::is_empty(p, ec) && !ec;
}

static std::string Utf8(const fs::path& p) {
  const std::u8string u = p.u8string();
  return std::string(u.begin(), u.end());
}

struct Lines {
  std::mutex mu;
  std::vector<std::string> lines;
  doa4::rpo::Log Sink() {
    return [this](const std::string& l) {
      std::lock_guard<std::mutex> lock(mu);
      lines.push_back(l);
    };
  }
  std::vector<std::string> Take() {
    std::lock_guard<std::mutex> lock(mu);
    std::vector<std::string> out;
    out.swap(lines);
    return out;
  }
};

static bool Has(const std::vector<std::string>& lines, const std::string& line) {
  for (const auto& l : lines) {
    if (l == line) return true;
  }
  return false;
}

static bool AnyHolds(const std::vector<std::string>& lines, const std::string& part) {
  for (const auto& l : lines) {
    if (l.find(part) != std::string::npos) return true;
  }
  return false;
}

static long long Ms(Clock::time_point a, Clock::time_point b) {
  return std::chrono::duration_cast<std::chrono::milliseconds>(b - a).count();
}

static bool WaitUntil(const std::function<bool()>& cond, int bound_ms) {
  const Clock::time_point end = Clock::now() + std::chrono::milliseconds(bound_ms);
  while (Clock::now() < end) {
    if (cond()) return true;
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
  }
  return cond();
}

// ---- part 1: before any start or reset ----
static void InitialValues() {
  CHECK(!live::Started().has_value());
  CHECK(!live::Online());
  CHECK(live::Number() == 0);
  CHECK(live::Xuid() == live::kNeverSignedInXuid);
  CHECK(live::Name().empty());
  CHECK(live::ProcessClient() == nullptr);
  CHECK(live::TabLine().empty());
  CHECK(live::LocalCatalogIndex() == nullptr);
  CHECK(!live::AnyRemoteOutfits());
  CHECK(!live::MemberCatalogCopy(1).has_value());
  std::string text = "unchanged";
  live::NoteSigninUi();  // no start: nothing is asked for
  CHECK(!live::TakeNotice(&text) && text == "unchanged");
}

// ---- part 2: the pure decisions ----
static void Pure(const fs::path& root) {
  // the paths (the caller's folder, then online/)
  const fs::path u = root / "pure_ud";
  CHECK(live::IdentityFile(u) == u / "online" / "identity");
  CHECK(live::LogFile(u) == u / "online" / "rpo.log");
  CHECK(std::string(live::kNoAnswerText) ==
        "DOA ONLINE is offline: the server did not answer. Restart the game to try again.");
  {  // R199: OpenSharedLog (rp_log.cpp opens rpo.log and live_calls.log through it): while the game holds the log,
     // a second handle reads it (the run driver's waits); a second writer is refused; "ab" keeps the old bytes and
     // "wb" starts the file anew. Wrong versions: no read sharing (_wfopen_s, the code before R199), write sharing
     // too, one mode for both.
    const fs::path lf = root / "shared_log" / "rpo.log";
    std::error_code ec;
    fs::create_directories(lf.parent_path(), ec);
    {
      std::ofstream old(lf, std::ios::binary | std::ios::trunc);
      old << "old\n";
    }
    const auto read_all = [&lf](bool* opened) {
      std::ifstream in(lf, std::ios::binary);  // MSVC's filebuf opens with _SH_DENYNO, as a reader that shares
      *opened = in.is_open();
      return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    };
    for (const bool append : {true, false}) {
      FILE* w = live::OpenSharedLog(lf, append);
      CHECK(w != nullptr);
      if (!w) continue;
      std::fputs("line one\n", w);
      std::fflush(w);
      bool opened = false;
      const std::string got = read_all(&opened);
      CHECK(opened);  // R199: readable while held
      CHECK(got == (append ? "old\nline one\n" : "line one\n"));
      FILE* w2 = _wfsopen(lf.c_str(), L"ab", _SH_DENYNO);
      CHECK(w2 == nullptr);  // no second writer
      if (w2) std::fclose(w2);
      std::fclose(w);
    }
    CHECK(live::OpenSharedLog(root / "no such folder" / "rpo.log", true) == nullptr);
  }

  {  // ReportFor: the start follows SignIn::Result, never the code (R75, brief "client facts")
    SignIn s;
    s.result = SignIn::Result::kOk;
    s.refuse_text = "ignored";
    CHECK(live::ReportFor(s) == (StartReport{Start::kOnline, ""}));
    s.result = SignIn::Result::kNoAnswer;
    CHECK(live::ReportFor(s) == (StartReport{Start::kOffline, live::kNoAnswerText}));
    s.result = SignIn::Result::kBadServer;  // review L4: its own text, not the no-answer one
    CHECK(live::ReportFor(s) == (StartReport{Start::kOffline, live::kBadServerText}));
    CHECK(live::ReportFor(s).text != live::kNoAnswerText);
    s.result = SignIn::Result::kRefused;
    s.refuse_code = 2;
    s.refuse_text = "NAME TAKEN";
    CHECK(live::ReportFor(s) == (StartReport{Start::kOffline, "DOA ONLINE is offline: NAME TAKEN"}));
    s.refuse_code = 0;  // a REFUSE with code 0 keeps its text
    s.refuse_text = "maintenance";
    CHECK(live::ReportFor(s) == (StartReport{Start::kOffline, "DOA ONLINE is offline: maintenance"}));
  }
  {  // IdentityRefusal (R75): the full path, read text for kUnreadable and kMalformed, create text for kCannotCreate
    const fs::path f = root / "x" / "online" / "identity";
    const std::string read = "DOA ONLINE cannot start: the identity file " + Utf8(f) + " cannot be read. It was not changed.";
    const std::string made = "DOA ONLINE cannot start: the identity file " + Utf8(f) + " cannot be created.";
    CHECK(!live::IdentityRefusal(IdentityError::kNone, f).has_value());
    CHECK(live::IdentityRefusal(IdentityError::kUnreadable, f) == (StartReport{Start::kRefusedToStart, read}));
    CHECK(live::IdentityRefusal(IdentityError::kMalformed, f) == (StartReport{Start::kRefusedToStart, read}));
    CHECK(live::IdentityRefusal(IdentityError::kCannotCreate, f) == (StartReport{Start::kRefusedToStart, made}));
  }
  {  // ConfigFor: the switch's server, the built-in build id, the plan's wait
    Switch sw;
    sw.mode = Mode::kOnline;
    sw.rpo_host = "10.1.2.3";
    sw.rpo_port = 7411;
    sw.rpo_key[0] = 0x5A;
    sw.rpo_key[31] = 0xA5;
    const doa4::rpo::ClientConfig c = live::ConfigFor(sw);
    CHECK(c.host == "10.1.2.3" && c.port == 7411 && c.server_key == sw.rpo_key);
    CHECK(c.build_id == std::string(doa4::rpo::kBuildId) && c.signin_wait_ms == 4000);
  }
  {  // RunsAtPostSetup: kOnline, not a session process, rpo.log open - each one alone is not enough
    CHECK(live::RunsAtPostSetup(Mode::kOnline, false, true));
    CHECK(!live::RunsAtPostSetup(Mode::kOnline, true, true));
    CHECK(!live::RunsAtPostSetup(Mode::kOnline, false, false));
    for (Mode m : {Mode::kOff, Mode::kLog, Mode::kOn}) CHECK(!live::RunsAtPostSetup(m, false, true));
  }
  {  // Answers, LiftedFor, BlocksLobby
    const std::optional<Start> none, on = Start::kOnline, off = Start::kOffline, refused = Start::kRefusedToStart;
    CHECK(live::Answers(on) && live::Answers(off) && !live::Answers(refused) && !live::Answers(none));
    CHECK(live::LiftedFor(Mode::kOnline, true, on) && live::LiftedFor(Mode::kOnline, true, off));
    CHECK(!live::LiftedFor(Mode::kOnline, true, refused) && !live::LiftedFor(Mode::kOnline, true, none));
    CHECK(!live::LiftedFor(Mode::kOnline, false, on));
    CHECK(live::LiftedFor(Mode::kLog, true, none) && live::LiftedFor(Mode::kOn, true, none));  // as before Task 12
    CHECK(live::LiftedFor(Mode::kOn, true, refused));  // the online start never touches the proof's modes
    CHECK(!live::LiftedFor(Mode::kLog, false, none) && !live::LiftedFor(Mode::kOn, false, on));
    CHECK(!live::LiftedFor(Mode::kOff, false, none));
    // release plan Task 3 (DV3, LobbyAllowedAfterRefusedStart): no start blocks the lobby-code lobby any more
    CHECK(!live::BlocksLobby(on) && !live::BlocksLobby(off) && !live::BlocksLobby(refused) && !live::BlocksLobby(none));
    // BindRemappedFor: DOA4_RP=on always remaps; DOA4_RP=online remaps once the start answers; off/log never do.
    CHECK(!live::BindRemappedFor(false, false, none) && !live::BindRemappedFor(false, false, on));
    CHECK(!live::BindRemappedFor(false, true, on));
    CHECK(live::BindRemappedFor(true, false, none) && live::BindRemappedFor(true, false, refused));
    CHECK(live::BindRemappedFor(true, true, on) && live::BindRemappedFor(true, true, off));
    CHECK(!live::BindRemappedFor(true, true, refused) && !live::BindRemappedFor(true, true, none));
  }
  {  // the hooks: user 0 only; 2 online, 1 offline; nothing from a start that does not answer
    const std::optional<Start> none, on = Start::kOnline, off = Start::kOffline, refused = Start::kRefusedToStart;
    CHECK(live::SigninStateFor(0, on) == std::optional<uint32_t>(2u));
    CHECK(live::SigninStateFor(0, off) == std::optional<uint32_t>(1u));
    CHECK(!live::SigninStateFor(0, refused) && !live::SigninStateFor(0, none));
    CHECK(!live::SigninStateFor(1, on) && !live::SigninStateFor(3, off) && !live::SigninStateFor(0xFF, on));
    CHECK(live::XuidFor(0, off, 0x0009000000000042ull) == std::optional<uint64_t>(0x0009000000000042ull));
    CHECK(!live::XuidFor(1, on, 5) && !live::XuidFor(0, refused, 5) && !live::XuidFor(0, none, 5));
    CHECK(live::NameFor(0, on, "KASUMI") == std::optional<std::string>("KASUMI"));
    CHECK(!live::NameFor(2, on, "KASUMI") && !live::NameFor(0, refused, "KASUMI"));
  }
  {  // TabLineFor (rule 6)
    live::TabIn in;
    CHECK(live::TabLineFor(in).empty());  // no start: the tab as before
    in.start = Start::kRefusedToStart;
    in.report_text = "DOA ONLINE cannot start: x";
    CHECK(live::TabLineFor(in) == "DOA ONLINE cannot start: x");
    in.start = Start::kOffline;
    in.report_text = "DOA ONLINE is offline: maintenance";
    in.last_refuse = {0, "maintenance"};  // an offline start keeps its report text whatever the client holds
    CHECK(live::TabLineFor(in) == "DOA ONLINE is offline: maintenance");
    in.start = Start::kOnline;
    in.report_text.clear();
    in.name = "KASUMI";
    in.number = 66051;  // REL-U5: the number is not drawn (the line is the user's exact words)
    in.last_refuse = {};
    in.link = Client::Link::kUp;
    CHECK(live::TabLineFor(in) == "DOA ONLINE: signed in as KASUMI");
    in.last_refuse = {2, "NAME TAKEN"};  // up wins over a refusal text the client still holds
    CHECK(live::TabLineFor(in) == "DOA ONLINE: signed in as KASUMI");
    in.link = Client::Link::kDown;
    CHECK(live::TabLineFor(in) == "DOA ONLINE is offline: NAME TAKEN");
    in.last_refuse = {0, "kept text"};  // code 0: no refusal
    CHECK(live::TabLineFor(in) == live::kNoAnswerText);
    in.last_refuse = {};
    CHECK(live::TabLineFor(in) == live::kNoAnswerText);
    in.link = Client::Link::kReplaced;  // review L4: its own text, a refusal the client still holds or not
    in.last_refuse = {2, "NAME TAKEN"};
    CHECK(live::TabLineFor(in) == live::kReplacedText);  // only kDown shows the refusal
    in.last_refuse = {};
    CHECK(live::TabLineFor(in) == live::kReplacedText);
    CHECK(live::TabLineFor(in) != live::kNoAnswerText);
  }
  {  // server limits Task 12 (design 5.4b; texts approved by the user, U4): the room-now line and the button's label,
     // pinned; TabLineFor shows the line only for an offline start whose client got a room-now WELCOME
    CHECK(std::string(live::kRoomNowText) == "DOA ONLINE has room for you now. Restart the game to play online.");
    CHECK(std::string(live::kRestartNowLabel) == "Restart now");
    live::TabIn in;
    in.start = Start::kOffline;
    in.report_text = "DOA ONLINE is offline: Too many new players right now. Try again later.";
    in.room_now = true;
    CHECK(live::TabLineFor(in) == live::kRoomNowText);
    in.room_now = false;
    CHECK(live::TabLineFor(in) == "DOA ONLINE is offline: Too many new players right now. Try again later.");
    in = {};
    in.start = Start::kOnline;  // an online start keeps its lines whatever room_now holds
    in.link = Client::Link::kUp;
    in.name = "KASUMI";
    in.room_now = true;
    CHECK(live::TabLineFor(in) == "DOA ONLINE: signed in as KASUMI");
    in.link = Client::Link::kDown;
    in.last_refuse = {2, "NAME TAKEN"};
    CHECK(live::TabLineFor(in) == "DOA ONLINE is offline: NAME TAKEN");
    in = {};
    in.start = Start::kRefusedToStart;
    in.report_text = "DOA ONLINE cannot start: x";
    in.room_now = true;
    CHECK(live::TabLineFor(in) == "DOA ONLINE cannot start: x");
    in = {};
    in.room_now = true;  // no start: no line
    CHECK(live::TabLineFor(in).empty());
  }
  {  // server limits Task 14 (ruling SL-T14f): an offline start whose client then got a permanent REFUSE (codes 1, 2, 4,
     // 5: rpo_client.h PermanentRefuseCode) shows that refusal's text; any other code keeps the start's report text
    live::TabIn in;
    in.start = Start::kOffline;
    in.report_text = "R";
    for (uint8_t code : {uint8_t(1), uint8_t(2), uint8_t(4), uint8_t(5)}) {
      in.last_refuse = {code, "N"};
      CHECK(live::TabLineFor(in) == std::string(live::kRefusedPrefix) + "N");
    }
    for (uint8_t code : {uint8_t(3), uint8_t(0), uint8_t(6), uint8_t(255)}) {
      in.last_refuse = {code, "N"};
      CHECK(live::TabLineFor(in) == "R");
    }
    in = {};
    in.start = Start::kOnline;  // an online start: unchanged, up wins
    in.link = Client::Link::kUp;
    in.name = "KASUMI";
    in.last_refuse = {2, "N"};
    CHECK(live::TabLineFor(in) == "DOA ONLINE: signed in as KASUMI");
    in = {};
    in.start = Start::kOffline;
    in.report_text = "R";
    in.room_now = true;
    in.last_refuse = {0, ""};  // unchanged: the room-now line
    CHECK(live::TabLineFor(in) == live::kRoomNowText);
    in.last_refuse = {2, "N"};  // the room-now line wins over a permanent refusal
    CHECK(live::TabLineFor(in) == live::kRoomNowText);
  }
  {  // server limits Task 12: RestartOfferShown, only an offline start with room_now
    live::TabIn in;
    in.start = Start::kOffline;
    in.room_now = true;
    CHECK(live::RestartOfferShown(in));
    in.room_now = false;
    CHECK(!live::RestartOfferShown(in));
    in.room_now = true;
    in.start = Start::kOnline;
    CHECK(!live::RestartOfferShown(in));
    in.start = Start::kRefusedToStart;
    CHECK(!live::RestartOfferShown(in));
    in.start.reset();
    CHECK(!live::RestartOfferShown(in));
  }
  {  // review L4: the two texts, pinned; distinct from each other and from the no-answer text; plain printable ASCII
     // and no longer than kNoAnswerText (80 bytes), the text they stand beside on the tab and in the notice
    CHECK(std::string(live::kBadServerText) ==
          "DOA ONLINE is offline: wrong server key or version. Check the game's version.");
    CHECK(std::string(live::kReplacedText) == "DOA ONLINE is offline: you signed in on another copy of the game.");
    const std::string none = live::kNoAnswerText;
    CHECK(none.size() == 80);
    for (const std::string t : {std::string(live::kBadServerText), std::string(live::kReplacedText)}) {
      bool ascii = !t.empty();
      for (const char ch : t) ascii = ascii && ch >= 0x20 && ch <= 0x7E;
      CHECK(ascii && t.size() <= none.size() && t != none && t.rfind(live::kRefusedPrefix, 0) == 0);
    }
    CHECK(std::string(live::kBadServerText) != live::kReplacedText);
  }
  {  // TimedText: shown from Show's time for for_ms, the last millisecond included, the next one not
    live::TimedText t;
    CHECK(t.Text(0).empty() && !t.Up(0));
    t.Show("hello", 1000, 8000);
    CHECK(t.Text(1000) == "hello" && t.Text(8999) == "hello" && t.Up(8999));
    CHECK(t.Text(9000).empty() && !t.Up(9000));
    t.Show("again", 20000, live::kNoticeMs);
    CHECK(t.Text(27999) == "again" && t.Text(28000).empty());
    CHECK(live::kNoticeMs == 8000);
  }
  {  // CutLog
    const fs::path dir = root / "cut";
    Mkdirs(dir);
    std::string why;
    CHECK(live::CutLog(dir / "missing.log", 100, &why) && !fs::exists(dir / "missing.log"));
    // a file of exactly `keep` bytes is left as it is; one byte more is cut at a line start
    const std::string exact(99, 'a');
    WriteAll(dir / "exact.log", exact + "\n");
    CHECK(live::CutLog(dir / "exact.log", 100, &why) && ReadAll(dir / "exact.log") == exact + "\n");
    // lines of 10 bytes ("line NNNN" + LF; line k starts at byte 10(k-1)); 30 lines = 300 bytes, keep 95: the last 95
    // bytes start at byte 205, inside line 21 (200-209), so the first whole line inside them is line 22 at byte 210:
    // lines 22 to 30 (90 bytes) remain. A cut that keeps the raw last 95 bytes would start "0021\n"; one that keeps
    // from the line holding byte 205 would start at byte 200 (100 bytes > keep)
    std::string body;
    for (int i = 1; i <= 30; ++i) {
      char l[16];
      std::snprintf(l, sizeof l, "line %04d\n", i);
      body += l;
    }
    CHECK(body.size() == 300);
    WriteAll(dir / "a.log", body);
    CHECK(live::CutLog(dir / "a.log", 95, &why));
    const std::string cut = ReadAll(dir / "a.log");
    CHECK(cut == body.substr(210) && cut.rfind("line 0022\n", 0) == 0 && cut.size() == 90);
    // keep 1 MB as the game does: 1.5 MB of lines becomes at most 1 MB, whole lines, ending with the old tail
    std::string big;
    for (int i = 0; big.size() < 1536 * 1024; ++i) big += "rpo line " + std::to_string(i) + " xxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
    WriteAll(dir / "big.log", big);
    CHECK(live::CutLog(dir / "big.log", live::kLogKeepBytes, &why));
    const std::string kept = ReadAll(dir / "big.log");
    CHECK(kept.size() <= live::kLogKeepBytes && kept.size() > live::kLogKeepBytes - 64);
    CHECK(big.size() >= kept.size() && big.compare(big.size() - kept.size(), kept.size(), kept) == 0);
    CHECK(kept.size() < big.size() && big[big.size() - kept.size() - 1] == '\n' && kept.rfind("rpo line ", 0) == 0);
    // a log with no line break inside the kept bytes: nothing of it is a whole line, so nothing is kept
    WriteAll(dir / "one.log", std::string(300, 'z'));
    CHECK(live::CutLog(dir / "one.log", 100, &why) && ReadAll(dir / "one.log").empty());
    // a folder in the file's place: false with a reason, the folder untouched
    Mkdirs(dir / "folder.log");
    why.clear();
    CHECK(!live::CutLog(dir / "folder.log", 100, &why) && !why.empty() && fs::is_directory(dir / "folder.log"));
    // no temp file is left behind
    size_t n = 0;
    for (const auto& e : fs::directory_iterator(dir)) n += e.path().filename().string().find(".tmp") != std::string::npos;
    CHECK(n == 0);
  }
}

// ---- part 3: AtPostSetup ----
static Env OnlineEnv(uint16_t port, const doa4::rpo::crypto::Key32& key) {
  return {{"DOA4_RP", "online"},
          {"DOA4_RPO_SERVER", "127.0.0.1:" + std::to_string(port)},
          {"DOA4_RPO_KEY", Hex(key)}};
}

static void Starts(const fs::path& root) {
  using doa4::rpo::fake::FakeServer;
  const fs::path ud = root / "ud1";
  const fs::path idf = Idf(ud);
  Lines log;
  std::string notice;

  {  // an online start: the fake's number, written into the identity file
    FakeServer::Options o;
    o.number = 0x010203;
    FakeServer fake(o);
    CHECK(fake.Start());
    const Switch sw = Parsed(OnlineEnv(fake.port(), fake.server_public()));
    CHECK(sw.mode == Mode::kOnline && sw.problem.empty());
    const StartReport r = live::AtPostSetup(sw, ud, log.Sink());
    const std::vector<std::string> lines = log.Take();
    CHECK(r == (StartReport{Start::kOnline, ""}));
    CHECK(live::Started() == std::optional<Start>(Start::kOnline) && live::Report() == r);
    CHECK(live::Online() && live::Number() == 0x010203u && live::Xuid() == 0x0009000000010203ull);
    doa4::rpo::IdentityError e = IdentityError::kUnreadable;
    const doa4::rpo::Identity id = doa4::rpo::LoadOrCreateIdentity(idf, &e);
    CHECK(e == IdentityError::kNone && id.number == 0x010203u && !id.name.empty() && live::Name() == id.name);
    CHECK(ReadAll(idf).find("number=66051\n") != std::string::npos);
    CHECK(Has(lines, "start: online as " + id.name + " (player 66051)"));
    CHECK(!AnyHolds(lines, "127.0.0.1") && !AnyHolds(lines, std::to_string(fake.port())));  // no address in a line
    // Task 13 (R91): the online start started the carrier: HELLO0 with the WELCOME's number reaches the fake's UDP side
    // (the TCP connection's address and port, R89), and the hello completes under the WELCOME's ticket (the fake checks
    // the HELLO1 mac and answers PING only after its HELLO_OK)
    CHECK(Has(lines, "carrier: started (player 66051)"));
    CHECK(WaitUntil([&] { return fake.udp_count(doa4::rpo::wire::kKindHello0) >= 1; }, 500));
    {
      const auto got = fake.udp_received();
      const auto h0 = got.empty() ? std::nullopt : doa4::rpo::wire::DecodeHello0(got.front());
      CHECK(h0 && h0->number == 0x010203u);
    }
    CHECK(WaitUntil([&] { return fake.udp_count(doa4::rpo::wire::kKindPing) >= 1; }, 500));
    // F4: the sign-in count the carrier's ticket belongs to (read before the ticket) is the client's at start
    CHECK(live::CarrierRunning());
    CHECK(live::CarrierPublicPort() == 0);  // 127.0.0.1 loopback server: never asks the router to map a test port
    CHECK(live::ProcessClient() && live::CarrierSigninsAtStart() == live::ProcessClient()->signins() &&
          live::CarrierSigninsAtStart() == 1u);
    CHECK(live::ProcessClient() && live::ProcessClient()->link() == Client::Link::kUp);
    CHECK(live::TabLine() == "DOA ONLINE: signed in as " + id.name);
    CHECK(fake.welcomes() == 1);
    live::NoteSigninUi();  // an online start asks for no notice
    CHECK(!live::TakeNotice(&notice));
    // review L4: REPLACED (this player signed in on another copy): the tab shows the replaced text
    fake.Replace();
    CHECK(WaitUntil([&] { return live::ProcessClient()->link() == Client::Link::kReplaced; }, 1000));
    CHECK(live::TabLine() == live::kReplacedText);
    live::ResetForTest();
    CHECK(!live::Started() && !live::Online() && live::ProcessClient() == nullptr);
  }
  {  // F7(d): a carrier that does not start (the seam gives it server port 0): its one log line, the start stays
     // kOnline, no carrier runs, nothing reaches the fake's UDP side
    FakeServer::Options o;
    o.number = 0x010203;
    FakeServer fake(o);
    CHECK(fake.Start());
    log.Take();  // lines the earlier start's carrier logged after that block took its lines (its I/O thread)
    live::SetCarrierFailForTest(true);
    const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink());
    live::SetCarrierFailForTest(false);
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    const std::vector<std::string> lines = log.Take();
    int carrier_lines = 0;
    for (const auto& l : lines) carrier_lines += l.rfind("carrier:", 0) == 0 ? 1 : 0;
    if (carrier_lines != 1)
      for (const auto& l : lines) std::printf("  failed-carrier start line: %s\n", l.c_str());
    CHECK(r == (StartReport{Start::kOnline, ""}) && live::Online());
    CHECK(carrier_lines == 1 && AnyHolds(lines, "carrier: not started"));
    CHECK(!live::CarrierRunning());
    CHECK(fake.udp_received().empty());
    live::ResetForTest();
  }
  const std::string id_bytes = ReadAll(idf);
  {  // a silent fake: offline with the no-answer text within 4.2 s; Xuid() is the cached number's; the file unchanged
    FakeServer::Options o;
    o.silent_after_hello = true;
    FakeServer fake(o);
    CHECK(fake.Start());
    const Switch sw = Parsed(OnlineEnv(fake.port(), fake.server_public()));
    const Clock::time_point t0 = Clock::now();
    const StartReport r = live::AtPostSetup(sw, ud, log.Sink());
    const long long took = Ms(t0, Clock::now());
    const std::vector<std::string> lines = log.Take();
    std::printf("  silent fake: the start took %lld ms\n", took);
    CHECK(r == (StartReport{Start::kOffline, live::kNoAnswerText}));
    CHECK(took <= 4200 && took >= 3500);  // the bounded wait, and it was the wait that ended it
    CHECK(fake.connections() == 1 && fake.count_type(doa4::rpo::wire::kTypeHello) == 1);
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    CHECK(fake.udp_received().empty());  // Task 13: an offline start starts no carrier, sends no HELLO
    CHECK(!live::CarrierRunning() && live::CarrierSigninsAtStart() == 0);
    CHECK(!live::Online() && live::Number() == 0x010203u && live::Xuid() == 0x0009000000010203ull);
    CHECK(ReadAll(idf) == id_bytes);
    CHECK(Has(lines, std::string("start: offline: ") + live::kNoAnswerText));
    CHECK(live::TabLine() == live::kNoAnswerText);
    CHECK(live::SigninStateFor(0, live::Started()) == std::optional<uint32_t>(1u));
    // the notice: once per sign-in UI call of an offline start
    CHECK(!live::TakeNotice(&notice));
    live::NoteSigninUi();
    CHECK(live::TakeNotice(&notice) && notice == live::kNoAnswerText);
    CHECK(!live::TakeNotice(&notice));
    live::NoteSigninUi();
    live::NoteSigninUi();
    CHECK(live::TakeNotice(&notice) && !live::TakeNotice(&notice));  // two calls before a tick: one notice
    live::ResetForTest();
  }
  {  // REFUSE code 2 at the first sign-in: offline with the refused text
    FakeServer::Options o;
    o.refuse_signin_code = 2;
    o.refuse_text = "NAME TAKEN";
    FakeServer fake(o);
    CHECK(fake.Start());
    const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink());
    const std::vector<std::string> lines = log.Take();
    CHECK(r == (StartReport{Start::kOffline, "DOA ONLINE is offline: NAME TAKEN"}));
    CHECK(!live::Online() && live::Number() == 0x010203u && ReadAll(idf) == id_bytes);
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    CHECK(fake.udp_received().empty());  // Task 13: a refused sign-in starts no carrier
    CHECK(Has(lines, "start: offline: DOA ONLINE is offline: NAME TAKEN"));
    CHECK(live::TabLine() == "DOA ONLINE is offline: NAME TAKEN");
    live::ResetForTest();
  }
  {  // a CHALLENGE signed by another key (kBadServer): the bad-server text (review L4), on the tab too
    FakeServer::Options o;
    o.challenge_other_key = true;
    FakeServer fake(o);
    CHECK(fake.Start());
    const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink());
    log.Take();
    CHECK(r == (StartReport{Start::kOffline, live::kBadServerText}) && fake.welcomes() == 0);
    CHECK(live::TabLine() == live::kBadServerText);
    live::ResetForTest();
  }
  {  // the built-in host (empty in this milestone): offline at once, no connection, no client thread
    const Clock::time_point t0 = Clock::now();
    const StartReport r = live::AtPostSetup(Parsed({{"DOA4_RP", "online"}}), ud, log.Sink());
    const long long took = Ms(t0, Clock::now());
    log.Take();
    CHECK(r == (StartReport{Start::kOffline, live::kNoAnswerText}) && took < 1000);
    CHECK(live::ProcessClient() && !live::ProcessClient()->ThreadRunning());
    CHECK(live::Xuid() == 0x0009000000010203ull);
    live::ResetForTest();
  }
  {  // a folder whose identity never signed in: Number() 0, Xuid() the proof's copy-1 value; the file is created
    const fs::path ud2 = root / "ud2";
    const StartReport r = live::AtPostSetup(Parsed({{"DOA4_RP", "online"}}), ud2, log.Sink());
    log.Take();
    CHECK(r.start == Start::kOffline && live::Number() == 0 && live::Xuid() == live::kNeverSignedInXuid);
    CHECK(live::Xuid() == 0x0009000000000001ull);
    CHECK(fs::is_regular_file(Idf(ud2)) && live::Name().rfind("PLAYER", 0) == 0);
    live::ResetForTest();
  }
  // the identity errors: kRefusedToStart, the exact text with the full path, nothing changed, no connection
  FakeServer::Options o;
  FakeServer fake(o);
  CHECK(fake.Start());
  const Switch sw = Parsed(OnlineEnv(fake.port(), fake.server_public()));
  const auto refused = [&](const fs::path& ud_x, const std::string& text) {
    const StartReport r = live::AtPostSetup(sw, ud_x, log.Sink());
    const std::vector<std::string> lines = log.Take();
    bool ok = r == (StartReport{Start::kRefusedToStart, text});
    ok = ok && live::Started() == std::optional<Start>(Start::kRefusedToStart) && !live::Online();
    ok = ok && live::Name().empty() && live::TabLine() == text && Has(lines, "start: refused: " + text);
    ok = ok && !live::Answers(live::Started()) && !live::LiftedFor(Mode::kOnline, true, live::Started());
    ok = ok && !live::BlocksLobby(live::Started()) && !live::SigninStateFor(0, live::Started());  // release Task 3 (DV3)
    std::string n;
    live::NoteSigninUi();
    ok = ok && !live::TakeNotice(&n);
    live::ResetForTest();
    return ok;
  };
  {  // kUnreadable: a FOLDER named identity (PR-9c)
    const fs::path ud3 = root / "ud3";
    Mkdirs(Idf(ud3));
    const std::string text =
        "DOA ONLINE cannot start: the identity file " + Utf8(Idf(ud3)) + " cannot be read. It was not changed.";
    CHECK(refused(ud3, text));
    CHECK(IsEmptyDir(Idf(ud3)));
  }
  {  // kMalformed: bytes the writer never produces (#0817), left byte for byte
    const fs::path ud4 = root / "ud4";
    Mkdirs(ud4 / "online");
    const std::string junk = "v=1\r\nseed=zz\r\n# not an identity\r\n";
    WriteAll(Idf(ud4), junk);
    const std::string text =
        "DOA ONLINE cannot start: the identity file " + Utf8(Idf(ud4)) + " cannot be read. It was not changed.";
    CHECK(refused(ud4, text));
    CHECK(ReadAll(Idf(ud4)) == junk);
  }
  {  // kCannotCreate: a FILE named online where the folder must go
    const fs::path ud5 = root / "ud5";
    Mkdirs(ud5);
    WriteAll(ud5 / "online", "a file");
    const std::string text = "DOA ONLINE cannot start: the identity file " + Utf8(Idf(ud5)) + " cannot be created.";
    CHECK(refused(ud5, text));
    CHECK(fs::is_regular_file(ud5 / "online") && ReadAll(ud5 / "online") == "a file");
  }
  CHECK(fake.connections() == 0);  // no identity: no sign-in
  fake.Stop();
}

// Task 21 (R256): a made-up captured costume table (25 entries of 6, never game bytes), so the starts above run as
// before; the gate's state is not reset by live::ResetForTest.
static void SetMadeUpRetailMax() {
  std::array<uint8_t, 25> table{};
  table.fill(6);
  doa4::rpo::gate::SetRetailMax(doa4::rpo::gate::CaptureRetailMax(table));
}

// Task 21 (R256): with no captured table, AtPostSetup is kOffline with the exact text, the fake sees no connection, no
// client and no carrier exist and the identity file is not made; with the table set again, the same switch and the
// same fake give an online start (the control: the refusal is the capture's, not the fake's).
static void NoTables(const fs::path& root) {
  using doa4::rpo::fake::FakeServer;
  FakeServer::Options o;
  o.number = 0x010203;
  FakeServer fake(o);
  CHECK(fake.Start());
  const fs::path ud = root / "ud_no_tables";
  Lines log;
  live::ResetForTest();
  doa4::rpo::gate::SetRetailMax(std::nullopt);
  CHECK(!doa4::rpo::gate::RetailMaxCaptured());
  const Switch sw = Parsed(OnlineEnv(fake.port(), fake.server_public()));
  const StartReport r = live::AtPostSetup(sw, ud, log.Sink());
  const std::string text = "DOA ONLINE is offline: costume tables could not be read.";
  CHECK(r == (StartReport{Start::kOffline, text}));
  CHECK(live::Started() == std::optional<Start>(Start::kOffline) && !live::Online() && live::Report() == r);
  CHECK(live::ProcessClient() == nullptr && !live::CarrierRunning() && live::CarrierPublicPort() == 0);
  CHECK(live::Number() == 0 && live::Xuid() == live::kNeverSignedInXuid && live::Name().empty());
  CHECK(live::TabLine() == text);
  CHECK(Has(log.Take(), "start: offline: " + text));
  CHECK(!fs::exists(Idf(ud)));  // the identity was not read or made
  std::this_thread::sleep_for(std::chrono::milliseconds(150));
  CHECK(fake.connections() == 0 && fake.udp_received().empty());
  live::ResetForTest();
  SetMadeUpRetailMax();  // the control
  CHECK(live::AtPostSetup(sw, ud, log.Sink()) == (StartReport{Start::kOnline, ""}));
  CHECK(WaitUntil([&] { return fake.connections() == 1; }, 500));
  live::ResetForTest();
  fake.Stop();
}

// ---- part 3b: server limits Task 12 (design 5.4b; rulings SL-T12c, f): a first sign-in refused with code 3, the
// client's retry, and the room-now WELCOME. The fake refuses with code 3 until the test opens the gate
// (set_refuse_first(0, 0)); the client retries every 10 ms (SetReconnectForTest). room_now() has a value before the
// callback runs and the client's thread ends after it returns (rpo_client.h), so a check of the callback's effect waits
// for both (RoomNowDone).
static bool RoomNowDone() {
  const Client* c = live::ProcessClient();
  return c && c->room_now().has_value() && !c->ThreadRunning();
}

// The identity file's name line ("\nname=...\n"), or "" when it has none.
static std::string NameLine(const std::string& file) {
  const size_t at = file.find("\nname=");
  if (at == std::string::npos) return {};
  const size_t end = file.find('\n', at + 1);
  return end == std::string::npos ? std::string() : file.substr(at, end + 1 - at);
}

static void RoomNow(const fs::path& root) {
  using doa4::rpo::fake::FakeServer;
  const std::string too_many = "Too many new players right now. Try again later.";
  const std::string off_text = "DOA ONLINE is offline: " + too_many;
  const auto options = [&](uint32_t number) {
    FakeServer::Options o;
    o.number = number;
    o.refuse_text = too_many;
    return o;
  };
  const std::array<uint32_t, 4> fast = {10, 10, 10, 10};
  const fs::path ud1 = root / "ud_rn1";
  const fs::path idf1 = Idf(ud1);

  {  // RoomNowSavesNumber + RoomNowKeepsTypedName: a folder that never signed in (number 0); a name typed between the
     // start and the WELCOME is kept beside the saved number (one mutex); the hooks stay offline
    Lines log;
    FakeServer fake(options(0x010204));
    fake.set_refuse_first(1000000, 3);
    CHECK(fake.Start());
    live::SetReconnectForTest(fast);
    const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud1, log.Sink());
    const std::string start_name = live::Name();  // the start's (generated) name: Name() keeps it for the process
    CHECK(r == (StartReport{Start::kOffline, off_text}));
    CHECK(WaitUntil([&] { return fake.connections() >= 3; }, 2000));  // the retry runs
    CHECK(live::TabLine() == r.text);
    CHECK(!live::RestartOffer());
    CHECK(live::ProcessClient() && !live::ProcessClient()->room_now());
    CHECK(ReadAll(idf1).find("\nnumber=0\n") != std::string::npos);
    CHECK(live::SetPendingName("Dw Test 1") == live::NameSet::kSaved);
    fake.set_refuse_first(0, 0);  // the gate: the next retry gets a WELCOME with 66052
    CHECK(WaitUntil(RoomNowDone, 2000));
    const std::vector<std::string> lines = log.Take();
    const std::string file = ReadAll(idf1);
    CHECK(file.find("\nname=Dw Test 1\n") != std::string::npos);
    CHECK(file.find("\nnumber=66052\n") != std::string::npos);
    CHECK(Has(lines, "identity: the number 66052 was saved"));
    CHECK(Has(lines, "rpo client: room for you now (player 66052): restart to play online"));  // Client::Say's prefix
    CHECK(live::Started() == std::optional<Start>(Start::kOffline) && live::Report() == r);
    CHECK(!live::Online());
    CHECK(live::Number() == 0);
    CHECK(live::Xuid() == live::kNeverSignedInXuid);
    CHECK(live::Name() == start_name && start_name != "Dw Test 1");  // the file's new name is not the hooks' name
    CHECK(live::TabLine() == live::kRoomNowText);
    CHECK(live::RestartOffer());
    CHECK(live::PendingName() == "Dw Test 1");
    CHECK(!live::CarrierRunning());
    CHECK(fake.udp_received().empty());
    live::ResetForTest();
    CHECK(!live::RestartOffer());
    CHECK(live::TabLine().empty());
  }
  {  // RoomNowSameNumber: the file already holds 66052: nothing written, no identity line; the start's own number
    Lines log;
    FakeServer fake(options(0x010204));
    fake.set_refuse_first(1000000, 3);
    CHECK(fake.Start());
    const std::string before = ReadAll(idf1);
    live::SetReconnectForTest(fast);
    const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud1, log.Sink());
    CHECK(r == (StartReport{Start::kOffline, off_text}));
    CHECK(WaitUntil([&] { return fake.connections() >= 3; }, 2000));
    fake.set_refuse_first(0, 0);
    CHECK(WaitUntil(RoomNowDone, 2000));
    const std::vector<std::string> lines = log.Take();
    CHECK(!before.empty() && ReadAll(idf1) == before);
    CHECK(!AnyHolds(lines, "identity: the number"));
    CHECK(live::TabLine() == live::kRoomNowText);
    CHECK(live::Number() == 66052u);
    live::ResetForTest();
  }
  {  // RoomNowNewNumber: the file holds 66052, the WELCOME brings 66053: saved (a number that differs, not only 0)
    Lines log;
    FakeServer fake(options(0x010205));
    fake.set_refuse_first(1000000, 3);
    CHECK(fake.Start());
    const std::string before = ReadAll(idf1);
    live::SetReconnectForTest(fast);
    const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud1, log.Sink());
    CHECK(r == (StartReport{Start::kOffline, off_text}));
    CHECK(WaitUntil([&] { return fake.connections() >= 3; }, 2000));
    fake.set_refuse_first(0, 0);
    CHECK(WaitUntil(RoomNowDone, 2000));
    const std::vector<std::string> lines = log.Take();
    const std::string file = ReadAll(idf1);
    CHECK(file.find("\nnumber=66053\n") != std::string::npos);
    CHECK(!NameLine(before).empty() && NameLine(file) == NameLine(before));
    CHECK(Has(lines, "identity: the number 66053 was saved"));
    CHECK(live::Number() == 66052u);  // the hooks keep the start's number
    live::ResetForTest();
  }
  {  // RoomNowMissingFile: the identity file removed before the WELCOME: never created, "was not saved", the offer
     // stands (ruling SL-T12h)
    Lines log;
    const fs::path ud = root / "ud_rn2";
    const fs::path idf = Idf(ud);
    FakeServer fake(options(0x010204));
    fake.set_refuse_first(1000000, 3);
    CHECK(fake.Start());
    live::SetReconnectForTest(fast);
    const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink());
    CHECK(r == (StartReport{Start::kOffline, off_text}));
    CHECK(WaitUntil([&] { return fake.connections() >= 3; }, 2000));
    std::error_code ec;
    CHECK(fs::remove(idf, ec));
    fake.set_refuse_first(0, 0);
    CHECK(WaitUntil(RoomNowDone, 2000));
    const std::vector<std::string> lines = log.Take();
    CHECK(!fs::exists(idf));
    CHECK(Has(lines, "identity: the number 66052 was not saved"));
    CHECK(live::TabLine() == live::kRoomNowText);
    live::ResetForTest();
  }
  {  // RoomNowStopQuick: the gate never opens; the reset (the client's Stop) ends the retry at once, nothing saved
    Lines log;
    const fs::path ud = root / "ud_rn3";
    const fs::path idf = Idf(ud);
    FakeServer fake(options(0x010204));
    fake.set_refuse_first(1000000, 3);
    CHECK(fake.Start());
    live::SetReconnectForTest(fast);
    const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink());
    const std::string after_start = ReadAll(idf);
    CHECK(r == (StartReport{Start::kOffline, off_text}));
    CHECK(WaitUntil([&] { return fake.connections() >= 3; }, 2000));
    CHECK(!live::RestartOffer());
    CHECK(live::TabLine() == r.text);
    const Clock::time_point t0 = Clock::now();
    live::ResetForTest();
    const long long took = Ms(t0, Clock::now());
    std::printf("  room-now stop: the reset took %lld ms\n", took);
    CHECK(took < 1500);
    CHECK(!after_start.empty() && ReadAll(idf) == after_start);
    CHECK(!AnyHolds(log.Take(), "identity: the number"));
  }
  {  // RoomNowNameRace: names saved while the WELCOME arrives: the file ends with the number and the last saved name
     // (a guard only: a lock-free callback may or may not lose a name here; ruling SL-T12f (7))
    Lines log;
    const fs::path ud = root / "ud_rn4";
    const fs::path idf = Idf(ud);
    FakeServer fake(options(0x010204));
    fake.set_refuse_first(1000000, 3);
    CHECK(fake.Start());
    live::SetReconnectForTest(fast);
    const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink());
    CHECK(r == (StartReport{Start::kOffline, off_text}));
    CHECK(WaitUntil([&] { return fake.connections() >= 3; }, 2000));
    fake.set_refuse_first(0, 0);
    const Clock::time_point end = Clock::now() + std::chrono::milliseconds(2000);
    bool all_saved = true;
    int saves = 0;
    bool done = false;  // the loop ended because the room-now ended (false: it hit its 2000 ms cap)
    while (!(done = RoomNowDone()) && Clock::now() < end) {
      all_saved = all_saved && live::SetPendingName(saves % 2 ? "Dw Race 1" : "Dw Race 2") == live::NameSet::kSaved;
      ++saves;
      // outside name_mu: lets the callback, waiting on it, take the lock inside the loop (a yield was not enough: 1
      // run in 12 still hit the cap, fix round 1)
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    const bool in_by_end = live::ProcessClient() && live::ProcessClient()->room_now().has_value();
    std::printf("  room-now race: %d name saves; room_now %s at the loop's end; loop cap %s\n", saves,
                in_by_end ? "in" : "not in", done ? "not hit" : "HIT");
    // the test loop can starve the callback of name_mu (std::mutex is not fair); it gets the lock once the loop yields
    // or stops
    CHECK(WaitUntil(RoomNowDone, 5000));
    CHECK(all_saved);
    const std::string file = ReadAll(idf);
    CHECK(file.find("\nnumber=66052\n") != std::string::npos);
    CHECK(file.find("\nname=" + live::PendingName() + "\n") != std::string::npos);
    live::ResetForTest();
  }
  {  // RoomNowPermanentRefuse (server limits Task 14, ruling SL-T14f): the retry of a code-3 start gets a permanent
     // REFUSE (code 2) with another text: the retry stops for good and the tab shows that refusal, not "try again later"
    Lines log;
    const fs::path ud = root / "ud_rn5";
    FakeServer::Options o;
    o.number = 0x010204;
    o.refuse_text = "R-text";
    FakeServer fake(o);
    fake.set_refuse_first(1000000, 3);
    CHECK(fake.Start());
    live::SetReconnectForTest(fast);
    const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink());
    CHECK(r == (StartReport{Start::kOffline, std::string(live::kRefusedPrefix) + "R-text"}));
    CHECK(live::TabLine() == std::string(live::kRefusedPrefix) + "R-text");
    CHECK(WaitUntil([&] { return fake.connections() >= 3; }, 2000));  // the retry runs
    // in this order: a retry in between sees code 3 with the new text, which is not permanent
    fake.set_refuse_text("N-text");
    fake.set_refuse_later_code(2);
    fake.set_refuse_first(0, 0);
    CHECK(WaitUntil([&] { return live::ProcessClient() && live::ProcessClient()->last_refuse().code == 2; }, 2000));
    CHECK(WaitUntil([&] { return !live::ProcessClient()->ThreadRunning(); }, 2000));  // the retry stopped for good
    CHECK(live::TabLine() == std::string(live::kRefusedPrefix) + "N-text");
    CHECK(!live::RestartOffer());
    CHECK(!live::ProcessClient()->room_now());
    live::ResetForTest();
  }
  {  // RoomNowFirstPermanent (ruling SL-T14f): a first sign-in refused with code 2 starts no retry, and the tab shows
     // the same text as before the ruling (the start's report text and the client's refusal are the same)
    Lines log;
    const fs::path ud = root / "ud_rn6";
    FakeServer::Options o;
    o.refuse_signin_code = 2;
    o.refuse_text = "NAME TAKEN";
    FakeServer fake(o);
    CHECK(fake.Start());
    live::SetReconnectForTest(fast);
    const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink());
    CHECK(r == (StartReport{Start::kOffline, "DOA ONLINE is offline: NAME TAKEN"}));
    CHECK(live::ProcessClient() && live::ProcessClient()->last_refuse().code == 2);  // the new line's case holds too
    CHECK(live::TabLine() == "DOA ONLINE is offline: NAME TAKEN");
    CHECK(!live::RestartOffer());
    live::ResetForTest();
  }
  live::SetReconnectForTest(std::nullopt);  // ResetForTest does not reset it
}

void Promos(const fs::path& root) {
  using doa4::rpo::fake::FakeServer;
  std::printf("Promos\n");
  CHECK(live::ZackCashPct() == 100);
  CHECK(!live::NextPendingPromoPopup().has_value());
  CHECK(live::DecideShopPromo(0x002u).action == doa4::rpo::promos::ShopAction::kNone);

  FakeServer::Options o;
  for (int i = 0; i < 32; ++i) o.server_seed[i] = uint8_t(0xC0 + i);
  o.number = 0x010209;
  o.promos.zack_cash_pct = 150;
  doa4::rpo::wire::PromoItem item;
  item.id = "holiday-2026";
  item.flags = doa4::rpo::wire::kPromoFlagPopupPending | doa4::rpo::wire::kPromoFlagLobbyPending;
  item.zack_cash = 50000;
  item.lobby_id = 3;
  item.popup_text = "Happy Holidays!";
  item.nikki_grant_text = "Free lobby!";
  o.promos.items.push_back(item);

  FakeServer fake(o);
  CHECK(fake.Start());
  Lines log;
  const fs::path ud = root / "ud_promos";
  const StartReport r = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud, log.Sink());
  CHECK(r.start == Start::kOnline);
  CHECK(WaitUntil([&] { return live::ZackCashPct() == 150; }, 2000));
  const auto popup = live::NextPendingPromoPopup();
  CHECK(popup.has_value() && popup->id == "holiday-2026" && popup->zack_cash == 50000);

  live::CompletePromoPopup("holiday-2026");
  CHECK(!live::NextPendingPromoPopup().has_value());
  CHECK(WaitUntil([&] { return fake.count_type(doa4::rpo::wire::kTypePromoClaim) == 1; }, 2000));
  {
    const auto claims = fake.promo_claims();
    CHECK(claims.size() == 1 && claims[0].id == "holiday-2026" &&
          claims[0].stage == doa4::rpo::wire::kPromoStagePopup);
  }

  const auto dec = live::DecideShopPromo(0x002u);  // starter lobby 1 owned, lobby 3 unowned
  CHECK(dec.action == doa4::rpo::promos::ShopAction::kGrantLobby && dec.promo_id == "holiday-2026" &&
        dec.lobby_id == 3);

  live::CompletePromoLobby("holiday-2026");
  CHECK(live::DecideShopPromo(0x002u).action == doa4::rpo::promos::ShopAction::kNone);
  CHECK(WaitUntil([&] { return fake.count_type(doa4::rpo::wire::kTypePromoClaim) == 2; }, 2000));
  {
    const auto claims = fake.promo_claims();
    CHECK(claims.size() == 2 && claims[1].id == "holiday-2026" &&
          claims[1].stage == doa4::rpo::wire::kPromoStageLobby);
  }

  live::ResetForTest();
  CHECK(live::ZackCashPct() == 100);
  CHECK(!live::NextPendingPromoPopup().has_value());
}

void ExternalModGuard(const fs::path& root) {
  using doa4::rpo::fake::FakeServer;
  std::printf("ExternalModGuard\n");
  FakeServer::Options o;
  for (int i = 0; i < 32; ++i) o.server_seed[i] = uint8_t(0xD0 + i);
  o.number = 0x01020A;
  FakeServer fake(o);
  CHECK(fake.Start());

  // When an external mod bridge (doa4mods) is active, DOA ONLINE refuses to start cleanly:
  // kRefusedToStart, MODE SELECT stays blocked (LiftedFor false), Esc -> Online tab shows kOnlineBlockedText,
  // no identity file is created, and no server connection is attempted.
  doa4::mod_signal::ResetForTest();
  doa4::mod_signal::SetExternalModActive(true);
  Lines log;
  const fs::path ud_blocked = root / "ud_mod_blocked";
  const StartReport blocked =
      live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud_blocked, log.Sink());
  CHECK(blocked == (StartReport{Start::kRefusedToStart, doa4::mod_signal::kOnlineBlockedText}));
  CHECK(live::Started() == Start::kRefusedToStart);
  CHECK(!live::Online());
  CHECK(!live::LiftedFor(Mode::kOnline, true, live::Started()));
  CHECK(live::TabLine() == doa4::mod_signal::kOnlineBlockedText);
  CHECK(live::Number() == 0);
  CHECK(live::Xuid() == live::kNeverSignedInXuid);
  CHECK(!fs::exists(Idf(ud_blocked)));
  CHECK(fake.connections() == 0);
  live::ResetForTest();

  // When the bridge explicitly stands down (or is absent), DOA ONLINE starts normally and presence updates
  // IN_ONLINE_MENU / IN_ONLINE_MATCH bits lock-free.
  doa4::mod_signal::SetExternalModActive(false);
  Lines log_ok;
  const fs::path ud_ok = root / "ud_mod_ok";
  const StartReport ok = live::AtPostSetup(Parsed(OnlineEnv(fake.port(), fake.server_public())), ud_ok, log_ok.Sink());
  CHECK(ok.start == Start::kOnline);
  CHECK(live::Online());
  CHECK((doa4::mod_signal::QueryOnlineFlags() & DOA4_ONLINE_FLAG_IN_ONLINE_MENU) == 0u);
  live::SetLocalPresenceContext(0x00008001u, 7u);
  CHECK((doa4::mod_signal::QueryOnlineFlags() & DOA4_ONLINE_FLAG_IN_ONLINE_MENU) != 0u);
  CHECK((doa4::mod_signal::QueryOnlineFlags() & DOA4_ONLINE_FLAG_IN_ONLINE_MATCH) == 0u);
  live::SetLocalPresenceContext(0x00008001u, 8u);
  CHECK((doa4::mod_signal::QueryOnlineFlags() &
         (DOA4_ONLINE_FLAG_IN_ONLINE_MENU | DOA4_ONLINE_FLAG_IN_ONLINE_MATCH)) ==
        (DOA4_ONLINE_FLAG_IN_ONLINE_MENU | DOA4_ONLINE_FLAG_IN_ONLINE_MATCH));
  live::SetLocalPresenceContext(0x00008001u, 0u);
  CHECK((doa4::mod_signal::QueryOnlineFlags() &
         (DOA4_ONLINE_FLAG_IN_ONLINE_MENU | DOA4_ONLINE_FLAG_IN_ONLINE_MATCH)) == 0u);
  live::ResetForTest();
  doa4::mod_signal::ResetForTest();
}

int main() {
  InitialValues();  // first, before any reset (#0850)
  SetMadeUpRetailMax();  // Task 21 (R256): before any start
  live::SetCarrierPortForTest(0);  // Task 13: online starts' carriers take any free port, never 7240
  std::error_code ec;
  const fs::path root = fs::temp_directory_path(ec) / ("doa4_rpo_live_start_test_" + std::to_string(_getpid()));
  fs::remove_all(root, ec);
  fs::create_directories(root, ec);
  Pure(root);
  Starts(root);
  RoomNow(root);  // server limits Task 12
  Promos(root);
  ExternalModGuard(root);
  NoTables(root);
  live::ResetForTest();
  fs::remove_all(root, ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
