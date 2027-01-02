// The DOA2U one-pick import's screen logic. See doa4_doa2u_import_flow.h.

#include "doa4_doa2u_import_flow.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <charconv>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <ctime>
#include <exception>
#include <iterator>
#include <mutex>
#include <set>
#include <sstream>
#include <system_error>
#include <thread>

#include "doa4_doa2u_import_runner.h"
#include "doa4_doa2u_import_swap.h"
#include "doa4_doa2u_stage_library.h"
#include "doa4_gamefiles.h"  // Sha1Hex
#include "doa4_utf8.h"

namespace doa4::doa2u_import {

namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;

// What a posted callback checks before it touches the Flow: ~Flow clears `flow` (UI thread) and drops the owner.
struct Token {
  Flow* flow = nullptr;
};

// What the worker holds instead of the Flow. Everything above `cancel` is fixed before run_async.
struct Run {
  std::function<void(std::function<void()>)> post;
  StartJobFn start_job;
  ExtractFn extract_disc;
  GetImporterFn get_importer;
  std::function<bool(const std::function<bool()>&)> stop_upscaler;
  bool download = false;    // Start's Decide said kDownload (P15: the worker never reads the folder again)
  doa2u_importer::Pin pin;  // download only: the release pin
  int poll_ms = 250;
  fs::path exe_folder, user_data, game_root, source, log, stage_log;
  bool image = false;
  bool update = false;                             // a stage update: no costumes, no source
  bool want_costumes = true, want_stages = true;   // what this run was asked to import
  bool costumes = false, stages = false;           // due by FindDue
  bool for_upscaling = false;            // stages without what the upscaling needs are due too
  std::string costumes_unread, stages_unread;
  std::weak_ptr<Token> token;

  std::atomic<bool> cancel{false};
  std::mutex m;
  std::condition_variable cv;
  bool finished = false;     // under m: the worker has posted its result and touches nothing more
  bool abandoned = false;    // under m: Shutdown gave up waiting; the worker calls post no more (the app may be gone)
  std::shared_ptr<Job> job;  // under m: the running child (Shutdown kills it)
  // Every site that takes m: FlowBridge::Post (the post enqueue), Work (finished), Body (job set and reset) on the
  // worker, and Shutdown on the UI thread, which releases m while it waits on cv. None waits for the UI thread to run
  // anything while holding m: post only queues (on Win32 CallInUIThread retries PostMessage while the queue is full, a
  // wait for room in the queue, not for the UI thread).
  // Residual: Shutdown's own wait to take m sits outside its bound; it waits only while a post holds m, which is long
  // only when the UI message queue is full.
};

namespace {

constexpr size_t kPlainMax = 300;
constexpr std::chrono::milliseconds kShutdownKillEvery{20};

std::string ExitText(int code) {
  const unsigned u = unsigned(code);
  if (u <= 255) return std::to_string(u);
  char buf[16];
  std::snprintf(buf, sizeof buf, "0x%08X", u);
  return buf;
}

std::string LocalStampNow() {
  const std::time_t now = std::time(nullptr);
  std::tm tm{};
#if defined(_WIN32)
  localtime_s(&tm, &now);
#else
  localtime_r(&now, &tm);
#endif
  char buf[32];
  std::strftime(buf, sizeof buf, "%Y%m%d-%H%M%S", &tm);
  return buf;
}

// At most `max` bytes, never cutting a UTF-8 sequence.
std::string Clip(std::string_view text, size_t max) {
  if (text.size() <= max) return std::string(text);
  size_t n = max;
  while (n > 0 && (static_cast<unsigned char>(text[n]) & 0xC0) == 0x80) --n;
  return std::string(text.substr(0, n));
}

// Without `stages` the run ended before them.
bool RemovesDisc(const Result& r) {
  const Outcome o = r.outcome;
  return (o == Outcome::kReady || o == Outcome::kWrongDoa2u || o == Outcome::kGameFilesDiffer || o == Outcome::kNotRun) &&
         r.kept_unread.empty() && (!r.stages || StageSettled(*r.stages));
}

bool Waits(const StageResult& s) { return s.state == StageResult::State::kOk || s.state == StageResult::State::kPartial; }

// No part of the result asks for another try.
bool EndedWell(const Result& r) {
  using State = StageResult::State;
  return (r.outcome == Outcome::kReady || r.outcome == Outcome::kNotRun) && r.kept_unread.empty() &&
         (!r.stages || r.stages->state == State::kOk || r.stages->state == State::kCurrent);
}

// What the refusals of `stages` call DOA4's file and the entries it is asked for (convert.py); any other name is one of DOA2U's.
bool IsDoa4File(std::string_view name) { return name == "stg.afs" || name == "stage_AQU.tp" || name == "sBRI_dat.bin"; }

// " (a, b)" when the detail of a refusal is file names, else "": it may also be a sentence, or a name of the importer's own.
std::string FilesText(std::string_view detail) {
  constexpr std::string_view kInUse = " is in use";
  std::string names(detail);
  if (detail.ends_with(kInUse)) {
    names = Utf8(PathFromUtf8(std::string(detail.substr(0, detail.size() - kInUse.size()))).filename());
  }
  for (size_t at = 0; at <= names.size();) {
    const size_t end = std::min(names.find(", ", at), names.size());
    const std::string_view name = std::string_view(names).substr(at, end - at);
    if (name.find('.') == name.npos || name.find(' ') != name.npos) return {};
    at = end + 2;
  }
  return " (" + names + ")";
}

// Of a stage update: the DOA2U files that an earlier import kept are missing or damaged, so it cannot succeed without the disc.
bool KeptFilesBad(const StageResult& s) {
  if (s.state != StageResult::State::kRefused || IsDoa4File(s.detail)) return false;
  return s.code == "missing-file" || (s.code == "game-files" && !FilesText(s.detail).empty());
}

constexpr double kCostumeShare = 0.95;  // of the bar, when stages follow

constexpr std::string_view kForUpscaling = "the stages are made again: the upscaling needs the DOA2U files or another try at a stage";

bool SameProgress(const Progress& a, const Progress& b) {
  return a.step == b.step && a.phase == b.phase && a.done == b.done && a.total == b.total &&
         a.disc_done == b.disc_done && a.disc_total == b.disc_total && a.get_done == b.get_done &&
         a.get_total == b.get_total;
}

Result Make(Outcome o, std::string detail = {}) {
  Result r;
  r.outcome = o;
  r.detail = std::move(detail);
  return r;
}

// The folders <ud>/costumes_old/doa2u* and the bytes of every file under them.
void SumOld(const fs::path& user_data, Result& r) {
  std::error_code ec;
  const fs::path old = user_data / "costumes_old";
  for (fs::directory_iterator it(old, ec), end; !ec && it != end; it.increment(ec)) {
    const std::string name = Utf8(it->path().filename());
    std::error_code ec2;
    if (name.rfind("doa2u", 0) != 0 || !it->is_directory(ec2)) continue;
    ++r.old_folders;
    for (fs::recursive_directory_iterator f(it->path(), ec2), fend; !ec2 && f != fend; f.increment(ec2)) {
      std::error_code ec3;
      if (f->is_regular_file(ec3)) {
        const uint64_t size = f->file_size(ec3);
        if (!ec3) r.old_bytes += size;
      }
    }
  }
}

// The ready marker M = <ud>/<costumes or stages>_work/doa2u.ready (swap.h) as one Seen: whether it is there and can be read, its
// bytes and its write time.
struct Seen {
  LibraryState state = LibraryState::kDamaged;  // as FileText's
  std::string bytes;
  fs::file_time_type time = {};
  bool operator==(const Seen&) const = default;
};
fs::path ReadyMarker(const SwapGame& game, const fs::path& user_data) {
  return user_data / (std::string(game.root) + "_work") / (std::string(game.id) + ".ready");
}
Seen SeeMarker(const fs::path& m) {
  FileText text = ReadNow(m);
  if (text.state != LibraryState::kWhole) return {text.state};
  std::error_code ec;
  const fs::file_time_type time = fs::last_write_time(m, ec);
  if (ec) return {LibraryState::kUnread};
  return {text.state, std::move(text.bytes), time};
}

// StagesCurrent's answer with ReadyToUpscale's.
Current With(Current stages, Current ready) {
  if (stages.due() || ready.due()) return {};
  return stages ? std::move(ready) : std::move(stages);
}

// ChildJob behind Job.
struct ChildJobAdapter : Job {
  std::unique_ptr<ChildJob> child;
  bool running() const override { return child->running(); }
  int exit_code() const override { return child->exit_code(); }
  void Kill() override { child->Kill(); }
  fs::path log_path() const override { return child->log_path(); }
  bool gone() const override {
    const int processes = child->active_processes();  // -1: it cannot be read
    return processes < 0 ? !child->running() : processes == 0;
  }
};

}  // namespace

std::unique_ptr<Job> StartChildJob(const JobRequest& request, std::string* error) {
  std::unique_ptr<ChildJob> child =
      ChildJob::Start(request.exe, request.args, request.cwd, request.log, error, /*reject_cfg=*/true, request.low_priority);
  if (!child) return nullptr;
  auto job = std::make_unique<ChildJobAdapter>();
  job->child = std::move(child);
  return job;
}

// The only door from the worker into a Flow: a callback posted to the UI thread that checks the guard token and that its
// Run is still the Flow's current one.
struct FlowBridge {
  static void Post(const std::shared_ptr<Run>& run, std::function<void(Flow&, const Run*)> fn) {
    if (!run->post) return;
    std::lock_guard<std::mutex> lock(run->m);
    if (run->abandoned) return;  // Shutdown returned false: the post effect may point into a destroyed app
    run->post([weak = run->token, keep = run, fn = std::move(fn)] {
      const std::shared_ptr<Token> token = weak.lock();
      if (!token || !token->flow) return;  // the Flow is gone
      fn(*token->flow, keep.get());
    });
  }
  static void PostProgress(const std::shared_ptr<Run>& run, const Progress& p) {
    Post(run, [p](Flow& flow, const Run* r) { flow.OnProgress(r, p); });
  }
  static void PostLog(const std::shared_ptr<Run>& run, std::string line) {
    Post(run, [line = std::move(line)](Flow& flow, const Run* r) {
      if (flow.run_.get() == r) flow.Log(line);
    });
  }

  // The function given to run_async.
  static void Work(const std::shared_ptr<Run>& run) {
    Result r = Body(run);
    r.restart_needed = r.outcome == Outcome::kReady || (r.stages && Waits(*r.stages)) ||
                       FindInUse(kSwapGame, run->user_data).waits || FindInUse(kStageSwap, run->user_data).waits;
    if (!run->update && RemovesDisc(r)) {
      std::error_code ec;
      const fs::path disc = DiscFolder(run->user_data);
      fs::remove_all(disc, ec);
      if (ec) PostLog(run, "could not remove " + Utf8(disc) + ": " + ec.message());
    }
    if (r.outcome == Outcome::kReady) SumOld(run->user_data, r);
    Post(run, [r](Flow& flow, const Run* x) { flow.OnResult(x, r); });
    {
      std::lock_guard<std::mutex> lock(run->m);
      run->finished = true;
    }
    run->cv.notify_all();
  }

