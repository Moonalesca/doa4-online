// Host test for src/net/np_online (the lobby: join, handshake, pings, session start, restart-on-join, the session
// process's Hello/Leave). Built and run by run_np_online_test.bat. Two or more Lobby instances run in this one process,
// each with its own Transport on 127.0.0.1 port 0 (STUN off unless a group runs fake STUN servers on loopback; UPnP
// off: np_upnp is never called). Scripted peers (FakePeer: a plain UDP socket speaking the wire format) stand in for
// one side wherever a test must send what a real lobby never sends (a wrong token, a third address, another protocol).
// Real time, bounded waits. A watchdog thread ends the run with a FAIL line after 420 s or above 1 GiB of private
// memory. Files go under %TEMP%\doa4_np_online_<pid>\ and only that folder is removed at the end.
// "np_online_host_test.exe -v" prints each group before it runs; "-only <substring>" runs only the matching groups.

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <psapi.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "../../src/net/np_handoff.h"
#include "../../src/net/np_online.h"
#include "../../src/net/np_rules.h"
#include "../../src/net/np_transport.h"
#include "../../src/net/np_upnp.h"
#include "../../src/net/np_wire.h"

using namespace doa4::np;
namespace fs = std::filesystem;
using Bytes = std::vector<uint8_t>;
using online::State;

static int g_checks = 0;
static int g_failures = 0;
static bool g_verbose = false;
static std::vector<std::string> g_only;  // -only <text>, repeatable: a group runs when its name holds any of them
static std::mutex g_print_mu;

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

static bool Group(const char* name) {
  if (!g_only.empty() && std::none_of(g_only.begin(), g_only.end(), [&](const std::string& o) { return std::string(name).find(o) != std::string::npos; }))
    return false;
  if (g_verbose) std::printf("group: %s\n", name);
  return true;
}

using Clock = std::chrono::steady_clock;
static int64_t NowUs() { return std::chrono::duration_cast<std::chrono::microseconds>(Clock::now().time_since_epoch()).count(); }
static void SleepMs(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }

template <class F>
static bool WaitFor(F f, int ms) {
  const int64_t t0 = NowUs();
  while (NowUs() - t0 < int64_t(ms) * 1000) {
    if (f()) return true;
    SleepMs(5);
  }
  return f();
}

static rules::Endpoint Loop(uint16_t port) {
  rules::Endpoint e;
  e.ip = {127, 0, 0, 1};
  e.port = port;
  return e;
}
static std::string Addr(uint16_t port) { return "127.0.0.1:" + std::to_string(port); }

// ---- np_upnp is not linked: these stand-ins count calls per function. Only the UPnP group (net::Config::upnp on)
// may reach them; the run asserts every call was made there (the router is the user's) ----
static std::atomic<int> g_upnp_map{0}, g_upnp_get{0}, g_upnp_unmap{0}, g_upnp_shutdown{0};
static std::atomic<uint16_t> g_upnp_port{0};
static std::mutex g_upnp_mu;
static doa4::np::upnp::Result g_upnp_result;  // what Get returns (the UPnP group sets a give-up)
static int UpnpCalls() { return g_upnp_map + g_upnp_get + g_upnp_unmap + g_upnp_shutdown; }
static int g_upnp_expected = 0;  // the calls the UPnP group made
static doa4::np::upnp::Methods g_upnp_methods{false, false, false};  // the last MapAsync's methods (under g_upnp_mu)
static void ClearMethods() {
  std::lock_guard<std::mutex> lock(g_upnp_mu);
  g_upnp_methods = {false, false, false};
}
static bool SameMethods(bool upnp, bool pcp, bool natpmp) {
  std::lock_guard<std::mutex> lock(g_upnp_mu);
  return g_upnp_methods.upnp == upnp && g_upnp_methods.pcp == pcp && g_upnp_methods.natpmp == natpmp;
}
namespace doa4::np::upnp {
void MapAsync(uint16_t port, Methods methods, Slot) {
  {
    std::lock_guard<std::mutex> lock(g_upnp_mu);
    g_upnp_methods = methods;
  }
  g_upnp_port = port;
  ++g_upnp_map;
}
Result Get(Slot) {
  ++g_upnp_get;
  std::lock_guard<std::mutex> lock(g_upnp_mu);
  return g_upnp_result;
}
void Unmap(Slot) { ++g_upnp_unmap; }
void Shutdown(uint32_t) { ++g_upnp_shutdown; }
}  // namespace doa4::np::upnp

// ---- the updater seam (plan 1b Task 4, fix round I-1/I-3): a fake behind Providers::updater, one per Side. It counts
// the calls the lobby makes, holds the message status.txt shows, and its busy / restart_pending answers are set by the
// test; nothing reaches the network ----
struct FakeUpdater {
  std::atomic<int> starts{0}, confirms{0}, refusals{0};
  std::atomic<bool> busy{false}, pending{false};
  std::mutex mu;
  std::string msg;
  void Set(const std::string& m) {
    std::lock_guard<std::mutex> lock(mu);
    msg = m;
  }
  std::string Get() {
    std::lock_guard<std::mutex> lock(mu);
    return msg;
  }
};

// ---- per-run folder ----
static fs::path g_root;
static int g_dir_n = 0;
static fs::path NewDir(const char* tag) {
  const fs::path d = g_root / (std::string(tag) + "_" + std::to_string(++g_dir_n));
  fs::create_directories(d);
  return d;
}
static bool ReadFile(const fs::path& p, Bytes* out) {
  std::ifstream f(p, std::ios::binary);
  if (!f) return false;
  out->assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
  return true;
}
static std::string ReadText(const fs::path& p) {
  Bytes b;
  if (!ReadFile(p, &b)) return "";
  return std::string(b.begin(), b.end());
}

// ---- the log sink: every line with the time it was logged ----
struct LogSink {
  std::mutex mu;
  std::vector<std::pair<int64_t, std::string>> lines;
  std::vector<DWORD> tids;  // the thread of each line
  std::function<void(const std::string&)> Fn() {
    return [this](const std::string& line) {
      std::lock_guard<std::mutex> lock(mu);
      lines.emplace_back(NowUs(), line);
      tids.push_back(GetCurrentThreadId());
    };
  }
  DWORD TidOf(const std::string& needle) {
    std::lock_guard<std::mutex> lock(mu);
    for (size_t i = 0; i < lines.size(); ++i)
      if (lines[i].second.find(needle) != std::string::npos) return tids[i];
    return 0;
  }
  int Count(const std::string& needle) {
    std::lock_guard<std::mutex> lock(mu);
    int n = 0;
    for (const auto& l : lines) n += l.second.find(needle) != std::string::npos ? 1 : 0;
    return n;
  }
  int64_t FirstUs(const std::string& needle) {
    std::lock_guard<std::mutex> lock(mu);
    for (const auto& l : lines)
      if (l.second.find(needle) != std::string::npos) return l.first;
    return -1;
  }
  void Dump(const char* who) {
    std::lock_guard<std::mutex> lock(mu);
    for (const auto& l : lines) std::printf("  log %s: %s\n", who, l.second.c_str());
  }
};

// ---- a plain UDP socket of the test, bound to 127.0.0.1 ----
struct Udp {
  SOCKET s = INVALID_SOCKET;
  uint16_t port = 0;
  // exclusive: SO_EXCLUSIVEADDRUSE before the bind (only PortRun's sockets ask for it; every other socket as before)
  explicit Udp(uint16_t want = 0, bool exclusive = false) {
    s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s != INVALID_SOCKET && exclusive) {
      BOOL on = TRUE;
      setsockopt(s, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, reinterpret_cast<const char*>(&on), sizeof on);
    }
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    a.sin_port = htons(want);
    if (s == INVALID_SOCKET || bind(s, reinterpret_cast<sockaddr*>(&a), sizeof a) != 0) {
      if (s != INVALID_SOCKET) closesocket(s);
      s = INVALID_SOCKET;
      return;
    }
    int l = sizeof a;
    getsockname(s, reinterpret_cast<sockaddr*>(&a), &l);
    port = ntohs(a.sin_port);
    DWORD b = FALSE, ret = 0;
    WSAIoctl(s, _WSAIOW(IOC_VENDOR, 12), &b, sizeof b, nullptr, 0, &ret, nullptr, nullptr);
  }
  ~Udp() { Close(); }
  void Close() {
    if (s != INVALID_SOCKET) closesocket(s);
    s = INVALID_SOCKET;
  }
  Udp(const Udp&) = delete;
  Udp& operator=(const Udp&) = delete;
  bool ok() const { return s != INVALID_SOCKET; }
  int SendTo(uint16_t to_port, const Bytes& d) const {
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    a.sin_port = htons(to_port);
    return sendto(s, reinterpret_cast<const char*>(d.data()), int(d.size()), 0, reinterpret_cast<sockaddr*>(&a), sizeof a);
  }
  bool Recv(int ms, Bytes* out, uint16_t* from_port = nullptr) const {
    fd_set fs;
    FD_ZERO(&fs);
    FD_SET(s, &fs);
    timeval tv{ms / 1000, (ms % 1000) * 1000};
    if (select(0, &fs, nullptr, nullptr, &tv) <= 0) return false;
    char buf[4096];
    sockaddr_in from{};
    int fl = sizeof from;
    const int n = recvfrom(s, buf, sizeof buf, 0, reinterpret_cast<sockaddr*>(&from), &fl);
    if (n < 0) return false;
    out->assign(buf, buf + n);
    if (from_port) *from_port = ntohs(from.sin_port);
    return true;
  }
};

// A port nobody serves right now (bound, then closed).
static uint16_t DeadPort() {
  Udp u;
  return u.port;
}

// ---- a scripted peer ----
struct Rx {
  int64_t us = 0;
  uint16_t from = 0;
  uint8_t proto = 0;
  wire::Type type = wire::Type::kPing;
  uint32_t token = 0;
  Bytes body;
  size_t bytes = 0;  // the whole datagram
};
struct FakePeer {
  Udp sock;
  std::thread th;
  std::atomic<bool> stop{false};
  std::mutex mu;
  std::vector<Rx> rx;
  std::atomic<uint32_t> pong_token{0};  // non-zero: every kPing is answered with a kPong carrying this token
  FakePeer() { Begin(); }
  explicit FakePeer(uint16_t port) : sock(port) { Begin(); }  // on a given port (round 2, F6: a stand-in for a lobby there)
  FakePeer(uint16_t port, bool exclusive) : sock(port, exclusive) { Begin(); }  // PortRun's: bound exclusively
  ~FakePeer() { End(); }
  void Begin() {
    th = std::thread([this] {
      while (!stop.load()) {
        Bytes d;
        uint16_t from = 0;
        if (!sock.Recv(5, &d, &from)) continue;
        if (d.size() < wire::kHeaderBytes) continue;
        Rx r;
        r.us = NowUs();
        r.from = from;
        r.bytes = d.size();
        r.proto = d[4];
        r.type = wire::Type(d[5]);
        r.token = uint32_t(d[8]) | uint32_t(d[9]) << 8 | uint32_t(d[10]) << 16 | uint32_t(d[11]) << 24;
        r.body.assign(d.begin() + wire::kHeaderBytes, d.end());
        if (r.proto == wire::kProto && r.type == wire::Type::kPing && pong_token.load())
          sock.SendTo(from, wire::Encode(wire::Type::kPong, pong_token.load(), r.body));
        std::lock_guard<std::mutex> lock(mu);
        rx.push_back(std::move(r));
      }
    });
  }
  void End() {
    stop = true;
    if (th.joinable()) th.join();
  }
  void Send(uint16_t to, wire::Type t, uint32_t token, const Bytes& body) { sock.SendTo(to, wire::Encode(t, token, body)); }
  std::vector<Rx> Of(wire::Type t) {
    std::lock_guard<std::mutex> lock(mu);
    std::vector<Rx> v;
    for (const Rx& r : rx)
      if (r.type == t && r.proto == wire::kProto) v.push_back(r);
    return v;
  }
  int Count(wire::Type t) { return int(Of(t).size()); }
  bool Wait(wire::Type t, int ms, Rx* out = nullptr, size_t nth = 0) {
    const bool ok = WaitFor([&] { return Of(t).size() > nth; }, ms);
    if (ok && out) *out = Of(t)[nth];
    return ok;
  }
  std::vector<Rx> All() {
    std::lock_guard<std::mutex> lock(mu);
    return rx;
  }
  void Clear() {
    std::lock_guard<std::mutex> lock(mu);
    rx.clear();
  }
};

// ---- fixtures ----
static const std::string kFilesText =
    "anm.afs=0123456789abcdef\nchrone.afs=00000000000000aa\ndefault.xex=1111111111111111\n";
static const std::string kPre = handoff::kSavePrefix;

static std::string GuestText() {
  return handoff::CaptureGuestSettings([](const std::string& name) { return name == "vsync" ? "false" : "1"; });
}
static std::vector<handoff::File> SaveFixture() {
  handoff::File a{kPre + "00000001/ups.dat/ups.dat", Bytes(4000)};
  for (size_t i = 0; i < a.data.size(); ++i) a.data[i] = uint8_t(i * 7 + 3);
  handoff::File b{kPre + "Headers/00000001/ups.dat.header", Bytes(100, 0x5A)};
  return {a, b};
}

struct Side {
  fs::path dir;
  std::atomic<uint64_t> build{0x0DA4000000000001ull};
  std::string release = "dev";
  std::string files = kFilesText;
  std::string guest = GuestText();
  std::string suits;  // Providers::suits: this side's import checksum, empty without one
  std::mutex save_mu;
  std::vector<handoff::File> save = SaveFixture();
  std::string save_error;
  std::atomic<int> restarts{0};
  std::atomic<int64_t> restart_us{0};
  std::atomic<DWORD> files_tid{0};  // the thread Providers::files ran on
  std::atomic<bool> files_hold{false};  // true: Providers::files waits until it is cleared (a slow first fingerprint)
  std::function<void()> on_restart;
  LogSink log;
  uint32_t timeout_ms = 2000;
  uint32_t leave_keep_ms = online::kLeaveKeepMs;  // Providers::leave_keep_ms (the bound group passes less)
  bool neighbours_on_loopback = false;  // Providers::neighbours_on_loopback (the neighbour-port groups set it)
  fs::path test_dir;
  std::map<std::string, std::string> test;
  bool has_worker_order = false;  // B3: Providers::worker_order is set (to return worker_order) only when true
  std::string worker_order;
  bool rollback_supported = false;  // M3: Providers::rollback_supported
  bool has_rollback_window = false;
  uint8_t rollback_window = 0;
  bool updates_by_launcher = false;  // Providers::updates_by_launcher (RecompLauncher, issue #27)
  // Release plan Task 3: Providers::retail_room answers retail_room; with has_retail_room false it stays empty
  std::atomic<bool> retail_room{false};
  bool has_retail_room = true;
  explicit Side(const char* tag) : dir(NewDir(tag)) {}
  online::Providers P() {
    online::Providers p;
    p.build = [this] { return build.load(); };
    p.connect_timeout_ms = timeout_ms;
    p.leave_keep_ms = leave_keep_ms;
    p.neighbours_on_loopback = neighbours_on_loopback;
    p.release = release;
    p.updates_by_launcher = updates_by_launcher;
    p.files = [this] {
      files_tid = GetCurrentThreadId();
      while (files_hold.load()) SleepMs(2);
      return files;
    };
    p.guest_settings = [this] { return guest; };
    if (has_worker_order) p.worker_order = [this] { return worker_order; };  // B3: no provider unless a group sets one
    p.rollback_supported = rollback_supported;
    if (has_rollback_window) p.rollback_window = [this] { return rollback_window; };
    p.suits = suits;
    p.save_files = [this](std::string* e) {
      std::lock_guard<std::mutex> lock(save_mu);
      if (!save_error.empty()) {
        *e = save_error;
        return std::vector<handoff::File>{};
      }
      return save;
    };
    p.handoff_path = dir / "netplay" / "handoff.d4h";
    p.restart_into_session = [this] {
      restart_us = NowUs();
      ++restarts;
      if (on_restart) on_restart();
    };
    if (has_retail_room) p.retail_room = [this] { return retail_room.load(); };
    p.events_path = dir / "netplay" / "events.txt";
    p.test_dir = test_dir;
    p.test = test;
    p.log = log.Fn();
    p.updater.start = [this](bool confirm) {
      ++upd.starts;
      if (confirm) ++upd.confirms;
      upd.Set("Checking for updates...");
      return true;
    };
    p.updater.refuse = [this](const std::string& why) {
      ++upd.refusals;
      upd.Set(why);
    };
    p.updater.message = [this] { return upd.Get(); };
    p.updater.busy = [this] { return upd.busy.load(); };
    p.updater.restart_pending = [this] { return upd.pending.load(); };
    return p;
  }
  FakeUpdater upd;
  fs::path HandoffPath() const { return dir / "netplay" / "handoff.d4h"; }
  std::string Events() const { return ReadText(dir / "netplay" / "events.txt"); }
};

static net::Config LoopCfg() {
  net::Config c;
  c.port = 0;
  c.loopback = true;
  c.stun = false;
  c.lan_broadcast = false;
  c.upnp = false;
  return c;
}

static bool StartLobby(online::Lobby& l, Side& s, const net::Config& c = LoopCfg()) {
  std::string e;
  const bool ok = l.Start(s.P(), c, &e);
  CHECKF(ok, "Lobby::Start: %s", e.c_str());
  return ok;
}
static bool WaitState(online::Lobby& l, State s, int ms) {
  return WaitFor([&] { return l.status().state == s; }, ms);
}
static bool Contains(const std::string& hay, const std::string& needle) { return hay.find(needle) != std::string::npos; }

static bool ConnectPair(online::Lobby& host, online::Lobby& joiner) {
  host.Host(0);
  if (!WaitState(host, State::kHosting, 1000)) return false;
  joiner.Join(Addr(host.status().port));
  return WaitState(host, State::kConnected, 3000) && WaitState(joiner, State::kConnected, 3000);
}
static bool WaitCanStart(online::Lobby& host, int ms = 3000) {
  return WaitFor([&] { return host.status().can_start; }, ms);
}
static uint32_t Drops(const online::Status& s, wire::Drop d) { return s.drops[size_t(d)]; }

static Bytes HelloBody(uint64_t build, const std::string& release, const std::string& files, uint8_t delay_auto = 1,
                       uint8_t delay_frames = 2, uint32_t token = 0) {
  wire::Hello h;
  h.build = build;
  h.release = release;
  h.files = files;
  h.delay_auto = delay_auto;
  h.delay_frames = delay_frames;
  h.session_token = token;
  return wire::EncodeHello(h);
}
static Bytes WelcomeBody(wire::Refusal r, uint64_t build, const std::string& release, const std::string& text, uint32_t token) {
  wire::Welcome w;
  w.refusal = r;
  w.build = build;
  w.release = release;
  w.text = text;
  w.session_token = token;
  return wire::EncodeWelcome(w);
}
static Bytes BootReplyBody(uint32_t token, uint8_t ok, const std::string& text) {
  wire::BootReply b;
  b.session_token = token;
  b.ok = ok;
  b.text = text;
  return wire::EncodeBootReply(b);
}
static Bytes LeaveBody(int32_t frame, wire::LeaveReason r) {
  wire::Leave l;
  l.frame = frame;
  l.reason = r;
  return wire::EncodeLeave(l);
}

// A fake joiner joins a real hosting lobby: Hello, then the Welcome's token; it answers pings from then on.
static uint32_t FakeJoin(FakePeer& f, online::Lobby& host, uint64_t build, const std::string& release = "dev",
                         uint8_t delay_auto = 1, uint8_t delay_frames = 2) {
  f.Clear();
  f.Send(host.status().port, wire::Type::kHello, 0, HelloBody(build, release, kFilesText, delay_auto, delay_frames));
  Rx w;
  if (!f.Wait(wire::Type::kWelcome, 1000, &w)) return 0;
  wire::Welcome m;
  if (!wire::DecodeWelcome(w.body, &m) || m.refusal != wire::Refusal::kNone) return 0;
  f.pong_token = m.session_token;
  return m.session_token;
}

// A valid packed hand-off as a host would send it.
static Bytes PackedHandoff(uint16_t host_port, uint16_t joiner_port, uint32_t token) {
  handoff::Handoff h;
  h.build = 0x0DA4000000000001ull;
  h.release = "dev";
  h.role = handoff::Role::kHost;
  h.delay = 3;
  h.local_port = host_port;
  h.peer = Loop(joiner_port);
  h.session_token = token;
  h.seed = 0x1234567890ull;
  h.guest_settings = GuestText();
  h.files = SaveFixture();
  return handoff::Pack(h);
}
static std::vector<Bytes> Chunks(const Bytes& msg, uint32_t msg_id) {
  wire::ReliableSender s;
  s.Begin(msg_id, wire::kMsgBoot, msg, 0);
  return s.Due(0, online::kRetxMs);
}

// =====================================================================================================
// Pure helpers
// =====================================================================================================

static void TestPure() {
  if (!Group("pure: Sanitize, SaltFiles, StateName, the UPnP renewal schedule")) return;
  CHECK(online::Sanitize("a\x01" "b\nc\x7F" "d") == "a?b?c?d");
  CHECK(online::Sanitize(std::string(300, 'x')).size() == wire::kMaxText);
  CHECK(online::Sanitize("abc", 2) == "ab");
  CHECK(online::Sanitize(std::string("\xC3\xA9", 2)) == "??");
  CHECK(online::Sanitize(" ~") == " ~");  // both ends of the printable range survive
  CHECK(online::SaltFiles(kFilesText, "chrone.afs") ==
        "anm.afs=0123456789abcdef\nchrone.afs=00000000000000ab\ndefault.xex=1111111111111111\n");
  CHECK(online::SaltFiles("a=ffffffffffffffff\n", "a") == "a=0000000000000000\n");
  CHECK(online::SaltFiles("a=unreadable\n", "a") == "a=unreadable\n");
  CHECK(online::SaltFiles(kFilesText, "snd.afs") == kFilesText);
  CHECK(online::SaltFiles(kFilesText, "anm") == kFilesText);  // a name prefix is not the group
  CHECK(std::string(online::StateName(State::kInSession)) == "in_session");
  CHECK(std::string(online::StateName(State::kHosting)) == "hosting");
  // carry 2f: the lease is renewed at half its length (a permanent lease, 0, never); always before it runs out.
  CHECK(upnp::RenewDelayMs(3600) == 1800000u);
  CHECK(upnp::RenewDelayMs(0) == 0u);
  bool all = true;
  for (uint32_t lease = 1; lease <= 7200; ++lease) {
    const uint32_t d = upnp::RenewDelayMs(lease);
    all = all && d > 0 && d < lease * 1000u && d >= lease * 1000u / 2;
  }
  CHECK(all);
}

// =====================================================================================================
// Connect: every Status field by name
// =====================================================================================================

static void TestConnect() {
  if (!Group("connect: host + join on loopback, pings, every Status field")) return;
  Side hs("conn_host"), js("conn_join");
  hs.release = "netplay-v1.0.5";
  js.release = "netplay-v1.0.6";  // another tag, same build: the tags are advice only (and peer_release can tell them apart)
  online::Lobby host, joiner;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
  online::Status h0 = host.status();
  CHECK(h0.state == State::kOffline && !h0.is_host && h0.ping_samples == 0 && !h0.can_start);
  // review I1: before any Pong Auto picks DelayFromRtt(-1) = 8, not the field's default 2 (pins the snapshot's setter)
  CHECKF(h0.delay_auto_pick == 8, "delay_auto_pick %d before any Pong (want 8)", h0.delay_auto_pick);
  CHECKF(h0.port != 0 && h0.port == host.transport().port(), "port %u, transport %u", h0.port, host.transport().port());
  const int64_t t0 = NowUs();
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  CHECK(host.status().is_host);
  CHECK(!host.status().hint.empty());
  joiner.Join(Addr(host.status().port));
  CHECK(WaitState(host, State::kConnected, 3000));
  CHECK(WaitState(joiner, State::kConnected, 3000));
  std::printf("info: connect: both connected %lld ms after Host\n", (long long)((NowUs() - t0) / 1000));
  CHECKF(WaitFor([&] { return host.status().ping_samples >= 4 && joiner.status().ping_samples >= 4; }, int(3000 - (NowUs() - t0) / 1000)),
         "ping samples host %d joiner %d 3 s after Host", host.status().ping_samples, joiner.status().ping_samples);
  CHECK(WaitCanStart(host, 100));
  const online::Status h = host.status(), j = joiner.status();
  CHECK(h.is_host && !j.is_host);
  CHECK(h.can_start && !j.can_start);
  rules::Endpoint ep;
  CHECKF(rules::ParseJoinCode(h.my_code, &ep) && ep == Loop(h.port), "host code '%s' does not parse to 127.0.0.1:%u", h.my_code.c_str(), h.port);
  CHECKF(rules::ParseJoinCode(j.my_code, &ep) && ep == Loop(j.port), "joiner code '%s'", j.my_code.c_str());
  CHECK(h.port == host.transport().port() && j.port == joiner.transport().port() && h.port != j.port);
  CHECK(h.peer_port == j.port && j.peer_port == h.port);
  CHECKF(h.peer_release == "netplay-v1.0.6" && j.peer_release == "netplay-v1.0.5", "peer_release host '%s' joiner '%s'",
         h.peer_release.c_str(), j.peer_release.c_str());
  CHECKF(h.delay_auto && h.delay == rules::DelayFromRtt(int(std::lround(h.ping_ms))), "host delay %d (auto %d) at ping %.2f", h.delay,
         int(h.delay_auto), h.ping_ms);
  CHECK(j.delay_auto && j.delay == rules::DelayFromRtt(int(std::lround(j.ping_ms))));
  // Auto delay pick (plan 2026-11-25 Task 1): with Auto selected, the pick is what Start would use
  CHECKF(h.delay_auto_pick == h.delay, "host delay_auto_pick %d, delay %d", h.delay_auto_pick, h.delay);
  CHECKF(j.delay_auto_pick == j.delay, "joiner delay_auto_pick %d, delay %d", j.delay_auto_pick, j.delay);
  CHECK(h.ping_ms >= 0 && h.ping_ms < 100);
  CHECK(h.nat == rules::Nat::kNoAnswer && h.code_note == rules::NatNote(rules::Nat::kNoAnswer));
  CHECK(j.nat == rules::Nat::kNoAnswer && j.code_note == rules::NatNote(rules::Nat::kNoAnswer));
  CHECKF(Contains(h.upnp, "off") && Contains(j.upnp, "off"), "upnp '%s' / '%s'", h.upnp.c_str(), j.upnp.c_str());
  CHECKF(!j.hint.empty() && !h.hint.empty(), "hints '%s' / '%s'", h.hint.c_str(), j.hint.c_str());
  CHECKF(Contains(h.event, "Connected") && Contains(j.event, "Connected"), "events '%s' / '%s'", h.event.c_str(), j.event.c_str());
  CHECKF(h.dropped == 0 && j.dropped == 0 && h.gekko_early == 0, "dropped %u / %u", h.dropped, j.dropped);
  CHECKF(h.refusal == "none" && j.refusal == "none", "refusal %s / %s", h.refusal.c_str(), j.refusal.c_str());
  // carry 2g: Providers::files ran once, on neither the thread that called Start nor the I/O thread (whose lines the
  // "event: Connected" log line shows)
  const DWORD io = js.log.TidOf("event: Connected");
  CHECKF(js.files_tid.load() != 0 && io != 0 && js.files_tid.load() != GetCurrentThreadId() && js.files_tid.load() != io,
         "files ran on thread %lu (main %lu, I/O %lu)", js.files_tid.load(), GetCurrentThreadId(), io);
  // the events file (T4.6: the wiring of events_path)
  CHECKF(Contains(hs.Events(), "Connected to the other player.") && Contains(js.Events(), "Connected to the other player."),
         "events files: '%s' / '%s'", hs.Events().c_str(), js.Events().c_str());
  // SetDelay: manual, clamped 2..8 (Task 5c: the user's 2-8 in both modes, 2026-11-30), back to auto. Each row starts from
  // a value other than the one it waits for, so no WaitFor passes on the previous row's value.
  host.SetDelay(false, 5);
  CHECKF(WaitFor([&] { return host.status().delay == 5 && !host.status().delay_auto; }, 200), "delay %d auto %d after SetDelay(false, 5)",
         host.status().delay, int(host.status().delay_auto));
  {
    // Manual 5 does not leak into the pick: one snapshot, whose delay is the Manual 5, carries Auto's pick for its ping
    // (DelayFromRtt of a loopback ping is 1, not 5)
    const online::Status s = host.status();
    CHECKF(s.delay == 5 && !s.delay_auto && s.delay_auto_pick == rules::DelayFromRtt(int(std::lround(s.ping_ms))),
           "Manual 5: delay %d auto %d delay_auto_pick %d at ping %.2f", s.delay, int(s.delay_auto), s.delay_auto_pick,
           s.ping_ms);
  }
  host.SetDelay(false, 1);  // from 5: the low edge stands (1-8)
  CHECKF(WaitFor([&] { return host.status().delay == 1; }, 200), "delay %d after SetDelay(false, 1) from 5", host.status().delay);
  host.SetDelay(false, 5);
  CHECKF(WaitFor([&] { return host.status().delay == 5; }, 200), "delay %d after SetDelay(false, 5) from 1", host.status().delay);
  host.SetDelay(false, 2);  // from 5
  CHECKF(WaitFor([&] { return host.status().delay == 2; }, 200), "delay %d after SetDelay(false, 2) from 5", host.status().delay);
  host.SetDelay(false, 99);  // from 2
  CHECKF(WaitFor([&] { return host.status().delay == 8; }, 200), "delay %d after SetDelay(false, 99) from 2", host.status().delay);
  host.SetDelay(false, 0);  // from 8: below the 1-8 range, clamps to 1
  CHECKF(WaitFor([&] { return host.status().delay == 1; }, 200), "delay %d after SetDelay(false, 0) from 8", host.status().delay);
  host.SetDelay(false, 3);
  CHECKF(WaitFor([&] { return host.status().delay == 3; }, 200), "delay %d after SetDelay(false, 3) from 2", host.status().delay);
  host.SetDelay(false, 8);  // from 3: the high edge stands
  CHECKF(WaitFor([&] { return host.status().delay == 8; }, 200), "delay %d after SetDelay(false, 8) from 3", host.status().delay);
  host.SetDelay(false, 3);
  CHECKF(WaitFor([&] { return host.status().delay == 3; }, 200), "delay %d after SetDelay(false, 3) from 8", host.status().delay);
  host.SetDelay(false, 9);  // from 3
  CHECKF(WaitFor([&] { return host.status().delay == 8; }, 200), "delay %d after SetDelay(false, 9) from 3", host.status().delay);
  host.SetDelay(true, 5);
  CHECK(WaitFor([&] { const auto s = host.status(); return s.delay_auto && s.delay == rules::DelayFromRtt(int(std::lround(s.ping_ms))); }, 200));
  // Disconnect: a Bye; both Offline.
  joiner.Disconnect();
  CHECK(WaitState(joiner, State::kOffline, 500));
  CHECKF(WaitState(host, State::kOffline, 1000) || WaitState(host, State::kHosting, 10), "host state %s after the joiner's Bye",
         online::StateName(host.status().state));
  CHECK(Contains(host.status().event, "disconnected"));
  host.Stop();
  joiner.Stop();
}

// =====================================================================================================
// Refusals at the handshake
// =====================================================================================================

static void TestBuildDiffers() {
  if (!Group("handshake: build differs -> the joiner composes its own advice")) return;
  {
    Side hs("build_host"), js("build_join");
    hs.release = "netplay-v1.0.5";
    js.release = "dev";
    js.build = hs.build + 1;
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    host.Host(0);
    CHECK(WaitState(host, State::kHosting, 1000));
    joiner.Join(Addr(host.status().port));
    CHECK(WaitFor([&] { return Contains(joiner.status().event, rules::MismatchAdvice("dev", "netplay-v1.0.5")); }, 2000));
    const online::Status j = joiner.status();
    CHECK(j.state == State::kOffline);
    // carry 2b: the host-seat text (MismatchAdvice(host, joiner)) is never shown on the joiner
    CHECKF(!Contains(j.event, rules::MismatchAdvice("netplay-v1.0.5", "dev")), "joiner shows the host-seat text: '%s'", j.event.c_str());
    CHECK(rules::MismatchAdvice("dev", "netplay-v1.0.5") != rules::MismatchAdvice("netplay-v1.0.5", "dev"));  // the fixture tells them apart
    CHECKF(Contains(host.status().event, "Refused a player with a different build"), "host event '%s'", host.status().event.c_str());
    CHECKF(j.refusal == "build" && host.status().refusal == "build", "refusal %s / %s", j.refusal.c_str(), host.status().refusal.c_str());
    CHECK(host.status().state == State::kHosting);
  }
  {  // build 0 (unreadable) on both sides: refused kBuild all the same
    Side hs("build0_host"), js("build0_join");
    hs.build = 0;
    js.build = 0;
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    host.Host(0);
    CHECK(WaitState(host, State::kHosting, 1000));
    joiner.Join(Addr(host.status().port));
    CHECKF(WaitFor([&] { return joiner.status().state == State::kOffline && !joiner.status().event.empty(); }, 2000), "joiner %s '%s'",
           online::StateName(joiner.status().state), joiner.status().event.c_str());
    CHECKF(Contains(joiner.status().event, "could not read its own build"), "joiner event '%s'", joiner.status().event.c_str());
    CHECK(joiner.status().refusal == "build");
    // RL39 M1: the host's own line keeps Judge's text when a build is unreadable (never MismatchAdvice)
    const std::string kept = "Refused a player with a different build. One game could not read its own build - reinstall it from the newest release.";
    CHECKF(WaitFor([&] { return host.status().event == kept; }, 2000), "host event '%s'", host.status().event.c_str());
    CHECK(host.status().state == State::kHosting);
  }
  {  // DOA4_NP_TEST_BUILD_SALT=1 on the joiner (with a test dir): refused; the same map without a test dir: ignored
    Side hs("salt_host"), js("salt_join"), ks("salt_nodir");
    js.test_dir = js.dir / "ctl";
    fs::create_directories(js.test_dir);
    js.test["DOA4_NP_TEST_BUILD_SALT"] = "1";
    ks.test["DOA4_NP_TEST_BUILD_SALT"] = "1";
    online::Lobby host, joiner, nodir;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js) || !StartLobby(nodir, ks)) return;
    host.Host(0);
    CHECK(WaitState(host, State::kHosting, 1000));
    joiner.Join(Addr(host.status().port));
    CHECK(WaitFor([&] { return joiner.status().state == State::kOffline && !joiner.status().event.empty(); }, 2000));
    CHECKF(Contains(host.status().event, "different build"), "host event '%s'", host.status().event.c_str());
    nodir.Join(Addr(host.status().port));
    CHECK(host.status().refusal == "build");
    CHECKF(WaitState(nodir, State::kConnected, 2000), "the salt without a test dir was not ignored: %s '%s'",
           online::StateName(nodir.status().state), nodir.status().event.c_str());
  }
}

static void TestFilesDiffer() {
  if (!Group("handshake: files differ -> both name the group; a local problem is the joiner's own")) return;
  {  // DOA4_NP_TEST_FILES_SALT=chrone.afs on the joiner
    Side hs("files_host"), js("files_join");
    js.test_dir = js.dir / "ctl";
    fs::create_directories(js.test_dir);
    js.test["DOA4_NP_TEST_FILES_SALT"] = "chrone.afs";
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    host.Host(0);
    CHECK(WaitState(host, State::kHosting, 1000));
    joiner.Join(Addr(host.status().port));
    CHECK(WaitFor([&] { return joiner.status().state == State::kOffline && !joiner.status().event.empty(); }, 2000));
    CHECKF(Contains(joiner.status().event, "chrone.afs") && !Contains(joiner.status().event, "anm.afs"), "joiner event '%s'",
           joiner.status().event.c_str());
    CHECK(joiner.status().refusal == "files" && host.status().refusal == "files");
    CHECKF(Contains(host.status().event, "chrone.afs") && !Contains(host.status().event, "anm.afs"), "host event '%s'",
           host.status().event.c_str());
  }
  for (const char* value : {"unreadable", "missing"}) {  // carry 2g: the joiner's own unreadable / missing group
    Side hs("files_local_host"), js("files_local_join");
    js.files = "anm.afs=0123456789abcdef\nchrone.afs=" + std::string(value) + "\ndefault.xex=1111111111111111\n";
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    host.Host(0);
    CHECK(WaitState(host, State::kHosting, 1000));
    joiner.Join(Addr(host.status().port));
    CHECK(WaitFor([&] { return joiner.status().state == State::kOffline && !joiner.status().event.empty(); }, 2000));
    const std::string want = std::string("your game files: chrone.afs ") + (value[0] == 'u' ? "cannot be read" : "is missing");
    CHECKF(Contains(joiner.status().event, want), "joiner event '%s' (want '%s')", joiner.status().event.c_str(), want.c_str());
    CHECK(joiner.status().refusal == "files");
    CHECKF(!Contains(joiner.status().event, "both players need the same game files"), "joiner event blames the other side: '%s'",
           joiner.status().event.c_str());
  }
  {  // the host's own unreadable group: the host's event says so
    Side hs("files_hostlocal_host"), js("files_hostlocal_join");
    hs.files = "anm.afs=0123456789abcdef\nchrone.afs=unreadable\ndefault.xex=1111111111111111\n";
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    host.Host(0);
    CHECK(WaitState(host, State::kHosting, 1000));
    joiner.Join(Addr(host.status().port));
    // (the joiner is Offline before its Join is applied too: wait on the host's refusal, then on the joiner's event)
    CHECKF(WaitFor([&] { return Contains(host.status().event, "Refused"); }, 2000), "host event '%s'", host.status().event.c_str());
    CHECKF(Contains(host.status().event, "your game files: chrone.afs cannot be read"), "host event '%s'", host.status().event.c_str());
    CHECK(WaitFor([&] { return joiner.status().state == State::kOffline && !joiner.status().event.empty(); }, 1000));
    CHECKF(!Contains(joiner.status().event, "your game files"), "the joiner blames its own files: '%s'", joiner.status().event.c_str());
    CHECK(joiner.status().refusal == "files" && host.status().refusal == "files");
  }
}

