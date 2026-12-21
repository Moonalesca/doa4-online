// Local-only live DOA4 frame data overlay (Simple & Detailed modes), styled after Dead or Alive 4's
// native 2005 Xbox 360 HUD: brushed metallic silver player plates, smoked dark-slate bevel panels,
// glossy gradient advantage/hit-level indicators, and crisp geometric uppercase typography.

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

ImU32 LerpColWithAlpha(uint8_t r0, uint8_t g0, uint8_t b0, uint8_t r1, uint8_t g1, uint8_t b1,
                       float t, float a) {
  const float u = std::clamp(t, 0.0f, 1.0f);
  const auto lerp_u8 = [u](uint8_t c0, uint8_t c1) -> uint8_t {
    return uint8_t(std::clamp(int(std::lround(float(c0) + (float(c1) - float(c0)) * u)), 0, 255));
  };
  return ColA(lerp_u8(r0, r1), lerp_u8(g0, g1), lerp_u8(b0, b1), a);
}

struct GlossPalette {
  ImU32 top;
  ImU32 mid_hi;
  ImU32 mid_lo;
  ImU32 bot;
  ImU32 accent_l;
  ImU32 accent_r;
  ImU32 text;
};

GlossPalette AdvantagePalette(AdvTier tier) {
  switch (tier) {
    case AdvTier::kPlus:
      // Cool DOA4 sapphire / ice blue (+)
      return {IM_COL32(72, 162, 245, 245), IM_COL32(44, 134, 224, 245),
              IM_COL32(22, 92, 178, 248),  IM_COL32(14, 62, 132, 248),
              IM_COL32(138, 206, 255, 235), IM_COL32(52, 136, 228, 135),
              IM_COL32(246, 251, 255, 255)};
    case AdvTier::kMinusSafe:
      // Warm brushed amber (-1..-4)
      return {IM_COL32(216, 140, 56, 242), IM_COL32(188, 108, 36, 242),
              IM_COL32(148, 72, 22, 245),  IM_COL32(108, 48, 16, 245),
              IM_COL32(245, 186, 102, 225), IM_COL32(194, 112, 42, 125),
              IM_COL32(255, 244, 226, 255)};
    case AdvTier::kMinusThrowPunish:
      // Deep crimson (-5..-8, throw punishable)
      return {IM_COL32(226, 78, 66, 248),  IM_COL32(196, 52, 46, 248),
              IM_COL32(158, 30, 32, 250),  IM_COL32(114, 18, 24, 250),
              IM_COL32(255, 132, 118, 235), IM_COL32(204, 58, 52, 135),
              IM_COL32(255, 244, 244, 255)};
    case AdvTier::kMinusJabPunish:
      // Alert scarlet (-9+, strike punishable)
      return {IM_COL32(244, 58, 64, 252),  IM_COL32(216, 32, 42, 252),
              IM_COL32(174, 16, 28, 255),  IM_COL32(124, 10, 20, 255),
              IM_COL32(255, 116, 118, 245), IM_COL32(224, 38, 48, 150),
              IM_COL32(255, 248, 248, 255)};
    case AdvTier::kNeutral:
    default:
      // Brushed gunmetal steel (0 / --)
      return {IM_COL32(94, 106, 124, 225), IM_COL32(72, 82, 98, 228),
              IM_COL32(48, 56, 70, 234),   IM_COL32(34, 40, 52, 238),
              IM_COL32(214, 228, 244, 175), IM_COL32(138, 162, 192, 65),
              IM_COL32(236, 242, 250, 255)};
  }
}

