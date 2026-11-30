// RecompLauncher support (issue #27). RecompLauncher starts the game with RECOMPLAUNCHER=1 in its environment and
// keeps the game's files up to date itself, so a game it started never runs its own update check (doa4_updater.h:
// Env::launcher; CheckAndUpdate and CheckOnly then answer kUpdatesText and ask nothing). Header only: no .cpp, so the
// updater's host-test runners link nothing new.
#pragma once

#include <cstring>

namespace doa4::launcher {

// `value`: RECOMPLAUNCHER's value as std::getenv returns it (nullptr when it is not set). Only the exact text "1"
// counts: no trimming, no other spelling ("true", "01", " 1" are all false).
inline bool Detected(const char* value) { return value != nullptr && std::strcmp(value, "1") == 0; }

// The answer to every update check in a game RecompLauncher started (the Online tab's message, the np_ctl reply).
inline constexpr const char* kUpdatesText = "Updates come through RecompLauncher.";

}  // namespace doa4::launcher
