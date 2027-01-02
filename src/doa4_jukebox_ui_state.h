// Pure, SDK-free state machine for DOA4's Jukebox UI:
//   - View::kCarousel: Tekken 8-inspired horizontal game / All / 3 custom playlists carousel
//     with per-card Preset / Shuffle / Edit popup.
//   - View::kEditor: Classic 2-pane DOA4 editor (Left: Mode Rules & 4 Screen Slots; Right: 4-game
//     tabs, controller-navigable Include/All/Battle Defaults/None bar, and scrollable track list).
// Host-tested via tests/host/jukebox_ui_host_test.cpp.
// Cross-platform C++23 (no rex/ SDK, Windows, or ImGui headers).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "doa4_jukebox_catalog.h"
#include "doa4_jukebox_config.h"

namespace doa4::jukebox_ui {

enum class View : uint8_t {
  kCarousel = 0,
  kEditor = 1,
};

enum class CarouselCard : uint8_t {
  kDoa4 = 0,
  kDoa2u = 1,
  kDoa3 = 2,
  kDoaX2 = 3,
  kAllGames = 4,
  kPlaylist1 = 5,
  kPlaylist2 = 6,
  kPlaylist3 = 7,
  kCount = 8,
};

enum class PopupOption : uint8_t {
  kRetailDefault,
  kPresetInOrder,
  kShuffle,
  kEditPlaylist,
  kCustomize,
  kClearPlaylist,
};

enum class Pane : uint8_t {
  kLeft,
  kRight,
};

enum class LeftRow : uint8_t {
  kPreset = 0,
  kPlayOrder = 1,
  kFightBgm = 2,
  kKeepCrashClub = 3,
  kKeepHaloStage = 4,
  kStoryBgm = 5,
  kMainMenu = 6,
  kCharSelect = 7,
  kOnlineMenu = 8,
  kSparring = 9,
  kReset = 10,
  kCount = 11,
};

enum class RightToolbarItem : uint8_t {
  kIncludeGame = 0,
  kAll = 1,
  kBattleDefaults = 2,
  kNone = 3,
  kCount = 4,
};

enum class PickerTarget : uint8_t {
  kNone,
  kMainMenu,
  kCharSelect,
  kOnlineMenu,
  kSparring,
};

enum class Action : uint8_t {
  kUp,
  kDown,
  kLeft,
  kRight,
  kConfirm,
  kPreview,
  kToggleGame,
  kTabPrev,
  kTabNext,
  kSwitchPane,
  kCancel,
};

enum class UiSfx : uint8_t {
  kNone = 0,
  kMove,
  kConfirm,
  kCancel,
};

struct StepResult {
  bool config_changed = false;
  bool save_config = false;
  bool close = false;
  bool stop_preview = false;
  bool restore_menu_bgm = false;
  bool menu_config_changed = false;
  bool arm_release_guard = false;
  std::optional<std::string> toggle_preview_track_id;
  bool reset_triggered = false;
  bool picker_assigned = false;
  bool picker_cancelled = false;
  bool carousel_applied = false;
  bool playlist_cleared = false;
  std::optional<jukebox::Game> unavailable_game;
  std::optional<jukebox::Batch> batch_applied;
  UiSfx sfx = UiSfx::kNone;
};

const char* CarouselCardTitle(CarouselCard card);
const char* PopupOptionLabel(PopupOption opt);
const char* PresetLabel(jukebox::Preset preset);
const char* PlayOrderLabel(jukebox::PlayOrder order);
const char* VersusModeLabel(jukebox::VersusMode mode);
const char* StoryModeLabel(jukebox::StoryMode mode);
const char* SlotModeLabel(jukebox::SlotMode mode);
const char* InheritSlotModeLabel(jukebox::SlotMode mode);
const char* PickerTargetLabel(PickerTarget target);

class UiState {
 public:
  void Init(const jukebox::Config& cfg, std::vector<jukebox::TrackInfo> all_tracks);
  void RefreshTracks(std::vector<jukebox::TrackInfo> all_tracks);

  StepResult HandleAction(Action action);
  StepResult ApplyBatch(jukebox::Batch batch);

  // Carousel mouse/click helpers.
  StepResult ClickCarouselCard(int card_index);
  StepResult ClickPopupOption(int option_index);
  void ClosePopup();
  void OpenEditorFromCarousel();