GlossPalette HitLevelPalette(HitLevel lvl) {
  switch (lvl) {
    case HitLevel::kHigh:
      return {IM_COL32(214, 78, 118, 238), IM_COL32(182, 54, 92, 240),
              IM_COL32(142, 34, 68, 244),  IM_COL32(102, 22, 48, 244),
              0, 0, IM_COL32(255, 246, 250, 255)};
    case HitLevel::kMid:
      return {IM_COL32(222, 162, 48, 238), IM_COL32(192, 130, 28, 240),
              IM_COL32(150, 94, 16, 244),  IM_COL32(110, 66, 12, 244),
              0, 0, IM_COL32(255, 250, 238, 255)};
    case HitLevel::kLow:
      return {IM_COL32(52, 168, 204, 238), IM_COL32(34, 138, 174, 240),
              IM_COL32(20, 104, 138, 244), IM_COL32(14, 74, 102, 244),
              0, 0, IM_COL32(242, 252, 255, 255)};
    case HitLevel::kThrow:
      return {IM_COL32(162, 92, 224, 240), IM_COL32(132, 66, 196, 242),
              IM_COL32(98, 44, 158, 246),  IM_COL32(70, 28, 118, 246),
              0, 0, IM_COL32(248, 242, 255, 255)};
    case HitLevel::kHold:
      return {IM_COL32(64, 184, 112, 240), IM_COL32(44, 152, 86, 242),
              IM_COL32(28, 116, 62, 246),  IM_COL32(18, 84, 44, 246),
              0, 0, IM_COL32(242, 255, 246, 255)};
    case HitLevel::kDown:
      return {IM_COL32(118, 132, 152, 225), IM_COL32(92, 104, 124, 228),
              IM_COL32(66, 76, 94, 234),    IM_COL32(46, 54, 68, 238),
              0, 0, IM_COL32(236, 242, 248, 255)};
    case HitLevel::kNone:
    default:
      return {IM_COL32(66, 76, 92, 200),  IM_COL32(52, 60, 74, 204),
              IM_COL32(36, 42, 54, 212),  IM_COL32(26, 32, 42, 216),
              0, 0, IM_COL32(174, 186, 204, 220)};
  }
}

ImU32 OutcomeTextColor(Outcome out) {
  switch (out) {
    case Outcome::kCounterHit:
    case Outcome::kCounterThrow:
    case Outcome::kCounterHold:
      return IM_COL32(255, 214, 92, 255);  // DOA4 Counter gold
    case Outcome::kHiCounterHit:
    case Outcome::kHiCounterThrow:
    case Outcome::kHiCounterHold:
      return IM_COL32(255, 126, 68, 255);  // DOA4 Hi-Counter orange-red
    case Outcome::kStun:
      return IM_COL32(255, 182, 82, 255);
    case Outcome::kBlock:
      return IM_COL32(158, 212, 255, 255);
    case Outcome::kGuard:
      return IM_COL32(138, 230, 188, 255);
    case Outcome::kThrow:
      return IM_COL32(220, 174, 255, 255);
    case Outcome::kHold:
      return IM_COL32(132, 238, 168, 255);
    case Outcome::kWhiff:
      return IM_COL32(162, 174, 192, 228);
    case Outcome::kHit:
    case Outcome::kNone:
    default:
      return IM_COL32(240, 244, 250, 255);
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

void DrawTrackedShadowText(ImDrawList* draw, ImFont* font, float size, ImVec2 pos, ImU32 col,
                           const char* text, float tracking, float alpha_mul) {
  if (!text || !text[0]) return;
  const float x0 = std::floor(pos.x);
  const float y0 = std::floor(pos.y);
  const ImU32 shadow = WithAlpha(IM_COL32(0, 0, 0, 215), alpha_mul);
  const ImU32 fg = WithAlpha(col, alpha_mul);

  if (tracking <= 0.01f) {
    draw->AddText(font, size, ImVec2(x0 + 1.0f, y0 + 1.0f), shadow, text);
    draw->AddText(font, size, ImVec2(x0, y0), fg, text);
    return;
  }

  const size_t len = std::strlen(text);
  float cx = x0;
  for (size_t i = 0; i < len; ++i) {
    char ch[2] = {text[i], '\0'};
    draw->AddText(font, size, ImVec2(cx + 1.0f, y0 + 1.0f), shadow, ch, ch + 1);
    draw->AddText(font, size, ImVec2(cx, y0), fg, ch, ch + 1);
    cx += font->CalcTextSizeA(size, 10000.0f, 0.0f, ch, ch + 1).x + tracking;
  }
}

// Smoked obsidian-navy bevel plate matching DOA4's 2005 Xbox 360 HUD & chat overlay.
void DrawDoa4Panel(ImDrawList* draw, float x, float y, float w, float h, ImU32 accent_l,
                   ImU32 accent_r, float alpha_mul) {
  const float x0 = std::floor(x);
  const float y0 = std::floor(y);
  const float x1 = std::ceil(x + w);
  const float y1 = std::ceil(y + h);

  // Crisp drop shadow.
  draw->AddRectFilled(ImVec2(x0 + 2.0f, y0 + 2.0f), ImVec2(x1 + 2.0f, y1 + 2.0f),
                      ColA(0, 0, 0, 0.48f * alpha_mul));

  // Translucent dark midnight-slate vertical glass gradient.
  const ImU32 bg_top = ColA(13, 19, 30, 0.86f * alpha_mul);
  const ImU32 bg_bot = ColA(5, 8, 15, 0.92f * alpha_mul);
  draw->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, y1), bg_top, bg_top, bg_bot, bg_bot);

  // Subtle glossy upper sheen band.
  const float sheen_y = y0 + std::round((y1 - y0) * 0.32f);
  draw->AddRectFilledMultiColor(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, sheen_y),
                                ColA(190, 214, 242, 0.07f * alpha_mul),
                                ColA(190, 214, 242, 0.07f * alpha_mul),
                                ColA(190, 214, 242, 0.0f), ColA(190, 214, 242, 0.0f));

  // Sleek 2px horizontal top accent strip (tinted by advantage state).
  draw->AddRectFilledMultiColor(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y0 + 3.0f),
                                WithAlpha(accent_l, alpha_mul), WithAlpha(accent_r, alpha_mul),
                                WithAlpha(accent_r, alpha_mul), WithAlpha(accent_l, alpha_mul));

  // Brushed-silver 1px inner bevel (bright top/left, muted steel bottom/right).
  draw->AddLine(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y0 + 1.0f),
                ColA(224, 236, 250, 0.48f * alpha_mul), 1.0f);
  draw->AddLine(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x0 + 1.0f, y1 - 1.0f),
                ColA(196, 214, 236, 0.34f * alpha_mul), 1.0f);
  draw->AddLine(ImVec2(x1 - 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y1 - 1.0f),
                ColA(128, 146, 172, 0.28f * alpha_mul), 1.0f);
  draw->AddLine(ImVec2(x0 + 1.0f, y1 - 1.0f), ImVec2(x1 - 1.0f, y1 - 1.0f),
                ColA(118, 136, 162, 0.36f * alpha_mul), 1.0f);

  // Crisp 1px dark outer border.
  draw->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), ColA(10, 14, 22, 0.96f * alpha_mul), 0.0f, 0, 1.0f);
}