static void TestBusy() {
  if (!Group("handshake: a third player is refused kBusy; the pair stays connected")) return;
  Side hs("busy_host"), js("busy_join"), ts("busy_third");
  online::Lobby host, joiner, third;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js) || !StartLobby(third, ts)) return;
  CHECK(ConnectPair(host, joiner));
  // final review R2-I3: the slot is held against a newcomer once the peer is confirmed (its first authenticated Pong)
  CHECK(WaitFor([&] { return host.status().ping_samples >= 1; }, 1500));
  const int samples = host.status().ping_samples;
  third.Join(Addr(host.status().port));
  CHECK(WaitFor([&] { return third.status().state == State::kOffline && !third.status().event.empty(); }, 2000));
  CHECKF(Contains(third.status().event, "already in an online session"), "third's event '%s'", third.status().event.c_str());
  CHECKF(third.status().refusal == "busy" && host.status().refusal == "busy" && joiner.status().refusal == "none", "refusal %s / %s / %s",
         third.status().refusal.c_str(), host.status().refusal.c_str(), joiner.status().refusal.c_str());
  CHECK(host.status().state == State::kConnected && joiner.status().state == State::kConnected);
  CHECK(host.status().peer_port == joiner.status().port);
  CHECK(WaitFor([&] { return host.status().ping_samples >= samples + 2; }, 1500));  // the pair still talks
}

// =====================================================================================================
// Tokens and sources
// =====================================================================================================

static void TestStaleToken() {
  if (!Group("tokens: after the Welcome a kPing with token 0 or another token is dropped (kToken), state unchanged")) return;
  Side js("stale_join");
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  FakePeer fake;
  joiner.Join(Addr(fake.sock.port));
  Rx hello;
  CHECK(fake.Wait(wire::Type::kHello, 1000, &hello));
  const uint32_t T = 0x7A11C0DEu;
  fake.pong_token = T;
  fake.Send(hello.from, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kNone, js.build, "dev\x01v2", "", T));
  CHECK(WaitState(joiner, State::kConnected, 1000));
  CHECKF(joiner.status().peer_release == "dev?v2", "peer_release '%s' (a received text is sanitised)", joiner.status().peer_release.c_str());
  SleepMs(100);
  const online::Status s0 = joiner.status();
  const uint16_t jp = s0.port;
  const Bytes ping = wire::EncodePing(wire::Ping{42});
  fake.Clear();
  fake.Send(jp, wire::Type::kPing, 0, ping);
  SleepMs(150);
  online::Status s1 = joiner.status();
  CHECKF(s1.dropped == s0.dropped + 1 && Drops(s1, wire::Drop::kToken) == Drops(s0, wire::Drop::kToken) + 1, "token 0: dropped %u -> %u",
         s0.dropped, s1.dropped);
  fake.Send(jp, wire::Type::kPing, 0, ping);  // no. 2 below uses another token; this one checks "one per packet" twice
  fake.Send(jp, wire::Type::kPing, T ^ 0x10, ping);
  SleepMs(150);
  online::Status s2 = joiner.status();
  CHECKF(s2.dropped == s1.dropped + 2 && Drops(s2, wire::Drop::kToken) == Drops(s1, wire::Drop::kToken) + 2, "dropped %u -> %u",
         s1.dropped, s2.dropped);
  CHECK(s2.state == State::kConnected);
  // no Pong went back for the dropped pings; the positive control: a ping with T gets one, and is not a drop
  int pong_ours = 0;
  for (const Rx& r : fake.Of(wire::Type::kPong)) {
    wire::Ping p;
    pong_ours += wire::DecodePing(r.body, &p) && p.t_ms == 42 ? 1 : 0;
  }
  CHECK(pong_ours == 0);
  fake.Send(jp, wire::Type::kPing, T, ping);
  CHECK(WaitFor([&] {
    for (const Rx& r : fake.Of(wire::Type::kPong)) {
      wire::Ping p;
      if (wire::DecodePing(r.body, &p) && p.t_ms == 42 && r.token == T) return true;
    }
    return false;
  }, 500));
  CHECK(joiner.status().dropped == s2.dropped);
}

// Spoofing (S2a): a packet that changes state is accepted only from the peer with its token. Host side: the host is in
// kStarting with a fake joiner; Leave, BootReply, Chunk and Ack each come once with a wrong token from the fake's own
// address (kToken) and once with the right token from a third socket (kSource): nothing changes. Then the real reply.
static uint32_t g_first_msg_id = 0;
static void TestSpoofHost() {
  if (!Group("spoofing, host side: BootReply/Ack/Leave/Chunk need the peer's address and token; then the real reply")) return;
  Side hs("spoof_host");
  hs.test["DOA4_NP_SEED"] = "7";  // no test dir: ignored
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  std::atomic<bool> stop_refused{false};
  hs.on_restart = nullptr;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  FakePeer fake;
  const uint32_t T = FakeJoin(fake, host, hs.build, "dev", /*delay_auto=*/0, /*delay_frames=*/200);
  CHECK(T != 0);
  CHECK(WaitState(host, State::kConnected, 500));
  // carry 2a: the joiner's delay preference (200) is clamped before it is logged
  CHECKF(hs.log.Count("delay preference 8") == 1, "no clamped delay preference line");
  CHECK(WaitCanStart(host));
  const uint16_t hp = host.status().port;
  host.StartSession();
  CHECK(WaitState(host, State::kStarting, 500));
  // collect the hand-off from the chunks (the fake does not ack: the host resends every 150 ms, which is fine)
  wire::ReliableReceiver rr;
  bool complete = false;
  WaitFor([&] {
    for (const Rx& r : fake.Of(wire::Type::kChunk)) {
      wire::Chunk c;
      wire::Ack a;
      if (r.token == T && wire::DecodeChunk(r.body, &c)) {
        if (!g_first_msg_id) g_first_msg_id = c.msg_id;
        complete = rr.OnChunk(c, &a) == wire::ReliableReceiver::Result::kComplete || complete;
      }
    }
    return complete;
  }, 1000);
  CHECK(complete);
  uint8_t type = 0;
  const Bytes msg = rr.Take(&type);
  handoff::Handoff h;
  CHECKF(type == wire::kMsgBoot && handoff::Unpack(msg, &h).empty(), "the boot message does not unpack");
  CHECK(h.seed != 7);  // the seed switch without a test dir is ignored
  CHECK(h.session_token != 0 && h.peer == Loop(fake.sock.port) && h.local_port == hp);

  Udp third;
  const online::Status s0 = host.status();
  auto spoof = [&](wire::Type t, const Bytes& body) {
    fake.Send(hp, t, T ^ 0x01000000u, body);  // the peer's address, a wrong token
    third.SendTo(hp, wire::Encode(t, T, body));  // the right token, a third address
  };
  spoof(wire::Type::kBootReply, BootReplyBody(h.session_token, 1, ""));
  wire::Ack ack;
  ack.msg_id = g_first_msg_id;
  ack.have = {~0ull, ~0ull, ~0ull, ~0ull};
  spoof(wire::Type::kAck, wire::EncodeAck(ack));
  spoof(wire::Type::kLeave, LeaveBody(10, wire::LeaveReason::kLeft));
  wire::Chunk ch;
  const Bytes payload(10, 1);
  ch.msg_id = 99;
  ch.msg_type = wire::kMsgBoot;
  ch.count = 1;
  ch.index = 0;
  ch.payload = payload;
  spoof(wire::Type::kChunk, wire::EncodeChunk(ch));
  spoof(wire::Type::kBye, Bytes{});
  SleepMs(300);
  const online::Status s1 = host.status();
  CHECKF(s1.state == State::kStarting, "state %s after the spoofs", online::StateName(s1.state));
  CHECK(hs.restarts == 0 && !fs::exists(hs.HandoffPath()));
  CHECKF(Drops(s1, wire::Drop::kToken) == Drops(s0, wire::Drop::kToken) + 5 && Drops(s1, wire::Drop::kSource) == Drops(s0, wire::Drop::kSource) + 5,
         "kToken %u -> %u, kSource %u -> %u", Drops(s0, wire::Drop::kToken), Drops(s1, wire::Drop::kToken), Drops(s0, wire::Drop::kSource),
         Drops(s1, wire::Drop::kSource));
  CHECK(s1.dropped == s0.dropped + 10);
  // fix round I-2: the right packet token but another body token (the hand-off's ^ 1): not this boot's yes
  fake.Send(hp, wire::Type::kBootReply, T, BootReplyBody(h.session_token ^ 1, 1, ""));
  SleepMs(300);
  CHECKF(host.status().state == State::kStarting, "state %s after a yes with the wrong hand-off token",
         online::StateName(host.status().state));
  CHECK(hs.restarts == 0 && !fs::exists(hs.HandoffPath()));
  // the real reply: the restart, once; the restart callback tries Stop on the I/O thread, which refuses (carry 2d)
  hs.on_restart = [&] { host.Stop(); };
  fake.Send(hp, wire::Type::kBootReply, T, BootReplyBody(h.session_token, 1, ""));
  CHECK(WaitFor([&] { return hs.restarts.load() == 1; }, 1000));
  CHECK(WaitState(host, State::kRestarting, 200));
  CHECK(fs::exists(hs.HandoffPath()));
  CHECKF(WaitFor([&] { return hs.log.Count("Stop called on the I/O thread") == 1; }, 500), "no refusal line for Stop from a callback");
  hs.on_restart = nullptr;
  fake.Send(hp, wire::Type::kBootReply, T, BootReplyBody(h.session_token, 1, ""));  // the joiner repeats it: still one restart
  SleepMs(300);
  CHECK(hs.restarts == 1);
  Bytes written;
  handoff::Handoff hw;
  CHECK(ReadFile(hs.HandoffPath(), &written) && handoff::Unpack(written, &hw).empty());
  CHECK(hw.role == handoff::Role::kHost && hw.session_token == h.session_token && hw.peer == Loop(fake.sock.port));
  host.Stop();  // from the main thread: works
  (void)stop_refused;
}

// carry 2a: msg_ids come from one per-process counter: a second host lobby in this process does not reuse the first's.
// Also: a BootReply whose ok is neither 0 nor 1 counts as a refusal, and its text is sanitised before it is shown.
static void TestMsgIdsAndSanitise() {
  if (!Group("msg ids from a per-process counter; BootReply ok/text sanitised")) return;
  Side hs("msgid_host");
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  FakePeer fake;
  // Task 5c: this joiner prefers Manual 0 (only logged by the host): 0 is below the 1-8 range, so the line says 1 (carry 2a)
  const uint32_t T = FakeJoin(fake, host, hs.build, "dev", /*delay_auto=*/0, /*delay_frames=*/0);
  CHECK(T != 0 && WaitCanStart(host));
  CHECKF(hs.log.Count("delay preference 1") == 1, "delay preference lines: 1 x%d, 0 x%d", hs.log.Count("delay preference 1"),
         hs.log.Count("delay preference 0"));
  const uint16_t hp = host.status().port;
  host.StartSession();
  Rx r;
  CHECK(fake.Wait(wire::Type::kChunk, 1000, &r));
  wire::Chunk c;
  CHECK(wire::DecodeChunk(r.body, &c));
  CHECKF(g_first_msg_id != 0 && c.msg_id != g_first_msg_id && c.msg_id > g_first_msg_id, "msg ids %u then %u", g_first_msg_id, c.msg_id);
  // the joiner "refuses" with ok = 2 and a text holding control characters
  fake.Send(hp, wire::Type::kBootReply, T, BootReplyBody(0, 2, "bad\x01\nreason"));
  CHECK(WaitState(host, State::kConnected, 1000));
  CHECKF(Contains(host.status().event, "bad??reason"), "event '%s'", host.status().event.c_str());
  CHECK(hs.restarts == 0 && !fs::exists(hs.HandoffPath()));
}

// Joiner side with a fake host: chunks with a wrong token or from a third address are dropped; a partial transfer with
// no chunk for 5 s is Reset (carry 2a), so the next transfer is taken; the reply, then the restart 700 ms later.
static void TestSpoofJoinerAndRxReset() {
  if (!Group("spoofing, joiner side; a stalled partial transfer is reset after 5 s; the joiner's restart timing")) return;
  Side js("spoofj_join");
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  FakePeer fake;
  joiner.Join(Addr(fake.sock.port));
  Rx hello;
  CHECK(fake.Wait(wire::Type::kHello, 1000, &hello));
  const uint32_t T = 0x51DE0001u;
  fake.pong_token = T;
  fake.Send(hello.from, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kNone, js.build, "dev", "", T));
  CHECK(WaitState(joiner, State::kConnected, 1000));
  const uint16_t jp = joiner.status().port;
  const uint32_t tok = 0xB007B007u;
  const Bytes msg = PackedHandoff(fake.sock.port, jp, tok);
  CHECK(!msg.empty());
  const std::vector<Bytes> chunks = Chunks(msg, 1000);
  CHECKF(chunks.size() >= 2, "the fixture hand-off needs >= 2 chunks (has %zu)", chunks.size());
  Udp third;
  const online::Status s0 = joiner.status();
  for (const Bytes& b : chunks) {
    fake.Send(jp, wire::Type::kChunk, T ^ 0x00010000u, b);
    third.SendTo(jp, wire::Encode(wire::Type::kChunk, T, b));
  }
  fake.Send(jp, wire::Type::kLeave, T ^ 1, LeaveBody(1, wire::LeaveReason::kLeft));
  third.SendTo(jp, wire::Encode(wire::Type::kLeave, T, LeaveBody(1, wire::LeaveReason::kLeft)));
  SleepMs(300);
  const online::Status s1 = joiner.status();
  CHECK(s1.state == State::kConnected && js.restarts == 0 && !fs::exists(js.HandoffPath()));
  CHECK(fake.Count(wire::Type::kBootReply) == 0 && fake.Count(wire::Type::kAck) == 0);
  const uint32_t n = uint32_t(chunks.size()) + 1;
  CHECKF(Drops(s1, wire::Drop::kToken) == Drops(s0, wire::Drop::kToken) + n && Drops(s1, wire::Drop::kSource) == Drops(s0, wire::Drop::kSource) + n,
         "kToken +%u kSource +%u (want +%u each)", Drops(s1, wire::Drop::kToken) - Drops(s0, wire::Drop::kToken),
         Drops(s1, wire::Drop::kSource) - Drops(s0, wire::Drop::kSource), n);
  // a partial transfer (first chunk of msg 1001), then silence for 5.5 s, then msg 1002 in full
  fake.Send(jp, wire::Type::kChunk, T, Chunks(msg, 1001)[0]);
  CHECK(fake.Wait(wire::Type::kAck, 500));
  SleepMs(5500);
  CHECKF(js.log.Count("partial transfer") == 1, "no reset line after 5 s without a chunk");
  fake.Clear();
  for (const Bytes& b : Chunks(msg, 1002)) fake.Send(jp, wire::Type::kChunk, T, b);
  Rx reply;
  CHECKF(fake.Wait(wire::Type::kBootReply, 1000, &reply), "no BootReply to the second transfer (the stalled one was not reset)");
  wire::BootReply br;
  CHECK(wire::DecodeBootReply(reply.body, &br) && br.ok == 1 && br.session_token == tok && reply.token == T);
  CHECK(WaitFor([&] { return js.restarts.load() == 1; }, 1500));
  const int64_t gap_ms = (js.restart_us.load() - reply.us) / 1000;
  CHECKF(gap_ms >= 700 - 5, "the joiner restarted %lld ms after its first reply (>= 700)", (long long)gap_ms);
  CHECKF(gap_ms < 1000, "the joiner restarted only %lld ms after its first reply", (long long)gap_ms);
  const int replies = fake.Count(wire::Type::kBootReply);
  CHECKF(replies >= 5 && replies <= 9, "%d replies in the 700 ms (every 100 ms)", replies);
  SleepMs(300);
  CHECK(fake.Count(wire::Type::kBootReply) == replies);  // none after the restart
  CHECK(js.restarts == 1 && joiner.status().state == State::kRestarting);
  Bytes written;
  handoff::Handoff hw;
  CHECK(ReadFile(js.HandoffPath(), &written) && handoff::Unpack(written, &hw).empty());
  CHECK(hw.role == handoff::Role::kJoiner && hw.local_port == jp && hw.peer == Loop(fake.sock.port) && hw.session_token == tok);
}

// =====================================================================================================
// Reach out, start, refusals of the start
// =====================================================================================================

static void TestReachOut() {
  if (!Group("reach out: the host punches the joiner's code while the joiner joins")) return;
  Side hs("reach_host"), js("reach_join");
  online::Lobby host, joiner;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  host.ReachOut(joiner.status().my_code);
  CHECKF(WaitFor([&] { return js.log.Count("punch") >= 1; }, 1000), "the joiner saw no punch from the host");
  joiner.Join(Addr(host.status().port));
  CHECK(WaitState(host, State::kConnected, 3000) && WaitState(joiner, State::kConnected, 3000));
}

struct Handoffs {
  Bytes host, joiner;
};
static Handoffs g_handoffs;

