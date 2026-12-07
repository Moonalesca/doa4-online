// PC SETTINGS as a page of the game's own OPTIONS screen (after the DOA2U recompilation's PC Settings page,
// github.com/NoRain211/doa2u-re, recomp-runtime/pc_settings.h: an Options page drawn by the game's own option pages). MODE
// SELECT's PC SETTINGS item (doa4_mode_select.h) enters OPTIONS straight on it; B on its first list goes back to MODE
// SELECT. Its rows are this port's settings, in the game's own rows, values, arrows, help line and sounds.
//
// What the game does (generated/default/dead_or_alive_4_recomp.19.cpp and .6.cpp, default.xex Rev1):
// - OPTIONS is scene 6 (scene table 0x821B4DB0: init sub_8251E5F0, update sub_8251EBC0). Its page is the word kPage
//   (0x831A64A0), its depth the half kDepth (0x831A649C), the cursor of each depth a half at kCursors + 2 * depth. Depth 0
//   is the category list (GAME SETTINGS, AUDIO, ...); a category's page is drawn beside it. The update runs the page's
//   handler from a jump table over pages 1-13; pages 4, 5 and 7 have none (page 7 is never set by the game).
// - A handler moves the cursor with sub_8251C2D0(&cursor, rows) (up / down, wraps, sound 9), changes a value with
//   sub_8251C4F0(&value16, choices, 1, 0) (left / right, wraps, sound), and sub_8251CA28(cursor, rows) is B (sound 5; on
//   page 0 also A on its last row). sub_8251CF68(1) is A. All four do nothing while a message window is up.
// - The draw (sub_823A33A0) runs the page's drawers from the table kDrawers (0x82C7A650, 5 words a page: enter, leave,
//   then three states); page 7's are 0. Page 8's (sub_823A2E18: resets its widget's counter; sub_823A2E30: the page)
//   are three calls: sub_823A1388(ctx, widget, cursor, active) draws the row bars, sub_823A1738(page, cursor, -,
//   values16, active, 3) the values of the rows in sub_82520E68(page)'s mask (a value's kind from sub_82520EC8(page,
//   index, page - 3), its text from sub_825208D8(value, kind - 1); index counts the masked rows only), and
//   sub_823A1548(page, cursor, active) the labels (sub_825208D8(row, page - 1)). sub_82520DA8(page) is the row count.
//   Rows are 26 pixels apart from y 96. sub_823A1DE0(page, cursor) writes the help line: the legend "(A) Select (B)
//   Back" and the row's help text into the message window (sub_823B26D8 type 0).
// - Backing out of depth 0 (sub_8251EBC0's top): sub_82536C88(1), then sub_8230E930(*0x831A4F30): MODE SELECT again.
//
// What this does (doa4_pc_settings_hooks.cpp), on page 7, which the game never uses:
// - page 7's drawers become page 8's; the hooks on sub_823A2E18 / sub_823A2E30 draw page 7 with its own widget (page 8's
//   copied, page word 7), values and the three calls above, whenever page 7 is the page shown (kPage or the drawn page
//   kDrawnPage), else run page 8's;
// - the hooks on sub_82520DA8, sub_82520E68, sub_82520EC8 and sub_825208D8 answer page 7's rows, mask, kind (kKind) and
//   texts (UTF-16BE in guest memory: one string per text, made at Install);
// - the hook on sub_823A1DE0 writes page 7's help line; the hook on sub_8251EBC0 runs page 7's handler (Step) in place of
//   the game's update while page 7 is open;
// - MODE SELECT's PC SETTINGS asks for scene 6 (as SETTINGS does) after Enter(); the hook on sub_8251E5F0 then opens page 7
//   at depth 1.
// The texts are English in every language (the game's eight-language tables hold none of them).
//
// Pure C++ over GuestBytes (no rex includes), so host tests build it.

#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "doa4_guest.h"

