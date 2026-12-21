// DOA4-authentic ImGui chat overlay (passive smoked-glass log + typing input bar) and
// separate exclusive-input guard dialog attached only while typing.
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "doa4_online_chat.h"
#include "doa4_sdk.h"

struct ImFontAtlas;
struct ImGuiInputTextCallbackData;

namespace doa4 {

// Loads a crisp sans-serif TTF font (with Japanese glyph merge) into the ImGui atlas at startup.
void AddChatFont(ImFontAtlas* atlas);

// Lightweight exclusive-input guard attached ONLY while chat typing is active so the SDK's
// ImGuiHost::NotifyDialogsChanged() acquires/releases controller & keyboard blocking immediately.
class ChatInputGuardDialog : public doa4::ui::ImGuiDialog {
 public:
  explicit ChatInputGuardDialog(rex::ui::IUISystem* ui) : doa4::ui::ImGuiDialog(ui) {}
  bool WantsExclusiveInput() const override { return true; }

 protected:
  void OnDraw(ImGuiIO&) override {}
};

struct ChatOverlayState {
  bool eligible = false;
  bool visible = false;
  bool toast_only = false;
  bool pinned_open = false;
  bool top_left = false;
  float alpha = 0.0f;
  bool typing = false;
  bool allow_arrow_scroll = true;
  online_chat::ChatPosition position = online_chat::ChatPosition::kLeft;
  std::string open_key_label;
  std::string close_key_name;
  std::string close_key_label;
  uint64_t message_seq = 0;
  std::vector<online_chat::ChatMessage> messages;
  std::vector<online_chat::RgbColor> sender_colors;
};

class ChatOverlayDialog : public doa4::ui::ImGuiDialog {
 public:
  ChatOverlayDialog(rex::ui::IUISystem* ui, std::function<ChatOverlayState()> poll,
                    std::function<void(std::string)> on_submit, std::function<void()> on_close,
                    std::function<bool(uint32_t)> on_filter_opening_char = {},
                    std::function<void()> on_scroll_activity = {});

  bool WantsExclusiveInput() const override { return false; }

  void BeginTyping();
  void EndTyping();

 protected:
  void OnDraw(ImGuiIO& io) override;

 private:
  static int InputTextCallback(ImGuiInputTextCallbackData* data);

  std::function<ChatOverlayState()> poll_;
  std::function<void(std::string)> on_submit_;
  std::function<void()> on_close_;
  std::function<bool(uint32_t)> on_filter_opening_char_;
  std::function<void()> on_scroll_activity_;

  char draft_[512] = {};
  bool focus_next_frame_ = false;
  bool just_opened_ = false;
  bool was_typing_ = false;
  bool was_visible_ = false;
  uint64_t last_scrolled_seq_ = 0;
};

}  // namespace doa4
