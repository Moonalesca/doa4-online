// Host test for src/doa4_doa2u_upscale_job.cpp: when the upscaling of the DOA2U stages starts, stops, goes on and is refused, and
// what it says. Built and run by run_doa2u_upscale_job_test.bat. The child, the download and the clock are fakes. The worker is a
// real thread, and its log is read with the real LogTail from a real file; the manifests, markers, packages and the state file are
// real files in a private temporary folder. No step depends on how fast a thread is: the fake child says how often the worker has
// looked at it, and a wait ends when what it waits for has happened, else after kLong with a FAIL.
// Last line: "PASSED: N checks, 0 failures" or "FAILED: N checks, M failures".

#define _CRT_SECURE_NO_WARNINGS  // getenv without the MSVC deprecation note

#include "../../src/doa4_doa2u_upscale_job.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <map>
#include <mutex>
#include <stdexcept>
#include <thread>
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <process.h>  // _spawnl
#else
#include <cerrno>
#include <signal.h>
#include <sys/resource.h>
#endif

#include "../../src/doa4_doa2u_import_runner.h"
#include "../../src/doa4_doa2u_stage_names.h"
#include "../../src/doa4_gamefiles.h"  // Sha1Hex
#include "../../src/doa4_utf8.h"

static int g_failures = 0, g_checks = 0;
static std::string g_row;
#define CHECK(cond)                                                                   \
  do {                                                                                \
    ++g_checks;                                                                       \
    if (!(cond)) {                                                                    \
      std::printf("FAIL [%s] line %d: %s\n", g_row.c_str(), __LINE__, #cond);         \
      std::fflush(stdout);                                                            \
      ++g_failures;                                                                   \
    }                                                                                 \
  } while (0)
static void CheckTextAt(int line, const std::string& actual, const std::string& expected) {
  ++g_checks;
  if (actual == expected) return;
  ++g_failures;
  std::printf("FAIL [%s] line %d:\n  actual   [%s]\n  expected [%s]\n", g_row.c_str(), line, actual.c_str(), expected.c_str());
  std::fflush(stdout);
}
#define CHECK_TEXT(actual, expected) CheckTextAt(__LINE__, (actual), (expected))

using namespace doa4::doa2u_upscale;
namespace imp = doa4::doa2u_import;
namespace pkg = doa4::doa2u_importer;
namespace fs = std::filesystem;
using State = UpscaleJob::State;
using Clock = std::chrono::steady_clock;
using std::chrono::milliseconds;
using Lines = std::vector<std::string>;

// D2U_WAIT_MS: a shorter wait for a run that is known to fail (a stub, a mutant).
static const milliseconds kLong = [] {
  const char* ms = std::getenv("D2U_WAIT_MS");
  return milliseconds(ms ? std::atoi(ms) : 10000);
}();
template <typename Fn>
static bool Until(Fn&& fn) {
  const auto end = Clock::now() + kLong;
  while (!fn()) {
    if (Clock::now() > end) return false;
    std::this_thread::sleep_for(milliseconds(1));
  }
  return true;
}
static bool Has(const std::string& text, std::string_view part) { return text.find(part) != std::string::npos; }
static bool AnyHas(const Lines& lines, std::string_view part) {
  return std::any_of(lines.begin(), lines.end(), [&](const std::string& l) { return Has(l, part); });
}

static const fs::path& TempRoot() {
  static const fs::path root =
      fs::temp_directory_path() / ("d2u_upscale_job_" + std::to_string(Clock::now().time_since_epoch().count()));
  return root;
}
static fs::path Fresh() {
  static int n = 0;
  const fs::path p = TempRoot() / std::to_string(++n);
  fs::create_directories(p);
  return p;
}
static void WriteFile(const fs::path& path, const std::string& bytes) {
  std::error_code ec;
  fs::create_directories(path.parent_path(), ec);
  std::ofstream(path, std::ios::binary) << bytes;
}
static std::string ReadText(const fs::path& path) {
  std::ifstream in(path, std::ios::binary);
  return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

// ---- The fake child ----------------------------------------------------------------------------------------------------
// Contract (doa2u_import::Job over ChildJob): running() is about the child itself, gone() about all that it started; Kill() asks
// for the end of both, which can take a while; exit_code() is kKilledExitCode after a kill. The test writes the log.
struct Child {
  std::atomic<bool> running{true}, tree{true}, destroyed{false};
  std::atomic<int> kills{0}, looks{0}, exit{0};
  bool stubborn = false;  // a kill does nothing until End
  imp::JobRequest request;
  fs::path log;
  void End(int code) {  // who sees that it does not run sees that nothing of it does
    exit = code;
    tree = false;
    running = false;
  }
  // Appends to the log and waits until the worker has read it.
  void Say(const std::string& text) {
    std::ofstream(log, std::ios::binary | std::ios::app) << text;
    const int before = looks;
    CHECK(Until([&] { return looks >= before + 3; }));
  }
};
struct FakeJob : imp::Job {
  std::shared_ptr<Child> child;
  ~FakeJob() override { child->destroyed = true; }
  bool running() const override { return child->running; }
  bool gone() const override {
    ++child->looks;
    return !child->tree;
  }
  int exit_code() const override { return child->running ? -1 : child->exit.load(); }
  void Kill() override {
    ++child->kills;
    if (!child->stubborn && child->tree) child->End(int(imp::kKilledExitCode));
  }
  fs::path log_path() const override { return child->log; }
};

static const std::string kIdA(64, 'a'), kIdB(64, 'b');
static pkg::Pin MakePin(const std::string& id, uint64_t zip, uint64_t unpacked) {
  pkg::Pin pin;
  pin.name = "file-" + id.substr(0, 12) + ".zip";
  pin.content_id = id;
  pin.zip_bytes = zip;
  pin.unpacked_bytes = unpacked;
  return pin;
}
static void PutPackage(const pkg::Package& package, const fs::path& exe, const std::string& id) {
  WriteFile(pkg::RequiredFile(package, exe), "MZ");
  WriteFile(exe / std::string(package.folder) / std::string(package.marker), "{\"content_id\": \"" + id + "\", \"library_version\": 1}\n");
}

// A set of stages; the names in `upscaled` have upscaled textures too. Only its manifest is a file: the job reads no other.
static const Lines kAllStages = {"frozen_peaks", "new_zack_island", "aquarium"};
static std::string PutSet(const fs::path& folder, const Lines& upscaled = {}, int version = 1, const Lines& stages = kAllStages) {
  std::string text = "version 1\nstages_version " + std::to_string(version) + "\n";
  for (const std::string& stage : stages) {
    text += "stage " + stage + " " + std::to_string(version) + " " + std::string(64, 'c') + "\n";
    for (const std::string_view file : {doa4::doa2u_stages::kTextures, doa4::doa2u_stages::kUpscaledTextures, doa4::doa2u_stages::kData,
                                        doa4::doa2u_stages::kMotion}) {
      if (file == doa4::doa2u_stages::kUpscaledTextures && std::find(upscaled.begin(), upscaled.end(), stage) == upscaled.end()) continue;
      text += "file " + stage + "." + std::string(file) + " 3 " + std::string(40, 'd') + "\n";
    }
  }
  WriteFile(folder / "manifest.txt", text);
  return text;
}
static void PutWaitingSet(const fs::path& ud, const Lines& upscaled, int version = 1) {
  const std::string text = PutSet(ud / "stages_work" / "doa2u.new", upscaled, version);
  WriteFile(ud / "stages_work" / "doa2u.ready", doa4::gamefiles::Sha1Hex(text.data(), text.size()) + "\n");
}

// ---- The world around one job --------------------------------------------------------------------------------------------
static constexpr uint64_t kMB = uint64_t(1) << 20;
struct World {
  fs::path root = Fresh(), exe = root / "exe", ud = root / "user data", game = root / "game";
  UpscaleSetup setup;
  std::unique_ptr<UpscaleJob> job;
  double now = 1000.0;
  Lines logs;  // UI thread
  std::thread::id ui = std::this_thread::get_id();
  bool wrong_thread = false, overlap = false;
  int reads = 0;  // of the installed set
  bool unread = false;  // another program holds it
  uint64_t free = 1000 * kMB;
  bool free_known = true;
  std::function<void()> on_free;
  std::vector<fs::path> free_paths;
  std::string stamp = "20261227-101112";
  milliseconds stop_bound{5000}, stuck_after{60000};
  int poll_ms = 1;
  // the worker's
  std::mutex m;
  std::vector<std::shared_ptr<Child>> children;
  bool closing = false, stubborn = false, start_null = false, start_throw = false;
  Lines gets;  // the folder of each package asked for
  std::map<std::string, pkg::GetResult> get_results;  // by folder; none: it works
  bool get_waits = false, get_throws = false, get_deaf = false;  // deaf: it does not look at `cancelled`
  std::string get_waits_for;  // the folder of the package that waits; "": each
  std::atomic<bool> get_go{false};
  std::atomic<int> get_cancels{0}, get_running{0};
  std::vector<pkg::GetProgress> get_says;
  std::thread thread;
  std::atomic<bool> worker_ended{true};
  bool no_thread = false;

  explicit World(bool files = true, std::string adapter = "Chip A 31.0.1") {
    setup.exe_folder = exe;
    setup.user_data = ud;
    setup.game_root = game;
    setup.adapter = std::move(adapter);
    if (!files) return;
    PutPackage(pkg::kImporterPackage, exe, kIdA);
    PutPackage(pkg::kUpscalerPackage, exe, kIdB);
    PutSet(ud / "stages" / "doa2u");
    PutSources();
  }
  ~World() {
    {
      std::lock_guard<std::mutex> lock(m);
      closing = true;
      for (const auto& c : children) c->End(1);
    }
    get_go = true;
    job.reset();
    if (thread.joinable()) thread.join();
    CHECK(!wrong_thread);
    CHECK(!overlap);
  }
  void PutSources() { WriteFile(ud / "stages_work" / "sources" / "sources.txt", "x"); }
  void Pins() {
    setup.importer_pin = MakePin(kIdA, 183 * kMB, 400 * kMB);
    setup.upscaler_pin = MakePin(kIdB, 32 * kMB, 38 * kMB);
  }

  UpscaleEffects Effects() {
    UpscaleEffects fx;
    fx.poll_ms = poll_ms;
    fx.stop_bound = stop_bound;
    fx.stuck_after = stuck_after;
    fx.start_job = [this](const imp::JobRequest& request, std::string* error) -> std::unique_ptr<imp::Job> {
      std::lock_guard<std::mutex> lock(m);
      auto child = std::make_shared<Child>();
      child->request = request;
      child->stubborn = stubborn;
      child->log = request.log;  // a name that is taken gives another, as ChildJob's
      if (fs::exists(child->log)) child->log.replace_filename("again-" + std::to_string(children.size()) + ".log");
      std::ofstream(child->log, std::ios::binary);
      children.push_back(child);
      if (closing) child->End(1);
      if (start_throw) throw std::runtime_error("bad path text");
      if (start_null) {
        *error = "CreateProcessW failed (5)";
        return nullptr;
      }
      auto fake = std::make_unique<FakeJob>();
      fake->child = child;
      return fake;
    };
    // Contract (GetPackage): one request; asks cancelled() again and again; kOk only with the package in its place.
    fx.get_package = [this](const pkg::Package& package, const fs::path& folder, const pkg::Pin& pin, const std::function<bool()>& cancelled,
                            const std::function<void(const pkg::GetProgress&)>& progress) {
      {
        std::lock_guard<std::mutex> lock(m);
        gets.emplace_back(package.folder);
      }
      for (const pkg::GetProgress& p : get_says) progress(p);
      ++get_running;
      if (get_throws) throw std::runtime_error("boom");
      pkg::GetResult out;
      while (get_waits && !get_go && (get_waits_for.empty() || get_waits_for == package.folder)) {
        if (!get_deaf && cancelled()) {
          ++get_cancels;
          out.outcome = pkg::GetResult::Outcome::kCancelled;
          return out;
        }
        std::this_thread::sleep_for(milliseconds(1));
      }
      if (const auto it = get_results.find(std::string(package.folder)); it != get_results.end()) return it->second;
      PutPackage(package, folder, pin.content_id);
      out.outcome = pkg::GetResult::Outcome::kOk;
      out.downloaded = true;
      return out;
    };
    if (!no_thread) {
      fx.run_async = [this](std::function<void()> work) {
        if (!worker_ended) {  // never two at once; joining it here could last for ever
          overlap = true;
          CHECK(!overlap);
          return;
        }
        if (thread.joinable()) thread.join();
        worker_ended = false;
        thread = std::thread([this, work = std::move(work)] {
          work();
          worker_ended = true;
        });
      };
    }
    fx.free_bytes = [this](const fs::path& path) -> std::optional<uint64_t> {
      free_paths.push_back(path);
      if (on_free) on_free();
      return free_known ? std::optional(free) : std::nullopt;
    };
    fx.newest_set = [this] {
      ++reads;
      return unread ? NewestSet{.unread = true} : ReadNewestSet(ud);
    };
    fx.stamp = [this] { return stamp; };
    fx.log = [this](const std::string& line) {
      if (std::this_thread::get_id() != ui) wrong_thread = true;
      logs.push_back(line);
    };
    return fx;
  }
  // A new start of the game on the same files.
  UpscaleJob& Start() {
    job.reset();
    WorkerEnds();  // the job asks for it when it goes
    for (const auto& c : children) c->End(1);
    if (thread.joinable()) thread.join();
    job = std::make_unique<UpscaleJob>(setup, Effects());
    job->Want(true);
    return *job;
  }
  void Tick(double later = 0.0, const UpscaleGate& gate = {}) {
    now += later;
    job->Tick(now, gate);
  }
  size_t Children() {
    std::lock_guard<std::mutex> lock(m);
    return children.size();
  }
  size_t Gets() {
    std::lock_guard<std::mutex> lock(m);
    return gets.size();
  }
  // The gate opens and stays open for 10 s; a child is there.
  std::shared_ptr<Child> Run() {
    const size_t before = Children();
    Tick();
    Tick(10.0);
    CHECK(Until([&] { return Children() > before; }));
    if (Children() <= before) {  // so that a missing child gives a FAIL and no crash
      auto none = std::make_shared<Child>();
      none->log = root / "none.log";
      return none;
    }
    std::shared_ptr<Child> child;
    {
      std::lock_guard<std::mutex> lock(m);
      child = children.back();
    }
    if (!start_null && !start_throw) CHECK(Until([&] { return child->looks >= 1; }));  // the worker has it in its hands
    return child;
  }
  std::shared_ptr<Child> Last() {
    std::lock_guard<std::mutex> lock(m);
    if (children.empty()) children.push_back(std::make_shared<Child>());
    return children.back();
  }
  void WorkerEnds() {
    CHECK(Until([&] { return worker_ended.load(); }));
  }
  // The child says this, ends with this code, and the job hears of it.
  void Finish(const std::shared_ptr<Child>& child, const std::string& text, int code) {
    std::ofstream(child->log, std::ios::binary | std::ios::app) << text;
    child->End(code);
    WorkerEnds();
    Tick();
  }
  // Nothing starts, however long the gate is open.
  bool Quiet(double seconds = 100000.0) {
    const size_t c = Children(), g = Gets();
    for (int i = 0; i < 20; ++i) {
      Tick(seconds / 20);
      std::this_thread::sleep_for(milliseconds(1));
    }
    return Children() == c && Gets() == g && worker_ended;
  }
  fs::path StateFile() const { return ud / "stages_work" / "upscale_state.txt"; }
};

static const std::string kOriginals = " Stages without upscaled textures keep the original ones.";
static const std::string kWaitingLine = "Upscaling the DOA2U stages: waiting. It goes on by itself while you are in the menus.";
static const std::string kStartingLine = "Upscaling the DOA2U stages: starting";
static const std::string kReadyLine = "The upscaled textures of the DOA2U stages are ready. Restart the game to use them.";
static const std::string kDoneLine = "The DOA2U stages have upscaled textures.";
static const std::string kNothingLine = "There is nothing more to upscale for the DOA2U stages.";
static const std::string kChipLine = "Upscaling does not work on this graphics chip." + kOriginals;
static const std::string kPcLine = "Upscaling does not work on this PC. The game's log says more.";
static const std::string kErrorLine = "Upscaling the DOA2U stages stopped with an error." + kOriginals + " The game's log says more.";
static const std::string kImportLine = "Upscaling needs the DOA2U stages to be imported from the disc again." + kOriginals;

// ---- When it starts --------------------------------------------------------------------------------------------------------
static void TestOpenGate() {
  g_row = "open_gate";
  {
    World w;
    w.Start();
    CHECK(w.job->state() == State::kOff);
    w.Tick();
    CHECK(w.job->state() == State::kWaiting);
    CHECK_TEXT(w.job->Line(), kWaitingLine);
    w.now = 1009.9;
    w.Tick();
    CHECK(w.job->state() == State::kWaiting && w.worker_ended && w.Children() == 0);
    w.now = 1010.0;
    w.Tick();
    CHECK(w.job->state() == State::kRunning);
    CHECK_TEXT(w.job->Line(), kStartingLine);
    CHECK(Until([&] { return w.Children() == 1; }));
  }
  g_row = "gap_in_the_gate";
  {
    World w;
    w.Start();
    w.Tick();
    w.Tick(9.0);
    w.Tick(0.1, {.fight = true});
    w.Tick(0.1);  // 1009.2: open again
    w.Tick(9.9);
    CHECK(w.job->state() == State::kWaiting && w.worker_ended);
    w.Tick(0.2);
    CHECK(w.job->state() == State::kRunning);
  }
  g_row = "request";
  {
    World w;
    w.Start();
    const auto child = w.Run();
    const imp::JobRequest& r = child->request;
    CHECK(r.exe == imp::PythonExe(w.exe) && r.cwd == w.exe / "doa2u" / "importer" && r.low_priority);
    CHECK(r.log == w.ud / "stages_work" / "doa2u-upscale-20261227-101112.log");
    const std::vector<std::wstring> expected = {L"-X", L"utf8", L"-E", L"-s", L"-B", L"-m", L"doa2u_importer", L"upscale",
                                                L"--user-data", w.ud.wstring(), L"--game", w.game.wstring(), L"--tool",
                                                pkg::RequiredFile(pkg::kUpscalerPackage, w.exe).wstring(), L"--from-game", L"--progress"};
    CHECK(r.args == expected);
    CHECK(w.Gets() == 0 && w.free_paths.empty());  // a self-built game downloads nothing
    w.Tick();
    CHECK(AnyHas(w.logs, "doa2u-upscale-20261227-101112.log"));
  }
}

struct Closed {
  const char* name;
  UpscaleGate gate;
};
static const Closed kEnding[] = {{"fight", {.fight = true}}, {"online", {.online = true}}, {"importing", {.importing = true}}};

static void TestClosedGate() {
  for (const Closed& closed : kEnding) {
    g_row = std::string("closed_before_") + closed.name;
    {
      World w;
      w.Start();
      for (int i = 0; i < 5; ++i) w.Tick(10.0, closed.gate);
      CHECK(w.Children() == 0 && w.worker_ended && w.job->state() != State::kRunning);
      w.Tick();
      w.Tick(9.9);
      CHECK(w.job->state() == State::kWaiting && w.worker_ended);
      w.Tick(0.2);
      CHECK(w.job->state() == State::kRunning);
    }
    g_row = std::string("closed_running_") + closed.name;
    {
      World w;
      w.Start();
      const auto child = w.Run();
      child->Say("@phase pictures\n@progress 3 221\n");
      CHECK(child->kills == 0);
      w.Tick(1.0, closed.gate);
      CHECK(child->kills >= 1);  // in that very tick
      CHECK(w.job->state() == State::kWaiting);
      CHECK_TEXT(w.job->Line(), kWaitingLine);
      w.WorkerEnds();
      w.Tick(1.0, closed.gate);
      w.Tick(50.0, closed.gate);
      CHECK(w.Children() == 1);
      w.stamp = "20261227-111111";
      w.Tick(1.0);
      w.Tick(9.9);
      CHECK(w.Children() == 1 && w.job->state() == State::kWaiting);
      w.Tick(0.2);
      CHECK(Until([&] { return w.Children() == 2; }));
      CHECK(w.job->state() == State::kRunning && !fs::exists(w.StateFile()));
    }
  }
  g_row = "other_copy_before";  // it only keeps a start back
  {
    World w;
    w.Start();
    for (int i = 0; i < 5; ++i) w.Tick(10.0, {.other_copy = true});
    CHECK(w.Children() == 0 && w.worker_ended && w.job->state() == State::kWaiting);
    w.Tick();
    w.Tick(9.9);
    CHECK(w.worker_ended);
    w.Tick(0.2);
    CHECK(w.job->state() == State::kRunning);
  }
  g_row = "other_copy_is_our_child";  // our child holds the lock that other_copy looks at
  {
    World w;
    w.Start();
    const auto child = w.Run();
    for (int i = 0; i < 50; ++i) w.Tick(5.0, {.other_copy = true});
    child->Say("@progress 5 221\n");
    w.Tick(5.0, {.other_copy = true});
    CHECK(child->kills == 0 && w.Children() == 1 && w.job->state() == State::kRunning);
    // a fight still ends it
    w.Tick(5.0, {.fight = true, .other_copy = true});
    CHECK(child->kills >= 1);
  }
}

static void TestSlowEnd() {
  g_row = "slow_end";
  {
    World w;
    w.stubborn = true;
    w.Start();
    const auto child = w.Run();
    const auto start = Clock::now();
    w.Tick(1.0, {.fight = true});
    CHECK(child->kills >= 1);
    for (int i = 0; i < 30; ++i) w.Tick(5.0);  // the gate is open again for minutes
    CHECK(Clock::now() - start < std::chrono::seconds(3));  // no wait in Tick: the child does not end by itself
    CHECK(w.Children() == 1 && w.job->state() == State::kWaiting);
    child->running = false;  // the importer has ended, the program it started has not
    const int looks = child->looks;
    CHECK(Until([&] { return child->looks >= looks + 3; }));
    for (int i = 0; i < 30; ++i) w.Tick(5.0);
    CHECK(w.Children() == 1 && !w.worker_ended && !child->destroyed);
    w.stubborn = false;
    child->End(int(imp::kKilledExitCode));
    w.WorkerEnds();
    CHECK(child->destroyed);
    w.Tick(1.0);  // the gate has been open for long
    CHECK(Until([&] { return w.Children() == 2; }));
  }
  g_row = "left_over_program";  // the importer ends by itself and leaves the program behind: that is ended too
  {
    World w;
    w.Start();
    const auto child = w.Run();
    child->exit = 3;
    child->running = false;
    CHECK(Until([&] { return child->kills >= 1; }));
    w.WorkerEnds();
    w.Tick();
    CHECK(w.job->state() == State::kRefused);
  }
}

// ---- When it is due -----------------------------------------------------------------------------------------------------------
static void TestDue() {
  g_row = "nothing_installed";  // the default setting, no import ever
  {
    World w(false);
    w.Pins();
    w.Start();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kOff && w.Gets() == 0 && w.free_paths.empty() && !fs::exists(w.ud) && !fs::exists(w.exe));
    CHECK_TEXT(w.job->Line(), "");
    CHECK(w.reads == 1);
  }
  g_row = "no_sources";
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe);
    fs::remove_all(w.ud / "stages_work");
    w.Start();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kOff && w.Gets() == 0);
    CHECK_TEXT(w.job->Line(), "");
  }
  g_row = "all_upscaled";
  {
    World w;
    PutSet(w.ud / "stages" / "doa2u", kAllStages);
    w.Start();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kDone);
    CHECK_TEXT(w.job->Line(), kDoneLine);
    CHECK(w.reads == 1);
  }
  g_row = "one_not_upscaled";
  for (const std::string& stage : kAllStages) {
    World w;
    Lines others = kAllStages;
    std::erase(others, stage);
    PutSet(w.ud / "stages" / "doa2u", others);
    w.Start();
    w.Tick();
    CHECK(w.job->state() == State::kWaiting);
  }
  g_row = "waiting_set_counts";  // the newest one decides, either way
  {
    World w;
    PutWaitingSet(w.ud, kAllStages);
    w.Start();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kDone);
    CHECK_TEXT(w.job->Line(), kReadyLine);
    World v;
    PutSet(v.ud / "stages" / "doa2u", kAllStages);
    PutWaitingSet(v.ud, {});
    v.Start();
    v.Tick();
    CHECK(v.job->state() == State::kWaiting);
  }
  g_row = "bad_manifest";
  for (const char* text : {"", "version 9\n", "nothing\n"}) {
    World w;
    WriteFile(w.ud / "stages" / "doa2u" / "manifest.txt", text);
    w.Start();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kOff);
  }
  g_row = "reads_only_when_needed";
  {
    World w;
    w.Start();
    for (int i = 0; i < 100; ++i) w.Tick(0.05);
    CHECK(w.reads == 1);
    const auto child = w.Run();
    for (int i = 0; i < 100; ++i) w.Tick(0.05);
    CHECK(w.reads == 1);
    w.Finish(child, "@result current -\n", 0);
    CHECK(w.reads == 2);
    for (int i = 0; i < 100; ++i) w.Tick(0.05);
    CHECK(w.reads == 2);
    w.job->Want(true);  // no change
    w.Tick();
    CHECK(w.reads == 2);
    w.Tick(1.0, {.importing = true});
    w.job->TryAgain();
    w.Tick(1.0, {.importing = true});
    CHECK(w.reads == 2);  // the files are the import's
    w.Tick(1.0);
    CHECK(w.reads == 3);
    w.job->TryAgain();
    w.Tick();
    CHECK(w.reads == 4);
  }
  g_row = "read_newest_set";
  {
    World w;
    const NewestSet a = ReadNewestSet(w.ud);
    CHECK(a.readable && !a.waits && !a.upscaled && a.sources && !a.id.empty());
    PutWaitingSet(w.ud, kAllStages);
    const NewestSet b = ReadNewestSet(w.ud);
    CHECK(b.readable && b.waits && b.upscaled && b.sources && !b.id.empty() && b.id != a.id);
    fs::rename(w.ud / "stages_work" / "doa2u.new", w.ud / "stages_work" / "doa2u.finished");
    fs::rename(w.ud / "stages_work" / "doa2u.ready", w.ud / "stages_work" / "doa2u.finished.ready");
    CHECK(ReadNewestSet(w.ud).id == b.id);  // set aside, still the same
    fs::remove_all(w.ud / "stages_work");
    PutSet(w.ud / "stages" / "doa2u", {}, 2);
    const NewestSet c = ReadNewestSet(w.ud);
    CHECK(c.readable && !c.waits && !c.sources && c.id != a.id);
    const NewestSet none = ReadNewestSet(w.root / "none");
    CHECK(!none.readable && !none.sources && !none.upscaled && none.id.empty());
  }
}

