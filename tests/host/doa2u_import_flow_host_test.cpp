// Host test for src/doa4_doa2u_import_flow.cpp (the DOA2U one-pick import's screen logic, plan Task 5a). Built and run
// by run_doa2u_import_flow_test.bat. The child process and the disc extract are fakes; the log is read with the REAL
// LogTail and ParseAtLine (src/doa4_doa2u_import_runner.cpp, linked): the fake job appends its scripted lines to a real
// file under a private temp folder, so the CR, torn-line and log_path() rows go through Task 3's code. The disc
// extract (doa4_doa2u_import_disc.cpp) is not linked: only its DiscResult type is used.
// Every FAIL line names its row. Last line: "PASSED: N checks, 0 failures" or "FAILED: N checks, M failures".

#define _CRT_SECURE_NO_WARNINGS  // getenv without the MSVC deprecation note

#include "../../src/doa4_doa2u_import_flow.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <fstream>
#include <map>
#include <mutex>
#include <stdexcept>
#include <thread>
#if defined(_WIN32)
#include <share.h>  // _SH_DENYRW
#endif

#include "../../src/doa4_doa2u_import_runner.h"
#include "../../src/doa4_doa2u_import_swap.h"
#include "../../src/doa4_gamefiles.h"  // Sha1Hex, for a ready marker
#include "../../src/doa4_utf8.h"