  static Result Body(const std::shared_ptr<Run>& run) {
    Run& R = *run;
    Current costumes, stages;
    if (R.want_costumes && !R.costumes) costumes = CheckFiles(run, kSwapGame, R.costumes_unread);
    if (R.want_stages && !R.stages) stages = CheckFiles(run, kStageSwap, R.stages_unread);
    if (R.want_stages && R.for_upscaling && !stages.due() && !R.cancel.load()) {
      const bool known = stages;
      stages = With(std::move(stages), ReadyToUpscale(R.user_data, true, [&R] { return R.cancel.load(); }));
      if (stages.due() && !R.cancel.load()) PostLog(run, std::string(kForUpscaling));
      if (known && !stages.unread.empty()) PostKept(run, kStageSwap, stages.unread);
    }
    const bool make_costumes = R.want_costumes && costumes.due(), make_stages = R.want_stages && stages.due();
    if (R.cancel.load()) return Make(Outcome::kCancelled);
    if ((make_costumes || make_stages) && R.stop_upscaler && !R.stop_upscaler([&R] { return R.cancel.load(); })) {
      return R.cancel.load() ? Make(Outcome::kCancelled) : Make(Outcome::kFailed, std::string(kStillUpscaling));
    }
    if (R.download && (make_costumes || make_stages)) {
      if (std::optional<Result> stop = Download(run)) return std::move(*stop);
    }
    const bool old_importer = make_stages && FileThere(BundledStagesFile(R.exe_folder)) == LibraryState::kDamaged;
    const bool run_stages = make_stages && !old_importer;
    fs::path doa2u;  // empty: a stage update
    if (make_costumes || run_stages) {
      if (std::optional<Result> stop = FindDoa2u(run, doa2u)) return std::move(*stop);
    }
    Result r = make_costumes ? Costumes(run, doa2u, run_stages ? kCostumeShare : 1.0) : Make(Outcome::kNotRun);
    r.costumes_current = R.want_costumes && costumes.current;
    r.kept_unread = R.want_costumes ? costumes.unread : std::string();
    r.stages_only_import = !R.update && !R.want_costumes && R.want_stages;
    if (r.outcome == Outcome::kCancelled) return r;
    if (R.want_stages) {
      using State = StageResult::State;
      if (run_stages) {
        r.stages = Stages(run, doa2u, make_costumes ? kCostumeShare : 0.0);
      } else if (old_importer) {
        r.stages = StageResult{.state = State::kRefused, .code = "old-importer", .detail = Utf8(BundledStagesFile({}).filename())};
      } else {
        r.stages = StageResult{.state = stages.current ? State::kCurrent : State::kNotRun, .kept_unread = stages.unread};
      }
    }
    return r;
  }

  // Reads every file of a library or set that is not due by FindDue: due after all when one of them is damaged. `unread`: what
  // FindDue could not read. A cancel ends the reading; the caller asks for it.
  static Current CheckFiles(const std::shared_ptr<Run>& run, const SwapGame& game, std::string unread) {
    Progress p;
    p.step = Progress::Step::kVerify;
    PostProgress(run, p);
    const fs::path folder = FindInUse(game, run->user_data).folder;
    LibraryState state;
    std::string file;
    const std::string problem = LibraryProblem(folder, nullptr, &state, [&run] { return run->cancel.load(); }, &file);
    if (run->cancel.load()) return {};
    if (state == LibraryState::kDamaged) {
      PostLog(run, Utf8(folder) + " is made again: " + problem);
      return {};
    }
    if (unread.empty() && !file.empty()) unread = Utf8(folder / PathFromUtf8(file));
    if (unread.empty()) return {true, {}};
    PostKept(run, game, unread);
    return {false, std::move(unread)};
  }
  static void PostKept(const std::shared_ptr<Run>& run, const SwapGame& game, const std::string& unread) {
    PostLog(run, unread + " cannot be read right now: the " + game.noun + " stay as they are in this run");
  }

  // The DOA2U folder, `doa2u`, for an image its extract. A value: the run ends with it.
  static std::optional<Result> FindDoa2u(const std::shared_ptr<Run>& run, fs::path& doa2u) {
    Run& R = *run;
    doa2u = R.source;
    if (R.image) {
      Progress p;
      p.step = Progress::Step::kDisc;
      PostProgress(run, p);
      if (!R.extract_disc) return Make(Outcome::kFailed, "the disc image cannot be read in this build");
      DiscResult d;
      try {
        d = R.extract_disc(
            R.source, DiscFolder(R.user_data), [run] { return run->cancel.load(); },
            [run](uint64_t done, uint64_t total) {
              Progress q;
              q.step = Progress::Step::kDisc;
              q.disc_done = done;
              q.disc_total = total;
              PostProgress(run, q);
            });
      } catch (const std::exception& e) {
        return Make(Outcome::kFailed, std::string("the disc extract stopped: ") + e.what());
      } catch (...) {
        return Make(Outcome::kFailed, "the disc extract stopped");
      }
      switch (d.outcome) {
        case DiscResult::kOk:
          break;
        case DiscResult::kNotDoa2u:
          return Make(Outcome::kWrongDoa2u, d.detail);
        case DiscResult::kReadError:
          return Make(Outcome::kReadError, d.detail);
        case DiscResult::kCancelled:
          return Make(Outcome::kCancelled, d.detail);
        case DiscResult::kNoWriteAccess:
          return Make(Outcome::kNoWriteAccess, d.detail);
      }
      doa2u = DiscFolder(R.user_data) / "DOA2";
    }
    if (R.cancel.load()) return Make(Outcome::kCancelled);
    return std::nullopt;
  }

  static void PostStarting(const std::shared_ptr<Run>& run, double from, double to) {
    Progress starting;
    starting.step = Progress::Step::kStarting;
    starting.from = from;
    starting.to = to;
    PostProgress(run, starting);
  }

  // One command of the importer from its start to its end; `from` to `to`: its part of the bar.
  struct Child {
    std::string error;  // it could not be started; the rest is then empty
    fs::path log;
    ChildLines lines;
    int exit_code = 0;
  };
  static Child RunChild(const std::shared_ptr<Run>& run, const std::function<JobRequest()>& request, double from, double to) {
    Run& R = *run;
    Child child;
    std::shared_ptr<Job> job;
    if (R.start_job) {
      try {  // ChildJob::Start can throw on a path that is not valid UTF-16 (Task 3 review M5)
        job = R.start_job(request(), &child.error);
      } catch (const std::exception& e) {
        job.reset();
        child.error = e.what();
      } catch (...) {
        job.reset();
        child.error = "an unknown error";
      }
    }
    if (!job) {
      child.error = "the importer could not be started" + (child.error.empty() ? std::string() : ": " + child.error);
      return child;
    }
    child.error.clear();
    child.log = job->log_path();  // the name the job created, never the requested one
    {
      std::lock_guard<std::mutex> lock(R.m);
      R.job = job;
    }
    PostLog(run, "importer started, log " + Utf8(child.log));

    LogTail tail(child.log);
    Progress shown;
    bool killed = false;
    for (;;) {
      if (R.cancel.load() && !killed) {
        killed = true;
        job->Kill();  // once; Shutdown kills again while it waits
      }
      const bool still = job->running();
      for (const std::string& line : tail.ReadNewLines()) child.lines.Add(line);  // whole lines only
      if (child.lines.progress.step == Progress::Step::kImporter && !SameProgress(child.lines.progress, shown)) {
        shown = child.lines.progress;
        shown.from = from;
        shown.to = to;
        PostProgress(run, shown);
      }
      if (!still) break;  // the read after the end saw every whole line
      std::this_thread::sleep_for(std::chrono::milliseconds(R.poll_ms));
    }
    child.exit_code = job->exit_code();
    std::lock_guard<std::mutex> lock(R.m);
    R.job.reset();
    return child;
  }

  static Result Costumes(const std::shared_ptr<Run>& run, const fs::path& doa2u, double share) {
    Run& R = *run;
    PostStarting(run, 0.0, share);
    // 0.4.46 review B5: a library an earlier import finished and no start has put in place yet: the importer would move
    // it to costumes_old first of all, and a cancel or failure of this run would then cost it.
    const std::string aside =
        SetFinishedAside(kSwapGame, R.user_data, [&run](const std::string& line) { PostLog(run, line); });
    if (!aside.empty()) PostLog(run, aside + ": the importer moves that finished import to costumes_old");
    // DropMarker's "not this run's" reference
    const Seen marker_before = SeeMarker(ReadyMarker(kSwapGame, R.user_data));
    const Child child = RunChild(
        run, [&] { return BuildRequest(R.exe_folder, R.user_data, R.game_root, doa2u, R.log); }, 0.0, share);
    if (!child.error.empty()) return Make(Outcome::kFailed, child.error);
    Result r = JudgeChild(child.lines, child.exit_code, R.cancel.load());
    r.log = child.log;
    if (r.outcome == Outcome::kReady) CheckFailures(run, r);
    const bool ours = child.lines.result_seen && child.lines.result_word == "ready";  // importer.py wrote M before that line
    if (r.outcome == Outcome::kKeptInstalled) {
      // The marker stays when it cannot be removed: the next start then installs the new library, as kReady says.
      if (!DropMarker(run, kSwapGame, marker_before, ours, "the installed costumes are kept")) r.outcome = Outcome::kReady;
    } else if (r.outcome != Outcome::kReady) {
      DropMarker(run, kSwapGame, marker_before, ours, "the import did not end ready");
    }
    return r;
  }

  // doa2u empty: from the kept files.
  static StageResult Stages(const std::shared_ptr<Run>& run, const fs::path& doa2u, double from) {
    using State = StageResult::State;
    Run& R = *run;
    if (R.cancel.load()) return {.state = State::kCancelled};
    PostStarting(run, from, 1.0);
    // A set that waits counts even when this run is cancelled or refused. The importer sees to that too, but not to a kill
    // while it is between two renames with a damaged set (run.py's docstring).
    const std::string aside =
        SetFinishedAside(kStageSwap, R.user_data, [&run](const std::string& line) { PostLog(run, line); });
    if (!aside.empty()) PostLog(run, aside + ": the importer sees to that finished set");
    const Seen marker_before = SeeMarker(ReadyMarker(kStageSwap, R.user_data));
    const Child child = RunChild(
        run, [&] { return BuildStageRequest(R.exe_folder, R.user_data, R.game_root, doa2u, R.stage_log); }, from, 1.0);
    if (!child.error.empty()) return {.state = State::kFailed, .detail = child.error};
    StageResult s = JudgeStages(child.lines, child.exit_code, R.cancel.load());
    s.log = child.log;
    s.needs_disc = doa2u.empty() && KeptFilesBad(s);
    if (s.state == State::kPartial && !ReadStageFailures(s.report, s)) {
      PostLog(run, "the stage report " + Utf8(s.report) + " could not be read: which stages failed is not known");
    }
    if (!Waits(s)) DropMarker(run, kStageSwap, marker_before, false, "the stages did not end ready");
    return s;
  }

  // The importer download (spec 4.3 steps 1-5), first of all on the worker: before the disc extract, so a failed
  // download costs no extract. nullopt after kOk (the import goes on); else the result to post. GetResult.log goes to
  // the log. The progress callback runs on the worker; it posts a snapshot only when it differs from the last one.
  static std::optional<Result> Download(const std::shared_ptr<Run>& run) {
    Run& R = *run;
    auto last = std::make_shared<Progress>();
    last->step = Progress::Step::kDownload;
    last->get_total = R.pin.zip_bytes;
    PostProgress(run, *last);
    if (!R.get_importer) return Make(Outcome::kFailed, "the importer cannot be downloaded in this build");
    doa2u_importer::GetResult g;
    try {
      g = R.get_importer(
          R.exe_folder, R.pin, [run] { return run->cancel.load(); },
          [run, last](const doa2u_importer::GetProgress& gp) {
            Progress q;
            q.step = gp.step == doa2u_importer::GetProgress::Step::kUnpack ? Progress::Step::kUnpack
                                                                           : Progress::Step::kDownload;
            q.get_done = gp.done;
            q.get_total = gp.total;
            if (SameProgress(q, *last)) return;
            *last = q;
            PostProgress(run, q);
          });
    } catch (const std::exception& e) {
      return Make(Outcome::kFailed, std::string("the importer download stopped: ") + e.what());
    } catch (...) {
      return Make(Outcome::kFailed, "the importer download stopped");
    }
    if (!g.log.empty()) PostLog(run, "importer download: " + g.log);
    switch (g.outcome) {
      case doa2u_importer::GetResult::Outcome::kOk:  // N1a: GetImporter's early kOk downloaded nothing
        PostLog(run, (g.downloaded ? "importer downloaded and put in place: " : "importer already in place: ") +
                         R.pin.name);
        return std::nullopt;
      case doa2u_importer::GetResult::Outcome::kCancelled:
        return Make(Outcome::kCancelled);
      case doa2u_importer::GetResult::Outcome::kDownloadFailed: {
        Result r = Make(Outcome::kDownloadFailed, g.detail);
        r.asset = R.pin.name;
        r.cause = g.cause;  // T1: the advice sentence
        return r;
      }
      case doa2u_importer::GetResult::Outcome::kUnpackFailed: {
        Result r = Make(Outcome::kUnpackFailed, g.detail);
        r.cause = g.cause;  // T2: kPathTooLong's own sentence
        return r;
      }
    }
    return Make(Outcome::kFailed, "the importer download ended with an unknown result");
  }

