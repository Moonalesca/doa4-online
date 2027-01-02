#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "../../src/doa4_jukebox_catalog.h"
#include "../../src/doa4_jukebox_config.h"
#include "../../src/doa4_jukebox_ui_state.h"

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

#define CHECK(x) Check((x), #x, __LINE__)

using namespace doa4::jukebox;
using namespace doa4::jukebox_ui;

TrackInfo MakeTrack(Game game, const char* id, const char* title, bool default_in_pool,
                    bool available, const char* category = "Battle") {
  TrackInfo t;
  t.id = id;
  t.title = title;
  t.subtitle = "Test Artist";
  t.category = category;
  t.game = game;
  t.format = (game == Game::kDoa4) ? AudioFormat::kDoa4Xwb : AudioFormat::kAdx;
  t.default_in_pool = default_in_pool;
  t.available = available;
  return t;
}

std::vector<TrackInfo> SampleTracks(bool include_doa2u = true, bool include_doa3 = true,
                                    bool include_doax2 = false) {
  std::vector<TrackInfo> tracks;
  tracks.push_back(MakeTrack(Game::kDoa4, "doa4:bgm_kas", "Blazed Up Melpomene", true, true));
  tracks.push_back(MakeTrack(Game::kDoa4, "doa4:bgm_aya", "Tehu Tehu", true, true));
  tracks.push_back(
      MakeTrack(Game::kDoa4, "doa4:bgm_select", "Select Theme", false, true, "Menu"));
  tracks.push_back(
      MakeTrack(Game::kDoa2u, "doa2u:bgm_ks", "DOA2U Kasumi", true, include_doa2u));
  tracks.push_back(
      MakeTrack(Game::kDoa2u, "doa2u:bgm_sel", "DOA2U Select", false, include_doa2u, "Menu"));
  tracks.push_back(
      MakeTrack(Game::kDoa3, "doa3:bgm_ryu", "DOA3 Ryu", true, include_doa3));
  tracks.push_back(
      MakeTrack(Game::kDoaX2, "doax2:song_01", "DOAX2 Song", true, include_doax2));
  return tracks;
}