static void TestWant() {
  g_row = "not_wanted";
  {
    World w;
    w.Start();
    w.job->Want(false);
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kOff && w.reads == 0);
    CHECK_TEXT(w.job->Line(), "");
    w.job->Want(true);
    w.Tick();
    CHECK(w.job->state() == State::kRunning);  // the gate has been open all the time
  }
  g_row = "want_off_while_running";
  {
    World w;
    w.Start();
    const auto child = w.Run();
    w.job->Want(false);
    CHECK(child->kills >= 1 && w.job->state() == State::kOff);
    w.WorkerEnds();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kOff && w.Children() == 1);
  }
  g_row = "want_off_and_on";
  {
    World w;
    w.stubborn = true;
    w.Start();
    const auto child = w.Run();
    w.job->Want(false);
    w.job->Want(true);
    CHECK(child->kills >= 1 && w.job->state() == State::kWaiting);
    for (int i = 0; i < 20; ++i) w.Tick(5.0);
    CHECK(w.Children() == 1);  // the old one is not gone
    child->End(int(imp::kKilledExitCode));
    w.WorkerEnds();
    w.Tick();
    CHECK(Until([&] { return w.Children() == 2; }));
    CHECK(w.job->state() == State::kRunning);
  }
  g_row = "want_keeps_a_refusal";  // no way to start again and again with the setting
  {
    World w;
    w.Start();
    w.Finish(w.Run(), "KeyError: 3\n", 1);
    w.job->Want(false);
    CHECK(w.job->state() == State::kOff);
    w.job->Want(true);
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kRefused);
  }
  g_row = "stop";
  {
    World w;
    w.Start();
    const auto child = w.Run();
    CHECK(!w.job->try_again_offered());
    w.job->Stop();
    CHECK(child->kills >= 1 && w.job->state() == State::kOff && w.job->try_again_offered());
    CHECK_TEXT(w.job->Line(), "Upscaling the DOA2U stages is stopped." + kOriginals);
    w.WorkerEnds();
    CHECK(w.Quiet());
    w.job->Want(false);
    w.job->Want(true);
    CHECK(w.Quiet());
    CHECK(w.Children() == 1 && w.job->state() == State::kOff);
    w.job->TryAgain();
    w.Tick();
    CHECK(Until([&] { return w.Children() == 2; }));
    w.Start();  // a new start of the game
    w.Tick();
    CHECK(w.job->state() == State::kWaiting);
  }
  g_row = "stop_before_the_worker_begins";  // nothing to download: only the look before the child can see it
  {
    World w;
    auto fx = w.Effects();
    const auto real = fx.run_async;
    std::function<void()> held;
    fx.run_async = [&held](std::function<void()> work) { held = std::move(work); };
    w.job = std::make_unique<UpscaleJob>(w.setup, std::move(fx));
    w.job->Want(true);
    w.Tick();
    w.Tick(10.0);
    CHECK(held && w.job->state() == State::kRunning);
    w.job->Stop();
    if (held) real(std::move(held));
    w.WorkerEnds();
    w.Tick();
    CHECK(w.Children() == 0 && w.Gets() == 0);
    CHECK(w.job->state() == State::kOff && w.job->try_again_offered());
  }
  g_row = "stop_without_work";
  {
    World w;
    PutSet(w.ud / "stages" / "doa2u", kAllStages);
    w.Start();
    w.Tick();
    w.job->Stop();
    CHECK(w.job->state() == State::kDone && !w.job->try_again_offered());
  }
  g_row = "stop_while_waiting";
  {
    World w;
    w.Start();
    w.Tick();
    w.job->Stop();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kOff && w.Children() == 0);
  }
}

