#include "doa4_jukebox_overlay.h"

#include <imgui.h>
#include <imgui_internal.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

#include <rex/hid/pad.h>
#include <rex/hid/pad_calibration.h>
#include <rex/logging/log_category.h>
#include <rex/netplay/hid_control.h>

#include "doa4_achievements.h"
#include "doa4_button_prompts.h"
#include "doa4_costume_filter_overlay.h"
#include "doa4_hitboxes.h"
#include "doa4_jukebox_art.h"
#include "doa4_jukebox_runtime.h"
#include "doa4_streamer_mode.h"

namespace doa4::jukebox_ui {

namespace {

using jukebox::Batch;
using jukebox::Game;
using jukebox::PlayOrder;
using jukebox::Preset;
using jukebox::SlotConfig;
using jukebox::SlotMode;
using jukebox::TrackInfo;

constexpr float kVirtW = 1280.0f;
constexpr float kVirtH = 720.0f;

constexpr uint16_t kPadX = 0x4000u;
constexpr uint16_t kPadY = 0x8000u;
constexpr uint8_t kTriggerThresh = 120u;

constexpr double kRepeatInitialDelay = 0.34;
constexpr double kRepeatInterval = 0.068;

constexpr float kHeaderX = 48.0f;
constexpr float kHeaderY = 26.0f;
constexpr float kHeaderW = 1184.0f;
constexpr float kHeaderH = 64.0f;

constexpr float kLeftX = 48.0f;
constexpr float kLeftY = 104.0f;
constexpr float kLeftW = 460.0f;
constexpr float kLeftH = 540.0f;

constexpr float kRightX = 524.0f;
constexpr float kRightY = 104.0f;
constexpr float kRightW = 708.0f;
constexpr float kRightH = 540.0f;

constexpr float kFooterX = 48.0f;
constexpr float kFooterY = 656.0f;
constexpr float kFooterW = 1184.0f;
constexpr float kFooterH = 40.0f;

constexpr float kTrackRowH = 42.0f;

constexpr double kTwoPi = 6.283185307179586;
constexpr int64_t kStaleSettingsRowMs = 150;
ImFont* g_settings_label_font = nullptr;
ImFont* g_jukebox_ui_font = nullptr;
ImFont* g_carousel_bold_font = nullptr;

int64_t OverlayNowMs() noexcept {
  using namespace std::chrono;
  return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

struct LeftRowLayout {
  LeftRow row;
  float y;
  float h;
  const char* label;
  const char* section_before;
};

constexpr std::array<LeftRowLayout, 11> kLeftRows = {{
    {LeftRow::kPreset, 146.0f, 34.0f, "Preset", nullptr},
    {LeftRow::kPlayOrder, 184.0f, 34.0f, "Play Order", nullptr},
    {LeftRow::kFightBgm, 242.0f, 34.0f, "Fight BGM",
     "VERSUS / ONLINE / SURVIVAL / TEAM / WATCH / REPLAYS"},
    {LeftRow::kKeepCrashClub, 280.0f, 34.0f, "Keep Crash Club BGM", nullptr},
    {LeftRow::kKeepHaloStage, 318.0f, 34.0f, "Keep Nassau Station (Halo)", nullptr},
    {LeftRow::kStoryBgm, 376.0f, 34.0f, "Mode BGM", "STORY / TIME ATTACK"},
    {LeftRow::kMainMenu, 434.0f, 34.0f, "Main Menu", "MENUS & SPARRING"},
    {LeftRow::kCharSelect, 472.0f, 34.0f, "Character Select", nullptr},
    {LeftRow::kOnlineMenu, 510.0f, 34.0f, "DOA Online", nullptr},
    {LeftRow::kSparring, 548.0f, 34.0f, "Sparring", nullptr},
    {LeftRow::kReset, 594.0f, 36.0f, "Reset to Default", nullptr},
}};

ImU32 Col(uint8_t r, uint8_t g, uint8_t b, float a = 1.0f) {
  const int ai = std::clamp(static_cast<int>(std::lround(a * 255.0f)), 0, 255);
  return IM_COL32(r, g, b, ai);
}

struct Canvas {
  ImDrawList* dl = nullptr;
  float ox = 0.0f;
  float oy = 0.0f;
  float sx = 1.0f;
  float sy = 1.0f;
  float s = 1.0f;
  ImFont* font = nullptr;
  ImFont* bold = nullptr;

  ImVec2 Pt(float vx, float vy) const { return ImVec2(ox + vx * sx, oy + vy * sy); }
  float Px(float vx) const { return ox + vx * sx; }
  float Py(float vy) const { return oy + vy * sy; }
  float W(float vw) const { return vw * sx; }
  float H(float vh) const { return vh * sy; }
  float FontPx(float v) const { return std::max(9.0f, v * s); }

  bool Hovered(float vx, float vy, float vw, float vh, const ImVec2& mp) const {
    return mp.x >= Px(vx) && mp.x <= Px(vx + vw) && mp.y >= Py(vy) && mp.y <= Py(vy + vh);
  }

  void DrawFrostedPanel(float vx, float vy, float vw, float vh, float bg_alpha = 0.86f) const {
    const float x0 = std::floor(Px(vx));
    const float y0 = std::floor(Py(vy));
    const float x1 = std::ceil(Px(vx + vw));
    const float y1 = std::ceil(Py(vy + vh));
    const float border = std::max(1.2f, 1.5f * s);
    dl->AddRectFilled(ImVec2(x0 + 2.0f * s, y0 + 2.0f * s),
                      ImVec2(x1 + 2.0f * s, y1 + 2.0f * s), Col(4, 6, 10, 0.45f));
    dl->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, y1), Col(22, 31, 46, bg_alpha),
                                Col(22, 31, 46, bg_alpha), Col(13, 19, 30, bg_alpha + 0.04f),
                                Col(13, 19, 30, bg_alpha + 0.04f));
    // Cool silver top bevel line matching DOA4 retail panels.
    dl->AddLine(ImVec2(x0 + border, y0 + border), ImVec2(x1 - border, y0 + border),
                Col(210, 224, 242, 0.52f), std::max(1.0f, s));
    dl->AddLine(ImVec2(x0 + border, y1 - border), ImVec2(x1 - border, y1 - border),
                Col(60, 72, 90, 0.45f), std::max(1.0f, s));
    dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), Col(12, 16, 22, 0.96f), 0.0f, 0, border);
    dl->AddRect(ImVec2(x0 + border, y0 + border), ImVec2(x1 - border, y1 - border),
                Col(150, 168, 192, 0.22f), 0.0f, 0, 1.0f);
  }

  void DrawMetallicBlankBar(float vx, float vy, float vw, float vh, float pulse_alpha,
                            bool warm_tint = false) const {
    const float x0 = std::floor(Px(vx));
    const float y0 = std::floor(Py(vy));
    const float x1 = std::ceil(Px(vx + vw));
    const float y1 = std::ceil(Py(vy + vh));
    const float ym = y0 + (y1 - y0) * 0.52f;
    const float border = std::max(1.0f, 1.4f * s);
    const float a = std::clamp(pulse_alpha, 0.0f, 1.0f);

    dl->AddRectFilled(ImVec2(x0 + 1.5f * s, y0 + 1.5f * s),
                      ImVec2(x1 + 1.5f * s, y1 + 1.5f * s), Col(6, 8, 12, 0.48f * a));
    if (warm_tint) {
      dl->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, ym), Col(252, 228, 184, 0.96f * a),
                                  Col(252, 228, 184, 0.96f * a), Col(255, 244, 220, 0.98f * a),
                                  Col(255, 244, 220, 0.98f * a));
      dl->AddRectFilledMultiColor(ImVec2(x0, ym), ImVec2(x1, y1), Col(234, 200, 144, 0.96f * a),
                                  Col(234, 200, 144, 0.96f * a), Col(198, 160, 102, 0.95f * a),
                                  Col(198, 160, 102, 0.95f * a));
    } else {
      dl->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, ym), Col(236, 242, 250, 0.94f * a),
                                  Col(236, 242, 250, 0.94f * a), Col(255, 255, 255, 0.98f * a),
                                  Col(255, 255, 255, 0.98f * a));
      dl->AddRectFilledMultiColor(ImVec2(x0, ym), ImVec2(x1, y1), Col(218, 226, 238, 0.96f * a),
                                  Col(218, 226, 238, 0.96f * a), Col(174, 186, 202, 0.95f * a),
                                  Col(174, 186, 202, 0.95f * a));
    }
    dl->AddLine(ImVec2(x0 + border, y0 + border), ImVec2(x1 - border, y0 + border),
                Col(255, 255, 255, 0.85f * a), 1.0f);
    dl->AddLine(ImVec2(x0 + border, y1 - border), ImVec2(x1 - border, y1 - border),
                Col(100, 112, 128, 0.80f * a), 1.0f);
    dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), Col(20, 26, 36, 0.96f * a), 0.0f, 0, border);
  }

  void DrawPlate(float vx, float vy, float vw, float vh, const char* label, float font_v,
                 bool arrows = false, float plate_alpha = 1.0f, float arrow_alpha = 1.0f) const {
    MetallicPlateStyle st;
    st.box_x = Px(vx);
    st.box_y = Py(vy);
    st.box_w = W(vw);
    st.box_h = H(vh);
    st.font_size = font_v * s;
    st.arrow_size = 7.0f * s;
    st.arrow_gap = 5.0f * s;
    st.ui_scale_x = sx;
    st.ui_scale_y = sy;
    st.draw_arrows = arrows;
    st.plate_alpha = plate_alpha;
    st.text_alpha = plate_alpha;
    st.arrow_alpha = arrow_alpha;
    DrawMetallicPlate(dl, st, label);
  }

  ImFont* PickFont(bool use_bold) const { return (use_bold && bold) ? bold : font; }

  void DrawTextShadow(float vx, float vy, float size_v, ImU32 col, std::string_view text,
                      bool use_bold = false) const {
    if (text.empty()) return;
    ImFont* f = PickFont(use_bold);
    const float fs = FontPx(size_v);
    const float a = static_cast<float>((col >> 24) & 0xFFu) / 255.0f;
    dl->AddText(f, fs, ImVec2(Px(vx) + std::max(1.0f, s), Py(vy) + std::max(1.0f, s)),
                Col(0, 0, 0, 0.72f * a), text.data(), text.data() + text.size());
    dl->AddText(f, fs, Pt(vx, vy), col, text.data(), text.data() + text.size());
  }

  float MeasureText(float size_v, std::string_view text, bool use_bold = false) const {
    if (text.empty()) return 0.0f;
    ImFont* f = PickFont(use_bold);
    const float fs = FontPx(size_v);
    return f->CalcTextSizeA(fs, FLT_MAX, 0.0f, text.data(), text.data() + text.size()).x /
           std::max(0.01f, sx);
  }

  std::string FitText(float size_v, std::string_view text, float max_vw,
                      bool use_bold = false) const {
    if (text.empty() || max_vw <= 4.0f) return {};
    if (MeasureText(size_v, text, use_bold) <= max_vw) return std::string(text);
    std::string out(text);
    while (out.size() > 3 && MeasureText(size_v, out + "...", use_bold) > max_vw) {
      out.pop_back();
    }
    return out + "...";
  }

  void DrawTextMarquee(float vx, float vy, float max_vw, float clip_vh, float size_v, ImU32 col,
                       std::string_view text, bool active, double elapsed_sec, bool shadow = true,
                       bool use_bold = false) const {
    if (text.empty() || max_vw <= 4.0f) return;
    const float full_w = MeasureText(size_v, text, use_bold);
    if (full_w <= max_vw) {
      if (shadow) {
        DrawTextShadow(vx, vy, size_v, col, text, use_bold);
      } else {
        dl->AddText(PickFont(use_bold), FontPx(size_v), Pt(vx, vy), col, text.data(),
                    text.data() + text.size());
      }
      return;
    }
    if (!active) {
      const std::string fitted = FitText(size_v, text, max_vw, use_bold);
      if (shadow) {
        DrawTextShadow(vx, vy, size_v, col, fitted, use_bold);
      } else {
        dl->AddText(PickFont(use_bold), FontPx(size_v), Pt(vx, vy), col, fitted.data(),
                    fitted.data() + fitted.size());
      }
      return;
    }

    const float overflow = (full_w - max_vw) + 8.0f;
    constexpr double kPauseStart = 0.75;
    constexpr double kPauseEnd = 1.00;
    constexpr double kReturnDur = 0.45;
    constexpr double kScrollSpeed = 48.0;  // virtual px/sec
    const double scroll_dur = std::max(0.4, static_cast<double>(overflow) / kScrollSpeed);
    const double cycle = kPauseStart + scroll_dur + kPauseEnd + kReturnDur;
    const double t = std::fmod(std::max(0.0, elapsed_sec), cycle);

    float offset_v = 0.0f;
    if (t < kPauseStart) {
      offset_v = 0.0f;
    } else if (t < kPauseStart + scroll_dur) {
      offset_v = overflow * static_cast<float>((t - kPauseStart) / scroll_dur);
    } else if (t < kPauseStart + scroll_dur + kPauseEnd) {
      offset_v = overflow;
    } else {
      const float u =
          static_cast<float>((t - (kPauseStart + scroll_dur + kPauseEnd)) / kReturnDur);
      const float smooth = u * u * (3.0f - 2.0f * u);
      offset_v = overflow * (1.0f - smooth);
    }

    dl->PushClipRect(Pt(vx - 1.0f, vy - 2.0f), Pt(vx + max_vw + 1.0f, vy + clip_vh), true);
    if (shadow) {
      DrawTextShadow(vx - offset_v, vy, size_v, col, text, use_bold);
    } else {
      dl->AddText(PickFont(use_bold), FontPx(size_v), Pt(vx - offset_v, vy), col, text.data(),
                  text.data() + text.size());
    }
    dl->PopClipRect();
  }

  void DrawChevron(float cx_v, float cy_v, float sz_v, bool right, ImU32 fill,
                   float alpha = 1.0f) const {
    const float cx = Px(cx_v);
    const float cy = Py(cy_v);
    const float hs = sz_v * s;
    const ImU32 f = (fill & 0x00FFFFFFu) |
                    (static_cast<ImU32>(std::clamp(static_cast<int>(alpha * 255.0f), 0, 255))
                     << 24);
    const ImU32 edge = Col(16, 20, 28, 0.9f * alpha);
    if (right) {
      const ImVec2 p0(cx + hs, cy);
      const ImVec2 p1(cx - hs * 0.65f, cy - hs * 0.9f);
      const ImVec2 p2(cx - hs * 0.65f, cy + hs * 0.9f);
      dl->AddTriangleFilled(p0, p1, p2, f);
      dl->AddTriangle(p0, p1, p2, edge, std::max(1.0f, s));
    } else {
      const ImVec2 p0(cx - hs, cy);
      const ImVec2 p1(cx + hs * 0.65f, cy - hs * 0.9f);
      const ImVec2 p2(cx + hs * 0.65f, cy + hs * 0.9f);
      dl->AddTriangleFilled(p0, p1, p2, f);
      dl->AddTriangle(p0, p1, p2, edge, std::max(1.0f, s));
    }
  }

  void DrawEqBars(float vx, float vy, float vw, float vh, bool active, double t_sec,
                  bool on_light) const {
    constexpr int kBars = 5;
    const float gap = vw * 0.08f;
    const float bar_w = (vw - gap * (kBars - 1)) / kBars;
    for (int i = 0; i < kBars; ++i) {
      const float phase = static_cast<float>(t_sec * (7.5 + i * 1.9) + i * 1.3);
      const float frac = active ? (0.25f + 0.72f * (0.5f + 0.5f * std::sin(phase))) : 0.16f;
      const float bh = vh * frac;
      const float bx = vx + i * (bar_w + gap);
      const float by = vy + vh - bh;
      const ImU32 c = on_light ? (active ? Col(28, 42, 66, 0.95f) : Col(80, 92, 110, 0.55f))
                               : (active ? Col(218, 236, 255, 0.96f) : Col(120, 138, 160, 0.45f));
      dl->AddRectFilled(Pt(bx, by), Pt(bx + bar_w, vy + vh), c, std::max(1.0f, s * 0.8f));
    }
  }
};