void TestTekken8CarouselAndPopupFlow() {
  UiState st;
  st.Init(DefaultConfig(), SampleTracks(true, true, false));

  // Opens on the Tekken 8-inspired Carousel with DOA4 highlighted and active.
  CHECK(st.view() == View::kCarousel);
  CHECK(st.focused_card() == CarouselCard::kDoa4);
  CHECK(st.IsCardActive(CarouselCard::kDoa4));
  CHECK(!st.popup_open());

  // Scroll right to DOA2U -> Confirm opens popup (Preset In Order / Shuffle / Customize).
  st.HandleAction(Action::kRight);
  CHECK(st.focused_card() == CarouselCard::kDoa2u);
  st.HandleAction(Action::kConfirm);
  CHECK(st.popup_open());
  const auto d2_opts = st.PopupOptionsFor(CarouselCard::kDoa2u);
  CHECK(d2_opts.size() == 3u);
  CHECK(d2_opts[0] == PopupOption::kPresetInOrder);
  CHECK(d2_opts[1] == PopupOption::kShuffle);
  CHECK(d2_opts[2] == PopupOption::kCustomize);

  // Choose Shuffle -> applies DOA2U Shuffle and stamps active checkmark on DOA2U card.
  st.HandleAction(Action::kDown);
  const StepResult r_shuf = st.HandleAction(Action::kConfirm);
  CHECK(r_shuf.carousel_applied);
  CHECK(r_shuf.config_changed);
  CHECK(!st.popup_open());
  CHECK(st.config().preset == Preset::kDoa2u);
  CHECK(st.config().play_order == PlayOrder::kShuffle);
  CHECK(st.IsCardActive(CarouselCard::kDoa2u));
  CHECK(!st.IsCardActive(CarouselCard::kDoa4));

  // Unimported DOAX2 reports unavailable_game cleanly without opening popup.
  st.HandleAction(Action::kRight);  // DOA3
  st.HandleAction(Action::kRight);  // DOAX2
  CHECK(st.focused_card() == CarouselCard::kDoaX2);
  const StepResult r_unimp = st.HandleAction(Action::kConfirm);
  CHECK(r_unimp.unavailable_game == Game::kDoaX2);
  CHECK(!st.popup_open());

  // All Games card -> Preset (In Order) activates all 4 games.
  st.HandleAction(Action::kRight);
  CHECK(st.focused_card() == CarouselCard::kAllGames);
  st.HandleAction(Action::kConfirm);
  CHECK(st.popup_open());
  const StepResult r_all = st.HandleAction(Action::kConfirm);
  CHECK(r_all.carousel_applied);
  CHECK(st.config().preset == Preset::kAllGames);
  CHECK(st.config().play_order == PlayOrder::kInOrder);
  CHECK(st.IsCardActive(CarouselCard::kAllGames));

  // My Playlist 1 starts empty -> Confirm opens popup with Edit Playlist first -> opens 2-pane editor!
  st.HandleAction(Action::kRight);
  CHECK(st.focused_card() == CarouselCard::kPlaylist1);
  CHECK(st.CustomPlaylistTrackCount(0) == 0u);
  st.HandleAction(Action::kConfirm);
  CHECK(st.popup_open());
  const auto empty_opts = st.PopupOptionsFor(CarouselCard::kPlaylist1);
  CHECK(empty_opts.size() == 1u && empty_opts[0] == PopupOption::kEditPlaylist);
  st.HandleAction(Action::kConfirm);
  CHECK(!st.popup_open());
  CHECK(st.view() == View::kEditor);
  CHECK(st.pane() == Pane::kRight);
  CHECK(st.config().preset == Preset::kPlaylist1);
  CHECK(st.IsEditingCustomPlaylist());

  // Add 1 track from DOA4 and 1 track from DOA2U into My Playlist 1.
  CHECK(st.ActiveCount(Game::kDoa4) == 0u);
  const StepResult r_t1 = st.HandleAction(Action::kConfirm);
  CHECK(r_t1.config_changed);
  CHECK(st.ActiveCount(Game::kDoa4) == 1u);
  CHECK(st.config().preset == Preset::kPlaylist1);
  st.HandleAction(Action::kTabNext);
  CHECK(st.active_tab() == Game::kDoa2u);
  st.HandleAction(Action::kConfirm);
  CHECK(st.ActiveCount(Game::kDoa2u) == 1u);
  CHECK(st.CustomPlaylistTrackCount(0) == 2u);

  // Back from Editor returns to Carousel (WITHOUT closing Jukebox) with My Playlist 1 focused & active.
  const StepResult r_back = st.HandleAction(Action::kCancel);
  CHECK(!r_back.close);
  CHECK(st.view() == View::kCarousel);
  CHECK(st.focused_card() == CarouselCard::kPlaylist1);
  CHECK(st.IsCardActive(CarouselCard::kPlaylist1));

  // Now My Playlist 1 popup offers In Order / Shuffle / Edit / Clear!
  const auto filled_opts = st.PopupOptionsFor(CarouselCard::kPlaylist1);
  CHECK(filled_opts.size() == 4u);
  st.HandleAction(Action::kConfirm);
  const StepResult r_clr = st.ClickPopupOption(3);  // Clear Playlist
  CHECK(r_clr.playlist_cleared);
  CHECK(st.CustomPlaylistTrackCount(0) == 0u);

  // Cancel on Carousel saves & closes with release guard.
  const StepResult r_close = st.HandleAction(Action::kCancel);
  CHECK(r_close.close);
  CHECK(r_close.save_config);
  CHECK(r_close.arm_release_guard);
  CHECK(st.is_closed());
}

void TestClassicEditorControllerBulkToolbar() {
  UiState st;
  st.Init(DefaultConfig(), SampleTracks());
  st.OpenEditorFromCarousel();
  CHECK(st.view() == View::kEditor);
  CHECK(st.pane() == Pane::kLeft);

  // Switch to Right Pane track list.
  st.HandleAction(Action::kSwitchPane);
  CHECK(st.pane() == Pane::kRight);
  CHECK(!st.right_toolbar_focused());
  CHECK(st.ActiveCount(Game::kDoa4) == 2u);

  // Pressing Up from Track 0 moves controller focus onto the All / Battle Defaults / None toolbar!
  st.HandleAction(Action::kUp);
  CHECK(st.right_toolbar_focused());
  CHECK(st.right_toolbar_item() == RightToolbarItem::kAll);

  // Confirm applies All (3 tracks including Menu).
  const StepResult r_all = st.HandleAction(Action::kConfirm);
  CHECK(r_all.config_changed);
  CHECK(r_all.batch_applied == Batch::kAll);
  CHECK(st.ActiveCount(Game::kDoa4) == 3u);

  // Right -> Battle Defaults -> Confirm restores 2 battle tracks.
  st.HandleAction(Action::kRight);
  CHECK(st.right_toolbar_item() == RightToolbarItem::kBattleDefaults);
  st.HandleAction(Action::kConfirm);
  CHECK(st.ActiveCount(Game::kDoa4) == 2u);

  // Right -> None -> Confirm clears all tracks.
  st.HandleAction(Action::kRight);
  CHECK(st.right_toolbar_item() == RightToolbarItem::kNone);
  st.HandleAction(Action::kConfirm);
  CHECK(st.ActiveCount(Game::kDoa4) == 0u);

  // Down returns to track list; Right from deep track row also jumps straight to toolbar!
  st.HandleAction(Action::kDown);
  CHECK(!st.right_toolbar_focused());
  st.HandleAction(Action::kDown);
  st.HandleAction(Action::kDown);
  CHECK(st.right_cursor() == 2);
  st.HandleAction(Action::kRight);
  CHECK(st.right_toolbar_focused());
  CHECK(st.right_toolbar_item() == RightToolbarItem::kAll);

  // Left from All -> Include in Pool -> Left returns smoothly to Left Pane.
  st.HandleAction(Action::kLeft);
  CHECK(st.right_toolbar_item() == RightToolbarItem::kIncludeGame);
  st.HandleAction(Action::kLeft);
  CHECK(st.pane() == Pane::kLeft);
  CHECK(!st.right_toolbar_focused());
}

