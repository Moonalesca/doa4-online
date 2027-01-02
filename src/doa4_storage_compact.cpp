#include "doa4_storage_compact.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <set>
#include <system_error>
#include <utility>

#include "doa4_gamefiles.h"
#include "doa4_jukebox_import.h"
#include "doa4_suit_pack.h"
#include "doa4_utf8.h"

namespace doa4::storage_compact {

namespace fs = std::filesystem;

namespace {

std::string LowerAscii(std::string s) {
  for (char& c : s) {
    if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
  }
  return s;
}

bool EndsWithCi(std::string_view s, std::string_view suffix) {
  if (s.size() < suffix.size()) return false;
  for (size_t i = 0; i < suffix.size(); ++i) {
    char a = s[s.size() - suffix.size() + i];
    char b = suffix[i];
    if (a >= 'A' && a <= 'Z') a = char(a - 'A' + 'a');
    if (b >= 'A' && b <= 'Z') b = char(b - 'A' + 'a');
    if (a != b) return false;
  }
  return true;
}

bool IsPackableName(std::string_view name) {
  return EndsWithCi(name, ".tpr") || EndsWithCi(name, ".cat");
}

bool IsV1PackFile(std::string_view name) {
  if (name == suits::kPackIndexName || name == suits::kPackName) return true;
  const std::string prefix = std::string(suits::kPackName) + ".";
  return name.size() > prefix.size() && name.compare(0, prefix.size(), prefix) == 0;
}

std::string Sha1OfFile(const fs::path& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) return {};
  gamefiles::Sha1 sha;
  std::vector<uint8_t> buf(size_t(1) << 20);
  while (in) {
    in.read(reinterpret_cast<char*>(buf.data()), std::streamsize(buf.size()));
    const std::streamsize got = in.gcount();
    if (got > 0) sha.Update(buf.data(), size_t(got));
  }
  if (in.bad()) return {};
  return sha.HexDigest();
}

std::string Sha1OfSource(const afs::Source& src) {
  gamefiles::Sha1 sha;
  std::vector<uint8_t> buf(size_t(1) << 20);
  for (uint64_t at = 0; at < src.size();) {
    const size_t n = size_t(std::min<uint64_t>(buf.size(), src.size() - at));
    if (!src.Read(at, buf.data(), n)) return {};
    sha.Update(buf.data(), n);
    at += n;
  }
  return sha.HexDigest();
}

bool ReadWholeFile(const fs::path& path, std::vector<uint8_t>* out, std::string* why) {
  std::error_code ec;
  const uint64_t sz = fs::file_size(path, ec);
  if (ec) {
    if (why) *why = "cannot stat " + Utf8(path) + ": " + ec.message();
    return false;
  }
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    if (why) *why = "cannot open " + Utf8(path);
    return false;
  }
  out->resize(size_t(sz));
  if (sz > 0 && !in.read(reinterpret_cast<char*>(out->data()), std::streamsize(sz))) {
    if (why) *why = "cannot read " + Utf8(path);
    return false;
  }
  return true;
}

bool WriteWholeFile(const fs::path& path, const uint8_t* data, size_t n, std::string* why) {
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  if (!out) {
    if (why) *why = "cannot write " + Utf8(path);
    return false;
  }
  if (n > 0) out.write(reinterpret_cast<const char*>(data), std::streamsize(n));
  out.flush();
  if (!out) {
    if (why) *why = "write failed: " + Utf8(path);
    return false;
  }
  return true;
}

uint64_t DirBytesAndCount(const fs::path& dir, size_t* out_files) {
  uint64_t total = 0;
  size_t count = 0;
  std::error_code ec;
  if (!fs::is_directory(dir, ec)) {
    if (out_files) *out_files = 0;
    return 0;
  }
  for (fs::recursive_directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
    std::error_code fec;
    if (it->is_regular_file(fec) && !fec) {
      const uint64_t sz = it->file_size(fec);
      if (!fec) {
        total += sz;
        ++count;
      }
    }
  }
  if (out_files) *out_files = count;
  return total;
}