static int g_failures = 0;
static int g_checks = 0;
static const char* g_row = "";
// D2U_FLOW_TRACE=1 prints "ROW <name>" at each row's first check, so a crash can be placed (the mutant probe).
static const bool g_trace = [] {
  const char* v = std::getenv("D2U_FLOW_TRACE");
  return v && v[0] == '1';
}();
static const char* g_traced = nullptr;
static void TraceRow() {
  if (!g_trace || g_traced == g_row) return;
  g_traced = g_row;
  std::printf("ROW %s\n", g_row);
  std::fflush(stdout);
}
#define CHECK(cond)                                                            \
  do {                                                                         \
    TraceRow();                                                                \
    ++g_checks;                                                                \
    if (!(cond)) {                                                             \
      std::printf("FAIL [%s] %s:%d: %s\n", g_row, __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                                     \
      ++g_failures;                                                            \
    }                                                                          \
  } while (0)

using namespace doa4::doa2u_import;
namespace fs = std::filesystem;
using Lines = std::vector<std::string>;
using Clock = std::chrono::steady_clock;

static void CheckLinesAt(int line, const char* what, const Lines& actual, const Lines& expected) {
  TraceRow();
  ++g_checks;
  if (actual == expected) return;
  ++g_failures;
  std::printf("FAIL [%s] %s:%d: %s\n  actual (%zu):\n", g_row, __FILE__, line, what, actual.size());
  for (const auto& l : actual) std::printf("    [%s]\n", l.c_str());
  std::printf("  expected (%zu):\n", expected.size());
  for (const auto& l : expected) std::printf("    [%s]\n", l.c_str());
  std::fflush(stdout);
}
#define CHECK_LINES(actual, expected) CheckLinesAt(__LINE__, #actual, (actual), (expected))

static std::string S(std::string_view v) { return std::string(v); }
static bool Has(const std::string& hay, std::string_view needle) { return hay.find(needle) != std::string::npos; }
static bool AnyHas(const Lines& lines, std::string_view needle) {
  for (const auto& l : lines) {
    if (Has(l, needle)) return true;
  }
  return false;
}

static fs::path TempRoot() {
  static const fs::path root =
      fs::temp_directory_path() /
      ("d2u_t5_flow_" + std::to_string(Clock::now().time_since_epoch().count()));
  return root;
}
static int g_folder = 0;
// A fresh folder per row (made at the start of the row, never reused).
static fs::path Fresh(const std::string& what) {
  const fs::path p = TempRoot() / (std::to_string(++g_folder) + "_" + what);
  fs::create_directories(p);
  return p;
}
static void WriteFile(const fs::path& p, const std::string& bytes) {
  // A stub's empty or relative path: never written (it would land in the current folder), nothing may throw; the
  // checks after it report.
  if (p.empty() || p.is_relative()) return;
  std::error_code ec;
  fs::create_directories(p.parent_path(), ec);
  std::ofstream f(p, std::ios::binary);
  f << bytes;
}
// <root>/exe with python.exe in place (or not). The rows that use it without setting Fake::pin keep their meaning after
// the importer download (plan Task 3): Effects::pin is nullopt by default, which is a self-built exe (P2), and Decide
// then reads python.exe alone, as Start did before. A release exe (pin set) also needs the marker (MakeReleaseEnv).
static fs::path MakeExe(const fs::path& root, bool with_python = true) {
  const fs::path exe = root / "exe";
  fs::create_directories(exe / "doa2u" / "importer");
  if (with_python) WriteFile(PythonExe(exe), "MZ");
  return exe;
}

// The test pin's content_id, another one, and the marker the asset tool writes (spec 4.1; ReadMarker reads it).
static const std::string kPinId = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
static const std::string kOtherId = "fedcba9876543210fedcba9876543210fedcba9876543210fedcba9876543210";
static std::string MarkerJson(const std::string& content_id, int library_version = 4) {
  return "{\"content_id\": \"" + content_id + "\", \"library_version\": " + std::to_string(library_version) + "}\n";
}
// What a finished download leaves (SwapIn): <exe>/doa2u with the marker and python.exe.
// An `old` one is from before the command `stages`.
static void InstallImporter(const fs::path& exe, const std::string& content_id, bool old = false) {
  if (!old && !fs::exists(BundledStagesFile(exe))) WriteFile(BundledStagesFile(exe), "{\"stages_version\": 1}\n");
  WriteFile(exe / "doa2u" / "importer.json", MarkerJson(content_id));
  WriteFile(PythonExe(exe), "MZ");
}

// ---- The fake job ------------------------------------------------------------------------------------------------------
struct JobState {
  std::atomic<int> kills{0};
  std::atomic<int> running_calls{0};
  std::atomic<bool> release{false};
  std::atomic<bool> destroyed{false};
};

// Contract (ChildJob, runner.h): running() is true while the process runs; exit_code() is its code once ended
// (kKilledExitCode after a kill); log_path() is the file the job created. The fake appends chunks[i] to log_path() at
// its i-th running() call (true), and then ends (false) with `exit`. until_kill: after its chunks it keeps running
// until it has been killed `kills_needed` times (then exit kKilledExitCode) or the test sets release (then `exit`); a
// safety end at 4 s keeps a mutant from hanging the run.
struct FakeJob : Job {
  std::shared_ptr<JobState> st;
  fs::path log;
  std::vector<std::string> chunks;
  int exit = 0;
  bool until_kill = false;
  int kills_needed = 1;
  mutable size_t next = 0;
  std::function<void()> writes;  // called at the first running() call: the files the importer leaves (N, M, its report)
  fs::path marker;  // OP-SDD39 (A I-1): non-empty: the first running() call writes it, as importer.py's write_ready
  Clock::time_point safety = Clock::now() + std::chrono::seconds(4);
  ~FakeJob() override { st->destroyed = true; }
  bool running() const override {
    if (++st->running_calls == 1) {
      if (writes) writes();
      if (!marker.empty()) WriteFile(marker, "0123456789abcdef0123456789abcdef01234567\n");
    }
    if (next < chunks.size()) {
      std::ofstream f(log, std::ios::binary | std::ios::app);
      f << chunks[next++];
      return true;
    }
    if (!until_kill) return false;
    if (st->kills.load() >= kills_needed) return false;
    if (st->release.load() || Clock::now() > safety) return false;
    return true;
  }
  int exit_code() const override {
    if (until_kill && st->kills.load() >= kills_needed) return int(kKilledExitCode);
    return exit;
  }
  void Kill() override { ++st->kills; }
  fs::path log_path() const override { return log; }
};

struct Fake {
  std::deque<std::optional<fs::path>> isos, folders;
  std::vector<fs::path> dialog_starts;
  std::vector<bool> pending_calls;
  std::vector<fs::path> source_calls;
  Lines logs;
  std::mutex m;  // the worker's effects
  std::vector<JobRequest> requests;        // of the costumes
  std::vector<JobRequest> stage_requests;  // of the command `stages`
  std::vector<std::string> order;          // "extract", "start", "stages"
  // the job of `stages`, which follows the costumes: its lines are those of stages/run.py
  std::vector<std::string> stage_chunks = {"@phase stages\n@progress 1 330\n@progress 330 330\n@result ok /r/stages.json\n"};
  int stage_exit = 0;
  bool stage_until_kill = false, stage_null = false;
  std::function<void()> stage_writes;
  std::shared_ptr<JobState> stage_job = std::make_shared<JobState>();
  // the job of the costumes
  std::vector<std::string> chunks;
  int exit = 0;
  bool until_kill = false;
  int kills_needed = 1;
  std::string log_suffix;  // the job creates <stem><suffix>.log instead of the requested name
  std::function<void()> writes;  // FakeJob::writes
  fs::path marker;         // the job writes it at its first running() call (FakeJob::marker)
  bool start_throw = false, start_null = false;
  std::shared_ptr<JobState> job = std::make_shared<JobState>();
  // the disc
  int extracts = 0;
  std::function<void()> on_extract;
  fs::path extract_image, extract_target;
  DiscResult disc;
  bool extract_saw_cancel_fn = false;
  bool extract_wait_cancel = false;  // the fake polls cancelled() until true (3 s safety), then kCancelled
  std::atomic<bool> extract_started{false}, extract_saw_cancel{false};
  std::atomic<int> post_count{0};
  std::vector<fs::path> free_paths;  // free_bytes' arguments (UI thread)
  // the rest
  bool swap = true;
  std::optional<uint64_t> free;  // nullopt: plenty
  bool windows = true;
  // threading
  bool defer = false;
  std::vector<std::function<void()>> queued;
  bool real_thread = false;
  std::thread thread;
  bool defer_posts = false;
  std::mutex posts_mutex;
  std::deque<std::function<void()>> posts;
  int run_asyncs = 0;
  // the clock (now_s): each read takes the front of times while it has any, else returns t and moves t on by step;
  // reads counts them
  std::deque<double> times;
  double t = 1000.0, step = 60.0;
  int reads = 0;
  std::function<void()> after_post;  // inline posts only: called after each one ran
  // the importer download (Task 3). Contract (doa2u_importer::GetImporter, get.h): called on the worker with the exe
  // folder and the pin; reports progress (kDownload bytes, then kUnpack entries) through `progress`; reads cancelled();
  // returns one GetResult; on kOk the new doa2u (marker naming pin.content_id, python.exe) is in place. The fake posts
  // get_posts in order, then: throws (get_throw), or polls cancelled() (get_wait_cancel, 3 s safety) and returns
  // kCancelled, or returns get_result, writing the marker and python.exe first when get_install and kOk.
  std::optional<doa4::doa2u_importer::Pin> pin;  // Effects::pin (nullopt: self-built)
  fs::path exe_folder;                           // Effects::exe_folder (DownloadNote)
  int gets = 0;
  fs::path get_exe;
  doa4::doa2u_importer::Pin get_pin;
  bool get_saw_cancel_fn = false, get_saw_progress_fn = false;
  std::vector<doa4::doa2u_importer::GetProgress> get_posts;
  doa4::doa2u_importer::GetResult get_result = [] {
    doa4::doa2u_importer::GetResult r;
    r.outcome = doa4::doa2u_importer::GetResult::Outcome::kOk;
    r.downloaded = true;  // GetImporter's kOk after a real download (false: already in place, text fix N1a)
    return r;
  }();
  bool get_throw = false, get_wait_cancel = false, get_install = false, get_install_old = false;
  std::atomic<bool> get_started{false}, get_saw_cancel{false};
  std::map<fs::path, uint64_t> free_by;  // free_bytes by folder, before `free`
  // Effects::stop_upscaler. Contract (UpscaleJob::Stopper): on the worker; true when the upscaling is gone, false after its bound or
  // once `cancelled` says so.
  std::function<bool(const std::function<bool()>&)> stop;
  bool upscaled = false;  // Effects::wants_upscaled. false: the rows about anything else need no kept files

  ~Fake() {
    job->release = true;
    stage_job->release = true;
    if (thread.joinable()) thread.join();
  }

  Effects Make() {
    Effects e;
    e.wants_upscaled = [this] { return upscaled; };
    e.pick_iso = [this](const fs::path& start) {
      dialog_starts.push_back(start);
      if (isos.empty()) return std::optional<fs::path>();
      auto r = isos.front();
      isos.pop_front();
      return r;
    };
    e.pick_folder = [this](const fs::path& start) {
      dialog_starts.push_back(start);
      if (folders.empty()) return std::optional<fs::path>();
      auto r = folders.front();
      folders.pop_front();
      return r;
    };
    e.start_job = [this](const JobRequest& req, std::string* error) -> std::unique_ptr<Job> {
      std::lock_guard<std::mutex> lock(m);
      if (std::find(req.args.begin(), req.args.end(), L"stages") != req.args.end()) {
        stage_requests.push_back(req);
        order.push_back("stages");
        if (stage_null) {
          if (error) *error = "CreateProcessW failed (5)";
          return nullptr;
        }
        auto j = std::make_unique<FakeJob>();
        j->st = stage_job;
        j->log = req.log;
        j->chunks = stage_chunks;
        j->exit = stage_exit;
        j->until_kill = stage_until_kill;
        j->writes = stage_writes;
        return j;
      }
      requests.push_back(req);
      order.push_back("start");
      if (start_throw) throw std::runtime_error("bad path text");
      if (start_null) {
        if (error) *error = "CreateProcessW failed (2)";
        return nullptr;
      }
      auto j = std::make_unique<FakeJob>();
      j->st = job;
      j->log = log_suffix.empty() ? req.log
                                  : req.log.parent_path() / (req.log.stem().string() + log_suffix + ".log");
      j->chunks = chunks;
      j->exit = exit;
      j->until_kill = until_kill;
      j->kills_needed = kills_needed;
      j->writes = writes;
      j->marker = marker;
      return j;
    };
    e.extract_disc = [this](const fs::path& image, const fs::path& target, std::function<bool()> cancelled,
                            std::function<void(uint64_t, uint64_t)> progress) {
      {
        std::lock_guard<std::mutex> lock(m);
        ++extracts;
        order.push_back("extract");
        extract_image = image;
        extract_target = target;
        extract_saw_cancel_fn = bool(cancelled);
      }
      if (on_extract) on_extract();
      if (progress) progress(50, 100);
      if (extract_wait_cancel) {
        // the real extract asks cancelled() before each chunk (disc.h): poll it, with a 3 s safety end
        extract_started = true;
        const auto end = Clock::now() + std::chrono::seconds(3);
        while (Clock::now() < end) {
          if (cancelled && cancelled()) {
            extract_saw_cancel = true;
            DiscResult r;
            r.outcome = DiscResult::kCancelled;
            return r;
          }
          std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
      }
      return disc;
    };
    e.run_async = [this](std::function<void()> work) {
      ++run_asyncs;
      if (real_thread) {
        if (thread.joinable()) thread.join();
        thread = std::thread(std::move(work));
      } else if (defer) {
        queued.push_back(std::move(work));
      } else {
        work();
      }
    };
    e.post = [this](std::function<void()> fn) {
      ++post_count;
      if (defer_posts || real_thread) {
        std::lock_guard<std::mutex> lock(posts_mutex);
        posts.push_back(std::move(fn));
      } else {
        fn();
        if (after_post) after_post();
      }
    };
    e.now_s = [this] {
      ++reads;
      if (!times.empty()) {
        const double x = times.front();
        times.pop_front();
        return x;
      }
      const double r = t;
      t += step;
      return r;
    };
    e.save_pending = [this](bool p) {
      pending_calls.push_back(p);
      return std::string();
    };
    e.save_source = [this](const fs::path& p) {
      source_calls.push_back(p);
      return std::string();
    };
    e.swap_done = [this] { return swap; };
    e.free_bytes = [this](const fs::path& p) -> std::optional<uint64_t> {
      free_paths.push_back(p);
      const auto it = free_by.find(p);
      if (it != free_by.end()) return it->second;
      return free ? *free : uint64_t(1) << 40;
    };
    e.pin = pin;
    e.exe_folder = exe_folder;
    if (stop) {
      e.stop_upscaler = [this](const std::function<bool()>& cancelled) {
        {
          std::lock_guard<std::mutex> lock(m);
          order.push_back("stop");
        }
        return stop(cancelled);
      };
    }
    e.get_importer = [this](const fs::path& exe, const doa4::doa2u_importer::Pin& p,
                            const std::function<bool()>& cancelled,
                            const std::function<void(const doa4::doa2u_importer::GetProgress&)>& progress) {
      using GR = doa4::doa2u_importer::GetResult;
      {
        std::lock_guard<std::mutex> lock(m);
        ++gets;
        order.push_back("get");
        get_exe = exe;
        get_pin = p;
        get_saw_cancel_fn = bool(cancelled);
        get_saw_progress_fn = bool(progress);
      }
      for (const auto& gp : get_posts) {
        if (progress) progress(gp);
      }
      if (get_throw) throw std::runtime_error("boom");
      if (get_wait_cancel) {
        get_started = true;
        const auto end = Clock::now() + std::chrono::seconds(3);
        while (Clock::now() < end) {
          if (cancelled && cancelled()) {
            get_saw_cancel = true;
            GR r;
            r.outcome = GR::Outcome::kCancelled;
            return r;
          }
          std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
      }
      if (get_install && get_result.outcome == GR::Outcome::kOk) InstallImporter(exe, p.content_id, get_install_old);
      return get_result;
    };
    e.stamp = [] { return std::string("20261128-150000"); };
    e.log = [this](const std::string& line) { logs.push_back(line); };
    e.windows = windows;
    e.poll_ms = 1;
    return e;
  }

  void RunQueued() {
    auto q = std::move(queued);
    queued.clear();
    for (auto& w : q) w();
  }
  void Pump() {
    for (;;) {
      std::function<void()> fn;
      {
        std::lock_guard<std::mutex> lock(posts_mutex);
        if (posts.empty()) return;
        fn = std::move(posts.front());
        posts.pop_front();
      }
      fn();
    }
  }
  // Pumps posts until the flow shows a result (or 5 s pass).
  bool PumpUntilResult(Flow& flow) {
    const auto end = Clock::now() + std::chrono::seconds(5);
    while (Clock::now() < end) {
      Pump();
      if (flow.stage() == Stage::kResult) return true;
      std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    return false;
  }
};

static const std::string kReadyScript =
    "@phase checking\n@phase templates\n@phase converting\n@progress 0 10\n@progress 3 10\nplain line\n"
    "@progress 10 10\n@phase planning\n@phase writing\n@phase ready\n@result ready C:/ud/r.json\n";
// The same over four polls, so the worker posts the states between.
static const std::vector<std::string> kReadyChunks = {
    "@phase checking\n@phase templates\n", "@phase converting\n@progress 0 10\n",
    "@progress 3 10\nplain line\n@progress 10 10\n",
    "@phase planning\n@phase writing\n@phase ready\n@result ready C:/ud/r.json\n"};

// One folder-source run, everything inline. Returns the flow's result (nullopt if none).
struct Env {
  fs::path root, exe, ud, game, src;
};
static Env MakeEnv(const std::string& what) {
  Env e;
  e.root = Fresh(what);
  e.exe = MakeExe(e.root);
  WriteFile(BundledStagesFile(e.exe), "{}\n");  // the importer knows `stages`, its version is not known
  e.ud = e.root / "ud";
  fs::create_directories(e.ud);
  e.game = e.root / "game";
  fs::create_directories(e.game);
  e.src = e.root / "doa2u src";
  fs::create_directories(e.src);
  return e;
}

// What an import needs when both costumes and stages are due.
static constexpr uint64_t kBothPeaks = kImportPeakBytes + kStagePeakBytes;

static fs::path LogOf(const Env& e) { return e.ud / "costumes_work" / "doa2u-import-20261128-150000.log"; }

// ---- Pure parts ----------------------------------------------------------------------------------------------------------
// constraints.md "Exact player texts", copied here as literals (the rows below compare against the constants).
static void TestTexts() {
  g_row = "texts";
  CHECK(kSectionTitle ==
        "DOA2U (NTSC) costumes and stages (optional): needs your own NTSC copy of Dead or Alive 2 Ultimate");
  CHECK(kReadyLine == "The DOA2U costumes are ready. They are put in place when the game next starts.");
  CHECK(kRestartLine == "Restart the game to use them.");
  CHECK(kCancelledLine == "Import cancelled. Nothing was changed.");
  CHECK(kWrongDoa2uLine ==
        "This folder or disc is not a DOA2U copy the costumes can be built from. Nothing was changed.");
  CHECK(kGameFilesDifferLine ==
        "Your DOA4 game files are not a version the DOA2U costumes are built from. Nothing was changed.");
  CHECK(kMissingImporterLine ==
        "The DOA2U importer files are missing from this folder. Self-built games need the doa2u folder from "
        "tools/doa2u_stage.py.");  // spec 4.5 (importer download): a self-built exe's text
  CHECK(kUnsupportedLine == "The DOA2U import runs on Windows only for now.");
  CHECK(kReimportLine == "These costumes were built by an older importer. Import them again to get the newest ones.");
  CHECK(kBusyText == "Wait for the DOA2U import to finish first.");
  CHECK(kAsciiLimitLine == "The DOA2U import cannot use a folder whose name has letters outside English yet.");
  CHECK(kOfferAgainButton == "Import the DOA2U costumes and stages again");
  CHECK(kOfferSkipButton == "Start without importing");
  CHECK(kChosenPrefix == "Your DOA2U copy: ");
  CHECK(kRestartEarlierLine == "An earlier import is finished and waits. Restart the game to use it.");
  CHECK(kCostumesCurrentLine == "Your DOA2U costumes are up to date.");
  CHECK(kStagesCurrentLine == "Your DOA2U stages are up to date.");
  CHECK(kStagesReadyLine == "The three DOA2U stages are ready. They will be in the offline stage list.");
  CHECK(kNewStagesLine == "New: three DOA2U stages. Import again to add them. Your costumes stay.");
  CHECK(kUpdateStagesButton == "Update the DOA2U stages");
  CHECK(kUpdatingLine == "The DOA2U stages are made again from the files of your last import. No disc is needed.");
  CHECK(kImportPeakBytes == 3221225472ull);
  CHECK(kDiscExtractBytes == 4387241984ull);
}

// 5b fix 1 (M6): the first input is `lobby` (KindOf == kLobby: no session and no DOA4_NP run), no longer `session`.
static void TestDecideStartup() {
  g_row = "decide_startup";
  for (int l = 0; l < 2; ++l) {
    for (int p = 0; p < 2; ++p) {
      for (int f = 0; f < 2; ++f) CHECK(DecideStartup(l, p, f).offer == (l && p && !f));
    }
  }
  CHECK(DecideStartup(true, true, false).offer);
  g_row = "decide_startup_match_process";  // a session, record or replay process with pending set: no offer
  CHECK(!DecideStartup(false, true, false).offer);
  g_row = "start_allowed_lobby_only";
  CHECK(StartAllowed(true));
  CHECK(!StartAllowed(false));
}

static void TestFormatMB() {
  g_row = "format_mb";
  CHECK(FormatMB(0) == "0 MB");
  CHECK(FormatMB(1) == "1 MB");
  CHECK(FormatMB(uint64_t(1) << 20) == "1 MB");
  CHECK(FormatMB((uint64_t(1) << 20) + 1) == "2 MB");
  CHECK(FormatMB(kImportPeakBytes) == "3072 MB");
  CHECK(FormatMB(kImportPeakBytes + kDiscExtractBytes) == "7256 MB");
}

static void TestOutcomeForRefusal() {
  g_row = "outcome_for_refusal";
  CHECK(OutcomeForRefusal("wrong-doa2u") == Outcome::kWrongDoa2u);
  CHECK(OutcomeForRefusal("doa4-files-differ") == Outcome::kGameFilesDiffer);
  CHECK(OutcomeForRefusal("no-space") == Outcome::kNoSpace);
  CHECK(OutcomeForRefusal("no-write") == Outcome::kNoWriteAccess);
  CHECK(OutcomeForRefusal("read-error") == Outcome::kReadError);
  CHECK(OutcomeForRefusal("locked") == Outcome::kFailed);
  CHECK(OutcomeForRefusal("no-lock") == Outcome::kFailed);
  CHECK(OutcomeForRefusal("other") == Outcome::kFailed);
  CHECK(OutcomeForRefusal("ascii-limit") == Outcome::kFailed);  // not a code today
  CHECK(OutcomeForRefusal("") == Outcome::kFailed);
}

static ChildLines LinesOf(const std::vector<std::string>& lines) {
  ChildLines c;
  for (const auto& l : lines) c.Add(l);
  return c;
}

static void TestChildLines() {
  g_row = "child_lines";
  ChildLines c = LinesOf({"@phase converting", "@progress 3 512", "Traceback (most recent call last):",
                          "@weird thing", "ValueError: bad"});
  CHECK(c.progress.step == Progress::Step::kImporter);
  CHECK(c.progress.phase == "converting");
  CHECK(c.progress.done == 3 && c.progress.total == 512);
  CHECK(c.last_plain == "ValueError: bad");
  CHECK(!c.result_seen && !c.refused);
  c.Add("@refused other the import stopped while x (y)");
  c.Add("@result failed -");
  CHECK(c.refused && c.refused_code == "other" && c.refused_text == "the import stopped while x (y)");
  CHECK(c.result_seen && c.result_word == "failed" && c.report.empty());  // "-" is no report
  // the plain line is kept to 300 bytes
  ChildLines big = LinesOf({std::string(1000, 'x')});
  CHECK(big.last_plain.size() == 300);
  // one CR is stripped (ParseAtLine), so a CRLF @result still counts
  ChildLines cr = LinesOf({"@result ready C:/ud/r.json\r"});
  CHECK(cr.result_seen && cr.result_word == "ready" && cr.report == "C:/ud/r.json");
}

static void TestJudgeChild() {
  g_row = "judge_child";
  const ChildLines ready = LinesOf({"@phase ready", "@result ready C:/ud/r.json"});
  Result r = JudgeChild(ready, 0, false);
  CHECK(r.outcome == Outcome::kReady);
  CHECK(r.report == fs::path("C:/ud/r.json"));
  // the line alone is not enough: exit 1 after @result ready
  r = JudgeChild(ready, 1, false);
  CHECK(r.outcome == Outcome::kFailed);
  CHECK(r.detail == "the importer ended with exit code 1");
  // ready + exit 0 wins over a cancel that came too late
  CHECK(JudgeChild(ready, 0, true).outcome == Outcome::kReady);
  // no @result, exit 0
  r = JudgeChild(LinesOf({"@phase converting"}), 0, false);
  CHECK(r.outcome == Outcome::kFailed);
  CHECK(r.detail == "the importer ended without a result");
  // a traceback: exit 1, no @refused, no @result
  r = JudgeChild(LinesOf({"Traceback (most recent call last):", "ModuleNotFoundError: No module named 'x'"}), 1,
                 false);
  CHECK(r.outcome == Outcome::kFailed);
  CHECK(r.detail == "the importer ended with exit code 1: ModuleNotFoundError: No module named 'x'");
  // refused
  r = JudgeChild(LinesOf({"@refused wrong-doa2u D:/x: not DOA2U", "@result failed -"}), 1, false);
  CHECK(r.outcome == Outcome::kWrongDoa2u);
  CHECK(r.detail == "D:/x: not DOA2U");
  r = JudgeChild(LinesOf({"@refused locked C:/ud/costumes_work/doa2u.lock: held", "@result failed C:/r.json"}), 1,
                 false);
  CHECK(r.outcome == Outcome::kFailed);
  CHECK(r.detail == "C:/ud/costumes_work/doa2u.lock: held");
  CHECK(r.report == fs::path("C:/r.json"));
  // a cancel: killed, or anything but ready + 0
  CHECK(JudgeChild(LinesOf({"@phase converting"}), int(kKilledExitCode), true).outcome == Outcome::kCancelled);
  CHECK(JudgeChild(LinesOf({"@refused other x", "@result failed -"}), 1, true).outcome == Outcome::kCancelled);
  // M6: a @result failed line is named, with its report and the exit code
  r = JudgeChild(LinesOf({"@phase checking", "@result failed C:/ud/f.json"}), 0, false);
  CHECK(r.outcome == Outcome::kFailed);
  CHECK(r.detail == "the importer reported a failed run (report C:/ud/f.json)");
  CHECK(r.report == fs::path("C:/ud/f.json"));
  r = JudgeChild(LinesOf({"@result failed -", "plain"}), 1, false);
  CHECK(r.detail == "the importer reported a failed run, exit code 1");
  // a big exit code is written in hex
  r = JudgeChild(LinesOf({}), int(kKilledExitCode), false);
  CHECK(r.outcome == Outcome::kFailed);
  CHECK(r.detail == "the importer ended with exit code 0xC000013A");
}

static void TestResultLines() {
  g_row = "result_lines";
  const fs::path ud = doa4::PathFromUtf8("C:/Users/p/ud \xC3\x9Cn\xC3\xAF");
  const std::string uds = doa4::Utf8(ud);
  auto lines = [&](Outcome o, std::string detail = {}) {
    Result r;
    r.outcome = o;
    r.detail = std::move(detail);
    return ResultLinesFor(r, ud);
  };
  CHECK_LINES(lines(Outcome::kRunning), Lines{});
  CHECK_LINES(lines(Outcome::kReady), (Lines{S(kReadyLine), S(kRestartLine)}));
  {
    Result r;
    r.outcome = Outcome::kReady;
    r.old_bytes = (uint64_t(1) << 20) + 1000;
    r.old_folders = 2;
    CHECK_LINES(ResultLinesFor(r, ud),
                (Lines{S(kReadyLine), S(kRestartLine),
                       "Earlier DOA2U costume copies in " + doa4::Utf8(ud / "costumes_old") + " take 2 MB."}));
  }
  CHECK_LINES(lines(Outcome::kCancelled), Lines{S(kCancelledLine)});
  CHECK_LINES(lines(Outcome::kWrongDoa2u, "x"), Lines{S(kWrongDoa2uLine)});
  CHECK_LINES(lines(Outcome::kGameFilesDiffer, "x"), Lines{S(kGameFilesDifferLine)});
  {
    Result r;
    r.outcome = Outcome::kNoSpace;
    r.bytes_needed = kImportPeakBytes;
    r.bytes_free = (uint64_t(100) << 20);
    CHECK_LINES(ResultLinesFor(r, ud),
                Lines{"Needs 3072 MB free in " + uds + "; 100 MB free. Nothing was changed."});
  }
  CHECK_LINES(lines(Outcome::kNoSpace, "C:/ud/costumes_work/doa2u.new: disk full"),
              Lines{"Not enough free space in " + uds +
                    " (C:/ud/costumes_work/doa2u.new: disk full). Nothing was changed."});
  CHECK_LINES(lines(Outcome::kNoWriteAccess, "E:/exe/doa2u/engine/_internal/data: denied"),
              Lines{"A file the import needs cannot be written (E:/exe/doa2u/engine/_internal/data: denied). "
                    "Nothing was changed."});
  CHECK_LINES(lines(Outcome::kReadError, "datahdd.afs"),
              Lines{"The DOA2U files could not be read (datahdd.afs). Nothing was changed."});
  CHECK_LINES(lines(Outcome::kMissingImporter), Lines{S(kMissingImporterLine)});
  CHECK_LINES(lines(Outcome::kUnsupported), Lines{S(kUnsupportedLine)});
  CHECK_LINES(lines(Outcome::kAsciiLimit), Lines{S(kAsciiLimitLine)});
  CHECK_LINES(lines(Outcome::kFailed, "the importer ended with exit code 1"),
              Lines{"The DOA2U import failed (the importer ended with exit code 1). Nothing was changed."});
  {
    Result r;
    r.outcome = Outcome::kFailed;
    r.detail = "the importer ended with exit code 1";
    r.log = ud / "costumes_work" / "doa2u-import-x.log";
    CHECK_LINES(ResultLinesFor(r, ud),
                (Lines{"The DOA2U import failed (the importer ended with exit code 1). Nothing was changed.",
                       "Log: " + doa4::Utf8(r.log)}));
  }
  CHECK_LINES(lines(Outcome::kFailed),
              Lines{"The DOA2U import failed. Nothing was changed."});
  // every outcome has a name
  for (Outcome o : {Outcome::kRunning, Outcome::kReady, Outcome::kCancelled, Outcome::kWrongDoa2u,
                    Outcome::kGameFilesDiffer, Outcome::kNoSpace, Outcome::kNoWriteAccess, Outcome::kReadError,
                    Outcome::kMissingImporter, Outcome::kUnsupported, Outcome::kAsciiLimit, Outcome::kFailed,
                    Outcome::kDownloadFailed, Outcome::kUnpackFailed, Outcome::kKeptInstalled}) {
    CHECK(OutcomeName(o).size() > 1 && OutcomeName(o)[0] == 'k' && OutcomeName(o) != "kUnknown");
  }
  CHECK(OutcomeName(Outcome::kGameFilesDiffer) == "kGameFilesDiffer");
  CHECK(OutcomeName(Outcome::kDownloadFailed) == "kDownloadFailed");
  CHECK(OutcomeName(Outcome::kUnpackFailed) == "kUnpackFailed");

  // the importer download's two outcomes (spec 4.4, verbatim) and kNoSpace naming the game folder (P7)
  g_row = "result_lines_download";
  {
    Result r;
    r.outcome = Outcome::kDownloadFailed;
    r.detail = "HTTP 500";
    r.asset = "DOA2U-importer-abcdef012345.zip";
    r.cause = doa4::doa2u_importer::FailCause::kNetwork;
    CHECK_LINES(ResultLinesFor(r, ud),
                Lines{"The DOA2U importer could not be downloaded (HTTP 500). Check your connection, then start the "
                      "DOA2U import again. Or download DOA2U-importer-abcdef012345.zip from the release page, delete "
                      "the old doa2u folder beside dead_or_alive_4.exe if there is one, and unzip the file so that the "
                      "doa2u folder sits beside dead_or_alive_4.exe."});
    // text fix T1: a kDownloadFailed Result without a class (none is built outside GetImporter today) gets the
    // unexpected class's advice
    r.cause = doa4::doa2u_importer::FailCause::kNone;
    CHECK_LINES(ResultLinesFor(r, ud),
                Lines{"The DOA2U importer could not be downloaded (HTTP 500). Start the DOA2U import again. If it "
                      "fails again, download DOA2U-importer-abcdef012345.zip from the release page, delete the old "
                      "doa2u folder beside dead_or_alive_4.exe if there is one, and unzip the file so that the doa2u "
                      "folder sits beside dead_or_alive_4.exe."});
    r.cause = doa4::doa2u_importer::FailCause::kPathTooLong;  // an unpack cause on a download failure: the same
    CHECK_LINES(ResultLinesFor(r, ud),
                Lines{"The DOA2U importer could not be downloaded (HTTP 500). Start the DOA2U import again. If it "
                      "fails again, download DOA2U-importer-abcdef012345.zip from the release page, delete the old "
                      "doa2u folder beside dead_or_alive_4.exe if there is one, and unzip the file so that the doa2u "
                      "folder sits beside dead_or_alive_4.exe."});
    r.cause = doa4::doa2u_importer::FailCause::kNone;
    r.outcome = Outcome::kUnpackFailed;
    r.detail = "doa2u/engine/x.dll: a link";
    r.asset.clear();
    CHECK_LINES(ResultLinesFor(r, ud),
                Lines{"The DOA2U importer download could not be unpacked (doa2u/engine/x.dll: a link). Nothing was "
                      "changed."});
    r.cause = doa4::doa2u_importer::FailCause::kNetwork;  // a download cause on an unpack failure: the plain line
    CHECK_LINES(ResultLinesFor(r, ud),
                Lines{"The DOA2U importer download could not be unpacked (doa2u/engine/x.dll: a link). Nothing was "
                      "changed."});
    r.cause = doa4::doa2u_importer::FailCause::kNone;
    const fs::path game = doa4::PathFromUtf8("E:/G\xC3\xA4me folder");
    Result s;
    s.outcome = Outcome::kNoSpace;
    s.space_folder = game;
    s.bytes_needed = (uint64_t(616) << 20) + 2;
    s.bytes_free = uint64_t(10) << 20;
    CHECK_LINES(ResultLinesFor(s, ud),
                Lines{"Needs 617 MB free in " + doa4::Utf8(game) + "; 10 MB free. Nothing was changed."});
    s.bytes_needed = 0;
    s.detail = "x";
    CHECK_LINES(ResultLinesFor(s, ud),
                Lines{"Not enough free space in " + doa4::Utf8(game) + " (x). Nothing was changed."});
  }
}

static void TestProgressText() {
  g_row = "progress_text";
  Progress p;
  CHECK(ProgressText(p) == "Waiting for the game to finish starting");
  p.step = Progress::Step::kDisc;
  p.disc_done = 25;
  p.disc_total = 100;
  CHECK(ProgressText(p) == "Copying the DOA2U files from the disc image");
  CHECK(ProgressFraction(p) == 0.25);
  p = {};
  p.step = Progress::Step::kStarting;
  CHECK(ProgressText(p) == "Starting the importer");
  p.step = Progress::Step::kImporter;
  const std::pair<const char*, const char*> words[] = {{"checking", "Checking the DOA2U files"},
                                                       {"templates", "Preparing the DOA4 template files"},
                                                       {"planning", "Planning the outfits"},
                                                       {"writing", "Writing the costumes"},
                                                       {"ready", "Finishing"},
                                                       {"newword", "Working"},
                                                       {"", "Working"}};
  for (const auto& [w, t] : words) {
    p.phase = w;
    CHECK(ProgressText(p) == t);
  }
  p.phase = "converting";
  p.done = 37;
  p.total = 512;
  CHECK(ProgressText(p) == "Converting: 37 of 512 jobs done");
  CHECK(!Has(ProgressText(p), "costume"));  // total counts jobs (Task 1 concern 5)
  CHECK(ProgressFraction(p) == 37.0 / 512.0);
  p.eta_s = 475;
  CHECK(ProgressText(p) == "Converting: 37 of 512 jobs done (about 8 minutes left)");
  p.eta_s = 0;
  CHECK(ProgressText(p) == "Converting: 37 of 512 jobs done (less than a minute left)");
  p.eta_s = -1;
  CHECK(ProgressText(p) == "Converting: 37 of 512 jobs done");
  p.eta_s = 475;
  p.phase = "writing";
  CHECK(ProgressText(p) == "Writing the costumes");  // the estimate belongs to converting only
  p.phase = "converting";
  p.eta_s = -1;
  p.total = 0;
  p.done = 0;
  CHECK(ProgressText(p) == "Converting");
  CHECK(ProgressFraction(p) == 0.0);
  p.phase = "writing";
  CHECK(ProgressFraction(p) == 1.0);
  p.phase = "checking";
  CHECK(ProgressFraction(p) == 0.0);
}

static void TestEta() {
  g_row = "eta";
  // EtaText: below 60 s, then whole minutes rounded to the nearest, singular at 1
  CHECK(EtaText(0) == "less than a minute left");
  CHECK(EtaText(59) == "less than a minute left");
  CHECK(EtaText(60) == "about 1 minute left");
  CHECK(EtaText(89) == "about 1 minute left");
  CHECK(EtaText(90) == "about 2 minutes left");
  CHECK(EtaText(149) == "about 2 minutes left");
  CHECK(EtaText(kEtaMaxS - 1) == "about 99 minutes left");
  CHECK(EtaText(kEtaMaxS) == "more than 90 minutes left");  // the cap: the true time may be far longer
  // EtaSeconds: the average so far times the jobs left, rounded up
  CHECK(EtaSeconds(5, 60.0, 15) == 180);    // 12 s a job
  CHECK(EtaSeconds(10, 25.0, 246) == 615);  // 2.5 s a job (the measured full import: 635 s for 256)
  CHECK(EtaSeconds(6, 10.0, 1) == 2);       // 1.67 s rounds up, never down to 1
  CHECK(EtaSeconds(7, 10.0, 7) == 10);      // exact: no extra second from the round-up
  CHECK(EtaSeconds(5, 11.0, 25) == 55);     // 11 / 5 * 25 is 55.00000000000001 in doubles: still 55
  // the bars: kEtaMinJobs jobs and kEtaMinS seconds, each on its own edge
  CHECK(EtaSeconds(kEtaMinJobs - 1, 40.0, 10) == -1);
  CHECK(EtaSeconds(kEtaMinJobs, 50.0, 10) == 100);
  CHECK(EtaSeconds(100, kEtaMinS - 0.01, 100) == -1);
  CHECK(EtaSeconds(100, kEtaMinS, 100) == 5);
  // nothing left, a clock that went back, the cap
  CHECK(EtaSeconds(10, 30.0, 0) == -1);
  CHECK(EtaSeconds(10, 30.0, -3) == -1);
  CHECK(EtaSeconds(10, -30.0, 5) == -1);
  CHECK(EtaSeconds(5, 3000.0, 1000) == kEtaMaxS);  // 600000 s
  CHECK(EtaSeconds(5, 1e300, 1000000) == kEtaMaxS);  // no int overflow
  // EtaFromSamples: the newest earlier snapshot at least kEtaWindowS older with at least kEtaMinJobs jobs since
  using V = std::vector<EtaSample>;
  CHECK(EtaFromSamples(V{}, 20) == -1);
  CHECK(EtaFromSamples(V{{100.0, 3}}, 20) == -1);
  CHECK(EtaFromSamples(V{{100.0, 0}, {160.0, 5}}, 20) == 180);                // 12 s a job, 15 left
  CHECK(EtaFromSamples(V{{100.0, 0}, {159.99, 5}}, 20) == -1);               // under the window
  CHECK(EtaFromSamples(V{{100.0, 1}, {160.0, 5}}, 20) == -1);                // 4 jobs
  CHECK(EtaFromSamples(V{{0.0, 0}, {100.0, 10}, {160.0, 15}}, 20) == 60);    // the newest that qualifies (not 0.0)
  CHECK(EtaFromSamples(V{{0.0, 0}, {100.0, 12}, {160.0, 15}}, 20) == 54);    // 100.0 has 3 jobs since: 0.0 (32/3 s)
  CHECK(EtaFromSamples(V{{0.0, 0}, {200.0, 10}, {160.0, 15}}, 20) == 54);    // a later stamp than now is skipped
  CHECK(EtaFromSamples(V{{100.0, 0}, {160.0, 20}}, 20) == -1);               // nothing left
  // SteadySeconds: the game's clock (Effects::now_s is empty there)
  const double a = SteadySeconds(), b = SteadySeconds();
  CHECK(a > 0.0 && b >= a);
}

// The converting step over 20 jobs, one @progress a poll (so each is its own post). The fake clock moves 60 s at each
// read, and the flow reads it once per converting snapshot with a total.
static const std::vector<std::string> kEtaChunks = {
    "@phase checking\n", "@phase converting\n", "@progress 0 20\n", "@progress 3 20\n", "@progress 5 20\n",
    "@progress 10 20\n", "@progress 20 20\n",
    "@phase planning\n@phase writing\n@phase ready\n@result ready C:/ud/r.json\n"};

// What the flow showed after each post, as (done, eta_s, text), progress changes only.
struct Shown {
  int done, eta;
  std::string text;
};
static std::vector<Shown> RunEta(Fake& f, Flow& flow, const Env& e) {
  std::vector<Shown> seen;
  f.after_post = [&] {
    const Progress& p = flow.progress();
    if (p.phase != "converting" || p.total == 0) return;
    if (!seen.empty() && seen.back().done == p.done) return;
    seen.push_back({p.done, p.eta_s, ProgressText(p)});
  };
  // each run's log starts empty: the stamp is fixed, so a later run would otherwise tail the earlier run's lines too
  std::error_code ec;
  fs::remove(LogOf(e), ec);
  CHECK(!fs::exists(LogOf(e)));
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  f.after_post = nullptr;
  return seen;
}

static void TestEtaFlow() {
  g_row = "eta_flow";
  Env e = MakeEnv("eta");
  Fake f;
  f.chunks = kEtaChunks;
  f.folders.push_back(e.src);
  Flow flow(f.Make());
  flow.ChooseFolder();
  // run 1 (the clock reads 1000, 1060, ...): 0 of 20 at 1000; 3 at 1060 (3 jobs since 1000); 5 at 1120 (from 1000:
  // 24 s a job, 15 left = 360 s); 10 at 1180 (from 1120: 12 s a job, 10 left = 120 s); 20 at 1240 (nothing left)
  std::vector<Shown> s = RunEta(f, flow, e);
  CHECK(s.size() == 5);
  if (s.size() == 5) {
    CHECK(s[0].done == 0 && s[0].eta == -1);
    CHECK(s[1].done == 3 && s[1].eta == -1);
    CHECK(s[2].done == 5 && s[2].eta == 360);
    CHECK(s[2].text == "Converting: 5 of 20 jobs done (about 6 minutes left)");
    CHECK(s[3].done == 10 && s[3].eta == 120);
    CHECK(s[3].text == "Converting: 10 of 20 jobs done (about 2 minutes left)");
    CHECK(s[4].done == 20 && s[4].eta == -1);
    CHECK(s[4].text == "Converting: 20 of 20 jobs done");
  }
  CHECK(f.reads == 5);  // one read per converting snapshot with a total, none elsewhere
  // run 2 after Back (the clock runs on: 1300, 1360, ...): the same estimates
  flow.Back();
  s = RunEta(f, flow, e);
  CHECK(s.size() == 5);
  if (s.size() == 5) {
    CHECK(s[2].done == 5 && s[2].eta == 360);
    CHECK(s[3].done == 10 && s[3].eta == 120);
  }
  // run 3: the step's first snapshot already has 8 jobs done. 13 at 2030 is under a minute after this run's first
  // snapshot: no estimate, although run 2's snapshots (5 jobs at 1420) are older (they must be gone); 18 at 2090:
  // from 2030, 12 s a job, 2 left
  flow.Back();
  f.chunks = {"@phase converting\n@progress 8 20\n", "@progress 13 20\n", "@progress 18 20\n",
              "@result ready C:/ud/r.json\n"};
  f.times = {2000.0, 2030.0, 2090.0};
  s = RunEta(f, flow, e);
  CHECK(s.size() == 3);
  if (s.size() == 3) {
    CHECK(s[0].done == 8 && s[0].eta == -1);
    CHECK(s[1].done == 13 && s[1].eta == -1);
    CHECK(s[2].done == 18 && s[2].eta == 24);
  }
  // run 4, a resumed import: 20 of 40 jobs are reused and finish within a second, then real jobs at about 5-12 s
  // each. 25 at 5061: from 5001 (the end of the burst), 12 s a job, 15 left = 180 s (from the step's start it would
  // be 37 s); 30 at 5075: from 5001, 7.4 s a job, 10 left = 74 s; 35 at 5100: from 5030, 70 s for 13 jobs, 5 left
  // = 27 s
  flow.Back();
  f.chunks = {"@phase converting\n@progress 0 40\n", "@progress 10 40\n", "@progress 20 40\n", "@progress 22 40\n",
              "@progress 25 40\n", "@progress 30 40\n", "@progress 35 40\n", "@result ready C:/ud/r.json\n"};
  f.times = {5000.0, 5000.5, 5001.0, 5030.0, 5061.0, 5075.0, 5100.0};
  s = RunEta(f, flow, e);
  CHECK(s.size() == 7);
  if (s.size() == 7) {
    for (int i = 0; i < 4; ++i) CHECK(s[i].eta == -1);
    CHECK(s[4].done == 25 && s[4].eta == 180);
    CHECK(s[5].done == 30 && s[5].eta == 74);
    CHECK(s[6].done == 35 && s[6].eta == 27);
  }
  CHECK(f.times.empty());
}

static void TestLibraryVersion() {
  g_row = "library_version";
  const fs::path root = Fresh("ver");
  const fs::path exe = root / "exe", ud = root / "ud";
  CHECK(InstalledVersionFile(ud) == ud / "costumes" / "doa2u" / "doa2u-import.json");
  CHECK(BundledVersionFile(exe) == exe / "doa2u" / "importer" / "doa2u_importer" / "data" / "version.json");
  // missing files
  CHECK(!ReadLibraryVersion(root / "none.json"));
  CHECK(ReimportNote(ud, exe).empty());
  // the importer's own spellings: json.dumps and data/version.json
  WriteFile(root / "a.json", "{\"conversion_version\": 1, \"library_version\": 1}\n");
  CHECK(ReadLibraryVersion(root / "a.json") == 1);
  WriteFile(root / "b.json", "{\"library_version\":12,\"conversion_version\":3}");
  CHECK(ReadLibraryVersion(root / "b.json") == 12);
  WriteFile(root / "c.json", "{\"library_version\" :  7 }");
  CHECK(ReadLibraryVersion(root / "c.json") == 7);
  // garbage
  WriteFile(root / "g1.json", "not json at all");
  CHECK(!ReadLibraryVersion(root / "g1.json"));
  WriteFile(root / "g2.json", "{\"library_version\": \"2\"}");
  CHECK(!ReadLibraryVersion(root / "g2.json"));
  WriteFile(root / "g3.json", "{\"library_version\": -1}");
  CHECK(!ReadLibraryVersion(root / "g3.json"));
  WriteFile(root / "g4.json", "{\"library_version\": 99999999999}");
  CHECK(!ReadLibraryVersion(root / "g4.json"));
  WriteFile(root / "g5.json", "");
  CHECK(!ReadLibraryVersion(root / "g5.json"));
  WriteFile(root / "g6.json", "{\"conversion_version\": 1}");
  CHECK(!ReadLibraryVersion(root / "g6.json"));
  // the note: older gives it, equal / newer / missing / garbage give none
  WriteFile(BundledVersionFile(exe), "{\"conversion_version\": 1, \"library_version\": 2}");
  CHECK(ReimportNote(ud, exe).empty());  // nothing installed
  WriteFile(InstalledVersionFile(ud), "{\"conversion_version\": 1, \"library_version\": 1}\n");
  CHECK(ReimportNote(ud, exe) == kReimportLine);  // older
  WriteFile(InstalledVersionFile(ud), "{\"conversion_version\": 1, \"library_version\": 2}\n");
  CHECK(ReimportNote(ud, exe).empty());  // equal
  WriteFile(InstalledVersionFile(ud), "{\"conversion_version\": 1, \"library_version\": 3}\n");
  CHECK(ReimportNote(ud, exe).empty());  // newer
  WriteFile(InstalledVersionFile(ud), "garbage");
  CHECK(ReimportNote(ud, exe).empty());  // garbage
  WriteFile(InstalledVersionFile(ud), "{\"conversion_version\": 1, \"library_version\": 1}\n");
  WriteFile(BundledVersionFile(exe), "garbage");
  CHECK(ReimportNote(ud, exe).empty());  // the bundled one unreadable
}

static void TestBuildRequest() {
  g_row = "build_request";
  const fs::path exe = "E:/DOA4 Online", ud = "C:/ud x", game = "D:/game", src = "F:/DOA2U", log = "C:/ud x/l.log";
  const JobRequest r = BuildRequest(exe, ud, game, src, log);
#if defined(_WIN32)
  CHECK(PythonExe(exe) == exe / "doa2u" / "engine" / "_internal" / "python" / "python.exe");
  const fs::path want_probe = (exe / "dead_or_alive_4.exe").make_preferred();
#else
  CHECK(PythonExe(exe) == exe / "doa2u" / "engine" / "_internal" / "python" / "bin" / "python3");
  const fs::path want_probe = (exe / "dead_or_alive_4").make_preferred();
#endif
  CHECK(r.exe == PythonExe(exe));
  CHECK(r.cwd == exe / "doa2u" / "importer");
  CHECK(r.log == log);
  const std::vector<std::wstring> want = {L"-X", L"utf8", L"-E", L"-s", L"-B", L"-m", L"doa2u_importer", L"import",
                                          L"--user-data", ud.wstring(), L"--engine", (exe / "doa2u" / "engine").wstring(),
                                          L"--game", game.wstring(), L"--doa2u", src.wstring(),
                                          L"--probe-exe", want_probe.wstring(), L"--from-game",
                                          L"--progress"};
  CHECK(r.args == want);
  for (const auto& a : r.args) CHECK(a != L"--cache");
  CHECK(DiscFolder(ud) == ud / "costumes_work" / "doa2u-disc");
}

// ---- The flow ------------------------------------------------------------------------------------------------------------
static void TestReadyFromFolder() {
  g_row = "flow_ready_folder";
  Env e = MakeEnv("ready");
  e.ud = e.root / doa4::PathFromUtf8("ud \xC3\x9Cn\xC3\xAF");  // Review Focus 2: a space and non-ASCII letters
  fs::create_directories(e.ud);
  Fake f;
  f.chunks = kReadyChunks;
  f.folders.push_back(e.src);
  Flow flow(f.Make());
  flow.ChooseFolder();
  CHECK(flow.source() == e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.stage() == Stage::kResult);
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  CHECK(f.pending_calls == (std::vector<bool>{true, false}));
  CHECK(f.source_calls == std::vector<fs::path>{e.src});
  CHECK(f.requests.size() == 1 && f.extracts == 0);
  if (f.requests.size() == 1) {
    const JobRequest want = BuildRequest(e.exe, e.ud, e.game, e.src, LogOf(e));
    CHECK(f.requests[0].exe == want.exe);
    CHECK(f.requests[0].args == want.args);
    CHECK(f.requests[0].cwd == want.cwd);
    CHECK(f.requests[0].log == LogOf(e));
  }
  CHECK(flow.result() && flow.result()->log == LogOf(e));
  CHECK(flow.result() && flow.result()->report == fs::path("C:/ud/r.json"));
  CHECK_LINES(flow.ResultLines(), (Lines{S(kReadyLine), S(kStagesReadyLine), S(kRestartLine)}));
  CHECK(!flow.can_retry());
  CHECK(!flow.busy());
  CHECK(flow.refusal().empty());
  // the last @progress is what the flow shows
  CHECK(flow.progress().phase == "stages" && flow.progress().done == 330 && flow.progress().total == 330);
  CHECK(AnyHas(f.logs, "phase Converting: 0 of 10 jobs done"));
  CHECK(AnyHas(f.logs, "result kReady"));
  CHECK(fs::is_directory(e.ud / "costumes_work"));
  CHECK(f.job->destroyed.load());
  CHECK(f.free_paths == std::vector<fs::path>{e.ud});  // M3: the space of the user data drive
  // the source survives Back; a second import can start from the result
  flow.Back();
  CHECK(flow.stage() == Stage::kChoose && flow.source() == e.src);
  CHECK(flow.Shutdown(std::chrono::milliseconds(0)));  // M2: a finished run: true at once
}

// The job's log is named <stem>-2.log (the requested one already exists, holding an earlier run's @result ready): the
// flow tails log_path(), whose lines end without a @result -> kFailed.
static void TestTailsLogPath() {
  g_row = "flow_log_path";
  Env e = MakeEnv("logpath");
  WriteFile(LogOf(e), "@phase ready\n@result ready C:/old/r.json\n");
  Fake f;
  f.log_suffix = "-2";
  f.chunks = {"@phase checking\n@phase converting\n"};
  Flow flow(f.Make());
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
  CHECK(flow.result() && flow.result()->detail == "the importer ended without a result");
  const fs::path got = e.ud / "costumes_work" / "doa2u-import-20261128-150000-2.log";
  CHECK(flow.result() && flow.result()->log == got);
  CHECK_LINES(flow.ResultLines(),
              (Lines{"The DOA2U costumes could not be made: the importer stopped with an error. Costumes you already have stay.",
                     "Log: " + doa4::Utf8(got), S(kStagesReadyLine), S(kRestartLine)}));
  CHECK(f.pending_calls == std::vector<bool>{true});
}

static void TestCrLf() {
  g_row = "flow_crlf";
  Env e = MakeEnv("crlf");
  Fake f;
  f.chunks = {"@phase checking\r\n", "@progress 1 2\r\n@phase ready\r\n", "@result ready C:/ud/r.json\r\n"};
  Flow flow(f.Make());
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  CHECK(flow.result() && flow.result()->report == fs::path("C:/ud/r.json"));
  CHECK(f.pending_calls == (std::vector<bool>{true, false}));
}

static void TestTornLastLine() {
  g_row = "flow_torn";
  Env e = MakeEnv("torn");
  Fake f;
  f.chunks = {"@phase ready\n@result ready C:/ud/r.json"};  // no LF: never read
  Flow flow(f.Make());
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
  CHECK(flow.result() && flow.result()->detail == "the importer ended without a result");
  CHECK(f.pending_calls == std::vector<bool>{true});
}

static void TestRefusals() {
  g_row = "flow_refused";
  const std::pair<const char*, Outcome> codes[] = {
      {"wrong-doa2u", Outcome::kWrongDoa2u}, {"doa4-files-differ", Outcome::kGameFilesDiffer},
      {"no-space", Outcome::kNoSpace},       {"no-write", Outcome::kNoWriteAccess},
      {"read-error", Outcome::kReadError},   {"locked", Outcome::kFailed},
      {"other", Outcome::kFailed}};
  for (const auto& [code, outcome] : codes) {
    Env e = MakeEnv(std::string("ref_") + code);
    Fake f;
    f.exit = 1;
    f.chunks = {"@phase checking\nimport refused: x\r\n", std::string("@refused ") + code + " P:/x: why\n@result failed -\n"};
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == outcome);
    CHECK(flow.result() && flow.result()->detail == "P:/x: why");
    CHECK(f.pending_calls == std::vector<bool>{true});  // cleared only at kReady
    CHECK(flow.can_retry());
  }
  // exit 1 with no @refused: kFailed with the log path
  Env e = MakeEnv("exit1");
  Fake f;
  f.exit = 1;
  f.chunks = {"@phase checking\nTraceback (most recent call last):\r\nKeyError: 'x'\r\n"};
  Flow flow(f.Make());
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
  CHECK_LINES(flow.ResultLines(),
              (Lines{"The DOA2U costumes could not be made: the importer stopped with an error. Costumes you already have stay.",
                     "Log: " + doa4::Utf8(LogOf(e)), S(kStagesReadyLine), S(kRestartLine)}));
  CHECK(f.pending_calls == std::vector<bool>{true});
}

static void TestBusyRefusal() {
  g_row = "flow_busy";
  Env e = MakeEnv("busy");
  Fake f;
  f.defer = true;
  f.chunks = kReadyChunks;
  Flow flow(f.Make());
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.busy() && flow.stage() == Stage::kRunning);
  CHECK(!flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.refusal() == kBusyText);
  CHECK(AnyHas(f.logs, kBusyText));
  CHECK(f.run_asyncs == 1);
  CHECK(f.pending_calls == std::vector<bool>{true});
  // the choose calls are refused too
  f.folders.push_back(e.root / "other");
  flow.ChooseFolder();
  CHECK(flow.source() == e.src);
  flow.SetSource(e.root / "other");
  CHECK(flow.source() == e.src);
  flow.Back();
  CHECK(flow.stage() == Stage::kRunning);
  f.RunQueued();
  CHECK(f.requests.size() == 1);
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  // after the result a new Start is accepted and clears the refusal
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.refusal().empty());
  f.RunQueued();
  CHECK(f.requests.size() == 2);
}

static void TestCancelKillsOnce() {
  g_row = "flow_cancel_once";
  Env e = MakeEnv("cancel");
  Fake f;
  f.real_thread = true;
  f.until_kill = true;
  f.chunks = {"@phase converting\n@progress 1 9\n"};
  Flow flow(f.Make());
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  // wait for the job to run
  const auto end = Clock::now() + std::chrono::seconds(3);
  while (f.job->running_calls.load() < 3 && Clock::now() < end) std::this_thread::sleep_for(std::chrono::milliseconds(1));
  flow.Cancel();
  flow.Cancel();
  flow.Cancel();
  CHECK(f.PumpUntilResult(flow));
  if (f.thread.joinable()) f.thread.join();
  CHECK(f.job->kills.load() == 1);
  CHECK(flow.result() && flow.result()->outcome == Outcome::kCancelled);
  CHECK_LINES(flow.ResultLines(), Lines{S(kCancelledLine)});
  CHECK(f.pending_calls == std::vector<bool>{true});
  CHECK(AnyHas(f.logs, "cancel requested"));
}

// Start then Cancel before the worker runs: the worker starts no job. (#0779: the request and its reversal back to back.)
static void TestCancelBeforeWorker() {
  g_row = "flow_cancel_before_worker";
  Env e = MakeEnv("cancel_early");
  Fake f;
  f.defer = true;
  f.chunks = kReadyChunks;
  Flow flow(f.Make());
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  flow.Cancel();
  CHECK(flow.busy());
  CHECK(!flow.Start(e.game, e.ud, e.exe));  // still busy until the worker ends
  f.RunQueued();
  CHECK(f.requests.empty());
  CHECK(flow.result() && flow.result()->outcome == Outcome::kCancelled);
  CHECK(f.pending_calls == std::vector<bool>{true});
  // and the next Start is a fresh run, not cancelled by the earlier request
  CHECK(flow.Start(e.game, e.ud, e.exe));
  f.RunQueued();
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  CHECK(f.job->kills.load() == 0);
}

static void TestStartFailures() {
  g_row = "flow_start_throw";
  {
    Env e = MakeEnv("throw");
    Fake f;
    f.start_throw = true;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
    CHECK(flow.result() && flow.result()->detail == "the importer could not be started: bad path text");
    CHECK(flow.result() && flow.result()->log.empty());
    CHECK(f.pending_calls == std::vector<bool>{true});
  }
  g_row = "flow_start_null";
  {
    Env e = MakeEnv("null");
    Fake f;
    f.start_null = true;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
    CHECK(flow.result() && flow.result()->detail == "the importer could not be started: CreateProcessW failed (2)");
    CHECK_LINES(flow.ResultLines(),
                (Lines{"The DOA2U costumes could not be made: the importer could not be started. Please import again. Costumes you "
                       "already have stay.",
                       S(kStagesReadyLine), S(kRestartLine)}));
  }
  g_row = "flow_no_effects";
  {
    Env e = MakeEnv("noeffects");
    Fake f;
    Effects fx = f.Make();
    fx.start_job = nullptr;
    Flow flow(std::move(fx));
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
  }
}

static void TestIsoRunsDiscFirst() {
  g_row = "flow_iso";
  Env e = MakeEnv("iso");
  const fs::path iso = e.root / "doa2u.iso";
  WriteFile(iso, "x");
  Fake f;
  f.chunks = kReadyChunks;
  f.isos.push_back(iso);
  Flow flow(f.Make());
  flow.ChooseImage();
  CHECK(flow.source() == iso);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(f.extracts == 1);
  CHECK(f.order == (std::vector<std::string>{"extract", "start", "stages"}));
  CHECK(f.extract_image == iso);
  CHECK(f.extract_target == DiscFolder(e.ud));
  CHECK(f.extract_saw_cancel_fn);
  CHECK(f.requests.size() == 1 &&
        f.requests[0].args == BuildRequest(e.exe, e.ud, e.game, DiscFolder(e.ud) / "DOA2", LogOf(e)).args);
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  CHECK(AnyHas(f.logs, "phase Copying the DOA2U files from the disc image"));
  // the next dialog starts in the image's folder
  flow.Back();
  flow.ChooseImage();
  CHECK(f.dialog_starts.size() == 2 && f.dialog_starts[0].empty() && f.dialog_starts[1] == e.root);

  g_row = "flow_iso_outcomes";
  const std::pair<DiscResult::Outcome, Outcome> map[] = {{DiscResult::kNotDoa2u, Outcome::kWrongDoa2u},
                                                         {DiscResult::kReadError, Outcome::kReadError},
                                                         {DiscResult::kCancelled, Outcome::kCancelled},
                                                         {DiscResult::kNoWriteAccess, Outcome::kNoWriteAccess}};
  for (const auto& [disc, outcome] : map) {
    Env e2 = MakeEnv("isoout");
    WriteFile(e2.root / "d.iso", "x");
    Fake f2;
    f2.chunks = {kReadyScript};
    f2.disc.outcome = disc;
    f2.disc.detail = "datahdd.afs";
    Flow flow2(f2.Make());
    flow2.SetSource(e2.root / "d.iso");
    CHECK(flow2.Start(e2.game, e2.ud, e2.exe));
    CHECK(f2.requests.empty());  // no child after a failed extract
    CHECK(flow2.result() && flow2.result()->outcome == outcome);
    CHECK(flow2.result() && flow2.result()->detail == "datahdd.afs");
    CHECK(f2.pending_calls == std::vector<bool>{true});
  }
  g_row = "flow_iso_no_extract_effect";
  {
    Env e3 = MakeEnv("isonoeff");
    WriteFile(e3.root / "d.iso", "x");
    Fake f3;
    Effects fx = f3.Make();
    fx.extract_disc = nullptr;
    Flow flow3(std::move(fx));
    flow3.SetSource(e3.root / "d.iso");
    CHECK(flow3.Start(e3.game, e3.ud, e3.exe));
    CHECK(flow3.result() && flow3.result()->outcome == Outcome::kFailed);
    CHECK(f3.requests.empty());
  }
}

// S8 and the Task 4 carry: the disc folder goes at kReady, kWrongDoa2u and kGameFilesDiffer; it stays otherwise.
static void TestDiscFolderByOutcome() {
  struct Case {
    const char* row;
    std::string script;
    int exit;
    bool cancel;
    bool removed;
    Outcome outcome;
  };
  const Case cases[] = {
      {"disc_ready_removed", kReadyScript, 0, false, true, Outcome::kReady},
      {"disc_wrong_removed", "@refused wrong-doa2u x\n@result failed -\n", 1, false, true, Outcome::kWrongDoa2u},
      {"disc_differ_removed", "@refused doa4-files-differ x\n@result failed -\n", 1, false, true,
       Outcome::kGameFilesDiffer},
      {"disc_failed_kept", "@phase converting\n", 1, false, false, Outcome::kFailed},
      {"disc_readerror_kept", "@refused read-error x\n@result failed -\n", 1, false, false, Outcome::kReadError},
      {"disc_nowrite_kept", "@refused no-write x\n@result failed -\n", 1, false, false, Outcome::kNoWriteAccess},
      {"disc_cancelled_kept", "@phase converting\n", 0, true, false, Outcome::kCancelled},
  };
  for (const Case& c : cases) {
    g_row = c.row;
    Env e = MakeEnv(c.row);
    const fs::path iso = e.root / "d.iso";
    WriteFile(iso, "x");
    const fs::path kept = DiscFolder(e.ud) / "DOA2" / "datadvd.afs";
    WriteFile(kept, "afs");
    Fake f;
    f.chunks = {c.script};
    f.exit = c.exit;
    if (c.cancel) {
      f.real_thread = true;
      f.until_kill = true;
    }
    Flow flow(f.Make());
    flow.SetSource(iso);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    if (c.cancel) {
      const auto end = Clock::now() + std::chrono::seconds(3);
      while (f.job->running_calls.load() < 2 && Clock::now() < end)
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
      flow.Cancel();
      CHECK(f.PumpUntilResult(flow));
      if (f.thread.joinable()) f.thread.join();
    }
    CHECK(flow.result() && flow.result()->outcome == c.outcome);
    CHECK(fs::exists(kept) == !c.removed);
    CHECK(fs::exists(DiscFolder(e.ud)) == !c.removed);
  }
  // a folder source at kReady removes an earlier image's extract too (the rule is by outcome)
  g_row = "disc_ready_folder_source";
  Env e = MakeEnv("discfolder");
  WriteFile(DiscFolder(e.ud) / "DOA2" / "datadvd.afs", "afs");
  Fake f;
  f.chunks = kReadyChunks;
  Flow flow(f.Make());
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  CHECK(!fs::exists(DiscFolder(e.ud)));
}

static void TestStartChecks() {
  g_row = "flow_missing_importer";
  {
    Env e = MakeEnv("missing");
    fs::remove(PythonExe(e.exe));
    Fake f;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kMissingImporter);
    CHECK_LINES(flow.ResultLines(), Lines{S(kMissingImporterLine)});
    CHECK(f.pending_calls.empty() && f.source_calls.empty() && f.run_asyncs == 0);
    CHECK(!flow.can_retry());
  }
  g_row = "flow_unsupported";
  {
    Env e = MakeEnv("unsupported");
    Fake f;
    f.windows = false;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kUnsupported);
    CHECK_LINES(flow.ResultLines(), Lines{S(kUnsupportedLine)});
    CHECK(f.pending_calls.empty() && f.run_asyncs == 0);
  }
  g_row = "flow_no_space";
  {
    Env e = MakeEnv("space");
    Fake f;
    f.free = kBothPeaks - 1;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK(flow.result() && flow.result()->bytes_needed == kBothPeaks);
    CHECK(flow.result() && flow.result()->bytes_free == kBothPeaks - 1);
    CHECK_LINES(flow.ResultLines(),
                Lines{"Needs 3208 MB free in " + doa4::Utf8(e.ud) + "; 3208 MB free. Nothing was changed."});
    CHECK(f.pending_calls.empty() && f.run_asyncs == 0);
    // exactly the peak is enough
    f.free = kBothPeaks;
    flow.Back();
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  }
  g_row = "flow_no_space_iso";
  {
    Env e = MakeEnv("space_iso");
    WriteFile(e.root / "d.iso", "x");
    Fake f;
    f.free = kBothPeaks;  // enough for a folder, not for an image
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK(flow.result() && flow.result()->bytes_needed == kBothPeaks + kDiscExtractBytes);
    CHECK(f.extracts == 0);
    f.free = kBothPeaks + kDiscExtractBytes;
    flow.Back();
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  }
  g_row = "flow_space_iso_planned";  // 0.4.46 review B3: the extract's own size, not the four whole files
  {
    Env e = MakeEnv("space_iso_planned");
    const fs::path iso = e.root / "d.iso";
    WriteFile(iso, "x");
    const uint64_t extract = uint64_t(150) << 20;
    Fake f;
    f.free = kBothPeaks + extract - 1;
    f.chunks = kReadyChunks;
    int asked = 0;
    std::optional<uint64_t> bytes = extract;
    Effects fx = f.Make();
    fx.disc_bytes = [&](const fs::path& image) {
      ++asked;
      CHECK(image == iso);
      return bytes;
    };
    Flow flow(fx);
    flow.SetSource(iso);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK(flow.result() && flow.result()->bytes_needed == kBothPeaks + extract);
    CHECK(f.extracts == 0);
    f.free = kBothPeaks + extract;  // about 4 GB less than the whole files would ask for
    flow.Back();
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
    CHECK(f.extracts == 1);
    bytes = std::nullopt;  // the image cannot be read: the whole files, as before
    flow.Back();
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK(flow.result() && flow.result()->bytes_needed == kBothPeaks + kDiscExtractBytes);
    CHECK(asked == 3);
    // a folder source never asks, also after an image
    f.free = kBothPeaks;
    flow.Back();
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
    CHECK(asked == 3);
  }
  g_row = "flow_space_iso_queued";  // Tick's re-check uses the same number and does not read the disc again
  {
    Env e = MakeEnv("space_iso_queued");
    const fs::path iso = e.root / "d.iso";
    WriteFile(iso, "x");
    Fake f;
    f.swap = false;
    f.free = kBothPeaks + 1000;
    f.chunks = kReadyChunks;
    int asked = 0;
    Effects fx = f.Make();
    fx.disc_bytes = [&](const fs::path&) {
      ++asked;
      return std::optional<uint64_t>(1000);
    };
    Flow flow(fx);
    flow.SetSource(iso);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.stage() == Stage::kQueued);
    f.swap = true;
    f.free = kBothPeaks + 999;
    flow.Tick();
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK(flow.result() && flow.result()->bytes_needed == kBothPeaks + 1000);
    CHECK(asked == 1);
  }
  g_row = "flow_space_unknown";
  {
    Env e = MakeEnv("space_unknown");
    Fake f;
    f.chunks = kReadyChunks;
    Effects fx = f.Make();
    fx.free_bytes = [](const fs::path&) { return std::optional<uint64_t>(); };
    Flow flow(std::move(fx));
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
    CHECK(AnyHas(f.logs, "free space unknown"));
  }
  g_row = "flow_no_write";
  {
    Env e = MakeEnv("nowrite");
    const fs::path ud_file = e.root / "ud_is_a_file";
    WriteFile(ud_file, "x");
    Fake f;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, ud_file, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoWriteAccess);
    CHECK(flow.result() && Has(flow.result()->detail, "costumes_work"));
    CHECK(f.pending_calls.empty() && f.run_asyncs == 0);
  }
  g_row = "flow_no_source";
  {
    Env e = MakeEnv("nosource");
    Fake f;
    Flow flow(f.Make());
    CHECK(!flow.Start(e.game, e.ud, e.exe));
    CHECK(!flow.refusal().empty());
    CHECK(flow.stage() == Stage::kChoose);
    CHECK(f.pending_calls.empty());
    f.folders.push_back(std::nullopt);  // a cancelled dialog changes nothing
    flow.ChooseFolder();
    CHECK(flow.source().empty());
    flow.SetSource(e.src);
    flow.Clear();
    CHECK(flow.source().empty());
  }
}