static void TestStartSession() {
  if (!Group("start session: both hand-offs written and equal where they must be; one restart each, the joiner's >= 700 ms later")) return;
  Side hs("start_host"), js("start_join");
  hs.test_dir = hs.dir / "ctl";
  fs::create_directories(hs.test_dir);
  hs.test["DOA4_NP_SEED"] = "12345678901";
  hs.test["DOA4_NP_DELAY"] = "6";
  online::Lobby host, joiner;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
  CHECK(ConnectPair(host, joiner));
  CHECK(WaitCanStart(host));
  CHECK(host.status().delay == 6);  // the switch is what Start would use
  const uint16_t hp = host.status().port, jp = joiner.status().port;
  host.StartSession();
  CHECK(WaitFor([&] { return hs.restarts.load() == 1 && js.restarts.load() == 1; }, 3000));
  CHECK(host.status().state == State::kRestarting && joiner.status().state == State::kRestarting);
  const int64_t reply_us = js.log.FirstUs("boot reply ok sent");
  CHECKF(reply_us > 0, "no 'boot reply ok sent' line on the joiner");
  CHECKF(js.restart_us.load() - reply_us >= 695'000, "joiner restart %lld ms after its reply", (long long)((js.restart_us.load() - reply_us) / 1000));
  CHECKF(hs.restart_us.load() >= reply_us, "the host restarted before the joiner's reply");
  SleepMs(1200);
  CHECK(hs.restarts == 1 && js.restarts == 1);
  Bytes hb, jb;
  handoff::Handoff h, j;
  CHECK(ReadFile(hs.HandoffPath(), &hb) && ReadFile(js.HandoffPath(), &jb));
  CHECK(handoff::Unpack(hb, &h).empty());
  CHECK(handoff::Unpack(jb, &j).empty());
  CHECK(h.build == j.build && h.build == hs.build.load());
  CHECK(h.release == j.release && h.release == hs.release);
  CHECK(h.delay == 6 && j.delay == 6);
  CHECK(h.seed == 12345678901ull && j.seed == h.seed);
  CHECK(h.session_token != 0 && j.session_token == h.session_token);
  CHECK(h.guest_settings == hs.guest && j.guest_settings == hs.guest);
  bool files_equal = h.files.size() == hs.save.size() && j.files.size() == hs.save.size();
  for (size_t i = 0; files_equal && i < hs.save.size(); ++i)
    files_equal = h.files[i].name == hs.save[i].name && h.files[i].data == hs.save[i].data && j.files[i].name == hs.save[i].name &&
                  j.files[i].data == hs.save[i].data;
  CHECK(files_equal);
  CHECK(h.role == handoff::Role::kHost && j.role == handoff::Role::kJoiner);
  CHECK(h.local_port == hp && j.local_port == jp);
  CHECK(h.peer == Loop(jp) && j.peer == Loop(hp));
  g_handoffs.host = hb;
  g_handoffs.joiner = jb;
  host.Stop();
  joiner.Stop();
}

// Task 5: the two players' import checksums meet in the lobby. A difference never refuses; each side's status says which case
// it is, and the hand-off carries the state to both, whoever holds the import. Real lobbies over the real transport.
static void OneSuitCase(const char* name, const std::string& host_suits, const std::string& joiner_suits, rules::SuitSession want,
                        uint8_t want_holders, const std::string& host_text, const std::string& joiner_text) {
  Side hs((std::string("suits_h_") + name).c_str()), js((std::string("suits_j_") + name).c_str());
  hs.suits = host_suits;
  js.suits = joiner_suits;
  online::Lobby host, joiner;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
  CHECK(ConnectPair(host, joiner));  // a positive control of "never refuses": they connected
  CHECK(WaitCanStart(host));
  CHECKF(host.status().refusal == "none" && joiner.status().refusal == "none", "%s: refusal %s / %s", name,
         host.status().refusal.c_str(), joiner.status().refusal.c_str());
  CHECKF(host.status().suits_text == host_text, "%s: host says '%s'", name, host.status().suits_text.c_str());
  CHECKF(joiner.status().suits_text == joiner_text, "%s: joiner says '%s'", name, joiner.status().suits_text.c_str());
  host.StartSession();
  CHECK(WaitFor([&] { return hs.restarts.load() == 1 && js.restarts.load() == 1; }, 3000));
  Bytes hb, jb;
  handoff::Handoff h, j;
  CHECK(ReadFile(hs.HandoffPath(), &hb) && ReadFile(js.HandoffPath(), &jb));
  CHECK(handoff::Unpack(hb, &h).empty() && handoff::Unpack(jb, &j).empty());
  CHECKF(h.suit_state == want && j.suit_state == want, "%s: hand-offs say %d and %d, want %d", name, int(h.suit_state),
         int(j.suit_state), int(want));
  CHECKF(h.suit_holders == want_holders && j.suit_holders == want_holders, "%s: hand-offs say holders %d and %d, want %d", name,
         int(h.suit_holders), int(j.suit_holders), int(want_holders));
  host.Stop();
  joiner.Stop();
}

static void TestSuitStates() {
  if (!Group("swimsuits: both sides' checksums make the state, in the status line and in both hand-offs; none of it refuses")) return;
  using rules::SuitSession;
  const std::string sha_a = "0123456789abcdef0123456789abcdef01234567", sha_b = "0123456789abcdef0123456789abcdef01234568";
  OneSuitCase("none", "", "", SuitSession::kNone, 0, "Swimsuits: neither player", "Swimsuits: neither player");
  OneSuitCase("same", sha_a, sha_a, SuitSession::kSame, 3, "Swimsuits: both", "Swimsuits: both");
  OneSuitCase("joiner", "", sha_a, SuitSession::kMixed, 2, "Swimsuits: only the other player", "Swimsuits: only you");
  OneSuitCase("host", sha_a, "", SuitSession::kMixed, 1, "Swimsuits: only you", "Swimsuits: only the other player");
  OneSuitCase("differ", sha_a, sha_b, SuitSession::kMixed, 3, "Swimsuits: both, from different imports",
              "Swimsuits: both, from different imports");
}

// Lockstep port B3: the host's netplay_worker_order text (Providers::worker_order) decides the hand-off's worker_order byte of
// both sides; the joiner's own provider is never asked. Real lobbies over the real transport, in the pattern of OneSuitCase.
static void OneWorkerOrderCase(const char* name, bool host_has, const std::string& host_text, bool joiner_has,
                               const std::string& joiner_text, uint8_t want, bool want_log) {
  Side hs((std::string("order_h_") + name).c_str()), js((std::string("order_j_") + name).c_str());
  hs.has_worker_order = host_has;
  hs.worker_order = host_text;
  js.has_worker_order = joiner_has;
  js.worker_order = joiner_text;
  online::Lobby host, joiner;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
  CHECK(ConnectPair(host, joiner));
  CHECK(WaitCanStart(host));
  host.StartSession();
  CHECK(WaitFor([&] { return hs.restarts.load() == 1 && js.restarts.load() == 1; }, 3000));
  Bytes hb, jb;
  handoff::Handoff h, j;
  CHECK(ReadFile(hs.HandoffPath(), &hb) && ReadFile(js.HandoffPath(), &jb));
  CHECK(handoff::Unpack(hb, &h).empty() && handoff::Unpack(jb, &j).empty());
  CHECKF(h.worker_order == want && j.worker_order == want, "%s: hand-offs say worker order %d and %d, want %d", name,
         int(h.worker_order), int(j.worker_order), int(want));
  const std::string line = "[doa4][NET] netplay_worker_order '" + host_text + "' is not lanes or serial: lanes";
  CHECKF(hs.log.Count(line) == (want_log ? 1 : 0), "%s: the host logged '%s' %d times", name, line.c_str(), hs.log.Count(line));
  CHECKF(hs.log.Count("netplay_worker_order") == (want_log ? 1 : 0), "%s: the host has %d lines naming netplay_worker_order", name,
         hs.log.Count("netplay_worker_order"));
  CHECKF(js.log.Count("netplay_worker_order") == 0, "%s: the joiner has %d lines naming netplay_worker_order", name,
         js.log.Count("netplay_worker_order"));
  host.Stop();
  joiner.Stop();
}

static void TestWorkerOrders() {
  if (!Group("worker order (B3): the host's text makes both hand-offs' byte; an unknown text is lanes and logged once")) return;
  OneWorkerOrderCase("serial", true, "serial", false, "", 1, false);
  OneWorkerOrderCase("lanes", true, "lanes", true, "serial", 0, false);       // the joiner's own value is never read
  OneWorkerOrderCase("none", false, "", true, "serial", 0, false);            // no provider: lanes, no log line
  OneWorkerOrderCase("Serial", true, "Serial", false, "", 0, true);           // not exact: lanes, and the line once
}

// M3: rollback window v5 negotiation — host writes rollback_window into the hand-off (0..kMaxRollbackWindow, or 0 when
// !rollback_supported); a rollback-capable joiner accepts; a plain joiner accepts 0 and refuses > 0 with
// kRollbackUnsupportedText without writing a hand-off.
static void TestRollbackWindowNegotiation() {
  if (!Group("rollback window (M3): host carries rollback_window; plain joiner refuses > 0 and accepts 0")) return;
  // 1. Both rollback-capable, host wants 6 (joiner's own provider says 2 -> ignored; host decides)
  {
    Side hs("rb_both_h"), js("rb_both_j");
    hs.rollback_supported = true;
    hs.has_rollback_window = true;
    hs.rollback_window = 6;
    js.rollback_supported = true;
    js.has_rollback_window = true;
    js.rollback_window = 2;
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    CHECK(ConnectPair(host, joiner));
    CHECK(WaitCanStart(host));
    host.StartSession();
    CHECK(WaitFor([&] { return hs.restarts.load() == 1 && js.restarts.load() == 1; }, 3000));
    Bytes hb, jb;
    handoff::Handoff h, j;
    CHECK(ReadFile(hs.HandoffPath(), &hb) && ReadFile(js.HandoffPath(), &jb));
    CHECK(handoff::Unpack(hb, &h).empty() && handoff::Unpack(jb, &j).empty());
    CHECKF(h.rollback_window == 6 && j.rollback_window == 6, "both: got host=%u joiner=%u, want 6", h.rollback_window, j.rollback_window);
    CHECK(hs.log.Count("rollback 6") >= 1);
    host.Stop();
    joiner.Stop();
  }
  // 2. Host rollback=6, plain joiner (rollback_supported=false) -> refused with kRollbackUnsupportedText, no hand-off written
  {
    Side hs("rb_refuse_h"), js("rb_refuse_j");
    hs.rollback_supported = true;
    hs.has_rollback_window = true;
    hs.rollback_window = 6;
    js.rollback_supported = false;
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    CHECK(ConnectPair(host, joiner));
    CHECK(WaitCanStart(host));
    host.StartSession();
    CHECK(WaitFor([&] {
      return host.status().state == State::kConnected && Contains(host.status().event, online::kRollbackUnsupportedText);
    }, 3000));
    CHECK(joiner.status().state == State::kConnected);
    CHECKF(Contains(joiner.status().event, online::kRollbackUnsupportedText), "joiner event '%s'", joiner.status().event.c_str());
    SleepMs(200);
    CHECK(hs.restarts.load() == 0 && js.restarts.load() == 0);
    CHECK(!fs::exists(hs.HandoffPath()) && !fs::exists(js.HandoffPath()));
    host.Stop();
    joiner.Stop();
  }
  // 3. Host rollback=0 (lockstep), plain joiner -> accepted cleanly
  {
    Side hs("rb_zero_h"), js("rb_zero_j");
    hs.rollback_supported = true;
    hs.has_rollback_window = true;
    hs.rollback_window = 0;
    js.rollback_supported = false;
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    CHECK(ConnectPair(host, joiner));
    CHECK(WaitCanStart(host));
    host.StartSession();
    CHECK(WaitFor([&] { return hs.restarts.load() == 1 && js.restarts.load() == 1; }, 3000));
    Bytes hb, jb;
    handoff::Handoff h, j;
    CHECK(ReadFile(hs.HandoffPath(), &hb) && ReadFile(js.HandoffPath(), &jb));
    CHECK(handoff::Unpack(hb, &h).empty() && handoff::Unpack(jb, &j).empty());
    CHECKF(h.rollback_window == 0 && j.rollback_window == 0, "zero: got host=%u joiner=%u, want 0", h.rollback_window, j.rollback_window);
    host.Stop();
    joiner.Stop();
  }
  // 4. Host clamps > kMaxRollbackWindow to 8, and !rollback_supported host forces 0
  {
    Side hs("rb_clamp_h"), js("rb_clamp_j");
    hs.rollback_supported = true;
    hs.has_rollback_window = true;
    hs.rollback_window = 99;
    js.rollback_supported = true;
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    CHECK(ConnectPair(host, joiner));
    CHECK(WaitCanStart(host));
    host.StartSession();
    CHECK(WaitFor([&] { return hs.restarts.load() == 1 && js.restarts.load() == 1; }, 3000));
    Bytes hb, jb;
    handoff::Handoff h, j;
    CHECK(ReadFile(hs.HandoffPath(), &hb) && ReadFile(js.HandoffPath(), &jb));
    CHECK(handoff::Unpack(hb, &h).empty() && handoff::Unpack(jb, &j).empty());
    CHECKF(h.rollback_window == handoff::kMaxRollbackWindow && j.rollback_window == handoff::kMaxRollbackWindow,
           "clamp: got host=%u joiner=%u, want %u", h.rollback_window, j.rollback_window, handoff::kMaxRollbackWindow);
    host.Stop();
    joiner.Stop();
  }
  {
    Side hs("rb_plain_h"), js("rb_plain_j");
    hs.rollback_supported = false;
    hs.has_rollback_window = true;
    hs.rollback_window = 6;
    js.rollback_supported = false;
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    CHECK(ConnectPair(host, joiner));
    CHECK(WaitCanStart(host));
    host.StartSession();
    CHECK(WaitFor([&] { return hs.restarts.load() == 1 && js.restarts.load() == 1; }, 3000));
    Bytes hb, jb;
    handoff::Handoff h, j;
    CHECK(ReadFile(hs.HandoffPath(), &hb) && ReadFile(js.HandoffPath(), &jb));
    CHECK(handoff::Unpack(hb, &h).empty() && handoff::Unpack(jb, &j).empty());
    CHECKF(h.rollback_window == 0 && j.rollback_window == 0, "plain host: got host=%u joiner=%u, want 0", h.rollback_window, j.rollback_window);
    host.Stop();
    joiner.Stop();
  }
}

// A session process shows the state its hand-off carries and sends no checksum (like files: the lobby has compared).
static void TestSuitsInSession() {
  if (!Group("swimsuits: a session process reads the state from the hand-off, and its Hello carries no checksum")) return;
  Side s("suits_session");
  s.suits = "0123456789abcdef0123456789abcdef01234567";
  FakePeer fake;
  online::Lobby lobby;
  handoff::Handoff h;
  h.build = s.build.load();
  h.release = "dev";
  h.role = handoff::Role::kJoiner;
  h.delay = 3;
  h.local_port = DeadPort();
  h.peer = Loop(fake.sock.port);
  h.session_token = 0x51A7E000u;
  h.seed = 1;
  h.guest_settings = GuestText();
  h.suit_state = rules::SuitSession::kMixed;
  h.suit_holders = 2;  // only the joiner (this side) has an import
  std::string error;
  CHECKF(lobby.StartInSession(s.P(), LoopCfg(), h, [](int32_t, wire::LeaveReason) {}, &error), "StartInSession: %s", error.c_str());
  Rx hello;
  CHECK(fake.Wait(wire::Type::kHello, 1000, &hello));
  wire::Hello m;
  CHECK(wire::DecodeHello(hello.body, &m));
  CHECK(m.session_token == h.session_token);
  CHECKF(m.suits.empty(), "a session Hello carried '%s'", m.suits.c_str());
  CHECKF(lobby.status().suits_text == "Swimsuits: only one player, or different imports", "status says '%s'",
         lobby.status().suits_text.c_str());
  lobby.Stop();
}

// The lobby keeps no checksum of a player who left: a new joiner without suits is not told the old one's.
static void TestSuitsForgotten() {
  if (!Group("swimsuits: the status line goes with the peer")) return;
  Side hs("suits_gone");
  hs.suits = "0123456789abcdef0123456789abcdef01234567";
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  CHECKF(host.status().suits_text.empty(), "hosting alone says '%s'", host.status().suits_text.c_str());
  FakePeer f;
  CHECK(FakeJoin(f, host, hs.build.load(), "dev", 1, 2) != 0);
  CHECK(WaitState(host, State::kConnected, 1000));
  CHECKF(host.status().suits_text == "Swimsuits: only you", "connected says '%s'", host.status().suits_text.c_str());
  host.Disconnect();
  CHECK(WaitFor([&] { return host.status().state == State::kOffline; }, 1000));
  CHECKF(host.status().suits_text.empty(), "after leaving: '%s'", host.status().suits_text.c_str());
  host.Stop();
}

// An accepted joiner learns the host's checksum from the Welcome (a refusal carries none); the Welcome stays within the Hello's size.
static void TestWelcomeCarriesSuits() {
  if (!Group("swimsuits: the Welcome that accepts a joiner carries the host's checksum, a refusal does not")) return;
  Side hs("suits_welcome");
  hs.suits = "0123456789abcdef0123456789abcdef01234567";
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  SleepMs(100);
  FakePeer bad;
  bad.Send(host.status().port, wire::Type::kHello, 0, HelloBody(hs.build.load() + 1, "dev", kFilesText));
  Rx r;
  CHECK(bad.Wait(wire::Type::kWelcome, 1000, &r));
  wire::Welcome w;
  CHECK(wire::DecodeWelcome(r.body, &w) && w.refusal == wire::Refusal::kBuild);
  CHECKF(w.suits.empty(), "a refusal carried '%s'", w.suits.c_str());
  FakePeer good;
  good.Send(host.status().port, wire::Type::kHello, 0, HelloBody(hs.build.load(), "dev", kFilesText));
  Rx r2;
  CHECK(good.Wait(wire::Type::kWelcome, 1000, &r2));
  wire::Welcome w2;
  CHECK(wire::DecodeWelcome(r2.body, &w2) && w2.refusal == wire::Refusal::kNone);
  CHECKF(w2.suits == hs.suits, "the accepting Welcome carried '%s'", w2.suits.c_str());
  CHECKF(r2.body.size() + wire::kHeaderBytes <= HelloBody(hs.build.load(), "dev", kFilesText).size() + wire::kHeaderBytes,
         "the accepting Welcome of %zu bytes is larger than the Hello", r2.body.size() + wire::kHeaderBytes);
  host.Stop();

  // The size rule counts the checksum: a Hello smaller than the Welcome with the checksum gets no reply at all, never a larger one.
  Side tiny("suits_welcome_tiny");
  tiny.files = "a=1\n";
  tiny.suits = hs.suits;
  online::Lobby host2;
  if (!StartLobby(host2, tiny)) return;
  host2.Host(0);
  CHECK(WaitState(host2, State::kHosting, 1000));
  SleepMs(100);
  FakePeer small;
  const Bytes hello = wire::Encode(wire::Type::kHello, 0, HelloBody(tiny.build.load(), "dev", tiny.files));
  CHECK(hello.size() < 70);  // the Welcome: 12 + 1 + 8 + 5 + 2 + 4 + 2 + 40 = 74 bytes
  small.Send(host2.status().port, wire::Type::kHello, 0, HelloBody(tiny.build.load(), "dev", tiny.files));
  SleepMs(300);
  CHECK(small.Of(wire::Type::kWelcome).empty());
  host2.Stop();
}

static void TestJoinerRefusesBoot() {
  if (!Group("start session: the joiner refuses (its build changed) -> host stays Connected with its reason")) return;
  Side hs("refuse_host"), js("refuse_join");
  online::Lobby host, joiner;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
  CHECK(ConnectPair(host, joiner));
  CHECK(WaitCanStart(host));
  js.build = js.build + 1;
  host.StartSession();
  CHECK(WaitFor([&] { return Contains(host.status().event, "different build"); }, 3000));
  CHECKF(host.status().state == State::kConnected, "host state %s", online::StateName(host.status().state));
  CHECK(joiner.status().state == State::kConnected);
  SleepMs(900);
  CHECK(hs.restarts == 0 && js.restarts == 0);
  CHECK(!fs::exists(hs.HandoffPath()) && !fs::exists(js.HandoffPath()));
}

static void TestJoinerSilent() {
  if (!Group("start session: the joiner is silent -> the host is Connected again after 15 s with 'did not answer'")) return;
  Side hs("silent_host"), js("silent_join");
  online::Lobby host, joiner;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
  CHECK(ConnectPair(host, joiner));
  CHECK(WaitCanStart(host));
  joiner.transport().Stop();
  const int64_t t0 = NowUs();
  host.StartSession();
  CHECK(WaitState(host, State::kStarting, 500));
  CHECK(WaitFor([&] { return host.status().state != State::kStarting; }, 16500));
  const int64_t ms = (NowUs() - t0) / 1000;
  std::printf("info: silent joiner: the host left kStarting after %lld ms\n", (long long)ms);
  CHECKF(ms >= 14500 && ms <= 15500, "after %lld ms (15 s +- 0.5 s)", (long long)ms);
  CHECKF(host.status().state == State::kConnected && Contains(host.status().event, "did not answer"), "host %s '%s'",
         online::StateName(host.status().state), host.status().event.c_str());
  CHECK(hs.restarts == 0 && !fs::exists(hs.HandoffPath()));
}

static void TestStartRefusals() {
  if (!Group("start session: no save, or a save over the hand-off limit -> refused before anything is sent")) return;
  Side hs("nosave_host");
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  FakePeer fake;
  CHECK(FakeJoin(fake, host, hs.build) != 0 && WaitCanStart(host));
  {
    std::lock_guard<std::mutex> lock(hs.save_mu);
    hs.save_error = "ups.dat cannot be read (sharing violation)";
  }
  host.StartSession();
  CHECK(WaitFor([&] { return Contains(host.status().event, "ups.dat cannot be read (sharing violation)"); }, 1000));
  CHECK(host.status().state == State::kConnected);
  {
    std::lock_guard<std::mutex> lock(hs.save_mu);
    hs.save_error.clear();
    hs.save.clear();
    for (int i = 0; i < 17; ++i) hs.save.push_back(handoff::File{kPre + "00000001/f" + std::to_string(i) + ".dat", Bytes(10, uint8_t(i))});
  }
  host.StartSession();
  CHECK(WaitFor([&] { return Contains(host.status().event, "hand-off limit"); }, 1000));
  CHECKF(Contains(host.status().event, "17") && Contains(host.status().event, "16"), "event '%s'", host.status().event.c_str());
  CHECK(host.status().state == State::kConnected);
  SleepMs(300);
  CHECK(fake.Count(wire::Type::kChunk) == 0);
  CHECK(hs.restarts == 0 && !fs::exists(hs.HandoffPath()));
  // positive control: with a good save the same fake gets chunks (so "no chunk" above was the refusal)
  {
    std::lock_guard<std::mutex> lock(hs.save_mu);
    hs.save = SaveFixture();
  }
  host.StartSession();
  CHECK(fake.Wait(wire::Type::kChunk, 1000));
}

// =====================================================================================================
// The session process
// =====================================================================================================

static void TestSession() {
  if (!Group("session: two processes from the hand-offs reach kInSession; kGekko flows; Leave ends it once")) return;
  handoff::Handoff H, J;
  CHECK(!g_handoffs.host.empty() && handoff::Unpack(g_handoffs.host, &H).empty() && handoff::Unpack(g_handoffs.joiner, &J).empty());
  if (g_handoffs.host.empty()) return;
  Side hs("sess_host"), js("sess_join");
  std::mutex mu;
  std::vector<std::pair<int32_t, wire::LeaveReason>> left_h, left_j;
  online::Lobby host, joiner;
  std::string e;
  const int64_t t0 = NowUs();
  CHECKF(host.StartInSession(hs.P(), LoopCfg(), H, [&](int32_t f, wire::LeaveReason r) {
    std::lock_guard<std::mutex> lock(mu);
    left_h.emplace_back(f, r);
  }, &e), "host StartInSession: %s", e.c_str());
  CHECK(host.status().port == H.local_port);
  CHECK(host.status().state == State::kConnecting);
  // before the joiner is back: an early kGekko (gekko_early, not a drop), a Hello with the token from another address
  // (kSource, never taken: carry 2c), a Hello with another token (Welcome kSession, kToken)
  Udp third;
  third.SendTo(H.local_port, wire::Encode(wire::Type::kGekko, H.session_token, Bytes{1, 2, 3}));
  third.SendTo(H.local_port, wire::Encode(wire::Type::kHello, H.session_token, HelloBody(H.build, "dev", "", 1, 2, H.session_token)));
  const Bytes wrong_hello = wire::Encode(wire::Type::kHello, H.session_token + 1, HelloBody(H.build, "dev", kFilesText, 1, 2, H.session_token + 1));
  third.SendTo(H.local_port, wrong_hello);
  Bytes got;
  bool welcome_session = false;
  WaitFor([&] {
    Bytes d;
    while (third.Recv(5, &d)) {
      wire::Packet pk;
      wire::Welcome w;
      if (wire::Decode(d, &pk) == wire::Drop::kNone && pk.type == wire::Type::kWelcome && wire::DecodeWelcome(pk.body, &w) &&
          w.refusal == wire::Refusal::kSession && d.size() <= wrong_hello.size())
        welcome_session = true;
    }
    return welcome_session;
  }, 1000);
  CHECK(welcome_session);
  SleepMs(100);
  online::Status s = host.status();
  CHECKF(s.gekko_early == 1 && Drops(s, wire::Drop::kSource) == 1 && Drops(s, wire::Drop::kToken) == 1 && s.dropped == 2,
         "gekko_early %u kSource %u kToken %u dropped %u", s.gekko_early, Drops(s, wire::Drop::kSource), Drops(s, wire::Drop::kToken), s.dropped);
  CHECK(s.state == State::kConnecting);
  CHECK(hs.log.Count("another address") == 1);
  // the joiner comes back 5 s after the host
  while (NowUs() - t0 < 5'000'000) SleepMs(10);
  CHECKF(joiner.StartInSession(js.P(), LoopCfg(), J, [&](int32_t f, wire::LeaveReason r) {
    std::lock_guard<std::mutex> lock(mu);
    left_j.emplace_back(f, r);
  }, &e), "joiner StartInSession: %s", e.c_str());
  CHECK(WaitFor([&] { return host.status().state == State::kInSession && joiner.status().state == State::kInSession; },
                int(7000 - (NowUs() - t0) / 1000)));
  std::printf("info: session: both in session %lld ms after the host started\n", (long long)((NowUs() - t0) / 1000));
  CHECK(host.status().is_host && !joiner.status().is_host);
  // GekkoNet traffic flows
  CHECK(host.transport().PushGekko(Bytes{9, 8, 7}));
  CHECK(WaitFor([&] { return joiner.transport().PopGekko(&got); }, 1000) && got == (Bytes{9, 8, 7}));
  CHECK(WaitFor([&] { return host.status().ping_samples >= 2 && joiner.status().ping_samples >= 2; }, 2000));
  // a third socket's kGekko with the right token: kSource at the joiner
  const uint32_t src0 = Drops(joiner.status(), wire::Drop::kSource);
  third.SendTo(J.local_port, wire::Encode(wire::Type::kGekko, J.session_token, Bytes{1}));
  SleepMs(150);
  CHECK(Drops(joiner.status(), wire::Drop::kSource) == src0 + 1);
  CHECK(!joiner.transport().PopGekko(&got));
  // Leave: on_peer_left once on the joiner, nothing on the host
  host.SendLeave(1234, wire::LeaveReason::kLeft);
  CHECK(WaitFor([&] { std::lock_guard<std::mutex> lock(mu); return !left_j.empty(); }, 1000));
  SleepMs(500);
  {
    std::lock_guard<std::mutex> lock(mu);
    CHECKF(left_j.size() == 1, "on_peer_left ran %zu times on the joiner", left_j.size());
    if (!left_j.empty()) CHECK(left_j[0].first == 1234 && left_j[0].second == wire::LeaveReason::kLeft);
    CHECK(left_h.empty());
  }
  host.Stop();
  joiner.Stop();
}

// Task 15 G2: a session closed by the player (np::Shutdown) quits through Lobby::QuitSession: the Leave (kLeft) goes out
// BEFORE the transport stops, repeated, within a bounded wait (<= 150 ms), so the other side ends at once instead of after
// its 10 s limit.
static void TestSessionQuit() {
  if (!Group("session quit: the Leave reaches the other side before the transport stops, within 150 ms")) return;
  handoff::Handoff H, J;
  CHECK(!g_handoffs.host.empty() && handoff::Unpack(g_handoffs.host, &H).empty() && handoff::Unpack(g_handoffs.joiner, &J).empty());
  if (g_handoffs.host.empty()) return;
  Side hs("quit_host"), js("quit_join");
  std::mutex mu;
  std::vector<std::pair<int32_t, wire::LeaveReason>> left_h;
  online::Lobby host, joiner;
  std::string e;
  CHECKF(host.StartInSession(hs.P(), LoopCfg(), H, [&](int32_t f, wire::LeaveReason r) {
    std::lock_guard<std::mutex> lock(mu);
    left_h.emplace_back(f, r);
  }, &e), "host StartInSession: %s", e.c_str());
  CHECKF(joiner.StartInSession(js.P(), LoopCfg(), J, [](int32_t, wire::LeaveReason) {}, &e), "joiner StartInSession: %s", e.c_str());
  CHECK(WaitFor([&] { return host.status().state == State::kInSession && joiner.status().state == State::kInSession; }, 7000));
  const int64_t t0 = NowUs();
  const int sent = joiner.QuitSession(4500, 150);
  const int64_t took_ms = (NowUs() - t0) / 1000;
  std::printf("info: session quit: QuitSession returned %d after %lld ms\n", sent, (long long)took_ms);
  CHECKF(sent == 3, "QuitSession: %d of 3 sends handed to the socket (%lld ms)", sent, (long long)took_ms);
  CHECKF(took_ms <= 200, "QuitSession took %lld ms (bound 150 ms + scheduling)", (long long)took_ms);
  CHECK(WaitFor([&] { std::lock_guard<std::mutex> lock(mu); return !left_h.empty(); }, 1000));
  {
    std::lock_guard<std::mutex> lock(mu);
    CHECKF(left_h.size() == 1, "on_peer_left ran %zu times on the host", left_h.size());
    if (!left_h.empty()) CHECK(left_h[0].first == 4500 && left_h[0].second == wire::LeaveReason::kLeft);
  }
  host.Stop();
  joiner.Stop();
}

// Review M1: a Leave already queued (here a desync's) is not replaced by QuitSession's kLeft: its reason and frame reach
// the other side, and QuitSession only waits for it to go out.
static void TestSessionQuitPending() {
  if (!Group("session quit keeps a pending Leave's reason")) return;
  handoff::Handoff H, J;
  CHECK(!g_handoffs.host.empty() && handoff::Unpack(g_handoffs.host, &H).empty() && handoff::Unpack(g_handoffs.joiner, &J).empty());
  if (g_handoffs.host.empty()) return;
  Side hs("quitp_host"), js("quitp_join");
  std::mutex mu;
  std::vector<std::pair<int32_t, wire::LeaveReason>> left_h;
  online::Lobby host, joiner;
  std::string e;
  CHECKF(host.StartInSession(hs.P(), LoopCfg(), H, [&](int32_t f, wire::LeaveReason r) {
    std::lock_guard<std::mutex> lock(mu);
    left_h.emplace_back(f, r);
  }, &e), "host StartInSession: %s", e.c_str());
  CHECKF(joiner.StartInSession(js.P(), LoopCfg(), J, [](int32_t, wire::LeaveReason) {}, &e), "joiner StartInSession: %s", e.c_str());
  CHECK(WaitFor([&] { return host.status().state == State::kInSession && joiner.status().state == State::kInSession; }, 7000));
  joiner.SendLeave(3000, wire::LeaveReason::kDesync);
  const int sent = joiner.QuitSession(4500, 150);
  CHECKF(sent == 3, "QuitSession with a pending Leave: %d of 3 sends", sent);
  CHECK(WaitFor([&] { std::lock_guard<std::mutex> lock(mu); return !left_h.empty(); }, 1000));
  {
    std::lock_guard<std::mutex> lock(mu);
    CHECKF(!left_h.empty() && left_h[0].first == 3000 && left_h[0].second == wire::LeaveReason::kDesync,
           "the host got Leave(%d, reason %d), want (3000, desync)", left_h.empty() ? -9 : left_h[0].first,
           left_h.empty() ? -9 : int(left_h[0].second));
  }
  host.Stop();
  joiner.Stop();
}

static void TestSessionSpoof() {
  if (!Group("session spoofing: Leave/Bye need the peer's address and token; a negative frame is clamped to -1")) return;
  Side ss("sspoof");
  FakePeer fake;
  handoff::Handoff h;
  h.build = 1;
  h.release = "dev";
  h.role = handoff::Role::kHost;
  h.delay = 2;
  h.local_port = DeadPort();
  h.peer = Loop(fake.sock.port);
  h.session_token = 0x5E55AAAAu;
  h.seed = 1;
  h.guest_settings = GuestText();
  std::mutex mu;
  std::vector<std::pair<int32_t, wire::LeaveReason>> left;
  online::Lobby lobby;
  std::string e;
  CHECKF(lobby.StartInSession(ss.P(), LoopCfg(), h, [&](int32_t f, wire::LeaveReason r) {
    std::lock_guard<std::mutex> lock(mu);
    left.emplace_back(f, r);
  }, &e), "StartInSession: %s", e.c_str());
  const uint16_t lp = h.local_port;
  CHECK(fake.Wait(wire::Type::kHello, 1000));  // the session's Hello reaches the hand-off's peer
  fake.pong_token = h.session_token;
  fake.Send(lp, wire::Type::kHello, h.session_token, HelloBody(1, "dev", "", 1, 2, h.session_token));
  CHECK(WaitState(lobby, State::kInSession, 1000));
  Udp third;
  const online::Status s0 = lobby.status();
  fake.Send(lp, wire::Type::kLeave, h.session_token ^ 4, LeaveBody(5, wire::LeaveReason::kDesync));
  third.SendTo(lp, wire::Encode(wire::Type::kLeave, h.session_token, LeaveBody(5, wire::LeaveReason::kDesync)));
  fake.Send(lp, wire::Type::kBye, h.session_token ^ 4, Bytes{});
  third.SendTo(lp, wire::Encode(wire::Type::kBye, h.session_token, Bytes{}));
  SleepMs(300);
  const online::Status s1 = lobby.status();
  {
    std::lock_guard<std::mutex> lock(mu);
    CHECKF(left.empty(), "a spoofed Leave/Bye called on_peer_left (%zu)", left.size());
  }
  CHECK(s1.state == State::kInSession);
  CHECK(Drops(s1, wire::Drop::kToken) == Drops(s0, wire::Drop::kToken) + 2 && Drops(s1, wire::Drop::kSource) == Drops(s0, wire::Drop::kSource) + 2);
  fake.Send(lp, wire::Type::kLeave, h.session_token, LeaveBody(-5, wire::LeaveReason::kDesync));
  CHECK(WaitFor([&] { std::lock_guard<std::mutex> lock(mu); return !left.empty(); }, 1000));
  fake.Send(lp, wire::Type::kBye, h.session_token, Bytes{});
  fake.Send(lp, wire::Type::kLeave, h.session_token, LeaveBody(9, wire::LeaveReason::kLeft));
  SleepMs(300);
  std::lock_guard<std::mutex> lock(mu);
  CHECKF(left.size() == 1, "on_peer_left ran %zu times", left.size());
  if (!left.empty()) CHECKF(left[0].first == -1 && left[0].second == wire::LeaveReason::kDesync, "frame %d reason %d", left[0].first, int(left[0].second));
}

// =====================================================================================================
// The frame-0 Leave (lockstep port Phase C fix, ledger L72; pair c10_refuse): an end before the other game's session
// process is seen must still reach it. A Leave asked for while the peer is unseen is kept (Status::leave_kept) and sent
// again when the peer becomes seen and with each session Hello, for Providers::leave_keep_ms (kLeaveKeepMs = 10 s).
// =====================================================================================================
struct LeftLog {
  std::mutex mu;
  std::vector<std::pair<int32_t, wire::LeaveReason>> v;
  int64_t first_us = 0;
  std::function<void(int32_t, wire::LeaveReason)> Fn() {
    return [this](int32_t f, wire::LeaveReason r) {
      std::lock_guard<std::mutex> lock(mu);
      if (v.empty()) first_us = NowUs();
      v.emplace_back(f, r);
    };
  }
  size_t Size() {
    std::lock_guard<std::mutex> lock(mu);
    return v.size();
  }
};

static const char kLeaveWentLog[] = "the Leave went to the other player's game when it came (";
static const char kLeaveLostLog[] = ": the Leave was not delivered";

// (1) the host ends first / (2) the joiner ends first: the side that ends asks for Leave(0, worker order) before the
// other side's session process exists; that one starts 300 ms later and must end `peer left` with it.
static void OneEarlyLeave(bool host_ends) {
  const char* name = host_ends ? "host ends first" : "joiner ends first";
  handoff::Handoff H, J;
  CHECK(!g_handoffs.host.empty() && handoff::Unpack(g_handoffs.host, &H).empty() && handoff::Unpack(g_handoffs.joiner, &J).empty());
  if (g_handoffs.host.empty()) return;
  const handoff::Handoff& E = host_ends ? H : J;  // the side that ends
  const handoff::Handoff& L = host_ends ? J : H;  // the side that comes later
  Side es(host_ends ? "early_host" : "early_join"), ls(host_ends ? "late_join" : "late_host");
  LeftLog left_e, left_l;
  online::Lobby ender, later;
  std::string e;
  CHECKF(ender.StartInSession(es.P(), LoopCfg(), E, left_e.Fn(), &e), "%s: StartInSession of the side that ends: %s", name, e.c_str());
  const int64_t t_end = NowUs();
  ender.SendLeave(0, wire::LeaveReason::kWorkerOrder);
  // (5) a Leave asked for while the peer is unseen is kept
  CHECKF(WaitFor([&] { return ender.status().leave_kept; }, 200), "%s: Status::leave_kept never true after a Leave while unseen", name);
  const bool three = WaitFor([&] { return ender.status().leave_sends >= 3; }, 250);
  std::printf("info: frame-0 Leave, %s: the 3 immediate sends were handed to the socket %lld ms after SendLeave (leave_sends %llu)\n",
              name, (long long)((NowUs() - t_end) / 1000), (unsigned long long)ender.status().leave_sends);
  CHECKF(three, "%s: the 3 immediate Leave sends did not happen within 250 ms", name);
  while (NowUs() - t_end < 300'000) SleepMs(2);
  const int64_t t_late = NowUs();
  CHECKF(later.StartInSession(ls.P(), LoopCfg(), L, left_l.Fn(), &e), "%s: StartInSession of the later side: %s", name, e.c_str());
  const bool got = WaitFor([&] { return left_l.Size() >= 1; }, 2000);
  {
    std::lock_guard<std::mutex> lock(left_l.mu);
    std::printf("info: frame-0 Leave, %s: the later side's on_peer_left ran %zu times within 2 s of its start%s%lld ms)\n", name,
                left_l.v.size(), got ? " (the first " : " (", got ? (long long)((left_l.first_us - t_late) / 1000) : -1LL);
  }
  CHECKF(got, "%s: the later side's on_peer_left ran %zu times within 2 s of its start (want 1)", name, left_l.Size());
  SleepMs(500);
  {
    std::lock_guard<std::mutex> lock(left_l.mu);
    CHECKF(left_l.v.size() == (got ? 1u : 0u) && (!got || (left_l.v[0].first == 0 && left_l.v[0].second == wire::LeaveReason::kWorkerOrder)),
           "%s: the later side got %zu on_peer_left calls, the first (%d, reason %d); want one, (0, worker order)", name, left_l.v.size(),
           left_l.v.empty() ? -9 : left_l.v[0].first, left_l.v.empty() ? -9 : int(left_l.v[0].second));
  }
  CHECKF(left_e.Size() == 0, "%s: the side that ended got on_peer_left %zu times (want none)", name, left_e.Size());
  // (5) delivered: no longer kept; one log line names the delay
  CHECKF(WaitFor([&] { return !ender.status().leave_kept; }, 1000), "%s: Status::leave_kept still true after the Leave went", name);
  CHECKF(es.log.Count(kLeaveWentLog) == 1 && es.log.Count(kLeaveLostLog) == 0, "%s: log lines went %d, not delivered %d", name,
         es.log.Count(kLeaveWentLog), es.log.Count(kLeaveLostLog));
  CHECK(later.status().state == State::kInSession && ender.status().state == State::kInSession);
  ender.Stop();
  later.Stop();
}

static void TestEarlyLeave() {
  if (!Group("frame-0 Leave: a Leave asked for before the other game is seen reaches it when it comes (host first, joiner first)")) return;
  OneEarlyLeave(true);
  OneEarlyLeave(false);
}

// (3) the bound: a kept Leave is sent again while kept, stops after the keep (a test keep of 3000 ms, round 2 F8; the
// shipped value is pinned by the first two checks), and a peer that starts after it gets nothing. Round 2 F7: the lobby
// idles 1 s before the Leave, so a keep counted from the lobby's start (not from the request) ends 1 s early and fails.
static void TestEarlyLeaveBound() {
  if (!Group("frame-0 Leave: a kept Leave stops after the keep; a peer that comes later gets nothing")) return;
  CHECKF(online::kLeaveKeepMs == 10000, "kLeaveKeepMs = %u, want 10000", online::kLeaveKeepMs);
  CHECKF(online::Providers{}.leave_keep_ms == online::kLeaveKeepMs, "Providers::leave_keep_ms defaults to %u", online::Providers{}.leave_keep_ms);
  handoff::Handoff H, J;
  CHECK(!g_handoffs.host.empty() && handoff::Unpack(g_handoffs.host, &H).empty() && handoff::Unpack(g_handoffs.joiner, &J).empty());
  if (g_handoffs.host.empty()) return;
  Side hs("bound_host"), js("bound_join");
  hs.leave_keep_ms = 3000;
  LeftLog left_h, left_j;
  online::Lobby host, joiner;
  std::string e;
  CHECKF(host.StartInSession(hs.P(), LoopCfg(), H, left_h.Fn(), &e), "host StartInSession: %s", e.c_str());
  SleepMs(1000);  // F7: the lobby idles before the Leave; the keep counts from the request
  const int64_t t_end = NowUs();
  host.SendLeave(0, wire::LeaveReason::kWorkerOrder);
  SleepMs(1000);  // inside the keep: still kept, and sent again with the session Hellos
  const online::Status in = host.status();
  CHECKF(in.leave_kept, "1 s into a 3 s keep: Status::leave_kept is false");
  CHECKF(in.leave_sends > 3, "1 s into a 3 s keep: %llu Leave sends (want more than the 3 immediate ones)", (unsigned long long)in.leave_sends);
  const bool gone = WaitFor([&] { return !host.status().leave_kept; }, 4000);
  const long long gone_ms = (long long)((NowUs() - t_end) / 1000);
  std::printf("info: frame-0 Leave, bound: kept for %lld ms after the request (test keep 3000 ms, lobby idle 1 s before it), %llu sends\n",
              gone_ms, (unsigned long long)host.status().leave_sends);
  CHECKF(gone && gone_ms >= 3000 && gone_ms < 4000, "the kept Leave went after %lld ms of the request (want [3000, 4000))", gone_ms);
  CHECKF(hs.log.Count("did not come within 3 s: the Leave was not delivered") == 1 && hs.log.Count(kLeaveWentLog) == 0,
         "log lines: not delivered %d, went %d", hs.log.Count(kLeaveLostLog), hs.log.Count(kLeaveWentLog));
  const uint64_t sends = host.status().leave_sends;
  SleepMs(900);  // two more Hello periods: no more sends
  CHECKF(host.status().leave_sends == sends, "Leave sends grew after the keep: %llu -> %llu", (unsigned long long)sends,
         (unsigned long long)host.status().leave_sends);
  // a peer that comes after the keep: no Leave, no on_peer_left on either side
  CHECKF(joiner.StartInSession(js.P(), LoopCfg(), J, left_j.Fn(), &e), "joiner StartInSession: %s", e.c_str());
  CHECK(WaitFor([&] { return host.status().state == State::kInSession && joiner.status().state == State::kInSession; }, 2000));
  SleepMs(1000);
  CHECKF(left_j.Size() == 0 && left_h.Size() == 0, "on_peer_left after the keep: joiner %zu, host %zu (want none)", left_j.Size(), left_h.Size());
  CHECKF(host.status().leave_sends == sends && !host.status().leave_kept, "after the peer came late: sends %llu (was %llu), kept %d",
         (unsigned long long)host.status().leave_sends, (unsigned long long)sends, int(host.status().leave_kept));
  host.Stop();
  joiner.Stop();
}

// (4) seen first (unchanged): a Leave asked for in kInSession is sent exactly 3 times, is never kept, and on_peer_left
// runs once on the other side.
static void TestSeenLeave() {
  if (!Group("frame-0 Leave: a Leave asked for while the peer is seen is sent 3 times and never kept")) return;
  handoff::Handoff H, J;
  CHECK(!g_handoffs.host.empty() && handoff::Unpack(g_handoffs.host, &H).empty() && handoff::Unpack(g_handoffs.joiner, &J).empty());
  if (g_handoffs.host.empty()) return;
  Side hs("seen_host"), js("seen_join");
  LeftLog left_h, left_j;
  online::Lobby host, joiner;
  std::string e;
  CHECKF(host.StartInSession(hs.P(), LoopCfg(), H, left_h.Fn(), &e), "host StartInSession: %s", e.c_str());
  CHECKF(joiner.StartInSession(js.P(), LoopCfg(), J, left_j.Fn(), &e), "joiner StartInSession: %s", e.c_str());
  CHECK(WaitFor([&] { return host.status().state == State::kInSession && joiner.status().state == State::kInSession; }, 3000));
  const uint64_t s0 = host.status().leave_sends;
  host.SendLeave(77, wire::LeaveReason::kLeft);
  bool ever_kept = false;
  for (int i = 0; i < 40; ++i) {  // (5) never kept: sampled through the 3 sends
    ever_kept = ever_kept || host.status().leave_kept;
    SleepMs(5);
  }
  CHECK(WaitFor([&] { return left_j.Size() >= 1; }, 1000));
  SleepMs(1000);  // more than two Hello periods: a kept Leave would be sent again
  const online::Status st = host.status();
  CHECKF(st.leave_sends - s0 == 3, "a Leave while seen: %llu sends (want 3)", (unsigned long long)(st.leave_sends - s0));
  CHECKF(!ever_kept && !st.leave_kept, "a Leave while seen was kept (sampled %d, after 1 s %d)", int(ever_kept), int(st.leave_kept));
  {
    std::lock_guard<std::mutex> lock(left_j.mu);
    CHECKF(left_j.v.size() == 1 && left_j.v[0].first == 77 && left_j.v[0].second == wire::LeaveReason::kLeft,
           "the joiner got %zu on_peer_left calls (want one, (77, left))", left_j.v.size());
  }
  CHECK(left_h.Size() == 0);
  CHECK(hs.log.Count(kLeaveWentLog) == 0 && hs.log.Count(kLeaveLostLog) == 0);
  host.Stop();
  joiner.Stop();
}

static handoff::Handoff SessionHandoff(uint16_t peer_port, uint32_t token);  // below (fix I-1a's groups)

// (6) a peer that stays unseen (its Hellos do not reach this side: a scripted socket that never sends one) still gets the
// kept Leave with each session Hello, after the 3 immediate sends.
static void TestUnseenLeaveResent() {
  if (!Group("frame-0 Leave: a peer that is never seen gets the kept Leave with each session Hello")) return;
  Side ss("unseen");
  FakePeer fake;
  handoff::Handoff h = SessionHandoff(fake.sock.port, 0x5E55BBBBu);
  online::Lobby lobby;
  std::string e;
  CHECKF(lobby.StartInSession(ss.P(), LoopCfg(), h, [](int32_t, wire::LeaveReason) {}, &e), "StartInSession: %s", e.c_str());
  CHECK(fake.Wait(wire::Type::kHello, 1000));
  lobby.SendLeave(0, wire::LeaveReason::kWorkerOrder);
  SleepMs(200);
  const int n0 = fake.Count(wire::Type::kLeave);
  SleepMs(1300);  // three Hello periods
  const std::vector<Rx> leaves = fake.Of(wire::Type::kLeave);
  const int n1 = int(leaves.size());
  std::printf("info: frame-0 Leave, unseen peer: %d Leaves in the first 200 ms, %d in the next 1300 ms\n", n0, n1 - n0);
  CHECKF(n0 >= 3, "the 3 immediate Leave sends: %d arrived", n0);
  CHECKF(n1 - n0 >= 2, "a kept Leave to an unseen peer: %d more in 1300 ms (want one per 400 ms Hello)", n1 - n0);
  bool all_ok = !leaves.empty();
  for (const Rx& r : leaves) {
    wire::Leave l;
    all_ok = all_ok && r.token == h.session_token && wire::DecodeLeave(r.body, &l) && l.frame == 0 && l.reason == wire::LeaveReason::kWorkerOrder;
  }
  CHECK(all_ok);
  CHECK(lobby.status().state == State::kConnecting && lobby.status().leave_kept);
  lobby.Stop();
}

// Round 2 F6 (review I1, M2): a refused session (the hand-off's peer answered our session Hello as a lobby, kSession,
// past the 3 s grace: kOffline with session_refused) still keeps the Leave asked for then, sends it every kHelloMs while
// the peer is unseen, and a real session lobby that starts on the peer's port within the keep ends with it.
static bool AllLeaves(const std::vector<Rx>& leaves, uint32_t token, int32_t frame, wire::LeaveReason reason) {
  bool ok = !leaves.empty();
  for (const Rx& r : leaves) {
    wire::Leave l;
    ok = ok && r.token == token && wire::DecodeLeave(r.body, &l) && l.frame == frame && l.reason == reason;
  }
  return ok;
}

static void TestRefusedLeave() {
  if (!Group("frame-0 Leave: a refused session's Leave is kept and resent while unseen, and reaches a session that comes late")) return;
  handoff::Handoff H, J;
  CHECK(!g_handoffs.host.empty() && handoff::Unpack(g_handoffs.host, &H).empty() && handoff::Unpack(g_handoffs.joiner, &J).empty());
  if (g_handoffs.host.empty()) return;
  Side hs("rleave_host"), js("rleave_join");
  LeftLog left_h, left_j;
  auto lobby_there = std::make_unique<FakePeer>(J.local_port);  // the other PC's lobby, still on the session's port
  CHECKF(lobby_there->sock.ok(), "the stand-in lobby could not bind port %u", unsigned(J.local_port));
  online::Lobby host, joiner;
  std::string e;
  CHECKF(host.StartInSession(hs.P(), LoopCfg(), H, left_h.Fn(), &e), "host StartInSession: %s", e.c_str());
  CHECK(lobby_there->Wait(wire::Type::kHello, 1000));
  const Bytes ks = WelcomeBody(wire::Refusal::kSession, 1, "", "no", 0);
  lobby_there->sock.SendTo(H.local_port, wire::Encode(wire::Type::kWelcome, 0, ks));
  CHECKF(WaitFor([&] { return host.status().session_refused; }, 4500), "not refused after the grace (state %s)",
         online::StateName(host.status().state));
  CHECK(host.status().state == State::kOffline);
  host.SendLeave(0, wire::LeaveReason::kInternal);  // what EndOnline now sends on a refused end (F5)
  SleepMs(200);
  const int n0 = lobby_there->Count(wire::Type::kLeave);
  SleepMs(1300);  // three Hello periods
  const std::vector<Rx> leaves = lobby_there->Of(wire::Type::kLeave);
  const int n1 = int(leaves.size());
  std::printf("info: frame-0 Leave, refused: %d Leaves in the first 200 ms, %d in the next 1300 ms (state %s)\n", n0, n1 - n0,
              online::StateName(host.status().state));
  CHECKF(n0 >= 3, "refused: the 3 immediate Leave sends: %d arrived", n0);
  CHECKF(n1 - n0 >= 2, "refused: a kept Leave in kOffline: %d more in 1300 ms (want one per 400 ms)", n1 - n0);
  CHECKF(AllLeaves(leaves, H.session_token, 0, wire::LeaveReason::kInternal), "refused: a Leave was not (0, internal) on the session token");
  CHECKF(host.status().leave_kept && host.status().state == State::kOffline, "refused: kept %d, state %s", int(host.status().leave_kept),
         online::StateName(host.status().state));
  lobby_there.reset();  // the other PC's session process takes its port, within the keep
  const int64_t t_late = NowUs();
  CHECKF(joiner.StartInSession(js.P(), LoopCfg(), J, left_j.Fn(), &e), "joiner StartInSession: %s", e.c_str());
  const bool got = WaitFor([&] { return left_j.Size() >= 1; }, 2000);
  std::printf("info: frame-0 Leave, refused: the late session's on_peer_left %s %lld ms after its start\n", got ? "ran" : "did not run",
              got ? (long long)((left_j.first_us - t_late) / 1000) : -1LL);
  SleepMs(500);
  {
    std::lock_guard<std::mutex> lock(left_j.mu);
    CHECKF(left_j.v.size() == 1 && left_j.v[0].first == 0 && left_j.v[0].second == wire::LeaveReason::kInternal,
           "refused: the late session got %zu on_peer_left calls, the first (%d, reason %d); want one, (0, internal)", left_j.v.size(),
           left_j.v.empty() ? -9 : left_j.v[0].first, left_j.v.empty() ? -9 : int(left_j.v[0].second));
  }
  CHECKF(WaitFor([&] { return !host.status().leave_kept; }, 1000), "refused: Status::leave_kept still true after the Leave went");
  CHECK(hs.log.Count(kLeaveWentLog) == 1 && hs.log.Count(kLeaveLostLog) == 0);
  host.Stop();
  joiner.Stop();
}

// Round 2 F10 (review M4): QuitSession treats a kept Leave as pending, so it keeps its frame and reason. QuitSession
// stops the transport after its wait, so a late peer can never come; the check is on the wire instead: every Leave the
// unseen peer receives, before, during and after the call, is the kept (0, worker order), none is (5, left).
static void TestQuitKeepsKeptLeave() {
  if (!Group("frame-0 Leave: QuitSession keeps a kept Leave's frame and reason")) return;
  Side ss("quit_kept");
  FakePeer fake;
  handoff::Handoff h = SessionHandoff(fake.sock.port, 0x5E55CCCCu);
  online::Lobby lobby;
  std::string e;
  CHECKF(lobby.StartInSession(ss.P(), LoopCfg(), h, [](int32_t, wire::LeaveReason) {}, &e), "StartInSession: %s", e.c_str());
  CHECK(fake.Wait(wire::Type::kHello, 1000));
  lobby.SendLeave(0, wire::LeaveReason::kWorkerOrder);
  CHECK(WaitFor([&] { return lobby.status().leave_sends >= 3; }, 250));
  CHECK(fake.Wait(wire::Type::kLeave, 500, nullptr, 2));
  CHECK(lobby.status().leave_kept);
  const int n = lobby.QuitSession(5, 150);
  SleepMs(200);
  const std::vector<Rx> leaves = fake.Of(wire::Type::kLeave);
  int quit_leaves = 0;
  for (const Rx& r : leaves) {
    wire::Leave l;
    if (wire::DecodeLeave(r.body, &l) && l.frame == 5 && l.reason == wire::LeaveReason::kLeft) ++quit_leaves;
  }
  std::printf("info: frame-0 Leave, quit while kept: QuitSession returned %d; %zu Leaves arrived, %d of them (5, left)\n", n,
              leaves.size(), quit_leaves);
  CHECKF(quit_leaves == 0 && AllLeaves(leaves, h.session_token, 0, wire::LeaveReason::kWorkerOrder),
         "QuitSession replaced the kept Leave: %d of %zu Leaves were (5, left)", quit_leaves, leaves.size());
  lobby.Stop();
}

// =====================================================================================================
// Request files (the harness contract of Task 10)
// =====================================================================================================

static std::map<std::string, std::string> ParseStatus(const std::string& text, bool* ok) {
  // Task 15 close-out (b): code= and nat= before refusal= (refusal stays the last line); plan 1b Task 4: update= too; Task 5: suits=
  static const char* const kKeys[] = {"state", "port", "peer_port", "ping", "delay", "can_start", "event", "code", "nat",
                                      "update", "suits", "refusal"};
  constexpr size_t kCount = sizeof kKeys / sizeof kKeys[0];
  std::map<std::string, std::string> m;
  *ok = !text.empty() && text.back() == '\n';
  std::istringstream in(text);
  std::string line;
  size_t i = 0;
  while (std::getline(in, line)) {
    const size_t eq = line.find('=');
    if (i >= kCount || eq == std::string::npos || line.substr(0, eq) != kKeys[i]) {
      *ok = false;
      break;
    }
    m[line.substr(0, eq)] = line.substr(eq + 1);
    ++i;
  }
  *ok = *ok && i == kCount;
  return m;
}
static std::string StatusKey(const fs::path& st, const char* key) {  // "" when status.txt does not parse
  bool p = false;
  const auto m = ParseStatus(ReadText(st), &p);
  const auto it = m.find(key);
  return p && it != m.end() ? it->second : std::string();
}
static void WriteCtl(const fs::path& dir, const std::string& text) {
  const fs::path tmp = dir / "np_ctl.tmp", on = dir / "np_ctl.on";
  {
    std::ofstream f(tmp, std::ios::binary);
    f << text;
  }
  for (int i = 0; i < 200; ++i) {  // the lobby may not have taken the previous one yet
    if (MoveFileExW(tmp.c_str(), on.c_str(), 0)) return;
    SleepMs(5);
  }
}

static void TestRequestFiles() {
  if (!Group("request files: np_ctl.on commands, status.txt rewritten atomically")) return;
  Side s("ctl");
  s.test_dir = s.dir / "ctl";
  fs::create_directories(s.test_dir);
  online::Lobby lobby;
  if (!StartLobby(lobby, s)) return;
  const fs::path st = s.test_dir / "status.txt";
  const int64_t t0 = NowUs();
  WriteCtl(s.test_dir, "host 0\n");
  bool ok = false;
  CHECKF(WaitFor([&] {
    bool p = false;
    const auto m = ParseStatus(ReadText(st), &p);
    ok = p && m.count("state") && m.at("state") == "hosting";
    return ok;
  }, 1000), "status.txt did not say state=hosting within 1 s: '%s'", ReadText(st).c_str());
  std::printf("info: request file: state=hosting in status.txt %lld ms after np_ctl.on\n", (long long)((NowUs() - t0) / 1000));
  CHECK(WaitFor([&] { return !fs::exists(s.test_dir / "np_ctl.on"); }, 500));  // taken
  {
    bool p = false;
    const auto m = ParseStatus(ReadText(st), &p);
    CHECK(p && m.at("port") == std::to_string(lobby.status().port) && m.at("can_start") == "0" && m.at("peer_port") == "0");
  }
  // Task 15 close-out (b): the share code and the NAT class reach status.txt (code=, nat=), as the lobby's Status has them
  {
    bool p = false;
    const auto m = ParseStatus(ReadText(st), &p);
    const online::Status now = lobby.status();
    const char* nat_names[] = {"no_answer", "one_answer", "cone", "symmetric"};
    CHECKF(p && m.count("code") && m.at("code") == now.my_code, "status.txt code= '%s', Status my_code '%s'",
           p && m.count("code") ? m.at("code").c_str() : "(none)", now.my_code.c_str());
    CHECKF(p && m.count("nat") && m.at("nat") == nat_names[int(now.nat)], "status.txt nat= '%s', Status nat %d",
           p && m.count("nat") ? m.at("nat").c_str() : "(none)", int(now.nat));
  }
  // the refusal key (Task 10's harness reads it): none, then build after a refused Hello, none again after a new host
  CHECK(WaitFor([&] { bool p = false; const auto m = ParseStatus(ReadText(st), &p); return p && m.at("refusal") == "none"; }, 1000));
  {
    Udp u;
    u.SendTo(lobby.status().port, wire::Encode(wire::Type::kHello, 0, HelloBody(s.build + 1, "dev", kFilesText)));
  }
  CHECKF(WaitFor([&] { bool p = false; const auto m = ParseStatus(ReadText(st), &p); return p && m.at("refusal") == "build"; }, 1500),
         "status.txt after a refused Hello: '%s'", ReadText(st).c_str());
  WriteCtl(s.test_dir, "host 0\n");
  CHECK(WaitFor([&] { bool p = false; const auto m = ParseStatus(ReadText(st), &p); return p && m.at("refusal") == "none"; }, 1500));
  // joiner side: a lobby with its own test dir joins a fake host that answers kBusy -> refusal=busy
  {
    Side js("ctl_join");
    js.test_dir = js.dir / "ctl";
    fs::create_directories(js.test_dir);
    online::Lobby joiner;
    if (StartLobby(joiner, js)) {
      FakePeer fake;
      joiner.Join(Addr(fake.sock.port));
      Rx hello;
      CHECK(fake.Wait(wire::Type::kHello, 1000, &hello));
      fake.Send(hello.from, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kBusy, js.build, "dev", "busy", 0));
      const fs::path jst = js.test_dir / "status.txt";
      CHECKF(WaitFor([&] { bool p = false; const auto m = ParseStatus(ReadText(jst), &p); return p && m.at("refusal") == "busy"; }, 1500),
             "joiner status.txt: '%s'", ReadText(jst).c_str());
    }
  }
  WriteCtl(s.test_dir, "delay 5\n");
  CHECK(WaitFor([&] { bool p = false; const auto m = ParseStatus(ReadText(st), &p); return p && m.at("delay") == "5"; }, 1000));
  // 200 reads while the writer rewrites it (bursts of 40 "status" commands every 100 ms): every read that opened parses
  std::atomic<bool> done{false};
  std::string burst;
  for (int i = 0; i < 40; ++i) burst += "status\n";
  std::thread writer([&] {
    while (!done.load()) {
      WriteCtl(s.test_dir, burst);
      SleepMs(100);
    }
  });
  int opened = 0, parsed = 0;
  for (int i = 0; i < 200; ++i) {
    std::ifstream f(st, std::ios::binary);
    if (f) {
      std::string text((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
      ++opened;
      bool p = false;
      ParseStatus(text, &p);
      if (p) ++parsed;
      else std::printf("info: half-written read: '%s'\n", text.c_str());
    }
    SleepMs(10);
  }
  done = true;
  writer.join();
  std::printf("info: status.txt: %d of 200 reads opened, %d parsed; %d status rewrites logged\n", opened, parsed,
              s.log.Count("status.txt"));
  CHECKF(opened >= 100 && parsed == opened, "%d opened, %d parsed", opened, parsed);
  // a bad command is logged, not fatal
  WriteCtl(s.test_dir, "fly away\nstatus\n");
  CHECK(WaitFor([&] { return s.log.Count("unknown request") == 1; }, 1000));
  CHECK(lobby.status().state == State::kHosting);
}

// =====================================================================================================
// Connect timeout, with fake STUN servers on loopback
// =====================================================================================================

static Bytes StunSuccess(const uint8_t* tid, const rules::Endpoint& e) {
  Bytes r = {0x01, 0x01, 0x00, 0x0C, 0x21, 0x12, 0xA4, 0x42};
  r.insert(r.end(), tid, tid + 12);
  const uint16_t xp = uint16_t(e.port ^ 0x2112);
  const uint8_t ck[4] = {0x21, 0x12, 0xA4, 0x42};
  Bytes attr = {0x00, 0x20, 0x00, 0x08, 0x00, 0x01, uint8_t(xp >> 8), uint8_t(xp)};
  for (int i = 0; i < 4; ++i) attr.push_back(uint8_t(e.ip[size_t(i)] ^ ck[i]));
  r.insert(r.end(), attr.begin(), attr.end());
  return r;
}
struct FakeStun {
  Udp sock;
  rules::Endpoint answer;  // set before Begin(); after it, only through Set()
  std::mutex answer_mu;
  std::atomic<bool> stop{false};
  std::thread th;
  void Begin() {
    th = std::thread([this] {
      while (!stop.load()) {
        Bytes d;
        uint16_t from = 0;
        if (!sock.Recv(5, &d, &from)) continue;
        if (d.size() != 20 || d[0] != 0 || d[1] != 1 || d[4] != 0x21) continue;
        rules::Endpoint a;
        {
          std::lock_guard<std::mutex> lock(answer_mu);
          a = answer;
        }
        sock.SendTo(from, StunSuccess(d.data() + 8, a));
      }
    });
  }
  void Set(const rules::Endpoint& e) {  // a new answer while the server runs
    std::lock_guard<std::mutex> lock(answer_mu);
    answer = e;
  }
  ~FakeStun() {
    stop = true;
    if (th.joinable()) th.join();
  }
};
static rules::Endpoint Pub(uint16_t port) {
  rules::Endpoint e;
  e.ip = {203, 0, 113, 7};
  e.port = port;
  return e;
}

static void TestConnectTimeout() {
  if (!Group("connect timeout: Offline after connect_timeout_ms with ConnectTimeoutText(nat) (fake STUN: cone, symmetric)")) return;
  for (rules::Nat want : {rules::Nat::kCone, rules::Nat::kSymmetric}) {
    FakeStun f1, f2;
    f1.answer = Pub(51234);
    f2.answer = Pub(want == rules::Nat::kCone ? 51234 : 51235);
    f1.Begin();
    f2.Begin();
    Side js("timeout_join");
    net::Config c = LoopCfg();
    c.stun = true;
    c.stun_servers = {Addr(f1.sock.port), Addr(f2.sock.port)};
    c.stun_refresh_ms = 300;
    online::Lobby joiner;
    if (!StartLobby(joiner, js, c)) return;
    CHECKF(WaitFor([&] { return joiner.status().nat == want; }, 2000), "nat %d, want %d", int(joiner.status().nat), int(want));
    CHECK(joiner.status().code_note == rules::NatNote(want));
    rules::Endpoint ep;
    CHECK(rules::ParseJoinCode(joiner.status().my_code, &ep) && ep == Pub(51234));  // the code carries the mapped address
    const int64_t t0 = NowUs();
    const uint16_t dead = DeadPort();
    joiner.Join(Addr(dead));
    CHECK(WaitState(joiner, State::kConnecting, 200));
    CHECK(WaitFor([&] { return joiner.status().state != State::kConnecting; }, 3000));
    const int64_t ms = (NowUs() - t0) / 1000;
    std::printf("info: connect timeout (nat %d): Offline after %lld ms\n", int(want), (long long)ms);
    CHECKF(ms >= 2000 && ms < 2500, "Offline after %lld ms (2000 <= t < 2500)", (long long)ms);
    CHECK(joiner.status().state == State::kOffline);
    // final review R2-I2: the text names the port the joiner tried (the code's)
    CHECKF(joiner.status().event == rules::ConnectTimeoutText(want, dead), "event '%s'", joiner.status().event.c_str());
    if (want == rules::Nat::kSymmetric) CHECK(joiner.status().event != rules::ConnectTimeoutText(rules::Nat::kCone, dead));
  }
}

// =====================================================================================================
// Connect-failure sentences (part 3.2): what the joiner heard in one attempt (cases B, C, D) and the host's case E.
// Every text is taken by name (rules::ConnectCaseText, rules::kUnansweredJoinerText), never copied. The windows are
// numbers here: 3000 ms = online::kReachNoAnswerMs, 1000 ms = online::kUnansweredHelloMs.
// =====================================================================================================

static const char kConnectingText[] = "Connecting to the host...";
static const char kConnectedText[] = "Connected to the other player.";
static const char kLostText[] = "Connection to the other player lost.";
static const std::string kFailPrefix = "Could not reach the host. ";

struct Snap {
  int64_t us = 0;
  online::Status st;
};
// l.status() every ~20 ms until NowUs() reaches until_us, or until done(status) holds (that sample is the last).
static std::vector<Snap> Watch(online::Lobby& l, int64_t until_us, const std::function<bool(const online::Status&)>& done = nullptr) {
  std::vector<Snap> v;
  for (;;) {
    Snap s;
    s.us = NowUs();
    s.st = l.status();
    v.push_back(s);
    if ((done && done(v.back().st)) || s.us >= until_us) return v;
    SleepMs(20);
  }
}
static int SnapsWithEvent(const std::vector<Snap>& v, const std::string& text) {
  int n = 0;
  for (const Snap& s : v) n += s.st.event == text ? 1 : 0;
  return n;
}
static int SnapsNotConnecting(const std::vector<Snap>& v) {
  int n = 0;
  for (const Snap& s : v) n += s.st.state != State::kConnecting ? 1 : 0;
  return n;
}
static int Occurrences(const std::string& hay, const std::string& needle) {
  int n = 0;
  for (size_t at = hay.find(needle); at != std::string::npos; at = hay.find(needle, at + needle.size())) ++n;
  return n;
}
static int RemainingMs(int64_t until_us) { return int(std::max<int64_t>(0, (until_us - NowUs()) / 1000)); }
// The attempt's end: waits (at most ms) for the joiner to leave kConnecting; ms since t0_us.
static int64_t AttemptEnd(online::Lobby& l, int64_t t0_us, int ms) {
  WaitFor([&] { return l.status().state != State::kConnecting; }, ms);
  return (NowUs() - t0_us) / 1000;
}

// A datagram sent from a FakePeer to `to` every period_ms (the first after delay_ms) until End(); `paused` holds it.
struct Repeater {
  FakePeer& f;
  const uint16_t to;
  const wire::Type type;
  const Bytes body;
  const int period_ms, delay_ms;
  std::atomic<bool> stop{false}, paused{false};
  std::atomic<int> sent{0};
  std::atomic<int64_t> first_us{0};
  std::thread th;
  Repeater(FakePeer& peer, uint16_t to_port, wire::Type t, Bytes b, int period, int delay = 0)
      : f(peer), to(to_port), type(t), body(std::move(b)), period_ms(period), delay_ms(delay) {
    th = std::thread([this] {
      int64_t next = NowUs() + int64_t(delay_ms) * 1000;
      while (!stop.load()) {
        if (NowUs() < next) {
          SleepMs(2);
          continue;
        }
        next += int64_t(period_ms) * 1000;
        if (paused.load()) continue;
        if (sent.load() == 0) first_us = NowUs();
        f.Send(to, type, 0, body);
        ++sent;
      }
    });
  }
  ~Repeater() { End(); }
  void End() {
    stop = true;
    if (th.joinable()) th.join();
  }
  Repeater(const Repeater&) = delete;
  Repeater& operator=(const Repeater&) = delete;
};

static void TestOtherPortSeen() {
  if (!Group("other_port_seen: a Welcome and a Punch from the code's address on another port show B; the end text is B's")) return;
  Side js("cf_op_join");
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  const uint16_t dead = DeadPort();
  const int64_t t0 = NowUs();
  joiner.Join(Addr(dead));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  const online::Status s0 = joiner.status();
  const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, s0.nat, dead);
  FakePeer other;  // 127.0.0.1 (the code's address) on another port
  other.Send(s0.port, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kNone, js.build, "dev", "", 0x0B0B0B0Bu));
  other.Send(s0.port, wire::Type::kPunch, 0, {});
  online::Status st;
  CHECKF(WaitFor([&] {
           st = joiner.status();
           return st.event == b;
         }, 500),
         "event '%s'", st.event.c_str());
  CHECKF(st.state == State::kConnecting, "state %s with the B event", online::StateName(st.state));
  const uint32_t src0 = Drops(s0, wire::Drop::kSource);
  CHECKF(WaitFor([&] { return Drops(joiner.status(), wire::Drop::kSource) == src0 + 1; }, 500), "kSource %u, before %u",
         Drops(joiner.status(), wire::Drop::kSource), src0);  // the Welcome from there is still dropped
  CHECKF(WaitFor([&] { return js.log.Count("connect: other_port:") == 1; }, 500), "other_port lines %d",
         js.log.Count("connect: other_port:"));
  const int64_t ms = AttemptEnd(joiner, t0, 3000);
  CHECKF(ms >= 2000 && ms < 2500, "Offline after %lld ms (2000 <= t < 2500)", (long long)ms);
  st = joiner.status();
  CHECK(st.state == State::kOffline);
  CHECKF(st.event == kFailPrefix + b, "end event '%s'", st.event.c_str());
  CHECKF(js.log.Count("connect: other_port:") == 1, "other_port lines %d at the end", js.log.Count("connect: other_port:"));
}

static void TestOtherPortThenConnect() {
  if (!Group("other_port_then_connect: a stray Punch from another port shows B; the host's Welcome still connects")) return;
  Side js("cf_opc_join");
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  FakePeer h;  // the host
  joiner.Join(Addr(h.sock.port));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  const online::Status s0 = joiner.status();
  const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, s0.nat, h.sock.port);
  FakePeer stray;
  stray.Send(s0.port, wire::Type::kPunch, 0, {});
  online::Status st;
  CHECKF(WaitFor([&] {
           st = joiner.status();
           return st.event == b;
         }, 500),
         "event '%s'", st.event.c_str());
  CHECKF(st.state == State::kConnecting, "state %s with the B event", online::StateName(st.state));
  Rx hello;
  CHECK(h.Wait(wire::Type::kHello, 1000, &hello));
  while (NowUs() < hello.us + 500000) SleepMs(2);  // the host answers the first Hello 500 ms after it came
  h.Send(s0.port, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kNone, js.build, "dev", "", 0x0C0C0C0Cu));
  CHECKF(WaitState(joiner, State::kConnected, 1000), "state %s, event '%s'", online::StateName(joiner.status().state),
         joiner.status().event.c_str());
  CHECKF(joiner.status().event == kConnectedText, "event '%s'", joiner.status().event.c_str());
  std::string ev;
  CHECK(WaitFor([&] {
    ev = js.Events();
    return Contains(ev, kConnectedText);
  }, 1000));
  const size_t pb = ev.find(b), pc = ev.find(kConnectedText);
  CHECKF(pb != std::string::npos && pb < pc, "events.txt: B at %zu, Connected at %zu", pb, pc);
  CHECKF(js.log.Count("connect: other_port:") == 1, "other_port lines %d", js.log.Count("connect: other_port:"));
}