// ---- The real child behind the job ------------------------------------------------------------------------------------------------
static fs::path g_self;
static void TestRealChild() {
  g_row = "real_child";
  const fs::path dir = Fresh();
  imp::JobRequest request;
#if defined(_WIN32)
  request.exe = g_self;  // the programs of Windows have Control Flow Guard, which StartChildJob refuses
  request.args = {L"starter"};
#else
  request.exe = "/bin/sh";
  request.args = {L"-c", L"nice; sleep 30 & echo $!; wait"};
#endif
  request.cwd = dir;
  request.log = dir / "child.log";
  request.low_priority = true;
  std::string error;
  const std::unique_ptr<imp::Job> job = imp::StartChildJob(request, &error);
  CHECK(job != nullptr);
  if (!job) return;
#if defined(_WIN32)
  CHECK(Until([&] { return !job->running(); }));
  imp::LogTail tail(job->log_path());
  CHECK(tail.ReadNewLines() == Lines{"low"});
#else
  imp::LogTail tail(job->log_path());
  Lines said;
  CHECK(Until([&] {
    for (const std::string& line : tail.ReadNewLines()) said.push_back(line);
    return said.size() >= 2;
  }));
  CHECK(said.size() == 2 && said[0] == std::to_string(std::min(19, ::getpriority(PRIO_PROCESS, 0) + 10)));
  const pid_t sleeper = said.size() == 2 ? std::atoi(said[1].c_str()) : 0;
  CHECK(sleeper > 0 && ::kill(sleeper, 0) == 0);
#endif
  CHECK(!job->gone());
  job->Kill();
  CHECK(Until([&] { return job->gone() && !job->running(); }));
#if !defined(_WIN32)
  CHECK(sleeper > 0 && Until([&] { return ::kill(sleeper, 0) != 0 && errno == ESRCH; }));  // who adopted it buries it
#endif
}

// ---- What the child's end means ------------------------------------------------------------------------------------------------
static void TestEnds() {
  struct Row {
    const char* name;
    std::string says;
    State state;
    std::string line;
    bool saved, again;  // TryAgain gives a new child
    int exit = 1;
  };
  const std::string ready = "@result ready -\n", failed = "@result failed -\n";
  const Row rows[] = {
      {"ready", ready, State::kDone, kReadyLine, false, false, 0},
      {"current", "@result current -\n", State::kDone, kNothingLine, false, false, 0},
      {"no_gpu", "@refused no-gpu invalid gpu device\n" + failed, State::kRefused, kChipLine, true, true},
      {"upscaler_failed", "@refused upscaler-failed it does not work\n" + failed, State::kRefused, kPcLine, true, true},
      {"too_many_bad", "@progress 221 221\n@refused too-many-bad 40 of 221\n" + failed, State::kRefused, kChipLine, true, true},
      {"no_space", "@refused no-space the upscaled pictures need 412 MB, 3 MB are free\n" + failed, State::kRefused,
       "Upscaling the DOA2U stages needs 412 MB of free space." + kOriginals, false, true},
      {"no_space_without_a_number", "@refused no-space the disk is full\n" + failed, State::kRefused,
       "There is not enough free space to upscale the DOA2U stages." + kOriginals, false, true},
      {"missing_file", "@refused missing-file no DOA2U files were kept\n" + failed, State::kRefused, kImportLine, false, false},
      {"game_files", "@refused game-files stg.afs\n" + failed, State::kRefused, kImportLine, false, false},
      {"no_lock", "@refused no-lock this file cannot be locked (No locks available), so a second import could not be kept out\n" + failed,
       State::kRefused, "The DOA2U stages cannot be upscaled: their folder cannot be locked. Its drive may have no file locks." +
       kOriginals + " The game's log says more.", false, true},
      {"failed", "@refused failed /ud/x is odd\n" + failed, State::kRefused, kErrorLine, false, true},
      {"other_code", "@refused some-new-code text\n" + failed, State::kRefused, kErrorLine, false, true},
      {"todays_word", "@progress 221 221\n@result pictures -\n", State::kRefused, kErrorLine, false, true, 0},
      {"no_result", "@progress 221 221\n", State::kRefused, kErrorLine, false, true, 0},
      {"crash", "Traceback\nKeyError: 3\n", State::kRefused, kErrorLine, false, true},
      {"ready_but_exit_1", ready, State::kRefused, kErrorLine, false, true},
      {"current_but_exit_3", "@result current -\n", State::kRefused, kErrorLine, false, true, 3},
      {"ready_then_failed", ready + failed, State::kRefused, kErrorLine, false, true, 0},
      {"torn_ready", "@result ready", State::kRefused, kErrorLine, false, true, 0},
      {"ready_like", "@result readyish -\n", State::kRefused, kErrorLine, false, true, 0},
  };
  for (const Row& row : rows) {
    g_row = std::string("end_") + row.name;
    World w;
    w.Start();
    const auto child = w.Run();
    if (row.says == ready && row.exit == 0) PutWaitingSet(w.ud, {"aquarium"});  // two stages stay without
    w.Finish(child, row.says, row.exit);
    CHECK(w.job->state() == row.state);
    CHECK_TEXT(w.job->Line(), row.line);
    CHECK(fs::exists(w.StateFile()) == row.saved);
    CHECK(child->kills == 0);
    CHECK(w.job->try_again_offered() == row.again);
    CHECK(w.Quiet());  // never by itself
    CHECK(w.job->state() == row.state);
    if (row.state == State::kRefused) CHECK(AnyHas(w.logs, "doa2u-upscale-20261227-101112.log"));
    w.job->TryAgain();
    w.Tick();
    CHECK(Until([&] { return w.Children() == (row.again ? 2u : 1u); }));
    CHECK(w.job->state() == (row.again ? State::kRunning : row.state));
    CHECK(!fs::exists(w.StateFile()));
    // a new start of the game: a refusal that is not saved is forgotten
    if (!row.again && row.state == State::kDone) continue;
    if (row.again) continue;
    w.Start();
    w.Tick();
    CHECK(w.job->state() == State::kWaiting);
  }
  g_row = "end_failed_and_restart";
  {
    World w;
    w.Start();
    w.Finish(w.Run(), "KeyError: 3\n", 1);
    w.Start();
    w.Run();
    CHECK(w.job->state() == State::kRunning && w.Children() == 2);
  }
  g_row = "end_locked";
  {
    World w;
    w.Start();
    w.Finish(w.Run(), "@refused locked another DOA2U import is running\n@result failed -\n", 1);
    CHECK(w.job->state() == State::kWaiting && !fs::exists(w.StateFile()));
    CHECK_TEXT(w.job->Line(), kWaitingLine);
    w.Tick(299.0);
    CHECK(w.worker_ended && w.Children() == 1);
    w.Tick(1.5);
    CHECK(Until([&] { return w.Children() == 2; }));
    // and with the gate closed in between, 10 s more
    w.Finish(w.Last(), "@refused locked x\n@result failed -\n", 1);
    w.Tick(299.0, {.fight = true});
    w.Tick(2.0);
    w.Tick(9.0);
    CHECK(w.worker_ended && w.Children() == 2);
    w.Tick(1.5);
    CHECK(Until([&] { return w.Children() == 3; }));
  }
  g_row = "try_again_ends_the_five_minutes";
  {
    World w;
    w.Start();
    w.Finish(w.Run(), "@refused locked x\n@result failed -\n", 1);
    w.job->TryAgain();
    w.Tick(0.1);
    CHECK(w.job->state() == State::kRunning);
  }
  g_row = "end_ours";  // stopped by us; it had said ready already
  {
    World w;
    w.stubborn = true;
    w.Start();
    const auto child = w.Run();
    w.Tick(1.0, {.fight = true});
    PutWaitingSet(w.ud, kAllStages);
    w.Finish(child, "@result ready -\n", 0);
    CHECK(w.job->state() == State::kDone);
    CHECK_TEXT(w.job->Line(), kReadyLine);
  }
  g_row = "end_ours_refused";  // what a child says while it is being ended counts for nothing
  {
    World w;
    w.stubborn = true;
    w.Start();
    const auto child = w.Run();
    w.Tick(1.0, {.fight = true});
    w.Finish(child, "@refused upscaler-failed it was stopped\n@result failed -\n", 1);
    CHECK(w.job->state() == State::kWaiting && !fs::exists(w.StateFile()));
  }
  g_row = "end_ours_ready";  // it was done just before it was asked to end: the set is there
  {
    World w;
    w.stubborn = true;
    w.Start();
    const auto child = w.Run();
    w.Tick(1.0, {.fight = true});
    CHECK(child->kills >= 1);
    w.Finish(child, "@result ready -\n", 0);
    CHECK(w.job->state() == State::kDone);
  }
  g_row = "not_started";
  for (const bool thrown : {false, true}) {
    World w;
    w.start_null = !thrown;
    w.start_throw = thrown;
    w.Start();
    w.Run();
    w.WorkerEnds();
    w.Tick();
    CHECK(w.job->state() == State::kRefused);
    CHECK_TEXT(w.job->Line(), kErrorLine);
    CHECK(AnyHas(w.logs, thrown ? "bad path text" : "CreateProcessW failed (5)"));
    CHECK(w.Quiet());
  }
  g_row = "no_thread";
  {
    World w;
    w.no_thread = true;
    w.Start();
    w.Tick();
    w.Tick(10.0);
    CHECK(w.job->state() == State::kRefused);
    CHECK(w.Quiet());
  }
}

