// The swimsuit import's shared storage. See doa4_suit_pack.h.

#include "doa4_suit_pack.h"

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winioctl.h>
#else
#include <fcntl.h>
#include <unistd.h>

#include <cerrno>
#endif

#include <algorithm>
#include <cstring>
#include <optional>
#include <thread>
#include <utility>

#include <zstd.h>

#include "doa4_gamefiles.h"

namespace doa4::suits {
namespace {

constexpr char kMagic[] = "D4SPACK1";   // 8 bytes without the terminator
constexpr char kMagicV2[] = "D4SPACK2"; // 8 bytes without the terminator
constexpr size_t kMagicSize = 8, kHexSize = 40;
constexpr uint32_t kMaxExtent = uint32_t(1) << 30;
constexpr uint32_t kMaxZPackGroups = 65536;

uint64_t HashBytes64(const uint8_t* data, size_t n) {
  // Fast FNV-1a 64-bit hash (always verified with exact memcmp on lookup).
  uint64_t h = 14695981039346656037ull;
  for (size_t i = 0; i < n; ++i) {
    h ^= uint64_t(data[i]);
    h *= 1099511628211ull;
  }
  return h;
}

uint32_t ReadBe32(const uint8_t* p) {
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

template <class T>
void Put(std::vector<uint8_t>* out, T v) {
  for (size_t i = 0; i < sizeof(T); ++i) out->push_back(uint8_t(uint64_t(v) >> (8 * i)));
}

// Reads little-endian fields; once a field does not fit, ok() is false and every later field is 0.
class Cursor {
 public:
  Cursor(const uint8_t* p, size_t n) : p_(p), left_(n) {}
  template <class T>
  T Get() {
    if (!Has(sizeof(T))) return 0;
    uint64_t v = 0;
    for (size_t i = 0; i < sizeof(T); ++i) v |= uint64_t(p_[i]) << (8 * i);
    Skip(sizeof(T));
    return T(v);
  }
  std::string Text(size_t n) {
    if (!Has(n)) return {};
    std::string s(reinterpret_cast<const char*>(p_), n);
    Skip(n);
    return s;
  }
  bool Has(size_t n) {
    if (n > left_) ok_ = false;
    return ok_;
  }
  bool ok() const { return ok_; }
  size_t left() const { return left_; }

 private:
  void Skip(size_t n) {
    p_ += n;
    left_ -= n;
  }
  const uint8_t* p_;
  size_t left_;
  bool ok_ = true;
};

int HexValue(char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; }

std::optional<std::array<uint8_t, 20>> Digest20(const uint8_t* data, size_t size) {
  const std::string hex = gamefiles::Sha1Hex(data, size);
  if (hex.size() != kHexSize) return std::nullopt;  // the system's hash failed
  std::array<uint8_t, 20> d{};
  for (size_t i = 0; i < d.size(); ++i) d[i] = uint8_t(HexValue(hex[2 * i]) * 16 + HexValue(hex[2 * i + 1]));
  return d;
}

std::string LastError() {
#if defined(_WIN32)
  return "Windows error " + std::to_string(GetLastError());
#else
  return std::string(std::strerror(errno));
#endif
}

void Append(std::vector<PackExtent>* extents, uint64_t offset, uint32_t length) {
  if (!extents->empty()) {
    PackExtent& last = extents->back();
    if (last.offset + last.length == offset && last.length <= kMaxExtent - length) {
      last.length += length;
      return;
    }
  }
  extents->push_back({offset, length});
}

}  // namespace

std::string PackPartName(uint64_t part) { return part == 0 ? kPackName : std::string(kPackName) + "." + std::to_string(part); }

std::string PackGroupKey(std::string_view filename) {
  std::string out;
  out.reserve(3);
  for (char c : filename) {
    if (c >= 'A' && c <= 'Z') {
      out.push_back(char(c - 'A' + 'a'));
    } else if (c >= 'a' && c <= 'z') {
      out.push_back(c);
    } else {
      break;
    }
    if (out.size() == 3) break;
  }
  return out.size() == 3 ? out : std::string("_misc");
}

// ---- reading -----------------------------------------------------------------------------------------------------

class ZPackedSource final : public afs::Source {
 public:
  ZPackedSource(std::shared_ptr<const SuitPack> pack, const SuitPack::Entry* entry)
      : pack_(std::move(pack)), entry_(entry) {}
  uint64_t size() const override { return entry_->size; }
  bool Read(uint64_t offset, void* dst, size_t n) const override {
    if (offset > entry_->size || n > entry_->size - offset) return false;
    if (n == 0) return true;
    const std::shared_ptr<const std::vector<uint8_t>> grp = pack_->LoadZGroup(entry_->group);
    if (!grp) return false;
    const std::vector<uint64_t>& starts = entry_->starts;
    size_t i = size_t(std::upper_bound(starts.begin(), starts.end(), offset) - starts.begin()) - 1;
    auto* out = static_cast<uint8_t*>(dst);
    while (n > 0) {
      const PackExtent& e = entry_->extents[i];
      const uint64_t skip = offset - starts[i];
      const size_t take = size_t(std::min<uint64_t>(n, e.length - skip));
      if (e.offset + skip + take > grp->size()) return false;
      std::memcpy(out, grp->data() + e.offset + skip, take);
      out += take;
      offset += take;
      n -= take;
      ++i;
    }
    return true;
  }

