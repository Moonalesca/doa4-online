// The retail online proof's start-up lines and its Live-call log (rp_switch.h). The game build only (needs the SDK).
//
// AtStart runs once in OnPostLoadXexImage (dead_or_alive_4_app.h), before any guest code: the game calls XNetStartup at
// boot. With DOA4_RP=log or on it opens live_calls.log and only then fills the SDK's hook table
// (rex/system/xam/live_hooks.h) with `log` and lifts the DOA ONLINE block (Lifted()). The file goes to
// <DOA4_NP_DIR>/live_calls.log when DOA4_NP_DIR is set (the path built as np_session.cpp builds its own folder, so both
// write into the same folder for any name; opened "wb"); without it, under `on`, to <DOA4_RP_DIR>/live_calls_<index>.log
// opened for append, each start's first line "stand-in log: start at <local time>, pid <pid>, appended" (the look-around
// fix round, LR8: a play folder keeps every start), and under `log` nowhere. A log that is not opened (no folder, a folder that is not a path, a file that cannot be created) is a
// refusal: one line, no hook, the block stays. The mode line is printed only once the log is open (Task 2's N4). With the
// log open, AtStart hands the switch to the stand-in (rp_live.h Install): the diagnostics under `log` or `on` with
// DOA4_RP_DIAG=1, the stand-in's answers under `on`.
//
// Each line the SDK hands over goes through the repeat fold (rp_fold.h) under the log's lock and is written as
// "<seq> f=<game frame> <line>". The frame is intro_skip::Frames(), the count of frame-function calls (calls made before
// the first frame carry f=0), read inside the lock so f= never goes down as seq goes up. FlushLog writes the fold's
// pending counts; OnFrame calls it every 600 game frames in every process, and a record session where it quits
// (np_session.cpp Quit); from the look-around fix round (LR8) also the app's OnShutdown, after doa4::np::Shutdown (so a
// session's own flush runs first). A second flush writes nothing new: Fold::Flush writes only pending counts above
// zero and zeroes them (rp_fold.h rule 5c), and live::GapCounts writes only when a count changed.
#include "rp_switch.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <filesystem>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

#include <process.h>  // _getpid (LR8's start line)

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/system/xam/live_hooks.h>

#include "../doa4_intro_skip.h"
#include "rp_fold.h"
#include "rp_hash.h"
#include "rp_live.h"

