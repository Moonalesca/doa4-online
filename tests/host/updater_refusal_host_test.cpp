// Host test for the updater's platform rule (native Linux bring-in, Task 7): a non-Windows build never downloads or
// installs a release (the release's files are Windows programs), whatever it reports itself as; it may still list
// releases (CheckOnly). Portable: standard C++ and src/doa4_updater.h only, so the same file runs on Windows
// (run_updater_refusal_test.bat) and on Linux (the Linux job). The rule's value comes in through Env::may_install and
// CleanUpAtStart's second argument; each refusal is checked by what it leaves (nothing asked, the folder unchanged, no
// offer, no latch), and a control with may_install = true installs through the same fake, so the test tells the two
// rules apart. No network: the HTTP source is a fake; GameEnv() is called only to read its may_install and launcher.
// Issue #27: a game started by RecompLauncher (Env::launcher, from RECOMPLAUNCHER=1) refuses every check before anything
// else, answering doa4::launcher::kUpdatesText; checks 10L-15. Check 15 sets RECOMPLAUNCHER and puts it back.
// Files go under <temp>/doa4_updater_refusal_<time stamp>/ and only that folder is removed at the end.

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <map>
#include <mutex>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

#if !defined(_WIN32)
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#include "../../src/doa4_launcher.h"
#include "../../src/doa4_sha256.h"
#include "../../src/doa4_updater.h"

namespace fs = std::filesystem;
namespace up = doa4::updater;
namespace la = doa4::launcher;

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)
#define CHECK_EQ(a, b)                                                                                    \
  do {                                                                                                    \
    ++g_checks;                                                                                           \
    const std::string va_ = (a), vb_ = (b);                                                               \
    if (va_ != vb_) {                                                                                     \
      std::printf("FAIL %s:%d: %s\n   got:  [%s]\n   want: [%s]\n", __FILE__, __LINE__, #a, va_.c_str(), \
                  vb_.c_str());                                                                           \
      ++g_failures;                                                                                       \
    }                                                                                                     \
  } while (0)

static const char* FoundName(up::Found f) {
  return f == up::Found::kNewer ? "newer" : f == up::Found::kUpToDate ? "up to date" : "failed";
}
#define CHECK_FOUND(r, want) CHECK_EQ(FoundName((r).found), FoundName(want))

// ---- files ----
static fs::path g_root;
static int g_dir_n = 0;
static fs::path NewDir(const std::string& tag) {
  const fs::path d = g_root / (tag + "_" + std::to_string(++g_dir_n));
  std::error_code ec;
  fs::create_directories(d, ec);
  return d;
}
static void Write(const fs::path& p, const std::string& bytes) {
  std::ofstream f(p, std::ios::binary | std::ios::trunc);
  f.write(bytes.data(), std::streamsize(bytes.size()));
}
static bool Read(const fs::path& p, std::string* out) {
  std::ifstream f(p, std::ios::binary);
  if (!f) return false;
  out->assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
  return true;
}
static bool Exists(const fs::path& p) {
  std::error_code ec;
  return fs::exists(p, ec);
}
static bool Holds(const fs::path& p, const std::string& want) {
  std::string got;
  return Read(p, &got) && got == want;
}
// Every file and folder under `dir` (relative generic path -> bytes, "<dir>" for a folder, "<unreadable>" when a file
// cannot be read). Never throws.
static std::map<std::string, std::string> Snapshot(const fs::path& dir) {
  std::map<std::string, std::string> m;
  std::error_code ec;
  for (fs::recursive_directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
    std::error_code e2;
    const std::string rel = fs::relative(it->path(), dir, e2).generic_string();
    if (it->is_directory(e2)) {
      m[rel] = "<dir>";
    } else {
      std::string bytes;
      m[rel] = Read(it->path(), &bytes) ? bytes : std::string("<unreadable>");
    }
  }
  if (ec) m["<iteration error>"] = ec.message();
  return m;
}
static std::string Describe(const std::map<std::string, std::string>& m) {
  std::string s;
  for (const auto& kv : m) s += kv.first + "(" + std::to_string(kv.second.size()) + ") ";
  return s;
}

// ---- the fixture: a release whose three game files hold "abc" ----
static const char* const kShaAbc = "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad";  // FIPS 180-2
static const std::string kOld[3] = {"old exe bytes", "old runtime bytes", "old tracy bytes"};
static constexpr const char* kTestFiles[3] = {"dead_or_alive_4.exe", "rexapp.dll", "TracyClient.dll"};
static std::string Asset(const std::string& name, const std::string& tag) {
  return "{\"name\":\"" + name + "\",\"browser_download_url\":\"https://github.com/o/r/releases/download/" + tag + "/" +
         name + "\"}";
}
static std::string Release(const std::string& tag, const std::vector<std::string>& names) {
  std::string a;
  for (size_t i = 0; i < names.size(); ++i) a += (i ? "," : "") + Asset(names[i], tag);
  return "{\"tag_name\":\"" + tag + "\",\"draft\":false,\"prerelease\":true,\"assets\":[" + a + "]}";
}
static const std::vector<std::string> kAll = {"dead_or_alive_4.exe", "rexapp.dll", "TracyClient.dll",
                                              "SHA256SUMS.txt"};

struct FakeHttp {
  std::map<std::string, std::string> bodies;
  std::vector<std::string> asked;
  bool Get(const std::string& url, bool, const up::Sink& sink, std::string* error) {
    asked.push_back(url);
    const auto it = bodies.find(url);
    if (it == bodies.end()) {
      *error = "HTTP 404";
      return false;
    }
    const std::string& b = it->second;
    for (size_t at = 0; at < b.size(); at += 4096) {
      if (!sink(b.data() + at, std::min<size_t>(4096, b.size() - at))) {
        *error = "stopped by the sink";
        return false;
      }
    }
    return true;
  }
};
static const std::string kApi = "https://api.github.com/repos/o/r/releases?per_page=30";
static const std::string kTag = "netplay-v1.0.6";
static std::string Url(const std::string& name) { return "https://github.com/o/r/releases/download/" + kTag + "/" + name; }
static void Serve(FakeHttp& h) {
  h.bodies[kApi] = "[" + Release(kTag, kAll) + "]";
  std::string sums;
  for (int i = 0; i < 3; ++i) {
    h.bodies[Url(kTestFiles[i])] = "abc";
    sums += std::string(kShaAbc) + "  " + kTestFiles[i] + "\n";
  }
  h.bodies[Url("SHA256SUMS.txt")] = sums;
}
static up::Env MakeEnv(FakeHttp& h, const fs::path& dir, const std::string& current) {
  up::Env e;
  e.get = [&h](const std::string& u, bool api, const up::Sink& s, std::string* err) { return h.Get(u, api, s, err); };
  e.dir = dir;
  e.repo = "o/r";
  e.channel = "netplay";
  e.current = current;
  e.platform = up::Platform::kWindows;  // existing refusal/control fixtures serve Windows assets
  return e;
}
static fs::path GameDir(const std::string& tag) {  // the three old files and a toml
  const fs::path d = NewDir(tag);
  for (int i = 0; i < 3; ++i) Write(d / kTestFiles[i], kOld[i]);
  Write(d / "dead_or_alive_4.toml", "t");
  return d;
}
static fs::path WithSuffix(const fs::path& d, int i, const char* suffix) { return d / (std::string(kTestFiles[i]) + suffix); }
// A check that must change nothing: the folder (no update_new left either) and the latch.
static void ExpectUnchanged(const char* what, const fs::path& d, const std::map<std::string, std::string>& d0) {
  const auto d1 = Snapshot(d);
  ++g_checks;
  if (d1 != d0 || up::RestartPending()) {
    std::printf("FAIL %s: changed (restart pending %d)\n  before: %s\n  after:  %s\n", what, int(up::RestartPending()),
                Describe(d0).c_str(), Describe(d1).c_str());
    ++g_failures;
  }
}
template <class F>
static bool WaitFor(F f, int ms) {
  const auto t0 = std::chrono::steady_clock::now();
  while (std::chrono::steady_clock::now() - t0 < std::chrono::milliseconds(ms)) {
    if (f()) return true;
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
  }
  return f();
}