struct PromptGlyphs {
  const char* a = "A";
  const char* b = "B";
  const char* x = "X";
  const char* y = "Y";
  const char* lb = "LB";
  const char* rb = "RB";
  const char* lt = "LT";
  const char* rt = "RT";
  ImU32 col_a = IM_COL32(68, 186, 78, 255);
  ImU32 col_b = IM_COL32(224, 68, 62, 255);
  ImU32 col_x = IM_COL32(58, 134, 230, 255);
  ImU32 col_y = IM_COL32(236, 198, 52, 255);
  bool white_discs = false;
};

PromptGlyphs GlyphsForStyle(prompts::Style style) {
  PromptGlyphs g;
  switch (style) {
    case prompts::Style::kXbox:
      break;
    case prompts::Style::kPlayStation:
      g.a = "X";
      g.b = "O";
      g.x = "[]";
      g.y = "^";
      g.lb = "L1";
      g.rb = "R1";
      g.lt = "L2";
      g.rt = "R2";
      g.col_a = IM_COL32(84, 146, 240, 255);
      g.col_b = IM_COL32(232, 86, 98, 255);
      g.col_x = IM_COL32(222, 114, 182, 255);
      g.col_y = IM_COL32(52, 192, 152, 255);
      break;
    case prompts::Style::kPlayStationWhite:
      g.a = "X";
      g.b = "O";
      g.x = "[]";
      g.y = "^";
      g.lb = "L1";
      g.rb = "R1";
      g.lt = "L2";
      g.rt = "R2";
      g.col_a = g.col_b = g.col_x = g.col_y = IM_COL32(236, 240, 248, 250);
      g.white_discs = true;
      break;
    case prompts::Style::kSwitch:
      g.a = "B";
      g.b = "A";
      g.x = "Y";
      g.y = "X";
      g.lb = "L";
      g.rb = "R";
      g.lt = "ZL";
      g.rt = "ZR";
      g.col_a = g.col_b = g.col_x = g.col_y = IM_COL32(236, 240, 248, 250);
      g.white_discs = true;
      break;
    case prompts::Style::kSteam:
      g.lb = "L1";
      g.rb = "R1";
      g.lt = "L2";
      g.rt = "R2";
      g.col_a = g.col_b = g.col_x = g.col_y = IM_COL32(236, 240, 248, 250);
      g.white_discs = true;
      break;
  }
  return g;
}

float DrawGlyphCap(const Canvas& c, float vx, float cy_v, const char* txt, bool round_btn,
                   ImU32 fill, bool dark_text, const char* action_label) {
  const float h_v = 22.0f;
  const float y_v = cy_v - h_v * 0.5f;
  const float fs = 12.0f;
  const float tw = c.MeasureText(fs, txt);
  const float w_v = round_btn ? std::max(22.0f, tw + 10.0f) : std::max(30.0f, tw + 12.0f);
  if (round_btn) {
    const ImVec2 center = c.Pt(vx + w_v * 0.5f, cy_v);
    const float r = (h_v * 0.5f) * c.s;
    c.dl->AddCircleFilled(center, r, fill, 20);
    c.dl->AddCircle(center, r, Col(18, 22, 28, 0.92f), 20, std::max(1.0f, 1.2f * c.s));
  } else {
    c.dl->AddRectFilled(c.Pt(vx, y_v), c.Pt(vx + w_v, y_v + h_v), Col(224, 232, 244, 0.92f),
                        3.5f * c.s);
    c.dl->AddRect(c.Pt(vx, y_v), c.Pt(vx + w_v, y_v + h_v), Col(24, 30, 38, 0.95f), 3.5f * c.s,
                  0, std::max(1.0f, 1.2f * c.s));
  }
  const ImU32 fg = (round_btn && !dark_text) ? Col(252, 254, 255, 0.98f) : Col(20, 24, 32, 0.98f);
  const float fpx = c.FontPx(fs);
  const ImVec2 tsz = c.font->CalcTextSizeA(fpx, FLT_MAX, 0.0f, txt);
  c.dl->AddText(c.font, fpx,
                ImVec2(c.Px(vx + w_v * 0.5f) - tsz.x * 0.5f, c.Py(cy_v) - tsz.y * 0.5f), fg, txt);
  const float lx = vx + w_v + 6.0f;
  const float label_fs = 13.5f;
  const float lfpx = c.FontPx(label_fs);
  const ImVec2 lsz = c.font->CalcTextSizeA(lfpx, FLT_MAX, 0.0f, action_label);
  c.dl->AddText(c.font, lfpx, ImVec2(c.Px(lx), c.Py(cy_v) - lsz.y * 0.5f), Col(228, 236, 248, 0.95f),
                action_label);
  return (w_v + 6.0f + lsz.x / std::max(0.01f, c.sx) + 18.0f);
}

std::string FormatSlotSummary(const UiState& st, const SlotConfig& slot) {
  switch (slot.mode) {
    case SlotMode::kDefault:
      return "Default";
    case SlotMode::kPlaylist:
      return "Playlist";
    case SlotMode::kPinned:
      if (slot.track_id.empty()) return "Pick Track...";
      return st.FindTrackTitle(slot.track_id);
  }
  return "Default";
}

bool IsBattleCategory(std::string_view cat) {
  return cat.empty() || cat == "Battle" || cat == "Fight" || cat == "Character" || cat == "Remix" ||
         cat == "Stage";
}

std::string FormatMmSs(int total_sec) {
  const int clamped = std::max(0, total_sec);
  char buf[32];
  std::snprintf(buf, sizeof(buf), "%d:%02d", clamped / 60, clamped % 60);
  return std::string(buf);
}

std::string FormatNowPlayingTiming(double pos_sec, double dur_sec) {
  const int dur_i = (dur_sec > 0.5) ? std::max(1, static_cast<int>(std::lround(dur_sec))) : 0;
  int pos_i = std::max(0, static_cast<int>(std::floor(pos_sec)));
  if (dur_i > 0) pos_i = std::min(pos_i, dur_i);
  if (dur_i > 0) {
    return FormatMmSs(pos_i) + " / " + FormatMmSs(dur_i);
  }
  return FormatMmSs(pos_i);
}

std::string FormatRowTiming(double pos_sec, double dur_sec, bool is_playing) {
  const int dur_i = (dur_sec > 0.5) ? std::max(1, static_cast<int>(std::lround(dur_sec))) : 0;
  if (is_playing) {
    int pos_i = std::max(0, static_cast<int>(std::floor(pos_sec)));
    if (dur_i > 0) pos_i = std::min(pos_i, dur_i);
    if (dur_i > 0) {
      return FormatMmSs(pos_i) + " / " + FormatMmSs(dur_i);
    }
    return FormatMmSs(pos_i);
  }
  if (dur_i <= 0) return {};
  return FormatMmSs(dur_i);
}

// Draws a crisp vector beamed double eighth-note silhouette matching Tekken 8's "My Playlist" tiles.
void DrawMusicNoteSilhouette(const Canvas& c, float cx, float cy, float sz, float alpha) {
  const ImU32 col = Col(224, 232, 246, 0.24f * alpha);
  const float stem_w = sz * 0.055f;
  const float note_rx = sz * 0.115f;
  const float note_ry = sz * 0.082f;

  // Left & right note heads.
  const float lnx = cx - sz * 0.19f;
  const float lny = cy + sz * 0.24f;
  const float rnx = cx + sz * 0.17f;
  const float rny = cy + sz * 0.17f;
  c.dl->AddEllipseFilled(c.Pt(lnx, lny), ImVec2(note_rx * c.sx, note_ry * c.sy), col, -0.35f, 20);
  c.dl->AddEllipseFilled(c.Pt(rnx, rny), ImVec2(note_rx * c.sx, note_ry * c.sy), col, -0.35f, 20);

  // Two vertical stems rising from right side of each note head.
  const float lsx = lnx + note_rx * 0.65f;
  const float rsx = rnx + note_rx * 0.65f;
  const float top_l = cy - sz * 0.22f;
  const float top_r = cy - sz * 0.30f;
  c.dl->AddRectFilled(c.Pt(lsx - stem_w * 0.5f, top_l), c.Pt(lsx + stem_w * 0.5f, lny), col);
  c.dl->AddRectFilled(c.Pt(rsx - stem_w * 0.5f, top_r), c.Pt(rsx + stem_w * 0.5f, rny), col);

  // Slanted top beam joining both stems.
  const float beam_h = sz * 0.095f;
  c.dl->AddQuadFilled(c.Pt(lsx - stem_w * 0.5f, top_l), c.Pt(rsx + stem_w * 0.5f, top_r),
                      c.Pt(rsx + stem_w * 0.5f, top_r + beam_h),
                      c.Pt(lsx - stem_w * 0.5f, top_l + beam_h), col);
}

struct CarouselArtTextures {
  std::array<ImTextureData*, static_cast<size_t>(Game::kCount)> games{};

  ImTextureData* Get(Game g) const noexcept {
    const size_t idx = static_cast<size_t>(g);
    return (idx < games.size()) ? games[idx] : nullptr;
  }
};

