// Local-only live DOA4 frame data overlay (Simple & Detailed modes), using a clean,
// translucent, borderless layout with crisp shadowed typography and color-coded frame advantage.

#include "doa4_frame_data_overlay.h"

#include <imgui.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <system_error>

#include "doa4_frame_data.h"
#include "doa4_frame_data_runtime.h"
#include "doa4_hitboxes.h"
#include "doa4_ultrawide.h"
#include "net/np_session.h"
#include "retail/rpo_live.h"

namespace doa4 {

namespace {

using namespace doa4::frame_data;

constexpr float kHudFontBakedPx = 36.0f;
ImFont* g_fd_font_bold = nullptr;
ImFont* g_fd_font_reg = nullptr;

ImU32 ColA(uint8_t r, uint8_t g, uint8_t b, float a) {
  const int ai = std::clamp(int(std::lround(a * 255.0f)), 0, 255);
  return IM_COL32(r, g, b, ai);
}

ImU32 WithAlpha(ImU32 col, float alpha_mul) {
  const uint32_t a = (col >> IM_COL32_A_SHIFT) & 0xFFu;
  const uint32_t na =
      static_cast<uint32_t>(std::clamp(std::lround(float(a) * alpha_mul), 0L, 255L));
  return (col & ~(0xFFu << IM_COL32_A_SHIFT)) | (na << IM_COL32_A_SHIFT);
}

struct AdvColors {
  ImU32 text;      // Main advantage number color
  ImU32 wash;      // Soft translucent highlight wash behind advantage cell/row
  ImU32 hairline;  // Thin 2px top accent hairline
};

AdvColors AdvantageColors(AdvTier tier) {
  switch (tier) {
    case AdvTier::kPlus:
      // Bright Tekken/DOA blue (+)
      return {IM_COL32(96, 188, 255, 255), IM_COL32(36, 128, 235, 68),
              IM_COL32(82, 178, 255, 215)};
    case AdvTier::kMinusSafe:
      // Warm amber-orange (-1..-4)
      return {IM_COL32(255, 176, 86, 255), IM_COL32(214, 118, 36, 56),
              IM_COL32(242, 152, 66, 195)};
    case AdvTier::kMinusThrowPunish:
      // Crimson red (-5..-8, throw punishable)
      return {IM_COL32(255, 102, 92, 255), IM_COL32(214, 48, 44, 68),
              IM_COL32(242, 74, 68, 215)};
    case AdvTier::kMinusJabPunish:
      // Vivid alert red (-9+, strike punishable)
      return {IM_COL32(255, 76, 84, 255), IM_COL32(226, 28, 42, 82),
              IM_COL32(255, 58, 68, 235)};
    case AdvTier::kNeutral:
    default:
      // Crisp neutral white / subtle silver hairline
      return {IM_COL32(236, 240, 246, 255), IM_COL32(255, 255, 255, 0),
              IM_COL32(210, 222, 238, 86)};
  }
}

ImU32 HitLevelTextColor(HitLevel lvl) {
  switch (lvl) {
    case HitLevel::kHigh:
      return IM_COL32(255, 122, 162, 255);
    case HitLevel::kMid:
      return IM_COL32(255, 198, 76, 255);
    case HitLevel::kLow:
      return IM_COL32(84, 206, 240, 255);
    case HitLevel::kThrow:
      return IM_COL32(204, 146, 255, 255);
    case HitLevel::kHold:
      return IM_COL32(102, 232, 148, 255);
    case HitLevel::kDown:
      return IM_COL32(174, 188, 208, 245);
    case HitLevel::kNone:
    default:
      return IM_COL32(150, 162, 180, 190);
  }
}

ImU32 OutcomeTextColor(Outcome out) {
  switch (out) {
    case Outcome::kPunish:
      return IM_COL32(92, 244, 212, 255);  // Crisp Punish mint-cyan
    case Outcome::kCounterHit:
    case Outcome::kCounterThrow:
    case Outcome::kCounterHold:
      return IM_COL32(255, 214, 90, 255);
    case Outcome::kHiCounterHit:
    case Outcome::kHiCounterThrow:
    case Outcome::kHiCounterHold:
      return IM_COL32(255, 126, 68, 255);
    case Outcome::kStun:
      return IM_COL32(255, 182, 82, 255);
    case Outcome::kBlock:
      return IM_COL32(158, 214, 255, 255);
    case Outcome::kGuard:
      return IM_COL32(138, 232, 190, 255);
    case Outcome::kThrow:
      return IM_COL32(216, 166, 255, 255);
    case Outcome::kHold:
      return IM_COL32(128, 236, 166, 255);
    case Outcome::kWhiff:
      return IM_COL32(168, 178, 194, 215);
    case Outcome::kHit:
    case Outcome::kNone:
    default:
      return IM_COL32(238, 242, 248, 255);
  }
}

void FormatAdvantage(const FighterHud& f, char* buf, size_t n) {
  if (!f.has_advantage) {
    std::snprintf(buf, n, "--");
    return;
  }
  const char* suf = AdvantageSuffixText(f.advantage_suffix);
  if (f.advantage > 0) {
    std::snprintf(buf, n, f.advantage_at_least ? "+%d%s+" : "+%d%s", f.advantage, suf);
  } else if (f.advantage < 0) {
    std::snprintf(buf, n, f.advantage_at_least ? "%d%s-" : "%d%s", f.advantage, suf);
  } else {
    std::snprintf(buf, n, f.advantage_at_least ? "0%s+" : "0%s", suf);
  }
}

void FormatUpper(const char* src, char* dst, size_t n) {
  if (!dst || n == 0) return;
  size_t i = 0;
  for (; src && src[i] != '\0' && i + 1 < n; ++i) {
    dst[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(src[i])));
  }
  dst[i] = '\0';
}

float MeasureTrackedWidth(ImFont* font, float size, const char* text, float tracking) {
  if (!text || !text[0]) return 0.0f;
  if (tracking <= 0.01f) {
    return font->CalcTextSizeA(size, 10000.0f, 0.0f, text).x;
  }
  const size_t len = std::strlen(text);
  float w = 0.0f;
  for (size_t i = 0; i < len; ++i) {
    char ch[2] = {text[i], '\0'};
    w += font->CalcTextSizeA(size, 10000.0f, 0.0f, ch, ch + 1).x;
    if (i + 1 < len) w += tracking;
  }
  return w;
}

// Crisp shadowed/outlined text so translucent panels stay effortlessly readable over bright stages.
void DrawHudText(ImDrawList* draw, ImFont* font, float size, ImVec2 pos, ImU32 col,
                 const char* text, float tracking, float alpha_mul) {
  if (!text || !text[0]) return;
  const float x0 = std::floor(pos.x);
  const float y0 = std::floor(pos.y);
  const ImU32 halo = ColA(0, 0, 0, 0.52f * alpha_mul);
  const ImU32 drop = ColA(0, 0, 0, 0.85f * alpha_mul);
  const ImU32 fg = WithAlpha(col, alpha_mul);

  const auto emit = [&](float gx, float gy, const char* begin, const char* end) {
    draw->AddText(font, size, ImVec2(gx - 0.8f, gy), halo, begin, end);
    draw->AddText(font, size, ImVec2(gx + 0.8f, gy), halo, begin, end);
    draw->AddText(font, size, ImVec2(gx, gy - 0.8f), halo, begin, end);
    draw->AddText(font, size, ImVec2(gx + 1.0f, gy + 1.2f), drop, begin, end);
    draw->AddText(font, size, ImVec2(gx, gy), fg, begin, end);
  };

  if (tracking <= 0.01f) {
    emit(x0, y0, text, nullptr);
    return;
  }

  const size_t len = std::strlen(text);
  float cx = x0;
  for (size_t i = 0; i < len; ++i) {
    char ch[2] = {text[i], '\0'};
    emit(cx, y0, ch, ch + 1);
    cx += font->CalcTextSizeA(size, 10000.0f, 0.0f, ch, ch + 1).x + tracking;
  }
}

// Lightweight, borderless semi-transparent Tekken 8-style backdrop with a subtle 2px top accent.
void DrawTranslucentBackdrop(ImDrawList* draw, float x, float y, float w, float h, int side,
                             ImU32 top_hairline, float alpha_mul) {
  const float x0 = std::floor(x);
  const float y0 = std::floor(y);
  const float x1 = std::ceil(x + w);
  const float y1 = std::ceil(y + h);

  // Semi-transparent dark tint (~46%..56% opacity), tapering slightly toward the center of screen
  // so it blends smoothly over the stage with no hard outer box border.
  const ImU32 dark_outer = ColA(6, 10, 16, 0.56f * alpha_mul);
  const ImU32 dark_inner = ColA(6, 10, 16, 0.42f * alpha_mul);
  const ImU32 col_l = (side == 0) ? dark_outer : dark_inner;
  const ImU32 col_r = (side == 0) ? dark_inner : dark_outer;
  draw->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, y1), col_l, col_r, col_r, col_l);

  // Thin 2px top accent hairline (fades gently toward center).
  const ImU32 line_strong = WithAlpha(top_hairline, alpha_mul);
  const ImU32 line_soft = WithAlpha(top_hairline, 0.28f * alpha_mul);
  const ImU32 hl_l = (side == 0) ? line_strong : line_soft;
  const ImU32 hl_r = (side == 0) ? line_soft : line_strong;
  draw->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, y0 + 2.0f), hl_l, hl_r, hl_r, hl_l);
}

