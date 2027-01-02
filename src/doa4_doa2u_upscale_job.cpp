// The background upscaling of the DOA2U stages' textures. See doa4_doa2u_upscale_job.h.

#include "doa4_doa2u_upscale_job.h"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <exception>
#include <fstream>
#include <iterator>
#include <mutex>
#include <stdexcept>
#include <system_error>
#include <utility>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "doa4_doa2u_import_runner.h"
#include "doa4_doa2u_import_swap.h"
#include "doa4_doa2u_stage_library.h"
#include "doa4_gamefiles.h"  // Sha1Hex
#include "doa4_utf8.h"

namespace doa4::doa2u_upscale {

namespace fs = std::filesystem;
using doa2u_importer::FailCause;
using doa2u_importer::GetProgress;
using doa2u_importer::GetResult;
using doa2u_importer::Need;
using doa2u_importer::Package;
using doa2u_importer::Pin;
using Clock = std::chrono::steady_clock;

namespace {

// How often whoever waits for an end asks for it again.
constexpr std::chrono::milliseconds kAskEvery{20};

// The refusals that hold for this graphics chip, these programs and this folder, and are saved.
constexpr std::string_view kSavedCodes[] = {"no-gpu", "upscaler-failed", "too-many-bad"};

constexpr std::string_view kLogName = "doa2u-upscale-";

// ---- What the player reads ------------------------------------------------------------------------------------------------
// One line each, without a path or a technical word: those go to the log.
constexpr std::string_view kOriginals = " Stages without upscaled textures keep the original ones.";
constexpr std::string_view kSeeLog = " The game's log says more.";
constexpr std::string_view kNoLockText = "The DOA2U stages cannot be upscaled: their folder cannot be locked. Its drive may have no file locks.";
constexpr std::string_view kStoppedText = "Upscaling the DOA2U stages is stopped.";
constexpr std::string_view kWaitingText = "Upscaling the DOA2U stages: waiting. It goes on by itself while you are in the menus.";
constexpr std::string_view kRunningText = "Upscaling the DOA2U stages: ";
constexpr std::string_view kSetText = "putting the textures together";  // after kRunningText
constexpr std::string_view kReadyText = "The upscaled textures of the DOA2U stages are ready. Restart the game to use them.";
constexpr std::string_view kDoneText = "The DOA2U stages have upscaled textures.";
constexpr std::string_view kNothingText = "There is nothing more to upscale for the DOA2U stages.";
constexpr std::string_view kChipText = "Upscaling does not work on this graphics chip.";
constexpr std::string_view kPcText = "Upscaling does not work on this PC.";
constexpr std::string_view kStuckText = "The upscaling of the DOA2U stages cannot be ended. Please restart the game.";
constexpr std::string_view kErrorText = "Upscaling the DOA2U stages stopped with an error.";
constexpr std::string_view kNoSpaceText = "There is not enough free space to upscale the DOA2U stages.";

// upscaler-failed: a chip that it does not work on, but also a program that is blocked or damaged, or a folder it cannot work in.
std::string SavedText(std::string_view code) {
  if (code == "upscaler-failed") return std::string(kPcText) + std::string(kSeeLog);
  return std::string(kChipText) + std::string(kOriginals);
}
std::string SpaceText(const std::string& megabytes) {
  if (megabytes.empty()) return std::string(kNoSpaceText);
  return "Upscaling the DOA2U stages needs " + megabytes + " of free space.";
}
const char* PackageName(bool importer) { return importer ? "The DOA2U importer" : "The upscaler"; }
std::string DownloadText(bool importer, FailCause cause) {
  std::string text = std::string(PackageName(importer)) + " could not be downloaded.";
  switch (cause) {
    case FailCause::kNetwork:
      return text + " Check your connection.";
    case FailCause::kNoFileYet:
      return text + " This release does not have it yet.";
    case FailCause::kNotWritten:
      return text + " The game folder is full or cannot be written to.";
    case FailCause::kOtherCopy:
      return text + " Another copy of the game is downloading it.";
    case FailCause::kPathTooLong:
      return text + " Move the game to a folder with a shorter path.";
    case FailCause::kNone:
    case FailCause::kUnexpected:
      break;
  }
  return text + std::string(kSeeLog);
}
std::string KeptText(int kept, int all) {
  if (kept <= 0) return {};
  return " " + std::to_string(kept) + " of " + std::to_string(all) + (kept == 1 ? " textures stays original." : " textures stay original.");
}

// ---- Small parts --------------------------------------------------------------------------------------------------------------
// "412 MB" of the importer's text "... need 412 MB, 3 MB are free"; "" when it does not say.
std::string NeededSpace(const std::string& text) {
  constexpr std::string_view kNeed = "need ";
  const size_t at = text.find(kNeed);
  if (at == text.npos) return {};
  const size_t from = at + kNeed.size(), end = std::min(text.find_first_not_of("0123456789", from), text.size());
  if (end == from || text.compare(end, 3, " MB") != 0) return {};
  return text.substr(from, end - from) + " MB";
}

// Removes the logs of earlier children, all but the newest few. The command `upscale` does the same with its reports beside them.
void RemoveOldLogs(const fs::path& folder) {
  constexpr size_t kKept = 5;
  std::vector<std::pair<fs::file_time_type, fs::path>> logs;
  std::error_code ec;
  for (fs::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) {
    std::error_code no_file;
    const std::string name = Utf8(it->path().filename());
    if (!name.starts_with(kLogName) || !name.ends_with(".log") || !fs::is_regular_file(it->symlink_status(no_file))) continue;
    const fs::file_time_type time = it->last_write_time(no_file);
    if (!no_file) logs.emplace_back(time, it->path());
  }
  if (logs.size() <= kKept) return;
  std::sort(logs.begin(), logs.end(), std::greater<>());
  for (size_t i = kKept; i < logs.size(); ++i) fs::remove(logs[i].second, ec);  // one that is held stays
}

// The package that will be used: with a pin its own, else what stands in the folder.
std::string PackageId(const Package& package, const fs::path& exe_folder, const std::optional<Pin>& pin) {
  if (pin) return pin->content_id;
  const auto marker = doa2u_importer::ReadMarker(package, exe_folder / std::string(package.folder));
  return marker ? marker->content_id : "self-built";
}

// The folder as the system finds it. Windows takes "x/.." out of a path before it looks at the disk. Elsewhere x must be there, and
// can be a link.
fs::path FolderOf(const fs::path& folder) {
#if !defined(_WIN32)
  std::error_code ec;
  const fs::path real = fs::weakly_canonical(folder, ec);
  if (!ec) return real;
#endif
  return folder;
}

// One text for a folder, however its path is spelled: slashes, "." and "..", on Windows large and small letters, elsewhere links.
std::string FolderText(const fs::path& folder) {
  fs::path normal = FolderOf(folder).lexically_normal();
#if defined(_WIN32)
  std::wstring text = normal.wstring(), lower(text.size(), 0);
  const int n = text.empty() ? 0 : LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE, text.data(), int(text.size()), lower.data(),
                                                 int(lower.size()), nullptr, nullptr, 0);
  if (n == int(text.size())) normal = lower;
#endif
  std::string out = Utf8Generic(normal);
  while (out.size() > 1 && out.back() == '/') out.pop_back();
  return out;
}

enum class EndKind {
  kStopped,   // by this job
  kReady,
  kCurrent,
  kChip,      // `code`
  kLocked,
  kNoSpace,   // `line`
  kNeedsImport,
  kFailed,
  kDownload   // `line`
};

}  // namespace