// Draws one Tekken 8-inspired square album cover card for the Jukebox carousel.
// Uses locally extracted user game art when cached under <user_data>/jukebox/art/, falling back
// cleanly to procedural series artwork whenever a game hasn't been extracted yet.
void DrawCarouselCardArt(const Canvas& c, const UiState& st, const CarouselArtTextures& art,
                         CarouselCard card, float x, float y, float sz, float alpha, bool focused,
                         bool active, float pulse) {
  const float x0 = std::floor(c.Px(x));
  const float y0 = std::floor(c.Py(y));
  const float x1 = std::ceil(c.Px(x + sz));
  const float y1 = std::ceil(c.Py(y + sz));

  // Soft drop shadow behind tile.
  const float sh = focused ? 8.0f * c.s : 4.0f * c.s;
  c.dl->AddRectFilled(ImVec2(x0 + sh * 0.5f, y0 + sh), ImVec2(x1 + sh * 0.5f, y1 + sh),
                      Col(0, 0, 0, (focused ? 0.62f : 0.42f) * alpha));

  bool not_imported = false;
  if (card == CarouselCard::kDoa2u && st.ImportedCount(Game::kDoa2u) == 0) not_imported = true;
  if (card == CarouselCard::kDoa3 && st.ImportedCount(Game::kDoa3) == 0) not_imported = true;
  if (card == CarouselCard::kDoaX2 && st.ImportedCount(Game::kDoaX2) == 0) not_imported = true;
  const float art_a = not_imported ? (alpha * 0.55f) : alpha;

  c.dl->PushClipRect(ImVec2(x0, y0), ImVec2(x1, y1), true);

  if (card == CarouselCard::kAllGames) {
    // Tekken 8 "All" style 2x2 series mosaic card using real local cover textures per quadrant
    // whenever available, falling back per quadrant to crisp procedural series tiles.
    const float mx = (x0 + x1) * 0.5f;
    const float my = (y0 + y1) * 0.5f;
    const auto draw_quad = [&](Game g, float qx0, float qy0, float qx1, float qy1, float qcx,
                               float qcy, const char* lbl, ImU32 tl, ImU32 tr, ImU32 br,
                               ImU32 bl) {
      const bool q_dim = (g != Game::kDoa4 && st.ImportedCount(g) == 0);
      const float qa = q_dim ? (art_a * 0.58f) : art_a;
      if (ImTextureData* qtex = art.Get(g)) {
        const ImU32 tint =
            IM_COL32(255, 255, 255, static_cast<int>(std::clamp(qa * 255.0f, 0.0f, 255.0f)));
        c.dl->AddImage(qtex->GetTexRef(), ImVec2(qx0, qy0), ImVec2(qx1, qy1), ImVec2(0.0f, 0.0f),
                       ImVec2(1.0f, 1.0f), tint);
        if (q_dim) {
          c.dl->AddRectFilled(ImVec2(qx0, qy0), ImVec2(qx1, qy1), Col(8, 12, 20, 0.42f * art_a));
        }
      } else {
        c.dl->AddRectFilledMultiColor(ImVec2(qx0, qy0), ImVec2(qx1, qy1), tl, tr, br, bl);
        const float qfs = sz * 0.088f;
        const float lw = c.MeasureText(qfs, lbl, true);
        c.DrawTextShadow(qcx - lw * 0.5f, qcy - qfs * 0.55f, qfs,
                         Col(246, 250, 255, 0.94f * qa), lbl, true);
      }
    };
    draw_quad(Game::kDoa4, x0, y0, mx, my, x + sz * 0.25f, y + sz * 0.25f, "DOA4",
              Col(34, 52, 108, art_a), Col(62, 92, 168, art_a), Col(40, 62, 128, art_a),
              Col(22, 34, 72, art_a));
    draw_quad(Game::kDoa2u, mx, y0, x1, my, x + sz * 0.75f, y + sz * 0.25f, "DOA2U",
              Col(142, 34, 48, art_a), Col(92, 22, 34, art_a), Col(128, 36, 48, art_a),
              Col(168, 52, 62, art_a));
    draw_quad(Game::kDoa3, x0, my, mx, y1, x + sz * 0.25f, y + sz * 0.75f, "DOA3",
              Col(20, 64, 118, art_a), Col(36, 98, 168, art_a), Col(20, 56, 104, art_a),
              Col(12, 34, 68, art_a));
    draw_quad(Game::kDoaX2, mx, my, x1, y1, x + sz * 0.75f, y + sz * 0.75f, "DOAX2",
              Col(22, 128, 148, art_a), Col(216, 118, 74, art_a), Col(184, 88, 58, art_a),
              Col(18, 92, 114, art_a));

    // Subtle divider cross + centered frosted emblem badge.
    c.dl->AddLine(ImVec2(mx, y0), ImVec2(mx, y1), Col(240, 246, 255, 0.34f * art_a), 1.0f);
    c.dl->AddLine(ImVec2(x0, my), ImVec2(x1, my), Col(240, 246, 255, 0.34f * art_a), 1.0f);
    const float bw = sz * 0.44f;
    const float bh = sz * 0.22f;
    c.dl->AddRectFilled(c.Pt(x + (sz - bw) * 0.5f, y + (sz - bh) * 0.5f),
                        c.Pt(x + (sz + bw) * 0.5f, y + (sz + bh) * 0.5f),
                        Col(14, 18, 28, 0.86f * art_a), 3.0f * c.s);
    c.dl->AddRect(c.Pt(x + (sz - bw) * 0.5f, y + (sz - bh) * 0.5f),
                  c.Pt(x + (sz + bw) * 0.5f, y + (sz + bh) * 0.5f),
                  Col(230, 240, 255, 0.82f * art_a), 3.0f * c.s, 0, std::max(1.0f, c.s));
    const float afs = sz * 0.13f;
    const float aw = c.MeasureText(afs, "ALL", true);
    c.DrawTextShadow(x + (sz - aw) * 0.5f, y + sz * 0.5f - afs * 0.56f, afs,
                     Col(252, 254, 255, 0.98f * art_a), "ALL", true);
  } else if (card == CarouselCard::kPlaylist1 || card == CarouselCard::kPlaylist2 ||
             card == CarouselCard::kPlaylist3) {
    // Tekken 8 "My Playlist 1/2/3" sleek frosted slate-glass tile with beamed eighth note!
    c.dl->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, y1), Col(86, 98, 114, 0.92f * alpha),
                                  Col(72, 84, 100, 0.92f * alpha), Col(28, 34, 44, 0.96f * alpha),
                                  Col(36, 44, 56, 0.96f * alpha));
    DrawMusicNoteSilhouette(c, x + sz * 0.5f, y + sz * 0.5f, sz * 0.84f, alpha);

    const int pl_idx = static_cast<int>(card) - static_cast<int>(CarouselCard::kPlaylist1);
    const std::string& pl_name = st.config().custom_playlists[static_cast<size_t>(pl_idx)].name;
    const char* disp = pl_name.empty() ? CarouselCardTitle(card) : pl_name.c_str();
    const float tfs = sz * 0.105f;
    const float tw = c.MeasureText(tfs, disp, true);
    c.DrawTextShadow(x + (sz - tw) * 0.5f, y + sz * 0.5f - tfs * 0.65f, tfs,
                     Col(248, 250, 255, 0.98f * alpha), disp, true);

    const size_t cnt = st.CustomPlaylistTrackCount(pl_idx);
    const std::string sub =
        (cnt == 0) ? "Empty" : (std::to_string(cnt) + (cnt == 1 ? " track" : " tracks"));
    const float sfs = sz * 0.072f;
    const float sw = c.MeasureText(sfs, sub, false);
    c.DrawTextShadow(x + (sz - sw) * 0.5f, y + sz * 0.62f, sfs,
                     cnt > 0 ? Col(198, 218, 252, 0.92f * alpha)
                             : Col(184, 194, 210, 0.72f * alpha),
                     sub);
  } else {
    // Series Game Tiles (DOA4, DOA2U, DOA3, DOAX2): render locally extracted official splash art
    // when cached, otherwise fall back to iconic procedural palettes & typography.
    const Game card_game = (card == CarouselCard::kDoa4) ? Game::kDoa4
                           : (card == CarouselCard::kDoa2u) ? Game::kDoa2u
                           : (card == CarouselCard::kDoa3)  ? Game::kDoa3
                                                            : Game::kDoaX2;
    if (ImTextureData* tex = art.Get(card_game)) {
      const ImU32 tint =
          IM_COL32(255, 255, 255, static_cast<int>(std::clamp(art_a * 255.0f, 0.0f, 255.0f)));
      c.dl->AddImage(tex->GetTexRef(), ImVec2(x0, y0), ImVec2(x1, y1), ImVec2(0.0f, 0.0f),
                     ImVec2(1.0f, 1.0f), tint);
      // Subtle top glass sheen tying the artwork into DOA4's frosted-glass UI.
      c.dl->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, y0 + (y1 - y0) * 0.22f),
                                    Col(255, 255, 255, 0.11f * art_a),
                                    Col(255, 255, 255, 0.06f * art_a),
                                    Col(255, 255, 255, 0.0f), Col(255, 255, 255, 0.0f));
      if (not_imported) {
        c.dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), Col(8, 12, 20, 0.42f * alpha));
      }
    } else {
      ImU32 c_tl = 0, c_tr = 0, c_br = 0, c_bl = 0, accent = 0;
      const char* top_line = "DEAD OR ALIVE";
      const char* big_num = "4";
      const char* sub_tag = "ORIGINAL SOUNDTRACK";
      if (card == CarouselCard::kDoa4) {
        c_tl = Col(28, 42, 86, art_a);
        c_tr = Col(66, 94, 168, art_a);
        c_br = Col(24, 34, 64, art_a);
        c_bl = Col(16, 22, 42, art_a);
        accent = Col(168, 196, 255, 0.34f * art_a);
        big_num = "4";
        sub_tag = "XBOX 360 - 2005";
      } else if (card == CarouselCard::kDoa2u) {
        c_tl = Col(118, 26, 38, art_a);
        c_tr = Col(178, 52, 58, art_a);
        c_br = Col(72, 18, 28, art_a);
        c_bl = Col(36, 10, 18, art_a);
        accent = Col(255, 208, 128, 0.34f * art_a);
        big_num = "2U";
        sub_tag = "ULTIMATE";
      } else if (card == CarouselCard::kDoa3) {
        c_tl = Col(18, 52, 98, art_a);
        c_tr = Col(42, 114, 186, art_a);
        c_br = Col(16, 44, 82, art_a);
        c_bl = Col(10, 24, 48, art_a);
        accent = Col(154, 224, 255, 0.34f * art_a);
        big_num = "3";
        sub_tag = "ORIGINAL SOUNDTRACK";
      } else {
        c_tl = Col(16, 118, 146, art_a);
        c_tr = Col(48, 174, 186, art_a);
        c_br = Col(218, 112, 68, art_a);
        c_bl = Col(20, 76, 104, art_a);
        accent = Col(255, 236, 168, 0.36f * art_a);
        top_line = "DOA XTREME";
        big_num = "2";
        sub_tag = "ZACK ISLAND";
      }

      c.dl->AddRectFilledMultiColor(ImVec2(x0, y0), ImVec2(x1, y1), c_tl, c_tr, c_br, c_bl);
      c.dl->AddQuadFilled(ImVec2(x0, y0), ImVec2(x0 + (x1 - x0) * 0.65f, y0),
                          ImVec2(x0 + (x1 - x0) * 0.25f, y1), ImVec2(x0, y1),
                          Col(255, 255, 255, 0.08f * art_a));
      c.dl->AddLine(c.Pt(x + sz * 0.14f, y + sz * 0.28f), c.Pt(x + sz * 0.86f, y + sz * 0.28f),
                    accent, std::max(1.0f, 1.5f * c.s));
      c.dl->AddLine(c.Pt(x + sz * 0.14f, y + sz * 0.78f), c.Pt(x + sz * 0.86f, y + sz * 0.78f),
                    accent, std::max(1.0f, 1.5f * c.s));

      const float head_fs = sz * 0.088f;
      const float hw = c.MeasureText(head_fs, top_line, true);
      c.DrawTextShadow(x + (sz - hw) * 0.5f, y + sz * 0.15f, head_fs,
                       Col(244, 248, 255, 0.96f * art_a), top_line, true);

      const float num_fs = sz * 0.38f;
      const float nw = c.MeasureText(num_fs, big_num, true);
      c.DrawTextShadow(x + (sz - nw) * 0.5f, y + sz * 0.31f, num_fs,
                       Col(255, 255, 255, 0.98f * art_a), big_num, true);

      const float sub_fs = sz * 0.068f;
      const float sw = c.MeasureText(sub_fs, sub_tag, true);
      c.DrawTextShadow(x + (sz - sw) * 0.5f, y + sz * 0.82f, sub_fs,
                       Col(228, 238, 252, 0.88f * art_a), sub_tag, true);
    }

    if (not_imported) {
      c.dl->AddRectFilled(c.Pt(x, y + sz * 0.74f), c.Pt(x + sz, y + sz),
                          Col(10, 14, 22, 0.84f * alpha));
      const float nfs = sz * 0.078f;
      const float niw = c.MeasureText(nfs, "NOT IMPORTED", true);
      c.DrawTextShadow(x + (sz - niw) * 0.5f, y + sz * 0.83f, nfs,
                       Col(216, 224, 238, 0.92f * alpha), "NOT IMPORTED", true);
    }
  }

  // Top-left active checkmark badge (matching Tekken 8's iconic active green checkmark!).
  if (active) {
    const float pad = sz * 0.055f;
    const float bsz = sz * 0.145f;
    const float bx = x + pad;
    const float by = y + pad;
    c.dl->AddRectFilled(c.Pt(bx, by), c.Pt(bx + bsz, by + bsz), Col(42, 186, 86, 0.96f * alpha),
                        3.0f * c.s);
    c.dl->AddRect(c.Pt(bx, by), c.Pt(bx + bsz, by + bsz), Col(246, 252, 255, 0.95f * alpha),
                  3.0f * c.s, 0, std::max(1.2f, 1.5f * c.s));
    const float ck_t = std::max(2.0f, bsz * 0.11f * c.s);
    c.dl->AddLine(c.Pt(bx + bsz * 0.22f, by + bsz * 0.52f),
                  c.Pt(bx + bsz * 0.44f, by + bsz * 0.74f), Col(255, 255, 255, 0.99f * alpha),
                  ck_t);
    c.dl->AddLine(c.Pt(bx + bsz * 0.44f, by + bsz * 0.74f),
                  c.Pt(bx + bsz * 0.80f, by + bsz * 0.28f), Col(255, 255, 255, 0.99f * alpha),
                  ck_t);
  }

  c.dl->PopClipRect();

  // Tile border: pulsing DOA4 cobalt-blue + luminous white focus frame on centered card!
  if (focused) {
    const float p = std::clamp(pulse, 0.70f, 1.0f);
    const float pad2 = std::max(3.0f, 4.0f * c.s);
    c.dl->AddRect(ImVec2(x0 - pad2, y0 - pad2), ImVec2(x1 + pad2, y1 + pad2),
                  Col(104, 118, 252, 0.48f * p), 0.0f, 0, std::max(3.0f, 4.0f * c.s));
    c.dl->AddRect(ImVec2(x0 - 1.5f * c.s, y0 - 1.5f * c.s),
                  ImVec2(x1 + 1.5f * c.s, y1 + 1.5f * c.s), Col(142, 168, 255, 0.96f), 0.0f, 0,
                  std::max(2.5f, 3.2f * c.s));
    c.dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), Col(250, 252, 255, 0.95f), 0.0f, 0,
                  std::max(1.2f, 1.4f * c.s));
  } else {
    c.dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), Col(184, 202, 228, 0.42f * alpha), 0.0f, 0,
                  std::max(1.0f, 1.2f * c.s));
  }
}

// Draws tracked uppercase text in native atlas-texel coordinates and transforms vertices so ink
// height equals `target_h_px`, aspect stretches by `stretch_x`, right edge lands at
// `right_px + off_x`, and vertical center lands at `center_y_px + off_y`.
void DrawMatchedSettingsLabelPass(ImDrawList* dl, ImFont* font, float base_font_px,
                                  float tracking_px, float target_h_px, float stretch_x,
                                  float right_px, float center_y_px, float off_x, float off_y,
                                  ImU32 col, const char* text) {
  if (!dl || !font || !text || !*text) return;
  const int vtx_begin = dl->VtxBuffer.Size;
  const size_t len = std::strlen(text);
  float cx = 0.0f;
  for (size_t i = 0; i < len; ++i) {
    const char ch[2] = {text[i], '\0'};
    dl->AddText(font, base_font_px, ImVec2(cx, 0.0f), col, ch, ch + 1);
    cx += font->CalcTextSizeA(base_font_px, FLT_MAX, 0.0f, ch, ch + 1).x + tracking_px;
  }
  const int vtx_end = dl->VtxBuffer.Size;
  if (vtx_end <= vtx_begin) return;

  float min_y = dl->VtxBuffer[vtx_begin].pos.y;
  float max_y = min_y;
  float max_x = dl->VtxBuffer[vtx_begin].pos.x;
  for (int i = vtx_begin + 1; i < vtx_end; ++i) {
    const ImVec2& p = dl->VtxBuffer[i].pos;
    max_x = std::max(max_x, p.x);
    min_y = std::min(min_y, p.y);
    max_y = std::max(max_y, p.y);
  }
  const float actual_h = std::max(1.0f, max_y - min_y);
  const float scale_y = target_h_px / actual_h;
  const float scale_x = scale_y * stretch_x;
  const float src_cy = (min_y + max_y) * 0.5f;
  const float dst_right = right_px + off_x;
  const float dst_cy = center_y_px + off_y;

  for (int i = vtx_begin; i < vtx_end; ++i) {
    ImVec2& p = dl->VtxBuffer[i].pos;
    p.x = dst_right - (max_x - p.x) * scale_x;
    p.y = dst_cy + (p.y - src_cy) * scale_y;
  }
}

ImFont* TryLoadFont(ImFontAtlas* atlas, std::span<const char* const> candidates, float size_px,
                    int oversample_h, int oversample_v, bool pixel_snap_h, const ImWchar* ranges,
                    const char* tag) {
  std::error_code ec;
  for (const char* path : candidates) {
    if (!std::filesystem::exists(path, ec)) continue;
    ImFontConfig cfg;
    cfg.OversampleH = oversample_h;
    cfg.OversampleV = oversample_v;
    cfg.PixelSnapH = pixel_snap_h;
    if (ImFont* f = atlas->AddFontFromFileTTF(path, size_px, &cfg, ranges)) {
      REXLOG_INFO("[doa4][JUKEBOX] {} font: {} ({}px, {}x{})", tag, path, size_px, oversample_h,
                  oversample_v);
      return f;
    }
  }
  REXLOG_INFO("[doa4][JUKEBOX] {} font: default fallback", tag);
  return nullptr;
}

}  // namespace

void AddSettingsLabelFont(ImFontAtlas* atlas) {
  if (!atlas) return;
  static constexpr ImWchar kAsciiRanges[] = {0x0020, 0x007E, 0};

  // Native 720p texel density (20 px, 1x1 oversampling) matching retail spOption.xpr WARNING/EXIT
  // stroke weight (4 px bold stems at 1440p) and squared uppercase proportions.
  static constexpr std::array<const char*, 4> kSettingsCandidates = {{
#if defined(_WIN32)
      "C:\\Windows\\Fonts\\tahomabd.ttf",
      "C:\\Windows\\Fonts\\arialbd.ttf",
      "C:\\Windows\\Fonts\\segoeuib.ttf",
      "C:\\Windows\\Fonts\\YuGothB.ttc",
#elif defined(__APPLE__)
      "/System/Library/Fonts/Supplemental/Tahoma Bold.ttf",
      "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
      "/System/Library/Fonts/Helvetica.ttc",
      "/System/Library/Fonts/SFNS.ttf",
#else
      "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
      "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
      "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf",
      "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
#endif
  }};
  g_settings_label_font = TryLoadFont(atlas, kSettingsCandidates, 20.0f, 1, 1, false, kAsciiRanges,
                                      "settings label");

  // Smooth anti-aliased UI font matching the ESC menu (Segoe UI / Arial / Calibri, 2x2 oversampling).
  static constexpr std::array<const char*, 3> kUiCandidates = {{
#if defined(_WIN32)
      "C:\\Windows\\Fonts\\segoeui.ttf",
      "C:\\Windows\\Fonts\\arial.ttf",
      "C:\\Windows\\Fonts\\calibri.ttf",
#elif defined(__APPLE__)
      "/System/Library/Fonts/Supplemental/Arial.ttf",
      "/System/Library/Fonts/Helvetica.ttc",
      "/System/Library/Fonts/SFNS.ttf",
#else
      "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
      "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
      "/usr/share/fonts/TTF/DejaVuSans.ttf",
#endif
  }};
  g_jukebox_ui_font = TryLoadFont(atlas, kUiCandidates, 24.0f, 2, 2, true,
                                  atlas->GetGlyphRangesDefault(), "jukebox ui");

  // Bold geometric font for crisp carousel album cover typography.
  static constexpr std::array<const char*, 3> kBoldCandidates = {{
#if defined(_WIN32)
      "C:\\Windows\\Fonts\\segoeuib.ttf",
      "C:\\Windows\\Fonts\\arialbd.ttf",
      "C:\\Windows\\Fonts\\seguisb.ttf",
#elif defined(__APPLE__)
      "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
      "/System/Library/Fonts/Supplemental/Tahoma Bold.ttf",
      "/System/Library/Fonts/Helvetica.ttc",
#else
      "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
      "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
      "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf",
#endif
  }};
  g_carousel_bold_font =
      TryLoadFont(atlas, kBoldCandidates, 44.0f, 2, 2, true, kAsciiRanges, "carousel bold");
}

SettingsLabelOverlayDialog::SettingsLabelOverlayDialog(rex::ui::IUISystem* ui_sys)
    : doa4::ui::ImGuiDialog(ui_sys) {}