// =====================================================================================================
// Neighbour ports (melee roadmap 5 part 4, Task 2): a joiner also punches the ports +1 +2 +3 -1 of its target from
// 1000 ms (online::kNeighbourDelayMs) after the Join, every 300 ms (kPunchMs), only while connecting; a host does the
// same to the reached code's ports from 1000 ms after each Reach out press, while hosting. A joiner moves (once per
// attempt, no sentence) to the host's port when a Punch comes from the code's address on another port. 127.0.0.1 counts
// as public only under Providers::neighbours_on_loopback (Side::neighbours_on_loopback), so every group above, with it
// off, keeps its meaning. Fixture rule: every neighbour (-1..+3) of an address the joiner may target is a PortRun socket,
// or the group's ports (the lobbies, P, Q, R) are more than 3 apart (PortAway, PeerAway, LobbyAway). The log texts are
// the plan's (Deviation 6), copied: the lobby has no constant for them.
// =====================================================================================================

static const std::string kAlsoPunching = "connect: also punching the ports next to ";
static const std::string kReachAlso = "reaching out: also the ports next to ";
static const std::string kMovedPrefix = "connect: moved: ";
// Slack on the neighbour first-send LOWER bounds (a FakePeer receive time against a test time taken before Join or
// ReachOut; upper bounds keep the file's +200 ms rule). Two terms: the lobby's millisecond floor (Impl::Now(), < 1 ms),
// plus the stale `now` OnTick reads before it takes `mu` and applies the queued Join/ReachOut with (connect_t0,
// reach_pressed_at), bounded here by one Windows scheduler slice (~15.6 ms): the busy-PC class of the +200 ms slack.
static constexpr int64_t kFirstSendSlackUs = 20 * 1000;
static std::string AlsoLine(uint16_t port) { return "[doa4][NET] " + kAlsoPunching + Addr(port) + " (+1 +2 +3 -1)"; }
static std::string ReachAlsoLine(uint16_t port) { return "[doa4][NET] " + kReachAlso + Addr(port) + " (+1 +2 +3 -1)"; }
static std::string MovedLine(uint16_t from, uint16_t code) {
  return "[doa4][NET] connect: moved: the host reached out from " + Addr(from) + "; joining there (the code says " + Addr(code) + ")";
}

// n FakePeers on the consecutive loopback ports lo .. lo+n-1 (lo from a bound-then-closed port; the ports are computed in
// int and a base is refused unless lo >= 1 and lo+n-1 <= 65535), each bound with SO_EXCLUSIVEADDRUSE and checked to sit
// on its own port (the Udp helper would bind 65536 as 0, an ephemeral port). A failed bind closes the run and tries
// another base, up to 20. False = no run: the group reports a fixture failure, never a skip.
static bool PortRun(int n, std::vector<std::unique_ptr<FakePeer>>* out) {
  for (int attempt = 0; attempt < 20; ++attempt) {
    out->clear();
    int lo = 0;
    {
      Udp probe;
      if (!probe.ok()) continue;
      lo = int(probe.port);
    }
    const int hi = lo + n - 1;
    if (lo < 1 || hi > 65535) continue;
    bool ok = true;
    for (int port = lo; port <= hi && ok; ++port) {
      auto f = std::make_unique<FakePeer>(uint16_t(port), true);
      ok = f->sock.ok() && int(f->sock.port) == port;
      out->push_back(std::move(f));
    }
    if (ok) return true;
  }
  out->clear();
  return false;
}
// True when port is within 3 of any of others (a neighbour Punch to one could reach the other).
static bool Near(uint16_t port, const std::vector<uint16_t>& others) {
  for (const uint16_t o : others)
    if (std::abs(int(port) - int(o)) <= 3) return true;
  return false;
}
// A free loopback port more than 3 away from every port in `away` (bound, then closed; a port too near is held while the
// search goes on, so it is not handed out again); 0 when 20 tries found none.
static uint16_t PortAway(const std::vector<uint16_t>& away) {
  std::vector<std::unique_ptr<Udp>> held;
  for (int i = 0; i < 20; ++i) {
    auto u = std::make_unique<Udp>();
    if (!u->ok()) continue;
    if (!Near(u->port, away)) return u->port;
    held.push_back(std::move(u));
  }
  return 0;
}
// A FakePeer on a port more than 3 away from each of *taken (added to it); null after 20 tries.
static std::unique_ptr<FakePeer> PeerAway(std::vector<uint16_t>* taken) {
  for (int i = 0; i < 20; ++i) {
    const uint16_t port = PortAway(*taken);
    if (port == 0) continue;
    auto f = std::make_unique<FakePeer>(port, true);
    if (f->sock.ok() && f->sock.port == port) {
      taken->push_back(port);
      return f;
    }
  }
  return nullptr;
}
// A lobby started on exactly `port` (null when the bind fails).
static std::unique_ptr<online::Lobby> LobbyOn(Side& s, uint16_t port) {
  auto l = std::make_unique<online::Lobby>();
  net::Config c = LoopCfg();
  c.port = port;
  c.exact_port = true;
  std::string e;
  if (!l->Start(s.P(), c, &e)) return nullptr;
  return l;
}
// A lobby on a port more than 3 away from each of *taken (added to it); null after 20 tries.
static std::unique_ptr<online::Lobby> LobbyAway(Side& s, std::vector<uint16_t>* taken) {
  for (int i = 0; i < 20; ++i) {
    const uint16_t port = PortAway(*taken);
    if (port == 0) continue;
    if (auto l = LobbyOn(s, port)) {
      taken->push_back(port);
      return l;
    }
  }
  return nullptr;
}
// The arrival time of the first datagram of type t (this protocol) that f received at or after from_us; -1 for none.
static int64_t FirstUsFrom(FakePeer& f, wire::Type t, int64_t from_us) {
  for (const Rx& r : f.Of(t))
    if (r.us >= from_us) return r.us;
  return -1;
}
// The datagrams of type t (this protocol) f received in [from_us, to_us).
static int CountIn(FakePeer& f, wire::Type t, int64_t from_us, int64_t to_us) {
  int n = 0;
  for (const Rx& r : f.Of(t)) n += (r.us >= from_us && r.us < to_us) ? 1 : 0;
  return n;
}
// Every datagram (any type, any protocol) f received in [from_us, to_us).
static int CountAllIn(FakePeer& f, int64_t from_us, int64_t to_us) {
  int n = 0;
  for (const Rx& r : f.All()) n += (r.us >= from_us && r.us < to_us) ? 1 : 0;
  return n;
}
// Every kPunch f received has token 0 and an empty body (the existing Punch: nothing new on the wire).
static bool BarePunches(FakePeer& f) {
  for (const Rx& r : f.Of(wire::Type::kPunch))
    if (r.token != 0 || !r.body.empty()) return false;
  return true;
}
static long long MsAfter(int64_t us, int64_t t0_us) { return us < 0 ? -1LL : (long long)((us - t0_us) / 1000); }
// The text of events.txt's last line ("<unix ms> <text>\n"); "" when there is none.
static std::string LastEventText(const std::string& ev) {
  std::string s = ev;
  while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
  const size_t nl = s.rfind('\n');
  const std::string line = nl == std::string::npos ? s : s.substr(nl + 1);
  const size_t sp = line.find(' ');
  return sp == std::string::npos ? "" : line.substr(sp + 1);
}
// The run's sockets in NeighbourPorts order (+1, +2, +3, -1) of the code run[1] (run = P-1 .. P+3 ...).
static std::array<FakePeer*, 4> NeighboursOf1(std::vector<std::unique_ptr<FakePeer>>& run) {
  return {run[2].get(), run[3].get(), run[4].get(), run[0].get()};
}

static void TestNeighboursJoiner() {
  if (!Group("neighbours_joiner: from 1 s after the Join the joiner punches the code's ports +1 +2 +3 -1 every 300 ms, only while connecting")) return;
  Side js("nb_j_join");
  js.neighbours_on_loopback = true;
  js.timeout_ms = 6000;  // the Welcome comes at 2.5 s (the default 2000 would end the attempt first)
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  const uint16_t jp = joiner.status().port;
  std::vector<std::unique_ptr<FakePeer>> run;
  CHECKF(PortRun(5, &run), "no run of 5 consecutive loopback ports in 20 bases");
  if (run.size() != 5) return;
  FakePeer& p = *run[1];  // the code: P (run = P-1 .. P+3)
  const uint16_t P = p.sock.port;
  const std::array<FakePeer*, 4> nb = NeighboursOf1(run);
  const int64_t t0 = NowUs();
  joiner.Join(Addr(P));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  while (NowUs() < t0 + 2500 * 1000) SleepMs(5);
  for (FakePeer* f : nb) {
    const int64_t first = FirstUsFrom(*f, wire::Type::kPunch, t0);
    const int n = CountIn(*f, wire::Type::kPunch, t0 + 1000 * 1000 - kFirstSendSlackUs, t0 + 2500 * 1000);
    const int d = int(f->sock.port) - int(P);
    std::printf("info: neighbours_joiner: P%+d: first Punch at %lld ms, %d in [1000 - slack, 2500) ms\n", d, MsAfter(first, t0), n);
    CHECKF(first >= t0 + 1000 * 1000 - kFirstSendSlackUs && first < t0 + 1500 * 1000, "P%+d: first Punch at %lld ms (1000 - slack <= t < 1500)", d,
           MsAfter(first, t0));
    CHECKF(n >= 3 && n <= 6, "P%+d: %d Punches in [1000 - slack, 2500) ms (3 to 6)", d, n);
    CHECKF(BarePunches(*f), "P%+d: a Punch with a token or a body", d);
  }
  CHECKF(p.Count(wire::Type::kHello) >= 1 && p.Count(wire::Type::kPunch) == 0, "the code's port: %d Hellos, %d Punches",
         p.Count(wire::Type::kHello), p.Count(wire::Type::kPunch));
  CHECKF(WaitFor([&] { return js.log.Count(kAlsoPunching) == 1 && js.log.Count(AlsoLine(P)) == 1; }, 300),
         "also punching lines %d (naming the code %d)", js.log.Count(kAlsoPunching), js.log.Count(AlsoLine(P)));
  // phase 2: the host's Welcome: Connected; the neighbour Punches stop with the Connecting state
  const int64_t tw = NowUs();
  p.Send(jp, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kNone, js.build, "dev", "", 0x0E0E0E01u));
  CHECKF(WaitState(joiner, State::kConnected, 1000), "state %s, event '%s'", online::StateName(joiner.status().state),
         joiner.status().event.c_str());
  while (NowUs() < tw + 800 * 1000) SleepMs(5);
  int late = 0;
  for (auto& f : run) late += CountIn(*f, wire::Type::kPunch, tw + 100 * 1000, tw + 800 * 1000);
  CHECKF(late == 0, "%d Punches to the run in [100, 800) ms after the Welcome", late);
  // phase 3: a new attempt starts them again 1 s after its Join; a Disconnect ends them
  joiner.Disconnect();
  CHECK(WaitState(joiner, State::kOffline, 500));
  const int64_t t1 = NowUs();
  joiner.Join(Addr(P));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  CHECKF(WaitFor([&] {
           for (FakePeer* f : nb)
             if (FirstUsFrom(*f, wire::Type::kPunch, t1) < 0) return false;
           return true;
         }, 1500),
         "attempt 2: a neighbour got no Punch within 1.5 s of the Join");
  for (FakePeer* f : nb) {
    const int64_t first = FirstUsFrom(*f, wire::Type::kPunch, t1);
    CHECKF(first >= t1 + 1000 * 1000 - kFirstSendSlackUs, "attempt 2: P%+d: first Punch at %lld ms (>= 1000 - slack)", int(f->sock.port) - int(P),
           MsAfter(first, t1));
  }
  CHECKF(WaitFor([&] { return js.log.Count(kAlsoPunching) == 2; }, 300), "also punching lines %d after attempt 2", js.log.Count(kAlsoPunching));
  const int64_t td = NowUs();
  joiner.Disconnect();
  CHECK(WaitState(joiner, State::kOffline, 500));
  while (NowUs() < td + 800 * 1000) SleepMs(5);
  int after = 0;
  for (FakePeer* f : nb) after += CountAllIn(*f, td + 100 * 1000, td + 800 * 1000);
  CHECKF(after == 0, "%d datagrams to the neighbours in [100, 800) ms after the Disconnect", after);
}

// final review Minor 2 (plan Deviation 4): the neighbour Punches do not wait for the files fingerprint the Hello waits
// for. Providers::files is held for the whole window, so no Hello goes; the neighbour schedule is neighbours_joiner's.
static void TestNeighboursFilesHeld() {
  if (!Group("neighbours_files_held: with the files fingerprint not ready (no Hello yet) the neighbour Punches still start 1 s after the Join")) return;
  Side js("nb_fh_join");
  js.neighbours_on_loopback = true;
  js.timeout_ms = 6000;  // the window runs to 2.5 s (the default 2000 would end the attempt first)
  js.files_hold = true;
  online::Lobby joiner;
  struct Release {  // after the lobby: destroyed first, so the lobby's files thread can end on every return
    std::atomic<bool>& hold;
    ~Release() { hold = false; }
  } release{js.files_hold};
  if (!StartLobby(joiner, js)) return;
  std::vector<std::unique_ptr<FakePeer>> run;
  CHECKF(PortRun(5, &run), "no run of 5 consecutive loopback ports in 20 bases");
  if (run.size() != 5) return;
  FakePeer& p = *run[1];  // the code: P (run = P-1 .. P+3)
  const uint16_t P = p.sock.port;
  const std::array<FakePeer*, 4> nb = NeighboursOf1(run);
  const int64_t t0 = NowUs();
  joiner.Join(Addr(P));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  while (NowUs() < t0 + 2500 * 1000) SleepMs(5);
  // the precondition: the files provider runs and is still held (no fingerprint line), so files_ready is false
  CHECKF(js.files_tid.load() != 0 && js.log.Count("game files fingerprinted") == 0, "files provider ran %d, fingerprint lines %d",
         int(js.files_tid.load() != 0), js.log.Count("game files fingerprinted"));
  for (FakePeer* f : nb) {
    const int64_t first = FirstUsFrom(*f, wire::Type::kPunch, t0);
    const int n = CountIn(*f, wire::Type::kPunch, t0 + 1000 * 1000 - kFirstSendSlackUs, t0 + 2500 * 1000);
    const int d = int(f->sock.port) - int(P);
    std::printf("info: neighbours_files_held: P%+d: first Punch at %lld ms, %d in [1000 - slack, 2500) ms\n", d, MsAfter(first, t0), n);
    CHECKF(first >= t0 + 1000 * 1000 - kFirstSendSlackUs && first < t0 + 1500 * 1000, "P%+d: first Punch at %lld ms (1000 - slack <= t < 1500)", d,
           MsAfter(first, t0));
    CHECKF(n >= 3 && n <= 6, "P%+d: %d Punches in [1000 - slack, 2500) ms (3 to 6)", d, n);
  }
  CHECKF(CountAllIn(p, t0, t0 + 2500 * 1000) == 0, "the code's port got %d datagrams in [0, 2500) ms (no Hello without the files)",
         CountAllIn(p, t0, t0 + 2500 * 1000));
  CHECKF(js.log.Count(kAlsoPunching) == 1 && js.log.Count(AlsoLine(P)) == 1, "also punching lines %d (naming the code %d)",
         js.log.Count(kAlsoPunching), js.log.Count(AlsoLine(P)));
  // the control: releasing the files lets the Hello go, so the hold is what kept it back
  const int64_t tr = NowUs();
  js.files_hold = false;
  CHECKF(WaitFor([&] { return FirstUsFrom(p, wire::Type::kHello, tr) >= 0; }, 500), "no Hello at the code's port within 500 ms of the files");
  CHECKF(WaitFor([&] { return js.log.Count("game files fingerprinted") == 1; }, 300), "fingerprint lines %d after the release",
         js.log.Count("game files fingerprinted"));
}

static void TestNoSelfMove() {
  if (!Group("no_self_move: a joiner on the code's port -1 punches P+1..P+3, never itself, and never moves to itself")) return;
  Side js("nb_self_join");
  js.neighbours_on_loopback = true;
  std::vector<std::unique_ptr<FakePeer>> run;
  std::unique_ptr<online::Lobby> joiner;
  for (int i = 0; i < 20 && !joiner; ++i) {
    if (!PortRun(5, &run)) break;
    const uint16_t below = run[0]->sock.port;
    run[0].reset();  // P-1 becomes the joiner's own port
    joiner = LobbyOn(js, below);
  }
  CHECKF(joiner != nullptr, "no joiner lobby on a code's port -1 in 20 runs");
  if (!joiner) return;
  const uint16_t P = run[1]->sock.port;
  CHECKF(joiner->status().port == uint16_t(P - 1), "the joiner is on %u, the code on %u", joiner->status().port, P);
  const int64_t t0 = NowUs();
  joiner->Join(Addr(P));
  CHECK(WaitState(*joiner, State::kConnecting, 200));
  while (NowUs() < t0 + 1600 * 1000) SleepMs(5);
  for (int i = 2; i <= 4; ++i)
    CHECKF(run[size_t(i)]->Count(wire::Type::kPunch) >= 1, "P+%d got %d Punches by 1.6 s", i - 1, run[size_t(i)]->Count(wire::Type::kPunch));
  CHECKF(js.log.Count("punch received") == 0, "%d 'punch received' lines (the joiner punched itself)", js.log.Count("punch received"));
  CHECKF(js.log.Count(kMovedPrefix) == 0, "%d moved lines", js.log.Count(kMovedPrefix));
}

static void TestNeighboursNeedPublic() {
  if (!Group("neighbours_need_public: with the test seam off (127.0.0.1 is not public) a joiner sends no neighbour Punch")) return;
  Side js("nb_np_join");  // neighbours_on_loopback stays false
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  std::vector<std::unique_ptr<FakePeer>> run;
  CHECKF(PortRun(5, &run), "no run of 5 consecutive loopback ports in 20 bases");
  if (run.size() != 5) return;
  FakePeer& p = *run[1];
  const uint16_t P = p.sock.port;
  const std::array<FakePeer*, 4> nb = NeighboursOf1(run);
  const int64_t t0 = NowUs();
  joiner.Join(Addr(P));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  while (NowUs() < t0 + 1600 * 1000) SleepMs(5);
  for (FakePeer* f : nb)
    CHECKF(f->All().empty(), "P%+d got %zu datagrams by 1.6 s", int(f->sock.port) - int(P), f->All().size());
  CHECKF(js.log.Count(kAlsoPunching) == 0, "also punching lines %d", js.log.Count(kAlsoPunching));
  CHECKF(p.Count(wire::Type::kHello) >= 1, "the code's port got %d Hellos", p.Count(wire::Type::kHello));
}

static void TestNeighboursHost() {
  if (!Group("neighbours_host: a host punches the reached code's ports +1 +2 +3 -1 from 1 s after each Reach out press, while hosting")) return;
  Side hs("nb_h_host");
  hs.neighbours_on_loopback = true;
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  const int64_t th = NowUs();
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  std::vector<std::unique_ptr<FakePeer>> jr, kr;
  CHECKF(PortRun(5, &jr), "no run of 5 consecutive loopback ports (J) in 20 bases");
  if (jr.size() != 5) return;
  const uint16_t J = jr[1]->sock.port;
  const std::array<FakePeer*, 4> jn = NeighboursOf1(jr);
  while (NowUs() < th + 1500 * 1000) SleepMs(5);  // a delay counted from the Host would be over by now
  const int64_t t0 = NowUs();
  host.ReachOut(Addr(J));
  const bool j_got = WaitFor([&] { return FirstUsFrom(*jr[1], wire::Type::kPunch, t0) >= 0; }, 400);
  CHECKF(j_got && FirstUsFrom(*jr[1], wire::Type::kPunch, t0) < t0 + 400 * 1000, "J's first Punch at %lld ms (< 400)",
         MsAfter(FirstUsFrom(*jr[1], wire::Type::kPunch, t0), t0));
  CHECKF(WaitFor([&] {
           for (FakePeer* f : jn)
             if (FirstUsFrom(*f, wire::Type::kPunch, t0) < 0) return false;
           return true;
         }, 1500),
         "a neighbour of J got no Punch within 1.5 s of the press");
  for (FakePeer* f : jn) {
    const int64_t first = FirstUsFrom(*f, wire::Type::kPunch, t0);
    const int d = int(f->sock.port) - int(J);
    std::printf("info: neighbours_host: J%+d: first Punch at %lld ms\n", d, MsAfter(first, t0));
    CHECKF(first >= t0 + 1000 * 1000 - kFirstSendSlackUs && first < t0 + 1500 * 1000 && BarePunches(*f),
           "J%+d: first Punch at %lld ms (1000 - slack <= t < 1500), bare %d", d,
           MsAfter(first, t0), int(BarePunches(*f)));
  }
  CHECKF(WaitFor([&] { return hs.log.Count(kReachAlso) == 1 && hs.log.Count(ReachAlsoLine(J)) == 1; }, 300),
         "reaching out lines %d (naming J %d)", hs.log.Count(kReachAlso), hs.log.Count(ReachAlsoLine(J)));
  // phase 2: Reach out to another code K: K's neighbours from 1 s after that press, J's run no longer
  CHECKF(PortRun(5, &kr), "no run of 5 consecutive loopback ports (K) in 20 bases");
  if (kr.size() != 5) return;
  const uint16_t K = kr[1]->sock.port;
  const std::array<FakePeer*, 4> kn = NeighboursOf1(kr);
  while (NowUs() < t0 + 1500 * 1000) SleepMs(5);
  const int64_t t1 = NowUs();
  host.ReachOut(Addr(K));
  CHECKF(WaitFor([&] { return FirstUsFrom(*kr[1], wire::Type::kPunch, t1) >= 0; }, 400), "K got no Punch within 400 ms of the press");
  CHECKF(WaitFor([&] {
           for (FakePeer* f : kn)
             if (FirstUsFrom(*f, wire::Type::kPunch, t1) < 0) return false;
           return true;
         }, 1600),
         "a neighbour of K got no Punch within 1.6 s of the second press");
  for (FakePeer* f : kn) {
    const int64_t first = FirstUsFrom(*f, wire::Type::kPunch, t1);
    const int d = int(f->sock.port) - int(K);
    std::printf("info: neighbours_host: K%+d: first Punch at %lld ms\n", d, MsAfter(first, t1));
    CHECKF(first >= t1 + 1000 * 1000 - kFirstSendSlackUs && first < t1 + 1500 * 1000, "K%+d: first Punch at %lld ms (1000 - slack <= t < 1500)", d,
           MsAfter(first, t1));
  }
  CHECKF(WaitFor([&] { return hs.log.Count(kReachAlso) == 2 && hs.log.Count(ReachAlsoLine(K)) == 1; }, 300),
         "reaching out lines %d (naming K %d)", hs.log.Count(kReachAlso), hs.log.Count(ReachAlsoLine(K)));
  const int64_t t2 = NowUs();
  int jlate = 0;
  for (auto& f : jr) jlate += CountIn(*f, wire::Type::kPunch, t1 + 100 * 1000, t2 + 1);
  CHECKF(jlate == 0, "%d Punches to J's run from 100 ms after the second press", jlate);
  // phase 3: Host again ends the Punches
  const int64_t t3 = NowUs();
  host.Host(0);
  while (NowUs() < t3 + 800 * 1000) SleepMs(5);
  int after = 0;
  for (auto* r : {&jr, &kr})
    for (auto& f : *r) after += CountIn(*f, wire::Type::kPunch, t3 + 100 * 1000, t3 + 800 * 1000);
  CHECKF(after == 0, "%d Punches to the runs in [100, 800) ms after Host", after);
  CHECKF(hs.log.Count(kReachAlso) == 2, "reaching out lines %d at the end", hs.log.Count(kReachAlso));
}