NewestSet ReadNewestSet(const fs::path& user_data) {
  const doa2u_import::InUse set = doa2u_import::FindInUse(doa2u_import::kStageSwap, user_data);
  NewestSet out;
  out.sources = doa2u_import::FileThere(user_data / "stages_work" / "sources" / "sources.txt") != doa2u_import::LibraryState::kDamaged;
  const doa2u_import::FileText text = doa2u_import::ReadNow(set.folder / "manifest.txt");
  out.unread = !set.unread.empty() || text.state == doa2u_import::LibraryState::kUnread;
  if (out.unread || text.state != doa2u_import::LibraryState::kWhole) return out;
  const doa2u_stages::StageManifest manifest = doa2u_stages::ReadStageManifest(text.bytes);
  if (manifest.stages.empty()) return out;
  out.readable = true;
  out.waits = set.waits;
  out.upscaled = std::all_of(manifest.stages.begin(), manifest.stages.end(), [](const doa2u_stages::StageManifest::Stage& stage) {
    return std::any_of(stage.files.begin(), stage.files.end(), [&](const doa2u_import::LibraryFile& file) {
      return file.name == stage.name + "." + std::string(doa2u_stages::kUpscaledTextures);
    });
  });
  out.id = gamefiles::Sha1Hex(text.bytes.data(), text.bytes.size());
  return out;
}

doa2u_import::JobRequest BuildUpscaleRequest(const UpscaleSetup& setup, const fs::path& log) {
  doa2u_import::JobRequest r;
  r.exe = doa2u_import::PythonExe(setup.exe_folder);
  r.cwd = setup.exe_folder / "doa2u" / "importer";
  r.log = log;
  r.low_priority = true;
  r.args = {L"-X", L"utf8", L"-E", L"-s", L"-B", L"-m", L"doa2u_importer", L"upscale",
            L"--user-data", setup.user_data.wstring(), L"--game", setup.game_root.wstring(),
            L"--tool", doa2u_importer::RequiredFile(doa2u_importer::kUpscalerPackage, setup.exe_folder).wstring(),
            L"--from-game", L"--progress"};
  return r;
}