// S3: a Start before the swap step has run is queued; it launches on the first Tick after swap_done() flips.
static void TestQueueUntilSwap() {
  g_row = "flow_queue";
  Env e = MakeEnv("queue");
  Fake f;
  f.swap = false;
  f.chunks = kReadyChunks;
  Flow flow(f.Make());
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.stage() == Stage::kQueued && flow.busy());
  CHECK(f.run_asyncs == 0 && f.requests.empty());
  CHECK(f.pending_calls == std::vector<bool>{true});  // set at Start
  CHECK(ProgressText(flow.progress()) == "Waiting for the game to finish starting");
  CHECK(!flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.refusal() == kBusyText);
  flow.Tick();
  flow.Tick();
  CHECK(f.run_asyncs == 0);
  f.swap = true;
  CHECK(f.run_asyncs == 0 && flow.stage() == Stage::kQueued);  // nothing before the next Tick
  flow.Tick();
  CHECK(f.run_asyncs == 1 && f.requests.size() == 1);
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  flow.Tick();
  CHECK(f.run_asyncs == 1);

  // never set (the 5b ruling sets it on every path; this is the "never runs" behaviour if it were not): stays queued,
  // and Cancel ends it at once
  g_row = "flow_queue_never";
  Env e2 = MakeEnv("queue_never");
  Fake f2;
  f2.swap = false;
  Flow flow2(f2.Make());
  flow2.SetSource(e2.src);
  CHECK(flow2.Start(e2.game, e2.ud, e2.exe));
  for (int i = 0; i < 50; ++i) flow2.Tick();
  CHECK(flow2.stage() == Stage::kQueued && f2.run_asyncs == 0);
  flow2.Cancel();
  CHECK(flow2.stage() == Stage::kResult);
  CHECK(flow2.result() && flow2.result()->outcome == Outcome::kCancelled);
  CHECK(!flow2.busy());
  CHECK(f2.pending_calls == std::vector<bool>{true});
  f2.swap = true;
  flow2.Tick();
  CHECK(f2.run_asyncs == 0);  // a cancelled queue never launches
  CHECK(flow2.Shutdown(std::chrono::milliseconds(10)));
}

// No destructor cancel: a Flow that goes away mid-run (as a closed screen's would in X2) kills nothing; the worker
// ends with the job and its late posts do nothing.
static void TestNoDestructorCancel() {
  g_row = "flow_no_destructor_cancel";
  Env e = MakeEnv("nodtor");
  Fake f;
  f.real_thread = true;
  f.until_kill = true;
  f.chunks = {"@phase converting\n"};
  {
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    const auto end = Clock::now() + std::chrono::seconds(3);
    while (f.job->running_calls.load() < 3 && Clock::now() < end)
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    f.Pump();
  }
  std::this_thread::sleep_for(std::chrono::milliseconds(30));
  CHECK(f.job->kills.load() == 0);
  CHECK(!f.job->destroyed.load());  // the job still runs
  f.job->release = true;
  if (f.thread.joinable()) f.thread.join();
  f.Pump();  // the result post finds no Flow
  CHECK(f.job->kills.load() == 0);
  CHECK(f.job->destroyed.load());
}

// S10: Shutdown sets cancel, kills (again while the job runs), and waits within its bound.
static void TestShutdown() {
  g_row = "flow_shutdown";
  {
    Env e = MakeEnv("shutdown");
    Fake f;
    f.real_thread = true;
    f.until_kill = true;
    f.kills_needed = 2;  // ignores the first kill
    f.chunks = {"@phase converting\n"};
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    const auto end = Clock::now() + std::chrono::seconds(3);
    while (f.job->running_calls.load() < 3 && Clock::now() < end)
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    const auto t0 = Clock::now();
    const bool ended = flow.Shutdown(std::chrono::milliseconds(2000));
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - t0).count();
    CHECK(ended);
    CHECK(ms < 1500);
    CHECK(f.job->kills.load() >= 2);
    if (f.thread.joinable()) f.thread.join();
    CHECK(f.job->destroyed.load());
    f.Pump();
    CHECK(!flow.Start(e.game, e.ud, e.exe));  // refused after Shutdown
    CHECK(f.requests.size() == 1);
    CHECK(f.pending_calls == std::vector<bool>{true});  // pending stays set (Review Focus 1)
  }
  g_row = "flow_shutdown_bound";
  {
    Env e = MakeEnv("shutdown_bound");
    Fake f;
    f.real_thread = true;
    f.until_kill = true;
    f.kills_needed = 1 << 30;  // never dies from a kill
    f.chunks = {"@phase converting\n"};
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    const auto end = Clock::now() + std::chrono::seconds(3);
    while (f.job->running_calls.load() < 3 && Clock::now() < end)
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    // the test lets the job go at +1500 ms, so an unbounded wait returns late instead of hanging
    std::thread releaser([st = f.job] {
      std::this_thread::sleep_for(std::chrono::milliseconds(1500));
      st->release = true;
    });
    const auto t0 = Clock::now();
    const bool ended = flow.Shutdown(std::chrono::milliseconds(200));
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - t0).count();
    CHECK(!ended);
    CHECK(ms >= 150 && ms < 1000);
    CHECK(f.job->kills.load() >= 2);  // kept killing while it waited
    // I1: an abandoned worker calls post no more (the app may be gone): no result, no log after this point
    f.Pump();  // what was posted before Shutdown returned
    const int posts_at = f.post_count.load();
    const size_t logs_at = f.logs.size();
    releaser.join();
    if (f.thread.joinable()) f.thread.join();
    CHECK(f.job->destroyed.load());  // the worker did end
    CHECK(f.post_count.load() == posts_at);
    f.Pump();
    CHECK(f.logs.size() == logs_at);
  }
  g_row = "flow_shutdown_idle";
  {
    Fake f;
    Flow flow(f.Make());
    CHECK(flow.Shutdown(std::chrono::milliseconds(0)));
  }
}

static void TestOldBytes() {
  g_row = "flow_old_bytes";
  Env e = MakeEnv("old");
  WriteFile(e.ud / "costumes_old" / "doa2u-20261101-000000" / "a" / "x.bin", std::string(1000, 'a'));
  WriteFile(e.ud / "costumes_old" / "doa2u.new-20261102-000000" / "b.bin", std::string(1 << 20, 'b'));
  WriteFile(e.ud / "costumes_old" / "doax2-20261101-000000" / "c.bin", std::string(5000, 'c'));  // not DOA2U
  WriteFile(e.ud / "costumes_old" / "doa2u-loose-file.txt", std::string(7, 'd'));               // not a folder
  Fake f;
  f.chunks = kReadyChunks;
  Flow flow(f.Make());
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  CHECK(flow.result() && flow.result()->old_bytes == 1000 + (1u << 20));
  CHECK(flow.result() && flow.result()->old_folders == 2);
  CHECK_LINES(flow.ResultLines(),
              (Lines{S(kReadyLine), S(kStagesReadyLine), S(kRestartLine),
                     "Earlier DOA2U costume copies in " + doa4::Utf8(e.ud / "costumes_old") + " take 2 MB."}));
  // not counted for another outcome
  Env e2 = MakeEnv("old_failed");
  WriteFile(e2.ud / "costumes_old" / "doa2u-20261101-000000" / "x.bin", "x");
  Fake f2;
  f2.chunks = {"@phase checking\n"};
  Flow flow2(f2.Make());
  flow2.SetSource(e2.src);
  CHECK(flow2.Start(e2.game, e2.ud, e2.exe));
  CHECK(flow2.result() && flow2.result()->old_folders == 0);
}

// Progress travels through posts; a stale post from an earlier run is ignored.
static void TestProgressPosts() {
  g_row = "flow_progress_posts";
  Env e = MakeEnv("posts");
  Fake f;
  f.defer = true;
  f.defer_posts = true;
  f.chunks = kReadyChunks;
  Flow flow(f.Make());
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  f.RunQueued();
  CHECK(flow.stage() == Stage::kRunning);  // nothing posted has run yet
  size_t n = 0;
  {
    std::lock_guard<std::mutex> lock(f.posts_mutex);
    n = f.posts.size();
  }
  CHECK(n >= 3);
  f.Pump();
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  CHECK(flow.progress().step == Progress::Step::kImporter && flow.progress().phase == "stages");
  // run 2's posts are held; run 2 is ended by replaying them, then run 3 starts and the same posts are replayed
  // again: they belong to run 2 and must not end run 3 (each post names its Run)
  flow.Back();
  f.chunks = {"@phase checking\n@result ready C:/a.json\n"};
  CHECK(flow.Start(e.game, e.ud, e.exe));
  f.RunQueued();  // run 2 finished, its posts held
  std::deque<std::function<void()>> held;
  {
    std::lock_guard<std::mutex> lock(f.posts_mutex);
    held.swap(f.posts);
  }
  for (auto& fn : held) fn();  // run 2 ends
  CHECK(flow.result() && flow.result()->report == fs::path("C:/a.json"));
  flow.Back();
  f.chunks = {"@phase checking\n"};
  f.exit = 1;
  CHECK(flow.Start(e.game, e.ud, e.exe));
  for (auto& fn : held) fn();  // replayed again: run 2's posts must not end run 3
  CHECK(flow.stage() == Stage::kRunning);
  f.RunQueued();
  f.Pump();
  CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
}

// Fix round 1, M1: the extract's cancel predicate, read by a fake that polls it like the real extract.
static void TestExtractCancel() {
  for (int shutdown = 0; shutdown < 2; ++shutdown) {
    g_row = shutdown ? "flow_extract_shutdown" : "flow_extract_cancel";
    Env e = MakeEnv(shutdown ? "xshutdown" : "xcancel");
    const fs::path iso = e.root / "d.iso";
    WriteFile(iso, "x");
    const fs::path kept = DiscFolder(e.ud) / "DOA2" / "datadvd.afs";
    WriteFile(kept, "afs");
    Fake f;
    f.real_thread = true;
    f.extract_wait_cancel = true;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(iso);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    const auto end = Clock::now() + std::chrono::seconds(3);
    while (!f.extract_started.load() && Clock::now() < end) std::this_thread::sleep_for(std::chrono::milliseconds(1));
    CHECK(f.extract_started.load());
    if (shutdown) {
      const auto t0 = Clock::now();
      const bool ended = flow.Shutdown(std::chrono::milliseconds(1000));
      const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - t0).count();
      CHECK(ended);
      CHECK(ms < 800);
      if (f.thread.joinable()) f.thread.join();
      f.Pump();
    } else {
      flow.Cancel();
      CHECK(f.PumpUntilResult(flow));
      if (f.thread.joinable()) f.thread.join();
    }
    CHECK(f.extract_saw_cancel.load());
    CHECK(flow.result() && flow.result()->outcome == Outcome::kCancelled);
    CHECK(f.requests.empty());  // no child after a cancelled extract
    CHECK(fs::exists(kept));    // kCancelled keeps the disc folder
    CHECK(f.pending_calls == std::vector<bool>{true});
  }
}

// Fix round 1, M2: Shutdown while queued; M4: a queued Start checks the free space again when it launches.
static void TestQueuedEdges() {
  g_row = "flow_shutdown_queued";
  {
    Env e = MakeEnv("shut_queued");
    Fake f;
    f.swap = false;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.Shutdown(std::chrono::milliseconds(10)));
    CHECK(flow.stage() == Stage::kQueued && flow.busy());  // stays busy: the game is closing
    CHECK(f.pending_calls == std::vector<bool>{true});
    f.swap = true;
    flow.Tick();
    CHECK(f.run_asyncs == 0);
    CHECK(!flow.Start(e.game, e.ud, e.exe));
  }
  g_row = "flow_queue_space";
  {
    Env e = MakeEnv("queue_space");
    Fake f;
    f.swap = false;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.stage() == Stage::kQueued);
    f.free = kBothPeaks - 1;  // the X2 import (OP6) used the space meanwhile
    f.swap = true;
    flow.Tick();
    CHECK(f.run_asyncs == 0 && f.requests.empty());
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK_LINES(flow.ResultLines(),
                Lines{"Needs 3208 MB free in " + doa4::Utf8(e.ud) + "; 3208 MB free. Nothing was changed."});
    CHECK(f.pending_calls == std::vector<bool>{true});  // kept set
    CHECK(f.free_paths == (std::vector<fs::path>{e.ud, e.ud}));
  }
}

// Fix round 1, M5: the view's "Choose another..." gate.
static void TestBackOffered() {
  g_row = "flow_back_offered";
  Env e = MakeEnv("back");
  Fake f;
  f.defer = true;
  f.chunks = kReadyChunks;
  Flow flow(f.Make());
  CHECK(!flow.back_offered());  // kChoose
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(!flow.back_offered());  // kRunning
  f.RunQueued();
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  CHECK(!flow.back_offered());  // kReady: the restart line is the way on
  flow.Back();
  f.chunks = {"@phase checking\n"};
  f.exit = 1;
  CHECK(flow.Start(e.game, e.ud, e.exe));
  f.RunQueued();
  CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
  CHECK(flow.back_offered());
  flow.Back();
  fs::remove(PythonExe(e.exe));
  CHECK(flow.Start(e.game, e.ud, e.exe));
  CHECK(flow.result() && flow.result()->outcome == Outcome::kMissingImporter);
  CHECK(!flow.can_retry() && flow.back_offered());  // never a dead end
}

// OP-SDD39 (final review A, I-1): importer.py writes the ready marker M (<ud>/costumes_work/doa2u.ready) before its
// sweep and its "@result ready". A child that wrote M and then did not end ready (cancel, failure, game exit) must leave
// no M, so the next start's CompleteSwapAtStart takes its "N without M" row (N left alone) and the result screen's
// "Nothing was changed" is true. kReady keeps M. An M that was there before the child started, byte for byte and with
// its write time, is not this run's and stays (no child started, or the child never reached write_ready).
static fs::path MarkerOf(const Env& e) { return e.ud / "costumes_work" / "doa2u.ready"; }
static fs::path NewManifestOf(const Env& e) { return e.ud / "costumes_work" / "doa2u.new" / "manifest.txt"; }
static std::string ReadAll(const fs::path& p) {
  std::ifstream f(p, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
}
static const std::string kFakeMarker = "0123456789abcdef0123456789abcdef01234567\n";  // FakeJob's M bytes

static void TestReadyMarker() {
  g_row = "flow_marker_cancel";
  {
    Env e = MakeEnv("marker_cancel");
    WriteFile(NewManifestOf(e), "manifest\n");
    Fake f;
    f.real_thread = true;
    f.until_kill = true;
    f.chunks = {"@phase converting\n@progress 9 9\n@phase writing\n"};
    f.marker = MarkerOf(e);
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    const auto end = Clock::now() + std::chrono::seconds(3);
    while (f.job->running_calls.load() < 3 && Clock::now() < end)
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    CHECK(ReadAll(MarkerOf(e)) == kFakeMarker);  // precondition: the child wrote M before the cancel
    flow.Cancel();
    CHECK(f.PumpUntilResult(flow));
    if (f.thread.joinable()) f.thread.join();
    CHECK(flow.result() && flow.result()->outcome == Outcome::kCancelled);
    CHECK_LINES(flow.ResultLines(), Lines{S(kCancelledLine)});
    CHECK(!fs::exists(MarkerOf(e)));
    CHECK(ReadAll(NewManifestOf(e)) == "manifest\n");  // N is the swap's to leave alone, never the flow's to remove
    CHECK(AnyHas(f.logs, "doa2u.ready removed"));
  }
  g_row = "flow_marker_failed";
  {
    Env e = MakeEnv("marker_failed");
    Fake f;
    f.chunks = {"@phase writing\n"};
    f.exit = 1;
    f.marker = MarkerOf(e);
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
    CHECK(flow.result() && flow.result()->detail == "the importer ended with exit code 1");
    CHECK(!fs::exists(MarkerOf(e)));
  }
  g_row = "flow_marker_ready_exit_not_0";  // "@result ready" with exit 3 is kFailed (JudgeChild): no M either
  {
    Env e = MakeEnv("marker_ready_exit");
    Fake f;
    f.chunks = kReadyChunks;
    f.exit = 3;
    f.marker = MarkerOf(e);
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
    CHECK(!fs::exists(MarkerOf(e)));
  }
  g_row = "flow_marker_ready";
  {
    Env e = MakeEnv("marker_ready");
    Fake f;
    f.chunks = kReadyChunks;
    f.marker = MarkerOf(e);
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
    CHECK(ReadAll(MarkerOf(e)) == kFakeMarker);
  }
  g_row = "flow_marker_before_kept";  // M before the start, the child never rewrote it: not this run's, kept
  {
    Env e = MakeEnv("marker_before");
    WriteFile(MarkerOf(e), "earlier\n");
    Fake f;
    f.chunks = {"@phase checking\n"};
    f.exit = 1;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.requests.size() == 1);  // a child was started
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
    CHECK(ReadAll(MarkerOf(e)) == "earlier\n");
  }
  g_row = "flow_marker_no_child_kept";  // no child started (start_null): M untouched
  {
    Env e = MakeEnv("marker_nochild");
    WriteFile(MarkerOf(e), "earlier\n");
    Fake f;
    f.start_null = true;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
    CHECK(ReadAll(MarkerOf(e)) == "earlier\n");
  }
  g_row = "flow_marker_rewritten";  // M before the start, rewritten by the child, then a failure: this run's, removed
  {
    Env e = MakeEnv("marker_rewritten");
    WriteFile(MarkerOf(e), "earlier\n");
    Fake f;
    f.chunks = {"@phase writing\n"};
    f.exit = 1;
    f.marker = MarkerOf(e);
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
    CHECK(!fs::exists(MarkerOf(e)));
  }
  g_row = "flow_marker_same_bytes_rewritten";  // the child rewrote M with the same bytes (the same library): a new write
  {                                            // time makes it this run's, removed
    Env e = MakeEnv("marker_same_bytes");
    WriteFile(MarkerOf(e), kFakeMarker);
    std::this_thread::sleep_for(std::chrono::milliseconds(50));  // a write time the child's rewrite cannot share
    Fake f;
    f.chunks = {"@phase writing\n"};
    f.exit = 1;
    f.marker = MarkerOf(e);
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
    CHECK(!fs::exists(MarkerOf(e)));
  }
  g_row = "flow_marker_shutdown";  // game exit mid-run (Shutdown's cancel path): no M once the worker ended
  {
    Env e = MakeEnv("marker_shutdown");
    Fake f;
    f.real_thread = true;
    f.until_kill = true;
    f.kills_needed = 2;
    f.chunks = {"@phase writing\n"};
    f.marker = MarkerOf(e);
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    const auto end = Clock::now() + std::chrono::seconds(3);
    while (f.job->running_calls.load() < 3 && Clock::now() < end)
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    CHECK(ReadAll(MarkerOf(e)) == kFakeMarker);
    CHECK(flow.Shutdown(std::chrono::milliseconds(2000)));
    CHECK(!fs::exists(MarkerOf(e)));  // gone when Shutdown returned true (the worker had finished), before any join
    if (f.thread.joinable()) f.thread.join();
    CHECK(f.pending_calls == std::vector<bool>{true});
  }
}

// ---- Failed costumes (0.4.46 review B1) ------------------------------------------------------------------------------
// The importer's report as importer.py writes it (json.dump, indent=1, sort_keys=True; this text is json.dumps' own
// output for a cut-down report): kas04 failed on both routes, gen03 on one, ein05 is the known skip every import has.
// The reasons hold quotes, brackets and the word "failed", and conversions.*.totals.failed is another "failed" key.
static const std::string kReportHead = R"JSON({
 "actions": [],
 "archived_previous": null,
 "conversions": {
  "editor": {
   "report": "C:\\ud\\x.json",
   "totals": {
    "failed": 3,
    "skipped": 1
   }
  }
 },
)JSON";
static const std::string kReportFailed = R"JSON( "failed": [
  {
   "asset": "kas04",
   "reason": "failed twice: attempt 1: \"failed\": [ ] } \\ end",
   "route": "editor"
  },
  {
   "asset": "kas04",
   "reason": "failed twice: timeout",
   "route": "pivot"
  },
  {
   "asset": "gen03",
   "reason": "\u00dc \"",
   "route": "editor"
  }
 ],
)JSON";
static const std::string kReportNoneFailed = " \"failed\": [],\n";
static const std::string kReportMid = R"JSON( "format": 1,
 "library": {
  "outfits": 240,
  "per_character": {
   "1": {
    "outfits": 240
   }
  }
 },
)JSON";
static const std::string kReportPlanFailures = R"JSON( "plan_failures": [
  {
   "character": 7,
   "reason": "no body"
  }
 ],
)JSON";
static const std::string kReportNoPlanFailures = " \"plan_failures\": [],\n";
static const std::string kReportTail = R"JSON( "plans_removed": true,
 "result": "ready",
 "seconds": 12.5,
 "skipped": [
  {
   "asset": "ein05",
   "reason": "ein05: skipped (known editor failure)",
   "route": "editor"
  }
 ]
}
)JSON";
static std::string ReportText(bool failed, bool plan_failures) {
  return kReportHead + (failed ? kReportFailed : kReportNoneFailed) + kReportMid +
         (plan_failures ? kReportPlanFailures : kReportNoPlanFailures) + kReportTail;
}
// A format 2 manifest with `outfits` costumes, its other lines holding the word too. `rows`: each costume's hairstyles.
static std::string ManifestOf(int outfits, const std::string& rows = "none") {
  std::string text = "doa4-costumes 2\n# outfit 9 old 1 none\nfile outfit.tpr 3 "  // the file holds "abc"
                     "a9993e364706816aba3e25717850c26c9cd0d89d\n";
  for (int i = 0; i < outfits; ++i) {
    text += "outfit 1 kas" + std::to_string(i) + " 2 " + rows + "\nbody outfit.tpr outfit.tpr\nbody default\n";
  }
  return text;
}

static void TestReadFailures() {
  g_row = "read_failures";
  const fs::path root = Fresh("failures");
  const auto read = [&](const std::string& text) {
    WriteFile(root / "r.json", text);
    return ReadFailures(root / "r.json");
  };
  auto f = read(ReportText(true, false));
  CHECK(f && f->costumes == 2 && f->characters == 0 && f->any());  // kas04 once, gen03; never ein05
  f = read(ReportText(true, true));
  CHECK(f && f->costumes == 2 && f->characters == 1 && f->any());
  f = read(ReportText(false, true));
  CHECK(f && f->costumes == 0 && f->characters == 1 && f->any());
  f = read(ReportText(false, false));  // a complete import: ein05 alone is skipped
  CHECK(f && f->costumes == 0 && f->characters == 0 && !f->any());
  f = read("{\"failed\":[{\"asset\":\"kas04\"},{\"asset\":\"kas05\"}],\"plan_failures\":[]}");  // no white space
  CHECK(f && f->costumes == 2);
  // no answer: missing, empty, cut short, not JSON, not a report
  CHECK(!ReadFailures(root / "none.json"));
  CHECK(!ReadFailures(fs::path()));
  CHECK(!read(""));
  const std::string whole = ReportText(true, true);
  CHECK(!read(whole.substr(0, whole.size() - 3)));
  CHECK(!read(whole.substr(0, whole.size() / 3)));
  CHECK(!read("importer: done"));
  CHECK(!read("[]"));
  CHECK(!read(kReportHead + kReportMid + kReportNoPlanFailures + kReportTail));  // only totals has a "failed" key
  CHECK(!read("{\"failed\": 3, \"plan_failures\": []}"));
  // nested deeper than any report (whole JSON, so only the depth can refuse it), and far past what a stack holds
  const auto nested = [](size_t n) { return std::string(n, '[') + std::string(n, ']'); };
  CHECK(read("{\"actions\": " + nested(20) + ", \"failed\": []}"));
  CHECK(!read("{\"actions\": " + nested(100) + ", \"failed\": []}"));
  CHECK(!read("{\"actions\": " + nested(200000) + ", \"failed\": []}"));
}

// ---- What an import need not make again ----------------------------------------------------------------------------------
static std::string Sha1Of(const std::string& text) { return doa4::gamefiles::Sha1Hex(text.data(), text.size()); }

// A finished import of costumes as importer.py leaves it: `folder` with manifest.txt, its file and the version file, and the
// report. `names` and `bytes` are what the report says of the library.
struct MadeCostumes {
  int library = 5, conversion = 2, costumes = 4;
  bool failed = false, plan_failures = false, report = true;
  std::string result = "ready", names = "\"outfit.tpr\": \"kas04.tpr\"";
  int more_bytes = 0;
  std::string stamp = "20261127-180001";
  std::string more = {};  // lines of its manifest
  int parts = 0, packages = 0;
  std::string Manifest() const { return ManifestOf(costumes) + more; }
  void Write(const fs::path& ud, const fs::path& folder) const {
    WriteFile(folder / "manifest.txt", Manifest());
    WriteFile(folder / "outfit.tpr", "abc");
    WriteFile(folder / "doa2u-import.json", "{\"conversion_version\": " + std::to_string(conversion) + ", \"library_version\": " +
                                                std::to_string(library) + "}\n");
    if (!report) return;
    WriteFile(ud / "costumes_work" / ("doa2u-import-" + stamp + ".json"),
              kReportHead + (failed ? kReportFailed : kReportNoneFailed) + " \"library\": {\n  \"files\": 1,\n  \"manifest_bytes\": " +
                  std::to_string(int(Manifest().size()) + more_bytes) + ",\n  \"names\": {" + names + "},\n  \"outfits\": " + std::to_string(costumes) +
                  ",\n  \"packages\": " + std::to_string(packages) + ",\n  \"parts\": " + std::to_string(parts) + "\n },\n" +
                  (plan_failures ? kReportPlanFailures : kReportNoPlanFailures) + " \"result\": \"" + result + "\"\n}\n");
  }
};