static void TestNeighboursHostNeedPublic() {
  if (!Group("neighbours_host_need_public: with the test seam off a host's Reach out punches the code only")) return;
  Side hs("nb_hnp_host");  // neighbours_on_loopback stays false
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  std::vector<std::unique_ptr<FakePeer>> jr;
  CHECKF(PortRun(5, &jr), "no run of 5 consecutive loopback ports in 20 bases");
  if (jr.size() != 5) return;
  const uint16_t J = jr[1]->sock.port;
  const std::array<FakePeer*, 4> jn = NeighboursOf1(jr);
  const int64_t t0 = NowUs();
  host.ReachOut(Addr(J));
  CHECKF(WaitFor([&] { return FirstUsFrom(*jr[1], wire::Type::kPunch, t0) >= 0; }, 400), "J got no Punch within 400 ms");
  while (NowUs() < t0 + 1600 * 1000) SleepMs(5);
  for (FakePeer* f : jn) CHECKF(f->All().empty(), "J%+d got %zu datagrams by 1.6 s", int(f->sock.port) - int(J), f->All().size());
  CHECKF(hs.log.Count(kReachAlso) == 0, "reaching out lines %d", hs.log.Count(kReachAlso));
  CHECKF(jr[1]->Count(wire::Type::kPunch) >= 3, "J got %d Punches by 1.6 s", jr[1]->Count(wire::Type::kPunch));
}

static void TestMoveRealHost() {
  if (!Group("move_real_host: a real host's Reach out from its own port moves the joiner there: Connected, no B")) return;
  Side hs("nb_mr_host"), js("nb_mr_join");
  hs.neighbours_on_loopback = true;
  js.neighbours_on_loopback = true;
  js.timeout_ms = 6000;  // as the other move groups (final review M5): the 3000 ms wait never meets the timeout
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  std::vector<uint16_t> taken{joiner.status().port};
  std::unique_ptr<online::Lobby> host = LobbyAway(hs, &taken);
  const uint16_t P = PortAway(taken);  // the code: nobody there
  CHECKF(host && P != 0, "fixture: host lobby %d, dead code port %u", host ? 1 : 0, P);
  if (!host || P == 0) return;
  const uint16_t Q = host->status().port;
  host->Host(0);
  CHECK(WaitState(*host, State::kHosting, 1000));
  joiner.Join(Addr(P));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  const rules::Nat nat = joiner.status().nat;
  host->ReachOut(joiner.status().my_code);
  CHECKF(WaitFor([&] { return host->status().state == State::kConnected && joiner.status().state == State::kConnected; }, 3000),
         "host %s, joiner %s (event '%s')", online::StateName(host->status().state), online::StateName(joiner.status().state),
         joiner.status().event.c_str());
  CHECKF(WaitFor([&] { return js.log.Count(MovedLine(Q, P)) == 1 && js.log.Count(kMovedPrefix) == 1; }, 300),
         "moved lines %d (from Q, code P: %d)", js.log.Count(kMovedPrefix), js.log.Count(MovedLine(Q, P)));
  CHECKF(js.log.Count("connect: other_port:") == 0, "other_port lines %d", js.log.Count("connect: other_port:"));
  std::string ev;
  CHECKF(WaitFor([&] {
           ev = js.Events();
           return Contains(ev, kConnectedText);
         }, 1000),
         "events.txt has no Connected line");
  const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, nat, P);
  CHECKF(!Contains(ev, b) && LastEventText(ev) == kConnectedText, "events.txt: B %d, last '%s'", int(Contains(ev, b)),
         LastEventText(ev).c_str());
}

static void TestMoveFollowsTarget() {
  if (!Group("move_follows_target: after a move the next Hello goes to the new port at once, neighbour Punches follow it, the code still gets Hellos")) return;
  Side js("nb_mf_join");
  js.neighbours_on_loopback = true;
  js.timeout_ms = 6000;  // the group runs to about 2 s
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  const uint16_t jp = joiner.status().port;
  std::vector<std::unique_ptr<FakePeer>> run;
  CHECKF(PortRun(6, &run), "no run of 6 consecutive loopback ports in 20 bases");
  if (run.size() != 6) return;
  FakePeer& p = *run[1];   // the code P (silent); run = P-1 .. P+4
  FakePeer& q = *run[2];   // Q = P+1: the host's other port
  FakePeer& p4 = *run[5];  // P+4 = Q+3: a neighbour of Q, not of P
  const uint16_t P = p.sock.port, Q = q.sock.port;
  const int64_t t0 = NowUs();
  joiner.Join(Addr(P));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  // Q's Punch follows, within 20 ms, the first Hello P receives at or after t0 + 1000 ms (neighbour Punches have started;
  // the next periodic Hello is about 380 ms away)
  Rx hello;
  bool got = false;
  while (!got && NowUs() < t0 + 2500 * 1000) {
    for (const Rx& r : p.Of(wire::Type::kHello))
      if (r.us >= t0 + 1000 * 1000) {
        hello = r;
        got = true;
        break;
      }
    if (!got) std::this_thread::yield();
  }
  const int64_t tp = NowUs();
  q.Send(jp, wire::Type::kPunch, 0, {});
  {
    std::string times;
    for (const Rx& r : p.Of(wire::Type::kHello)) times += " " + std::to_string(MsAfter(r.us, t0));
    std::printf("info: move_follows_target: P's Hellos at (ms):%s; Q's Punch at %lld ms\n", times.c_str(), MsAfter(tp, t0));
  }
  CHECKF(got && tp - hello.us < 100 * 1000, "the Punch %lld us after P's Hello at %lld ms (got %d)", (long long)(tp - hello.us),
         MsAfter(hello.us, t0), int(got));
  CHECKF(CountAllIn(p4, t0, tp) == 0, "P+4 got %d datagrams before the Punch", CountAllIn(p4, t0, tp));
  const bool q_hello = WaitFor([&] { return FirstUsFrom(q, wire::Type::kHello, tp) >= 0; }, 300);
  CHECKF(q_hello && FirstUsFrom(q, wire::Type::kHello, tp) < tp + 150 * 1000, "Q's first Hello at %lld ms after the Punch (< 150)",
         MsAfter(FirstUsFrom(q, wire::Type::kHello, tp), tp));
  while (NowUs() < tp + 700 * 1000) SleepMs(5);
  CHECKF(CountIn(p4, wire::Type::kPunch, tp, tp + 700 * 1000) >= 1, "P+4 (Q+3) got no Punch within 700 ms of the move");
  CHECKF(CountIn(p, wire::Type::kPunch, tp, tp + 700 * 1000) >= 1, "P (Q-1) got no Punch within 700 ms of the move");
  CHECKF(CountIn(q, wire::Type::kPunch, tp + 50 * 1000, tp + 700 * 1000) == 0, "Q got %d Punches from 50 ms after the move",
         CountIn(q, wire::Type::kPunch, tp + 50 * 1000, tp + 700 * 1000));
  CHECKF(CountIn(p, wire::Type::kHello, tp + 50 * 1000, tp + 700 * 1000) >= 1, "P (the code) got %d Hellos in [50, 700) ms after the move",
         CountIn(p, wire::Type::kHello, tp + 50 * 1000, tp + 700 * 1000));
  CHECKF(WaitFor([&] { return js.log.Count(MovedLine(Q, P)) == 1; }, 300), "moved lines %d (from Q, code P: %d)", js.log.Count(kMovedPrefix),
         js.log.Count(MovedLine(Q, P)));
  // final review M2: the move does not log a second also-punching line (nb_logged is reset only by Join); the neighbour
  // sends to Q's ports ran above (P+4 got a Punch), so a reset line would be in the log by now
  CHECKF(js.log.Count(kAlsoPunching) == 1 && js.log.Count(AlsoLine(P)) == 1, "also punching lines %d (naming the code %d, Q %d)",
         js.log.Count(kAlsoPunching), js.log.Count(AlsoLine(P)), js.log.Count(AlsoLine(Q)));
}

// The move groups' fixture: a seam-on joiner and n FakePeers (P, Q, R ...) on ports more than 3 apart from each other and
// from the joiner's port.
struct MoveFixture {
  Side js;
  online::Lobby joiner;
  std::vector<std::unique_ptr<FakePeer>> peers;
  uint16_t jp = 0;
  bool ok = false;
  MoveFixture(const char* tag, int n, uint32_t timeout_ms = 6000) : js(tag) {
    js.neighbours_on_loopback = true;
    js.timeout_ms = timeout_ms;
    if (!StartLobby(joiner, js)) return;
    jp = joiner.status().port;
    std::vector<uint16_t> taken{jp};
    for (int i = 0; i < n; ++i) {
      peers.push_back(PeerAway(&taken));
      if (!peers.back()) return;
    }
    ok = true;
  }
  FakePeer& operator[](size_t i) { return *peers[i]; }
  uint16_t Port(size_t i) const { return peers[i]->sock.port; }
};

static void TestMoveOnlyByPunch() {
  if (!Group("move_only_by_punch: a Welcome and a Hello from another port show B and move nothing; a Punch from there moves")) return;
  MoveFixture fx("nb_mo_join", 2);
  CHECKF(fx.ok, "fixture: no joiner or no ports apart");
  if (!fx.ok) return;
  FakePeer &p = fx[0], &q = fx[1];
  const uint16_t P = fx.Port(0), Q = fx.Port(1);
  fx.joiner.Join(Addr(P));
  CHECK(WaitState(fx.joiner, State::kConnecting, 200));
  const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, fx.joiner.status().nat, P);
  const int64_t tq = NowUs();
  q.Send(fx.jp, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kNone, fx.js.build, "dev", "", 0x0F0F0F01u));
  q.Send(fx.jp, wire::Type::kHello, 0, HelloBody(fx.js.build, "dev", kFilesText));
  online::Status st;
  CHECKF(WaitFor([&] {
           st = fx.joiner.status();
           return st.event == b;
         }, 500),
         "no B at once: event '%s'", st.event.c_str());
  CHECKF(WaitFor([&] { return fx.js.log.Count("connect: other_port:") == 1; }, 300), "other_port lines %d", fx.js.log.Count("connect: other_port:"));
  while (NowUs() < tq + 900 * 1000) SleepMs(5);
  CHECKF(fx.js.log.Count(kMovedPrefix) == 0, "moved lines %d after a Welcome and a Hello", fx.js.log.Count(kMovedPrefix));
  CHECKF(CountIn(p, wire::Type::kHello, tq, tq + 900 * 1000) >= 1 && q.Count(wire::Type::kHello) == 0,
         "in 900 ms: P got %d Hellos, Q %d", CountIn(p, wire::Type::kHello, tq, tq + 900 * 1000), q.Count(wire::Type::kHello));
  const int64_t tp = NowUs();
  q.Send(fx.jp, wire::Type::kPunch, 0, {});
  CHECKF(WaitFor([&] { return fx.js.log.Count(MovedLine(Q, P)) == 1 && fx.js.log.Count(kMovedPrefix) == 1; }, 500),
         "moved lines %d (from Q, code P: %d)", fx.js.log.Count(kMovedPrefix), fx.js.log.Count(MovedLine(Q, P)));
  const bool q_hello = WaitFor([&] { return FirstUsFrom(q, wire::Type::kHello, tp) >= 0; }, 300);
  CHECKF(q_hello && FirstUsFrom(q, wire::Type::kHello, tp) < tp + 150 * 1000, "Q's first Hello at %lld ms after the Punch (< 150)",
         MsAfter(FirstUsFrom(q, wire::Type::kHello, tp), tp));
  q.Send(fx.jp, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kNone, fx.js.build, "dev", "", 0x0F0F0F02u));
  CHECKF(WaitState(fx.joiner, State::kConnected, 1000), "state %s, event '%s'", online::StateName(fx.joiner.status().state),
         fx.joiner.status().event.c_str());
  CHECKF(fx.joiner.status().event == kConnectedText, "event '%s'", fx.joiner.status().event.c_str());
}

static void TestMoveOnce() {
  if (!Group("move_once: a second Punch from a third port moves nothing")) return;
  MoveFixture fx("nb_m1_join", 3);
  CHECKF(fx.ok, "fixture: no joiner or no ports apart");
  if (!fx.ok) return;
  FakePeer &q = fx[1], &r = fx[2];
  const uint16_t P = fx.Port(0), Q = fx.Port(1);
  fx.joiner.Join(Addr(P));
  CHECK(WaitState(fx.joiner, State::kConnecting, 200));
  q.Send(fx.jp, wire::Type::kPunch, 0, {});
  CHECKF(WaitFor([&] { return fx.js.log.Count(MovedLine(Q, P)) == 1; }, 500), "no move to Q: moved lines %d", fx.js.log.Count(kMovedPrefix));
  const int64_t tr = NowUs();
  r.Send(fx.jp, wire::Type::kPunch, 0, {});
  while (NowUs() < tr + 900 * 1000) SleepMs(5);
  CHECKF(fx.js.log.Count(kMovedPrefix) == 1, "moved lines %d in all", fx.js.log.Count(kMovedPrefix));
  CHECKF(CountIn(q, wire::Type::kHello, tr, tr + 900 * 1000) >= 2, "Q got %d Hellos in 900 ms after R's Punch",
         CountIn(q, wire::Type::kHello, tr, tr + 900 * 1000));
  CHECKF(r.Count(wire::Type::kHello) == 0, "R got %d Hellos", r.Count(wire::Type::kHello));
}

static void TestMoveThenFailText() {
  if (!Group("move_then_fail_text: a move shows nothing; the end text is B's with the code's port")) return;
  MoveFixture fx("nb_mft_join", 2, 2000);
  CHECKF(fx.ok, "fixture: no joiner or no ports apart");
  if (!fx.ok) return;
  FakePeer& q = fx[1];
  const uint16_t P = fx.Port(0), Q = fx.Port(1);
  const int64_t t0 = NowUs();
  fx.joiner.Join(Addr(P));
  CHECK(WaitState(fx.joiner, State::kConnecting, 200));
  const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, fx.joiner.status().nat, P);
  while (NowUs() < t0 + 300 * 1000) SleepMs(1);
  q.Send(fx.jp, wire::Type::kPunch, 0, {});
  const std::vector<Snap> v = Watch(fx.joiner, t0 + 2600 * 1000, [](const online::Status& s) { return s.state != State::kConnecting; });
  int b_connecting = 0;
  for (const Snap& s : v) b_connecting += (s.st.state == State::kConnecting && s.st.event == b) ? 1 : 0;
  CHECKF(b_connecting == 0, "B in %d of %zu samples while connecting", b_connecting, v.size());
  const int64_t ms = (v.back().us - t0) / 1000;
  CHECKF(v.back().st.state == State::kOffline && ms >= 2000 && ms < 2500, "state %s after %lld ms (2000 <= t < 2500)",
         online::StateName(v.back().st.state), (long long)ms);
  CHECKF(v.back().st.event == kFailPrefix + b, "end event '%s'", v.back().st.event.c_str());
  CHECKF(WaitFor([&] { return fx.js.log.Count(MovedLine(Q, P)) == 1 && fx.js.log.Count(kMovedPrefix) == 1; }, 300),
         "moved lines %d (from Q, code P: %d)", fx.js.log.Count(kMovedPrefix), fx.js.log.Count(MovedLine(Q, P)));
  CHECKF(fx.js.log.Count("connect: other_port:") == 0, "other_port lines %d", fx.js.log.Count("connect: other_port:"));
}

static void TestMoveThenC() {
  if (!Group("move_then_c: after a move with no answer C shows 3 s later naming the code's port; the end text is B's")) return;
  MoveFixture fx("nb_mc_join", 2, 6000);
  CHECKF(fx.ok, "fixture: no joiner or no ports apart");
  if (!fx.ok) return;
  FakePeer& q = fx[1];
  const uint16_t P = fx.Port(0);
  const int64_t t0 = NowUs();
  fx.joiner.Join(Addr(P));
  CHECK(WaitState(fx.joiner, State::kConnecting, 200));
  const rules::Nat nat = fx.joiner.status().nat;
  const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, nat, P);
  const std::string c = rules::ConnectCaseText(rules::ConnectCase::kReachNoAnswer, nat, P);
  while (NowUs() < t0 + 300 * 1000) SleepMs(1);
  const int64_t m = NowUs();
  q.Send(fx.jp, wire::Type::kPunch, 0, {});
  online::Status st;
  CHECKF(WaitFor([&] {
           st = fx.joiner.status();
           return st.event == c;
         }, RemainingMs(m + 4000 * 1000)),
         "no C (code's port) by 4.0 s after the Punch: event '%s'", st.event.c_str());
  const int64_t ms_c = (NowUs() - m) / 1000;
  CHECKF(ms_c >= 3000 && ms_c < 4000, "C after %lld ms (3000 <= t < 4000)", (long long)ms_c);
  CHECKF(st.state == State::kConnecting, "state %s with the C event", online::StateName(st.state));
  AttemptEnd(fx.joiner, t0, RemainingMs(t0 + 7000 * 1000));
  st = fx.joiner.status();
  CHECKF(st.state == State::kOffline && st.event == kFailPrefix + b, "end %s '%s'", online::StateName(st.state), st.event.c_str());
}

// final review Minor 3: after a move, an answer in another protocol from the code's own address (ForeignLocked's
// FromHost) still ends the attempt at once with the protocol advice, not with B at the timeout.
static void TestMoveProtoFromCode() {
  if (!Group("move_proto_from_code: after a move another protocol's answer from the code's address ends the attempt with the protocol advice, not B")) return;
  MoveFixture fx("nb_mp_join", 2, 2000);
  CHECKF(fx.ok, "fixture: no joiner or no ports apart");
  if (!fx.ok) return;
  FakePeer &p = fx[0], &q = fx[1];
  const uint16_t P = fx.Port(0), Q = fx.Port(1);
  const int64_t t0 = NowUs();
  fx.joiner.Join(Addr(P));
  CHECK(WaitState(fx.joiner, State::kConnecting, 200));
  const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, fx.joiner.status().nat, P);
  q.Send(fx.jp, wire::Type::kPunch, 0, {});
  CHECKF(WaitFor([&] { return fx.js.log.Count(MovedLine(Q, P)) == 1 && fx.js.log.Count(kMovedPrefix) == 1; }, 500),
         "moved lines %d (from Q, code P: %d)", fx.js.log.Count(kMovedPrefix), fx.js.log.Count(MovedLine(Q, P)));
  CHECKF(fx.joiner.status().state == State::kConnecting, "state %s before the foreign answer", online::StateName(fx.joiner.status().state));
  Bytes back = wire::Encode(wire::Type::kWelcome, 0, Bytes(30, 0));
  back[4] = uint8_t(wire::kProto + 1);
  const int64_t tf = NowUs();
  p.sock.SendTo(fx.jp, back);  // from the code P, no longer the target (Q)
  const std::vector<Snap> v = Watch(fx.joiner, t0 + 2600 * 1000, [](const online::Status& s) { return s.state != State::kConnecting; });
  const long long ms = (long long)((v.back().us - tf) / 1000);
  std::printf("info: move_proto_from_code: the foreign answer at %lld ms, the attempt ended %lld ms after it\n", MsAfter(tf, t0), ms);
  CHECKF(v.back().st.state == State::kOffline && ms < 500, "state %s %lld ms after the foreign answer (Offline, < 500)",
         online::StateName(v.back().st.state), ms);
  const std::string ev = v.back().st.event;
  CHECKF(Contains(ev, "network protocol " + std::to_string(wire::kProto + 1)) && Contains(ev, "yours " + std::to_string(wire::kProto)) &&
             Contains(ev, "Check for Updates") && v.back().st.refusal == "proto",
         "end event '%s' (refusal '%s')", ev.c_str(), v.back().st.refusal.c_str());
  CHECKF(!Contains(ev, b), "the end event holds B: '%s'", ev.c_str());
}

static void TestMoveWelcomeFromCode() {
  if (!Group("move_welcome_from_code: after a move the host's Welcome from the code's own address still connects")) return;
  MoveFixture fx("nb_mw_join", 2);
  CHECKF(fx.ok, "fixture: no joiner or no ports apart");
  if (!fx.ok) return;
  FakePeer &p = fx[0], &q = fx[1];
  const uint16_t P = fx.Port(0), Q = fx.Port(1);
  fx.joiner.Join(Addr(P));
  CHECK(WaitState(fx.joiner, State::kConnecting, 200));
  const int64_t tp = NowUs();
  q.Send(fx.jp, wire::Type::kPunch, 0, {});
  CHECKF(WaitFor([&] { return fx.js.log.Count(MovedLine(Q, P)) == 1 && fx.js.log.Count(kMovedPrefix) == 1; }, 500),
         "moved lines %d (from Q, code P: %d)", fx.js.log.Count(kMovedPrefix), fx.js.log.Count(MovedLine(Q, P)));
  const bool q_hello = WaitFor([&] { return FirstUsFrom(q, wire::Type::kHello, tp) >= 0; }, 300);
  CHECKF(q_hello && FirstUsFrom(q, wire::Type::kHello, tp) < tp + 150 * 1000, "Q's first Hello at %lld ms after the Punch (< 150)",
         MsAfter(FirstUsFrom(q, wire::Type::kHello, tp), tp));
  p.Send(fx.jp, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kNone, fx.js.build, "dev", "", 0x0F0F0F03u));
  CHECKF(WaitState(fx.joiner, State::kConnected, 1000), "state %s, event '%s'", online::StateName(fx.joiner.status().state),
         fx.joiner.status().event.c_str());
}

static void TestMoveResetPerAttempt() {
  if (!Group("move_reset_per_attempt: a new attempt starts from its own code: Hellos there, neighbour Punches, one more move")) return;
  Side js("nb_mr2_join");
  js.neighbours_on_loopback = true;
  js.timeout_ms = 6000;  // attempt 1 runs to about 1.6 s
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  const uint16_t jp = joiner.status().port;
  std::vector<std::unique_ptr<FakePeer>> r1, r2;
  const bool runs = PortRun(5, &r1) && PortRun(5, &r2);
  std::vector<uint16_t> taken{jp};
  for (auto* r : {&r1, &r2})
    for (auto& f : *r) taken.push_back(f->sock.port);
  std::unique_ptr<FakePeer> q = runs ? PeerAway(&taken) : nullptr;
  std::unique_ptr<FakePeer> q2 = runs ? PeerAway(&taken) : nullptr;
  CHECKF(runs && q && q2, "fixture: runs %d, Q %d, Q2 %d", int(runs), int(q != nullptr), int(q2 != nullptr));
  if (!runs || !q || !q2) return;
  const uint16_t P = r1[1]->sock.port, P2 = r2[1]->sock.port, Q = q->sock.port, Q2 = q2->sock.port;
  const std::array<FakePeer*, 4> nb2 = NeighboursOf1(r2);
  // attempt 1: code P, a Punch from Q moves; the neighbour Punches (of Q) start 1 s after the Join
  const int64_t t0 = NowUs();
  joiner.Join(Addr(P));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  while (NowUs() < t0 + 300 * 1000) SleepMs(1);
  q->Send(jp, wire::Type::kPunch, 0, {});
  CHECKF(WaitFor([&] { return js.log.Count(MovedLine(Q, P)) == 1; }, 500), "attempt 1: moved lines %d (from Q, code P: %d)",
         js.log.Count(kMovedPrefix), js.log.Count(MovedLine(Q, P)));
  CHECKF(WaitFor([&] { return js.log.Count(kAlsoPunching) == 1; }, RemainingMs(t0 + 1600 * 1000)), "attempt 1: also punching lines %d",
         js.log.Count(kAlsoPunching));
  joiner.Disconnect();
  CHECK(WaitState(joiner, State::kOffline, 500));
  // attempt 2: code P2
  const int64_t t2 = NowUs();
  joiner.Join(Addr(P2));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  CHECKF(WaitFor([&] { return FirstUsFrom(*r2[1], wire::Type::kHello, t2) >= 0; }, 500), "attempt 2: P2 got no Hello within 500 ms");
  CHECKF(WaitFor([&] {
           for (FakePeer* f : nb2)
             if (FirstUsFrom(*f, wire::Type::kPunch, t2) < 0) return false;
           return true;
         }, 1600),
         "attempt 2: a neighbour of P2 got no Punch within 1.6 s");
  int early = 0;
  for (FakePeer* f : nb2) {
    const int64_t first = FirstUsFrom(*f, wire::Type::kPunch, t2);
    early += (first < t2 + 1000 * 1000 - kFirstSendSlackUs) ? 1 : 0;
  }
  CHECKF(early == 0, "attempt 2: %d neighbours of P2 punched before 1000 ms - slack", early);
  q2->Send(jp, wire::Type::kPunch, 0, {});
  CHECKF(WaitFor([&] { return js.log.Count(MovedLine(Q2, P2)) == 1; }, 500), "attempt 2: moved lines %d (from Q2, code P2: %d)",
         js.log.Count(kMovedPrefix), js.log.Count(MovedLine(Q2, P2)));
  CHECKF(js.log.Count(kMovedPrefix) == 2 && js.log.Count(kAlsoPunching) == 2, "moved lines %d, also punching lines %d in all",
         js.log.Count(kMovedPrefix), js.log.Count(kAlsoPunching));
}

static void TestReachOutNoAnswer() {
  if (!Group("reach_out_no_answer: Punches from the code's address and no answer show C 3 s after the first; the end text is C's")) return;
  Side js("cf_rna_join");
  js.timeout_ms = 6000;
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  FakePeer h;  // the host: reaches out every 300 ms, never answers a Hello
  Repeater punches(h, joiner.status().port, wire::Type::kPunch, {}, 300);
  SleepMs(1000);  // Punches before the Join count for nothing
  const int64_t t0 = NowUs();
  joiner.Join(Addr(h.sock.port));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  const int64_t tc = NowUs();
  const rules::Nat nat = joiner.status().nat;
  const std::string c = rules::ConnectCaseText(rules::ConnectCase::kReachNoAnswer, nat, h.sock.port);
  // 3000 ms (kReachNoAnswerMs) from the first Punch received while connecting: nothing yet at 2.5 s
  const std::vector<Snap> early = Watch(joiner, tc + 2500 * 1000);
  int not_connecting_text = 0;
  for (const Snap& s : early) not_connecting_text += s.st.event != kConnectingText ? 1 : 0;
  CHECKF(not_connecting_text == 0 && SnapsNotConnecting(early) == 0, "%d of %zu samples to 2.5 s off the Connecting text (last '%s')",
         not_connecting_text, early.size(), early.back().st.event.c_str());
  online::Status st;
  CHECKF(WaitFor([&] {
           st = joiner.status();
           return st.event == c;
         }, RemainingMs(tc + 4000 * 1000)),
         "no C by 4.0 s: event '%s'", st.event.c_str());
  CHECKF(st.state == State::kConnecting, "state %s with the C event", online::StateName(st.state));
  CHECKF(WaitFor([&] { return js.log.Count("connect: reach_no_answer:") == 1; }, 500), "reach_no_answer lines %d",
         js.log.Count("connect: reach_no_answer:"));
  const int64_t ms = AttemptEnd(joiner, t0, RemainingMs(t0 + 7000 * 1000));
  CHECKF(ms >= 6000 && ms < 6500, "Offline after %lld ms (6000 <= t < 6500)", (long long)ms);
  st = joiner.status();
  CHECK(st.state == State::kOffline);
  CHECKF(st.event == kFailPrefix + c, "end event '%s'", st.event.c_str());
  CHECKF(js.log.Count("connect: reach_no_answer:") == 1, "reach_no_answer lines %d at the end", js.log.Count("connect: reach_no_answer:"));
  punches.End();
  CHECKF(h.Count(wire::Type::kHello) >= 12, "the host got %d Hellos (the joiner keeps trying)", h.Count(wire::Type::kHello));
}

static void TestReachFromOtherPortIsB() {
  if (!Group("reach_from_other_port_is_b: a Ping, then Punches, from another port: B, never C")) return;
  Side js("cf_rob_join");
  js.timeout_ms = 4000;
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  const uint16_t dead = DeadPort();
  const int64_t t0 = NowUs();
  joiner.Join(Addr(dead));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  const online::Status s0 = joiner.status();
  const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, s0.nat, dead);
  const std::string c = rules::ConnectCaseText(rules::ConnectCase::kReachNoAnswer, s0.nat, dead);
  FakePeer other;
  other.Send(s0.port, wire::Type::kPing, 0, wire::EncodePing(wire::Ping{1}));  // first and alone: the kPing path
  online::Status st;
  CHECKF(WaitFor([&] {
           st = joiner.status();
           return st.event == b;
         }, 500),
         "no B within 500 ms of the Ping: event '%s'", st.event.c_str());
  CHECKF(st.state == State::kConnecting, "state %s with the B event", online::StateName(st.state));
  Repeater punches(other, s0.port, wire::Type::kPunch, {}, 300);
  const std::vector<Snap> v =
      Watch(joiner, t0 + 4600 * 1000, [](const online::Status& s) { return s.state != State::kConnecting; });
  punches.End();
  const int64_t ms = (v.back().us - t0) / 1000;
  CHECKF(v.back().st.state == State::kOffline && ms >= 4000 && ms < 4500, "state %s after %lld ms (4000 <= t < 4500)",
         online::StateName(v.back().st.state), (long long)ms);
  CHECKF(punches.sent.load() >= 5, "%d Punches sent", punches.sent.load());
  CHECKF(SnapsWithEvent(v, c) == 0 && SnapsWithEvent(v, kFailPrefix + c) == 0, "C in %d samples", SnapsWithEvent(v, c));
  CHECKF(v.back().st.event == kFailPrefix + b, "end event '%s'", v.back().st.event.c_str());
  CHECKF(js.log.Count("connect: reach_no_answer:") == 0, "reach_no_answer lines %d", js.log.Count("connect: reach_no_answer:"));
  CHECKF(js.log.Count("connect: other_port:") == 1, "other_port lines %d", js.log.Count("connect: other_port:"));
}

static void TestBThenCSameAttempt() {
  if (!Group("b_then_c_same_attempt: a stray Punch shows B at once, the host's Punches C after 3 s; the end text is B's")) return;
  Side js("cf_bc_join");
  js.timeout_ms = 6000;
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  FakePeer h, stray;  // h = the code's address and port; stray = another port
  const int64_t t0 = NowUs();
  joiner.Join(Addr(h.sock.port));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  const int64_t tc = NowUs();
  const online::Status s0 = joiner.status();
  const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, s0.nat, h.sock.port);
  const std::string c = rules::ConnectCaseText(rules::ConnectCase::kReachNoAnswer, s0.nat, h.sock.port);
  stray.Send(s0.port, wire::Type::kPunch, 0, {});
  online::Status st;
  CHECKF(WaitFor([&] {
           st = joiner.status();
           return st.event == b;
         }, 500),
         "no B at once: event '%s'", st.event.c_str());
  CHECKF(st.state == State::kConnecting, "state %s with the B event", online::StateName(st.state));
  Repeater punches(h, s0.port, wire::Type::kPunch, {}, 300, 10);
  CHECKF(WaitFor([&] {
           st = joiner.status();
           return st.event == c;
         }, RemainingMs(tc + 4500 * 1000)),
         "no C: event '%s'", st.event.c_str());
  const int64_t ms_c = (NowUs() - tc) / 1000;
  CHECKF(ms_c >= 3000 && ms_c < 4000, "C after %lld ms (3000 <= t < 4000)", (long long)ms_c);
  CHECKF(st.state == State::kConnecting, "state %s with the C event", online::StateName(st.state));
  const int64_t ms = AttemptEnd(joiner, t0, RemainingMs(t0 + 7000 * 1000));
  punches.End();
  CHECKF(ms >= 6000 && ms < 6500, "Offline after %lld ms (6000 <= t < 6500)", (long long)ms);
  st = joiner.status();
  CHECK(st.state == State::kOffline);
  CHECKF(st.event == kFailPrefix + b, "end event '%s'", st.event.c_str());
  CHECKF(js.log.Count("connect: other_port:") == 1 && js.log.Count("connect: reach_no_answer:") == 1,
         "other_port lines %d, reach_no_answer lines %d", js.log.Count("connect: other_port:"), js.log.Count("connect: reach_no_answer:"));
}

static void TestReachLateEndIsC() {
  if (!Group("reach_late_end_is_c: Punches from 1.5 s on: no C sentence before the end; the end text is C's")) return;
  Side js("cf_rl_join");
  js.timeout_ms = 3000;
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  FakePeer h;
  const int64_t t0 = NowUs();
  joiner.Join(Addr(h.sock.port));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  const online::Status s0 = joiner.status();
  const std::string c = rules::ConnectCaseText(rules::ConnectCase::kReachNoAnswer, s0.nat, h.sock.port);
  Repeater punches(h, s0.port, wire::Type::kPunch, {}, 300, 1500);
  const std::vector<Snap> v =
      Watch(joiner, t0 + 3600 * 1000, [](const online::Status& s) { return s.state != State::kConnecting; });
  punches.End();
  const int64_t ms = (v.back().us - t0) / 1000;
  CHECKF(v.back().st.state == State::kOffline && ms >= 3000 && ms < 3500, "state %s after %lld ms (3000 <= t < 3500)",
         online::StateName(v.back().st.state), (long long)ms);
  CHECKF(punches.sent.load() >= 2, "%d Punches sent before the end", punches.sent.load());
  CHECKF(SnapsWithEvent(v, c) == 0, "C in %d samples", SnapsWithEvent(v, c));
  CHECKF(js.log.Count("connect: reach_no_answer:") == 0, "reach_no_answer lines %d", js.log.Count("connect: reach_no_answer:"));
  CHECKF(v.back().st.event == kFailPrefix + c, "end event '%s'", v.back().st.event.c_str());
}

static net::Config StunCfg(const FakeStun& f1, const FakeStun& f2) {
  net::Config c = LoopCfg();
  c.stun = true;
  c.stun_servers = {Addr(f1.sock.port), Addr(f2.sock.port)};
  c.stun_refresh_ms = 300;
  return c;
}

static void TestOwnAddressSeen() {
  if (!Group("own_address_seen: STUN maps this side to the code's address: D at the first Hello; the end text is D's")) return;
  FakeStun f1, f2;
  f1.answer = Loop(51234);
  f2.answer = Loop(51234);
  f1.Begin();
  f2.Begin();
  Side js("cf_oa_join");
  online::Lobby joiner;
  if (!StartLobby(joiner, js, StunCfg(f1, f2))) return;
  CHECKF(WaitFor([&] { return joiner.status().nat == rules::Nat::kCone; }, 2000), "nat %d", int(joiner.status().nat));
  const uint16_t dead = DeadPort();
  const int64_t t0 = NowUs();
  joiner.Join(Addr(dead));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  const std::string d = rules::ConnectCaseText(rules::ConnectCase::kOwnAddress, joiner.status().nat, dead);
  online::Status st;
  CHECKF(WaitFor([&] {
           st = joiner.status();
           return st.event == d;
         }, 500),
         "no D within 500 ms: event '%s'", st.event.c_str());
  CHECKF(st.state == State::kConnecting, "state %s with the D event", online::StateName(st.state));
  CHECKF(WaitFor([&] { return js.log.Count("connect: own_address:") == 1; }, 500), "own_address lines %d",
         js.log.Count("connect: own_address:"));
  const int64_t ms = AttemptEnd(joiner, t0, 3000);
  CHECKF(ms >= 2000 && ms < 2500, "Offline after %lld ms (2000 <= t < 2500)", (long long)ms);
  st = joiner.status();
  CHECK(st.state == State::kOffline);
  CHECKF(st.event == kFailPrefix + d, "end event '%s'", st.event.c_str());
  CHECKF(js.log.Count("connect: own_address:") == 1, "own_address lines %d at the end", js.log.Count("connect: own_address:"));
}