void SettingsLabelOverlayDialog::OnDraw(ImGuiIO& io) {
  if (io.DisplaySize.x <= 0.0f || io.DisplaySize.y <= 0.0f) return;

  const jukebox::SettingsRowState st = jukebox::SnapshotSettingsRowState();
  if (!st.visible) return;
  const int64_t now_ms = OverlayNowMs();
  if (st.updated_ms > 0 && (now_ms - st.updated_ms) > kStaleSettingsRowMs) {
    jukebox::HideSettingsRow();
    return;
  }
  const float alpha = std::clamp(st.page_alpha, 0.0f, 1.0f);
  if (alpha <= 0.01f) return;

  const hitboxes::Viewport vp = hitboxes::ComputePresentViewport(
      io.DisplaySize.x, io.DisplaySize.y, 16.0f / 9.0f,
      rex::cvar::Query<bool>("present_letterbox"));
  if (vp.width <= 0.0f || vp.height <= 0.0f) return;

  const float sx = vp.width / kVirtW;
  const float sy = vp.height / kVirtH;
  ImFont* font = g_settings_label_font ? g_settings_label_font : ImGui::GetFont();
  if (!font) return;

  const float right_px = vp.x + 419.0f * sx;
  const float center_y_px = vp.y + 386.8f * sy;
  const float target_h_px = 15.2f * sy;
  constexpr float base_font_px = 20.0f;
  const float tracking_px = 1.75f;
  constexpr float kStretchX = 1.14f;
  constexpr const char* kLabel = "JUKEBOX";

  ImDrawList* dl = ImGui::GetBackgroundDrawList();
  dl->PushClipRect(ImVec2(vp.x, vp.y), ImVec2(vp.x + vp.width, vp.y + vp.height), true);

  if (st.selected) {
    const float glow_a = alpha * std::clamp(st.pulse, 0.55f, 1.0f);
    struct Ring {
      float radius_v;
      int steps;
      float alpha_mul;
    };
    constexpr std::array<Ring, 3> kRings = {{
        {2.8f, 12, 0.16f},
        {1.7f, 12, 0.36f},
        {0.9f, 8, 0.68f},
    }};
    for (const Ring& ring : kRings) {
      const ImU32 glow_col = Col(104, 115, 252, ring.alpha_mul * glow_a);
      for (int i = 0; i < ring.steps; ++i) {
        const float ang = static_cast<float>((kTwoPi * i) / ring.steps);
        const float ox = std::cos(ang) * ring.radius_v * sx;
        const float oy = std::sin(ang) * ring.radius_v * sy;
        DrawMatchedSettingsLabelPass(dl, font, base_font_px, tracking_px, target_h_px, kStretchX,
                                     right_px, center_y_px, ox, oy, glow_col, kLabel);
      }
    }
  } else {
    DrawMatchedSettingsLabelPass(dl, font, base_font_px, tracking_px, target_h_px, kStretchX,
                                 right_px, center_y_px, 0.0f, -1.6f * sy,
                                 Col(42, 42, 42, 0.72f * alpha), kLabel);
    DrawMatchedSettingsLabelPass(dl, font, base_font_px, tracking_px, target_h_px, kStretchX,
                                 right_px, center_y_px, -0.7f * sx, -0.9f * sy,
                                 Col(54, 54, 54, 0.50f * alpha), kLabel);
    DrawMatchedSettingsLabelPass(dl, font, base_font_px, tracking_px, target_h_px, kStretchX,
                                 right_px, center_y_px, 0.6f * sx, -0.9f * sy,
                                 Col(64, 64, 64, 0.30f * alpha), kLabel);
  }

  DrawMatchedSettingsLabelPass(dl, font, base_font_px, tracking_px, target_h_px, kStretchX,
                               right_px, center_y_px, 0.0f, 0.0f,
                               Col(255, 255, 255, 0.98f * alpha), kLabel);
  DrawMatchedSettingsLabelPass(dl, font, base_font_px, tracking_px, target_h_px, kStretchX,
                               right_px, center_y_px, 0.0f, 0.0f,
                               Col(255, 255, 255, 0.30f * alpha), kLabel);

  dl->PopClipRect();
}

struct JukeboxDialog::ArtTextureCache {
  struct Slot {
    std::unique_ptr<ImTextureData> tex;
    std::filesystem::file_time_type mtime{};
    bool loaded = false;
  };
  std::array<Slot, static_cast<size_t>(Game::kCount)> slots{};
  double last_poll_sec = -10.0;

  ~ArtTextureCache() {
    if (ImGui::GetCurrentContext()) {
      for (Slot& slot : slots) {
        if (slot.tex) ImGui::UnregisterUserTexture(slot.tex.get());
      }
    }
  }

  void Poll(const std::filesystem::path& user_data, double now_sec) {
    if (user_data.empty()) return;
    if (last_poll_sec >= 0.0 && (now_sec - last_poll_sec) < 1.0) return;
    last_poll_sec = now_sec;

    for (size_t i = 0; i < slots.size(); ++i) {
      const Game g = static_cast<Game>(i);
      const std::filesystem::path p = jukebox_art::ArtFilePath(user_data, g);
      if (p.empty()) continue;
      std::error_code ec;
      if (!std::filesystem::is_regular_file(p, ec) || ec) continue;
      const auto mt = std::filesystem::last_write_time(p, ec);
      if (ec) continue;
      if (slots[i].loaded && slots[i].mtime == mt) continue;

      std::ifstream in(p, std::ios::binary | std::ios::ate);
      if (!in.is_open()) continue;
      const std::streamoff sz = in.tellg();
      if (sz <= 64 || sz > 4 * 1024 * 1024) continue;
      std::vector<uint8_t> bytes(static_cast<size_t>(sz));
      in.seekg(0, std::ios::beg);
      in.read(reinterpret_cast<char*>(bytes.data()), sz);
      if (in.gcount() != sz) continue;

      const auto decoded = achievements::DecodePngRgba(bytes);
      if (!decoded || decoded->width <= 0 || decoded->height <= 0) continue;

      if (slots[i].tex && ImGui::GetCurrentContext()) {
        ImGui::UnregisterUserTexture(slots[i].tex.get());
      }
      auto tex = std::make_unique<ImTextureData>();
      tex->Create(ImTextureFormat_RGBA32, decoded->width, decoded->height);
      std::memcpy(tex->GetPixels(), decoded->pixels.data(), decoded->pixels.size());
      tex->UseColors = true;
      ImGui::RegisterUserTexture(tex.get());
      slots[i].tex = std::move(tex);
      slots[i].mtime = mt;
      slots[i].loaded = true;
    }
  }

  CarouselArtTextures Snapshot() const noexcept {
    CarouselArtTextures out{};
    for (size_t i = 0; i < slots.size(); ++i) {
      out.games[i] = slots[i].tex.get();
    }
    return out;
  }
};

JukeboxDialog::JukeboxDialog(rex::ui::IUISystem* ui_sys, JukeboxHost host)
    : doa4::ui::ImGuiDialog(ui_sys), host_(std::move(host)),
      art_cache_(std::make_unique<ArtTextureCache>()) {
  last_focused_track_.fill(-1);
  if (host_.runtime) {
    state_.Init(host_.runtime->GetConfig(), host_.runtime->GetAllCatalogTracks());
    if (const auto np = host_.runtime->NowPlaying()) {
      have_now_playing_ = true;
      now_playing_id_ = np->track_id;
      now_playing_title_ = np->title;
      now_playing_game_ = np->game;
      now_playing_is_preview_ = np->is_preview;
      now_playing_pos_sec_ = np->position_sec;
      now_playing_dur_sec_ = np->duration_sec;
      if (np->is_preview) state_.SyncPreviewTrack(np->track_id);
    }
  } else {
    state_.Init(jukebox::DefaultConfig(), {});
  }
  carousel_visual_pos_ = static_cast<float>(state_.carousel_index());
  carousel_pos_init_ = true;
  // Retail Settings already played its native confirm sound (cue 0x3C) when opening Jukebox.
  jukebox::ClearPendingMenuSfx();
}

JukeboxDialog::~JukeboxDialog() {
  art_cache_.reset();
  nav_feed_.Stop();
}

std::optional<PadPress> JukeboxDialog::PadPressNow() const {
  if (!drive_slot_ || !drive_has_last_) return std::nullopt;
  if ((drive_last_buttons_ & (pad_menu::kB | pad_menu::kA)) == 0) return std::nullopt;
  return PadPress{*drive_slot_, drive_last_buttons_};
}

void JukeboxDialog::RefreshFromRuntimeIfNeeded() {
  if (!host_.runtime) return;
  if (const auto np = host_.runtime->NowPlaying()) {
    have_now_playing_ = true;
    now_playing_id_ = np->track_id;
    now_playing_title_ = np->title;
    now_playing_game_ = np->game;
    now_playing_is_preview_ = np->is_preview;
    now_playing_pos_sec_ = np->position_sec;
    now_playing_dur_sec_ = np->duration_sec;
    state_.SyncPreviewTrack(np->is_preview ? std::string_view(np->track_id) : std::string_view{});
  } else {
    have_now_playing_ = false;
    now_playing_id_.clear();
    now_playing_title_.clear();
    now_playing_is_preview_ = false;
    now_playing_pos_sec_ = 0.0;
    now_playing_dur_sec_ = 0.0;
    state_.SyncPreviewTrack({});
  }
}

void JukeboxDialog::ApplyStepResult(const StepResult& res) {
  switch (res.sfx) {
    case UiSfx::kMove: jukebox::QueueMenuSfx(jukebox::MenuSfx::kMove); break;
    case UiSfx::kConfirm: jukebox::QueueMenuSfx(jukebox::MenuSfx::kConfirm); break;
    case UiSfx::kCancel: jukebox::QueueMenuSfx(jukebox::MenuSfx::kCancel); break;
    case UiSfx::kNone: break;
  }
  if (res.config_changed && host_.runtime && !res.save_config) {
    host_.runtime->UpdateConfig(state_.config(), /*save_to_disk=*/false);
  }
  if (res.reset_triggered) {
    status_flash_ = "Settings reset to retail defaults.";
    status_flash_until_ = ImGui::GetTime() + 2.2;
  }
  if (res.picker_assigned) {
    status_flash_ = "Track assigned.";
    status_flash_until_ = ImGui::GetTime() + 1.8;
  }
  if (res.carousel_applied) {
    const auto& cfg = state_.config();
    if (cfg.preset == Preset::kRetailDefault) {
      status_flash_ = "Applied Retail Default.";
    } else {
      status_flash_ = std::string("Active: ") + PresetLabel(cfg.preset) + " (" +
                      PlayOrderLabel(cfg.play_order) + ")";
    }
    status_flash_until_ = ImGui::GetTime() + 2.0;
  }
  if (res.playlist_cleared) {
    status_flash_ = "Playlist cleared.";
    status_flash_until_ = ImGui::GetTime() + 1.8;
  }
  if (res.unavailable_game) {
    status_flash_ = std::string("No ") + jukebox::GameDisplayName(*res.unavailable_game) +
                    " tracks imported yet (Esc -> Extras).";
    status_flash_until_ = ImGui::GetTime() + 2.6;
  }
  if (res.batch_applied) {
    const std::string gname = jukebox::GameDisplayName(state_.active_tab());
    switch (*res.batch_applied) {
      case Batch::kAll: status_flash_ = "Enabled all " + gname + " tracks."; break;
      case Batch::kBattleDefaults: status_flash_ = "Applied " + gname + " Battle Defaults."; break;
      case Batch::kNone: status_flash_ = "Cleared " + gname + " tracks."; break;
    }
    status_flash_until_ = ImGui::GetTime() + 1.8;
  }
  if (res.toggle_preview_track_id && host_.runtime) {
    if (res.stop_preview) {
      host_.runtime->StopPreviewAndRestoreMenu();
    } else if (!host_.runtime->StartPreview(*res.toggle_preview_track_id)) {
      const bool blocked_by_streamer =
          host_.runtime->IsStreamerMode() &&
          doa4::streamer_mode::IsBlockedJukeboxTrackId(*res.toggle_preview_track_id);
      status_flash_ = blocked_by_streamer ? "Blocked by Streamer mode (Esc -> Extras)."
                                          : "Track unavailable for preview.";
      status_flash_until_ = ImGui::GetTime() + 2.0;
      jukebox::QueueMenuSfx(jukebox::MenuSfx::kCancel);
    }
    RefreshFromRuntimeIfNeeded();
  }
  if (res.close && !close_posted_) {
    close_posted_ = true;
    // Save BEFORE StopPreviewAndRestoreMenu so the restored menu BGM reflects the new config!
    if (res.save_config && host_.runtime) {
      host_.runtime->UpdateConfig(state_.config(), /*save_to_disk=*/true);
    }
    if ((res.stop_preview || res.restore_menu_bgm) && host_.runtime) {
      host_.runtime->StopPreviewAndRestoreMenu(res.menu_config_changed);
    }
    const bool arm_guard = res.arm_release_guard;
    const std::optional<PadPress> press = arm_guard ? PadPressNow() : std::nullopt;
    if (host_.close) {
      if (host_.defer) {
        auto close_fn = host_.close;
        host_.defer([close_fn = std::move(close_fn), arm_guard, press] {
          close_fn(arm_guard, press);
        });
      } else {
        host_.close(arm_guard, press);
      }
    } else {
      Close();
    }
  }
}

void JukeboxDialog::DrivePad(double now_sec) {
  namespace pm = doa4::pad_menu;
  if (close_posted_) return;
  rex::netplay::IHidTitleControl* hid =
      host_.hid ? host_.hid() : REX_INTERFACE(rex::netplay::IHidTitleControl);
  if (!hid) return;

  const auto sample = [hid](int slot, const rex::hid::PadState& g) {
    const rex::hid::PadCalibration cal = hid->GetPadCalibration(static_cast<uint32_t>(slot));
    const rex::hid::StickAxes left =
        rex::hid::ApplyStickCalibration(cal.left, g.thumb_lx, g.thumb_ly);
    return pm::PadSample{uint16_t(g.buttons), int16_t(left.x), int16_t(left.y)};
  };
  const auto any_jukebox_btn = [](const pm::PadSample& s, uint8_t lt, uint8_t rt) {
    return pm::AnyNavKeyDown(s) || (s.buttons & (pm::kLB | pm::kRB | kPadX | kPadY)) != 0 ||
           lt > kTriggerThresh || rt > kTriggerThresh;
  };

  pm::PadSample s{};
  uint8_t lt = 0;
  uint8_t rt = 0;
  bool has_sample = false;

  if (!drive_slot_) {
    for (int slot = 0; slot < 4; ++slot) {
      const rex::netplay::RawPadReading reading = hid->GetRawPadState(uint32_t(slot));
      if (reading.status == rex::netplay::RawPadStatus::kBusy) continue;
      if (reading.status != rex::netplay::RawPadStatus::kOk) {
        claim_seen_[size_t(slot)] = false;
        continue;
      }
      const pm::PadSample now = sample(slot, reading.state);
      const uint8_t nlt = reading.state.left_trigger;
      const uint8_t nrt = reading.state.right_trigger;
      if (claim_seen_[size_t(slot)] && any_jukebox_btn(now, nlt, nrt) &&
          !any_jukebox_btn(claim_last_[size_t(slot)], claim_last_lt_[size_t(slot)],
                           claim_last_rt_[size_t(slot)])) {
        drive_slot_ = slot;
        drive_last_buttons_ = claim_last_[size_t(slot)].buttons;
        drive_last_lt_ = claim_last_lt_[size_t(slot)];
        drive_last_rt_ = claim_last_rt_[size_t(slot)];
        drive_has_last_ = true;
        s = now;
        lt = nlt;
        rt = nrt;
        has_sample = true;
        break;
      }
      claim_last_[size_t(slot)] = now;
      claim_last_lt_[size_t(slot)] = nlt;
      claim_last_rt_[size_t(slot)] = nrt;
      claim_seen_[size_t(slot)] = true;
    }
  } else {
    const rex::netplay::RawPadReading reading = hid->GetRawPadState(uint32_t(*drive_slot_));
    if (reading.status == rex::netplay::RawPadStatus::kOk) {
      s = sample(*drive_slot_, reading.state);
      lt = reading.state.left_trigger;
      rt = reading.state.right_trigger;
      has_sample = true;
    } else if (reading.status != rex::netplay::RawPadStatus::kBusy) {
      nav_feed_.Stop();
      drive_has_last_ = false;
      nav_up_held_ = nav_down_held_ = nav_left_held_ = nav_right_held_ = false;
      repeat_dir_ = 0;
    }
  }

  if (!drive_slot_ || !has_sample) return;

  const uint16_t prev_btn = drive_has_last_ ? drive_last_buttons_ : s.buttons;
  const uint8_t prev_lt = drive_has_last_ ? drive_last_lt_ : lt;
  const uint8_t prev_rt = drive_has_last_ ? drive_last_rt_ : rt;
  drive_last_buttons_ = s.buttons;
  drive_last_lt_ = lt;
  drive_last_rt_ = rt;
  drive_has_last_ = true;

  const std::vector<pm::NavEvent> events = nav_feed_.Step(s);
  for (const pm::NavEvent& e : events) {
    switch (e.key) {
      case pm::Nav::kUp:
        nav_up_held_ = e.down;
        if (e.down) {
          repeat_dir_ = 1;
          repeat_next_sec_ = now_sec + kRepeatInitialDelay;
          ApplyStepResult(state_.HandleAction(Action::kUp));
        } else if (repeat_dir_ == 1) {
          repeat_dir_ = 0;
        }
        break;
      case pm::Nav::kDown:
        nav_down_held_ = e.down;
        if (e.down) {
          repeat_dir_ = 2;
          repeat_next_sec_ = now_sec + kRepeatInitialDelay;
          ApplyStepResult(state_.HandleAction(Action::kDown));
        } else if (repeat_dir_ == 2) {
          repeat_dir_ = 0;
        }
        break;
      case pm::Nav::kLeft:
        nav_left_held_ = e.down;
        if (e.down) {
          repeat_dir_ = 3;
          repeat_next_sec_ = now_sec + kRepeatInitialDelay;
          ApplyStepResult(state_.HandleAction(Action::kLeft));
        } else if (repeat_dir_ == 3) {
          repeat_dir_ = 0;
        }
        break;
      case pm::Nav::kRight:
        nav_right_held_ = e.down;
        if (e.down) {
          repeat_dir_ = 4;
          repeat_next_sec_ = now_sec + kRepeatInitialDelay;
          ApplyStepResult(state_.HandleAction(Action::kRight));
        } else if (repeat_dir_ == 4) {
          repeat_dir_ = 0;
        }
        break;
      case pm::Nav::kActivate:
        if (e.down) ApplyStepResult(state_.HandleAction(Action::kConfirm));
        break;
      case pm::Nav::kCancel:
        if (e.down) ApplyStepResult(state_.HandleAction(Action::kCancel));
        break;
    }
    if (close_posted_) return;
  }

  if (repeat_dir_ != 0 && now_sec >= repeat_next_sec_) {
    const bool still = (repeat_dir_ == 1 && nav_up_held_) || (repeat_dir_ == 2 && nav_down_held_) ||
                       (repeat_dir_ == 3 && nav_left_held_) ||
                       (repeat_dir_ == 4 && nav_right_held_);
    if (still) {
      repeat_next_sec_ = now_sec + kRepeatInterval;
      const Action act = (repeat_dir_ == 1) ? Action::kUp
                         : (repeat_dir_ == 2) ? Action::kDown
                         : (repeat_dir_ == 3) ? Action::kLeft
                                              : Action::kRight;
      ApplyStepResult(state_.HandleAction(act));
      if (close_posted_) return;
    } else {
      repeat_dir_ = 0;
    }
  }

  if (const int step = pm::TabStep(prev_btn, s.buttons)) {
    ApplyStepResult(state_.HandleAction(step < 0 ? Action::kTabPrev : Action::kTabNext));
  }
  const uint16_t pressed = uint16_t(s.buttons & ~prev_btn);
  if ((pressed & kPadX) != 0) ApplyStepResult(state_.HandleAction(Action::kPreview));
  if ((pressed & kPadY) != 0) ApplyStepResult(state_.HandleAction(Action::kToggleGame));
  const bool lt_edge = (lt > kTriggerThresh && prev_lt <= kTriggerThresh);
  const bool rt_edge = (rt > kTriggerThresh && prev_rt <= kTriggerThresh);
  if (lt_edge || rt_edge) ApplyStepResult(state_.HandleAction(Action::kSwitchPane));
}