// Brushed silver-to-white metallic player plate matching DOA4's native PLAYER 1 / PLAYER 2 bar.
void DrawMetallicPlayerPlate(ImDrawList* draw, ImFont* bold_font, int side, float x, float y,
                             float w, float h, float font_size, float alpha_mul) {
  const float x0 = std::floor(x);
  const float y0 = std::floor(y);
  const float x1 = std::ceil(x + w);
  const float y1 = std::ceil(y + h);
  const float ym = y0 + (y1 - y0) * 0.50f;

  // Two-stage vertical metallic silver gradient.
  const ImU32 c_top = ColA(236, 241, 248, 0.96f * alpha_mul);
  const ImU32 c_mid = ColA(252, 254, 255, 0.98f * alpha_mul);
  const ImU32 c_mid2 = ColA(212, 220, 232, 0.97f * alpha_mul);
  const ImU32 c_bot = ColA(162, 174, 190, 0.96f * alpha_mul);
  draw->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, ym), c_top, c_top, c_mid, c_mid);
  draw->AddRectFilledMultiColor(ImVec2(x0, ym), ImVec2(x1, y1), c_mid2, c_mid2, c_bot, c_bot);

  // Side-colored vertical accent bar along the left edge (cool DOA4 blue for P1, crimson for P2).
  const float bar_w = std::max(2.0f, std::round(w * 0.11f));
  const ImU32 bar_top =
      (side == 0) ? ColA(56, 152, 246, 0.98f * alpha_mul) : ColA(232, 66, 84, 0.98f * alpha_mul);
  const ImU32 bar_bot =
      (side == 0) ? ColA(24, 92, 186, 0.98f * alpha_mul) : ColA(162, 28, 44, 0.98f * alpha_mul);
  draw->AddRectFilledMultiColor(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x0 + 1.0f + bar_w, y1 - 1.0f),
                                bar_top, bar_top, bar_bot, bar_bot);

  // Crisp metallic inner highlight & dark outer border.
  draw->AddLine(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y0 + 1.0f),
                ColA(255, 255, 255, 0.85f * alpha_mul), 1.0f);
  draw->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), ColA(18, 24, 34, 0.95f * alpha_mul), 0.0f, 0, 1.0f);

  const char* tag = (side == 0) ? "P1" : "P2";
  const float tracking = font_size * 0.04f;
  const float tw = MeasureTrackedWidth(bold_font, font_size, tag, tracking);
  const float th = bold_font->CalcTextSizeA(font_size, 10000.0f, 0.0f, tag).y;
  const float tx = std::floor(x0 + bar_w + ((x1 - x0 - bar_w) - tw) * 0.5f);
  const float ty = std::floor(y0 + (y1 - y0 - th) * 0.5f);

  // Subtle bright lower-edge emboss + charcoal-to-steel vertical gradient lettering.
  const ImU32 hi = ColA(255, 255, 255, 0.58f * alpha_mul);
  draw->AddText(bold_font, font_size, ImVec2(tx, ty + 1.0f), hi, tag);

  const int vtx_begin = draw->VtxBuffer.Size;
  draw->AddText(bold_font, font_size, ImVec2(tx, ty), ColA(18, 22, 28, 0.98f * alpha_mul), tag);
  const int vtx_end = draw->VtxBuffer.Size;
  if (vtx_end > vtx_begin) {
    float min_y = draw->VtxBuffer[vtx_begin].pos.y;
    float max_y = min_y;
    for (int i = vtx_begin + 1; i < vtx_end; ++i) {
      min_y = std::min(min_y, draw->VtxBuffer[i].pos.y);
      max_y = std::max(max_y, draw->VtxBuffer[i].pos.y);
    }
    const float span_y = std::max(1.0f, max_y - min_y);
    for (int i = vtx_begin; i < vtx_end; ++i) {
      const float t = (draw->VtxBuffer[i].pos.y - min_y) / span_y;
      draw->VtxBuffer[i].col = LerpColWithAlpha(16, 18, 24, 78, 86, 98, t, 0.98f * alpha_mul);
    }
  }
}

