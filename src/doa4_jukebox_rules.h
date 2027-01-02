// Pure, SDK-free Jukebox mode classification and playlist selection engine.
// Cross-platform C++23 (no rex/ SDK, Windows, or ImGui headers).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "doa4_jukebox_catalog.h"
#include "doa4_jukebox_config.h"

namespace doa4::jukebox {

inline constexpr uint32_t kCueMainMenu = 0x8000001fu;
inline constexpr uint32_t kCueShop = 0x80000020u;
inline constexpr uint32_t kCueSparring = 0x80000022u;

inline constexpr uint8_t kStageHaloNassau = 0x13u;
inline constexpr uint8_t kStageCrashClub = 0x24u;

inline constexpr uint8_t kModeStory = 3u;
inline constexpr uint8_t kModeTimeAttack = 4u;

enum class MenuZone : uint8_t {
  kMainMenu = 0,
  kCharSelect = 1,
  kOnlineMenu = 2,
  kOnlineLobby = 3,
};

struct PlayContext {
  uint32_t cue_id = 0;
  uint8_t game_mode = 0;
  uint8_t stage_id = 0;
  bool rtm_active = false;
  bool preview_active = false;
  MenuZone menu_zone = MenuZone::kMainMenu;
  bool streamer_mode = false;
};

struct Resolution {
  enum class Action : uint8_t {
    kIgnorePreview,
    kKeepRetail,
    kPlayHostTrack,
  };
  Action action = Action::kKeepRetail;
  std::string track_id;
};

class PlaylistEngine {
 public:
  Resolution Resolve(const PlayContext& ctx, const Config& cfg, const Catalog& catalog,
                     uint64_t rng_seed_step);
  void ResetShuffle();

 private:
  Resolution ResolveSlot(const SlotConfig& slot, const PlayContext& ctx, const Config& cfg,
                         const Catalog& catalog, uint64_t rng_seed_step);
  Resolution DrawFromPlaylist(const PlayContext& ctx, const Config& cfg, const Catalog& catalog,
                              uint64_t rng_seed_step);
  const TrackInfo* DrawInOrder(const std::vector<const TrackInfo*>& pool);
  const TrackInfo* DrawShuffle(const std::vector<const TrackInfo*>& pool, uint64_t rng_seed_step);

  size_t order_cursor_ = 0;
  uint64_t shuffle_counter_ = 0;
  std::vector<std::string> shuffle_bag_;
  std::vector<std::string> shuffle_pool_snapshot_;
  std::string last_played_id_;
};

}  // namespace doa4::jukebox