void TestSeparateMainMenuAndCharSelectPickers() {
  UiState st;
  st.Init(DefaultConfig(), SampleTracks());
  st.OpenEditorFromCarousel();

  // Main Menu picker assigns DOA4 track 1.
  st.SetLeftRow(static_cast<int>(LeftRow::kMainMenu));
  st.HandleAction(Action::kConfirm);
  CHECK(st.picker_target() == PickerTarget::kMainMenu);
  CHECK(st.pane() == Pane::kRight);
  st.HandleAction(Action::kDown);
  const StepResult r_main = st.HandleAction(Action::kConfirm);
  CHECK(r_main.picker_assigned);
  CHECK(st.config().menu_slot.mode == SlotMode::kPinned);
  CHECK(st.config().menu_slot.track_id == "doa4:bgm_aya");

  // Character Select picker assigns DOA2U track 0 independently of Main Menu!
  st.SetLeftRow(static_cast<int>(LeftRow::kCharSelect));
  CHECK(st.config().char_select_slot.mode == SlotMode::kDefault);
  st.HandleAction(Action::kConfirm);
  CHECK(st.picker_target() == PickerTarget::kCharSelect);
  st.HandleAction(Action::kTabNext);
  CHECK(st.active_tab() == Game::kDoa2u);
  const StepResult r_cs = st.HandleAction(Action::kConfirm);
  CHECK(r_cs.picker_assigned);
  CHECK(st.config().char_select_slot.mode == SlotMode::kPinned);
  CHECK(st.config().char_select_slot.track_id == "doa2u:bgm_ks");
  CHECK(st.config().menu_slot.track_id == "doa4:bgm_aya");

  // DOA Online picker assigns DOA3 track 0 independently.
  st.SetLeftRow(static_cast<int>(LeftRow::kOnlineMenu));
  st.HandleAction(Action::kConfirm);
  CHECK(st.picker_target() == PickerTarget::kOnlineMenu);
  st.SelectTab(Game::kDoa3);
  const StepResult r_on = st.HandleAction(Action::kConfirm);
  CHECK(r_on.picker_assigned);
  CHECK(st.config().online_slot.mode == SlotMode::kPinned);
  CHECK(st.config().online_slot.track_id == "doa3:bgm_ryu");

  // Sparring picker cancel returns cleanly to Left Pane without closing Editor.
  st.SetLeftRow(static_cast<int>(LeftRow::kSparring));
  st.HandleAction(Action::kConfirm);
  CHECK(st.picker_target() == PickerTarget::kSparring);
  const StepResult r_cancel = st.HandleAction(Action::kCancel);
  CHECK(r_cancel.picker_cancelled);
  CHECK(st.view() == View::kEditor);
  CHECK(st.pane() == Pane::kLeft);
  CHECK(st.config().sparring_slot.mode == SlotMode::kDefault);

  // Two-press Reset restores all slots & custom playlists cleanly.
  st.SetLeftRow(static_cast<int>(LeftRow::kReset));
  st.HandleAction(Action::kConfirm);
  CHECK(st.reset_armed());
  const StepResult r_rst = st.HandleAction(Action::kConfirm);
  CHECK(r_rst.reset_triggered);
  CHECK(st.config().menu_slot.mode == SlotMode::kDefault);
  CHECK(st.config().char_select_slot.mode == SlotMode::kDefault);
  CHECK(st.config().online_slot.mode == SlotMode::kDefault);
}