uint64_t RemoveDirCounting(const fs::path& dir, std::string* why) {
  std::error_code ec;
  if (!fs::exists(dir, ec)) return 0;
  const uint64_t bytes = DirBytesAndCount(dir, nullptr);
  fs::remove_all(dir, ec);
  if (ec) {
    if (why && why->empty()) *why = "could not remove " + Utf8(dir) + ": " + ec.message();
    // Compute remaining bytes so we report actual freed bytes accurately.
    const uint64_t left = DirBytesAndCount(dir, nullptr);
    return bytes > left ? (bytes - left) : 0;
  }
  return bytes;
}

struct KnownCostumeSlot {
  const char* id;
  const char* label;
  const char* rel_path;
  double loose_ratio;   // measured D4SPACK2 / loose ratio
  double v1_ratio;      // measured D4SPACK2 / D4SPACK1 ratio
};

constexpr std::array<KnownCostumeSlot, 4> kCostumeSlots = {{
    {"doax2_suits", "DOAX2 swimsuits", "doax2_suits", 0.11, 0.36},
    {"doa2u", "DOA2U costumes", "costumes/doa2u", 0.17, 0.45},
    {"doa3", "DOA3 costumes", "costumes/doa3", 0.14, 0.40},
    {"colour_costumes", "DOA4 colour costumes", "colour_costumes", 0.12, 0.35},
}};

fs::path StageRoot(const fs::path& user_data) { return user_data / "costumes_work" / "zpack_stage"; }
fs::path StageNewDir(const fs::path& user_data, std::string_view id) {
  return StageRoot(user_data) / (std::string(id) + ".new");
}
fs::path StageReadyFile(const fs::path& user_data, std::string_view id) {
  return StageRoot(user_data) / (std::string(id) + ".ready");
}

bool HasValidStagedSwap(const fs::path& user_data, std::string_view id, const fs::path& target) {
  std::error_code ec;
  const fs::path stage_new = StageNewDir(user_data, id);
  const fs::path ready = StageReadyFile(user_data, id);
  if (!fs::is_directory(stage_new, ec) || !fs::is_regular_file(ready, ec)) return false;
  std::ifstream in(ready, std::ios::binary);
  std::string line;
  if (!std::getline(in, line)) return false;
  while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) line.pop_back();
  if (line.size() != 40) return false;
  const std::string staged_sha = Sha1OfFile(stage_new / "manifest.txt");
  const std::string live_sha = Sha1OfFile(target / "manifest.txt");
  return !staged_sha.empty() && staged_sha == line && staged_sha == live_sha;
}

std::string FormatMb(uint64_t bytes) {
  const double mb = double(bytes) / (1024.0 * 1024.0);
  char buf[64];
  if (mb >= 1024.0) {
    std::snprintf(buf, sizeof(buf), "%.2f GB", mb / 1024.0);
  } else {
    std::snprintf(buf, sizeof(buf), "%.0f MB", mb);
  }
  return buf;
}

// Attempts atomic swap of `src_new` onto `target`, deleting the old backup on success.
// Returns true if swapped immediately, false if `target` could not be moved (e.g. open Windows handles).
bool TrySwapFolders(const fs::path& target, const fs::path& src_new, std::string* why) {
  std::error_code ec;
  const fs::path backup = target.parent_path() / (Utf8(target.filename()) + ".zpack_old");
  if (fs::exists(backup, ec)) {
    fs::remove_all(backup, ec);
    if (fs::exists(backup, ec)) {
      if (why) *why = "stale backup folder could not be removed";
      return false;
    }
  }
  fs::rename(target, backup, ec);
  if (ec) {
    if (why) *why = ec.message();
    return false;
  }
  fs::rename(src_new, target, ec);
  if (ec) {
    const std::string move_err = ec.message();
    std::error_code rec;
    fs::rename(backup, target, rec);
    if (why) *why = move_err;
    return false;
  }
  fs::remove_all(backup, ec);
  return true;
}

}  // namespace