// ---- What the threads share ----------------------------------------------------------------------------------------------------
// One start: the downloads that are due and the child. Everything above `stop` is fixed before the worker runs.
struct UpscaleJob::Attempt {
  doa2u_import::StartJobFn start_job;
  GetPackageFn get_package;
  int poll_ms = 250;
  std::chrono::milliseconds stuck_after{};
  fs::path exe_folder;
  std::vector<std::pair<Package, Pin>> downloads;
  doa2u_import::JobRequest request;

  std::atomic<bool> stop{false};
  // under Shared::m:
  bool ended = false;  // the worker touches nothing more
  std::shared_ptr<doa2u_import::Job> job;
  bool downloading = false, for_importer = false;  // before the child's start. for_importer: which of the two packages
  bool stuck = false;   // the child should have ended long ago
  GetProgress get;
  int done = 0, total = 0;
  bool set = false;  // the pictures are finished: it builds the stages (`@phase set`)
  EndKind end = EndKind::kFailed;
  std::string code, line;
  bool got_one = false, cut = false;  // a download was finished; one was ended by this job before it was
  std::optional<doa2u_import::UpscaledPictures> pictures;
};
// Held by the job, its worker and every Stopper(). Nothing here leads to the job or the app.
struct UpscaleJob::Shared {
  std::mutex m;  // never held over a call that may take long
  std::condition_variable cv;
  uint64_t stops = 0;  // how often a Stopper() was called
  std::shared_ptr<Attempt> attempt;  // its worker has not ended
  std::vector<std::string> log;      // for the next Tick
};

// Asks the worker for its end, with m held. True when there is none.
bool UpscaleJob::Ask(Shared& shared) {
  if (!shared.attempt) return true;
  const bool asked = shared.attempt->stop.exchange(true);
  if (shared.attempt->job) shared.attempt->job->Kill();
  if (!asked) shared.cv.notify_all();  // once: whoever waits comes through here again and again
  return false;
}

// The download of the upscaler, once it is asked to end, is in nobody's way but its own: it has its own folder and lock, and no child
// comes after it, since the worker looks at `stop` under m when it is over. A stalled one can take a minute to notice.
bool UpscaleJob::OnlyUpscalerDownload(const Shared& shared) {
  const Attempt& A = *shared.attempt;
  return A.stop && A.downloading && !A.for_importer;
}

bool UpscaleJob::StopAndWait(Shared& shared, std::chrono::milliseconds bound, const std::function<bool()>& cancelled, bool for_import) {
  const Clock::time_point deadline = Clock::now() + bound;
  std::unique_lock<std::mutex> lock(shared.m);
  while (!Ask(shared) && !(for_import && OnlyUpscalerDownload(shared))) {
    const Clock::time_point now = Clock::now();
    if (now >= deadline) return false;
    if (cancelled) {
      lock.unlock();
      const bool enough = cancelled();
      lock.lock();
      if (enough) return Ask(shared);
    }
    shared.cv.wait_until(lock, std::min(deadline, now + kAskEvery));
  }
  return true;
}

std::function<bool(const std::function<bool()>&)> UpscaleJob::Stopper() const {
  return [shared = shared_, bound = fx_.stop_bound](const std::function<bool()>& cancelled) {
    {
      std::lock_guard<std::mutex> lock(shared->m);
      ++shared->stops;
    }
    return StopAndWait(*shared, bound, cancelled, true);
  };
}

