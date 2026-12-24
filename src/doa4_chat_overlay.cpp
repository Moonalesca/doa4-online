// DOA4-authentic ImGui chat overlay implementation. See doa4_chat_overlay.h.

#include "doa4_chat_overlay.h"

#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

#include <rex/logging/log_category.h>

#include "doa4_hitboxes.h"

namespace doa4 {

namespace {

ImFont* g_chat_font = nullptr;  // Set once at startup via AddChatFont.
constexpr float kChatFontBakedPx = 26.0f;

bool CachedPresentLetterbox() {
  static std::atomic<bool> value{true};
  static std::once_flag init;
  std::call_once(init, [] {
    value.store(rex::cvar::Query<bool>("present_letterbox"), std::memory_order_relaxed);
    rex::cvar::RegisterChangeCallback("present_letterbox", [](std::string_view, std::string_view v) {
      value.store(v == "true" || v == "1" || v == "yes", std::memory_order_relaxed);
    });
  });
  return value.load(std::memory_order_relaxed);
}

ImU32 ColA(uint8_t r, uint8_t g, uint8_t b, float a) {
  const int ai = std::clamp(int(std::lround(a * 255.0f)), 0, 255);
  return IM_COL32(r, g, b, ai);
}

// Draws a crisp 1px shadowed text run directly onto `dl`.
void DrawShadowText(ImDrawList* dl, ImFont* font, float font_size, ImVec2 pos, ImU32 col, float alpha,
                    std::string_view text) {
  if (text.empty()) return;
  const char* begin = text.data();
  const char* end = text.data() + text.size();
  const float off = std::max(1.0f, std::round(font_size * 0.06f));
  dl->AddText(font, font_size, ImVec2(pos.x + off, pos.y + off), ColA(0, 0, 0, 0.88f * alpha), begin, end);
  dl->AddText(font, font_size, pos, col, begin, end);
}

// Advances past one UTF-8 character starting at `pos` inside `s`.
size_t NextUtf8CharEnd(std::string_view s, size_t pos) {
  if (pos >= s.size()) return pos;
  const uint8_t b0 = static_cast<uint8_t>(s[pos]);
  size_t len = 1;
  if ((b0 & 0xE0u) == 0xC0u) {
    len = 2;
  } else if ((b0 & 0xF0u) == 0xE0u) {
    len = 3;
  } else if ((b0 & 0xF8u) == 0xF0u) {
    len = 4;
  }
  return std::min(s.size(), pos + len);
}

struct WrappedMessage {
  std::string sender_prefix;  // "Name: "
  float sender_w = 0.0f;
  std::vector<std::string_view> lines;  // line[0] starts after sender_prefix; lines[1..] start at x0
};

WrappedMessage WrapChatMessage(ImFont* font, float font_size, float max_w, const online_chat::ChatMessage& msg) {
  WrappedMessage out;
  if (!msg.sender.empty()) {
    out.sender_prefix = msg.sender + ": ";
    out.sender_w = font->CalcTextSizeA(font_size, FLT_MAX, 0.0f, out.sender_prefix.c_str(),
                                       out.sender_prefix.c_str() + out.sender_prefix.size())
                       .x;
  }
  const std::string_view text = msg.text;
  if (text.empty()) {
    out.lines.push_back({});
    return out;
  }

  size_t pos = 0;
  bool first_line = true;
  while (pos < text.size()) {
    const float avail = first_line ? std::max(font_size * 3.0f, max_w - out.sender_w) : std::max(font_size * 3.0f, max_w);
    size_t line_start = pos;
    if (!first_line) {
      while (line_start < text.size() && text[line_start] == ' ') ++line_start;
      if (line_start >= text.size()) break;
    }

    size_t cur = line_start;
    size_t last_space = std::string_view::npos;
    size_t fit_end = line_start;
    while (cur < text.size()) {
      const size_t next = NextUtf8CharEnd(text, cur);
      const float w = font->CalcTextSizeA(font_size, FLT_MAX, 0.0f, text.data() + line_start, text.data() + next).x;
      if (w > avail && fit_end > line_start) break;
      if (text[cur] == ' ') last_space = cur;
      fit_end = next;
      cur = next;
    }
    if (fit_end == line_start) {
      fit_end = NextUtf8CharEnd(text, line_start);
    } else if (fit_end < text.size() && last_space != std::string_view::npos && last_space > line_start) {
      fit_end = last_space;
    }

    out.lines.push_back(text.substr(line_start, fit_end - line_start));
    pos = fit_end;
    first_line = false;
  }
  return out;
}

void DrawSmokedGlassPanel(ImDrawList* dl, ImVec2 p0, ImVec2 p1, float alpha, bool typing,
                          const std::string& close_label, ImFont* font, float header_font_size, float pad_x,
                          float* out_header_h) {
  const float x0 = std::floor(p0.x);
  const float y0 = std::floor(p0.y);
  const float x1 = std::ceil(p1.x);
  const float y1 = std::ceil(p1.y);
  const float shadow_off = 2.0f;

  // Soft outer drop shadow.
  dl->AddRectFilled(ImVec2(x0 + shadow_off, y0 + shadow_off), ImVec2(x1 + shadow_off, y1 + shadow_off),
                    ColA(0, 0, 0, 0.46f * alpha));

  // Translucent dark midnight-slate smoked glass gradient.
  const ImU32 bg_top = ColA(10, 15, 24, (typing ? 0.84f : 0.72f) * alpha);
  const ImU32 bg_bot = ColA(5, 8, 14, (typing ? 0.90f : 0.80f) * alpha);
  dl->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, y1), bg_top, bg_top, bg_bot, bg_bot);