StorageSummary InspectStorage(const fs::path& user_data) {
  StorageSummary out;
  if (user_data.empty()) return out;

  // 1. Legacy Jukebox music
  const auto music = jukebox_import::InspectLegacyMusic(user_data);
  out.legacy_music_tracks = music.legacy_tracks;
  out.legacy_music_bytes = music.legacy_bytes;
  out.est_music_after_bytes = uint64_t(double(music.legacy_bytes) * 0.25);

  // 2. Imported costume folders
  std::error_code ec;
  for (const KnownCostumeSlot& slot : kCostumeSlots) {
    const fs::path folder = user_data / PathFromUtf8(slot.rel_path);
    if (!fs::is_directory(folder, ec) || !fs::is_regular_file(folder / "manifest.txt", ec)) continue;
    // Already D4SPACK2?
    if (fs::is_regular_file(folder / suits::kZPackIndexName, ec) &&
        fs::is_regular_file(folder / suits::kZPackName, ec)) {
      continue;
    }
    const bool staged = HasValidStagedSwap(user_data, slot.id, folder);
    const bool is_v1 = fs::is_regular_file(folder / suits::kPackIndexName, ec);
    uint64_t bytes = 0;
    size_t files = 0;
    for (fs::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) {
      std::error_code fec;
      if (!it->is_regular_file(fec) || fec) continue;
      const std::string name = Utf8(it->path().filename());
      if (IsPackableName(name) || IsV1PackFile(name)) {
        const uint64_t sz = it->file_size(fec);
        if (!fec) {
          bytes += sz;
          ++files;
        }
      }
    }
    if (files == 0 || bytes == 0) continue;
    if (staged) {
      ++out.pending_restart_swaps;
      continue;
    }
    CostumeFolderStatus st;
    st.id = slot.id;
    st.label = slot.label;
    st.folder = folder;
    st.current_bytes = bytes;
    st.est_after_bytes = uint64_t(double(bytes) * (is_v1 ? slot.v1_ratio : slot.loose_ratio));
    st.packable_files = files;
    st.is_v1_pack = is_v1;
    out.costume_current_bytes += st.current_bytes;
    out.est_costume_after_bytes += st.est_after_bytes;
    out.costume_folders.push_back(std::move(st));
  }

  // 3. Importer reuse cache (costumes_work/doa2u-reuse, doa2u-xbe, doa2u-cache)
  const fs::path work = user_data / "costumes_work";
  for (const char* sub : {"doa2u-reuse", "doa2u-xbe", "doa2u-cache"}) {
    size_t n = 0;
    const uint64_t b = DirBytesAndCount(work / sub, &n);
    out.reuse_cache_files += n;
    out.reuse_cache_bytes += b;
  }

  return out;
}

