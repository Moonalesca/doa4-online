// The unsent stats writes file (rpo_unsent.h). No SDK: the host test builds this file with rpo_identity (the rewrite),
// rpo_addr, rpo_crypto and xxHash's header.
#include "rpo_unsent.h"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

#ifndef XXH_INLINE_ALL
#define XXH_INLINE_ALL
#endif
#include <xxhash.h>

#include "rpo_identity.h"
#include "rpo_wire.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <unistd.h>
#endif

namespace doa4::rpo {

namespace {

namespace fs = std::filesystem;

// The largest file Load reads: kMaxRecords records of the largest body.
constexpr uintmax_t kMaxFileBytes = Unsent::kMaxRecords * (8 + uintmax_t(wire::kMaxFrameBody));

uint32_t Le32(const uint8_t* p) {
  return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24;
}

void PutLe32(std::string* out, uint32_t v) {
  for (int i = 0; i < 4; ++i) out->push_back(char(uint8_t(v >> (8 * i))));
}

uint32_t Check(std::span<const uint8_t> body) {
  return uint32_t(XXH3_64bits(body.data(), body.size()) & 0xFFFFFFFFu);
}

bool GoodLength(size_t n) { return n >= Unsent::kMinBody && n <= wire::kMaxFrameBody; }

void AddRecord(std::string* out, std::span<const uint8_t> body) {
  PutLe32(out, uint32_t(body.size()));
  out->append(reinterpret_cast<const char*>(body.data()), body.size());
  PutLe32(out, Check(body));
}

// <name>.<16 lowercase hex>.tmp: the temp name rpo_identity's rewrite makes for `file` (NewTempOf).
// UTF-8 names (u8string never throws on a name the code page cannot hold, as string() may on Windows).
bool IsOwnTemp(const std::u8string& name, const std::u8string& file_name) {
  const std::u8string head = file_name + u8".";
  if (name.size() != head.size() + 16 + 4) return false;
  if (name.compare(0, head.size(), head) != 0) return false;
  if (name.compare(head.size() + 16, 4, u8".tmp") != 0) return false;
  for (size_t i = head.size(); i < head.size() + 16; ++i) {
    const char8_t c = name[i];
    if (!((c >= u8'0' && c <= u8'9') || (c >= u8'a' && c <= u8'f'))) return false;
  }
  return true;
}

// Appends `bytes` at the end of `file` (made when missing) and flushes them to the disk. False on any failure (the
// file may then end in a torn record: Load's cut case).
bool AppendBytes(const fs::path& file, const std::string& bytes) {
#ifdef _WIN32
  HANDLE h = CreateFileW(file.c_str(), FILE_APPEND_DATA, 0, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) return false;
  DWORD done = 0;
  bool ok = WriteFile(h, bytes.data(), DWORD(bytes.size()), &done, nullptr) != 0 && done == DWORD(bytes.size());
  ok = ok && FlushFileBuffers(h) != 0;
  if (CloseHandle(h) == 0) ok = false;
  return ok;
#else
  const int fd = ::open(file.c_str(), O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC, 0600);
  if (fd < 0) return false;
  bool ok = true;
  size_t off = 0;
  while (ok && off < bytes.size()) {
    const ssize_t n = ::write(fd, bytes.data() + off, bytes.size() - off);
    if (n < 0) {
      if (errno != EINTR) ok = false;
      continue;
    }
    off += size_t(n);
  }
  ok = ok && ::fsync(fd) == 0;
  if (::close(fd) != 0) ok = false;
  return ok;
#endif
}

}  // namespace

Unsent::Unsent(std::filesystem::path file, Log log) : file_(std::move(file)), log_(std::move(log)) {}

void Unsent::Say(const std::string& line) const {
  if (log_) log_("stats unsent: " + line);
}

size_t Unsent::Load() {
  records_.clear();
  file_matches_ = true;
  std::error_code ec;
  // the leftovers of an interrupted rewrite: this file's own temp names only
  const fs::path dir = file_.parent_path().empty() ? fs::path(".") : file_.parent_path();
  const std::u8string own = file_.filename().u8string();
  std::vector<fs::path> leftovers;
  for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
    if (IsOwnTemp(it->path().filename().u8string(), own)) leftovers.push_back(it->path());
  }
  for (const fs::path& p : leftovers) {
    std::error_code rm;
    fs::remove(p, rm);
  }
  unread_ = false;
  uintmax_t trailing = 0;
  switch (ReadRecords(&records_, &trailing)) {
    case Read::kMissing:
      return 0;
    case Read::kUnreadable:
      // fix round 1 (F1, R134): "could not tell" is not "missing": the file is never written while it cannot be read
      unread_ = true;
      ++counters_.unreadable;
      Say("the file cannot be read now: its records stay on disk and are taken in at the first write that can read it");
      return 0;
    case Read::kRead:
      break;
  }
  if (trailing != 0) {
    ++counters_.cut;
    Say("the file held " + std::to_string(trailing) + " byte(s) after its last whole record: cut to " +
        std::to_string(records_.size()) + " record(s)");
    Rewrite();
  }
  return records_.size();
}