static void TestReport() {
  const auto report = [](World& w, const std::string& text) {
    const fs::path path = w.ud / "stages_work" / "doa2u-upscale-1.json";
    WriteFile(path, text);
    return doa4::Utf8(path);
  };
  const auto ready = [&](const std::string& json, const std::string& line) {
    World w;
    w.Start();
    const auto child = w.Run();
    PutWaitingSet(w.ud, kAllStages);
    w.Finish(child, "@result ready " + report(w, json) + "\n", 0);
    CHECK(w.job->state() == State::kDone);
    CHECK_TEXT(w.job->Line(), line);
  };
  g_row = "kept_original";
  ready("{\"failed\": [], \"pictures\": {\"all\": 221, \"made\": 200, \"from_store\": 18, \"kept_original\": [\"a/b\", \"a/c\", \"d\"]}}",
        kReadyLine + " 3 of 221 textures stay original.");
  ready("{\"pictures\": {\"kept_original\": [\"a\"], \"all\": 221}}", kReadyLine + " 1 of 221 textures stays original.");
  ready("{\"pictures\": {\"all\": 221, \"kept_original\": []}}", kReadyLine);
  g_row = "report_cannot_be_read";  // it costs that text only
  ready("{\"pictures\": {\"all\": 221, \"kept_original\": [\"a\"", kReadyLine);
  ready("", kReadyLine);
  ready("[]", kReadyLine);
  ready("{\"pictures\": {\"kept_original\": [\"a\"]}}", kReadyLine);
  g_row = "current_with_report";
  {
    World w;
    w.Start();
    w.Finish(w.Run(), "@result current " + report(w, "{\"pictures\": {\"all\": 221, \"kept_original\": [\"a\", \"b\"]}}") + "\n", 0);
    CHECK_TEXT(w.job->Line(), kNothingLine + " 2 of 221 textures stay original.");
  }
}

// ---- The saved refusal -----------------------------------------------------------------------------------------------------------
static const std::string kNoGpu = "@refused no-gpu invalid gpu device\n@result failed -\n";

static void TestSavedRefusal() {
  const auto refuse = [](World& w, const std::string& says = kNoGpu) {
    w.Start();
    w.Finish(w.Run(), says, 1);
    CHECK(w.job->state() == State::kRefused && fs::exists(w.StateFile()));
  };
  const auto tried = [](World& w) {  // by a new start of the game
    w.Start();
    const size_t before = w.Children();
    w.Tick();
    const State at_once = w.job->state();
    w.Tick(10.0);
    if (w.job->state() != State::kRefused) CHECK(Until([&] { return w.Children() > before; }));
    const bool started = w.Children() > before;
    CHECK(started == (at_once == State::kWaiting));
    return started;
  };
  for (const char* code : {"no-gpu", "upscaler-failed", "too-many-bad"}) {
    g_row = std::string("saved_") + code;
    World w;
    refuse(w, std::string("@refused ") + code + " text\n@result failed -\n");
    CHECK(Has(ReadText(w.StateFile()), code));
    CHECK(!tried(w) && !tried(w));
    CHECK(w.job->state() == State::kRefused && w.job->try_again_offered());
    CHECK_TEXT(w.job->Line(), std::string(code) == "upscaler-failed" ? kPcLine : kChipLine);
    CHECK(!fs::exists(w.StateFile().string() + ".tmp"));
  }
  g_row = "saved_other_adapter";
  {
    World w;
    refuse(w);
    w.setup.adapter = "Chip A 31.0.2";  // a new driver
    CHECK(tried(w));
    w.Finish(w.Last(), kNoGpu, 1);  // one new try: refused again, saved again
    CHECK(!tried(w));
    w.setup.adapter = "Chip A 31.0.1";
    CHECK(tried(w));
  }
  g_row = "saved_other_upscaler";
  {
    World w;
    w.Pins();
    refuse(w);
    CHECK(!tried(w));
    w.setup.upscaler_pin->content_id = std::string(64, 'e');
    CHECK(tried(w));
    CHECK(w.Gets() == 1);
  }
  g_row = "saved_other_importer";
  {
    World w;
    w.Pins();
    refuse(w);
    w.setup.importer_pin->content_id = std::string(64, 'e');
    CHECK(tried(w));
  }
  g_row = "saved_self_built";  // no pins: the versions of the folders
  {
    World w;
    refuse(w);
    PutPackage(pkg::kUpscalerPackage, w.exe, std::string(64, 'e'));
    CHECK(tried(w));
    w.Finish(w.Last(), kNoGpu, 1);
    CHECK(!tried(w));
    WriteFile(imp::BundledStagesFile(w.exe), "{\"stages_version\": 7}\n");
    CHECK(tried(w));
    w.Finish(w.Last(), kNoGpu, 1);
    CHECK(!tried(w));
    PutPackage(pkg::kImporterPackage, w.exe, std::string(64, 'f'));
    CHECK(tried(w));
  }
  g_row = "saved_other_folder";  // the game was moved: letters of its path can be the reason
  {
    World w;
    refuse(w, "@refused upscaler-failed text\n@result failed -\n");
    const std::string text = ReadText(w.StateFile());
    CHECK(!Has(text, "user data") && !Has(text, doa4::Utf8(w.root)) && !Has(text, w.root.filename().string() + "/"));
    fs::rename(w.ud, w.root / "moved");
    w.ud = w.setup.user_data = w.root / "moved";
    CHECK(tried(w));
    w.Finish(w.Last(), "@refused upscaler-failed text\n@result failed -\n", 1);
    CHECK(!tried(w));
  }
  g_row = "saved_same_folder_spelled_otherwise";
  {
    World w;
    refuse(w, "@refused upscaler-failed text\n@result failed -\n");
    const std::string plain = doa4::Utf8Generic(w.ud);
    std::vector<std::string> same = {plain + "/", plain + "//", plain + "/.", plain + "/x/.."};
#if defined(_WIN32)
    std::string back = plain, upper = plain;
    std::replace(back.begin(), back.end(), '/', char(92));
    std::transform(upper.begin(), upper.end(), upper.begin(), [](unsigned char c) { return char(std::toupper(c)); });
    CHECK(back != plain && upper != plain);
    same.insert(same.end(), {back, back + char(92), upper});
#endif
    for (const std::string& other : same) {
      w.setup.user_data = doa4::PathFromUtf8(other);
      CHECK(!tried(w));
    }
  }
#if !defined(_WIN32)
  g_row = "saved_folder_behind_a_link";
  {
    World w;
    refuse(w, "@refused upscaler-failed text\n@result failed -\n");
    const fs::path inside = w.ud / "sub";
    fs::create_directory(inside);
    fs::create_directory_symlink(w.ud, w.root / "link");
    fs::create_directory_symlink(inside, w.root / "to sub");
    for (const fs::path& same : {w.root / "link", w.root / "link" / "", w.root / "to sub" / ".."}) {
      w.setup.user_data = same;
      CHECK(!tried(w));
    }
    w.setup.adapter = "Chip B";
    CHECK(tried(w));  // the control
  }
#endif
  g_row = "saved_damaged";
  {
    World w;
    refuse(w);
    const std::string good = ReadText(w.StateFile());
    CHECK(good.starts_with("version 1\n"));
    std::string later = good, code = good;
    later.replace(8, 1, "2");
    code.replace(code.find("no-gpu"), 6, "no-gnu");
    for (const std::string& text : {std::string(), good.substr(0, good.size() / 2), good + "x", later, code, std::string(5000, 'x'),
                                    std::string("\0\0\0\0", 4)}) {
      WriteFile(w.StateFile(), text);
      CHECK(tried(w));
      w.job->Shutdown(milliseconds(5000));
    }
    WriteFile(w.StateFile(), good);
    CHECK(!tried(w));  // the control
    fs::remove(w.StateFile());
    fs::create_directory(w.StateFile());  // cannot be read
    CHECK(tried(w));
#if !defined(_WIN32)
    w.job->Shutdown(milliseconds(5000));
    fs::remove(w.StateFile());
    fs::create_symlink("/proc/self/mem", w.StateFile());  // opens, and reading it fails
    CHECK(tried(w));
#endif
  }
  g_row = "saved_adapter_with_a_line_break";
  {
    World w(true, "Chip\nversion 1\r\n");
    refuse(w);
    CHECK(!tried(w));
  }
  g_row = "try_again_forgets_it";
  {
    World w;
    refuse(w);
    w.job->TryAgain();
    CHECK(!fs::exists(w.StateFile()));  // so a try that is cut off goes on after a restart
    w.Tick();
    CHECK(w.job->state() == State::kRunning);
    CHECK(tried(w));
  }
  g_row = "success_forgets_it";
  {
    World w;
    refuse(w);
    w.setup.adapter = "Chip B";
    CHECK(tried(w));
    PutWaitingSet(w.ud, kAllStages);
    w.Finish(w.Last(), "@result ready -\n", 0);
    CHECK(w.job->state() == State::kDone && !fs::exists(w.StateFile()));
  }
  g_row = "cannot_be_written";  // logged, and the refusal holds in this session all the same
  {
    World w;
    fs::create_directories(w.StateFile() / "in the way");
    w.Start();
    w.Finish(w.Run(), kNoGpu, 1);
    CHECK(w.job->state() == State::kRefused && AnyHas(w.logs, "upscale_state.txt"));
    CHECK_TEXT(w.job->Line(), kChipLine);
    CHECK(!fs::exists(w.StateFile().string() + ".tmp"));
    CHECK(w.Quiet());
    w.Tick(1.0, {.importing = true});
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kRefused);
    w.job->TryAgain();
    w.Tick();
    CHECK(w.job->state() == State::kRunning);
  }
}

static void TestUnwrittenBesideAnOldOne() {
  g_row = "cannot_replace_an_old_one";  // the file on the disk speaks of another chip and cannot be changed
  World w;
  WriteFile(w.StateFile(), "version 1\nan older refusal\n");
  fs::create_directories(w.StateFile().string() + ".tmp/in the way");
  w.Start();
  w.Finish(w.Run(), kNoGpu, 1);
  CHECK(w.job->state() == State::kRefused);
  w.Tick(1.0, {.importing = true});
  CHECK(w.Quiet());
  CHECK(w.job->state() == State::kRefused && w.Children() == 1);
}

// ---- The packages ------------------------------------------------------------------------------------------------------------------
static pkg::GetResult GetFailed(pkg::FailCause cause, bool unpack = false) {
  pkg::GetResult r;
  r.outcome = unpack ? pkg::GetResult::Outcome::kUnpackFailed : pkg::GetResult::Outcome::kDownloadFailed;
  r.cause = cause;
  r.detail = "HTTP 503";
  r.log = "raw reason";
  return r;
}