// The worker.
void UpscaleJob::Work(const std::shared_ptr<Shared>& shared, const std::shared_ptr<Attempt>& attempt) {
  Shared& S = *shared;
  Attempt& A = *attempt;
  const auto log = [&S](std::string line) {
    std::lock_guard<std::mutex> lock(S.m);
    S.log.push_back(std::move(line));
  };
  EndKind end = EndKind::kFailed;
  std::string code, line;
  bool got_one = false, cut = false;
  std::optional<doa2u_import::UpscaledPictures> pictures;

  // True when the package is in its place.
  const auto download = [&](const Package& package, const Pin& pin) {
    const bool importer = package.folder == doa2u_importer::kImporterPackage.folder;
    {
      std::lock_guard<std::mutex> lock(S.m);
      A.downloading = true;
      A.for_importer = importer;
      A.get = {};
    }
    GetResult got;
    if (!A.get_package) {
      got.detail = "nothing can be downloaded in this build";
    } else {
      try {
        got = A.get_package(package, A.exe_folder, pin, [&A] { return A.stop.load(); },
                            [&](const GetProgress& p) {
                              std::lock_guard<std::mutex> lock(S.m);
                              A.get = p;
                            });
      } catch (const std::exception& e) {
        got = {.detail = e.what(), .cause = FailCause::kUnexpected};
      } catch (...) {
        got = {.detail = "an unknown error", .cause = FailCause::kUnexpected};
      }
    }
    if (!got.log.empty()) log("the download of " + pin.name + ": " + got.log);
    const bool ok = got.outcome == GetResult::Outcome::kOk;
    got_one = got_one || ok;
    if (A.stop) {
      end = EndKind::kStopped;
      cut = !ok;
      return false;
    }
    if (ok) return true;
    log(pin.name + " could not be downloaded: " + (got.detail.empty() ? "no reason given" : got.detail));
    end = EndKind::kDownload;
    line = DownloadText(importer, got.cause);
    return false;
  };

  // The child, from its start until nothing of it is left.
  const auto run_child = [&] {
    {
      std::lock_guard<std::mutex> lock(S.m);
      if (A.stop) {
        end = EndKind::kStopped;
        return;
      }
      A.downloading = false;  // from here on whoever waits has to wait for a child
    }
    try {
      RemoveOldLogs(A.request.log.parent_path());
    } catch (const std::exception& e) {  // they are in nobody's way
      log(std::string("old logs could not be removed: ") + e.what());
    }
    std::shared_ptr<doa2u_import::Job> job;
    std::string error;
    if (A.start_job) {
      try {
        job = A.start_job(A.request, &error);
      } catch (const std::exception& e) {
        error = e.what();
      } catch (...) {
        error = "an unknown error";
      }
    }
    if (!job) {
      log("the upscaling could not be started: " + error);
      end = A.stop ? EndKind::kStopped : EndKind::kFailed;
      return;
    }
    const std::string log_path = Utf8(job->log_path());
    {
      std::lock_guard<std::mutex> lock(S.m);
      A.job = job;
    }
    log("the upscaling has started, log " + log_path);

    doa2u_import::LogTail tail(job->log_path());
    doa2u_import::ChildLines lines;
    std::string word, report;  // of the last @result
    std::optional<Clock::time_point> ending;
    bool stuck = false;
    for (;;) {
      const bool running = job->running();
      const bool gone = job->gone() && !running;  // in this order: what it started ends after it, or with it
      if (!gone && (A.stop || !running)) {
        job->Kill();
        if (!ending) ending = Clock::now();
        if (!stuck && Clock::now() - *ending >= A.stuck_after) {
          stuck = true;
          log(std::string("the upscaling has not ended: ") + (running ? "the importer" : "a program that it started") +
              " is still there, log " + log_path);
        }
      }
      for (const std::string& text : tail.ReadNewLines()) {
        lines.Add(text);
        const std::optional<doa2u_import::AtLine> at = doa2u_import::ParseAtLine(text);
        if (!at) continue;
        if (at->kind == doa2u_import::AtLine::kResult) {
          word = at->a;
          report = at->b;
        } else if (at->kind == doa2u_import::AtLine::kOther && at->a == "result") {  // a word that the import does not know
          const size_t blank = std::min(at->b.find(' '), at->b.size());
          word = at->b.substr(0, blank);
          report = at->b.substr(std::min(blank + 1, at->b.size()));
        }
      }
      if (gone) break;
      std::unique_lock<std::mutex> lock(S.m);
      A.done = lines.progress.done;
      A.total = lines.progress.total;
      A.set = lines.progress.phase == "set";
      A.stuck = stuck;
      S.cv.wait_for(lock, A.stop ? std::min(kAskEvery, std::chrono::milliseconds(A.poll_ms)) : std::chrono::milliseconds(A.poll_ms));
    }
    const int exit_code = job->exit_code();
    {
      std::lock_guard<std::mutex> lock(S.m);
      A.job.reset();
    }
    job.reset();

    if (exit_code == 0 && !report.empty() && (word == "ready" || word == "current")) {
      end = word == "ready" ? EndKind::kReady : EndKind::kCurrent;
      if (report != "-") {
        pictures = doa2u_import::ReadUpscaledPictures(PathFromUtf8(report));
        if (!pictures) log("the report " + report + " could not be read: how many pictures stay original is not known");
      }
      log("the upscaling has ended: " + word);
      return;
    }
    if (A.stop) {
      end = EndKind::kStopped;
      log("the upscaling was stopped");
      return;
    }
    if (lines.refused) {
      code = lines.refused_code;
      log("the upscaling was refused: " + code + " " + lines.refused_text + ", log " + log_path);
      if (std::find(std::begin(kSavedCodes), std::end(kSavedCodes), code) != std::end(kSavedCodes)) {
        end = EndKind::kChip;
      } else if (code == "locked") {
        end = EndKind::kLocked;
      } else if (code == "no-lock") {
        line = kNoLockText;  // kFailed: not saved, since the player can move the folder
      } else if (code == "no-space") {
        end = EndKind::kNoSpace;
        line = SpaceText(NeededSpace(lines.refused_text));
      } else if (code == "missing-file" || code == "game-files") {
        end = EndKind::kNeedsImport;
      }
      return;
    }
    log("the upscaling failed: " + (word.empty() ? "" : "@result " + word + ", ") +
        doa2u_import::JudgeChild(lines, exit_code, false).detail + ", log " + log_path);
  };

  try {
    const bool there = std::all_of(A.downloads.begin(), A.downloads.end(), [&](const auto& d) { return download(d.first, d.second); });
    if (there) run_child();
  } catch (const std::exception& e) {
    end = EndKind::kFailed;
    log(std::string("the upscaling stopped: ") + e.what());
  }
  std::lock_guard<std::mutex> lock(S.m);
  A.job.reset();
  A.end = end;
  A.code = std::move(code);
  A.line = std::move(line);
  A.pictures = pictures;
  A.got_one = got_one;
  A.cut = cut;
  A.ended = true;
  S.attempt.reset();
  S.cv.notify_all();
}

