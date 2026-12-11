// ImGui overlay rendering the DOA4-style metallic Costume Set Filter badge.
// See doa4_costume_filter_overlay.h.

#include "doa4_costume_filter_overlay.h"

#include <imgui.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>

#include "doa4_costume_filter.h"
#include "doa4_hitboxes.h"
#include "doa4_sdk.h"

namespace doa4 {

namespace {

constexpr int64_t kStaleBadgeMs = 150;

int64_t NowMs() {
  using namespace std::chrono;
  return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

ImU32 ColWithAlpha(uint8_t r, uint8_t g, uint8_t b, float a) {
  const int ai = std::clamp(int(std::lround(a * 255.0f)), 0, 255);
  return IM_COL32(r, g, b, ai);
}

void DrawMetallicBadge(ImDrawList* draw, const costume_filter::BadgeRect& rect, const char* label,
                       float fade_alpha, float blink_alpha) {
  const float x0 = std::floor(rect.box_x);
  const float y0 = std::floor(rect.box_y);
  const float x1 = std::ceil(rect.box_x + rect.box_w);
  const float y1 = std::ceil(rect.box_y + rect.box_h);
  const float ym = y0 + (y1 - y0) * 0.52f;
  const float border = std::max(1.0f, 1.4f * std::min(rect.ui_scale_x, rect.ui_scale_y));
  const float shadow_off = std::max(1.0f, 1.5f * std::min(rect.ui_scale_x, rect.ui_scale_y));

  // Subtle drop shadow matching DOA4 HUD plates.
  draw->AddRectFilled(ImVec2(x0 + shadow_off, y0 + shadow_off),
                      ImVec2(x1 + shadow_off, y1 + shadow_off),
                      ColWithAlpha(10, 12, 16, 0.48f * fade_alpha));

  // Two-stage vertical metallic silver-to-white gradient (matching DOA4's PLAYER 1 bar).
  const ImU32 c_top = ColWithAlpha(240, 244, 249, 0.96f * fade_alpha);
  const ImU32 c_mid = ColWithAlpha(255, 255, 255, 0.98f * fade_alpha);
  const ImU32 c_mid2 = ColWithAlpha(222, 228, 236, 0.97f * fade_alpha);
  const ImU32 c_bot = ColWithAlpha(176, 185, 198, 0.96f * fade_alpha);
  draw->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, ym), c_top, c_top, c_mid, c_mid);
  draw->AddRectFilledMultiColor(ImVec2(x0, ym), ImVec2(x1, y1), c_mid2, c_mid2, c_bot, c_bot);

  // Inner metallic bevel (bright top/left highlight, cool dark-silver bottom/right edge).
  const float inset = border;
  draw->AddLine(ImVec2(x0 + inset, y0 + inset), ImVec2(x1 - inset, y0 + inset),
                ColWithAlpha(255, 255, 255, 0.85f * fade_alpha), 1.0f);
  draw->AddLine(ImVec2(x0 + inset, y1 - inset), ImVec2(x1 - inset, y1 - inset),
                ColWithAlpha(112, 122, 136, 0.85f * fade_alpha), 1.0f);

  // Crisp dark outer bevel border.
  draw->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), ColWithAlpha(24, 28, 36, 0.96f * fade_alpha), 0.0f, 0,
                border);

  // Bold dark label centered inside the metallic plate.
  ImFont* font = ImGui::GetFont();
  const float font_size = rect.font_size;
  const ImVec2 text_sz = font->CalcTextSizeA(font_size, FLT_MAX, 0.0f, label);
  const float tx = x0 + (x1 - x0 - text_sz.x) * 0.5f;
  const float ty = y0 + (y1 - y0 - text_sz.y) * 0.5f;
  const ImU32 text_hi = ColWithAlpha(255, 255, 255, 0.45f * fade_alpha);
  const ImU32 text_col = ColWithAlpha(20, 24, 30, 0.98f * fade_alpha);
  draw->AddText(font, font_size, ImVec2(tx, ty + 1.0f), text_hi, label);
  draw->AddText(font, font_size, ImVec2(tx, ty), text_col, label);
  draw->AddText(font, font_size, ImVec2(tx + 0.65f, ty), text_col, label);

  // Small blinking left and right arrows (◀ / ▶) flanking the box.
  const float cy = (y0 + y1) * 0.5f;
  const float as = rect.arrow_size;
  const float ag = rect.arrow_gap;
  const float ah = as * 0.82f;
  const float arrow_a = fade_alpha * blink_alpha;
  const ImU32 arrow_fill = ColWithAlpha(244, 248, 255, 0.96f * arrow_a);
  const ImU32 arrow_edge = ColWithAlpha(18, 22, 28, 0.94f * arrow_a);
  const float arrow_stroke = std::max(1.0f, 1.25f * std::min(rect.ui_scale_x, rect.ui_scale_y));

  // Left arrow ◀
  const ImVec2 l0(x0 - ag - as, cy);
  const ImVec2 l1(x0 - ag, cy - ah);
  const ImVec2 l2(x0 - ag, cy + ah);
  draw->AddTriangleFilled(l0, l1, l2, arrow_fill);
  draw->AddTriangle(l0, l1, l2, arrow_edge, arrow_stroke);

  // Right arrow ▶
  const ImVec2 r0(x1 + ag + as, cy);
  const ImVec2 r1(x1 + ag, cy - ah);
  const ImVec2 r2(x1 + ag, cy + ah);
  draw->AddTriangleFilled(r0, r1, r2, arrow_fill);
  draw->AddTriangle(r0, r1, r2, arrow_edge, arrow_stroke);
}

}  // namespace

CostumeFilterOverlayDialog::CostumeFilterOverlayDialog(rex::ui::IUISystem* ui)
    : doa4::ui::ImGuiDialog(ui) {}

void CostumeFilterOverlayDialog::OnDraw(ImGuiIO& io) {
  if (io.DisplaySize.x <= 0.0f || io.DisplaySize.y <= 0.0f) return;

  const auto badges = costume_filter::SnapshotOverlayBadges();
  const int64_t now_ms = NowMs();

  const hitboxes::Viewport vp = hitboxes::ComputePresentViewport(
      io.DisplaySize.x, io.DisplaySize.y, 16.0f / 9.0f,
      rex::cvar::Query<bool>("present_letterbox"));
  if (vp.width <= 0.0f || vp.height <= 0.0f) return;

  const float time_sec = float(now_ms % 60000) * 0.001f;
  const float blink_alpha = 0.30f + 0.70f * (0.5f + 0.5f * std::sin(time_sec * 6.0f));

  ImDrawList* draw = ImGui::GetBackgroundDrawList();
  draw->PushClipRect(ImVec2(vp.x, vp.y), ImVec2(vp.x + vp.width, vp.y + vp.height), true);

  for (int p = 0; p < costume_filter::kPlayers; ++p) {
    const costume_filter::OverlayBadge& b = badges[size_t(p)];
    if (!b.visible) continue;
    if (b.updated_ms > 0 && (now_ms - b.updated_ms) > kStaleBadgeMs) {
      costume_filter::HideOverlayBadge(p);
      continue;
    }
    const float fade = std::clamp(b.fade_alpha, 0.0f, 1.0f);
    if (fade <= 0.01f) continue;

    const costume_filter::BadgeRect rect =
        costume_filter::ComputeBadgeRect(b, vp.x, vp.y, vp.width, vp.height);
    if (!rect.valid) continue;

    DrawMetallicBadge(draw, rect, costume_filter::CategoryLabel(b.category), fade, blink_alpha);
  }

  draw->PopClipRect();
}

}  // namespace doa4