  // Classic 2-pane Editor mouse/click helpers.
  StepResult ClickLeftRow(int row, int cycle_dir = 0);
  StepResult ClickRightToolbar(RightToolbarItem item);
  StepResult ClickRightTrack(int index, bool right_click_preview = false);
  StepResult ToggleCurrentGameEnabled();

  void SelectTab(jukebox::Game game);
  void SetPane(Pane pane);
  void SetLeftRow(int row);
  void SetRightCursor(int index);
  void SetRightToolbarFocused(bool focused, RightToolbarItem item = RightToolbarItem::kAll);
  void SyncPreviewTrack(std::string_view track_id);

  // State accessors.
  const jukebox::Config& config() const noexcept { return config_; }
  View view() const noexcept { return view_; }
  int carousel_index() const noexcept { return carousel_index_; }
  CarouselCard focused_card() const noexcept { return static_cast<CarouselCard>(carousel_index_); }
  bool popup_open() const noexcept { return popup_open_; }
  int popup_cursor() const noexcept { return popup_cursor_; }
  std::vector<PopupOption> PopupOptionsFor(CarouselCard card) const;
  bool IsCardActive(CarouselCard card) const noexcept;
  size_t CustomPlaylistTrackCount(int playlist_index) const noexcept;

  Pane pane() const noexcept { return pane_; }
  int left_row() const noexcept { return left_row_; }
  jukebox::Game active_tab() const noexcept { return active_tab_; }
  int right_cursor(jukebox::Game game) const noexcept;
  int right_cursor() const noexcept { return right_cursor(active_tab_); }
  bool right_toolbar_focused() const noexcept { return right_toolbar_focused_; }
  RightToolbarItem right_toolbar_item() const noexcept { return right_toolbar_item_; }
  PickerTarget picker_target() const noexcept { return picker_target_; }
  bool reset_armed() const noexcept { return reset_armed_; }
  bool is_closed() const noexcept { return closed_; }
  const std::string& previewing_track_id() const noexcept { return previewing_track_id_; }
  bool IsEditingCustomPlaylist() const noexcept {
    return jukebox::CustomPlaylistIndex(config_.preset) >= 0;
  }
  bool IsGameIncludedInPool(jukebox::Game game) const noexcept;

  std::span<const jukebox::TrackInfo> TracksFor(jukebox::Game game) const noexcept;
  size_t ImportedCount(jukebox::Game game) const noexcept;
  size_t ActiveCount(jukebox::Game game) const noexcept;
  std::string FindTrackTitle(std::string_view track_id) const;

 private:
  void LoadTracksInternal(std::vector<jukebox::TrackInfo> all_tracks);
  bool MenuConfigChanged() const noexcept;
  void ClampCursor(jukebox::Game game);
  void SyncCarouselToActivePreset();
  StepResult OpenCardPopup(CarouselCard card);
  StepResult ExecutePopupOption(PopupOption opt);
  void CyclePreset(int delta, StepResult& res);
  void CycleSlotMode(jukebox::SlotConfig& slot, int delta, StepResult& res);
  jukebox::SlotConfig* ActivePickerSlot() noexcept;

  jukebox::Config initial_config_ = jukebox::DefaultConfig();
  jukebox::Config config_ = jukebox::DefaultConfig();
  std::array<std::vector<jukebox::TrackInfo>, static_cast<size_t>(jukebox::Game::kCount)>
      tracks_by_game_{};

  View view_ = View::kCarousel;
  int carousel_index_ = static_cast<int>(CarouselCard::kDoa4);
  bool popup_open_ = false;
  int popup_cursor_ = 0;

  Pane pane_ = Pane::kLeft;
  int left_row_ = static_cast<int>(LeftRow::kPreset);
  jukebox::Game active_tab_ = jukebox::Game::kDoa4;
  std::array<int, static_cast<size_t>(jukebox::Game::kCount)> right_cursor_{};
  bool right_toolbar_focused_ = false;
  RightToolbarItem right_toolbar_item_ = RightToolbarItem::kAll;
  PickerTarget picker_target_ = PickerTarget::kNone;
  bool reset_armed_ = false;
  std::string previewing_track_id_;
  bool closed_ = false;
};

}  // namespace doa4::jukebox_ui
