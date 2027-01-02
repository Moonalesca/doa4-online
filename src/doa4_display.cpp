// See doa4_display.h.

#include "doa4_display.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace doa4::display {

namespace {
constexpr double kWindowSeconds = 0.5;
}

void FpsMeter::Sample(uint32_t swaps, double now_seconds) {
  if (!started_) {
    started_ = true;
    base_swaps_ = swaps;
    base_seconds_ = now_seconds;
    return;
  }
  const double elapsed = now_seconds - base_seconds_;
  if (elapsed < kWindowSeconds) return;
  fps_ = double(uint32_t(swaps - base_swaps_)) / elapsed;  // unsigned: the counter may wrap
  has_value_ = true;
  base_swaps_ = swaps;
  base_seconds_ = now_seconds;
}

std::string FpsMeter::Text() const {
  return has_value_ ? "FPS " + std::to_string(std::llround(fps_)) : std::string("FPS --");
}

CursorAction DecideCursor(const CursorInputs& in) {
  if (in.mnk_mode) return CursorAction::kLeave;
  const bool needs_mouse = in.menu_open || in.setup_open || in.sdk_overlay_open || in.xam_dialog_open;
  return in.focused && !needs_mouse ? CursorAction::kHide : CursorAction::kShow;
}

std::string RefreshText(double hz) {
  const double rounded = std::round(hz * 100.0) / 100.0;
  if (std::fabs(rounded - std::round(rounded)) < 1e-9) return std::to_string(std::llround(rounded));
  char buf[32];
  std::snprintf(buf, sizeof(buf), "%.2f", rounded);
  return buf;
}

OutputSizeList WindowedSizeList(const std::vector<std::pair<uint32_t, uint32_t>>& fitting, uint32_t current_width,
                                uint32_t current_height) {
  std::vector<std::pair<uint32_t, uint32_t>> sizes = fitting;
  if (current_width && current_height) sizes.emplace_back(current_width, current_height);
  std::sort(sizes.begin(), sizes.end(), [](const auto& a, const auto& b) {
    const uint64_t pa = uint64_t(a.first) * a.second, pb = uint64_t(b.first) * b.second;
    return pa != pb ? pa < pb : a.first < b.first;
  });
  sizes.erase(std::unique(sizes.begin(), sizes.end()), sizes.end());
  OutputSizeList out;
  for (const auto& s : sizes) {
    OutputSizeEntry e;
    e.width = s.first;
    e.height = s.second;
    e.label = std::to_string(s.first) + " x " + std::to_string(s.second);
    e.value = std::to_string(s.first) + "x" + std::to_string(s.second);
    if (s.first == current_width && s.second == current_height) out.selected = int(out.entries.size());
    out.entries.push_back(std::move(e));
  }
  return out;
}

OutputSizeList ExclusiveSizeList(const std::vector<ExclusiveMode>& modes, const std::string& saved) {
  OutputSizeList out;
  out.entries.push_back({"Desktop (current mode)", "", 0, 0});
  out.selected = 0;
  for (const ExclusiveMode& m : modes) {
    OutputSizeEntry e;
    e.width = m.width;
    e.height = m.height;
    e.value = m.text;
    e.label = std::to_string(m.width) + " x " + std::to_string(m.height) + " @ " + RefreshText(m.hz) + " Hz";
    if (!saved.empty() && m.text == saved) out.selected = int(out.entries.size());
    out.entries.push_back(std::move(e));
  }
  return out;
}

void DropModeText(std::vector<ExclusiveMode>& modes, const std::string& text) {
  modes.erase(std::remove_if(modes.begin(), modes.end(), [&](const ExclusiveMode& m) { return m.text == text; }),
              modes.end());
}