// A set of stages as stages/run.py leaves it. `leave_out`: a file that manifest.txt does not list.
static std::string PutStages(const fs::path& folder, int version = 3, Lines stages = {"frozen_peaks", "new_zack_island", "aquarium"},
                             const std::string& leave_out = {}, bool upscaled = false) {
  std::string manifest = "version 1\nstages_version " + std::to_string(version) + "\n";
  for (const auto& stage : stages) manifest += "stage " + stage + " " + std::to_string(version) + " " + std::string(64, 'a') + "\n";
  for (const auto& stage : stages) {
    for (const std::string file : {"stage.tp.pak", "stage_dat.bin.pak", "motion.bin", "sfx_a.wav", "stage_hd.tp.pak"}) {
      const std::string name = stage + "." + file, bytes = name + " of version " + std::to_string(version);
      if (name == leave_out || (file == "stage_hd.tp.pak" && !upscaled)) continue;
      WriteFile(folder / name, bytes);
      manifest += "file " + name + " " + std::to_string(bytes.size()) + " " + Sha1Of(bytes) + "\n";
    }
  }
  WriteFile(folder / "manifest.txt", manifest);
  return manifest;
}
static std::string ReadText(const fs::path& p) {
  std::ifstream f(p, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
}
// <folder> waits for the next start: its marker, <work>/<name>.ready.
static void PutMarker(const fs::path& folder, const fs::path& marker) {
  WriteFile(marker, Sha1Of(ReadText(folder / "manifest.txt")) + "\n");
}

static void TestVersionsOfNextImport() {
  g_row = "versions_of_next_import";
  const fs::path root = Fresh("next");
  const fs::path exe = MakeExe(root);
  const auto is = [](const NextVersions& v, std::optional<int> library, std::optional<int> conversion, std::optional<int> stages) {
    return v.library == library && v.conversion == conversion && v.stages == stages;
  };
  CHECK(is(VersionsOfNextImport(exe, std::nullopt), {}, {}, {}));  // an importer without those files
  WriteFile(BundledVersionFile(exe), "{\"conversion_version\": 2, \"library_version\": 5}\n");
  CHECK(BundledStagesFile(exe) == exe / "doa2u" / "importer" / "doa2u_importer" / "data" / "expected_stages.json");
  WriteFile(BundledStagesFile(exe), "{\n \"stages_version\": 3,\n \"doa4\": {}}\n");
  CHECK(is(VersionsOfNextImport(exe, std::nullopt), 5, 2, 3));
  doa4::doa2u_importer::Pin pin;
  pin.content_id = kPinId;
  pin.library_version = 15;
  pin.conversion_version = 12;
  pin.stages_version = 13;
  CHECK(is(VersionsOfNextImport(exe, pin), 15, 12, 13));  // another importer is in place: the pin's is downloaded first
  pin.stages_version = pin.conversion_version = 0;        // not known, and the old importer's numbers are no answer
  CHECK(is(VersionsOfNextImport(exe, pin), 15, {}, {}));
  pin.stages_version = 13;
  InstallImporter(exe, kPinId);  // the pin's importer is the one that runs: its own numbers
  CHECK(is(VersionsOfNextImport(exe, pin), 15, 2, 3));
}

static void TestCostumesCurrent() {
  const NextVersions next{5, 2, 3};
  struct Case {
    const char* row;
    MadeCostumes made;
    bool current;
  };
  const Case cases[] = {
      {"costumes_current", {}, true},
      {"costumes_current_newer", {.library = 6, .conversion = 3}, true},
      {"costumes_older_library", {.library = 4}, false},
      {"costumes_older_conversion", {.conversion = 1}, false},
      {"costumes_failed", {.failed = true}, false},
      {"costumes_character_failed", {.plan_failures = true}, false},
      {"costumes_no_report", {.report = false}, false},
      {"costumes_report_of_a_refusal", {.result = "refused"}, false},
      {"costumes_report_of_other_files", {.names = "\"other.tpr\": \"x\""}, false},
      {"costumes_report_of_more_files", {.names = "\"other.tpr\": \"x\", \"outfit.tpr\": \"x\""}, false},
      {"costumes_report_of_other_size", {.more_bytes = 1}, false},
  };
  for (const Case& c : cases) {
    g_row = c.row;
    const fs::path ud = Fresh(c.row);
    c.made.Write(ud, ud / "costumes" / "doa2u");
    CHECK(CostumesCurrent(ud, next) == c.current);
  }
  g_row = "costumes_current_edges";
  {
    const fs::path ud = Fresh("costumes_edges"), installed = ud / "costumes" / "doa2u", work = ud / "costumes_work";
    CHECK(!CostumesCurrent(ud, next));  // nothing installed
    MadeCostumes{}.Write(ud, installed);
    CHECK(CostumesCurrent(ud, next));
    CHECK(!CostumesCurrent(ud, {std::nullopt, 2, 3}) && !CostumesCurrent(ud, {5, std::nullopt, 3}));
    CHECK(CostumesCurrent(ud, {5, 2, std::nullopt}));
    WriteFile(work / "doa2u-import-20260101-000000.json", "half a rep");
    CHECK(CostumesCurrent(ud, next));
    // a second report that names the same files, with failures: which of the two is this library's is not known
    MadeCostumes{.failed = true, .stamp = "20261128-180001"}.Write(ud, Fresh("elsewhere"));
    CHECK(!CostumesCurrent(ud, next));
  }
  // The library that waits is the one that counts: the newer place first, and only with its marker.
  g_row = "costumes_in_use";
  {
    const fs::path ud = Fresh("costumes_waiting"), installed = ud / "costumes" / "doa2u", work = ud / "costumes_work";
    const auto in_use = [&](const fs::path& folder, bool waits) {
      const InUse got = FindInUse(kSwapGame, ud);
      return got.folder == folder && got.waits == waits;
    };
    CHECK(in_use(installed, false));
    MadeCostumes{}.Write(ud, installed);
    MadeCostumes{.library = 4, .costumes = 3, .stamp = "2"}.Write(ud, work / "doa2u.finished");
    CHECK(in_use(installed, false) && CostumesCurrent(ud, next));  // no marker
    PutMarker(work / "doa2u.finished", work / "doa2u.finished.ready");
    CHECK(in_use(work / "doa2u.finished", true) && !CostumesCurrent(ud, next));
    MadeCostumes{.costumes = 6, .stamp = "3"}.Write(ud, work / "doa2u.new");
    CHECK(in_use(work / "doa2u.finished", true));
    PutMarker(work / "doa2u.new", work / "doa2u.ready");
    CHECK(in_use(work / "doa2u.new", true) && CostumesCurrent(ud, next));
  }
}

static void TestStagesCurrent() {
  const NextVersions next{5, 2, 3};
  g_row = "stages_current";
  const auto current = [&](const char* what, const auto&... arguments) {
    const fs::path ud = Fresh(what);
    PutStages(ud / "stages" / "doa2u", arguments...);
    return StagesCurrent(ud, next);
  };
  const Lines all = {"frozen_peaks", "new_zack_island", "aquarium"};
  CHECK(!StagesCurrent(Fresh("no_stages"), next));
  CHECK(current("stages", 3));
  CHECK(current("stages_newer", 4));
  CHECK(!current("stages_older", 2));
  CHECK(!current("stages_two", 3, Lines{"frozen_peaks", "aquarium"}));
  for (const char* file : {"stage.tp.pak", "stage_dat.bin.pak", "motion.bin"}) {
    CHECK(!current("stages_no_file", 3, all, std::string("new_zack_island.") + file));
  }
  CHECK(current("stages_no_sound", 3, all, std::string("aquarium.sfx_a.wav")));  // the list of one's files is the importer's
  CHECK(current("stages_upscaled", 3, all, std::string(), true));
  const fs::path ud = Fresh("stages_waiting"), work = ud / "stages_work";
  PutStages(ud / "stages" / "doa2u");
  CHECK(!StagesCurrent(ud, {5, 2, std::nullopt}));
  CHECK(StagesCurrent(ud, {std::nullopt, std::nullopt, 3}));
  PutStages(work / "doa2u.new", 2);
  CHECK(StagesCurrent(ud, next));
  PutMarker(work / "doa2u.new", work / "doa2u.ready");
  CHECK(!StagesCurrent(ud, next));
  CHECK(FindInUse(kStageSwap, ud).folder == work / "doa2u.new" && FindInUse(kStageSwap, ud).waits);
  WriteFile(ud / "stages" / "doa2u" / "manifest.txt", "something else");
  fs::remove(work / "doa2u.ready");
  CHECK(!StagesCurrent(ud, next));
}

static void TestFailedText() {
  g_row = "failed_text";
  const auto text = [](int costumes, int characters) {
    ImportFailures f;
    f.costumes = costumes;
    f.characters = characters;
    return FailedText(f);
  };
  CHECK(text(1, 0) == "1 costume could not be converted");
  CHECK(text(3, 0) == "3 costumes could not be converted");
  CHECK(text(0, 1) == "The costumes of 1 character could not be converted");
  CHECK(text(0, 2) == "The costumes of 2 characters could not be converted");
  CHECK(text(1, 1) == "1 costume and all those of 1 character could not be converted");
  CHECK(text(3, 2) == "3 costumes and all those of 2 characters could not be converted");
  Result r;
  r.outcome = Outcome::kReady;
  r.failures.costumes = 3;
  CHECK_LINES(ResultLinesFor(r, "C:/ud"),
              (Lines{S(kReadyLine), "3 costumes could not be converted. Importing again after the restart may fix it.",
                     S(kRestartLine)}));
  r.outcome = Outcome::kKeptInstalled;
  r.new_costumes = 240;
  r.kept_costumes = 255;
  CHECK_LINES(ResultLinesFor(r, "C:/ud"),
              (Lines{"3 costumes could not be converted, so this import has fewer costumes (240) than the ones you have "
                     "(255). The ones you have stay in use.",
                     "Importing again may fix it."}));
  r.log = "C:/ud/x.log";
  const Lines with_log = ResultLinesFor(r, "C:/ud");
  CHECK(with_log.size() == 3 && with_log.back() == "Log: C:/ud/x.log");
}

// One run whose importer ends ready with a new library of `made` costumes and the report `report` ("" = none written),
// over an installed library of `have` costumes (-1 = none).
struct FailedRun {
  Env e;
  Fake f;
  std::unique_ptr<Flow> flow;
  fs::path N, M, C;
  std::string made_rows = "none";
  fs::path busy;  // a file that nothing else can read while the import is judged
  std::FILE* alone = nullptr;
  FailedRun(const std::string& what, int made, int have, const std::string& report, bool image = false,
            const std::string& have_rows = "none") {
    e = MakeEnv(what);
    N = e.ud / "costumes_work" / "doa2u.new";
    M = e.ud / "costumes_work" / "doa2u.ready";
    C = e.ud / "costumes" / "doa2u";
    if (have >= 0) {
      WriteFile(C / "manifest.txt", ManifestOf(have, have_rows));
      WriteFile(C / "outfit.tpr", "abc");
    }
    const fs::path report_path = e.ud / "costumes_work" / "doa2u-import-1.json";
    f.chunks = {"@phase writing\n", "@phase ready\n@result ready " + doa4::Utf8Generic(report_path) + "\n"};
    f.writes = [this, made, report, report_path] {
      WriteFile(N / "manifest.txt", ManifestOf(made, made_rows));
      WriteFile(M, "marker of the new library\n");
      if (!report.empty()) WriteFile(report_path, report);
      if (hold_marker) held.open(M, std::ios::binary);
#if defined(_WIN32)
      for (int i = 0; i < 100 && !busy.empty() && !alone; ++i) {  // the PC's own scanner may hold a file just written
        if (i > 0) std::this_thread::sleep_for(std::chrono::milliseconds(20));
        alone = _fsopen(busy.string().c_str(), "rb", _SH_DENYRW);
      }
      CHECK(busy.empty() || alone != nullptr);
#endif
    };
    if (image) WriteFile(e.root / "d.iso", "x");
    source = image ? e.root / "d.iso" : e.src;
  }
  fs::path source;
  bool hold_marker = false;
  std::ifstream held;
  void Go() {
    flow = std::make_unique<Flow>(f.Make());
    flow->SetSource(source);
    CHECK(flow->Start(e.game, e.ud, e.exe));
    CHECK(flow->result().has_value());
    if (alone) std::fclose(alone);
    alone = nullptr;
  }
  bool Is(Outcome o) const { return flow->result() && flow->result()->outcome == o; }
};

static void TestFailedCostumes() {
  g_row = "failed_smaller_kept";  // 4 made, 2 failed, 5 installed: the installed library stays
  {
    FailedRun x("failed_kept", 4, 5, ReportText(true, false), /*image=*/true);
    const fs::path disc_file = DiscFolder(x.e.ud) / "DOA2" / "datahdd.afs";
    WriteFile(disc_file, "kept for the retry");
    x.Go();
    CHECK(x.Is(Outcome::kKeptInstalled));
    CHECK(!fs::exists(x.M));                                // the next start's swap leaves N alone
    CHECK(ReadAll(x.N / "manifest.txt") == ManifestOf(4));  // N stays for the next import to use up
    CHECK(ReadAll(x.C / "manifest.txt") == ManifestOf(5));
    CHECK(x.flow->result() && x.flow->result()->failures.costumes == 2);
    CHECK_LINES(x.flow->ResultLines(),
                (Lines{"2 costumes could not be converted, so this import has fewer costumes (4) than the ones you have "
                       "(5). The ones you have stay in use.",
                       "Importing again may fix it.", "Log: " + doa4::Utf8(LogOf(x.e)), S(kStagesReadyLine), S(kRestartLine)}));
    CHECK(x.flow->can_retry() && x.flow->back_offered());
    CHECK(x.f.pending_calls == std::vector<bool>{true});  // the next start offers the import again
    CHECK(fs::exists(disc_file));
    CHECK(AnyHas(x.f.logs, "result kKeptInstalled"));
  }
  g_row = "failed_character_kept";  // a whole character missing counts as a failure too
  {
    FailedRun x("failed_character", 4, 5, ReportText(false, true));
    x.Go();
    CHECK(x.Is(Outcome::kKeptInstalled));
    CHECK(!fs::exists(x.M));
  }
  g_row = "failed_not_smaller_installed";  // the same number as installed: put in place as always, and told
  {
    FailedRun x("failed_equal", 5, 5, ReportText(true, false));
    x.Go();
    CHECK(x.Is(Outcome::kReady));
    CHECK(ReadAll(x.M) == "marker of the new library\n");
    CHECK_LINES(x.flow->ResultLines(),
                (Lines{S(kReadyLine), "2 costumes could not be converted. Importing again after the restart may fix it.",
                       S(kStagesReadyLine), S(kRestartLine)}));
    CHECK(x.f.pending_calls == (std::vector<bool>{true, false}));
  }
  // The same number of costumes (or more), but a failed model took hairstyles with it: the installed library stays.
  for (const int made : {5, 6}) {
    g_row = made == 5 ? "failed_fewer_looks_kept" : "failed_fewer_looks_more_costumes";
    FailedRun x("failed_looks", made, 5, ReportText(true, false), /*image=*/false, "h0,h1,none");
    x.made_rows = "h0,none";
    x.Go();
    CHECK(x.Is(Outcome::kKeptInstalled));
    CHECK(!fs::exists(x.M));
    CHECK_LINES(x.flow->ResultLines(),
                (Lines{"2 costumes could not be converted, so this import has fewer costumes or hairstyles than the ones "
                       "you have. The ones you have stay in use.",
                       "Importing again may fix it.", "Log: " + doa4::Utf8(LogOf(x.e)), S(kStagesReadyLine), S(kRestartLine)}));
  }
  g_row = "failed_installed_damaged";  // the installed library has a damaged file: the new one repairs it, though smaller
  {
    FailedRun x("failed_damaged", 4, 5, ReportText(true, false));
    WriteFile(x.C / "outfit.tpr", std::string(3, '\0'));
    x.Go();
    CHECK(x.Is(Outcome::kReady));
    CHECK(fs::exists(x.M));
    CHECK(AnyHas(x.flow->ResultLines(), "2 costumes could not be converted."));
    CHECK(AnyHas(x.f.logs, "outfit.tpr does not hold what the import wrote"));
  }
#if defined(_WIN32)
  // A file of the installed library cannot be read just now (another program holds it): not damage, so it stays.
  for (const char* name : {"outfit.tpr", "manifest.txt"}) {
    g_row = name[0] == 'o' ? "failed_installed_busy" : "failed_installed_busy_manifest";
    FailedRun x("failed_busy", 4, 5, ReportText(true, false));
    x.busy = x.C / name;
    x.Go();
    CHECK(x.Is(Outcome::kKeptInstalled));
    CHECK(!fs::exists(x.M));
    CHECK(AnyHas(x.flow->ResultLines(), name[0] == 'o' ? "fewer costumes (4) than the ones you have (5)."
                                                       : "could not be compared with the costumes you have."));
    CHECK(AnyHas(x.f.logs, std::string(name) + " cannot be read right now"));
  }
  // The new library's manifest cannot be read just now, so its size is not known: with failures the installed one stays.
  g_row = "failed_new_busy";
  {
    FailedRun x("failed_new_busy", 1, 20, ReportText(true, false));
    x.busy = x.N / "manifest.txt";
    x.Go();
    CHECK(x.Is(Outcome::kKeptInstalled));
    CHECK(!fs::exists(x.M));
    CHECK_LINES(x.flow->ResultLines(),
                (Lines{"2 costumes could not be converted, and this import could not be compared with the costumes you "
                       "have. The ones you have stay in use.",
                       "Importing again may fix it.", "Log: " + doa4::Utf8(LogOf(x.e)), S(kStagesReadyLine), S(kRestartLine)}));
  }
  // An installed manifest that can never be read stops only imports with failures; one without them is installed, and the
  // old library goes to costumes_old as always.
  for (const int made : {6, 4}) {
    g_row = made == 6 ? "clean_over_busy_manifest" : "clean_smaller_over_busy_manifest";
    FailedRun x("clean_over_busy", made, 5, ReportText(false, false));
    x.busy = x.C / "manifest.txt";
    x.Go();
    CHECK(x.Is(Outcome::kReady));
    CHECK(fs::exists(x.M));
    CHECK_LINES(x.flow->ResultLines(), (Lines{S(kReadyLine), S(kStagesReadyLine), S(kRestartLine)}));
    const std::string manifest = ManifestOf(made);  // the fake importer's marker and files, made to match
    WriteFile(x.N / "outfit.tpr", "abc");
    WriteFile(x.M, doa4::gamefiles::Sha1Hex(manifest.data(), manifest.size()) + "\n");
    CHECK(CompleteSwapAtStart(x.e.ud, nullptr).empty());
    CHECK(ReadAll(x.C / "manifest.txt") == manifest);
    int kept = 0;
    for (const auto& entry : fs::directory_iterator(x.e.ud / "costumes_old")) {
      kept += ReadAll(entry.path() / "manifest.txt") == ManifestOf(5);
    }
    CHECK(kept == 1);
  }
  g_row = "failed_new_busy_first";  // nothing installed: ready, as ever
  {
    FailedRun x("failed_new_busy_first", 1, -1, ReportText(true, false));
    x.busy = x.N / "manifest.txt";
    x.Go();
    CHECK(x.Is(Outcome::kReady));
    CHECK(fs::exists(x.M));
  }
#endif
  g_row = "failed_nothing_installed";
  {
    FailedRun x("failed_first", 4, -1, ReportText(true, false));
    x.Go();
    CHECK(x.Is(Outcome::kReady));
    CHECK(fs::exists(x.M));
    CHECK(AnyHas(x.flow->ResultLines(), "2 costumes could not be converted."));
  }
  g_row = "smaller_without_failures";  // another source picked on purpose: installed, no word of failures
  {
    FailedRun x("smaller_clean", 1, 5, ReportText(false, false));
    x.Go();
    CHECK(x.Is(Outcome::kReady));
    CHECK(fs::exists(x.M));
    CHECK_LINES(x.flow->ResultLines(), (Lines{S(kReadyLine), S(kStagesReadyLine), S(kRestartLine)}));
  }
  g_row = "failed_report_missing";  // no report: today's text and a log line
  {
    FailedRun x("failed_no_report", 4, 5, "");
    x.Go();
    CHECK(x.Is(Outcome::kReady));
    CHECK(fs::exists(x.M));
    CHECK_LINES(x.flow->ResultLines(), (Lines{S(kReadyLine), S(kStagesReadyLine), S(kRestartLine)}));
    CHECK(AnyHas(x.f.logs, "doa2u-import-1.json could not be read"));
  }
#if defined(_WIN32)
  g_row = "failed_marker_held";  // M cannot be removed: the next start will install N, so the text must say that
  {
    FailedRun x("failed_held", 4, 5, ReportText(true, false));
    x.hold_marker = true;
    x.Go();
    CHECK(x.held.is_open());
    CHECK(fs::exists(x.M));
    CHECK(x.Is(Outcome::kReady));
    CHECK(AnyHas(x.flow->ResultLines(), S(kReadyLine)));
    CHECK(AnyHas(x.f.logs, "could not remove"));
    x.held.close();
  }
#endif
}

// 0.4.46 review B5: an import finished in this session waits for the restart; another import is started and does not end
// ready. The importer moves a finished N to costumes_old before anything else, so the flow sets it aside first.
static void TestFinishedLibraryKept() {
  const auto finish = [](const Env& e, int costumes) {  // what a ready import leaves
    const std::string manifest = ManifestOf(costumes);
    WriteFile(NewManifestOf(e), manifest);
    WriteFile(NewManifestOf(e).parent_path() / "outfit.tpr", "abc");
    WriteFile(MarkerOf(e), doa4::gamefiles::Sha1Hex(manifest.data(), manifest.size()) + "\n");
  };
  const auto installed = [](const Env& e) { return ReadAll(e.ud / "costumes" / "doa2u" / "manifest.txt"); };
  g_row = "finished_then_cancelled";
  {
    Env e = MakeEnv("finished_cancelled");
    const std::string manifest = "doa4-costumes 2\noutfit 1 kas01 1 none\n";
    WriteFile(NewManifestOf(e), manifest);
    WriteFile(MarkerOf(e), doa4::gamefiles::Sha1Hex(manifest.data(), manifest.size()) + "\n");
    Fake f;
    f.real_thread = true;
    f.until_kill = true;
    f.chunks = {"@phase converting\n@progress 9 9\n"};
    bool there = true;
    f.writes = [&] {
      there = fs::exists(MarkerOf(e)) || fs::exists(NewManifestOf(e));
      fs::remove(MarkerOf(e));  // importer.py's leftover rule: a library it finds there is moved away
      WriteFile(NewManifestOf(e), "half\n");
    };
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    const auto end = Clock::now() + std::chrono::seconds(3);
    while (f.job->running_calls.load() < 3 && Clock::now() < end)
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    flow.Cancel();
    CHECK(f.PumpUntilResult(flow));
    if (f.thread.joinable()) f.thread.join();
    CHECK(flow.result() && flow.result()->outcome == Outcome::kCancelled);
    CHECK(!there);
    CHECK(CompleteSwapAtStart(e.ud, nullptr).empty());  // the restart
    CHECK(installed(e) == manifest);
    CHECK(AnyHas(f.logs, "doa2u.finished"));
  }
  g_row = "finished_then_smaller";  // the library that waits is the one a smaller import is compared with
  {
    Env e = MakeEnv("finished_smaller");
    WriteFile(e.ud / "costumes" / "doa2u" / "manifest.txt", ManifestOf(2));
    finish(e, 5);
    const fs::path report = e.ud / "costumes_work" / "doa2u-import-2.json";
    Fake f;
    f.chunks = {"@phase ready\n@result ready " + doa4::Utf8Generic(report) + "\n"};
    f.writes = [&] {
      finish(e, 4);
      WriteFile(report, ReportText(true, false));
    };
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kKeptInstalled);
    CHECK(flow.result() && flow.result()->stages && flow.result()->stages->state == StageResult::State::kOk);
    CHECK(flow.result() && flow.result()->new_costumes == 4 && flow.result()->kept_costumes == 5);
    CHECK(!fs::exists(MarkerOf(e)));
  }
  g_row = "finished_never_started";  // the disc cannot be read: no importer ran, so nothing was moved
  {
    Env e = MakeEnv("finished_no_start");
    finish(e, 5);
    WriteFile(e.root / "d.iso", "x");
    Fake f;
    f.disc = {DiscResult::kReadError, "d.iso"};
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReadError);
    CHECK(ReadAll(NewManifestOf(e)) == ManifestOf(5));
    CHECK(fs::exists(MarkerOf(e)));
  }
}

// ---- The importer download (importer download plan Task 3) --------------------------------------------------------------
namespace dl = doa4::doa2u_importer;
using GetOutcome = dl::GetResult::Outcome;

// Sizes that are not whole MiB (R-PF8, digest A11): 182 MiB + 1 byte and 432 MiB + 1 byte, so ceil, floor and round
// give different figures (183 / 182, 433 / 432).
static dl::Pin TestPin() {
  dl::Pin p;
  p.name = "DOA2U-importer-0123456789ab.zip";
  p.sha256 = "aa00bb11cc22dd33ee44ff5566778899aa00bb11cc22dd33ee44ff5566778899";
  p.zip_bytes = 190840833;
  p.unpacked_bytes = 452984833;
  p.files = 783;
  p.content_id = kPinId;
  p.library_version = 4;
  return p;
}
static bool SamePin(const dl::Pin& a, const dl::Pin& b) {
  return a.name == b.name && a.sha256 == b.sha256 && a.zip_bytes == b.zip_bytes &&
         a.unpacked_bytes == b.unpacked_bytes && a.files == b.files && a.content_id == b.content_id &&
         a.library_version == b.library_version;
}
static const std::string kNoteText =
    "The first import downloads the DOA2U importer from GitHub (about 183 MB, about 433 MB on disk).";
static dl::GetProgress GP(dl::GetProgress::Step step, uint64_t done, uint64_t total) {
  dl::GetProgress g;
  g.step = step;
  g.done = done;
  g.total = total;
  return g;
}
// A release-exe folder: python.exe present or not, and a marker with `marker_id` ("" = none). doa2u_absent removes the
// whole doa2u folder.
static Env MakeReleaseEnv(const std::string& what, bool python, const std::string& marker_id,
                          bool doa2u_absent = false) {
  Env e = MakeEnv(what);
  if (!python) fs::remove(PythonExe(e.exe));
  if (!marker_id.empty()) WriteFile(e.exe / "doa2u" / "importer.json", MarkerJson(marker_id));
  if (doa2u_absent) fs::remove_all(e.exe / "doa2u");
  return e;
}

// R-PF3: the flow and get.cpp read one python path, one MB rule and one library_version rule.
static void TestDownloadAgreement() {
  g_row = "agree_python_path";
  {
    const fs::path exe = Fresh("agree") / "exe";
    CHECK(PythonExe(exe) == exe / dl::kFolder / doa4::PathFromUtf8(dl::kPythonRel));
    CHECK(dl::Decide(exe, std::nullopt) == dl::Need::kMissing);
    WriteFile(PythonExe(exe), "MZ");
    CHECK(dl::Decide(exe, std::nullopt) == dl::Need::kUse);  // Decide reads the very file PythonExe names
    WriteFile(exe / dl::kFolder / dl::kMarkerName, MarkerJson(kPinId));
    CHECK(dl::Decide(exe, TestPin()) == dl::Need::kUse);
    fs::remove(PythonExe(exe));
    CHECK(dl::Decide(exe, TestPin()) == dl::Need::kDownload);
  }
#ifdef _WIN32
  // T3-m1: the native string CreateProcessW gets (JobRequest::exe) and the log prints holds no '/' (path == above
  // ignores separator spelling, so it cannot see one).
  g_row = "python_path_native";
  {
    const fs::path exe = Fresh("agree_native") / "exe";
    CHECK(exe.native().find(L'/') == std::wstring::npos);  // the fixture itself has no '/'
    CHECK(PythonExe(exe).native().find(L'/') == std::wstring::npos);
    CHECK(BuildRequest(exe, exe / "ud", exe / "game", exe / "src", exe / "l.log").exe.native().find(L'/') ==
          std::wstring::npos);
  }
#endif
  g_row = "agree_format_mb";  // DownloadNote's figures are flow FormatMB's (D2)
  {
    const fs::path exe = Fresh("agree_mb") / "exe";  // no doa2u: a download is due
    const uint64_t mib = uint64_t(1) << 20;
    for (uint64_t zip : {uint64_t(0), uint64_t(1), mib - 1, mib, mib + 1, uint64_t(190840832), uint64_t(190840833)}) {
      dl::Pin p = TestPin();
      p.zip_bytes = zip;
      p.unpacked_bytes = zip * 3 + 7;
      CHECK(dl::DownloadNote(exe, p) == "The first import downloads the DOA2U importer from GitHub (about " +
                                            FormatMB(zip) + ", about " + FormatMB(zip * 3 + 7) + " on disk).");
    }
    CHECK(dl::DownloadNote(exe, TestPin()) == kNoteText);
  }
  g_row = "agree_library_version";  // ReadMarker's library_version is ReadLibraryVersion's, on the same bytes
  {
    const fs::path folder = Fresh("agree_lv");
    const std::string forms[] = {"\"library_version\": 4",       "\"library_version\":12",
                                 "\"library_version\" :\t 7 ",   "\"library_version\": \"2\"",
                                 "\"library_version\": -1",      "\"library_version\": 99999999999",
                                 "\"library_version\": 123456789", "\"conversion_version\": 1",
                                 "\"library_version\":",         "\"library_version\" 5"};
    int with = 0, without = 0;
    for (const std::string& form : forms) {
      for (int lv_first = 0; lv_first < 2; ++lv_first) {
        const std::string id = "\"content_id\": \"" + kPinId + "\"";
        const std::string bytes = lv_first ? "{" + form + ", " + id + "}\n" : "{" + id + ", " + form + "}\n";
        WriteFile(folder / dl::kMarkerName, bytes);
        const std::optional<dl::Marker> m = dl::ReadMarker(folder);
        const std::optional<int> v = ReadLibraryVersion(folder / dl::kMarkerName);
        CHECK(m.has_value() && m->content_id == kPinId);
        CHECK(m && m->library_version == v);
        (v ? with : without) += 1;
      }
    }
    CHECK(with == 8 && without == 12);  // both kinds compared (not vacuous)
  }
}

static void TestReimportNotePin() {
  g_row = "reimport_note_pin";
  const fs::path root = Fresh("reimport_pin");
  const fs::path exe = root / "exe", ud = root / "ud";
  auto put = [](const fs::path& file, int v) {
    WriteFile(file, "{\"conversion_version\": 1, \"library_version\": " + std::to_string(v) + "}\n");
  };
  put(InstalledVersionFile(ud), 3);
  put(BundledVersionFile(exe), 3);
  CHECK(ReimportNote(ud, exe, 4) == kReimportLine);  // the pin wins where the two differ
  CHECK(ReimportNote(ud, exe).empty());              // control: the bundled file alone gives none
  put(InstalledVersionFile(ud), 4);
  put(BundledVersionFile(exe), 9);
  CHECK(ReimportNote(ud, exe, 4).empty());
  CHECK(ReimportNote(ud, exe) == kReimportLine);  // control: the bundled file alone would give it
  put(InstalledVersionFile(ud), 3);
  put(BundledVersionFile(exe), 5);
  CHECK(ReimportNote(ud, exe, std::nullopt) == kReimportLine);  // no pin: the bundled file, as today
  fs::remove(BundledVersionFile(exe));
  CHECK(ReimportNote(ud, exe, 4) == kReimportLine);  // before the download: no bundled file, the pin still tells
  CHECK(ReimportNote(ud, exe).empty());
  fs::remove(InstalledVersionFile(ud));
  CHECK(ReimportNote(ud, exe, 4).empty());  // nothing installed
}

// The repository's root: works whether __FILE__ is absolute (Windows .bat) or repo-relative (POSIX runner, cwd tests/host).
static fs::path RepoRoot() {
  const fs::path file(__FILE__);
  return file.is_absolute() ? file.parent_path().parent_path().parent_path() : fs::path("..") / "..";
}

// 0.4.46 review B2: the note compares conversion_version too (a fix of the converted models raises only that number).
static void TestReimportNoteConversion() {
  const auto versions = [](int conversion, int library) {
    return "{\"conversion_version\": " + std::to_string(conversion) + ", \"library_version\": " +
           std::to_string(library) + "}\n";
  };
  g_row = "conversion_version";
  {
    const fs::path root = Fresh("conversion");
    const fs::path exe = root / "exe", ud = root / "ud";
    WriteFile(root / "a.json", versions(6, 1));
    CHECK(ReadConversionVersion(root / "a.json") == 6 && ReadLibraryVersion(root / "a.json") == 1);
    WriteFile(root / "b.json", "{\"library_version\": 1}");
    CHECK(!ReadConversionVersion(root / "b.json"));
    CHECK(!ReadConversionVersion(root / "none.json"));
    WriteFile(BundledVersionFile(exe), versions(3, 5));
    WriteFile(InstalledVersionFile(ud), versions(2, 5));
    CHECK(ReimportNote(ud, exe) == kReimportLine);  // the library version is the same: the conversion alone is older
    WriteFile(InstalledVersionFile(ud), versions(3, 5));
    CHECK(ReimportNote(ud, exe).empty());
    WriteFile(InstalledVersionFile(ud), versions(4, 5));
    CHECK(ReimportNote(ud, exe).empty());  // newer
    WriteFile(InstalledVersionFile(ud), "{\"library_version\": 5}\n");  // written before conversion_version existed
    CHECK(ReimportNote(ud, exe) == kReimportLine);
    WriteFile(BundledVersionFile(exe), "{\"library_version\": 5}\n");  // nothing to compare with
    CHECK(ReimportNote(ud, exe).empty());
    // the pin's conversion_version wins over the bundled file's
    WriteFile(BundledVersionFile(exe), versions(3, 5));
    WriteFile(InstalledVersionFile(ud), versions(3, 5));
    CHECK(ReimportNote(ud, exe, 5, 4) == kReimportLine);
    CHECK(ReimportNote(ud, exe, 5, 3).empty());
    fs::remove(InstalledVersionFile(ud));
    CHECK(ReimportNote(ud, exe, 5, 4).empty());  // nothing installed
  }
  g_row = "pin_conversion_version";
  {
    dl::Pin pin = TestPin();
    pin.conversion_version = 7;
    pin.doa3_conversion_version = 9;
    const Env due = MakeReleaseEnv("conv_due", true, kOtherId), in_place = MakeReleaseEnv("conv_in_place", true, kPinId);
    CHECK(PinConversionVersion(due.exe, pin) == 7);        // a download is due: the build's number
    CHECK(!PinConversionVersion(in_place.exe, pin));       // the pinned importer is in place: its own version.json
    CHECK(!PinConversionVersion(due.exe, std::nullopt));   // self-built
    pin.conversion_version = 0;
    CHECK(!PinConversionVersion(due.exe, pin));            // not known
  }
  // DOA2U today: every library a player can have was written with conversion_version 1 (its only value so far) and
  // library_version 1 to 5, and this tree's importer still says 1. So the notes shown are the library_version ones alone:
  // nobody sees a new note, before the importer download or after it.
  g_row = "doa2u_today_no_new_note";
  {
    const fs::path tree = RepoRoot();
    const fs::path ours = tree / "tools" / "doa2u_importer" / "data" / "version.json";
    const std::optional<int> conversion = ReadConversionVersion(ours), library = ReadLibraryVersion(ours);
    CHECK(conversion == 1);  // when this fails, a model fix raised it: players do get the note then, and this row goes
    CHECK(library.value_or(0) >= 5);
    dl::Pin pin = TestPin();
    pin.library_version = library.value_or(0);
    pin.conversion_version = conversion.value_or(0);
    for (const bool in_place : {false, true}) {
      const Env e = MakeReleaseEnv(in_place ? "today_in_place" : "today_due", true, in_place ? kPinId : kOtherId);
      WriteFile(BundledVersionFile(e.exe), ReadAll(ours));
      for (int v = 1; v <= library.value_or(0); ++v) {
        WriteFile(InstalledVersionFile(e.ud), versions(1, v));
        const std::string note =
            ReimportNote(e.ud, e.exe, pin.library_version, PinConversionVersion(e.exe, pin));
        CHECK(note.empty() == (v == library.value_or(0)));  // the library_version rule, as before
      }
    }
  }
}

static void TestDownloadProgressTexts() {
  g_row = "progress_texts";
  Progress p;
  p.step = Progress::Step::kDownload;
  p.get_done = 47185920;  // 45 MiB
  p.get_total = 190840832;  // 182 MiB
  CHECK(ProgressText(p) == "Downloading the DOA2U importer: 45 of 182 MB");  // spec 4.5's example
  p.get_done = 47185921;
  p.get_total = 190840833;
  CHECK(ProgressText(p) == "Downloading the DOA2U importer: 45 of 183 MB");  // done floors, the total ceils (R-PF8)
  CHECK(ProgressFraction(p) == 47185921.0 / 190840833.0);
  p.get_done = 190840832;
  CHECK(ProgressText(p) == "Downloading the DOA2U importer: 182 of 183 MB");
  p.get_done = 190840833;
  CHECK(ProgressText(p) == "Downloading the DOA2U importer: 183 of 183 MB");  // the end: the total's figure
  CHECK(ProgressFraction(p) == 1.0);
  p.get_done = 0;
  p.get_total = 0;
  CHECK(ProgressText(p) == "Downloading the DOA2U importer: 0 of 0 MB");
  CHECK(ProgressFraction(p) == 0.0);
  p = {};
  p.step = Progress::Step::kUnpack;
  p.get_done = 300;
  p.get_total = 783;
  CHECK(ProgressText(p) == "Unpacking the DOA2U importer: 300 of 783 files");
  CHECK(ProgressFraction(p) == 300.0 / 783.0);
  p.get_total = 0;
  CHECK(ProgressFraction(p) == 0.0);
  p.eta_s = 475;  // the estimate belongs to converting only
  p.get_total = 783;
  CHECK(ProgressText(p) == "Unpacking the DOA2U importer: 300 of 783 files");

  // SameProgress sees get_done (the worker posts a download snapshot only when it changed): the flow shows each
  // distinct snapshot in order, a repeated one is not posted again
  g_row = "progress_same";
  Env e = MakeReleaseEnv("progress_same", true, "");
  Fake f;
  f.pin = TestPin();
  f.chunks = kReadyChunks;
  f.get_install = true;
  const uint64_t T = TestPin().zip_bytes, mib = uint64_t(1) << 20;
  using S = dl::GetProgress::Step;
  f.get_posts = {GP(S::kDownload, mib, T), GP(S::kDownload, mib, T),     GP(S::kDownload, 2 * mib, T),
                 GP(S::kDownload, T, T),   GP(S::kUnpack, 1, 783),        GP(S::kUnpack, 1, 783),
                 GP(S::kUnpack, 783, 783)};
  struct Snap {
    Progress::Step step;
    uint64_t done, total;
    bool operator==(const Snap& o) const { return step == o.step && done == o.done && total == o.total; }
  };
  std::vector<Snap> seen;  // the flow's download snapshots, a repeat of the one before left out
  Flow flow(f.Make());
  f.after_post = [&] {
    const Progress& p2 = flow.progress();
    if (p2.step != Progress::Step::kDownload && p2.step != Progress::Step::kUnpack) return;
    const Snap s{p2.step, p2.get_done, p2.get_total};
    if (seen.empty() || !(seen.back() == s)) seen.push_back(s);
  };
  flow.SetSource(e.src);
  CHECK(flow.Start(e.game, e.ud, e.exe));
  f.after_post = nullptr;
  CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  const std::vector<Snap> want = {{Progress::Step::kDownload, 0, T},       {Progress::Step::kDownload, mib, T},
                                  {Progress::Step::kDownload, 2 * mib, T}, {Progress::Step::kDownload, T, T},
                                  {Progress::Step::kUnpack, 1, 783},       {Progress::Step::kUnpack, 783, 783}};
  CHECK(seen == want);
  CHECK(AnyHas(f.logs, "phase Downloading the DOA2U importer: 0 of 183 MB"));
  CHECK(AnyHas(f.logs, "phase Unpacking the DOA2U importer: 1 of 783 files"));
}