static void TestPackages() {
  g_row = "both_packages_first";
  {
    World w;
    fs::remove_all(w.exe);
    w.Pins();
    w.Start();
    w.Run();
    CHECK((w.gets == Lines{"doa2u", "upscaler"}) && w.Children() == 1);
    CHECK(w.free_paths == std::vector<fs::path>{w.exe});
    w.Tick();
    CHECK(w.job->state() == State::kRunning);
  }
  g_row = "each_by_its_own_pin";
  {
    World w;
    w.Pins();
    PutPackage(pkg::kUpscalerPackage, w.exe, kIdA);  // an older one
    w.Start();
    w.Run();
    CHECK(w.gets == Lines{"upscaler"});
    World v;
    v.Pins();
    PutPackage(pkg::kImporterPackage, v.exe, kIdB);
    v.Start();
    v.Run();
    CHECK(v.gets == Lines{"doa2u"});
    World u;
    u.Pins();
    u.Start();
    u.Run();
    CHECK(u.gets.empty() && u.free_paths.empty());
  }
  g_row = "self_built_without_a_folder";
  for (const bool importer : {true, false}) {
    World w;
    fs::remove_all(w.exe / (importer ? "doa2u" : "upscaler"));
    w.Start();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kRefused && w.Gets() == 0 && w.Children() == 0 && !fs::exists(w.StateFile()));
    CHECK_TEXT(w.job->Line(), std::string(importer ? "The DOA2U importer" : "The upscaler") + " is missing from this game folder." + kOriginals);
    CHECK(w.job->try_again_offered());
  }
  g_row = "space_for_the_download";
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe / "upscaler");
    w.free = 70 * kMB - 1;
    w.Start();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kRefused && w.Gets() == 0 && !fs::exists(w.StateFile()));
    CHECK_TEXT(w.job->Line(), "Upscaling the DOA2U stages needs 70 MB of free space." + kOriginals);
    w.free = 70 * kMB;
    w.job->TryAgain();
    w.Tick();
    CHECK(w.job->state() == State::kDownloading);
    CHECK(Until([&] { return w.Children() == 1; }) && w.Gets() == 1);
  }
  g_row = "space_for_both_downloads";
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe);
    w.free = 653 * kMB - 1;
    w.Start();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kRefused && w.Gets() == 0);
    CHECK_TEXT(w.job->Line(), "Upscaling the DOA2U stages needs 653 MB of free space." + kOriginals);
    w.free = 653 * kMB;
    w.job->TryAgain();
    w.Tick();
    CHECK(w.job->state() == State::kDownloading);
  }
  g_row = "space_not_known";
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe / "upscaler");
    w.free_known = false;
    w.Start();
    w.Run();
    CHECK(w.Gets() == 1);
  }
  g_row = "download_line";
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe / "upscaler");
    w.get_waits = true;
    w.get_says = {{pkg::GetProgress::Step::kDownload, 42 * kMB, 100 * kMB}};
    w.Start();
    w.Tick();
    w.Tick(10.0);
    CHECK(w.job->state() == State::kDownloading);
    CHECK(Until([&] { return w.get_running == 1; }));
    w.Tick();
    CHECK_TEXT(w.job->Line(), "Downloading the upscaler for the DOA2U stages: 42%");
    // a closed gate ends it in that tick
    w.Tick(1.0, {.fight = true});
    CHECK(w.job->state() == State::kWaiting);
    w.WorkerEnds();
    CHECK(w.get_cancels == 1);
    w.Tick(1.0, {.fight = true});
    CHECK(w.job->state() == State::kWaiting && w.Children() == 0);
    w.Tick();
    w.Tick(19.9);
    CHECK(w.Gets() == 1);
    w.get_says = {{pkg::GetProgress::Step::kUnpack, 3, 14}};
    w.Tick(0.2);
    CHECK(Until([&] { return w.get_running == 2; }));
    w.Tick();
    CHECK_TEXT(w.job->Line(), "Unpacking the upscaler for the DOA2U stages");
    w.get_go = true;
    CHECK(Until([&] { return w.Children() == 1; }));
    w.Tick();
    CHECK(w.job->state() == State::kRunning);
  }
  g_row = "download_line_importer";
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe);
    w.get_waits = true;
    w.get_says = {{pkg::GetProgress::Step::kDownload, 0, 0}};
    w.Start();
    w.Tick();
    w.Tick(10.0);
    CHECK(Until([&] { return w.get_running == 1; }));
    w.Tick();
    CHECK_TEXT(w.job->Line(), "Downloading the DOA2U importer: 0%");
  }
  g_row = "download_line_of_the_second";
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe);
    w.get_waits = true;
    w.get_waits_for = "upscaler";
    w.get_says = {{pkg::GetProgress::Step::kDownload, 7, 100}};
    w.Start();
    w.Tick();
    w.Tick(10.0);
    CHECK(Until([&] { return w.get_running == 2; }));
    w.Tick();
    CHECK_TEXT(w.job->Line(), "Downloading the upscaler for the DOA2U stages: 7%");
  }
  g_row = "other_copy_while_downloading";  // the lock of the stages is not a reason to throw a download away
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe / "upscaler");
    w.get_waits = true;
    w.Start();
    w.Tick();
    w.Tick(10.0);
    CHECK(Until([&] { return w.get_running == 1; }));
    w.Tick(1.0, {.other_copy = true});
    CHECK(w.job->state() == State::kDownloading);
  }
  struct Row {
    const char* folder;
    pkg::GetResult result;
    std::string line;
  };
  using C = pkg::FailCause;
  const std::string no_upscaler = "The upscaler could not be downloaded.", log = " The game's log says more.";
  const Row rows[] = {
      {"upscaler", GetFailed(C::kNetwork), no_upscaler + " Check your connection."},
      {"upscaler", GetFailed(C::kNoFileYet), no_upscaler + " This release does not have it yet."},
      {"upscaler", GetFailed(C::kNotWritten), no_upscaler + " The game folder is full or cannot be written to."},
      {"upscaler", GetFailed(C::kOtherCopy), no_upscaler + " Another copy of the game is downloading it."},
      {"upscaler", GetFailed(C::kUnexpected), no_upscaler + log},
      {"upscaler", GetFailed(C::kNone, true), no_upscaler + log},
      {"upscaler", GetFailed(C::kPathTooLong, true), no_upscaler + " Move the game to a folder with a shorter path."},
      {"doa2u", GetFailed(C::kNetwork), "The DOA2U importer could not be downloaded. Check your connection."},
  };
  for (const Row& row : rows) {
    g_row = std::string("download_failed ") + row.line;
    World w;
    w.Pins();
    fs::remove_all(w.exe);
    w.get_results[row.folder] = row.result;
    w.Start();
    w.Tick();
    w.Tick(10.0);
    w.WorkerEnds();
    w.Tick();
    CHECK(w.job->state() == State::kRefused && w.Children() == 0 && !fs::exists(w.StateFile()));
    CHECK_TEXT(w.job->Line(), row.line + kOriginals);
    CHECK(AnyHas(w.logs, "HTTP 503") && AnyHas(w.logs, "raw reason"));
    const size_t gets = w.Gets();
    CHECK(gets == (std::string(row.folder) == "doa2u" ? 1u : 2u));
    CHECK(w.Quiet());  // no second request by itself
    CHECK(w.job->try_again_offered());
    w.get_results.clear();
    w.job->TryAgain();
    w.Tick();
    CHECK(Until([&] { return w.Children() == 1; }) && w.Gets() > gets);
  }
  g_row = "download_throws";
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe / "upscaler");
    w.get_throws = true;
    w.Start();
    w.Tick();
    w.Tick(10.0);
    w.WorkerEnds();
    w.Tick();
    CHECK(w.job->state() == State::kRefused && AnyHas(w.logs, "boom"));
    CHECK_TEXT(w.job->Line(), no_upscaler + log + kOriginals);
    CHECK(w.Quiet());
  }
  g_row = "cancelled_unasked";  // a download that says so without being told to does not start again by itself
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe / "upscaler");
    w.get_results["upscaler"].outcome = pkg::GetResult::Outcome::kCancelled;
    w.Start();
    w.Tick();
    w.Tick(10.0);
    w.WorkerEnds();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kRefused && w.Gets() == 1);
  }
  g_row = "stopped_right_after_the_download";
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe / "upscaler");
    w.get_waits = w.get_deaf = true;
    w.Start();
    w.Tick();
    w.Tick(10.0);
    CHECK(Until([&] { return w.get_running == 1; }));
    w.Tick(1.0, {.online = true});
    w.get_go = true;  // it was finished all the same
    w.WorkerEnds();
    w.Tick(1.0, {.online = true});
    CHECK(w.Children() == 0 && w.job->state() == State::kWaiting);
  }
}

// ---- What an import does with it ---------------------------------------------------------------------------------------------------
static void TestImport() {
  const auto never = [] { return false; };
  g_row = "stopper_off_and_waiting";
  {
    World w;
    w.stop_bound = milliseconds(0);
    w.Start();
    const auto stop = w.job->Stopper();
    CHECK(stop(never));
    w.Tick();
    w.Tick(9.0);
    CHECK(stop(never));
    w.Tick(5.0);  // the ten seconds begin anew
    CHECK(w.job->state() == State::kWaiting);
    w.Tick(9.0);
    CHECK(w.job->state() == State::kWaiting && w.worker_ended);
    w.Tick(1.5);
    CHECK(w.job->state() == State::kRunning);
  }
  g_row = "stopper_running";
  {
    World w;
    w.Start();
    const auto child = w.Run();
    const auto stop = w.job->Stopper();
    bool gone = false;
    std::thread import([&] { gone = stop(never) && child->destroyed; });  // the import's worker
    import.join();
    CHECK(gone && child->kills >= 1);
    w.Tick(1.0);
    CHECK(w.job->state() == State::kWaiting);
    w.Tick(9.0);
    CHECK(w.Children() == 1);
  }
  g_row = "stopper_downloading";
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe / "upscaler");
    w.get_waits = true;
    w.Start();
    w.Tick();
    w.Tick(10.0);
    CHECK(Until([&] { return w.get_running == 1; }));
    CHECK(w.job->Stopper()(never));
    w.WorkerEnds();
    CHECK(w.get_cancels == 1 && w.Children() == 0);
  }
  g_row = "stopper_stalled_download";  // GetPackage looks at `cancelled` only when data arrive
  for (const char* folder : {"upscaler", "doa2u"}) {
    World w;
    w.Pins();
    fs::remove_all(w.exe / folder);
    w.stop_bound = milliseconds(200);
    w.get_waits = w.get_deaf = true;
    w.Start();
    w.Tick();
    w.Tick(10.0);
    CHECK(Until([&] { return w.get_running == 1; }));
    // the importer's folder is the import's too: only the upscaler's download may go on beside it
    CHECK(w.job->Stopper()(never) == (std::string(folder) == "upscaler"));
    CHECK(!w.worker_ended);
    w.Tick(1.0);
    CHECK(w.job->state() == State::kWaiting);
    w.Tick(3600.0);
    CHECK(w.Gets() == 1 && w.job->state() == State::kWaiting);  // no second one beside it
    CHECK(!w.job->Shutdown(milliseconds(50)));  // this one waits for all
    w.get_go = true;
    w.WorkerEnds();
    CHECK(w.Children() == 0);  // and no child comes of it
  }
  g_row = "stopper_child_after_the_download";  // the download is over: a child may be there any moment
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe / "upscaler");
    w.stop_bound = milliseconds(100);
    auto fx = w.Effects();
    std::atomic<bool> inside{false}, go{false};
    const auto real = fx.start_job;
    fx.start_job = [&, real](const imp::JobRequest& r, std::string* e) {
      inside = true;
      while (!go) std::this_thread::sleep_for(milliseconds(1));
      return real(r, e);
    };
    w.job = std::make_unique<UpscaleJob>(w.setup, std::move(fx));
    w.job->Want(true);
    w.Tick();
    w.Tick(10.0);
    CHECK(Until([&] { return inside.load(); }));
    CHECK(!w.job->Stopper()(never));
    go = true;
    w.WorkerEnds();
    CHECK(w.job->Stopper()(never));
  }
  g_row = "two_stoppers";  // they wait, and do not keep waking each other
  {
    World w;
    w.stubborn = true;
    w.poll_ms = 100;
    w.stop_bound = milliseconds(400);
    w.Start();
    const auto child = w.Run();
    const auto stop = w.job->Stopper();
    std::thread one([&] { stop(never); }), two([&] { stop(never); });
    one.join();
    two.join();
    CHECK(child->kills >= 2 && child->kills < 300);
  }
  g_row = "stopper_never_ends";
  {
    World w;
    w.stubborn = true;
    w.stop_bound = milliseconds(100);
    w.Start();
    const auto child = w.Run();
    const auto start = Clock::now();
    CHECK(!w.job->Stopper()(never));
    const auto took = Clock::now() - start;
    CHECK(took >= milliseconds(95) && took < std::chrono::seconds(5));
    CHECK(child->kills >= 1);
  }
  g_row = "stopper_cancelled";
  {
    World w;
    w.stubborn = true;
    w.stop_bound = std::chrono::seconds(8);
    w.Start();
    w.Run();
    std::atomic<int> asked{0};
    const auto start = Clock::now();
    CHECK(!w.job->Stopper()([&] { return ++asked >= 3; }));
    CHECK(Clock::now() - start < std::chrono::seconds(5));
  }
  g_row = "stopper_outlives_the_job";
  {
    World w;
    w.Start();
    w.Run();
    const auto stop = w.job->Stopper();
    w.job.reset();
    CHECK(stop(never) && stop({}));
  }
  g_row = "stopper_slot";  // the import's flow is made before the job, and may outlive it
  {
    const auto never = [] { return false; };
    StopperSlot slot;
    const doa4::doa2u_import::Effects flow = [&] {
      doa4::doa2u_import::Effects fx;
      fx.stop_upscaler = slot;  // a copy
      return fx;
    }();
    CHECK(flow.stop_upscaler(never));  // no job yet: nothing to stop
    World w;
    w.Start();
    slot.Set(w.job->Stopper());
    const auto child = w.Run();
    CHECK(flow.stop_upscaler(never) && child->kills >= 1 && !child->tree);
    w.WorkerEnds();
    w.stubborn = true;
    const auto second = [&] {
      w.Tick(1.0);
      return w.Run();
    }();
    int asked = 0;
    CHECK(!flow.stop_upscaler([&] { return ++asked > 0; }) && asked > 0);  // `cancelled` reaches it
    second->End(1);
    w.WorkerEnds();
    w.job.reset();
    CHECK(flow.stop_upscaler(never));
  }
  // The DOA3 import has no stopper of its own: it would meet our download of the same importer.
  for (const std::string how : {"ends", "cancelled", "never_ends"}) {
    g_row = "importer_after_the_upscaling_" + how;
    World w;
    w.Pins();
    fs::remove_all(w.exe / "doa2u");
    w.get_waits = true;
    w.get_deaf = how != "ends";
    if (how == "never_ends") w.stop_bound = milliseconds(50);
    w.Start();
    StopperSlot slot;
    int gets = 0, running_then = -1;
    const doa4::doa2u_import::GetImporterFn get =
        StopUpscalingFirst(slot, [&](const fs::path& exe, const pkg::Pin& pin, const std::function<bool()>& cancelled, const auto& progress) {
          ++gets;
          running_then = w.get_cancels == 1 ? 0 : 1;
          CHECK(exe == "exe" && pin.name == "a pin" && cancelled() == false);
          progress({});
          pkg::GetResult out;
          out.outcome = pkg::GetResult::Outcome::kOk;
          out.detail = "its answer";
          return out;
        });
    int told = 0;
    pkg::Pin pin;
    pin.name = "a pin";
    const auto call = [&](bool cancel) { return get("exe", pin, [=] { return cancel; }, [&](const pkg::GetProgress&) { ++told; }); };
    CHECK(call(false).detail == "its answer" && gets == 1 && told == 1);  // no job yet
    slot.Set(w.job->Stopper());
    w.Tick();
    w.Tick(10.0);
    CHECK(Until([&] { return w.get_running == 1; }));
    if (how == "ends") {
      CHECK(call(false).outcome == pkg::GetResult::Outcome::kOk && gets == 2 && running_then == 0);
    } else if (how == "cancelled") {
      const auto t0 = std::chrono::steady_clock::now();
      auto outcome = pkg::GetResult::Outcome::kOk;
      try {
        outcome = call(true).outcome;
      } catch (const std::exception&) {  // it would be shown as a failure
      }
      CHECK(outcome == pkg::GetResult::Outcome::kCancelled && gets == 1);
      CHECK(std::chrono::steady_clock::now() - t0 < milliseconds(3000));  // the player does not wait for the 5 s of the stopper
    } else {
      std::string what;
      try {
        call(false);
      } catch (const std::exception& e) {
        what = e.what();
      }
      CHECK_TEXT(what, std::string(doa4::doa2u_import::kStillUpscaling));  // the DOA3 flow shows it
      CHECK(gets == 1);
    }
    w.get_go = true;
  }
  g_row = "new_set_while_waiting";
  {
    World w;
    w.Start();
    w.Tick();
    CHECK(w.job->state() == State::kWaiting);
    w.Tick(1.0, {.importing = true});
    PutWaitingSet(w.ud, kAllStages, 2);
    w.Tick(1.0);
    CHECK(w.job->state() == State::kDone);
    CHECK_TEXT(w.job->Line(), kReadyLine);
    CHECK(w.Quiet());
  }
  g_row = "import_adds_the_stages";  // from nothing
  {
    World w(false);
    PutPackage(pkg::kImporterPackage, w.exe, kIdA);
    PutPackage(pkg::kUpscalerPackage, w.exe, kIdB);
    w.Start();
    w.Tick();
    CHECK(w.job->state() == State::kOff);
    w.Tick(1.0, {.importing = true});
    PutWaitingSet(w.ud, {});
    w.PutSources();
    w.Tick(1.0);
    CHECK(w.job->state() == State::kWaiting);
    w.Tick(10.0);
    CHECK(w.job->state() == State::kRunning);
  }
  g_row = "import_between_two_ticks";  // only the stopper tells of it
  {
    World w;
    w.Start();
    w.Finish(w.Run(), "@result current -\n", 0);
    CHECK(w.job->Stopper()(never));
    PutWaitingSet(w.ud, {}, 2);
    w.Tick(1.0);
    CHECK(w.job->state() == State::kWaiting);
  }
  // R65: a set that an import has changed lifts what is not saved, once
  struct Row {
    const char* name;
    std::string says;
    int exit;
  };
  const Row rows[] = {{"failed", "KeyError: 3\n", 1},
                      {"no_space", "@refused no-space x need 4 MB\n@result failed -\n", 1},
                      {"missing_file", "@refused missing-file x\n@result failed -\n", 1},
                      {"ready", "@result ready -\n", 0},
                      {"current", "@result current -\n", 0},
                      {"download", "", 0}};
  for (const Row& row : rows) {
    const std::string name = row.name;
    World w;
    w.Pins();
    g_row = "import_without_a_new_set_after_" + name;
    if (name == "download") {
      fs::remove_all(w.exe / "upscaler");
      w.get_results["upscaler"] = GetFailed(pkg::FailCause::kNetwork);
      w.Start();
      w.Tick();
      w.Tick(10.0);
      w.WorkerEnds();
      w.Tick();
      w.get_results.clear();
    } else {
      w.Start();
      w.Finish(w.Run(), row.says, row.exit);
    }
    const State held = w.job->state();
    CHECK(held == State::kRefused || held == State::kDone);
    const size_t before = w.Children();
    for (int i = 0; i < 3; ++i) {  // costumes only, all current, cancelled or failed
      w.Tick(1.0, {.importing = true});
      w.Tick(1.0);
      if (name == "missing_file") break;  // the table: "after the next import", whatever that made
      CHECK(w.job->state() == held);
      CHECK(w.Quiet());
    }
    if (name == "missing_file") {
      CHECK(w.job->state() == State::kWaiting);
      w.Finish(w.Run(), row.says, row.exit);
      CHECK(w.job->state() == State::kRefused);
    }
    g_row = "import_with_a_new_set_after_" + name;
    const size_t children = w.Children();
    CHECK(children == before + (name == "missing_file" ? 1 : 0));
    w.Tick(1.0, {.importing = true});
    PutWaitingSet(w.ud, {}, 5);
    w.Tick(1.0);
    CHECK(w.job->state() == State::kWaiting);
    const auto child = w.Run();
    CHECK(w.Children() == children + 1);
    w.Finish(child, "KeyError: 3\n", 1);  // once
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kRefused);
  }
  g_row = "import_and_old_counts";  // the pictures that a child kept were another set's
  {
    World w;
    w.Start();
    const auto child = w.Run();
    PutWaitingSet(w.ud, kAllStages);
    const fs::path path = w.ud / "stages_work" / "r.json";
    WriteFile(path, "{\"pictures\": {\"all\": 221, \"kept_original\": [\"a\", \"b\", \"c\"]}}");
    w.Finish(child, "@result ready " + doa4::Utf8(path) + "\n", 0);
    CHECK_TEXT(w.job->Line(), kReadyLine + " 3 of 221 textures stay original.");
    fs::remove_all(w.ud / "stages_work" / "doa2u.new");
    fs::remove(w.ud / "stages_work" / "doa2u.ready");
    w.Tick(1.0, {.importing = true});
    PutSet(w.ud / "stages" / "doa2u", kAllStages, 7);
    w.Tick(1.0);
    CHECK_TEXT(w.job->Line(), kDoneLine);
  }
  // The import ended in a room: the look waits for the gate, and what was said before it may be wrong by now.
  for (const std::string old : {"ready", "needs_import"}) {
    g_row = "old_line_after_an_import_" + old;
    World w;
    w.Start();
    const auto child = w.Run();
    if (old == "ready") {
      PutWaitingSet(w.ud, kAllStages);
      w.Finish(child, "@result ready none.json\n", 0);
      CHECK_TEXT(w.job->Line(), kReadyLine);
    } else {
      w.Finish(child, "@refused missing-file x\n@result failed -\n", 1);
      CHECK(w.job->Line().starts_with(kNeedsImportText));
    }
    const std::string line = w.job->Line();
    w.Tick(1.0, {.online = true});
    CHECK_TEXT(w.job->Line(), line);  // no import: it is as true as before
    w.Tick(1.0, {.online = true, .importing = true});
    CHECK_TEXT(w.job->Line(), line);
    PutWaitingSet(w.ud, {}, 5);
    for (int i = 0; i < 3; ++i) {
      w.Tick(1.0, {.online = true});
      CHECK_TEXT(w.job->Line(), "");
    }
    w.unread = true;  // that look says nothing about it
    w.Tick(1.0);
    CHECK_TEXT(w.job->Line(), "");
    w.unread = false;
    w.Tick(30.0);
    CHECK_TEXT(w.job->Line(), kStartingLine);
  }
  g_row = "import_and_a_saved_refusal";
  {
    World w;
    w.Pins();
    w.Start();
    w.Finish(w.Run(), kNoGpu, 1);
    w.Tick(1.0, {.importing = true});
    PutWaitingSet(w.ud, {}, 5);
    w.Tick(1.0);
    CHECK(w.job->state() == State::kRefused);  // the same chip and programs
    CHECK(w.Quiet());
    CHECK(fs::exists(w.StateFile()));
  }
  g_row = "import_brings_another_importer";  // the saved refusal is compared again
  {
    World w;
    w.Start();
    w.Finish(w.Run(), kNoGpu, 1);
    w.Tick(1.0, {.importing = true});
    PutPackage(pkg::kImporterPackage, w.exe, std::string(64, 'f'));
    w.Tick(1.0);
    CHECK(w.job->state() == State::kWaiting);
  }
  g_row = "stopper_during_the_start";  // the import's worker asks between the job's look at the gate and its start
  {
    World w;
    w.Pins();
    fs::remove_all(w.exe / "upscaler");
    w.Start();
    std::function<bool(const std::function<bool()>&)> stop = w.job->Stopper();
    bool told = false;
    w.on_free = [&] { told = stop(never); };
    w.Tick();
    w.Tick(10.0);
    CHECK(told && w.Gets() == 0 && w.worker_ended && w.job->state() == State::kWaiting);
    w.on_free = {};
    w.Tick(1.0);
    w.Tick(9.9);
    CHECK(w.job->state() == State::kWaiting);
    w.Tick(0.2);
    CHECK(w.job->state() == State::kDownloading);
  }
  g_row = "import_while_not_wanted";  // counts once it is wanted again
  {
    World w;
    w.Start();
    w.Finish(w.Run(), "KeyError: 3\n", 1);
    w.job->Want(false);
    w.Tick(1.0, {.importing = true});
    PutWaitingSet(w.ud, {}, 5);
    w.Tick(1.0);
    CHECK(w.job->state() == State::kOff);
    w.job->Want(true);
    w.Tick(1.0);
    CHECK(w.job->state() == State::kWaiting || w.job->state() == State::kRunning);
  }
  g_row = "import_after_stop";  // the player's Stop holds
  {
    World w;
    w.Start();
    w.Tick();
    w.job->Stop();
    w.Tick(1.0, {.importing = true});
    PutWaitingSet(w.ud, {}, 5);
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kOff);
  }
}