// ---- 1-3: the values ----
static void TestValues() {
#if defined(_WIN32)
  CHECK(up::kIsWindows == true);
#else
  CHECK(up::kIsWindows == false);
#endif
  CHECK(up::rules::MayInstall(false) == false);
  CHECK(up::rules::MayInstall(true) == true);
  CHECK_EQ(up::kNoInstallText, "This build cannot update itself. Build the new version from source.");
  CHECK(up::Env{}.may_install == true);
  CHECK(up::GameEnv().may_install == true);  // GameEnv only fills a struct: nothing is asked
  CHECK(up::Env{}.platform == (up::kIsWindows ? up::Platform::kWindows : up::Platform::kLinux));
  CHECK(up::GameEnv().platform == (up::kIsWindows ? up::Platform::kWindows : up::Platform::kLinux));
}

// ---- 4: a release build that may not install asks nothing and changes nothing ----
static void TestRefuseRelease() {
  up::ResetForTest();
  FakeHttp h;
  Serve(h);
  const fs::path d = GameDir("refuse_release");
  const auto d0 = Snapshot(d);
  up::Env env = MakeEnv(h, d, "netplay-v1.0.5");
  env.may_install = false;
  const up::Result r = up::CheckAndUpdate(up::Request{}, env);
  CHECK(!r.ok);
  CHECK_EQ(r.message, up::kNoInstallText);
  CHECK(r.tag.empty());
  CHECK_FOUND(r, up::Found::kFailed);
  CHECK(h.asked.empty());  // not even the release list
  ExpectUnchanged("refused release build", d, d0);
  CHECK(!up::OfferPending());
}

// ---- 5: a self-built game: neither the offer nor the confirming press ----
static void TestRefuseDev() {
  up::ResetForTest();
  FakeHttp h;
  Serve(h);
  const fs::path d = GameDir("refuse_dev");
  const auto d0 = Snapshot(d);
  up::Env env = MakeEnv(h, d, "dev");
  env.may_install = false;
  const up::Result r1 = up::CheckAndUpdate(up::Request{}, env);
  CHECK_EQ(r1.message, up::kNoInstallText);  // not OfferText
  CHECK(h.asked.empty());
  CHECK(!up::OfferPending());
  up::Request c;
  c.confirm = true;
  const up::Result r2 = up::CheckAndUpdate(c, env);
  CHECK_EQ(r2.message, up::kNoInstallText);
  CHECK(h.asked.empty());
  CHECK(!up::OfferPending());
  ExpectUnchanged("refused self-built game", d, d0);
  for (int i = 0; i < 3; ++i) CHECK(!Exists(WithSuffix(d, i, ".dev")));
  CHECK(!up::RestartPending());
}

// ---- 6: through Start, as the Online tab and the lobby seam reach it ----
static void TestRefuseThroughStart() {
  up::ResetForTest();
  // static: a check thread that outlived a timed-out wait must not reach a dead stack frame
  static FakeHttp h;
  static std::mutex mu;
  static std::vector<std::string> lines;
  static up::Result done_r;
  static std::atomic<bool> done_called{false};
  Serve(h);
  const fs::path d = GameDir("refuse_start");
  const auto d0 = Snapshot(d);
  up::Env env = MakeEnv(h, d, "netplay-v1.0.5");
  env.may_install = false;
  up::Request q;
  q.log = [](const std::string& l) {
    std::lock_guard<std::mutex> g(mu);
    lines.push_back(l);
  };
  q.done = [](const up::Result& r) {
    std::lock_guard<std::mutex> g(mu);
    done_r = r;
    done_called = true;
  };
  CHECK(up::Start(q, [env](const up::Request& r) { return up::CheckAndUpdate(r, env); }));
  CHECK(WaitFor([] { return !up::Busy(); }, 10000));
  CHECK_EQ(up::Message(), up::kNoInstallText);
  std::lock_guard<std::mutex> g(mu);
  const std::string want = "[doa4][UPDATE] " + std::string(up::kNoInstallText);
  CHECK(std::count(lines.begin(), lines.end(), want) == 1);
  CHECK(done_called.load());
  CHECK_FOUND(done_r, up::Found::kFailed);
  CHECK(!done_r.ok);
  CHECK(h.asked.empty());
  ExpectUnchanged("refused through Start", d, d0);
}

// ---- 7 (the control) and 10 (the refusal comes before the latch) ----
static void TestControlThenLatch() {
  up::ResetForTest();
  {  // 7: may_install = true installs the same release through the same kind of fake and folder
    FakeHttp h;
    Serve(h);
    const fs::path d = GameDir("control");
    up::Env env = MakeEnv(h, d, "netplay-v1.0.5");
    env.may_install = true;
    const up::Result r = up::CheckAndUpdate(up::Request{}, env);
    CHECK(r.ok);
    CHECK_EQ(r.message, up::UpdatedText(kTag, false));
    CHECK(h.asked.size() == 5);  // the list, SHA256SUMS.txt, and the three files
    for (int i = 0; i < 3; ++i) CHECK(Holds(d / kTestFiles[i], "abc"));
    for (int i = 0; i < 3; ++i) CHECK(Holds(WithSuffix(d, i, ".old"), kOld[i]));
    CHECK(!Exists(d / up::kStagingName));
    CHECK(up::RestartPending());
  }
  {  // 10: no ResetForTest, so the "already installed" latch is set; the refusal still answers first
    CHECK(up::RestartPending());
    FakeHttp h;
    Serve(h);
    const fs::path d = GameDir("latch");
    up::Env env = MakeEnv(h, d, "netplay-v1.0.5");
    env.may_install = false;
    const up::Result r = up::CheckAndUpdate(up::Request{}, env);
    CHECK_EQ(r.message, up::kNoInstallText);  // not UpdatedText
    CHECK(r.tag.empty());
    CHECK(h.asked.empty());
  }
  {  // 10L: the same latch; a game started by RecompLauncher (may_install = true) is refused first as well
    CHECK(up::RestartPending());
    FakeHttp h;
    Serve(h);
    const fs::path d = GameDir("latch_launcher");
    up::Env env = MakeEnv(h, d, "netplay-v1.0.5");
    env.may_install = true;
    env.launcher = true;
    const up::Result r = up::CheckAndUpdate(up::Request{}, env);
    CHECK_EQ(r.message, la::kUpdatesText);  // not UpdatedText
    CHECK(r.tag.empty());
    CHECK(h.asked.empty());
  }
  up::ResetForTest();
}

