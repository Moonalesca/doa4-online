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
#include <mutex>
#include <stdexcept>
#include <thread>

#include "../../src/doa4_doa2u_import_runner.h"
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
// <root>/exe with python.exe in place (or not).
static fs::path MakeExe(const fs::path& root, bool with_python = true) {
  const fs::path exe = root / "exe";
  fs::create_directories(exe / "doa2u" / "importer");
  if (with_python) WriteFile(exe / "doa2u" / "engine" / "_internal" / "python" / "python.exe", "MZ");
  return exe;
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
  fs::path marker;  // OP-SDD39 (A I-1): non-empty: the first running() call writes it, as importer.py's write_ready
  Clock::time_point safety = Clock::now() + std::chrono::seconds(4);
  ~FakeJob() override { st->destroyed = true; }
  bool running() const override {
    if (++st->running_calls == 1 && !marker.empty()) WriteFile(marker, "0123456789abcdef0123456789abcdef01234567\n");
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
  std::vector<JobRequest> requests;
  std::vector<std::string> order;  // "extract", "start"
  // the job
  std::vector<std::string> chunks;
  int exit = 0;
  bool until_kill = false;
  int kills_needed = 1;
  std::string log_suffix;  // the job creates <stem><suffix>.log instead of the requested name
  fs::path marker;         // the job writes it at its first running() call (FakeJob::marker)
  bool start_throw = false, start_null = false;
  std::shared_ptr<JobState> job = std::make_shared<JobState>();
  // the disc
  int extracts = 0;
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

  ~Fake() {
    job->release = true;
    if (thread.joinable()) thread.join();
  }

  Effects Make() {
    Effects e;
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
      return free ? *free : uint64_t(1) << 40;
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
  e.ud = e.root / "ud";
  fs::create_directories(e.ud);
  e.game = e.root / "game";
  fs::create_directories(e.game);
  e.src = e.root / "doa2u src";
  fs::create_directories(e.src);
  return e;
}

static fs::path LogOf(const Env& e) { return e.ud / "costumes_work" / "doa2u-import-20261128-150000.log"; }

// ---- Pure parts ----------------------------------------------------------------------------------------------------------
// constraints.md "Exact player texts", copied here as literals (the rows below compare against the constants).
static void TestTexts() {
  g_row = "texts";
  CHECK(kSectionTitle == "DOA2U costumes (optional): needs your own copy of Dead or Alive 2 Ultimate");
  CHECK(kReadyLine == "The DOA2U costumes are ready. They are put in place when the game next starts.");
  CHECK(kRestartLine == "Restart the game to use them.");
  CHECK(kCancelledLine == "Import cancelled. Nothing was changed.");
  CHECK(kWrongDoa2uLine ==
        "This folder or disc is not a DOA2U copy the costumes can be built from. Nothing was changed.");
  CHECK(kGameFilesDifferLine ==
        "Your DOA4 game files are not a version the DOA2U costumes are built from. Nothing was changed.");
  CHECK(kMissingImporterLine ==
        "The DOA2U importer files are missing from this DOA4 folder. Download the full release again.");
  CHECK(kUnsupportedLine == "The DOA2U import runs on Windows only for now.");
  CHECK(kReimportLine == "These costumes were built by an older importer. Import them again to get the newest ones.");
  CHECK(kBusyText == "Wait for the DOA2U import to finish first.");
  CHECK(kAsciiLimitLine == "The DOA2U import cannot use a folder whose name has letters outside English yet.");
  CHECK(kOfferAgainButton == "Import the DOA2U costumes again");
  CHECK(kOfferSkipButton == "Start without DOA2U costumes");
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
                    Outcome::kMissingImporter, Outcome::kUnsupported, Outcome::kAsciiLimit, Outcome::kFailed}) {
    CHECK(OutcomeName(o).size() > 1 && OutcomeName(o)[0] == 'k' && OutcomeName(o) != "kUnknown");
  }
  CHECK(OutcomeName(Outcome::kGameFilesDiffer) == "kGameFilesDiffer");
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
  CHECK(PythonExe(exe) == exe / "doa2u" / "engine" / "_internal" / "python" / "python.exe");
  CHECK(r.exe == PythonExe(exe));
  CHECK(r.cwd == exe / "doa2u" / "importer");
  CHECK(r.log == log);
  const std::vector<std::wstring> want = {L"-X", L"utf8", L"-E", L"-s", L"-B", L"-m", L"doa2u_importer", L"import",
                                          L"--user-data", ud.wstring(), L"--engine", (exe / "doa2u" / "engine").wstring(),
                                          L"--game", game.wstring(), L"--doa2u", src.wstring(), L"--from-game",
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
  CHECK_LINES(flow.ResultLines(), (Lines{S(kReadyLine), S(kRestartLine)}));
  CHECK(!flow.can_retry());
  CHECK(!flow.busy());
  CHECK(flow.refusal().empty());
  // the last @progress is what the flow shows
  CHECK(flow.progress().done == 10 && flow.progress().total == 10);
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
              (Lines{"The DOA2U import failed (the importer ended without a result). Nothing was changed.",
                     "Log: " + doa4::Utf8(got)}));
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
              (Lines{"The DOA2U import failed (the importer ended with exit code 1: KeyError: 'x'). Nothing was "
                     "changed.",
                     "Log: " + doa4::Utf8(LogOf(e))}));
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
                Lines{"The DOA2U import failed (the importer could not be started: CreateProcessW failed (2)). "
                      "Nothing was changed."});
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
  CHECK(f.order == (std::vector<std::string>{"extract", "start"}));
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
    f.free = kImportPeakBytes - 1;
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.src);
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK(flow.result() && flow.result()->bytes_needed == kImportPeakBytes);
    CHECK(flow.result() && flow.result()->bytes_free == kImportPeakBytes - 1);
    CHECK_LINES(flow.ResultLines(),
                Lines{"Needs 3072 MB free in " + doa4::Utf8(e.ud) + "; 3072 MB free. Nothing was changed."});
    CHECK(f.pending_calls.empty() && f.run_asyncs == 0);
    // exactly the peak is enough
    f.free = kImportPeakBytes;
    flow.Back();
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
  }
  g_row = "flow_no_space_iso";
  {
    Env e = MakeEnv("space_iso");
    WriteFile(e.root / "d.iso", "x");
    Fake f;
    f.free = kImportPeakBytes;  // enough for a folder, not for an image
    f.chunks = kReadyChunks;
    Flow flow(f.Make());
    flow.SetSource(e.root / "d.iso");
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK(flow.result() && flow.result()->bytes_needed == kImportPeakBytes + kDiscExtractBytes);
    CHECK(f.extracts == 0);
    f.free = kImportPeakBytes + kDiscExtractBytes;
    flow.Back();
    CHECK(flow.Start(e.game, e.ud, e.exe));
    CHECK(flow.result() && flow.result()->outcome == Outcome::kReady);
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
              (Lines{S(kReadyLine), S(kRestartLine),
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
  CHECK(flow.progress().step == Progress::Step::kImporter && flow.progress().phase == "ready");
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
    f.free = kImportPeakBytes - 1;  // the X2 import (OP6) used the space meanwhile
    f.swap = true;
    flow.Tick();
    CHECK(f.run_asyncs == 0 && f.requests.empty());
    CHECK(flow.result() && flow.result()->outcome == Outcome::kNoSpace);
    CHECK_LINES(flow.ResultLines(),
                Lines{"Needs 3072 MB free in " + doa4::Utf8(e.ud) + "; 3072 MB free. Nothing was changed."});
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
  std::error_code ec;
  fs::remove_all(TempRoot(), ec);
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