// ---- Fix round 1 -------------------------------------------------------------------------------------------------------------------------
static void TestUnread() {
  g_row = "unread_at_the_start";  // for one look
  {
    World w;
    w.unread = true;
    w.Start();
    w.Tick();
    CHECK(w.job->state() == State::kOff && w.reads == 1);
    w.unread = false;
    w.Tick(29.0);
    CHECK(w.reads == 1);
    w.Tick(1.5);
    CHECK(w.reads == 2 && w.job->state() == State::kRunning);
  }
  g_row = "unread_for_an_hour";
  {
    World w;
    w.unread = true;
    w.Start();
    for (int i = 0; i < 7200; ++i) w.Tick(0.5);
    CHECK(w.reads >= 115 && w.reads <= 121);
    CHECK(w.job->state() == State::kOff && w.worker_ended && w.Children() == 0);
    w.unread = false;
    w.Tick(30.0);
    CHECK(w.job->state() == State::kRunning);
  }
  for (const UpscaleGate& closed : {UpscaleGate{.fight = true}, UpscaleGate{.online = true}, UpscaleGate{.importing = true}}) {
    g_row = std::string("unread_and_closed_") + (closed.fight ? "fight" : closed.online ? "online" : "importing");
    World w;
    w.unread = true;
    w.Start();
    w.Tick();
    CHECK(w.reads == 1);
    for (int i = 0; i < 600; ++i) w.Tick(1.0, closed);
    CHECK(w.reads == 1);
    w.unread = false;
    w.Tick(1.0);  // at once when it opens: the 30 s are long over
    CHECK(w.reads == 2 && w.job->state() == State::kWaiting);
  }
  for (const Closed& closed : kEnding) {  // no file is read on the UI thread in a fight or online
    g_row = std::string("look_waits_for_the_gate_") + closed.name;
    World w;
    w.Start();
    for (int i = 0; i < 50; ++i) w.Tick(1.0, closed.gate);
    CHECK(w.reads == 0);
    const auto child = w.Run();  // at once when it opens, and the 10 s count from then
    CHECK(w.reads == 1 && w.Children() == 1);
    child->End(1);  // by itself, just as the gate closes
    w.WorkerEnds();
    for (int i = 0; i < 50; ++i) w.Tick(1.0, closed.gate);
    CHECK(w.reads == 1);
    w.job->Want(false);
    w.job->Want(true);
    w.Tick(1.0, closed.gate);
    CHECK(w.reads == 1);
    w.Tick(1.0);
    CHECK(w.reads == 2);
  }
  g_row = "unread_after_a_child";  // nothing starts on a set that nobody has seen
  {
    World w;
    w.Start();
    const auto child = w.Run();
    w.Tick(1.0, {.fight = true});
    w.unread = true;
    w.WorkerEnds();
    w.Tick(1.0, {.fight = true});
    w.Tick(0.0);
    w.Tick(20.0);
    CHECK(w.Children() == 1 && w.worker_ended && w.job->state() == State::kWaiting);
    CHECK_TEXT(w.job->Line(), kWaitingLine);
    w.unread = false;
    w.Tick(20.0);
    CHECK(w.job->state() == State::kRunning);
  }
  for (const std::string says : {"KeyError: 3\n", "@result current -\n"}) {
    g_row = "unread_after_an_import_with_a_new_set";  // R65 holds, a little later
    World w;
    w.Start();
    w.Finish(w.Run(), says, says[0] == '@' ? 0 : 1);
    const State held = w.job->state();
    w.Tick(1.0, {.importing = true});
    PutWaitingSet(w.ud, {}, 5);
    w.unread = true;
    w.Tick(1.0);
    CHECK(w.job->state() == held);
    w.unread = false;
    w.Tick(30.5);
    CHECK(w.job->state() == State::kRunning);
    CHECK(Until([&] { return w.Children() == 2; }));
    g_row = "unread_after_an_import_without_a_new_set";  // unread is not changed, neither at that look nor at the next
    World v;
    v.Start();
    v.Finish(v.Run(), says, says[0] == '@' ? 0 : 1);
    v.Tick(1.0, {.importing = true});
    v.unread = true;
    v.Tick(1.0);
    v.unread = false;
    CHECK(v.Quiet());
    CHECK(v.job->state() == held && v.Children() == 1);
    v.Tick(1.0, {.importing = true});  // the next import that changed nothing
    CHECK(v.Quiet());
    CHECK(v.job->state() == held);
  }
  g_row = "gone_and_back";  // no set at one look, the same one at the next
  {
    World w;
    w.Start();
    w.Finish(w.Run(), "KeyError: 3\n", 1);
    for (const bool there : {false, true}) {
      w.Tick(1.0, {.importing = true});
      fs::rename(w.ud / (there ? "away" : "stages"), w.ud / (there ? "stages" : "away"));
      w.Tick(1.0);
    }
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kRefused);
  }
  g_row = "unread_upscaled_set_after_an_import";  // it is not known to be done any more
  {
    World w;
    PutSet(w.ud / "stages" / "doa2u", kAllStages);
    w.Start();
    w.Tick();
    CHECK(w.job->state() == State::kDone);
    w.Tick(1.0, {.importing = true});
    w.unread = true;
    w.Tick(1.0);
    CHECK(w.job->state() == State::kOff);
    CHECK_TEXT(w.job->Line(), "");
  }