static void TestDownloadFlow() {
  g_row = "missing_importer_self_built";
  {
    Env e = MakeEnv("selfmissing");
    fs::remove(PythonExe(e.exe));
    Fake f;  // no pin: self-built
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kMissingImporter);
    CHECK(flow.result() && flow.result()->detail == doa4::Utf8(PythonExe(e.exe)));
    CHECK_LINES(flow.ResultLines(),
                Lines{"The DOA2U importer files are missing from this folder. Self-built games need the doa2u folder "
                      "from tools/doa2u_stage.py."});
    CHECK(f.gets == 0 && f.run_asyncs == 0 && f.pending_calls.empty());
    CHECK(!fs::exists(e.exe / dl::kDownloadFolder));
    CHECK(flow.DownloadNote().empty());
  }
  g_row = "self_built_python_used";  // no pin, python.exe present, no marker: used as is
  {
    Env e = MakeEnv("selfuse");
    Fake f;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
    CHECK(f.gets == 0 && f.requests.size() == 1);
  }
  g_row = "release_use_installed";
  {
    Env e = MakeReleaseEnv("use_installed", true, kPinId);
    Fake f;
    f.pin = TestPin();
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
    CHECK(f.gets == 0);
    CHECK(f.requests.size() == 1 && f.requests[0].exe == PythonExe(e.exe));
    CHECK(!fs::exists(e.exe / dl::kDownloadFolder));  // nothing made for a download that is not due
  }
  g_row = "marker_hit_runs_importer";  // control (S4): an image source, the marker names the pin
  {
    Env e = MakeReleaseEnv("marker_hit", true, kPinId);
    WriteFile(e.root / "d.iso", "x");
    Fake f;
    f.pin = TestPin();
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.gets == 0);
    CHECK(f.order == (std::vector<std::string>{"extract", "start", "stages"}));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  }
  g_row = "release_download_then_import";
  {
    Env e = MakeReleaseEnv("download_import", false, "", true);
    WriteFile(e.root / "d.iso", "x");
    Fake f;
    f.pin = TestPin();
    f.chunks = kReadyChunks;
    f.get_install = true;
    f.get_result.log = "fake get: removed doa2u.old";
    using S = dl::GetProgress::Step;
    f.get_posts = {GP(S::kDownload, 47185921, 190840833), GP(S::kUnpack, 300, 783)};
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.gets == 1);
    CHECK(f.get_exe == e.exe);
    CHECK(SamePin(f.get_pin, TestPin()));
    CHECK(f.get_saw_cancel_fn && f.get_saw_progress_fn);
    CHECK(f.order == (std::vector<std::string>{"get", "extract", "start", "stages"}));  // the download before the extract
    CHECK(f.requests.size() == 1 && f.requests[0].exe == PythonExe(e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
    CHECK(fs::is_directory(e.exe / dl::kDownloadFolder));  // made by Start (GetImporter removes it on its own)
    CHECK(AnyHas(f.logs, "phase Downloading the DOA2U importer: 0 of 183 MB"));
    CHECK(AnyHas(f.logs, "phase Unpacking the DOA2U importer: 300 of 783 files"));
    CHECK(AnyHas(f.logs, "fake get: removed doa2u.old"));  // GetResult.log reaches the log
    CHECK(AnyHas(f.logs, "doa2u: importer downloaded and put in place: DOA2U-importer-0123456789ab.zip"));
    CHECK(!AnyHas(f.logs, "importer already in place"));
    CHECK(f.pending_calls == (std::vector<bool>{true, false}));
  }
  // Text fix N1a: GetImporter's early kOk (another copy, or this copy's own R-PF5 repair, put the pin's importer in
  // place after Start decided) downloaded nothing; the log says so, and the import goes on as after a download.
  g_row = "release_already_in_place";
  {
    Env e = MakeReleaseEnv("already_in_place", false, "", true);
    Fake f;
    f.pin = TestPin();
    f.chunks = kReadyChunks;
    f.get_install = true;
    f.get_result.downloaded = false;
    f.get_result.log = "the current importer is already in place: nothing downloaded";
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.gets == 1);
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
    CHECK(f.requests.size() == 1 && f.requests[0].exe == PythonExe(e.exe));
    CHECK(AnyHas(f.logs, "doa2u: importer download: the current importer is already in place: nothing downloaded"));
    CHECK(AnyHas(f.logs, "doa2u: importer already in place: DOA2U-importer-0123456789ab.zip"));
    CHECK(!AnyHas(f.logs, "importer downloaded and put in place"));
  }
  g_row = "release_python_no_marker";  // retired domain of the old rule (S1): python.exe alone no longer runs it
  {
    Env e = MakeReleaseEnv("python_no_marker", true, "");
    Fake f;
    f.pin = TestPin();
    f.chunks = kReadyChunks;
    f.get_install = true;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.gets == 1);
    CHECK(f.order == (std::vector<std::string>{"get", "start", "stages"}));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  }
  g_row = "release_other_content";  // P14: a folder for another importer is never used, also when the download fails
  {
    Env e = MakeReleaseEnv("other_content", true, kOtherId);
    WriteFile(e.root / "d.iso", "x");
    Fake f;
    f.pin = TestPin();
    f.chunks = kReadyChunks;
    f.get_result.outcome = GetOutcome::kDownloadFailed;
    f.get_result.detail = "HTTP 500";
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.gets == 1);
    CHECK(flow.result() && flow.result()->outcome == Outcome::kDownloadFailed);
    CHECK(f.requests.empty() && f.extracts == 0);
  }
  // Text fix T1 (the user's texts, 2026-12-01): the download-failed line's advice follows the failure's class, which
  // GetImporter sets (GetResult::cause) and the flow carries into Result::cause; one row per class, plus a failure
  // with no detail and no class. T2: the long-path unpack failure gains its own second sentence.
  struct FailCase {
    const char* row;
    GetOutcome get;
    dl::FailCause cause;
    std::string detail;
    Outcome outcome;
    Lines lines;
  };
  using FC = dl::FailCause;
  const dl::Pin pin = TestPin();
  const FailCase fails[] = {
      {"download_failed_network", GetOutcome::kDownloadFailed, FC::kNetwork, "HTTP 500", Outcome::kDownloadFailed,
       Lines{"The DOA2U importer could not be downloaded (HTTP 500). Check your connection, then start the DOA2U "
             "import again. Or download DOA2U-importer-0123456789ab.zip from the release page, delete the old doa2u "
             "folder beside dead_or_alive_4.exe if there is one, and unzip the file so that the doa2u folder sits "
             "beside dead_or_alive_4.exe."}},
      {"download_failed_damaged", GetOutcome::kDownloadFailed, FC::kNetwork, "the download was damaged",
       Outcome::kDownloadFailed,
       Lines{"The DOA2U importer could not be downloaded (the download was damaged). Check your connection, then "
             "start the DOA2U import again. Or download DOA2U-importer-0123456789ab.zip from the release page, "
             "delete the old doa2u folder beside dead_or_alive_4.exe if there is one, and unzip the file so that the "
             "doa2u folder sits beside dead_or_alive_4.exe."}},
      {"download_failed_404", GetOutcome::kDownloadFailed, FC::kNoFileYet, "this release has no importer file yet",
       Outcome::kDownloadFailed,
       Lines{"The DOA2U importer could not be downloaded (this release has no importer file yet). Try again later."}},
      {"download_failed_not_written", GetOutcome::kDownloadFailed, FC::kNotWritten,
       "the download could not be written", Outcome::kDownloadFailed,
       Lines{"The DOA2U importer could not be downloaded (the download could not be written). Check that the game "
             "folder's drive has free space and that the folder is not read-only, then start the DOA2U import "
             "again."}},
      {"download_failed_other_copy", GetOutcome::kDownloadFailed, FC::kOtherCopy,
       "another copy of the game is downloading the importer", Outcome::kDownloadFailed,
       Lines{"The DOA2U importer could not be downloaded (another copy of the game is downloading the importer). Wait "
             "until the other copy of the game has finished, then start the DOA2U import again."}},
      {"download_failed_unexpected", GetOutcome::kDownloadFailed, FC::kUnexpected, "an unexpected error",
       Outcome::kDownloadFailed,
       Lines{"The DOA2U importer could not be downloaded (an unexpected error). Start the DOA2U import again. If it "
             "fails again, download DOA2U-importer-0123456789ab.zip from the release page, delete the old doa2u "
             "folder beside dead_or_alive_4.exe if there is one, and unzip the file so that the doa2u folder sits "
             "beside dead_or_alive_4.exe."}},
      {"download_failed_no_detail", GetOutcome::kDownloadFailed, FC::kNone, "", Outcome::kDownloadFailed,
       Lines{"The DOA2U importer could not be downloaded. Start the DOA2U import again. If it fails again, download "
             "DOA2U-importer-0123456789ab.zip from the release page, delete the old doa2u folder beside "
             "dead_or_alive_4.exe if there is one, and unzip the file so that the doa2u folder sits beside "
             "dead_or_alive_4.exe."}},
      {"unpack_failed_entry", GetOutcome::kUnpackFailed, FC::kNone, "doa2u/engine/x.dll: a link",
       Outcome::kUnpackFailed,
       Lines{"The DOA2U importer download could not be unpacked (doa2u/engine/x.dll: a link). Nothing was changed."}},
      {"unpack_failed_in_use", GetOutcome::kUnpackFailed, FC::kNone, dl::kInUseText, Outcome::kUnpackFailed,
       Lines{"The DOA2U importer download could not be unpacked (the importer folder is in use). Nothing was "
             "changed."}},
      {"unpack_failed_path_too_long", GetOutcome::kUnpackFailed, FC::kPathTooLong,
       "the game folder's path is too long", Outcome::kUnpackFailed,
       Lines{"The DOA2U importer download could not be unpacked (the game folder's path is too long). Move the game "
             "folder to a shorter path, for example C:\\Games\\DOA4, and start the game from there."}},
      {"download_cancelled", GetOutcome::kCancelled, FC::kNone, "", Outcome::kCancelled, Lines{S(kCancelledLine)}},
  };
  for (const FailCase& c : fails) {
    g_row = c.row;  // download_each_failure
    Env e = MakeReleaseEnv(c.row, false, "", true);
    WriteFile(e.root / "d.iso", "x");
    Fake f;
    f.pin = pin;
    f.chunks = kReadyChunks;
    f.get_result.outcome = c.get;
    f.get_result.detail = c.detail;
    f.get_result.cause = c.cause;
    f.get_result.downloaded = false;
    f.get_result.log = "system error 5 at doa2u_new";
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.gets == 1);
    CHECK(flow.result() && flow.result()->outcome == c.outcome);
    CHECK(flow.result() && flow.result()->detail == c.detail);
    CHECK(flow.result() &&
          flow.result()->asset == (c.outcome == Outcome::kDownloadFailed ? pin.name : std::string()));
    CHECK(flow.result() && flow.result()->cause == (c.outcome == Outcome::kCancelled ? FC::kNone : c.cause));
    CHECK_LINES(flow.ResultLines(), c.lines);
    CHECK(f.pending_calls == std::vector<bool>{true});  // set by the Start, kept
    CHECK(f.extracts == 0 && f.requests.empty());       // neither the extract nor the importer
    CHECK(flow.can_retry() && flow.back_offered());
    CHECK(AnyHas(f.logs, "importer download: system error 5 at doa2u_new"));
  }
  g_row = "unpack_failed_path_too_long_log";  // T2: the number and the path reach the log (GetResult.log, as written)
  {
    Env e = MakeReleaseEnv("path_too_long_log", false, "", true);
    Fake f;
    f.pin = pin;
    f.chunks = kReadyChunks;
    f.get_result.outcome = GetOutcome::kUnpackFailed;
    f.get_result.detail = "the game folder's path is too long";
    f.get_result.cause = FC::kPathTooLong;
    f.get_result.downloaded = false;
    const std::string unpack_log = "cannot create E:/deep/doa2u_new/doa2u/x.txt; the path is 260 characters, too "
                                   "long for Windows without long-path support (a file path must stay under 260, "
                                   "its folder under 248)";
    f.get_result.log = unpack_log;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kUnpackFailed);
    CHECK_LINES(flow.ResultLines(),
                Lines{"The DOA2U importer download could not be unpacked (the game folder's path is too long). Move "
                      "the game folder to a shorter path, for example C:\\Games\\DOA4, and start the game from "
                      "there."});
    bool logged = false;  // the whole line, exactly (Flow::Log's "doa2u: " prefix)
    for (const std::string& l : f.logs) logged = logged || l == "doa2u: importer download: " + unpack_log;
    CHECK(logged);
  }
  g_row = "download_throw";
  {
    Env e = MakeReleaseEnv("download_throw", false, "", true);
    Fake f;
    f.pin = TestPin();
    f.get_throw = true;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
    CHECK(flow.result() && flow.result()->detail == "the importer download stopped: boom");
    CHECK_LINES(flow.ResultLines(),
                Lines{"The DOA2U import failed (the importer download stopped: boom). Nothing was changed."});
    CHECK(f.requests.empty() && f.pending_calls == std::vector<bool>{true});
  }
  g_row = "no_get_importer";
  {
    Env e = MakeReleaseEnv("no_get", false, "", true);
    Fake f;
    f.pin = TestPin();
    Effects fx = f.Make();
    fx.get_importer = nullptr;
    Flow flow(std::move(fx));
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed);
    CHECK(flow.result() && flow.result()->detail == "the importer cannot be downloaded in this build");
    CHECK(f.requests.empty());
  }
  g_row = "no_write_exe_folder";
  {
    Env e = MakeEnv("nowrite_exe");
    WriteFile(e.root / "a file", "x");
    const fs::path exe = e.root / "a file" / "exe";  // under a path that is a file: nothing can be made there
    Fake f;
    f.pin = TestPin();
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoWriteAccess);
    const std::string head = doa4::Utf8(exe) + ": ";
    CHECK(flow.result() && flow.result()->detail.rfind(head, 0) == 0 && flow.result()->detail.size() > head.size());
    const Lines lines = flow.ResultLines();
    CHECK(lines.size() == 1 && lines[0].rfind("A file the import needs cannot be written (" + head, 0) == 0);
    CHECK(f.pending_calls.empty() && f.run_asyncs == 0 && f.gets == 0);
    CHECK(f.free_paths.empty());  // ended before the space check
  }
  g_row = "cancel_during_download";
  {
    Env e = MakeReleaseEnv("cancel_dl", false, "", true);
    Fake f;
    f.pin = TestPin();
    f.real_thread = true;
    f.get_wait_cancel = true;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    const auto end = Clock::now() + std::chrono::seconds(3);
    while (!f.get_started.load() && Clock::now() < end) std::this_thread::sleep_for(std::chrono::milliseconds(1));
    CHECK(f.get_started.load());
    f.Pump();
    CHECK(ProgressText(flow.progress()) == "Downloading the DOA2U importer: 0 of 183 MB");
    flow.Cancel();
    CHECK(f.PumpUntilResult(flow));
    if (f.thread.joinable()) f.thread.join();
    CHECK(f.get_saw_cancel.load());
    CHECK(flow.result() && flow.result()->outcome == Outcome::kCancelled);
    CHECK(f.requests.empty());
    CHECK(f.pending_calls == std::vector<bool>{true});
  }
  g_row = "download_note_cache";
  {
    Env e = MakeReleaseEnv("note_cache", true, "");
    Fake f;
    f.pin = TestPin();
    f.exe_folder = e.exe;
    f.defer = true;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    CHECK(flow.DownloadNote() == kNoteText);
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    InstallImporter(e.exe, kPinId);                // the marker is in place before the worker runs
    CHECK(dl::DownloadNote(e.exe, f.pin).empty());  // precondition: a fresh note would be ""
    CHECK(flow.DownloadNote() == kNoteText);       // cached until the next Finish
    f.RunQueued();
    CHECK(f.gets == 1);  // the worker acts on Start's answer (P15), not on the folder now
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
    CHECK(flow.DownloadNote().empty());  // recomputed after the Finish
    Fake g;  // self-built: never a note
    g.exe_folder = e.exe;
    fs::remove_all(e.exe / "doa2u");
    Flow flow2(g.Make());
    CHECK(flow2.DownloadNote().empty());
  }
  g_row = "download_note_not_windows";  // T4-m2: no note over the section a non-Windows exe shows disabled
  {
    Env e = MakeReleaseEnv("note_not_windows", true, "");
    Fake on;  // the same pin and folder on Windows: the note is due (the row's positive half)
    on.pin = TestPin();
    on.exe_folder = e.exe;
    Flow flow_on(on.Make());
    CHECK(flow_on.DownloadNote() == kNoteText);
    Fake off;
    off.pin = TestPin();
    off.exe_folder = e.exe;
    off.windows = false;
    Flow flow_off(off.Make());
    CHECK(flow_off.DownloadNote().empty());
  }
}

// Spec 4.4 space: the game folder's drive needs zip + unpacked; on the user data's drive the two needs add up.
static void TestDownloadSpace() {
  const dl::Pin pin = TestPin();
  const uint64_t game_need = pin.zip_bytes + pin.unpacked_bytes;
#ifdef _WIN32
  g_row = "space_same_drive";
  {
    Env e = MakeReleaseEnv("space_same", false, "", true);
    CHECK(dl::SameDrive(e.ud, e.exe));  // precondition: one temp folder, one drive
    const uint64_t need = kBothPeaks + game_need;
    Fake f;
    f.pin = pin;
    f.chunks = kReadyChunks;
    f.get_install = true;
    f.free_by[e.ud] = need - 1;
    f.free_by[e.exe] = 0;  // never asked: one check for the one drive
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK(flow.result() && flow.result()->bytes_needed == need && flow.result()->bytes_free == need - 1);
    CHECK(flow.result() && flow.result()->space_folder.empty());
    CHECK_LINES(flow.ResultLines(), Lines{"Needs " + FormatMB(need) + " free in " + doa4::Utf8(e.ud) + "; " +
                                          FormatMB(need - 1) + " free. Nothing was changed."});
    CHECK(f.free_paths == std::vector<fs::path>{e.ud});
    CHECK(f.pending_calls.empty() && f.run_asyncs == 0 && f.gets == 0);
    f.free_by[e.ud] = need;  // exactly enough
    flow.Back();
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.gets == 1);
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  }
#endif
  g_row = "space_other_drive";
  {
    Env e = MakeReleaseEnv("space_other", false, "", true);
#ifdef _WIN32
    // The same folder spelled with the \\?\ prefix has another root name ("\\?" against "C:"), which is how
    // SameDrive tells drives apart; the files land in the same place.
    const fs::path exe = fs::path(std::wstring(L"\\\\?\\") + e.exe.wstring());
#else
    const fs::path exe = e.exe;  // no root names: never the same drive
#endif
    CHECK(!dl::SameDrive(e.ud, exe));  // precondition
    Fake f;
    f.pin = pin;
    f.chunks = kReadyChunks;
    f.get_install = true;
    f.free_by[e.ud] = kBothPeaks;  // enough for the import alone, short if the download were added here
    f.free_by[exe] = game_need - 1;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK(flow.result() && flow.result()->space_folder == exe);
    CHECK(flow.result() && flow.result()->bytes_needed == game_need && flow.result()->bytes_free == game_need - 1);
    CHECK_LINES(flow.ResultLines(), Lines{"Needs " + FormatMB(game_need) + " free in " + doa4::Utf8(exe) + "; " +
                                          FormatMB(game_need - 1) + " free. Nothing was changed."});
    CHECK(f.free_paths == (std::vector<fs::path>{e.ud, exe}));
    CHECK(f.pending_calls.empty() && f.run_asyncs == 0 && f.gets == 0);
    f.free_by[exe] = game_need;  // exactly enough
    flow.Back();
    CHECK(flow.Start(e.game, e.ud, exe));
    CHECK(f.gets == 1 && f.get_exe == exe);
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  }
  g_row = "space_no_download_due";  // a release exe with its importer in place needs no game-folder space
  {
    Env e = MakeReleaseEnv("space_none_due", true, kPinId);
    Fake f;
    f.pin = pin;
    f.chunks = kReadyChunks;
    f.free_by[e.ud] = kBothPeaks;
    f.free_by[e.exe] = 0;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
    CHECK(f.free_paths == std::vector<fs::path>{e.ud});
  }
  g_row = "queued_then_download";  // D1: Tick's re-check includes the download need; pending stays set
  {
    Env e = MakeReleaseEnv("queued_dl", false, "", true);
    const bool same = dl::SameDrive(e.ud, e.exe);
    Fake f;
    f.pin = pin;
    f.swap = false;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.stage() == Stage::kQueued && f.gets == 0);
    CHECK(f.pending_calls == std::vector<bool>{true});
    f.free_by[e.ud] = kBothPeaks + game_need - 1;  // short only with the download added
    f.free_by[e.exe] = game_need - 1;                    // short on its own
    f.swap = true;
    flow.Tick();
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK(flow.result() && flow.result()->bytes_needed == (same ? kBothPeaks + game_need : game_need));
    CHECK(flow.result() && flow.result()->space_folder == (same ? fs::path() : e.exe));
    CHECK(f.pending_calls == std::vector<bool>{true});  // kept set (D1)
    CHECK(f.gets == 0 && f.run_asyncs == 0);

    Env e2 = MakeReleaseEnv("queued_dl2", false, "", true);
    Fake g;
    g.pin = pin;
    g.swap = false;
    g.chunks = kReadyChunks;
    g.get_install = true;
    Flow flow2(g.Make());
    flow2.SetSource(e2.src);
    CHECK(flow2.Start(e2.game, e2.ud, e2.exe));
    CHECK(flow2.stage() == Stage::kQueued && g.gets == 0);
    g.swap = true;
    flow2.Tick();
    CHECK(g.gets == 1 && g.order == (std::vector<std::string>{"get", "start", "stages"}));
    CHECK(flow2.result() && flow2.result()->outcome == Outcome::kReady);
  }
}

// ---- The stage step --------------------------------------------------------------------------------------------------------
using State = StageResult::State;

// Env plus a self-built importer whose versions are known, so that costumes and stages can be current (5, 2 and 3).
static Env MakeStageEnv(const std::string& what) {
  Env e = MakeEnv(what);
  WriteFile(BundledVersionFile(e.exe), "{\"conversion_version\": 2, \"library_version\": 5}\n");
  WriteFile(BundledStagesFile(e.exe), "{\"stages_version\": 3}\n");
  return e;
}
static void PutCostumes(const Env& e, const fs::path& folder, const char* stamp = "20261127-180001") {
  MadeCostumes{.stamp = stamp}.Write(e.ud, folder);
}
static fs::path StageWork(const Env& e) { return e.ud / "stages_work"; }
// The DOA2U files that an import keeps, as stages/kept.py lists them.
static const Lines kKeptNames = {"DOA2.xbe",      "env_BC.wva",   "env_GL.wva",    "env_SEA.wva",  "pdg01.cat",
                                 "pdg01.xpr",     "sBC_dat.bin",  "sGL1_dat.bin",  "sGL2_dat.bin", "sSEA_dat.bin",
                                 "stage_BC.xpr",  "stage_GL1.xpr", "stage_GL2.xpr", "stage_SEA.xpr"};
static std::string KeptLine(const std::string& name) {
  const std::string bytes = "the bytes of " + name;
  return "file " + name + " " + std::to_string(bytes.size()) + " " + Sha1Of(bytes) + "\n";
}
static void PutKept(const Env& e) {
  std::string list;
  for (const std::string& name : kKeptNames) {
    WriteFile(StageWork(e) / "sources" / name, "the bytes of " + name);
    list += KeptLine(name);
  }
  WriteFile(StageWork(e) / "sources" / "sources.txt", list);
}
// The child wrote a new set and its marker, as run.py does before its @result line.
static void StageChildWrites(const Env& e, int version = 3) {
  PutStages(StageWork(e) / "doa2u.new", version);
  PutMarker(StageWork(e) / "doa2u.new", StageWork(e) / "doa2u.ready");
}
static void WaitForChild(const Fake& f, const JobState& job) {
  const auto end = Clock::now() + std::chrono::seconds(3);
  while (job.running_calls.load() < 3 && Clock::now() < end) std::this_thread::sleep_for(std::chrono::milliseconds(1));
  (void)f;
}
// The rules for every result text, whatever the run came to: `r` as the flow ended it.
static void CheckResultText(const Result& r, const fs::path& ud) {
  const Lines lines = ResultLinesFor(r, ud);
  CHECK(!lines.empty());
  const auto count = [&](std::string_view needle) {
    return std::count_if(lines.begin(), lines.end(), [&](const std::string& l) { return Has(l, needle); });
  };
  for (const std::string& line : lines) CHECK(std::count(lines.begin(), lines.end(), line) == 1);
  const bool stages_new = r.stages && (r.stages->state == State::kOk || r.stages->state == State::kPartial);
  const bool changed = r.outcome == Outcome::kReady || stages_new;
  const bool update = r.outcome == Outcome::kNotRun && !r.costumes_current && r.kept_unread.empty();
  CHECK(count(kNothingChanged) <= (changed ? 0 : 1));
  // a part that failed says that nothing was lost
  const bool stages_failed = r.stages && (r.stages->state == State::kRefused || r.stages->state == State::kFailed ||
                                          r.stages->state == State::kCancelled);
  if (stages_failed) CHECK(count(kNothingChanged) + count("Stages you already have stay.") == 1);
  CHECK(count("importer could not be started") <= 1 || !r.stages);
  CHECK(count("another copy of the game is importing") <= 1);
  if (r.stages && r.outcome != Outcome::kReady && r.outcome != Outcome::kNotRun) {
    CHECK(count(kNothingChanged) + count("Costumes you already have stay.") + count("The ones you have stay in use.") >= 1);
  }
  CHECK(count(kRestartLine) == (changed ? 1 : 0));
  CHECK(count(kRestartEarlierLine) == (!changed && r.restart_needed ? 1 : 0));
  CHECK(count("estart the game to use") == (r.restart_needed ? 1 : 0));
  // both parts are mentioned; a stage update says nothing about costumes
  if (r.stages) {
    CHECK(count("ostume") + count("DOA2U files could not be read") + count("Not enough free space") + count("file the import needs") >=
          (update ? 0 : 1));
    CHECK(count("stage") >= 1);
    if (update) CHECK(count("ostume") == count("Log: ") && count("import again") == count("of your last import are missing or damaged"));
  }
  // words of ours that say nothing to a player; a named file is what it is
  const auto ours = [&](const std::string& line) {
    return line.starts_with("Log: ") || (!r.kept_unread.empty() && Has(line, r.kept_unread)) ||
           (r.stages && !r.stages->kept_unread.empty() && Has(line, r.stages->kept_unread));
  };
  for (const std::string& line : lines) {
    CHECK(line.starts_with("Log: ") || line.ends_with('.'));
    if (ours(line)) continue;
    if (r.stages) {  // today's words stay in a result without a stage step
      for (const char* word : {"CreateProcess", "Errno", "exit code", "KeyError", "a detail", "/costumes_work", ": x"}) CHECK(!Has(line, word));
      if (update) CHECK(!Has(line, "disc image or folder, then") && !Has(line, "complete copy"));  // it reads no disc
    }
    for (const char* word : {"other-version", "missing-file", "game-files", "no-space", "old-importer", "expected_stages",
                             "stages_work", "frozen_peaks", "new_zack", "aquarium", "Chain", " ()", "  "}) {
      CHECK(!Has(line, word));
    }
  }
  if (r.stages && !r.stages->kept_unread.empty()) CHECK(count(r.stages->kept_unread) >= 1);
  if (!r.kept_unread.empty()) CHECK(count(r.kept_unread) >= 1);
  // the colours: green is only for what is ready or fine, and a restart
  const std::vector<ResultLine> screen = ResultScreenFor(r, ud);
  CHECK(screen.size() == lines.size());
  for (size_t i = 0; i < screen.size() && i < lines.size(); ++i) {
    CHECK(screen[i].text == lines[i]);
    const auto is = [&](std::string_view start) { return lines[i].starts_with(start); };
    const bool good = is(kReadyLine) || is(kCostumesCurrentLine) || is(kStagesCurrentLine) || is(kRestartLine) || is(kRestartEarlierLine) ||
                      is("Earlier DOA2U costume copies") || is(kStagesReadyLine) || Has(lines[i], "of the three DOA2U stages") ||
                      Has(lines[i], "after the restart may fix it");
    CHECK(screen[i].good == good);
  }
}

// Every stage row asks this of a finished flow, so the texts are looked at here too.
static bool StateIs(const Flow& flow, State state) {
  if (flow.result()) CheckResultText(*flow.result(), "ud");
  return flow.result() && flow.result()->stages && flow.result()->stages->state == state;
}

static void TestStageParts() {
  g_row = "stage_judge";
  const auto judge = [](std::initializer_list<const char*> lines, int exit, bool cancel) {
    ChildLines c;
    for (const char* line : lines) c.Add(line);
    return JudgeStages(c, exit, cancel);
  };
  StageResult s = judge({"@phase stages", "@progress 330 330", "@result ok /ud/s 1.json"}, 0, false);
  CHECK(s.state == State::kOk && s.report == fs::path("/ud/s 1.json") && s.detail.empty() && s.code.empty());
  CHECK(judge({"@result ok /s.json"}, 0, true).state == State::kOk);  // finished before the cancel reached it
  s = judge({"@result partial /s.json\r"}, 0, false);
  CHECK(s.state == State::kPartial && s.report == fs::path("/s.json"));
  s = judge({"last words", "@result ok /s.json"}, 3, false);
  CHECK(s.state == State::kFailed && s.detail == "the importer ended with exit code 3: last words");
  CHECK(judge({"@result ok /s.json"}, 3, true).state == State::kCancelled);
  for (const char* code : {"other-version", "missing-file", "game-files", "no-space", "locked", "failed", "a-newer-one"}) {
    s = judge({("@refused " + std::string(code) + " a file").c_str(), "@result failed -"}, 1, false);
    CHECK(s.state == State::kRefused && s.code == code && s.detail == "a file");
  }
  CHECK(judge({"@refused locked x", "@result failed -"}, 1, true).state == State::kCancelled);
  s = judge({"@result failed -"}, 1, false);
  CHECK(s.state == State::kFailed && s.detail == "the importer reported a failed run, exit code 1");
  s = judge({"Traceback", "KeyError: 3"}, 1, false);
  CHECK(s.state == State::kFailed && s.detail == "the importer ended with exit code 1: KeyError: 3");
  s = judge({"@phase stages"}, 0, false);
  CHECK(s.state == State::kFailed && s.detail == "the importer ended without a result");
  CHECK(judge({"@result okay /s.json"}, 0, false).state == State::kFailed);
  CHECK(judge({"@result ready /s.json"}, 0, false).state == State::kFailed);  // the words of `import` are not its words
  // and the other way round: `import` does not end with them
  ChildLines c;
  c.Add("@result ok /s.json");
  CHECK(JudgeChild(c, 0, false).outcome == Outcome::kFailed);

  g_row = "stage_settled";
  const auto settled = [](State state, const char* code = "") {
    StageResult r;
    r.state = state;
    r.code = code;
    return StageSettled(r);
  };
  CHECK(settled(State::kOk) && settled(State::kPartial) && settled(State::kCurrent));
  CHECK(settled(State::kRefused, "other-version") && settled(State::kRefused, "missing-file"));
  CHECK(settled(State::kRefused, "game-files"));
  CHECK(!settled(State::kRefused, "locked") && !settled(State::kRefused, "no-space") && !settled(State::kRefused, "failed"));
  CHECK(!settled(State::kRefused, "a-newer-one") && !settled(State::kFailed) && !settled(State::kCancelled));

  g_row = "stage_failures";
  const fs::path report = Fresh("stage_report") / "r.json";
  WriteFile(report, "{\"failed\": [{\"code\": \"game-files\", \"kept_version\": 2, \"reason\": \"x\", \"stage\": \"aquarium\"},"
                    " {\"code\": \"failed\", \"kept_version\": null, \"stage\": \"frozen_peaks\"}], \"result\": \"partial\"}\n");
  s = {};
  CHECK(ReadStageFailures(report, s));
  CHECK_LINES(s.failed, (Lines{"aquarium", "frozen_peaks"}));
  CHECK_LINES(s.kept, Lines{"aquarium"});
  WriteFile(report, "{\"failed\": [{\"stage\": \"aquarium\", \"kept_version\": 2}, {\"st");
  StageResult t;
  CHECK(!ReadStageFailures(report, t) && t.failed.empty() && t.kept.empty());
  CHECK(!ReadStageFailures(report.parent_path() / "none.json", t));
  CHECK(!ReadStageFailures(report.parent_path(), t));  // a folder

  g_row = "stage_request";
  const JobRequest r = BuildStageRequest("/g", "/ud", "/doa4", "/DOA2", "/l.log");
  using W = std::vector<std::wstring>;
  const auto native = [](const char* p) { return fs::path(p).wstring(); };
  CHECK(r.exe == PythonExe("/g") && r.cwd == fs::path("/g/doa2u/importer") && r.log == fs::path("/l.log"));
  CHECK(r.args == (W{L"-X", L"utf8", L"-E", L"-s", L"-B", L"-m", L"doa2u_importer", L"stages", L"--user-data", native("/ud"),
                     L"--game", native("/doa4"), L"--doa2u", native("/DOA2"), L"--from-game", L"--progress"}));
  CHECK(BuildStageRequest("/g", "/ud", "/doa4", {}, "/l.log").args ==
        (W{L"-X", L"utf8", L"-E", L"-s", L"-B", L"-m", L"doa2u_importer", L"stages", L"--user-data", native("/ud"), L"--game",
           native("/doa4"), L"--from-kept", L"--from-game", L"--progress"}));

  g_row = "stage_progress";
  Progress p;
  p.step = Progress::Step::kImporter;
  p.phase = "stages";
  p.done = 1;
  p.total = 4;
  CHECK(ProgressText(p) == "Making the stages" && ProgressFraction(p) == 0.25);
  p.from = 0.5;
  CHECK(ProgressFraction(p) == 0.625);
  p.total = 0;
  CHECK(ProgressFraction(p) == 0.5);
  p.step = Progress::Step::kVerify;
  CHECK(ProgressText(p) == "Checking what is already there");
  CHECK(kStagePeakBytes == 142606336ull);
}

// Every way the costumes can end, each followed by the stages, but not after a cancel.
static void TestStagesAfterCostumes() {
  struct Case {
    const char* row;
    std::string script;
    int exit;
    Outcome outcome;
    bool pending_cleared;
  };
  const auto refusal = [](const char* code) { return "@refused " + std::string(code) + " x\n@result failed -\n"; };
  const Case cases[] = {
      {"stages_after_ready", kReadyScript, 0, Outcome::kReady, true},
      {"stages_after_wrong", refusal("wrong-doa2u"), 1, Outcome::kWrongDoa2u, false},
      {"stages_after_differ", refusal("doa4-files-differ"), 1, Outcome::kGameFilesDiffer, false},
      {"stages_after_space", refusal("no-space"), 1, Outcome::kNoSpace, false},
      {"stages_after_nowrite", refusal("no-write"), 1, Outcome::kNoWriteAccess, false},
      {"stages_after_read_error", refusal("read-error"), 1, Outcome::kReadError, false},
      {"stages_after_locked", refusal("locked"), 1, Outcome::kFailed, false},
      {"stages_after_other", refusal("other"), 1, Outcome::kFailed, false},
      {"stages_after_traceback", "KeyError: 3\n", 1, Outcome::kFailed, false},
      {"stages_after_no_child", "", -1, Outcome::kFailed, false},
  };
  for (const Case& c : cases) {
    g_row = c.row;
    Env e = MakeStageEnv(c.row);
    Fake f;
    f.chunks = {c.script};
    f.exit = c.exit;
    f.start_null = c.exit < 0;
    f.stage_writes = [&] { StageChildWrites(e); };
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == c.outcome && !flow.result()->costumes_current);
    CHECK(f.order == (Lines{"start", "stages"}));
    CHECK(StateIs(flow, State::kOk) && flow.result()->stages->report == fs::path("/r/stages.json"));
    CHECK(flow.result()->restart_needed);
    CHECK(fs::exists(StageWork(e) / "doa2u.ready"));
    CHECK(f.pending_calls == (c.pending_cleared ? std::vector<bool>{true, false} : std::vector<bool>{true}));
    CHECK(flow.can_retry() == (c.outcome != Outcome::kReady) && flow.back_offered() == flow.can_retry());
    if (f.stage_requests.size() != 1) continue;
    const fs::path log = e.ud / "costumes_work" / "doa2u-stages-20261128-150000.log";
    CHECK(f.stage_requests[0].args == BuildStageRequest(e.exe, e.ud, e.game, e.src, log).args);
    CHECK(f.stage_requests[0].log == log && flow.result()->stages->log == log);
  }
  g_row = "no_stages_after_disc_error";
  for (const auto outcome : {DiscResult::kReadError, DiscResult::kNotDoa2u, DiscResult::kNoWriteAccess, DiscResult::kCancelled}) {
    Env e = MakeStageEnv("disc_error");
    WriteFile(e.root / "d.iso", "x");
    Fake f;
    f.disc.outcome = outcome;
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome != Outcome::kReady && !flow.result()->stages);
    CHECK(f.order == Lines{"extract"} && !flow.result()->restart_needed && flow.can_retry());
  }
}