NoticeLayout NoticeLayoutFor(float display_h, float font_px, float pad_x, float pad_y, int lines,
                             float item_spacing_y) {
  const int n = lines > 1 ? lines : 1;
  NoticeLayout l;
  l.center_y = display_h * (kNoticeBandTop + kNoticeBandBottom) / 2;
  l.font_scale = kNoticeBaseFontScale * kNoticeScale;
  l.pad_x = pad_x * kNoticeScale;
  l.pad_y = pad_y * kNoticeScale;
  l.line_gap = n > 1 ? item_spacing_y * kNoticeScale : 0.0f;
  const float height = float(n) * font_px * l.font_scale + float(n - 1) * l.line_gap + 2 * l.pad_y;
  const float room = display_h * (kNoticeBandBottom - kNoticeBandTop - 2 * kNoticeMargin);
  if (height > room && height > 0) {
    const float k = room / height;
    l.font_scale *= k;
    l.pad_x *= k;
    l.pad_y *= k;
    l.line_gap *= k;
  }
  return l;
}

float FitNoticeScaleForWidth(float font_scale, float widest_line_at_scale, float pad_x, float max_box_w) {
  const float avail = max_box_w - 2.0f * pad_x;
  if (font_scale <= 0.0f || widest_line_at_scale <= 0.0f || avail <= 0.0f) return font_scale;
  if (widest_line_at_scale <= avail) return font_scale;
  return font_scale * (avail / widest_line_at_scale);
}

PictureRect PictureRectFor(float display_w, float display_h, bool letterbox) {
  float pic_w = display_w;
  float pic_h = display_h;
  if (letterbox) {
    pic_w = std::min(display_w, display_h * 16.0f / 9.0f);
    pic_h = pic_w * 9.0f / 16.0f;
  }
  return PictureRect{(display_w - pic_w) * 0.5f, (display_h - pic_h) * 0.5f, pic_w, pic_h};
}

static float ClampHudNarrowXScale(float scale) {
  if (!std::isfinite(scale) || scale <= 0.0f) return 1.0f;
  return std::min(scale, 1.0f);
}

DisplayPos VirtualToDisplayPos(float virt_x, float virt_y, float display_w, float display_h, bool letterbox,
                               float hud_narrow_x_scale) {
  const PictureRect pic = PictureRectFor(display_w, display_h, letterbox);
  const float sx = ClampHudNarrowXScale(hud_narrow_x_scale);
  const float eff_x = virt_x * sx + (kVirtualWidth * 0.5f) * (1.0f - sx);
  return DisplayPos{pic.x + (eff_x / kVirtualWidth) * pic.w, pic.y + (virt_y / kVirtualHeight) * pic.h};
}

FightConnIconLayout FightConnIconLayoutFor(float virt_x, float virt_y, float virt_size, float display_w,
                                           float display_h, bool letterbox, float hud_narrow_x_scale) {
  const PictureRect pic = PictureRectFor(display_w, display_h, letterbox);
  const DisplayPos pos = VirtualToDisplayPos(virt_x, virt_y, display_w, display_h, letterbox, hud_narrow_x_scale);
  const float size = std::max(8.0f, virt_size * (pic.h / kVirtualHeight));
  return FightConnIconLayout{pos.x, pos.y, size};
}

MatchBoxLayout MatchBoxLayoutFor(float display_w, float display_h, float font_px, bool letterbox) {
  // the game's picture: 16:9 fitted and centred (letterbox or pillarbox), or the whole display
  const PictureRect pic = PictureRectFor(display_w, display_h, letterbox);
  MatchBoxLayout l;
  l.center_x = pic.x + pic.w / 2;
  l.center_y = pic.y + pic.h * kMatchBoxCenter;
  l.font_scale = font_px > 0 ? std::max(1.0f, pic.h * kMatchBoxText / font_px) : 1.0f;
  return l;
}