namespace doa4::rp {
namespace {

std::string EnvValue(const char* name) {
  char* v = nullptr;
  size_t size = 0;
  if (_dupenv_s(&v, &size, name) != 0 || !v) return std::string();
  std::string value(v);
  std::free(v);
  return value;
}

// Never destroyed: a guest thread may still log while the process exits.
struct CallLog {
  std::mutex mutex;
  FILE* file = nullptr;
  uint64_t seq = 0;
  Fold fold;
};
CallLog& Calls() {
  static CallLog* log = new CallLog;
  return *log;
}

std::atomic<bool> g_lifted{false};

// Under the lock.
void Put(CallLog& log, const std::vector<FoldLine>& lines) {
  for (const FoldLine& l : lines) {
    ++log.seq;
    std::fprintf(log.file, "%llu f=%u %.*s\n", static_cast<unsigned long long>(log.seq), l.frame, int(l.text.size()),
                 l.text.data());
  }
  if (!lines.empty()) std::fflush(log.file);  // a crash or exit(1) keeps every line written so far
}

void WriteLine(std::string_view line) {
  CallLog& log = Calls();
  std::lock_guard<std::mutex> lock(log.mutex);
  if (!log.file) return;
  Put(log, log.fold.Report(line, doa4::intro_skip::Frames()));
}

void Refuse(const std::string& why) {
  REXLOG_INFO("[doa4][RP] live_calls.log not opened: {}; running as the base build", why);
}

// The call log's open for `log` and `on` (AtStart): the file, or nullptr after its one refusal line. `shown` gets the
// path as the mode line prints it. No value may end the game here: a value that cannot be turned into a path is a
// refusal (M1). The look-around fix round (LR8): under DOA4_NP_DIR (every harness run, one fresh folder per run) the
// file is live_calls.log opened "wb" as before; with only DOA4_RP_DIR (`on`, a hand-started copy) live_calls_<i>.log is
// opened for append ("ab") and `appended` is set, so every start of a play folder's copy keeps the starts before it.
FILE* OpenCallLog(const Switch& s, const std::string& np_dir, std::string& shown, bool& appended) {
  appended = false;
  std::filesystem::path path;
  try {
    if (!np_dir.empty()) {
      // As np_session.cpp Start builds s.dir: the variable's bytes in the process code page.
      path = std::filesystem::path(np_dir) / "live_calls.log";
    } else if (s.mode == Mode::kOn) {
      path = std::filesystem::path(std::u8string(s.dir.begin(), s.dir.end())) /
             ("live_calls_" + std::to_string(s.index) + ".log");
      appended = true;  // DOA4_RP_DIR set (`on` requires it, rp_switch.cpp) and DOA4_NP_DIR not
    } else {
      Refuse("DOA4_NP_DIR not set");
      return nullptr;
    }
    const std::u8string u8 = path.u8string();
    shown = Printable(std::string(u8.begin(), u8.end()));
  } catch (const std::exception&) {
    Refuse((np_dir.empty() ? "DOA4_RP_DIR=" + Printable(s.dir) : "DOA4_NP_DIR=" + Printable(np_dir)) +
           " is not a path");
    return nullptr;
  }
  FILE* f = nullptr;
  if (_wfopen_s(&f, path.c_str(), appended ? L"ab" : L"wb") != 0 || !f) {
    Refuse(shown);
    return nullptr;
  }
  return f;
}

// LR8's first line of an appended start: "stand-in log: start at <local time, ISO 8601 to the second>, pid <pid>,
// appended" (the local time of the computer the copy runs on; "?" when the clock cannot be read).
std::string StartLine() {
  char when[32] = "?";
  const std::time_t now = std::time(nullptr);
  std::tm local{};
  if (now != std::time_t(-1) && localtime_s(&local, &now) == 0) {
    if (std::strftime(when, sizeof when, "%Y-%m-%dT%H:%M:%S", &local) == 0) std::snprintf(when, sizeof when, "?");
  }
  return std::string("stand-in log: start at ") + when + ", pid " + std::to_string(_getpid()) + ", appended";
}

}  // namespace

bool Lifted() { return g_lifted.load(std::memory_order_acquire); }

void FlushLog() {
  {
    CallLog& log = Calls();
    std::lock_guard<std::mutex> lock(log.mutex);
    if (!log.file) return;
    Put(log, log.fold.Flush(doa4::intro_skip::Frames()));
  }
  live::GapCounts();  // round 5, --diag only: the gap functions' entry counts (rp_gap.cpp), with the log's lock released
}

void LogLine(std::string_view text) { WriteLine(text); }

void OnFrame(uint8_t* base) {
  // The fight hash's end step (rp_hash.h), before the log's gate: the equality control runs without DOA4_RP. Without a
  // writer (both switches unset) it returns at once and reads nothing.
  hash::OnFrame(base);
  if (!Lifted()) return;  // no log open: nothing to write, nothing installed
  const uint32_t frame = doa4::intro_skip::Frames();
  if (frame != 0 && frame % Fold::kPeriod == 0) FlushLog();  // N3: counts reach the file in every process
  live::OnFrame(base);
}

void AtStart() {
  // Every mode, the switch unset included: a run is judged only with audio_mute=true here.
  REXLOG_INFO("[doa4][RP] audio_mute={}", rex::cvar::Query<bool>("audio_mute") ? "true" : "false");
  const Switch& s = Get();
  if (!s.problem.empty()) REXLOG_INFO("[doa4][RP] switch refused: {}; running as the base build", s.problem);
  if (s.hash_session) REXLOG_INFO("[doa4][RP] hash-session control on (DOA4_RP_HASH_SESSION=1)");
  // The fight hash (rp_hash.h): a writer only with DOA4_RP=on or DOA4_RP_HASH_SESSION=1; its file goes beside
  // live_calls.log (DOA4_NP_DIR) and is created at its first line. The look-around fix round (A1): under `log` and `on`
  // it starts after the call log's open attempt (still before guest code), and the retail mode is armed only when the
  // log opened, so a refused copy runs as the base build (no reseed site, no poke); DOA4_RP_HASH_SESSION is unchanged.
  const std::string np_dir = EnvValue("DOA4_NP_DIR");
  const auto start_hash = [&s, &np_dir](bool retail_allowed) {
    hash::Start(s, np_dir, [](std::string_view text) { REXLOG_INFO("{}", text); },
                [] { return doa4::intro_skip::Frames(); },  // the between record's f=, the count live_calls.log prints
                retail_allowed);
  };
  if (s.mode == Mode::kOff) {
    start_hash(false);  // where it always was (no retail mode without `on`)
    return;
  }

  std::string shown;
  bool appended = false;
  FILE* f = OpenCallLog(s, np_dir, shown, appended);
  start_hash(f != nullptr);
  if (!f) return;
  {
    CallLog& log = Calls();
    std::lock_guard<std::mutex> lock(log.mutex);
    log.file = f;
  }
  // LR8: an appended start's first line, through the fold like every line; this process's line counter starts at 0, so
  // this line is its start's 1 and the numbers restart at every start in the file
  if (appended) LogLine(StartLine());
  rex::kernel::xam::live_hooks().log = WriteLine;
  // N4: the mode line only once the log is open (a refusal above prints the refusal alone).
  if (s.mode == Mode::kOn) {
    REXLOG_INFO("[doa4][RP] DOA4_RP=on: copy {} name {} dir {} ping {} poke {} stats {} answers {}", s.index, s.name,
                Printable(s.dir), s.ping_ms, s.poke_frame ? std::to_string(*s.poke_frame) : std::string("none"),
                s.stats_empty ? "empty" : "keep", s.answers_file.empty() ? "none" : Printable(s.answers_file));
  } else {
    REXLOG_INFO("[doa4][RP] DOA4_RP=log: Live calls logged, nothing answered");
  }
  REXLOG_INFO("[doa4][RP] live_calls.log: {}", shown);
  live::Install(s);  // before guest code: the diagnostics and (with `on`) the stand-in's hooks
  g_lifted.store(true, std::memory_order_release);
  REXLOG_INFO("[doa4][RP] the DOA ONLINE block is lifted");
}

}  // namespace doa4::rp