void DrawSimplePanel(ImDrawList* draw, ImFont* bold_font, ImFont* reg_font, const FighterHud& f,
                     int side, float x, float y, float w, float h, float scale) {
  const float alpha_mul = (f.frames_since_update > 180u) ? 0.72f : 1.0f;
  const AdvTier tier = ClassifyAdvantage(f.has_advantage, f.advantage);
  const AdvColors adv_col = AdvantageColors(tier);

  DrawTranslucentBackdrop(draw, x, y, w, h, side, adv_col.hairline, alpha_mul);

  const float x0 = std::floor(x);
  const float y0 = std::floor(y);
  const float pad_x = 10.0f * scale;
  const float cy_base = y0 + 2.0f;
  const float inner_h = h - 2.0f;

  const float tag_font = 13.5f * scale;
  const float start_font = 15.5f * scale;
  const float adv_font = 18.0f * scale;
  const float out_font = 13.5f * scale;

  // Clean colored P1 / P2 label (no opaque box).
  const char* tag = (side == 0) ? "P1" : "P2";
  const ImU32 tag_col = (side == 0) ? IM_COL32(104, 186, 255, 255) : IM_COL32(255, 110, 124, 255);
  const float tag_h = bold_font->CalcTextSizeA(tag_font, 10000.0f, 0.0f, tag).y;
  DrawHudText(draw, bold_font, tag_font, ImVec2(x0 + pad_x, cy_base + (inner_h - tag_h) * 0.5f),
              tag_col, tag, 0.6f * scale, alpha_mul);

  // Subtle vertical tick between P1/P2 and startup.
  const float sep_x = std::floor(x0 + pad_x + 26.0f * scale);
  draw->AddLine(ImVec2(sep_x, cy_base + 7.0f * scale),
                ImVec2(sep_x, cy_base + inner_h - 7.0f * scale),
                ColA(220, 232, 248, 0.22f * alpha_mul), 1.0f);

  // Startup (e.g. i12)
  char start_buf[16];
  if (f.startup > 0u) {
    std::snprintf(start_buf, sizeof(start_buf), "i%u", unsigned(f.startup));
  } else {
    std::snprintf(start_buf, sizeof(start_buf), "i--");
  }
  const float start_x = sep_x + 10.0f * scale;
  const float start_h = bold_font->CalcTextSizeA(start_font, 10000.0f, 0.0f, start_buf).y;
  DrawHudText(draw, bold_font, start_font,
              ImVec2(start_x, cy_base + (inner_h - start_h) * 0.5f), IM_COL32(238, 242, 248, 255),
              start_buf, 0.35f * scale, alpha_mul);

  // Soft translucent highlight cell behind the advantage number (blue/red only when non-zero).
  char adv_buf[16];
  FormatAdvantage(f, adv_buf, sizeof(adv_buf));
  const float adv_x = start_x + 42.0f * scale;
  const float adv_tw = MeasureTrackedWidth(bold_font, adv_font, adv_buf, 0.4f * scale);
  const float adv_th = bold_font->CalcTextSizeA(adv_font, 10000.0f, 0.0f, adv_buf).y;
  const float adv_cell_w = std::max(50.0f * scale, std::ceil(adv_tw + 14.0f * scale));
  if (tier != AdvTier::kNeutral) {
    draw->AddRectFilled(ImVec2(std::floor(adv_x), cy_base + 2.0f),
                        ImVec2(std::ceil(adv_x + adv_cell_w), y0 + h - 2.0f),
                        WithAlpha(adv_col.wash, alpha_mul));
  }
  DrawHudText(draw, bold_font, adv_font,
              ImVec2(adv_x + (adv_cell_w - adv_tw) * 0.5f, cy_base + (inner_h - adv_th) * 0.5f),
              adv_col.text, adv_buf, 0.4f * scale, alpha_mul);

  // Compact uppercase outcome label anchored dynamically past the advantage cell.
  const char* out_txt = OutcomeText(f.outcome, /*compact=*/true);
  if (out_txt[0] != '\0') {
    const float out_x = adv_x + adv_cell_w + 10.0f * scale;
    const float out_h = reg_font->CalcTextSizeA(out_font, 10000.0f, 0.0f, out_txt).y;
    DrawHudText(draw, bold_font, out_font, ImVec2(out_x, cy_base + (inner_h - out_h) * 0.5f),
                OutcomeTextColor(f.outcome), out_txt, 0.55f * scale, alpha_mul);
  }
}

