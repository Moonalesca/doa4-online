// Pure, SDK-free Jukebox configuration, JSON persistence, and preset state machine.
// Matches Spec §5.5 config.json schema verbatim.
// Cross-platform C++23 (no rex/ SDK, Windows, or ImGui headers).
#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

#include "doa4_jukebox_catalog.h"

namespace doa4::jukebox {

inline constexpr size_t kCustomPlaylistCount = 3;

enum class Preset : uint8_t {
  kRetailDefault,
  kDoa4,
  kDoa2u,
  kDoa3,
  kDoaX2,
  kAllGames,
  kPlaylist1,
  kPlaylist2,
  kPlaylist3,
  kCustom,
};

constexpr int CustomPlaylistIndex(Preset preset) noexcept {
  switch (preset) {
    case Preset::kPlaylist1: return 0;
    case Preset::kPlaylist2: return 1;
    case Preset::kPlaylist3: return 2;
    default: return -1;
  }
}

constexpr Preset PresetForCustomPlaylist(int index) noexcept {
  switch (index) {
    case 0: return Preset::kPlaylist1;
    case 1: return Preset::kPlaylist2;
    case 2: return Preset::kPlaylist3;
    default: return Preset::kCustom;
  }
}

struct CustomPlaylist {
  std::string name;
  std::vector<std::string> tracks;
  bool operator==(const CustomPlaylist&) const = default;
};

enum class PlayOrder : uint8_t {
  kInOrder,
  kShuffle,
};

enum class VersusMode : uint8_t {
  kRetail,
  kPlaylist,
};

enum class StoryMode : uint8_t {
  kRetail,
  kPlaylist,
};

enum class SlotMode : uint8_t {
  kDefault,
  kPlaylist,
  kPinned,
};

enum class Batch : uint8_t {
  kAll,
  kBattleDefaults,
  kNone,
};

struct SlotConfig {
  SlotMode mode = SlotMode::kDefault;
  std::string track_id;
};

struct Config {
  uint32_t version = 1;
  Preset preset = Preset::kRetailDefault;
  PlayOrder play_order = PlayOrder::kInOrder;
  VersusMode versus_mode = VersusMode::kRetail;
  bool keep_crash_club = true;
  bool keep_halo_stage = true;
  StoryMode story_time_attack_mode = StoryMode::kRetail;
  SlotConfig menu_slot{};
  SlotConfig char_select_slot{};
  SlotConfig online_slot{};
  SlotConfig sparring_slot{};
  std::array<bool, static_cast<size_t>(Game::kCount)> enabled_games{true, false, false, false};
  std::vector<std::string> disabled_tracks;
  std::vector<std::string> enabled_tracks_override;
  std::array<CustomPlaylist, kCustomPlaylistCount> custom_playlists{{
      {"My Playlist 1", {}},
      {"My Playlist 2", {}},
      {"My Playlist 3", {}},
  }};
};

Config DefaultConfig();
void ApplyPreset(Config& cfg, Preset preset);
bool IsTrackEnabled(const Config& cfg, const TrackInfo& track);
void SetTrackEnabled(Config& cfg, const TrackInfo& track, bool on);
void SetGameEnabled(Config& cfg, Game game, bool on);
void SetGameBatch(Config& cfg, const Catalog& catalog, Game game, Batch batch);

std::string SerializeConfig(const Config& cfg);
Config ParseConfig(std::string_view json);
bool SaveConfig(const std::filesystem::path& path, const Config& cfg);
Config LoadConfig(const std::filesystem::path& path);

}  // namespace doa4::jukebox
