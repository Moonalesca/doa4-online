// Fullscreen, Tekken 8-inspired, retail-DOA4-styled Jukebox dialog.
// Opened from DOA4's retail Settings menu row 6 ("JUKEBOX") via DeadOrAlive4App::OpenJukebox().
#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>

#include <rex/netplay/hid_control.h>

#include "doa4_jukebox_ui_state.h"
#include "doa4_pad_menu.h"
#include "doa4_sdk.h"

struct ImFontAtlas;

namespace doa4::jukebox {
class Runtime;
}  // namespace doa4::jukebox

namespace doa4::jukebox_ui {

// Registers both the native-720p Settings row 6 ("JUKEBOX") font (matching retail spOption.xpr
// WARNING / EXIT texel softness and geometry 1:1) and the Jukebox UI typography fonts.
void AddSettingsLabelFont(ImFontAtlas* atlas);

class SettingsLabelOverlayDialog : public doa4::ui::ImGuiDialog {
 public:
  explicit SettingsLabelOverlayDialog(rex::ui::IUISystem* ui);
  ~SettingsLabelOverlayDialog() override = default;

  bool WantsExclusiveInput() const override { return false; }
  bool NeedsContinuousPaint() const override { return false; }

 protected:
  void OnDraw(ImGuiIO& io) override;
};

struct PadPress {
  int slot = -1;
  uint16_t buttons = 0;
};

struct JukeboxHost {
  jukebox::Runtime* runtime = nullptr;
  std::function<rex::netplay::IHidTitleControl*()> hid;
  std::function<void(std::function<void()> fn)> defer;
  std::function<bool()> is_paused;
  std::function<void(bool arm_release_guard, std::optional<PadPress> pad_press)> close;
};

class JukeboxDialog : public doa4::ui::ImGuiDialog {
 public:
  JukeboxDialog(rex::ui::IUISystem* ui, JukeboxHost host);
  ~JukeboxDialog();

  bool WantsExclusiveInput() const override { return true; }
  bool NeedsContinuousPaint() const override { return true; }

  // Returns the driving pad's slot and held buttons if a closing button (B or A) is held now,
  // allowing DeadOrAlive4App::CloseJukebox to hold that slot neutral until released.
  std::optional<PadPress> PadPressNow() const;

 protected:
  void OnDraw(ImGuiIO& io) override;

 private:
  struct ArtTextureCache;

  void DrivePad(double now_sec);
  void HandleKeyboard(double now_sec);
  void ApplyStepResult(const StepResult& res);
  void EnsureScrollVisible(int idx, float list_h, float row_h);
  void RefreshFromRuntimeIfNeeded();

  JukeboxHost host_;
  UiState state_;
  pad_menu::NavFeed nav_feed_;
  std::unique_ptr<ArtTextureCache> art_cache_;

  std::optional<int> drive_slot_;
  std::array<pad_menu::PadSample, 4> claim_last_{};
  std::array<uint8_t, 4> claim_last_lt_{};
  std::array<uint8_t, 4> claim_last_rt_{};
  std::array<bool, 4> claim_seen_{};
  uint16_t drive_last_buttons_ = 0;
  uint8_t drive_last_lt_ = 0;
  uint8_t drive_last_rt_ = 0;
  bool drive_has_last_ = false;
  bool nav_up_held_ = false;
  bool nav_down_held_ = false;
  bool nav_left_held_ = false;
  bool nav_right_held_ = false;
  double repeat_next_sec_ = 0.0;
  int repeat_dir_ = 0;  // 0=none, 1=up, 2=down, 3=left, 4=right

  std::array<float, 4> scroll_y_{};
  std::array<float, 4> scroll_target_y_{};
  std::array<int, 4> last_focused_track_{};
  float carousel_visual_pos_ = 0.0f;
  bool carousel_pos_init_ = false;
  double open_sec_ = -1.0;
  bool close_posted_ = false;
  bool was_paused_ = false;
  uint64_t frame_counter_ = 0;
  bool have_now_playing_ = false;
  std::string now_playing_id_;
  std::string now_playing_title_;
  jukebox::Game now_playing_game_ = jukebox::Game::kDoa4;
  bool now_playing_is_preview_ = false;
  double now_playing_pos_sec_ = 0.0;
  double now_playing_dur_sec_ = 0.0;
  double last_catalog_poll_sec_ = -10.0;
  std::string status_flash_;
  double status_flash_until_ = -1.0;
  int marquee_focus_key_ = -1;
  double marquee_focus_since_ = 0.0;
  int marquee_hover_key_ = -1;
  double marquee_hover_since_ = 0.0;
};

}  // namespace doa4::jukebox_ui