  float header_h = 0.0f;
  if (typing) {
    header_h = std::round(header_font_size * 1.70f);
    const ImU32 hdr_top = ColA(42, 56, 78, 0.92f * alpha);
    const ImU32 hdr_bot = ColA(18, 26, 40, 0.94f * alpha);
    dl->AddRectFilledMultiColor(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y0 + header_h), hdr_top, hdr_top,
                                hdr_bot, hdr_bot);
    // Subtle silver divider below header.
    dl->AddLine(ImVec2(x0 + 1.0f, y0 + header_h), ImVec2(x1 - 1.0f, y0 + header_h),
                ColA(190, 214, 242, 0.48f * alpha), 1.0f);

    const float text_y = y0 + std::round((header_h - header_font_size) * 0.5f);
    DrawShadowText(dl, font, header_font_size, ImVec2(x0 + pad_x, text_y), ColA(232, 242, 255, 0.96f * alpha), alpha,
                   "ONLINE CHAT");

    std::string hint = "ENTER: SEND";
    if (!close_label.empty()) {
      hint += "   ";
      hint += close_label;
      hint += ": CLOSE";
    }
    const float hint_w = font->CalcTextSizeA(header_font_size, FLT_MAX, 0.0f, hint.c_str(), hint.c_str() + hint.size()).x;
    if (x0 + pad_x + 110.0f < x1 - pad_x - hint_w) {
      DrawShadowText(dl, font, header_font_size, ImVec2(x1 - pad_x - hint_w, text_y),
                     ColA(176, 196, 220, 0.85f * alpha), alpha, hint);
    }
  } else {
    // Passive mode: sleek 2px cool brushed-silver accent along top edge.
    const ImU32 acc_l = ColA(212, 230, 252, 0.62f * alpha);
    const ImU32 acc_r = ColA(140, 174, 214, 0.18f * alpha);
    dl->AddRectFilledMultiColor(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y0 + 3.0f), acc_l, acc_r, acc_r, acc_l);
    header_h = 3.0f;
  }

  // Brushed-silver inner bevel highlight.
  dl->AddLine(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y0 + 1.0f), ColA(222, 236, 252, 0.50f * alpha), 1.0f);
  dl->AddLine(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x0 + 1.0f, y1 - 1.0f), ColA(196, 214, 236, 0.34f * alpha), 1.0f);
  dl->AddLine(ImVec2(x1 - 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y1 - 1.0f), ColA(136, 154, 178, 0.28f * alpha), 1.0f);
  dl->AddLine(ImVec2(x0 + 1.0f, y1 - 1.0f), ImVec2(x1 - 1.0f, y1 - 1.0f), ColA(118, 136, 160, 0.34f * alpha), 1.0f);

  // Crisp 1px dark outer border.
  dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), ColA(16, 22, 32, 0.94f * alpha), 0.0f, 0, 1.0f);

  if (out_header_h) *out_header_h = header_h;
}