// ---- The UI thread's side --------------------------------------------------------------------------------------------------------
UpscaleJob::UpscaleJob(UpscaleSetup setup, UpscaleEffects effects)
    : setup_(std::move(setup)), fx_(std::move(effects)), shared_(std::make_shared<Shared>()) {}

UpscaleJob::~UpscaleJob() {
  std::lock_guard<std::mutex> lock(shared_->m);
  Ask(*shared_);
}

void UpscaleJob::Log(const std::string& line) const {
  if (fx_.log) fx_.log("doa2u stages: " + line);
}

void UpscaleJob::FlushLog() {
  std::vector<std::string> lines;
  {
    std::lock_guard<std::mutex> lock(shared_->m);
    lines.swap(shared_->log);
  }
  for (const std::string& line : lines) Log(line);
}

void UpscaleJob::Want(bool upscaled) {
  if (upscaled == wanted_) return;
  wanted_ = upscaled;
  if (shut_down_) return;  // Resume goes by it
  if (wanted_) {
    look_due_ = true;
  } else {
    cut_counts_ = false;
    std::lock_guard<std::mutex> lock(shared_->m);
    Ask(*shared_);
  }
  Update();
}

void UpscaleJob::Stop() {
  if (state_ != State::kWaiting && state_ != State::kDownloading && state_ != State::kRunning) return;
  stopped_ = true;
  Log("the upscaling is stopped by the player");
  {
    std::lock_guard<std::mutex> lock(shared_->m);
    Ask(*shared_);
  }
  Update();
}

bool UpscaleJob::try_again_offered() const {
  return !shut_down_ && wanted_ &&
         ((state_ == State::kRefused && refused_ && refused_->why != Refusal::kNeedsImport) || (state_ == State::kOff && stopped_) ||
          (state_ == State::kWaiting && open_needed_ > kOpenSeconds));
}

void UpscaleJob::TryAgain() {
  if (shut_down_) return;
  stopped_ = false;
  not_before_ = 0.0;
  cut_downloads_ = 0;
  if (attempt_ && attempt_->stop) cut_counts_ = false;  // it was cut off before this, by a Stop or a gate
  open_needed_ = kOpenSeconds;
  if (refused_ && refused_->why != Refusal::kNeedsImport) {
    if (refused_->why == Refusal::kSaved) ForgetSaved();
    refused_.reset();
  }
  look_due_ = true;
  Update();
}

bool UpscaleJob::Shutdown(std::chrono::milliseconds bound) {
  shut_down_ = true;
  const bool gone = StopAndWait(*shared_, bound, {}, false);
  FlushLog();
  if (!gone) Log("shutdown: the upscaling has not ended yet");
  Update();
  return gone;
}

void UpscaleJob::Resume() {
  if (!shut_down_) return;
  shut_down_ = false;
  open_since_.reset();
  open_needed_ = kOpenSeconds;
  look_due_ = true;
  Update();
}

fs::path UpscaleJob::StateFile() const { return FolderOf(setup_.user_data) / "stages_work" / "upscale_state.txt"; }

// The whole text of the file for this refusal, here and now. It is compared as a whole, so that a damaged file, one of a later
// version and one of another chip or program are the same thing: none.
std::string UpscaleJob::StateText(std::string_view code) const {
  const std::string folder = FolderText(setup_.user_data);  // only its hash is written: a path can hold the player's name
  std::string importer = PackageId(doa2u_importer::kImporterPackage, setup_.exe_folder, setup_.importer_pin);
  if (!setup_.importer_pin) {  // a self-built importer changes without another marker
    const doa2u_import::NextVersions v = doa2u_import::VersionsOfNextImport(setup_.exe_folder, std::nullopt);
    for (const std::optional<int>& n : {v.library, v.conversion, v.stages}) importer += " " + std::to_string(n.value_or(0));
  }
  return "version 1\nrefused " + std::string(code) + "\nadapter " + setup_.adapter + "\nfolder " +
         gamefiles::Sha1Hex(folder.data(), folder.size()).substr(0, 12) + "\nupscaler " +
         PackageId(doa2u_importer::kUpscalerPackage, setup_.exe_folder, setup_.upscaler_pin) + "\nimporter " + importer + "\n";
}