void DrawDetailedPanel(ImDrawList* draw, ImFont* bold_font, ImFont* reg_font, const FighterHud& f,
                       int side, float x, float y, float w, float h, float scale) {
  const float alpha_mul = (f.frames_since_update > 180u) ? 0.74f : 1.0f;
  const AdvTier tier = ClassifyAdvantage(f.has_advantage, f.advantage);
  const AdvColors adv_col = AdvantageColors(tier);

  DrawTranslucentBackdrop(draw, x, y, w, h, side, adv_col.hairline, alpha_mul);

  const float x0 = std::floor(x);
  const float x1 = std::ceil(x + w);
  const float pad_x = 11.0f * scale;
  const float inner_y = std::floor(y + 3.0f);
  const float row_h = (h - 5.0f) / 3.0f;

  const float lbl_font = 11.5f * scale;
  const float val_font = 14.5f * scale;
  const float adv_font = 18.0f * scale;
  const ImU32 lbl_col = IM_COL32(176, 190, 210, 232);
  const ImU32 bright_col = IM_COL32(244, 247, 252, 255);
  const ImU32 sub_col = IM_COL32(204, 216, 232, 230);

  // ---- Row 1: P1/P2 + STARTUP + (S/A/R) + colored Hit Level text ----
  {
    const float r1_y = inner_y;
    const char* tag = (side == 0) ? "P1" : "P2";
    const ImU32 tag_col = (side == 0) ? IM_COL32(104, 186, 255, 255) : IM_COL32(255, 110, 124, 255);
    const float tag_h = bold_font->CalcTextSizeA(13.0f * scale, 10000.0f, 0.0f, tag).y;
    DrawHudText(draw, bold_font, 13.0f * scale,
                ImVec2(x0 + pad_x, r1_y + (row_h - tag_h) * 0.5f), tag_col, tag, 0.6f * scale,
                alpha_mul);

    const float st_x = x0 + pad_x + 30.0f * scale;
    const float lbl_h = reg_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, "STARTUP").y;
    DrawHudText(draw, reg_font, lbl_font, ImVec2(st_x, r1_y + (row_h - lbl_h) * 0.5f), lbl_col,
                "STARTUP", 0.65f * scale, alpha_mul);
    const float lbl_w = MeasureTrackedWidth(reg_font, lbl_font, "STARTUP", 0.65f * scale);

    char start_num[24];
    if (f.startup > 0u) {
      std::snprintf(start_num, sizeof(start_num), "%uf", unsigned(f.startup));
    } else {
      std::snprintf(start_num, sizeof(start_num), "--");
    }
    const float num_x = st_x + lbl_w + 8.0f * scale;
    const float num_h = bold_font->CalcTextSizeA(val_font, 10000.0f, 0.0f, start_num).y;
    DrawHudText(draw, bold_font, val_font, ImVec2(num_x, r1_y + (row_h - num_h) * 0.5f), bright_col,
                start_num, 0.4f * scale, alpha_mul);

    if (f.has_breakdown) {
      char brk_buf[40];
      if (f.total_frames > 0u) {
        std::snprintf(brk_buf, sizeof(brk_buf), "(%u/%u/%u  %uT)", unsigned(f.startup),
                      unsigned(f.active_frames), unsigned(f.recovery), unsigned(f.total_frames));
      } else {
        std::snprintf(brk_buf, sizeof(brk_buf), "(%u/%u/%u)", unsigned(f.startup),
                      unsigned(f.active_frames), unsigned(f.recovery));
      }
      const float num_w = MeasureTrackedWidth(bold_font, val_font, start_num, 0.4f * scale);
      const float brk_h = reg_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, brk_buf).y;
      DrawHudText(draw, reg_font, lbl_font,
                  ImVec2(num_x + num_w + 7.0f * scale, r1_y + (row_h - brk_h) * 0.5f), sub_col,
                  brk_buf, 0.25f * scale, alpha_mul);
    }

    const char* lvl_txt = HitLevelText(f.hit_level);
    const float lvl_w = MeasureTrackedWidth(bold_font, lbl_font, lvl_txt, 0.7f * scale);
    const float lvl_h = bold_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, lvl_txt).y;
    DrawHudText(draw, bold_font, lbl_font,
                ImVec2(x1 - pad_x - lvl_w, r1_y + (row_h - lvl_h) * 0.5f),
                HitLevelTextColor(f.hit_level), lvl_txt, 0.7f * scale, alpha_mul);
  }

  // Ultra-subtle divider between Row 1 and Row 2.
  const float div1_y = std::floor(inner_y + row_h);
  draw->AddLine(ImVec2(x0 + pad_x, div1_y), ImVec2(x1 - pad_x, div1_y),
                ColA(225, 236, 250, 0.16f * alpha_mul), 1.0f);

  // ---- Row 2: Soft translucent advantage highlight row + large colored ADV + Outcome + Damage ----
  {
    const float r2_y = inner_y + row_h;

    // Subtle translucent blue/red wash across the advantage row (like Tekken 8's frame advantage bar).
    if (tier != AdvTier::kNeutral) {
      const ImU32 w_strong = WithAlpha(adv_col.wash, alpha_mul);
      const ImU32 w_soft = WithAlpha(adv_col.wash, 0.25f * alpha_mul);
      const ImU32 wl = (side == 0) ? w_strong : w_soft;
      const ImU32 wr = (side == 0) ? w_soft : w_strong;
      draw->AddRectFilledMultiColor(ImVec2(x0, std::floor(r2_y + 1.0f)),
                                    ImVec2(x1, std::floor(r2_y + row_h)), wl, wr, wr, wl);
    }

    const float lbl_h = reg_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, "ADV").y;
    DrawHudText(draw, reg_font, lbl_font, ImVec2(x0 + pad_x, r2_y + (row_h - lbl_h) * 0.5f),
                lbl_col, "ADV", 0.75f * scale, alpha_mul);

    char adv_buf[16];
    FormatAdvantage(f, adv_buf, sizeof(adv_buf));
    const float adv_x = x0 + pad_x + 36.0f * scale;
    const float adv_tw = MeasureTrackedWidth(bold_font, adv_font, adv_buf, 0.45f * scale);
    const float adv_th = bold_font->CalcTextSizeA(adv_font, 10000.0f, 0.0f, adv_buf).y;
    const float adv_slot_w = std::max(46.0f * scale, adv_tw);
    DrawHudText(draw, bold_font, adv_font, ImVec2(adv_x, r2_y + (row_h - adv_th) * 0.5f),
                adv_col.text, adv_buf, 0.45f * scale, alpha_mul);

    const char* out_txt = OutcomeText(f.outcome, /*compact=*/false);
    float after_out_x = adv_x + adv_slot_w + 10.0f * scale;
    if (out_txt[0] != '\0') {
      const float osz_y = bold_font->CalcTextSizeA(val_font, 10000.0f, 0.0f, out_txt).y;
      DrawHudText(draw, bold_font, val_font,
                  ImVec2(after_out_x, r2_y + (row_h - osz_y) * 0.5f),
                  OutcomeTextColor(f.outcome), out_txt, 0.55f * scale, alpha_mul);
      after_out_x += MeasureTrackedWidth(bold_font, val_font, out_txt, 0.55f * scale) + 8.0f * scale;
    }

    // Late-active meaty hit indicator (e.g. "+1M" when connecting on active frame 2).
    if (f.hit_active_frame > 1u) {
      char meaty_buf[12];
      std::snprintf(meaty_buf, sizeof(meaty_buf), "+%uM", unsigned(f.hit_active_frame - 1u));
      const float mh = bold_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, meaty_buf).y;
      DrawHudText(draw, bold_font, lbl_font, ImVec2(after_out_x, r2_y + (row_h - mh) * 0.5f),
                  IM_COL32(255, 204, 112, 245), meaty_buf, 0.35f * scale, alpha_mul);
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
      const float dw = MeasureTrackedWidth(bold_font, lbl_font, dmg_buf, 0.45f * scale);
      const float dh = bold_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, dmg_buf).y;
      DrawHudText(draw, bold_font, lbl_font, ImVec2(x1 - pad_x - dw, r2_y + (row_h - dh) * 0.5f),
                  IM_COL32(255, 218, 128, 250), dmg_buf, 0.45f * scale, alpha_mul);
    }
  }

  // Ultra-subtle divider between Row 2 and Row 3.
  const float div2_y = std::floor(inner_y + row_h * 2.0f);
  draw->AddLine(ImVec2(x0 + pad_x, div2_y), ImVec2(x1 - pad_x, div2_y),
                ColA(225, 236, 250, 0.16f * alpha_mul), 1.0f);

  // ---- Row 3: STATE + Posture ----
  {
    const float r3_y = inner_y + row_h * 2.0f;
    const float lbl_h = reg_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, "STATE").y;
    DrawHudText(draw, reg_font, lbl_font, ImVec2(x0 + pad_x, r3_y + (row_h - lbl_h) * 0.5f),
                lbl_col, "STATE", 0.7f * scale, alpha_mul);
    const float slw = MeasureTrackedWidth(reg_font, lbl_font, "STATE", 0.7f * scale);

    char st_upper[32];
    FormatUpper(ActionStateText(f.action_state), st_upper, sizeof(st_upper));
    const float sth = bold_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, st_upper).y;
    DrawHudText(draw, bold_font, lbl_font,
                ImVec2(x0 + pad_x + slw + 9.0f * scale, r3_y + (row_h - sth) * 0.5f),
                IM_COL32(228, 235, 245, 242), st_upper, 0.45f * scale, alpha_mul);

    const char* post_txt = PostureText(f.posture);
    const float pw = MeasureTrackedWidth(bold_font, lbl_font, post_txt, 0.65f * scale);
    const float ph = bold_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, post_txt).y;
    float right_cursor = x1 - pad_x - pw;
    DrawHudText(draw, bold_font, lbl_font, ImVec2(right_cursor, r3_y + (row_h - ph) * 0.5f),
                IM_COL32(204, 218, 236, 236), post_txt, 0.65f * scale, alpha_mul);

    // Compact DOA4 move property tags (TRK / GB / TC / TJ) right-aligned beside posture.
    struct PropTag {
      uint8_t bit;
      const char* text;
      ImU32 col;
    };
    static constexpr PropTag kTags[] = {
        {kMovePropLowCrush, "TJ", IM_COL32(138, 236, 152, 245)},
        {kMovePropHighCrush, "TC", IM_COL32(108, 214, 248, 245)},
        {kMovePropGuardBreak, "GB", IM_COL32(255, 190, 82, 245)},
        {kMovePropTracking, "TRK", IM_COL32(216, 168, 255, 245)},
    };
    for (const PropTag& t : kTags) {
      if ((f.move_props & t.bit) == 0u) continue;
      const float tw = MeasureTrackedWidth(bold_font, lbl_font, t.text, 0.55f * scale);
      const float th = bold_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, t.text).y;
      right_cursor -= (tw + 8.0f * scale);
      DrawHudText(draw, bold_font, lbl_font, ImVec2(right_cursor, r3_y + (row_h - th) * 0.5f),
                  t.col, t.text, 0.55f * scale, alpha_mul);
    }
  }
}