FriendToastLayout FriendToastLayoutFor(float display_w, float display_h, float font_px, bool letterbox) {
  const PictureRect pic = PictureRectFor(display_w, display_h, letterbox);
  FriendToastLayout l;
  l.center_x = pic.x + pic.w * 0.5f;
  l.bottom_y = pic.y + pic.h * (1.0f - kFriendToastBottomMargin);
  l.font_scale = font_px > 0 ? std::max(kFriendToastMinScale, pic.h * kFriendToastText / font_px) : kFriendToastMinScale;
  l.wrap_w = std::max(260.0f, pic.w * 0.45f);
  l.pad_x = std::max(12.0f, pic.h * (16.0f / 720.0f));
  l.pad_y = std::max(8.0f, pic.h * (11.0f / 720.0f));
  l.rounding = std::max(6.0f, pic.h * (7.0f / 720.0f));
  return l;
}

float RowWidth(const std::vector<float>& items, float spacing) {
  float w = 0;
  for (size_t i = 0; i < items.size(); ++i) w += items[i] + (i ? spacing : 0);
  return w;
}

float MenuWindowWidth(float widest_row, float padding_x, float scrollbar, float display_w) {
  const float want = std::max(kMenuMinWidth, widest_row + 2 * padding_x + scrollbar);
  return std::min(want, display_w);
}

std::optional<float> MenuWindowXAfterWiden(float x, float last_w, float last_min_w, float new_min_w, float display_w) {
  // Grew past both last frame's minimum and last frame's width: the minimum alone would also move a window the player
  // made wider than it (the anti-goal); the width alone reads a fractional minimum ImGui truncated as growth every frame.
  if (!(new_min_w > std::max(last_min_w, last_w))) return std::nullopt;
  if (!(x + new_min_w > display_w)) return std::nullopt;  // still inside the game window: leave it
  return std::max(0.0f, display_w - new_min_w);           // right edge on the game window's, left edge never below 0
}

std::optional<float> MenuWindowYAfterGrow(float y, float last_h, float new_h, float display_h) {
  if (!(new_h > last_h + 0.5f)) return std::nullopt;  // did not grow (or sub-pixel jitter)
  if (!(y + new_h > display_h)) return std::nullopt;  // still fits inside display_h
  return std::max(0.0f, display_h - new_h);           // bottom edge on display_h, top edge never below 0
}

ScreenStep StepScreenMode(std::optional<ScreenMode> pick, bool fullscreen, bool exclusive_wish, bool live_exclusive,
                          std::string_view last, bool exclusive_supported) {
  const ScreenMode live = !fullscreen      ? ScreenMode::kWindowed
                          : live_exclusive ? ScreenMode::kExclusive
                                           : ScreenMode::kBorderless;
  // The mode being left, from the wish, not the live state: an exclusive mode Windows dropped is still exclusive (goal 4).
  const char* const left = exclusive_wish ? "exclusive" : "borderless";
  // HK22 (goal 6): without exclusive on this platform, a remembered "exclusive" opened borderless as its stand-in, so a
  // leave that is not from an exclusive wish keeps it: remember nothing rather than "borderless".
  const char* const leave_remember =
      (!exclusive_supported && last == "exclusive" && !exclusive_wish) ? "" : left;
  if (pick) {
    ScreenStep step;
    step.target = *pick;
    // As the radios did (doa4_menu.cpp DrawDisplayRows): a Borderless click while the wish is exclusive also clears it.
    step.change = *pick != live || (*pick == ScreenMode::kBorderless && exclusive_wish);
    if (*pick == ScreenMode::kBorderless) {
      step.remember = "borderless";
    } else if (*pick == ScreenMode::kExclusive) {
      step.remember = "exclusive";
    } else if (fullscreen) {
      step.remember = leave_remember;  // Windowed while fullscreen: leaving it
    }
    return step;
  }
  // The hotkey.
  if (fullscreen) return {ScreenMode::kWindowed, leave_remember, true};
  // Entering remembers nothing; an "exclusive" this platform cannot open is left as it is and opens borderless (goal 6).
  const bool exclusive = last == "exclusive" && exclusive_supported;
  return {exclusive ? ScreenMode::kExclusive : ScreenMode::kBorderless, "", true};
}

}  // namespace doa4::display
