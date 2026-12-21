// Local-only Tekken 8-style ImGui overlay for live DOA4 frame data (Simple & Detailed modes).

#include "doa4_frame_data_overlay.h"

#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "doa4_frame_data.h"
#include "doa4_frame_data_runtime.h"
#include "doa4_hitboxes.h"
#include "doa4_ultrawide.h"

namespace doa4 {

namespace {

using namespace doa4::frame_data;

ImU32 WithAlpha(ImU32 col, float alpha_mul) {
  const uint32_t a = (col >> IM_COL32_A_SHIFT) & 0xFFu;
  const uint32_t na = static_cast<uint32_t>(std::clamp(std::lround(float(a) * alpha_mul), 0L, 255L));
  return (col & ~(0xFFu << IM_COL32_A_SHIFT)) | (na << IM_COL32_A_SHIFT);
}

ImU32 AdvantageAccentColor(AdvTier tier) {
  switch (tier) {
    case AdvTier::kPlus:
      return IM_COL32(42, 146, 255, 245);  // Tekken Blue (+)
    case AdvTier::kMinusSafe:
      return IM_COL32(224, 118, 52, 235);  // Warm Amber-Red (-1..-4)
    case AdvTier::kMinusThrowPunish:
      return IM_COL32(232, 62, 58, 245);  // Throw-punishable Red (-5..-8)
    case AdvTier::kMinusJabPunish:
      return IM_COL32(238, 34, 48, 255);  // Jab-punishable Alert Red (-9+)
    case AdvTier::kNeutral:
    default:
      return IM_COL32(115, 128, 148, 210);  // Neutral Slate
  }
}

ImU32 AdvantageBadgeBg(AdvTier tier) {
  switch (tier) {
    case AdvTier::kPlus:
      return IM_COL32(24, 108, 215, 235);
    case AdvTier::kMinusSafe:
      return IM_COL32(168, 72, 42, 225);
    case AdvTier::kMinusThrowPunish:
      return IM_COL32(204, 44, 44, 240);
    case AdvTier::kMinusJabPunish:
      return IM_COL32(224, 24, 38, 250);
    case AdvTier::kNeutral:
    default:
      return IM_COL32(58, 66, 80, 215);
  }
}

ImU32 AdvantageTextColor(AdvTier tier) {
  switch (tier) {
    case AdvTier::kPlus:
      return IM_COL32(235, 248, 255, 255);
    case AdvTier::kMinusSafe:
      return IM_COL32(255, 235, 220, 255);
    case AdvTier::kMinusThrowPunish:
    case AdvTier::kMinusJabPunish:
      return IM_COL32(255, 242, 242, 255);
    case AdvTier::kNeutral:
    default:
      return IM_COL32(228, 234, 242, 255);
  }
}

ImU32 HitLevelBg(HitLevel lvl) {
  switch (lvl) {
    case HitLevel::kHigh:
      return IM_COL32(204, 62, 108, 220);
    case HitLevel::kMid:
      return IM_COL32(206, 142, 28, 220);
    case HitLevel::kLow:
      return IM_COL32(28, 152, 186, 220);
    case HitLevel::kThrow:
      return IM_COL32(146, 72, 214, 225);
    case HitLevel::kHold:
      return IM_COL32(44, 168, 92, 225);
    case HitLevel::kDown:
      return IM_COL32(96, 110, 130, 210);
    case HitLevel::kNone:
    default:
      return IM_COL32(48, 54, 66, 190);
  }
}

ImU32 OutcomeTextColor(Outcome out) {
  switch (out) {
    case Outcome::kCounterHit:
      return IM_COL32(255, 206, 72, 255);
    case Outcome::kHiCounterHit:
      return IM_COL32(255, 118, 56, 255);
    case Outcome::kStun:
      return IM_COL32(255, 170, 64, 255);
    case Outcome::kBlock:
      return IM_COL32(150, 208, 255, 255);
    case Outcome::kGuard:
      return IM_COL32(120, 224, 175, 255);
    case Outcome::kThrow:
      return IM_COL32(214, 162, 255, 255);
    case Outcome::kCounterThrow:
      return IM_COL32(255, 206, 72, 255);
    case Outcome::kHiCounterThrow:
      return IM_COL32(255, 118, 56, 255);
    case Outcome::kHold:
      return IM_COL32(118, 236, 152, 255);
    case Outcome::kCounterHold:
      return IM_COL32(255, 206, 72, 255);
    case Outcome::kHiCounterHold:
      return IM_COL32(255, 118, 56, 255);
    case Outcome::kWhiff:
      return IM_COL32(165, 174, 188, 230);
    case Outcome::kHit:
    case Outcome::kNone:
    default:
      return IM_COL32(236, 240, 246, 255);
  }
}

void FormatAdvantage(const FighterHud& f, char* buf, size_t n) {
  if (!f.has_advantage) {
    std::snprintf(buf, n, "--");
  } else if (f.advantage > 0) {
    std::snprintf(buf, n, f.advantage_at_least ? "+%d+" : "+%d", f.advantage);
  } else if (f.advantage < 0) {
    std::snprintf(buf, n, f.advantage_at_least ? "%d-" : "%d", f.advantage);
  } else {
    std::snprintf(buf, n, f.advantage_at_least ? "0+" : "0");
  }
}

void DrawShadowText(ImDrawList* draw, ImFont* font, float size, ImVec2 pos, ImU32 col,
                    const char* text, float alpha_mul) {
  if (!text || !text[0]) return;
  const ImU32 shadow = WithAlpha(IM_COL32(0, 0, 0, 190), alpha_mul);
  draw->AddText(font, size, ImVec2(pos.x + 1.0f, pos.y + 1.0f), shadow, text);
  draw->AddText(font, size, pos, WithAlpha(col, alpha_mul), text);
}

ImVec2 MeasureText(ImFont* font, float size, const char* text) {
  if (!text || !text[0]) return ImVec2(0.0f, size);
  return font->CalcTextSizeA(size, 10000.0f, 0.0f, text);
}

void DrawPill(ImDrawList* draw, ImFont* font, float font_size, ImVec2 pos, float min_w, float h,
              ImU32 bg, ImU32 text_col, const char* text, float rounding, float alpha_mul) {
  const ImVec2 ts = MeasureText(font, font_size, text);
  const float pad_x = font_size * 0.48f;
  const float w = std::max(min_w, ts.x + pad_x * 2.0f);
  draw->AddRectFilled(pos, ImVec2(pos.x + w, pos.y + h), WithAlpha(bg, alpha_mul), rounding);
  const ImVec2 tpos(pos.x + (w - ts.x) * 0.5f, pos.y + (h - ts.y) * 0.5f);
  DrawShadowText(draw, font, font_size, tpos, text_col, text, alpha_mul);
}

void DrawSimplePanel(ImDrawList* draw, ImFont* font, const FighterHud& f, int side, float x, float y,
                     float w, float h, float scale) {
  const float alpha_mul = (f.frames_since_update > 180u) ? 0.78f : 1.0f;
  const AdvTier tier = ClassifyAdvantage(f.has_advantage, f.advantage);
  const float rounding = 6.0f * scale;

  const ImVec2 p0(x, y);
  const ImVec2 p1(x + w, y + h);
  draw->AddRectFilled(p0, p1, WithAlpha(IM_COL32(14, 18, 26, 215), alpha_mul), rounding);
  draw->AddRect(p0, p1, WithAlpha(IM_COL32(255, 255, 255, 48), alpha_mul), rounding, 0, 1.0f);

  // Thin top accent strip colored by advantage state.
  const float accent_h = std::max(2.0f, 3.0f * scale);
  draw->AddRectFilled(p0, ImVec2(p1.x, p0.y + accent_h),
                      WithAlpha(AdvantageAccentColor(tier), alpha_mul), rounding,
                      ImDrawFlags_RoundCornersTop);

  const float pad_x = 10.0f * scale;
  const float main_font = 17.0f * scale;
  const float sub_font = 14.0f * scale;
  const float pill_h = h - 14.0f * scale;
  const float pill_y = y + (h - pill_h) * 0.5f + accent_h * 0.35f;

  // Player tag (P1 / P2)
  const char* tag = (side == 0) ? "P1" : "P2";
  const ImU32 tag_bg = (side == 0) ? IM_COL32(36, 114, 200, 225) : IM_COL32(198, 56, 82, 225);
  const float tag_w = 32.0f * scale;
  DrawPill(draw, font, sub_font, ImVec2(x + pad_x, pill_y), tag_w, pill_h, tag_bg,
           IM_COL32(255, 255, 255, 255), tag, 4.0f * scale, alpha_mul);

  // Startup (e.g. i12)
  char start_buf[16];
  if (f.startup > 0u) {
    std::snprintf(start_buf, sizeof(start_buf), "i%u", unsigned(f.startup));
  } else {
    std::snprintf(start_buf, sizeof(start_buf), "i--");
  }
  const float start_x = x + pad_x + tag_w + 10.0f * scale;
  const ImVec2 start_sz = MeasureText(font, main_font, start_buf);
  DrawShadowText(draw, font, main_font, ImVec2(start_x, pill_y + (pill_h - start_sz.y) * 0.5f),
                 IM_COL32(232, 238, 246, 255), start_buf, alpha_mul);

  // Advantage badge (blue + / red - / white 0)
  char adv_buf[16];
  FormatAdvantage(f, adv_buf, sizeof(adv_buf));
  const float adv_x = start_x + 48.0f * scale;
  const float adv_w = 54.0f * scale;
  DrawPill(draw, font, main_font, ImVec2(adv_x, pill_y), adv_w, pill_h, AdvantageBadgeBg(tier),
           AdvantageTextColor(tier), adv_buf, 4.0f * scale, alpha_mul);

  // Compact outcome tag
  const char* out_txt = OutcomeText(f.outcome, /*compact=*/true);
  if (out_txt[0] != '\0') {
    const float out_x = adv_x + adv_w + 10.0f * scale;
    const ImVec2 out_sz = MeasureText(font, sub_font, out_txt);
    DrawShadowText(draw, font, sub_font, ImVec2(out_x, pill_y + (pill_h - out_sz.y) * 0.5f),
                   OutcomeTextColor(f.outcome), out_txt, alpha_mul);
  }
}

void DrawDetailedPanel(ImDrawList* draw, ImFont* font, const FighterHud& f, int side, float x,
                       float y, float w, float h, float scale) {
  const float alpha_mul = (f.frames_since_update > 180u) ? 0.80f : 1.0f;
  const AdvTier tier = ClassifyAdvantage(f.has_advantage, f.advantage);
  const float rounding = 7.0f * scale;

  const ImVec2 p0(x, y);
  const ImVec2 p1(x + w, y + h);
  draw->AddRectFilled(p0, p1, WithAlpha(IM_COL32(13, 17, 25, 222), alpha_mul), rounding);
  draw->AddRect(p0, p1, WithAlpha(IM_COL32(255, 255, 255, 52), alpha_mul), rounding, 0, 1.0f);

  const float accent_h = std::max(2.5f, 3.5f * scale);
  draw->AddRectFilled(p0, ImVec2(p1.x, p0.y + accent_h),
                      WithAlpha(AdvantageAccentColor(tier), alpha_mul), rounding,
                      ImDrawFlags_RoundCornersTop);

  const float pad_x = 12.0f * scale;
  const float inner_y = y + accent_h + 6.0f * scale;
  const float row_h = (h - accent_h - 12.0f * scale) / 3.0f;

  const float label_font = 13.0f * scale;
  const float value_font = 15.5f * scale;
  const float adv_font = 18.5f * scale;
  const ImU32 dim_col = IM_COL32(162, 174, 192, 240);
  const ImU32 bright_col = IM_COL32(240, 244, 250, 255);

  // ---- Row 1: Player tag + Startup + (S / A / R) + Hit Level pill ----
  {
    const float r1_y = inner_y;
    const char* tag = (side == 0) ? "P1" : "P2";
    const ImU32 tag_bg = (side == 0) ? IM_COL32(36, 114, 200, 230) : IM_COL32(198, 56, 82, 230);
    const float tag_w = 30.0f * scale;
    const float pill_h = row_h - 4.0f * scale;
    DrawPill(draw, font, label_font, ImVec2(x + pad_x, r1_y + 2.0f * scale), tag_w, pill_h, tag_bg,
             IM_COL32(255, 255, 255, 255), tag, 4.0f * scale, alpha_mul);

    char start_buf[48];
    if (f.has_breakdown) {
      std::snprintf(start_buf, sizeof(start_buf), "START %uf  (%u/%u/%u)", unsigned(f.startup),
                    unsigned(f.startup), unsigned(f.active_frames), unsigned(f.recovery));
    } else if (f.startup > 0u) {
      std::snprintf(start_buf, sizeof(start_buf), "START %uf", unsigned(f.startup));
    } else {
      std::snprintf(start_buf, sizeof(start_buf), "START --");
    }
    const ImVec2 st_sz = MeasureText(font, value_font, start_buf);
    DrawShadowText(draw, font, value_font,
                   ImVec2(x + pad_x + tag_w + 10.0f * scale, r1_y + (row_h - st_sz.y) * 0.5f),
                   bright_col, start_buf, alpha_mul);

    const char* lvl_txt = HitLevelText(f.hit_level);
    const float lvl_w = 58.0f * scale;
    DrawPill(draw, font, label_font, ImVec2(p1.x - pad_x - lvl_w, r1_y + 2.0f * scale), lvl_w,
             pill_h, HitLevelBg(f.hit_level), IM_COL32(255, 255, 255, 255), lvl_txt, 4.0f * scale,
             alpha_mul);
  }

  // Subtle horizontal divider between Row 1 and Row 2.
  draw->AddLine(ImVec2(x + pad_x, inner_y + row_h), ImVec2(p1.x - pad_x, inner_y + row_h),
                WithAlpha(IM_COL32(255, 255, 255, 24), alpha_mul), 1.0f);

  // ---- Row 2: ADV badge + Outcome + Damage / Combo ----
  {
    const float r2_y = inner_y + row_h;
    const ImVec2 lbl_sz = MeasureText(font, label_font, "ADV");
    DrawShadowText(draw, font, label_font,
                   ImVec2(x + pad_x, r2_y + (row_h - lbl_sz.y) * 0.5f), dim_col, "ADV", alpha_mul);

    char adv_buf[16];
    FormatAdvantage(f, adv_buf, sizeof(adv_buf));
    const float adv_x = x + pad_x + 36.0f * scale;
    const float adv_w = 60.0f * scale;
    const float adv_h = row_h - 3.0f * scale;
    DrawPill(draw, font, adv_font, ImVec2(adv_x, r2_y + 1.5f * scale), adv_w, adv_h,
             AdvantageBadgeBg(tier), AdvantageTextColor(tier), adv_buf, 4.5f * scale, alpha_mul);

    const char* out_txt = OutcomeText(f.outcome, /*compact=*/false);
    if (out_txt[0] != '\0') {
      const ImVec2 osz = MeasureText(font, value_font, out_txt);
      DrawShadowText(draw, font, value_font,
                     ImVec2(adv_x + adv_w + 10.0f * scale, r2_y + (row_h - osz.y) * 0.5f),
                     OutcomeTextColor(f.outcome), out_txt, alpha_mul);
    }

    char dmg_buf[32];
    if (f.combo_hits > 1u && f.combo_damage > 0u) {
      std::snprintf(dmg_buf, sizeof(dmg_buf), "%u HIT  %u", unsigned(f.combo_hits),
                    unsigned(f.combo_damage));
    } else if (f.last_damage > 0u) {
      std::snprintf(dmg_buf, sizeof(dmg_buf), "DMG %u", unsigned(f.last_damage));
    } else {
      dmg_buf[0] = '\0';
    }
    if (dmg_buf[0] != '\0') {
      const ImVec2 dsz = MeasureText(font, label_font, dmg_buf);
      DrawShadowText(draw, font, label_font,
                     ImVec2(p1.x - pad_x - dsz.x, r2_y + (row_h - dsz.y) * 0.5f),
                     IM_COL32(255, 215, 130, 245), dmg_buf, alpha_mul);
    }
  }

  // Subtle horizontal divider between Row 2 and Row 3.
  draw->AddLine(ImVec2(x + pad_x, inner_y + row_h * 2.0f),
                ImVec2(p1.x - pad_x, inner_y + row_h * 2.0f),
                WithAlpha(IM_COL32(255, 255, 255, 24), alpha_mul), 1.0f);

  // ---- Row 3: Action State + Posture ----
  {
    const float r3_y = inner_y + row_h * 2.0f;
    char state_buf[48];
    std::snprintf(state_buf, sizeof(state_buf), "STATE  %s", ActionStateText(f.action_state));
    const ImVec2 ssz = MeasureText(font, label_font, state_buf);
    DrawShadowText(draw, font, label_font,
                   ImVec2(x + pad_x, r3_y + (row_h - ssz.y) * 0.5f), dim_col, state_buf,
                   alpha_mul);

    const char* post_txt = PostureText(f.posture);
    const ImVec2 psz = MeasureText(font, label_font, post_txt);
    DrawShadowText(draw, font, label_font,
                   ImVec2(p1.x - pad_x - psz.x, r3_y + (row_h - psz.y) * 0.5f),
                   IM_COL32(204, 214, 228, 240), post_txt, alpha_mul);
  }
}

void DrawDistanceBox(ImDrawList* draw, ImFont* font, float distance, float cx, float bottom_y,
                     float w, float h, float scale) {
  const float rounding = 6.0f * scale;
  const ImVec2 p0(cx - w * 0.5f, bottom_y - h);
  const ImVec2 p1(cx + w * 0.5f, bottom_y);
  draw->AddRectFilled(p0, p1, IM_COL32(13, 17, 25, 212), rounding);
  draw->AddRect(p0, p1, IM_COL32(255, 255, 255, 48), rounding, 0, 1.0f);

  const float lbl_font = 11.5f * scale;
  const float val_font = 16.5f * scale;
  const ImVec2 lsz = MeasureText(font, lbl_font, "DIST");
  DrawShadowText(draw, font, lbl_font, ImVec2(cx - lsz.x * 0.5f, p0.y + 5.0f * scale),
                 IM_COL32(158, 170, 188, 240), "DIST", 1.0f);

  char buf[24];
  std::snprintf(buf, sizeof(buf), "%.2fm", distance);
  const ImVec2 vsz = MeasureText(font, val_font, buf);
  DrawShadowText(draw, font, val_font,
                 ImVec2(cx - vsz.x * 0.5f, p0.y + h * 0.44f + (h * 0.52f - vsz.y) * 0.5f),
                 IM_COL32(242, 246, 252, 255), buf, 1.0f);
}

}  // namespace

FrameDataOverlayDialog::FrameDataOverlayDialog(rex::ui::IUISystem* ui)
    : doa4::ui::ImGuiDialog(ui) {}

void FrameDataOverlayDialog::OnDraw(ImGuiIO& io) {
  if (io.DisplaySize.x <= 0.0f || io.DisplaySize.y <= 0.0f) return;

  const DisplayMode mode = runtime::GetMode();
  if (mode == DisplayMode::kOff) return;

  const HudSnapshot snap = runtime::ReadSnapshot();
  if (!snap.active) return;

  // Align to the centered 16:9 / 4:3 HUD rect (matching DOA4's own native HUD on 21:9/32:9 ultrawide).
  const bool center_hud = (doa4::ultrawide::Running() != doa4::ultrawide::Aspect::k16x9) ||
                          rex::cvar::Query<bool>("present_letterbox");
  const hitboxes::Viewport rect = hitboxes::ComputePresentViewport(
      io.DisplaySize.x, io.DisplaySize.y, snap.aspect, center_hud);
  if (rect.width <= 0.0f || rect.height <= 0.0f) return;

  ImFont* font = ImGui::GetFont();
  if (!font) return;

  const float scale = std::clamp(rect.height / 720.0f, 0.70f, 2.25f);
  const float margin_x = rect.width * 0.025f;
  // Lift panels slightly above DOA4's native bottom command/move bar in Sparring & Command Training.
  const float bottom_margin = rect.height * (snap.in_sparring ? 0.11f : 0.025f);
  const float bottom_y = rect.y + rect.height - bottom_margin;

  ImDrawList* draw = ImGui::GetBackgroundDrawList();
  draw->PushClipRect(ImVec2(rect.x, rect.y), ImVec2(rect.x + rect.width, rect.y + rect.height),
                     true);

  if (mode == DisplayMode::kSimple) {
    const float panel_w = std::min(258.0f * scale, rect.width * 0.36f);
    const float panel_h = 40.0f * scale;
    const float y = bottom_y - panel_h;
    DrawSimplePanel(draw, font, snap.fighters[0], 0, rect.x + margin_x, y, panel_w, panel_h, scale);
    DrawSimplePanel(draw, font, snap.fighters[1], 1, rect.x + rect.width - margin_x - panel_w, y,
                    panel_w, panel_h, scale);
  } else {
    const float dist_w = std::min(88.0f * scale, rect.width * 0.10f);
    const float gap = 12.0f * scale;
    const float max_side_w = (rect.width - margin_x * 2.0f - dist_w - gap * 2.0f) * 0.5f;
    const float panel_w = std::min(346.0f * scale, std::max(210.0f * scale, max_side_w));
    const float panel_h = 92.0f * scale;
    const float y = bottom_y - panel_h;

    DrawDetailedPanel(draw, font, snap.fighters[0], 0, rect.x + margin_x, y, panel_w, panel_h,
                      scale);
    DrawDetailedPanel(draw, font, snap.fighters[1], 1, rect.x + rect.width - margin_x - panel_w, y,
                      panel_w, panel_h, scale);
    DrawDistanceBox(draw, font, snap.distance, rect.x + rect.width * 0.5f, bottom_y, dist_w,
                    50.0f * scale, scale);
  }

  draw->PopClipRect();
}

}  // namespace doa4