void DrawDistanceBox(ImDrawList* draw, ImFont* bold_font, ImFont* reg_font, float distance,
                     float cx, float bottom_y, float w, float h, float scale) {
  const float x0 = std::floor(cx - w * 0.5f);
  const float y0 = std::floor(bottom_y - h);
  const float x1 = std::ceil(x0 + w);
  const float y1 = std::ceil(y0 + h);

  // Subtle borderless translucent backing matching the side strips.
  draw->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), ColA(6, 10, 16, 0.46f));
  draw->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y0 + 1.5f), ColA(210, 222, 238, 0.34f));

  const float lbl_font = 10.5f * scale;
  const float val_font = 15.5f * scale;
  const float lw = MeasureTrackedWidth(reg_font, lbl_font, "DIST", 0.85f * scale);
  DrawHudText(draw, reg_font, lbl_font, ImVec2(cx - lw * 0.5f, y0 + 5.0f * scale),
              IM_COL32(176, 190, 210, 232), "DIST", 0.85f * scale, 1.0f);

  char buf[24];
  std::snprintf(buf, sizeof(buf), "%.2fm", distance);
  const float vw = MeasureTrackedWidth(bold_font, val_font, buf, 0.35f * scale);
  const float vh = bold_font->CalcTextSizeA(val_font, 10000.0f, 0.0f, buf).y;
  DrawHudText(draw, bold_font, val_font,
              ImVec2(cx - vw * 0.5f, y0 + h * 0.42f + (h * 0.52f - vh) * 0.5f),
              IM_COL32(244, 248, 254, 255), buf, 0.35f * scale, 1.0f);
}

}  // namespace

