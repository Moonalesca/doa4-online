// The retail online proof's start-up lines and its Live-call log (rp_switch.h). The game build only (needs the SDK).
//
// AtStart runs once in OnPostLoadXexImage (dead_or_alive_4_app.h), before any guest code: the game calls XNetStartup at
// boot. With DOA4_RP=log or on it opens live_calls.log and only then fills the SDK's hook table
// (rex/system/xam/live_hooks.h) with `log` and lifts the DOA ONLINE block (Lifted()). The file goes to
// <DOA4_NP_DIR>/live_calls.log when DOA4_NP_DIR is set (the path built as np_session.cpp builds its own folder, so both
// write into the same folder for any name); without it, under `on`, to <DOA4_RP_DIR>/live_calls_<index>.log, and under
// `log` nowhere. A log that is not opened (no folder, a folder that is not a path, a file that cannot be created) is a
// refusal: one line, no hook, the block stays. In Task 2 `on` is `log`: the stand-in comes in Task 5.
//
// Each line the SDK hands over goes through the repeat fold (rp_fold.h) under the log's lock and is written as
// "<seq> f=<game frame> <line>". The frame is intro_skip::Frames(), the count of frame-function calls (calls made before
// the first frame carry f=0), read inside the lock so f= never goes down as seq goes up. FlushLog writes the fold's
// pending counts; a record session calls it where it quits (np_session.cpp Quit).
#include "rp_switch.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/system/xam/live_hooks.h>

#include "../doa4_intro_skip.h"
#include "rp_fold.h"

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

}  // namespace

bool Lifted() { return g_lifted.load(std::memory_order_acquire); }

void FlushLog() {
  CallLog& log = Calls();
  std::lock_guard<std::mutex> lock(log.mutex);
  if (!log.file) return;
  Put(log, log.fold.Flush(doa4::intro_skip::Frames()));
}

void AtStart() {
  // Every mode, the switch unset included: a run is judged only with audio_mute=true here.
  REXLOG_INFO("[doa4][RP] audio_mute={}", rex::cvar::Query<bool>("audio_mute") ? "true" : "false");
  const Switch& s = Get();
  if (!s.problem.empty()) REXLOG_INFO("[doa4][RP] switch refused: {}; running as the base build", s.problem);
  if (s.hash_session) REXLOG_INFO("[doa4][RP] hash-session control on (DOA4_RP_HASH_SESSION=1)");
  if (s.mode == Mode::kOff) return;

  if (s.mode == Mode::kOn) {
    REXLOG_INFO("[doa4][RP] DOA4_RP=on: copy {} name {} dir {} ping {} poke {} stats {} (Task 2: as log, no stand-in)",
                s.index, s.name, Printable(s.dir), s.ping_ms,
                s.poke_frame ? std::to_string(*s.poke_frame) : std::string("none"), s.stats_empty ? "empty" : "keep");
  } else {
    REXLOG_INFO("[doa4][RP] DOA4_RP=log: Live calls logged, nothing answered");
  }

  // No value may end the game here: a value that cannot be turned into a path is a refusal (M1).
  std::filesystem::path path;
  std::string shown;
  const std::string np_dir = EnvValue("DOA4_NP_DIR");
  try {
    if (!np_dir.empty()) {
      // As np_session.cpp Start builds s.dir: the variable's bytes in the process code page.
      path = std::filesystem::path(np_dir) / "live_calls.log";
    } else if (s.mode == Mode::kOn) {
      path = std::filesystem::path(std::u8string(s.dir.begin(), s.dir.end())) /
             ("live_calls_" + std::to_string(s.index) + ".log");
    } else {
      Refuse("DOA4_NP_DIR not set");
      return;
    }
    const std::u8string u8 = path.u8string();
    shown = Printable(std::string(u8.begin(), u8.end()));
  } catch (const std::exception&) {
    Refuse((np_dir.empty() ? "DOA4_RP_DIR=" + Printable(s.dir) : "DOA4_NP_DIR=" + Printable(np_dir)) +
           " is not a path");
    return;
  }
  FILE* f = nullptr;
  if (_wfopen_s(&f, path.c_str(), L"wb") != 0 || !f) {
    Refuse(shown);
    return;
  }
  {
    CallLog& log = Calls();
    std::lock_guard<std::mutex> lock(log.mutex);
    log.file = f;
  }
  rex::kernel::xam::live_hooks().log = WriteLine;
  REXLOG_INFO("[doa4][RP] live_calls.log: {}", shown);
  g_lifted.store(true, std::memory_order_release);
  REXLOG_INFO("[doa4][RP] the DOA ONLINE block is lifted");
}

}  // namespace doa4::rp