void UpscaleJob::SaveRefusal(std::string_view code) {
  saved_ = StateText(code);
  saved_read_ = true;
  const fs::path file = StateFile();
  fs::path whole = file;
  whole += ".tmp";
  std::error_code ec;
  bool written = false;
  {
    std::ofstream out(whole, std::ios::binary | std::ios::trunc);
    out << saved_;
    out.close();
    written = !out.fail();
  }
  if (written) fs::rename(whole, file, ec);
  if (written && !ec) return;
  Log(Utf8(file) + " could not be written" + (ec ? ": " + ec.message() : std::string()) + ". The next start of the game tries again");
  fs::remove(whole, ec);
}

void UpscaleJob::ForgetSaved() {
  saved_.clear();
  saved_read_ = true;
  std::error_code ec;
  fs::remove(StateFile(), ec);
  if (ec) Log(Utf8(StateFile()) + " could not be removed: " + ec.message());
}

void UpscaleJob::Refuse(Refusal why, std::string line) {
  if (why != Refusal::kSaved) line += std::string(kOriginals) + (why == Refusal::kFailed ? std::string(kSeeLog) : std::string());
  refused_ = Refused{why, std::move(line)};
}

// What the worker came to.
void UpscaleJob::Collect(double now_s) {
  if (!attempt_) return;
  const Attempt& A = *attempt_;
  {
    std::lock_guard<std::mutex> lock(shared_->m);
    downloading_ = A.downloading;
    for_importer_ = A.for_importer;
    unpacking_ = A.get.step == GetProgress::Step::kUnpack;
    percent_ = A.get.total == 0 ? 0 : int(std::min<uint64_t>(100, A.get.done * 100 / A.get.total));
    stuck_ = A.stuck && !A.ended;
    building_set_ = A.set;
    if (!A.ended) {
      if (A.total > 0 && (!last_ || last_->done != A.done)) {
        last_ = doa2u_import::EtaSample{now_s, A.done};
        if (!first_) first_ = last_;
        total_ = A.total;
      }
      return;
    }
  }
  // the worker has ended: nothing of A changes any more
  if (A.got_one) cut_downloads_ = 0;
  if (A.cut && cut_counts_) ++cut_downloads_;
  switch (A.end) {
    case EndKind::kStopped:
      break;
    case EndKind::kReady:
    case EndKind::kCurrent:
      finished_ = true;
      made_ = A.end == EndKind::kReady;
      kept_ = A.pictures ? A.pictures->kept_original : 0;
      pictures_ = A.pictures ? A.pictures->all : 0;
      if (std::error_code ec; !saved_.empty() || fs::exists(StateFile(), ec)) ForgetSaved();
      break;
    case EndKind::kChip:
      Refuse(Refusal::kSaved, SavedText(A.code));
      SaveRefusal(A.code);
      break;
    case EndKind::kLocked:
      not_before_ = now_s + kLockedSeconds;
      break;
    case EndKind::kNoSpace:
      Refuse(Refusal::kNoSpace, A.line);
      break;
    case EndKind::kNeedsImport:
      Refuse(Refusal::kNeedsImport, std::string(kNeedsImportText));
      break;
    case EndKind::kFailed:
      Refuse(Refusal::kFailed, A.line.empty() ? std::string(kErrorText) : A.line);
      break;
    case EndKind::kDownload:
      Refuse(Refusal::kDownload, A.line);
      break;
  }
  attempt_.reset();
  look_due_ = true;
}

void UpscaleJob::Look(double now_s) {
  look_due_ = false;
  NewestSet set = fx_.newest_set ? fx_.newest_set() : ReadNewestSet(setup_.user_data);
  if (set.unread) {  // that says nothing about it: what was known stays, and so does the question whether an import changed it
    if (!unread_) Log("the stages cannot be read right now, the upscaling looks again later");
    unread_ = true;
    look_again_ = now_s + kUnreadSeconds;
    return;
  }
  unread_ = false;
  set_ = std::move(set);
  const bool changed = !set_.id.empty() && set_.id != known_id_;
  if (!set_.id.empty()) known_id_ = set_.id;
  if (std::exchange(import_since_look_, false)) {
    if (changed) {
      finished_ = made_ = false;
      kept_ = pictures_ = 0;
    }
    if (refused_ && (refused_->why == Refusal::kNeedsImport || (changed && refused_->why != Refusal::kSaved))) refused_.reset();
  }
  if (!set_.readable || set_.upscaled || !set_.sources) return;  // not due: no more files are read
  if (!saved_read_) {
    saved_read_ = true;
    doa2u_import::FileText text = doa2u_import::ReadNow(StateFile());
    if (text.state == doa2u_import::LibraryState::kWhole) saved_ = std::move(text.bytes);
  }
  if (refused_ && refused_->why != Refusal::kSaved) return;
  refused_.reset();
  if (saved_.empty()) return;
  for (const std::string_view code : kSavedCodes) {
    if (saved_ == StateText(code)) Refuse(Refusal::kSaved, SavedText(code));
  }
}