// ---- 11-14: started by RecompLauncher (issue #27): every check is refused, whatever may_install says ----
static void TestLauncherRefusal() {
  CHECK(up::Env{}.launcher == false);  // every construction that does not set it keeps today's behaviour
  for (const char* current : {"netplay-v1.0.5", "dev"}) {  // 11: a release build, and a self-built game (no offer)
    up::ResetForTest();
    FakeHttp h;
    Serve(h);
    const fs::path d = GameDir(std::string("launcher_") + (current[0] == 'd' ? "dev" : "release"));
    const auto d0 = Snapshot(d);
    up::Env env = MakeEnv(h, d, current);
    env.may_install = true;
    env.launcher = true;
    const up::Result r = up::CheckAndUpdate(up::Request{}, env);
    CHECK(!r.ok);
    CHECK_EQ(r.message, la::kUpdatesText);
    CHECK(r.tag.empty());
    CHECK_FOUND(r, up::Found::kFailed);
    CHECK(h.asked.empty());
    CHECK(!up::OfferPending());
    up::Request c;  // the confirming press is refused the same way
    c.confirm = true;
    CHECK_EQ(up::CheckAndUpdate(c, env).message, la::kUpdatesText);
    CHECK(h.asked.empty());
    CHECK(!up::OfferPending());
    ExpectUnchanged("refused: started by RecompLauncher", d, d0);
    CHECK(!Exists(d / up::kStagingName));
    for (int i = 0; i < 3; ++i) CHECK(!Exists(WithSuffix(d, i, ".dev")) && !Exists(WithSuffix(d, i, ".old")));
  }
  {  // 12: the launcher refusal answers before the platform refusal
    up::ResetForTest();
    FakeHttp h;
    Serve(h);
    const fs::path d = GameDir("launcher_no_install");
    up::Env env = MakeEnv(h, d, "netplay-v1.0.5");
    env.may_install = false;
    env.launcher = true;
    CHECK_EQ(up::CheckAndUpdate(up::Request{}, env).message, la::kUpdatesText);  // not kNoInstallText
    CHECK(h.asked.empty());
  }
  {  // 13: CheckOnly (the start-up notice's check) asks nothing either
    up::ResetForTest();
    FakeHttp h;
    Serve(h);
    const fs::path d = GameDir("launcher_check_only");
    const auto d0 = Snapshot(d);
    up::Env env = MakeEnv(h, d, "netplay-v1.0.5");
    env.may_install = true;
    env.launcher = true;
    const up::Result r = up::CheckOnly(env);
    CHECK(!r.ok);
    CHECK_FOUND(r, up::Found::kFailed);
    CHECK_EQ(r.message, la::kUpdatesText);
    CHECK(r.tag.empty());
    CHECK(h.asked.empty());
    ExpectUnchanged("check only: started by RecompLauncher", d, d0);
  }
  {  // 14: through Start, as the Online tab and np_ctl reach it
    up::ResetForTest();
    static FakeHttp h;  // static: see TestRefuseThroughStart
    static std::atomic<bool> done_called{false};
    static up::Result done_r;
    static std::mutex mu;
    Serve(h);
    const fs::path d = GameDir("launcher_start");
    const auto d0 = Snapshot(d);
    up::Env env = MakeEnv(h, d, "netplay-v1.0.5");
    env.may_install = true;
    env.launcher = true;
    up::Request q;
    q.done = [](const up::Result& r) {
      std::lock_guard<std::mutex> g(mu);
      done_r = r;
      done_called = true;
    };
    CHECK(up::Start(q, [env](const up::Request& r) { return up::CheckAndUpdate(r, env); }));
    CHECK(WaitFor([] { return !up::Busy(); }, 10000));
    CHECK_EQ(up::Message(), la::kUpdatesText);
    std::lock_guard<std::mutex> g(mu);
    CHECK(done_called.load());
    CHECK_FOUND(done_r, up::Found::kFailed);
    CHECK(h.asked.empty());
    ExpectUnchanged("refused through Start: started by RecompLauncher", d, d0);
    CHECK(!up::RestartPending() && !up::OfferPending());
  }
  up::ResetForTest();
}

// ---- 15: the wiring: GameEnv reads RECOMPLAUNCHER (only "1" counts); the variable is put back as it was ----
static void SetVar(const char* value) {  // nullptr: remove it
#if defined(_WIN32)
  _putenv_s("RECOMPLAUNCHER", value ? value : "");  // an empty value removes a variable on Windows
#else
  if (value)
    setenv("RECOMPLAUNCHER", value, 1);
  else
    unsetenv("RECOMPLAUNCHER");
#endif
}
static void TestLauncherWiring() {
  const char* was = std::getenv("RECOMPLAUNCHER");
  const bool had = was != nullptr;
  const std::string before = had ? was : "";
  SetVar(nullptr);
  CHECK(up::GameEnv().launcher == false);
  SetVar("");
  CHECK(up::GameEnv().launcher == false);
  SetVar("0");
  CHECK(up::GameEnv().launcher == false);
  SetVar("1");
  CHECK(up::GameEnv().launcher == true);
  CHECK(up::GameEnv().may_install == true);  // both Windows and Linux support self-updating
  SetVar(had ? before.c_str() : nullptr);
  const char* now = std::getenv("RECOMPLAUNCHER");
  CHECK((now != nullptr) == had && (!had || before == now));
}

// ---- 8: CheckOnly still says that a newer release exists ----
static void TestCheckOnlyAllowed() {
  up::ResetForTest();
  FakeHttp h;
  Serve(h);
  const fs::path d = GameDir("check_only");
  const auto d0 = Snapshot(d);
  up::Env env = MakeEnv(h, d, "netplay-v1.0.5");
  env.may_install = false;
  const up::Result r = up::CheckOnly(env);
  CHECK_FOUND(r, up::Found::kNewer);
  CHECK_EQ(r.tag, kTag);
  CHECK_EQ(r.message, "Release netplay-v1.0.6 is available");
  CHECK(h.asked.size() == 1 && h.asked[0] == kApi);
  ExpectUnchanged("check only", d, d0);
}

