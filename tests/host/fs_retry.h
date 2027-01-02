// For a host test that changes a file or folder which was written a moment ago. Windows sometimes refuses that for a moment (error 5
// or 32, while another program looks at it), and a throwing std::filesystem call then ends the whole program. These try again, as
// often as the game's own renames do. When it stays refused they print why and answer false, for a CHECK.
#pragma once

#include "../../src/doa4_doa2u_import_swap.h"  // RenameNoReplace and its numbers

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <string>
#include <system_error>
#include <thread>

inline bool FsRefused(const std::filesystem::path& path, const std::string& why) {
  const auto name = path.generic_u8string();
  std::printf("  refused: %s: %s\n", std::string(name.begin(), name.end()).c_str(), why.c_str());
  std::fflush(stdout);
  return false;
}

// change(ec) is one call of the std::error_code kind on `path`.
template <typename Change>
bool FsRetried(const std::filesystem::path& path, const Change& change) {
  for (int attempt = 1;; ++attempt) {
    std::error_code ec;
    change(ec);
    if (!ec) return true;
    if (attempt >= doa4::doa2u_import::kRenameTries) return FsRefused(path, ec.message());
    std::this_thread::sleep_for(std::chrono::milliseconds(doa4::doa2u_import::kRenameBackoffMs * attempt));
  }
}

inline bool Removed(const std::filesystem::path& path) {
  return FsRetried(path, [&](std::error_code& ec) { std::filesystem::remove(path, ec); });
}

inline bool Moved(const std::filesystem::path& from, const std::filesystem::path& to) {
  std::string why;
  return doa4::doa2u_import::RenameNoReplace(from, to, &why) || FsRefused(from, why);
}