// The file's whole records, oldest first, at most kMaxRecords; *trailing = the bytes after the last whole record.
Unsent::Read Unsent::ReadRecords(std::vector<std::vector<uint8_t>>* out, uintmax_t* trailing) const {
  out->clear();
  *trailing = 0;
  std::error_code ec;
  const fs::file_status st = fs::symlink_status(file_, ec);
  // not_found (MSVC also sets ec then); a failed status call gives file_type::none, which falls through to "unreadable"
  if (st.type() == fs::file_type::not_found) return Read::kMissing;
  const uintmax_t size = fs::file_size(file_, ec);
  std::string bytes;
  {
    std::ifstream in(file_, std::ios::binary);
    if (ec || !in.is_open()) return Read::kUnreadable;
    bytes.assign(size_t(std::min(size, kMaxFileBytes)), '\0');  // what fits kMaxRecords records at most
    in.read(bytes.data(), std::streamsize(bytes.size()));
    if (in.bad() || size_t(in.gcount()) != bytes.size()) return Read::kUnreadable;
  }
  const auto* b = reinterpret_cast<const uint8_t*>(bytes.data());
  size_t at = 0;
  while (out->size() < kMaxRecords && bytes.size() - at >= 4) {
    const uint32_t len = Le32(b + at);
    if (!GoodLength(len) || bytes.size() - at - 4 < size_t(len) + 4) break;
    const std::span<const uint8_t> body(b + at + 4, len);
    if (Le32(b + at + 4 + len) != Check(body)) break;
    out->emplace_back(body.begin(), body.end());
    at += 4 + size_t(len) + 4;
  }
  *trailing = size - uintmax_t(at);
  return Read::kRead;
}

// F1 (R134): while Load could not read the file, every write first tries to read it again. False: it still cannot be
// read, and nothing may be written to it. When it can, its records are taken in ONCE, before this run's (a record
// both hold is kept once; at most kMaxRecords, the newest of this run's dropped and counted full), and the next write
// rewrites the whole file.
bool Unsent::Adopt() {
  if (!unread_) return true;
  std::vector<std::vector<uint8_t>> file;
  uintmax_t trailing = 0;
  const Read r = ReadRecords(&file, &trailing);
  if (r == Read::kUnreadable) return false;
  unread_ = false;
  file_matches_ = false;  // this run's records are not on disk yet
  size_t dropped = 0;
  for (std::vector<uint8_t>& mine : records_) {
    if (std::find(file.begin(), file.end(), mine) != file.end()) continue;
    if (file.size() >= kMaxRecords) {
      ++counters_.full;
      ++dropped;
      continue;
    }
    file.push_back(std::move(mine));
  }
  if (dropped != 0) {  // fix round 2 (H2, R142): these had been accepted by Append: one line names how many
    Say("full (" + std::to_string(kMaxRecords) + " unsent writes) when the file was taken in: " +
        std::to_string(dropped) + " of this run's newest writes are not kept and never sent");
  }
  records_ = std::move(file);
  Say(r == Read::kMissing ? std::string("the file that could not be read is gone: this run's writes are kept")
                          : "the file can be read again: " + std::to_string(records_.size()) + " record(s) kept");
  return true;
}

bool Unsent::Rewrite() {
  std::string bytes;
  for (const std::vector<uint8_t>& r : records_) AddRecord(&bytes, r);
  if (ReplaceFileBytes(file_, bytes)) {
    file_matches_ = true;
    return true;
  }
  file_matches_ = false;
  ++counters_.write_failures;
  Say("the file could not be rewritten: the list is kept in memory");
  return false;
}

bool Unsent::Append(std::span<const uint8_t> body) {
  if (!GoodLength(body.size())) {
    ++counters_.bad_bodies;
    Say("a write of " + std::to_string(body.size()) + " bytes is not a stats write body: not kept");
    return false;
  }
  const bool can_write = Adopt();
  if (records_.size() >= kMaxRecords) {
    ++counters_.full;
    Say("full (" + std::to_string(kMaxRecords) + " unsent writes): this write is not kept and never sent");
    return false;
  }
  records_.emplace_back(body.begin(), body.end());
  if (!can_write) {
    Say("the file still cannot be read: this write is kept in memory only");
    return true;
  }
  if (!file_matches_) {
    Rewrite();
    return true;
  }
  std::string bytes;
  AddRecord(&bytes, body);
  if (!AppendBytes(file_, bytes)) {
    file_matches_ = false;
    ++counters_.write_failures;
    Say("a write could not be added to the file: it is kept in memory");
  }
  return true;
}

void Unsent::Acked(std::span<const uint8_t, 16> write_id) {
  const bool can_write = Adopt();  // F1: before the erase, so a record the file also holds is not taken in again
  const auto it = std::find_if(records_.begin(), records_.end(), [&](const std::vector<uint8_t>& r) {
    return r.size() >= 16 && std::memcmp(r.data(), write_id.data(), 16) == 0;
  });
  if (it == records_.end()) {
    ++counters_.unknown_acks;
    return;
  }
  records_.erase(it);
  if (can_write) Rewrite();
}

std::vector<std::vector<uint8_t>> Unsent::All() const { return records_; }

}  // namespace doa4::rpo