// ---- 9: CleanUpAtStart ----
static fs::path Planted(const std::string& tag) {  // three files, three .old files, update_new holding a file
  const fs::path d = NewDir(tag);
  for (int i = 0; i < 3; ++i) {
    Write(d / kTestFiles[i], kOld[i]);
    Write(WithSuffix(d, i, ".old"), "old");
  }
  std::error_code ec;
  fs::create_directories(d / up::kStagingName, ec);
  Write(d / up::kStagingName / "dead_or_alive_4.exe", "half a download");
  return d;
}
static void TestCleanUp() {
  const fs::path d = Planted("cleanup");
  up::CleanUpAtStart(d, false);  // may not install: nothing to clean up, nothing touched
  for (int i = 0; i < 3; ++i) {
    CHECK(Exists(d / kTestFiles[i]));
    CHECK(Exists(WithSuffix(d, i, ".old")));
  }
  CHECK(Exists(d / up::kStagingName / "dead_or_alive_4.exe"));
  up::CleanUpAtStart(d, true);  // the control: the same folder is cleaned
  for (int i = 0; i < 3; ++i) {
    CHECK(!Exists(WithSuffix(d, i, ".old")));
    CHECK(Exists(d / kTestFiles[i]));
  }
  CHECK(!Exists(d / up::kStagingName));
  const fs::path d2 = Planted("cleanup_default");
  up::CleanUpAtStart(d2);  // as the game calls it: both Windows and Linux clean up .old and staging
  for (int i = 0; i < 3; ++i) {
    CHECK(!Exists(WithSuffix(d2, i, ".old")));
    CHECK(Exists(d2 / kTestFiles[i]));
  }
  CHECK(!Exists(d2 / up::kStagingName));
}

static std::string HexOf(const std::array<uint8_t, 32>& d) {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string out(64, '0');
  for (size_t i = 0; i < d.size(); ++i) {
    out[2 * i] = kHex[d[i] >> 4];
    out[2 * i + 1] = kHex[d[i] & 0x0F];
  }
  return out;
}

