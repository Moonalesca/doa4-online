// The retail online proof's switch (notes/plans/2026-11-12-doa4-retail-online-proof-plan1.md, "The switch").
//
// A throwaway proof: can the game's own DOA ONLINE mode (Xbox Live) run on this build? The switch is read once at start
// from the environment:
//   DOA4_RP               unset: the base build. `log`: every Xbox Live call the game makes is logged to
//                         live_calls.log and, once that file is open, the DOA ONLINE block (doa4_online_item_block.h)
//                         is lifted; nothing is answered. `on`: `log` plus the stand-in (Task 5; in Task 2 `on`
//                         behaves as `log`). A log that cannot be opened is a refusal: the block stays, no hook is set.
//   DOA4_RP_INDEX         1 or 2: this copy (required with `on`)
//   DOA4_RP_NAME          A-Z and 0-9, 1 to 15 characters: this copy's name (required with `on`)
//   DOA4_RP_DIR           an existing folder this process can create a file in: the meeting place and stats store
//                         shared by both copies (required with `on`)
//   DOA4_RP_PING          1 to 999: the ping in ms the game is told (default 10)
//   DOA4_RP_POKE          a fight frame number: Task 8's difference control (default none: no value)
// Numbers are canonical decimal: digits only, no leading zero (the single digit 0 where zero is allowed).
//   DOA4_RP_STATS         keep or empty: `empty` answers every stats read with "no rows" (default keep): the store
//                         reads every stats view as none, so the read's reply is as with no store (Task 11). The
//                         switch empties the READS only: the stats write (stats_write) still merges into the store.
//   DOA4_RP_HASH_SESSION  unset or 1: Task 8's equality control. Read on its own, whatever DOA4_RP is.
//   DOA4_RP_DIAG          unset or 1: the diagnostics of Task 5 (rp_live.h). Read with `log` and `on`.
//   DOA4_RP_ANSWERS       a file of answers to skip or add (rp_answers.h), read with `on` only. A file that cannot be read
//                         or does not parse refuses the switch, the problem naming the file and the line.
// INDEX, NAME, DIR, PING, POKE, STATS and ANSWERS are read only with `on`, DIAG with `log` or `on`; otherwise they are
// ignored. Any invalid or
// missing value gives a refused switch: kOff with every value at its default (except hash_session, which a valid
// DOA4_RP_HASH_SESSION=1 keeps) and `problem` naming each variable at fault; the game logs one line and runs as the
// base build.
//
// Parse and Get compile without the SDK (tests/host/rp_switch_host_test.cpp builds rp_switch.cpp alone); the game's log
// lines and the Live-call log live in rp_log.cpp.
//
// The Live-call log folds repeated calls (rp_fold.h): the first two of a streak are written, later ones are counted and
// summarised every 600 frames, when the streak ends, and at FlushLog. FlushLog runs every 600 game frames from the
// frame hook that runs in every process (OnFrame, np_session.cpp's hook of sub_824F4498), with or without a record
// session and after a session's quit, and once more where a record session quits (np_session.cpp Quit) and, from the
// look-around fix round (LR8), at the app's OnShutdown after doa4::np::Shutdown. A copy that is killed loses at most the
// last 600 frames' counts of each live streak (the lines written before are on disk: each write is flushed).
//
// Diagnostic lines (DOA4_RP_DIAG=1, rp_live.h) go through the same log and the same fold, so they carry the same
// "<seq> f=<frame> " prefix and are flushed when written.
#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>

#include "rp_answers.h"

namespace doa4::rp {

enum class Mode { kOff, kLog, kOn };

struct Switch {
  Mode mode = Mode::kOff;
  int index = 0;                         // 1 or 2 with kOn, else 0
  std::string name;                      // with kOn, else empty
  std::string dir;                       // with kOn, else empty
  int ping_ms = 10;
  std::optional<uint32_t> poke_frame;    // none: no value
  bool stats_empty = false;
  bool hash_session = false;
  bool diag = false;                     // DOA4_RP_DIAG=1, with kLog or kOn
  std::string answers_file;              // DOA4_RP_ANSWERS as given, with kOn; empty: none
  Answers answers;                       // the file's answers (empty without a file)
  std::string problem;                   // empty when valid
};

// `env` returns a variable's value, or "" when it is unset (an empty value counts as unset). Never throws on a value:
// a DOA4_RP_DIR that cannot be turned into a path (bytes that are not UTF-8) is refused like any other bad value.
Switch Parse(const std::function<std::string(const char*)>& env);

// A value as a problem text shows it: printable ASCII as it is, every other byte as \xHH (so a log line is ASCII).
std::string Printable(std::string_view value);

// The process's switch: Parse over the real environment, once.
const Switch& Get();

// The game build only (rp_log.cpp): prints the start-up lines (the audio_mute value, a refusal, the mode) and, with
// kLog or kOn, opens live_calls.log and installs the SDK's Live-call log hook. Called once, before any guest code runs.
void AtStart();

// The game build only (rp_log.cpp): true once AtStart has opened live_calls.log, which lifts the DOA ONLINE block.
bool Lifted();

// The game build only (rp_log.cpp): writes the fold's pending counts (nothing when the log is not open; a second call
// with nothing reported since writes nothing).
void FlushLog();

// The game build only (rp_log.cpp): one line of the port's own (a diagnostic) through the log and its fold, written as
// "<seq> f=<game frame> <text>" (nothing when the log is not open).
void LogLine(std::string_view text);

// The game build only (rp_log.cpp): the frame hook's step, every game frame in every process (np_session.cpp's hook of
// sub_824F4498, after the frame count): first the fight hash's end step (rp_hash.h: end and match-end lines), which runs
// without DOA4_RP too (the equality control, DOA4_RP_HASH_SESSION=1) and does nothing without a writer; then, only once
// live_calls.log is open, FlushLog every 600 frames and the stand-in's frame step (rp_live.h).
void OnFrame(uint8_t* base);

}  // namespace doa4::rp