ImGuiKey CloseKeyNameToImGuiKey(std::string_view name) {
  if (name == "Escape") return ImGuiKey_Escape;
  if (name == "Tab") return ImGuiKey_Tab;
  if (name == "Insert") return ImGuiKey_Insert;
  if (name == "Delete") return ImGuiKey_Delete;
  if (name == "Home") return ImGuiKey_Home;
  if (name == "End") return ImGuiKey_End;
  if (name == "PageUp") return ImGuiKey_PageUp;
  if (name == "PageDown") return ImGuiKey_PageDown;
  if (name == "Pause") return ImGuiKey_Pause;
  if (name == "PrintScreen") return ImGuiKey_PrintScreen;
  if (name == "CapsLock") return ImGuiKey_CapsLock;
  if (name == "ScrollLock") return ImGuiKey_ScrollLock;
  if (name == "F1") return ImGuiKey_F1;
  if (name == "F2") return ImGuiKey_F2;
  if (name == "F3") return ImGuiKey_F3;
  if (name == "F4") return ImGuiKey_F4;
  if (name == "F5") return ImGuiKey_F5;
  if (name == "F6") return ImGuiKey_F6;
  if (name == "F7") return ImGuiKey_F7;
  if (name == "F8") return ImGuiKey_F8;
  if (name == "F9") return ImGuiKey_F9;
  if (name == "F10") return ImGuiKey_F10;
  if (name == "F11") return ImGuiKey_F11;
  if (name == "F12") return ImGuiKey_F12;
  return ImGuiKey_None;
}

}  // namespace

void AddChatFont(ImFontAtlas* atlas) {
  if (!atlas) return;
  static constexpr const char* kCandidates[] = {
#if defined(_WIN32)
      "C:\\Windows\\Fonts\\segoeui.ttf",
      "C:\\Windows\\Fonts\\arial.ttf",
      "C:\\Windows\\Fonts\\calibri.ttf",
#else
      "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
      "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
      "/usr/share/fonts/TTF/DejaVuSans.ttf",
#endif
  };
  std::error_code ec;
  for (const char* path : kCandidates) {
    if (!std::filesystem::exists(path, ec)) continue;
    ImFontConfig cfg;
    cfg.OversampleH = 2;
    cfg.OversampleV = 2;
    cfg.PixelSnapH = true;
    g_chat_font = atlas->AddFontFromFileTTF(path, kChatFontBakedPx, &cfg, atlas->GetGlyphRangesDefault());
    if (g_chat_font) {
#if defined(_WIN32)
      static constexpr const char* kJpCandidates[] = {
          "C:\\Windows\\Fonts\\msgothic.ttc",
          "C:\\Windows\\Fonts\\meiryo.ttc",
      };
#else
      static constexpr const char* kJpCandidates[] = {
          "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",
          "/usr/share/fonts/noto-cjk/NotoSansCJK-Regular.ttc",
      };
#endif
      for (const char* jp_path : kJpCandidates) {
        if (!std::filesystem::exists(jp_path, ec)) continue;
        ImFontConfig jp;
        jp.MergeMode = true;
        jp.OversampleH = 1;
        jp.OversampleV = 1;
        jp.PixelSnapH = true;
        jp.FontNo = 0;
        if (atlas->AddFontFromFileTTF(jp_path, kChatFontBakedPx, &jp, atlas->GetGlyphRangesJapanese())) {
          break;
        }
      }
      REXLOG_INFO("[doa4][chat] overlay font: {}", path);
      return;
    }
  }
  REXLOG_INFO("[doa4][chat] overlay font: default fallback");
}