void JukeboxDialog::HandleKeyboard(double /*now_sec*/) {
  if (close_posted_) return;
  if (ImGui::IsKeyPressed(ImGuiKey_UpArrow, true) || ImGui::IsKeyPressed(ImGuiKey_W, true)) {
    ApplyStepResult(state_.HandleAction(Action::kUp));
  }
  if (ImGui::IsKeyPressed(ImGuiKey_DownArrow, true) || ImGui::IsKeyPressed(ImGuiKey_S, true)) {
    ApplyStepResult(state_.HandleAction(Action::kDown));
  }
  if (ImGui::IsKeyPressed(ImGuiKey_LeftArrow, true) || ImGui::IsKeyPressed(ImGuiKey_A, true)) {
    ApplyStepResult(state_.HandleAction(Action::kLeft));
  }
  if (ImGui::IsKeyPressed(ImGuiKey_RightArrow, true) || ImGui::IsKeyPressed(ImGuiKey_D, true)) {
    ApplyStepResult(state_.HandleAction(Action::kRight));
  }
  if (ImGui::IsKeyPressed(ImGuiKey_Enter, false) ||
      ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false)) {
    ApplyStepResult(state_.HandleAction(Action::kConfirm));
  }
  if (ImGui::IsKeyPressed(ImGuiKey_Space, false)) {
    ApplyStepResult(state_.HandleAction(Action::kPreview));
  }
  if (ImGui::IsKeyPressed(ImGuiKey_Y, false)) {
    ApplyStepResult(state_.HandleAction(Action::kToggleGame));
  }
  if (ImGui::IsKeyPressed(ImGuiKey_LeftBracket, false) || ImGui::IsKeyPressed(ImGuiKey_Q, false)) {
    ApplyStepResult(state_.HandleAction(Action::kTabPrev));
  }
  if (ImGui::IsKeyPressed(ImGuiKey_RightBracket, false) || ImGui::IsKeyPressed(ImGuiKey_E, false)) {
    ApplyStepResult(state_.HandleAction(Action::kTabNext));
  }
  if (ImGui::IsKeyPressed(ImGuiKey_Tab, false)) {
    ApplyStepResult(state_.HandleAction(Action::kSwitchPane));
  }
  if (ImGui::IsKeyPressed(ImGuiKey_Backspace, false)) {
    ApplyStepResult(state_.HandleAction(Action::kCancel));
  }
}

void JukeboxDialog::EnsureScrollVisible(int idx, float list_h, float row_h) {
  const size_t gi = static_cast<size_t>(state_.active_tab());
  if (gi >= scroll_target_y_.size()) return;
  const float top = idx * row_h;
  const float bot = top + row_h;
  if (top < scroll_target_y_[gi]) scroll_target_y_[gi] = top;
  if (bot > scroll_target_y_[gi] + list_h) scroll_target_y_[gi] = bot - list_h;
}