bool UpscaleJob::Due() const {
  return wanted_ && !shut_down_ && !stopped_ && !refused_ && !finished_ && set_.readable && !set_.upscaled && set_.sources;
}

void UpscaleJob::Tick(double now_s, const UpscaleGate& gate) {
  if (shut_down_) return;
  FlushLog();
  Collect(now_s);

  uint64_t stops = 0;
  {
    std::lock_guard<std::mutex> lock(shared_->m);
    stops = shared_->stops;
  }
  const bool stopper_called = stops != stops_seen_;
  stops_seen_ = stops;
  if (gate.importing || stopper_called) importing_ = true;
  const bool import_over = importing_ && !gate.importing;
  if (import_over) {
    importing_ = false;
    look_due_ = import_since_look_ = true;
  }
  const bool ends = gate.fight || gate.online || gate.importing;
  if (unread_ && now_s >= look_again_) look_due_ = true;
  // An import is still at the files until its end, and in a fight or online the UI thread touches none.
  if (wanted_ && look_due_ && !ends) Look(now_s);

  if (ends || stopper_called || (gate.other_copy && !attempt_)) {
    open_since_.reset();
    open_needed_ = kOpenSeconds;
  }
  if (ends) {
    std::lock_guard<std::mutex> lock(shared_->m);
    Ask(*shared_);
  } else if (!open_since_ && (attempt_ || !gate.other_copy)) {
    open_since_ = now_s;
  }
  if (!attempt_ && !unread_ && Due() && open_since_ && now_s - *open_since_ >= open_needed_ && now_s >= not_before_) {
    Begin(now_s - *open_since_);
  }
  Update();
}

// Starts the worker, or refuses, or finds that a download has to wait longer. open: for so long the gate has been open.
void UpscaleJob::Begin(double open) {
  auto attempt = std::make_shared<Attempt>();
  uint64_t bytes = 0;
  for (const auto& [package, pin] : {std::pair(&doa2u_importer::kImporterPackage, &setup_.importer_pin),
                                     std::pair(&doa2u_importer::kUpscalerPackage, &setup_.upscaler_pin)}) {
    const Need need = doa2u_importer::Decide(*package, setup_.exe_folder, *pin);
    if (need == Need::kMissing) {
      Log(Utf8(doa2u_importer::RequiredFile(*package, setup_.exe_folder)) + " is missing");
      return Refuse(Refusal::kNoProgram,
                    std::string(PackageName(package == &doa2u_importer::kImporterPackage)) + " is missing from this game folder.");
    }
    if (need == Need::kDownload) {
      attempt->downloads.emplace_back(*package, **pin);
      bytes += (*pin)->zip_bytes + (*pin)->unpacked_bytes;
    }
  }
  if (!attempt->downloads.empty()) {
    const double needed = std::min(kMostOpenSeconds, kOpenSeconds * (1 << std::min(cut_downloads_, 5)));
    if (open < needed) {
      open_needed_ = needed;  // no more files are read until then
      return;
    }
  }
  if (bytes > 0) {
    std::optional<uint64_t> free;
    if (fx_.free_bytes) {
      free = fx_.free_bytes(setup_.exe_folder);
    } else {
      std::error_code ec;
      const fs::space_info info = fs::space(setup_.exe_folder, ec);
      if (!ec) free = info.available;
    }
    if (!free) Log("free space unknown: the check is left out");
    if (free && *free < bytes) {
      Log("the download needs " + doa2u_import::FormatMB(bytes) + ", " + doa2u_import::FormatMB(*free) + " are free");
      return Refuse(Refusal::kNoSpace, SpaceText(doa2u_import::FormatMB(bytes)));
    }
  }
  if (!fx_.run_async) {
    Log("the upscaling cannot run in the background");
    return Refuse(Refusal::kFailed, std::string(kErrorText));
  }
  attempt->start_job = fx_.start_job;
  attempt->get_package = fx_.get_package;
  attempt->poll_ms = std::max(1, fx_.poll_ms);
  attempt->stuck_after = fx_.stuck_after;
  attempt->exe_folder = setup_.exe_folder;
  attempt->downloading = !attempt->downloads.empty();
  attempt->for_importer = attempt->downloading && attempt->downloads.front().first.folder == doa2u_importer::kImporterPackage.folder;
  attempt->request = BuildUpscaleRequest(
      setup_, setup_.user_data / "stages_work" / (std::string(kLogName) + (fx_.stamp ? fx_.stamp() : doa2u_import::LocalStamp()) + ".log"));
  {
    std::lock_guard<std::mutex> lock(shared_->m);
    if (shared_->stops != stops_seen_) return;  // an import has been told since that nothing runs: the next Tick sees to it
    shared_->attempt = attempt;
  }
  attempt_ = attempt;
  cut_counts_ = true;
  first_.reset();
  last_.reset();
  total_ = percent_ = 0;
  downloading_ = attempt->downloading;
  for_importer_ = attempt->for_importer;
  unpacking_ = building_set_ = false;
  try {
    fx_.run_async([shared = shared_, attempt] { Work(shared, attempt); });
  } catch (const std::exception& e) {  // no thread to be had
    std::lock_guard<std::mutex> lock(shared_->m);
    shared_->attempt.reset();
    shared_->log.push_back(std::string("the upscaling could not run in the background: ") + e.what());
    attempt_.reset();
    Refuse(Refusal::kFailed, std::string(kErrorText));
  }
}