ChatOverlayDialog::ChatOverlayDialog(rex::ui::IUISystem* ui, std::function<ChatOverlayState()> poll,
                                     std::function<void(std::string)> on_submit, std::function<void()> on_close,
                                     std::function<bool(uint32_t)> on_filter_opening_char,
                                     std::function<void()> on_scroll_activity)
    : doa4::ui::ImGuiDialog(ui),
      poll_(std::move(poll)),
      on_submit_(std::move(on_submit)),
      on_close_(std::move(on_close)),
      on_filter_opening_char_(std::move(on_filter_opening_char)),
      on_scroll_activity_(std::move(on_scroll_activity)) {}

void ChatOverlayDialog::BeginTyping() {
  draft_[0] = '\0';
  focus_next_frame_ = true;
  just_opened_ = true;
  online_chat::SetChatInputOpen(true);
}

void ChatOverlayDialog::EndTyping() {
  draft_[0] = '\0';
  focus_next_frame_ = false;
  just_opened_ = false;
  online_chat::SetChatInputOpen(false);
}

int ChatOverlayDialog::InputTextCallback(ImGuiInputTextCallbackData* data) {
  if (!data) return 0;
  auto* self = static_cast<ChatOverlayDialog*>(data->UserData);
  if (data->EventFlag == ImGuiInputTextFlags_CallbackCharFilter) {
    if (data->EventChar == 0) return 0;
    // Catch opening printable key char (e.g. 't' in mnk_mode) if exclusive overlay intercepted kKeyChar.
    if (self && self->on_filter_opening_char_ && self->on_filter_opening_char_(data->EventChar)) {
      return 1;
    }
    // Disallow control characters; UTF-16 length clamping is handled in CallbackEdit so
    // Ctrl+V paste and replacing a selection at 63/63 both behave accurately.
    if (data->EventChar < 0x20u || data->EventChar == 0x7Fu) return 1;
    return 0;
  }
  if (data->EventFlag == ImGuiInputTextFlags_CallbackEdit) {
    const std::string_view cur(data->Buf, static_cast<size_t>(std::max(0, data->BufTextLen)));
    if (online_chat::CountUtf16Units(cur) > online_chat::kMaxMessageUnits) {
      const std::string clamped = online_chat::ClampUtf8ToUtf16Units(cur, online_chat::kMaxMessageUnits);
      const int clamped_len = static_cast<int>(clamped.size());
      if (clamped_len < data->BufTextLen) {
        data->DeleteChars(clamped_len, data->BufTextLen - clamped_len);
      }
    }
  }
  return 0;
}