void AddFrameDataFonts(ImFontAtlas* atlas) {
  if (!atlas) return;
  static constexpr ImWchar kAsciiRanges[] = {0x0020, 0x007E, 0};

  static constexpr const char* kBoldCandidates[] = {
#if defined(_WIN32)
      "C:\\Windows\\Fonts\\arialbd.ttf",
      "C:\\Windows\\Fonts\\segoeuib.ttf",
      "C:\\Windows\\Fonts\\calibrib.ttf",
#else
      "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
      "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
      "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf",
#endif
  };
  static constexpr const char* kRegCandidates[] = {
#if defined(_WIN32)
      "C:\\Windows\\Fonts\\arial.ttf",
      "C:\\Windows\\Fonts\\segoeui.ttf",
      "C:\\Windows\\Fonts\\calibri.ttf",
#else
      "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
      "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
      "/usr/share/fonts/TTF/DejaVuSans.ttf",
#endif
  };

  std::error_code ec;
  for (const char* path : kBoldCandidates) {
    if (!std::filesystem::exists(path, ec)) continue;
    ImFontConfig cfg;
    cfg.OversampleH = 2;
    cfg.OversampleV = 2;
    cfg.PixelSnapH = true;
    g_fd_font_bold = atlas->AddFontFromFileTTF(path, kHudFontBakedPx, &cfg, kAsciiRanges);
    if (g_fd_font_bold) {
      REXLOG_INFO("[doa4][frame-data] bold font: {}", path);
      break;
    }
  }
  for (const char* path : kRegCandidates) {
    if (!std::filesystem::exists(path, ec)) continue;
    ImFontConfig cfg;
    cfg.OversampleH = 2;
    cfg.OversampleV = 2;
    cfg.PixelSnapH = true;
    g_fd_font_reg = atlas->AddFontFromFileTTF(path, kHudFontBakedPx, &cfg, kAsciiRanges);
    if (g_fd_font_reg) {
      REXLOG_INFO("[doa4][frame-data] regular font: {}", path);
      break;
    }
  }
  if (!g_fd_font_bold && !g_fd_font_reg) {
    REXLOG_INFO("[doa4][frame-data] fonts: default fallback");
  }
}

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

  ImFont* fallback = ImGui::GetFont();
  ImFont* bold_font = g_fd_font_bold ? g_fd_font_bold : fallback;
  ImFont* reg_font = g_fd_font_reg ? g_fd_font_reg : bold_font;
  if (!bold_font || !reg_font) return;

  const float scale = std::clamp(rect.height / 720.0f, 0.70f, 2.25f);
  const float margin_x = rect.width * 0.025f;
  // Lift panels cleanly above DOA4's native bottom input history / command bar in Sparring & Command Training.
  const float bottom_margin = rect.height * (snap.in_sparring ? 0.135f : 0.025f);
  const float bottom_y = rect.y + rect.height - bottom_margin;

  ImDrawList* draw = ImGui::GetBackgroundDrawList();
  draw->PushClipRect(ImVec2(rect.x, rect.y), ImVec2(rect.x + rect.width, rect.y + rect.height),
                     true);

  if (mode == DisplayMode::kSimple) {
    const bool online = doa4::rpo::live::Online() || doa4::np::Online();
    const SimplePanelLayout lay =
        ComputeSimplePanelLayout(rect.x, rect.y, rect.width, rect.height, scale, snap.in_sparring, online);
    DrawSimplePanel(draw, bold_font, reg_font, snap.fighters[0], 0, lay.p1_x, lay.y, lay.panel_w,
                    lay.panel_h, scale);
    DrawSimplePanel(draw, bold_font, reg_font, snap.fighters[1], 1, lay.p2_x, lay.y, lay.panel_w,
                    lay.panel_h, scale);
  } else {
    const float dist_w = std::min(82.0f * scale, rect.width * 0.10f);
    const float gap = 12.0f * scale;
    const float max_side_w = (rect.width - margin_x * 2.0f - dist_w - gap * 2.0f) * 0.5f;
    const float panel_w = std::min(352.0f * scale, std::max(216.0f * scale, max_side_w));
    const float panel_h = std::round(82.0f * scale);
    const float y = bottom_y - panel_h;

    DrawDetailedPanel(draw, bold_font, reg_font, snap.fighters[0], 0, rect.x + margin_x, y, panel_w,
                      panel_h, scale);
    DrawDetailedPanel(draw, bold_font, reg_font, snap.fighters[1], 1,
                      rect.x + rect.width - margin_x - panel_w, y, panel_w, panel_h, scale);
    DrawDistanceBox(draw, bold_font, reg_font, snap.distance, rect.x + rect.width * 0.5f, bottom_y,
                    dist_w, std::round(44.0f * scale), scale);
  }

  draw->PopClipRect();
}

}  // namespace doa4
