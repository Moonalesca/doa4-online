#pragma once

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

#include "doa4_jukebox_import.h"

namespace doa4::storage_compact {

struct CostumeFolderStatus {
  std::string id;          // "doax2_suits", "doa2u", "doa3"
  std::string label;       // "DOAX2 swimsuits", "DOA2U costumes", "DOA3 costumes"
  std::filesystem::path folder;
  uint64_t current_bytes = 0;
  uint64_t est_after_bytes = 0;
  size_t packable_files = 0;
  bool is_v1_pack = false;
  bool pending_restart = false;  // packed & verified in staging, waiting for restart swap
};

struct StorageSummary {
  // 1. Legacy Jukebox audio (.adx / .mp3 / .wav -> 96 kbps Opus)
  size_t legacy_music_tracks = 0;
  uint64_t legacy_music_bytes = 0;
  uint64_t est_music_after_bytes = 0;

  // 2. Loose or D4SPACK1 costumes (doax2_suits, costumes/doa2u, costumes/doa3, colour_costumes) -> per-character D4SPACK2 zstd pack
  std::vector<CostumeFolderStatus> costume_folders;
  uint64_t costume_current_bytes = 0;
  uint64_t est_costume_after_bytes = 0;
  size_t pending_restart_swaps = 0;

  // 3. Importer reuse cache under costumes_work/ (doa2u-reuse, doa2u-xbe, doa2u-cache)
  size_t reuse_cache_files = 0;
  uint64_t reuse_cache_bytes = 0;

  uint64_t TotalBeforeBytes() const {
    return legacy_music_bytes + costume_current_bytes + reuse_cache_bytes;
  }
  uint64_t TotalEstAfterBytes() const { return est_music_after_bytes + est_costume_after_bytes; }
  uint64_t TotalEstSavingsBytes() const {
    const uint64_t before = TotalBeforeBytes();
    const uint64_t after = TotalEstAfterBytes();
    return before > after ? (before - after) : 0;
  }
  bool HasWork() const {
    return legacy_music_tracks > 0 || !costume_folders.empty() || reuse_cache_files > 0;
  }
};

enum class Outcome : uint8_t {
  kReady,
  kCancelled,
  kFailed,
};

struct Progress {
  std::string phase;
  size_t done = 0;
  size_t total = 0;
  float fraction = 0.0f;
};

struct Result {
  Outcome outcome = Outcome::kFailed;
  uint64_t bytes_freed_now = 0;
  uint64_t bytes_pending_restart = 0;
  bool restart_needed = false;
  bool music_changed = false;
  std::string detail;
};

// Fast metadata-only scan of all reclaimable imported storage under `user_data`.
StorageSummary InspectStorage(const std::filesystem::path& user_data);

// Packs all .tpr and .cat files in `src_folder` (loose or D4SPACK1) into a verified per-character D4SPACK2
// (`suits.zpack` + `suits.zidx`) in `dst_folder`, copying manifest.txt, .doa4-suitconv, and *.bin verbatim.
// Verifies every packed file's size & SHA-1 against the original before returning true.
bool PackCostumeFolderToZstd(const std::filesystem::path& src_folder, const std::filesystem::path& dst_folder,
                             int zstd_level, const std::atomic<bool>& cancel,
                             const std::function<void(size_t done, size_t total, const std::string& file)>& progress,
                             uint64_t* out_before_bytes, uint64_t* out_after_bytes, std::string* why);

// Packs `folder` in place via a temporary sibling directory + atomic rename (for startup post-swap or unlocked folders).
bool PackCostumeFolderInPlace(
    const std::filesystem::path& folder, int zstd_level, const std::atomic<bool>& cancel,
    std::string* why, uint64_t* out_before_bytes = nullptr, uint64_t* out_after_bytes = nullptr,
    const std::function<void(size_t done, size_t total, const std::string& file)>& progress = {});

// Deletes costumes_work/{doa2u-reuse,doa2u-xbe,doa2u-cache} (never touching *.new, *.ready, *.finished, *.lock, or zpack_stage).
uint64_t PruneImporterReuseCache(const std::filesystem::path& user_data, std::string* why = nullptr);

// Completes any costume pack swaps staged while the previous process held costume files open.
// Call at startup BEFORE LoadImport / library::Load / colour_costumes::Load opens any costume FileSource handles.
// If `only_id` is non-empty, only completes that slot id (e.g. "colour_costumes"); if empty, completes all slots.
// Returns the number of costume folders swapped into place.
size_t CompleteCostumePackSwapsAtStart(const std::filesystem::path& user_data,
                                       const std::function<void(const std::string&)>& log = {},
                                       std::string_view only_id = {});

// Background runner for the Esc -> Extras unified storage optimizer.
class Runner {
 public:
  struct Request {
    std::filesystem::path user_data;
    bool optimize_music = true;
    bool optimize_costumes = true;
    bool clear_reuse_cache = true;
    int zstd_level = 12;
    double reference_lufs = doa4::jukebox::loudness::kDoa4ReferenceBgmLufs;
    doa4::jukebox_import::DecodeCallbacks decoders;
    std::function<void(doa4::jukebox::Game)> before_music_swap;
    std::function<void(doa4::jukebox::Game)> after_music_swap;
  };

  Runner() = default;
  ~Runner();
  Runner(const Runner&) = delete;
  Runner& operator=(const Runner&) = delete;

  bool Start(const Request& req, std::function<void(const Result&)> on_done = {});
  void Cancel();
  void Shutdown();

  bool busy() const { return busy_.load(std::memory_order_acquire); }
  Progress progress() const;
  std::optional<Result> result() const;
  void ClearResult();

 private:
  void RunWorker(Request req, std::function<void(const Result&)> on_done);
  void SetProgress(std::string phase, size_t done, size_t total, float frac);

  mutable std::mutex mu_;
  std::thread thread_;
  std::atomic<bool> busy_{false};
  std::atomic<bool> cancel_{false};
  Progress progress_;
  std::optional<Result> result_;
};

}  // namespace doa4::storage_compact