#if defined(_WIN32)
  g_row = "read_newest_set_unread";  // the real reader, while another program holds the file
  for (const char* name : {"stages/doa2u/manifest.txt", "stages_work/doa2u.new/manifest.txt", "stages_work/doa2u.ready"}) {
    World w;
    const fs::path file = w.ud / name;
    if (!fs::exists(file)) PutWaitingSet(w.ud, {});
    CHECK(!ReadNewestSet(w.ud).unread);
    HANDLE held = INVALID_HANDLE_VALUE;
    CHECK(Until([&] {  // a virus scanner can have the new file for a moment
      held = CreateFileW(file.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
      return held != INVALID_HANDLE_VALUE;
    }));
    const NewestSet set = ReadNewestSet(w.ud);
    CHECK(set.unread && !set.readable && set.id.empty());
    CloseHandle(held);
    CHECK(ReadNewestSet(w.ud).readable);
  }
#endif
  for (const char* name : {"stages/doa2u/manifest.txt", "stages_work/doa2u.new/manifest.txt"}) {
    g_row = std::string("read_newest_set_folder ") + name;  // a folder in the place of the manifest: it is not there
    World w;
    const fs::path file = w.ud / name;
    if (!fs::exists(file)) PutWaitingSet(w.ud, {});
    fs::remove(file);
    fs::create_directory(file);
    const NewestSet set = ReadNewestSet(w.ud);
    CHECK(!set.unread && set.readable == (std::string(name) != "stages/doa2u/manifest.txt"));  // else the installed one
  }
#if !defined(_WIN32)
  for (const char* name : {"stages/doa2u/manifest.txt", "stages_work/doa2u.new/manifest.txt", "stages_work/doa2u.ready"}) {
    g_row = std::string("read_newest_set_fault ") + name;  // it opens, and reading it fails
    World w;
    const fs::path file = w.ud / name;
    if (!fs::exists(file)) PutWaitingSet(w.ud, {});
    fs::rename(file, w.root / "whole");
    fs::create_symlink("/proc/self/mem", file);
    const NewestSet set = ReadNewestSet(w.ud);
    CHECK(set.unread && !set.readable && set.id.empty());
    fs::rename(w.root / "whole", file);
    CHECK(ReadNewestSet(w.ud).readable);
  }
#endif
  g_row = "read_newest_set_none";
  {
    World w(false);
    CHECK(!ReadNewestSet(w.ud).unread);
    WriteFile(w.ud / "stages" / "doa2u" / "manifest.txt", "nothing\n");  // damaged, not unread: another look shows the same
    CHECK(!ReadNewestSet(w.ud).unread && !ReadNewestSet(w.ud).readable);
  }
}

// R66: a download that a closed gate cut off is not made again and again.
static void TestDownloadsWait() {
  const auto prepare = [](World& w) {
    w.Pins();
    fs::remove_all(w.exe / "upscaler");
    w.get_waits = true;
    w.Start();
    w.Tick();
  };
  // The gate is open since this moment; the download starts after `open` seconds and not before.
  const auto starts_after = [](World& w, double open) {
    const size_t before = w.Gets();
    if (open > 10.0) w.Tick(10.0);
    w.Tick(open > 10.0 ? open - 10.1 : 9.9);
    const bool early = w.Gets() != before || !w.worker_ended;
    const bool waits = w.job->state() == State::kWaiting && w.job->Line() == kWaitingLine;
    w.Tick(0.2);
    const bool now = w.job->state() == State::kDownloading && Until([&] { return w.Gets() == before + 1; });
    return !early && waits && now;
  };
  const auto cut = [](World& w) {
    w.Tick(0.5, {.fight = true});
    w.WorkerEnds();
    w.Tick(0.5, {.fight = true});
    w.Tick();
  };
  g_row = "download_waits_longer";
  {
    World w;
    prepare(w);
    for (const double open : {10.0, 20.0, 40.0, 80.0, 160.0, kMostOpenSeconds, kMostOpenSeconds}) {
      CHECK(starts_after(w, open));
      cut(w);
    }
    // a gap starts the wait anew, but does not make it longer
    w.Tick(200.0);
    w.Tick(1.0, {.online = true});
    w.Tick();
    CHECK(starts_after(w, kMostOpenSeconds));
  }
  const auto cut_three = [&](World& w) {
    prepare(w);
    for (const double open : {10.0, 20.0, 40.0}) {
      CHECK(starts_after(w, open));
      cut(w);
    }
  };
  g_row = "download_wait_try_again";
  {
    World w;
    cut_three(w);
    w.Tick(12.0);
    CHECK(w.worker_ended);
    w.job->TryAgain();
    w.Tick();
    CHECK(w.job->state() == State::kDownloading);
    cut(w);
    CHECK(starts_after(w, 20.0));
  }
  g_row = "download_wait_new_start";
  {
    World w;
    cut_three(w);
    w.Start();
    w.Tick();
    CHECK(starts_after(w, 10.0));
  }
  g_row = "download_wait_is_not_the_childs";
  {
    World w;
    cut_three(w);
    PutPackage(pkg::kUpscalerPackage, w.exe, kIdB);  // an update of the game brought it, say
    w.Tick(9.9);
    CHECK(w.worker_ended);
    w.Tick(0.2);
    CHECK(w.job->state() == State::kRunning);
  }
  g_row = "download_wait_after_a_finished_one";
  {
    World w;
    cut_three(w);
    w.get_go = true;
    w.Tick(10.0);
    w.Tick(70.0);
    CHECK(Until([&] { return w.Children() == 1; }));
    w.Tick(1.0, {.fight = true});
    w.WorkerEnds();
    w.Tick(1.0, {.fight = true});
    fs::remove_all(w.exe / "upscaler");
    w.get_go = false;
    w.Tick();
    CHECK(starts_after(w, 10.0));
  }
  g_row = "download_wait_one_of_two_finished";
  {
    World w;
    w.get_waits_for = "upscaler";
    cut_three(w);
    fs::remove_all(w.exe);
    w.Tick(10.0);
    w.Tick(70.0);
    CHECK(Until([&] { return w.Gets() == 5; }));  // the importer is there now, the upscaler is cut off
    cut(w);
    CHECK(starts_after(w, 20.0));
  }
  g_row = "download_wait_first_finished_all_the_same";  // the gate closed too late to cut it off: the second one has its 10 s
  {
    World w;
    w.get_deaf = true;
    w.get_waits_for = "doa2u";
    prepare(w);
    fs::remove_all(w.exe);
    CHECK(starts_after(w, 10.0));
    w.Tick(0.5, {.fight = true});
    w.get_go = true;
    w.WorkerEnds();
    w.Tick(0.5, {.fight = true});
    CHECK(w.Gets() == 1);
    w.Tick();
    w.Tick(9.9);
    CHECK(w.Gets() == 1);
    w.Tick(0.2);
    CHECK(Until([&] { return w.Gets() == 2; }));
  }
  g_row = "download_wait_after_an_import";  // the stopper closes the gate as well
  {
    World w;
    prepare(w);
    CHECK(starts_after(w, 10.0));
    w.job->Stopper()([] { return false; });
    w.WorkerEnds();
    w.Tick(1.0);
    CHECK(starts_after(w, 20.0));
  }
  g_row = "download_wait_player";  // what the player ends does not count
  {
    World w;
    prepare(w);
    CHECK(starts_after(w, 10.0));
    w.job->Want(false);
    w.WorkerEnds();
    w.Tick(1.0, {.fight = true});
    w.job->Want(true);
    w.Tick();
    CHECK(starts_after(w, 10.0));
  }
  for (const std::string how : {"stop", "setting"}) {  // the same, taken back before the download's thread has ended
    g_row = "download_wait_player_changes_his_mind_" + how;
    World w;
    w.get_deaf = true;
    prepare(w);
    CHECK(starts_after(w, 10.0));
    CHECK(Until([&] { return w.get_running == 1; }));
    if (how == "stop") {
      w.job->Stop();
      w.job->TryAgain();
    } else {
      w.job->Want(false);
      w.job->Want(true);
    }
    w.Tick(0.1);
    w.get_results["upscaler"].outcome = pkg::GetResult::Outcome::kCancelled;
    w.get_go = true;
    w.WorkerEnds();
    w.Tick(0.1, {.fight = true});
    w.get_go = false;
    w.get_deaf = false;
    w.Tick();
    CHECK(starts_after(w, 10.0));
    cut(w);  // the next one, which a gate cuts off, counts again
    CHECK(starts_after(w, 20.0));
  }
  g_row = "download_wait_again_after_a_gate";  // the gate cut it off, and "try again" forgets that too
  {
    World w;
    w.get_deaf = true;
    prepare(w);
    CHECK(starts_after(w, 10.0));
    CHECK(Until([&] { return w.get_running == 1; }));
    w.Tick(0.1, {.fight = true});
    w.job->TryAgain();
    w.get_results["upscaler"].outcome = pkg::GetResult::Outcome::kCancelled;
    w.get_go = true;
    w.WorkerEnds();
    w.Tick(0.1, {.fight = true});
    w.get_go = false;
    w.Tick();
    CHECK(starts_after(w, 10.0));
  }
  g_row = "download_wait_again_while_it_runs";  // "try again" beside a running download changes nothing for it
  {
    World w;
    prepare(w);
    CHECK(starts_after(w, 10.0));
    w.job->TryAgain();
    cut(w);
    CHECK(starts_after(w, 20.0));
  }
  g_row = "download_wait_after_resume";  // it stays as long as it was, and begins anew
  {
    World w;
    cut_three(w);
    w.Tick(75.0);
    w.job->Shutdown(milliseconds(0));
    w.job->Resume();
    w.Tick();
    CHECK(starts_after(w, 80.0));
  }
  g_row = "download_wait_offers_try_again";
  {
    World w;
    prepare(w);
    CHECK(!w.job->try_again_offered());
    CHECK(starts_after(w, 10.0));
    CHECK(!w.job->try_again_offered());
    cut(w);
    CHECK(!w.job->try_again_offered());  // the 10 s that every start needs
    w.Tick(9.9);
    CHECK(!w.job->try_again_offered());
    w.Tick(0.2);
    CHECK(w.job->state() == State::kWaiting && w.job->try_again_offered());
    w.Tick(0.1, {.fight = true});
    CHECK(!w.job->try_again_offered());  // pressing it would not start anything
    w.Tick();
    w.Tick(10.0);
    CHECK(w.job->try_again_offered());
    w.job->TryAgain();
    CHECK(!w.job->try_again_offered() && w.job->state() == State::kWaiting);
    w.Tick();
    CHECK(w.job->state() == State::kDownloading && Until([&] { return w.Gets() == 2; }));
  }
  g_row = "download_wait_hour";
  {
    World w;
    prepare(w);
    for (double t = 0; t < 3600; t += 12.0) {
      w.Tick(0.5);
      w.Tick(10.5);
      if (w.job->state() == State::kDownloading) CHECK(Until([&] { return w.get_running >= 1; }));
      w.Tick(0.5, {.fight = true});
      w.WorkerEnds();
      w.Tick(0.5, {.fight = true});
    }
    CHECK(w.Gets() == 1);
    CHECK_TEXT(w.job->Line(), kWaitingLine);
  }
}

