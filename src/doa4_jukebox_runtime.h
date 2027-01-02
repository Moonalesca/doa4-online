// App-owned Jukebox runtime controller and lock-free guest-hook bridge.
#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "doa4_jukebox_catalog.h"
#include "doa4_jukebox_config.h"
#include "doa4_jukebox_player.h"
#include "doa4_jukebox_rules.h"

namespace rex::apu {
class IAudioSystem;
}  // namespace rex::apu

namespace doa4::jukebox {

struct NowPlayingInfo {
  std::string track_id;
  std::string title;
  std::string subtitle;
  Game game = Game::kDoa4;
  bool is_preview = false;
  double position_sec = 0.0;
  double duration_sec = 0.0;
};

class Runtime {
 public:
  Runtime() = default;
  ~Runtime();

  Runtime(const Runtime&) = delete;
  Runtime& operator=(const Runtime&) = delete;
  Runtime(Runtime&&) = delete;
  Runtime& operator=(Runtime&&) = delete;

  void Initialize(const std::filesystem::path& game_root, const std::filesystem::path& user_data,
                  rex::apu::IAudioSystem* audio);
  // Clears IAudioSystem::SetHostMixCallback(nullptr) BEFORE shutting down JukeboxPlayer.
  void Shutdown();

  bool IsHostTrackActive() const noexcept { return player_.IsHostTrackActive(); }
  void SetGuestBgmVolume(float vol) noexcept;
  void SetMusicMuted(bool muted) noexcept;
  void SetStreamerMode(bool enabled);
  bool IsStreamerMode() const noexcept;

  void OnGuestPlayBgm(uint32_t cue_id, uint8_t game_mode, uint8_t stage_id, bool rtm_active,
                      MenuZone menu_zone = MenuZone::kMainMenu);
  void OnGuestMenuZoneChanged(MenuZone menu_zone);
  void OnGuestStopBgm(bool fade_out);
  void OnGuestMovieStart();

  bool StartPreview(std::string_view track_id);
  void StopPreviewAndRestoreMenu(bool force_restore = false);

  // Synchronously closes open file handles for `game` before re-import directory swap.
  void ReleaseFilesForGame(Game game);
  // Marks `game` as swapping (blocking new opens/previews for `game`) and releases its handles.
  void BeginGameSwap(Game game);
  // Clears the swapping guard after directory swap finishes (or fails/cancels).
  void EndGameSwap(Game game);
  void ReloadCatalog();

  Config GetConfig() const;
  bool UpdateConfig(const Config& cfg, bool save_to_disk = true);
  std::vector<TrackInfo> GetCatalogTracks(Game game) const;
  std::vector<TrackInfo> GetAllCatalogTracks() const;
  size_t ImportedCount(Game game) const;
  std::optional<NowPlayingInfo> NowPlaying() const;
  std::filesystem::path UserDataDir() const;

 private:
  bool IsGameSwappingLocked(Game game) const noexcept;
  void OnTrackOpenFailed(uint64_t seq);
  void ApplyResolutionLocked(const Resolution& res, bool is_preview,
                             std::unique_lock<std::mutex>& lk);

  mutable std::mutex mu_;
  bool initialized_ = false;
  std::array<bool, static_cast<size_t>(Game::kCount)> swapping_games_{};
  std::filesystem::path game_root_;
  std::filesystem::path user_data_;
  std::filesystem::path config_path_;
  rex::apu::IAudioSystem* audio_ = nullptr;
  Catalog catalog_;
  Config config_ = DefaultConfig();
  PlaylistEngine engine_;
  JukeboxPlayer player_;
  bool preview_active_ = false;
  bool streamer_mode_ = false;
  bool has_last_guest_ctx_ = false;
  PlayContext last_guest_ctx_{};
  std::optional<NowPlayingInfo> now_playing_;
  uint64_t play_seq_ = 0;
  std::atomic<uint64_t> rng_step_{0};
};

// Decoupled global hook-bridge functions called by doa4_jukebox_hooks.cpp & doa4_music_mute_hooks.cpp.
void SetActiveRuntime(Runtime* runtime);
void SetOpenUiCallback(std::function<void()> cb);
void RequestOpenUi();
bool IsHostTrackActive() noexcept;
void SetGuestBgmVolume(float vol) noexcept;
void SetMusicMuted(bool muted) noexcept;
void SetStreamerMode(bool enabled);
void OnGuestPlayBgm(uint32_t cue_id, uint8_t game_mode, uint8_t stage_id, bool rtm_active,
                    MenuZone menu_zone = MenuZone::kMainMenu);
void OnGuestMenuZoneChanged(MenuZone menu_zone);
void OnGuestStopBgm(bool fade_out);
void OnGuestMovieStart();

// Host-side synced state for DOA4 Settings row 6 ("JUKEBOX") label overlay, matching
// CostumeFilterOverlayDialog's pattern so the row matches retail WARNING / EXIT 1:1.
struct SettingsRowState {
  bool visible = false;
  bool selected = false;
  float page_alpha = 0.0f;
  float pulse = 1.0f;
  int64_t updated_ms = 0;
};
void SetSettingsRowVisibilityCallback(std::function<void(bool visible)> cb);
void PublishSettingsRowState(float page_alpha, bool selected, float pulse) noexcept;
void HideSettingsRow() noexcept;
SettingsRowState SnapshotSettingsRowState() noexcept;

// Retail DOA4 menu SFX bridge (UI thread -> guest Settings tick via sub_82543010):
//   kMove    -> cue 9  (0x09) cursor move / tab switch / value cycle
//   kConfirm -> cue 60 (0x3C) confirm / select / toggle
//   kCancel  -> cue 5  (0x05) back / cancel / unavailable
enum class MenuSfx : uint8_t {
  kNone = 0,
  kMove,
  kConfirm,
  kCancel,
};
void QueueMenuSfx(MenuSfx sfx) noexcept;
void ClearPendingMenuSfx() noexcept;
MenuSfx PopPendingMenuSfx() noexcept;

}  // namespace doa4::jukebox
