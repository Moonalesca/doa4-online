// The swimsuit import's shared storage: every converted suit file of a folder in one pack, each 4 KiB block stored once.
//
// A converted suit is a whole character (body, skin textures, skeleton), so the 692 files of a full import repeat the same
// blocks: 3,400 MiB of files hold 557 MiB of different blocks. The files keep their names, sizes and SHA-1s in manifest.txt,
// which does not change; only where their bytes live does. A folder without "suits.idx" holds loose files, as before.
//
//   suits.pack, suits.pack.1, suits.pack.2, ...   the pack: the blocks, back to back, in the order they were first seen (a
//                file's last block may be short), cut into parts of one size (the last part may be shorter). Parts, because
//                compressing a file on the disk cannot be interrupted: a cancel waits for one part, not for the whole pack.
//   suits.idx    little-endian: "D4SPACK1", u64 pack size, u32 part size, u32 file count, then per file: u16 name length, the
//                name (UTF-8), u64 size, u32 extent count, per extent u64 offset in the pack and u32 length; last, the SHA-1
//                (40 hex digits) of everything before it
//
// The index is written after the pack is complete, and manifest.txt after both: a folder with a manifest has a finished pack.

#pragma once

#include <array>
#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "doa4_afs_overlay.h"

namespace doa4::suits {

inline constexpr char kPackName[] = "suits.pack";  // the first part (D4SPACK1)
inline constexpr char kPackIndexName[] = "suits.idx";
inline constexpr char kZPackName[] = "suits.zpack";      // compressed per-character pack (D4SPACK2)
inline constexpr char kZPackIndexName[] = "suits.zidx";
inline constexpr size_t kPackBlock = 4096;
inline constexpr uint32_t kPackPart = uint32_t(16) << 20;  // compressing one takes about 0.3 s
inline constexpr uint64_t kPackPartLimit = 1024;           // more parts than this is a damaged index (a full import has 35)
inline constexpr uint64_t kPackIndexLimit = uint64_t(64) << 20;  // a full import's index is about 1 MiB
inline constexpr uint32_t kZPackMaxGroupUncompressed = uint32_t(128) << 20;
inline constexpr uint32_t kZPackTargetGroupCap = uint32_t(64) << 20;
inline constexpr size_t kZPackCacheBudgetBytes = size_t(128) << 20;
inline constexpr int kZPackDefaultLevel = 12;

// Character grouping key for D4SPACK2 (first 3 ASCII letters lowercased, or "_misc").
std::string PackGroupKey(std::string_view filename);

std::string PackPartName(uint64_t part);  // "suits.pack", "suits.pack.1", ...

struct PackExtent {
  uint64_t offset = 0;  // in the pack
  uint32_t length = 0;  // never 0
};

// A folder's pack, open for reading (on Windows shared for reading only, like a loose file). Its sources share the open parts
// and are safe to read from several threads at once.
class SuitPack : public std::enable_shared_from_this<SuitPack> {
 public:
  // Null with an empty *why: the folder has no index, its files are loose. Null with *why set: there is an index, but it or
  // the pack is missing, in use or damaged. The index is checked in full here (its SHA-1, every extent inside the pack);
  // the pack's bytes are not (the callers compare each file's SHA-1 with the manifest's).
  static std::shared_ptr<const SuitPack> Open(const std::filesystem::path& folder, std::string* why);
  // The file called `name`, or null when the pack does not hold it.
  std::shared_ptr<const afs::Source> Find(std::string_view name) const;
  size_t file_count() const { return files_.size(); }
  bool is_zstd_pack() const { return is_zstd_; }
  uint32_t zstd_group_count() const { return uint32_t(zgroups_.size()); }
  std::vector<std::string> FileNames() const;

 private:
  friend class PackedSource;
  friend class ZPackedSource;
  struct Entry {
    uint64_t size = 0;
    uint32_t group = 0;  // D4SPACK2 group index (unused in D4SPACK1)
    std::vector<PackExtent> extents;
    std::vector<uint64_t> starts;  // extents[i] begins at starts[i] in the file
  };
  struct ZGroup {
    uint64_t comp_offset = 0;
    uint32_t comp_size = 0;
    uint32_t uncomp_size = 0;
  };
  struct ZCacheSlot {
    uint32_t group = 0;
    uint64_t last_use = 0;
    std::shared_ptr<const std::vector<uint8_t>> data;
  };
  static std::shared_ptr<const SuitPack> OpenV2(const std::filesystem::path& folder, std::string* why);
  bool ReadPack(uint64_t offset, uint8_t* dst, size_t n) const;  // the range is inside the pack
  std::shared_ptr<const std::vector<uint8_t>> LoadZGroup(uint32_t group) const;

  bool is_zstd_ = false;
  std::vector<std::shared_ptr<const afs::Source>> parts_;
  uint32_t part_size_ = 0;
  std::shared_ptr<const afs::Source> zpack_;
  std::vector<ZGroup> zgroups_;
  std::vector<std::unique_ptr<std::mutex>> zgroup_locks_;
  mutable std::mutex zcache_mu_;
  mutable std::vector<ZCacheSlot> zcache_;
  mutable size_t zcache_bytes_ = 0;
  mutable uint64_t zcache_clock_ = 0;
  std::map<std::string, Entry, std::less<>> files_;
};

// Writes a folder's pack. Add may be called from several threads at once.
class SuitPackWriter {
 public:
  SuitPackWriter() = default;
  ~SuitPackWriter();  // closes the file and leaves it as it is
  SuitPackWriter(const SuitPackWriter&) = delete;
  SuitPackWriter& operator=(const SuitPackWriter&) = delete;

