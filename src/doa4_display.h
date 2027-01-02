// What the FPS box shows and when the mouse cursor hides, apart from the app: no SDK, no ImGui, host-tested
// (tests/host/display_host_test.cpp).
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace doa4::display {

inline constexpr const char* kWindowTitle = "Dead or Alive 4 Online";

// Frames per second from the GPU's guest-swap counter: one value per window of at least half a second.
class FpsMeter {
 public:
  void Sample(uint32_t swaps, double now_seconds);
  // "FPS 60", or "FPS --" until a whole window has passed.
  std::string Text() const;

 private:
  bool started_ = false;
  bool has_value_ = false;
  uint32_t base_swaps_ = 0;
  double base_seconds_ = 0;
  double fps_ = 0;
};

struct CursorInputs {
  bool focused = false;           // the game's window has the keyboard focus
  bool menu_open = false;         // the Esc menu
  bool setup_open = false;        // the first-run setup screen
  bool sdk_overlay_open = false;  // F3, F4 or the console
  bool mnk_mode = false;          // keyboard and mouse as a controller: the SDK's input driver owns the cursor
  bool xam_dialog_open = false;  // an SDK XAM dialog (message box, keyboard, ...) is open: xeXamIsUIActive()
};
enum class CursorAction { kLeave, kShow, kHide };
CursorAction DecideCursor(const CursorInputs& in);

// The Game tab's Output size row: the choices and which one is selected. Pure (the menu fills it from the SDK).
struct OutputSizeEntry {
  std::string label;
  std::string value;  // what is saved: "WxH" (windowed), "WxH@Hz" in the SDK's ModeText (exclusive), "" (desktop mode)
  uint32_t width = 0;
  uint32_t height = 0;
};
struct OutputSizeList {
  std::vector<OutputSizeEntry> entries;
  int selected = -1;  // an index into entries, -1 for none
};

// A refresh rate for a label: "60" when it rounds to a whole number at two decimals, else two decimals ("59.94").
std::string RefreshText(double hz);

// Windowed: the sizes that fit the work area (the SDK's list, any order), smallest first; the current size (0 x 0 = unknown)
// is added at its place when the list lacks it, and is the selected entry either way.
OutputSizeList WindowedSizeList(const std::vector<std::pair<uint32_t, uint32_t>>& fitting, uint32_t current_width,
                                uint32_t current_height);

// One exclusive mode as the SDK lists it: `text` is the saved "WxH@Hz".
struct ExclusiveMode {
  uint32_t width = 0;
  uint32_t height = 0;
  double hz = 0;
  std::string text;
};
// Exclusive: "Desktop (current mode)" (saved "") first, then the modes in the order given. `saved` is the saved
// fullscreen_exclusive_mode; one the list lacks selects the desktop entry, as the SDK falls back to the desktop mode.
OutputSizeList ExclusiveSizeList(const std::vector<ExclusiveMode>& modes, const std::string& saved);

// The Output size row's exclusive mode list, owned by the app so it outlives the menu (rebuilt at every opening) (Task 10
// review I1). The SDK's listing merges the output's live mode in as its desktop entry, and while exclusive fullscreen is
// active that is the mode exclusive fullscreen set (GPU-scaled: 2560x1440 @ 59 Hz on the run PC), not a mode the monitor
// offers: so the list is made while exclusive is off, and kept for the openings made while it is on.
struct ExclusiveModesCache {
  std::vector<ExclusiveMode> modes;
  bool built = false;
  bool from_active = false;  // made while exclusive was active (the game started in it): its desktop entry dropped
};
enum class ModesStep { kUse, kBuild };
// What the menu does with the cache in a frame. Exclusive off: build at the opening's first frame (a fresh list for this
// opening, made before any radio can turn exclusive on), and whenever no list made with exclusive off exists; else use.
// Exclusive on: use any list (a pre-entry one, or one made during exclusive); build only if there is none, which is the
// game started in exclusive (that build drops the desktop entry: DropModeText). At most one build per menu opening
// (attempted: one was started in this opening, whatever its outcome; Task 10 re-review 2): a listing that fails is not
// tried again on every drawn frame (each try builds a DXGI factory), only at the next opening.
constexpr ModesStep ExclusiveModesStep(bool first_frame, bool attempted, bool built, bool from_active,
                                       bool exclusive_active) {
  if (attempted) return ModesStep::kUse;
  if (!exclusive_active) return (first_frame || !built || from_active) ? ModesStep::kBuild : ModesStep::kUse;
  return built ? ModesStep::kUse : ModesStep::kBuild;
}
// Removes every mode whose text is `text` (the listing's desktop entry when it was made during exclusive).
void DropModeText(std::vector<ExclusiveMode>& modes, const std::string& text);

// The title's "Update available: <a.b.c>" box (Task 15; NetOverlay), centred between PRESS START and the copyright line.
// The free band, measured on the user's 2560x1440 title screenshot (Task 12 fix round 2): PRESS START's glyphs end at
// y 1113 and the copyright line's begin at y 1208, i.e. 556.5 and 604 of the title's 720 (47.5 high, centre 580.25).
inline constexpr float kNoticeBandTop = 556.5f / 720.0f;
inline constexpr float kNoticeBandBottom = 604.0f / 720.0f;
inline constexpr float kNoticeMargin = 2.0f / 720.0f;  // kept clear of each edge of the band
inline constexpr float kNoticeBaseFontScale = 1.35f;   // Task 15's text size (the F7 line's), the font's size times this
inline constexpr float kNoticeScale = 1.3f;            // round 2 (the user): the text, and the box's padding, 1.3x that
struct NoticeLayout {
  float center_y = 0;    // the box's centre (ImGui display units)
  float font_scale = 0;  // the window font scale
  float pad_x = 0, pad_y = 0;  // the window padding
  float line_gap = 0;    // vertical ItemSpacing between stacked lines (0 for a single line)
};
// display_h: ImGui's display height; font_px: the font's size; pad_x/pad_y: the style's window padding; lines: 1 or 2
// stacked lines (update notice and/or outdated import notice); item_spacing_y: style.ItemSpacing.y between lines.
// The box is kNoticeScale times Task 15's, unless that would not fit the band less its margins: then text, padding and
// line_gap shrink together until it does (a small or high-DPI window: ImGui's units are physical pixels * 96 / DPI, so
// a 720-pixel window at 150 % is 480 high).
NoticeLayout NoticeLayoutFor(float display_h, float font_px, float pad_x, float pad_y, int lines = 1,
                             float item_spacing_y = 0.0f);
// Shrinks `font_scale` proportionally when `widest_line_at_scale + 2 * pad_x` exceeds `max_box_w`, keeping the title
// notice inside narrow windows; returns `font_scale` unchanged when it already fits or inputs are non-positive.
float FitNoticeScaleForWidth(float font_scale, float widest_line_at_scale, float pad_x, float max_box_w);

// The game's 16:9 picture inside the display (letterboxed/pillarboxed when `letterbox` is true, or the whole display).
struct PictureRect {
  float x = 0.0f;
  float y = 0.0f;
  float w = 0.0f;
  float h = 0.0f;
  bool operator==(const PictureRect&) const = default;
};

inline constexpr float kVirtualWidth = 1280.0f;
inline constexpr float kVirtualHeight = 720.0f;

struct DisplayPos {
  float x = 0.0f;
  float y = 0.0f;
  bool operator==(const DisplayPos&) const = default;
};

struct FightConnIconLayout {
  float center_x = 0.0f;
  float center_y = 0.0f;
  float size = 0.0f;
  bool operator==(const FightConnIconLayout&) const = default;
};

PictureRect PictureRectFor(float display_w, float display_h, bool letterbox);
// hud_narrow_x_scale matches doa4_ultrawide's 2D HUD narrowing (1.0 = 16:9, 0.75 = 21:9, 0.5 = 32:9), centered at x=640.
DisplayPos VirtualToDisplayPos(float virt_x, float virt_y, float display_w, float display_h, bool letterbox,
                               float hud_narrow_x_scale = 1.0f);
FightConnIconLayout FightConnIconLayoutFor(float virt_x, float virt_y, float virt_size, float display_w,
                                           float display_h, bool letterbox, float hud_narrow_x_scale = 1.0f);

// The match box (match-box plan Task 2; NetOverlay): the ping and input delay of an online match, centred above the
// game's "VERSUS", at the top of the game's picture. Sizes are fractions of the picture's height, so the box keeps its
// place and size on the picture at every window size.
struct MatchBoxLayout { float center_x = 0, center_y = 0, font_scale = 0; };
inline constexpr float kMatchBoxCenter = 0.05f;    // of the picture's height (36 of 720)
inline constexpr float kMatchBoxText = 16.f / 720;  // the text's height, of the picture's height
// The picture is 16:9 fitted and centred in the display (letterbox) or the whole display (not). Never below scale 1.
// display_w/display_h: ImGui's display size; font_px: the font's size before any window font scale; letterbox: the
// SDK's present_letterbox cvar. center_x/center_y: the box's centre (ImGui display units); font_scale = the picture's
// height * kMatchBoxText / font_px, at least 1.
MatchBoxLayout MatchBoxLayoutFor(float display_w, float display_h, float font_px, bool letterbox);

// Friends/presence/invite toast notification (NetOverlay): anchored at the bottom-center of the 16:9 game picture
// (Xbox 360 toast style, clearing the post-match ready-up bar at 88%), with slightly larger scaled text so it stays
// readable at 720p through 4K.
struct FriendToastLayout {
  float center_x = 0;    // horizontal centre (ImGui display units, pivot.x = 0.5)
  float bottom_y = 0;    // bottom edge (ImGui display units, pivot.y = 1.0)
  float font_scale = 0;  // ImGui::SetWindowFontScale
  float wrap_w = 0;      // text wrap width (ImGui display units)
  float pad_x = 0;       // horizontal window padding
  float pad_y = 0;       // vertical window padding
  float rounding = 0;    // window corner rounding
};
inline constexpr float kFriendToastBottomMargin = 24.0f / 720.0f;  // inset from the picture's bottom edge
inline constexpr float kFriendToastText = 18.0f / 720.0f;          // slightly larger than base overlay text
inline constexpr float kFriendToastMinScale = 1.25f;
FriendToastLayout FriendToastLayoutFor(float display_w, float display_h, float font_px, bool letterbox);

// The Esc menu's width (Task 12 fix round 2: it opened at 560 and cut off its longest lines). The menu measures every row
// it draws without wrapping, in every tab (a text with ImGui::CalcTextSize, a radio button or checkbox with ToggleWidth, a
// row of widgets on one line with RowWidth); the window opens that wide and cannot be made narrower (a size constraint).
inline constexpr float kMenuMinWidth = 560.0f;  // the width it opened at before: never narrower than that
// The Esc menu's text size (the user, 2026-11-11): "a few sizes larger" in fullscreen (borderless or exclusive), the SDK's
// own 10 px in a window (doa4_menu.h AddMenuFont). Every fixed width the menu draws (combo boxes, buttons, the tables' first
// column, the code fields) follows the font in use: MenuPx(px, font_px) is px at the 10 px font, scaled to font_px.
inline constexpr float kMenuBaseFontPx = 10.0f;
inline constexpr float kMenuLargeFontPx = 18.0f;  // the fullscreen font (TrueType / scaled default; doa4_menu AddMenuFont)
inline constexpr float kMenuFontScale = kMenuLargeFontPx / kMenuBaseFontPx;
constexpr float MenuPx(float px, float font_px) { return px * font_px / kMenuBaseFontPx; }
// A radio button or checkbox as ImGui sizes it: the square (the frame height), then the inner spacing and the label.
constexpr float ToggleWidth(float frame_h, float inner_spacing, float label_w) {
  return frame_h + (label_w > 0 ? inner_spacing + label_w : 0);
}
// Widgets on one line (ImGui::SameLine): their widths plus the item spacing between each two.
float RowWidth(const std::vector<float>& items, float spacing);
// The window: the widest row plus the window padding on both sides and room for a scrollbar, at least kMenuMinWidth,
// at most the display's width.
float MenuWindowWidth(float widest_row, float padding_x, float scrollbar, float display_w);
// The menu's new left edge after its minimum width grew, or nullopt to leave the window where it is. The design's failure:
// a minimum that grows while the menu is open (a longer row) widened the window to the right, past the game window's
// right edge; so the window moves left as needed to keep its right edge inside, never past it (left edge at least 0).
// x, last_w: the window's left edge and width as ImGui reported them last frame; last_min_w: the minimum width the menu
// asked for last frame; new_min_w: this frame's; display_w: ImGui's display width.
// A value only when the minimum grew past both last_min_w and last_w AND the grown window would run past the right edge.
// Both, because ImGui truncates a constrained size (IM_TRUNC, imgui.cpp:6614 in 1.92.5): last_w alone sits below a
// fractional minimum on every frame and would read as growth every frame. The anti-goal ("a window that jumps or shrinks
// under the cursor"): a window the player put past the edge with no growth, or made wider than the minimum, stays put.
std::optional<float> MenuWindowXAfterWiden(float x, float last_w, float last_min_w, float new_min_w, float display_w);
// The menu's new top edge after its auto-resized height grew (for example, expanding a collapsed section) and its bottom
// edge would pass display_h, or nullopt to leave the window where it is. Clamped to >= 0.
std::optional<float> MenuWindowYAfterGrow(float y, float last_h, float new_h, float display_h);

// The fullscreen step (spec 2026-11-28 hotkeys/fullscreen/pad menu, Part 2 goals 2-4 and 6): the Game tab's display radios
// and the fullscreen hotkey both choose the next screen mode here, and what doa4_fullscreen_last saves.
enum class ScreenMode { kWindowed, kBorderless, kExclusive };
struct ScreenStep {
  ScreenMode target = ScreenMode::kWindowed;
  std::string remember;  // the value for doa4_fullscreen_last: "borderless" or "exclusive"; "" = leave it as it is
  bool change = false;   // the window calls and the fullscreen / fullscreen_exclusive saves are owed
};
// pick: a Game tab radio, nullopt for the hotkey. fullscreen = Window::IsFullscreen(); exclusive_wish =
// Window::IsFullscreenExclusive(); live_exclusive = IsFullscreenExclusiveActive(); last = doa4_fullscreen_last;
// exclusive_supported: the platform has exclusive fullscreen (the caller's, never tested here).
// The live mode is windowed if !fullscreen, exclusive if live_exclusive, else borderless.
// A pick: target = the pick; change = the pick differs from the live mode, or it is Borderless while the wish is exclusive
// (an entry refused or lost: the click also clears the wish). Borderless and Exclusive remember themselves; Windowed while
// fullscreen remembers the mode left, from the wish (an exclusive mode Windows dropped to borderless is still exclusive).
// The hotkey (change always true): fullscreen -> windowed, remembering the mode left from the wish; windowed -> exclusive
// when last is exactly "exclusive" and exclusive_supported, else borderless, remembering nothing (entering picks nothing;
// an unsupported "exclusive" is left as it is).
// A leave (the hotkey from fullscreen, or a Windowed pick while fullscreen) on a platform without exclusive, with last
// exactly "exclusive" and the wish not exclusive, remembers nothing ("") instead of "borderless": the borderless it left
// was the stand-in for the remembered "exclusive", which is left as it is (goal 6, ruling HK22). A Borderless pick still
// remembers "borderless".
ScreenStep StepScreenMode(std::optional<ScreenMode> pick, bool fullscreen, bool exclusive_wish, bool live_exclusive,
                          std::string_view last, bool exclusive_supported);

}  // namespace doa4::display