void UpscaleJob::Update() {
  if (shut_down_ || !wanted_) {
    state_ = State::kOff;
  } else if (stuck_) {
    state_ = State::kRefused;
  } else if (attempt_ && !attempt_->stop) {
    state_ = downloading_ ? State::kDownloading : State::kRunning;
  } else if (finished_ || (set_.readable && set_.upscaled && !unread_)) {
    state_ = State::kDone;
  } else if (refused_) {
    state_ = State::kRefused;
  } else {
    state_ = Due() ? State::kWaiting : State::kOff;
  }
}

std::string UpscaleJob::Line() const {
  if (import_since_look_) return {};  // what is known is from before that import
  switch (state_) {
    case State::kOff:
      return stopped_ && wanted_ && !shut_down_ ? std::string(kStoppedText) + std::string(kOriginals) : std::string();
    case State::kWaiting:
      return std::string(kWaitingText);
    case State::kDownloading: {
      const std::string what = for_importer_ ? "the DOA2U importer" : "the upscaler for the DOA2U stages";
      return unpacking_ ? "Unpacking " + what : "Downloading " + what + ": " + std::to_string(percent_) + "%";
    }
    case State::kRunning: {
      if (building_set_) return std::string(kRunningText) + std::string(kSetText);
      if (!last_) return std::string(kRunningText) + "starting";
      std::string text = std::string(kRunningText) + std::to_string(last_->done) + " of " + std::to_string(total_) + " textures";
      const int left = doa2u_import::EtaSeconds(last_->done - first_->done, last_->t - first_->t, total_ - last_->done);
      return left < 0 ? text : text + " (" + doa2u_import::EtaText(left) + ")";
    }
    case State::kDone:
      return std::string(made_ || (set_.upscaled && set_.waits) ? kReadyText : set_.upscaled ? kDoneText : kNothingText) +
             KeptText(kept_, pictures_);
    case State::kRefused:
      return stuck_ ? std::string(kStuckText) : refused_->line;
  }
  return {};
}

struct StopperSlot::Place {
  std::mutex m;
  Fn stopper;
};
StopperSlot::StopperSlot() : place_(std::make_shared<Place>()) {}
void StopperSlot::Set(Fn stopper) {
  std::lock_guard<std::mutex> lock(place_->m);
  place_->stopper = std::move(stopper);
}
bool StopperSlot::operator()(const std::function<bool()>& cancelled) const {
  Fn stopper;
  {
    std::lock_guard<std::mutex> lock(place_->m);
    stopper = place_->stopper;
  }
  return !stopper || stopper(cancelled);
}

doa2u_import::GetImporterFn StopUpscalingFirst(StopperSlot slot, doa2u_import::GetImporterFn get) {
  return [slot = std::move(slot), get = std::move(get)](const std::filesystem::path& exe_folder, const doa2u_importer::Pin& pin,
                                                        const std::function<bool()>& cancelled,
                                                        const std::function<void(const doa2u_importer::GetProgress&)>& progress) {
    if (!slot(cancelled)) {
      if (!cancelled()) throw std::runtime_error(std::string(doa2u_import::kStillUpscaling));
      doa2u_importer::GetResult out;
      out.outcome = doa2u_importer::GetResult::Outcome::kCancelled;
      return out;
    }
    return get(exe_folder, pin, cancelled, progress);
  };
}

}  // namespace doa4::doa2u_upscale