namespace doa4::pc_settings {

// The game.
inline constexpr uint32_t kPcPage = 7;
inline constexpr uint32_t kSettingsPage8 = 8;       // the page whose drawers page 7 borrows
inline constexpr uint32_t kOptionsScene = 6;
inline constexpr uint32_t kPage = 0x831A64A0;       // word
inline constexpr uint32_t kDepth = 0x831A649C;      // half
inline constexpr uint32_t kCursors = 0x83101F84;    // halves, one per depth
inline constexpr uint32_t kDrawnPage = 0x8303E5AC;  // word: the page whose drawers run
inline constexpr uint32_t kDrawState = 0x8303EDE4;  // word: 2 while a page's help may show (sub_823A1DE0's test)
inline constexpr uint32_t kInputLock = 0x831A5970;  // word: non-zero while OPTIONS takes no input (sub_823A1DE0's test)
inline constexpr uint32_t kLeaveArg = 0x831A4F30;   // word: sub_8230E930's argument when OPTIONS is left
inline constexpr uint32_t kDrawers = 0x82C7A650;    // 5 words a page
inline constexpr uint32_t kPage8Widget = 0x82C7A564;  // 20 bytes: page, style, x, y, spacing, counter at +16
inline constexpr uint32_t kWidgetSize = 20;
inline constexpr uint32_t kPage8Enter = 0x823A2E18, kPage8Draw = 0x823A2E30;
inline constexpr uint32_t kKind = 5;  // the value kind of page 7's rows: sub_825208D8's case 4 is the game's no-text case
inline constexpr uint32_t kMaxRows = 9;  // rows that fit beside the category list
inline constexpr uint32_t kSelectText = 0x12B, kBackText = 0x12C;  // "Select", "Back"

// One setting: its label, its choices (none for an action row), the help line, and the app's reading and change.
struct Row {
  std::string label;
  std::vector<std::string> choices;  // empty: an action (A runs act)
  std::string help;
  std::function<int()> get;            // the current choice (clamped)
  std::function<void(int)> set;        // a new choice, from the game thread: the app defers its work
  std::function<void()> act;           // an action row's A
};
struct Page {
  std::string name;  // its row in the category list
  std::string help;
  std::vector<Row> rows;
};

// The app's pages, once, before Install (rows past kMaxRows are dropped, with a line in the result of Install).
void SetPages(std::vector<Page> pages);
// The category list's last row: an action (the app opens its Esc menu). Empty label: no such row.
void SetMoreRow(Row row);

// Whether page 7's drawers, rows and texts can be installed: page 7's drawers are 0, page 8's are kPage8Enter /
// kPage8Draw, and page 8's widget names page 8. "" or why not. Nothing is written.
std::string CheckGuest(const GuestBytes& guest);
using AllocFn = std::function<uint32_t(uint32_t size)>;
// Writes the texts, the widget and the values array, then page 7's drawers. "" or why not (nothing the game reads changed).
std::string Install(const GuestBytes& guest, const AllocFn& alloc);
bool Installed();
void ResetForTest();
uint32_t Widget();  // page 7's widget, 0 before Install
uint32_t Values();  // page 7's values array (halves), 0 before Install
uint32_t Scratch();  // a half for sub_8251C4F0, 0 before Install

// ---- What page 7 shows (game thread) ----

// MODE SELECT's PC SETTINGS: the next OPTIONS init opens page 7 (Opening), and B on the category list leaves OPTIONS.
void Enter();
// Called by the OPTIONS init hook: true once after Enter (the hook then writes kPage, kDepth and the cursor).
bool TakeOpening();
// Whether page 7 is open now (the page word is 7).
bool Open(const GuestBytes& guest);
// Whether a draw call made from page 7's drawer slot or page 8's is page 7's: page 7 is the page or the drawn page.
bool DrawsPage7(const GuestBytes& guest);

uint32_t RowCount();     // rows of the list shown (the category list or a page)
uint32_t ValueMask();    // bit r: row r has choices
// The text of row r's label, of the value of the valued row whose encoded value is v, of row r's help; 0 if none.
uint32_t LabelText(uint32_t row);
uint32_t ValueText(uint32_t encoded);
uint32_t HelpText(uint32_t row);
// Fills the values array (one half per valued row, (row << 8) | choice) from the rows' get().
void WriteValues(const GuestBytes& guest);

// One frame of page 7's handler, after the game's helpers gave their answers for this frame:
struct Input {
  uint32_t cursor = 0;            // after sub_8251C2D0
  bool back = false;              // sub_8251CA28
  bool confirm = false;           // sub_8251CF68
  std::optional<uint32_t> value;  // sub_8251C4F0's new value for the cursor's row, when it changed
};
enum class Outcome { kStay, kEnterPage, kLeavePage, kLeaveOptions, kAction };
// What happened: the list shown and the cursor to set. kLeaveOptions: B on the category list after Enter (else back to
// OPTIONS' own category list, as GAME SETTINGS' pages go back to it).
struct Result {
  Outcome outcome = Outcome::kStay;
  uint32_t cursor = 0;
};
Result Step(const Input& in);
// The choice count of the cursor's row (0: no choices) and its current choice, for sub_8251C4F0.
uint32_t Choices(uint32_t row);
uint32_t Current(uint32_t row);
// -1 on the category list, else the page shown.
int Shown();
// Host tests: back to the category list, not entered.
void ResetNav();

// UTF-16 of a text as written to guest memory (exposed for the tests).
std::u16string Utf16(const std::string& text);

}  // namespace doa4::pc_settings