// Sharp glossy two-stage bevel badge; returns actual drawn width so neighbors never overlap.
float DrawGlossBevelBadge(ImDrawList* draw, ImFont* font, float font_size, float x, float y,
                          float min_w, float h, const GlossPalette& pal, const char* text,
                          float tracking, float alpha_mul) {
  const float tw = MeasureTrackedWidth(font, font_size, text, tracking);
  const float th = font->CalcTextSizeA(font_size, 10000.0f, 0.0f, text).y;
  const float pad_x = std::max(6.0f, font_size * 0.42f);
  const float w = std::max(min_w, std::ceil(tw + pad_x * 2.0f));

  const float x0 = std::floor(x);
  const float y0 = std::floor(y);
  const float x1 = std::ceil(x0 + w);
  const float y1 = std::ceil(y0 + h);
  const float ym = y0 + (y1 - y0) * 0.48f;

  // Glossy two-stage vertical fill (authentic mid-2000s arcade/console HUD button sheen).
  draw->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, ym), WithAlpha(pal.top, alpha_mul),
                                WithAlpha(pal.top, alpha_mul), WithAlpha(pal.mid_hi, alpha_mul),
                                WithAlpha(pal.mid_hi, alpha_mul));
  draw->AddRectFilledMultiColor(ImVec2(x0, ym), ImVec2(x1, y1), WithAlpha(pal.mid_lo, alpha_mul),
                                WithAlpha(pal.mid_lo, alpha_mul), WithAlpha(pal.bot, alpha_mul),
                                WithAlpha(pal.bot, alpha_mul));

  // Crisp bright top inner bevel + dark outer edge.
  draw->AddLine(ImVec2(x0 + 1.0f, y0 + 1.0f), ImVec2(x1 - 1.0f, y0 + 1.0f),
                ColA(255, 255, 255, 0.42f * alpha_mul), 1.0f);
  draw->AddLine(ImVec2(x0 + 1.0f, y1 - 1.0f), ImVec2(x1 - 1.0f, y1 - 1.0f),
                ColA(0, 0, 0, 0.35f * alpha_mul), 1.0f);
  draw->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), ColA(12, 16, 24, 0.94f * alpha_mul), 0.0f, 0, 1.0f);

  const ImVec2 tpos(x0 + (w - tw) * 0.5f, y0 + (h - th) * 0.5f);
  DrawTrackedShadowText(draw, font, font_size, tpos, pal.text, text, tracking, alpha_mul);
  return w;
}

