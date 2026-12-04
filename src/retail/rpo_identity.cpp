// Real online, milestone 1: the identity file and the name rules. See rpo_identity.h.
#include "rpo_identity.h"

#include <array>
#include <cerrno>
#include <cstdio>
#include <fstream>
#include <optional>
#include <system_error>
#include <utility>

#include "rpo_addr.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif

namespace doa4::rpo {

namespace {

namespace fs = std::filesystem;

constexpr size_t kMaxName = 15;

detail::SaveHook& Hook() {
  static detail::SaveHook hook;
  return hook;
}

bool HookOk(detail::SaveStage stage, const fs::path& tmp, const fs::path& file) {
  const detail::SaveHook& hook = Hook();
  return !hook || hook(stage, tmp, file);
}

// <file>.<16 hex from OsRandom>.tmp: a temp name of this save's own (F2); nullopt when OsRandom fails.
std::optional<fs::path> NewTempOf(const fs::path& file) {
  static const char kHex[] = "0123456789abcdef";
  std::array<uint8_t, 8> r{};
  if (!crypto::OsRandom(r)) return std::nullopt;
  std::string tail = ".";
  for (uint8_t b : r) {
    tail += kHex[b >> 4];
    tail += kHex[b & 15];
  }
  tail += ".tmp";
  fs::path t = file;
  t += tail;
  return t;
}

// Creates `tmp` exclusively, writes `text`, flushes it to the disk (F3), closes it. On any failure it removes `tmp`
// (when it made it) and returns false.
bool WriteTemp(const fs::path& tmp, const fs::path& file, const std::string& text) {
  bool ok = true;
#ifdef _WIN32
  HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) return false;
  DWORD done = 0;
  ok = WriteFile(h, text.data(), DWORD(text.size()), &done, nullptr) != 0 && done == DWORD(text.size());
  ok = ok && FlushFileBuffers(h) != 0;  // to the disk, not only to the OS
  ok = ok && HookOk(detail::SaveStage::kSynced, tmp, file);
  if (CloseHandle(h) == 0) ok = false;
#else
  const int fd = ::open(tmp.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
  if (fd < 0) return false;
  size_t off = 0;
  while (ok && off < text.size()) {
    const ssize_t n = ::write(fd, text.data() + off, text.size() - off);
    if (n < 0) {
      if (errno != EINTR) ok = false;
      continue;
    }
    off += size_t(n);
  }
  ok = ok && ::fsync(fd) == 0;  // to the disk, not only to the OS
  ok = ok && HookOk(detail::SaveStage::kSynced, tmp, file);
  if (::close(fd) != 0) ok = false;
#endif
  if (!ok) {
    std::error_code ec;
    fs::remove(tmp, ec);
  }
  return ok;
}

enum class Commit { kDone, kExists, kFailed };

detail::LinkHook& LinkHookRef() {
  static detail::LinkHook hook;
  return hook;
}

// The no-replace commit's first step: a hard link then unlink of the temp (POSIX), a move without replacing
// (Windows). 0 when `file` now holds the temp's bytes, else an errno value (EEXIST: `file` exists). The test seam may
// stand in for it (detail::SetLinkHookForTest).
int LinkStep(const fs::path& tmp, const fs::path& file) {
  if (const detail::LinkHook& hook = LinkHookRef(); hook) {
    if (const std::optional<int> forced = hook(tmp, file)) return *forced;
  }
#ifdef _WIN32
  if (MoveFileExW(tmp.c_str(), file.c_str(), MOVEFILE_WRITE_THROUGH) != 0) return 0;
  const DWORD e = GetLastError();
  return (e == ERROR_ALREADY_EXISTS || e == ERROR_FILE_EXISTS) ? EEXIST : EIO;
#else
  if (::link(tmp.c_str(), file.c_str()) != 0) return errno;
  ::unlink(tmp.c_str());
  return 0;
#endif
}

// link() failed because this folder has no hard links (FAT, exFAT, some FUSE or SMB mounts), not because of the file.
bool NoHardLinks(int e) { return e == EPERM || e == ENOTSUP || e == EOPNOTSUPP || e == ENOSYS || e == EXDEV; }

// Moves `tmp` to `file` only when `file` does not exist, without a hard link (N1). First renameat2(RENAME_NOREPLACE)
// where the system has it (atomic); where it is missing or the filesystem refuses it, a rename checked first by
// symlink_status (lstat). A NARROW WINDOW REMAINS in that last step: a file another process creates between the check
// and the rename is replaced. It is reached only on a folder with neither hard links nor RENAME_NOREPLACE.
Commit RenameNoReplace(const fs::path& tmp, const fs::path& file) {
#if !defined(_WIN32) && defined(RENAME_NOREPLACE)
  if (::renameat2(AT_FDCWD, tmp.c_str(), AT_FDCWD, file.c_str(), RENAME_NOREPLACE) == 0) return Commit::kDone;
  if (errno == EEXIST) return Commit::kExists;
  if (errno != EINVAL && errno != ENOSYS && errno != ENOTSUP && errno != EOPNOTSUPP) return Commit::kFailed;
#endif
  std::error_code ec;
  const fs::file_status st = fs::symlink_status(file, ec);
  if (st.type() != fs::file_type::not_found) return fs::exists(st) ? Commit::kExists : Commit::kFailed;
  fs::rename(tmp, file, ec);
  return ec ? Commit::kFailed : Commit::kDone;
}

// Moves `tmp` to `file`. replace: over an existing file. Not replace: only when `file` does not exist (kExists
// otherwise), so a file another process made after our check is never replaced (F2), with the fallback above where
// the folder has no hard links (N1).
Commit CommitTemp(const fs::path& tmp, const fs::path& file, bool replace) {
  Commit c = Commit::kFailed;
  if (replace) {
#ifdef _WIN32
    const DWORD flags = MOVEFILE_WRITE_THROUGH | MOVEFILE_REPLACE_EXISTING;
    c = MoveFileExW(tmp.c_str(), file.c_str(), flags) != 0 ? Commit::kDone : Commit::kFailed;
#else
    c = std::rename(tmp.c_str(), file.c_str()) == 0 ? Commit::kDone : Commit::kFailed;
#endif
  } else {
    const int e = LinkStep(tmp, file);
    if (e == 0) {
      c = Commit::kDone;
    } else if (e == EEXIST) {
      c = Commit::kExists;
    } else if (NoHardLinks(e)) {
      c = RenameNoReplace(tmp, file);
    }
  }
#ifndef _WIN32
  // The rename or link is durable once the folder is flushed. A failure here leaves the new file in place, so the
  // save still counts as done.
  if (c == Commit::kDone) {
    const fs::path dir = file.parent_path().empty() ? fs::path(".") : file.parent_path();
    const int dfd = ::open(dir.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (dfd >= 0) {
      (void)::fsync(dfd);
      ::close(dfd);
    }
  }
#endif
  return c;
}

int HexDigit(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

std::optional<crypto::Key32> ParseSeed(std::string_view v) {
  crypto::Key32 k{};
  if (v.size() != k.size() * 2) return std::nullopt;
  for (size_t i = 0; i < k.size(); ++i) {
    const int hi = HexDigit(v[2 * i]);
    const int lo = HexDigit(v[2 * i + 1]);
    if (hi < 0 || lo < 0) return std::nullopt;
    k[i] = uint8_t((hi << 4) | lo);
  }
  return k;
}

// 1 to 10 decimal digits, then 0 or a ValidNumber.
std::optional<uint32_t> ParseNumber(std::string_view v) {
  if (v.empty() || v.size() > 10) return std::nullopt;
  uint64_t n = 0;
  for (char c : v) {
    if (c < '0' || c > '9') return std::nullopt;
    n = n * 10 + uint64_t(c - '0');
  }
  if (n > 0xFFFFFFFFull) return std::nullopt;
  const uint32_t v32 = uint32_t(n);
  if (v32 != 0 && !ValidNumber(v32)) return std::nullopt;
  return v32;
}

std::optional<Identity> Parse(std::string_view text) {
  std::optional<std::string_view> v, seed, name, number;
  size_t at = 0;
  while (at < text.size()) {
    size_t end = text.find('\n', at);
    if (end == std::string_view::npos) end = text.size();
    std::string_view line = text.substr(at, end - at);
    at = end + 1;
    if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
    if (line.empty()) continue;
    const size_t eq = line.find('=');
    if (eq == std::string_view::npos) return std::nullopt;
    const std::string_view key = line.substr(0, eq);
    const std::string_view value = line.substr(eq + 1);
    std::optional<std::string_view>* slot = nullptr;
    if (key == "v") slot = &v;
    else if (key == "seed") slot = &seed;
    else if (key == "name") slot = &name;
    else if (key == "number") slot = &number;
    else return std::nullopt;  // a key it does not know
    if (slot->has_value()) return std::nullopt;  // a key given twice
    *slot = value;
  }
  if (!v || !seed || !name || !number) return std::nullopt;
  if (*v != "1") return std::nullopt;
  const std::optional<crypto::Key32> k = ParseSeed(*seed);
  if (!k) return std::nullopt;
  const std::optional<uint32_t> n = ParseNumber(*number);
  if (!n) return std::nullopt;
  Identity id;
  id.seed = *k;
  id.name = SanitiseName(*name);
  id.number = *n;
  return id;
}

std::string Format(const Identity& id) {
  static const char kHex[] = "0123456789abcdef";
  std::string s = "v=1\nseed=";
  for (uint8_t b : id.seed) {
    s += kHex[b >> 4];
    s += kHex[b & 15];
  }
  s += "\nname=";
  s += id.name;
  s += "\nnumber=";
  s += std::to_string(id.number);
  s += "\n";
  return s;
}

// "PLAYER" plus 4 decimal digits from OsRandom (bytes 250-255 are skipped, so every digit is equally likely).
std::optional<std::string> NewName() {
  std::string name = "PLAYER";
  for (int round = 0; round < 8 && name.size() < 10; ++round) {
    std::array<uint8_t, 16> r{};
    if (!crypto::OsRandom(r)) return std::nullopt;
    for (uint8_t b : r) {
      if (name.size() == 10) break;
      if (b < 250) name += char('0' + b % 10);
    }
  }
  if (name.size() != 10) return std::nullopt;
  return name;
}

// Writes `id` to a temp file of its own, flushed, then commits it (see CommitTemp). The temp file never outlives a
// failed or refused commit.
Commit Store(const fs::path& file, const Identity& id, bool replace) {
  const std::optional<fs::path> tmp = NewTempOf(file);
  if (!tmp) return Commit::kFailed;
  if (!WriteTemp(*tmp, file, Format(id))) return Commit::kFailed;
  Commit c = Commit::kFailed;
  if (HookOk(detail::SaveStage::kBeforeCommit, *tmp, file)) c = CommitTemp(*tmp, file, replace);
  if (c != Commit::kDone) {
    std::error_code ec;
    fs::remove(*tmp, ec);
  }
  return c;
}

enum class ReadResult { kOk, kUnreadable, kTooBig };

// Reads at most kIdentityMaxBytes + 1 bytes. The stream is closed when this returns, before anything is parsed (F1).
ReadResult ReadText(const fs::path& file, std::string* text) {
  std::ifstream in(file, std::ios::binary);
  if (!in.is_open()) return ReadResult::kUnreadable;
  text->assign(kIdentityMaxBytes + 1, '\0');
  in.read(text->data(), std::streamsize(text->size()));
  if (in.bad()) return ReadResult::kUnreadable;
  text->resize(size_t(in.gcount()));
  return text->size() > kIdentityMaxBytes ? ReadResult::kTooBig : ReadResult::kOk;
}

// The file exists (or its state cannot be told): it is read, never written.
Identity ReadExisting(const fs::path& file, IdentityError& err) {
  std::error_code ec;
  const fs::file_status st = fs::status(file, ec);  // follows a link: a dangling one is not_found here
  if (ec || st.type() != fs::file_type::regular) {
    err = IdentityError::kUnreadable;
    return {};
  }
  std::string text;
  const ReadResult r = ReadText(file, &text);
  if (r == ReadResult::kUnreadable) {
    err = IdentityError::kUnreadable;
    return {};
  }
  if (r == ReadResult::kTooBig) {
    err = IdentityError::kMalformed;
    return {};
  }
  const std::optional<Identity> id = Parse(text);
  if (!id) {
    err = IdentityError::kMalformed;
    return {};
  }
  err = IdentityError::kNone;
  return *id;
}

}  // namespace

namespace detail {
void SetSaveHookForTest(SaveHook hook) { Hook() = std::move(hook); }
void SetLinkHookForTest(LinkHook hook) { LinkHookRef() = std::move(hook); }
}  // namespace detail

// TypedName and ValidName differ only in the first byte; each is written out whole so that every range edge of each
// rule is its own code (and its own test rows). The first byte is checked by the first-byte rule alone, the later
// bytes by the loop alone.
bool TypedName(std::string_view name) {
  if (name.empty() || name.size() > kMaxName) return false;
  const char first = name[0];
  const bool letter_first = (first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z');
  if (!letter_first) return false;
  for (size_t i = 1; i < name.size(); ++i) {
    const char c = name[i];
    const bool letter = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    const bool digit = c >= '0' && c <= '9';
    if (!letter && !digit && c != ' ') return false;
    if (c == ' ' && name[i - 1] == ' ') return false;  // no two spaces in a row
  }
  return name.back() != ' ';
}

bool ValidName(std::string_view name) {
  if (name.empty() || name.size() > kMaxName) return false;
  const char first = name[0];
  const bool alnum_first =
      (first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z') || (first >= '0' && first <= '9');
  if (!alnum_first) return false;
  for (size_t i = 1; i < name.size(); ++i) {
    const char c = name[i];
    const bool letter = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    const bool digit = c >= '0' && c <= '9';
    if (!letter && !digit && c != ' ') return false;
    if (c == ' ' && name[i - 1] == ' ') return false;  // no two spaces in a row
  }
  return name.back() != ' ';
}

std::string SanitiseName(std::string_view name) {
  std::string kept;  // (1) keep A-Z, a-z, 0-9 and space (case kept), drop every other byte
  for (char c : name) {
    const bool letter = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    const bool digit = c >= '0' && c <= '9';
    if (letter || digit || c == ' ') kept += c;
  }
  std::string out;  // (2) fold each run of spaces to one
  for (char c : kept) {
    if (c == ' ' && !out.empty() && out.back() == ' ') continue;
    out += c;
  }
  if (!out.empty() && out.front() == ' ') out.erase(0, 1);  // (3) drop a leading space
  if (!out.empty() && out.back() == ' ') out.pop_back();    // (3) and a trailing one
  if (out.size() > kMaxName) out.resize(kMaxName);          // (4) cut to 15 bytes
  if (!out.empty() && out.back() == ' ') out.pop_back();    // (5) drop a trailing space again
  if (out.empty()) return "PLAYER";                         // (6)
  return out;
}

bool SaveIdentity(const fs::path& file, const Identity& identity) {
  if (!ValidName(identity.name)) return false;
  if (identity.number != 0 && !ValidNumber(identity.number)) return false;
  return Store(file, identity, /*replace=*/true) == Commit::kDone;
}

// Task 16a (R126): Store's steps with the bytes given, always replacing; the helpers are unchanged.
bool ReplaceFileBytes(const fs::path& file, std::string_view bytes) {
  const std::optional<fs::path> tmp = NewTempOf(file);
  if (!tmp) return false;
  if (!WriteTemp(*tmp, file, std::string(bytes))) return false;
  Commit c = Commit::kFailed;
  if (HookOk(detail::SaveStage::kBeforeCommit, *tmp, file)) c = CommitTemp(*tmp, file, /*replace=*/true);
  if (c != Commit::kDone) {
    std::error_code ec;
    fs::remove(*tmp, ec);
  }
  return c == Commit::kDone;
}

// Task 17 (R169): ReadExisting alone. A missing file is not a regular file there, so it is kUnreadable; nothing is made.
std::optional<Identity> ReadIdentity(const fs::path& file, IdentityError* error) {
  IdentityError local = IdentityError::kNone;
  IdentityError& err = error ? *error : local;
  Identity id = ReadExisting(file, err);
  if (err != IdentityError::kNone) return std::nullopt;
  return id;
}

Identity LoadOrCreateIdentity(const fs::path& file, IdentityError* error) {
  IdentityError local = IdentityError::kNone;
  IdentityError& err = error ? *error : local;
  std::error_code ec;
  // symlink_status does not follow a link: a link, dangling or not, exists and is never replaced (F4).
  const fs::file_status lst = fs::symlink_status(file, ec);
  if (lst.type() == fs::file_type::not_found) {
    Identity id;
    const fs::path dir = file.parent_path();
    if (!dir.empty()) {
      fs::create_directories(dir, ec);
      if (ec) {
        err = IdentityError::kCannotCreate;
        return {};
      }
    }
    const std::optional<std::string> name = NewName();
    if (!name || !crypto::OsRandom(id.seed)) {
      err = IdentityError::kCannotCreate;
      return {};
    }
    id.name = *name;
    switch (Store(file, id, /*replace=*/false)) {
      case Commit::kDone:
        err = IdentityError::kNone;
        return id;
      case Commit::kExists:
        break;  // another process created the file after our check: load that one, ours is dropped (F2)
      case Commit::kFailed:
        err = IdentityError::kCannotCreate;
        return {};
    }
  }
  // From here on the file exists (or its state cannot be told): it is never written.
  return ReadExisting(file, err);
}

}  // namespace doa4::rpo
