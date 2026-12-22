// The online banner, the match box, the F7 FPS line and the update notice. See doa4_net_overlay.h.

#include "doa4_net_overlay.h"

#include <imgui.h>
#include <rex/logging/log_category.h>

#include <algorithm>
#include <atomic>
#include <bit>
#include <chrono>
#include <cstdint>
#include <mutex>
#include <utility>

#include "doa4_display.h"
#include "doa4_sdk.h"
#include "doa4_ultrawide.h"
#include "retail/rpo_fight_conn_hud.h"

namespace doa4 {

NetOverlay::NetOverlay(rex::ui::IUISystem* ui, std::function<Content()> poll)
    : doa4::ui::ImGuiDialog(ui), poll_(std::move(poll)) {}

// "A touch larger" than the overlay's plain text (user request, when it shared a box with the old F9 lines): the FPS
// count, alone in its top right corner box.
static constexpr float kFpsFontScale = 1.35f;

static bool CachedPresentLetterbox() {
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

static uint64_t NowMs() {
  return uint64_t(std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::steady_clock::now().time_since_epoch())
                      .count());
}

void NetOverlay::ShowFor(std::string text, uint32_t for_ms) { timed_.Show(std::move(text), NowMs(), for_ms); }

bool NetOverlay::TimedUp() const { return timed_.Up(NowMs()); }

static void DrawFightConnIcon(ImDrawList* dl, const rpo::fight_conn_hud::SlotIcon& slot, float display_w,
                              float display_h, bool letterbox, float hud_narrow_x_scale) {
  namespace hud = rpo::fight_conn_hud;
  if (!slot.visible || (slot.conn_type != hud::kConnWired && slot.conn_type != hud::kConnWifi)) return;

  const display::FightConnIconLayout layout = display::FightConnIconLayoutFor(
      slot.virt_x, slot.virt_y, slot.virt_size, display_w, display_h, letterbox, hud_narrow_x_scale);
  const float cx = layout.center_x;
  const float cy = layout.center_y;
  const float s = layout.size;
  const float outline_pad = std::max(1.0f, s * 0.06f);
  constexpr ImU32 kOutline = IM_COL32(0, 0, 0, 215);

  if (slot.conn_type == hud::kConnWired) {
    // Ethernet / RJ45 jack glyph: cool cyan/white with dark backing and outline for bright stages.
    constexpr ImU32 kBack = IM_COL32(10, 18, 28, 175);
    constexpr ImU32 kBorder = IM_COL32(100, 210, 255, 255);
    constexpr ImU32 kPin = IM_COL32(232, 244, 255, 255);
    const float w = s * 0.88f;
    const float h = s * 0.78f;
    const float x0 = cx - w * 0.5f;
    const float y0 = cy - h * 0.5f;
    const float x1 = cx + w * 0.5f;
    const float y1 = cy + h * 0.5f;
    const float rounding = std::max(1.5f, s * 0.10f);
    const float stroke = std::max(1.3f, s * 0.085f);

    dl->AddRectFilled(ImVec2(x0 - outline_pad * 0.5f, y0 - outline_pad * 0.5f),
                      ImVec2(x1 + outline_pad * 0.5f, y1 + outline_pad * 0.5f), kBack, rounding + outline_pad * 0.5f);
    dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), kOutline, rounding, 0, stroke + outline_pad * 1.4f);
    dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), kBorder, rounding, 0, stroke);

    // Top RJ45 locking-tab notch.
    const float notch_w = w * 0.36f;
    const float notch_h = h * 0.24f;
    dl->AddRectFilled(ImVec2(cx - notch_w * 0.5f, y0), ImVec2(cx + notch_w * 0.5f, y0 + notch_h), kBorder,
                      std::max(1.0f, rounding * 0.4f));

    // Three contact pins rising from the bottom edge inside the jack.
    const float pin_w = std::max(1.2f, w * 0.11f);
    const float pin_y0 = y1 - h * 0.38f;
    const float pin_y1 = y1 - stroke * 0.6f;
    for (int i = -1; i <= 1; ++i) {
      const float px = cx + static_cast<float>(i) * (w * 0.24f);
      dl->AddLine(ImVec2(px, pin_y0), ImVec2(px, pin_y1), kOutline, pin_w + outline_pad);
      dl->AddLine(ImVec2(px, pin_y0), ImVec2(px, pin_y1), kPin, pin_w);
    }
    return;
  }

  // Wi-Fi 3-arc fan + bottom dot in warm amber with dark halo pass underneath.
  constexpr ImU32 kWifiColor = IM_COL32(255, 209, 102, 255);
  constexpr float kArcMin = -2.3561945f;  // -3 * pi / 4
  constexpr float kArcMax = -0.7853982f;  // -pi / 4
  const ImVec2 origin(cx, cy + s * 0.30f);
  const float stroke = std::max(1.5f, s * 0.105f);
  const float dot_r = std::max(1.5f, s * 0.095f);
  const float radii[3] = {s * 0.24f, s * 0.45f, s * 0.66f};

  for (float r : radii) {
    dl->PathClear();
    dl->PathArcTo(origin, r, kArcMin, kArcMax, 16);
    dl->PathStroke(kOutline, 0, stroke + outline_pad * 1.8f);
  }
  dl->AddCircleFilled(origin, dot_r + outline_pad * 0.9f, kOutline, 16);

  for (float r : radii) {
    dl->PathClear();
    dl->PathArcTo(origin, r, kArcMin, kArcMax, 16);
    dl->PathStroke(kWifiColor, 0, stroke);
  }
  dl->AddCircleFilled(origin, dot_r, kWifiColor, 16);
}