  // 0.4.46 review B1: a ready run can have failed costumes (importer.py refuses only when no outfit survives). Reads the
  // report into r.failures; when some failed and the new library has fewer costumes or fewer looks than the installed
  // one (a model that fails often costs its outfits hairstyles, not the outfits), r becomes kKeptInstalled. Without a
  // readable report nothing is known: r stays as it is, with a log line. An installed library with a damaged file never
  // stops the import that repairs it. When either manifest cannot be read now, the installed library stays.
  static void CheckFailures(const std::shared_ptr<Run>& run, Result& r) {
    const std::optional<ImportFailures> failures = ReadFailures(r.report);
    if (!failures) {
      PostLog(run, "the import report " + Utf8(r.report) + " could not be read: costumes that failed are not counted");
      return;
    }
    r.failures = *failures;
    if (!failures->any()) return;
    PostLog(run, FailedText(*failures) + " (named in " + Utf8(r.report) + ")");
    const std::optional<LibrarySize> made = CountCostumes(run->user_data / "costumes_work" / "doa2u.new");
    const std::optional<LibrarySize> have =
        CountInstalled(kSwapGame, run->user_data, [&run](const std::string& line) { PostLog(run, line); });
    if (!have || (made && !made->Less(*have))) return;
    r.outcome = Outcome::kKeptInstalled;
    if (!made || have->unread) {
      PostLog(run, std::string("the ") + (made ? "installed" : "new") + " library's manifest.txt cannot be read, so the "
                       "two cannot be compared: the installed one stays");
      return;
    }
    PostLog(run, "the new library has " + std::to_string(made->costumes) + " costumes and " +
                     std::to_string(made->looks) + " looks, the installed one " + std::to_string(have->costumes) +
                     " and " + std::to_string(have->looks) + ": the installed one stays");
    r.new_costumes = made->costumes;
    r.kept_costumes = have->costumes;
  }

  // OP-SDD39 (final review A, I-1). importer.py writes M (version file, then M) before its sweep and its "@result
  // ready"; a cancel, a game exit (Shutdown's cancel) or a failure after that point is judged kCancelled / kFailed
  // with "Nothing was changed", yet CompleteSwapAtStart would put N in place at the next start. So once a started
  // child has ended (running() false: the importer process, the only writer of M, is gone and its lock with it) and the
  // outcome is not kReady, the worker removes M, and the swap takes its "N without M" row: N is left alone and the next
  // import moves it to costumes_old. An M equal to the one seen before the child started (bytes and write time) is not
  // this run's (no import rewrote it) and stays. Runs before the result is posted, so in this process no later Start
  // (refused until kResult, and for good after Shutdown) can overlap it. A worker Shutdown abandoned (detached) still
  // removes M when it gets here, inside this process's life only: it dies with the process. Not covered: the process
  // ending before the worker gets here (the detach case); then M stays and the next start installs the N it names.
  // An M that could not be read before the child or cannot be read now may be an earlier import's: it stays too.
  // `ours`: the child said that it has written M, so nothing of that is asked. `why` goes to the log. True when no M is left.
  static bool DropMarker(const std::shared_ptr<Run>& run, const SwapGame& game, const Seen& before, bool ours,
                         const std::string& why) {
    const fs::path marker = ReadyMarker(game, run->user_data);
    std::error_code ec;
    const Seen now = SeeMarker(marker);
    if (now.state == LibraryState::kDamaged) return true;
    if (!ours && (before.state == LibraryState::kUnread || now.state == LibraryState::kUnread)) {
      PostLog(run, Utf8(marker) + " stays: it could not be read " +
                       (before.state == LibraryState::kUnread ? "before this import" : "after this import") +
                       ", so it may be an earlier one's");
      return false;
    }
    if (!ours && before == now) return false;
    if (!fs::remove(marker, ec) || ec) {
      PostLog(run, "could not remove " + Utf8(marker) + " (" + (ec ? ec.message() : std::string("not removed")) +
                       "): the next start may put this import's " + game.noun + " in place");
      return false;
    }
    PostLog(run, Utf8(marker) + " removed (" + why + "; the new doa2u.new is left alone at the next start)");
    return true;
  }
};

// ---- Pure parts --------------------------------------------------------------------------------------------------------
void ChildLines::Add(std::string_view line) {
  const std::optional<AtLine> at = ParseAtLine(line);
  if (!at) {
    if (!line.empty()) last_plain = Clip(line, kPlainMax);
    return;
  }
  switch (at->kind) {
    case AtLine::kPhase:
      progress.step = Progress::Step::kImporter;
      progress.phase = at->a;
      break;
    case AtLine::kProgress:
      progress.step = Progress::Step::kImporter;
      progress.done = at->done;
      progress.total = at->total;
      break;
    case AtLine::kResult:
      result_seen = true;
      result_word = at->a;
      report = at->b == "-" ? std::string() : at->b;
      break;
    case AtLine::kRefused:
      refused = true;
      refused_code = at->a;
      refused_text = at->b;
      break;
    case AtLine::kOther:
      // `@result ok|partial <report>`: only the command `stages` ends with these words, and ParseAtLine does not know them
      if (at->a == "result") {
        for (const std::string_view word : {"ok", "partial"}) {
          if (at->b.size() > word.size() + 1 && at->b.starts_with(word) && at->b[word.size()] == ' ') {
            stage_word = word;
            stage_report = at->b.substr(word.size() + 1);
          }
        }
      }
      break;
  }
}

Result JudgeChild(const ChildLines& lines, int exit_code, bool cancel_requested) {
  Result r;
  if (!lines.report.empty()) r.report = PathFromUtf8(lines.report);
  if (lines.result_seen && lines.result_word == "ready" && exit_code == 0) {
    r.outcome = Outcome::kReady;
  } else if (cancel_requested) {
    r.outcome = Outcome::kCancelled;
  } else if (lines.refused) {
    r.outcome = OutcomeForRefusal(lines.refused_code);
    r.detail = lines.refused_text;
  } else if (lines.result_seen) {  // "@result failed" (or a "ready" whose exit is not 0)
    r.outcome = Outcome::kFailed;
    if (lines.result_word != "ready") {
      r.detail = "the importer reported a failed run";
      if (!lines.report.empty()) r.detail += " (report " + lines.report + ")";
      if (exit_code != 0) r.detail += ", exit code " + ExitText(exit_code);
    } else {
      r.detail = "the importer ended with exit code " + ExitText(exit_code);
      if (!lines.last_plain.empty()) r.detail += ": " + lines.last_plain;
    }
  } else {
    r.outcome = Outcome::kFailed;
    if (exit_code == 0) {
      r.detail = "the importer ended without a result";
    } else {
      r.detail = "the importer ended with exit code " + ExitText(exit_code);
      if (!lines.last_plain.empty()) r.detail += ": " + lines.last_plain;
    }
  }
  return r;
}

StageResult JudgeStages(const ChildLines& lines, int exit_code, bool cancel_requested) {
  using State = StageResult::State;
  StageResult s;
  if (const std::string& report = lines.stage_word.empty() ? lines.report : lines.stage_report; !report.empty()) {
    s.report = PathFromUtf8(report);
  }
  if (!lines.stage_word.empty() && exit_code == 0) {
    s.state = lines.stage_word == "ok" ? State::kOk : State::kPartial;
  } else if (cancel_requested) {
    s.state = State::kCancelled;
  } else if (lines.refused) {
    s.state = State::kRefused;
    s.code = lines.refused_code;
    s.detail = lines.refused_text;
  } else {
    s.detail = JudgeChild(lines, exit_code, false).detail;
  }
  return s;
}

bool StageSettled(const StageResult& stages) {
  switch (stages.state) {
    case StageResult::State::kOk:
    case StageResult::State::kPartial:
    case StageResult::State::kCurrent:
      return true;
    case StageResult::State::kRefused:
      return stages.code == "other-version" || stages.code == "missing-file" || stages.code == "game-files" ||
             stages.code == "old-importer";
    case StageResult::State::kFailed:
    case StageResult::State::kCancelled:
    case StageResult::State::kNotRun:
      break;
  }
  return false;
}

std::string_view StageStateName(StageResult::State state) {
  switch (state) {
    case StageResult::State::kOk:
      return "kOk";
    case StageResult::State::kPartial:
      return "kPartial";
    case StageResult::State::kRefused:
      return "kRefused";
    case StageResult::State::kFailed:
      return "kFailed";
    case StageResult::State::kCancelled:
      return "kCancelled";
    case StageResult::State::kCurrent:
      return "kCurrent";
    case StageResult::State::kNotRun:
      return "kNotRun";
  }
  return "kUnknown";
}

Outcome OutcomeForRefusal(std::string_view code) {
  if (code == "wrong-doa2u") return Outcome::kWrongDoa2u;
  if (code == "doa4-files-differ") return Outcome::kGameFilesDiffer;
  if (code == "no-space") return Outcome::kNoSpace;
  if (code == "no-write") return Outcome::kNoWriteAccess;
  if (code == "read-error") return Outcome::kReadError;
  return Outcome::kFailed;  // locked, other, and any code a newer importer adds
}

namespace {

// Just enough JSON to find two lists in the importer's report. Each call reads one value (or the member and item starts
// of one) at the cursor and answers false when the text is not JSON or is nested deeper than any report.
class JsonReader {
 public:
  explicit JsonReader(std::string_view text) : text_(text) {}

  // fn(key) must read the member's value; false from it stops the walk. Keys and strings keep their escapes.
  bool Object(const std::function<bool(const std::string&)>& fn) {
    return List('{', '}', [&] {
      std::string key;
      return String(&key) && Take(':') && fn(key);
    });
  }
  bool Array(const std::function<bool()>& fn) { return List('[', ']', fn); }
  bool String(std::string* out) {
    if (!Take('"')) return false;
    const size_t start = at_;
    for (; at_ < text_.size(); ++at_) {
      if (text_[at_] == '\\') {
        ++at_;  // the escaped character, a quote among them
      } else if (text_[at_] == '"') {
        if (out) *out = std::string(text_.substr(start, at_ - start));
        ++at_;
        return true;
      }
    }
    return false;
  }
  bool Number(uint64_t* out) {
    Peek();
    const auto [end, ec] = std::from_chars(text_.data() + at_, text_.data() + text_.size(), *out);
    if (ec != std::errc()) return false;
    at_ = size_t(end - text_.data());
    return true;
  }
  bool Skip() {
    switch (Peek()) {
      case '{':
        return Object([this](const std::string&) { return Skip(); });
      case '[':
        return Array([this] { return Skip(); });
      case '"':
        return String(nullptr);
      default: {  // a number, true, false or null
        const size_t start = at_;
        while (at_ < text_.size() && (std::isalnum(static_cast<unsigned char>(text_[at_])) || text_[at_] == '-' ||
                                      text_[at_] == '+' || text_[at_] == '.')) {
          ++at_;
        }
        return at_ > start;
      }
    }
  }
  char Peek() {
    while (at_ < text_.size() && std::string_view(" \t\r\n").find(text_[at_]) != std::string_view::npos) ++at_;
    return at_ < text_.size() ? text_[at_] : '\0';
  }

 private:
  static constexpr int kMaxDepth = 64;
  bool Take(char c) {
    if (Peek() != c) return false;
    ++at_;
    return true;
  }
  bool List(char open, char close, const std::function<bool()>& item) {
    if (depth_ >= kMaxDepth || !Take(open)) return false;
    ++depth_;
    bool ok = Take(close);
    if (!ok) {
      do {
        if (!item()) return false;
      } while (Take(','));
      ok = Take(close);
    }
    --depth_;
    return ok;
  }

