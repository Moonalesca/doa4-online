// Pure, SDK-free track catalog and per-game manifest I/O for DOA4's Jukebox.
// Holds curated metadata for DOA4 (46), DOA2U (50), DOA3 (26), and DOAX2 (21).
// Cross-platform C++23 (no rex/ SDK, Windows, or ImGui headers).
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace doa4::jukebox {

enum class Game : uint8_t {
  kDoa4 = 0,
  kDoa2u = 1,
  kDoa3 = 2,
  kDoaX2 = 3,
  kCount = 4,
};

enum class AudioFormat : uint8_t {
  kDoa4Xwb,
  kAdx,
  kMp3,
  kWav,
  kOpus,
};

const char* GameKey(Game game);
const char* GameDisplayName(Game game);
std::optional<Game> ParseGameKey(std::string_view key);

struct TrackInfo {
  std::string id;
  std::string title;
  std::string subtitle;
  std::string category;
  Game game = Game::kDoa4;
  AudioFormat format = AudioFormat::kDoa4Xwb;
  bool default_in_pool = false;
  bool available = false;
  std::filesystem::path file_path;
  uint32_t doa4_cue_id = 0;
  int32_t xwb_intro_wave = -1;
  int32_t xwb_loop_wave = -1;
  uint8_t xsb_vol = 255;
  uint32_t sample_rate = 0;
  uint32_t channels = 0;
  uint32_t total_frames = 0;
  uint32_t loop_start = 0;
  uint32_t loop_end = 0;
  float gain_db = 0.0f;
  float linear_gain = 1.0f;
  double lufs = 0.0;
  float peak = 0.0f;
};

// Returns true when cue_id matches track's primary DOA4 cue ID or any aliased
// DOA4 cue sharing the exact same bgm_stream.xsb sound definition.
bool MatchesDoa4Cue(const TrackInfo& track, uint32_t cue_id);

// Atomically writes <game>/manifest.json via doa4::durable::WriteFile.
bool WriteGameManifest(const std::filesystem::path& path, Game game,
                       const std::vector<TrackInfo>& tracks);

// Reads <game>/manifest.json and resolves each entry's safe relative filename
// against track_dir. Returns std::nullopt if the file is missing, unreadable,
// malformed, or has an unsupported version/game. Sets available based on
// whether the resolved audio file exists as a regular file on disk.
std::optional<std::vector<TrackInfo>> ReadGameManifest(const std::filesystem::path& path,
                                                       const std::filesystem::path& track_dir);

class Catalog {
 public:
  Catalog();

  // Resets to curated static metadata and refreshes disk availability:
  //   - DOA4: verifies <game_root>/SOUND/bgm_stream.xwb (case-insensitive) via
  //     containers::ParseXwbHeader and checks wave indices are in bounds.
  //   - DOA2U/DOA3/DOAX2: reads <user_data>/jukebox/<game>/manifest.json and
  //     merges calibrated fields for files that exist on disk.
  void Load(const std::filesystem::path& game_root, const std::filesystem::path& user_data);

  std::span<const TrackInfo> TracksFor(Game game) const;
  const TrackInfo* FindById(std::string_view id) const;
  size_t ImportedCount(Game game) const;
  const std::vector<TrackInfo>& AllTracks() const { return tracks_; }

 private:
  void ResetToCurated();
  void RebuildIndex();

  std::vector<TrackInfo> tracks_;
  size_t game_offset_[static_cast<size_t>(Game::kCount)] = {};
  size_t game_count_[static_cast<size_t>(Game::kCount)] = {};
  std::unordered_map<std::string, size_t> index_by_id_;
};

}  // namespace doa4::jukebox
