// The retail online proof's switch (rp_switch.h). No SDK: the host test builds this file alone.
#include "rp_switch.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string_view>
#include <system_error>
#include <vector>

#ifdef _WIN32
#include <process.h>
#define RP_GETPID _getpid
#else
#include <unistd.h>
#define RP_GETPID getpid
#endif

namespace doa4::rp {
namespace {

bool AllDigits(std::string_view v) {
  if (v.empty()) return false;
  for (char c : v) {
    if (c < '0' || c > '9') return false;
  }
  return true;
}

// Digits only, at most 9 of them (no overflow), as a number.
std::optional<uint32_t> Number(std::string_view v) {
  if (!AllDigits(v) || v.size() > 9) return std::nullopt;
  uint32_t n = 0;
  for (char c : v) n = n * 10 + uint32_t(c - '0');
  return n;
}

bool ValidName(std::string_view v) {
  if (v.empty() || v.size() > 15) return false;
  for (char c : v) {
    const bool upper = c >= 'A' && c <= 'Z';
    const bool digit = c >= '0' && c <= '9';
    if (!upper && !digit) return false;
  }
  return true;
}

// The folder exists, is a folder, and this process can create (and remove) a file in it. Empty when it is usable.
std::string FolderProblem(const std::string& dir) {
  namespace fs = std::filesystem;
  std::error_code ec;
  const fs::path path(std::u8string(dir.begin(), dir.end()));  // the value is UTF-8
  if (!fs::exists(path, ec)) return "DOA4_RP_DIR=" + dir + " does not exist";
  if (!fs::is_directory(path, ec)) return "DOA4_RP_DIR=" + dir + " is not a folder";
  const fs::path probe = path / (".rp_write_probe_" + std::to_string(RP_GETPID()));
  FILE* f = nullptr;
#ifdef _WIN32
  if (_wfopen_s(&f, probe.c_str(), L"wb") != 0) f = nullptr;
#else
  f = std::fopen(probe.c_str(), "wb");
#endif
  if (!f) return "DOA4_RP_DIR=" + dir + " takes no new file";
  std::fclose(f);
  fs::remove(probe, ec);
  return {};
}

}  // namespace

Switch Parse(const std::function<std::string(const char*)>& env) {
  std::vector<std::string> problems;
  Switch s;

  const std::string hash = env("DOA4_RP_HASH_SESSION");
  if (hash == "1") {
    s.hash_session = true;
  } else if (!hash.empty()) {
    problems.push_back("DOA4_RP_HASH_SESSION=" + hash + " is not 1");
  }

  const std::string mode = env("DOA4_RP");
  if (mode == "log") {
    s.mode = Mode::kLog;
  } else if (mode == "on") {
    s.mode = Mode::kOn;
  } else if (!mode.empty()) {
    problems.push_back("DOA4_RP=" + mode + " is not log or on");
  }

  if (s.mode == Mode::kOn) {
    const std::string index = env("DOA4_RP_INDEX");
    if (index == "1" || index == "2") {
      s.index = index[0] - '0';
    } else {
      problems.push_back(index.empty() ? "DOA4_RP_INDEX is missing (1 or 2)"
                                       : "DOA4_RP_INDEX=" + index + " is not 1 or 2");
    }

    const std::string name = env("DOA4_RP_NAME");
    if (ValidName(name)) {
      s.name = name;
    } else {
      problems.push_back(name.empty() ? "DOA4_RP_NAME is missing (A-Z, 0-9, 1 to 15 characters)"
                                      : "DOA4_RP_NAME=" + name + " is not A-Z, 0-9, 1 to 15 characters");
    }

    const std::string dir = env("DOA4_RP_DIR");
    if (dir.empty()) {
      problems.push_back("DOA4_RP_DIR is missing (a folder)");
    } else if (std::string why = FolderProblem(dir); !why.empty()) {
      problems.push_back(why);
    } else {
      s.dir = dir;
    }

    if (const std::string ping = env("DOA4_RP_PING"); !ping.empty()) {
      const std::optional<uint32_t> n = Number(ping);
      if (n && *n >= 1 && *n <= 999) {
        s.ping_ms = int(*n);
      } else {
        problems.push_back("DOA4_RP_PING=" + ping + " is not 1 to 999");
      }
    }

    if (const std::string poke = env("DOA4_RP_POKE"); !poke.empty()) {
      if (const std::optional<uint32_t> n = Number(poke)) {
        s.poke_frame = *n;
      } else {
        problems.push_back("DOA4_RP_POKE=" + poke + " is not a frame number");
      }
    }

    if (const std::string stats = env("DOA4_RP_STATS"); stats == "empty") {
      s.stats_empty = true;
    } else if (!stats.empty() && stats != "keep") {
      problems.push_back("DOA4_RP_STATS=" + stats + " is not keep or empty");
    }
  }

  if (problems.empty()) return s;
  // Refused: the base build, as if DOA4_RP were unset. The hash-session control is read whatever DOA4_RP is, so a valid
  // DOA4_RP_HASH_SESSION=1 stays (s.hash_session is false when that variable itself was refused).
  Switch refused;
  refused.hash_session = s.hash_session;
  for (const std::string& p : problems) {
    if (!refused.problem.empty()) refused.problem += ", ";
    refused.problem += p;
  }
  return refused;
}

const Switch& Get() {
  static const Switch s = Parse([](const char* name) -> std::string {
#ifdef _WIN32
    char* v = nullptr;
    size_t size = 0;
    if (_dupenv_s(&v, &size, name) != 0 || !v) return std::string();
    std::string value(v);
    std::free(v);
    return value;
#else
    const char* v = std::getenv(name);
    return v ? std::string(v) : std::string();
#endif
  });
  return s;
}

}  // namespace doa4::rp