bool PackCostumeFolderToZstd(const fs::path& src_folder, const fs::path& dst_folder, int zstd_level,
                             const std::atomic<bool>& cancel,
                             const std::function<void(size_t done, size_t total, const std::string& file)>& progress,
                             uint64_t* out_before_bytes, uint64_t* out_after_bytes, std::string* why) {
  std::error_code ec;
  if (!fs::is_directory(src_folder, ec) || !fs::is_regular_file(src_folder / "manifest.txt", ec)) {
    if (why) *why = "manifest.txt missing in " + Utf8(src_folder);
    return false;
  }

  std::string pack_why;
  const std::shared_ptr<const suits::SuitPack> src_pack = suits::SuitPack::Open(src_folder, &pack_why);
  if (!pack_why.empty()) {
    if (why) *why = pack_why;
    return false;
  }

  // Collect all packable entries (.tpr / .cat) and sidecar files to copy verbatim (manifest.txt, *.bin, etc.).
  struct PackItem {
    std::string name;
    std::string group_key;
    bool from_pack = false;
  };
  std::vector<PackItem> items;
  std::set<std::string> seen_packed;
  std::vector<fs::path> copy_verbatim;
  uint64_t before_bytes = 0;

  // Loose .tpr/.cat files win over an older entry of the same name in `src_pack` (e.g. an upgraded colour slot).
  for (fs::directory_iterator it(src_folder, ec), end; !ec && it != end; it.increment(ec)) {
    std::error_code fec;
    if (!it->is_regular_file(fec) || fec) continue;
    const std::string name = Utf8(it->path().filename());
    const uint64_t sz = it->file_size(fec);
    if (!fec && (IsPackableName(name) || IsV1PackFile(name) || name == suits::kZPackName ||
                 name == suits::kZPackIndexName)) {
      before_bytes += sz;
    }
    if (IsV1PackFile(name) || name == suits::kZPackName || name == suits::kZPackIndexName) continue;
    if (IsPackableName(name)) {
      if (seen_packed.insert(name).second) {
        items.push_back(PackItem{name, suits::PackGroupKey(name), false});
      }
    } else {
      copy_verbatim.push_back(it->path());
    }
  }
  if (src_pack) {
    for (const std::string& name : src_pack->FileNames()) {
      if (IsPackableName(name) && seen_packed.insert(name).second) {
        items.push_back(PackItem{name, suits::PackGroupKey(name), true});
      }
    }
  }
  if (items.empty()) {
    if (why) *why = "no packable costume files found in " + Utf8(src_folder);
    return false;
  }

  // Group by character prefix so every costume of a fighter shares one deduplicated zstd frame.
  std::sort(items.begin(), items.end(), [](const PackItem& a, const PackItem& b) {
    if (a.group_key != b.group_key) return a.group_key < b.group_key;
    return a.name < b.name;
  });

  // Prepare clean destination directory.
  fs::remove_all(dst_folder, ec);
  fs::create_directories(dst_folder, ec);
  if (ec || !fs::is_directory(dst_folder, ec)) {
    if (why) *why = "cannot create staging folder " + Utf8(dst_folder);
    return false;
  }
  const auto cleanup_fail = [&](const std::string& err) {
    if (why) *why = err;
    std::error_code rm;
    fs::remove_all(dst_folder, rm);
    return false;
  };

  suits::SuitPackZWriter writer;
  std::string err;
  if (!writer.Create(dst_folder, &err, zstd_level, /*max_parallel_groups=*/0, &cancel)) {
    return cleanup_fail(err);
  }

  // Record expected (size, sha1) of every source file so we verify 100% lossless roundtrip before returning.
  struct Expected {
    std::string name;
    uint64_t size = 0;
    std::string sha1;
  };
  std::vector<Expected> expected;
  expected.reserve(items.size());

  std::string current_group;
  std::vector<uint8_t> buf;
  for (size_t i = 0; i < items.size(); ++i) {
    if (cancel.load(std::memory_order_acquire)) {
      writer.Abandon();
      return cleanup_fail("cancelled");
    }
    const PackItem& item = items[i];
    if (!current_group.empty() && item.group_key != current_group) {
      if (!writer.FinishGroup(&err)) {
        writer.Abandon();
        return cleanup_fail(err);
      }
    }
    current_group = item.group_key;

    buf.clear();
    if (item.from_pack) {
      const auto src = src_pack->Find(item.name);
      if (!src) {
        writer.Abandon();
        return cleanup_fail("missing packed source: " + item.name);
      }
      buf.resize(size_t(src->size()));
      if (!buf.empty() && !src->Read(0, buf.data(), buf.size())) {
        writer.Abandon();
        return cleanup_fail("failed reading packed source: " + item.name);
      }
    } else {
      if (!ReadWholeFile(src_folder / PathFromUtf8(item.name), &buf, &err)) {
        writer.Abandon();
        return cleanup_fail(err);
      }
    }

    const std::string sha = gamefiles::Sha1Hex(buf.empty() ? nullptr : buf.data(), buf.size());
    if (sha.size() != 40) {
      writer.Abandon();
      return cleanup_fail("failed hashing " + item.name);
    }
    expected.push_back(Expected{item.name, uint64_t(buf.size()), sha});

    if (!writer.AddToGroup(item.name, buf.data(), buf.size(), &err)) {
      writer.Abandon();
      return cleanup_fail(err);
    }
    if (progress) progress(i + 1, items.size(), item.name);
  }

  if (cancel.load(std::memory_order_acquire)) {
    writer.Abandon();
    return cleanup_fail("cancelled");
  }
  if (!writer.Close(&err)) {
    return cleanup_fail(err);
  }
  const std::vector<uint8_t> index_bytes = writer.Index();
  if (!WriteWholeFile(dst_folder / suits::kZPackIndexName, index_bytes.data(), index_bytes.size(), &err)) {
    return cleanup_fail(err);
  }

  // Copy manifest.txt, *.bin, .doa4-suitconv, etc. verbatim.
  for (const fs::path& src_file : copy_verbatim) {
    if (cancel.load(std::memory_order_acquire)) {
      return cleanup_fail("cancelled");
    }
    fs::copy_file(src_file, dst_folder / src_file.filename(), fs::copy_options::overwrite_existing, ec);
    if (ec) {
      return cleanup_fail("cannot copy " + Utf8(src_file.filename()) + ": " + ec.message());
    }
  }

  // Verify 100% lossless roundtrip of every packed file through SuitPack::Open before declaring success!
  {
    const std::shared_ptr<const suits::SuitPack> verify = suits::SuitPack::Open(dst_folder, &err);
    if (!verify || !verify->is_zstd_pack()) {
      return cleanup_fail(err.empty() ? "verification open failed" : err);
    }
    const size_t total_exp = expected.size();
    const size_t workers = std::min<size_t>(
        total_exp, size_t(std::clamp(int(std::thread::hardware_concurrency()) - 1, 1, 8)));
    std::atomic<size_t> next_idx{0};
    std::atomic<bool> stop{false};
    std::mutex err_mu;
    std::string verify_err;
    const auto verify_worker = [&] {
      while (!stop.load(std::memory_order_acquire)) {
        if (cancel.load(std::memory_order_acquire)) {
          std::lock_guard<std::mutex> lk(err_mu);
          if (verify_err.empty()) verify_err = "cancelled";
          stop.store(true, std::memory_order_release);
          return;
        }
        const size_t i = next_idx.fetch_add(1, std::memory_order_relaxed);
        if (i >= total_exp) return;
        const Expected& exp = expected[i];
        const auto src = verify->Find(exp.name);
        if (!src || src->size() != exp.size) {
          std::lock_guard<std::mutex> lk(err_mu);
          if (verify_err.empty()) verify_err = "verification size mismatch on " + exp.name;
          stop.store(true, std::memory_order_release);
          return;
        }
        const std::string got_sha = Sha1OfSource(*src);
        if (got_sha != exp.sha1) {
          std::lock_guard<std::mutex> lk(err_mu);
          if (verify_err.empty()) verify_err = "verification SHA-1 mismatch on " + exp.name;
          stop.store(true, std::memory_order_release);
          return;
        }
      }
    };
    if (workers <= 1) {
      verify_worker();
    } else {
      std::vector<std::thread> pool;
      pool.reserve(workers - 1);
      for (size_t t = 1; t < workers; ++t) pool.emplace_back(verify_worker);
      verify_worker();
      for (std::thread& t : pool) t.join();
    }
    if (!verify_err.empty()) {
      return cleanup_fail(verify_err);
    }
  }

  uint64_t after_bytes = 0;
  {
    std::error_code zec;
    const uint64_t zp = fs::file_size(dst_folder / suits::kZPackName, zec);
    if (!zec) after_bytes += zp;
    const uint64_t zi = fs::file_size(dst_folder / suits::kZPackIndexName, zec);
    if (!zec) after_bytes += zi;
  }
  if (out_before_bytes) *out_before_bytes = before_bytes;
  if (out_after_bytes) *out_after_bytes = after_bytes;
  return true;
}

