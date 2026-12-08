// Pure portable-mode path helpers and default user-data resolution.
// See doa4_portable.h.

#include "doa4_portable.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <system_error>
#include <vector>

#include "doa4_utf8.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cwchar>
#else
#include <sys/stat.h>
#endif

namespace doa4::portable {

namespace fs = std::filesystem;

namespace {

struct PathParts {
  fs::path::string_type root_name;
  bool has_root_dir = false;
  std::vector<fs::path::string_type> parts;
};

bool ComponentEqual(const fs::path::string_type& a, const fs::path::string_type& b) {
  if (a.empty() && b.empty()) return true;
#ifdef _WIN32
  return CompareStringOrdinal(a.c_str(), static_cast<int>(a.size()),
                              b.c_str(), static_cast<int>(b.size()),
                              TRUE) == CSTR_EQUAL;
#else
  return a == b;
#endif
}

PathParts Decompose(const fs::path& p) {
  PathParts out;
  const fs::path norm = p.lexically_normal();
  out.root_name = norm.root_name().native();
  out.has_root_dir = norm.has_root_directory();
  const fs::path dot(".");
  for (const fs::path& part : norm.relative_path()) {
    const auto& native = part.native();
    if (native.empty() || part == dot) continue;
    out.parts.push_back(native);
  }
  return out;
}

bool IsInsideOrEqualParts(const PathParts& cand, const PathParts& root) {
  if (cand.has_root_dir != root.has_root_dir) return false;
  if (!ComponentEqual(cand.root_name, root.root_name)) return false;
  if (cand.parts.size() < root.parts.size()) return false;
  for (size_t i = 0; i < root.parts.size(); ++i) {
    if (!ComponentEqual(cand.parts[i], root.parts[i])) return false;
  }
  if (cand.parts.size() > root.parts.size() &&
      cand.parts[root.parts.size()] == fs::path("..").native()) {
    return false;
  }
  return true;
}

fs::path NearestExistingAncestor(const fs::path& p) {
  if (p.empty()) return {};
  std::error_code ec;
  fs::path cur = fs::absolute(p, ec);
  if (ec || cur.empty()) cur = p;
  cur = cur.lexically_normal();
  while (cur.has_relative_path() && (cur.filename().empty() || cur.filename() == ".")) {
    fs::path parent = cur.parent_path();
    if (parent == cur) break;
    cur = std::move(parent);
  }
  while (!cur.empty()) {
    ec.clear();
    if (fs::exists(cur, ec) && !ec) return cur;
    fs::path parent = cur.parent_path();
    if (parent == cur) break;
    cur = std::move(parent);
  }
  return {};
}

#ifdef _WIN32
std::wstring GetVolumePath(const fs::path& existing) {
  std::wstring buf(std::max<size_t>(existing.native().size() + 2, MAX_PATH + 1), L'\0');
  for (int attempt = 0; attempt < 6; ++attempt) {
    if (GetVolumePathNameW(existing.c_str(), buf.data(), static_cast<DWORD>(buf.size()))) {
      buf.resize(std::wcslen(buf.c_str()));
      return buf;
    }
    const DWORD err = GetLastError();
    if (err != ERROR_FILENAME_EXCED_RANGE && err != ERROR_INSUFFICIENT_BUFFER) {
      return {};
    }
    buf.resize(buf.size() * 2, L'\0');
  }
  return {};
}
#endif

}  // namespace

bool IsDirWritable(const fs::path& dir) {
  if (dir.empty()) return false;
  std::error_code ec;
  if (!fs::is_directory(dir, ec) || ec) return false;

  static std::atomic<uint64_t> counter{0};
  const auto ns = std::chrono::steady_clock::now().time_since_epoch().count();
  const uint64_t seq = counter.fetch_add(1, std::memory_order_relaxed);
  const fs::path probe =
      dir / (".doa4_write_probe_" + std::to_string(ns) + "_" + std::to_string(seq));

  std::ofstream out(probe, std::ios::out | std::ios::binary | std::ios::trunc);
  if (!out.is_open()) return false;
  out.put('\0');
  out.flush();
  const bool wrote = static_cast<bool>(out);
  out.close();

  std::error_code rm_ec;
  fs::remove(probe, rm_ec);
  return wrote && !rm_ec;
}

bool DirHasContent(const fs::path& dir) {
  if (dir.empty()) return false;
  std::error_code ec;
  if (!fs::is_directory(dir, ec) || ec) return false;
  fs::directory_iterator it(dir, ec);
  if (ec) return false;
  return it != fs::directory_iterator{};
}

bool IsInsideOrEqual(const fs::path& candidate, const fs::path& root) {
  if (candidate.empty() || root.empty()) return false;
  return IsInsideOrEqualParts(Decompose(candidate), Decompose(root));
}

bool IsSameVolume(const fs::path& a, const fs::path& b) {
  const fs::path ea = NearestExistingAncestor(a);
  const fs::path eb = NearestExistingAncestor(b);
  if (ea.empty() || eb.empty()) return false;
#ifdef _WIN32
  const std::wstring va = GetVolumePath(ea);
  const std::wstring vb = GetVolumePath(eb);
  if (va.empty() || vb.empty()) return false;
  return ComponentEqual(va, vb);
#else
  struct stat sa {};
  struct stat sb {};
  if (::stat(ea.c_str(), &sa) != 0 || ::stat(eb.c_str(), &sb) != 0) return false;
  return sa.st_dev == sb.st_dev;
#endif
}

fs::path ResolveSavedPath(const fs::path& exe_dir, const fs::path& saved) {
  if (saved.empty()) return {};
  if (saved.is_relative() && !exe_dir.empty()) {
    return (exe_dir / saved).lexically_normal();
  }
  return saved.lexically_normal();
}

std::string FormatSavedPath(const fs::path& exe_dir, const fs::path& target) {
  if (target.empty()) return {};
  if (!exe_dir.empty()) {
    const PathParts cand = Decompose(target);
    const PathParts root = Decompose(exe_dir);
    if (IsInsideOrEqualParts(cand, root)) {
      if (cand.parts.size() == root.parts.size()) {
        return ".";
      }
      fs::path rel;
      for (size_t i = root.parts.size(); i < cand.parts.size(); ++i) {
        rel /= fs::path(cand.parts[i]);
      }
      return doa4::Utf8Generic(rel);
    }
  }
  return doa4::Utf8Generic(target.lexically_normal());
}

UserDataDecision ResolveUserData(const UserDataInputs& in) {
  using gamefiles::UserDataSource;
  if (!in.cli_dir.empty()) {
    return {in.cli_dir, UserDataSource::kCommandLine, false};
  }
  if (!in.saved_dir.empty()) {
    return {ResolveSavedPath(in.exe_dir, in.saved_dir), UserDataSource::kSaved, false};
  }
  const fs::path portable_dir =
      in.exe_dir.empty() ? fs::path{} : (in.exe_dir / "user").lexically_normal();
  if (!portable_dir.empty() && in.portable_has_content) {
    return {portable_dir, UserDataSource::kDefault, false};
  }
  if (!portable_dir.empty() && in.exe_writable) {
    if (in.legacy_has_content && !in.legacy_dir.empty()) {
      return {in.legacy_dir, UserDataSource::kDefault, true};
    }
    return {portable_dir, UserDataSource::kDefault, false};
  }
  return {in.legacy_dir, UserDataSource::kDefault, false};
}

}  // namespace doa4::portable