void DrawSimplePanel(ImDrawList* draw, ImFont* bold_font, ImFont* reg_font, const FighterHud& f,
                     int side, float x, float y, float w, float h, float scale) {
  const float alpha_mul = (f.frames_since_update > 180u) ? 0.80f : 1.0f;
  const AdvTier tier = ClassifyAdvantage(f.has_advantage, f.advantage);
  const GlossPalette adv_pal = AdvantagePalette(tier);

  DrawDoa4Panel(draw, x, y, w, h, adv_pal.accent_l, adv_pal.accent_r, alpha_mul);

  const float pad_x = 8.0f * scale;
  const float top_off = 3.0f;
  const float inner_h = h - top_off - 2.0f;
  const float elem_h = std::round(inner_h - 8.0f * scale);
  const float elem_y = std::floor(y + top_off + (inner_h - elem_h) * 0.5f);

  const float tag_font = 13.5f * scale;
  const float num_font = 16.5f * scale;
  const float sub_font = 13.0f * scale;

  // Metallic DOA4 P1/P2 plate.
  const float tag_w = std::round(32.0f * scale);
  DrawMetallicPlayerPlate(draw, bold_font, side, x + pad_x, elem_y, tag_w, elem_h, tag_font,
                          alpha_mul);

  // Subtle vertical etched separator.
  const float sep_x = std::floor(x + pad_x + tag_w + 7.0f * scale);
  draw->AddLine(ImVec2(sep_x, elem_y + 2.0f), ImVec2(sep_x, elem_y + elem_h - 2.0f),
                ColA(196, 214, 236, 0.24f * alpha_mul), 1.0f);

  // Startup readout (e.g. i12)
  char start_buf[16];
  if (f.startup > 0u) {
    std::snprintf(start_buf, sizeof(start_buf), "i%u", unsigned(f.startup));
  } else {
    std::snprintf(start_buf, sizeof(start_buf), "i--");
  }
  const float start_x = sep_x + 8.0f * scale;
  const float start_h = bold_font->CalcTextSizeA(num_font, 10000.0f, 0.0f, start_buf).y;
  DrawTrackedShadowText(draw, bold_font, num_font,
                        ImVec2(start_x, elem_y + (elem_h - start_h) * 0.5f),
                        IM_COL32(238, 244, 252, 255), start_buf, 0.4f * scale, alpha_mul);

  // Glossy bevel advantage badge.
  char adv_buf[16];
  FormatAdvantage(f, adv_buf, sizeof(adv_buf));
  const float adv_x = start_x + 44.0f * scale;
  const float adv_min_w = std::round(50.0f * scale);
  const float drawn_adv_w =
      DrawGlossBevelBadge(draw, bold_font, num_font, adv_x, elem_y, adv_min_w, elem_h, adv_pal,
                          adv_buf, 0.5f * scale, alpha_mul);

  // Tracked uppercase outcome tag anchored dynamically past the drawn advantage badge.
  const char* out_txt = OutcomeText(f.outcome, /*compact=*/true);
  if (out_txt[0] != '\0') {
    const float out_x = adv_x + drawn_adv_w + 9.0f * scale;
    const float out_h = reg_font->CalcTextSizeA(sub_font, 10000.0f, 0.0f, out_txt).y;
    DrawTrackedShadowText(draw, bold_font, sub_font,
                          ImVec2(out_x, elem_y + (elem_h - out_h) * 0.5f),
                          OutcomeTextColor(f.outcome), out_txt, 0.65f * scale, alpha_mul);
  }
}

