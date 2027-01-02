#include "doa4_jukebox_ui_state.h"

#include <algorithm>
#include <array>
#include <unordered_set>
#include <utility>

namespace doa4::jukebox_ui {

namespace {

using jukebox::Batch;
using jukebox::Game;
using jukebox::PlayOrder;
using jukebox::Preset;
using jukebox::SlotConfig;
using jukebox::SlotMode;
using jukebox::StoryMode;
using jukebox::TrackInfo;
using jukebox::VersusMode;

constexpr int kCardCount = static_cast<int>(CarouselCard::kCount);
constexpr int kLeftRowCount = static_cast<int>(LeftRow::kCount);
constexpr int kGameCount = static_cast<int>(Game::kCount);
constexpr int kToolbarCount = static_cast<int>(RightToolbarItem::kCount);

constexpr std::array<Preset, 9> kUserPresets = {
    Preset::kRetailDefault,
    Preset::kDoa4,
    Preset::kDoa2u,
    Preset::kDoa3,
    Preset::kDoaX2,
    Preset::kAllGames,
    Preset::kPlaylist1,
    Preset::kPlaylist2,
    Preset::kPlaylist3,
};

void SortAndDedupe(std::vector<std::string>& ids) {
  ids.erase(std::remove_if(ids.begin(), ids.end(),
                           [](const std::string& s) { return s.empty(); }),
            ids.end());
  std::sort(ids.begin(), ids.end());
  ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
}

std::optional<Game> CardGame(CarouselCard card) noexcept {
  switch (card) {
    case CarouselCard::kDoa4: return Game::kDoa4;
    case CarouselCard::kDoa2u: return Game::kDoa2u;
    case CarouselCard::kDoa3: return Game::kDoa3;
    case CarouselCard::kDoaX2: return Game::kDoaX2;
    default: return std::nullopt;
  }
}

int CardCustomPlaylistIndex(CarouselCard card) noexcept {
  switch (card) {
    case CarouselCard::kPlaylist1: return 0;
    case CarouselCard::kPlaylist2: return 1;
    case CarouselCard::kPlaylist3: return 2;
    default: return -1;
  }
}

Preset PresetForCard(CarouselCard card) noexcept {
  switch (card) {
    case CarouselCard::kDoa4: return Preset::kDoa4;
    case CarouselCard::kDoa2u: return Preset::kDoa2u;
    case CarouselCard::kDoa3: return Preset::kDoa3;
    case CarouselCard::kDoaX2: return Preset::kDoaX2;
    case CarouselCard::kAllGames: return Preset::kAllGames;
    case CarouselCard::kPlaylist1: return Preset::kPlaylist1;
    case CarouselCard::kPlaylist2: return Preset::kPlaylist2;
    case CarouselCard::kPlaylist3: return Preset::kPlaylist3;
    case CarouselCard::kCount: break;
  }
  return Preset::kDoa4;
}

}  // namespace

const char* CarouselCardTitle(CarouselCard card) {
  switch (card) {
    case CarouselCard::kDoa4: return "DEAD OR ALIVE 4";
    case CarouselCard::kDoa2u: return "DEAD OR ALIVE 2 ULTIMATE";
    case CarouselCard::kDoa3: return "DEAD OR ALIVE 3";
    case CarouselCard::kDoaX2: return "DEAD OR ALIVE XTREME 2";
    case CarouselCard::kAllGames: return "All Games";
    case CarouselCard::kPlaylist1: return "My Playlist 1";
    case CarouselCard::kPlaylist2: return "My Playlist 2";
    case CarouselCard::kPlaylist3: return "My Playlist 3";
    case CarouselCard::kCount: break;
  }
  return "DEAD OR ALIVE 4";
}

const char* PopupOptionLabel(PopupOption opt) {
  switch (opt) {
    case PopupOption::kRetailDefault: return "Retail Default";
    case PopupOption::kPresetInOrder: return "Preset (In Order)";
    case PopupOption::kShuffle: return "Shuffle";
    case PopupOption::kEditPlaylist: return "Edit Playlist";
    case PopupOption::kCustomize: return "Customize Rules & Tracks";
    case PopupOption::kClearPlaylist: return "Clear Playlist";
  }
  return "";
}

const char* PresetLabel(Preset preset) {
  switch (preset) {
    case Preset::kRetailDefault: return "Retail Default";
    case Preset::kDoa4: return "DOA4";
    case Preset::kDoa2u: return "DOA2U";
    case Preset::kDoa3: return "DOA3";
    case Preset::kDoaX2: return "DOAX2";
    case Preset::kAllGames: return "All Games";
    case Preset::kPlaylist1: return "My Playlist 1";
    case Preset::kPlaylist2: return "My Playlist 2";
    case Preset::kPlaylist3: return "My Playlist 3";
    case Preset::kCustom: return "Custom";
  }
  return "Retail Default";
}

const char* PlayOrderLabel(PlayOrder order) {
  return (order == PlayOrder::kShuffle) ? "Shuffle" : "In Order";
}

const char* VersusModeLabel(VersusMode mode) {
  return (mode == VersusMode::kPlaylist) ? "Jukebox Playlist" : "Retail Round-Robin";
}

const char* StoryModeLabel(StoryMode mode) {
  return (mode == StoryMode::kPlaylist) ? "Jukebox Playlist" : "Retail Fighter Themes";
}

const char* SlotModeLabel(SlotMode mode) {
  switch (mode) {
    case SlotMode::kDefault: return "Default";
    case SlotMode::kPlaylist: return "Playlist";
    case SlotMode::kPinned: return "Pick Track...";
  }
  return "Default";
}

const char* InheritSlotModeLabel(SlotMode mode) {
  switch (mode) {
    case SlotMode::kDefault: return "Same as Main";
    case SlotMode::kPlaylist: return "Playlist";
    case SlotMode::kPinned: return "Pick Track...";
  }
  return "Same as Main";
}

const char* PickerTargetLabel(PickerTarget target) {
  switch (target) {
    case PickerTarget::kMainMenu: return "Main Menu";
    case PickerTarget::kCharSelect: return "Character Select";
    case PickerTarget::kOnlineMenu: return "DOA Online";
    case PickerTarget::kSparring: return "Sparring";
    case PickerTarget::kNone: break;
  }
  return "";
}

void UiState::Init(const jukebox::Config& cfg, std::vector<TrackInfo> all_tracks) {
  initial_config_ = cfg;
  config_ = cfg;
  view_ = View::kCarousel;
  popup_open_ = false;
  popup_cursor_ = 0;
  pane_ = Pane::kLeft;
  left_row_ = static_cast<int>(LeftRow::kPreset);
  active_tab_ = Game::kDoa4;
  right_cursor_.fill(0);
  right_toolbar_focused_ = false;
  right_toolbar_item_ = RightToolbarItem::kAll;
  picker_target_ = PickerTarget::kNone;
  reset_armed_ = false;
  previewing_track_id_.clear();
  closed_ = false;
  LoadTracksInternal(std::move(all_tracks));
  SyncCarouselToActivePreset();
}

void UiState::SyncCarouselToActivePreset() {
  switch (config_.preset) {
    case Preset::kRetailDefault:
    case Preset::kDoa4:
      carousel_index_ = static_cast<int>(CarouselCard::kDoa4);
      break;
    case Preset::kDoa2u:
      carousel_index_ = static_cast<int>(CarouselCard::kDoa2u);
      break;
    case Preset::kDoa3:
      carousel_index_ = static_cast<int>(CarouselCard::kDoa3);
      break;
    case Preset::kDoaX2:
      carousel_index_ = static_cast<int>(CarouselCard::kDoaX2);
      break;
    case Preset::kAllGames:
    case Preset::kCustom:
      carousel_index_ = static_cast<int>(CarouselCard::kAllGames);
      break;
    case Preset::kPlaylist1:
      carousel_index_ = static_cast<int>(CarouselCard::kPlaylist1);
      break;
    case Preset::kPlaylist2:
      carousel_index_ = static_cast<int>(CarouselCard::kPlaylist2);
      break;
    case Preset::kPlaylist3:
      carousel_index_ = static_cast<int>(CarouselCard::kPlaylist3);
      break;
  }
}

bool UiState::MenuConfigChanged() const noexcept {
  if (config_.menu_slot.mode != initial_config_.menu_slot.mode ||
      config_.menu_slot.track_id != initial_config_.menu_slot.track_id) {
    return true;
  }
  if (config_.menu_slot.mode == SlotMode::kPlaylist) {
    return config_.preset != initial_config_.preset ||
           config_.enabled_games != initial_config_.enabled_games ||
           config_.disabled_tracks != initial_config_.disabled_tracks ||
           config_.enabled_tracks_override != initial_config_.enabled_tracks_override ||
           config_.custom_playlists != initial_config_.custom_playlists ||
           config_.play_order != initial_config_.play_order;
  }
  return false;
}

void UiState::RefreshTracks(std::vector<TrackInfo> all_tracks) {
  LoadTracksInternal(std::move(all_tracks));
}

void UiState::LoadTracksInternal(std::vector<TrackInfo> all_tracks) {
  for (auto& bucket : tracks_by_game_) bucket.clear();
  for (TrackInfo& t : all_tracks) {
    const size_t gi = static_cast<size_t>(t.game);
    if (gi < tracks_by_game_.size()) {
      tracks_by_game_[gi].push_back(std::move(t));
    }
  }
  for (int i = 0; i < kGameCount; ++i) {
    ClampCursor(static_cast<Game>(i));
  }
}

void UiState::ClampCursor(Game game) {
  const size_t gi = static_cast<size_t>(game);
  if (gi >= tracks_by_game_.size()) return;
  const int count = static_cast<int>(tracks_by_game_[gi].size());
  if (count <= 0) {
    right_cursor_[gi] = 0;
  } else {
    right_cursor_[gi] = std::clamp(right_cursor_[gi], 0, count - 1);
  }
}

std::vector<PopupOption> UiState::PopupOptionsFor(CarouselCard card) const {
  if (card == CarouselCard::kDoa4) {
    return {
        PopupOption::kRetailDefault,
        PopupOption::kPresetInOrder,
        PopupOption::kShuffle,
        PopupOption::kCustomize,
    };
  }
  const int pl_idx = CardCustomPlaylistIndex(card);
  if (pl_idx >= 0) {
    std::vector<PopupOption> opts;
    if (CustomPlaylistTrackCount(pl_idx) > 0) {
      opts.push_back(PopupOption::kPresetInOrder);
      opts.push_back(PopupOption::kShuffle);
    }
    opts.push_back(PopupOption::kEditPlaylist);
    if (CustomPlaylistTrackCount(pl_idx) > 0) {
      opts.push_back(PopupOption::kClearPlaylist);
    }
    return opts;
  }
  return {
      PopupOption::kPresetInOrder,
      PopupOption::kShuffle,
      PopupOption::kCustomize,
  };
}

bool UiState::IsCardActive(CarouselCard card) const noexcept {
  switch (card) {
    case CarouselCard::kDoa4:
      return config_.preset == Preset::kRetailDefault || config_.preset == Preset::kDoa4;
    case CarouselCard::kDoa2u: return config_.preset == Preset::kDoa2u;
    case CarouselCard::kDoa3: return config_.preset == Preset::kDoa3;
    case CarouselCard::kDoaX2: return config_.preset == Preset::kDoaX2;
    case CarouselCard::kAllGames: return config_.preset == Preset::kAllGames;
    case CarouselCard::kPlaylist1: return config_.preset == Preset::kPlaylist1;
    case CarouselCard::kPlaylist2: return config_.preset == Preset::kPlaylist2;
    case CarouselCard::kPlaylist3: return config_.preset == Preset::kPlaylist3;
    case CarouselCard::kCount: break;
  }
  return false;
}

size_t UiState::CustomPlaylistTrackCount(int playlist_index) const noexcept {
  if (playlist_index < 0 ||
      static_cast<size_t>(playlist_index) >= jukebox::kCustomPlaylistCount) {
    return 0;
  }
  const auto& ids = config_.custom_playlists[static_cast<size_t>(playlist_index)].tracks;
  if (ids.empty()) return 0;
  size_t available_count = 0;
  for (const auto& bucket : tracks_by_game_) {
    for (const auto& t : bucket) {
      if (t.available && std::binary_search(ids.begin(), ids.end(), t.id)) {
        ++available_count;
      }
    }
  }
  return available_count;
}

bool UiState::IsGameIncludedInPool(Game game) const noexcept {
  if (IsEditingCustomPlaylist()) {
    return ActiveCount(game) > 0;
  }
  const size_t gi = static_cast<size_t>(game);
  return gi < config_.enabled_games.size() && config_.enabled_games[gi];
}

StepResult UiState::OpenCardPopup(CarouselCard card) {
  StepResult res;
  if (const auto g = CardGame(card); g && ImportedCount(*g) == 0) {
    res.unavailable_game = *g;
    res.sfx = UiSfx::kCancel;
    return res;
  }
  const auto opts = PopupOptionsFor(card);
  if (opts.empty()) return res;
  popup_open_ = true;
  popup_cursor_ = 0;
  res.sfx = UiSfx::kConfirm;

  // Highlight the currently active choice inside the popup when re-opening the active card.
  if (IsCardActive(card)) {
    PopupOption preferred = (config_.preset == Preset::kRetailDefault)
                                ? PopupOption::kRetailDefault
                                : (config_.play_order == PlayOrder::kShuffle
                                       ? PopupOption::kShuffle
                                       : PopupOption::kPresetInOrder);
    for (size_t i = 0; i < opts.size(); ++i) {
      if (opts[i] == preferred) {
        popup_cursor_ = static_cast<int>(i);
        break;
      }
    }
  }
  return res;
}

StepResult UiState::ExecutePopupOption(PopupOption opt) {
  StepResult res;
  const CarouselCard card = focused_card();
  switch (opt) {
    case PopupOption::kRetailDefault:
      jukebox::ApplyPreset(config_, Preset::kRetailDefault);
      popup_open_ = false;
      res.config_changed = true;
      res.carousel_applied = true;
      break;
    case PopupOption::kPresetInOrder:
      jukebox::ApplyPreset(config_, PresetForCard(card));
      config_.play_order = PlayOrder::kInOrder;
      popup_open_ = false;
      res.config_changed = true;
      res.carousel_applied = true;
      break;
    case PopupOption::kShuffle:
      jukebox::ApplyPreset(config_, PresetForCard(card));
      config_.play_order = PlayOrder::kShuffle;
      popup_open_ = false;
      res.config_changed = true;
      res.carousel_applied = true;
      break;
    case PopupOption::kEditPlaylist: {
      const int pl_idx = CardCustomPlaylistIndex(card);
      if (pl_idx >= 0) {
        jukebox::ApplyPreset(config_, jukebox::PresetForCustomPlaylist(pl_idx));
        res.config_changed = true;
      }
      popup_open_ = false;
      view_ = View::kEditor;
      pane_ = Pane::kRight;
      right_toolbar_focused_ = false;
      active_tab_ = Game::kDoa4;
      picker_target_ = PickerTarget::kNone;
      break;
    }
    case PopupOption::kCustomize:
      popup_open_ = false;
      view_ = View::kEditor;
      pane_ = Pane::kLeft;
      right_toolbar_focused_ = false;
      picker_target_ = PickerTarget::kNone;
      if (const auto g = CardGame(card)) {
        active_tab_ = *g;
        ClampCursor(active_tab_);
      }
      break;
    case PopupOption::kClearPlaylist: {
      const int pl_idx = CardCustomPlaylistIndex(card);
      if (pl_idx >= 0 &&
          !config_.custom_playlists[static_cast<size_t>(pl_idx)].tracks.empty()) {
        config_.custom_playlists[static_cast<size_t>(pl_idx)].tracks.clear();
        res.config_changed = true;
        res.playlist_cleared = true;
      }
      popup_open_ = false;
      break;
    }
  }
  res.sfx = UiSfx::kConfirm;
  return res;
}

void UiState::CyclePreset(int delta, StepResult& res) {
  int idx = -1;
  for (size_t i = 0; i < kUserPresets.size(); ++i) {
    if (kUserPresets[i] == config_.preset) {
      idx = static_cast<int>(i);
      break;
    }
  }
  const int count = static_cast<int>(kUserPresets.size());
  int next_idx = 0;
  if (idx < 0) {
    next_idx = (delta < 0) ? (count - 1) : 0;
  } else {
    next_idx = (idx + count + (delta < 0 ? -1 : 1)) % count;
  }
  jukebox::ApplyPreset(config_, kUserPresets[static_cast<size_t>(next_idx)]);
  res.config_changed = true;
}

void UiState::CycleSlotMode(SlotConfig& slot, int delta, StepResult& res) {
  const int cur = static_cast<int>(slot.mode);
  const int next = (cur + 3 + (delta < 0 ? -1 : 1)) % 3;
  slot.mode = static_cast<SlotMode>(next);
  res.config_changed = true;
}

SlotConfig* UiState::ActivePickerSlot() noexcept {
  switch (picker_target_) {
    case PickerTarget::kMainMenu: return &config_.menu_slot;
    case PickerTarget::kCharSelect: return &config_.char_select_slot;
    case PickerTarget::kOnlineMenu: return &config_.online_slot;
    case PickerTarget::kSparring: return &config_.sparring_slot;
    case PickerTarget::kNone: return nullptr;
  }
  return nullptr;
}

StepResult UiState::HandleAction(Action action) {
  StepResult res;
  if (closed_) return res;

  // ---- View 1: Tekken 8-Style Horizontal Carousel ----
  if (view_ == View::kCarousel) {
    if (popup_open_) {
      const auto opts = PopupOptionsFor(focused_card());
      const int opt_count = static_cast<int>(opts.size());
      switch (action) {
        case Action::kUp:
          if (opt_count > 1) {
            popup_cursor_ = (popup_cursor_ + opt_count - 1) % opt_count;
            res.sfx = UiSfx::kMove;
          }
          break;
        case Action::kDown:
          if (opt_count > 1) {
            popup_cursor_ = (popup_cursor_ + 1) % opt_count;
            res.sfx = UiSfx::kMove;
          }
          break;
        case Action::kConfirm:
          if (popup_cursor_ >= 0 && popup_cursor_ < opt_count) {
            return ExecutePopupOption(opts[static_cast<size_t>(popup_cursor_)]);
          }
          break;
        case Action::kCancel:
          popup_open_ = false;
          res.sfx = UiSfx::kCancel;
          break;
        case Action::kPreview:
          if (!previewing_track_id_.empty()) {
            res.toggle_preview_track_id = previewing_track_id_;
            previewing_track_id_.clear();
            res.stop_preview = true;
            res.restore_menu_bgm = true;
          }
          break;
        default:
          break;
      }
      return res;
    }

    switch (action) {
      case Action::kLeft:
      case Action::kTabPrev:
        carousel_index_ = (carousel_index_ + kCardCount - 1) % kCardCount;
        res.sfx = UiSfx::kMove;
        break;
      case Action::kRight:
      case Action::kTabNext:
        carousel_index_ = (carousel_index_ + 1) % kCardCount;
        res.sfx = UiSfx::kMove;
        break;
      case Action::kConfirm:
        return OpenCardPopup(focused_card());
      case Action::kToggleGame:
      case Action::kSwitchPane:
        OpenEditorFromCarousel();
        res.sfx = UiSfx::kConfirm;
        break;
      case Action::kPreview:
        if (!previewing_track_id_.empty()) {
          res.toggle_preview_track_id = previewing_track_id_;
          previewing_track_id_.clear();
          res.stop_preview = true;
          res.restore_menu_bgm = true;
        }
        break;
      case Action::kCancel:
        closed_ = true;
        res.close = true;
        res.save_config = true;
        res.stop_preview = true;
        res.restore_menu_bgm = true;
        res.menu_config_changed = MenuConfigChanged();
        res.arm_release_guard = true;
        res.sfx = UiSfx::kCancel;
        break;
      case Action::kUp:
      case Action::kDown:
        break;
    }
    return res;
  }

  // ---- View 2: Classic 2-Pane Editor (restored from 47d218b3 + controller bulk bar & Char Select) ----
  if (action != Action::kConfirm) {
    if (action == Action::kCancel && picker_target_ == PickerTarget::kNone && reset_armed_) {
      reset_armed_ = false;
      res.sfx = UiSfx::kCancel;
      return res;
    }
    reset_armed_ = false;
  }

  switch (action) {
    case Action::kTabPrev: {
      const int cur = static_cast<int>(active_tab_);
      active_tab_ = static_cast<Game>((cur + kGameCount - 1) % kGameCount);
      ClampCursor(active_tab_);
      if (ImportedCount(active_tab_) == 0 && right_toolbar_focused_) {
        right_toolbar_item_ = RightToolbarItem::kIncludeGame;
      }
      res.sfx = UiSfx::kMove;
      break;
    }
    case Action::kTabNext: {
      const int cur = static_cast<int>(active_tab_);
      active_tab_ = static_cast<Game>((cur + 1) % kGameCount);
      ClampCursor(active_tab_);
      if (ImportedCount(active_tab_) == 0 && right_toolbar_focused_) {
        right_toolbar_item_ = RightToolbarItem::kIncludeGame;
      }
      res.sfx = UiSfx::kMove;
      break;
    }
    case Action::kToggleGame:
      return ToggleCurrentGameEnabled();
    case Action::kSwitchPane:
      if (picker_target_ == PickerTarget::kNone) {
        right_toolbar_focused_ = false;
        pane_ = (pane_ == Pane::kLeft) ? Pane::kRight : Pane::kLeft;
        res.sfx = UiSfx::kMove;
      }
      break;
    case Action::kUp:
      if (pane_ == Pane::kLeft) {
        left_row_ = (left_row_ + kLeftRowCount - 1) % kLeftRowCount;
        res.sfx = UiSfx::kMove;
      } else if (right_toolbar_focused_) {
        // Stay calmly at the top toolbar boundary.
      } else {
        const size_t gi = static_cast<size_t>(active_tab_);
        if (right_cursor_[gi] > 0) {
          --right_cursor_[gi];
          res.sfx = UiSfx::kMove;
        } else if (picker_target_ == PickerTarget::kNone) {
          // Stepping Up from Track 0 moves smoothly onto the All / Battle Defaults / None bar!
          right_toolbar_focused_ = true;
          right_toolbar_item_ = (ImportedCount(active_tab_) > 0) ? RightToolbarItem::kAll
                                                                 : RightToolbarItem::kIncludeGame;
          res.sfx = UiSfx::kMove;
        }
      }
      break;
    case Action::kDown:
      if (pane_ == Pane::kLeft) {
        left_row_ = (left_row_ + 1) % kLeftRowCount;
        res.sfx = UiSfx::kMove;
      } else if (right_toolbar_focused_) {
        if (ImportedCount(active_tab_) > 0) {
          right_toolbar_focused_ = false;
          res.sfx = UiSfx::kMove;
        }
      } else {
        const size_t gi = static_cast<size_t>(active_tab_);
        const int max_idx = static_cast<int>(tracks_by_game_[gi].size()) - 1;
        if (right_cursor_[gi] < max_idx) {
          ++right_cursor_[gi];
          res.sfx = UiSfx::kMove;
        }
      }
      break;
    case Action::kLeft:
    case Action::kRight: {
      const int delta = (action == Action::kLeft) ? -1 : 1;
      if (pane_ == Pane::kRight) {
        if (right_toolbar_focused_) {
          const int cur = static_cast<int>(right_toolbar_item_);
          const int max_tb = (ImportedCount(active_tab_) > 0) ? (kToolbarCount - 1) : 0;
          if (delta < 0) {
            if (cur > 0) {
              right_toolbar_item_ = static_cast<RightToolbarItem>(cur - 1);
              res.sfx = UiSfx::kMove;
            } else if (picker_target_ == PickerTarget::kNone) {
              right_toolbar_focused_ = false;
              pane_ = Pane::kLeft;
              res.sfx = UiSfx::kMove;
            }
          } else if (cur < max_tb) {
            right_toolbar_item_ = static_cast<RightToolbarItem>(cur + 1);
            res.sfx = UiSfx::kMove;
          }
          break;
        }
        if (delta < 0 && picker_target_ == PickerTarget::kNone) {
          pane_ = Pane::kLeft;
          res.sfx = UiSfx::kMove;
        } else if (delta > 0 && picker_target_ == PickerTarget::kNone &&
                   ImportedCount(active_tab_) > 0) {
          // Pressing Right from any track row jumps straight to the All / Battle Defaults / None bar!
          right_toolbar_focused_ = true;
          right_toolbar_item_ = RightToolbarItem::kAll;
          res.sfx = UiSfx::kMove;
        }
        break;
      }
      switch (static_cast<LeftRow>(left_row_)) {
        case LeftRow::kPreset:
          CyclePreset(delta, res);
          res.sfx = UiSfx::kMove;
          break;
        case LeftRow::kPlayOrder:
          config_.play_order = (config_.play_order == PlayOrder::kInOrder) ? PlayOrder::kShuffle
                                                                            : PlayOrder::kInOrder;
          res.config_changed = true;
          res.sfx = UiSfx::kMove;
          break;
        case LeftRow::kFightBgm:
          config_.versus_mode = (config_.versus_mode == VersusMode::kRetail) ? VersusMode::kPlaylist
                                                                             : VersusMode::kRetail;
          res.config_changed = true;
          res.sfx = UiSfx::kMove;
          break;
        case LeftRow::kKeepCrashClub:
          config_.keep_crash_club = !config_.keep_crash_club;
          res.config_changed = true;
          res.sfx = UiSfx::kMove;
          break;
        case LeftRow::kKeepHaloStage:
          config_.keep_halo_stage = !config_.keep_halo_stage;
          res.config_changed = true;
          res.sfx = UiSfx::kMove;
          break;
        case LeftRow::kStoryBgm:
          config_.story_time_attack_mode =
              (config_.story_time_attack_mode == StoryMode::kRetail) ? StoryMode::kPlaylist
                                                                     : StoryMode::kRetail;
          res.config_changed = true;
          res.sfx = UiSfx::kMove;
          break;
        case LeftRow::kMainMenu:
          CycleSlotMode(config_.menu_slot, delta, res);
          res.sfx = UiSfx::kMove;
          break;
        case LeftRow::kCharSelect:
          CycleSlotMode(config_.char_select_slot, delta, res);
          res.sfx = UiSfx::kMove;
          break;
        case LeftRow::kOnlineMenu:
          CycleSlotMode(config_.online_slot, delta, res);
          res.sfx = UiSfx::kMove;
          break;
        case LeftRow::kSparring:
          CycleSlotMode(config_.sparring_slot, delta, res);
          res.sfx = UiSfx::kMove;
          break;
        case LeftRow::kReset:
          if (delta > 0) {
            pane_ = Pane::kRight;
            res.sfx = UiSfx::kMove;
          }
          break;
        case LeftRow::kCount:
          break;
      }
      break;
    }
    case Action::kConfirm:
      if (pane_ == Pane::kLeft) {
        switch (static_cast<LeftRow>(left_row_)) {
          case LeftRow::kPreset:
            CyclePreset(1, res);
            res.sfx = UiSfx::kConfirm;
            break;
          case LeftRow::kPlayOrder:
            config_.play_order = (config_.play_order == PlayOrder::kInOrder) ? PlayOrder::kShuffle
                                                                              : PlayOrder::kInOrder;
            res.config_changed = true;
            res.sfx = UiSfx::kConfirm;
            break;
          case LeftRow::kFightBgm:
            config_.versus_mode = (config_.versus_mode == VersusMode::kRetail)
                                      ? VersusMode::kPlaylist
                                      : VersusMode::kRetail;
            res.config_changed = true;
            res.sfx = UiSfx::kConfirm;
            break;
          case LeftRow::kKeepCrashClub:
            config_.keep_crash_club = !config_.keep_crash_club;
            res.config_changed = true;
            res.sfx = UiSfx::kConfirm;
            break;
          case LeftRow::kKeepHaloStage:
            config_.keep_halo_stage = !config_.keep_halo_stage;
            res.config_changed = true;
            res.sfx = UiSfx::kConfirm;
            break;
          case LeftRow::kStoryBgm:
            config_.story_time_attack_mode =
                (config_.story_time_attack_mode == StoryMode::kRetail) ? StoryMode::kPlaylist
                                                                       : StoryMode::kRetail;
            res.config_changed = true;
            res.sfx = UiSfx::kConfirm;
            break;
          case LeftRow::kMainMenu:
            picker_target_ = PickerTarget::kMainMenu;
            right_toolbar_focused_ = false;
            pane_ = Pane::kRight;
            res.sfx = UiSfx::kConfirm;
            break;
          case LeftRow::kCharSelect:
            picker_target_ = PickerTarget::kCharSelect;
            right_toolbar_focused_ = false;
            pane_ = Pane::kRight;
            res.sfx = UiSfx::kConfirm;
            break;
          case LeftRow::kOnlineMenu:
            picker_target_ = PickerTarget::kOnlineMenu;
            right_toolbar_focused_ = false;
            pane_ = Pane::kRight;
            res.sfx = UiSfx::kConfirm;
            break;
          case LeftRow::kSparring:
            picker_target_ = PickerTarget::kSparring;
            right_toolbar_focused_ = false;
            pane_ = Pane::kRight;
            res.sfx = UiSfx::kConfirm;
            break;
          case LeftRow::kReset:
            if (!reset_armed_) {
              reset_armed_ = true;
            } else {
              reset_armed_ = false;
              config_ = jukebox::DefaultConfig();
              res.config_changed = true;
              res.reset_triggered = true;
            }
            res.sfx = UiSfx::kConfirm;
            break;
          case LeftRow::kCount:
            break;
        }
      } else if (right_toolbar_focused_ && picker_target_ == PickerTarget::kNone) {
        switch (right_toolbar_item_) {
          case RightToolbarItem::kIncludeGame: return ToggleCurrentGameEnabled();
          case RightToolbarItem::kAll: return ApplyBatch(Batch::kAll);
          case RightToolbarItem::kBattleDefaults: return ApplyBatch(Batch::kBattleDefaults);
          case RightToolbarItem::kNone: return ApplyBatch(Batch::kNone);
          case RightToolbarItem::kCount: break;
        }
      } else {
        if (ImportedCount(active_tab_) == 0) {
          res.sfx = UiSfx::kCancel;
          break;
        }
        const size_t gi = static_cast<size_t>(active_tab_);
        const auto& list = tracks_by_game_[gi];
        const int idx = right_cursor_[gi];
        if (idx < 0 || idx >= static_cast<int>(list.size())) break;
        const TrackInfo& track = list[static_cast<size_t>(idx)];
        if (!track.available) {
          res.sfx = UiSfx::kCancel;
          break;
        }

        if (SlotConfig* slot = ActivePickerSlot()) {
          slot->mode = SlotMode::kPinned;
          slot->track_id = track.id;
          picker_target_ = PickerTarget::kNone;
          pane_ = Pane::kLeft;
          res.config_changed = true;
          res.picker_assigned = true;
          res.sfx = UiSfx::kConfirm;
        } else {
          const bool next_on = !jukebox::IsTrackEnabled(config_, track);
          jukebox::SetTrackEnabled(config_, track, next_on);
          res.config_changed = true;
          res.sfx = UiSfx::kConfirm;
        }
      }
      break;
    case Action::kPreview: {
      if (pane_ != Pane::kRight || right_toolbar_focused_ || ImportedCount(active_tab_) == 0) {
        if (!previewing_track_id_.empty()) {
          res.toggle_preview_track_id = previewing_track_id_;
          previewing_track_id_.clear();
          res.stop_preview = true;
          res.restore_menu_bgm = true;
        }
        break;
      }
      const size_t gi = static_cast<size_t>(active_tab_);
      const auto& list = tracks_by_game_[gi];
      const int idx = right_cursor_[gi];
      if (idx < 0 || idx >= static_cast<int>(list.size())) break;
      const TrackInfo& track = list[static_cast<size_t>(idx)];
      if (!track.available) break;

      res.toggle_preview_track_id = track.id;
      if (previewing_track_id_ == track.id) {
        previewing_track_id_.clear();
        res.stop_preview = true;
        res.restore_menu_bgm = true;
      } else {
        previewing_track_id_ = track.id;
      }
      break;
    }
    case Action::kCancel:
      if (picker_target_ != PickerTarget::kNone) {
        picker_target_ = PickerTarget::kNone;
        pane_ = Pane::kLeft;
        res.picker_cancelled = true;
        res.sfx = UiSfx::kCancel;
      } else {
        // Return cleanly to the Tekken 8 Carousel view (keeping edits live).
        right_toolbar_focused_ = false;
        view_ = View::kCarousel;
        popup_open_ = false;
        SyncCarouselToActivePreset();
        res.sfx = UiSfx::kCancel;
      }
      break;
  }
  return res;
}

StepResult UiState::ApplyBatch(Batch batch) {
  StepResult res;
  if (closed_) return res;
  if (ImportedCount(active_tab_) == 0) {
    res.sfx = UiSfx::kCancel;
    return res;
  }
  reset_armed_ = false;

  const size_t gi = static_cast<size_t>(active_tab_);
  const auto& tracks = tracks_by_game_[gi];
  if (tracks.empty()) return res;

  std::unordered_set<std::string> game_ids;
  game_ids.reserve(tracks.size());
  for (const auto& t : tracks) game_ids.insert(t.id);

  if (const int pi = jukebox::CustomPlaylistIndex(config_.preset); pi >= 0) {
    auto& list = config_.custom_playlists[static_cast<size_t>(pi)].tracks;
    SortAndDedupe(list);
    std::vector<std::string> next_tracks;
    next_tracks.reserve(list.size() + tracks.size());
    for (const auto& id : list) {
      if (!game_ids.contains(id)) next_tracks.push_back(id);
    }
    switch (batch) {
      case Batch::kAll:
        for (const auto& t : tracks) {
          if (t.available) next_tracks.push_back(t.id);
        }
        break;
      case Batch::kBattleDefaults:
        for (const auto& t : tracks) {
          if (t.available && t.default_in_pool) next_tracks.push_back(t.id);
        }
        break;
      case Batch::kNone:
        break;
    }
    SortAndDedupe(next_tracks);
    if (next_tracks != list) {
      list = std::move(next_tracks);
      res.config_changed = true;
    }
    res.batch_applied = batch;
    res.sfx = UiSfx::kConfirm;
    return res;
  }

  bool pool_changed = false;
  if ((batch == Batch::kAll || batch == Batch::kBattleDefaults) && !config_.enabled_games[gi]) {
    jukebox::SetGameEnabled(config_, active_tab_, true);
    pool_changed = true;
  }

  std::vector<std::string> next_disabled;
  for (const auto& id : config_.disabled_tracks) {
    if (!game_ids.contains(id)) next_disabled.push_back(id);
  }
  std::vector<std::string> next_override;
  for (const auto& id : config_.enabled_tracks_override) {
    if (!game_ids.contains(id)) next_override.push_back(id);
  }

  switch (batch) {
    case Batch::kAll:
      for (const auto& t : tracks) {
        if (!t.default_in_pool) next_override.push_back(t.id);
      }
      break;
    case Batch::kBattleDefaults:
      break;
    case Batch::kNone:
      for (const auto& t : tracks) {
        if (t.default_in_pool) next_disabled.push_back(t.id);
      }
      break;
  }

  SortAndDedupe(next_disabled);
  SortAndDedupe(next_override);
  SortAndDedupe(config_.disabled_tracks);
  SortAndDedupe(config_.enabled_tracks_override);

  if (pool_changed || next_disabled != config_.disabled_tracks ||
      next_override != config_.enabled_tracks_override) {
    config_.disabled_tracks = std::move(next_disabled);
    config_.enabled_tracks_override = std::move(next_override);
    config_.preset = Preset::kCustom;
    res.config_changed = true;
  }
  res.batch_applied = batch;
  res.sfx = UiSfx::kConfirm;
  return res;
}

StepResult UiState::ClickCarouselCard(int card_index) {
  if (card_index < 0 || card_index >= kCardCount) return {};
  view_ = View::kCarousel;
  if (carousel_index_ != card_index) {
    carousel_index_ = card_index;
    popup_open_ = false;
    StepResult res;
    res.sfx = UiSfx::kMove;
    return res;
  }
  return OpenCardPopup(focused_card());
}

StepResult UiState::ClickPopupOption(int option_index) {
  if (!popup_open_) return {};
  const auto opts = PopupOptionsFor(focused_card());
  if (option_index < 0 || option_index >= static_cast<int>(opts.size())) return {};
  popup_cursor_ = option_index;
  return ExecutePopupOption(opts[static_cast<size_t>(option_index)]);
}

void UiState::ClosePopup() {
  popup_open_ = false;
}

void UiState::OpenEditorFromCarousel() {
  popup_open_ = false;
  view_ = View::kEditor;
  pane_ = Pane::kLeft;
  right_toolbar_focused_ = false;
  picker_target_ = PickerTarget::kNone;
  if (const auto g = CardGame(focused_card())) {
    active_tab_ = *g;
    ClampCursor(active_tab_);
  }
}

StepResult UiState::ClickLeftRow(int row, int cycle_dir) {
  if (row < 0 || row >= kLeftRowCount) return {};
  view_ = View::kEditor;
  popup_open_ = false;
  right_toolbar_focused_ = false;
  if (picker_target_ != PickerTarget::kNone) {
    picker_target_ = PickerTarget::kNone;
  }
  SetLeftRow(row);
  pane_ = Pane::kLeft;
  if (cycle_dir < 0) return HandleAction(Action::kLeft);
  if (cycle_dir > 0) return HandleAction(Action::kRight);
  return HandleAction(Action::kConfirm);
}

StepResult UiState::ClickRightToolbar(RightToolbarItem item) {
  if (item >= RightToolbarItem::kCount || picker_target_ != PickerTarget::kNone) return {};
  view_ = View::kEditor;
  pane_ = Pane::kRight;
  right_toolbar_focused_ = true;
  right_toolbar_item_ = item;
  return HandleAction(Action::kConfirm);
}

StepResult UiState::ClickRightTrack(int index, bool right_click_preview) {
  const auto& list = tracks_by_game_[static_cast<size_t>(active_tab_)];
  if (index < 0 || index >= static_cast<int>(list.size())) return {};
  reset_armed_ = false;
  view_ = View::kEditor;
  pane_ = Pane::kRight;
  right_toolbar_focused_ = false;
  right_cursor_[static_cast<size_t>(active_tab_)] = index;
  return HandleAction(right_click_preview ? Action::kPreview : Action::kConfirm);
}

StepResult UiState::ToggleCurrentGameEnabled() {
  StepResult res;
  if (closed_) return res;
  reset_armed_ = false;
  if (IsEditingCustomPlaylist()) {
    if (ImportedCount(active_tab_) == 0) {
      res.sfx = UiSfx::kCancel;
      return res;
    }
    return ApplyBatch(ActiveCount(active_tab_) > 0 ? Batch::kNone : Batch::kBattleDefaults);
  }
  const size_t gi = static_cast<size_t>(active_tab_);
  const bool next_on = !config_.enabled_games[gi];
  jukebox::SetGameEnabled(config_, active_tab_, next_on);
  res.config_changed = true;
  res.sfx = UiSfx::kConfirm;
  return res;
}

void UiState::SelectTab(Game game) {
  if (game >= Game::kCount) return;
  reset_armed_ = false;
  active_tab_ = game;
  ClampCursor(game);
  if (ImportedCount(game) == 0 && right_toolbar_focused_) {
    right_toolbar_item_ = RightToolbarItem::kIncludeGame;
  }
}

void UiState::SetPane(Pane pane) {
  if (picker_target_ != PickerTarget::kNone && pane == Pane::kLeft) return;
  reset_armed_ = false;
  pane_ = pane;
  if (pane == Pane::kLeft) right_toolbar_focused_ = false;
}

void UiState::SetLeftRow(int row) {
  if (row < 0 || row >= kLeftRowCount) return;
  if (left_row_ != row) reset_armed_ = false;
  left_row_ = row;
}

void UiState::SetRightCursor(int index) {
  const size_t gi = static_cast<size_t>(active_tab_);
  if (tracks_by_game_[gi].empty()) {
    right_cursor_[gi] = 0;
    return;
  }
  const int next = std::clamp(index, 0, static_cast<int>(tracks_by_game_[gi].size()) - 1);
  if (right_cursor_[gi] != next) reset_armed_ = false;
  right_cursor_[gi] = next;
}

void UiState::SetRightToolbarFocused(bool focused, RightToolbarItem item) {
  if (picker_target_ != PickerTarget::kNone && focused) return;
  right_toolbar_focused_ = focused;
  if (item < RightToolbarItem::kCount) right_toolbar_item_ = item;
}

void UiState::SyncPreviewTrack(std::string_view track_id) {
  previewing_track_id_ = std::string(track_id);
}

int UiState::right_cursor(Game game) const noexcept {
  const size_t gi = static_cast<size_t>(game);
  return (gi < right_cursor_.size()) ? right_cursor_[gi] : 0;
}

std::span<const TrackInfo> UiState::TracksFor(Game game) const noexcept {
  const size_t gi = static_cast<size_t>(game);
  if (gi >= tracks_by_game_.size()) return {};
  return tracks_by_game_[gi];
}

size_t UiState::ImportedCount(Game game) const noexcept {
  size_t count = 0;
  for (const auto& t : TracksFor(game)) {
    if (t.available) ++count;
  }
  return count;
}

size_t UiState::ActiveCount(Game game) const noexcept {
  size_t count = 0;
  for (const auto& t : TracksFor(game)) {
    if (t.available && jukebox::IsTrackEnabled(config_, t)) ++count;
  }
  return count;
}

std::string UiState::FindTrackTitle(std::string_view track_id) const {
  if (track_id.empty()) return {};
  for (const auto& bucket : tracks_by_game_) {
    for (const auto& t : bucket) {
      if (t.id == track_id) return t.title;
    }
  }
  return std::string(track_id);
}

}  // namespace doa4::jukebox_ui