bool PackCostumeFolderInPlace(
    const fs::path& folder, int zstd_level, const std::atomic<bool>& cancel, std::string* why,
    uint64_t* out_before_bytes, uint64_t* out_after_bytes,
    const std::function<void(size_t done, size_t total, const std::string& file)>& progress) {
  std::error_code ec;
  const fs::path backup = folder.parent_path() / (Utf8(folder.filename()) + ".zpack_old");
  if (!fs::exists(folder, ec) && fs::is_directory(backup, ec)) {
    fs::rename(backup, folder, ec);
  } else if (fs::is_directory(folder, ec) && fs::is_directory(backup, ec)) {
    fs::remove_all(backup, ec);
  }
  if (!fs::is_directory(folder, ec) || !fs::is_regular_file(folder / "manifest.txt", ec)) {
    if (why) *why = "folder missing manifest.txt";
    return false;
  }
  if (fs::is_regular_file(folder / suits::kZPackIndexName, ec) &&
      fs::is_regular_file(folder / suits::kZPackName, ec)) {
    // Only skip if no loose .tpr/.cat files were newly dropped beside the existing D4SPACK2.
    bool has_loose = false;
    for (fs::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) {
      std::error_code fec;
      if (it->is_regular_file(fec) && !fec && IsPackableName(Utf8(it->path().filename()))) {
        has_loose = true;
        break;
      }
    }
    if (!has_loose) return true;  // already cleanly D4SPACK2
  }
  const fs::path tmp = folder.parent_path() / (Utf8(folder.filename()) + ".zpack_tmp");
  uint64_t before = 0, after = 0;
  if (!PackCostumeFolderToZstd(folder, tmp, zstd_level, cancel, progress, &before, &after, why)) {
    fs::remove_all(tmp, ec);
    return false;
  }
  if (!TrySwapFolders(folder, tmp, why)) {
    fs::remove_all(tmp, ec);
    return false;
  }
  if (out_before_bytes) *out_before_bytes = before;
  if (out_after_bytes) *out_after_bytes = after;
  return true;
}

