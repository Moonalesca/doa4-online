// The retail online proof's start-up lines and its Live-call log (rp_switch.h). The game build only (needs the SDK).
//
// AtStart runs once in OnPostLoadXexImage (dead_or_alive_4_app.h), before any guest code: the game calls XNetStartup at
// boot. With DOA4_RP=log or on it fills the SDK's hook table (rex/system/xam/live_hooks.h) with `log` only, which
// appends each line to live_calls.log as "<seq> f=<game frame> <line>". The frame is intro_skip::Frames(), the count of
// frame-function calls (calls made before the first frame carry f=0). The file goes to <DOA4_NP_DIR>/live_calls.log
// when DOA4_NP_DIR is set; without it, under `on`, to <DOA4_RP_DIR>/live_calls_<index>.log, and under `log` nowhere
// (one line says so). In Task 2 `on` is `log`: the stand-in comes in Task 5.
#include "rp_switch.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <mutex>
#include <string>
#include <string_view>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/system/xam/live_hooks.h>

#include "../doa4_intro_skip.h"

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
};
CallLog& Calls() {
  static CallLog* log = new CallLog;
  return *log;
}

void WriteLine(std::string_view line) {
  const uint32_t frame = doa4::intro_skip::Frames();
  CallLog& log = Calls();
  std::lock_guard<std::mutex> lock(log.mutex);
  if (!log.file) return;
  ++log.seq;
  std::fprintf(log.file, "%llu f=%u %.*s\n", static_cast<unsigned long long>(log.seq), frame, int(line.size()),
               line.data());
  std::fflush(log.file);  // a crash or exit(1) keeps every line written so far
}

}  // namespace

void AtStart() {
  // Every mode, the switch unset included: a run is judged only with audio_mute=true here.
  REXLOG_INFO("[doa4][RP] audio_mute={}", rex::cvar::Query<bool>("audio_mute") ? "true" : "false");
  const Switch& s = Get();
  if (!s.problem.empty()) REXLOG_INFO("[doa4][RP] switch refused: {}; running as the base build", s.problem);
  if (s.hash_session) REXLOG_INFO("[doa4][RP] hash-session control on (DOA4_RP_HASH_SESSION=1)");
  if (s.mode == Mode::kOff) return;

  if (s.mode == Mode::kOn) {
    REXLOG_INFO("[doa4][RP] DOA4_RP=on: copy {} name {} dir {} ping {} poke {} stats {} (Task 2: as log, no stand-in)",
                s.index, s.name, s.dir, s.ping_ms, s.poke_frame ? std::to_string(*s.poke_frame) : std::string("none"),
                s.stats_empty ? "empty" : "keep");
  } else {
    REXLOG_INFO("[doa4][RP] DOA4_RP=log: Live calls logged, nothing answered");
  }
  REXLOG_INFO("[doa4][RP] the DOA ONLINE block is lifted");

  std::filesystem::path path;
  if (const std::string np_dir = EnvValue("DOA4_NP_DIR"); !np_dir.empty()) {
    path = std::filesystem::path(std::u8string(np_dir.begin(), np_dir.end())) / "live_calls.log";
  } else if (s.mode == Mode::kOn) {
    path = std::filesystem::path(std::u8string(s.dir.begin(), s.dir.end())) /
           ("live_calls_" + std::to_string(s.index) + ".log");
  } else {
    REXLOG_INFO("[doa4][RP] live_calls.log off: DOA4_NP_DIR not set");
    return;
  }
  const std::u8string u8 = path.u8string();
  const std::string shown(u8.begin(), u8.end());
  FILE* f = nullptr;
  if (_wfopen_s(&f, path.c_str(), L"wb") != 0 || !f) {
    REXLOG_WARN("[doa4][RP] live_calls.log not opened: {}", shown);
    return;
  }
  {
    CallLog& log = Calls();
    std::lock_guard<std::mutex> lock(log.mutex);
    log.file = f;
  }
  rex::kernel::xam::live_hooks().log = WriteLine;
  REXLOG_INFO("[doa4][RP] live_calls.log: {}", shown);
}

}  // namespace doa4::rp