// Melee roadmap 5 part 4, Task 2 fix 1 (registered after the Task 2 groups): plan Deviation 8b's two gates. STUN maps
// this side to 127.0.0.1 (FakeStun answering Loop(kMapped), as own_address_seen), so with the seam on the code 127.0.0.1:P
// holds this side's own internet address (rules::OwnAddress, ports ignored): no neighbour Punch (the joiner's neighbour
// block in Tick) and no move on a Punch from the code's IP on another port (the move block in HandlePacket); that Punch
// (a hairpinned echo whose source port is not `mapped`) is case B, as before the move existed. kMapped is a port no
// ephemeral bind hands out and is checked to lie outside the run, so the self rule (Deviation 8a: `self` = mapped) never
// skips a run port and cannot stand in for 8b. Fixture rule: P-1 .. P+3 is a PortRun; the joiner targets only P.
static void TestNeighboursOwnAddress() {
  if (!Group("neighbours_own_address: the code holds this side's own internet address: no neighbour Punch and no move; the code's port +1 punching is B")) return;
  constexpr uint16_t kMapped = 1023;
  FakeStun f1, f2;
  f1.answer = Loop(kMapped);
  f2.answer = Loop(kMapped);
  f1.Begin();
  f2.Begin();
  Side js("nb_oa_join");
  js.neighbours_on_loopback = true;
  js.timeout_ms = 4000;  // room for the Punch at 1.6 s and its 500 ms window (the default 2000 would end the attempt)
  online::Lobby joiner;
  if (!StartLobby(joiner, js, StunCfg(f1, f2))) return;
  CHECKF(WaitFor([&] { return joiner.status().nat == rules::Nat::kCone; }, 2000), "nat %d", int(joiner.status().nat));
  rules::Endpoint me;
  CHECKF(rules::ParseJoinCode(joiner.status().my_code, &me) && me == Loop(kMapped), "my code '%s' (want the mapped 127.0.0.1:%u)",
         joiner.status().my_code.c_str(), kMapped);
  const uint16_t jp = joiner.status().port;
  std::vector<std::unique_ptr<FakePeer>> run;
  CHECKF(PortRun(5, &run), "no run of 5 consecutive loopback ports in 20 bases");
  if (run.size() != 5) return;
  FakePeer& p = *run[1];  // the code: P (run = P-1 .. P+3)
  const uint16_t P = p.sock.port;
  FakePeer& p1 = *run[2];  // P+1: the code's IP on another port, not `mapped`
  const std::array<FakePeer*, 4> nb = NeighboursOf1(run);
  CHECKF(std::abs(int(kMapped) - int(P)) > 4, "the mapped port %u lies in the run around %u", kMapped, P);
  const int64_t t0 = NowUs();
  joiner.Join(Addr(P));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  const rules::Nat nat = joiner.status().nat;
  const std::string d = rules::ConnectCaseText(rules::ConnectCase::kOwnAddress, nat, P);
  const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, nat, P);
  online::Status st;
  // the gates' condition is in force: D shows at the first Hello (own_address_seen's rule)
  CHECKF(WaitFor([&] {
           st = joiner.status();
           return st.event == d;
         }, 500),
         "no D within 500 ms (OwnAddress not in force): event '%s'", st.event.c_str());
  // 8b, the neighbour block: nothing to P-1, P+1, P+2, P+3 by 1.6 s (unguarded, the first Punch goes at 1000 ms)
  while (NowUs() < t0 + 1600 * 1000) SleepMs(5);
  for (FakePeer* f : nb)
    CHECKF(f->All().empty(), "P%+d got %zu datagrams by 1.6 s (a neighbour Punch while the code holds our own address)",
           int(f->sock.port) - int(P), f->All().size());
  CHECKF(js.log.Count(kAlsoPunching) == 0, "also punching lines %d", js.log.Count(kAlsoPunching));
  CHECKF(p.Count(wire::Type::kHello) >= 1 && p.Count(wire::Type::kPunch) == 0, "the code's port: %d Hellos, %d Punches",
         p.Count(wire::Type::kHello), p.Count(wire::Type::kPunch));
  // 8b, the move block: P+1 punches the joiner; no move (the Hellos stay on P), B at once as before the move existed
  const int64_t tp = NowUs();
  p1.Send(jp, wire::Type::kPunch, 0, {});
  CHECKF(WaitFor([&] {
           st = joiner.status();
           return st.event == b;
         }, 500),
         "no B at once after P+1's Punch: event '%s'", st.event.c_str());
  CHECKF(WaitFor([&] { return js.log.Count("connect: other_port:") == 1; }, 300), "other_port lines %d", js.log.Count("connect: other_port:"));
  while (NowUs() < tp + 500 * 1000) SleepMs(5);
  CHECKF(js.log.Count(kMovedPrefix) == 0, "moved lines %d (moved to its own address)", js.log.Count(kMovedPrefix));
  CHECKF(CountIn(p1, wire::Type::kHello, tp, tp + 500 * 1000) == 0 && CountIn(p, wire::Type::kHello, tp, tp + 500 * 1000) >= 1,
         "in 500 ms after the Punch: P+1 got %d Hellos, P %d", CountIn(p1, wire::Type::kHello, tp, tp + 500 * 1000),
         CountIn(p, wire::Type::kHello, tp, tp + 500 * 1000));
  // the end: B comes before D in ConnectFailText (FinalCase); D's line stays the one logged at the first Hello
  const int64_t ms = AttemptEnd(joiner, t0, RemainingMs(t0 + 5000 * 1000));
  CHECKF(ms >= 4000 && ms < 4500, "Offline after %lld ms (4000 <= t < 4500)", (long long)ms);
  st = joiner.status();
  CHECKF(st.state == State::kOffline && st.event == kFailPrefix + b, "end: %s '%s'", online::StateName(st.state), st.event.c_str());
  CHECKF(js.log.Count("connect: own_address:") == 1, "own_address lines %d", js.log.Count("connect: own_address:"));
}

static void TestOwnAddressLate() {
  if (!Group("own_address_late: D shows once STUN's answer changes to the code's address")) return;
  FakeStun f1, f2;
  f1.answer = Pub(51234);
  f2.answer = Pub(51234);
  f1.Begin();
  f2.Begin();
  Side js("cf_oal_join");
  js.timeout_ms = 4000;
  online::Lobby joiner;
  if (!StartLobby(joiner, js, StunCfg(f1, f2))) return;
  CHECKF(WaitFor([&] { return joiner.status().nat == rules::Nat::kCone; }, 2000), "nat %d", int(joiner.status().nat));
  const uint16_t dead = DeadPort();
  const int64_t t0 = NowUs();
  joiner.Join(Addr(dead));
  CHECK(WaitState(joiner, State::kConnecting, 200));
  const int64_t tc = NowUs();
  const std::string d = rules::ConnectCaseText(rules::ConnectCase::kOwnAddress, joiner.status().nat, dead);
  const std::vector<Snap> early = Watch(joiner, tc + 500 * 1000);
  CHECKF(SnapsWithEvent(early, d) == 0 && SnapsNotConnecting(early) == 0, "D in %d of %zu samples in the first 500 ms",
         SnapsWithEvent(early, d), early.size());
  f1.Set(Loop(51234));
  f2.Set(Loop(51234));
  online::Status st;
  CHECKF(WaitFor([&] {
           st = joiner.status();
           return st.event == d;
         }, 1500),
         "no D within 1500 ms of the change: event '%s'", st.event.c_str());
  CHECKF(st.state == State::kConnecting, "state %s with the D event", online::StateName(st.state));
  const int64_t ms = AttemptEnd(joiner, t0, RemainingMs(t0 + 5000 * 1000));
  CHECKF(ms >= 4000 && ms < 4500, "Offline after %lld ms (4000 <= t < 4500)", (long long)ms);
  st = joiner.status();
  CHECKF(st.state == State::kOffline && st.event == kFailPrefix + d, "end: %s '%s'", online::StateName(st.state), st.event.c_str());
  CHECKF(js.log.Count("connect: own_address:") == 1, "own_address lines %d", js.log.Count("connect: own_address:"));
}

static void TestOwnAddressThenConnect() {
  if (!Group("own_address_then_connect: D shows, then a real host on loopback is found and the event is Connected")) return;
  FakeStun f1, f2;
  f1.answer = Loop(51234);
  f2.answer = Loop(51234);
  f1.Begin();
  f2.Begin();
  Side hs("cf_oac_host"), js("cf_oac_join");
  online::Lobby host, joiner;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js, StunCfg(f1, f2))) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  const uint16_t hp = host.status().port;
  CHECKF(WaitFor([&] { return joiner.status().nat == rules::Nat::kCone; }, 2000), "nat %d", int(joiner.status().nat));
  const rules::Nat nat = joiner.status().nat;
  joiner.Join(Addr(hp));
  // no test socket sends here, and over loopback the join may complete before a 5 ms poll sees kConnecting
  CHECK(WaitFor([&] {
    const State s = joiner.status().state;
    return s == State::kConnecting || s == State::kConnected;
  }, 200));
  CHECKF(WaitState(joiner, State::kConnected, 3000), "state %s, event '%s'", online::StateName(joiner.status().state),
         joiner.status().event.c_str());
  const std::string d = rules::ConnectCaseText(rules::ConnectCase::kOwnAddress, nat, hp);
  std::string ev;
  CHECK(WaitFor([&] {
    ev = js.Events();
    return Contains(ev, kConnectedText);
  }, 1000));
  const size_t pd = ev.find(d), pc = ev.find(kConnectedText);
  CHECKF(pd != std::string::npos && pd < pc, "events.txt: D at %zu, Connected at %zu", pd, pc);
  CHECKF(joiner.status().event == kConnectedText, "final event '%s'", joiner.status().event.c_str());
}

static void TestRecordResetPerAttempt() {
  if (!Group("record_reset_per_attempt: nothing heard carries over to the next attempt, a Disconnect or a Host")) return;
  Side js("cf_rr_join");
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  const uint16_t jp = joiner.status().port;
  const rules::Nat nat = joiner.status().nat;
  // an attempt as other_port_seen: B, then B's end text; returns the code's port
  auto attempt_b = [&](int n) -> uint16_t {
    const uint16_t dead = DeadPort();
    const int64_t t0 = NowUs();
    joiner.Join(Addr(dead));
    CHECKF(WaitState(joiner, State::kConnecting, 200), "attempt %d: not connecting", n);
    const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, nat, dead);
    FakePeer other;
    other.Send(jp, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kNone, js.build, "dev", "", 0x0D0D0D0Du));
    other.Send(jp, wire::Type::kPunch, 0, {});
    online::Status st;
    CHECKF(WaitFor([&] {
             st = joiner.status();
             return st.event == b;
           }, 500),
           "attempt %d: no B, event '%s'", n, st.event.c_str());
    CHECKF(st.state == State::kConnecting, "attempt %d: state %s with the B event", n, online::StateName(st.state));
    const int64_t ms = AttemptEnd(joiner, t0, 3000);
    CHECKF(ms >= 2000 && ms < 2500, "attempt %d: Offline after %lld ms (2000 <= t < 2500)", n, (long long)ms);
    st = joiner.status();
    CHECKF(st.state == State::kOffline && st.event == kFailPrefix + b, "attempt %d: end %s '%s'", n, online::StateName(st.state),
           st.event.c_str());
    return dead;
  };
  auto attempt_a = [&](int n) {  // nothing heard: case A's text
    const uint16_t dead = DeadPort();
    const int64_t t0 = NowUs();
    joiner.Join(Addr(dead));
    CHECKF(WaitState(joiner, State::kConnecting, 200), "attempt %d: not connecting", n);
    const int64_t ms = AttemptEnd(joiner, t0, 3000);
    CHECKF(ms >= 2000 && ms < 2500, "attempt %d: Offline after %lld ms (2000 <= t < 2500)", n, (long long)ms);
    const online::Status st = joiner.status();
    CHECKF(st.state == State::kOffline && st.event == rules::ConnectTimeoutText(nat, dead), "attempt %d: end %s '%s'", n,
           online::StateName(st.state), st.event.c_str());
  };
  attempt_b(1);
  CHECKF(WaitFor([&] { return js.log.Count("connect: other_port:") == 1; }, 300), "other_port lines %d after attempt 1",
         js.log.Count("connect: other_port:"));
  attempt_a(2);
  const uint16_t stale = attempt_b(3);
  CHECKF(WaitFor([&] { return js.log.Count("connect: other_port:") == 2; }, 300), "other_port lines %d after attempt 3",
         js.log.Count("connect: other_port:"));
  // R2.16: the same lobby hosts; its target still holds attempt 3's code. A joiner from 127.0.0.1 on another port is
  // not B (the joiner's record is kept only while connecting, never on a host).
  joiner.Host(0);
  CHECK(WaitState(joiner, State::kHosting, 1000));
  FakePeer fj;
  CHECKF(fj.sock.port != stale, "the fake joiner got the stale target's port %u", stale);
  CHECK(FakeJoin(fj, joiner, js.build) != 0);
  CHECK(WaitFor([&] { return joiner.status().ping_samples >= 1; }, 2000));  // its Pongs came too
  SleepMs(200);                                                              // a deferred log line lands
  CHECKF(js.log.Count("connect: other_port:") == 2, "other_port lines %d after the Host", js.log.Count("connect: other_port:"));
  const std::string ev = js.Events();
  const size_t ph = ev.rfind("Hosting: give the other player your code.");
  const std::string b_stale = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, nat, stale);
  CHECKF(ph != std::string::npos && ev.find(b_stale, ph) == std::string::npos, "events.txt: Hosting at %zu, a B line after it", ph);
  // a Disconnect during an attempt that saw B, then a Join with nothing heard: case A
  {
    const uint16_t dead = DeadPort();
    joiner.Join(Addr(dead));
    CHECK(WaitState(joiner, State::kConnecting, 200));
    FakePeer other;
    other.Send(jp, wire::Type::kPunch, 0, {});
    const std::string b = rules::ConnectCaseText(rules::ConnectCase::kOtherPort, nat, dead);
    CHECKF(WaitFor([&] { return joiner.status().event == b; }, 500), "attempt 4: no B, event '%s'", joiner.status().event.c_str());
    joiner.Disconnect();
    CHECK(WaitState(joiner, State::kOffline, 500));
  }
  attempt_a(5);
}

static void TestOneLostWelcomeNoE() {
  if (!Group("one_lost_welcome_no_e: a second Hello 400 ms after the first, then Pongs: no E")) return;
  Side hs("cf_olw_host");
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  const uint16_t hp = host.status().port;
  FakePeer j;
  const Bytes hello = HelloBody(hs.build, "dev", kFilesText);
  const int64_t t1 = NowUs();
  j.Send(hp, wire::Type::kHello, 0, hello);
  Rx w;
  CHECK(j.Wait(wire::Type::kWelcome, 1000, &w));
  wire::Welcome m;
  CHECK(wire::DecodeWelcome(w.body, &m) && m.refusal == wire::Refusal::kNone && m.session_token != 0);
  CHECK(WaitState(host, State::kConnected, 1000));
  while (NowUs() < t1 + 400 * 1000) SleepMs(2);
  j.Send(hp, wire::Type::kHello, 0, hello);  // our first Welcome was "lost": inside 1000 ms (kUnansweredHelloMs)
  CHECK(j.Wait(wire::Type::kWelcome, 1000, nullptr, 1));  // the same Welcome again
  j.pong_token = m.session_token;                         // R2.18: Pongs only after the second Hello
  CHECKF(WaitFor([&] { return host.status().ping_samples >= 1; }, 2000), "ping samples %d", host.status().ping_samples);
  SleepMs(300);  // deferred log and events.txt lines land
  CHECKF(host.status().event == kConnectedText, "event '%s'", host.status().event.c_str());
  CHECKF(hs.log.Count("still sends joins") == 0, "still-sends-joins lines %d", hs.log.Count("still sends joins"));
  CHECK(!Contains(hs.Events(), rules::kUnansweredJoinerText));
}

// Review Focus 4: seven fixtures run side by side, so their 20 s waits overlap; one timeline loop drives them and records
// samples; every check runs after the loop.
static void TestHostUnansweredJoiner() {
  if (!Group("host_unanswered_joiner: E about 1 s after the Connected, kept through the 20 s drop and the reconnect; a Pong, "
             "another player or Host again ends it; a confirmed peer and the joiner keep the old text"))
    return;
  const std::string e = rules::kUnansweredJoinerText;
  const std::string hosting_text = "Hosting: give the other player your code.";
  Side s1("cf_hu_h1"), s4("cf_hu_h4"), s5("cf_hu_h5"), s6("cf_hu_h6"), s7("cf_hu_h7"), s2("cf_hu_h2"), sj2("cf_hu_j2"),
      sj3("cf_hu_j3");
  online::Lobby h1, h4, h5, h6, h7, h2, j2, j3;
  if (!StartLobby(h1, s1) || !StartLobby(h4, s4) || !StartLobby(h5, s5) || !StartLobby(h6, s6) || !StartLobby(h7, s7) ||
      !StartLobby(h2, s2) || !StartLobby(j2, sj2) || !StartLobby(j3, sj3))
    return;
  online::Lobby* hosts[] = {&h1, &h4, &h5, &h6, &h7, &h2};
  for (online::Lobby* h : hosts) h->Host(0);
  bool all_hosting = true;
  for (online::Lobby* h : hosts) all_hosting = WaitState(*h, State::kHosting, 1000) && all_hosting;
  CHECK(all_hosting);
  const uint16_t p1 = h1.status().port, p4 = h4.status().port, p5 = h5.status().port, p6 = h6.status().port,
                 p7 = h7.status().port, p2 = h2.status().port;
  FakePeer f1, f4, f5, f6, f7, k5, stranger, f3;
  const uint64_t build = s1.build;
  const Bytes hello = HelloBody(build, "dev", kFilesText);
  // the joiners whose answers never come back: a valid Hello every 400 ms, never a Pong
  Repeater r1(f1, p1, wire::Type::kHello, hello, 400), r4(f4, p4, wire::Type::kHello, hello, 400),
      r5(f5, p5, wire::Type::kHello, hello, 400), r6(f6, p6, wire::Type::kHello, hello, 400),
      r7(f7, p7, wire::Type::kHello, hello, 400);
  j2.Join(Addr(p2));  // (ii) a real joiner
  j3.Join(Addr(f3.sock.port));  // (iii) a real joiner to a host that never answers a Ping

  struct Rec {
    int64_t us;
    State state;
    std::string event;
    uint16_t peer_port;
    int pings;
  };
  auto rec = [](online::Lobby& l) {
    const online::Status s = l.status();
    return Rec{NowUs(), s.state, s.event, s.peer_port, s.ping_samples};
  };
  std::vector<Rec> v1, v4, v5, v6, v7, v2, v3;
  // (i)
  int64_t c1 = -1, r1t = -1, stop1 = -1, h1t = -1;
  // (i-b)
  int64_t c4 = -1, e4 = -1, p4t = -1, ok4 = -1;
  // (i-c)
  int64_t c5 = -1, e5 = -1, stop5 = -1, k5t = -1, ok5 = -1;
  // (i-d)
  int64_t c6 = -1, e6 = -1, pause6 = -1, drop6 = -1, u6 = -1, ref6 = -1, kn6 = -1, ok6 = -1;
  std::string drop6_event, ok6_event;
  // (i-e)
  int64_t c7 = -1, pause7 = -1, drop7 = -1, host7 = -1, kn7 = -1, ok7 = -1;
  std::string ok7_event;
  // (ii), (iii)
  int64_t stop2 = -1, drop2 = -1, w3 = -1, c3 = -1, off3 = -1;
  std::string drop2_event, off3_event;
  bool d1 = false, d4 = false, d5 = false, d6 = false, d7 = false, d2 = false, d3 = false;
  const int64_t loop0 = NowUs();
  while (!(d1 && d4 && d5 && d6 && d7 && d2 && d3) && NowUs() - loop0 < 50 * 1000000LL) {
    // (i): the log count is read before the sample, so a Connected sample after a drop line is the reconnect
    if (!d1) {
      const int dropped = s1.log.Count("never answered a ping");
      const Rec a = rec(h1);
      v1.push_back(a);
      if (c1 < 0 && a.state == State::kConnected) c1 = a.us;
      if (c1 >= 0 && r1t < 0 && dropped >= 1 && a.state == State::kConnected) r1t = a.us;
      if (r1t >= 0 && stop1 < 0 && a.us >= r1t + 500 * 1000) {
        r1.End();  // J1 stops knocking
        stop1 = NowUs();
      }
      if (stop1 >= 0 && h1t < 0 && a.us > stop1 && a.state == State::kHosting) h1t = a.us;
      d1 = h1t >= 0 && a.us >= h1t + 1100 * 1000;
    }
    // (i-b): after the early E, J4 answers Pings with the token of the host's newest Welcome
    if (!d4) {
      const Rec a = rec(h4);
      v4.push_back(a);
      if (c4 < 0 && a.state == State::kConnected) c4 = a.us;
      if (e4 < 0 && a.event == e) {
        e4 = a.us;
        const std::vector<Rx> ws = f4.Of(wire::Type::kWelcome);
        wire::Welcome m;
        if (!ws.empty() && wire::DecodeWelcome(ws.back().body, &m) && m.session_token != 0) {
          f4.pong_token = m.session_token;
          p4t = NowUs();
        }
      }
      if (p4t >= 0 && ok4 < 0 && a.us > p4t && a.event == kConnectedText) ok4 = a.us;
      d4 = (ok4 >= 0 && a.us >= ok4 + 300 * 1000) || (p4t >= 0 && a.us > p4t + 1500 * 1000) ||
           (e4 < 0 && c4 >= 0 && a.us > c4 + 3000 * 1000);
      if (d4) r4.End();
    }
    // (i-c): J5 stops after the early E (or after 3 s without it); after the drop K5 sends one valid Hello. K5 lands with
    // H5 kHosting (J5 stopped ~19 s before the drop), so there is no tentative peer and no "replaces" line
    if (!d5) {
      const Rec a = rec(h5);
      v5.push_back(a);
      if (c5 < 0 && a.state == State::kConnected) c5 = a.us;
      if (e5 < 0 && a.event == e) e5 = a.us;
      if (stop5 < 0 && c5 >= 0 && (e5 >= 0 || a.us > c5 + 3000 * 1000)) {
        r5.End();
        stop5 = NowUs();
      }
      if (stop5 >= 0 && k5t < 0 && a.us > stop5 && a.state == State::kHosting) {
        k5.Send(p5, wire::Type::kHello, 0, hello);
        k5t = NowUs();
      } else if (k5t >= 0 && ok5 < 0 && a.us > k5t && a.state == State::kConnected && a.peer_port == k5.sock.port &&
                 a.event == kConnectedText) {
        ok5 = a.us;
      }
      d5 = (ok5 >= 0) || (k5t >= 0 && a.us > k5t + 1500 * 1000) || (stop5 >= 0 && k5t < 0 && a.us > stop5 + 22000 * 1000);
    }
    // (i-d): J6 pauses 2 s after the Connected; after the drop a stranger with another build is refused; then J6 knocks
    if (!d6) {
      const Rec a = rec(h6);
      v6.push_back(a);
      if (c6 < 0 && a.state == State::kConnected) c6 = a.us;
      if (c6 >= 0 && e6 < 0 && a.event == e) e6 = a.us;
      if (c6 >= 0 && pause6 < 0 && a.us > c6 + 2000 * 1000) {
        r6.paused = true;
        pause6 = NowUs();
      }
      if (pause6 >= 0 && drop6 < 0 && a.us > pause6 && a.state == State::kHosting) {
        drop6 = a.us;
        drop6_event = a.event;
        stranger.Send(p6, wire::Type::kHello, 0, HelloBody(build + 1, "dev", kFilesText));
        u6 = NowUs();
      } else if (u6 >= 0 && ref6 < 0 && a.us > u6 && a.event.rfind("Refused a player with a different build.", 0) == 0) {
        ref6 = a.us;
        f6.Send(p6, wire::Type::kHello, 0, hello);  // J6 knocks again
        kn6 = NowUs();
      } else if (kn6 >= 0 && ok6 < 0 && a.us > kn6 && a.state == State::kConnected && a.peer_port == f6.sock.port) {
        ok6 = a.us;
        ok6_event = a.event;
      }
      d6 = ok6 >= 0 || (u6 >= 0 && a.us > u6 + 2000 * 1000) || (pause6 >= 0 && drop6 < 0 && a.us > pause6 + 22000 * 1000);
    }
    // (i-e): J7 pauses 2 s after the Connected; after the drop Disconnect + Host; then J7 sends one valid Hello
    if (!d7) {
      const Rec a = rec(h7);
      v7.push_back(a);
      if (c7 < 0 && a.state == State::kConnected) c7 = a.us;
      if (c7 >= 0 && pause7 < 0 && a.us > c7 + 2000 * 1000) {
        r7.paused = true;
        pause7 = NowUs();
      }
      if (pause7 >= 0 && drop7 < 0 && a.us > pause7 && a.state == State::kHosting) {
        drop7 = a.us;
        h7.Disconnect();
        h7.Host(0);
      } else if (drop7 >= 0 && host7 < 0 && a.us > drop7 && a.state == State::kHosting && a.event == hosting_text) {
        host7 = a.us;
        f7.Send(p7, wire::Type::kHello, 0, hello);
        kn7 = NowUs();
      } else if (kn7 >= 0 && ok7 < 0 && a.us > kn7 && a.state == State::kConnected) {
        ok7 = a.us;
        ok7_event = a.event;
      }
      d7 = ok7 >= 0 || (drop7 >= 0 && a.us > drop7 + 2000 * 1000) || (pause7 >= 0 && drop7 < 0 && a.us > pause7 + 22000 * 1000);
    }
    // (ii): once J2 is connected and confirmed, its transport stops
    if (!d2) {
      const Rec a = rec(h2);
      v2.push_back(a);
      if (stop2 < 0 && a.state == State::kConnected && a.pings >= 1 && j2.status().state == State::kConnected) {
        j2.transport().Stop();
        stop2 = NowUs();
      } else if (stop2 >= 0 && drop2 < 0 && a.us > stop2 && a.state == State::kHosting) {
        drop2 = a.us;
        drop2_event = a.event;
      }
      d2 = drop2 >= 0 || (stop2 < 0 && a.us > loop0 + 5000 * 1000) || (stop2 >= 0 && a.us > stop2 + 22000 * 1000);
    }
    // (iii): the fake host answers J3's first Hello with a valid Welcome and never answers a Ping
    if (!d3) {
      if (w3 < 0 && f3.Count(wire::Type::kHello) >= 1) {
        const Rx hl = f3.Of(wire::Type::kHello)[0];
        f3.Send(hl.from, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kNone, build, "dev", "", 0x33333333u));
        w3 = NowUs();
      }
      const Rec a = rec(j3);
      v3.push_back(a);
      if (c3 < 0 && a.state == State::kConnected) c3 = a.us;
      if (c3 >= 0 && off3 < 0 && a.state == State::kOffline) {
        off3 = a.us;
        off3_event = a.event;
      }
      d3 = off3 >= 0 || (c3 < 0 && a.us > loop0 + 5000 * 1000) || (c3 >= 0 && a.us > c3 + 22000 * 1000);
    }
    SleepMs(10);
  }
  r1.End();
  r4.End();
  r5.End();
  r6.End();
  r7.End();
  SleepMs(300);  // deferred log and events.txt lines land
  std::printf("info: host_unanswered_joiner timeline %lld ms\n", (long long)((NowUs() - loop0) / 1000));
  auto ms = [](int64_t a, int64_t b) { return (long long)((a - b) / 1000); };
  auto first_event = [](const std::vector<Rec>& v, const std::string& text, int64_t from) -> const Rec* {
    for (const Rec& r : v)
      if (r.us >= from && r.event == text) return &r;
    return nullptr;
  };

  // (i) early E at 1.0-2.0 s, the drop at about 20 s, the reconnect keeps E, the second drop keeps E
  CHECK(c1 >= 0);
  const int64_t conn1 = s1.log.FirstUs("joiner connected");
  const Rec* e1 = first_event(v1, e, 0);
  CHECKF(e1 && conn1 >= 0 && e1->us - conn1 >= 1000 * 1000 && e1->us - conn1 <= 2000 * 1000 && e1->state == State::kConnected,
         "(i) early E %lld ms after the Connected, state %s", e1 ? ms(e1->us, conn1) : -1LL,
         e1 ? online::StateName(e1->state) : "-");
  CHECKF(s1.log.Count("still sends joins") == 1, "(i) still-sends-joins lines %d", s1.log.Count("still sends joins"));
  const int64_t drop1 = s1.log.FirstUs("never answered a ping");
  CHECKF(drop1 >= 0 && conn1 >= 0 && drop1 - conn1 >= 19500 * 1000 && drop1 - conn1 <= 21500 * 1000,
         "(i) the drop line %lld ms after the Connected", drop1 >= 0 ? ms(drop1, conn1) : -1LL);
  const Rec* rr1 = nullptr;
  for (const Rec& r : v1)
    if (r.us == r1t) rr1 = &r;
  CHECKF(rr1 && drop1 >= 0 && r1t - drop1 <= 1000 * 1000 && rr1->peer_port == f1.sock.port, "(i) the reconnect %lld ms after the drop, peer %u",
         rr1 && drop1 >= 0 ? ms(r1t, drop1) : -1LL, rr1 ? rr1->peer_port : 0);
  CHECKF(s1.log.Count("knocks again") == 1, "(i) knocks-again lines %d", s1.log.Count("knocks again"));
  int not_e1 = 0, after1 = 0;
  for (const Rec& r : v1)
    if (drop1 >= 0 && r.us >= drop1) {
      ++after1;
      not_e1 += r.event != e ? 1 : 0;
    }
  CHECKF(after1 > 0 && not_e1 == 0, "(i) %d of %d samples after the drop without E", not_e1, after1);
  CHECKF(Occurrences(s1.Events(), kConnectedText) == 1, "(i) events.txt holds the Connected line %d times",
         Occurrences(s1.Events(), kConnectedText));
  CHECKF(h1t >= 0 && r1t >= 0 && h1t - r1t <= 20500 * 1000, "(i) Hosting again %lld ms after the reconnect",
         h1t >= 0 && r1t >= 0 ? ms(h1t, r1t) : -1LL);
  CHECKF(h1t >= 0 && !v1.empty() && v1.back().us >= h1t + 1000 * 1000 && v1.back().state == State::kHosting && v1.back().event == e,
         "(i) 1 s after the second drop: %s '%s'", v1.empty() ? "-" : online::StateName(v1.back().state),
         v1.empty() ? "" : v1.back().event.c_str());
  CHECKF(s1.log.Count("never answered a ping") == 2, "(i) never-answered lines %d", s1.log.Count("never answered a ping"));

  // (i-b) a Pong after the early E brings "Connected to the other player." within 1 s
  CHECKF(e4 >= 0 && p4t >= 0, "(i-b) precondition: early E %lld ms after the Connected, Pongs set %d",
         e4 >= 0 && c4 >= 0 ? ms(e4, c4) : -1LL, p4t >= 0 ? 1 : 0);
  CHECKF(e4 >= 0 && p4t >= 0 && ok4 >= 0 && ok4 - p4t <= 1000 * 1000, "(i-b) Connected %lld ms after the Pongs began",
         ok4 >= 0 ? ms(ok4, p4t) : -1LL);
  CHECKF(e4 >= 0 && p4t >= 0 && !v4.empty() && v4.back().pings >= 1, "(i-b) ping samples %d", v4.empty() ? -1 : v4.back().pings);

  // (i-c) another player after the drop: Connected at once
  CHECKF(e5 >= 0, "(i-c) precondition: no early E (c5 %lld)", (long long)c5);
  CHECKF(k5t >= 0 && ok5 >= 0 && ok5 - k5t <= 500 * 1000, "(i-c) K5 Connected %lld ms after its Hello",
         k5t >= 0 && ok5 >= 0 ? ms(ok5, k5t) : -1LL);
  const int repl5 = s5.log.Count("replaces the tentative peer");
  CHECKF(repl5 == 0, "(i-c) replacement lines %d", repl5);

  // (i-d) a stranger's refusal changed the event line after the drop; J6's knock sets E again
  CHECKF(drop6 >= 0 && drop6_event == e, "(i-d) the drop's event '%s'", drop6_event.c_str());
  CHECKF(ref6 >= 0, "(i-d) the stranger's refusal never showed");
  CHECKF(ok6 >= 0 && ok6_event == e, "(i-d) J6 knocks again: connected %d, event '%s'", ok6 >= 0 ? 1 : 0, ok6_event.c_str());

  // (i-e) Host again ends the hold
  CHECKF(drop7 >= 0 && host7 >= 0, "(i-e) drop %d, hosting again %d", drop7 >= 0 ? 1 : 0, host7 >= 0 ? 1 : 0);
  CHECKF(ok7 >= 0 && ok7_event == kConnectedText && ok7 - kn7 <= 500 * 1000, "(i-e) J7's Hello: connected %d after %lld ms, event '%s'",
         ok7 >= 0 ? 1 : 0, ok7 >= 0 ? ms(ok7, kn7) : -1LL, ok7_event.c_str());

  // (ii) a confirmed peer that goes silent: the old text
  CHECKF(stop2 >= 0, "(ii) J2 never connected and confirmed");
  CHECKF(drop2 >= 0 && drop2_event == kLostText && drop2 - stop2 >= 19000 * 1000 && drop2 - stop2 <= 21500 * 1000,
         "(ii) Hosting %lld ms after J2 stopped, event '%s'", drop2 >= 0 && stop2 >= 0 ? ms(drop2, stop2) : -1LL, drop2_event.c_str());

  // (iii) the joiner's own 20 s drop: the old text (E is the host's only)
  CHECKF(w3 >= 0 && c3 >= 0, "(iii) J3 never connected (Welcome sent %d)", w3 >= 0 ? 1 : 0);
  CHECKF(off3 >= 0 && off3_event == kLostText && off3 - c3 >= 19500 * 1000 && off3 - c3 <= 21500 * 1000,
         "(iii) Offline %lld ms after the Connected, event '%s'", off3 >= 0 && c3 >= 0 ? ms(off3, c3) : -1LL, off3_event.c_str());
}

// =====================================================================================================
// carry 2d: replies to unauthenticated sources - at most 10 per 1,000 ms, never larger than the trigger
// =====================================================================================================

static void TestReplyBounds() {
  if (!Group("replies to strangers: <= 10 per second in total, never larger than the datagram that triggered them")) return;
  Side hs("bounds_host");
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  const uint16_t hp = host.status().port;
  Udp a;
  const Bytes bad = wire::Encode(wire::Type::kHello, 0, HelloBody(hs.build + 1, "", kFilesText));  // a build refusal each
  for (int i = 0; i < 50; ++i) a.SendTo(hp, bad);
  int replies = 0, oversize = 0;
  int64_t first_us = 0;
  const int64_t t0 = NowUs();
  while (NowUs() - t0 < 900'000) {
    Bytes d;
    if (!a.Recv(10, &d)) continue;
    if (!first_us) first_us = NowUs();
    ++replies;
    oversize += d.size() > bad.size() ? 1 : 0;
  }
  CHECKF(replies == 10, "%d replies to 50 Hellos within 900 ms (want exactly 10)", replies);
  CHECK(oversize == 0);
  // the window slides: 1.1 s after the first reply, 3 more get 3 replies
  while (NowUs() - first_us < 1'100'000) SleepMs(5);
  for (int i = 0; i < 3; ++i) a.SendTo(hp, bad);
  int more = 0;
  for (Bytes d; a.Recv(300, &d);) ++more;
  CHECKF(more == 3, "%d replies to 3 Hellos after the window", more);
  SleepMs(1100);
  // size: a 32-byte Hello cannot carry back even an empty refusal ("dev": 34 bytes) -> nothing; 38 bytes -> a reply <= 38
  // (both gained the two bytes of the empty suits text in Task 5, so the relation is the old one)
  const Bytes tiny = wire::Encode(wire::Type::kHello, 0, HelloBody(hs.build + 1, "", ""));
  CHECK(tiny.size() == 32);
  a.SendTo(hp, tiny);
  Bytes d;
  CHECK(!a.Recv(300, &d));
  const Bytes small = wire::Encode(wire::Type::kHello, 0, HelloBody(hs.build + 1, "", "x=1234"));
  CHECK(small.size() == 38);
  a.SendTo(hp, small);
  CHECK(a.Recv(300, &d));
  CHECKF(d.size() <= small.size(), "reply of %zu bytes to %zu", d.size(), small.size());
  wire::Packet pk;
  wire::Welcome w;
  CHECK(wire::Decode(d, &pk) == wire::Drop::kNone && wire::DecodeWelcome(pk.body, &w) && w.refusal == wire::Refusal::kBuild);
  CHECK(host.status().state == State::kHosting);
}

static void TestProto() {
  if (!Group("another protocol version: the host answers in its own; the joiner goes Offline with advice")) return;
  Side hs("proto_host");
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  const uint16_t hp = host.status().port;
  Udp a;
  Bytes foreign = wire::Encode(wire::Type::kHello, 0, Bytes(40, 1));
  foreign[4] = uint8_t(wire::kProto + 1);
  a.SendTo(hp, foreign);
  Bytes d;
  CHECK(a.Recv(500, &d));
  CHECKF(d.size() <= foreign.size() && d.size() >= wire::kHeaderBytes, "reply %zu bytes", d.size());
  wire::Packet pk;
  wire::Welcome w;
  CHECK(wire::Decode(d, &pk) == wire::Drop::kNone && pk.type == wire::Type::kWelcome && wire::DecodeWelcome(pk.body, &w) &&
        w.refusal == wire::Refusal::kProto);
  CHECKF(Contains(host.status().event, "network protocol"), "host event '%s'", host.status().event.c_str());
  CHECK(host.status().refusal == "proto");
  Bytes bare = wire::Encode(wire::Type::kHello, 0, Bytes{});  // 12 bytes: no answer fits
  bare[4] = uint8_t(wire::kProto + 1);
  a.SendTo(hp, bare);
  CHECK(!a.Recv(300, &d));
  // the joiner: its target answers in protocol kProto + 1
  Side js("proto_join");
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  FakePeer fake;
  Udp stranger;
  joiner.Join(Addr(fake.sock.port));
  Rx hello;
  CHECK(fake.Wait(wire::Type::kHello, 1000, &hello));
  Bytes back = wire::Encode(wire::Type::kWelcome, 0, Bytes(30, 0));
  back[4] = uint8_t(wire::kProto + 1);
  stranger.SendTo(hello.from, back);  // from someone else: ignored (counted kProto by the transport)
  SleepMs(200);
  CHECK(joiner.status().state == State::kConnecting);
  fake.sock.SendTo(hello.from, back);
  CHECK(WaitState(joiner, State::kOffline, 1000));
  const std::string ev = joiner.status().event;
  CHECKF(Contains(ev, "network protocol " + std::to_string(wire::kProto + 1)) && Contains(ev, "yours " + std::to_string(wire::kProto)) &&
             Contains(ev, "Check for Updates") && joiner.status().refusal == "proto",
         "joiner event '%s'", ev.c_str());
}