void ChatOverlayDialog::OnDraw(ImGuiIO& io) {
  if (io.DisplaySize.x <= 0.0f || io.DisplaySize.y <= 0.0f) return;
  const ChatOverlayState st = poll_ ? poll_() : ChatOverlayState{};
  if (!st.visible || st.alpha <= 0.01f) {
    was_typing_ = false;
    was_visible_ = false;
    online_chat::SetChatInputOpen(false);
    return;
  }

  const hitboxes::Viewport vp = hitboxes::ComputePresentViewport(
      io.DisplaySize.x, io.DisplaySize.y, 16.0f / 9.0f, CachedPresentLetterbox());
  if (vp.width <= 0.0f || vp.height <= 0.0f) return;

  const online_chat::ChatLayout layout =
      online_chat::ComputeChatLayout(vp.x, vp.y, vp.width, vp.height, st.position, st.top_left);
  if (layout.width <= 0.0f || layout.max_height <= 0.0f) return;

  ImFont* font = g_chat_font ? g_chat_font : ImGui::GetFont();
  const float alpha = std::clamp(st.alpha, 0.0f, 1.0f);
  const float inner_w = std::max(40.0f, layout.width - layout.pad_x * 2.0f);

  // Pre-wrap messages so passive panels hug their content height cleanly up to layout.max_height.
  std::vector<WrappedMessage> wrapped;
  wrapped.reserve(st.messages.size());
  size_t total_lines = 0;
  for (const online_chat::ChatMessage& m : st.messages) {
    wrapped.push_back(WrapChatMessage(font, layout.font_size, inner_w, m));
    total_lines += wrapped.back().lines.size();
  }

  const float header_h = st.typing ? std::round(layout.header_font_size * 1.70f) : (st.toast_only ? 2.0f : 3.0f);
  const float input_h = st.typing ? std::round(layout.font_size * 1.65f + layout.pad_y * 1.5f) : 0.0f;
  const float msg_gap = std::round(layout.font_size * 0.22f);
  const float toast_pad_y = st.toast_only ? std::round(layout.pad_y * 0.65f) : layout.pad_y;
  const float content_h =
      (total_lines > 0)
          ? (float(total_lines) * layout.line_height + float(std::max<size_t>(1, wrapped.size()) - 1) * msg_gap)
          : ((st.typing || st.pinned_open) ? layout.line_height * 1.2f : 0.0f);

  // Passive/toast mode with no messages draws nothing (unless explicitly pinned open via Back).
  if (!st.typing && !st.pinned_open && total_lines == 0) {
    was_typing_ = false;
    was_visible_ = false;
    online_chat::SetChatInputOpen(false);
    return;
  }

  const float desired_h = header_h + toast_pad_y * 2.0f + content_h + input_h;
  const float min_typing_h = header_h + layout.pad_y * 2.0f + layout.line_height * 3.0f + input_h;
  const float panel_h =
      st.typing ? std::clamp(desired_h, min_typing_h, layout.max_height) : std::min(desired_h, layout.max_height);
  const float panel_y = st.top_left ? layout.y : (layout.bottom_y - panel_h);

  ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground |
                           ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                           ImGuiWindowFlags_NoCollapse;
  if (!st.typing) {
    flags |= ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav |
             ImGuiWindowFlags_NoBringToFrontOnFocus;
  }

  ImGui::SetNextWindowPos(ImVec2(layout.x, panel_y), ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(layout.width, panel_h), ImGuiCond_Always);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
  ImGui::PushFont(font, layout.font_size);

  if (ImGui::Begin("##doa4_online_chat", nullptr, flags)) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 wp = ImGui::GetWindowPos();
    const ImVec2 ws = ImGui::GetWindowSize();

    float actual_header_h = 0.0f;
    DrawSmokedGlassPanel(dl, wp, ImVec2(wp.x + ws.x, wp.y + ws.y), alpha, st.typing, st.close_key_label, font,
                         layout.header_font_size, layout.pad_x, &actual_header_h);

    const float log_top = actual_header_h + toast_pad_y;
    const float log_h = std::max(layout.line_height, ws.y - log_top - input_h - (st.typing ? layout.pad_y * 0.5f : toast_pad_y));

    ImGui::SetCursorPos(ImVec2(layout.pad_x, log_top));
    ImGuiWindowFlags child_flags = ImGuiWindowFlags_NoBackground;
    if (!st.typing) {
      child_flags |= ImGuiWindowFlags_NoInputs;
      if (st.toast_only) child_flags |= ImGuiWindowFlags_NoScrollbar;
    }

    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, ImVec4(0.02f, 0.03f, 0.06f, 0.35f * alpha));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, ImVec4(0.68f, 0.78f, 0.90f, 0.45f * alpha));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, ImVec4(0.82f, 0.90f, 0.98f, 0.70f * alpha));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, ImVec4(0.92f, 0.96f, 1.00f, 0.85f * alpha));

    if (ImGui::BeginChild("##doa4_chat_log", ImVec2(inner_w, log_h), ImGuiChildFlags_None, child_flags)) {
      ImDrawList* cdl = ImGui::GetWindowDrawList();
      const ImU32 body_col = ColA(246, 248, 252, 0.98f * alpha);  // DOA4 crisp white message text

      if (wrapped.empty() && (st.typing || st.pinned_open)) {
        const ImVec2 p = ImGui::GetCursorScreenPos();
        DrawShadowText(cdl, font, layout.font_size, p, ColA(168, 184, 206, 0.72f * alpha), alpha,
                       "No lobby messages yet.");
        ImGui::Dummy(ImVec2(inner_w, layout.line_height));
      } else {
        for (size_t i = 0; i < wrapped.size(); ++i) {
          const WrappedMessage& wm = wrapped[i];
          const online_chat::RgbColor rgb =
              (i < st.sender_colors.size()) ? st.sender_colors[i] : online_chat::RgbColor{};
          const ImU32 name_col = ColA(rgb.r, rgb.g, rgb.b, 0.98f * alpha);
          const float block_h = float(wm.lines.size()) * layout.line_height;
          const ImVec2 p = ImGui::GetCursorScreenPos();
          float cy = p.y;
          for (size_t li = 0; li < wm.lines.size(); ++li) {
            float cx = p.x;
            if (li == 0 && !wm.sender_prefix.empty()) {
              DrawShadowText(cdl, font, layout.font_size, ImVec2(cx, cy), name_col, alpha, wm.sender_prefix);
              cx += wm.sender_w;
            }
            if (!wm.lines[li].empty()) {
              DrawShadowText(cdl, font, layout.font_size, ImVec2(cx, cy), body_col, alpha, wm.lines[li]);
            }
            cy += layout.line_height;
          }
          ImGui::Dummy(ImVec2(inner_w, block_h + (i + 1 < wrapped.size() ? msg_gap : 0.0f)));
        }
      }

      // Auto-scroll to bottom on first appear, when entering typing mode, or on new messages.
      const bool should_scroll = !was_visible_ || (st.typing && !was_typing_) || (st.message_seq != last_scrolled_seq_);
      if (should_scroll) {
        ImGui::SetScrollHereY(1.0f);
        last_scrolled_seq_ = st.message_seq;
      }

      // Up/Down arrow keys scroll when the scrollbar is active (and arrows aren't bound as keyboard controller).
      const float max_scroll = ImGui::GetScrollMaxY();
      if (max_scroll > 0.5f && st.allow_arrow_scroll) {
        const float step = std::max(16.0f, layout.line_height * 2.0f);
        if (ImGui::IsKeyPressed(ImGuiKey_UpArrow, true)) {
          ImGui::SetScrollY(std::max(0.0f, ImGui::GetScrollY() - step));
          if (on_scroll_activity_) on_scroll_activity_();
        } else if (ImGui::IsKeyPressed(ImGuiKey_DownArrow, true)) {
          ImGui::SetScrollY(std::min(max_scroll, ImGui::GetScrollY() + step));
          if (on_scroll_activity_) on_scroll_activity_();
        }
      }
    }
    ImGui::EndChild();
    ImGui::PopStyleColor(4);

    bool input_open = false;
    if (st.typing) {
      // Single-press Close chat key (e.g. Escape) closes immediately inside ImGui before InputText consumes it.
      const ImGuiKey close_imgui_key = CloseKeyNameToImGuiKey(st.close_key_name);
      const bool close_pressed =
          (close_imgui_key != ImGuiKey_None) && ImGui::IsKeyPressed(close_imgui_key, false);
      if (close_pressed) {
        draft_[0] = '\0';
        just_opened_ = false;
        if (on_close_) on_close_();
      } else {
        input_open = true;
        const float div_y = wp.y + ws.y - input_h;
        dl->AddLine(ImVec2(wp.x + 1.0f, div_y), ImVec2(wp.x + ws.x - 1.0f, div_y),
                    ColA(190, 214, 242, 0.45f * alpha), 1.0f);

        const float row_pad_y = std::round((input_h - (layout.font_size + 8.0f)) * 0.5f);
        const float row_y = ws.y - input_h + std::max(3.0f, row_pad_y);

        // Character count on the right (N/63).
        const size_t units = online_chat::CountUtf16Units(draft_);
        char count_buf[16];
        std::snprintf(count_buf, sizeof(count_buf), "%u/%u", unsigned(units), unsigned(online_chat::kMaxMessageUnits));
        const float count_w = font->CalcTextSizeA(layout.header_font_size, FLT_MAX, 0.0f, count_buf,
                                                  count_buf + std::strlen(count_buf))
                                  .x;
        const float chevron_w = font->CalcTextSizeA(layout.font_size, FLT_MAX, 0.0f, "> ", nullptr).x;
        const float field_w = std::max(60.0f, inner_w - chevron_w - count_w - 10.0f);

        const ImVec2 chev_pos(wp.x + layout.pad_x, wp.y + row_y + 4.0f);
        DrawShadowText(dl, font, layout.font_size, chev_pos, ColA(255, 232, 74, 0.96f), 1.0f, ">");

        ImGui::SetCursorPos(ImVec2(layout.pad_x + chevron_w, row_y));
        ImGui::SetNextItemWidth(field_w);

        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.015f, 0.028f, 0.052f, 0.92f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.025f, 0.042f, 0.075f, 0.95f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.025f, 0.042f, 0.075f, 0.96f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.60f, 0.80f, 1.00f, 0.78f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.965f, 0.975f, 0.992f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(6.0f, 4.0f));

        if (focus_next_frame_) {
          ImGui::SetKeyboardFocusHere();
          focus_next_frame_ = false;
        }

        const bool submitted = ImGui::InputText(
            "##doa4_chat_input", draft_, sizeof(draft_),
            ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CallbackCharFilter |
                ImGuiInputTextFlags_CallbackEdit,
            &ChatOverlayDialog::InputTextCallback, this);

        ImGui::PopStyleVar(3);
        ImGui::PopStyleColor(5);

        const ImU32 count_col = (units >= 55u) ? ColA(255, 200, 74, 0.95f) : ColA(168, 188, 214, 0.78f);
        const ImVec2 count_pos(wp.x + ws.x - layout.pad_x - count_w,
                               wp.y + row_y + std::round((layout.font_size + 8.0f - layout.header_font_size) * 0.5f));
        DrawShadowText(dl, font, layout.header_font_size, count_pos, count_col, 1.0f, count_buf);

        // Opening frame complete: prevent Enter from instant-submitting on the exact frame chat opens.
        const bool just_opened = just_opened_;
        just_opened_ = false;

        // Also honor Enter if the user scrolled the log (temporarily unfocusing InputText).
        const bool fallback_enter = !submitted && !just_opened &&
                                    (ImGui::IsKeyPressed(ImGuiKey_Enter, false) ||
                                     ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false));
        if ((submitted && !just_opened) || fallback_enter) {
          std::string msg = online_chat::PrepareOutgoingMessage(draft_);
          draft_[0] = '\0';
          if (!msg.empty() && on_submit_) {
            on_submit_(std::move(msg));
          }
          input_open = false;
          if (on_close_) on_close_();
        }
      }
    }
    online_chat::SetChatInputOpen(input_open);
  }
  ImGui::End();

  ImGui::PopFont();
  ImGui::PopStyleVar(3);
  was_typing_ = st.typing;
  was_visible_ = true;
}

}  // namespace doa4