static void TestOldLogs() {
  g_row = "old_logs";
  World w;
  const fs::path work = w.ud / "stages_work";
  const auto now = fs::file_time_type::clock::now();
  // the time counts, not the name
  const char* old[] = {"doa2u-upscale-9.log", "doa2u-upscale-8.log", "doa2u-upscale-again-2.log"};
  const char* kept[] = {"doa2u-upscale-1.log", "doa2u-upscale-2.log", "doa2u-upscale-3.log", "doa2u-upscale-4.log", "doa2u-upscale-5.log"};
  const char* others[] = {"doa2u-upscale-1.json", "doa2u-upscale-1.log.txt", "doa2u-stages-1.log", "x-doa2u-upscale-1.log", "upscale_notes.log",
                          "doa2u-upscale-.txt"};
  int n = 0;
  for (const char* name : old) {
    WriteFile(work / name, "x");
    fs::last_write_time(work / name, now - std::chrono::hours(100 - ++n));
  }
  for (const char* name : others) {
    WriteFile(work / name, "x");
    fs::last_write_time(work / name, now - std::chrono::hours(200));
  }
  for (const char* name : kept) {
    WriteFile(work / name, "x");
    fs::last_write_time(work / name, now - std::chrono::hours(20 - ++n));
  }
  fs::create_directories(work / "doa2u-upscale-folder.log");
  w.Start();
  const auto child = w.Run();
  for (const char* name : old) CHECK(!fs::exists(work / name));
  for (const char* name : kept) CHECK(fs::exists(work / name));
  for (const char* name : others) CHECK(fs::exists(work / name));
  CHECK(fs::is_directory(work / "doa2u-upscale-folder.log") && fs::exists(child->log));
#if defined(_WIN32)
  g_row = "old_log_held";  // it stays, and nothing else changes
  {
    World v;
    const fs::path there = v.ud / "stages_work";
    for (int i = 1; i <= 7; ++i) {
      const fs::path log = there / ("doa2u-upscale-" + std::to_string(i) + ".log");
      WriteFile(log, "x");
      fs::last_write_time(log, now - std::chrono::hours(20 - i));
    }
    const HANDLE held = CreateFileW((there / "doa2u-upscale-1.log").c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    v.Start();
    v.Run();
    CHECK(fs::exists(there / "doa2u-upscale-1.log") && !fs::exists(there / "doa2u-upscale-2.log") && fs::exists(there / "doa2u-upscale-3.log"));
    v.Tick();
    CHECK(v.job->state() == State::kRunning);
    CloseHandle(held);
  }
#endif
}

static void TestStuck() {
  const std::string line = "The upscaling of the DOA2U stages cannot be ended. Please restart the game.";
  const auto until = [](World& w, State state) {
    return Until([&] {
      w.Tick();
      return w.job->state() == state;
    });
  };
  for (const bool ready : {false, true}) {
    g_row = ready ? "stuck_after_ready" : "stuck_after_a_fight";
    World w;
    w.stubborn = true;
    w.stuck_after = milliseconds(60);
    w.Start();
    const auto child = w.Run();
    std::this_thread::sleep_for(milliseconds(150));
    w.Tick();
    CHECK(w.job->state() == State::kRunning);  // a child at work is not stuck, however long it takes
    if (ready) {
      child->Say("@result ready -\n");
      child->running = false;
    } else {
      w.Tick(1.0, {.fight = true});
    }
    CHECK(until(w, State::kRefused));
    CHECK_TEXT(w.job->Line(), line);
    CHECK(!w.job->try_again_offered());
    std::this_thread::sleep_for(milliseconds(150));
    w.Tick(1.0);
    CHECK(std::count_if(w.logs.begin(), w.logs.end(), [](const std::string& l) { return Has(l, "has not ended"); }) == 1);
    w.job->TryAgain();
    w.Tick(1000.0);
    CHECK(w.Children() == 1 && w.job->state() == State::kRefused);
    w.job->Want(false);
    CHECK_TEXT(w.job->Line(), "");
    w.job->Want(true);
    child->End(ready ? 0 : 1);  // it ends after all
    w.WorkerEnds();
    w.Tick();
    CHECK(w.job->state() == (ready ? State::kDone : State::kRunning));
  }
  g_row = "not_stuck_yet";
  {
    World w;
    w.stubborn = true;
    w.Start();
    w.Run();
    w.Tick(1.0, {.fight = true});
    std::this_thread::sleep_for(milliseconds(100));
    w.Tick(3600.0);
    CHECK(w.job->state() == State::kWaiting);
  }
}

static void TestResume() {
  g_row = "resume";  // a relaunch or an update that was called off
  {
    World w;
    w.Start();
    w.Run();
    CHECK(w.job->Shutdown(milliseconds(5000)));
    w.Tick(50.0);
    CHECK(w.job->state() == State::kOff);
    PutSet(w.ud / "stages" / "doa2u", {}, 3);
    const int reads = w.reads;
    w.job->Resume();
    w.Tick(50.0);
    CHECK(w.job->state() == State::kWaiting && w.reads == reads + 1);
    w.Tick(9.9);
    CHECK(w.job->state() == State::kWaiting);
    w.Tick(0.2);
    CHECK(w.job->state() == State::kRunning && Until([&] { return w.Children() == 2; }));
    w.job->Resume();  // without a Shutdown it does nothing
    w.Tick();
    CHECK(w.job->state() == State::kRunning && w.reads == reads + 1);
  }
  g_row = "resume_while_waiting";  // the files are looked at again
  {
    World w;
    w.Start();
    w.Tick();
    w.job->Shutdown(milliseconds(0));
    PutSet(w.ud / "stages" / "doa2u", kAllStages, 3);
    w.job->Resume();
    w.Tick();
    CHECK(w.job->state() == State::kDone);
  }
  g_row = "resume_beside_an_old_child";
  {
    World w;
    w.stubborn = true;
    w.Start();
    const auto child = w.Run();
    CHECK(!w.job->Shutdown(milliseconds(50)));
    w.job->Resume();
    w.Tick();
    w.Tick(20.0);
    CHECK(w.Children() == 1 && w.job->state() == State::kWaiting);
    child->End(1);
    w.WorkerEnds();
    w.Tick();
    CHECK(Until([&] { return w.Children() == 2; }));
  }
  g_row = "resume_keeps";  // a refusal, and the player's Stop
  {
    World w;
    w.Start();
    w.Finish(w.Run(), "KeyError: 3\n", 1);
    w.job->Shutdown(milliseconds(0));
    w.job->Resume();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kRefused);
    World v;
    v.Start();
    v.Tick();
    v.job->Stop();
    v.job->Shutdown(milliseconds(0));
    v.job->Resume();
    CHECK(v.Quiet());
    CHECK(v.job->state() == State::kOff && v.job->try_again_offered());
  }
  g_row = "want_while_shut_down";  // Resume goes by the setting as it is then
  {
    World w;
    w.Start();
    const auto child = w.Run();
    CHECK(w.job->Shutdown(milliseconds(5000)));
    w.job->Want(false);
    CHECK(w.job->state() == State::kOff);
    w.job->Resume();
    CHECK(w.Quiet());
    CHECK(w.Children() == 1 && w.job->state() == State::kOff);
    CHECK_TEXT(w.job->Line(), "");
    World v;
    v.job = std::make_unique<UpscaleJob>(v.setup, v.Effects());
    v.job->Shutdown(milliseconds(0));
    v.job->Want(true);
    CHECK(v.job->state() == State::kOff && v.Quiet());  // nothing starts before the Resume
    CHECK(v.reads == 0);
    v.job->Resume();
    v.Tick();
    CHECK(v.job->state() == State::kWaiting);
    v.Tick(10.0);
    CHECK(Until([&] { return v.Children() == 1; }));
  }
  g_row = "resume_waits_anew";  // the 10 s begin again, however long the gate was open before
  {
    World w;
    w.Start();
    w.Tick();
    w.Tick(9.0);
    w.job->Shutdown(milliseconds(0));
    w.job->Resume();
    w.Tick(5.0);
    w.Tick(9.9);
    CHECK(w.Children() == 0 && w.worker_ended);
    w.Tick(0.2);
    CHECK(Until([&] { return w.Children() == 1; }));
  }
}

static void TestOneTick() {
  g_row = "fight_for_one_tick_during_the_start";
  World w;
  auto fx = w.Effects();
  std::atomic<bool> inside{false}, go{false};
  const auto real = fx.start_job;
  fx.start_job = [&, real](const imp::JobRequest& r, std::string* e) {
    inside = true;
    while (!go) std::this_thread::sleep_for(milliseconds(1));
    return real(r, e);
  };
  w.job = std::make_unique<UpscaleJob>(w.setup, std::move(fx));
  w.job->Want(true);
  w.Tick();
  w.Tick(10.0);
  CHECK(Until([&] { return inside.load(); }));
  w.Tick(0.1, {.fight = true});
  w.Tick(0.1);
  CHECK(w.job->state() == State::kWaiting);
  go = true;
  CHECK(Until([&] { return w.worker_ended.load(); }));  // killed without another closed tick
  CHECK(w.Children() == 1 && w.Last()->kills >= 1);
}

// ---- The end of the game -------------------------------------------------------------------------------------------------------------
static void TestShutdown() {
  const auto after = [](World& w) {  // nothing starts any more
    w.job->Want(false);
    w.job->Want(true);
    w.job->TryAgain();
    CHECK(w.Quiet());
    CHECK(w.job->state() == State::kOff);
    CHECK_TEXT(w.job->Line(), "");
  };
  for (const char* name : {"off", "waiting", "running", "downloading", "done", "refused"}) {
    g_row = std::string("shutdown_") + name;
    const std::string state = name;
    World w;
    w.Pins();
    if (state == "downloading") fs::remove_all(w.exe / "upscaler");
    w.get_waits = true;
    w.Start();
    std::shared_ptr<Child> child;
    if (state == "waiting") w.Tick();
    if (state == "running" || state == "done" || state == "refused") child = w.Run();
    if (state == "done") w.Finish(child, "@result current -\n", 0);
    if (state == "refused") w.Finish(child, "x\n", 1);
    if (state == "downloading") {
      w.Tick();
      w.Tick(10.0);
      CHECK(Until([&] { return w.get_running == 1; }));
    }
    CHECK(w.job->Shutdown(state == "running" || state == "downloading" ? milliseconds(5000) : milliseconds(0)));
    if (state == "running") CHECK(child->kills >= 1 && child->destroyed && AnyHas(w.logs, "the upscaling was stopped"));
    if (state == "downloading") CHECK(w.get_cancels == 1);
    after(w);
    CHECK(w.job->Shutdown(milliseconds(0)));
  }
  g_row = "shutdown_never_ends";
  {
    World w;
    w.stubborn = true;
    w.Start();
    const auto child = w.Run();
    const auto start = Clock::now();
    CHECK(!w.job->Shutdown(milliseconds(100)));
    const auto took = Clock::now() - start;
    CHECK(took >= milliseconds(95) && took < std::chrono::seconds(5));
    const size_t logged = w.logs.size();
    w.job.reset();  // the app is gone, the worker is not
    child->End(1);
    w.WorkerEnds();
    CHECK(w.logs.size() == logged);
  }
  g_row = "destroyed_while_running";
  {
    World w;
    w.Start();
    const auto child = w.Run();
    w.job.reset();
    CHECK(child->kills >= 1);
    w.WorkerEnds();
  }
}

// ---- Progress and the time left --------------------------------------------------------------------------------------------------------
static void TestProgress() {
  g_row = "time_left";
  {
    World w;
    w.Start();
    const auto child = w.Run();
    const auto line = [&](double later, const std::string& says) {
      child->Say(says);
      w.Tick(later);
      return w.job->Line();
    };
    const std::string head = "Upscaling the DOA2U stages: ";
    // 44 were there from an earlier start. 40 in 60 s: 137 more in 205.5 s
    CHECK_TEXT(line(1.0, "@phase pictures\n"), kStartingLine);
    CHECK_TEXT(line(1.0, "@progress 44 221\n"), head + "44 of 221 textures");
    w.Tick(30.0);
    CHECK_TEXT(w.job->Line(), head + "44 of 221 textures");
    CHECK_TEXT(line(1.0, "@progress 48 221\n"), head + "48 of 221 textures");  // four are too few to go by
    CHECK_TEXT(line(29.0, "@progress 84 221\n"), head + "84 of 221 textures (about 3 minutes left)");
    w.Tick(20.0);  // between two lines it stays
    CHECK_TEXT(w.job->Line(), head + "84 of 221 textures (about 3 minutes left)");
    CHECK_TEXT(line(60.0, "@progress 220 221\n"), head + "220 of 221 textures (less than a minute left)");
    CHECK_TEXT(line(1.0, "@progress 221 221\n"), head + "221 of 221 textures");
    CHECK(w.job->state() == State::kRunning);
  }
  g_row = "the_set";  // the pictures are there, the stages are being built: no count, and no time that is left
  {
    World w;
    w.Start();
    const auto child = w.Run();
    const auto line = [&](double later, const std::string& says) {
      child->Say(says);
      w.Tick(later);
      return w.job->Line();
    };
    const std::string set = "Upscaling the DOA2U stages: putting the textures together";
    line(1.0, "@phase pictures\n@progress 0 221\n");
    line(60.0, "@progress 100 221\n");
    CHECK_TEXT(line(60.0, "@progress 221 221\n"), "Upscaling the DOA2U stages: 221 of 221 textures");
    CHECK_TEXT(line(1.0, "@phase set\n"), set);
    CHECK_TEXT(line(20.0, "@progress 223 228\n"), set);
    CHECK(w.job->state() == State::kRunning);
    w.Tick(1.0, {.fight = true});
    w.WorkerEnds();
    w.Tick(1.0, {.fight = true});
    w.stamp = "20261227-121212";
    w.Run();  // nothing of the one before, from the tick on that starts the next
    CHECK_TEXT(w.job->Line(), kStartingLine);
    w.Tick();
    CHECK_TEXT(w.job->Line(), kStartingLine);
  }
  g_row = "the_set_without_pictures";  // "current" ends at once, but a line may come before any count
  {
    World w;
    w.Start();
    w.Run()->Say("@phase set\n");
    w.Tick();
    CHECK_TEXT(w.job->Line(), "Upscaling the DOA2U stages: putting the textures together");
  }
  g_row = "time_left_of_the_next_child";  // nothing of the one before
  {
    World w;
    w.Start();
    const auto child = w.Run();
    child->Say("@progress 0 221\n");
    w.Tick();
    child->Say("@progress 100 221\n");
    w.Tick(60.0);
    CHECK(Has(w.job->Line(), "left)"));
    w.Tick(1.0, {.fight = true});
    w.WorkerEnds();
    w.Tick(1.0, {.fight = true});
    w.stamp = "20261227-121212";
    const auto next = w.Run();
    w.Tick();
    CHECK_TEXT(w.job->Line(), kStartingLine);
    next->Say("@progress 100 221\n");
    w.Tick(20.0);
    CHECK_TEXT(w.job->Line(), "Upscaling the DOA2U stages: 100 of 221 textures");
  }
}

int main(int argc, char** argv) {
  std::setvbuf(stdout, nullptr, _IONBF, 0);  // a run that is cut off still says what failed
  g_self = fs::absolute(argv[0]);
#if defined(_WIN32)
  // the real child of TestRealChild: it ends, what it started goes on
  if (argc > 1 && std::string(argv[1]) == "starter") {
    std::printf(GetPriorityClass(GetCurrentProcess()) == BELOW_NORMAL_PRIORITY_CLASS ? "low\n" : "not low\n");
    return _spawnl(_P_NOWAIT, argv[0], argv[0], "sleeper", nullptr) == -1 ? 1 : 0;
  }
#endif
  if (argc > 1) std::this_thread::sleep_for(std::chrono::seconds(30));
  if (argc > 1) return 0;
  TestOpenGate();
  TestClosedGate();
  TestSlowEnd();
  TestOneTick();
  TestUnread();
  TestDownloadsWait();
  TestOldLogs();
  TestStuck();
  TestResume();
  TestUnwrittenBesideAnOldOne();
  TestDue();
  TestWant();
  TestRealChild();
  TestEnds();
  TestReport();
  TestSavedRefusal();
  TestPackages();
  TestImport();
  TestShutdown();
  TestProgress();
  std::error_code ec;
  fs::remove_all(TempRoot(), ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