void DrawDetailedPanel(ImDrawList* draw, ImFont* bold_font, ImFont* reg_font, const FighterHud& f,
                       int side, float x, float y, float w, float h, float scale) {
  const float alpha_mul = (f.frames_since_update > 180u) ? 0.82f : 1.0f;
  const AdvTier tier = ClassifyAdvantage(f.has_advantage, f.advantage);
  const GlossPalette adv_pal = AdvantagePalette(tier);

  DrawDoa4Panel(draw, x, y, w, h, adv_pal.accent_l, adv_pal.accent_r, alpha_mul);

  const float x0 = std::floor(x);
  const float x1 = std::ceil(x + w);
  const float pad_x = 10.0f * scale;
  const float inner_y = std::floor(y + 4.0f);
  const float row_h = (h - 7.0f) / 3.0f;

  const float lbl_font = 12.0f * scale;
  const float val_font = 14.5f * scale;
  const float adv_font = 17.0f * scale;
  const ImU32 lbl_col = IM_COL32(166, 182, 206, 240);
  const ImU32 bright_col = IM_COL32(242, 246, 252, 255);
  const ImU32 sub_col = IM_COL32(198, 212, 232, 240);

  // Subtle cooler slate header band behind Row 1 (matching DOA4 menu/overlay title strips).
  draw->AddRectFilledMultiColor(ImVec2(x0 + 1.0f, inner_y - 1.0f),
                                ImVec2(x1 - 1.0f, inner_y + row_h),
                                ColA(42, 58, 84, 0.44f * alpha_mul),
                                ColA(42, 58, 84, 0.44f * alpha_mul),
                                ColA(18, 28, 44, 0.48f * alpha_mul),
                                ColA(18, 28, 44, 0.48f * alpha_mul));

  // ---- Row 1: Metallic P1/P2 plate + STARTUP (S/A/R) + Hit Level bevel tag ----
  {
    const float r1_y = inner_y;
    const float badge_h = std::round(row_h - 6.0f * scale);
    const float badge_y = std::floor(r1_y + (row_h - badge_h) * 0.5f);

    const float tag_w = std::round(30.0f * scale);
    DrawMetallicPlayerPlate(draw, bold_font, side, x0 + pad_x, badge_y, tag_w, badge_h,
                            12.5f * scale, alpha_mul);

    const float st_x = x0 + pad_x + tag_w + 9.0f * scale;
    const float lbl_h = reg_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, "START").y;
    DrawTrackedShadowText(draw, reg_font, lbl_font,
                          ImVec2(st_x, r1_y + (row_h - lbl_h) * 0.5f), lbl_col, "START",
                          0.75f * scale, alpha_mul);
    const float lbl_w = MeasureTrackedWidth(reg_font, lbl_font, "START", 0.75f * scale);

    char start_num[24];
    if (f.startup > 0u) {
      std::snprintf(start_num, sizeof(start_num), "%uF", unsigned(f.startup));
    } else {
      std::snprintf(start_num, sizeof(start_num), "--");
    }
    const float num_x = st_x + lbl_w + 7.0f * scale;
    const float num_h = bold_font->CalcTextSizeA(val_font, 10000.0f, 0.0f, start_num).y;
    DrawTrackedShadowText(draw, bold_font, val_font,
                          ImVec2(num_x, r1_y + (row_h - num_h) * 0.5f), bright_col, start_num,
                          0.5f * scale, alpha_mul);

    if (f.has_breakdown) {
      char brk_buf[32];
      std::snprintf(brk_buf, sizeof(brk_buf), "(%u/%u/%u)", unsigned(f.startup),
                    unsigned(f.active_frames), unsigned(f.recovery));
      const float num_w = MeasureTrackedWidth(bold_font, val_font, start_num, 0.5f * scale);
      const float brk_h = reg_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, brk_buf).y;
      DrawTrackedShadowText(draw, reg_font, lbl_font,
                            ImVec2(num_x + num_w + 7.0f * scale, r1_y + (row_h - brk_h) * 0.5f),
                            sub_col, brk_buf, 0.25f * scale, alpha_mul);
    }

    const char* lvl_txt = HitLevelText(f.hit_level);
    const GlossPalette lvl_pal = HitLevelPalette(f.hit_level);
    const float lvl_min_w = std::round(56.0f * scale);
    const float lvl_tw = MeasureTrackedWidth(bold_font, lbl_font, lvl_txt, 0.7f * scale);
    const float lvl_w = std::max(lvl_min_w, std::ceil(lvl_tw + std::max(6.0f, lbl_font * 0.42f) * 2.0f));
    DrawGlossBevelBadge(draw, bold_font, lbl_font, x1 - pad_x - lvl_w, badge_y, lvl_w, badge_h,
                        lvl_pal, lvl_txt, 0.7f * scale, alpha_mul);
  }

  // Brushed-silver divider between Row 1 and Row 2.
  const float div1_y = std::floor(inner_y + row_h);
  draw->AddLine(ImVec2(x0 + 1.0f, div1_y), ImVec2(x1 - 1.0f, div1_y),
                ColA(196, 218, 244, 0.34f * alpha_mul), 1.0f);

  // ---- Row 2: ADV glossy badge + Outcome + Damage / Combo ----
  {
    const float r2_y = inner_y + row_h;
    const float lbl_h = reg_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, "ADV").y;
    DrawTrackedShadowText(draw, reg_font, lbl_font,
                          ImVec2(x0 + pad_x, r2_y + (row_h - lbl_h) * 0.5f), lbl_col, "ADV",
                          0.85f * scale, alpha_mul);

    char adv_buf[16];
    FormatAdvantage(f, adv_buf, sizeof(adv_buf));
    const float adv_x = x0 + pad_x + 36.0f * scale;
    const float adv_min_w = std::round(56.0f * scale);
    const float adv_h = std::round(row_h - 5.0f * scale);
    const float adv_y = std::floor(r2_y + (row_h - adv_h) * 0.5f);
    const float drawn_adv_w =
        DrawGlossBevelBadge(draw, bold_font, adv_font, adv_x, adv_y, adv_min_w, adv_h, adv_pal,
                            adv_buf, 0.5f * scale, alpha_mul);

    const char* out_txt = OutcomeText(f.outcome, /*compact=*/false);
    if (out_txt[0] != '\0') {
      const float osz_y = bold_font->CalcTextSizeA(val_font, 10000.0f, 0.0f, out_txt).y;
      DrawTrackedShadowText(draw, bold_font, val_font,
                            ImVec2(adv_x + drawn_adv_w + 10.0f * scale, r2_y + (row_h - osz_y) * 0.5f),
                            OutcomeTextColor(f.outcome), out_txt, 0.65f * scale, alpha_mul);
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
      const float dw = MeasureTrackedWidth(bold_font, lbl_font, dmg_buf, 0.5f * scale);
      const float dh = bold_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, dmg_buf).y;
      DrawTrackedShadowText(draw, bold_font, lbl_font,
                            ImVec2(x1 - pad_x - dw, r2_y + (row_h - dh) * 0.5f),
                            IM_COL32(252, 214, 126, 250), dmg_buf, 0.5f * scale, alpha_mul);
    }
  }

  // Subtle etched divider between Row 2 and Row 3.
  const float div2_y = std::floor(inner_y + row_h * 2.0f);
  draw->AddLine(ImVec2(x0 + pad_x, div2_y), ImVec2(x1 - pad_x, div2_y),
                ColA(196, 218, 244, 0.18f * alpha_mul), 1.0f);

  // ---- Row 3: STATE + Posture ----
  {
    const float r3_y = inner_y + row_h * 2.0f;
    const float lbl_h = reg_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, "STATE").y;
    DrawTrackedShadowText(draw, reg_font, lbl_font,
                          ImVec2(x0 + pad_x, r3_y + (row_h - lbl_h) * 0.5f), lbl_col, "STATE",
                          0.8f * scale, alpha_mul);
    const float slw = MeasureTrackedWidth(reg_font, lbl_font, "STATE", 0.8f * scale);

    char st_upper[32];
    FormatUpper(ActionStateText(f.action_state), st_upper, sizeof(st_upper));
    const float sth = bold_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, st_upper).y;
    DrawTrackedShadowText(draw, bold_font, lbl_font,
                          ImVec2(x0 + pad_x + slw + 8.0f * scale, r3_y + (row_h - sth) * 0.5f),
                          IM_COL32(224, 232, 244, 245), st_upper, 0.55f * scale, alpha_mul);

    const char* post_txt = PostureText(f.posture);
    const float pw = MeasureTrackedWidth(bold_font, lbl_font, post_txt, 0.7f * scale);
    const float ph = bold_font->CalcTextSizeA(lbl_font, 10000.0f, 0.0f, post_txt).y;
    DrawTrackedShadowText(draw, bold_font, lbl_font,
                          ImVec2(x1 - pad_x - pw, r3_y + (row_h - ph) * 0.5f),
                          IM_COL32(204, 218, 236, 242), post_txt, 0.7f * scale, alpha_mul);
  }
}