void NetOverlay::OnDraw(ImGuiIO& io) {
  const Content content = poll_ ? poll_() : Content{};
  gate_.Drew(content);
  if (content.banner != drawn_banner_) {
    // The test hook for a banner shown during a hold (no guest frame): this line says a paint drew it (a minimized
    // window never paints, so it is absent there; the app logs the banner text itself in UpdateNetOverlay).
    // (the first draw of a new auto-resized window is ImGui's hidden measuring frame: the gate keeps paints coming until
    // a content has been drawn 3 times, so the banner shows on a later paint)
    if (content.banner.empty()) {
      REXLOG_INFO("[doa4][NET] overlay: drew the banner's removal (was \"{}\")", drawn_banner_);
    } else {
      REXLOG_INFO("[doa4][NET] overlay: drew banner \"{}\"", content.banner);
    }
    drawn_banner_ = content.banner;
  }
  const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs |
                                 ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                                 ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav;
  if (!content.banner.empty()) {
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, 24.0f), ImGuiCond_Always, ImVec2(0.5f, 0.0f));
    ImGui::SetNextWindowBgAlpha(0.85f);
    if (ImGui::Begin("##doa4_net_banner", nullptr, flags)) {
      // A long banner (the reason of an end this PC made itself) wraps at 90 % of the display's width, so every
      // line of it is on the screen; a banner narrower than that stays one line in a window as wide as its text, as
      // before. The wrap position is window-local and set from the display, not from the window's size, so the
      // auto-resize has nothing to chase: the window fits the wrapped text.
      ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + io.DisplaySize.x * 0.9f);
      ImGui::TextUnformatted(content.banner.c_str());
      ImGui::PopTextWrapPos();
    }
    ImGui::End();
  }
  // Task 12: the timed text (ShowFor), under the banner's place, the error colour of the Online tab
  if (const std::string& timed = timed_.Text(NowMs()); !timed.empty()) {
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, content.banner.empty() ? 24.0f : 72.0f), ImGuiCond_Always,
                            ImVec2(0.5f, 0.0f));
    ImGui::SetNextWindowBgAlpha(0.85f);
    if (ImGui::Begin("##doa4_timed_text", nullptr, flags)) {
      ImGui::TextColored(ImVec4(1.0f, 0.45f, 0.4f, 1.0f), "%s", timed.c_str());
    }
    ImGui::End();
  }
  if (!content.notice.empty()) {
    // Centred between PRESS START and the copyright line, 1.3x Task 15's text and padding (Task 12 fix round 2; the
    // arithmetic, host-tested: display::NoticeLayoutFor).
    const ImGuiStyle& style = ImGui::GetStyle();
    const display::NoticeLayout layout =
        display::NoticeLayoutFor(io.DisplaySize.y, ImGui::GetFontSize(), style.WindowPadding.x, style.WindowPadding.y);
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, layout.center_y), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowBgAlpha(0.7f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(layout.pad_x, layout.pad_y));
    if (ImGui::Begin("##doa4_update_notice", nullptr, flags)) {
      ImGui::SetWindowFontScale(layout.font_scale);
      ImGui::TextUnformatted(content.notice.c_str());
      ImGui::SetWindowFontScale(1.0f);
    }
    ImGui::End();
    ImGui::PopStyleVar();
  }
  if (!content.match_box.empty()) {
    // The match box (match-box plan Task 2): centred above the game's "VERSUS", at 5 % of the game's picture height,
    // its text 16/720 of that height (the arithmetic, host-tested: display::MatchBoxLayoutFor). The picture follows the
    // SDK's present_letterbox (16:9 fitted in the display, or the whole display).
    const display::MatchBoxLayout layout = display::MatchBoxLayoutFor(
        io.DisplaySize.x, io.DisplaySize.y, ImGui::GetFontSize(), CachedPresentLetterbox());
    ImGui::SetNextWindowPos(ImVec2(layout.center_x, layout.center_y), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowBgAlpha(0.6f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    if (ImGui::Begin("##doa4_match_box", nullptr, flags)) {
      ImGui::SetWindowFontScale(layout.font_scale);
      ImGui::TextUnformatted(content.match_box.c_str());
      ImGui::SetWindowFontScale(1.0f);
    }
    ImGui::End();
    ImGui::PopStyleVar();
  }
  if (!content.fps.empty()) {
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x - 16.0f, 16.0f), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::SetNextWindowBgAlpha(0.6f);
    if (ImGui::Begin("##doa4_net_stats", nullptr, flags)) {
      ImGui::SetWindowFontScale(kFpsFontScale);
      ImGui::TextUnformatted(content.fps.c_str());
      ImGui::SetWindowFontScale(1.0f);
    }
    ImGui::End();
  }
  if (content.ready_mode != 0) {
    // DOA ONLINE post-match ready-up prompt: bottom-center bar with circular Xbox (A)/(B) button icons.
    const float font_scale = std::max(1.0f, (io.DisplaySize.y / 720.0f) * 1.15f);
    const float y_pos = io.DisplaySize.y * 0.88f;
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, y_pos), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowBgAlpha(0.78f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14.0f, 8.0f));
    if (ImGui::Begin("##doa4_ready_prompt", nullptr, flags)) {
      ImGui::SetWindowFontScale(font_scale);
      const float line_h = ImGui::GetTextLineHeight();
      const float radius = line_h * 0.55f;
      const auto draw_badge = [&](const char* letter, ImU32 fill) {
        const ImVec2 p = ImGui::GetCursorScreenPos();
        const ImVec2 center(p.x + radius, p.y + line_h * 0.5f);
        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddCircleFilled(center, radius, fill, 24);
        dl->AddCircle(center, radius, IM_COL32(255, 255, 255, 190), 24, 1.5f);
        const ImVec2 ts = ImGui::CalcTextSize(letter);
        dl->AddText(ImVec2(center.x - ts.x * 0.5f, center.y - ts.y * 0.5f), IM_COL32(255, 255, 255, 255), letter);
        ImGui::Dummy(ImVec2(radius * 2.0f + 4.0f, line_h));
        ImGui::SameLine(0.0f, 4.0f);
      };
      constexpr ImU32 kColorA = IM_COL32(46, 175, 68, 255);
      constexpr ImU32 kColorB = IM_COL32(215, 52, 52, 255);

      switch (content.ready_mode) {
        case 1:  // kChallengerWait
          draw_badge("A", kColorA);
          ImGui::TextUnformatted("Ready Up");
          ImGui::SameLine(0.0f, 18.0f);
          draw_badge("B", kColorB);
          ImGui::TextUnformatted("Back to Lobby");
          ImGui::SameLine(0.0f, 18.0f);
          ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.4f, 1.0f), "Auto-leave: %us",
                             static_cast<unsigned>(content.ready_secs));
          break;
        case 2:  // kChallengerReady
          ImGui::TextColored(ImVec4(0.45f, 1.0f, 0.55f, 1.0f), "Ready! Waiting for leader...");
          ImGui::SameLine(0.0f, 18.0f);
          draw_badge("B", kColorB);
          ImGui::TextUnformatted("Back to Lobby");
          break;
        case 3:  // kBackingOut
          ImGui::TextUnformatted("Returning to lobby...");
          break;
        case 4:  // kLeaderWait
          ImGui::TextColored(ImVec4(1.0f, 0.9f, 0.5f, 1.0f), "Waiting for %s to ready up... (%us)",
                             content.ready_peer.empty() ? "Opponent" : content.ready_peer.c_str(),
                             static_cast<unsigned>(content.ready_secs));
          break;
        default:
          break;
      }
      ImGui::SetWindowFontScale(1.0f);
    }
    ImGui::End();
    ImGui::PopStyleVar(2);
  }
  if (!content.friend_toast.empty()) {
    // Friends/presence/invite toast notification: non-interactive rounded box anchored bottom-center
    // (the arithmetic, host-tested: display::FriendToastLayoutFor).
    const display::FriendToastLayout layout = display::FriendToastLayoutFor(
        io.DisplaySize.x, io.DisplaySize.y, ImGui::GetFontSize(), CachedPresentLetterbox());
    ImGui::SetNextWindowPos(ImVec2(layout.center_x, layout.bottom_y), ImGuiCond_Always, ImVec2(0.5f, 1.0f));
    ImGui::SetNextWindowBgAlpha(0.86f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, layout.rounding);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(layout.pad_x, layout.pad_y));
    if (ImGui::Begin("##doa4_friend_toast", nullptr, flags)) {
      ImGui::SetWindowFontScale(layout.font_scale);
      ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + layout.wrap_w);
      ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.97f, 1.0f, 1.0f));
      ImGui::TextUnformatted(content.friend_toast.c_str());
      ImGui::PopStyleColor();
      ImGui::PopTextWrapPos();
      ImGui::SetWindowFontScale(1.0f);
    }
    ImGui::End();
    ImGui::PopStyleVar(2);
  }
  if (content.fight_conn_hud.HasVisible()) {
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    const bool letterbox = CachedPresentLetterbox();
    const float hud_narrow_x_scale =
        ultrawide::Active() ? std::bit_cast<float>(ultrawide::Values().scale) : 1.0f;
    for (const auto& slot : content.fight_conn_hud.slots) {
      DrawFightConnIcon(dl, slot, io.DisplaySize.x, io.DisplaySize.y, letterbox, hud_narrow_x_scale);
    }
  }
}

}  // namespace doa4