uint64_t PruneImporterReuseCache(const fs::path& user_data, std::string* why) {
  if (user_data.empty()) return 0;
  const fs::path work = user_data / "costumes_work";
  uint64_t freed = 0;
  for (const char* sub : {"doa2u-reuse", "doa2u-xbe", "doa2u-cache"}) {
    freed += RemoveDirCounting(work / sub, why);
  }
  return freed;
}

size_t CompleteCostumePackSwapsAtStart(const fs::path& user_data,
                                       const std::function<void(const std::string&)>& log,
                                       std::string_view only_id) {
  if (user_data.empty()) return 0;
  const auto say = [&](const std::string& msg) {
    if (log) log(msg);
  };
  size_t swapped = 0;
  std::error_code ec;
  for (const KnownCostumeSlot& slot : kCostumeSlots) {
    if (!only_id.empty() && only_id != slot.id) continue;
    const fs::path target = user_data / PathFromUtf8(slot.rel_path);
    const fs::path backup = target.parent_path() / (Utf8(target.filename()) + ".zpack_old");
    // Crash recovery: if a previous swap failed mid-way and left backup without target, restore target first.
    if (!fs::exists(target, ec) && fs::is_directory(backup, ec)) {
      fs::rename(backup, target, ec);
      say(std::string(slot.label) + ": restored backup after interrupted swap");
    } else if (fs::is_directory(target, ec) && fs::is_directory(backup, ec)) {
      fs::remove_all(backup, ec);
    }

    const fs::path stage_new = StageNewDir(user_data, slot.id);
    const fs::path ready = StageReadyFile(user_data, slot.id);
    if (!fs::exists(ready, ec) && !fs::exists(stage_new, ec)) continue;

    if (!HasValidStagedSwap(user_data, slot.id, target)) {
      // Incomplete staging or target manifest changed (e.g. newer import ran) -> discard stale staging safely.
      fs::remove(ready, ec);
      fs::remove_all(stage_new, ec);
      say(std::string(slot.label) + ": discarded stale staged costume pack");
      continue;
    }

    std::string pack_err;
    const auto verify = suits::SuitPack::Open(stage_new, &pack_err);
    if (!verify || !verify->is_zstd_pack()) {
      fs::remove(ready, ec);
      fs::remove_all(stage_new, ec);
      say(std::string(slot.label) + ": staged costume pack invalid (" + pack_err + "), discarded");
      continue;
    }
    // Release verify handles before rename!
    const_cast<std::shared_ptr<const suits::SuitPack>&>(verify).reset();

    std::string swap_err;
    if (TrySwapFolders(target, stage_new, &swap_err)) {
      fs::remove(ready, ec);
      ++swapped;
      say(std::string(slot.label) + ": switched to compact zstd costume pack");
    } else {
      say(std::string(slot.label) + ": deferred costume pack swap (" + swap_err + ")");
    }
  }
  return swapped;
}

// ---- Runner ------------------------------------------------------------------------------------------------------

Runner::~Runner() { Shutdown(); }

bool Runner::Start(const Request& req, std::function<void(const Result&)> on_done) {
  std::lock_guard<std::mutex> lk(mu_);
  if (busy_.load(std::memory_order_acquire)) return false;
  if (thread_.joinable()) thread_.join();
  cancel_.store(false, std::memory_order_release);
  result_.reset();
  progress_ = Progress{"Scanning storage", 0, 0, 0.0f};
  busy_.store(true, std::memory_order_release);
  thread_ = std::thread(&Runner::RunWorker, this, req, std::move(on_done));
  return true;
}

void Runner::Cancel() { cancel_.store(true, std::memory_order_release); }

void Runner::Shutdown() {
  Cancel();
  std::thread t;
  {
    std::lock_guard<std::mutex> lk(mu_);
    t = std::move(thread_);
  }
  if (t.joinable()) t.join();
  busy_.store(false, std::memory_order_release);
}

Progress Runner::progress() const {
  std::lock_guard<std::mutex> lk(mu_);
  return progress_;
}