// Every way the stages can end after finished costumes, from a disc image.
static void TestStageOutcomes() {
  struct Case {
    const char* row;
    std::string script;
    int exit;
    State state;
    bool settled, marker;
  };
  const auto refusal = [](const char* code) { return "@refused " + std::string(code) + " a.afs\n@result failed -\n"; };
  const Case cases[] = {
      {"stages_ok", "@result ok /s.json\n", 0, State::kOk, true, true},
      {"stages_partial", "", 0, State::kPartial, true, true},
      {"stages_other_version", refusal("other-version"), 1, State::kRefused, true, false},
      {"stages_missing_file", refusal("missing-file"), 1, State::kRefused, true, false},
      {"stages_game_files", refusal("game-files"), 1, State::kRefused, true, false},
      {"stages_no_space", refusal("no-space"), 1, State::kRefused, false, false},
      {"stages_locked", refusal("locked"), 1, State::kRefused, false, false},
      {"stages_refused_failed", refusal("failed"), 1, State::kRefused, false, false},
      {"stages_traceback", "KeyError: 3\n", 1, State::kFailed, false, false},
      {"stages_ok_exit_not_0", "@result ok /s.json\n", 3, State::kFailed, false, false},
      {"stages_no_child", "", -1, State::kFailed, false, false},
  };
  for (const Case& c : cases) {
    g_row = c.row;
    Env e = MakeStageEnv(c.row);
    WriteFile(e.root / "d.iso", "x");
    WriteFile(DiscFolder(e.ud) / "DOA2" / "datadvd.afs", "afs");
    Fake f;
    f.chunks = {kReadyScript};
    f.writes = [&] { WriteFile(MarkerOf(e), "costumes"); };
    f.stage_chunks = {c.script};
    if (c.state == State::kPartial) {
      WriteFile(e.root / "s.json", "{\"failed\": [{\"stage\": \"aquarium\", \"kept_version\": 2}, {\"stage\": \"frozen_peaks\"}]}");
      f.stage_chunks = {"@result partial " + doa4::Utf8Generic(e.root / "s.json") + "\n"};
    }
    f.stage_exit = c.exit;
    f.stage_null = c.exit < 0;
    f.stage_writes = [&] {
      CHECK(fs::exists(DiscFolder(e.ud) / "DOA2" / "datadvd.afs"));  // the stages read it too
      StageChildWrites(e);
    };
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady && flow.result()->restart_needed);
    CHECK(fs::exists(MarkerOf(e)));  // the costumes are ready whatever becomes of the stages
    CHECK(StateIs(flow, c.state));
    if (!flow.result() || !flow.result()->stages) continue;
    const StageResult& s = *flow.result()->stages;
    CHECK(!s.needs_disc && s.detail.empty() == (c.state == State::kOk || c.state == State::kPartial));
    CHECK_LINES(s.failed, (c.state == State::kPartial ? Lines{"aquarium", "frozen_peaks"} : Lines{}));
    CHECK_LINES(s.kept, (c.state == State::kPartial ? Lines{"aquarium"} : Lines{}));
    CHECK(fs::exists(DiscFolder(e.ud)) == !c.settled);
    CHECK(fs::exists(StageWork(e) / "doa2u.ready") == c.marker);
    CHECK(f.pending_calls == (c.settled ? std::vector<bool>{true, false} : std::vector<bool>{true}));
    CHECK(flow.can_retry() == (c.state != State::kOk) && flow.back_offered() == flow.can_retry());
    if (!f.stage_requests.empty()) CHECK(f.stage_requests[0].args[13] == (DiscFolder(e.ud) / "DOA2").wstring());
  }
  g_row = "stages_disc_costumes_failed";  // the stages are finished, but the costumes need the disc once more
  {
    Env e = MakeStageEnv("disc_costumes_failed");
    WriteFile(e.root / "d.iso", "x");
    WriteFile(DiscFolder(e.ud) / "DOA2" / "datadvd.afs", "afs");
    Fake f;
    f.chunks = {"KeyError: 3\n"};
    f.exit = 1;
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(StateIs(flow, State::kOk) && fs::exists(DiscFolder(e.ud)));
  }
}

// What is current is not made again.
static void TestNothingDue() {
  struct Case {
    const char* row;
    bool costumes, stages;
  };
  for (const Case& c : {Case{"due_both", false, false}, Case{"due_stages", true, false}, Case{"due_costumes", false, true},
                        Case{"due_nothing", true, true}}) {
    g_row = c.row;
    Env e = MakeStageEnv(c.row);
    WriteFile(e.root / "d.iso", "x");
    if (c.costumes) PutCostumes(e, e.ud / "costumes" / "doa2u");
    if (c.stages) PutStages(e.ud / "stages" / "doa2u", 3, {"frozen_peaks", "new_zack_island", "aquarium"}, {}, true);
    Fake f;
    f.chunks = kReadyChunks;
    f.step = 0;
    Flow flow(f.Make());
    std::vector<double> bar;
    f.after_post = [&] { bar.push_back(ProgressFraction(flow.progress())); };
    flow.SetSource(e.root / "d.iso");
    Lines order;
    if (!c.costumes || !c.stages) order.push_back("extract");
    if (!c.costumes) order.push_back("start");
    if (!c.stages) order.push_back("stages");
    // the space: what is due, and the extract
    const uint64_t need = (c.costumes ? 0 : kImportPeakBytes) + (c.stages ? 0 : kStagePeakBytes) + kDiscExtractBytes;
    if (!order.empty()) {
      f.free = need - 1;
      CHECK(flow.Start(e.game, e.ud, e.exe));
      CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace && flow.result()->bytes_needed == need);
      CHECK(f.order.empty() && f.pending_calls.empty());
      f.free = need;
    } else {
      f.free = 0;
    }
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, order);
    CHECK(flow.result() && flow.result()->outcome == (c.costumes ? Outcome::kNotRun : Outcome::kReady));
    CHECK(flow.result() && flow.result()->costumes_current == c.costumes);
    CHECK(StateIs(flow, c.stages ? State::kCurrent : State::kOk));
    CHECK(flow.result() && flow.result()->restart_needed == !order.empty());
    CHECK(!flow.can_retry() && flow.back_offered() == order.empty());
    CHECK(f.pending_calls == (std::vector<bool>{true, false}));
    CHECK(!fs::exists(DiscFolder(e.ud)));
    CHECK_LINES(flow.ResultLines(), (order.empty() ? Lines{S(kCostumesCurrentLine), S(kStagesCurrentLine)}
                                                   : Lines{S(c.costumes ? kCostumesCurrentLine : kReadyLine),
                                                           S(c.stages ? kStagesCurrentLine : kStagesReadyLine), S(kRestartLine)}));
    CHECK(AnyHas(f.logs, "the costumes are current: they were not made again") == c.costumes);
    // the bar: the costumes to 0.95 and the stages from there, or either alone from 0 to 1
    if (!c.costumes) CHECK(std::find(bar.begin(), bar.end(), c.stages ? 1.0 : 0.95) != bar.end());
    if (!c.stages) {
      CHECK(!bar.empty() && bar.back() == 1.0);
      const auto stages = std::find(bar.begin(), bar.end(), 0.95);
      CHECK((stages == bar.end()) == c.costumes);
      CHECK(c.costumes || std::all_of(bar.begin(), stages, [](double x) { return x < 0.95; }));
      CHECK(std::all_of(stages, bar.end(), [](double x) { return x >= 0.95; }));
    }
  }
  g_row = "due_nothing_waits";  // both are finished and wait for the next start
  {
    Env e = MakeStageEnv("waits");
    PutCostumes(e, e.ud / "costumes_work" / "doa2u.new");
    PutMarker(e.ud / "costumes_work" / "doa2u.new", MarkerOf(e));
    StageChildWrites(e);
    Fake f;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.order.empty() && StateIs(flow, State::kCurrent) && flow.result()->costumes_current);
    CHECK(flow.result() && flow.result()->restart_needed && !flow.can_retry() && !flow.back_offered());
    CHECK_LINES(flow.ResultLines(), (Lines{S(kCostumesCurrentLine), S(kStagesCurrentLine), S(kRestartEarlierLine)}));
    CHECK(flow.results() == 1 && !flow.update());
    CHECK(fs::exists(MarkerOf(e)) && fs::exists(StageWork(e) / "doa2u.ready"));  // they stay where they are
  }
  g_row = "due_nothing_no_download";  // a release whose importer is not there: nothing is due, so nothing is downloaded
  {
    Env e = MakeReleaseEnv("due_no_download", false, "", true);
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    PutStages(e.ud / "stages" / "doa2u");
    Fake f;
    f.pin = TestPin();
    f.pin->library_version = 5;
    f.pin->conversion_version = 2;
    f.pin->stages_version = 3;
    f.get_install = true;
    f.free = 0;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.order.empty() && StateIs(flow, State::kCurrent) && !fs::exists(e.exe / dl::kDownloadFolder));
    f.pin->stages_version = 4;
    f.free.reset();
    Flow newer(f.Make());
    newer.SetSource(e.src);
    CHECK(newer.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, (Lines{"get", "stages"}));
  }
  // Current by its markers, but a file is damaged: made after all.
  g_row = "due_damaged";
  for (const bool costumes : {true, false}) {
    Env e = MakeStageEnv("damaged");
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    PutStages(e.ud / "stages" / "doa2u");
    const fs::path bad = costumes ? e.ud / "costumes" / "doa2u" / "outfit.tpr"
                                  : e.ud / "stages" / "doa2u" / "aquarium.sfx_a.wav";
    std::string bytes = ReadText(bad);
    bytes[0] ^= 1;
    WriteFile(bad, bytes);
    Fake f;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, Lines{costumes ? "start" : "stages"});
    CHECK(flow.result() && flow.result()->outcome == (costumes ? Outcome::kReady : Outcome::kNotRun));
    CHECK(StateIs(flow, costumes ? State::kCurrent : State::kOk) && flow.result()->costumes_current == !costumes);
    CHECK(AnyHas(f.logs, "is made again: "));
  }
  g_row = "due_after_the_swap";  // queued: what is due is found out again once the swap at start is done
  {
    Env e = MakeStageEnv("after_swap");
    Fake f;
    f.swap = false;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.stage() == Stage::kQueued);
    PutStages(e.ud / "stages" / "doa2u");
    f.swap = true;
    flow.Tick();
    CHECK(f.order == Lines{"start"} && StateIs(flow, State::kCurrent));
  }
}

static void TestStageCancel() {
  for (const bool shutdown : {false, true}) {
    g_row = shutdown ? "stage_shutdown" : "stage_cancel";
    Env e = MakeStageEnv(g_row);
    WriteFile(e.root / "d.iso", "x");
    WriteFile(DiscFolder(e.ud) / "DOA2" / "datadvd.afs", "afs");
    PutStages(StageWork(e) / "doa2u.new", 2);  // finished earlier, the game was not restarted since
    PutMarker(StageWork(e) / "doa2u.new", StageWork(e) / "doa2u.ready");
    Fake f;
    f.real_thread = true;
    f.chunks = kReadyChunks;
    f.writes = [&] { WriteFile(MarkerOf(e), "costumes"); };
    f.stage_until_kill = true;
    f.stage_chunks = {"@phase stages\n@progress 5 330\n"};
    f.stage_writes = [&] { StageChildWrites(e); };  // it wrote its marker, but not its result
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    WaitForChild(f, *f.stage_job);
    if (shutdown) {
      CHECK(flow.Shutdown(std::chrono::milliseconds(3000)));
    } else {
      CHECK(!flow.Start(e.game, e.ud, e.exe) && flow.refusal() == S(kBusyText));
      CHECK(!flow.StartStageUpdate(e.game, e.ud, e.exe) && flow.refusal() == S(kBusyText));
      flow.Cancel();
      CHECK(f.PumpUntilResult(flow));
      CHECK(f.stage_job->kills.load() == 1);
      CHECK(flow.result() && flow.result()->outcome == Outcome::kReady && flow.result()->restart_needed);
      CHECK(StateIs(flow, State::kCancelled) && flow.can_retry());
      CHECK(f.pending_calls == std::vector<bool>{true});
    }
    if (f.thread.joinable()) f.thread.join();
    CHECK(f.job->kills.load() == 0 && f.stage_job->kills.load() >= 1 && f.stage_job->destroyed.load());
    CHECK(fs::exists(MarkerOf(e)));                         // the finished costumes count at the next start
    CHECK(!fs::exists(StageWork(e) / "doa2u.ready"));       // the cancelled stages do not
    const InUse next = FindInUse(kStageSwap, e.ud);         // those that waited before do
    CHECK(next.waits && next.folder == StageWork(e) / "doa2u.finished" && LibraryProblem(next.folder).empty());
    CHECK(fs::exists(DiscFolder(e.ud)));
  }
  g_row = "costume_cancel_no_stages";
  {
    Env e = MakeStageEnv(g_row);
    PutStages(StageWork(e) / "doa2u.new", 2);
    PutMarker(StageWork(e) / "doa2u.new", StageWork(e) / "doa2u.ready");
    Fake f;
    f.real_thread = true;
    f.until_kill = true;
    f.chunks = {"@phase converting\n@progress 1 9\n"};
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    WaitForChild(f, *f.job);
    flow.Cancel();
    CHECK(f.PumpUntilResult(flow));
    if (f.thread.joinable()) f.thread.join();
    CHECK(flow.result() && flow.result()->outcome == Outcome::kCancelled && !flow.result()->stages);
    CHECK(f.stage_requests.empty() && flow.result()->restart_needed);  // the earlier stages
    // set aside only by a run that starts the stages
    CHECK(fs::exists(StageWork(e) / "doa2u.ready") && !fs::exists(StageWork(e) / "doa2u.finished"));
  }
  g_row = "cancel_between_the_steps";  // asked while the costumes end ready: they stay, no stage child is started
  {
    Env e = MakeStageEnv(g_row);
    Fake f;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    f.writes = [&] { flow.Cancel(); };
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady && StateIs(flow, State::kCancelled));
    CHECK(f.stage_requests.empty() && f.pending_calls == std::vector<bool>{true});
  }
  // The finished costumes that wait are not set aside for a run that makes only stages.
  g_row = "costumes_not_aside";
  {
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes_work" / "doa2u.new");
    PutMarker(e.ud / "costumes_work" / "doa2u.new", MarkerOf(e));
    WriteFile(e.root / "d.iso", "x");
    WriteFile(DiscFolder(e.ud) / "DOA2" / "datadvd.afs", "afs");
    Fake f;
    f.stage_chunks = {"KeyError: 3\n"};
    f.stage_exit = 1;
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, (Lines{"extract", "stages"}));
    CHECK(StateIs(flow, State::kFailed) && flow.result()->restart_needed && flow.can_retry());
    CHECK(fs::exists(DiscFolder(e.ud)));  // the stages can be tried again
    CHECK(fs::exists(MarkerOf(e)) && !fs::exists(e.ud / "costumes_work" / "doa2u.finished"));
  }
}

// ---- "Cannot be read right now" is neither "damaged" nor "not there" -------------------------------------------------------
// Keeps a file from being read until Let() or the end: another program's handle, on POSIX its mode. ok(): it cannot be read
// (as root, or when the PC's own scanner is in the way, it may still be).
class Held {
 public:
  explicit Held(const fs::path& p) : path_(p) {
#if defined(_WIN32)
    for (int i = 0; i < 100 && !file_; ++i) {
      if (i > 0) std::this_thread::sleep_for(std::chrono::milliseconds(20));
      file_ = _wfsopen(p.c_str(), L"rb", _SH_DENYRW);
    }
#else
    std::error_code ec;
    fs::permissions(p, fs::perms::none, ec);
#endif
    ok_ = fs::exists(p) && !std::ifstream(p, std::ios::binary);
#if defined(_WIN32)
    CHECK(ok_);
#endif
  }
  ~Held() { Let(); }
  Held(const Held&) = delete;
  Held& operator=(const Held&) = delete;
  bool ok() const { return ok_; }
  void Let() {
#if defined(_WIN32)
    if (file_) std::fclose(file_);
    file_ = nullptr;
#else
    std::error_code ec;
    fs::permissions(path_, fs::perms::owner_read | fs::perms::owner_write, ec);
#endif
  }

 private:
  fs::path path_;
  bool ok_ = false;
#if defined(_WIN32)
  std::FILE* file_ = nullptr;
#endif
};
static int Count(const Lines& lines, std::string_view needle) {
  return int(std::count_if(lines.begin(), lines.end(), [&](const std::string& l) { return Has(l, needle); }));
}

static void TestUnreadIsKept() {
  const auto put = [](const Env& e) {
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    PutStages(e.ud / "stages" / "doa2u", 3, {"frozen_peaks", "new_zack_island", "aquarium"}, {}, true);
  };
  struct Case {
    const char* row;
    const char* file;    // below the user data, "exe:" below the exe folder
    bool costumes;       // whose
    bool waits = false;  // current ones wait, the installed ones are older
  };
  for (const Case& c :
       {Case{"unread_stage_file", "stages/doa2u/aquarium.stage_hd.tp.pak", false},
        Case{"unread_stage_manifest", "stages/doa2u/manifest.txt", false},
        Case{"unread_waiting_stage_marker", "stages_work/doa2u.ready", false, true},
        Case{"unread_waiting_stage_manifest", "stages_work/doa2u.new/manifest.txt", false, true},
        Case{"unread_stages_version", "exe:doa2u/importer/doa2u_importer/data/expected_stages.json", false},
        Case{"unread_costume_file", "costumes/doa2u/outfit.tpr", true},
        Case{"unread_costume_manifest", "costumes/doa2u/manifest.txt", true},
        Case{"unread_costume_version", "costumes/doa2u/doa2u-import.json", true},
        Case{"unread_report", "costumes_work/doa2u-import-20261127-180001.json", true},
        Case{"unread_waiting_costume_marker", "costumes_work/doa2u.ready", true, true},
        Case{"unread_waiting_costume_manifest", "costumes_work/doa2u.new/manifest.txt", true, true},
        Case{"unread_importer_version", "exe:doa2u/importer/doa2u_importer/data/version.json", true}}) {
    g_row = c.row;
    Env e = MakeStageEnv(c.row);
    put(e);
    if (c.waits && c.costumes) {
      MadeCostumes{.library = 4, .stamp = "1"}.Write(e.ud, e.ud / "costumes" / "doa2u");
      PutCostumes(e, e.ud / "costumes_work" / "doa2u.new");
      PutMarker(e.ud / "costumes_work" / "doa2u.new", MarkerOf(e));
    } else if (c.waits) {
      PutStages(e.ud / "stages" / "doa2u", 2);
      StageChildWrites(e);
    }
    const std::string file = c.file;
    const fs::path path = file.starts_with("exe:") ? e.exe / file.substr(4) : e.ud / file;
    Held held(path);
    if (!held.ok()) continue;
    Fake f;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, Lines{});
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNotRun && flow.result()->costumes_current == !c.costumes);
    CHECK(StateIs(flow, c.costumes ? State::kCurrent : State::kNotRun));
    CHECK(flow.result() && flow.result()->stages &&
          doa4::PathFromUtf8(c.costumes ? flow.result()->kept_unread : flow.result()->stages->kept_unread) == path &&
          (c.costumes ? flow.result()->stages->kept_unread : flow.result()->kept_unread).empty());
    CHECK(f.pending_calls == std::vector<bool>{true});
    CHECK(flow.result() && flow.result()->restart_needed == c.waits);
    CHECK(Count(f.logs, "cannot be read right now") == 1);  // one line, which names it
    CHECK(AnyHas(f.logs, doa4::Utf8(path.filename()) + " cannot be read right now"));
    CHECK(AnyHas(f.logs, c.costumes ? "the costumes stay as they are" : "the stages stay as they are"));
  }
  g_row = "unread_then_damaged";  // the next import looks again
  {
    Env e = MakeStageEnv(g_row);
    put(e);
    const fs::path file = e.ud / "stages" / "doa2u" / "aquarium.stage_hd.tp.pak";
    Fake f;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    Held held(file);
    if (held.ok()) {
      CHECK(flow.Start(e.game, e.ud, e.exe) && f.order.empty());
      held.Let();
      WriteFile(file, "damaged");
      CHECK(flow.Start(e.game, e.ud, e.exe));
      CHECK_LINES(f.order, Lines{"stages"});
    }
  }
  // What is known to be due stays due, whatever else cannot be read.
  g_row = "unread_and_due";
  {
    const NextVersions next{5, 2, 3};
    const fs::path ud = Fresh(g_row), report = ud / "costumes_work" / "doa2u-import-1.json";
    MadeCostumes{.stamp = "1"}.Write(ud, ud / "costumes" / "doa2u");
    MadeCostumes{.failed = true, .stamp = "2"}.Write(ud, Fresh("elsewhere"));
    Held held(report);
    CHECK(CostumesCurrent(ud, next).due());  // the other report has a failed costume
    held.Let();
    WriteFile(ud / "costumes" / "doa2u" / "doa2u-import.json", "{\"conversion_version\": 2, \"library_version\": 4}");
    Held again(report);
    CHECK(CostumesCurrent(ud, next).due());  // older
  }
  g_row = "unread_and_nothing_there";  // there is nothing to keep
  {
    const fs::path empty = Fresh(g_row);
    CHECK(CostumesCurrent(empty, {5, 2, 3, "version.json", {}}).due() && StagesCurrent(empty, {5, 2, 3, {}, "expected_stages.json"}).due());
  }
  {
    Env e = MakeStageEnv(g_row);
    Held version(BundledVersionFile(e.exe)), stages(BundledStagesFile(e.exe));
    Fake f;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, (Lines{"start", "stages"}));
  }
}

// A current set whose upscaling waits for an import from the disc: that import makes the stages again. Everything else stays as it
// is, above all for a player whose upscaling needs nothing.
static void TestImportForUpscaling() {
  const std::string fingerprint(64, 'a');  // PutStages'
  const auto failed = [](const Env& e, const std::string& text) { WriteFile(StageWork(e) / "doa2u-upscale-failed.json", text); };
  const auto entry = [](const std::string& stage, const std::string& mark) {
    return "{\"importer\": \"" + std::string(64, 'c') + "\", \"stages\": {\"" + stage + "\": [\"" + mark + "\", \"a \\\"reason\\\"\"]}}";
  };
  const auto list = [](const Env& e, const std::function<void(std::string&)>& change) {
    const fs::path file = StageWork(e) / "sources" / "sources.txt";
    std::string text = ReadText(file);
    change(text);
    WriteFile(file, text);
  };
  struct Case {
    std::string row;
    std::function<void(const Env&)> change;
    bool due;
    bool seen_at_start = true;  // else only reading the files shows it
    bool wanted = true;
    int upscaled = 0;           // 1: all stages but one, 2: all
  };
  const auto nothing = [](const Env&) {};
  const auto no_folder = [](const Env& e) { fs::remove_all(StageWork(e) / "sources"); };
  const auto kept = [](const char* name) { return fs::path("sources") / name; };
  std::vector<Case> cases = {
      {"kept_whole", nothing, false},
      {"kept_no_folder", no_folder, true},
      {"kept_no_list", [&](const Env& e) { fs::remove(StageWork(e) / kept("sources.txt")); }, true},
      {"kept_no_file", [&](const Env& e) { fs::remove(StageWork(e) / kept("sGL2_dat.bin")); }, true},
      {"kept_no_xbe", [&](const Env& e) { fs::remove(StageWork(e) / kept("DOA2.xbe")); }, true},
      {"kept_short_file", [&](const Env& e) { WriteFile(StageWork(e) / kept("pdg01.cat"), "the"); }, true},
      {"kept_zeros", [&](const Env& e) { WriteFile(StageWork(e) / kept("pdg01.cat"), std::string(22, char(0))); }, true, false},
      {"kept_empty_list", [&](const Env& e) { list(e, [](std::string& t) { t.clear(); }); }, true},
      {"kept_list_without_a_file", [&](const Env& e) { list(e, [](std::string& t) { t.erase(0, t.find('\n') + 1); }); }, true},
      {"kept_list_with_one_twice", [&](const Env& e) { list(e, [](std::string& t) { t += KeptLine("DOA2.xbe"); }); }, true},
      {"kept_list_with_one_twice_for_another",
       [&](const Env& e) { list(e, [](std::string& t) { t.erase(0, t.find('\n') + 1); t += KeptLine("pdg01.cat"); }); }, true},
      {"kept_list_cut_off", [&](const Env& e) { list(e, [](std::string& t) { t.pop_back(); }); }, true},
      {"kept_list_of_zeros", [&](const Env& e) { list(e, [](std::string& t) { t.assign(t.size(), char(0)); }); }, true},
      {"kept_list_with_another_line", [&](const Env& e) { list(e, [](std::string& t) { t += "note\n"; }); }, true},
      {"kept_list_with_two_blanks", [&](const Env& e) { list(e, [](std::string& t) { t.insert(4, " "); }); }, true},
      {"failed_list", [&](const Env& e) { failed(e, entry("aquarium", fingerprint)); }, true},
      {"failed_list_of_an_older_stage", [&](const Env& e) { failed(e, entry("aquarium", std::string(64, 'b'))); }, false},  // it holds no more
      {"failed_list_without_a_stage", [&](const Env& e) { failed(e, "{\"importer\": \"x\", \"stages\": {}}"); }, false},
      {"failed_list_damaged", [&](const Env& e) { failed(e, entry("aquarium", fingerprint).substr(0, 40)); }, false},  // for `upscale` too
      {"no_folder_original", no_folder, false, true, false},
      {"failed_list_original", [&](const Env& e) { failed(e, entry("aquarium", fingerprint)); }, false, true, false},
      {"no_folder_upscaled", no_folder, false, true, true, 2},
      {"failed_list_upscaled", [&](const Env& e) { failed(e, entry("aquarium", fingerprint)); }, false, true, true, 2},
      {"no_folder_upscaled_but_one", no_folder, true, true, true, 1},
      {"failed_list_upscaled_but_one", [&](const Env& e) { failed(e, entry("aquarium", fingerprint)); }, true, true, true, 1},
      {"failed_list_of_an_upscaled_one", [&](const Env& e) { failed(e, entry("frozen_peaks", fingerprint)); }, false, true, true, 1},
  };
  const Lines all = {"frozen_peaks", "new_zack_island", "aquarium"};
  for (const Case& c : cases) {
    for (const bool update : {false, true}) {
      const std::string row = c.row + (update ? "_in_an_update" : "");
      g_row = row.c_str();
      Env e = MakeStageEnv(row);
      PutCostumes(e, e.ud / "costumes" / "doa2u");
      PutStages(e.ud / "stages" / "doa2u", 3, all, c.upscaled == 1 ? "aquarium.stage_hd.tp.pak" : "", c.upscaled > 0);
      PutKept(e);
      c.change(e);
      const bool due = c.due && !update;  // an update has no disc, and would come to the same set
      Fake f;
      f.upscaled = c.wanted;
      f.stage_writes = [&] { StageChildWrites(e); };
      Flow flow(f.Make());
      flow.SetSource(e.src);
      if (due) {  // the room is asked for before anything begins, where a look at the names and sizes shows it
        f.free = kStagePeakBytes - 1;
        CHECK(flow.Start(e.game, e.ud, e.exe));
        CHECK(flow.result() && (flow.result()->outcome == Outcome::kNoSpace) == c.seen_at_start);
        if (!c.seen_at_start) {
          CHECK_LINES(f.order, Lines{"stages"});
          continue;
        }
        f.free.reset();
      }
      CHECK(update ? flow.StartStageUpdate(e.game, e.ud, e.exe) : flow.Start(e.game, e.ud, e.exe));
      CHECK_LINES(f.order, due ? Lines{"stages"} : Lines{});
      CHECK(StateIs(flow, due ? State::kOk : State::kCurrent));
      CHECK(AnyHas(f.logs, "the upscaling needs") == due);
      if (due) {
        CHECK(flow.result()->costumes_current && f.pending_calls == (std::vector<bool>{true, false}));
        CHECK_LINES(flow.ResultLines(), (Lines{S(kCostumesCurrentLine), S(kStagesReadyLine), S(kRestartLine)}));
        CHECK(f.stage_requests.size() == 1 && f.stage_requests[0].args[12] == L"--doa2u");
      }
    }
  }

  for (const char* name : {"DOA2.xbe", "sources.txt"}) {
    g_row = "kept_unread";  // in use: nothing says that it is damaged
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    PutStages(e.ud / "stages" / "doa2u");
    PutKept(e);
    const fs::path file = StageWork(e) / kept(name);
    Held held(file);
    if (!held.ok()) continue;
    Fake f;
    f.upscaled = true;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, Lines{});
    CHECK(StateIs(flow, State::kNotRun) && doa4::PathFromUtf8(flow.result()->stages->kept_unread) == file);
    CHECK(Count(f.logs, "cannot be read right now") == 1);
    if (name == std::string("sources.txt")) continue;
    WriteFile(StageWork(e) / kept("pdg01.cat"), std::string(22, 'x'));  // what is certain counts all the same
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, Lines{"stages"});
    f.upscaled = false;
    f.order.clear();
    CHECK(flow.Start(e.game, e.ud, e.exe) && f.order.empty() && StateIs(flow, State::kCurrent));
  }

  g_row = "kept_cancel_while_read";
  {
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    PutStages(e.ud / "stages" / "doa2u");
    PutKept(e);
    WriteFile(StageWork(e) / kept("pdg01.cat"), std::string(22, 'x'));
    Fake f;
    f.upscaled = true;
    Flow flow(f.Make());
    f.after_post = [&] { flow.Cancel(); };
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kCancelled && f.order.empty());
  }
  g_row = "kept_wanted_by_default";  // an app that does not say it
  {
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    PutStages(e.ud / "stages" / "doa2u");
    Fake f;
    Effects fx = f.Make();
    fx.wants_upscaled = nullptr;
    Flow flow(std::move(fx));
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, Lines{"stages"});
  }
}

// What was kept only because a file could not be read: this file, and never "current".
static bool KeptCostumes(const Flow& flow, const fs::path& file) {
  return flow.result() && flow.result()->outcome == Outcome::kNotRun && !flow.result()->costumes_current &&
         doa4::PathFromUtf8(flow.result()->kept_unread) == file;
}
static bool KeptStages(const Flow& flow, const fs::path& file) {
  return StateIs(flow, State::kNotRun) && doa4::PathFromUtf8(flow.result()->stages->kept_unread) == file;
}
static bool AllCurrent(const Flow& flow) {
  return StateIs(flow, State::kCurrent) && flow.result()->costumes_current && flow.result()->kept_unread.empty() &&
         flow.result()->stages->kept_unread.empty();
}

// Certain damage wins over what cannot be read.
static void TestUnreadHidesNothing() {
  for (const bool costumes : {true, false}) {
    for (const bool missing : {false, true}) {
      g_row = costumes ? "unread_and_damaged_costumes" : "unread_and_damaged_stages";
      Env e = MakeStageEnv(g_row);
      const fs::path library = e.ud / "costumes" / "doa2u", set = e.ud / "stages" / "doa2u";
      MadeCostumes{.names = "\"outfit.tpr\": \"x\", \"z.tpr\": \"x\"", .more = "file z.tpr 3 " + Sha1Of("abc") + "\n"}.Write(e.ud, library);
      WriteFile(library / "z.tpr", "abc");
      PutStages(set);
      const fs::path damaged = costumes ? library / "z.tpr" : set / "aquarium.motion.bin";
      std::string bytes = ReadText(damaged);
      bytes[0] = 'x';  // the same size
      missing ? void(fs::remove(damaged)) : WriteFile(damaged, bytes);
      Held held(costumes ? library / "outfit.tpr" : set / "frozen_peaks.stage.tp.pak");  // the first file
      Fake f;
      f.chunks = kReadyChunks;
      Flow flow(f.Make());
      flow.SetSource(e.src);
      CHECK(flow.Start(e.game, e.ud, e.exe));
      CHECK_LINES(f.order, Lines{costumes ? "start" : "stages"});
      CHECK(AnyHas(f.logs, "is made again: " + doa4::Utf8(damaged.filename())));
      CHECK(Count(f.logs, "cannot be read right now") == 0);
      CHECK(flow.result() && flow.result()->kept_unread.empty() && flow.result()->stages && flow.result()->stages->kept_unread.empty());
    }
  }
  // the same for what is asked before the files are read
  const NextVersions next{5, 2, 3};
  const auto fresh = [](const char* row) {
    g_row = row;
    const fs::path ud = Fresh(row);
    MadeCostumes{}.Write(ud, ud / "costumes" / "doa2u");
    PutStages(ud / "stages" / "doa2u");
    CHECK(CostumesCurrent(ud, {5, 2, 3}) && StagesCurrent(ud, {5, 2, 3}));
    return ud;
  };
  {
    const fs::path ud = fresh("unread_importer_and_due");  // the versions are not known, the damage is
    const NextVersions unread{5, std::nullopt, std::nullopt, "version.json", "expected_stages.json"};
    const Current costumes = CostumesCurrent(ud, unread), stages = StagesCurrent(ud, unread);
    CHECK(!costumes && !costumes.due() && costumes.unread == "version.json");
    CHECK(!stages && !stages.due() && stages.unread == "expected_stages.json");
    CHECK(CostumesCurrent(ud, {6, std::nullopt, 3, "version.json", {}}).due());  // the pin's number is known
    const std::string version = ReadText(ud / "costumes" / "doa2u" / "doa2u-import.json");
    fs::remove(ud / "costumes" / "doa2u" / "doa2u-import.json");
    CHECK(CostumesCurrent(ud, unread).due());
    WriteFile(ud / "costumes" / "doa2u" / "doa2u-import.json", "{}");
    CHECK(CostumesCurrent(ud, unread).due());
    WriteFile(ud / "costumes" / "doa2u" / "doa2u-import.json", version);
    MadeCostumes{.failed = true}.Write(ud, Fresh("elsewhere"));
    CHECK(CostumesCurrent(ud, unread).due());
    PutStages(ud / "stages" / "doa2u", 3, {"aquarium"});
    CHECK(StagesCurrent(ud, unread).due());
  }
  {
    const fs::path ud = fresh("unread_version_and_due");
    MadeCostumes{.failed = true}.Write(ud, Fresh("elsewhere"));
    Held held(ud / "costumes" / "doa2u" / "doa2u-import.json");
    CHECK(CostumesCurrent(ud, next).due());
  }
  {
    const fs::path ud = fresh("unread_marker_and_due"), work = ud / "costumes_work", stage_work = ud / "stages_work";
    MadeCostumes{.library = 4, .costumes = 3, .stamp = "2"}.Write(ud, work / "doa2u.new");
    PutMarker(work / "doa2u.new", work / "doa2u.ready");
    PutStages(stage_work / "doa2u.new", 2);
    PutMarker(stage_work / "doa2u.new", stage_work / "doa2u.ready");
    Held held(work / "doa2u.ready"), stage_held(stage_work / "doa2u.ready");
    CHECK(CostumesCurrent(ud, next).due() && StagesCurrent(ud, next).due());
  }
  {
    const fs::path ud = fresh("unread_or_missing_manifest"), file = ud / "costumes" / "doa2u" / "manifest.txt";
    {
      Held held(file);
      const Current got = CostumesCurrent(ud, next);
      CHECK(!held.ok() || (!got && !got.due() && doa4::PathFromUtf8(got.unread) == file));
    }
    fs::remove(file);
    CHECK(CostumesCurrent(ud, next).due());
  }
  {
    const fs::path ud = fresh("unread_manifest_and_due");  // the version next to it is older
    MadeCostumes{.library = 4}.Write(ud, ud / "costumes" / "doa2u");
    Held held(ud / "costumes" / "doa2u" / "manifest.txt");
    CHECK(CostumesCurrent(ud, next).due());
  }
}