void JukeboxDialog::OnDraw(ImGuiIO& io) {
  if (close_posted_ || io.DisplaySize.x <= 0.0f || io.DisplaySize.y <= 0.0f) return;

  const double now_sec = ImGui::GetTime();
  if (open_sec_ < 0.0) open_sec_ = now_sec;
  ++frame_counter_;

  const bool paused = host_.is_paused && host_.is_paused();
  bool just_resumed = false;
  if (paused) {
    nav_feed_.Stop();
    drive_slot_.reset();
    drive_has_last_ = false;
    claim_seen_.fill(false);
    nav_up_held_ = nav_down_held_ = nav_left_held_ = nav_right_held_ = false;
    repeat_dir_ = 0;
    was_paused_ = true;
  } else if (was_paused_) {
    was_paused_ = false;
    just_resumed = true;
    if (host_.runtime) {
      last_catalog_poll_sec_ = now_sec;
      state_.RefreshTracks(host_.runtime->GetAllCatalogTracks());
    }
  }
  const bool input_enabled = !paused && !just_resumed;

  if (host_.runtime && art_cache_) {
    art_cache_->Poll(host_.runtime->UserDataDir(), now_sec);
  }
  const CarouselArtTextures art_textures =
      art_cache_ ? art_cache_->Snapshot() : CarouselArtTextures{};

  if (host_.runtime && (now_sec - last_catalog_poll_sec_) >= 1.5) {
    last_catalog_poll_sec_ = now_sec;
    state_.RefreshTracks(host_.runtime->GetAllCatalogTracks());
  }
  RefreshFromRuntimeIfNeeded();
  if (input_enabled) {
    DrivePad(now_sec);
    if (close_posted_) return;
    HandleKeyboard(now_sec);
    if (close_posted_) return;
  }

  const hitboxes::Viewport vp = hitboxes::ComputePresentViewport(
      io.DisplaySize.x, io.DisplaySize.y, 16.0f / 9.0f, /*letterbox=*/true);
  if (vp.width <= 0.0f || vp.height <= 0.0f) return;

  ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
  ImGui::SetNextWindowSize(io.DisplaySize, ImGuiCond_Always);
  ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground |
                           ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove |
                           ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoBringToFrontOnFocus |
                           ImGuiWindowFlags_NoFocusOnAppearing;
  if (paused) flags |= ImGuiWindowFlags_NoInputs;
  if (!ImGui::Begin("##doa4_jukebox_canvas", nullptr, flags)) {
    ImGui::End();
    return;
  }

  ImDrawList* dl = ImGui::GetWindowDrawList();
  Canvas c;
  c.dl = dl;
  c.ox = vp.x;
  c.oy = vp.y;
  c.sx = vp.width / kVirtW;
  c.sy = vp.height / kVirtH;
  c.s = std::min(c.sx, c.sy);
  c.font = g_jukebox_ui_font ? g_jukebox_ui_font : ImGui::GetFont();
  c.bold = g_carousel_bold_font ? g_carousel_bold_font : c.font;

  // Track highlighted row focus timer so marquee scrolling always starts cleanly from the left.
  int cur_focus_key = -1;
  if (state_.view() == View::kEditor) {
    if (state_.pane() == Pane::kLeft) {
      cur_focus_key = 100 + state_.left_row();
    } else if (!state_.right_toolbar_focused()) {
      const int gi_k = static_cast<int>(state_.active_tab());
      cur_focus_key = 1000 + gi_k * 256 + state_.right_cursor(state_.active_tab());
    }
  }
  if (cur_focus_key != marquee_focus_key_) {
    marquee_focus_key_ = cur_focus_key;
    marquee_focus_since_ = now_sec;
  }
  int hovered_key_frame = -1;

  const ImVec2 mp = input_enabled ? io.MousePos : ImVec2(-1e9f, -1e9f);
  const bool left_click = input_enabled && ImGui::IsMouseClicked(ImGuiMouseButton_Left);
  const bool right_click = input_enabled && ImGui::IsMouseClicked(ImGuiMouseButton_Right);
  const float mouse_wheel = input_enabled ? io.MouseWheel : 0.0f;

  // 60-frame sinusoidal pulse matching DOA4's ui_TriangleWaveValue(..., 60).
  const float pulse = 0.80f + 0.20f * static_cast<float>(
                                          std::sin((double(frame_counter_ % 60u) / 60.0) * kTwoPi));
  const float arrow_blink =
      0.35f + 0.65f * (0.5f + 0.5f * static_cast<float>(std::sin(now_sec * 6.0)));

  // Subtle dark scrim across the full display over DOA4's live 3D Settings backdrop.
  dl->AddRectFilled(ImVec2(0.0f, 0.0f), io.DisplaySize, Col(8, 12, 20, 0.44f));

  const auto& cfg = state_.config();
  const PromptGlyphs glyphs = GlyphsForStyle(prompts::Running());

  // ==============================================================================================
  // HEADER BAR (Shared across Carousel & Classic 2-Pane Editor)
  // ==============================================================================================
  c.DrawFrostedPanel(kHeaderX, kHeaderY, kHeaderW, kHeaderH, 0.88f);
  c.DrawPlate(kHeaderX + 14.0f, kHeaderY + 10.0f, 198.0f, 44.0f, "JUKEBOX", 24.0f, false);

  std::string preset_text;
  if (state_.view() == View::kEditor && state_.IsEditingCustomPlaylist()) {
    preset_text = std::string("EDITING: ") + PresetLabel(cfg.preset);
  } else {
    preset_text = std::string("PRESET: ") + PresetLabel(cfg.preset);
  }
  const bool non_retail = (cfg.preset != Preset::kRetailDefault);
  const float badge_w = std::clamp(c.MeasureText(13.0f, preset_text) + 26.0f, 136.0f, 246.0f);
  const float bx = kHeaderX + 228.0f;
  const float by = kHeaderY + 17.0f;
  dl->AddRectFilled(c.Pt(bx, by), c.Pt(bx + badge_w, by + 30.0f),
                    non_retail ? Col(48, 86, 132, 0.82f) : Col(32, 42, 58, 0.82f), 3.0f * c.s);
  dl->AddRect(c.Pt(bx, by), c.Pt(bx + badge_w, by + 30.0f),
              non_retail ? Col(190, 218, 250, 0.85f) : Col(140, 156, 178, 0.65f), 3.0f * c.s, 0,
              std::max(1.0f, c.s));
  c.DrawTextShadow(bx + 13.0f, by + 7.5f, 13.0f,
                   non_retail ? Col(246, 250, 255, 0.98f) : Col(210, 220, 236, 0.92f),
                   preset_text);

  // Now Playing readout, live M:SS / M:SS timer, progress bar, and animated equalizer bars.
  const float np_x = kHeaderX + 492.0f;
  const float np_right = kHeaderX + kHeaderW - 62.0f;
  const float np_max_w = np_right - np_x;
  c.DrawTextShadow(np_x, kHeaderY + 8.0f, 11.5f,
                   now_playing_is_preview_ ? Col(255, 222, 138, 0.95f) : Col(168, 186, 210, 0.90f),
                   now_playing_is_preview_ ? "NOW PLAYING  [PREVIEW]" : "NOW PLAYING");
  if (have_now_playing_) {
    const std::string time_str = FormatNowPlayingTiming(now_playing_pos_sec_, now_playing_dur_sec_);
    const float tw = c.MeasureText(12.0f, time_str);
    c.DrawTextShadow(np_right - tw, kHeaderY + 7.5f, 12.0f, Col(214, 232, 255, 0.96f), time_str);
  }
  const std::string np_line = have_now_playing_
                                  ? ("[" + std::string(jukebox::GameDisplayName(now_playing_game_)) +
                                     "] " + now_playing_title_)
                                  : "Retail DOA4 BGM";
  c.DrawTextShadow(np_x, kHeaderY + 25.0f, 16.5f, Col(244, 248, 255, 0.98f),
                   c.FitText(16.5f, np_line, np_max_w));
  if (have_now_playing_) {
    const float bar_y = kHeaderY + 49.0f;
    const float bar_h = 4.5f;
    dl->AddRectFilled(c.Pt(np_x, bar_y), c.Pt(np_right, bar_y + bar_h), Col(10, 14, 22, 0.80f),
                      2.0f * c.s);
    if (now_playing_dur_sec_ > 0.5) {
      const float frac =
          static_cast<float>(std::clamp(now_playing_pos_sec_ / now_playing_dur_sec_, 0.0, 1.0));
      const float fill_w = np_max_w * frac;
      if (fill_w > 1.0f) {
        dl->AddRectFilledMultiColor(c.Pt(np_x, bar_y), c.Pt(np_x + fill_w, bar_y + bar_h),
                                    Col(104, 132, 252, 0.95f), Col(198, 224, 255, 0.98f),
                                    Col(198, 224, 255, 0.98f), Col(104, 132, 252, 0.95f));
      }
    }
    dl->AddRect(c.Pt(np_x, bar_y), c.Pt(np_right, bar_y + bar_h), Col(140, 162, 194, 0.45f),
                2.0f * c.s, 0, 1.0f);
  }
  c.DrawEqBars(kHeaderX + kHeaderW - 48.0f, kHeaderY + 20.0f, 32.0f, 24.0f, have_now_playing_,
               now_sec, false);

  // ==============================================================================================
  // VIEW 1: TEKKEN 8-INSPIRED HORIZONTAL GAME & PLAYLIST CAROUSEL
  // ==============================================================================================
  if (state_.view() == View::kCarousel) {
    constexpr int kCardCount = static_cast<int>(CarouselCard::kCount);
    const float target_pos = static_cast<float>(state_.carousel_index());
    if (!carousel_pos_init_) {
      carousel_visual_pos_ = target_pos;
      carousel_pos_init_ = true;
    } else {
      float diff = target_pos - carousel_visual_pos_;
      while (diff > kCardCount * 0.5f) diff -= kCardCount;
      while (diff < -kCardCount * 0.5f) diff += kCardCount;
      carousel_visual_pos_ += diff * 0.24f;
      if (std::fabs(diff) < 0.005f) carousel_visual_pos_ = target_pos;
      while (carousel_visual_pos_ < 0.0f) carousel_visual_pos_ += kCardCount;
      while (carousel_visual_pos_ >= kCardCount) carousel_visual_pos_ -= kCardCount;
    }

    // Mouse wheel scrolls carousel smoothly when popup is closed.
    if (!state_.popup_open() && std::fabs(mouse_wheel) > 0.01f &&
        c.Hovered(kHeaderX, kLeftY, kHeaderW, kLeftH, mp)) {
      ApplyStepResult(state_.HandleAction(mouse_wheel > 0.0f ? Action::kLeft : Action::kRight));
    }

    // Soft translucent horizontal stage band framing the album cover carousel.
    c.DrawFrostedPanel(kHeaderX, kLeftY, kHeaderW, kLeftH, 0.72f);

    // Subtle quick-access button to Classic Mode Rules & Screen Slots in top-right of stage.
    const char* rules_lbl = "Mode Rules & Screens";
    const float rules_w = c.MeasureText(13.0f, rules_lbl) + 32.0f;
    const float rules_x = kHeaderX + kHeaderW - rules_w - 20.0f;
    const float rules_y = kLeftY + 16.0f;
    const bool rules_hov = !state_.popup_open() && c.Hovered(rules_x, rules_y, rules_w, 30.0f, mp);
    dl->AddRectFilled(c.Pt(rules_x, rules_y), c.Pt(rules_x + rules_w, rules_y + 30.0f),
                      rules_hov ? Col(64, 92, 134, 0.90f) : Col(30, 42, 62, 0.84f), 3.0f * c.s);
    dl->AddRect(c.Pt(rules_x, rules_y), c.Pt(rules_x + rules_w, rules_y + 30.0f),
                rules_hov ? Col(214, 232, 255, 0.85f) : Col(140, 162, 194, 0.50f), 3.0f * c.s, 0,
                1.0f);
    c.DrawTextShadow(rules_x + 16.0f, rules_y + 8.0f, 13.0f, Col(236, 244, 255, 0.96f), rules_lbl);
    if (left_click && rules_hov) {
      ApplyStepResult(state_.HandleAction(Action::kSwitchPane));
    }

    // Draw cards back-to-front by distance from center so the focused center card overlaps cleanly.
    struct DrawCard {
      int idx;
      float rel;
      float abs_rel;
    };
    std::array<DrawCard, kCardCount> order{};
    for (int i = 0; i < kCardCount; ++i) {
      float rel = static_cast<float>(i) - carousel_visual_pos_;
      while (rel > kCardCount * 0.5f) rel -= kCardCount;
      while (rel < -kCardCount * 0.5f) rel += kCardCount;
      order[static_cast<size_t>(i)] = {i, rel, std::fabs(rel)};
    }
    std::sort(order.begin(), order.end(),
              [](const DrawCard& a, const DrawCard& b) { return a.abs_rel > b.abs_rel; });

    const float cx_mid = kVirtW * 0.5f;
    const float cy_mid = kLeftY + 236.0f;

    dl->PushClipRect(c.Pt(kHeaderX + 8.0f, kLeftY + 8.0f),
                     c.Pt(kHeaderX + kHeaderW - 8.0f, kLeftY + kLeftH - 8.0f), true);

    int clicked_card = -1;
    for (const DrawCard& dc : order) {
      if (dc.abs_rel > 2.65f) continue;
      const float t = std::min(dc.abs_rel, 2.5f);
      const float sz = (t <= 1.0f) ? (248.0f - 50.0f * t) : (198.0f - 30.0f * (t - 1.0f));
      const float step_x = (t <= 1.0f) ? (246.0f * dc.rel)
                                       : ((dc.rel > 0.0f ? 1.0f : -1.0f) *
                                          (246.0f + 200.0f * (t - 1.0f)));
      const float card_x = cx_mid + step_x - sz * 0.5f;
      const float card_y = cy_mid - sz * 0.5f;
      float alpha = (t <= 1.0f) ? (1.0f - 0.24f * t) : std::max(0.0f, 0.76f - 0.42f * (t - 1.0f));
      if (state_.popup_open() && dc.idx != state_.carousel_index()) {
        alpha *= 0.45f;
      }

      const CarouselCard card = static_cast<CarouselCard>(dc.idx);
      const bool focused = (dc.idx == state_.carousel_index());
      const bool active = state_.IsCardActive(card);
      DrawCarouselCardArt(c, state_, art_textures, card, card_x, card_y, sz, alpha, focused,
                          active, pulse);

      if (!state_.popup_open() && left_click && c.Hovered(card_x, card_y, sz, sz, mp)) {
        clicked_card = dc.idx;
      }
    }
    dl->PopClipRect();

    if (clicked_card >= 0) {
      ApplyStepResult(state_.ClickCarouselCard(clicked_card));
    }

    // Centered label, < > arrows, mode/status subtitle, and dot pagination beneath the hero card.
    const CarouselCard cur_card = state_.focused_card();
    const char* title_str = CarouselCardTitle(cur_card);
    if (cur_card == CarouselCard::kPlaylist1 || cur_card == CarouselCard::kPlaylist2 ||
        cur_card == CarouselCard::kPlaylist3) {
      const int pi = static_cast<int>(cur_card) - static_cast<int>(CarouselCard::kPlaylist1);
      if (!cfg.custom_playlists[static_cast<size_t>(pi)].name.empty()) {
        title_str = cfg.custom_playlists[static_cast<size_t>(pi)].name.c_str();
      }
    }
    const float title_y = kLeftY + 382.0f;
    const float title_w = c.MeasureText(21.0f, title_str, true);
    c.DrawTextShadow(cx_mid - title_w * 0.5f, title_y, 21.0f, Col(248, 250, 255, 0.98f), title_str,
                     true);

    // Flanking clickable < and > chevrons matching Tekken 8.
    const float chev_dx = std::max(142.0f, title_w * 0.5f + 36.0f);
    const float chev_y = title_y + 13.0f;
    const bool l_hov = !state_.popup_open() && c.Hovered(cx_mid - chev_dx - 18.0f, title_y - 4.0f, 36.0f, 34.0f, mp);
    const bool r_hov = !state_.popup_open() && c.Hovered(cx_mid + chev_dx - 18.0f, title_y - 4.0f, 36.0f, 34.0f, mp);
    c.DrawChevron(cx_mid - chev_dx, chev_y, 8.5f, false, Col(232, 240, 255, 0.96f),
                  l_hov ? 1.0f : arrow_blink);
    c.DrawChevron(cx_mid + chev_dx, chev_y, 8.5f, true, Col(232, 240, 255, 0.96f),
                  r_hov ? 1.0f : arrow_blink);
    if (left_click && l_hov) ApplyStepResult(state_.HandleAction(Action::kLeft));
    if (left_click && r_hov) ApplyStepResult(state_.HandleAction(Action::kRight));

    // Subtitle underneath title: active mode (Shuffle / Preset / Retail Default) or track count.
    std::string sub_str;
    ImU32 sub_col = Col(184, 200, 224, 0.92f);
    if (state_.IsCardActive(cur_card)) {
      if (cfg.preset == Preset::kRetailDefault && cur_card == CarouselCard::kDoa4) {
        sub_str = "Retail Default";
      } else {
        sub_str = (cfg.play_order == PlayOrder::kShuffle) ? "Shuffle" : "Preset (In Order)";
      }
      sub_col = Col(158, 222, 184, 0.98f);
    } else if (cur_card == CarouselCard::kDoa4) {
      sub_str = std::to_string(state_.ImportedCount(Game::kDoa4)) + " Tracks";
    } else if (cur_card == CarouselCard::kDoa2u || cur_card == CarouselCard::kDoa3 ||
               cur_card == CarouselCard::kDoaX2) {
      const Game g = (cur_card == CarouselCard::kDoa2u) ? Game::kDoa2u
                     : (cur_card == CarouselCard::kDoa3) ? Game::kDoa3
                                                         : Game::kDoaX2;
      const size_t imp = state_.ImportedCount(g);
      sub_str = (imp == 0) ? "Not Imported - Import via Esc -> Extras"
                           : (std::to_string(imp) + " Tracks");
    } else if (cur_card == CarouselCard::kAllGames) {
      const size_t total = state_.ImportedCount(Game::kDoa4) + state_.ImportedCount(Game::kDoa2u) +
                           state_.ImportedCount(Game::kDoa3) + state_.ImportedCount(Game::kDoaX2);
      sub_str = std::to_string(total) + " Tracks Across Imported Games";
    } else {
      const int pi = static_cast<int>(cur_card) - static_cast<int>(CarouselCard::kPlaylist1);
      const size_t cnt = state_.CustomPlaylistTrackCount(pi);
      sub_str = (cnt == 0) ? "Empty Playlist - Confirm to Edit"
                           : (std::to_string(cnt) + (cnt == 1 ? " Track" : " Tracks"));
    }
    const float sub_w = c.MeasureText(15.0f, sub_str);
    c.DrawTextShadow(cx_mid - sub_w * 0.5f, title_y + 32.0f, 15.0f, sub_col, sub_str);

    // Clean 8-dot pagination strip at bottom of carousel stage.
    const float dots_y = kLeftY + kLeftH - 36.0f;
    const float dot_gap = 18.0f;
    const float dots_x0 = cx_mid - (dot_gap * (kCardCount - 1)) * 0.5f;
    for (int i = 0; i < kCardCount; ++i) {
      const CarouselCard dc = static_cast<CarouselCard>(i);
      const bool is_cur = (i == state_.carousel_index());
      const bool is_act = state_.IsCardActive(dc);
      const float r = (is_cur ? 4.8f : 3.2f) * c.s;
      const ImU32 dcol = is_act ? Col(64, 210, 108, 0.96f)
                         : is_cur ? Col(244, 248, 255, 0.98f)
                                  : Col(140, 156, 182, 0.52f);
      dl->AddCircleFilled(c.Pt(dots_x0 + i * dot_gap, dots_y), r, dcol, 14);
    }

    // ---- Tekken 8-Style Per-Card Mode Selection Popup ----
    if (state_.popup_open()) {
      const auto opts = state_.PopupOptionsFor(cur_card);
      const float pop_w = 330.0f;
      const float opt_h = 38.0f;
      const float opt_gap = 6.0f;
      const float pop_h = 56.0f + static_cast<float>(opts.size()) * (opt_h + opt_gap) + 12.0f;
      const float pop_x = cx_mid - pop_w * 0.5f;
      const float pop_y = cy_mid - pop_h * 0.5f + 22.0f;

      // Subtle dimmer behind modal popup.
      dl->AddRectFilled(c.Pt(kHeaderX, kLeftY), c.Pt(kHeaderX + kHeaderW, kLeftY + kLeftH),
                        Col(6, 10, 16, 0.52f));
      c.DrawFrostedPanel(pop_x, pop_y, pop_w, pop_h, 0.95f);

      const float ptw = c.MeasureText(14.5f, title_str, true);
      c.DrawTextShadow(pop_x + (pop_w - ptw) * 0.5f, pop_y + 14.0f, 14.5f,
                       Col(214, 230, 255, 0.98f), title_str, true);
      dl->AddLine(c.Pt(pop_x + 16.0f, pop_y + 40.0f), c.Pt(pop_x + pop_w - 16.0f, pop_y + 40.0f),
                  Col(170, 192, 224, 0.36f), 1.0f);

      float oy = pop_y + 48.0f;
      for (int i = 0; i < static_cast<int>(opts.size()); ++i) {
        const PopupOption opt = opts[static_cast<size_t>(i)];
        const bool sel = (state_.popup_cursor() == i);
        const float ox = pop_x + 16.0f;
        const float ow = pop_w - 32.0f;
        const bool hov = c.Hovered(ox, oy, ow, opt_h, mp);

        if (sel) {
          c.DrawMetallicBlankBar(ox, oy, ow, opt_h, pulse, opt == PopupOption::kClearPlaylist);
        } else if (hov) {
          dl->AddRectFilled(c.Pt(ox, oy), c.Pt(ox + ow, oy + opt_h), Col(255, 255, 255, 0.12f));
        } else {
          dl->AddRectFilled(c.Pt(ox, oy), c.Pt(ox + ow, oy + opt_h), Col(10, 16, 26, 0.45f));
        }

        const char* olbl = PopupOptionLabel(opt);
        const float olw = c.MeasureText(15.0f, olbl);
        const float otx = ox + (ow - olw) * 0.5f;
        if (sel) {
          dl->AddText(c.font, c.FontPx(15.0f), c.Pt(otx, oy + 11.0f), Col(18, 22, 32, 0.98f),
                      olbl);
        } else {
          c.DrawTextShadow(otx, oy + 11.0f, 15.0f,
                           opt == PopupOption::kClearPlaylist ? Col(240, 186, 186, 0.95f)
                                                              : Col(234, 242, 252, 0.95f),
                           olbl);
        }

        if (left_click && hov) {
          ApplyStepResult(state_.ClickPopupOption(i));
          if (close_posted_) {
            ImGui::End();
            return;
          }
        }
        oy += opt_h + opt_gap;
      }

      if (left_click && !c.Hovered(pop_x, pop_y, pop_w, pop_h, mp)) {
        ApplyStepResult(state_.HandleAction(Action::kCancel));
      }
    }

  } else {
    // ============================================================================================
    // VIEW 2: CLASSIC 2-PANE DOA4 JUKEBOX EDITOR (Restored from 47d218b3 + Char Select + Gamepad Bulk)
    // ============================================================================================

    // ---- Left Pane: Mode Rules & Settings ----
    c.DrawFrostedPanel(kLeftX, kLeftY, kLeftW, kLeftH, 0.86f);
    c.DrawTextShadow(kLeftX + 18.0f, kLeftY + 13.0f, 13.5f, Col(198, 214, 236, 0.95f),
                     "PLAYLIST & MODE RULES");
    dl->AddLine(c.Pt(kLeftX + 16.0f, kLeftY + 34.0f),
                c.Pt(kLeftX + kLeftW - 16.0f, kLeftY + 34.0f), Col(170, 190, 216, 0.35f),
                std::max(1.0f, c.s));

    const auto left_value = [&](LeftRow r) -> std::string {
      switch (r) {
        case LeftRow::kPreset: return PresetLabel(cfg.preset);
        case LeftRow::kPlayOrder: return PlayOrderLabel(cfg.play_order);
        case LeftRow::kFightBgm: return VersusModeLabel(cfg.versus_mode);
        case LeftRow::kKeepCrashClub: return cfg.keep_crash_club ? "ON" : "OFF";
        case LeftRow::kKeepHaloStage: return cfg.keep_halo_stage ? "ON" : "OFF";
        case LeftRow::kStoryBgm: return StoryModeLabel(cfg.story_time_attack_mode);
        case LeftRow::kMainMenu:
          return (cfg.menu_slot.mode == SlotMode::kPinned)
                     ? FormatSlotSummary(state_, cfg.menu_slot)
                     : SlotModeLabel(cfg.menu_slot.mode);
        case LeftRow::kCharSelect:
          return (cfg.char_select_slot.mode == SlotMode::kPinned)
                     ? FormatSlotSummary(state_, cfg.char_select_slot)
                     : InheritSlotModeLabel(cfg.char_select_slot.mode);
        case LeftRow::kOnlineMenu:
          return (cfg.online_slot.mode == SlotMode::kPinned)
                     ? FormatSlotSummary(state_, cfg.online_slot)
                     : InheritSlotModeLabel(cfg.online_slot.mode);
        case LeftRow::kSparring:
          return (cfg.sparring_slot.mode == SlotMode::kPinned)
                     ? FormatSlotSummary(state_, cfg.sparring_slot)
                     : SlotModeLabel(cfg.sparring_slot.mode);
        case LeftRow::kReset:
          return state_.reset_armed() ? "Press A again to reset" : "Reset All Settings";
        case LeftRow::kCount: return {};
      }
      return {};
    };

    for (const LeftRowLayout& rl : kLeftRows) {
      if (rl.section_before) {
        c.DrawTextShadow(kLeftX + 18.0f, rl.y - 18.0f, 10.5f, Col(148, 172, 204, 0.88f),
                         rl.section_before);
        dl->AddLine(c.Pt(kLeftX + 18.0f, rl.y - 4.0f), c.Pt(kLeftX + kLeftW - 18.0f, rl.y - 4.0f),
                    Col(130, 152, 182, 0.28f), 1.0f);
      }

      const int ri = static_cast<int>(rl.row);
      const float rx = kLeftX + 12.0f;
      const float rw = kLeftW - 24.0f;
      const bool focused = (state_.pane() == Pane::kLeft && state_.left_row() == ri);
      const bool passive_selected = (state_.pane() == Pane::kRight && state_.left_row() == ri);
      const bool hovered = c.Hovered(rx, rl.y, rw, rl.h, mp);
      const int row_key = 100 + ri;
      if (hovered) hovered_key_frame = row_key;
      const double marquee_elapsed =
          focused ? (now_sec - marquee_focus_since_)
                  : ((hovered && marquee_hover_key_ == row_key) ? (now_sec - marquee_hover_since_)
                                                                : 0.0);
      const bool is_reset_armed = (rl.row == LeftRow::kReset && state_.reset_armed());
      const bool is_cycling = (rl.row != LeftRow::kReset);

      if (focused) {
        c.DrawMetallicBlankBar(rx, rl.y, rw, rl.h, pulse, is_reset_armed);
      } else if (passive_selected) {
        dl->AddRectFilled(c.Pt(rx, rl.y), c.Pt(rx + rw, rl.y + rl.h), Col(92, 118, 152, 0.30f));
        dl->AddRect(c.Pt(rx, rl.y), c.Pt(rx + rw, rl.y + rl.h), Col(190, 210, 236, 0.55f), 0.0f, 0,
                    std::max(1.0f, c.s));
      } else if (hovered) {
        dl->AddRectFilled(c.Pt(rx, rl.y), c.Pt(rx + rw, rl.y + rl.h), Col(255, 255, 255, 0.08f));
      } else {
        dl->AddRectFilled(c.Pt(rx, rl.y), c.Pt(rx + rw, rl.y + rl.h), Col(10, 15, 24, 0.35f));
      }

      const ImU32 label_col = focused ? Col(18, 22, 30, 0.98f) : Col(232, 238, 248, 0.95f);
      const ImU32 val_col =
          focused ? Col(22, 34, 52, 0.98f)
                  : (is_reset_armed ? Col(255, 214, 128, 0.98f) : Col(196, 216, 242, 0.96f));

      if (rl.row == LeftRow::kReset) {
        const std::string txt = state_.reset_armed() ? "Press A again to reset" : rl.label;
        const float tw = c.MeasureText(14.5f, txt);
        const float tx = rx + (rw - tw) * 0.5f;
        if (focused) {
          dl->AddText(c.font, c.FontPx(14.5f), c.Pt(tx, rl.y + 9.0f), label_col, txt.c_str());
        } else {
          c.DrawTextShadow(tx, rl.y + 9.0f, 14.5f,
                           is_reset_armed ? Col(255, 216, 132, 0.98f) : Col(224, 198, 198, 0.95f),
                           txt);
        }
      } else {
        const float val_zone_w = 194.0f;
        const float val_zone_x = rx + rw - val_zone_w - 8.0f;
        const float label_max_w = std::max(0.0f, (val_zone_x - (rx + 12.0f)) - 6.0f);
        const float text_y = rl.y + (rl.h - 14.0f) * 0.5f;
        c.DrawTextMarquee(rx + 12.0f, text_y, label_max_w, rl.h, 14.0f, label_col, rl.label,
                          focused || hovered, marquee_elapsed, /*shadow=*/!focused);

        const std::string val = left_value(rl.row);
        const float val_fit_w = val_zone_w - 36.0f;
        const float full_val_w = c.MeasureText(13.5f, val);
        const float val_y = rl.y + (rl.h - 14.0f) * 0.5f;
        if (full_val_w <= val_fit_w) {
          const float vx_txt = val_zone_x + (val_zone_w - full_val_w) * 0.5f;
          if (focused) {
            dl->AddText(c.font, c.FontPx(13.5f), c.Pt(vx_txt, val_y), val_col, val.c_str());
          } else {
            c.DrawTextShadow(vx_txt, val_y, 13.5f, val_col, val);
          }
        } else {
          c.DrawTextMarquee(val_zone_x + 18.0f, val_y, val_fit_w, rl.h, 13.5f, val_col, val,
                            focused || hovered, marquee_elapsed, /*shadow=*/!focused);
        }

        if (is_cycling) {
          const ImU32 chev_col = focused ? Col(28, 38, 54, 0.95f) : Col(190, 210, 236, 0.72f);
          const float chev_a = focused ? arrow_blink : (hovered ? 0.95f : 0.48f);
          c.DrawChevron(val_zone_x + 10.0f, rl.y + rl.h * 0.5f, 5.2f, false, chev_col, chev_a);
          c.DrawChevron(val_zone_x + val_zone_w - 10.0f, rl.y + rl.h * 0.5f, 5.2f, true, chev_col,
                        chev_a);
        }
      }

      if (left_click && hovered) {
        int dir = 0;
        if (is_cycling) {
          const float val_zone_w = 194.0f;
          const float val_zone_x = rx + rw - val_zone_w - 8.0f;
          if (mp.x >= c.Px(val_zone_x) && mp.x <= c.Px(val_zone_x + 28.0f)) dir = -1;
          else if (mp.x >= c.Px(val_zone_x + val_zone_w - 28.0f) &&
                   mp.x <= c.Px(val_zone_x + val_zone_w)) {
            dir = 1;
          }
        }
        ApplyStepResult(state_.ClickLeftRow(ri, dir));
        if (close_posted_) {
          ImGui::End();
          return;
        }
      }
    }

    // ---- Right Pane: Series Tabs, Controller-Focusable Bulk Bar & Song Pool ----
    c.DrawFrostedPanel(kRightX, kRightY, kRightW, kRightH, 0.86f);

    const float tabs_y = kRightY + 12.0f;
    const float tabs_h = 36.0f;
    const float tab_area_x = kRightX + 52.0f;
    const float tab_area_w = kRightW - 104.0f;
    const float tab_gap = 8.0f;
    const float tab_w = (tab_area_w - tab_gap * 3.0f) / 4.0f;

    dl->AddRectFilled(c.Pt(kRightX + 14.0f, tabs_y + 7.0f), c.Pt(kRightX + 44.0f, tabs_y + 29.0f),
                      Col(224, 232, 244, 0.88f), 3.0f * c.s);
    dl->AddText(c.font, c.FontPx(12.0f), c.Pt(kRightX + 20.0f, tabs_y + 11.0f),
                Col(20, 24, 32, 0.98f), glyphs.lb);
    if (left_click && c.Hovered(kRightX + 12.0f, tabs_y, 34.0f, tabs_h, mp)) {
      ApplyStepResult(state_.HandleAction(Action::kTabPrev));
    }
    dl->AddRectFilled(c.Pt(kRightX + kRightW - 44.0f, tabs_y + 7.0f),
                      c.Pt(kRightX + kRightW - 14.0f, tabs_y + 29.0f), Col(224, 232, 244, 0.88f),
                      3.0f * c.s);
    dl->AddText(c.font, c.FontPx(12.0f), c.Pt(kRightX + kRightW - 38.0f, tabs_y + 11.0f),
                Col(20, 24, 32, 0.98f), glyphs.rb);
    if (left_click && c.Hovered(kRightX + kRightW - 46.0f, tabs_y, 34.0f, tabs_h, mp)) {
      ApplyStepResult(state_.HandleAction(Action::kTabNext));
    }

    for (int i = 0; i < static_cast<int>(Game::kCount); ++i) {
      const Game g = static_cast<Game>(i);
      const float tx = tab_area_x + i * (tab_w + tab_gap);
      const bool active = (state_.active_tab() == g);
      const bool hovered = c.Hovered(tx, tabs_y, tab_w, tabs_h, mp);
      if (active) {
        c.DrawPlate(tx, tabs_y, tab_w, tabs_h, jukebox::GameDisplayName(g), 15.5f, false);
      } else {
        dl->AddRectFilled(c.Pt(tx, tabs_y), c.Pt(tx + tab_w, tabs_y + tabs_h),
                          hovered ? Col(56, 72, 96, 0.82f) : Col(24, 34, 48, 0.78f));
        dl->AddRect(c.Pt(tx, tabs_y), c.Pt(tx + tab_w, tabs_y + tabs_h),
                    Col(120, 140, 168, 0.48f), 0.0f, 0, std::max(1.0f, c.s));
        const char* nm = jukebox::GameDisplayName(g);
        const float tw = c.MeasureText(14.5f, nm);
        c.DrawTextShadow(tx + (tab_w - tw) * 0.5f, tabs_y + 9.0f, 14.5f,
                         Col(200, 214, 232, 0.88f), nm);
      }
      if (left_click && hovered) {
        if (state_.active_tab() != g) {
          state_.SelectTab(g);
          jukebox::QueueMenuSfx(jukebox::MenuSfx::kMove);
        }
      }
    }

    float content_y = tabs_y + tabs_h + 10.0f;

    if (state_.picker_target() != PickerTarget::kNone) {
      const std::string banner = std::string("Select a track for ") +
                                 PickerTargetLabel(state_.picker_target()) +
                                 "  (A: Assign, X: Preview, B: Cancel)";
      dl->AddRectFilled(c.Pt(kRightX + 14.0f, content_y),
                        c.Pt(kRightX + kRightW - 14.0f, content_y + 30.0f),
                        Col(62, 108, 164, 0.88f));
      dl->AddRect(c.Pt(kRightX + 14.0f, content_y),
                  c.Pt(kRightX + kRightW - 14.0f, content_y + 30.0f), Col(214, 234, 255, 0.90f),
                  0.0f, 0, std::max(1.0f, c.s));
      c.DrawTextShadow(kRightX + 26.0f, content_y + 6.5f, 13.5f, Col(250, 252, 255, 0.98f), banner);
      content_y += 38.0f;
    }

    // Sub-header bar: Include <Game> in Pool + active count + controller-focusable All / Battle Defaults / None.
    const Game cur_game = state_.active_tab();
    const char* game_name = jukebox::GameDisplayName(cur_game);
    const bool game_on = state_.IsGameIncludedInPool(cur_game);
    const size_t imported = state_.ImportedCount(cur_game);
    const size_t active_cnt = state_.ActiveCount(cur_game);
    const bool tb_focused = (state_.pane() == Pane::kRight && state_.right_toolbar_focused() &&
                             state_.picker_target() == PickerTarget::kNone);

    const float sub_h = 34.0f;
    dl->AddRectFilled(c.Pt(kRightX + 14.0f, content_y),
                      c.Pt(kRightX + kRightW - 14.0f, content_y + sub_h), Col(12, 18, 28, 0.72f));
    dl->AddRect(c.Pt(kRightX + 14.0f, content_y),
                c.Pt(kRightX + kRightW - 14.0f, content_y + sub_h),
                tb_focused ? Col(198, 222, 252, 0.72f) : Col(140, 162, 190, 0.35f), 0.0f, 0, 1.0f);

    const std::string inc_label =
        "Include " + std::string(game_name) + " in Pool: " + (game_on ? "ON" : "OFF");
    const float inc_w = c.MeasureText(13.0f, inc_label) + 20.0f;
    const bool inc_hov = c.Hovered(kRightX + 20.0f, content_y + 4.0f, inc_w, 26.0f, mp);
    const bool inc_sel =
        tb_focused && state_.right_toolbar_item() == RightToolbarItem::kIncludeGame;
    if (inc_sel) {
      c.DrawMetallicBlankBar(kRightX + 20.0f, content_y + 4.0f, inc_w, 26.0f, pulse, false);
      dl->AddText(c.font, c.FontPx(13.0f), c.Pt(kRightX + 30.0f, content_y + 9.0f),
                  Col(18, 24, 34, 0.98f), inc_label.c_str());
    } else {
      dl->AddRectFilled(c.Pt(kRightX + 20.0f, content_y + 4.0f),
                        c.Pt(kRightX + 20.0f + inc_w, content_y + 30.0f),
                        game_on ? (inc_hov ? Col(64, 118, 86, 0.92f) : Col(44, 92, 66, 0.85f))
                                : (inc_hov ? Col(82, 56, 60, 0.92f) : Col(58, 42, 46, 0.82f)),
                        3.0f * c.s);
      dl->AddRect(c.Pt(kRightX + 20.0f, content_y + 4.0f),
                  c.Pt(kRightX + 20.0f + inc_w, content_y + 30.0f),
                  game_on ? Col(152, 224, 178, 0.78f) : Col(198, 138, 144, 0.60f), 3.0f * c.s, 0,
                  1.0f);
      c.DrawTextShadow(kRightX + 30.0f, content_y + 9.0f, 13.0f, Col(244, 248, 255, 0.98f),
                       inc_label);
    }
    if (left_click && inc_hov) {
      ApplyStepResult(state_.ClickRightToolbar(RightToolbarItem::kIncludeGame));
    }

    const std::string cnt_str =
        "(" + std::to_string(active_cnt) + " / " + std::to_string(imported) + " active)";
    c.DrawTextShadow(kRightX + 28.0f + inc_w, content_y + 9.5f, 12.5f, Col(184, 200, 222, 0.92f),
                     cnt_str);

    // Quick batch buttons: All | Battle Defaults | None (fully navigable on controller + mouse!).
    struct BatchBtn {
      RightToolbarItem tb_item;
      const char* label;
      float w;
    };
    constexpr std::array<BatchBtn, 3> kBatches = {{
        {RightToolbarItem::kAll, "All", 46.0f},
        {RightToolbarItem::kBattleDefaults, "Battle Defaults", 112.0f},
        {RightToolbarItem::kNone, "None", 54.0f},
    }};
    float bx_r = kRightX + kRightW - 22.0f;
    for (int i = 2; i >= 0; --i) {
      const auto& bb = kBatches[size_t(i)];
      bx_r -= bb.w;
      const bool hov = c.Hovered(bx_r, content_y + 5.0f, bb.w, 24.0f, mp);
      const bool enabled = imported > 0;
      const bool sel = tb_focused && state_.right_toolbar_item() == bb.tb_item;
      const float lw = c.MeasureText(12.0f, bb.label);
      if (sel && enabled) {
        c.DrawMetallicBlankBar(bx_r, content_y + 4.0f, bb.w, 26.0f, pulse, false);
        dl->AddText(c.font, c.FontPx(12.0f), c.Pt(bx_r + (bb.w - lw) * 0.5f, content_y + 9.5f),
                    Col(18, 24, 34, 0.98f), bb.label);
      } else {
        dl->AddRectFilled(c.Pt(bx_r, content_y + 5.0f), c.Pt(bx_r + bb.w, content_y + 29.0f),
                          enabled ? (hov ? Col(82, 108, 142, 0.92f) : Col(38, 52, 72, 0.88f))
                                  : Col(28, 34, 44, 0.45f),
                          3.0f * c.s);
        dl->AddRect(c.Pt(bx_r, content_y + 5.0f), c.Pt(bx_r + bb.w, content_y + 29.0f),
                    enabled ? Col(176, 198, 224, 0.58f) : Col(96, 108, 126, 0.30f), 3.0f * c.s, 0,
                    1.0f);
        dl->AddText(c.font, c.FontPx(12.0f), c.Pt(bx_r + (bb.w - lw) * 0.5f, content_y + 9.5f),
                    enabled ? Col(238, 244, 255, 0.95f) : Col(140, 150, 166, 0.55f), bb.label);
      }
      if (enabled && left_click && hov) {
        ApplyStepResult(state_.ClickRightToolbar(bb.tb_item));
      }
      bx_r -= 6.0f;
    }

    content_y += sub_h + 8.0f;

    // Scrollable Track List.
    const float list_x = kRightX + 14.0f;
    const float list_w = kRightW - 28.0f;
    const float list_h = (kRightY + kRightH - 12.0f) - content_y;
    const auto tracks = state_.TracksFor(cur_game);

    if (imported == 0) {
      dl->AddRectFilled(c.Pt(list_x, content_y), c.Pt(list_x + list_w, content_y + list_h),
                        Col(10, 14, 22, 0.40f));
      const std::string line1 = "No " + std::string(game_name) + " tracks imported yet.";
      const std::string line2 = "Import from Esc -> Extras.";
      const float w1 = c.MeasureText(18.0f, line1);
      const float w2 = c.MeasureText(14.5f, line2);
      c.DrawTextShadow(list_x + (list_w - w1) * 0.5f, content_y + list_h * 0.42f, 18.0f,
                       Col(228, 236, 248, 0.92f), line1);
      c.DrawTextShadow(list_x + (list_w - w2) * 0.5f, content_y + list_h * 0.42f + 28.0f, 14.5f,
                       Col(174, 192, 218, 0.85f), line2);
    } else {
      const size_t gi = static_cast<size_t>(cur_game);
      const int focus_idx = state_.right_cursor(cur_game);
      const float total_h = static_cast<float>(tracks.size()) * kTrackRowH;
      const float max_scroll = std::max(0.0f, total_h - list_h);

      if (last_focused_track_[gi] != focus_idx) {
        last_focused_track_[gi] = focus_idx;
        EnsureScrollVisible(focus_idx, list_h, kTrackRowH);
      }
      if (c.Hovered(list_x, content_y, list_w, list_h, mp) && std::fabs(mouse_wheel) > 0.01f) {
        scroll_target_y_[gi] -= mouse_wheel * kTrackRowH * 2.2f;
      }
      scroll_target_y_[gi] = std::clamp(scroll_target_y_[gi], 0.0f, max_scroll);
      scroll_y_[gi] += (scroll_target_y_[gi] - scroll_y_[gi]) * 0.28f;
      if (std::fabs(scroll_target_y_[gi] - scroll_y_[gi]) < 0.5f) {
        scroll_y_[gi] = scroll_target_y_[gi];
      }

      const float bar_w = (max_scroll > 0.5f) ? 8.0f : 0.0f;
      const float row_w = list_w - (bar_w > 0.0f ? (bar_w + 6.0f) : 0.0f);

      dl->PushClipRect(c.Pt(list_x, content_y), c.Pt(list_x + list_w, content_y + list_h), true);
      for (int i = 0; i < static_cast<int>(tracks.size()); ++i) {
        const float ry = content_y + i * kTrackRowH - scroll_y_[gi];
        if (ry + kTrackRowH < content_y - 2.0f || ry > content_y + list_h + 2.0f) continue;

        const TrackInfo& t = tracks[static_cast<size_t>(i)];
        const bool focused =
            (state_.pane() == Pane::kRight && !state_.right_toolbar_focused() && focus_idx == i);
        const float vis_y0 = std::max(ry, content_y);
        const float vis_y1 = std::min(ry + kTrackRowH, content_y + list_h);
        const bool hovered = (vis_y1 > vis_y0) && c.Hovered(list_x, vis_y0, row_w, vis_y1 - vis_y0, mp);
        const int track_key = 1000 + static_cast<int>(gi) * 256 + i;
        if (hovered) hovered_key_frame = track_key;
        const double track_elapsed =
            focused
                ? (now_sec - marquee_focus_since_)
                : ((hovered && marquee_hover_key_ == track_key) ? (now_sec - marquee_hover_since_)
                                                                : 0.0);
        const bool checked = t.available && jukebox::IsTrackEnabled(cfg, t);
        const bool is_playing = (have_now_playing_ && now_playing_id_ == t.id);

        if (focused) {
          c.DrawMetallicBlankBar(list_x, ry + 1.0f, row_w, kTrackRowH - 2.0f, pulse, false);
        } else if (hovered) {
          dl->AddRectFilled(c.Pt(list_x, ry + 1.0f), c.Pt(list_x + row_w, ry + kTrackRowH - 1.0f),
                            Col(255, 255, 255, 0.09f));
        } else if ((i & 1) == 0) {
          dl->AddRectFilled(c.Pt(list_x, ry + 1.0f), c.Pt(list_x + row_w, ry + kTrackRowH - 1.0f),
                            Col(255, 255, 255, 0.03f));
        }

        const float cbx = list_x + 12.0f;
        const float cby = ry + (kTrackRowH - 18.0f) * 0.5f;
        if (state_.picker_target() != PickerTarget::kNone) {
          const ImVec2 dot = c.Pt(cbx + 9.0f, ry + kTrackRowH * 0.5f);
          dl->AddCircle(dot, 6.0f * c.s,
                        focused ? Col(24, 34, 52, 0.90f) : Col(190, 212, 238, 0.72f), 16,
                        std::max(1.0f, 1.3f * c.s));
          if (focused) dl->AddCircleFilled(dot, 3.0f * c.s, Col(24, 34, 52, 0.92f), 12);
        } else {
          const float dim = ((game_on || state_.IsEditingCustomPlaylist()) && t.available) ? 1.0f : 0.48f;
          dl->AddRectFilled(c.Pt(cbx, cby), c.Pt(cbx + 18.0f, cby + 18.0f),
                            focused ? Col(26, 36, 54, 0.92f * dim) : Col(16, 22, 34, 0.88f * dim),
                            2.0f * c.s);
          dl->AddRect(c.Pt(cbx, cby), c.Pt(cbx + 18.0f, cby + 18.0f),
                      focused ? Col(24, 32, 46, 0.95f) : Col(190, 208, 232, 0.72f * dim), 2.0f * c.s,
                      0, std::max(1.0f, 1.2f * c.s));
          if (checked) {
            const ImU32 ck = focused ? Col(244, 248, 255, 0.98f) : Col(186, 228, 255, 0.98f);
            dl->AddLine(c.Pt(cbx + 3.5f, cby + 9.5f), c.Pt(cbx + 7.5f, cby + 14.0f), ck,
                        std::max(1.8f, 2.2f * c.s));
            dl->AddLine(c.Pt(cbx + 7.5f, cby + 14.0f), c.Pt(cbx + 14.5f, cby + 4.5f), ck,
                        std::max(1.8f, 2.2f * c.s));
          }
        }

        float right_cursor = list_x + row_w - (is_playing ? 38.0f : 12.0f);
        const double row_dur_sec =
            is_playing && now_playing_dur_sec_ > 0.5
                ? now_playing_dur_sec_
                : ((t.sample_rate > 0u && t.total_frames > 0u)
                       ? static_cast<double>(t.total_frames) / static_cast<double>(t.sample_rate)
                       : 0.0);
        const std::string dur_txt =
            FormatRowTiming(is_playing ? now_playing_pos_sec_ : 0.0, row_dur_sec, is_playing);
        float dur_x = 0.0f;
        if (!dur_txt.empty()) {
          const float dw = c.MeasureText(12.0f, dur_txt);
          dur_x = right_cursor - dw;
          right_cursor = dur_x - 10.0f;
        }

        const bool show_cat = !IsBattleCategory(t.category);
        float cat_w = 0.0f;
        float cat_x = 0.0f;
        if (show_cat) {
          cat_w = c.MeasureText(11.0f, t.category) + 14.0f;
          cat_x = right_cursor - cat_w;
          right_cursor = cat_x - 8.0f;
        }

        const float title_x = list_x + 42.0f;
        const float title_max_w = std::max(0.0f, right_cursor - title_x);
        const ImU32 title_col =
            focused ? (t.available ? Col(18, 22, 30, 0.98f) : Col(76, 82, 94, 0.85f))
                    : (t.available ? (checked || state_.picker_target() != PickerTarget::kNone
                                          ? Col(242, 246, 252, 0.96f)
                                          : Col(176, 188, 206, 0.84f))
                                   : Col(128, 138, 152, 0.55f));
        const ImU32 sub_col = focused ? Col(58, 70, 88, 0.90f) : Col(148, 166, 190, 0.80f);
        c.DrawTextMarquee(title_x, ry + 5.0f, title_max_w, 20.0f, 14.5f, title_col, t.title,
                          focused || hovered, track_elapsed, /*shadow=*/!focused);
        if (!t.subtitle.empty()) {
          dl->AddText(c.font, c.FontPx(11.0f), c.Pt(title_x, ry + 23.0f), sub_col,
                      c.FitText(11.0f, t.subtitle, title_max_w).c_str());
        }

        if (show_cat) {
          const float cat_y = ry + 11.0f;
          dl->AddRectFilled(c.Pt(cat_x, cat_y), c.Pt(cat_x + cat_w, cat_y + 20.0f),
                            focused ? Col(28, 42, 62, 0.22f) : Col(76, 98, 128, 0.52f), 3.0f * c.s);
          dl->AddRect(c.Pt(cat_x, cat_y), c.Pt(cat_x + cat_w, cat_y + 20.0f),
                      focused ? Col(28, 42, 62, 0.55f) : Col(168, 192, 224, 0.45f), 3.0f * c.s, 0,
                      1.0f);
          dl->AddText(c.font, c.FontPx(11.0f), c.Pt(cat_x + 7.0f, cat_y + 3.5f),
                      focused ? Col(22, 34, 52, 0.94f) : Col(218, 232, 248, 0.92f),
                      t.category.c_str());
        }

        if (!dur_txt.empty()) {
          const ImU32 dur_col =
              focused ? (is_playing ? Col(24, 48, 118, 0.98f) : Col(48, 62, 82, 0.90f))
                      : (is_playing ? Col(198, 226, 255, 0.98f) : Col(164, 182, 206, 0.85f));
          dl->AddText(c.font, c.FontPx(12.0f), c.Pt(dur_x, ry + 14.0f), dur_col, dur_txt.c_str());
        }

        if (is_playing) {
          c.DrawEqBars(list_x + row_w - 30.0f, ry + 11.0f, 20.0f, 18.0f, true, now_sec, focused);
        }

        if (hovered && (left_click || right_click)) {
          ApplyStepResult(state_.ClickRightTrack(i, /*right_click_preview=*/right_click));
          if (close_posted_) {
            dl->PopClipRect();
            ImGui::End();
            return;
          }
        }
      }
      dl->PopClipRect();

      if (max_scroll > 0.5f) {
        const float sb_x = list_x + list_w - bar_w;
        dl->AddRectFilled(c.Pt(sb_x, content_y), c.Pt(sb_x + bar_w, content_y + list_h),
                          Col(10, 14, 22, 0.52f), 3.0f * c.s);
        const float thumb_h = std::max(28.0f, list_h * (list_h / total_h));
        const float thumb_y = content_y + (list_h - thumb_h) * (scroll_y_[gi] / max_scroll);
        dl->AddRectFilled(c.Pt(sb_x + 1.0f, thumb_y), c.Pt(sb_x + bar_w - 1.0f, thumb_y + thumb_h),
                          Col(198, 214, 236, 0.78f), 3.0f * c.s);
      }
    }
  }

  // ==============================================================================================
  // FOOTER PROMPT BAR
  // ==============================================================================================
  c.DrawFrostedPanel(kFooterX, kFooterY, kFooterW, kFooterH, 0.88f);
  const float cy = kFooterY + kFooterH * 0.5f;
  float px = kFooterX + 20.0f;
  const bool white = glyphs.white_discs;
  auto draw_back_prompt = [&](const char* label) {
    const float start_x = px;
    const float w = DrawGlyphCap(c, px, cy, glyphs.b, true, glyphs.col_b, white, label);
    const float hit_w = std::max(0.0f, w - 12.0f);
    const bool hov = c.Hovered(start_x - 4.0f, kFooterY + 5.0f, hit_w + 8.0f, kFooterH - 10.0f, mp);
    if (hov) {
      dl->AddRect(c.Pt(start_x - 4.0f, kFooterY + 5.0f),
                  c.Pt(start_x + hit_w + 4.0f, kFooterY + kFooterH - 5.0f),
                  Col(214, 232, 255, 0.65f), 4.0f * c.s, 0, 1.0f);
    }
    if (left_click && hov) {
      ApplyStepResult(state_.HandleAction(Action::kCancel));
    }
    px += w;
  };

  if (state_.view() == View::kCarousel) {
    if (state_.popup_open()) {
      px += DrawGlyphCap(c, px, cy, glyphs.a, true, glyphs.col_a, white, "Confirm");
      draw_back_prompt("Cancel");
    } else {
      px += DrawGlyphCap(c, px, cy, glyphs.a, true, glyphs.col_a, white, "Select");
      px += DrawGlyphCap(c, px, cy, glyphs.y, true, glyphs.col_y, white, "Rules & Screens");
      if (!state_.previewing_track_id().empty()) {
        px += DrawGlyphCap(c, px, cy, glyphs.x, true, glyphs.col_x, white, "Stop Preview");
      }
      px += DrawGlyphCap(c, px, cy, glyphs.lb, false, 0, true, "Prev");
      px += DrawGlyphCap(c, px, cy, glyphs.rb, false, 0, true, "Next");
      draw_back_prompt("Save & Close");
    }
  } else if (state_.picker_target() != PickerTarget::kNone) {
    px += DrawGlyphCap(c, px, cy, glyphs.a, true, glyphs.col_a, white, "Assign");
    px += DrawGlyphCap(c, px, cy, glyphs.x, true, glyphs.col_x, white, "Preview");
    px += DrawGlyphCap(c, px, cy, glyphs.lb, false, 0, true, "Prev Tab");
    px += DrawGlyphCap(c, px, cy, glyphs.rb, false, 0, true, "Next Tab");
    draw_back_prompt("Cancel Picker");
  } else if (state_.pane() == Pane::kRight && state_.right_toolbar_focused()) {
    px += DrawGlyphCap(c, px, cy, glyphs.a, true, glyphs.col_a, white, "Apply");
    px += DrawGlyphCap(c, px, cy, glyphs.lb, false, 0, true, "Prev Tab");
    px += DrawGlyphCap(c, px, cy, glyphs.rb, false, 0, true, "Next Tab");
    px += DrawGlyphCap(c, px, cy, glyphs.lt, false, 0, true, "Switch Pane");
    draw_back_prompt("Back to Games");
  } else if (state_.pane() == Pane::kRight) {
    px += DrawGlyphCap(c, px, cy, glyphs.a, true, glyphs.col_a, white, "Toggle Track");
    px += DrawGlyphCap(c, px, cy, glyphs.x, true, glyphs.col_x, white, "Preview");
    px += DrawGlyphCap(c, px, cy, glyphs.y, true, glyphs.col_y, white, "Pool ON/OFF");
    px += DrawGlyphCap(c, px, cy, glyphs.lb, false, 0, true, "Prev Tab");
    px += DrawGlyphCap(c, px, cy, glyphs.rb, false, 0, true, "Next Tab");
    px += DrawGlyphCap(c, px, cy, glyphs.lt, false, 0, true, "Switch Pane");
    draw_back_prompt("Back to Games");
  } else {
    px += DrawGlyphCap(c, px, cy, glyphs.a, true, glyphs.col_a, white, "Select");
    if (!state_.previewing_track_id().empty()) {
      px += DrawGlyphCap(c, px, cy, glyphs.x, true, glyphs.col_x, white, "Stop Preview");
    }
    px += DrawGlyphCap(c, px, cy, glyphs.y, true, glyphs.col_y, white, "Pool ON/OFF");
    px += DrawGlyphCap(c, px, cy, glyphs.lb, false, 0, true, "Prev Tab");
    px += DrawGlyphCap(c, px, cy, glyphs.rb, false, 0, true, "Next Tab");
    px += DrawGlyphCap(c, px, cy, glyphs.rt, false, 0, true, "Track List");
    draw_back_prompt("Back to Games");
  }

  if (!status_flash_.empty() && now_sec < status_flash_until_) {
    const float sw = c.MeasureText(13.0f, status_flash_);
    c.DrawTextShadow(kFooterX + kFooterW - sw - 20.0f, cy - 7.0f, 13.0f,
                     Col(255, 228, 152, 0.98f), status_flash_);
  }

  if (hovered_key_frame != marquee_hover_key_) {
    marquee_hover_key_ = hovered_key_frame;
    marquee_hover_since_ = now_sec;
  }

  ImGui::End();
}

}  // namespace doa4::jukebox_ui