// RecompLauncher (issue #27 Task 2): Providers::updates_by_launcher changes only what THIS player is shown; every text the
// lobby SENDS (Welcome.text for a build or protocol refusal, the joiner's BootReply refusal) keeps today's bytes.
static void TestLauncherTexts() {
  if (!Group("RecompLauncher: the local update texts name the launcher; the texts sent to the other player do not")) return;
  const std::string proto_sent = "The other player's game speaks network protocol " + std::to_string(wire::kProto + 1) + ", yours " +
                                 std::to_string(wire::kProto) + ": you have the older game - press Check for Updates, then restart the game.";
  {  // the host in launcher mode refuses an older-build joiner: its own line uses the launcher wording, Welcome.text is today's
    Side hs("rl_host");
    hs.release = "alpha-v0.3.0";
    hs.updates_by_launcher = true;
    online::Lobby host;
    if (!StartLobby(host, hs)) return;
    host.Host(0);
    CHECK(WaitState(host, State::kHosting, 1000));
    FakePeer bad;
    bad.Send(host.status().port, wire::Type::kHello, 0, HelloBody(hs.build.load() + 1, "alpha-v0.3.1", kFilesText));
    Rx r;
    CHECK(bad.Wait(wire::Type::kWelcome, 1000, &r));
    wire::Welcome w;
    CHECK(wire::DecodeWelcome(r.body, &w) && w.refusal == wire::Refusal::kBuild);
    // The reply is never larger than the Hello (anti-amplification), so the text arrives cut to fit: it must be a prefix of
    // today's text that reaches past the point where today's and the launcher text part ("...v0.3.1): ").
    const std::string today = "You have an older release (v0.3.0, the other player v0.3.1): press Check for Updates, then restart the game.";
    CHECK(today == rules::MismatchAdvice("alpha-v0.3.0", "alpha-v0.3.1", false));
    const size_t parts = std::string("You have an older release (v0.3.0, the other player v0.3.1): ").size();
    CHECKF(w.text.size() > parts + 2 && today.rfind(w.text, 0) == 0, "sent '%s'", w.text.c_str());
    CHECK(WaitFor([&] { return !host.status().event.empty(); }, 1000));
    const std::string ev = host.status().event;
    CHECKF(ev == "Refused a player with a different build. " + rules::MismatchAdvice("alpha-v0.3.0", "alpha-v0.3.1", true),
           "host event '%s'", ev.c_str());
    // a protocol refusal from the same host: the Welcome carries today's text
    Udp a;
    Bytes foreign = wire::Encode(wire::Type::kHello, 0, Bytes(400, 1));  // room for the whole text (no reply is larger)
    foreign[4] = uint8_t(wire::kProto + 1);
    a.SendTo(host.status().port, foreign);
    Bytes d;
    CHECK(a.Recv(500, &d));
    wire::Packet pk;
    wire::Welcome pw;
    CHECK(wire::Decode(d, &pk) == wire::Drop::kNone && wire::DecodeWelcome(pk.body, &pw) && pw.refusal == wire::Refusal::kProto);
    CHECKF(pw.text == proto_sent, "proto sent '%s'", pw.text.c_str());
  }
  {  // the joiner in launcher mode, refused for its build: its own advice uses the launcher wording
    Side hs("rl_bhost"), js("rl_bjoin");
    hs.release = "alpha-v0.3.1";
    js.release = "alpha-v0.3.0";
    js.build = hs.build + 1;
    js.updates_by_launcher = true;
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    host.Host(0);
    CHECK(WaitState(host, State::kHosting, 1000));
    joiner.Join(Addr(host.status().port));
    CHECK(WaitFor([&] { return joiner.status().state == State::kOffline && !joiner.status().event.empty(); }, 2000));
    CHECK(WaitFor([&] { return Contains(host.status().event, "Refused"); }, 1000));
    const std::string ev = joiner.status().event;
    CHECKF(ev == "You have an older release (v0.3.0, the other player v0.3.1): close the game and update it in RecompLauncher.",
           "joiner event '%s'", ev.c_str());
    // the host (no launcher) shows today's host-seat line
    CHECKF(host.status().event == "Refused a player with a different build. " + rules::MismatchAdvice("alpha-v0.3.1", "alpha-v0.3.0"),
           "host event '%s'", host.status().event.c_str());
  }
  {  // the joiner in launcher mode, answered in another protocol
    Side js("rl_pjoin");
    js.updates_by_launcher = true;
    online::Lobby joiner;
    if (!StartLobby(joiner, js)) return;
    FakePeer fake;
    joiner.Join(Addr(fake.sock.port));
    Rx hello;
    CHECK(fake.Wait(wire::Type::kHello, 1000, &hello));
    Bytes back = wire::Encode(wire::Type::kWelcome, 0, Bytes(30, 0));
    back[4] = uint8_t(wire::kProto + 1);
    fake.sock.SendTo(hello.from, back);
    CHECK(WaitState(joiner, State::kOffline, 1000));
    const std::string ev = joiner.status().event;
    CHECKF(ev == "The other player's game speaks network protocol " + std::to_string(wire::kProto + 1) + ", yours " +
                     std::to_string(wire::kProto) + ": you have the older game - close the game and update it in RecompLauncher.",
           "joiner event '%s'", ev.c_str());
  }
  {  // the hand-off names another build: the joiner (launcher) shows the bracket form, the host gets today's text
    Side hs("rl_hhost"), js("rl_hjoin");
    js.updates_by_launcher = true;
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    CHECK(ConnectPair(host, joiner));
    CHECK(WaitCanStart(host));
    hs.build = hs.build.load() + 1;  // the host's build changes after the handshake: its hand-off names the new one
    host.StartSession();
    CHECK(WaitFor([&] { return Contains(host.status().event, "could not take the session"); }, 4000));
    const char* kSent =
        "The host runs a different build of the game: both players need the same release (Check for Updates in the Online tab).";
    CHECKF(host.status().event == std::string("The other player's game could not take the session: ") + kSent, "host event '%s'",
           host.status().event.c_str());
    CHECKF(joiner.status().event ==
               "The host runs a different build of the game: both players need the same release (update in RecompLauncher).",
           "joiner event '%s'", joiner.status().event.c_str());
    CHECK(hs.restarts == 0 && js.restarts == 0);
    host.Stop();
    joiner.Stop();
  }
}

// =====================================================================================================

// =====================================================================================================
// Fix round 1
// =====================================================================================================

// The hand-off a fake joiner received over the chunks carrying token T (all the chunks it has seen; Clear it before
// a second start). False when no complete boot message arrived within ms.
// With ack_to, the fake also acknowledges the whole message to that port (as a joiner that received it), so the
// host's transfer is complete: only a BootReply may then restart it.
static bool BootFrom(FakePeer& f, uint32_t T, handoff::Handoff* h, int ms = 1000, uint16_t ack_to = 0) {
  std::vector<uint8_t> msg;
  wire::Ack done;
  WaitFor([&] {
    wire::ReliableReceiver rr;
    for (const Rx& r : f.Of(wire::Type::kChunk)) {
      wire::Chunk c;
      wire::Ack a;
      if (r.token == T && wire::DecodeChunk(r.body, &c) && rr.OnChunk(c, &a) == wire::ReliableReceiver::Result::kComplete) {
        uint8_t type = 0;
        msg = rr.Take(&type);
        done = a;
        return true;
      }
    }
    return false;
  }, ms);
  if (!msg.empty() && ack_to) f.Send(ack_to, wire::Type::kAck, T, wire::EncodeAck(done));
  return !msg.empty() && handoff::Unpack(msg, h).empty();
}

// I-1b: every yes is lost, the host gives up at 15 s ('did not answer'); a late yes for that boot still restarts it
// with the same hand-off. A second StartSession ends that window: a yes for the OLD token is then ignored. Two pairs
// run at once, so the 15 s are waited once.
static void TestLateBootReply() {
  if (!Group("fix I-1b: a late yes restarts the host with the same hand-off; a yes for an older boot does not")) return;
  Side as("late_a"), bs("late_b");
  online::Lobby a, b;
  if (!StartLobby(a, as) || !StartLobby(b, bs)) return;
  a.Host(0);
  b.Host(0);
  CHECK(WaitState(a, State::kHosting, 1000) && WaitState(b, State::kHosting, 1000));
  FakePeer fa, fb;
  const uint32_t Ta = FakeJoin(fa, a, as.build), Tb = FakeJoin(fb, b, bs.build);
  CHECK(Ta != 0 && Tb != 0 && WaitCanStart(a) && WaitCanStart(b));
  const uint16_t ap = a.status().port, bp = b.status().port;
  a.StartSession();
  b.StartSession();
  handoff::Handoff ha, hb1;
  // the fakes acknowledge every chunk (the transfers complete) and never answer (every yes lost): neither host may
  // restart on the acks (plan mutant (a), now deterministic)
  CHECK(BootFrom(fa, Ta, &ha, 1000, ap) && BootFrom(fb, Tb, &hb1, 1000, bp));
  SleepMs(500);
  CHECKF(a.status().state == State::kStarting && b.status().state == State::kStarting && as.restarts == 0 && bs.restarts == 0,
         "after the acks: A %s B %s, restarts %d/%d", online::StateName(a.status().state), online::StateName(b.status().state),
         as.restarts.load(), bs.restarts.load());
  CHECK(WaitFor([&] { return a.status().state == State::kConnected && b.status().state == State::kConnected; }, 16500));
  CHECKF(Contains(a.status().event, "did not answer") && Contains(b.status().event, "did not answer"), "events '%s' / '%s'",
         a.status().event.c_str(), b.status().event.c_str());
  // B: a newer start, then a yes for the OLD token
  fb.Clear();
  b.StartSession();
  CHECK(WaitState(b, State::kStarting, 500));
  handoff::Handoff hb2;
  CHECK(BootFrom(fb, Tb, &hb2) && hb2.session_token != hb1.session_token);
  fb.Send(bp, wire::Type::kBootReply, Tb, BootReplyBody(hb1.session_token, 1, ""));
  // A: the late yes for its (only) boot
  fa.Send(ap, wire::Type::kBootReply, Ta, BootReplyBody(ha.session_token, 1, ""));
  CHECKF(WaitFor([&] { return as.restarts.load() == 1; }, 1000), "the late yes did not restart the host (state %s)",
         online::StateName(a.status().state));
  Bytes written;
  handoff::Handoff hw;
  CHECK(ReadFile(as.HandoffPath(), &written) && handoff::Unpack(written, &hw).empty());
  CHECK(hw.session_token == ha.session_token && hw.seed == ha.seed && hw.role == handoff::Role::kHost);
  SleepMs(300);
  CHECKF(b.status().state == State::kStarting && bs.restarts == 0 && !fs::exists(bs.HandoffPath()),
         "a yes for the old boot moved B: %s, restarts %d", online::StateName(b.status().state), bs.restarts.load());
  // positive control: the yes for B's current boot restarts it
  fb.Send(bp, wire::Type::kBootReply, Tb, BootReplyBody(hb2.session_token, 1, ""));
  CHECK(WaitFor([&] { return bs.restarts.load() == 1; }, 1000));
}

// Task 12 carry 2h: every BootReply is lost, but the joiner restarted: its session Hello (packet token and body token =
// the boot's hand-off token) reaches the host's lobby. That is a late yes: the host restarts with the same hand-off.
// A session Hello with another token, or with the right token from another address, keeps the kSession answer.
static void TestLateYesBySessionHello() {
  if (!Group("carry 2h: a session Hello with the current boot's token from the peer restarts the host (a late yes)")) return;
  Side as("lyh_a");
  online::Lobby a;
  if (!StartLobby(a, as)) return;
  a.Host(0);
  CHECK(WaitState(a, State::kHosting, 1000));
  FakePeer fa;
  const uint32_t Ta = FakeJoin(fa, a, as.build);
  CHECK(Ta != 0 && WaitCanStart(a));
  const uint16_t ap = a.status().port;
  a.StartSession();
  handoff::Handoff ha;
  CHECK(BootFrom(fa, Ta, &ha, 1000, ap));  // the transfer completes; no BootReply is ever sent
  SleepMs(300);
  CHECKF(a.status().state == State::kStarting && as.restarts == 0, "after the acks: %s, restarts %d",
         online::StateName(a.status().state), as.restarts.load());
  // (1) another token (the boot's ^ 1) from the peer: no restart, and (final review R1-1) no answer either: a lobby that
  // is starting a session stays silent to a session Hello, so it can never end the other side's session at its start
  fa.Clear();
  const uint32_t drops0 = Drops(a.status(), wire::Drop::kToken);
  const uint32_t wrong = ha.session_token ^ 1u;
  fa.Send(ap, wire::Type::kHello, wrong, HelloBody(as.build, "dev", "", 1, 2, wrong));
  Rx w;
  CHECK(!fa.Wait(wire::Type::kWelcome, 500, &w));
  // (2) the right token from another address: silent too, no restart
  FakePeer other;
  other.Send(ap, wire::Type::kHello, ha.session_token, HelloBody(as.build, "dev", "", 1, 2, ha.session_token));
  Rx w2;
  CHECK(!other.Wait(wire::Type::kWelcome, 500, &w2));
  CHECKF(Drops(a.status(), wire::Drop::kToken) == drops0 + 2, "kToken %u -> %u (both counted, not answered)", drops0,
         Drops(a.status(), wire::Drop::kToken));
  SleepMs(200);
  CHECKF(a.status().state == State::kStarting && as.restarts == 0 && !fs::exists(as.HandoffPath()),
         "a wrong session Hello moved the host: %s, restarts %d", online::StateName(a.status().state), as.restarts.load());
  // (3) the boot's token from the peer: the late yes
  fa.Clear();
  fa.Send(ap, wire::Type::kHello, ha.session_token, HelloBody(as.build, "dev", "", 1, 2, ha.session_token));
  CHECKF(WaitFor([&] { return as.restarts.load() == 1; }, 1000), "the session Hello did not restart the host (state %s)",
         online::StateName(a.status().state));
  Bytes written;
  handoff::Handoff hw;
  CHECK(ReadFile(as.HandoffPath(), &written) && handoff::Unpack(written, &hw).empty());
  CHECK(hw.session_token == ha.session_token && hw.seed == ha.seed && hw.role == handoff::Role::kHost);
  // the late yes is not answered kSession (the joiner would give up)
  Rx w3;
  CHECK(!fa.Wait(wire::Type::kWelcome, 300, &w3));
  // a second session Hello does not restart it twice
  fa.Send(ap, wire::Type::kHello, ha.session_token, HelloBody(as.build, "dev", "", 1, 2, ha.session_token));
  SleepMs(300);
  CHECK(as.restarts.load() == 1);
}

static handoff::Handoff SessionHandoff(uint16_t peer_port, uint32_t token) {
  handoff::Handoff h;
  h.build = 0x0DA4000000000001ull;
  h.release = "dev";
  h.role = handoff::Role::kJoiner;
  h.delay = 2;
  h.local_port = DeadPort();
  h.peer = Loop(peer_port);
  h.session_token = token;
  h.seed = 1;
  h.guest_settings = GuestText();
  return h;
}

// I-1a: the restarted side's session Hello reaches a game that did NOT restart (a lobby): the lobby answers kSession and
// the session process gives up at once (Status::session_refused), well before np_live's frame-0 limit.
static void TestSessionRefused() {
  if (!Group("fix I-1a: a lobby answers a session Hello with kSession; the session process gives up after its 3 s grace")) return;
  Side hs("sref_host"), ss("sref_sess");
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  std::atomic<int> left{0};
  online::Lobby sess;
  std::string e;
  const int64_t t0 = NowUs();
  CHECKF(sess.StartInSession(ss.P(), LoopCfg(), SessionHandoff(host.status().port, 0x5E55BEEFu),
                             [&](int32_t, wire::LeaveReason) { ++left; }, &e),
         "StartInSession: %s", e.c_str());
  // final review R1-1: kSession is final only after online::kSessionRefusalGraceMs (3 s) from the first one, with the
  // Hello still going meanwhile (the other game may still be on its way into the session)
  CHECK(WaitFor([&] { return Drops(host.status(), wire::Drop::kToken) >= 1; }, 1000));  // the first kSession answer
  SleepMs(2000);
  CHECKF(!sess.status().session_refused && sess.status().state == State::kConnecting,
         "gave up inside the grace: refused %d, state %s, %lld ms", int(sess.status().session_refused),
         online::StateName(sess.status().state), (long long)((NowUs() - t0) / 1000));
  const uint32_t hellos_in_grace = Drops(host.status(), wire::Drop::kToken);  // each session Hello is one kToken drop
  CHECKF(hellos_in_grace >= 5, "the session Hello stopped during the grace (%u reached the lobby)", hellos_in_grace);
  CHECKF(WaitFor([&] { return sess.status().session_refused; }, 2500), "the session process did not give up by 4.5 s (state %s)",
         online::StateName(sess.status().state));
  const int64_t refused_ms = (NowUs() - t0) / 1000;
  std::printf("info: session refused %lld ms after StartInSession\n", (long long)refused_ms);
  CHECKF(refused_ms >= int64_t(online::kSessionRefusalGraceMs), "refused after %lld ms", (long long)refused_ms);
  const online::Status s = sess.status();
  CHECK(s.state == State::kOffline);
  CHECKF(Contains(s.event, "did not start the session"), "event '%s'", s.event.c_str());
  CHECKF(s.refusal == "session" && host.status().refusal == "session", "refusal %s / %s", s.refusal.c_str(), host.status().refusal.c_str());
  CHECK(host.status().state == State::kHosting && Drops(host.status(), wire::Drop::kToken) >= 1);
  // the source rule: a Welcome kSession from anyone but the hand-off's peer changes nothing
  FakePeer quiet;
  Side qs("sref_quiet");
  online::Lobby q;
  CHECK(q.StartInSession(qs.P(), LoopCfg(), SessionHandoff(quiet.sock.port, 0x5E55BEEFu), nullptr, &e));
  CHECK(quiet.Wait(wire::Type::kHello, 1000));
  Udp third;
  const Bytes ks = WelcomeBody(wire::Refusal::kSession, 1, "", "no", 0);
  third.SendTo(q.status().port, wire::Encode(wire::Type::kWelcome, 0, ks));
  SleepMs(300);
  CHECK(!q.status().session_refused && q.status().state == State::kConnecting);
  CHECK(Drops(q.status(), wire::Drop::kSource) >= 1);
  quiet.sock.SendTo(q.status().port, wire::Encode(wire::Type::kWelcome, 0, ks));  // from the peer: taken
  CHECK(WaitFor([&] { return q.status().session_refused; }, 4000));
  // the grace's purpose: a kSession answer, then the other game's session Hello within the 3 s: the session runs
  FakePeer back;
  Side bs("sref_back");
  online::Lobby b;
  std::atomic<int> back_left{0};
  CHECK(b.StartInSession(bs.P(), LoopCfg(), SessionHandoff(back.sock.port, 0x0BAC0BACu),
                         [&](int32_t, wire::LeaveReason) { ++back_left; }, &e));
  CHECK(back.Wait(wire::Type::kHello, 1000));
  back.sock.SendTo(b.status().port, wire::Encode(wire::Type::kWelcome, 0, ks));
  SleepMs(1000);
  CHECK(!b.status().session_refused && b.status().state == State::kConnecting);
  back.Send(b.status().port, wire::Type::kHello, 0x0BAC0BACu, HelloBody(0x0DA4000000000001ull, "dev", "", 1, 2, 0x0BAC0BACu));
  CHECK(WaitState(b, State::kInSession, 1000));
  SleepMs(3000);  // past the grace of the earlier kSession
  CHECKF(!b.status().session_refused && b.status().state == State::kInSession && back_left == 0,
         "a kSession answer the other game outran ended the session: refused %d state %s", int(b.status().session_refused),
         online::StateName(b.status().state));
}

// Final review R2-I3: the first valid Hello makes a TENTATIVE peer until its first authenticated Pong; a newer valid Hello
// from another address replaces a tentative peer (a stranger, or a Hello spoofed from an address that never answers,
// cannot keep the real friend out), never a confirmed one (that newcomer is refused kBusy).
static void TestTentativePeer() {
  if (!Group("fix R2-I3: a tentative peer is replaced by a newer valid Hello; a confirmed one is not")) return;
  Side hs("tent_host"), js("tent_join"), ts("tent_third");
  online::Lobby host, joiner, third;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js) || !StartLobby(third, ts)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  const uint16_t hp = host.status().port;
  CHECKF(host.status().hint == rules::HostWaitingHint(hp, rules::RouterOutcome::kOff), "hosting hint '%s'", host.status().hint.c_str());
  CHECK(host.status().router == rules::RouterOutcome::kOff);  // LoopCfg: UPnP off
  // the spoofed holder: a valid Hello from an address that never answers a Ping (pong_token stays 0)
  FakePeer spoof;
  spoof.Send(hp, wire::Type::kHello, 0, HelloBody(hs.build, "dev", kFilesText));
  CHECK(spoof.Wait(wire::Type::kWelcome, 1000));
  CHECK(WaitFor([&] { return host.status().state == State::kConnected && host.status().peer_port == spoof.sock.port; }, 1000));
  CHECKF(host.status().peer_address == Addr(spoof.sock.port), "peer address '%s'", host.status().peer_address.c_str());
  CHECK(spoof.Wait(wire::Type::kPing, 1000));  // pinged, never answered
  // an INVALID Hello (another build) from a third address does not replace the tentative peer
  FakePeer bad;
  bad.Send(hp, wire::Type::kHello, 0, HelloBody(hs.build + 1, "dev", kFilesText));
  Rx bw;
  CHECK(bad.Wait(wire::Type::kWelcome, 1000, &bw));
  wire::Welcome bm;
  CHECK(wire::DecodeWelcome(bw.body, &bm) && bm.refusal == wire::Refusal::kBuild);
  CHECK(host.status().peer_port == spoof.sock.port);
  // the real friend joins: it replaces the tentative holder and is confirmed by its first Pong
  joiner.Join(Addr(hp));
  CHECKF(WaitState(joiner, State::kConnected, 3000), "the friend did not get in: %s '%s'", online::StateName(joiner.status().state),
         joiner.status().event.c_str());
  CHECK(WaitFor([&] { return host.status().peer_port == joiner.status().port && host.status().ping_samples >= 1; }, 2000));
  CHECKF(host.status().peer_address == Addr(joiner.status().port), "peer address '%s'", host.status().peer_address.c_str());
  CHECKF(hs.log.Count("replaces the tentative peer") == 1, "replacement log lines %d", hs.log.Count("replaces the tentative peer"));
  // the old holder's packets are now a stranger's
  const uint32_t src0 = Drops(host.status(), wire::Drop::kSource);
  Rx sw;
  CHECK(spoof.Wait(wire::Type::kWelcome, 100, &sw));
  wire::Welcome sm;
  CHECK(wire::DecodeWelcome(sw.body, &sm));
  spoof.Send(hp, wire::Type::kPong, sm.session_token, wire::EncodePing(wire::Ping{1}));
  CHECK(WaitFor([&] { return Drops(host.status(), wire::Drop::kSource) == src0 + 1; }, 1000));
  // the confirmed peer keeps the slot: a newcomer (a real lobby with a valid Hello) is refused kBusy
  third.Join(Addr(hp));
  CHECK(WaitFor([&] { return third.status().state == State::kOffline && !third.status().event.empty(); }, 2000));
  CHECKF(third.status().refusal == "busy", "third's refusal %s ('%s')", third.status().refusal.c_str(), third.status().event.c_str());
  SleepMs(300);
  CHECK(host.status().state == State::kConnected && joiner.status().state == State::kConnected &&
        host.status().peer_port == joiner.status().port);
  // the joiner shows the host's address too
  CHECKF(joiner.status().peer_address == Addr(hp), "joiner's peer address '%s'", joiner.status().peer_address.c_str());
}

// Final review R2-M3 (part 1: the harness's lobby-only peer): the restart into the session did not happen: the lobby is a
// lobby again (the host hosting, the joiner Offline) with an event line, and answers a session Hello with kSession again.
// Outside kRestarting it does nothing.
static void TestRestartFailed() {
  if (!Group("fix R2-M3: a lobby whose restart did not happen is a lobby again and answers kSession")) return;
  Side hs("rfail_host"), js("rfail_join"), cs("rfail_ctl");
  online::Lobby host, joiner, ctl;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js) || !StartLobby(ctl, cs)) return;
  CHECK(ConnectPair(host, joiner) && WaitCanStart(host));
  host.StartSession();
  CHECK(WaitFor([&] { return hs.restarts.load() == 1 && js.restarts.load() == 1; }, 3000));
  host.RestartFailed("error 2");
  joiner.RestartFailed("error 5");
  CHECK(WaitFor([&] { return host.status().state == State::kHosting && joiner.status().state == State::kOffline; }, 1000));
  CHECKF(host.status().event == "Could not restart into the online session (error 2): still in the lobby.", "host event '%s'",
         host.status().event.c_str());
  CHECKF(joiner.status().event == "Could not restart into the online session (error 5): still in the lobby.", "joiner event '%s'",
         joiner.status().event.c_str());
  // the event line reaches the events file after the status changes: wait for it (a slower CI runner showed the gap)
  CHECK(WaitFor([&] { return Contains(hs.Events(), "Could not restart into the online session (error 2)"); }, 1000));
  FakePeer f;
  const uint32_t T = 0x0F0F1234u;
  f.Send(joiner.status().port, wire::Type::kHello, T, HelloBody(js.build, "dev", "", 1, 2, T));
  Rx w;
  CHECK(f.Wait(wire::Type::kWelcome, 1000, &w));
  wire::Welcome m;
  CHECK(wire::DecodeWelcome(w.body, &m) && m.refusal == wire::Refusal::kSession);
  CHECK(WaitFor([&] { return joiner.status().refusal == "session"; }, 1000));
  ctl.Host(0);
  CHECK(WaitState(ctl, State::kHosting, 1000));
  const std::string ev = ctl.status().event;
  ctl.RestartFailed("error 9");
  SleepMs(200);
  CHECK(ctl.status().state == State::kHosting && ctl.status().event == ev);
}

// Final review R1-1 / R2-M4: a lobby that is restarting into a session (either role) stays silent to a session Hello -
// the other game's session process may already be up, and a kSession answer from this lobby (about to become its peer)
// would end that session at its start. A lobby that is not starting anything still answers (positive control).
static void TestRestartingSilent() {
  if (!Group("fix R1-1: a lobby in kRestarting (host and joiner) is silent to a session Hello; a hosting one answers")) return;
  Side hs("rsil_host"), js("rsil_join"), cs("rsil_ctl");
  online::Lobby host, joiner, ctl;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js) || !StartLobby(ctl, cs)) return;
  CHECK(ConnectPair(host, joiner) && WaitCanStart(host));
  host.StartSession();
  // the restart callbacks only count: both lobbies stay in kRestarting
  CHECK(WaitFor([&] { return hs.restarts.load() == 1 && js.restarts.load() == 1; }, 3000));
  CHECKF(host.status().state == State::kRestarting && joiner.status().state == State::kRestarting, "states %s / %s",
         online::StateName(host.status().state), online::StateName(joiner.status().state));
  ctl.Host(0);
  CHECK(WaitState(ctl, State::kHosting, 1000));
  FakePeer f;
  const uint32_t T = 0x51E7F00Du;
  const uint32_t hk = Drops(host.status(), wire::Drop::kToken), jk = Drops(joiner.status(), wire::Drop::kToken);
  for (int i = 0; i < 3; ++i) {
    f.Send(host.status().port, wire::Type::kHello, T, HelloBody(hs.build, "dev", "", 1, 2, T));
    f.Send(joiner.status().port, wire::Type::kHello, T, HelloBody(js.build, "dev", "", 1, 2, T));
    SleepMs(100);
  }
  f.Send(ctl.status().port, wire::Type::kHello, T, HelloBody(cs.build, "dev", "", 1, 2, T));
  Rx w;
  CHECK(f.Wait(wire::Type::kWelcome, 1000, &w));  // the control answers
  SleepMs(300);
  int from_pair = 0;
  for (const Rx& r : f.Of(wire::Type::kWelcome)) from_pair += (r.from == host.status().port || r.from == joiner.status().port) ? 1 : 0;
  CHECKF(from_pair == 0, "%d Welcome(s) from a restarting lobby", from_pair);
  CHECKF(w.from == ctl.status().port, "the Welcome came from port %u", w.from);
  CHECKF(Drops(host.status(), wire::Drop::kToken) == hk + 3 && Drops(joiner.status(), wire::Drop::kToken) == jk + 3,
         "kToken host %u -> %u, joiner %u -> %u", hk, Drops(host.status(), wire::Drop::kToken), jk,
         Drops(joiner.status(), wire::Drop::kToken));
  CHECK(host.status().state == State::kRestarting && joiner.status().state == State::kRestarting);
}

// Plan 1b Task 4: the "update" request is the Online tab's Check for Updates: started only when the lobby is Offline and
// this is not a session process, refused (Providers::updater.refuse(kOnlineText)) otherwise; "update confirm" is the
// second press over a self-built game (fix round I-2); status.txt's update= is the updater's message, read again at
// every rewrite (it moves on by itself while a check runs).
static void TestUpdateRequest() {
  if (!Group("request files: update starts Check for Updates only offline; status.txt update= follows the updater")) return;
  Side s("upd");
  s.test_dir = s.dir / "ctl";
  fs::create_directories(s.test_dir);
  online::Lobby lobby;
  if (!StartLobby(lobby, s)) return;
  const fs::path st = s.test_dir / "status.txt";
  CHECKF(WaitFor([&] { return StatusKey(st, "state") == "offline"; }, 1500), "status.txt: '%s'", ReadText(st).c_str());
  CHECKF(StatusKey(st, "update").empty(), "update= before any request: '%s'", StatusKey(st, "update").c_str());
  // a lobby that never hosted is Offline: the check starts, once, without confirm
  WriteCtl(s.test_dir, "update\n");
  CHECKF(WaitFor([&] { return s.upd.starts == 1; }, 1000), "%d starts", s.upd.starts.load());
  CHECK(s.upd.refusals == 0 && s.upd.confirms == 0);
  CHECKF(WaitFor([&] { return StatusKey(st, "update") == "Checking for updates..."; }, 1500), "update= '%s'",
         StatusKey(st, "update").c_str());
  CHECK(WaitFor([&] { return s.log.Count("[doa4][NET] update: Check for Updates started") == 1; }, 1000));
  // the updater's message moves on without a request: status.txt follows within its 1 s rewrite
  s.upd.Set("Updated to netplay-v9.9.9. Restart the game to use it.");
  CHECKF(WaitFor([&] { return StatusKey(st, "update") == "Updated to netplay-v9.9.9. Restart the game to use it."; }, 2500),
         "update= '%s'", StatusKey(st, "update").c_str());
  // the second press over a self-built game
  WriteCtl(s.test_dir, "update confirm\n");
  CHECKF(WaitFor([&] { return s.upd.starts == 2; }, 1000), "%d starts", s.upd.starts.load());
  CHECK(s.upd.confirms == 1);
  // hosting: refused, nothing starts, the lobby stays as it was
  WriteCtl(s.test_dir, "host 0\n");
  CHECK(WaitState(lobby, State::kHosting, 1000));
  WriteCtl(s.test_dir, "update\n");
  CHECKF(WaitFor([&] { return s.upd.refusals == 1; }, 1000), "%d refusals", s.upd.refusals.load());
  CHECK(s.upd.starts == 2);
  CHECKF(WaitFor([&] { return StatusKey(st, "update") == "Disconnect from online play first."; }, 1500), "update= '%s'",
         StatusKey(st, "update").c_str());
  CHECK(WaitFor([&] { return s.log.Count("[doa4][NET] update refused") == 1; }, 1000));
  CHECK(lobby.status().state == State::kHosting);
  // Offline again after Disconnect: it starts again
  WriteCtl(s.test_dir, "disconnect\n");
  CHECK(WaitState(lobby, State::kOffline, 1000));
  WriteCtl(s.test_dir, "update\n");
  CHECKF(WaitFor([&] { return s.upd.starts == 3; }, 1000), "%d starts", s.upd.starts.load());
  // any other argument: an unknown request, nothing starts
  WriteCtl(s.test_dir, "update now\n");
  CHECK(WaitFor([&] { return s.log.Count("unknown request 'update now'") == 1; }, 1000));
  CHECK(s.upd.starts == 3 && s.upd.refusals == 1);
  // a session process: refused even once its lobby is Offline (the host answered the session Hello as a lobby, I-1a)
  Side hs("upd_host"), ss("upd_sess");
  ss.test_dir = ss.dir / "ctl";
  fs::create_directories(ss.test_dir);
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  online::Lobby sess;
  std::string e;
  CHECKF(sess.StartInSession(ss.P(), LoopCfg(), SessionHandoff(host.status().port, 0x5E55BEEFu), nullptr, &e),
         "StartInSession: %s", e.c_str());
  CHECK(WaitFor([&] { return sess.status().session_refused; }, 4500));  // after the 3 s grace (final review R1-1)
  CHECK(sess.status().state == State::kOffline);
  WriteCtl(ss.test_dir, "update\n");
  CHECKF(WaitFor([&] { return ss.upd.refusals == 1; }, 1000), "%d refusals", ss.upd.refusals.load());
  CHECK(ss.upd.starts == 0);
  CHECK(WaitFor([&] { return ss.log.Count("[doa4][NET] update refused") == 1; }, 1000));
  // a lobby without an updater (empty Providers::updater): the request is refused by the lobby itself, nothing throws
  Side ns("upd_none");
  ns.test_dir = ns.dir / "ctl";
  fs::create_directories(ns.test_dir);
  online::Providers np = ns.P();
  np.updater = {};
  online::Lobby none;
  CHECK(none.Start(np, LoopCfg(), &e));
  WriteCtl(ns.test_dir, "update\n");
  CHECK(WaitFor([&] { return ns.log.Count("[doa4][NET] update: this game has no updater") == 1; }, 1000));
  CHECK(WaitFor([&] { return StatusKey(ns.test_dir / "status.txt", "state") == "offline"; }, 1500));
  CHECK(StatusKey(ns.test_dir / "status.txt", "update").empty());
}

// Fix round I-1: while a check downloads, and once it swapped files in this process, Host and Join are refused (by the
// public calls and by the request file alike), with the reason as the event line; the lobby stays Offline. Allowed again
// once neither holds.
static void TestUpdateGate() {
  if (!Group("update gate: Host and Join refused while a check runs or after a swap (fix round I-1)")) return;
  Side s("ugate");
  s.test_dir = s.dir / "ctl";
  fs::create_directories(s.test_dir);
  online::Lobby lobby;
  if (!StartLobby(lobby, s)) return;
  s.upd.busy = true;
  lobby.Host(0);
  CHECKF(WaitFor([&] { return lobby.status().event == "An update is downloading."; }, 1000), "event '%s'",
         lobby.status().event.c_str());
  CHECK(WaitFor([&] { return s.log.Count("[doa4][NET] host refused: An update is downloading.") == 1; }, 1000));
  CHECK(lobby.status().state == State::kOffline);
  lobby.Join(Addr(DeadPort()));  // a valid address: without the gate the lobby would be Connecting
  CHECK(WaitFor([&] { return s.log.Count("[doa4][NET] join refused: An update is downloading.") == 1; }, 1000));
  CHECK(lobby.status().state == State::kOffline);
  s.upd.busy = false;
  s.upd.pending = true;
  WriteCtl(s.test_dir, "host 0\n");  // the request file takes the same path
  CHECKF(WaitFor([&] { return lobby.status().event == "Restart the game to finish the update."; }, 1000), "event '%s'",
         lobby.status().event.c_str());
  CHECK(WaitFor([&] { return s.log.Count("[doa4][NET] host refused: Restart the game to finish the update.") == 1; }, 1000));
  WriteCtl(s.test_dir, "join " + Addr(DeadPort()) + "\n");
  CHECK(WaitFor([&] { return s.log.Count("[doa4][NET] join refused: Restart the game to finish the update.") == 1; }, 1000));
  CHECK(lobby.status().state == State::kOffline);
  s.upd.pending = false;
  lobby.Host(0);
  CHECK(WaitState(lobby, State::kHosting, 1000));
}