// A file that can never be read: no import calls its part current, and each asks for another try.
static void TestUnreadForGood() {
  for (const bool costumes : {true, false}) {
    g_row = costumes ? "unread_three_times_costumes" : "unread_three_times_stages";
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    PutStages(e.ud / "stages" / "doa2u");
    const fs::path file = costumes ? e.ud / "costumes" / "doa2u" / "outfit.tpr" : e.ud / "stages" / "doa2u" / "aquarium.motion.bin";
    WriteFile(DiscFolder(e.ud) / "DOA2" / "datadvd.afs", "afs");
    Held held(file);
    if (!held.ok()) continue;
    Fake f;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    for (int i = 1; i <= 3; ++i) {
      CHECK(flow.Start(e.game, e.ud, e.exe));
      CHECK(costumes ? KeptCostumes(flow, file) && StateIs(flow, State::kCurrent)
                     : KeptStages(flow, file) && flow.result()->costumes_current && flow.result()->kept_unread.empty());
      CHECK(f.order.empty() && f.pending_calls == std::vector<bool>(size_t(i), true) && fs::exists(DiscFolder(e.ud)));
      CHECK(flow.can_retry() && flow.back_offered());
      CHECK(Count(f.logs, "the costumes are current") == (costumes ? 0 : i));
    }
    if (!costumes) {
      CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe));
      CHECK(KeptStages(flow, file) && f.order.empty() && f.pending_calls.size() == 3);
    }
    held.Let();
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(AllCurrent(flow) && f.order.empty() && !f.pending_calls.back() && !fs::exists(DiscFolder(e.ud)) && !flow.can_retry());
  }
  g_row = "unread_costumes_and_stages_made";  // one part is kept, the other is made
  {
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    WriteFile(DiscFolder(e.ud) / "DOA2" / "datadvd.afs", "afs");
    const fs::path file = e.ud / "costumes" / "doa2u" / "outfit.tpr";
    Held held(file);
    if (held.ok()) {
      Fake f;
      Flow flow(f.Make());
      flow.SetSource(e.src);
      CHECK(flow.Start(e.game, e.ud, e.exe));
      CHECK_LINES(f.order, Lines{"stages"});
      CHECK(KeptCostumes(flow, file) && StateIs(flow, State::kOk) && flow.can_retry());
      CHECK(f.pending_calls == std::vector<bool>{true} && fs::exists(DiscFolder(e.ud)));
    }
  }
  g_row = "unread_not_settled";
  {
    StageResult s;
    s.state = State::kNotRun;
    CHECK(!StageSettled(s) && StageStateName(s.state) == "kNotRun");
  }
}

static void TestUnreadReport() {
  const NextVersions next{5, 2, 3};
  g_row = "unread_report_alone";  // it may be the one: kept, not current. The readable one is of another library
  {
    const fs::path ud = Fresh(g_row), report = ud / "costumes_work" / "doa2u-import-1.json";
    MadeCostumes{.costumes = 3, .stamp = "2"}.Write(ud, Fresh("elsewhere"));
    MadeCostumes{.stamp = "1"}.Write(ud, ud / "costumes" / "doa2u");
    Held held(report);
    if (held.ok()) {
      const Current got = CostumesCurrent(ud, next);
      CHECK(!got && !got.due() && doa4::PathFromUtf8(got.unread) == report);
    }
  }
  for (const char* other : {"0", "9"}) {  // read before the matching one and after it
    g_row = "unread_report_of_another";
    Env e = MakeStageEnv(g_row);
    PutStages(e.ud / "stages" / "doa2u");
    MadeCostumes{.costumes = 3, .stamp = other}.Write(e.ud, Fresh("elsewhere"));
    PutCostumes(e, e.ud / "costumes" / "doa2u", "5");
    Held held(e.ud / "costumes_work" / ("doa2u-import-" + std::string(other) + ".json"));
    if (!held.ok()) continue;
    Fake f;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(AllCurrent(flow) && f.order.empty() && !f.pending_calls.back());
    CHECK(Count(f.logs, "cannot be read right now") == 0);
  }
}

// After "@result ready" the marker is this run's, whatever could be read of the one before.
static void TestReadyMarkerIsOurs() {
  enum class Hold { kNo, kBefore, kBeforeAndCut };
  for (const Hold hold : {Hold::kNo, Hold::kBefore, Hold::kBeforeAndCut}) {
    g_row = hold == Hold::kNo ? "smaller_not_held" : hold == Hold::kBefore ? "smaller_held_before" : "ready_then_exit_held_before";
    Env e = MakeStageEnv(g_row);
    WriteFile(e.root / "d.iso", "x");
    PutStages(e.ud / "stages" / "doa2u");
    const fs::path installed = e.ud / "costumes" / "doa2u", N = e.ud / "costumes_work" / "doa2u.new", marker = MarkerOf(e);
    MadeCostumes{.library = 4, .costumes = 5, .stamp = "1"}.Write(e.ud, installed);
    MadeCostumes{.library = 4, .costumes = 5, .stamp = "2"}.Write(e.ud, N);
    PutMarker(N, marker);
    const fs::path report = e.ud / "costumes_work" / "doa2u-import-3.json";
    std::unique_ptr<Held> held;
    Fake f;
    if (hold != Hold::kNo) f.on_extract = [&] { held = std::make_unique<Held>(marker); };
    f.chunks = {"@phase ready\n@result ready " + doa4::Utf8Generic(report) + "\n"};
    if (hold == Hold::kBeforeAndCut) f.exit = 3;
    f.writes = [&] {
      held.reset();
      WriteFile(N / "manifest.txt", ManifestOf(3));
      PutMarker(N, marker);
      WriteFile(report, ReportText(true, false));
    };
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, (Lines{"extract", "start"}));
    CHECK(flow.result() && flow.result()->outcome == (hold == Hold::kBeforeAndCut ? Outcome::kFailed : Outcome::kKeptInstalled));
    CHECK(!fs::exists(marker));
    CompleteSwapAtStart(e.ud, nullptr);
    CHECK(ReadText(installed / "manifest.txt") == ManifestOf(5));  // not the 3 of this run
  }
#if defined(_WIN32)
  g_row = "smaller_held_after";  // it cannot be removed then: the new library is what the next start puts in place
  {
    FailedRun x("smaller_held_after", 4, 5, ReportText(true, false));
    x.busy = x.M;
    x.Go();
    CHECK(x.Is(Outcome::kReady) && fs::exists(x.M));
    CHECK(AnyHas(x.f.logs, "could not remove " + doa4::Utf8(x.M)));
  }
#endif
}

// A finished set waits, and its marker cannot be read when the child is started. Nothing says then whose the marker is that is
// there after the child, so it stays.
static void TestUnreadMarkerStays() {
  for (const bool costumes : {true, false}) {
    g_row = costumes ? "unread_marker_costume_step" : "unread_marker_stage_step";
    Env e = MakeStageEnv(g_row);
    WriteFile(e.root / "d.iso", "x");
    const fs::path marker = costumes ? MarkerOf(e) : StageWork(e) / "doa2u.ready";
    if (costumes) {
      MadeCostumes{.library = 4}.Write(e.ud, e.ud / "costumes_work" / "doa2u.new");
      PutMarker(e.ud / "costumes_work" / "doa2u.new", marker);
      PutStages(e.ud / "stages" / "doa2u");
    } else {
      PutCostumes(e, e.ud / "costumes" / "doa2u");
      StageChildWrites(e, 2);
    }
    const std::string bytes = ReadText(marker);
    std::unique_ptr<Held> held;
    bool unreadable = false;
    Fake f;
    f.on_extract = [&] {  // after what is due was found out
      held = std::make_unique<Held>(marker);
      unreadable = held->ok();
    };
    f.chunks = f.stage_chunks = {"@refused locked doa2u.ready is in use\n@result failed -\n"};
    f.exit = f.stage_exit = 1;
    f.writes = f.stage_writes = [&] { held.reset(); };
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    if (!unreadable) continue;  // Linux as root
    CHECK_LINES(f.order, (Lines{"extract", costumes ? "start" : "stages"}));
    CHECK(ReadText(marker) == bytes);
    CHECK(FindInUse(costumes ? kSwapGame : kStageSwap, e.ud).waits && flow.result() && flow.result()->restart_needed);
    CHECK(AnyHas(f.logs, "doa2u.ready stays: "));
  }
  for (const bool costumes : {true, false}) {  // the child wrote it, and it cannot be read after the child
    g_row = costumes ? "unread_new_marker_costume_step" : "unread_new_marker_stage_step";
    Env e = MakeStageEnv(g_row);
    const fs::path marker = costumes ? MarkerOf(e) : StageWork(e) / "doa2u.ready";
    if (costumes) {
      PutStages(e.ud / "stages" / "doa2u");
    } else {
      PutCostumes(e, e.ud / "costumes" / "doa2u");
    }
    std::unique_ptr<Held> held;
    Fake f;
    f.chunks = f.stage_chunks = {"KeyError: 3\n"};
    f.exit = f.stage_exit = 1;
    f.writes = f.stage_writes = [&] {
      WriteFile(marker, "a marker\n");
      held = std::make_unique<Held>(marker);
    };
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    if (held && held->ok()) {
      CHECK(fs::exists(marker) && AnyHas(f.logs, "doa2u.ready stays: "));
    }
  }
}

// The upscaling of the stages is gone before anything of an import starts.
static void TestStopUpscaler() {
  const auto gone = [](const std::function<bool()>&) { return true; };
  g_row = "stop_upscaler_first";
  {
    Env e = MakeStageEnv(g_row);
    WriteFile(e.root / "d.iso", "x");
    Fake f;
    f.stop = gone;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, (Lines{"stop", "extract", "start", "stages"}));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  }
  g_row = "stop_upscaler_before_the_download";  // the download replaces the folder that the upscaling runs from
  {
    Env e = MakeReleaseEnv(g_row, false, "", true);
    Fake f;
    f.pin = TestPin();
    f.get_install = true;
    f.stop = gone;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.order.size() >= 2 && f.order[0] == "stop" && f.order[1] == "get");
  }
  g_row = "stop_upscaler_stage_update";
  {
    Env e = MakeStageEnv(g_row);
    Fake f;
    f.stop = gone;
    Flow flow(f.Make());
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, (Lines{"stop", "stages"}));
  }
  g_row = "stop_upscaler_nothing_due";
  {
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    PutStages(e.ud / "stages" / "doa2u");
    Fake f;
    f.stop = gone;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(f.order.empty() && AllCurrent(flow));
  }
  g_row = "stop_upscaler_never_ends";  // the import does not go on beside it
  for (const bool update : {false, true}) {
    Env e = MakeStageEnv(g_row);
    Fake f;
    f.stop = [](const std::function<bool()>&) { return false; };
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(update ? flow.StartStageUpdate(e.game, e.ud, e.exe) : flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, Lines{"stop"});
    CHECK(flow.stage() == Stage::kResult && flow.result()->outcome == Outcome::kFailed && !flow.result()->stages && flow.can_retry());
    CHECK_LINES(flow.ResultLines(), (Lines{"The DOA2U import failed (the upscaling of the stages, or its download, has not ended yet; "
                                           "wait a minute or restart the game, then import again). Nothing was changed."}));
    CHECK(f.pending_calls == (update ? std::vector<bool>{} : std::vector<bool>{true}));  // it is offered again
  }
  g_row = "stop_upscaler_cancelled";
  {
    Env e = MakeStageEnv(g_row);
    Fake f;
    f.real_thread = true;
    std::atomic<bool> inside{false}, asked{false};
    f.stop = [&](const std::function<bool()>& cancelled) {
      inside = true;
      const auto end = Clock::now() + std::chrono::seconds(4);
      while (!cancelled() && Clock::now() < end) std::this_thread::sleep_for(std::chrono::milliseconds(1));
      asked = cancelled();
      return false;
    };
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    const auto end = Clock::now() + std::chrono::seconds(4);
    while (!inside && Clock::now() < end) std::this_thread::sleep_for(std::chrono::milliseconds(1));
    flow.Cancel();
    if (f.thread.joinable()) f.thread.join();
    while (!f.posts.empty()) {
      const auto post = std::move(f.posts.front());
      f.posts.pop_front();
      post();
    }
    CHECK(asked && flow.result() && flow.result()->outcome == Outcome::kCancelled);
    CHECK_LINES(f.order, Lines{"stop"});
  }
}

// The report of the command `upscale`.
static void TestUpscaledPictures() {
  g_row = "upscaled_pictures";
  const fs::path path = Fresh(g_row) / "r.json";
  const auto read = [&](const std::string& text) {
    WriteFile(path, text);
    return ReadUpscaledPictures(path);
  };
  CHECK(!ReadUpscaledPictures(path));
  const auto r = read("{\"failed\": [{\"stage\": \"x\"}], \"pictures\": {\"all\": 221, \"made\": 2, \"kept_original\": [\"a\", \"b\"], \"from_store\": 0}, \"result\": \"ready\"}");
  CHECK(r && r->all == 221 && r->kept_original == 2);
  const auto none = read("{\"pictures\": {\"kept_original\": [], \"all\": 5}}");
  CHECK(none && none->all == 5 && none->kept_original == 0);
  for (const char* bad : {"", "[]", "{}", "{\"pictures\": 3}", "{\"pictures\": {\"all\": 5}}", "{\"pictures\": {\"kept_original\": [\"a\"]}}",
                          "{\"pictures\": {\"all\": \"5\", \"kept_original\": []}}", "{\"pictures\": {\"all\": 5, \"kept_original\": [\"a\""}) {
    CHECK(!read(bad));
  }
}

// An importer from before the command `stages`: known by the file that its stages' version is in.
static void TestOldImporter() {
  const auto refused = [](const Flow& flow) {
    return StateIs(flow, State::kRefused) && flow.result()->stages->code == "old-importer" && !flow.result()->stages->needs_disc &&
           StageSettled(*flow.result()->stages);
  };
  for (const bool current : {true, false}) {
    g_row = current ? "old_importer_costumes_current" : "old_importer";
    Env e = MakeStageEnv(g_row);
    fs::remove(BundledStagesFile(e.exe));
    WriteFile(e.root / "d.iso", "x");
    WriteFile(DiscFolder(e.ud) / "DOA2" / "datadvd.afs", "afs");
    if (current) PutCostumes(e, e.ud / "costumes" / "doa2u");
    Fake f;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    std::vector<double> bar;
    f.after_post = [&] { bar.push_back(ProgressFraction(flow.progress())); };
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, (current ? Lines{} : Lines{"extract", "start"}));  // no 4 GB for nothing
    CHECK(refused(flow) && flow.result()->outcome == (current ? Outcome::kNotRun : Outcome::kReady));
    CHECK(f.pending_calls == (std::vector<bool>{true, false}) && !fs::exists(DiscFolder(e.ud)));
    CHECK(current || std::find(bar.begin(), bar.end(), 1.0) != bar.end());
  }
  g_row = "old_importer_update";
  {
    Env e = MakeStageEnv(g_row);
    fs::remove(BundledStagesFile(e.exe));
    Fake f;
    Flow flow(f.Make());
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe));
    CHECK(f.order.empty() && refused(flow) && f.pending_calls.empty());
  }
  g_row = "old_importer_downloaded";
  for (const bool old : {true, false}) {
    Env e = MakeReleaseEnv(g_row, false, "", true);
    Fake f;
    f.pin = TestPin();
    f.get_install = true;
    f.get_install_old = old;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, (old ? Lines{"get", "start"} : Lines{"get", "start", "stages"}));
    CHECK(old ? refused(flow) : StateIs(flow, State::kOk));
  }
}

// What an earlier run finished still waits, whatever this one came to.
static void TestRestartForEarlier() {
  struct Case {
    const char* row;
    bool costumes_wait, stages_wait, costumes_fail, stages_fail, restart;
  };
  for (const Case& c : {Case{"restart_earlier_costumes", true, false, true, true, true},
                        Case{"restart_earlier_stages", false, true, true, true, true},
                        Case{"restart_none", false, false, true, true, false}}) {
    g_row = c.row;
    Env e = MakeStageEnv(c.row);
    if (c.costumes_wait) {
      MadeCostumes{.library = 4}.Write(e.ud, e.ud / "costumes_work" / "doa2u.new");
      PutMarker(e.ud / "costumes_work" / "doa2u.new", MarkerOf(e));
    }
    if (c.stages_wait) StageChildWrites(e, 2);
    Fake f;
    f.chunks = {"KeyError: 3\n"};
    f.exit = f.stage_exit = 1;
    f.stage_chunks = {"@refused locked x\n@result failed -\n"};
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, (Lines{"start", "stages"}));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kFailed && StateIs(flow, State::kRefused));
    CHECK(flow.result() && flow.result()->restart_needed == c.restart && flow.can_retry());
  }
  g_row = "restart_after_update";  // costumes wait, and the update fails
  {
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes_work" / "doa2u.new");
    PutMarker(e.ud / "costumes_work" / "doa2u.new", MarkerOf(e));
    Fake f;
    f.stage_exit = 1;
    f.stage_chunks = {"KeyError: 3\n"};
    Flow flow(f.Make());
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe));
    CHECK(StateIs(flow, State::kFailed) && flow.result()->restart_needed);
  }
}

// A manifest with a damaged line: the files it still names are whole.
static void TestDamagedManifest() {
  const NextVersions next{5, 2, 3};
  const auto damage = [](const fs::path& manifest, const std::string& line, size_t at = 1) {
    std::string text = ReadText(manifest);
    const size_t found = text.find("\n" + line);
    CHECK(found != std::string::npos);
    if (found != std::string::npos) text[found + 1 + at] = '\0';
    WriteFile(manifest, text);
  };
  for (const char* line : {"file aquarium.sfx_a", "stages_version", "stage aquarium", "file aquarium.motion"}) {
    g_row = "damaged_stage_manifest";
    const fs::path ud = Fresh(g_row), set = ud / "stages" / "doa2u";
    PutStages(set);
    CHECK(StagesCurrent(ud, next));
    damage(set / "manifest.txt", line);
    CHECK(!StagesCurrent(ud, next));
  }
  struct Case {
    const char* line;
    size_t at;
  };
  for (const Case& c : {Case{"outfit 1 kas2", 1}, Case{"body outfit.tpr", 1}, Case{"part 1", 1}, Case{"package ", 1},
                        Case{"file outfit.tpr", 1}, Case{"file outfit.tpr", 16}, Case{"file outfit.tpr", 20}}) {
    g_row = "damaged_costume_manifest";
    const fs::path ud = Fresh(g_row), library = ud / "costumes" / "doa2u";
    MadeCostumes made{.more = "part 1 hat outfit.tpr outfit.tpr row\npackage outfit.tpr surface=outfit.tpr\n", .parts = 1, .packages = 1};
    made.Write(ud, library);
    CHECK(CostumesCurrent(ud, next));
    damage(library / "manifest.txt", c.line, c.at);
    CHECK(!CostumesCurrent(ud, next));
  }
  g_row = "damaged_costume_and_its_bodies";  // the bodies fit again: only the report's number of costumes tells
  {
    const fs::path ud = Fresh(g_row), library = ud / "costumes" / "doa2u";
    MadeCostumes{}.Write(ud, library);
    CHECK(CostumesCurrent(ud, next));
    for (const char* line : {"outfit 1 kas2", "body outfit.tpr", "body default"}) damage(library / "manifest.txt", line);
    CHECK(!CostumesCurrent(ud, next));
  }
}

// A cancel while the files of current costumes and stages are read.
static void TestCancelWhileChecking() {
  for (const int row : {1, 2, 3, 4}) {  // during the costumes' check, during the stages'; 3 and 4 the same, all whole
    const int at = (row - 1) % 2 + 1;
    g_row = at == 1 ? "cancel_costume_check" : "cancel_stage_check";
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes_work" / "doa2u.new");
    PutMarker(e.ud / "costumes_work" / "doa2u.new", MarkerOf(e));
    StageChildWrites(e);
    WriteFile(DiscFolder(e.ud) / "DOA2" / "datadvd.afs", "afs");
    // this file is only found damaged when the check goes on after the cancel
    if (row <= 2) {
      WriteFile(at == 1 ? e.ud / "costumes_work" / "doa2u.new" / "outfit.tpr" : StageWork(e) / "doa2u.new" / "frozen_peaks.motion.bin",
                "damaged");
    }
    Fake f;
    Flow flow(f.Make());
    int checks = 0;
    f.after_post = [&] {
      if (flow.busy() && flow.progress().step == Progress::Step::kVerify && ++checks == at) flow.Cancel();
    };
    WriteFile(e.root / "d.iso", "x");
    flow.SetSource(row <= 2 ? e.src : e.root / "d.iso");  // an image: its extract is not started either
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kCancelled && !flow.result()->stages);
    CHECK(f.order.empty() && f.pending_calls == std::vector<bool>{true});
    CHECK(fs::exists(MarkerOf(e)) && fs::exists(StageWork(e) / "doa2u.ready") && fs::exists(DiscFolder(e.ud)));
    CHECK(flow.result() && flow.result()->restart_needed);
    CHECK(!AnyHas(f.logs, "is made again") && !AnyHas(f.logs, "cannot be read right now"));
  }
}

static void TestStageUpdate() {
  g_row = "update_ok";
  {
    Env e = MakeStageEnv("update_ok");
    PutStages(e.ud / "stages" / "doa2u", 2);
    WriteFile(DiscFolder(e.ud) / "DOA2" / "datadvd.afs", "afs");  // of a costume import that is to be tried again
    Fake f;
    f.free = kStagePeakBytes - 1;
    f.stage_writes = [&] { StageChildWrites(e); };
    Flow flow(f.Make());
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe));  // no source chosen
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace && flow.result()->bytes_needed == kStagePeakBytes);
    f.free = kStagePeakBytes;
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, Lines{"stages"});
    const fs::path log = e.ud / "costumes_work" / "doa2u-stages-20261128-150000.log";
    CHECK(f.stage_requests.size() == 1 && f.stage_requests[0].args == BuildStageRequest(e.exe, e.ud, e.game, {}, log).args);
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNotRun && !flow.result()->costumes_current);
    CHECK(StateIs(flow, State::kOk) && flow.result()->restart_needed && !flow.can_retry() && !flow.back_offered());
    CHECK(f.pending_calls.empty() && f.source_calls.empty() && fs::exists(DiscFolder(e.ud)));
    CHECK(!AnyHas(f.logs, "the costumes are current"));
    CHECK_LINES(flow.ResultLines(), (Lines{S(kStagesReadyLine), S(kRestartLine)}));
    CHECK(flow.update() && flow.results() == 2);
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe));  // and again: they wait now
    CHECK(f.order.size() == 1 && StateIs(flow, State::kCurrent) && flow.result()->restart_needed);
  }
  struct Case {
    const char* row;
    const char* code;
    const char* text;
    bool needs_disc;
  };
  for (const Case& c : {Case{"update_no_kept_files", "missing-file", "no DOA2U files were kept", true},
                        Case{"update_damaged_kept_file", "missing-file", "DOA2.xbe", true},
                        Case{"update_no_stg_afs", "missing-file", "stg.afs", false},
                        Case{"update_stg_afs_entry", "missing-file", "stage_AQU.tp", false},
                        Case{"update_stg_afs_entry_2", "missing-file", "sBRI_dat.bin", false},
                        Case{"update_locked", "locked", "sources.txt", false}}) {
    g_row = c.row;
    Env e = MakeStageEnv(c.row);
    PutStages(e.ud / "stages" / "doa2u", 2);
    Fake f;
    f.stage_chunks = {"@refused " + std::string(c.code) + " " + c.text + "\n@result failed -\n"};
    f.stage_exit = 1;
    Flow flow(f.Make());
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe));
    CHECK(StateIs(flow, State::kRefused) && flow.result()->stages->needs_disc == c.needs_disc);
    CHECK(flow.result() && flow.result()->stages->detail == c.text && !flow.result()->restart_needed && flow.can_retry());
  }
  g_row = "update_download_first";
  {
    Env e = MakeReleaseEnv("update_download", false, "", true);
    Fake f;
    f.pin = TestPin();
    f.get_install = true;
    Flow flow(f.Make());
    flow.SetSource(e.src);  // chosen, and not used
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, (Lines{"get", "stages"}));
    CHECK(f.stage_requests.size() == 1 && f.stage_requests[0].args[12] == L"--from-kept");
  }
  g_row = "update_then_import";  // the next Start is an import again
  {
    Env e = MakeStageEnv("update_then");
    Fake f;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe));
    CHECK(!flow.Start(e.game, e.ud, e.exe));  // without a source
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK_LINES(f.order, (Lines{"stages", "start", "stages"}));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady && !flow.update());
  }
}

// ---- What the player reads -------------------------------------------------------------------------------------------------
static StageResult StageOf(State state, std::string code = {}, std::string detail = {}) {
  StageResult s;
  s.state = state;
  s.code = std::move(code);
  s.detail = std::move(detail);
  if (state == State::kFailed || state == State::kRefused || state == State::kPartial) s.log = "ud/costumes_work/s.log";
  return s;
}

// The stages' texts, word for word. `update`: the same end of a stage update.
static void TestStageLines() {
  const fs::path ud = "ud";
  const std::string head = "The DOA2U stages could not be made: ", stay = " Stages you already have stay.";
  const std::string log = "Log: ud/costumes_work/s.log";
  struct Case {
    const char* row;
    StageResult stages;
    Lines lines;  // after finished costumes
  };
  const std::string kept_bad = head + "the DOA2U files of your last import are missing or damaged. Choose your DOA2U disc image or folder "
                                      "and import again. Nothing was changed.";
  StageResult one = StageOf(State::kPartial), one_kept = one, two = one, two_kept = one, both_kept = one;
  one.failed = one_kept.failed = one_kept.kept = {"aquarium"};
  two.failed = two_kept.failed = both_kept.failed = both_kept.kept = {"frozen_peaks", "new_zack_island"};
  two_kept.kept = {"new_zack_island"};
  StageResult not_started = StageOf(State::kFailed, "", "the importer could not be started: CreateProcessW failed (5)");
  not_started.log.clear();
  StageResult unread = StageOf(State::kNotRun);
  unread.kept_unread = "ud/stages/doa2u/manifest.txt";
  const Case cases[] = {
      {"stage_text_ok", StageOf(State::kOk), {S(kStagesReadyLine)}},
      {"stage_text_current", StageOf(State::kCurrent), {S(kStagesCurrentLine)}},
      {"stage_text_one_failed", one, {"Two of the three DOA2U stages are ready.", "The Aquarium could not be made.", log}},
      {"stage_text_one_failed_kept",
       one_kept,
       {"Two of the three DOA2U stages are ready.", "The Aquarium could not be made. The earlier version you have stays.", log}},
      {"stage_text_two_failed", two, {"One of the three DOA2U stages is ready.", "The White Storm and The Island could not be made.", log}},
      {"stage_text_two_failed_one_kept",
       two_kept,
       {"One of the three DOA2U stages is ready.",
        "The White Storm and The Island could not be made. The earlier version of The Island you have stays.", log}},
      {"stage_text_two_failed_both_kept",
       both_kept,
       {"One of the three DOA2U stages is ready.",
        "The White Storm and The Island could not be made. The earlier versions you have stay.", log}},
      {"stage_text_partial_unknown",
       StageOf(State::kPartial),
       {"Some of the three DOA2U stages are ready.", "The others could not be made. The log says which.", log}},
      {"stage_text_failed",
       StageOf(State::kFailed, "", "the importer ended with exit code 1: KeyError: 3"),
       {head + "the importer stopped with an error." + stay, log}},
      {"stage_text_not_started", not_started, {head + "the importer could not be started. Please import again." + stay}},
      {"stage_text_cancelled", StageOf(State::kCancelled), {"The import was cancelled before the DOA2U stages were ready." + stay}},
      {"stage_text_unread",
       unread,
       {"This file could not be read: ud/stages/doa2u/manifest.txt. So it is not known whether your DOA2U stages are up to date, and "
        "they stay as they are. Close the program that uses the file, then import again."}},
      {"stage_text_old_importer", StageOf(State::kRefused, "old-importer", "expected_stages.json"),
       {head + "a newer version of the game is needed for them." + stay}},
      // D8 "A stage entry missing": which file
      {"stage_text_missing", StageOf(State::kRefused, "missing-file", "stage_SEA.xpr"),
       {head + "a file is missing from your DOA2U disc or folder (stage_SEA.xpr). Choose a complete copy, then import again." + stay}},
      {"stage_text_missing_two", StageOf(State::kRefused, "missing-file", "stage_SEA.xpr, env_BC.wva"),
       {head + "a file is missing from your DOA2U disc or folder (stage_SEA.xpr, env_BC.wva). Choose a complete copy, then import "
               "again." + stay}},
      {"stage_text_missing_stg", StageOf(State::kRefused, "missing-file", "stg.afs"),
       {head + "a file is missing from your DOA4 game files (stg.afs)." + stay}},
      // D8 "DOA4 stg.afs entry not a known version"
      {"stage_text_doa4_entry", StageOf(State::kRefused, "missing-file", "stage_AQU.tp"),
       {head + "your DOA4 game files are not a version they can be made from." + stay}},
      {"stage_text_doa4_version", StageOf(State::kRefused, "other-version", "stage_AQU.tp"),
       {head + "your DOA4 game files are not a version they can be made from." + stay}},
      {"stage_text_doa2u_version", StageOf(State::kRefused, "other-version", "DOA2.xbe"),
       {head + "your DOA2U copy is not a version they can be made from." + stay}},
      {"stage_text_table_version", StageOf(State::kRefused, "other-version", "ChainAnchors"),
       {head + "your DOA2U copy or your DOA4 game files are not a version they can be made from." + stay}},
      {"stage_text_newer_wait", StageOf(State::kRefused, "other-version", "the finished stages that wait are of a newer version"),
       {"Newer DOA2U stages than this game can make already wait for the next start." + stay}},
      {"stage_text_damaged", StageOf(State::kRefused, "game-files", "datahdd.afs"),
       {head + "a file of your DOA2U copy is damaged (datahdd.afs). Check the disc image or folder, then import again." + stay}},
      {"stage_text_damaged_doa4", StageOf(State::kRefused, "game-files", "stg.afs"),
       {head + "one of your DOA4 game files is damaged (stg.afs)." + stay}},
      {"stage_text_damaged_no_name", StageOf(State::kRefused, "game-files", "01_frozen_peaks, 03_aquarium_sea"),
       {head + "the files they are made from could not be used." + stay, log}},
      // D8 "Not enough space": how much
      {"stage_text_space", StageOf(State::kRefused, "no-space", "the disk is full"),
       {head + "there is not enough free space in ud. They need 136 MB. Make room, then import again." + stay}},
      {"stage_text_locked", StageOf(State::kRefused, "locked", "ud/some where/stages_work/doa2u.ready is in use"),
       {head + "another program is using a file they need (doa2u.ready). Close that program, then import again." + stay}},
      {"stage_text_locked_name", StageOf(State::kRefused, "locked", "stg.afs"),
       {head + "another program is using a file they need (stg.afs). Close that program, then import again." + stay}},
      {"stage_text_locked_other", StageOf(State::kRefused, "locked", "another DOA2U import is running for this user data"),
       {head + "another copy of the game is importing right now. Wait until it has finished, then import again." + stay}},
      {"stage_text_no_lock",
       StageOf(State::kRefused, "no-lock", "this file cannot be locked (No locks available), so a second import could not be kept out"),
       {head + "the user data folder cannot be locked against a second import. Its drive may have no file locks." + stay}},
      {"stage_text_memory", StageOf(State::kRefused, "failed", "not enough memory"),
       {head + "there is not enough memory. Close other programs, then import again." + stay}},
      {"stage_text_refused_failed", StageOf(State::kRefused, "failed", "aquarium came out different: stage.tp"),
       {head + "the importer stopped with an error." + stay, log}},
      {"stage_text_refused_new_code", StageOf(State::kRefused, "a-newer-one", "x"),
       {head + "the importer stopped with an error." + stay, log}},
  };
  for (const Case& c : cases) {
    g_row = c.row;
    Result r;
    r.outcome = Outcome::kReady;
    r.restart_needed = true;
    r.stages = c.stages;
    Lines want = c.lines;
    want.insert(want.begin(), S(kReadyLine));
    want.push_back(S(kRestartLine));
    CHECK_LINES(ResultLinesFor(r, ud), want);
    CheckResultText(r, ud);
    // a stage update: no word of costumes, nothing changed, and its own button's word
    const bool made = c.stages.state == State::kOk || c.stages.state == State::kPartial;
    r.outcome = Outcome::kNotRun;
    r.restart_needed = made;
    want = c.lines;
    for (std::string& line : want) {
      if (const size_t at = line.find(stay); at != line.npos) line.replace(at, stay.size(), " Nothing was changed.");
      if (const size_t at = line.find("import again"); at != line.npos) line.replace(at, 12, "update again");
      if (Has(line, "your DOA2U disc or folder") || Has(line, "a file of your DOA2U copy is damaged")) line = kept_bad;  // it reads no disc
    }
    if (made) want.push_back(S(kRestartLine));
    CHECK_LINES(ResultLinesFor(r, ud), want);
    CheckResultText(r, ud);
  }
  g_row = "stage_text_needs_disc";  // only an update has it: its kept files are missing or damaged
  {
    Result r;
    r.outcome = Outcome::kNotRun;
    r.stages = StageOf(State::kRefused, "missing-file", "DOA2.xbe");
    r.stages->needs_disc = true;
    CHECK_LINES(ResultLinesFor(r, ud),
                Lines{head + "the DOA2U files of your last import are missing or damaged. Choose your DOA2U disc image or folder and import "
                             "again. Nothing was changed."});
  }
}