 private:
  std::shared_ptr<const SuitPack> pack_;
  const SuitPack::Entry* entry_;
};

class PackedSource final : public afs::Source {
 public:
  PackedSource(std::shared_ptr<const SuitPack> pack, const SuitPack::Entry* entry) : pack_(std::move(pack)), entry_(entry) {}
  uint64_t size() const override { return entry_->size; }
  bool Read(uint64_t offset, void* dst, size_t n) const override {
    if (offset > entry_->size || n > entry_->size - offset) return false;
    if (n == 0) return true;
    const std::vector<uint64_t>& starts = entry_->starts;
    size_t i = size_t(std::upper_bound(starts.begin(), starts.end(), offset) - starts.begin()) - 1;  // starts[0] is 0
    auto* out = static_cast<uint8_t*>(dst);
    while (n > 0) {
      const PackExtent& e = entry_->extents[i];
      const uint64_t skip = offset - starts[i];
      const size_t take = size_t(std::min<uint64_t>(n, e.length - skip));
      if (!pack_->ReadPack(e.offset + skip, out, take)) return false;
      out += take;
      offset += take;
      n -= take;
      ++i;
    }
    return true;
  }

 private:
  std::shared_ptr<const SuitPack> pack_;  // keeps the open parts and the entry alive
  const SuitPack::Entry* entry_;
};

bool SuitPack::ReadPack(uint64_t offset, uint8_t* dst, size_t n) const {
  while (n > 0) {
    const uint64_t in_part = offset % part_size_;
    const size_t take = size_t(std::min<uint64_t>(n, part_size_ - in_part));
    if (!parts_[size_t(offset / part_size_)]->Read(in_part, dst, take)) return false;
    dst += take;
    offset += take;
    n -= take;
  }
  return true;
}

std::shared_ptr<const std::vector<uint8_t>> SuitPack::LoadZGroup(uint32_t group) const {
  if (!is_zstd_ || group >= zgroups_.size() || !zpack_) return nullptr;
  {
    std::lock_guard<std::mutex> lk(zcache_mu_);
    for (ZCacheSlot& slot : zcache_) {
      if (slot.group == group && slot.data) {
        slot.last_use = ++zcache_clock_;
        return slot.data;
      }
    }
  }
  std::lock_guard<std::mutex> glk(*zgroup_locks_[group]);
  {
    std::lock_guard<std::mutex> lk(zcache_mu_);
    for (ZCacheSlot& slot : zcache_) {
      if (slot.group == group && slot.data) {
        slot.last_use = ++zcache_clock_;
        return slot.data;
      }
    }
  }
  const ZGroup& g = zgroups_[group];
  std::vector<uint8_t> comp(g.comp_size);
  if (g.comp_size > 0 && !zpack_->Read(g.comp_offset, comp.data(), comp.size())) {
    return nullptr;
  }
  auto uncomp = std::make_shared<std::vector<uint8_t>>(g.uncomp_size);
  if (g.uncomp_size > 0) {
    const size_t got = ZSTD_decompress(uncomp->data(), uncomp->size(), comp.data(), comp.size());
    if (ZSTD_isError(got) || got != g.uncomp_size) {
      return nullptr;
    }
  }
  {
    std::lock_guard<std::mutex> lk(zcache_mu_);
    const uint64_t tick = ++zcache_clock_;
    zcache_.push_back(ZCacheSlot{group, tick, uncomp});
    zcache_bytes_ += uncomp->size();
    while (zcache_bytes_ > kZPackCacheBudgetBytes && zcache_.size() > 1) {
      size_t victim = 0;
      uint64_t oldest = UINT64_MAX;
      bool found = false;
      for (size_t i = 0; i < zcache_.size(); ++i) {
        if (zcache_[i].group == group) continue;
        if (zcache_[i].last_use < oldest) {
          oldest = zcache_[i].last_use;
          victim = i;
          found = true;
        }
      }
      if (!found) break;
      zcache_bytes_ -= zcache_[victim].data ? zcache_[victim].data->size() : 0;
      zcache_.erase(zcache_.begin() + ptrdiff_t(victim));
    }
  }
  return uncomp;
}

std::shared_ptr<const SuitPack> SuitPack::OpenV2(const std::filesystem::path& folder, std::string* why) {
  const std::string index = kZPackIndexName;
  const auto fail = [&](const std::string& what) {
    *why = what;
    return nullptr;
  };
  std::vector<uint8_t> bytes;
  {
    const std::shared_ptr<afs::FileSource> file = afs::FileSource::Open(folder / index);
    if (!file) return fail(index + " is in use or unreadable");
    if (file->size() > kPackIndexLimit || file->size() < kMagicSize + kHexSize) {
      return fail(index + " is damaged (its size)");
    }
    bytes.resize(size_t(file->size()));
    if (!file->Read(0, bytes.data(), bytes.size())) return fail(index + " is unreadable");
  }
  const size_t body = bytes.size() - kHexSize;
  if (std::memcmp(bytes.data(), kMagicV2, kMagicSize) != 0) {
    return fail(index + " is not of a version this game reads");
  }
  if (gamefiles::Sha1Hex(bytes.data(), body) != std::string(bytes.begin() + ptrdiff_t(body), bytes.end())) {
    return fail(index + " is damaged (its checksum)");
  }
  const std::shared_ptr<const afs::Source> zpack = afs::FileSource::Open(folder / kZPackName);
  if (!zpack) return fail(std::string(kZPackName) + " is missing or in use");
  const uint64_t zpack_size = zpack->size();

  Cursor in(bytes.data() + kMagicSize, body - kMagicSize);
  auto pack = std::make_shared<SuitPack>();
  pack->is_zstd_ = true;
  pack->zpack_ = zpack;

  const uint32_t flags = in.Get<uint32_t>();
  if (flags != 0) return fail(index + " uses unsupported flags");
  const uint32_t group_count = in.Get<uint32_t>();
  if (!in.ok() || group_count > kMaxZPackGroups || group_count > in.left() / 16) {
    return fail(index + " is damaged (its groups)");
  }
  pack->zgroups_.reserve(group_count);
  pack->zgroup_locks_.reserve(group_count);
  for (uint32_t g = 0; g < group_count; ++g) {
    ZGroup grp;
    grp.comp_offset = in.Get<uint64_t>();
    grp.comp_size = in.Get<uint32_t>();
    grp.uncomp_size = in.Get<uint32_t>();
    if (!in.ok() || grp.comp_offset > zpack_size || grp.comp_size > zpack_size - grp.comp_offset ||
        grp.uncomp_size > kZPackMaxGroupUncompressed) {
      return fail(index + " is damaged (group " + std::to_string(g) + ")");
    }
    pack->zgroups_.push_back(grp);
    pack->zgroup_locks_.push_back(std::make_unique<std::mutex>());
  }

  const uint32_t file_count = in.Get<uint32_t>();
  for (uint32_t f = 0; f < file_count && in.ok(); ++f) {
    const std::string file_name = in.Text(in.Get<uint16_t>());
    Entry e;
    e.size = in.Get<uint64_t>();
    e.group = in.Get<uint32_t>();
    const uint32_t extents = in.Get<uint32_t>();
    if (!in.ok() || e.group >= group_count || extents > in.left() / 8) {
      return fail(index + " is damaged (it ends early)");
    }
    const uint32_t grp_uncomp = pack->zgroups_[e.group].uncomp_size;
    e.extents.reserve(extents);
    e.starts.reserve(extents);
    uint64_t at = 0;
    for (uint32_t i = 0; i < extents; ++i) {
      PackExtent x;
      x.offset = in.Get<uint32_t>();
      x.length = in.Get<uint32_t>();
      if (x.length == 0 || x.offset > grp_uncomp || x.length > grp_uncomp - x.offset) {
        return fail(index + " is damaged (" + file_name + " points outside its group)");
      }
      e.starts.push_back(at);
      e.extents.push_back(x);
      at += x.length;
    }
    if (at != e.size) return fail(index + " is damaged (" + file_name + "'s size)");
    if (file_name.empty() || !pack->files_.emplace(file_name, std::move(e)).second) {
      return fail(index + " is damaged (a file name)");
    }
  }
  if (!in.ok() || in.left() != 0) return fail(index + " is damaged (its length)");
  return pack;
}

std::shared_ptr<const SuitPack> SuitPack::Open(const std::filesystem::path& folder, std::string* why) {
  why->clear();
  std::error_code zec;
  if (std::filesystem::status(folder / kZPackIndexName, zec).type() != std::filesystem::file_type::not_found) {
    return OpenV2(folder, why);
  }
  const std::string index = kPackIndexName;
  std::error_code ec;
  if (std::filesystem::status(folder / index, ec).type() == std::filesystem::file_type::not_found) return nullptr;
  const auto fail = [&](const std::string& what) {
    *why = what;
    return nullptr;
  };
  std::vector<uint8_t> bytes;
  {
    const std::shared_ptr<afs::FileSource> file = afs::FileSource::Open(folder / index);
    if (!file) return fail(index + " is in use or unreadable");
    if (file->size() > kPackIndexLimit || file->size() < kMagicSize + kHexSize) return fail(index + " is damaged (its size)");
    bytes.resize(size_t(file->size()));
    if (!file->Read(0, bytes.data(), bytes.size())) return fail(index + " is unreadable");
  }
  const size_t body = bytes.size() - kHexSize;
  if (std::memcmp(bytes.data(), kMagic, kMagicSize) != 0) return fail(index + " is not of a version this game reads");
  if (gamefiles::Sha1Hex(bytes.data(), body) != std::string(bytes.begin() + ptrdiff_t(body), bytes.end())) {
    return fail(index + " is damaged (its checksum)");
  }
  Cursor in(bytes.data() + kMagicSize, body - kMagicSize);
  auto pack = std::make_shared<SuitPack>();
  const uint64_t pack_size = in.Get<uint64_t>();
  const uint32_t part_size = pack->part_size_ = in.Get<uint32_t>();
  if (part_size == 0 || pack_size > kPackPartLimit * part_size) return fail(index + " is damaged (its part size)");
  const uint32_t count = in.Get<uint32_t>();
  for (uint32_t f = 0; f < count && in.ok(); ++f) {
    const std::string file_name = in.Text(in.Get<uint16_t>());
    Entry e;
    e.size = in.Get<uint64_t>();
    const uint32_t extents = in.Get<uint32_t>();
    if (!in.ok() || extents > in.left() / 12) return fail(index + " is damaged (it ends early)");
    e.extents.reserve(extents);
    e.starts.reserve(extents);
    uint64_t at = 0;
    for (uint32_t i = 0; i < extents; ++i) {
      PackExtent x;
      x.offset = in.Get<uint64_t>();
      x.length = in.Get<uint32_t>();
      if (x.length == 0 || x.offset > pack_size || x.length > pack_size - x.offset) {
        return fail(index + " is damaged (" + file_name + " points outside the pack)");
      }
      e.starts.push_back(at);
      e.extents.push_back(x);
      at += x.length;
    }
    if (at != e.size) return fail(index + " is damaged (" + file_name + "'s size)");
    if (file_name.empty() || !pack->files_.emplace(file_name, std::move(e)).second) {
      return fail(index + " is damaged (a file name)");
    }
  }
  if (!in.ok() || in.left() != 0) return fail(index + " is damaged (its length)");
  for (uint64_t at = 0; at == 0 || at < pack_size; at += part_size) {
    const std::string name = PackPartName(at / part_size);
    const uint64_t want = std::min<uint64_t>(part_size, pack_size - at);
    std::shared_ptr<const afs::Source> part = afs::FileSource::Open(folder / name);
    if (!part) return fail(name + " is missing or in use");
    if (part->size() != want) {
      return fail(name + " is " + std::to_string(part->size()) + " bytes, the index says " + std::to_string(want));
    }
    pack->parts_.push_back(std::move(part));
  }
  return pack;
}

std::shared_ptr<const afs::Source> SuitPack::Find(std::string_view name) const {
  const auto it = files_.find(name);
  if (it == files_.end()) return nullptr;
  if (is_zstd_) return std::make_shared<ZPackedSource>(shared_from_this(), &it->second);
  return std::make_shared<PackedSource>(shared_from_this(), &it->second);
}

std::vector<std::string> SuitPack::FileNames() const {
  std::vector<std::string> names;
  names.reserve(files_.size());
  for (const auto& [name, _] : files_) names.push_back(name);
  return names;
}

// ---- writing -----------------------------------------------------------------------------------------------------

size_t SuitPackWriter::DigestHash::operator()(const Digest& d) const {
  size_t h = 0;
  std::memcpy(&h, d.data(), sizeof h);
  return h;
}

SuitPackWriter::~SuitPackWriter() { CloseHandleOnly(); }

void SuitPackWriter::CloseHandleOnly() {
  if (!open_) return;
  open_ = false;
#if defined(_WIN32)
  CloseHandle(static_cast<HANDLE>(handle_));
  handle_ = nullptr;
#else
  close(fd_);
  fd_ = -1;
#endif
}

bool SuitPackWriter::OpenPart(std::string* why) {
  const std::string name = PackPartName(parts_);
  const std::filesystem::path path = folder_ / name;
#if defined(_WIN32)
  const HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  const bool made = h != INVALID_HANDLE_VALUE;
  if (made) handle_ = h;
#else
  fd_ = open(path.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
  const bool made = fd_ >= 0;
#endif
  if (!made) {
    *why = "cannot create " + name + ": " + LastError();
    return false;
  }
  open_ = true;
  ++parts_;
  part_used_ = 0;
  return true;
}

bool SuitPackWriter::FlushPart(std::string* why) {
#if defined(_WIN32)
  const bool flushed = FlushFileBuffers(static_cast<HANDLE>(handle_)) != 0;
#else
  const bool flushed = fsync(fd_) == 0;
#endif
  if (!flushed) *why = "cannot write " + PackPartName(parts_ - 1) + ": " + LastError();
  return flushed;
}

bool SuitPackWriter::Create(const std::filesystem::path& folder, std::string* why, uint32_t part_size) {
  std::lock_guard<std::mutex> lk(mu_);
  CloseHandleOnly();
  folder_ = folder;
  part_size_ = part_size;
  parts_ = 0;
  broken_ = false;
  size_ = 0;
  blocks_.clear();
  files_.clear();
  return OpenPart(why);
}

bool SuitPackWriter::Write(const uint8_t* data, size_t size, std::string* why) {
  while (size > 0) {
    if (part_used_ == part_size_) {
      if (!FlushPart(why)) return false;
      CloseHandleOnly();
      if (!OpenPart(why)) return false;
    }
    const size_t room = std::min<size_t>(size, part_size_ - part_used_);
#if defined(_WIN32)
    const DWORD want = DWORD(std::min<size_t>(room, size_t(1) << 20));
    DWORD put = 0;
    if (!WriteFile(static_cast<HANDLE>(handle_), data, want, &put, nullptr) || put != want) {
#else
    const ssize_t put = write(fd_, data, room);
    if (put < 0 && errno == EINTR) continue;
    if (put <= 0) {
#endif
      *why = "cannot write " + PackPartName(parts_ - 1) + ": " + LastError();
      return false;
    }
    data += put;
    size -= size_t(put);
    part_used_ += uint32_t(put);
  }
  return true;
}

bool SuitPackWriter::Add(std::string_view name, const uint8_t* data, size_t size, std::string* why) {
  // The hashing is outside the lock: it is most of the work, and the importer's workers call this side by side.
  std::vector<Digest> digests;
  digests.reserve(size / kPackBlock + 1);
  for (size_t at = 0; at < size; at += kPackBlock) {
    const std::optional<Digest> d = Digest20(data + at, std::min(kPackBlock, size - at));
    if (!d) {
      *why = std::string("cannot hash ") + std::string(name);
      return false;
    }
    digests.push_back(*d);
  }
  std::lock_guard<std::mutex> lk(mu_);
  if (!open_ || broken_) {
    *why = std::string(kPackName) + " is not open for writing";
    return false;
  }
  if (name.empty() || name.size() > 0xFFFF || files_.find(name) != files_.end()) {
    *why = std::string(kPackName) + " cannot take a file named '" + std::string(name) + "'";
    return false;
  }
  broken_ = true;  // until the end: from here blocks_ names blocks that are not in the pack yet
  File file;
  file.size = size;
  std::vector<uint8_t> fresh;  // the blocks the pack does not hold, written in one go
  for (size_t i = 0; i < digests.size(); ++i) {
    const size_t at = i * kPackBlock, n = std::min(kPackBlock, size - at);
    const auto [it, added] = blocks_.try_emplace(digests[i], size_ + fresh.size());
    if (added) fresh.insert(fresh.end(), data + at, data + at + n);
    Append(&file.extents, it->second, uint32_t(n));
  }
  const bool interrupted = std::exchange(interrupt_next_, false);
  if (!Write(fresh.data(), interrupted ? fresh.size() / 2 : fresh.size(), why) || interrupted) {
    if (interrupted) *why = "interrupted";
    return false;
  }
  size_ += fresh.size();
  files_.emplace(std::string(name), std::move(file));
  broken_ = false;
  return true;
}

bool SuitPackWriter::Close(std::string* why) {
  std::lock_guard<std::mutex> lk(mu_);
  if (!open_ || broken_) {
    CloseHandleOnly();
    *why = std::string(kPackName) + " is not complete";
    return false;
  }
  const bool flushed = FlushPart(why);
  CloseHandleOnly();
  return flushed;
}

void SuitPackWriter::Abandon() {
  std::lock_guard<std::mutex> lk(mu_);
  CloseHandleOnly();
}

uint64_t SuitPackWriter::pack_size() const {
  std::lock_guard<std::mutex> lk(mu_);
  return size_;
}

uint64_t SuitPackWriter::part_count() const {
  std::lock_guard<std::mutex> lk(mu_);
  return parts_;
}

uint64_t SuitPackWriter::Compress(const std::function<bool()>& stop, std::string* why) const {
  const uint64_t count = part_count();
  for (uint64_t i = 0; i < count; ++i) {
    if (stop() || !CompressOnDisk(folder_ / PackPartName(i), why)) return i;
  }
  return count;
}

std::vector<uint8_t> SuitPackWriter::Index() const {
  std::lock_guard<std::mutex> lk(mu_);
  std::vector<uint8_t> out(kMagic, kMagic + kMagicSize);
  Put<uint64_t>(&out, size_);
  Put<uint32_t>(&out, part_size_);
  Put<uint32_t>(&out, uint32_t(files_.size()));
  for (const auto& [name, f] : files_) {
    Put<uint16_t>(&out, uint16_t(name.size()));
    out.insert(out.end(), name.begin(), name.end());
    Put<uint64_t>(&out, f.size);
    Put<uint32_t>(&out, uint32_t(f.extents.size()));
    for (const PackExtent& e : f.extents) {
      Put<uint64_t>(&out, e.offset);
      Put<uint32_t>(&out, e.length);
    }
  }
  const std::string sha = gamefiles::Sha1Hex(out.data(), out.size());
  out.insert(out.end(), sha.begin(), sha.end());
  return out;
}

// ---- the disk's own compression ----------------------------------------------------------------------------------

bool CompressOnDisk(const std::filesystem::path& file, std::string* why) {
#if defined(_WIN32)
  const HANDLE h = CreateFileW(file.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                               FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) {
    *why = "cannot open it: " + LastError();
    return false;
  }
  struct {
    WOF_EXTERNAL_INFO wof;
    FILE_PROVIDER_EXTERNAL_INFO_V1 file;
  } request{};
  request.wof.Version = WOF_CURRENT_VERSION;
  request.wof.Provider = WOF_PROVIDER_FILE;
  request.file.Version = FILE_PROVIDER_CURRENT_VERSION;
  request.file.Algorithm = FILE_PROVIDER_COMPRESSION_LZX;
  DWORD got = 0;
  const bool ok = DeviceIoControl(h, FSCTL_SET_EXTERNAL_BACKING, &request, sizeof request, nullptr, 0, &got, nullptr) != 0;
  if (!ok) *why = LastError();
  CloseHandle(h);
  return ok;
#else
  (void)file;
  *why = "this system cannot";
  return false;
#endif
}

// ---- D4SPACK2 compressed writer ----------------------------------------------------------------------------------

SuitPackZWriter::SuitPackZWriter() : cctx_(ZSTD_createCCtx()) {}

SuitPackZWriter::~SuitPackZWriter() {
  CloseHandleOnly();
  if (cctx_) {
    ZSTD_freeCCtx(static_cast<ZSTD_CCtx*>(cctx_));
    cctx_ = nullptr;
  }
}

void SuitPackZWriter::CloseHandleOnly() {
  if (!open_) return;
  open_ = false;
#if defined(_WIN32)
  CloseHandle(static_cast<HANDLE>(handle_));
  handle_ = nullptr;
#else
  close(fd_);
  fd_ = -1;
#endif
}

bool SuitPackZWriter::Create(const std::filesystem::path& folder, std::string* why, int zstd_level,
                             int max_parallel_groups, const std::atomic<bool>* cancel) {
  CloseHandleOnly();
  folder_ = folder;
  zstd_level_ = std::clamp(zstd_level, 1, 19);
  if (max_parallel_groups <= 0) {
    max_parallel_groups_ = std::clamp(int(std::thread::hardware_concurrency()) - 1, 1, 4);
  } else {
    max_parallel_groups_ = std::clamp(max_parallel_groups, 1, 8);
  }
  cancel_ = cancel;
  broken_ = false;
  comp_written_ = 0;
  raw_added_ = 0;
  cur_group_files_ = 0;
  group_buf_.clear();
  group_chunks_.clear();
  pending_groups_.clear();
  groups_.clear();
  files_.clear();
  if (!cctx_) {
    cctx_ = ZSTD_createCCtx();
    if (!cctx_) {
      *why = "cannot allocate zstd compression context";
      broken_ = true;
      return false;
    }
  }
  const std::filesystem::path path = folder_ / kZPackName;
#if defined(_WIN32)
  const HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) {
    *why = std::string("cannot create ") + kZPackName + ": " + LastError();
    broken_ = true;
    return false;
  }
  handle_ = h;
#else
  fd_ = open(path.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
  if (fd_ < 0) {
    *why = std::string("cannot create ") + kZPackName + ": " + LastError();
    broken_ = true;
    return false;
  }
#endif
  open_ = true;
  return true;
}

bool SuitPackZWriter::WriteRaw(const uint8_t* data, size_t size, std::string* why) {
  while (size > 0) {
#if defined(_WIN32)
    const DWORD want = DWORD(std::min<size_t>(size, size_t(1) << 20));
    DWORD put = 0;
    if (!WriteFile(static_cast<HANDLE>(handle_), data, want, &put, nullptr) || put != want) {
#else
    const ssize_t put = write(fd_, data, size);
    if (put < 0 && errno == EINTR) continue;
    if (put <= 0) {
#endif
      *why = std::string("cannot write ") + kZPackName + ": " + LastError();
      return false;
    }
    data += put;
    size -= size_t(put);
    comp_written_ += size_t(put);
  }
  return true;
}

bool SuitPackZWriter::FlushFile(std::string* why) {
#if defined(_WIN32)
  const bool flushed = FlushFileBuffers(static_cast<HANDLE>(handle_)) != 0;
#else
  const bool flushed = fsync(fd_) == 0;
#endif
  if (!flushed) *why = std::string("cannot flush ") + kZPackName + ": " + LastError();
  return flushed;
}

uint32_t SuitPackZWriter::DeduplicateSlice(const uint8_t* data, uint32_t len) {
  const uint64_t h = HashBytes64(data, len);
  auto& bucket = group_chunks_[h];
  for (const ChunkLoc& loc : bucket) {
    if (loc.length == len && std::memcmp(group_buf_.data() + loc.offset, data, len) == 0) {
      return loc.offset;
    }
  }
  const uint32_t off = uint32_t(group_buf_.size());
  group_buf_.insert(group_buf_.end(), data, data + len);
  bucket.push_back(ChunkLoc{off, len});
  return off;
}

bool SuitPackZWriter::AddToGroup(std::string_view name, const uint8_t* data, size_t size, std::string* why) {
  if (!open_ || broken_) {
    *why = std::string(kZPackName) + " is not open for writing";
    return false;
  }
  if (name.empty() || name.size() > 0xFFFF || files_.find(name) != files_.end()) {
    *why = std::string(kZPackName) + " cannot take a file named '" + std::string(name) + "'";
    return false;
  }
  if (size > kZPackMaxGroupUncompressed) {
    *why = std::string(name) + " exceeds D4SPACK2 group limit";
    return false;
  }
  // Spill into a new group if adding this file could push the current group past the target cap.
  if (cur_group_files_ > 0 && group_buf_.size() + size > kZPackTargetGroupCap) {
    if (!FinishGroup(why)) return false;
  }
  if (groups_.size() + pending_groups_.size() >= kMaxZPackGroups) {
    *why = std::string(kZPackName) + " reached maximum group count";
    broken_ = true;
    return false;
  }

  ZFileOut file;
  file.size = size;
  file.group = uint32_t(groups_.size() + pending_groups_.size());

  size_t pos = 0;
  // For Xbox 360 XPR2 texture packs (.tpr), store the variable-size header separately so the 4 KiB
  // texture data section aligns consistently across different costumes of the same character.
  if (size >= 12 && std::memcmp(data, "XPR2", 4) == 0) {
    const uint64_t hdr_len = uint64_t(ReadBe32(data + 4)) + 12ull;
    if (hdr_len > 0 && hdr_len <= size && hdr_len <= kZPackMaxGroupUncompressed) {
      const uint32_t off = DeduplicateSlice(data, uint32_t(hdr_len));
      Append(&file.extents, off, uint32_t(hdr_len));
      pos = size_t(hdr_len);
    }
  }
  while (pos < size) {
    const uint32_t n = uint32_t(std::min<size_t>(kPackBlock, size - pos));
    const uint32_t off = DeduplicateSlice(data + pos, n);
    Append(&file.extents, off, n);
    pos += n;
  }
  if (group_buf_.size() > kZPackMaxGroupUncompressed) {
    *why = std::string(kZPackName) + " group exceeded uncompressed limit";
    broken_ = true;
    return false;
  }
  files_.emplace(std::string(name), std::move(file));
  ++cur_group_files_;
  raw_added_ += size;
  return true;
}

bool SuitPackZWriter::FlushPendingGroups(std::string* why) {
  if (pending_groups_.empty()) return true;
  if (cancel_ && cancel_->load(std::memory_order_acquire)) {
    *why = "cancelled";
    broken_ = true;
    pending_groups_.clear();
    return false;
  }

  const size_t n = pending_groups_.size();
  std::vector<std::vector<uint8_t>> compressed(n);
  std::vector<std::string> errs(n);

  const auto compress_one = [&](size_t idx, ZSTD_CCtx* reuse_ctx) {
    if (cancel_ && cancel_->load(std::memory_order_acquire)) {
      errs[idx] = "cancelled";
      return;
    }
    const std::vector<uint8_t>& raw = pending_groups_[idx];
    if (raw.empty()) return;
    ZSTD_CCtx* ctx = reuse_ctx ? reuse_ctx : ZSTD_createCCtx();
    if (!ctx) {
      errs[idx] = "cannot allocate zstd compression context";
      return;
    }
    const size_t bound = ZSTD_compressBound(raw.size());
    std::vector<uint8_t> comp(bound);
    ZSTD_CCtx_setParameter(ctx, ZSTD_c_compressionLevel, zstd_level_);
    ZSTD_CCtx_setParameter(ctx, ZSTD_c_checksumFlag, 1);
    const size_t csize = ZSTD_compress2(ctx, comp.data(), comp.size(), raw.data(), raw.size());
    if (!reuse_ctx) ZSTD_freeCCtx(ctx);
    if (ZSTD_isError(csize)) {
      errs[idx] = std::string("zstd compression failed: ") + ZSTD_getErrorName(csize);
      return;
    }
    if (csize > UINT32_MAX) {
      errs[idx] = "compressed group exceeds 4 GiB";
      return;
    }
    comp.resize(csize);
    compressed[idx] = std::move(comp);
  };

  if (n == 1) {
    compress_one(0, static_cast<ZSTD_CCtx*>(cctx_));
  } else {
    std::vector<std::thread> workers;
    workers.reserve(n - 1);
    size_t spawned = 0;
    try {
      for (size_t i = 1; i < n; ++i) {
        workers.emplace_back([&, i] { compress_one(i, nullptr); });
        ++spawned;
      }
    } catch (...) {
      // Fall back to compressing remaining groups on this thread if thread creation fails.
    }
    compress_one(0, static_cast<ZSTD_CCtx*>(cctx_));
    for (size_t i = 1 + spawned; i < n; ++i) compress_one(i, static_cast<ZSTD_CCtx*>(cctx_));
    for (std::thread& t : workers) t.join();
  }

  for (size_t i = 0; i < n; ++i) {
    if (!errs[i].empty()) {
      *why = errs[i];
      broken_ = true;
      pending_groups_.clear();
      return false;
    }
  }
  if (cancel_ && cancel_->load(std::memory_order_acquire)) {
    *why = "cancelled";
    broken_ = true;
    pending_groups_.clear();
    return false;
  }

  for (size_t i = 0; i < n; ++i) {
    ZGroupOut grp;
    grp.comp_offset = comp_written_;
    grp.uncomp_size = uint32_t(pending_groups_[i].size());
    grp.comp_size = uint32_t(compressed[i].size());
    if (!compressed[i].empty() && !WriteRaw(compressed[i].data(), compressed[i].size(), why)) {
      broken_ = true;
      pending_groups_.clear();
      return false;
    }
    groups_.push_back(grp);
  }
  pending_groups_.clear();
  return true;
}

bool SuitPackZWriter::FinishGroup(std::string* why) {
  if (!open_ || broken_) {
    *why = std::string(kZPackName) + " is not open for writing";
    return false;
  }
  if (cur_group_files_ == 0) return true;
  if (cancel_ && cancel_->load(std::memory_order_acquire)) {
    *why = "cancelled";
    broken_ = true;
    group_buf_.clear();
    group_chunks_.clear();
    pending_groups_.clear();
    cur_group_files_ = 0;
    return false;
  }

  pending_groups_.push_back(std::move(group_buf_));
  group_buf_.clear();
  group_chunks_.clear();
  cur_group_files_ = 0;
  if (int(pending_groups_.size()) >= max_parallel_groups_) {
    return FlushPendingGroups(why);
  }
  return true;
}

bool SuitPackZWriter::Close(std::string* why) {
  if (!open_ || broken_) {
    CloseHandleOnly();
    *why = std::string(kZPackName) + " is not complete";
    return false;
  }
  if (!FinishGroup(why) || !FlushPendingGroups(why)) {
    CloseHandleOnly();
    return false;
  }
  const bool flushed = FlushFile(why);
  CloseHandleOnly();
  return flushed;
}

void SuitPackZWriter::Abandon() {
  broken_ = true;
  CloseHandleOnly();
  group_buf_.clear();
  group_chunks_.clear();
  pending_groups_.clear();
}

std::vector<uint8_t> SuitPackZWriter::Index() const {
  std::vector<uint8_t> out(kMagicV2, kMagicV2 + kMagicSize);
  Put<uint32_t>(&out, 0u);  // version_flags
  Put<uint32_t>(&out, uint32_t(groups_.size()));
  for (const ZGroupOut& g : groups_) {
    Put<uint64_t>(&out, g.comp_offset);
    Put<uint32_t>(&out, g.comp_size);
    Put<uint32_t>(&out, g.uncomp_size);
  }
  Put<uint32_t>(&out, uint32_t(files_.size()));
  for (const auto& [name, f] : files_) {
    Put<uint16_t>(&out, uint16_t(name.size()));
    out.insert(out.end(), name.begin(), name.end());
    Put<uint64_t>(&out, f.size);
    Put<uint32_t>(&out, f.group);
    Put<uint32_t>(&out, uint32_t(f.extents.size()));
    for (const PackExtent& e : f.extents) {
      Put<uint32_t>(&out, uint32_t(e.offset));
      Put<uint32_t>(&out, e.length);
    }
  }
  const std::string sha = gamefiles::Sha1Hex(out.data(), out.size());
  out.insert(out.end(), sha.begin(), sha.end());
  return out;
}

}  // namespace doa4::suits