void TestPreviewAndMenuConfigChangedOnClose() {
  UiState st;
  st.Init(DefaultConfig(), SampleTracks());
  st.OpenEditorFromCarousel();
  st.SetLeftRow(static_cast<int>(LeftRow::kMainMenu));
  st.HandleAction(Action::kRight);  // Default -> Playlist

  // Preview start & toggle stop.
  st.SetPane(Pane::kRight);
  const StepResult r_p1 = st.HandleAction(Action::kPreview);
  CHECK(r_p1.toggle_preview_track_id.has_value());
  CHECK(*r_p1.toggle_preview_track_id == "doa4:bgm_kas");
  const StepResult r_p2 = st.HandleAction(Action::kPreview);
  CHECK(r_p2.stop_preview && r_p2.restore_menu_bgm);

  // Back to Carousel, then Cancel closes with menu_config_changed == true.
  const StepResult r_to_car = st.HandleAction(Action::kCancel);
  CHECK(r_to_car.sfx == UiSfx::kCancel);
  CHECK(st.view() == View::kCarousel);
  const StepResult r_close = st.HandleAction(Action::kCancel);
  CHECK(r_close.close && r_close.save_config && r_close.menu_config_changed);
  CHECK(r_close.sfx == UiSfx::kCancel);
}

void TestMenuSfxTransitions() {
  UiState st;
  st.Init(DefaultConfig(), SampleTracks(true, true, false));

  // Carousel move, popup open, popup move, popup cancel, unavailable game reject.
  CHECK(st.HandleAction(Action::kRight).sfx == UiSfx::kMove);
  CHECK(st.HandleAction(Action::kUp).sfx == UiSfx::kNone);
  CHECK(st.HandleAction(Action::kConfirm).sfx == UiSfx::kConfirm);
  CHECK(st.HandleAction(Action::kDown).sfx == UiSfx::kMove);
  CHECK(st.HandleAction(Action::kCancel).sfx == UiSfx::kCancel);
  CHECK(st.ClickCarouselCard(static_cast<int>(CarouselCard::kDoaX2)).sfx == UiSfx::kMove);
  CHECK(st.HandleAction(Action::kConfirm).sfx == UiSfx::kCancel);  // not imported

  // Open Editor from DOAX2 card -> Confirm; active_tab_ starts on DOAX2 (0 tracks).
  CHECK(st.HandleAction(Action::kSwitchPane).sfx == UiSfx::kConfirm);
  CHECK(st.active_tab() == Game::kDoaX2);
  CHECK(st.HandleAction(Action::kDown).sfx == UiSfx::kMove);
  CHECK(st.HandleAction(Action::kRight).sfx == UiSfx::kMove);  // cycle Play Order
  CHECK(st.HandleAction(Action::kConfirm).sfx == UiSfx::kConfirm);
  CHECK(st.HandleAction(Action::kSwitchPane).sfx == UiSfx::kMove);
  // Switch tab DOAX2 -> DOA4 -> DOA2U -> DOA4 (3 imported tracks).
  CHECK(st.HandleAction(Action::kTabNext).sfx == UiSfx::kMove);
  CHECK(st.active_tab() == Game::kDoa4);
  CHECK(st.HandleAction(Action::kTabNext).sfx == UiSfx::kMove);
  CHECK(st.active_tab() == Game::kDoa2u);
  CHECK(st.HandleAction(Action::kTabPrev).sfx == UiSfx::kMove);
  CHECK(st.active_tab() == Game::kDoa4);
  // Step up onto toolbar -> kMove, then Up again at top boundary -> kNone!
  CHECK(st.HandleAction(Action::kUp).sfx == UiSfx::kMove);
  CHECK(st.HandleAction(Action::kUp).sfx == UiSfx::kNone);
  CHECK(st.HandleAction(Action::kConfirm).sfx == UiSfx::kConfirm);  // Batch All
  CHECK(st.HandleAction(Action::kDown).sfx == UiSfx::kMove);        // back into DOA4 tracks
  // Preview toggle remains silent so SFX doesn't step on track intro.
  CHECK(st.HandleAction(Action::kPreview).sfx == UiSfx::kNone);
  CHECK(st.HandleAction(Action::kPreview).sfx == UiSfx::kNone);
  // Track checkbox toggle plays Confirm.
  CHECK(st.HandleAction(Action::kConfirm).sfx == UiSfx::kConfirm);
  // Back to Carousel & close both play Cancel.
  CHECK(st.HandleAction(Action::kCancel).sfx == UiSfx::kCancel);
  CHECK(st.HandleAction(Action::kCancel).sfx == UiSfx::kCancel);
}

}  // namespace

int main() {
  TestTekken8CarouselAndPopupFlow();
  TestClassicEditorControllerBulkToolbar();
  TestSeparateMainMenuAndCharSelectPickers();
  TestPreviewAndMenuConfigChangedOnClose();
  TestMenuSfxTransitions();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