void DrawDistanceBox(ImDrawList* draw, ImFont* bold_font, ImFont* reg_font, float distance,
                     float cx, float bottom_y, float w, float h, float scale) {
  const float x0 = std::floor(cx - w * 0.5f);
  const float y0 = std::floor(bottom_y - h);
  DrawDoa4Panel(draw, x0, y0, w, h, IM_COL32(214, 228, 246, 175), IM_COL32(138, 162, 192, 65),
                1.0f);

  const float lbl_font = 11.0f * scale;
  const float val_font = 15.5f * scale;
  const float lw = MeasureTrackedWidth(reg_font, lbl_font, "DIST", 0.9f * scale);
  DrawTrackedShadowText(draw, reg_font, lbl_font, ImVec2(cx - lw * 0.5f, y0 + 6.0f * scale),
                        IM_COL32(166, 182, 206, 240), "DIST", 0.9f * scale, 1.0f);

  char buf[24];
  std::snprintf(buf, sizeof(buf), "%.2fM", distance);
  const float vw = MeasureTrackedWidth(bold_font, val_font, buf, 0.45f * scale);
  const float vh = bold_font->CalcTextSizeA(val_font, 10000.0f, 0.0f, buf).y;
  DrawTrackedShadowText(draw, bold_font, val_font,
                        ImVec2(cx - vw * 0.5f, y0 + h * 0.44f + (h * 0.50f - vh) * 0.5f),
                        IM_COL32(244, 248, 254, 255), buf, 0.45f * scale, 1.0f);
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
  // Lift panels slightly above DOA4's native bottom command/move bar in Sparring & Command Training.
  const float bottom_margin = rect.height * (snap.in_sparring ? 0.11f : 0.025f);
  const float bottom_y = rect.y + rect.height - bottom_margin;

  ImDrawList* draw = ImGui::GetBackgroundDrawList();
  draw->PushClipRect(ImVec2(rect.x, rect.y), ImVec2(rect.x + rect.width, rect.y + rect.height),
                     true);

  if (mode == DisplayMode::kSimple) {
    const float panel_w = std::min(272.0f * scale, rect.width * 0.38f);
    const float panel_h = std::round(36.0f * scale);
    const float y = bottom_y - panel_h;
    DrawSimplePanel(draw, bold_font, reg_font, snap.fighters[0], 0, rect.x + margin_x, y, panel_w,
                    panel_h, scale);
    DrawSimplePanel(draw, bold_font, reg_font, snap.fighters[1], 1,
                    rect.x + rect.width - margin_x - panel_w, y, panel_w, panel_h, scale);
  } else {
    const float dist_w = std::min(88.0f * scale, rect.width * 0.10f);
    const float gap = 12.0f * scale;
    const float max_side_w = (rect.width - margin_x * 2.0f - dist_w - gap * 2.0f) * 0.5f;
    const float panel_w = std::min(358.0f * scale, std::max(216.0f * scale, max_side_w));
    const float panel_h = std::round(86.0f * scale);
    const float y = bottom_y - panel_h;

    DrawDetailedPanel(draw, bold_font, reg_font, snap.fighters[0], 0, rect.x + margin_x, y, panel_w,
                      panel_h, scale);
    DrawDetailedPanel(draw, bold_font, reg_font, snap.fighters[1], 1,
                      rect.x + rect.width - margin_x - panel_w, y, panel_w, panel_h, scale);
    DrawDistanceBox(draw, bold_font, reg_font, snap.distance, rect.x + rect.width * 0.5f, bottom_y,
                    dist_w, std::round(48.0f * scale), scale);
  }

  draw->PopClipRect();
}

}  // namespace doa4