static void TestSha256Streaming() {
  // Empty message (FIPS 180-4)
  {
    doa4::Sha256Hasher h;
    CHECK_EQ(HexOf(h.Finish()), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
  }
  // "abc" split byte-by-byte
  {
    doa4::Sha256Hasher h;
    const uint8_t abc[3] = {'a', 'b', 'c'};
    for (uint8_t b : abc) h.Update(std::span<const uint8_t>(&b, 1));
    CHECK_EQ(HexOf(h.Finish()), kShaAbc);
  }
  // 448-bit message (exact 56-byte two-block boundary)
  {
    const std::string msg = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    doa4::Sha256Hasher h;
    const auto* p = reinterpret_cast<const uint8_t*>(msg.data());
    h.Update(std::span<const uint8_t>(p, 17));
    h.Update(std::span<const uint8_t>(p + 17, msg.size() - 17));
    CHECK_EQ(HexOf(h.Finish()), "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
  }
  // 200,003-byte pattern fed in irregular chunks, matching one-shot Sha256 and Sha256File
  {
    std::string pat(200003, '\0');
    for (size_t i = 0; i < pat.size(); ++i) pat[i] = char((i * 7 + 3) & 0xFF);
    doa4::Sha256Hasher h;
    const auto* p = reinterpret_cast<const uint8_t*>(pat.data());
    const size_t chunks[] = {1, 17, 64, 131, 4096, 65536};
    size_t pos = 0, ci = 0;
    while (pos < pat.size()) {
      const size_t n = std::min(chunks[ci++ % 6], pat.size() - pos);
      h.Update(std::span<const uint8_t>(p + pos, n));
      pos += n;
    }
    const std::string streamed = HexOf(h.Finish());
    const std::string oneshot = HexOf(doa4::Sha256(std::span<const uint8_t>(p, pat.size())));
    const fs::path f = NewDir("sha_stream") / "pat.bin";
    Write(f, pat);
    std::string err;
    const std::string from_file = up::Sha256File(f, &err);
    CHECK_EQ(streamed, "aaa1137a572394ab285096ae86aa5e48fac554adfe277fe868729e38f469329d");
    CHECK_EQ(streamed, oneshot);
    CHECK_EQ(from_file, streamed);
  }
}

static void TestHttpParsing() {
  // ParseHttpsHost: https only, no userinfo, extracts host (strips optional :port / path / query / fragment)
  CHECK_EQ(up::ParseHttpsHost("https://api.github.com/repos/o/r/releases?per_page=30"), "api.github.com");
  CHECK_EQ(up::ParseHttpsHost("https://objects.githubusercontent.com/path/file?a=1#b"), "objects.githubusercontent.com");
  CHECK_EQ(up::ParseHttpsHost("https://github.com:443/o/r"), "github.com");
  CHECK(up::HostAllowed(up::ParseHttpsHost("https://github.com/o/r")));
  CHECK(up::ParseHttpsHost("http://github.com/o/r").empty());
  CHECK(up::ParseHttpsHost("https://user@github.com/o/r").empty());
  CHECK(up::ParseHttpsHost("https://user:pass@github.com/o/r").empty());
  CHECK(up::ParseHttpsHost("https://").empty());
  CHECK(up::ParseHttpsHost("/relative/path").empty());
  CHECK(!up::HostAllowed(up::ParseHttpsHost("https://github.com.evil.com/o/r")));

  // ParseHttpResponseHead: 200 + Content-Length, 302 + Location, proxy CONNECT, 100 Continue, 404, malformed
  {
    up::HttpHead h;
    CHECK(up::ParseHttpResponseHead("HTTP/2 200\r\ncontent-length: 1234\r\ncontent-type: application/json", &h));
    CHECK(h.status == 200 && !h.proxy_connect && h.has_content_length && h.content_length == 1234 && h.location.empty());
  }
  {
    up::HttpHead h;
    CHECK(up::ParseHttpResponseHead(
        "HTTP/1.1 302 Found\r\nLocation: https://objects.githubusercontent.com/asset\r\nContent-Length: 0", &h));
    CHECK(h.status == 302 && !h.proxy_connect && h.location == "https://objects.githubusercontent.com/asset");
  }
  {
    up::HttpHead h;
    CHECK(up::ParseHttpResponseHead("HTTP/1.1 200 Connection established\r\nProxy-Agent: test", &h));
    CHECK(h.status == 200 && h.proxy_connect);
  }
  {
    up::HttpHead h;
    CHECK(up::ParseHttpResponseHead("HTTP/1.1 100 Continue", &h));
    CHECK(h.status == 100 && !h.proxy_connect);
  }
  {
    up::HttpHead h;
    CHECK(up::ParseHttpResponseHead("HTTP/1.1 404 Not Found\r\nContent-Length: 9", &h));
    CHECK(h.status == 404 && h.has_content_length && h.content_length == 9);
  }
  {
    up::HttpHead h;
    CHECK(!up::ParseHttpResponseHead("NOT-HTTP 200", &h));
    CHECK(!up::ParseHttpResponseHead("HTTP/1.1 200 OK\r\nContent-Length: notanumber", &h));
  }
}

static void TestLinuxChooseAndNames() {
  // ValidLinuxUpdateFileName
  CHECK(up::ValidLinuxUpdateFileName("dead_or_alive_4"));
  CHECK(up::ValidLinuxUpdateFileName("librexapp.so"));
  CHECK(up::ValidLinuxUpdateFileName("libSDL3.so.0.2.0"));
  CHECK(up::ValidLinuxUpdateFileName("libTracyClient.so"));
  CHECK(up::ValidLinuxUpdateFileName("libc++.so.1"));
  CHECK(up::ValidLinuxUpdateFileName("libc++abi.so.1"));
  CHECK(up::ValidLinuxUpdateFileName("libunwind.so.1"));
  CHECK(!up::ValidLinuxUpdateFileName(""));
  CHECK(!up::ValidLinuxUpdateFileName("../dead_or_alive_4"));
  CHECK(!up::ValidLinuxUpdateFileName("sub/librexapp.so"));
  CHECK(!up::ValidLinuxUpdateFileName("dead_or_alive_4.exe"));
  CHECK(!up::ValidLinuxUpdateFileName("default.xex"));
  CHECK(!up::ValidLinuxUpdateFileName("libother.so"));
  CHECK(!up::ValidLinuxUpdateFileName(".hidden.so"));

  // Choose on Platform::kLinux skips newer Windows-only releases and picks the highest Linux release
  const std::string json =
      R"([{"tag_name":"alpha-v0.4.24","draft":false,"assets":[)"
      R"({"name":"dead_or_alive_4.exe","browser_download_url":"https://github.com/o/r/releases/download/alpha-v0.4.24/dead_or_alive_4.exe"},)"
      R"({"name":"rexapp.dll","browser_download_url":"https://github.com/o/r/releases/download/alpha-v0.4.24/rexapp.dll"},)"
      R"({"name":"SHA256SUMS.txt","browser_download_url":"https://github.com/o/r/releases/download/alpha-v0.4.24/SHA256SUMS.txt"}]},)"
      R"({"tag_name":"alpha-v0.4.23","draft":false,"assets":[)"
      R"({"name":"DOA4-alpha-v0.4.23-Linux-x64.tar.gz","browser_download_url":"https://github.com/o/r/releases/download/alpha-v0.4.23/DOA4-alpha-v0.4.23-Linux-x64.tar.gz"},)"
      R"({"name":"SHA256SUMS-linux.txt","browser_download_url":"https://github.com/o/r/releases/download/alpha-v0.4.23/SHA256SUMS-linux.txt"}]}])";
  const up::Choice c = up::Choose(json, "alpha", "alpha-v0.4.22", up::Platform::kLinux);
  CHECK(c.update && c.tag == "alpha-v0.4.23");
  CHECK(c.urls.count("DOA4-alpha-v0.4.23-Linux-x64.tar.gz") == 1);
  CHECK(c.urls.count(up::kLinuxSumsName) == 1);

  // Release with SHA256SUMS-linux.txt but missing matching tarball is refused with empty tag
  const std::string missing_tar =
      R"([{"tag_name":"alpha-v0.4.23","draft":false,"assets":[)"
      R"({"name":"SHA256SUMS-linux.txt","browser_download_url":"https://github.com/o/r/releases/download/alpha-v0.4.23/SHA256SUMS-linux.txt"}]}])";
  const up::Choice bad = up::Choose(missing_tar, "alpha", "alpha-v0.4.22", up::Platform::kLinux);
  CHECK(!bad.update && bad.tag.empty());
}

static std::string HashBytes(const std::string& bytes) {
  const auto* p = reinterpret_cast<const uint8_t*>(bytes.data());
  return HexOf(doa4::Sha256(std::span<const uint8_t>(p, bytes.size())));
}

static void TestLinuxUpdateFlow() {
  const std::string json =
      R"([{"tag_name":"alpha-v0.4.24","draft":false,"assets":[)"
      R"({"name":"DOA4-alpha-v0.4.24-Linux-x64.tar.gz","browser_download_url":"https://github.com/o/r/releases/download/alpha-v0.4.24/DOA4-alpha-v0.4.24-Linux-x64.tar.gz"},)"
      R"({"name":"SHA256SUMS-linux.txt","browser_download_url":"https://github.com/o/r/releases/download/alpha-v0.4.24/SHA256SUMS-linux.txt"}]}])";
  const std::string new_bin = "NEW-ELF-0424";
  const std::string new_lib = "NEW-LIB-0424";
  const std::string fake_tar = "FAKE-TARBALL-BYTES-0424";
  const std::string outer_sums = HashBytes(fake_tar) + "  DOA4-alpha-v0.4.24-Linux-x64.tar.gz\n";
  const std::string inner_sums = HashBytes(new_bin) + "  dead_or_alive_4\n" + HashBytes(new_lib) + "  librexapp.so\n";

  FakeHttp h;
  h.bodies[kApi] = json;
  h.bodies["https://github.com/o/r/releases/download/alpha-v0.4.24/SHA256SUMS-linux.txt"] = outer_sums;
  h.bodies["https://github.com/o/r/releases/download/alpha-v0.4.24/DOA4-alpha-v0.4.24-Linux-x64.tar.gz"] = fake_tar;

  // 1. Corrupted tarball must be refused BEFORE extract_tar is called
  {
    up::ResetForTest();
    const fs::path d = NewDir("linux_bad_tar");
    Write(d / "dead_or_alive_4", "OLD-ELF");
    Write(d / "librexapp.so", "OLD-LIB");
    FakeHttp bad_h = h;
    bad_h.bodies["https://github.com/o/r/releases/download/alpha-v0.4.24/DOA4-alpha-v0.4.24-Linux-x64.tar.gz"] = "CORRUPT";
    bool extracted = false;
    up::Env env = MakeEnv(bad_h, d, "alpha-v0.4.23");
    env.channel = "alpha";
    env.platform = up::Platform::kLinux;
    env.may_install = true;
    env.extract_tar = [&](const fs::path&, const fs::path&, std::string*) {
      extracted = true;
      return true;
    };
    const up::Result r = up::CheckAndUpdate(up::Request{}, env);
    CHECK(!r.ok && !extracted);
    CHECK(Holds(d / "dead_or_alive_4", "OLD-ELF"));
    CHECK(Holds(d / "librexapp.so", "OLD-LIB"));
    CHECK(!Exists(d / up::kStagingName));
  }

  // 2. Valid tarball installs, swaps atomically, refreshes existing SHA256SUMS.txt, and sets RestartPending
  {
    up::ResetForTest();
    const fs::path d = NewDir("linux_ok");
    Write(d / "dead_or_alive_4", "OLD-ELF");
    Write(d / "librexapp.so", "OLD-LIB");
    Write(d / "SHA256SUMS.txt", "stale sums\n");
    up::Env env = MakeEnv(h, d, "alpha-v0.4.23");
    env.channel = "alpha";
    env.platform = up::Platform::kLinux;
    env.may_install = true;
    env.extract_tar = [&](const fs::path&, const fs::path& dest, std::string*) {
      Write(dest / "dead_or_alive_4", new_bin);
      Write(dest / "librexapp.so", new_lib);
      Write(dest / "SHA256SUMS.txt", inner_sums);
      return true;
    };
    const up::Result r = up::CheckAndUpdate(up::Request{}, env);
    CHECK(r.ok);
    CHECK_EQ(r.tag, "alpha-v0.4.24");
    CHECK_EQ(r.message, up::UpdatedText("alpha-v0.4.24", false));
    CHECK(Holds(d / "dead_or_alive_4", new_bin));
    CHECK(Holds(d / "librexapp.so", new_lib));
    CHECK(Holds(d / "dead_or_alive_4.old", "OLD-ELF"));
    CHECK(Holds(d / "librexapp.so.old", "OLD-LIB"));
    CHECK(Holds(d / "SHA256SUMS.txt", inner_sums));
    CHECK(!Exists(d / up::kStagingName));
    CHECK(up::RestartPending());
  }

  // 3. Self-built Linux build ("dev") requires second confirming press and keeps backups as .dev
  {
    up::ResetForTest();
    const fs::path d = NewDir("linux_dev");
    Write(d / "dead_or_alive_4", "DEV-ELF");
    Write(d / "librexapp.so", "DEV-LIB");
    up::Env env = MakeEnv(h, d, "dev");
    env.channel = "alpha";
    env.platform = up::Platform::kLinux;
    env.may_install = true;
    env.extract_tar = [&](const fs::path&, const fs::path& dest, std::string*) {
      Write(dest / "dead_or_alive_4", new_bin);
      Write(dest / "librexapp.so", new_lib);
      Write(dest / "SHA256SUMS.txt", inner_sums);
      return true;
    };
    const up::Result r1 = up::CheckAndUpdate(up::Request{}, env);
    CHECK(!r1.ok && up::OfferPending());
    CHECK_EQ(r1.message, up::OfferText("alpha-v0.4.24"));
    CHECK(Holds(d / "dead_or_alive_4", "DEV-ELF"));
    up::Request confirm_req;
    confirm_req.confirm = true;
    const up::Result r2 = up::CheckAndUpdate(confirm_req, env);
    CHECK(r2.ok && !up::OfferPending());
    CHECK_EQ(r2.message, up::UpdatedText("alpha-v0.4.24", true));
    CHECK(Holds(d / "dead_or_alive_4", new_bin));
    CHECK(Holds(d / "dead_or_alive_4.dev", "DEV-ELF"));
    CHECK(Holds(d / "librexapp.so.dev", "DEV-LIB"));
  }
  up::ResetForTest();
}

static void TestLinuxSymlinkSwapAndRollback() {
#if !defined(_WIN32)
  std::error_code ec;
  const std::string new_bin = "NEW-ELF-SYM";
  const std::string new_rex = "NEW-REX-SYM";
  const std::string new_sdl = "NEW-SDL-020";
  const std::string sums = HashBytes(new_bin) + "  dead_or_alive_4\n" +
                           HashBytes(new_rex) + "  librexapp.so\n" +
                           HashBytes(new_sdl) + "  libSDL3.so.0.2.0\n";

  // 1. A manifest entry that is a symlink in staging must be refused before any rename
  {
    const fs::path d = NewDir("linux_sym_manifest");
    const fs::path st = NewDir("linux_sym_manifest_st");
    Write(d / "dead_or_alive_4", "OLD-ELF");
    Write(d / "librexapp.so", "OLD-REX");
    Write(st / "dead_or_alive_4", new_bin);
    Write(st / "librexapp.so.real", new_rex);
    fs::create_symlink("librexapp.so.real", st / "librexapp.so", ec);
    Write(st / "libSDL3.so.0.2.0", new_sdl);
    const std::string err = up::VerifyAndSwap(d, st, sums, -1, ".old", up::Platform::kLinux);
    CHECK(!err.empty());
    CHECK(Holds(d / "dead_or_alive_4", "OLD-ELF"));
    CHECK(Holds(d / "librexapp.so", "OLD-REX"));
  }

  // 2. Valid intra-dir .so symlink swaps atomically; escaping/dangling symlinks are ignored; CleanUpAtStart cleans .old symlinks
  {
    const fs::path d = NewDir("linux_sym_ok");
    const fs::path st = NewDir("linux_sym_ok_st");
    Write(d / "dead_or_alive_4", "OLD-ELF");
    Write(d / "librexapp.so", "OLD-REX");
    Write(d / "libSDL3.so.0.1.0", "OLD-SDL-010");
    fs::create_symlink("libSDL3.so.0.1.0", d / "libSDL3.so.0", ec);
    Write(st / "dead_or_alive_4", new_bin);
    Write(st / "librexapp.so", new_rex);
    Write(st / "libSDL3.so.0.2.0", new_sdl);
    fs::create_symlink("libSDL3.so.0.2.0", st / "libSDL3.so.0", ec);
    fs::create_symlink("libSDL3.so.0", st / "libSDL3.so", ec);  // valid 2-hop intra-dir chain
    fs::create_symlink("/etc/passwd", st / "librex_escape.so", ec);
    fs::create_symlink("librex_escape.so", st / "libSDL3.so.2hop", ec);  // 2-hop escape must be rejected
    fs::create_symlink("librex_cycB.so", st / "librex_cycA.so", ec);     // cycle must be rejected
    fs::create_symlink("librex_cycA.so", st / "librex_cycB.so", ec);
    fs::create_symlink("dead_or_alive_4", st / "librex_to_bin.so", ec);  // symlink to binary must be rejected
    fs::create_symlink("libSDL3.so.missing", st / "libSDL3.so.9", ec);
    const std::string err = up::VerifyAndSwap(d, st, sums, -1, ".old", up::Platform::kLinux);
    CHECK_EQ(err, "");
    CHECK(Holds(d / "dead_or_alive_4", new_bin));
    CHECK(fs::is_symlink(fs::symlink_status(d / "libSDL3.so.0", ec)));
    CHECK_EQ(fs::read_symlink(d / "libSDL3.so.0", ec).string(), "libSDL3.so.0.2.0");
    CHECK(fs::is_symlink(fs::symlink_status(d / "libSDL3.so", ec)));
    CHECK_EQ(fs::read_symlink(d / "libSDL3.so", ec).string(), "libSDL3.so.0");
    CHECK(fs::is_symlink(fs::symlink_status(d / "libSDL3.so.0.old", ec)));
    CHECK_EQ(fs::read_symlink(d / "libSDL3.so.0.old", ec).string(), "libSDL3.so.0.1.0");
    CHECK(!fs::exists(fs::symlink_status(d / "librex_escape.so", ec)));
    CHECK(!fs::exists(fs::symlink_status(d / "libSDL3.so.2hop", ec)));
    CHECK(!fs::exists(fs::symlink_status(d / "librex_cycA.so", ec)));
    CHECK(!fs::exists(fs::symlink_status(d / "librex_cycB.so", ec)));
    CHECK(!fs::exists(fs::symlink_status(d / "librex_to_bin.so", ec)));
    CHECK(!fs::exists(fs::symlink_status(d / "libSDL3.so.9", ec)));
    struct stat sb{};
    CHECK(stat((d / "dead_or_alive_4").c_str(), &sb) == 0 && (sb.st_mode & 0100) != 0);
    // CleanUpAtStart removes both regular .old files and .old symlinks, without touching .dev
    Write(d / "dead_or_alive_4.dev", "KEEP-DEV");
    up::CleanUpAtStart(d, true);
    CHECK(!fs::exists(fs::symlink_status(d / "dead_or_alive_4.old", ec)));
    CHECK(!fs::exists(fs::symlink_status(d / "libSDL3.so.0.old", ec)));
    CHECK(Holds(d / "dead_or_alive_4.dev", "KEEP-DEV"));
    CHECK(Holds(d / "libSDL3.so.0.1.0", "OLD-SDL-010"));  // symlink target was never followed or deleted
  }

  // 3. Failure during symlink placement step rolls back both symlinks and all previously swapped regular files
  {
    const fs::path d = NewDir("linux_sym_rb");
    const fs::path st = NewDir("linux_sym_rb_st");
    Write(d / "dead_or_alive_4", "OLD-ELF");
    Write(d / "librexapp.so", "OLD-REX");
    Write(d / "libSDL3.so.0.1.0", "OLD-SDL-010");
    fs::create_symlink("libSDL3.so.0.1.0", d / "libSDL3.so.0", ec);
    Write(st / "dead_or_alive_4", new_bin);
    Write(st / "librexapp.so", new_rex);
    Write(st / "libSDL3.so.0.2.0", new_sdl);
    fs::create_symlink("libSDL3.so.0.2.0", st / "libSDL3.so.0", ec);
    // 3 regular files (steps 0..5), then 1 symlink: step 6 backs up libSDL3.so.0 -> .old, step 7 places new symlink
    const std::string err = up::VerifyAndSwap(d, st, sums, 7, ".old", up::Platform::kLinux);
    CHECK(!err.empty());
    CHECK(Holds(d / "dead_or_alive_4", "OLD-ELF"));
    CHECK(Holds(d / "librexapp.so", "OLD-REX"));
    CHECK(!fs::exists(fs::symlink_status(d / "dead_or_alive_4.old", ec)));
    CHECK(!fs::exists(fs::symlink_status(d / "libSDL3.so.0.old", ec)));
    CHECK(fs::is_symlink(fs::symlink_status(d / "libSDL3.so.0", ec)));
    CHECK_EQ(fs::read_symlink(d / "libSDL3.so.0", ec).string(), "libSDL3.so.0.1.0");
  }
#endif
}

static void TestLinuxRealTarAndCurl() {
#if !defined(_WIN32)
  std::error_code ec;
  // 1. Real LinuxExtractTar via GameEnv().extract_tar over a real .tar.gz built with system `tar`
  const fs::path pkg = NewDir("linux_real_tar_src");
  const std::string new_bin = "#!/bin/sh\necho new\n";
  const std::string new_rex = "REAL-REX-SO";
  const std::string new_sdl = "REAL-SDL-SO";
  const std::string inner_sums = HashBytes(new_bin) + "  dead_or_alive_4\n" +
                                 HashBytes(new_rex) + "  librexapp.so\n" +
                                 HashBytes(new_sdl) + "  libSDL3.so.0.2.0\n";
  Write(pkg / "dead_or_alive_4", new_bin);
  chmod((pkg / "dead_or_alive_4").c_str(), 0644);  // intentionally non-exec in archive to prove VerifyAndSwap sets 0755
  Write(pkg / "librexapp.so", new_rex);
  Write(pkg / "libSDL3.so.0.2.0", new_sdl);
  fs::create_symlink("libSDL3.so.0.2.0", pkg / "libSDL3.so.0", ec);
  Write(pkg / "SHA256SUMS.txt", inner_sums);

  const fs::path tar_path = NewDir("linux_real_tar_out") / "DOA4-alpha-v0.4.25-Linux-x64.tar.gz";
  const pid_t pid = fork();
  if (pid == 0) {
    const std::string tar_s = tar_path.string();
    const std::string pkg_s = pkg.string();
    const char* args[] = {"tar", "-czf", tar_s.c_str(), "-C", pkg_s.c_str(),
                          "dead_or_alive_4", "librexapp.so", "libSDL3.so.0.2.0", "libSDL3.so.0", "SHA256SUMS.txt",
                          nullptr};
    execvp("tar", const_cast<char* const*>(args));
    _exit(127);
  }
  int status = 0;
  while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {}
  CHECK(WIFEXITED(status) && WEXITSTATUS(status) == 0);

  std::string tar_bytes;
  CHECK(Read(tar_path, &tar_bytes));
  const std::string outer_sums = HashBytes(tar_bytes) + "  DOA4-alpha-v0.4.25-Linux-x64.tar.gz\n";
  const std::string json =
      R"([{"tag_name":"alpha-v0.4.25","draft":false,"assets":[)"
      R"({"name":"DOA4-alpha-v0.4.25-Linux-x64.tar.gz","browser_download_url":"https://github.com/o/r/releases/download/alpha-v0.4.25/DOA4-alpha-v0.4.25-Linux-x64.tar.gz"},)"
      R"({"name":"SHA256SUMS-linux.txt","browser_download_url":"https://github.com/o/r/releases/download/alpha-v0.4.25/SHA256SUMS-linux.txt"}]}])";

  FakeHttp h;
  h.bodies[kApi] = json;
  h.bodies["https://github.com/o/r/releases/download/alpha-v0.4.25/SHA256SUMS-linux.txt"] = outer_sums;
  h.bodies["https://github.com/o/r/releases/download/alpha-v0.4.25/DOA4-alpha-v0.4.25-Linux-x64.tar.gz"] = tar_bytes;

  up::ResetForTest();
  const fs::path game_dir = NewDir("linux:colon:game");
  Write(game_dir / "dead_or_alive_4", "OLD-ELF");
  Write(game_dir / "librexapp.so", "OLD-REX");
  up::Env env = MakeEnv(h, game_dir, "alpha-v0.4.24");
  env.channel = "alpha";
  env.platform = up::Platform::kLinux;
  env.extract_tar = up::GameEnv().extract_tar;
  CHECK(bool(env.extract_tar));
  const up::Result r = up::CheckAndUpdate(up::Request{}, env);
  CHECK(r.ok);
  CHECK(Holds(game_dir / "dead_or_alive_4", new_bin));
  CHECK(Holds(game_dir / "librexapp.so", new_rex));
  CHECK(Holds(game_dir / "libSDL3.so.0.2.0", new_sdl));
  CHECK(fs::is_symlink(fs::symlink_status(game_dir / "libSDL3.so.0", ec)));
  CHECK_EQ(fs::read_symlink(game_dir / "libSDL3.so.0", ec).string(), "libSDL3.so.0.2.0");
  struct stat sb{};
  CHECK(stat((game_dir / "dead_or_alive_4").c_str(), &sb) == 0 && (sb.st_mode & 0111) != 0);

  // 2. BuildLinuxCurlArgs enforces -q (first), --globoff, --suppress-connect-headers, stall timeout, and API header only on hop 0
  {
    const auto a0 = up::BuildLinuxCurlArgs("https://api.github.com/repos/o/r/releases", true, 0);
    CHECK(a0.size() >= 2 && a0[0] == "curl" && a0[1] == "-q");
    auto has = [](const std::vector<std::string>& v, const std::string& x) {
      return std::find(v.begin(), v.end(), x) != v.end();
    };
    CHECK(has(a0, "--globoff"));
    CHECK(has(a0, "--suppress-connect-headers"));
    CHECK(has(a0, "--speed-limit"));
    CHECK(has(a0, "--speed-time"));
    CHECK(!has(a0, "180"));
    CHECK(has(a0, "Accept: application/vnd.github+json"));
    const auto a1 = up::BuildLinuxCurlArgs("https://objects.githubusercontent.com/file", true, 1);
    CHECK(!has(a1, "Accept: application/vnd.github+json"));
  }

  // 3. Real LinuxHttpGet refuses non-HTTPS and non-GitHub hosts locally before spawning curl
  {
    const auto real_get = up::GameEnv().get;
    CHECK(bool(real_get));
    std::string err;
    CHECK(!real_get("http://github.com/o/r", false, [](const char*, size_t) { return true; }, &err));
    CHECK(!err.empty());
    err.clear();
    CHECK(!real_get("https://example.com/file", false, [](const char*, size_t) { return true; }, &err));
    CHECK(err.find("example.com") != std::string::npos);
  }
  up::ResetForTest();
#endif
}

static void TestWindowsArchiveFlow() {
  const std::string tag = "alpha-v0.4.25";
  const std::string zip_name = "DOA4-" + tag + "-Windows-x64.zip";
  const std::string json =
      "[" + Release(tag, {zip_name, up::kWindowsSumsName, "DOA4-" + tag + "-Linux-x64.tar.gz", up::kLinuxSumsName}) + "]";
  const std::string fake_zip = "FAKE-WIN-ZIP-0425";
  const std::string outer_sums = HashBytes(fake_zip) + "  " + zip_name + "\n";
  const std::string inner_sums = std::string(kShaAbc) + "  dead_or_alive_4.exe\n" +
                                 std::string(kShaAbc) + "  rexapp.dll\n" +
                                 std::string(kShaAbc) + "  TracyClient.dll\n";
  const std::string base = "https://github.com/o/r/releases/download/" + tag + "/";

  // 1. Corrupted zip is refused before extract_zip runs
  {
    up::ResetForTest();
    FakeHttp h;
    h.bodies[kApi] = json;
    h.bodies[base + up::kWindowsSumsName] = outer_sums;
    h.bodies[base + zip_name] = "CORRUPT";
    const fs::path d = GameDir("win_arch_corrupt");
    const auto d0 = Snapshot(d);
    bool extracted = false;
    up::Env env = MakeEnv(h, d, "alpha-v0.4.24");
    env.channel = "alpha";
    env.platform = up::Platform::kWindows;
    env.may_install = true;
    env.extract_zip = [&](const fs::path&, const fs::path&, std::string*) {
      extracted = true;
      return true;
    };
    const up::Result r = up::CheckAndUpdate(up::Request{}, env);
    CHECK(!r.ok && !extracted);
    ExpectUnchanged("corrupt windows archive", d, d0);
  }

  // 2. Valid archive downloads only 3 URLs (no loose DLLs), unpacks, swaps, refreshes SHA256SUMS.txt
  {
    up::ResetForTest();
    FakeHttp h;
    h.bodies[kApi] = json;
    h.bodies[base + up::kWindowsSumsName] = outer_sums;
    h.bodies[base + zip_name] = fake_zip;
    const fs::path d = GameDir("win_arch_ok");
    Write(d / "SHA256SUMS.txt", "stale\n");
    up::Env env = MakeEnv(h, d, "alpha-v0.4.24");
    env.channel = "alpha";
    env.platform = up::Platform::kWindows;
    env.may_install = true;
    env.extract_zip = [&](const fs::path&, const fs::path& dest, std::string*) {
      for (int i = 0; i < 3; ++i) Write(dest / kTestFiles[i], "abc");
      Write(dest / "SHA256SUMS.txt", inner_sums);
      return true;
    };
    const up::Result r = up::CheckAndUpdate(up::Request{}, env);
    CHECK(r.ok);
    CHECK_EQ(r.tag, tag);
    CHECK_EQ(r.message, up::UpdatedText(tag, false));
    CHECK(h.asked.size() == 3);
    for (int i = 0; i < 3; ++i) CHECK(Holds(d / kTestFiles[i], "abc"));
    for (int i = 0; i < 3; ++i) CHECK(Holds(WithSuffix(d, i, ".old"), kOld[i]));
    CHECK(Holds(d / "SHA256SUMS.txt", inner_sums));
    CHECK(!Exists(d / up::kStagingName));
    CHECK(up::RestartPending());
  }
  up::ResetForTest();
}

int main() {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  std::error_code ec;
  const auto stamp = std::chrono::system_clock::now().time_since_epoch().count();
  const fs::path temp = fs::temp_directory_path(ec);
  if (ec || temp.empty()) {  // never fall back to a relative root in the working directory
    std::printf("FAILED: no temp folder (%s); nothing was created\n", ec ? ec.message().c_str() : "an empty path");
    return 1;
  }
  g_root = temp / ("doa4_updater_refusal_" + std::to_string(stamp));
  fs::create_directories(g_root, ec);
  CHECK(!ec && Exists(g_root));
  TestValues();
  TestRefuseRelease();
  TestRefuseDev();
  TestRefuseThroughStart();
  TestControlThenLatch();
  TestCheckOnlyAllowed();
  TestCleanUp();
  TestLauncherRefusal();
  TestLauncherWiring();
  TestSha256Streaming();
  TestHttpParsing();
  TestLinuxChooseAndNames();
  TestLinuxUpdateFlow();
  TestWindowsArchiveFlow();
  TestLinuxSymlinkSwapAndRollback();
  TestLinuxRealTarAndCurl();
  fs::remove_all(g_root, ec);
  CHECK(!ec && !Exists(g_root));
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