  // Creates <folder>/suits.pack (an existing one is replaced); the later parts follow as they are needed. `part_size` is for
  // the tests.
  bool Create(const std::filesystem::path& folder, std::string* why, uint32_t part_size = kPackPart);
  // Adds a file: its blocks that the pack does not hold yet are appended. False when a write fails, the name is taken or
  // empty, or the pack is closed; after a failed write, or an exception (out of memory), the pack refuses everything.
  bool Add(std::string_view name, const uint8_t* data, size_t size, std::string* why);
  // Flushes the pack to disk and closes it.
  bool Close(std::string* why);
  // Closes the pack without finishing it, so that its folder can be deleted.
  void Abandon();
  // After Close: CompressOnDisk for every part, in order. `stop` is asked before each part; true ends it there. Returns how
  // many parts were compressed; a part that cannot be ends it with *why.
  uint64_t Compress(const std::function<bool()>& stop, std::string* why) const;
  // The index's bytes; the caller writes them to <folder>/suits.idx, after Close.
  std::vector<uint8_t> Index() const;
  uint64_t pack_size() const;
  uint64_t part_count() const;

  // Test seam: the next Add writes half of its new bytes and returns false, as an interrupted write would.
  void InterruptNextAddForTest() { interrupt_next_ = true; }

 private:
  using Digest = std::array<uint8_t, 20>;
  struct DigestHash {
    size_t operator()(const Digest& d) const;
  };
  struct File {
    uint64_t size = 0;
    std::vector<PackExtent> extents;
  };
  bool OpenPart(std::string* why);   // the next part
  bool FlushPart(std::string* why);  // the open part, to the disk
  bool Write(const uint8_t* data, size_t size, std::string* why);
  void CloseHandleOnly();

  mutable std::mutex mu_;
  std::filesystem::path folder_;
  uint32_t part_size_ = kPackPart, part_used_ = 0;  // the open part has part_used_ bytes
  uint64_t parts_ = 0;                              // created so far
#if defined(_WIN32)
  void* handle_ = nullptr;
#else
  int fd_ = -1;
#endif
  bool open_ = false, broken_ = false, interrupt_next_ = false;
  uint64_t size_ = 0;
  std::unordered_map<Digest, uint64_t, DigestHash> blocks_;  // a block's SHA-1 -> where it is in the pack
  std::map<std::string, File, std::less<>> files_;
};

// Asks Windows to keep `file` compressed on disk (the "compact /exe:lzx" format): programs read the same bytes, the disk holds
// about 40 % of them. A saving, never a need: false, with *why, where the system or the drive cannot do it (not Windows 10 or
// later, not NTFS, another system), and the file is then as it was. No other program may have the file open for writing. Nothing
// interrupts it (CancelSynchronousIo does not, and a process that is ended waits for it): keep the file small.
bool CompressOnDisk(const std::filesystem::path& file, std::string* why);

// Writes a D4SPACK2 per-character XPR2-aligned deduplicated zstd pack (<folder>/suits.zpack + suits.zidx).
// Callers add files grouped by PackGroupKey (e.g. one character at a time), calling FinishGroup between characters
// so peak RAM stays small (~20-64 MiB) and each character decompresses independently in ~15-45 ms.
class SuitPackZWriter {
 public:
  SuitPackZWriter();
  ~SuitPackZWriter();
  SuitPackZWriter(const SuitPackZWriter&) = delete;
  SuitPackZWriter& operator=(const SuitPackZWriter&) = delete;

  bool Create(const std::filesystem::path& folder, std::string* why, int zstd_level = kZPackDefaultLevel,
              int max_parallel_groups = 0, const std::atomic<bool>* cancel = nullptr);
  bool AddToGroup(std::string_view name, const uint8_t* data, size_t size, std::string* why);
  bool FinishGroup(std::string* why);
  bool Close(std::string* why);
  void Abandon();

  std::vector<uint8_t> Index() const;
  uint64_t compressed_size() const { return comp_written_; }
  uint64_t raw_input_size() const { return raw_added_; }
  uint32_t group_count() const { return uint32_t(groups_.size() + pending_groups_.size()); }
  size_t file_count() const { return files_.size(); }

 private:
  struct ZGroupOut {
    uint64_t comp_offset = 0;
    uint32_t comp_size = 0;
    uint32_t uncomp_size = 0;
  };
  struct ZFileOut {
    uint64_t size = 0;
    uint32_t group = 0;
    std::vector<PackExtent> extents;
  };
  struct ChunkLoc {
    uint32_t offset = 0;
    uint32_t length = 0;
  };
  bool WriteRaw(const uint8_t* data, size_t size, std::string* why);
  bool FlushFile(std::string* why);
  bool FlushPendingGroups(std::string* why);
  void CloseHandleOnly();
  uint32_t DeduplicateSlice(const uint8_t* data, uint32_t len);

  std::filesystem::path folder_;
  int zstd_level_ = kZPackDefaultLevel;
  int max_parallel_groups_ = 1;
  const std::atomic<bool>* cancel_ = nullptr;
  void* cctx_ = nullptr;  // ZSTD_CCtx*
#if defined(_WIN32)
  void* handle_ = nullptr;
#else
  int fd_ = -1;
#endif
  bool open_ = false;
  bool broken_ = false;
  uint64_t comp_written_ = 0;
  uint64_t raw_added_ = 0;
  uint32_t cur_group_files_ = 0;
  std::vector<uint8_t> group_buf_;
  std::unordered_map<uint64_t, std::vector<ChunkLoc>> group_chunks_;
  std::vector<std::vector<uint8_t>> pending_groups_;
  std::vector<ZGroupOut> groups_;
  std::map<std::string, ZFileOut, std::less<>> files_;
};

}  // namespace doa4::suits