// D8 "Costumes fail": the stages are still made, and there is a line for each.
static void TestCostumeLinesBesideStages() {
  const fs::path ud = "ud";
  const auto lines = [&](Outcome o, std::string detail, StageResult stages, bool restart = false, std::string unread = {}) {
    Result r;
    r.outcome = o;
    r.detail = std::move(detail);
    r.kept_unread = std::move(unread);
    r.stages = std::move(stages);
    r.restart_needed = restart;
    if (o == Outcome::kFailed || o == Outcome::kNoWriteAccess) r.log = "ud/costumes_work/c.log";
    return ResultLinesFor(r, ud);
  };
  const StageResult ok = StageOf(State::kOk), locked = StageOf(State::kRefused, "locked", "stg.afs");
  const std::string locked_line = "The DOA2U stages could not be made: another program is using a file they need (stg.afs). Close that "
                                  "program, then import again.";
  g_row = "costumes_fail_stages_ready";
  CHECK_LINES(lines(Outcome::kFailed, "x", ok, true),
              (Lines{"The DOA2U costumes could not be made: the importer stopped with an error. Costumes you already have stay.",
                     "Log: ud/costumes_work/c.log",
                     S(kStagesReadyLine), S(kRestartLine)}));
  CHECK_LINES(lines(Outcome::kWrongDoa2u, "x", ok, true),
              (Lines{"This folder or disc is not a DOA2U copy the costumes can be built from. Costumes you already have stay.",
                     S(kStagesReadyLine), S(kRestartLine)}));
  CHECK_LINES(lines(Outcome::kGameFilesDiffer, "x", ok, true),
              (Lines{"Your DOA4 game files are not a version the DOA2U costumes are built from. Costumes you already have stay.",
                     S(kStagesReadyLine), S(kRestartLine)}));
  g_row = "costumes_fail_stages_fail";
  CHECK_LINES(lines(Outcome::kFailed, "x", locked), (Lines{"The DOA2U costumes could not be made: the importer stopped with an error. Nothing was changed.",
                                                          "Log: ud/costumes_work/c.log", locked_line}));
  CHECK_LINES(lines(Outcome::kReadError, "some where/datahdd.afs: could not be read ([Errno 13] Permission denied)", locked, true),
              (Lines{"The DOA2U files could not be read (datahdd.afs). Check the disc image or folder, then import again. Nothing was "
                     "changed.", locked_line, S(kRestartEarlierLine)}));  // an earlier import waits
  CHECK_LINES(lines(Outcome::kReadError, "", ok, true),
              (Lines{"The DOA2U files could not be read. Check the disc image or folder, then import again. Costumes you already have stay.",
                     S(kStagesReadyLine), S(kRestartLine)}));
  g_row = "costumes_no_write_beside_stages";
  CHECK_LINES(lines(Outcome::kNoWriteAccess, "ud/costumes_work/doa2u.new/a.tpr: could not be written ([Errno 13] x)", ok, true),
              (Lines{"A file the import needs cannot be written (a.tpr). Costumes you already have stay.", "Log: ud/costumes_work/c.log",
                     S(kStagesReadyLine), S(kRestartLine)}));
  CHECK_LINES(lines(Outcome::kNoWriteAccess, "ud/costumes_work: could not be written ([Errno 13] x)", ok, true),
              (Lines{"A file the import needs cannot be written. Costumes you already have stay.", "Log: ud/costumes_work/c.log",
                     S(kStagesReadyLine), S(kRestartLine)}));
  g_row = "same_reason_for_both";  // one sentence; for one of them, its own
  {
    const std::string start = "the importer could not be started: CreateProcessW failed (5)";
    const std::string running = "ud/costumes_work: another DOA2U import is running for this user data";
    StageResult no_start = StageOf(State::kFailed, "", start);
    no_start.log.clear();
    const StageResult runs = StageOf(State::kRefused, "locked", "another DOA2U import is running for this user data");
    const std::string both = "The DOA2U costumes and stages could not be made: ", one = "The DOA2U costumes could not be made: ",
                      stages = "The DOA2U stages could not be made: ", nothing = " Nothing was changed.", stay = " Costumes you already have stay.",
                      why_start = "the importer could not be started. Please import again.",
                      why_running = "another copy of the game is importing right now. Wait until it has finished, then import again.";
    CHECK_LINES(lines(Outcome::kFailed, start, no_start), Lines{both + why_start + nothing});
    CHECK_LINES(lines(Outcome::kFailed, running, runs, true), (Lines{both + why_running + nothing, S(kRestartEarlierLine)}));
    const std::string no_lock = "this file cannot be locked (No locks available), so a second import could not be kept out";
    CHECK_LINES(lines(Outcome::kFailed, "ud/costumes_work/doa2u.lock: " + no_lock, StageOf(State::kRefused, "no-lock", no_lock)),
                Lines{both + "the user data folder cannot be locked against a second import. Its drive may have "
                             "no file locks." + nothing});
    CHECK_LINES(lines(Outcome::kFailed, start, runs), (Lines{one + why_start + nothing, stages + why_running}));
    CHECK_LINES(lines(Outcome::kFailed, running, no_start), (Lines{one + why_running + nothing, stages + why_start}));
    CHECK_LINES(lines(Outcome::kFailed, running, ok, true), (Lines{one + why_running + stay, S(kStagesReadyLine), S(kRestartLine)}));
    CHECK_LINES(lines(Outcome::kNotRun, "", runs), (Lines{stages + "another copy of the game is importing right now. Wait until it has "
                                                                   "finished, then update again." + nothing}));
  }
  g_row = "costumes_no_space_beside_stages";  // the importer ran out of space: the number is known all the same
  CHECK_LINES(lines(Outcome::kNoSpace, "disk full", ok, true),
              (Lines{"Not enough free space in ud. Costumes you already have stay.",
                     "The costumes need 3072 MB. Make room, then import again.", S(kStagesReadyLine), S(kRestartLine)}));
  g_row = "costumes_unread";
  CHECK_LINES(lines(Outcome::kNotRun, "", StageOf(State::kCurrent), false, "ud/costumes/doa2u/manifest.txt"),
              (Lines{"This file could not be read: ud/costumes/doa2u/manifest.txt. So it is not known whether your DOA2U costumes are "
                     "up to date, and they stay as they are. Close the program that uses the file, then import again.",
                     S(kStagesCurrentLine)}));
  g_row = "earlier_waits_without_stages";  // the text of today, and one line more
  {
    Result r;
    r.outcome = Outcome::kCancelled;
    r.restart_needed = true;
    CHECK_LINES(ResultLinesFor(r, ud), (Lines{S(kCancelledLine), S(kRestartEarlierLine)}));
  }
}

// Every end of the costumes, with every end of the stages, with and without something of an earlier import that waits.
static void TestAllResultTexts() {
  const fs::path ud = "ud";
  std::vector<std::pair<std::string, Result>> costumes, early;
  const auto add = [](auto& list, std::string name, Outcome o, std::string detail = {}) -> Result& {
    Result r;
    r.outcome = o;
    r.detail = std::move(detail);
    list.emplace_back(std::move(name), r);
    return list.back().second;
  };
  // ends before the stages
  for (const Outcome o : {Outcome::kCancelled, Outcome::kWrongDoa2u, Outcome::kReadError, Outcome::kNoWriteAccess, Outcome::kNoSpace,
                          Outcome::kFailed, Outcome::kDownloadFailed, Outcome::kUnpackFailed, Outcome::kMissingImporter,
                          Outcome::kUnsupported, Outcome::kAsciiLimit}) {
    add(early, "early_" + S(OutcomeName(o)), o, "a detail").asset = "x.zip";
  }
  add(early, "early_space_start", Outcome::kNoSpace).bytes_needed = kStagePeakBytes;
  add(early, "early_path_too_long", Outcome::kUnpackFailed, "x").cause = doa4::doa2u_importer::FailCause::kPathTooLong;
  // ends of the costumes that the stages follow
  add(costumes, "ready", Outcome::kReady);
  {
    Result& r = add(costumes, "ready_failures", Outcome::kReady);
    r.failures.costumes = 2;
    r.old_folders = 1;
    r.old_bytes = 5;
  }
  {
    Result& r = add(costumes, "kept", Outcome::kKeptInstalled);
    r.failures.costumes = 2;
    r.new_costumes = 3;
    r.kept_costumes = 5;
    r.log = "ud/costumes_work/c.log";
  }
  for (const Outcome o : {Outcome::kWrongDoa2u, Outcome::kGameFilesDiffer, Outcome::kNoSpace, Outcome::kNoWriteAccess,
                          Outcome::kReadError, Outcome::kFailed}) {
    add(costumes, S(OutcomeName(o)), o, "a detail").log = "ud/costumes_work/c.log";
  }
  add(costumes, "failed_no_child", Outcome::kFailed, "the importer could not be started: x");
  add(costumes, "failed_running", Outcome::kFailed, "ud/costumes_work: another DOA2U import is running for this user data");
  add(costumes, "read_error", Outcome::kReadError, "a/datahdd.afs: could not be read ([Errno 13] x)");
  add(costumes, "current", Outcome::kNotRun).costumes_current = true;
  add(costumes, "unread", Outcome::kNotRun).kept_unread = "ud/costumes_work";
  add(costumes, "update", Outcome::kNotRun);

  std::vector<std::pair<std::string, StageResult>> stages;
  for (const State state : {State::kOk, State::kCurrent, State::kCancelled}) stages.emplace_back(S(StageStateName(state)), StageOf(state));
  for (const Lines& failed : {Lines{}, Lines{"aquarium"}, Lines{"frozen_peaks", "aquarium"}}) {
    for (const bool kept : {false, true}) {
      stages.emplace_back("partial", StageOf(State::kPartial));
      stages.back().second.failed = failed;
      if (kept) stages.back().second.kept = failed;
    }
  }
  for (const char* code : {"other-version", "missing-file", "game-files", "no-space", "locked", "failed", "old-importer", "new-code"}) {
    for (const char* detail : {"stg.afs", "stage_AQU.tp", "DOA2.xbe", "ChainAnchors", "sBRI_dat.bin", "",
                               "ud/stages_work/doa2u.new is in use", "03_aquarium_sea"}) {
      stages.emplace_back(S(code) + "/" + detail, StageOf(State::kRefused, code, detail));
    }
  }
  stages.emplace_back("running", StageOf(State::kRefused, "locked", "another DOA2U import is running for this user data"));
  stages.emplace_back("failed", StageOf(State::kFailed, "", "the importer ended with exit code 1: KeyError: 3"));
  stages.emplace_back("failed_no_child", StageOf(State::kFailed, "", "the importer could not be started: x"));
  stages.back().second.log.clear();
  stages.emplace_back("unread", StageOf(State::kNotRun));
  stages.back().second.kept_unread = "exe/doa2u/importer/doa2u_importer/data/expected_stages.json";

  int rows = 0;
  const auto check = [&](const std::string& name, Result r) {
    const std::string row = "text_" + name;
    g_row = row.c_str();
    const bool made = r.outcome == Outcome::kReady ||
                      (r.stages && (r.stages->state == State::kOk || r.stages->state == State::kPartial));
    for (const bool restart : {true, false}) {
      if (made && !restart) continue;  // what was made waits
      r.restart_needed = restart;
      CheckResultText(r, ud);
      ++rows;
    }
    g_row = "text_table";
  };
  for (const auto& [name, r] : early) check(name, r);
  for (const auto& [name, r] : costumes) {
    for (const auto& [stage_name, s] : stages) {
      Result both = r;
      both.stages = s;
      check(name + "+" + stage_name, both);
    }
  }
  g_row = "text_table";
  CHECK(costumes.size() == 15 && stages.size() == 77 && early.size() == 13);
  CHECK(rows > 1500);
}

// What Extras says beside the choice.
static void TestSection() {
  const auto pin = std::optional<doa4::doa2u_importer::Pin>();
  using Stages = Section::Stages;
  const Lines all = {"frozen_peaks", "new_zack_island", "aquarium"};
  const auto read = [&](const Env& e, bool damaged = false, bool custom = false) {
    return ReadSection(e.ud, e.exe, pin, {.stages_damaged = damaged, .custom_stages = custom}, {});
  };
  const auto keep_files = [](const Env& e) { WriteFile(StageWork(e) / "sources" / "sources.txt", "file DOA2.xbe 1 x\n"); };

  g_row = "section_nothing";  // nothing imported: the title says it all
  {
    Env e = MakeStageEnv(g_row);
    const Section s = read(e);
    CHECK(s.stages == Stages::kNone && !s.costumes && !s.kept_files && !s.costumes_wait && !s.stages_wait);
    CHECK(SectionNotes(s, nullptr).empty() && !UpdateOffered(s));
  }
  g_row = "section_new_stages";  // D2: costumes, and no stages yet
  {
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    Section s = read(e);
    CHECK(s.stages == Stages::kNone && s.costumes && !s.kept_files && s.reimport_note.empty());
    CHECK_LINES(SectionNotes(s, nullptr), Lines{S(kNewStagesLine)});
    CHECK(!UpdateOffered(s));
    CHECK(read(e, false, true).stages == Stages::kFine);  // a self-built game with stage folders of its own
    keep_files(e);  // they were there once
    s = read(e);
    CHECK_LINES(SectionNotes(s, nullptr), Lines{"The DOA2U stages are missing. Update them, or import again."});
    CHECK(UpdateOffered(s));
    fs::remove_all(e.ud / "costumes");  // the button is there without costumes too
    s = read(e);
    CHECK(!s.costumes && UpdateOffered(s) && SectionNotes(s, nullptr).size() == 1);
    fs::remove_all(StageWork(e));
    PutCostumes(e, e.ud / "costumes_work" / "doa2u.new");  // finished, not put in place yet
    PutMarker(e.ud / "costumes_work" / "doa2u.new", MarkerOf(e));
    s = read(e);
    CHECK(s.costumes && s.costumes_wait && !s.stages_wait);
    CHECK_LINES(SectionNotes(s, nullptr), (Lines{S(kNewStagesLine), S(kRestartEarlierLine)}));
  }
  g_row = "section_current";
  {
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    PutStages(e.ud / "stages" / "doa2u");
    keep_files(e);
    const Section s = read(e);
    CHECK(s.stages == Stages::kFine && s.kept_files && s.costumes);
    CHECK(SectionNotes(s, nullptr).empty() && !UpdateOffered(s));
    const Section damaged = read(e, true);  // the game could not use a file of it
    CHECK(damaged.stages == Stages::kNotUsable && UpdateOffered(damaged));
    CHECK_LINES(SectionNotes(damaged, nullptr),
                Lines{"A file of the DOA2U stages could not be read, or is damaged. Update them, or import again."});
    CHECK(read(e, true, true).stages == Stages::kFine);
    StageChildWrites(e);  // and a new set waits: what was damaged at the start is replaced
    CHECK(read(e, true).stages == Stages::kFine && read(e, true).stages_wait);
  }
  g_row = "section_older";
  for (const bool kept : {true, false}) {
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    PutStages(e.ud / "stages" / "doa2u", 2);
    if (kept) keep_files(e);
    const Section s = read(e);
    CHECK(s.stages == Stages::kOlder && UpdateOffered(s) == kept);
    CHECK_LINES(SectionNotes(s, nullptr),
                Lines{kept ? "There is a newer version of the DOA2U stages. Update them, or import again."
                           : "There is a newer version of the DOA2U stages. Import again to get it."});
    // an importer that cannot make them, or whose version is not known: nothing is offered
    fs::remove(BundledStagesFile(e.exe));
    CHECK(read(e).stages == Stages::kFine && !UpdateOffered(read(e)));
    WriteFile(BundledStagesFile(e.exe), "{}\n");
    CHECK(read(e).stages == Stages::kFine);
  }
  g_row = "section_incomplete";
  for (const bool kept : {true, false}) {
    Env e = MakeStageEnv(g_row);
    PutStages(e.ud / "stages" / "doa2u", 3, {"frozen_peaks", "aquarium"});
    if (kept) keep_files(e);
    const Section s = read(e);
    CHECK(s.stages == Stages::kIncomplete && UpdateOffered(s) == kept);
    CHECK_LINES(SectionNotes(s, nullptr),
                Lines{kept ? "Not all three DOA2U stages are there. Update them, or import again from a complete DOA2U copy."
                           : "Not all three DOA2U stages are there. Import again from a complete DOA2U copy to get them all."});
  }
  g_row = "section_damaged_manifest";
  {
    Env e = MakeStageEnv(g_row);
    WriteFile(e.ud / "stages" / "doa2u" / "manifest.txt", PutStages(e.ud / "stages" / "doa2u") + "nonsense\n");
    CHECK(read(e).stages == Stages::kDamaged);
    CHECK_LINES(SectionNotes(read(e), nullptr), Lines{"A file of the DOA2U stages is damaged. Import again to repair them."});
    keep_files(e);
    CHECK_LINES(SectionNotes(read(e), nullptr), Lines{"A file of the DOA2U stages is damaged. Update them, or import again."});
  }
  g_row = "section_pin";  // a release whose importer is not there yet: the pin knows
  {
    Env e = MakeReleaseEnv(g_row, false, "", true);
    PutStages(e.ud / "stages" / "doa2u");
    std::optional<doa4::doa2u_importer::Pin> newer = TestPin();
    newer->stages_version = 4;
    CHECK(ReadSection(e.ud, e.exe, newer, {}, {}).stages == Stages::kOlder);
    newer->stages_version = 3;
    CHECK(ReadSection(e.ud, e.exe, newer, {}, {}).stages == Stages::kFine);
  }
  g_row = "section_reimport";
  {
    Env e = MakeStageEnv(g_row);
    PutStages(e.ud / "stages" / "doa2u");
    MadeCostumes{.library = 4}.Write(e.ud, e.ud / "costumes" / "doa2u");
    Section s = read(e);
    CHECK_LINES(SectionNotes(s, nullptr), Lines{S(kReimportLine)});
    Result r;
    r.outcome = Outcome::kFailed;
    CHECK_LINES(SectionNotes(s, &r), Lines{S(kReimportLine)});
    r.restart_needed = true;
    CHECK(SectionNotes(s, &r).empty());
    PutCostumes(e, e.ud / "costumes_work" / "doa2u.new");  // newer ones wait: the note is about the old ones
    PutMarker(e.ud / "costumes_work" / "doa2u.new", MarkerOf(e));
    s = read(e);
    CHECK(s.reimport_note.empty() && s.costumes_wait);
    CHECK_LINES(SectionNotes(s, nullptr), Lines{S(kRestartEarlierLine)});
  }
  g_row = "section_older_costumes_no_stages";  // "Your costumes stay." beside "Import them again" would say two things
  {
    Env e = MakeStageEnv(g_row);
    MadeCostumes{.library = 4}.Write(e.ud, e.ud / "costumes" / "doa2u");
    CHECK_LINES(SectionNotes(read(e), nullptr), (Lines{S(kReimportLine), "New: three DOA2U stages. Import again to add them."}));
  }
  g_row = "section_swap_problems";  // Task 6: the stages' own beside the costumes', with a result too
  {
    Section s;
    s.swap_problem = "costumes problem.";
    s.stages_swap_problem = "stages problem.";
    s.stages = Stages::kNone;
    s.costumes = s.costumes_wait = s.stages_wait = true;
    CHECK_LINES(SectionNotes(s, nullptr), (Lines{"costumes problem.", "stages problem.", S(kNewStagesLine)}));  // it says why it waits
    const Result r;
    CHECK_LINES(SectionNotes(s, &r), (Lines{"costumes problem.", "stages problem."}));
    // a problem says why its own kind waits, and nothing of the other
    s.stages = Stages::kFine;
    s.stages_swap_problem.clear();
    CHECK_LINES(SectionNotes(s, nullptr), (Lines{"costumes problem.", S(kRestartEarlierLine)}));
    s.stages_wait = false;
    CHECK_LINES(SectionNotes(s, nullptr), Lines{"costumes problem."});
    s.swap_problem.clear();
    s.stages_swap_problem = "stages problem.";
    CHECK_LINES(SectionNotes(s, nullptr), (Lines{"stages problem.", S(kRestartEarlierLine)}));
    s.costumes_wait = false;
    s.stages_wait = true;
    CHECK_LINES(SectionNotes(s, nullptr), Lines{"stages problem."});
    s.kept_files = true;
    for (const Stages damaged : {Stages::kDamaged, Stages::kNotUsable}) {  // one line about the damage, and the button stays
      s.stages = damaged;
      CHECK_LINES(SectionNotes(s, nullptr), Lines{"stages problem."});
      CHECK(UpdateOffered(s));
    }
    s.stages = Stages::kOlder;  // that is another matter
    CHECK(SectionNotes(s, nullptr).size() == 2);
  }
}

// What Extras says after real runs: the text of a result, then Back, then the next start.
static void TestSectionAfterRuns() {
  const auto pin = std::optional<doa4::doa2u_importer::Pin>();
  using Stages = Section::Stages;
  const auto read = [&](const Env& e, const Flow& flow, const AtStart& start = {}) { return ReadSection(e.ud, e.exe, pin, start, flow.answered()); };
  const auto notes = [&](const Env& e, const Flow& flow, const AtStart& start = {}) {
    return SectionNotes(read(e, flow, start), flow.result() ? &*flow.result() : nullptr);
  };
  const auto keep_files = [](const Env& e) { WriteFile(StageWork(e) / "sources" / "sources.txt", "file DOA2.xbe 1 x\n"); };
  const auto refuse = [](Fake& f, const char* line) {
    f.stage_chunks = {std::string("@refused ") + line + "\n@result failed -\n"};
    f.stage_exit = 1;
    f.stage_writes = nullptr;
  };
  const std::string older_import = "There is a newer version of the DOA2U stages. Import again to get it.",
                    older_update = "There is a newer version of the DOA2U stages. Update them, or import again.";

  // The update finds the kept files missing or damaged: it is not offered again before a run has made the stages.
  for (const char* line : {"missing-file sources.txt", "missing-file DOA2.xbe", "game-files datahdd.afs"}) {
    g_row = "after_needs_disc";
    Env e = MakeStageEnv(g_row);
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    PutStages(e.ud / "stages" / "doa2u", 2);
    keep_files(e);
    Fake f;
    refuse(f, line);
    Flow flow(f.Make());
    CHECK_LINES(notes(e, flow), Lines{older_update});
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe));
    CHECK_LINES(flow.ResultLines(), Lines{"The DOA2U stages could not be made: the DOA2U files of your last import are missing or damaged. "
                                          "Choose your DOA2U disc image or folder and import again. Nothing was changed."});
    CHECK(notes(e, flow).empty());
    flow.Back();
    CHECK_LINES(notes(e, flow), Lines{older_import});
    CHECK(!UpdateOffered(read(e, flow)) && read(e, flow).kept_files);
    // an import whose stages fail, then one that makes two of them: still not
    flow.SetSource(e.src);
    refuse(f, "locked stg.afs");
    CHECK(flow.Start(e.game, e.ud, e.exe) && StateIs(flow, State::kRefused));
    flow.Back();
    CHECK_LINES(notes(e, flow), Lines{older_import});
    f.stage_exit = 0;
    f.stage_job = std::make_shared<JobState>();  // a job writes at the first call of its state
    f.stage_chunks = {"@result partial " + doa4::Utf8Generic(e.root / "s.json") + "\n"};
    f.stage_writes = [&] {
      PutStages(StageWork(e) / "doa2u.new", 3, {"frozen_peaks", "new_zack_island"});
      PutMarker(StageWork(e) / "doa2u.new", StageWork(e) / "doa2u.ready");
    };
    CHECK(flow.Start(e.game, e.ud, e.exe) && StateIs(flow, State::kPartial));
    flow.Back();
    CHECK(!UpdateOffered(read(e, flow)));
    CHECK_LINES(notes(e, flow), (Lines{"Not all three DOA2U stages are there. Import again from a complete DOA2U copy to get them all.",
                                       S(kRestartEarlierLine)}));
    f.stage_job = std::make_shared<JobState>();
    f.stage_chunks = Fake().stage_chunks;  // and one that makes them all
    f.stage_writes = [&] { StageChildWrites(e); };
    CHECK(flow.Start(e.game, e.ud, e.exe) && StateIs(flow, State::kOk));
    CHECK(!flow.answered().needs_disc && flow.answered().stages && read(e, flow).stages == Stages::kFine);
    // the next start, without that import: offered once more, and nothing is promised
    fs::remove_all(StageWork(e));
    keep_files(e);
    Flow next(f.Make());
    CHECK_LINES(notes(e, next), Lines{older_update});
    CHECK(UpdateOffered(read(e, next)));
  }
  g_row = "after_incomplete_copy";  // its files are the kept ones: the update fails the same way, another copy is what helps
  {
    Env e = MakeStageEnv(g_row);
    Fake f;
    f.stage_chunks = {"@result partial " + doa4::Utf8Generic(e.root / "s.json") + "\n"};
    f.stage_writes = [&] {
      PutStages(StageWork(e) / "doa2u.new", 3, {"frozen_peaks", "new_zack_island"});
      PutMarker(StageWork(e) / "doa2u.new", StageWork(e) / "doa2u.ready");
      keep_files(e);
    };
    {
      Flow flow(f.Make());
      flow.SetSource(e.src);
      CHECK(flow.Start(e.game, e.ud, e.exe) && StateIs(flow, State::kPartial));
    }
    CHECK(CompleteSwapAtStartFor(kStageSwap, e.ud, nullptr, {}).empty() && fs::exists(e.ud / "stages" / "doa2u" / "manifest.txt"));
    Flow flow(f.Make());
    const Lines want = {"Not all three DOA2U stages are there. Update them, or import again from a complete DOA2U copy."};
    CHECK_LINES(notes(e, flow), want);
    CHECK(UpdateOffered(read(e, flow)));
    f.stage_job = std::make_shared<JobState>();
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe) && StateIs(flow, State::kPartial));
    flow.Back();
    CHECK_LINES(notes(e, flow), (Lines{want[0], S(kRestartEarlierLine)}));  // the way out is named after each of them
  }
  g_row = "after_found_current";  // a stage file was only in use at the start
  {
    Env e = MakeStageEnv(g_row);
    PutStages(e.ud / "stages" / "doa2u");
    keep_files(e);
    Fake f;
    Flow flow(f.Make());
    const AtStart start{.stages_swap_problem = "stages problem.", .stages_damaged = true};
    CHECK_LINES(notes(e, flow, start), Lines{"stages problem."});
    CHECK(read(e, flow, start).stages == Stages::kNotUsable);
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe) && StateIs(flow, State::kCurrent));
    CHECK(notes(e, flow, start).empty());
    flow.Back();
    CHECK(notes(e, flow, start).empty() && !UpdateOffered(read(e, flow, start)));
  }
  g_row = "after_damaged_set";  // the swap put a damaged set in place; one line says so, until the stages are made
  for (const bool partial : {false, true}) {
    Env e = MakeStageEnv(g_row);
    StageChildWrites(e);
    WriteFile(StageWork(e) / "doa2u.new" / "aquarium.motion.bin", "bad");
    keep_files(e);
    const AtStart start{.stages_swap_problem = CompleteSwapAtStartFor(kStageSwap, e.ud, nullptr, {}), .stages_damaged = true};
    CHECK(Has(start.stages_swap_problem, "but a file is damaged"));
    Fake f;
    refuse(f, "locked stg.afs");
    Flow flow(f.Make());
    CHECK_LINES(notes(e, flow, start), Lines{start.stages_swap_problem});
    CHECK(UpdateOffered(read(e, flow, start)));
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe) && StateIs(flow, State::kRefused));
    CHECK_LINES(notes(e, flow, start), Lines{start.stages_swap_problem});  // it still holds
    flow.Back();
    CHECK_LINES(notes(e, flow, start), Lines{start.stages_swap_problem});
    f.stage_exit = 0;
    f.stage_job = std::make_shared<JobState>();
    f.stage_chunks = Fake().stage_chunks;
    f.stage_writes = [&] { StageChildWrites(e); };
    if (partial) f.stage_chunks = {"@result partial " + doa4::Utf8Generic(e.root / "s.json") + "\n"};
    CHECK(flow.StartStageUpdate(e.game, e.ud, e.exe) && StateIs(flow, partial ? State::kPartial : State::kOk));
    CHECK(notes(e, flow, start).empty());
  }
  g_row = "after_costumes";  // the costumes' own problem: only costumes that are made or current answer it
  {
    Env e = MakeStageEnv(g_row);
    const AtStart start{.swap_problem = "costumes problem."};
    Fake f;
    f.exit = 1;
    f.chunks = {"@refused other x: y\n@result failed -\n"};
    f.stage_writes = [&] { StageChildWrites(e); };
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe) && StateIs(flow, State::kOk));
    CHECK(!flow.answered().costumes);
    CHECK_LINES(notes(e, flow, start), Lines{"costumes problem."});
    flow.Back();
    CHECK_LINES(notes(e, flow, start), (Lines{"costumes problem.", S(kRestartEarlierLine)}));  // the stages wait
    PutCostumes(e, e.ud / "costumes" / "doa2u");
    CHECK(flow.Start(e.game, e.ud, e.exe) && flow.result() && flow.result()->costumes_current);
    CHECK(notes(e, flow, start).empty());
    Flow made(f.Make());
    fs::remove_all(e.ud / "costumes");
    f.exit = 0;
    f.chunks = {"@phase ready\n@result ready r.json\n"};
    made.SetSource(e.src);
    CHECK_LINES(notes(e, made, start), (Lines{"costumes problem.", S(kRestartEarlierLine)}));
    CHECK(made.Start(e.game, e.ud, e.exe) && made.result() && made.result()->outcome == Outcome::kReady);
    CHECK(notes(e, made, start).empty());
  }
}

static void TestSelectiveParts() {
  using State = StageResult::State;
  g_row = "selective_none_refused";
  {
    Env e = MakeStageEnv(g_row);
    Fake f;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(!flow.Start(e.game, e.ud, e.exe, /*want_costumes=*/false, /*want_stages=*/false));
    CHECK(flow.stage() == Stage::kChoose && !flow.refusal().empty());
  }
  g_row = "selective_costumes_only";
  {
    Env e = MakeStageEnv(g_row);
    Fake f;
    f.free = kImportPeakBytes;  // exact costume peak: stages peak is NOT required
    f.chunks = {"@phase ready\n@result ready r.json\n"};
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe, /*want_costumes=*/true, /*want_stages=*/false));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
    CHECK(!flow.result()->stages.has_value());
    CHECK(f.requests.size() == 1 && f.stage_requests.empty());
    CHECK(f.pending_calls == (std::vector<bool>{true, false}));
    CHECK_LINES(flow.ResultLines(), (Lines{S(kReadyLine), S(kRestartLine)}));
  }
  g_row = "selective_stages_only";
  {
    Env e = MakeStageEnv(g_row);
    Fake f;
    f.free = kStagePeakBytes;  // far below kImportPeakBytes (3 GiB): costumes peak is NOT required
    f.stage_writes = [&] { StageChildWrites(e); };
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe, /*want_costumes=*/false, /*want_stages=*/true));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNotRun && !flow.result()->costumes_current);
    CHECK(flow.result()->stages_only_import);
    CHECK(flow.result()->stages && flow.result()->stages->state == State::kOk);
    CHECK(f.requests.empty() && f.stage_requests.size() == 1);
    CHECK(f.pending_calls == (std::vector<bool>{true, false}));
    CHECK_LINES(flow.ResultLines(), (Lines{S(kStagesReadyLine), S(kRestartLine)}));
  }
  g_row = "selective_stages_only_refusal_says_import_again";
  {
    Env e = MakeStageEnv(g_row);
    Fake f;
    f.free = kStagePeakBytes;
    f.stage_exit = 1;
    f.stage_chunks = {"@refused locked stg.afs\n@result failed -\n"};
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe, /*want_costumes=*/false, /*want_stages=*/true));
    CHECK(flow.result() && flow.result()->stages && flow.result()->stages->state == State::kRefused);
    CHECK(AnyHas(flow.ResultLines(), "import again"));
    CHECK(!AnyHas(flow.ResultLines(), "update again"));
  }
  g_row = "selective_stages_only_current";
  {
    Env e = MakeStageEnv(g_row);
    PutStages(e.ud / "stages" / "doa2u");
    Fake f;
    f.free = 0;  // nothing due -> no space needed
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe, /*want_costumes=*/false, /*want_stages=*/true));
    CHECK(flow.result() && flow.result()->stages && flow.result()->stages->state == State::kCurrent);
    CHECK(f.requests.empty() && f.stage_requests.empty());
    CHECK_LINES(flow.ResultLines(), Lines{S(kStagesCurrentLine)});
  }
}

int main() {
  TestTexts();
  TestDecideStartup();
  TestFormatMB();
  TestOutcomeForRefusal();
  TestChildLines();
  TestJudgeChild();
  TestResultLines();
  TestProgressText();
  TestEta();
  TestLibraryVersion();
  TestEtaFlow();
  TestBuildRequest();
  TestReadyFromFolder();
  TestTailsLogPath();
  TestCrLf();
  TestTornLastLine();
  TestRefusals();
  TestBusyRefusal();
  TestCancelKillsOnce();
  TestCancelBeforeWorker();
  TestStartFailures();
  TestIsoRunsDiscFirst();
  TestDiscFolderByOutcome();
  TestStartChecks();
  TestQueueUntilSwap();
  TestNoDestructorCancel();
  TestShutdown();
  TestOldBytes();
  TestProgressPosts();
  TestExtractCancel();
  TestQueuedEdges();
  TestBackOffered();
  TestReadyMarker();
  TestReadFailures();
  TestVersionsOfNextImport();
  TestCostumesCurrent();
  TestStagesCurrent();
  TestFailedText();
  TestFailedCostumes();
  TestFinishedLibraryKept();
  TestDownloadAgreement();
  TestReimportNotePin();
  TestReimportNoteConversion();
  TestDownloadProgressTexts();
  TestDownloadFlow();
  TestDownloadSpace();
  TestStageParts();
  TestStagesAfterCostumes();
  TestStageOutcomes();
  TestNothingDue();
  TestStageCancel();
  TestStageUpdate();
  TestUnreadIsKept();
  TestImportForUpscaling();
  TestUnreadHidesNothing();
  TestUnreadForGood();
  TestUnreadReport();
  TestReadyMarkerIsOurs();
  TestUnreadMarkerStays();
  TestStopUpscaler();
  TestUpscaledPictures();
  TestOldImporter();
  TestRestartForEarlier();
  TestDamagedManifest();
  TestCancelWhileChecking();
  TestStageLines();
  TestCostumeLinesBesideStages();
  TestAllResultTexts();
  TestSection();
  TestSectionAfterRuns();
  TestSelectiveParts();
  std::error_code ec;
  fs::remove_all(TempRoot(), ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