std::optional<Result> Runner::result() const {
  std::lock_guard<std::mutex> lk(mu_);
  return result_;
}

void Runner::ClearResult() {
  std::lock_guard<std::mutex> lk(mu_);
  if (!busy_.load(std::memory_order_acquire)) result_.reset();
}

void Runner::SetProgress(std::string phase, size_t done, size_t total, float frac) {
  std::lock_guard<std::mutex> lk(mu_);
  progress_.phase = std::move(phase);
  progress_.done = done;
  progress_.total = total;
  progress_.fraction = std::clamp(frac, 0.0f, 1.0f);
}

void Runner::RunWorker(Request req, std::function<void(const Result&)> on_done) {
  Result res;
  res.outcome = Outcome::kReady;

  try {
    const StorageSummary summary = InspectStorage(req.user_data);
    std::vector<std::string> notes;
    std::vector<std::string> errors;

    // Weight progress across active work items.
    const double w_reuse = (req.clear_reuse_cache && summary.reuse_cache_bytes > 0) ? 0.05 : 0.0;
    const double w_music = (req.optimize_music && summary.legacy_music_tracks > 0) ? 0.45 : 0.0;
    const double w_costumes = (req.optimize_costumes && !summary.costume_folders.empty()) ? 0.50 : 0.0;
    const double w_total = std::max(0.01, w_reuse + w_music + w_costumes);
    double cursor = 0.0;

    // 1. Prune importer reuse cache (instant, ~878 MB freed immediately)
    if (w_reuse > 0.0 && !cancel_.load(std::memory_order_acquire)) {
      SetProgress("Clearing importer reuse cache", 0, 1, float(cursor / w_total));
      std::string err;
      const uint64_t freed = PruneImporterReuseCache(req.user_data, &err);
      res.bytes_freed_now += freed;
      if (freed > 0) notes.push_back("Reuse cache cleared (-" + FormatMb(freed) + ")");
      if (!err.empty()) errors.push_back(err);
      cursor += w_reuse;
    }

    // 2. Optimize legacy Jukebox music -> 96 kbps Opus
    if (w_music > 0.0 && !cancel_.load(std::memory_order_acquire)) {
      const std::array<jukebox::Game, 3> kGames = {jukebox::Game::kDoa2u, jukebox::Game::kDoa3, jukebox::Game::kDoaX2};
      const size_t total_tracks = summary.legacy_music_tracks;
      size_t done_tracks = 0;
      uint64_t m_before = 0, m_after = 0;
      for (jukebox::Game g : kGames) {
        if (cancel_.load(std::memory_order_acquire)) break;
        const char* sub = (g == jukebox::Game::kDoa2u) ? "doa2u" : (g == jukebox::Game::kDoa3) ? "doa3" : "doax2";
        const fs::path gdir = req.user_data / "jukebox" / sub;
        const uint64_t g_before = DirBytesAndCount(gdir, nullptr);
        const auto mres = jukebox_import::CompactGameMusicToOpus(
            g, req.user_data, req.reference_lufs, req.decoders,
            [this] { return cancel_.load(std::memory_order_acquire); },
            [&](const jukebox_import::MusicProgress& p) {
              const size_t cur = std::min(total_tracks, done_tracks + p.done);
              const double sub_frac = (total_tracks > 0) ? (double(cur) / double(total_tracks)) : double(p.fraction);
              SetProgress("Optimizing " + std::string(jukebox::GameDisplayName(g)) + " music", cur, total_tracks,
                          float((cursor + w_music * sub_frac) / w_total));
            },
            req.before_music_swap, req.after_music_swap);
        if (mres.outcome == jukebox_import::MusicOutcome::kCancelled) {
          res.outcome = Outcome::kCancelled;
          break;
        }
        if (mres.outcome == jukebox_import::MusicOutcome::kReady && mres.tracks_imported > 0) {
          done_tracks += mres.tracks_imported;
          const uint64_t g_after = DirBytesAndCount(gdir, nullptr);
          m_before += g_before;
          m_after += g_after;
          res.music_changed = true;
        } else if (mres.outcome == jukebox_import::MusicOutcome::kFailed) {
          errors.push_back(std::string(jukebox::GameDisplayName(g)) + " music: " + mres.detail);
        }
      }
      if (m_before > m_after) {
        const uint64_t freed = m_before - m_after;
        res.bytes_freed_now += freed;
        notes.push_back("Music -> Opus 96 kbps (" + FormatMb(m_before) + " -> " + FormatMb(m_after) + ")");
      }
      cursor += w_music;
    }

    // 4. Pack loose / v1 imported costumes -> per-character D4SPACK2 zstd pack
    if (w_costumes > 0.0 && !cancel_.load(std::memory_order_acquire) && res.outcome != Outcome::kCancelled) {
      size_t total_files = 0;
      for (const auto& f : summary.costume_folders) total_files += f.packable_files;
      size_t done_files = 0;
      uint64_t c_before = 0, c_after = 0;
      size_t packed_folders = 0;
      for (const CostumeFolderStatus& folder : summary.costume_folders) {
        if (cancel_.load(std::memory_order_acquire)) {
          res.outcome = Outcome::kCancelled;
          break;
        }
        const fs::path stage_new = StageNewDir(req.user_data, folder.id);
        const fs::path ready = StageReadyFile(req.user_data, folder.id);
        uint64_t before = 0, after = 0;
        std::string err;
        const bool ok = PackCostumeFolderToZstd(
            folder.folder, stage_new, req.zstd_level, cancel_,
            [&](size_t d, size_t t, const std::string&) {
              const size_t cur = done_files + d;
              const double sub = (total_files > 0) ? (double(cur) / double(total_files))
                                                   : (t > 0 ? double(d) / double(t) : 0.0);
              SetProgress("Packing " + folder.label, cur, std::max(total_files, cur),
                          float((cursor + w_costumes * sub) / w_total));
            },
            &before, &after, &err);
        if (!ok) {
          if (cancel_.load(std::memory_order_acquire)) {
            res.outcome = Outcome::kCancelled;
            break;
          }
          errors.push_back(folder.label + ": " + err);
          done_files += folder.packable_files;
          continue;
        }
        done_files += folder.packable_files;
        c_before += before;
        c_after += after;
        ++packed_folders;

        std::string swap_err;
        if (TrySwapFolders(folder.folder, stage_new, &swap_err)) {
          std::error_code rm;
          fs::remove(ready, rm);
          if (before > after) res.bytes_freed_now += (before - after);
        } else {
          // Folder is held open by the running game: stage the verified manifest SHA-1 marker for startup swap.
          const std::string msha = Sha1OfFile(stage_new / "manifest.txt") + "\n";
          std::string werr;
          if (WriteWholeFile(ready, reinterpret_cast<const uint8_t*>(msha.data()), msha.size(), &werr)) {
            res.restart_needed = true;
            if (before > after) res.bytes_pending_restart += (before - after);
          } else {
            std::error_code rm;
            fs::remove_all(stage_new, rm);
            errors.push_back(folder.label + ": could not stage swap (" + werr + ")");
          }
        }
      }
      if (packed_folders > 0) {
        notes.push_back("Costumes packed (" + FormatMb(c_before) + " -> " + FormatMb(c_after) + ")");
      }
      cursor += w_costumes;
    }

    if (cancel_.load(std::memory_order_acquire)) {
      res.outcome = Outcome::kCancelled;
      res.detail = "Storage optimization cancelled.";
    } else if (notes.empty() && !errors.empty()) {
      res.outcome = Outcome::kFailed;
      res.detail = errors.front();
    } else {
      res.outcome = Outcome::kReady;
      std::string msg;
      for (size_t i = 0; i < notes.size(); ++i) {
        if (i > 0) msg += " | ";
        msg += notes[i];
      }
      if (res.restart_needed) {
        msg += " — Restart now to finish reclaiming " + FormatMb(res.bytes_pending_restart) + " from locked costumes.";
      }
      if (!errors.empty()) {
        msg += " (note: " + errors.front() + ")";
      }
      res.detail = msg.empty() ? "Storage is already optimized." : std::move(msg);
    }
  } catch (const std::exception& e) {
    res.outcome = Outcome::kFailed;
    res.detail = e.what();
  } catch (...) {
    res.outcome = Outcome::kFailed;
    res.detail = "unexpected error during storage optimization";
  }

  SetProgress("Done", 1, 1, 1.0f);
  {
    std::lock_guard<std::mutex> lk(mu_);
    result_ = res;
  }
  busy_.store(false, std::memory_order_release);
  if (on_done) on_done(res);
}

}  // namespace doa4::storage_compact
