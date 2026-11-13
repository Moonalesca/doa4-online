// The retail online proof's switch (notes/plans/2026-11-12-doa4-retail-online-proof-plan1.md, "The switch").
//
// A throwaway proof: can the game's own DOA ONLINE mode (Xbox Live) run on this build? The switch is read once at start
// from the environment:
//   DOA4_RP               unset: the base build. `log`: every Xbox Live call the game makes is logged to
//                         live_calls.log and the DOA ONLINE block (doa4_online_item_block.h) is lifted; nothing is
//                         answered. `on`: `log` plus the stand-in (Task 5; in Task 2 `on` behaves as `log`).
//   DOA4_RP_INDEX         1 or 2: this copy (required with `on`)
//   DOA4_RP_NAME          A-Z and 0-9, 1 to 15 characters: this copy's name (required with `on`)
//   DOA4_RP_DIR           an existing folder this process can create a file in: the meeting place and stats store
//                         shared by both copies (required with `on`)
//   DOA4_RP_PING          1 to 999: the ping in ms the game is told (default 10)
//   DOA4_RP_POKE          a fight frame number, digits only: Task 8's difference control (default none: no value)
//   DOA4_RP_STATS         keep or empty: `empty` answers every stats read with "no rows" (default keep)
//   DOA4_RP_HASH_SESSION  unset or 1: Task 8's equality control. Read on its own, whatever DOA4_RP is.
// INDEX, NAME, DIR, PING, POKE and STATS are read only with `on`; with `log` or unset they are ignored. Any invalid or
// missing value gives a refused switch: kOff with every value at its default (except hash_session, which a valid
// DOA4_RP_HASH_SESSION=1 keeps) and `problem` naming each variable at fault; the game logs one line and runs as the
// base build.
//
// Parse and Get compile without the SDK (tests/host/rp_switch_host_test.cpp builds rp_switch.cpp alone); the game's log
// lines and the Live-call log live in rp_log.cpp.
#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>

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
  std::string problem;                   // empty when valid
};

// `env` returns a variable's value, or "" when it is unset (an empty value counts as unset).
Switch Parse(const std::function<std::string(const char*)>& env);

// The process's switch: Parse over the real environment, once.
const Switch& Get();

// The game build only (rp_log.cpp): prints the start-up lines (the audio_mute value, a refusal, the mode) and, with
// kLog or kOn, installs the SDK's Live-call log hook. Called once, before any guest code runs.
void AtStart();

}  // namespace doa4::rp