  std::string_view text_;
  size_t at_ = 0;
  int depth_ = 0;
};

// What the importer's report says of an import: what failed, and the library it wrote.
struct ImportReport {
  std::string result;
  ImportFailures failures;
  std::set<std::string> files;  // of the library
  uint64_t manifest_bytes = 0;  // the size of its manifest.txt
  uint64_t outfits = 0, parts = 0, packages = 0;
};
std::optional<ImportReport> ReadReport(const std::string& text) {
  ImportReport out;
  std::set<std::string> assets;
  bool failed_seen = false;
  JsonReader json(text);
  const auto library = [&](const std::string& key) {
    for (const auto& [name, number] : {std::pair("manifest_bytes", &out.manifest_bytes), std::pair("outfits", &out.outfits),
                                       std::pair("parts", &out.parts), std::pair("packages", &out.packages)}) {
      if (key == name && std::isdigit(static_cast<unsigned char>(json.Peek()))) return json.Number(number);
    }
    if (key != "names" || json.Peek() != '{') return json.Skip();
    return json.Object([&](const std::string& name) {
      out.files.insert(name);
      return json.Skip();
    });
  };
  const bool ok = json.Object([&](const std::string& key) {
    if (key == "failed") {
      failed_seen = true;
      return json.Array([&] {
        return json.Object([&](const std::string& field) {
          std::string asset;
          if (field != "asset" || json.Peek() != '"') return json.Skip();
          if (!json.String(&asset)) return false;
          assets.insert(asset);
          return true;
        });
      });
    }
    if (key == "plan_failures") {
      return json.Array([&] {
        ++out.failures.characters;
        return json.Skip();
      });
    }
    if (key == "library" && json.Peek() == '{') return json.Object(library);
    if (key == "result" && json.Peek() == '"') return json.String(&out.result);
    return json.Skip();
  });
  if (!ok || !failed_seen) return std::nullopt;
  out.failures.costumes = int(assets.size());
  return out;
}

std::string Count(int n, const char* what) { return std::to_string(n) + " " + what + (n == 1 ? "" : "s"); }

}  // namespace

std::optional<ImportFailures> ReadFailures(const fs::path& path) {
  const FileText text = ReadNow(path);
  if (text.state != LibraryState::kWhole) return std::nullopt;
  const std::optional<ImportReport> report = ReadReport(text.bytes);
  return report ? std::optional(report->failures) : std::nullopt;
}

bool ReadStageFailures(const fs::path& path, StageResult& out) {
  const FileText text = ReadNow(path);
  if (text.state != LibraryState::kWhole) return false;
  std::vector<std::string> failed, kept;
  JsonReader json(text.bytes);
  const bool ok = json.Object([&](const std::string& key) {
    if (key != "failed") return json.Skip();
    return json.Array([&] {
      std::string stage;
      bool older = false;
      const bool read = json.Object([&](const std::string& field) {
        if (field == "stage" && json.Peek() == '"') return json.String(&stage);
        if (field == "kept_version") older = json.Peek() != 'n';  // null: neither set has it
        return json.Skip();
      });
      if (!read || stage.empty()) return false;
      failed.push_back(stage);
      if (older) kept.push_back(stage);
      return true;
    });
  });
  if (!ok) return false;
  out.failed = std::move(failed);
  out.kept = std::move(kept);
  return true;
}

std::optional<UpscaledPictures> ReadUpscaledPictures(const fs::path& path) {
  const FileText text = ReadNow(path);
  if (text.state != LibraryState::kWhole) return std::nullopt;
  std::optional<uint64_t> all;
  std::optional<int> kept;
  JsonReader json(text.bytes);
  const auto pictures = [&](const std::string& key) {
    if (key == "all" && std::isdigit(static_cast<unsigned char>(json.Peek()))) return json.Number(&all.emplace());
    if (key != "kept_original" || json.Peek() != '[') return json.Skip();
    kept = 0;
    return json.Array([&] {
      ++*kept;
      return json.Skip();
    });
  };
  const bool ok = json.Object([&](const std::string& key) {
    return key == "pictures" && json.Peek() == '{' ? json.Object(pictures) : json.Skip();
  });
  if (!ok || !all || !kept || *all > 1000000) return std::nullopt;
  return UpscaledPictures{int(*all), *kept};
}

std::string FailedText(const ImportFailures& f) {
  const std::string characters = Count(f.characters, "character");
  std::string who;
  if (f.characters == 0) {
    who = Count(f.costumes, "costume");
  } else if (f.costumes == 0) {
    who = "The costumes of " + characters;
  } else {
    who = Count(f.costumes, "costume") + " and all those of " + characters;
  }
  return who + " could not be converted";
}

namespace {

// What the player calls a stage of doa2u_stages::kStageNames.
std::string StageTitle(const std::string& name) {
  if (name == "frozen_peaks") return "The White Storm";
  if (name == "new_zack_island") return "The Island";
  if (name == "aquarium") return "The Aquarium";
  return name;
}
// "A", "A and B", "A, B and C"
std::string StageTitles(const std::vector<std::string>& names) {
  std::string out;
  for (size_t i = 0; i < names.size(); ++i) {
    if (i) out += i + 1 == names.size() ? " and " : ", ";
    out += StageTitle(names[i]);
  }
  return out;
}

// The reasons that stop either part in the same way: their sentence, or "" for another one. `error`: the detail of the result.
std::string CommonReason(const std::string& error, const std::string& again) {
  if (error.starts_with("the importer could not be started")) return "the importer could not be started. Please " + again + ".";
  if (error.find("import is running") != std::string::npos) {
    return "another copy of the game is importing right now. Wait until it has finished, then " + again + ".";
  }
  if (error.find("this file cannot be locked") != std::string::npos) {  // `no-lock`
    return "the user data folder cannot be locked against a second import. Its drive may have no file locks.";
  }
  return {};
}

// Why the stages of a kRefused or kFailed result were not made. *log: the text says nothing that a player could act on, so the
// log is named.
std::string WhyNoStages(const StageResult& s, const fs::path& user_data, bool update, bool* log) {
  const std::string again = update ? "update again" : "import again";
  const std::string& code = s.code;
  const auto says = [&](std::string_view words) { return s.detail.find(words) != std::string::npos; };
  const std::string files = FilesText(s.detail);
  const bool doa4 = IsDoa4File(s.detail);
  if (s.needs_disc || (update && KeptFilesBad(s))) {
    return "the DOA2U files of your last import are missing or damaged. Choose your DOA2U disc image or folder and import again.";
  }
  if (code == "old-importer") return "a newer version of the game is needed for them.";
  if (code == "no-space") {
    return "there is not enough free space in " + Utf8(user_data) + ". They need " + FormatMB(kStagePeakBytes) + ". Make room, then " +
           again + ".";
  }
  if (const std::string common = CommonReason(s.detail, again); !common.empty()) return common;
  if (code == "locked") {
    return "another program is using a file they need" + files + ". Close that program, then " + again + ".";
  }
  if ((code == "missing-file" || code == "other-version") && doa4 && s.detail != "stg.afs") {  // an entry of stg.afs
    return "your DOA4 game files are not a version they can be made from.";
  }
  if (code == "missing-file") {
    if (doa4) return "a file is missing from your DOA4 game files" + files + ".";
    return "a file is missing from your DOA2U disc or folder" + files + ". Choose a complete copy, then import again.";
  }
  if (code == "other-version") {
    if (doa4) return "your DOA4 game files are not a version they can be made from.";
    return std::string(files.empty() ? "your DOA2U copy or your DOA4 game files are" : "your DOA2U copy is") +
           " not a version they can be made from.";
  }
  if (code == "game-files" && doa4) return "one of your DOA4 game files is damaged" + files + ".";
  if (code == "game-files" && !files.empty()) {
    return "a file of your DOA2U copy is damaged" + files + ". Check the disc image or folder, then import again.";
  }
  if (code == "failed" && says("not enough memory")) return "there is not enough memory. Close other programs, then " + again + ".";
  *log = true;
  if (code == "game-files") return "the files they are made from could not be used.";  // or a fault of ours
  return "the importer stopped with an error.";
}

std::string UnreadText(const std::string& file, const char* what, const std::string& again) {
  return "This file could not be read: " + file + ". So it is not known whether your DOA2U " + what +
         " are up to date, and they stay as they are. Close the program that uses the file, then " + again + ".";
}

// `nothing_new`: the end of the line that says what became of the stages that were there, or "".
void AddStageLines(const StageResult& s, const fs::path& user_data, bool update, const std::string& nothing_new,
                   std::vector<ResultLine>& lines) {
  using State = StageResult::State;
  bool log = false;
  switch (s.state) {
    case State::kOk:
      lines.push_back({std::string(kStagesReadyLine)});
      break;
    case State::kPartial: {
      if (s.failed.empty() || s.failed.size() >= doa2u_stages::kStageNames.size()) {
        lines.push_back({"Some of the three DOA2U stages are ready."});
        lines.push_back({"The others could not be made. The log says which.", false});
      } else {
        lines.push_back({s.failed.size() == 1 ? "Two of the three DOA2U stages are ready." : "One of the three DOA2U stages is ready."});
        std::string text = StageTitles(s.failed) + " could not be made.";
        if (s.kept.size() > 1) {
          text += " The earlier versions you have stay.";
        } else if (s.kept.size() == 1) {
          text += " The earlier version " + (s.failed.size() > 1 ? "of " + StageTitle(s.kept[0]) + " " : std::string()) + "you have stays.";
        }
        lines.push_back({std::move(text), false});
      }
      log = true;
      break;
    }
    case State::kRefused:
      if (s.code == "other-version" && s.detail.find("newer version") != std::string::npos) {
        lines.push_back({"Newer DOA2U stages than this game can make already wait for the next start." + nothing_new, false});
        break;
      }
      [[fallthrough]];
    case State::kFailed:
      lines.push_back({"The DOA2U stages could not be made: " + WhyNoStages(s, user_data, update, &log) + nothing_new, false});
      break;
    case State::kCancelled:
      lines.push_back({"The import was cancelled before the DOA2U stages were ready." + nothing_new, false});
      break;
    case State::kCurrent:
      lines.push_back({std::string(kStagesCurrentLine)});
      break;
    case State::kNotRun:
      lines.push_back({UnreadText(s.kept_unread, "stages", update ? "update again" : "import again"), false});
      break;
  }
  if (log && !s.log.empty()) lines.push_back({"Log: " + Utf8(s.log), false});
}

// What became of the costumes, without the restart. Without a stage step in the words of before there were stages, details and
// all; beside one in plain words: the details are in the log then.
std::vector<std::string> CostumeLines(const Result& r, const fs::path& user_data) {
  std::vector<std::string> lines;
  const auto with_detail = [&](const std::string& head) {
    // beside a stage step a refusal's "<path>: <why>" gives the file's name alone
    if (r.stages) {
      const std::string path = r.detail.substr(0, r.detail.find(": "));
      return head + FilesText(Utf8(PathFromUtf8(path).filename())) + ". Nothing was changed.";
    }
    return r.detail.empty() ? head + ". Nothing was changed." : head + " (" + r.detail + "). Nothing was changed.";
  };
  switch (r.outcome) {
    case Outcome::kRunning:
      break;
    case Outcome::kNotRun:
      if (r.costumes_current) lines.emplace_back(kCostumesCurrentLine);
      if (!r.kept_unread.empty()) lines.push_back(UnreadText(r.kept_unread, "costumes", "import again"));
      break;
    case Outcome::kReady:
      lines.emplace_back(kReadyLine);
      if (r.failures.any()) {
        lines.push_back(FailedText(r.failures) + ". Importing again after the restart may fix it.");
      }
      break;
    case Outcome::kKeptInstalled:
      lines.push_back(FailedText(r.failures) +
                      (r.kept_costumes == 0
                           ? std::string(", and this import could not be compared with the costumes you have")
                       : r.new_costumes < r.kept_costumes
                           ? ", so this import has fewer costumes (" + std::to_string(r.new_costumes) +
                                 ") than the ones you have (" + std::to_string(r.kept_costumes) + ")"
                           : std::string(", so this import has fewer costumes or hairstyles than the ones you have")) +
                      ". The ones you have stay in use.");
      lines.emplace_back("Importing again may fix it.");
      if (!r.log.empty()) lines.push_back("Log: " + Utf8(r.log));
      break;
    case Outcome::kCancelled:
      lines.emplace_back(kCancelledLine);
      break;
    case Outcome::kWrongDoa2u:
      lines.emplace_back(kWrongDoa2uLine);
      break;
    case Outcome::kGameFilesDiffer:
      lines.emplace_back(kGameFilesDifferLine);
      break;
    case Outcome::kNoSpace: {
      const fs::path& folder = r.space_folder.empty() ? user_data : r.space_folder;  // P7
      if (r.bytes_needed > 0) {
        lines.push_back("Needs " + FormatMB(r.bytes_needed) + " free in " + Utf8(folder) + "; " +
                        FormatMB(r.bytes_free) + " free. Nothing was changed.");
      } else {
        if (r.stages) {
          lines.push_back("Not enough free space in " + Utf8(folder) + ". Nothing was changed.");
          lines.push_back("The costumes need " + FormatMB(kImportPeakBytes) + ". Make room, then import again.");
        } else {
          lines.push_back(with_detail("Not enough free space in " + Utf8(folder)));
        }
      }
      break;
    }
    case Outcome::kNoWriteAccess:
      lines.push_back(with_detail("A file the import needs cannot be written"));
      if (r.stages && !r.log.empty()) lines.push_back("Log: " + Utf8(r.log));
      break;
    case Outcome::kReadError:
      lines.push_back(with_detail("The DOA2U files could not be read"));
      if (r.stages) {
        lines[0].insert(lines[0].size() - kNothingChanged.size(), "Check the disc image or folder, then import again. ");
      }
      break;
    case Outcome::kMissingImporter:
      lines.emplace_back(kMissingImporterLine);
      break;
    case Outcome::kUnsupported:
      lines.emplace_back(kUnsupportedLine);
      break;
    case Outcome::kAsciiLimit:
      lines.emplace_back(kAsciiLimitLine);
      break;
    case Outcome::kFailed:
      if (r.stages) {
        const std::string common = CommonReason(r.detail, "import again");
        lines.push_back("The DOA2U costumes could not be made: " +
                        (common.empty() ? "the importer stopped with an error." : common) + " Nothing was changed.");
        if (!common.empty()) break;
      } else {
        lines.push_back(with_detail("The DOA2U import failed"));
      }
      if (!r.log.empty()) lines.push_back("Log: " + Utf8(r.log));
      break;
    case Outcome::kDownloadFailed: {  // spec 4.4; the parenthesis only when there is a reason
      // Text fix T1 (the user's texts, 2026-12-01): the advice follows the failure's class (Result::cause, set by
      // GetImporter); no class (kNone) or one that is not a download class gets the unexpected class's advice. The
      // retry is named neutrally (fix round 1, the user's ruling): the screens name their buttons differently and the
      // first-run dialog has no Import button.
      const std::string manual = "download " + r.asset +
                                 " from the release page, delete the old doa2u folder beside dead_or_alive_4.exe if "
                                 "there is one, and unzip the file so that the doa2u folder sits beside "
                                 "dead_or_alive_4.exe.";
      std::string advice;
      switch (r.cause) {
        case doa2u_importer::FailCause::kNetwork:
          advice = "Check your connection, then start the DOA2U import again. Or " + manual;
          break;
        case doa2u_importer::FailCause::kNoFileYet:
          advice = "Try again later.";
          break;
        case doa2u_importer::FailCause::kNotWritten:
          advice = "Check that the game folder's drive has free space and that the folder is not read-only, then "
                   "start the DOA2U import again.";
          break;
        case doa2u_importer::FailCause::kOtherCopy:
          advice = "Wait until the other copy of the game has finished, then start the DOA2U import again.";
          break;
        case doa2u_importer::FailCause::kNone:
        case doa2u_importer::FailCause::kUnexpected:
        case doa2u_importer::FailCause::kPathTooLong:
          advice = "Start the DOA2U import again. If it fails again, " + manual;
          break;
      }
      lines.push_back("The DOA2U importer could not be downloaded" + (r.detail.empty() ? "" : " (" + r.detail + ")") +
                      ". " + advice);
      break;
    }
    case Outcome::kUnpackFailed:  // spec 4.4 (unpack and swap grains)
      if (r.cause == doa2u_importer::FailCause::kPathTooLong) {  // text fix T2: where to move the game folder
        lines.push_back("The DOA2U importer download could not be unpacked (" + r.detail +
                        "). Move the game folder to a shorter path, for example C:\\Games\\DOA4, and start the game "
                        "from there.");
      } else {
        lines.push_back(with_detail("The DOA2U importer download could not be unpacked"));
      }
      break;
  }
  return lines;
}

}  // namespace

std::vector<ResultLine> ResultScreenFor(const Result& r, const fs::path& user_data) {
  std::vector<ResultLine> out;
  const bool stages_new = r.stages && Waits(*r.stages), changed = r.outcome == Outcome::kReady || stages_new;
  const bool update = !r.stages_only_import && r.outcome == Outcome::kNotRun && !r.costumes_current && r.kept_unread.empty();
  if (r.outcome == Outcome::kFailed && r.stages && !stages_new) {  // both parts for one reason: one sentence
    const std::string why = CommonReason(r.detail, "import again");
    if (!why.empty() && why == CommonReason(r.stages->detail, "import again")) {
      out.push_back({"The DOA2U costumes and stages could not be made: " + why + " " + std::string(kNothingChanged), false});
      if (r.restart_needed) out.push_back({std::string(kRestartEarlierLine)});
      return out;
    }
  }
  bool said = false;  // that nothing was changed
  for (std::string& line : CostumeLines(r, user_data)) {
    if (line.ends_with(kNothingChanged)) {
      said = !stages_new;
      if (stages_new) line.replace(line.size() - kNothingChanged.size(), kNothingChanged.size(), "Costumes you already have stay.");
    }
    out.push_back({std::move(line), r.outcome == Outcome::kReady || r.costumes_current});
  }
  if (r.stages) {
    const std::string nothing_new = changed ? " Stages you already have stay." : said ? "" : " " + std::string(kNothingChanged);
    AddStageLines(*r.stages, user_data, update, nothing_new, out);
  }
  if (changed) {
    out.push_back({std::string(kRestartLine)});
  } else if (r.restart_needed) {
    out.push_back({std::string(kRestartEarlierLine)});
  }
  if (r.outcome == Outcome::kReady && r.old_folders > 0) {
    out.push_back({"Earlier DOA2U costume copies in " + Utf8(user_data / "costumes_old") + " take " + FormatMB(r.old_bytes) + "."});
  }
  return out;
}

std::vector<std::string> ResultLinesFor(const Result& r, const fs::path& user_data) {
  std::vector<std::string> lines;
  for (ResultLine& line : ResultScreenFor(r, user_data)) lines.push_back(std::move(line.text));
  return lines;
}

std::string ProgressText(const Progress& p) {
  switch (p.step) {
    case Progress::Step::kWaiting:
      return "Waiting for the game to finish starting";
    case Progress::Step::kDisc:
      return "Copying the DOA2U files from the disc image";
    case Progress::Step::kStarting:
      return "Starting the importer";
    case Progress::Step::kVerify:
      return "Checking what is already there";
    case Progress::Step::kDownload: {
      // R-PF8: the bytes done floor, the total ceils (FormatMB); at the end the two figures are the same
      const std::string total = FormatMB(p.get_total);
      const std::string done = p.get_done == p.get_total ? total.substr(0, total.size() - 3)
                                                         : std::to_string(p.get_done >> 20);
      return "Downloading the DOA2U importer: " + done + " of " + total;
    }
    case Progress::Step::kUnpack:
      return "Unpacking the DOA2U importer: " + std::to_string(p.get_done) + " of " + std::to_string(p.get_total) +
             " files";
    case Progress::Step::kImporter:
      break;
  }
  if (p.phase == "checking") return "Checking the DOA2U files";
  if (p.phase == "templates") return "Preparing the DOA4 template files";
  if (p.phase == "converting") {
    if (p.total <= 0) return "Converting";
    std::string text = "Converting: " + std::to_string(p.done) + " of " + std::to_string(p.total) + " jobs done";
    if (p.eta_s >= 0) text += " (" + EtaText(p.eta_s) + ")";
    return text;
  }
  if (p.phase == "planning") return "Planning the outfits";
  if (p.phase == "writing") return "Writing the costumes";
  if (p.phase == "ready") return "Finishing";
  if (p.phase == "stages") return "Making the stages";
  return "Working";
}

int EtaSeconds(int jobs, double elapsed_s, int left) {
  if (left <= 0 || jobs < kEtaMinJobs || !(elapsed_s >= kEtaMinS)) return -1;  // also NaN and negative elapsed
  const double s = std::ceil(elapsed_s / double(jobs) * double(left) - 1e-9);  // 1e-9: an exact product stays put
  return s >= double(kEtaMaxS) ? kEtaMaxS : int(s);
}

int EtaFromSamples(const std::vector<EtaSample>& samples, int total) {
  if (samples.empty()) return -1;
  const EtaSample& now = samples.back();
  for (size_t i = samples.size() - 1; i-- > 0;) {  // newest earlier first
    const EtaSample& ref = samples[i];
    if (now.t - ref.t >= kEtaWindowS && now.done - ref.done >= kEtaMinJobs)
      return EtaSeconds(now.done - ref.done, now.t - ref.t, total - now.done);
  }
  return -1;
}

double SteadySeconds() {
  return std::chrono::duration<double>(Clock::now().time_since_epoch()).count();
}

std::string EtaText(int seconds) {
  if (seconds < 60) return "less than a minute left";
  if (seconds >= kEtaMaxS) return "more than 90 minutes left";  // EtaSeconds' cap: the true time may be far longer
  const int minutes = (seconds + 30) / 60;
  return "about " + std::to_string(minutes) + (minutes == 1 ? " minute left" : " minutes left");
}

static double StepFraction(const Progress& p) {
  switch (p.step) {
    case Progress::Step::kDisc:
      return p.disc_total ? std::min(1.0, double(p.disc_done) / double(p.disc_total)) : 0.0;
    case Progress::Step::kDownload:
    case Progress::Step::kUnpack:
      return p.get_total ? std::min(1.0, double(p.get_done) / double(p.get_total)) : 0.0;
    case Progress::Step::kImporter:
      if (p.phase == "converting" || p.phase == "stages") {
        return p.total > 0 ? std::min(1.0, double(p.done) / double(p.total)) : 0.0;
      }
      if (p.phase == "planning" || p.phase == "writing" || p.phase == "ready") return 1.0;
      return 0.0;
    default:
      return 0.0;
  }
}

double ProgressFraction(const Progress& p) { return p.from + (p.to - p.from) * StepFraction(p); }

std::string FormatMB(uint64_t bytes) {
  const uint64_t mb = (bytes >> 20) + ((bytes & ((uint64_t(1) << 20) - 1)) ? 1 : 0);
  return std::to_string(mb) + " MB";
}

std::string_view OutcomeName(Outcome outcome) {
  switch (outcome) {
    case Outcome::kRunning:
      return "kRunning";
    case Outcome::kReady:
      return "kReady";
    case Outcome::kCancelled:
      return "kCancelled";
    case Outcome::kWrongDoa2u:
      return "kWrongDoa2u";
    case Outcome::kGameFilesDiffer:
      return "kGameFilesDiffer";
    case Outcome::kNoSpace:
      return "kNoSpace";
    case Outcome::kNoWriteAccess:
      return "kNoWriteAccess";
    case Outcome::kReadError:
      return "kReadError";
    case Outcome::kMissingImporter:
      return "kMissingImporter";
    case Outcome::kUnsupported:
      return "kUnsupported";
    case Outcome::kAsciiLimit:
      return "kAsciiLimit";
    case Outcome::kFailed:
      return "kFailed";
    case Outcome::kDownloadFailed:
      return "kDownloadFailed";
    case Outcome::kUnpackFailed:
      return "kUnpackFailed";
    case Outcome::kKeptInstalled:
      return "kKeptInstalled";
    case Outcome::kNotRun:
      return "kNotRun";
  }
  return "kUnknown";
}

JobRequest BuildRequest(const fs::path& exe_folder, const fs::path& user_data, const fs::path& game_root,
                        const fs::path& doa2u_folder, const fs::path& log) {
  JobRequest r;
  r.exe = PythonExe(exe_folder);
  r.cwd = exe_folder / "doa2u" / "importer";
  r.log = log;
#if defined(_WIN32)
  const fs::path probe_exe = (exe_folder / "dead_or_alive_4.exe").make_preferred();
#else
  const fs::path probe_exe = (exe_folder / "dead_or_alive_4").make_preferred();
#endif
  r.args = {L"-X",          L"utf8",
            L"-E",          L"-s",
            L"-B",          L"-m",
            L"doa2u_importer", L"import",
            L"--user-data", user_data.wstring(),
            L"--engine",    (exe_folder / "doa2u" / "engine").wstring(),
            L"--game",      game_root.wstring(),
            L"--doa2u",     doa2u_folder.wstring(),
            L"--probe-exe", probe_exe.wstring(),
            L"--from-game", L"--progress"};
  return r;
}

JobRequest BuildStageRequest(const fs::path& exe_folder, const fs::path& user_data, const fs::path& game_root,
                             const fs::path& doa2u_folder, const fs::path& log) {
  JobRequest r;
  r.exe = PythonExe(exe_folder);
  r.cwd = exe_folder / "doa2u" / "importer";
  r.log = log;
  r.args = {L"-X", L"utf8", L"-E", L"-s", L"-B", L"-m", L"doa2u_importer", L"stages",
            L"--user-data", user_data.wstring(), L"--game", game_root.wstring()};
  if (doa2u_folder.empty()) {
    r.args.push_back(L"--from-kept");
  } else {
    r.args.insert(r.args.end(), {L"--doa2u", doa2u_folder.wstring()});
  }
  r.args.insert(r.args.end(), {L"--from-game", L"--progress"});
  return r;
}

// Decide's file (R-PF3). make_preferred: the native string goes to CreateProcessW and the log, so on Windows it holds no
// '/' (kPythonRel's), which a "\\?\" exe folder would read as part of a name (T3-m1).
fs::path PythonExe(const fs::path& exe_folder) {
  return (exe_folder / doa2u_importer::kFolder / PathFromUtf8(doa2u_importer::kPythonRel)).make_preferred();
}

fs::path DiscFolder(const fs::path& user_data) { return user_data / "costumes_work" / "doa2u-disc"; }

namespace {

constexpr uint64_t kVersionBytes = 4096;  // a version stands within these of its file
constexpr std::string_view kLibraryKey = "\"library_version\"", kConversionKey = "\"conversion_version\"";

// `"<key>": <digits>` of a version file's text (plan-check B2); `key` with its quotes.
std::optional<int> VersionNumber(const std::string& text, std::string_view key) {
  size_t i = text.find(key);
  if (i == std::string::npos) return std::nullopt;
  i += key.size();
  const auto spaces = [&] {
    while (i < text.size() && (text[i] == ' ' || text[i] == '\t')) ++i;
  };
  spaces();
  if (i >= text.size() || text[i] != ':') return std::nullopt;
  ++i;
  spaces();
  const size_t start = i;
  while (i < text.size() && text[i] >= '0' && text[i] <= '9') ++i;
  const size_t digits = i - start;
  if (digits == 0 || digits > 9) return std::nullopt;
  return std::stoi(text.substr(start, digits));
}

}  // namespace

std::optional<int> ReadLibraryVersion(const fs::path& file) {
  return VersionNumber(ReadNow(file, kVersionBytes).bytes, kLibraryKey);
}

std::optional<int> ReadConversionVersion(const fs::path& file) {
  return VersionNumber(ReadNow(file, kVersionBytes).bytes, kConversionKey);
}

fs::path InstalledVersionFile(const fs::path& user_data) {
  return user_data / "costumes" / "doa2u" / "doa2u-import.json";
}

fs::path BundledVersionFile(const fs::path& exe_folder) {
  return exe_folder / "doa2u" / "importer" / "doa2u_importer" / "data" / "version.json";
}

std::string ReimportNote(const fs::path& user_data, const fs::path& exe_folder, std::optional<int> pin_library_version,
                         std::optional<int> pin_conversion_version) {
  return ReimportNoteFor(InstalledVersionFile(user_data), BundledVersionFile(exe_folder), pin_library_version,
                         pin_conversion_version)
             ? std::string(kReimportLine)
             : std::string();
}

bool ReimportNoteFor(const fs::path& installed_file, const fs::path& bundled_file,
                     std::optional<int> pin_library_version, std::optional<int> pin_conversion_version) {
  const std::optional<int> installed = ReadLibraryVersion(installed_file);
  if (!installed) return false;
  const std::optional<int> library = pin_library_version ? pin_library_version : ReadLibraryVersion(bundled_file);  // P10
  if (library && *installed < *library) return true;
  const std::optional<int> conversion =
      pin_conversion_version ? pin_conversion_version : ReadConversionVersion(bundled_file);
  return conversion && ReadConversionVersion(installed_file).value_or(0) < *conversion;
}

std::optional<int> PinConversionVersion(const fs::path& exe_folder, const std::optional<doa2u_importer::Pin>& pin) {
  if (!pin || pin->conversion_version <= 0) return std::nullopt;
  if (doa2u_importer::Decide(exe_folder, pin) != doa2u_importer::Need::kDownload) return std::nullopt;
  return pin->conversion_version;
}

// ---- What an import need not make again -------------------------------------------------------------------------------
fs::path BundledStagesFile(const fs::path& exe_folder) {
  return exe_folder / "doa2u" / "importer" / "doa2u_importer" / "data" / "expected_stages.json";
}

NextVersions VersionsOfNextImport(const fs::path& exe_folder, const std::optional<doa2u_importer::Pin>& pin) {
  const auto known = [](int version) { return version > 0 ? std::optional(version) : std::nullopt; };
  if (doa2u_importer::Decide(exe_folder, pin) == doa2u_importer::Need::kDownload) {
    return {known(pin->library_version), known(pin->conversion_version), known(pin->stages_version)};
  }
  const fs::path file = BundledVersionFile(exe_folder), stages_file = BundledStagesFile(exe_folder);
  const FileText text = ReadNow(file, kVersionBytes), stages_text = ReadNow(stages_file, kVersionBytes);
  return {pin ? known(pin->library_version) : VersionNumber(text.bytes, kLibraryKey), VersionNumber(text.bytes, kConversionKey),
          VersionNumber(stages_text.bytes, "\"stages_version\""),
          text.state == LibraryState::kUnread ? Utf8(file) : std::string(),
          stages_text.state == LibraryState::kUnread ? Utf8(stages_file) : std::string()};
}

InUse FindInUse(const SwapGame& game, const fs::path& user_data) {
  const std::string id = game.id, root = game.root;
  const fs::path work = user_data / (root + "_work");
  for (const char* name : {"", ".finished"}) {
    const fs::path folder = work / (id + (*name ? name : ".new")), marker = work / (id + name + ".ready");
    const FileText mark = ReadNow(marker, 200), manifest = ReadNow(folder / "manifest.txt");
    if (mark.state == LibraryState::kDamaged || manifest.state == LibraryState::kDamaged) continue;
    if (mark.state == LibraryState::kUnread) return {folder, true, Utf8(marker)};
    if (manifest.state == LibraryState::kUnread) return {folder, true, Utf8(folder / "manifest.txt")};
    // MarkerMatches, on the bytes just read
    if (mark.bytes.substr(0, mark.bytes.find('\n')) == gamefiles::Sha1Hex(manifest.bytes.data(), manifest.bytes.size())) {
      return {folder, true, {}};
    }
  }
  return {user_data / root / id, false, {}};
}

namespace {

// What a costume manifest names, to compare with what its import's report says of it. nullopt: a damaged line.
struct ManifestCounts {
  std::set<std::string> files;
  uint64_t outfits = 0, parts = 0, packages = 0;
};
std::optional<ManifestCounts> CountManifest(const std::string& manifest) {
  ManifestCounts out;
  uint64_t bodies = 0, wanted = 0;
  std::istringstream lines(manifest);
  for (std::string line; std::getline(lines, line);) {
    std::istringstream words(line);
    const std::vector<std::string> w{std::istream_iterator<std::string>(words), {}};
    if (w.empty()) continue;
    if (w[0] == "file") {
      const bool good = w.size() == 4 && w[2].find_first_not_of("0123456789") == std::string::npos && w[3].size() == 40 &&
                        w[3].find_first_not_of("0123456789abcdef") == std::string::npos;
      if (!good) return std::nullopt;
      out.files.insert(w[1]);
    } else if (w[0] == "outfit") {  // outfit <character> <label> <bodies> <parts>
      if (w.size() != 5 || w[3].size() != 1 || w[3][0] < '1' || w[3][0] > '4') return std::nullopt;
      ++out.outfits;
      wanted += uint64_t(w[3][0] - '0');
    } else if (w[0] == "body") {
      ++bodies;
    } else if (w[0] == "part") {
      ++out.parts;
    } else if (w[0] == "package") {
      ++out.packages;
    }
  }
  if (bodies != wanted) return std::nullopt;
  return out;
}

// Notes the first of the files that could not be read.
void Note(std::string& unread, const std::string& file) {
  if (unread.empty()) unread = file;
}

// Whether the import that wrote this library left nothing out, by its report (CostumesCurrent).
Current ImportedComplete(const fs::path& user_data, const std::string& manifest) {
  const std::optional<ManifestCounts> have = CountManifest(manifest);
  if (!have || have->files.empty()) return {};
  bool found = false;
  std::string unread;
  std::error_code ec;
  const fs::path work = user_data / "costumes_work";
  fs::directory_iterator it(work, ec);
  if (ec == std::errc::no_such_file_or_directory) return {};
  for (const fs::directory_iterator end; !ec && it != end; it.increment(ec)) {
    const std::optional<std::string> name = TryUtf8(it->path().filename());
    if (!name || !name->starts_with("doa2u-import-") || !name->ends_with(".json")) continue;
    const FileText text = ReadNow(it->path());
    if (text.state == LibraryState::kUnread) Note(unread, Utf8(it->path()));
    const std::optional<ImportReport> report = ReadReport(text.bytes);
    if (!report || report->result != "ready" || report->manifest_bytes != manifest.size() || report->files != have->files ||
        report->outfits != have->outfits || report->parts != have->parts || report->packages != have->packages) {
      continue;
    }
    if (report->failures.any()) return {};
    found = true;
  }
  if (found) return {true, {}};
  if (ec) Note(unread, Utf8(work));
  return {false, unread};
}

}  // namespace

Current CostumesCurrent(const fs::path& user_data, const NextVersions& next) {
  const InUse library = FindInUse(kSwapGame, user_data);
  std::string unread = library.unread;
  const fs::path path = library.folder / "manifest.txt", version_path = library.folder / "doa2u-import.json";
  const FileText manifest = ReadNow(path), version = ReadNow(version_path, kVersionBytes);
  if (manifest.state == LibraryState::kDamaged) return {};
  if (manifest.state == LibraryState::kUnread) Note(unread, Utf8(path));
  if (next.costumes_unread.empty()) {
    if (!next.library || !next.conversion) return {};
  } else {
    Note(unread, next.costumes_unread);
  }
  if (version.state == LibraryState::kUnread) {
    Note(unread, Utf8(version_path));
  } else if (VersionNumber(version.bytes, kLibraryKey).value_or(-1) < next.library.value_or(0) ||
             VersionNumber(version.bytes, kConversionKey).value_or(-1) < next.conversion.value_or(0)) {
    return {};
  }
  if (manifest.state == LibraryState::kWhole) {
    const Current complete = ImportedComplete(user_data, manifest.bytes);
    if (complete.due()) return {};
    if (!complete) Note(unread, complete.unread);
  }
  return {unread.empty(), unread};
}

Current StagesCurrent(const fs::path& user_data, const NextVersions& next) {
  const InUse set = FindInUse(kStageSwap, user_data);
  const fs::path path = set.folder / "manifest.txt";
  const FileText text = ReadNow(path, uint64_t(1) << 20);  // a real one has less than 3000 bytes
  if (text.state == LibraryState::kDamaged) return {};
  if (text.state == LibraryState::kUnread) return {false, set.unread.empty() ? Utf8(path) : set.unread};
  const doa2u_stages::StageManifest manifest = doa2u_stages::ReadStageManifest(text.bytes);
  if (!manifest.problems.empty() || manifest.stages.size() != doa2u_stages::kStageNames.size()) return {};
  using Stage = doa2u_stages::StageManifest::Stage;
  const bool complete = std::all_of(manifest.stages.begin(), manifest.stages.end(), [](const Stage& stage) {
    const auto listed = [&](std::string_view file) {
      return std::any_of(stage.files.begin(), stage.files.end(),
                         [&](const LibraryFile& f) { return f.name == stage.name + "." + std::string(file); });
    };
    return listed(doa2u_stages::kTextures) && listed(doa2u_stages::kData) && listed(doa2u_stages::kMotion);
  });
  if (!complete) return {};
  std::string unread = set.unread;
  if (!next.stages_unread.empty()) {
    Note(unread, next.stages_unread);
  } else if (!next.stages || manifest.stages_version < *next.stages) {
    return {};
  }
  return {unread.empty(), unread};
}

namespace {

// Whether an import kept its DOA2U files in this folder and they are as it wrote them (ReadyToUpscale).
Current KeptWhole(const fs::path& folder, bool contents, const std::function<bool()>& cancelled) {
  // kept.py's ENTRIES and XBE, which takes no other list
  static const std::set<std::string> kNames = {"DOA2.xbe",      "env_BC.wva",   "env_GL.wva",    "env_SEA.wva",  "pdg01.cat",
                                               "pdg01.xpr",     "sBC_dat.bin",  "sGL1_dat.bin",  "sGL2_dat.bin", "sSEA_dat.bin",
                                               "stage_BC.xpr",  "stage_GL1.xpr", "stage_GL2.xpr", "stage_SEA.xpr"};
  const fs::path path = folder / "sources.txt";
  const FileText list = ReadNow(path, uint64_t(1) << 20);  // a real one has less than 1000 bytes
  if (list.state == LibraryState::kDamaged) return {};
  if (list.state == LibraryState::kUnread) return {false, Utf8(path)};
  std::vector<LibraryFile> files;
  std::set<std::string> names;
  std::istringstream lines(list.bytes);
  for (std::string line; std::getline(lines, line);) {
    std::optional<LibraryFile> file = ReadFileLine(line);
    if (!file || lines.eof()) return {};  // eof: a last line without its line feed
    if (line != "file " + file->name + " " + std::to_string(file->size) + " " + file->sha1) return {};  // kept.py is as strict
    names.insert(file->name);
    files.push_back(std::move(*file));
  }
  if (files.size() != kNames.size() || names != kNames) return {};
  std::string unread;
  for (const auto problem_of : {SizeProblem, ContentProblem}) {
    if (problem_of == ContentProblem && !contents) break;
    for (const LibraryFile& file : files) {
      if (cancelled && cancelled()) return {};
      LibraryState state = LibraryState::kWhole;
      problem_of(folder, file, &state);
      if (state == LibraryState::kDamaged) return {};
      if (state == LibraryState::kUnread) Note(unread, Utf8(folder / file.name));
    }
  }
  return {unread.empty(), unread};
}

// {stage: its fingerprint} of upscale.py's list. Empty when it is damaged, which upscale.py takes for none too.
std::vector<std::pair<std::string, std::string>> GivenUp(const std::string& text) {
  std::vector<std::pair<std::string, std::string>> out;
  JsonReader json(text);
  const bool ok = json.Object([&](const std::string& key) {
    if (key != "stages" || json.Peek() != '{') return json.Skip();
    return json.Object([&](const std::string& stage) {
      std::string fingerprint;
      bool first = true;
      const bool read = json.Array([&] {
        const bool wanted = first && json.Peek() == '"';
        first = false;
        return wanted ? json.String(&fingerprint) : json.Skip();
      });
      out.emplace_back(stage, fingerprint);
      return read;
    });
  });
  if (!ok) out.clear();
  return out;
}

}  // namespace

Current ReadyToUpscale(const fs::path& user_data, bool contents, const std::function<bool()>& cancelled) {
  const FileText text = ReadNow(FindInUse(kStageSwap, user_data).folder / "manifest.txt", uint64_t(1) << 20);
  const doa2u_stages::StageManifest manifest = doa2u_stages::ReadStageManifest(text.bytes);
  std::set<std::pair<std::string, std::string>> without;  // the stages without upscaled textures, with their fingerprints
  for (const doa2u_stages::StageManifest::Stage& stage : manifest.stages) {
    const std::string upscaled = stage.name + "." + std::string(doa2u_stages::kUpscaledTextures);
    if (std::none_of(stage.files.begin(), stage.files.end(), [&](const LibraryFile& f) { return f.name == upscaled; })) {
      without.emplace(stage.name, stage.fingerprint);
    }
  }
  if (without.empty()) return {true, {}};
  const fs::path work = user_data / "stages_work", list = work / "doa2u-upscale-failed.json";
  const FileText failed = ReadNow(list, uint64_t(1) << 20);
  for (const auto& stage : GivenUp(failed.bytes)) {
    if (without.contains(stage)) return {};
  }
  Current kept = KeptWhole(work / "sources", contents, cancelled);
  if (kept && failed.state == LibraryState::kUnread) return {false, Utf8(list)};
  return kept;
}

Section ReadSection(const fs::path& user_data, const fs::path& exe_folder, const std::optional<doa2u_importer::Pin>& pin,
                    const AtStart& at_start, const Answered& answered) {
  Section out;
  // what a run has made or found whole since is not what the game saw at its start
  if (!answered.costumes) out.swap_problem = at_start.swap_problem;
  if (!answered.stages) out.stages_swap_problem = at_start.stages_swap_problem;
  out.needs_disc = answered.needs_disc;
  const NextVersions next = VersionsOfNextImport(exe_folder, pin);
  const InUse costumes = FindInUse(kSwapGame, user_data), stages = FindInUse(kStageSwap, user_data);
  out.costumes_wait = costumes.waits;
  out.stages_wait = stages.waits;
  out.costumes = costumes.waits || FileThere(costumes.folder / "manifest.txt") != LibraryState::kDamaged;
  out.kept_files = FileThere(user_data / "stages_work" / "sources" / "sources.txt") != LibraryState::kDamaged;
  if (!costumes.waits) {
    out.reimport_note = ReimportNote(user_data, exe_folder, pin ? std::optional(pin->library_version) : std::nullopt,
                                     PinConversionVersion(exe_folder, pin));
  }
  if (at_start.custom_stages || !next.stages) return out;
  if (StagesCurrent(user_data, next).due()) {
    const FileText text = ReadNow(stages.folder / "manifest.txt", uint64_t(1) << 20);
    const doa2u_stages::StageManifest manifest = doa2u_stages::ReadStageManifest(text.bytes);
    if (text.state == LibraryState::kDamaged) {
      out.stages = Section::Stages::kNone;
    } else if (!manifest.problems.empty()) {
      out.stages = Section::Stages::kDamaged;
    } else if (manifest.stages.size() < doa2u_stages::kStageNames.size()) {
      out.stages = Section::Stages::kIncomplete;
    } else {
      out.stages = manifest.stages_version < *next.stages ? Section::Stages::kOlder : Section::Stages::kDamaged;
    }
  } else if (at_start.stages_damaged && !answered.stages && !stages.waits) {
    out.stages = Section::Stages::kNotUsable;
  }
  return out;
}

bool UpdateOffered(const Section& section) {
  return section.stages != Section::Stages::kFine && section.kept_files && !section.needs_disc;
}

std::vector<std::string> SectionNotes(const Section& section, const Result* result) {
  using Stages = Section::Stages;
  std::vector<std::string> notes;
  for (const std::string& problem : {section.swap_problem, section.stages_swap_problem}) {
    if (!problem.empty()) notes.push_back(problem);
  }
  if (!section.reimport_note.empty() && !(result && result->restart_needed)) notes.push_back(section.reimport_note);
  if (result) return notes;
  // What is wrong with the stages, and what helps. The kept files may be damaged, or those of an incomplete copy, so nothing says
  // that the update will do: another import is named beside it.
  const auto stages = [&](const std::string& what, const char* import_again, const char* from = "") {
    notes.push_back(what + (UpdateOffered(section) ? " Update them, or import again" + std::string(from) + "." : import_again));
  };
  switch (section.stages) {
    case Stages::kFine:
      break;
    case Stages::kNone:
      if (section.kept_files) {
        stages("The DOA2U stages are missing.", " Import again to add them.");
      } else if (section.costumes) {
        // kReimportLine asks for the costumes to be made again, so no word that they stay
        notes.emplace_back(section.reimport_note.empty() ? kNewStagesLine : kNewStagesOlderLine);
      }
      break;
    case Stages::kIncomplete:
      stages("Not all three DOA2U stages are there.", " Import again from a complete DOA2U copy to get them all.",
             " from a complete DOA2U copy");
      break;
    case Stages::kOlder:
      stages("There is a newer version of the DOA2U stages.", " Import again to get it.");
      break;
    case Stages::kDamaged:
    case Stages::kNotUsable:
      if (!section.stages_swap_problem.empty()) break;  // it is about the same files
      stages(section.stages == Stages::kDamaged ? "A file of the DOA2U stages is damaged."
                                                : "A file of the DOA2U stages could not be read, or is damaged.",
             " Import again to repair them.");
      break;
  }
  // a swap problem says itself why its own kind waits
  if ((section.costumes_wait && section.swap_problem.empty()) || (section.stages_wait && section.stages_swap_problem.empty())) {
    notes.emplace_back(kRestartEarlierLine);
  }
  return notes;
}

StartupDoa2u DecideStartup(bool lobby, bool pending, bool first_run_shown) {
  return {lobby && pending && !first_run_shown};
}

bool StartAllowed(bool lobby) { return lobby; }

// ---- Flow --------------------------------------------------------------------------------------------------------------
Flow::Flow(Effects effects) : fx_(std::move(effects)), token_(std::make_shared<Token>()) { token_->flow = this; }

Flow::~Flow() {
  token_->flow = nullptr;
  token_.reset();  // a posted callback that runs from now on finds no token; nothing is cancelled
}

void Flow::Log(const std::string& line) const {
  if (fx_.log) fx_.log("doa2u: " + line);
}

void Flow::ChooseImage() {
  if (busy() || !fx_.pick_iso) return;
  const auto picked = fx_.pick_iso(last_dir_);
  if (!picked) return;
  source_ = *picked;
  last_dir_ = picked->parent_path();
}

void Flow::ChooseFolder() {
  if (busy() || !fx_.pick_folder) return;
  const auto picked = fx_.pick_folder(last_dir_);
  if (!picked) return;
  source_ = *picked;
  last_dir_ = *picked;
}

void Flow::SetSource(const fs::path& source) {
  if (busy()) return;
  source_ = source;
  std::error_code ec;
  last_dir_ = fs::is_directory(source, ec) ? source : source.parent_path();
}

void Flow::SetLastDir(const fs::path& dir) {
  if (busy()) return;
  last_dir_ = dir;
}

void Flow::Clear() {
  if (busy()) return;
  source_.clear();
}

void Flow::Back() {
  if (stage_ != Stage::kResult) return;
  stage_ = Stage::kChoose;
  result_.reset();
  progress_ = {};
  convert_samples_.clear();  // the time-left estimate starts again with the next converting step
}

void Flow::Finish(Result r) {
  const bool costumes_settled = !want_costumes_ || r.outcome == Outcome::kReady || r.costumes_current;
  const bool stages_settled = !want_stages_ || (r.stages && StageSettled(*r.stages));
  const bool settled = !update_ && costumes_settled && stages_settled;
  if (settled && fx_.save_pending) {
    const std::string err = fx_.save_pending(false);
    if (!err.empty()) Log("could not clear the pending flag: " + err);
  }
  Log("result " + std::string(OutcomeName(r.outcome)) + (r.detail.empty() ? std::string() : ": " + r.detail));
  if (r.costumes_current) Log("the costumes are current: they were not made again");
  if (r.stages) {
    std::string line = "stages " + std::string(StageStateName(r.stages->state));
    if (!r.stages->code.empty()) line += " " + r.stages->code;
    if (!r.stages->detail.empty()) line += ": " + r.stages->detail;
    for (const std::string& name : r.stages->failed) line += ", " + name + " failed";
    Log(line);
  }
  if (r.outcome == Outcome::kReady || r.costumes_current) answered_.costumes = true;
  if (r.stages) {
    using State = StageResult::State;
    const State state = r.stages->state;
    if (Waits(*r.stages) || state == State::kCurrent) answered_.stages = true;
    if (r.stages->needs_disc) answered_.needs_disc = true;
    // not after kPartial: the files that failed may still be the kept ones
    if (state == State::kOk || state == State::kCurrent) answered_.needs_disc = false;
  }
  result_ = std::move(r);
  stage_ = Stage::kResult;
  ++results_;
  download_note_.reset();  // P11: the note is read again (a download that ended kReady makes it "")
}

bool Flow::Start(const fs::path& game_root, const fs::path& user_data, const fs::path& exe_folder,
                 bool want_costumes, bool want_stages) {
  if (!busy()) {
    update_ = false;
    want_costumes_ = want_costumes;
    want_stages_ = want_stages;
  }
  return Begin(game_root, user_data, exe_folder);
}

bool Flow::StartStageUpdate(const fs::path& game_root, const fs::path& user_data, const fs::path& exe_folder) {
  if (!busy()) {
    update_ = true;
    want_costumes_ = false;
    want_stages_ = true;
  }
  return Begin(game_root, user_data, exe_folder);
}

bool Flow::Begin(const fs::path& game_root, const fs::path& user_data, const fs::path& exe_folder) {
  const auto refuse = [&](std::string text) {
    Log("start refused: " + text);
    refusal_ = std::move(text);
    return false;
  };
  if (busy()) return refuse(std::string(kBusyText));
  if (shut_down_) return refuse("the game is closing");
  if (!update_ && !want_costumes_ && !want_stages_) return refuse("nothing selected to import");
  if (!update_ && source_.empty()) return refuse("no DOA2U folder or disc image chosen");
  refusal_.clear();
  result_.reset();
  progress_ = {};
  convert_samples_.clear();  // the time-left estimate starts again with the next converting step
  cancel_sent_ = false;
  run_.reset();
  game_root_ = game_root;
  user_data_ = user_data;
  exe_folder_ = exe_folder;
  std::error_code ec;
  image_ = !update_ && !fs::is_directory(source_, ec);
  Log("start " + (update_ ? std::string("the stages again from the kept files")
                          : Utf8(source_) + (image_ ? " (disc image)" : " (folder)")) +
      " -> " + Utf8(user_data));

  if (!fx_.windows) {
    Finish(Make(Outcome::kUnsupported));
    return true;
  }
  // The importer (spec 4.3's table): Start decides here (P15) whether a download is due; the worker's GetImporter
  // reads it again under the folder lock (FR-2) and downloads nothing when the importer is in place by then.
  need_ = doa2u_importer::Decide(exe_folder, fx_.pin);
  if (need_ == doa2u_importer::Need::kMissing) {  // self-built only
    Finish(Make(Outcome::kMissingImporter, Utf8(PythonExe(exe_folder))));
    return true;
  }
  FindDue();
  if (!costumes_due_ && !stages_due_) {
    Log("nothing is due by the versions");
  } else if (need_ == doa2u_importer::Need::kDownload) {
    Log("the importer is downloaded first: " + fx_.pin->name);
    const fs::path download = exe_folder / doa2u_importer::kDownloadFolder;
    std::error_code ec_dl, ec_is;
    fs::create_directories(download, ec_dl);
    if (ec_dl || !fs::is_directory(download, ec_is)) {
      Finish(Make(Outcome::kNoWriteAccess,
                  Utf8(exe_folder) + ": " + (ec_dl ? ec_dl.message() : std::string("the download folder was not made"))));
      return true;
    }
  } else {
    Log(fx_.pin ? "the importer in place matches this release" : "self-built: the importer in place is used as is");
  }
  const fs::path work = user_data / "costumes_work";
  std::error_code ec_make, ec_dir;
  fs::create_directories(work, ec_make);
  if (ec_make || !fs::is_directory(work, ec_dir)) {
    Finish(Make(Outcome::kNoWriteAccess, Utf8(work) + (ec_make ? ": " + ec_make.message() : std::string())));
    return true;
  }
  disc_bytes_ = 0;
  if (image_) {
    const std::optional<uint64_t> bytes = fx_.disc_bytes ? fx_.disc_bytes(source_) : std::nullopt;
    disc_bytes_ = bytes.value_or(kDiscExtractBytes);
    Log("the disc extract writes " + FormatMB(disc_bytes_) + (bytes ? "" : " at most (its size is not known)"));
  }
  if (!SpaceOk()) return true;

  if (!update_ && fx_.save_pending) {
    const std::string err = fx_.save_pending(true);
    if (!err.empty()) Log("could not save the pending flag (starting anyway): " + err);
  }
  if (!update_ && fx_.save_source) {
    const std::string err = fx_.save_source(source_);
    if (!err.empty()) Log("could not save the source: " + err);
  }
  stage_ = Stage::kQueued;
  if (fx_.swap_done && !fx_.swap_done()) {
    Log("queued: waits for the swap at start");
    return true;
  }
  Launch();
  return true;
}

void Flow::Tick() {
  if (stage_ != Stage::kQueued || shut_down_) return;
  if (fx_.swap_done && !fx_.swap_done()) return;
  FindDue();               // the swap at start has moved what waited
  if (!SpaceOk()) return;  // checked again: the queue may have waited while X2 wrote (OP6); pending stays set
  Launch();
}

void Flow::FindDue() {
  const NextVersions next = VersionsOfNextImport(exe_folder_, fx_.pin);
  Current costumes, stages;
  if (want_costumes_) costumes = CostumesCurrent(user_data_, next);
  if (want_stages_) stages = StagesCurrent(user_data_, next);
  for_upscaling_ = want_stages_ && !update_ && !stages.due() && (!fx_.wants_upscaled || fx_.wants_upscaled());
  if (for_upscaling_) {
    stages = With(std::move(stages), ReadyToUpscale(user_data_, false));
    if (stages.due()) Log(std::string(kForUpscaling));
  }
  costumes_due_ = want_costumes_ && costumes.due();
  stages_due_ = want_stages_ && stages.due();
  costumes_unread_ = want_costumes_ ? std::move(costumes.unread) : std::string();
  stages_unread_ = want_stages_ ? std::move(stages.unread) : std::string();
}

bool Flow::SpaceOk() {
  if (!costumes_due_ && !stages_due_) return true;
  uint64_t need = (costumes_due_ ? kImportPeakBytes : 0) + (stages_due_ ? kStagePeakBytes : 0) + disc_bytes_;
  uint64_t game_need = 0;  // the importer download on the game folder's drive (spec 4.4)
  if (need_ == doa2u_importer::Need::kDownload && fx_.pin) game_need = fx_.pin->zip_bytes + fx_.pin->unpacked_bytes;
  const bool same_drive = game_need > 0 && doa2u_importer::SameDrive(user_data_, exe_folder_);
  if (same_drive) need += game_need;  // one drive: the two needs add up, one check
  // false after Finish(kNoSpace); true when there is room or the free size is unknown
  const auto check = [&](const fs::path& folder, uint64_t bytes, bool name_folder) {
    std::optional<uint64_t> free;
    if (fx_.free_bytes) {
      free = fx_.free_bytes(folder);
    } else {
      std::error_code ec_space;
      const fs::space_info info = fs::space(folder, ec_space);
      if (!ec_space) free = info.available;
    }
    if (!free) {
      Log("free space unknown" + (name_folder ? " in " + Utf8(folder) : std::string()) + ": the check is skipped");
      return true;
    }
    if (*free >= bytes) return true;
    Result r = Make(Outcome::kNoSpace);
    r.bytes_needed = bytes;
    r.bytes_free = *free;
    if (name_folder) r.space_folder = folder;  // P7
    Finish(std::move(r));
    return false;
  };
  if (!check(user_data_, need, false)) return false;
  if (game_need > 0 && !same_drive) return check(exe_folder_, game_need, true);
  return true;
}

void Flow::Launch() {
  if (!fx_.run_async) {
    Finish(Make(Outcome::kFailed, "the import cannot run in the background"));
    return;
  }
  auto run = std::make_shared<Run>();
  run->post = fx_.post;
  run->start_job = fx_.start_job;
  run->extract_disc = fx_.extract_disc;
  run->get_importer = fx_.get_importer;
  run->stop_upscaler = fx_.stop_upscaler;
  run->download = need_ == doa2u_importer::Need::kDownload && fx_.pin.has_value();
  if (run->download) run->pin = *fx_.pin;
  run->poll_ms = std::max(1, fx_.poll_ms);
  run->exe_folder = exe_folder_;
  run->user_data = user_data_;
  run->game_root = game_root_;
  if (!update_) run->source = source_;
  run->image = image_;
  run->update = update_;
  run->want_costumes = want_costumes_;
  run->want_stages = want_stages_;
  run->costumes = costumes_due_;
  run->stages = stages_due_;
  run->for_upscaling = for_upscaling_;
  run->costumes_unread = costumes_unread_;
  run->stages_unread = stages_unread_;
  run->token = token_;
  const std::string stamp = fx_.stamp ? fx_.stamp() : LocalStampNow();
  run->log = user_data_ / "costumes_work" / ("doa2u-import-" + stamp + ".log");
  run->stage_log = user_data_ / "costumes_work" / ("doa2u-stages-" + stamp + ".log");
  run_ = run;
  stage_ = Stage::kRunning;  // before run_async: an inline run_async finishes the whole import in there
  progress_ = {};
  convert_samples_.clear();  // the time-left estimate starts again with the next converting step
  fx_.run_async([run] { FlowBridge::Work(run); });
}

void Flow::Cancel() {
  if (stage_ == Stage::kQueued) {
    Log("cancel requested before the import ran");
    Finish(Make(Outcome::kCancelled));
    return;
  }
  if (stage_ != Stage::kRunning || !run_ || cancel_sent_) return;
  cancel_sent_ = true;
  Log("cancel requested");
  run_->cancel = true;
}

bool Flow::Shutdown(std::chrono::milliseconds bound) {
  shut_down_ = true;
  const std::shared_ptr<Run> run = run_;
  if (!run) return true;
  run->cancel = true;
  const Clock::time_point deadline = Clock::now() + bound;
  bool done = false;
  {
    std::unique_lock<std::mutex> lock(run->m);
    while (!run->finished) {
      if (run->job) run->job->Kill();
      const Clock::time_point now = Clock::now();
      if (now >= deadline) break;
      run->cv.wait_until(lock, std::min(deadline, now + kShutdownKillEvery));
    }
    done = run->finished;
    if (!done) run->abandoned = true;  // under m: no post can be in flight past this point
  }
  Log(done ? "shutdown: the import has stopped" : "shutdown: the import's worker is still running");
  return done;
}

void Flow::OnProgress(const Run* run, const Progress& p) {
  if (stage_ != Stage::kRunning || run != run_.get()) return;
  if (p.step != progress_.step || p.phase != progress_.phase) Log("phase " + ProgressText(p));  // p: no estimate
  progress_ = p;
  progress_.eta_s = -1;
  if (p.step == Progress::Step::kImporter && p.phase == "converting" && p.total > 0) {
    convert_samples_.push_back({fx_.now_s ? fx_.now_s() : SteadySeconds(), p.done});
    progress_.eta_s = EtaFromSamples(convert_samples_, p.total);
  }
}

void Flow::OnResult(const Run* run, Result r) {
  if (stage_ != Stage::kRunning || run != run_.get()) return;
  Finish(std::move(r));
}

std::vector<std::string> Flow::ResultLines() const {
  if (stage_ != Stage::kResult || !result_) return {};
  return ResultLinesFor(*result_, user_data_);
}

std::vector<ResultLine> Flow::ResultScreen() const {
  if (stage_ != Stage::kResult || !result_) return {};
  return ResultScreenFor(*result_, user_data_);
}

const std::string& Flow::DownloadNote() {
  // T4-m2: never on a non-Windows exe, whose Start ends in kUnsupported and whose section is drawn disabled
  if (!download_note_) download_note_ = fx_.windows ? doa2u_importer::DownloadNote(fx_.exe_folder, fx_.pin) : "";
  return *download_note_;
}

bool Flow::back_offered() const {
  return stage_ == Stage::kResult && result_ && !(EndedWell(*result_) && result_->restart_needed);
}

bool Flow::can_retry() const {
  if (stage_ != Stage::kResult || !result_) return false;
  switch (result_->outcome) {
    case Outcome::kUnsupported:
    case Outcome::kMissingImporter:
      return false;
    default:
      return !EndedWell(*result_);
  }
}

}  // namespace doa4::doa2u_import
