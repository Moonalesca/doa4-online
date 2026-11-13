// The retail online proof's switch (rp_switch.h). No SDK: the host test builds this file and rp_answers.cpp alone.
#include "rp_switch.h"

#include <cstdio>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iterator>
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

// Canonical decimal: digits only, no leading zero (the single digit 0 is zero), at most 9 of them (no overflow).
std::optional<uint32_t> Number(std::string_view v) {
  if (!AllDigits(v) || v.size() > 9) return std::nullopt;
  if (v.size() > 1 && v[0] == '0') return std::nullopt;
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
  const std::string shown = "DOA4_RP_DIR=" + Printable(dir);
  fs::path path;
  try {
    path = fs::path(std::u8string(dir.begin(), dir.end()));  // the value is UTF-8; other bytes throw here
  } catch (const std::exception&) {
    return shown + " is not a path";
  }
  if (!fs::exists(path, ec)) return shown + " does not exist";
  if (!fs::is_directory(path, ec)) return shown + " is not a folder";
  const fs::path probe = path / (".rp_write_probe_" + std::to_string(RP_GETPID()));
  FILE* f = nullptr;
#ifdef _WIN32
  if (_wfopen_s(&f, probe.c_str(), L"wb") != 0) f = nullptr;
#else
  f = std::fopen(probe.c_str(), "wb");
#endif
  if (!f) return shown + " takes no new file";
  std::fclose(f);
  fs::remove(probe, ec);
  return {};
}

// The answers file's bytes, or std::nullopt when it cannot be read (not a path, missing, a folder, a read error).
std::optional<std::string> ReadFile(const std::string& file) {
  namespace fs = std::filesystem;
  std::error_code ec;
  fs::path path;
  try {
    path = fs::path(std::u8string(file.begin(), file.end()));
  } catch (const std::exception&) {
    return std::nullopt;
  }
  if (!fs::is_regular_file(path, ec)) return std::nullopt;
  std::ifstream in(path, std::ios::binary);
  if (!in) return std::nullopt;
  std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
  if (in.bad()) return std::nullopt;
  return bytes;
}

}  // namespace

std::string Printable(std::string_view value) {
  static const char kHex[] = "0123456789ABCDEF";
  std::string out;
  for (char c : value) {
    const unsigned char b = static_cast<unsigned char>(c);
    if (b >= 0x20 && b <= 0x7E) {
      out += c;
    } else {
      out += "\\x";
      out += kHex[b >> 4];
      out += kHex[b & 0xF];
    }
  }
  return out;
}

Switch Parse(const std::function<std::string(const char*)>& env) {
  std::vector<std::string> problems;
  Switch s;

  const std::string hash = env("DOA4_RP_HASH_SESSION");
  if (hash == "1") {
    s.hash_session = true;
  } else if (!hash.empty()) {
    problems.push_back("DOA4_RP_HASH_SESSION=" + Printable(hash) + " is not 1");
  }

  const std::string mode = env("DOA4_RP");
  if (mode == "log") {
    s.mode = Mode::kLog;
  } else if (mode == "on") {
    s.mode = Mode::kOn;
  } else if (!mode.empty()) {
    problems.push_back("DOA4_RP=" + Printable(mode) + " is not log or on");
  }

  if (s.mode == Mode::kLog || s.mode == Mode::kOn) {
    const std::string diag = env("DOA4_RP_DIAG");
    if (diag == "1") {
      s.diag = true;
    } else if (!diag.empty()) {
      problems.push_back("DOA4_RP_DIAG=" + Printable(diag) + " is not 1");
    }
  }

  if (s.mode == Mode::kOn) {
    const std::string index = env("DOA4_RP_INDEX");
    if (index == "1" || index == "2") {
      s.index = index[0] - '0';
    } else {
      problems.push_back(index.empty() ? "DOA4_RP_INDEX is missing (1 or 2)"
                                       : "DOA4_RP_INDEX=" + Printable(index) + " is not 1 or 2");
    }

    const std::string name = env("DOA4_RP_NAME");
    if (ValidName(name)) {
      s.name = name;
    } else {
      problems.push_back(name.empty() ? "DOA4_RP_NAME is missing (A-Z, 0-9, 1 to 15 characters)"
                                      : "DOA4_RP_NAME=" + Printable(name) + " is not A-Z, 0-9, 1 to 15 characters");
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
        problems.push_back("DOA4_RP_PING=" + Printable(ping) + " is not 1 to 999");
      }
    }

    if (const std::string poke = env("DOA4_RP_POKE"); !poke.empty()) {
      if (const std::optional<uint32_t> n = Number(poke)) {
        s.poke_frame = *n;
      } else {
        problems.push_back("DOA4_RP_POKE=" + Printable(poke) + " is not a frame number");
      }
    }

    if (const std::string stats = env("DOA4_RP_STATS"); stats == "empty") {
      s.stats_empty = true;
    } else if (!stats.empty() && stats != "keep") {
      problems.push_back("DOA4_RP_STATS=" + Printable(stats) + " is not keep or empty");
    }

    if (const std::string file = env("DOA4_RP_ANSWERS"); !file.empty()) {
      const std::string shown = "DOA4_RP_ANSWERS=" + Printable(file);
      if (const std::optional<std::string> bytes = ReadFile(file); !bytes) {
        problems.push_back(shown + " cannot be read");
      } else if (Answers a = ParseAnswers(*bytes); !a.problem.empty()) {
        problems.push_back(shown + " " + a.problem);
      } else {
        s.answers_file = file;
        s.answers = std::move(a);
      }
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