// I-3: refusals of strangers cannot flood the event line, game.log or events.txt: one per refusal kind per 10 s.
// Release plan Task 3 (D3, DV4, ruling T3-R2; RetailRoomRefuses): inside a DOA ONLINE room (Providers::retail_room true)
// the lobby itself refuses Host, Join and Start, by the public calls and by the request file alike, with kRetailRoomText as
// the event and one "<action> refused: <text>" line each, as the update gate does; the room's text wins over the
// updater's (the view's order). An empty provider refuses nothing. A connected host inside a room starts nothing (no
// hand-off, the joiner is not asked); a joiner inside a room answers the host's Start with a refusal naming the text and
// the host stays connected.
static void TestRetailRoomGate() {
  if (!Group("retail room gate: Host, Join and Start refused inside a DOA ONLINE room (release Task 3)")) return;
  const std::string kText = online::kRetailRoomText;
  CHECK(kText ==
        "Please exit the Online Lobby match if you'd like to Host or Join a Private match via Lobby Code");
  const auto refused = [&](Side& s, const char* action) {
    return s.log.Count(std::string("[doa4][NET] ") + action + " refused: " + kText);
  };
  {  // refused: Start first (its event without the gate: "Connect to the other player first."), then Host, Join
    Side s("rroom");
    s.test_dir = s.dir / "ctl";
    fs::create_directories(s.test_dir);
    s.retail_room = true;
    online::Lobby lobby;
    if (!StartLobby(lobby, s)) return;
    lobby.StartSession();
    CHECK(WaitFor([&] { return refused(s, "start") == 1; }, 1000));
    CHECKF(lobby.status().event == kText, "event after Start: '%s'", lobby.status().event.c_str());
    s.upd.busy = true;  // the update gate holds too: the room's text wins
    lobby.Host(0);
    CHECK(WaitFor([&] { return refused(s, "host") == 1; }, 1000));
    CHECK(s.log.Count("[doa4][NET] host refused: An update is downloading.") == 0);
    CHECKF(lobby.status().event == kText, "event after Host: '%s'", lobby.status().event.c_str());
    CHECK(lobby.status().state == State::kOffline);
    s.upd.busy = false;
    lobby.Join(Addr(DeadPort()));  // a valid address: without the gate the lobby would be Connecting
    CHECK(WaitFor([&] { return refused(s, "join") == 1; }, 1000));
    CHECK(lobby.status().state == State::kOffline);
    // the request file takes the same path
    WriteCtl(s.test_dir, "host 0\n");
    CHECK(WaitFor([&] { return refused(s, "host") == 2; }, 1500));
    WriteCtl(s.test_dir, "join " + Addr(DeadPort()) + "\n");
    CHECK(WaitFor([&] { return refused(s, "join") == 2; }, 1500));
    WriteCtl(s.test_dir, "start\n");
    CHECK(WaitFor([&] { return refused(s, "start") == 2; }, 1500));
    CHECK(lobby.status().state == State::kOffline);
    // out of the room: the same lobby hosts
    s.retail_room = false;
    lobby.Host(0);
    CHECK(WaitState(lobby, State::kHosting, 1000));
    CHECK(refused(s, "host") == 2);
    lobby.Stop();
  }
  {  // an empty provider refuses nothing
    Side s("rroom_none");
    s.has_retail_room = false;
    s.retail_room = true;  // not asked
    online::Lobby lobby;
    if (!StartLobby(lobby, s)) return;
    lobby.StartSession();
    CHECKF(WaitFor([&] { return lobby.status().event == "Connect to the other player first."; }, 1000), "event '%s'",
           lobby.status().event.c_str());
    lobby.Host(0);
    CHECK(WaitState(lobby, State::kHosting, 1000));
    lobby.Join(Addr(DeadPort()));
    CHECK(WaitState(lobby, State::kConnecting, 1000));
    CHECK(refused(s, "start") == 0 && refused(s, "host") == 0 && refused(s, "join") == 0);
    lobby.Stop();
  }
  {  // N2: a connected host (ping measured) inside a room: Start starts nothing
    Side hs("rroom_chost"), js("rroom_cjoin");
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    CHECK(ConnectPair(host, joiner) && WaitCanStart(host));
    hs.retail_room = true;
    host.StartSession();
    CHECK(WaitFor([&] { return refused(hs, "start") == 1; }, 1000));
    CHECKF(host.status().event == kText, "host event '%s'", host.status().event.c_str());
    SleepMs(300);  // room for a boot the gate failed to stop
    CHECK(host.status().state == State::kConnected && joiner.status().state == State::kConnected);
    CHECK(!fs::exists(hs.HandoffPath()) && !fs::exists(js.HandoffPath()) && hs.restarts == 0 && js.restarts == 0);
    CHECKF(joiner.status().event == "Connected to the other player.", "joiner event '%s'", joiner.status().event.c_str());
    host.Stop();
    joiner.Stop();
  }
  {  // T3-R2: a joiner inside a room refuses the host's Start; then, out of the room, the same pair starts
    Side hs("rroom_bhost"), js("rroom_bjoin");
    online::Lobby host, joiner;
    if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
    CHECK(ConnectPair(host, joiner) && WaitCanStart(host));
    js.retail_room = true;
    host.StartSession();
    CHECK(WaitFor([&] { return Contains(host.status().event, "could not take the session"); }, 4000));
    CHECKF(host.status().event == "The other player's game could not take the session: " + kText, "host event '%s'",
           host.status().event.c_str());
    CHECKF(joiner.status().event == kText, "joiner event '%s'", joiner.status().event.c_str());
    CHECK(host.status().state == State::kConnected && joiner.status().state == State::kConnected);
    CHECK(hs.restarts == 0 && js.restarts == 0 && !fs::exists(js.HandoffPath()) && !fs::exists(hs.HandoffPath()));
    js.retail_room = false;  // positive control: the same pair boots once the joiner left its room
    CHECK(WaitCanStart(host));
    host.StartSession();
    CHECKF(WaitFor([&] { return hs.restarts == 1 && js.restarts == 1; }, 4000), "restarts host %d joiner %d",
           hs.restarts.load(), js.restarts.load());
    host.Stop();
    joiner.Stop();
  }
}

static void TestStrangerEvents() {
  if (!Group("fix I-3: a flood of refused Hellos and foreign datagrams gives at most one event per kind")) return;
  Side hs("flood_host");
  online::Lobby host;
  if (!StartLobby(host, hs)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  const uint16_t hp = host.status().port;
  Udp a;
  for (int i = 0; i < 200; ++i) {
    a.SendTo(hp, wire::Encode(wire::Type::kHello, 0, HelloBody(hs.build + 1, "netplay-v1.0." + std::to_string(i), kFilesText)));
    char f[64];
    std::snprintf(f, sizeof f, "anm.afs=%016x\n", i);
    a.SendTo(hp, wire::Encode(wire::Type::kHello, 0, HelloBody(hs.build, "", f)));
    Bytes d = wire::Encode(wire::Type::kHello, 0, Bytes(40, 1));
    d[4] = uint8_t(wire::kProto + 1 + i % 50);
    a.SendTo(hp, d);
    if (i % 20 == 19) SleepMs(2);
  }
  SleepMs(500);
  const int build_lines = hs.log.Count("event: Refused a player with a different build");
  const int files_lines = hs.log.Count("event: Refused a player: ");
  const int proto_lines = hs.log.Count("event: Refused a player whose game speaks network protocol");
  std::printf("info: flood of 600: event lines build %d, files %d, protocol %d\n", build_lines, files_lines, proto_lines);
  CHECKF(build_lines == 1 && files_lines == 1 && proto_lines == 1, "event lines build %d files %d proto %d (want 1 each)", build_lines,
         files_lines, proto_lines);
  const std::string ev = hs.Events();
  const int ev_lines = int(std::count(ev.begin(), ev.end(), '\n'));
  CHECKF(ev_lines <= 4, "events.txt has %d lines after the flood", ev_lines);  // Hosting + one per kind
  CHECK(host.status().state == State::kHosting);
}

// M-2: a joiner that cancels inside the 700 ms before its restart deletes the hand-off it wrote, and does not restart.
static void TestJoinerCancel() {
  if (!Group("fix M-2: the joiner withdraws its hand-off when it cancels before the restart")) return;
  Side js("cancel_join");
  online::Lobby joiner;
  if (!StartLobby(joiner, js)) return;
  FakePeer fake;
  joiner.Join(Addr(fake.sock.port));
  Rx hello;
  CHECK(fake.Wait(wire::Type::kHello, 1000, &hello));
  const uint32_t T = 0x51DE0002u;
  fake.pong_token = T;
  fake.Send(hello.from, wire::Type::kWelcome, 0, WelcomeBody(wire::Refusal::kNone, js.build, "dev", "", T));
  CHECK(WaitState(joiner, State::kConnected, 1000));
  const uint16_t jp = joiner.status().port;
  for (const Bytes& b : Chunks(PackedHandoff(fake.sock.port, jp, 0xB007B008u), 2000)) fake.Send(jp, wire::Type::kChunk, T, b);
  CHECK(fake.Wait(wire::Type::kBootReply, 1000));
  CHECK(fs::exists(js.HandoffPath()));  // precondition: written before the yes went out
  joiner.Disconnect();
  CHECK(WaitState(joiner, State::kOffline, 300));
  SleepMs(1000);
  CHECKF(js.restarts == 0 && !fs::exists(js.HandoffPath()), "restarts %d, hand-off still there: %d", js.restarts.load(),
         int(fs::exists(js.HandoffPath())));
}

// M-3: with Config::upnp the lobby maps its port when hosting, and a session process maps its port again; Stop unmaps.
static void TestUpnpCalls() {
  if (!Group("fix M-3: UPnP mapped by Host and by StartInSession, unmapped by Stop (stand-ins)")) return;
  const int before = UpnpCalls();
  net::Config c = LoopCfg();
  c.upnp = true;
  {
    Side s("upnp_lobby");
    online::Lobby l;
    const int m0 = g_upnp_map, u0 = g_upnp_unmap;
    if (!StartLobby(l, s, c)) return;
    ClearMethods();
    l.Host(0);
    CHECK(WaitFor([&] { return g_upnp_map.load() == m0 + 1; }, 1000));
    CHECK(g_upnp_port.load() == l.status().port);
    CHECK(SameMethods(true, true, true));  // PCP / NAT-PMP plan Task 2: the host may use the second step
    l.Stop();
    CHECK(g_upnp_unmap.load() == u0 + 1);
  }
  {
    // the test switch DOA4_NP_PORTMAP=natpmp (net::Config::portmap): the host asks NAT-PMP only
    Side s("upnp_lobby_natpmp");
    online::Lobby l;
    net::Config cn = c;
    cn.portmap = "natpmp";
    const int m0 = g_upnp_map;
    if (!StartLobby(l, s, cn)) return;
    ClearMethods();
    l.Host(0);
    CHECK(WaitFor([&] { return g_upnp_map.load() == m0 + 1; }, 1000));
    CHECK(SameMethods(false, false, true));
    l.Stop();
  }
  for (const char* only : {"", "pcp"}) {
    // SessionHandoff is a JOINER's hand-off: its session maps with UPnP only, whatever the test switch says
    Side s(*only ? "upnp_sess_pcp" : "upnp_sess");
    online::Lobby l;
    net::Config cs = c;
    cs.portmap = only;
    const int m0 = g_upnp_map, u0 = g_upnp_unmap;
    const handoff::Handoff h = SessionHandoff(DeadPort(), 0x77u);
    std::string e;
    ClearMethods();
    CHECKF(l.StartInSession(s.P(), cs, h, nullptr, &e), "StartInSession: %s", e.c_str());
    CHECKF(g_upnp_map.load() == m0 + 1 && g_upnp_port.load() == h.local_port, "session map calls %d, port %u (want %u)",
           g_upnp_map.load() - m0, g_upnp_port.load(), h.local_port);
    CHECKF(SameMethods(true, false, false), "joiner session, portmap '%s'", only);
    if (*only) {
      l.Stop();
      CHECK(g_upnp_unmap.load() == u0 + 1);
      continue;
    }
    // router advice (Task 3): the session process polls UPnP too (kUpnpPollMs), but writes no router line. PCP / NAT-PMP
    // plan Task 4 (Deviation 3): a JOINER's session writes no "router (session)" line either, even for a result that the
    // host's session logs (the result is set before g0, so every poll counted after g0 read it; 2200 ms hold two polls).
    // The "router:" needle has the colon right after the word, so it does not count "router (session):" lines.
    {
      std::lock_guard<std::mutex> lock(g_upnp_mu);
      g_upnp_result.state = upnp::State::kOk;
      g_upnp_result.method = upnp::Method::kPcp;
      g_upnp_result.external_port = 7200;
      g_upnp_result.message = "UDP 7200 opened on the router via PCP.";
    }
    const int g0 = g_upnp_get;
    SleepMs(2200);
    CHECKF(g_upnp_get.load() >= g0 + 1, "the session process did not poll UPnP (%d Get calls in 2200 ms)", g_upnp_get.load() - g0);
    CHECKF(s.log.Count("[doa4][NET] router:") == 0, "a session process logged %d router lines", s.log.Count("[doa4][NET] router:"));
    CHECKF(s.log.Count("[doa4][NET] router (session):") == 0, "a joiner's session logged %d router (session) lines",
           s.log.Count("[doa4][NET] router (session):"));
    l.Stop();
    CHECK(g_upnp_unmap.load() == u0 + 1);
    std::lock_guard<std::mutex> lock(g_upnp_mu);
    g_upnp_result = {};
  }
  {
    // PCP / NAT-PMP plan Task 2 (design 4.8): the HOST's session process may use the second step
    Side s("upnp_sess_host");
    online::Lobby l;
    const int m0 = g_upnp_map, u0 = g_upnp_unmap;
    handoff::Handoff h = SessionHandoff(DeadPort(), 0x78u);
    h.role = handoff::Role::kHost;
    std::string e;
    ClearMethods();
    CHECKF(l.StartInSession(s.P(), c, h, nullptr, &e), "StartInSession: %s", e.c_str());
    CHECKF(g_upnp_map.load() == m0 + 1 && g_upnp_port.load() == h.local_port, "host session map calls %d",
           g_upnp_map.load() - m0);
    CHECK(SameMethods(true, true, true));
    // PCP / NAT-PMP plan Task 4 (design 4.8, Deviation 3): the HOST's session logs one "router (session)" line per change
    // of (state, method) once the state is kOk or kFailed; the lobby's "router:" line stays the lobby's
    const std::string pcp_line = "[doa4][NET] router (session): UDP 7200 opened on the router via PCP.";
    {
      // still working (no answer yet): no line (1200 ms hold at least one poll of it)
      std::lock_guard<std::mutex> lock(g_upnp_mu);
      g_upnp_result.state = upnp::State::kWorking;
      g_upnp_result.message = "Asking the router to open the port...";
    }
    SleepMs(1200);
    CHECKF(s.log.Count("[doa4][NET] router (session):") == 0, "router (session) lines before any result: %d",
           s.log.Count("[doa4][NET] router (session):"));
    {
      std::lock_guard<std::mutex> lock(g_upnp_mu);
      g_upnp_result.state = upnp::State::kOk;
      g_upnp_result.method = upnp::Method::kPcp;
      g_upnp_result.external_port = 7200;
      g_upnp_result.message = "UDP 7200 opened on the router via PCP.";
    }
    CHECK(WaitFor([&] { return s.log.Count(pcp_line) >= 1; }, 2500));
    SleepMs(1200);  // at least one more poll of the same result: no second line
    CHECKF(s.log.Count(pcp_line) == 1 && s.log.Count("[doa4][NET] router (session):") == 1,
           "router (session) lines %d (the PCP one %d)", s.log.Count("[doa4][NET] router (session):"), s.log.Count(pcp_line));
    CHECKF(s.log.Count("[doa4][NET] router:") == 0, "a session process logged %d lobby router lines",
           s.log.Count("[doa4][NET] router:"));
    {
      // a change of the method (the same state) is a change: one more line
      std::lock_guard<std::mutex> lock(g_upnp_mu);
      g_upnp_result.method = upnp::Method::kNatPmp;
      g_upnp_result.message = "UDP 7200 opened on the router via NAT-PMP.";
    }
    CHECK(WaitFor([&] { return s.log.Count("[doa4][NET] router (session): UDP 7200 opened on the router via NAT-PMP.") == 1; },
                  2500));
    {
      // a failed outcome is logged too (Deviation 3: kOk or kFailed)
      std::lock_guard<std::mutex> lock(g_upnp_mu);
      g_upnp_result.state = upnp::State::kFailed;
      g_upnp_result.method = upnp::Method::kNone;
      g_upnp_result.external_port = 0;
      g_upnp_result.message = "No UPnP router answered (test). PCP / NAT-PMP: no answer from the router.";
    }
    CHECK(WaitFor([&] { return s.log.Count("[doa4][NET] router (session): No UPnP router answered (test).") == 1; }, 2500));
    l.Stop();
    CHECK(g_upnp_unmap.load() == u0 + 1);
    std::lock_guard<std::mutex> lock(g_upnp_mu);
    g_upnp_result = {};
  }
  {
    // PCP / NAT-PMP plan Task 4, status_carries_method_and_port: Status carries what opened the port and its outside
    // port (FactsLocked maps upnp::Method to rules::RouterMethod); the default result carries kNone and 0
    Side s("status_method_port");
    online::Lobby l;
    if (!StartLobby(l, s, c)) return;
    l.Host(0);
    CHECK(WaitState(l, State::kHosting, 1000));
    CHECK(l.status().router_method == rules::RouterMethod::kNone && l.status().router_outside_port == 0);
    {
      std::lock_guard<std::mutex> lock(g_upnp_mu);
      g_upnp_result.state = upnp::State::kOk;
      g_upnp_result.method = upnp::Method::kPcp;
      g_upnp_result.external_port = 7300;
      g_upnp_result.message = "UDP 7200 opened on the router via PCP as outside port 7300.";
    }
    CHECKF(l.status().router_method == rules::RouterMethod::kPcp && l.status().router_outside_port == 7300,
           "router_method %d, outside port %u", int(l.status().router_method), unsigned(l.status().router_outside_port));
    {
      std::lock_guard<std::mutex> lock(g_upnp_mu);
      g_upnp_result.method = upnp::Method::kNatPmp;
      g_upnp_result.external_port = 7301;
    }
    CHECK(l.status().router_method == rules::RouterMethod::kNatPmp && l.status().router_outside_port == 7301);
    {
      std::lock_guard<std::mutex> lock(g_upnp_mu);
      g_upnp_result.method = upnp::Method::kUpnp;
    }
    CHECK(l.status().router_method == rules::RouterMethod::kUpnp);
    l.Stop();
    std::lock_guard<std::mutex> lock(g_upnp_mu);
    g_upnp_result = {};
  }
  {
    // final review R2-I1: a renewal that gave up (the lease ran out) is an event line of the lobby, once per give-up
    Side s("upnp_lost");
    online::Lobby l;
    if (!StartLobby(l, s, c)) return;
    l.Host(0);
    CHECK(WaitState(l, State::kHosting, 1000));
    SleepMs(1200);  // the lobby has polled the unchanged result at least once
    CHECK(!Contains(l.status().event, "could not be renewed"));
    {
      std::lock_guard<std::mutex> lock(g_upnp_mu);
      g_upnp_result.message = "The router's mapping of UDP 7200 ran out and could not be renewed (test).";
      g_upnp_result.lost = 1;
    }
    CHECKF(WaitFor([&] { return l.status().event == "The router's mapping of UDP 7200 ran out and could not be renewed (test)."; }, 2500),
           "event '%s'", l.status().event.c_str());
    CHECK(s.log.Count("[doa4][NET] UPnP: The router's mapping") == 1 && s.log.Count("event: The router's mapping") == 1);
    SleepMs(1200);  // the same give-up is one event, not one per poll
    CHECK(s.log.Count("[doa4][NET] UPnP: The router's mapping") == 1 && s.log.Count("event: The router's mapping") == 1);
    l.Stop();
    std::lock_guard<std::mutex> lock(g_upnp_mu);
    g_upnp_result = {};
  }
  {
    // router advice (Task 3), router_follows_upnp_result: Status::router is RouterOf over upnp::Get(), the hosting hint
    // follows it, and each change of the outcome is one log line "[doa4][NET] router: <word> - <message>"
    Side s("router_follows_upnp_result");
    online::Lobby l;
    if (!StartLobby(l, s, c)) return;
    l.Host(0);
    CHECK(WaitState(l, State::kHosting, 1000));
    const uint16_t port = l.status().port;
    CHECKF(l.status().router == rules::RouterOutcome::kWorking, "router %s (want working: the default result)",
           rules::RouterName(l.status().router));
    CHECK(l.status().hint == rules::HostWaitingHint(port, rules::RouterOutcome::kWorking));
    {
      std::lock_guard<std::mutex> lock(g_upnp_mu);
      g_upnp_result.state = upnp::State::kOk;
      g_upnp_result.behind_router = true;
      g_upnp_result.message = "UDP 7200 opened on the router, but it sits behind another router (test).";
    }
    CHECKF(WaitFor([&] { return l.status().router == rules::RouterOutcome::kBehindRouter; }, 2500), "router %s",
           rules::RouterName(l.status().router));
    CHECKF(l.status().hint == rules::HostWaitingHint(port, rules::RouterOutcome::kBehindRouter), "hint '%s'",
           l.status().hint.c_str());
    // the poll has seen the change: wait for its line first, so the 1200 ms below hold at least one more poll (a lobby that
    // logged every poll would log it again there; without this wait the window can hold only the first poll)
    CHECK(WaitFor([&] { return s.log.Count("[doa4][NET] router: behind_router - UDP 7200 opened") >= 1; }, 2500));
    SleepMs(1200);
    CHECKF(s.log.Count("[doa4][NET] router: behind_router - UDP 7200 opened") == 1, "behind_router lines %d",
           s.log.Count("[doa4][NET] router: behind_router - UDP 7200 opened"));
    {
      std::lock_guard<std::mutex> lock(g_upnp_mu);
      g_upnp_result.state = upnp::State::kFailed;
      g_upnp_result.lost = 1;
      g_upnp_result.message = "The router's mapping of UDP 7200 ran out and could not be renewed (test).";
      g_upnp_result.behind_router = false;
    }
    CHECKF(WaitFor([&] { return l.status().router == rules::RouterOutcome::kNotOpened; }, 2500), "router %s",
           rules::RouterName(l.status().router));
    CHECKF(l.status().hint == rules::HostWaitingHint(port, rules::RouterOutcome::kNotOpened), "hint '%s'",
           l.status().hint.c_str());
    CHECKF(WaitFor([&] { return l.status().event == "The router's mapping of UDP 7200 ran out and could not be renewed (test)."; }, 2500),
           "event '%s'", l.status().event.c_str());
    SleepMs(1200);
    CHECKF(s.log.Count("[doa4][NET] router: not_opened - The router's mapping") == 1, "not_opened lines %d",
           s.log.Count("[doa4][NET] router: not_opened - The router's mapping"));
    l.Stop();
    std::lock_guard<std::mutex> lock(g_upnp_mu);
    g_upnp_result = {};
  }
  g_upnp_expected += UpnpCalls() - before;
}

// router advice (Task 3): the router opened the port, but STUN sees this socket at another public address (a VPN, a
// second connection): kOtherAddress, logged once with both addresses; the same address again is kOpened.
static int LinesWithBoth(LogSink& log, const std::string& a, const std::string& b) {
  std::lock_guard<std::mutex> lock(log.mu);
  int n = 0;
  for (const auto& l : log.lines) n += (l.second.find(a) != std::string::npos && l.second.find(b) != std::string::npos) ? 1 : 0;
  return n;
}
static void TestRouterOtherAddress() {
  if (!Group("router advice: the router's outside address differs from STUN's -> other_address (fake STUN, stand-in UPnP)")) return;
  const int before = UpnpCalls();
  {
    rules::Endpoint stun_ep;
    stun_ep.ip = {1, 2, 3, 4};
    stun_ep.port = 51234;
    FakeStun f1, f2;
    f1.answer = stun_ep;
    f2.answer = stun_ep;  // the same answer from both: cone
    f1.Begin();
    f2.Begin();
    Side s("router_other");
    net::Config c = LoopCfg();
    c.upnp = true;
    c.stun = true;
    c.stun_servers = {Addr(f1.sock.port), Addr(f2.sock.port)};
    c.stun_refresh_ms = 300;
    online::Lobby l;
    if (StartLobby(l, s, c)) {
      CHECKF(WaitFor([&] { return l.status().nat == rules::Nat::kCone; }, 2000), "nat %d", int(l.status().nat));
      l.Host(0);  // `asked` needs the Host
      CHECK(WaitState(l, State::kHosting, 1000));
      const uint16_t port = l.status().port;
      {
        std::lock_guard<std::mutex> lock(g_upnp_mu);
        g_upnp_result.state = upnp::State::kOk;
        g_upnp_result.external_ip = "5.6.7.8";
      }
      CHECKF(WaitFor([&] { return l.status().router == rules::RouterOutcome::kOtherAddress; }, 2500), "router %s",
             rules::RouterName(l.status().router));
      CHECK(l.status().hint == rules::HostWaitingHint(port, rules::RouterOutcome::kOtherAddress));
      CHECK(WaitFor([&] { return s.log.Count("router: other_address") >= 1; }, 2500));  // the poll's line, then one more poll
      SleepMs(1200);
      CHECKF(LinesWithBoth(s.log, "[doa4][NET] router: other_address", "(router 5.6.7.8, STUN 1.2.3.4:51234)") == 1 &&
                 s.log.Count("router: other_address") == 1,
             "other_address lines %d (with both addresses %d)", s.log.Count("router: other_address"),
             LinesWithBoth(s.log, "[doa4][NET] router: other_address", "(router 5.6.7.8, STUN 1.2.3.4:51234)"));
      {
        std::lock_guard<std::mutex> lock(g_upnp_mu);
        g_upnp_result.external_ip = "1.2.3.4";
      }
      CHECKF(WaitFor([&] { return l.status().router == rules::RouterOutcome::kOpened; }, 2500), "router %s",
             rules::RouterName(l.status().router));
      l.Stop();
    }
  }
  {
    std::lock_guard<std::mutex> lock(g_upnp_mu);
    g_upnp_result = {};
  }
  g_upnp_expected += UpnpCalls() - before;
}

// PCP / NAT-PMP plan Task 4 (design 4.6, Deviation 13), port_mismatch_line_once_per_change: when a PCP / NAT-PMP mapping's
// outside port differs from the port STUN sees (the code's), the lobby logs "router: outside port Q differs from the code's
// port S" once per change; the same port, or a UPnP result (its external_port is the requested port), logs none.
static void TestPortMismatchLine() {
  if (!Group("port_mismatch_line_once_per_change: router outside port vs STUN's port (fake STUN, stand-in UPnP)")) return;
  const int before = UpnpCalls();
  {
    rules::Endpoint stun_ep;
    stun_ep.ip = {1, 2, 3, 4};
    stun_ep.port = 51234;
    FakeStun f1, f2;
    f1.answer = stun_ep;
    f2.answer = stun_ep;  // the same answer from both: cone
    f1.Begin();
    f2.Begin();
    Side s("router_port_mismatch");
    net::Config c = LoopCfg();
    c.upnp = true;
    c.stun = true;
    c.stun_servers = {Addr(f1.sock.port), Addr(f2.sock.port)};
    c.stun_refresh_ms = 300;
    online::Lobby l;
    if (StartLobby(l, s, c)) {
      CHECKF(WaitFor([&] { return l.status().nat == rules::Nat::kCone; }, 2000), "nat %d", int(l.status().nat));
      l.Host(0);
      CHECK(WaitState(l, State::kHosting, 1000));
      const std::string any = "[doa4][NET] router: outside port ";
      const std::string q7200 = "[doa4][NET] router: outside port 7200 differs from the code's port 51234";
      const std::string q7201 = "[doa4][NET] router: outside port 7201 differs from the code's port 51234";
      CHECK(s.log.Count(any) == 0);
      auto set = [](upnp::Method m, uint16_t q) {
        std::lock_guard<std::mutex> lock(g_upnp_mu);
        g_upnp_result.state = upnp::State::kOk;
        g_upnp_result.method = m;
        g_upnp_result.external_port = q;
        g_upnp_result.message = "UDP 7200 opened on the router (test).";
      };
      // PCP, outside port 7200 vs the code's 51234: one line, and no second one on the next poll
      set(upnp::Method::kPcp, 7200);
      CHECK(WaitFor([&] { return s.log.Count(q7200) >= 1; }, 2500));
      SleepMs(1200);
      CHECKF(s.log.Count(q7200) == 1 && s.log.Count(any) == 1, "7200 lines %d, all %d", s.log.Count(q7200), s.log.Count(any));
      // another outside port is a change: one line for 7201
      set(upnp::Method::kPcp, 7201);
      CHECK(WaitFor([&] { return s.log.Count(q7201) >= 1; }, 2500));
      SleepMs(1200);
      CHECKF(s.log.Count(q7201) == 1 && s.log.Count(any) == 2, "7201 lines %d, all %d", s.log.Count(q7201), s.log.Count(any));
      // the code's port changes (both STUN servers now answer 51235, server 1 first, so the first server's answer never
      // goes back), Q stays 7201: a change of the S half is a change too, one line for 7201 vs 51235 (fix round 1, M1)
      const std::string q7201s = "[doa4][NET] router: outside port 7201 differs from the code's port 51235";
      stun_ep.port = 51235;
      f1.Set(stun_ep);
      f2.Set(stun_ep);
      CHECKF(WaitFor([&] { return s.log.Count(q7201s) >= 1; }, 2500), "7201 vs 51235 lines %d", s.log.Count(q7201s));
      SleepMs(1200);
      CHECKF(s.log.Count(q7201s) == 1 && s.log.Count(any) == 3, "7201 vs 51235 lines %d, all %d", s.log.Count(q7201s),
             s.log.Count(any));
      // the outside port equals the code's port (now 51235): no line (2200 ms hold at least two polls)
      set(upnp::Method::kNatPmp, 51235);
      SleepMs(2200);
      CHECKF(s.log.Count(any) == 3, "lines after the same port %d", s.log.Count(any));
      // UPnP with another port: no line (Deviation 13: UPnP's external_port is the requested port, not a router report)
      set(upnp::Method::kUpnp, 7200);
      SleepMs(2200);
      CHECKF(s.log.Count(any) == 3, "lines after a UPnP result %d", s.log.Count(any));
      // the mismatch is gone, so the last one logged (7201 vs 51235) coming back is a change again: one more such line
      set(upnp::Method::kPcp, 7201);
      CHECKF(WaitFor([&] { return s.log.Count(q7201s) == 2; }, 2500), "7201 vs 51235 lines after it came back %d",
             s.log.Count(q7201s));
      l.Stop();
    }
  }
  {
    std::lock_guard<std::mutex> lock(g_upnp_mu);
    g_upnp_result = {};
  }
  g_upnp_expected += UpnpCalls() - before;
}

// M-4: a junk flood of >= 10 Hellos/s fills the stranger budget; the real joiner still connects (its Welcome is not a
// stranger reply).
static void TestJunkFloodJoin() {
  if (!Group("fix M-4: a junk-Hello flood does not keep the real joiner out")) return;
  Side hs("junk_host"), js("junk_join");
  online::Lobby host, joiner;
  if (!StartLobby(host, hs) || !StartLobby(joiner, js)) return;
  host.Host(0);
  CHECK(WaitState(host, State::kHosting, 1000));
  const uint16_t hp = host.status().port;
  std::atomic<bool> stop{false};
  std::atomic<int> sent{0};
  std::thread junk([&] {
    Udp u;
    const Bytes d = wire::Encode(wire::Type::kHello, 0, HelloBody(hs.build + 1, "", kFilesText));
    // about 5,000 a second, paced by a 1 ms spin (Sleep(1) rounds up to the 15.6 ms timer tick here, and the budget
    // refills all 10 slots at once every second: with a 15 ms gap the joiner's Hello slipped into the refill gap)
    while (!stop.load()) {
      for (int i = 0; i < 5; ++i) u.SendTo(hp, d);
      sent += 5;
      const int64_t until = NowUs() + 1000;
      while (NowUs() < until) std::this_thread::yield();
    }
  });
  SleepMs(1200);  // the stranger budget is full from here on
  joiner.Join(Addr(hp));
  const bool ok = WaitState(joiner, State::kConnected, 3000);
  stop = true;
  junk.join();
  std::printf("info: junk flood: %d junk Hellos sent\n", sent.load());
  CHECKF(sent.load() >= 1000, "the flood sent only %d", sent.load());
  CHECKF(ok, "the joiner did not connect under the flood (state %s, '%s')", online::StateName(joiner.status().state),
         joiner.status().event.c_str());
}

// M-6: concurrent Stop calls are safe (a GUARD: the race window is a few instructions; see the report's probe row).
static void TestConcurrentStop() {
  if (!Group("fix M-6: eight threads calling Stop at once")) return;
  for (int round = 0; round < 5; ++round) {
    Side s("stop");
    online::Lobby l;
    if (!StartLobby(l, s)) return;
    l.Host(0);
    WaitState(l, State::kHosting, 500);
    std::vector<std::thread> ts;
    std::atomic<bool> go{false};
    for (int i = 0; i < 8; ++i)
      ts.emplace_back([&] {
        while (!go.load()) std::this_thread::yield();
        l.Stop();
      });
    go = true;
    for (auto& t : ts) t.join();
    l.Stop();
  }
  CHECK(true);  // reaching here is the check (a double join ends the process)
}

// M-1: no log line is written while the lobby's mutex is held. The log sink asks status() on another thread and waits
// up to 500 ms: a sink called with the mutex held makes that call wait for it.
struct ProbeSink {
  std::atomic<online::Lobby*> lobby{nullptr};
  std::atomic<int> lines{0}, blocked{0};
  std::atomic<int> order_lines{0};  // B3: lines naming netplay_worker_order that went through the probe
  std::mutex mu;
  std::vector<std::string> blocked_lines;
  std::function<void(const std::string&)> Fn() {
    return [this](const std::string& line) {
      ++lines;
      if (line.find("netplay_worker_order") != std::string::npos) ++order_lines;
      online::Lobby* l = lobby;
      if (!l) return;
      auto done = std::make_shared<std::atomic<bool>>(false);
      std::thread([l, done] {
        (void)l->status();
        *done = true;
      }).detach();
      if (!WaitFor([&] { return done->load(); }, 500)) {
        ++blocked;
        std::lock_guard<std::mutex> lock(mu);
        blocked_lines.push_back(line);
      }
    };
  }
};
static void TestNoLogUnderLock() {
  if (!Group("fix M-1: no log line while the lobby mutex is held (connect, start, restart on both sides)")) return;
  Side hs("nolock_host"), js("nolock_join");
  ProbeSink ph, pj;
  online::Lobby host, joiner;
  ph.lobby = &host;
  pj.lobby = &joiner;
  hs.has_worker_order = true;  // B3: a text that is neither word, so the hand-off's build logs its line through the probe
  hs.worker_order = "Serial";
  online::Providers p1 = hs.P(), p2 = js.P();
  p1.log = ph.Fn();
  p2.log = pj.Fn();
  std::string e;
  CHECK(host.Start(p1, LoopCfg(), &e) && joiner.Start(p2, LoopCfg(), &e));
  CHECK(ConnectPair(host, joiner));
  CHECK(WaitCanStart(host));
  host.StartSession();
  CHECK(WaitFor([&] { return hs.restarts.load() == 1 && js.restarts.load() == 1; }, 8000));
  SleepMs(600);
  std::printf("info: no-lock probe: host %d lines (%d blocked), joiner %d lines (%d blocked)\n", ph.lines.load(), ph.blocked.load(),
              pj.lines.load(), pj.blocked.load());
  CHECK(ph.lines >= 5 && pj.lines >= 5);  // the probe saw the session start's lines
  CHECKF(ph.order_lines == 1, "host: the probe saw %d netplay_worker_order lines, want 1", ph.order_lines.load());  // B3: it was logged
  {
    std::lock_guard<std::mutex> lock(ph.mu);
    CHECKF(ph.blocked == 0, "host: %d lines logged under the mutex, first '%s'", ph.blocked.load(),
           ph.blocked_lines.empty() ? "" : ph.blocked_lines[0].c_str());
  }
  {
    std::lock_guard<std::mutex> lock(pj.mu);
    CHECKF(pj.blocked == 0, "joiner: %d lines logged under the mutex, first '%s'", pj.blocked.load(),
           pj.blocked_lines.empty() ? "" : pj.blocked_lines[0].c_str());
  }
  host.Stop();
  joiner.Stop();
  ph.lobby = nullptr;
  pj.lobby = nullptr;
  SleepMs(100);  // detached status() calls end
}

int main(int argc, char** argv) {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "-v") == 0) g_verbose = true;
    if (std::strcmp(argv[i], "-only") == 0 && i + 1 < argc) g_only.push_back(argv[++i]);
  }
  std::thread([] {  // time and memory limits (from the first run)
    for (int s = 0;; ++s) {
      std::this_thread::sleep_for(std::chrono::seconds(1));
      PROCESS_MEMORY_COUNTERS_EX pm{};
      K32GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pm), sizeof pm);
      if (s >= 420 || pm.PrivateUsage > (size_t(1) << 30)) {
        std::printf("FAIL watchdog: %d s, %zu MB private (%d checks, %d failures so far)\n", s, size_t(pm.PrivateUsage >> 20), g_checks,
                    g_failures);
        std::fflush(stdout);
        std::_Exit(3);
      }
    }
  }).detach();
  WSADATA w;
  WSAStartup(MAKEWORD(2, 2), &w);
  wchar_t tmp[MAX_PATH];
  GetTempPathW(MAX_PATH, tmp);
  g_root = fs::path(tmp) / ("doa4_np_online_" + std::to_string(GetCurrentProcessId()));
  fs::create_directories(g_root);
  const int64_t t0 = NowUs();
  TestPure();
  TestConnect();
  TestBuildDiffers();
  TestFilesDiffer();
  TestBusy();
  TestStaleToken();
  TestSpoofHost();
  TestMsgIdsAndSanitise();
  TestSpoofJoinerAndRxReset();
  TestReachOut();
  TestStartSession();
  TestJoinerRefusesBoot();
  TestSuitStates();
  TestWorkerOrders();
  TestRollbackWindowNegotiation();
  TestSuitsInSession();
  TestSuitsForgotten();
  TestWelcomeCarriesSuits();
  TestJoinerSilent();
  TestStartRefusals();
  TestSession();
  TestSessionQuit();
  TestSessionQuitPending();
  TestSessionSpoof();
  TestEarlyLeave();
  TestEarlyLeaveBound();
  TestSeenLeave();
  TestUnseenLeaveResent();
  TestRefusedLeave();
  TestQuitKeepsKeptLeave();
  TestRequestFiles();
  TestConnectTimeout();
  TestOtherPortSeen();
  TestOtherPortThenConnect();
  TestNeighboursJoiner();
  TestNeighboursFilesHeld();
  TestNoSelfMove();
  TestNeighboursNeedPublic();
  TestNeighboursHost();
  TestNeighboursHostNeedPublic();
  TestMoveRealHost();
  TestMoveFollowsTarget();
  TestMoveOnlyByPunch();
  TestMoveOnce();
  TestMoveThenFailText();
  TestMoveThenC();
  TestMoveProtoFromCode();
  TestMoveWelcomeFromCode();
  TestMoveResetPerAttempt();
  TestNeighboursOwnAddress();
  TestReachOutNoAnswer();
  TestReachFromOtherPortIsB();
  TestBThenCSameAttempt();
  TestReachLateEndIsC();
  TestOwnAddressSeen();
  TestOwnAddressLate();
  TestOwnAddressThenConnect();
  TestRecordResetPerAttempt();
  TestOneLostWelcomeNoE();
  TestHostUnansweredJoiner();
  TestReplyBounds();
  TestProto();
  TestLauncherTexts();
  TestLateBootReply();
  TestLateYesBySessionHello();
  TestSessionRefused();
  TestRestartingSilent();
  TestTentativePeer();
  TestRestartFailed();
  TestUpdateRequest();
  TestUpdateGate();
  TestRetailRoomGate();
  TestStrangerEvents();
  TestJoinerCancel();
  TestUpnpCalls();
  TestRouterOtherAddress();
  TestPortMismatchLine();
  TestJunkFloodJoin();
  TestConcurrentStop();
  TestNoLogUnderLock();
  CHECKF(UpnpCalls() == g_upnp_expected, "np_upnp was called %d times, %d of them by the UPnP group", UpnpCalls(), g_upnp_expected);
  std::error_code ec;
  fs::remove_all(g_root, ec);
  std::printf("info: run time %lld ms\n", (long long)((NowUs() - t0) / 1000));
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  std::fflush(stdout);
  return g_failures ? 1 : 0;
}
