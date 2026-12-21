// Host test for src/doa4_hotkeys.cpp. Built and run by run_hotkeys_test.bat. Pass -v to print each group's name.
// Every fixture states its whole Tables: the Keyboard rows of the menu's kKeyRows (src/doa4_menu.cpp) at the SDK's
// keybind defaults (src/input/mnk/mnk_input_driver.cpp) with the app's Start change (Escape -> Return,
// dead_or_alive_4_app.h), the hotkeys at kHotkeys' defaults, then the named changes. Fixtures are synthetic.

#include "../../src/doa4_hotkeys.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
static const char* g_group = "";
static bool g_verbose = false;
#define CHECK(cond)                                                              \
  do {                                                                           \
    ++g_checks;                                                                  \
    if (!(cond)) {                                                               \
      std::printf("FAIL [%s] %s:%d: %s\n", g_group, __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                                       \
      ++g_failures;                                                              \
    }                                                                            \
  } while (0)

static void Group(const char* name) {
  g_group = name;
  if (g_verbose) std::printf("group %s\n", name);
}

using namespace doa4::hotkeys;

namespace {

// The Keyboard rows, labels quoted from kKeyRows (doa4_menu.cpp) in its order.
const std::vector<std::string> kKeyLabels = {
    "A",          "B",           "X",            "Y",           "LB",           "RB",       "LT",
    "RT",         "Back",        "Start",        "Guide",       "L-stick click", "R-stick click",
    "L-stick up", "L-stick down", "L-stick left", "L-stick right", "D-pad up",    "D-pad down", "D-pad left",
    "D-pad right"};
// Their defaults: the SDK's keybind_* defaults, with keybind_start Return (the app's change of the SDK's Escape).
const std::vector<std::string> kKeyDefaults = {"Space", "Shift", "R",  "E",    "Q",    "F",     "RMB",
                                               "LMB",   "Tab",   "Return", "",   "C",    "MMB",   "W",
                                               "S",     "A",     "D",  "Up",   "Down", "Left",  "Right"};
enum : size_t {
  kA, kB, kX, kY, kLB, kRB, kLT, kRT, kBack, kStart, kGuide, kLsClick, kRsClick, kLsUp, kLsDown, kLsLeft, kLsRight,
  kDUp, kDDown, kDLeft, kDRight
};
constexpr size_t kAudioMark = 5, kDiag = 6, kDebug = 7, kSettings = 8;  // kConsole is the header's (Task 6c)

// A fake of the app's same_key (ParseVirtualKey(a) == ParseVirtualKey(b) for non-empty names). kKeyNames
// (sdk src/ui/keybinds.cpp) maps two names to one VirtualKey only once: "NumpadEnter" and "Return" (kReturn).
bool FakeSameKey(std::string_view a, std::string_view b) {
  auto norm = [](std::string_view k) { return k == "NumpadEnter" ? std::string_view("Return") : k; };
  return norm(a) == norm(b);
}

Tables Defaults() {
  Tables t;
  t.keyboard_keys = kKeyDefaults;
  t.keyboard_labels = kKeyLabels;
  for (const Hotkey& h : kHotkeys) t.hotkey_keys.push_back(h.default_key);
  t.same_key = FakeSameKey;
  return t;
}

RowRef K(size_t row) { return RowRef{Table::kKeyboard, row}; }
RowRef H(size_t row) { return RowRef{Table::kHotkeys, row}; }

std::string Spell(const RowRef& r) {
  return std::string(r.table == Table::kKeyboard ? "K" : "H") + std::to_string(r.row);
}
void Print(const char* what, const Outcome& o) {
  std::printf("  %s: changes [", what);
  for (const Change& c : o.changes) std::printf(" %s=\"%s\"", Spell(c.row).c_str(), c.key.c_str());
  std::printf(" ] refusal \"%s\" cleared [", o.refusal.c_str());
  for (const RowRef& r : o.cleared) std::printf(" %s", Spell(r).c_str());
  std::printf(" ]\n");
}

// One check per part, and the whole outcome printed when any part differs.
void Expect(const char* what, const Outcome& o, const std::vector<Change>& changes, const std::string& refusal,
            const std::vector<RowRef>& cleared) {
  const int before = g_failures;
  CHECK(o.changes == changes);
  CHECK(o.refusal == refusal);
  CHECK(o.cleared == cleared);
  if (g_failures != before) Print(what, o);
}

// A fake of the SDK's ParseVirtualKey(name) != kNone: the names of kKeyNames, copied from sdk-hk src/ui/keybinds.cpp.
// The lookup there is an exact std::unordered_map<std::string, ...>::find, so names are case-sensitive ("escape" is
// not a key) and the mouse names LMB / RMB / MMB are key names (MenuKeyAtStart must refuse them itself).
bool FakeIsKeyName(std::string_view name) {
  static const std::set<std::string, std::less<>> kNames = {
      "F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "F10", "F11", "F12", "F13", "F14", "F15", "F16", "F17",
      "F18", "F19", "F20", "F21", "F22", "F23", "F24", "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M",
      "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z", "0", "1", "2", "3", "4", "5", "6", "7", "8",
      "9", "Backtick", "Minus", "Plus", "Comma", "Period", "Semicolon", "Slash", "Backslash", "LBracket", "RBracket",
      "Quote", "Escape", "Return", "Space", "Tab", "Backspace", "Delete", "Insert", "Home", "End", "PageUp",
      "PageDown", "Left", "Right", "Up", "Down", "Shift", "Control", "Alt", "Numpad0", "Numpad1", "Numpad2",
      "Numpad3", "Numpad4", "Numpad5", "Numpad6", "Numpad7", "Numpad8", "Numpad9", "NumpadEnter", "NumpadPlus",
      "NumpadMinus", "NumpadStar", "NumpadSlash", "PrintScreen", "Pause", "CapsLock", "NumLock", "ScrollLock", "LMB",
      "RMB", "MMB"};
  return kNames.find(name) != kNames.end();
}

const char* kPhotoRest =
    " The photo is the game's own frame at the render scale, without this menu or any other overlay.";

}  // namespace

static void table_order_and_defaults() {
  Group("table_order_and_defaults");
  struct Row {
    const char *cvar, *label, *key;
  };
  const Row want[14] = {
      {"bind_doa4_menu", "Open / close this menu", "Escape"},
      {"bind_doa4_fullscreen", "Fullscreen / windowed", "F11"},
      {"bind_doa4_photo", "Take a photo", "F12"},
      {"bind_doa4_fps", "Show frames per second", "F7"},
      {"bind_doa4_netstats", "Show online ping and delay", "F9"},
      {"bind_doa4_audiomark", "Mark an audio glitch in the online log", "F8"},
      {"bind_doa4_diag", "Diagnostics overlay", "F6"},
      {"bind_debug_overlay", "Debug overlay", "F3"},
      {"bind_settings", "Settings overlay", "F4"},
      {"bind_achievements", "Achievements overlay", "F5"},
      {"bind_console", "Console", "Backtick"},
      {"bind_doa4_hitboxes", "Show hitboxes / hurtboxes", "F10"},
      {"bind_doa4_freecam", "Toggle free camera", "F1"},
      {"bind_doa4_frame_data", "Cycle frame data overlay", "F2"},
  };
  CHECK(kHotkeys.size() == 14);
  for (size_t i = 0; i < 14 && i < kHotkeys.size(); ++i) {
    CHECK(std::strcmp(kHotkeys[i].cvar, want[i].cvar) == 0);
    CHECK(std::strcmp(kHotkeys[i].label, want[i].label) == 0);
    CHECK(std::strcmp(kHotkeys[i].default_key, want[i].key) == 0);
  }
  CHECK(std::strcmp(kHotkeys[kMenu].cvar, "bind_doa4_menu") == 0);
  CHECK(std::strcmp(kHotkeys[kFullscreen].cvar, "bind_doa4_fullscreen") == 0);
  CHECK(std::strcmp(kHotkeys[kPhoto].cvar, "bind_doa4_photo") == 0);
  CHECK(std::strcmp(kHotkeys[kFps].cvar, "bind_doa4_fps") == 0);
  CHECK(std::strcmp(kHotkeys[kNetStats].cvar, "bind_doa4_netstats") == 0);
  CHECK(std::strcmp(kHotkeys[kAchievements].cvar, "bind_achievements") == 0);
  CHECK(std::strcmp(kHotkeys[kConsole].cvar, "bind_console") == 0);
  CHECK(std::strcmp(kHotkeys[kHitboxes].cvar, "bind_doa4_hitboxes") == 0);
  CHECK(std::strcmp(kHotkeys[kFreeCam].cvar, "bind_doa4_freecam") == 0);
  CHECK(std::strcmp(kHotkeys[kFrameData].cvar, "bind_doa4_frame_data") == 0);
  CHECK(IsMouseKey("LMB") && IsMouseKey("RMB") && IsMouseKey("MMB"));
  CHECK(!IsMouseKey("lmb") && !IsMouseKey("Escape") && !IsMouseKey("") && !IsMouseKey("M"));
}

static void assign_swaps_within_hotkeys() {
  Group("assign_swaps_within_hotkeys");
  const Tables t = Defaults();
  // photo F12 <- F7: fps (F7) gets photo's F12.
  Expect("photo<-F7", Assign(t, H(kPhoto), "F7"), {{H(kFps), "F12"}, {H(kPhoto), "F7"}}, "", {});
  // achievements F5 <- F13 (rebind to free key), F5 <- F2 (swaps with frame data), and F5 <- F7 (swaps with fps).
  Expect("achievements<-F13", Assign(t, H(kAchievements), "F13"), {{H(kAchievements), "F13"}}, "", {});
  Expect("achievements<-F2", Assign(t, H(kAchievements), "F2"), {{H(kFrameData), "F5"}, {H(kAchievements), "F2"}}, "", {});
  Expect("achievements<-F7", Assign(t, H(kAchievements), "F7"), {{H(kFps), "F5"}, {H(kAchievements), "F7"}}, "", {});
  // A photo row with no key: fps gets (none), which is a swap, not a clear.
  Tables n = Defaults();
  n.hotkey_keys[kPhoto] = "";
  Expect("photo(none)<-F7", Assign(n, H(kPhoto), "F7"), {{H(kFps), ""}, {H(kPhoto), "F7"}}, "", {});
}

static void assign_swaps_across_tables() {
  Group("assign_swaps_across_tables");
  const Tables t = Defaults();
  // hotkey photo <- R: Keyboard X (default R) gets F12.
  Expect("photo<-R", Assign(t, H(kPhoto), "R"), {{K(kX), "F12"}, {H(kPhoto), "R"}}, "", {});
  // Keyboard A <- F7: fps gets Space.
  Expect("A<-F7", Assign(t, K(kA), "F7"), {{H(kFps), "Space"}, {K(kA), "F7"}}, "", {});
  // Within the Keyboard table, as AssignKey does today.
  Expect("A<-R", Assign(t, K(kA), "R"), {{K(kX), "Space"}, {K(kA), "R"}}, "", {});
  // A key held in both tables (a hand-edited file): both holders swap, Keyboard rows first.
  Tables d = Defaults();
  d.keyboard_keys[kY] = "F7";
  Expect("photo<-F7 twice held", Assign(d, H(kPhoto), "F7"), {{K(kY), "F12"}, {H(kFps), "F12"}, {H(kPhoto), "F7"}},
         "", {});
  // S6: one key under two names. Start holds Return; photo <- NumpadEnter: Start gets F12.
  Expect("photo<-NumpadEnter", Assign(t, H(kPhoto), "NumpadEnter"), {{K(kStart), "F12"}, {H(kPhoto), "NumpadEnter"}},
         "", {});
}

static void assign_hotkey_refuses_mouse() {
  Group("assign_hotkey_refuses_mouse");
  const Tables t = Defaults();
  Expect("photo<-LMB", Assign(t, H(kPhoto), "LMB"), {}, "", {});
  // Rule 1 comes before rule 2: the menu row and a mouse button is refused without text.
  Expect("menu<-RMB", Assign(t, H(kMenu), "RMB"), {}, "", {});
  // A Keyboard row may take a mouse button: R-stick click (MMB) gets A's Space.
  Expect("A<-MMB", Assign(t, K(kA), "MMB"), {{K(kRsClick), "Space"}, {K(kA), "MMB"}}, "", {});
}

static void swap_never_hands_a_hotkey_a_mouse_button() {
  Group("swap_never_hands_a_hotkey_a_mouse_button");
  Tables t = Defaults();  // Keyboard RT holds LMB (its default)
  t.hotkey_keys[kMenu] = "M";
  Expect("RT<-F12", Assign(t, K(kRT), "F12"), {{H(kPhoto), ""}, {K(kRT), "F12"}}, "", {H(kPhoto)});
  // A Keyboard row that gets a mouse button by a swap keeps it: RT (LMB) gets LT's RMB.
  Expect("LT<-LMB", Assign(t, K(kLT), "LMB"), {{K(kRT), "RMB"}, {K(kLT), "LMB"}}, "", {});
}

static void menu_never_left_keyless() {
  Group("menu_never_left_keyless");
  Tables t = Defaults();
  t.hotkey_keys[kMenu] = "M";
  // Keyboard A (Space) <- M: allowed, the menu gets Space.
  Expect("A<-M", Assign(t, K(kA), "M"), {{H(kMenu), "Space"}, {K(kA), "M"}}, "", {});
  // Keyboard RT (LMB) <- M: the menu would get a mouse button.
  Expect("RT<-M", Assign(t, K(kRT), "M"), {}, "The menu needs a key: pick another key for RT.", {});
  // Clear on the menu row.
  Expect("menu<-none", Assign(t, H(kMenu), ""), {}, "The menu needs a key: pick another key for Open / close this menu.",
         {});
  const Tables d = Defaults();
  Expect("menu(Escape)<-none", Assign(d, H(kMenu), ""), {},
         "The menu needs a key: pick another key for Open / close this menu.", {});
  // A hotkey row taking the menu's key: the menu gets photo's F12; with photo at (none) it is refused, naming photo.
  Expect("photo<-Escape", Assign(d, H(kPhoto), "Escape"), {{H(kMenu), "F12"}, {H(kPhoto), "Escape"}}, "", {});
  Tables n = Defaults();
  n.hotkey_keys[kPhoto] = "";
  Expect("photo(none)<-Escape", Assign(n, H(kPhoto), "Escape"), {},
         "The menu needs a key: pick another key for Take a photo.", {});
}

static void guide_row_and_menu_row_never_share() {
  Group("guide_row_and_menu_row_never_share");
  const Tables t = Defaults();  // Guide "" (its default), menu Escape
  Expect("Guide(none)<-Escape", Assign(t, K(kGuide), "Escape"), {},
         "The menu needs a key: pick another key for Guide.", {});
  Tables g = Defaults();
  g.keyboard_keys[kGuide] = "G";
  Expect("Guide(G)<-Escape", Assign(g, K(kGuide), "Escape"), {{H(kMenu), "G"}, {K(kGuide), "Escape"}}, "", {});
}

static void assign_same_key_is_no_change() {
  Group("assign_same_key_is_no_change");
  const Tables t = Defaults();
  Expect("photo<-F12", Assign(t, H(kPhoto), "F12"), {}, "", {});
  Expect("A<-Space", Assign(t, K(kA), "Space"), {}, "", {});
  Expect("Start<-NumpadEnter", Assign(t, K(kStart), "NumpadEnter"), {}, "", {});  // one key, two names
  Expect("Guide<-none", Assign(t, K(kGuide), ""), {}, "", {});
  // A row past either table is no change (and no out-of-range read: the runner is built hardened).
  Expect("K99<-F1", Assign(t, K(99), "F1"), {}, "", {});
  Expect("H14<-F13", Assign(t, H(14), "F13"), {}, "", {});
}

static void clear_never_swaps() {
  Group("clear_never_swaps");
  Tables t = Defaults();  // Keyboard Guide "" (its default)
  t.hotkey_keys[kDiag] = "";
  Expect("photo<-none", Assign(t, H(kPhoto), ""), {{H(kPhoto), ""}}, "", {});
  Expect("A<-none", Assign(t, K(kA), ""), {{K(kA), ""}}, "", {});
}

static void reset_hotkeys_clears_keyboard_holders() {
  Group("reset_hotkeys_clears_keyboard_holders");
  Tables t = Defaults();
  // As Assign(B <- F11) and Assign(Y <- F7) leave them, and photo moved to F2.
  t.keyboard_keys[kB] = "F11";
  t.hotkey_keys[kFullscreen] = "Shift";
  t.keyboard_keys[kY] = "F7";
  t.hotkey_keys[kFps] = "E";
  t.hotkey_keys[kPhoto] = "F2";
  const Outcome o = ResetHotkeys(t);
  Expect("reset hotkeys", o,
         {{K(kB), ""}, {K(kY), ""}, {H(kFullscreen), "F11"}, {H(kPhoto), "F12"}, {H(kFps), "F7"}}, "",
         {K(kB), K(kY)});
  CHECK(ResetNote(t, o.cleared) == "Set to (none), its key is used by the reset: B, Y.");
  // Only B in the other table.
  Tables b = Defaults();
  b.keyboard_keys[kB] = "F11";
  b.hotkey_keys[kFullscreen] = "Shift";
  const Outcome ob = ResetHotkeys(b);
  Expect("reset hotkeys B", ob, {{K(kB), ""}, {H(kFullscreen), "F11"}}, "", {K(kB)});
  CHECK(ResetNote(b, ob.cleared) == "Set to (none), its key is used by the reset: B.");
  // At the defaults nothing changes.
  Expect("reset hotkeys at defaults", ResetHotkeys(Defaults()), {}, "", {});
  // The note sorts: Keyboard rows first, each table in its order.
  CHECK(ResetNote(t, {H(kPhoto), K(kY), H(kMenu)}) ==
        "Set to (none), its key is used by the reset: Y, Open / close this menu, Take a photo.");
  CHECK(ResetNote(t, {}).empty());
}

static void reset_keyboard_spares_the_menu() {
  Group("reset_keyboard_spares_the_menu");
  Tables t = Defaults();
  // As Assign(menu <- Space) leaves it (A got Escape), and Assign(photo <- R) (X got F12).
  t.hotkey_keys[kMenu] = "Space";
  t.keyboard_keys[kA] = "Escape";
  t.hotkey_keys[kPhoto] = "R";
  t.keyboard_keys[kX] = "F12";
  const Outcome o = ResetKeyboard(t, kKeyDefaults);
  // A is cleared because the menu holds Space (A's default): A gets (none), not Space, and the menu keeps Space.
  // X gets its R back, so photo (holding R) gets (none).
  Expect("reset keyboard", o, {{K(kA), ""}, {K(kX), "R"}, {H(kPhoto), ""}}, "", {K(kA), H(kPhoto)});
  CHECK(ResetNote(t, o.cleared) == "Set to (none), its key is used by the reset: A, Take a photo.");
  Expect("reset keyboard at defaults", ResetKeyboard(Defaults(), kKeyDefaults), {}, "", {});
  // S6 in a reset: a hotkey holding NumpadEnter holds Start's Return.
  Tables n = Defaults();
  n.hotkey_keys[kAudioMark] = "NumpadEnter";
  n.keyboard_keys[kStart] = "F8";
  Expect("reset keyboard alias", ResetKeyboard(n, kKeyDefaults), {{K(kStart), "Return"}, {H(kAudioMark), ""}}, "",
         {H(kAudioMark)});
}

static void saved_values_flat_and_table() {
  Group("saved_values_flat_and_table");
  std::vector<std::string> log;
  const std::vector<std::string> names = {"bind_doa4_photo", "bind_doa4_fps", "bind_doa4_menu"};
  const auto v = SavedValues("bind_doa4_photo = \"F2\"\nother_thing = \"X\"\n[bind]\ndoa4_fps = \"F5\"\n", names, &log);
  // Visit order: "bind" sorts before "bind_doa4_photo", so the [bind] table's value comes first.
  CHECK(v.size() == 2 && v[0].name == "bind_doa4_fps" && v[0].text == "F5" && v[1].name == "bind_doa4_photo" &&
        v[1].text == "F2");
  CHECK(log.empty());
  // A table two deep: [bind.doa4] menu -> bind_doa4_menu.
  const auto w = SavedValues("[bind.doa4]\nmenu = \"M\"\n", names, &log);
  CHECK(w.size() == 1 && w[0].name == "bind_doa4_menu" && w[0].text == "M");
  CHECK(log.empty());
}

static void saved_values_duplicate_last_wins() {
  Group("saved_values_duplicate_last_wins");
  std::vector<std::string> log;
  // The probe (task report): ApplyTomlTable visits [bind] doa4_fps (F5) before the top-level bind_doa4_fps (F2), so
  // the SDK kept F2; the app applies in the returned order and ends on F2 too.
  const auto v = SavedValues("bind_doa4_fps = \"F2\"\n[bind]\ndoa4_fps = \"F5\"\n", {"bind_doa4_fps"}, &log);
  CHECK(v.size() == 2 && v[0].name == "bind_doa4_fps" && v[0].text == "F5" && v[1].name == "bind_doa4_fps" &&
        v[1].text == "F2");
  CHECK(log.empty());
}

static void saved_values_non_string_as_text() {
  Group("saved_values_non_string_as_text");
  std::vector<std::string> log;
  const std::vector<std::string> names = {"bind_doa4_menu", "bind_doa4_fps", "bind_doa4_photo", "bind_doa4_diag",
                                          "bind_doa4_netstats"};
  const auto v = SavedValues(
      "bind_doa4_menu = 5\nbind_doa4_fps = true\nbind_doa4_photo = 1.5\nbind_doa4_diag = [1]\n"
      "bind_doa4_netstats = 1979-05-27\nunwanted = [2]\n",
      names, &log);
  // As cvar.cpp writes them: std::to_string for numbers, "true" / "false". Array and date skipped, one line each.
  CHECK(v.size() == 3 && v[0].name == "bind_doa4_fps" && v[0].text == "true" && v[1].name == "bind_doa4_menu" &&
        v[1].text == "5" && v[2].name == "bind_doa4_photo" && v[2].text == "1.500000");
  CHECK(log.size() == 2 && log[0] == "hotkeys: bind_doa4_diag is not a string, number or boolean: skipped" &&
        log[1] == "hotkeys: bind_doa4_netstats is not a string, number or boolean: skipped");
  log.clear();
  const auto f = SavedValues("[bind]\ndoa4_fps = false\n", names, &log);
  CHECK(f.size() == 1 && f[0].name == "bind_doa4_fps" && f[0].text == "false");
  CHECK(log.empty());
}

static void saved_values_parse_failure() {
  Group("saved_values_parse_failure");
  std::vector<std::string> log;
  const auto v = SavedValues("bind_doa4_menu = \"M\n", {"bind_doa4_menu"}, &log);
  CHECK(v.empty());
  CHECK(log.size() == 1 && log[0].rfind("hotkeys: the settings file does not parse: ", 0) == 0 &&
        log[0].size() > std::strlen("hotkeys: the settings file does not parse: "));
  CHECK(SavedValues("bind_doa4_menu = \"M\n", {"bind_doa4_menu"}, nullptr).empty());  // no log: no crash
  CHECK(SavedValues("", {"bind_doa4_menu"}, &log).empty() && log.size() == 1);        // an empty file parses
}

static void toml_sets_key_any_type() {
  Group("toml_sets_key_any_type");
  CHECK(TomlSetsKey("guide_button = false\n", "guide_button"));
  CHECK(!TomlSetsKey("guide_button = false\n", "absent"));
  CHECK(TomlSetsKey("[guide]\nbutton = 1\n", "guide_button"));
  CHECK(!TomlSetsKey("[guide]\nbutton = 1\n", "guide"));  // a table is no value the SDK applies
  CHECK(!TomlSetsKey("[guide]\nbutton = 1\n", "guide.button"));
  CHECK(TomlSetsKey("guide_button = [1, 2]\n", "guide_button"));
  CHECK(!TomlSetsKey("guide_button = \"x\n", "guide_button"));  // does not parse
}

static void menu_key_at_start() {
  Group("menu_key_at_start");
  std::string why = "stale";
  CHECK(MenuKeyAtStart("", FakeIsKeyName, &why) == "Escape");
  CHECK(why == "bind_doa4_menu is empty: the menu keeps Escape");
  CHECK(MenuKeyAtStart("LMB", FakeIsKeyName, &why) == "Escape");
  CHECK(why == "bind_doa4_menu \"LMB\" is a mouse button: the menu keeps Escape");
  CHECK(MenuKeyAtStart("NotAKey", FakeIsKeyName, &why) == "Escape");
  CHECK(why == "bind_doa4_menu \"NotAKey\" is not a key name: the menu keeps Escape");
  CHECK(MenuKeyAtStart("escape", FakeIsKeyName, &why) == "Escape");  // kKeyNames is case-sensitive
  CHECK(why == "bind_doa4_menu \"escape\" is not a key name: the menu keeps Escape");
  CHECK(MenuKeyAtStart("M", FakeIsKeyName, &why) == "M");
  CHECK(why.empty());
  why = "stale";
  CHECK(MenuKeyAtStart("F13", FakeIsKeyName, &why) == "F13");  // kKeyNames names F13
  CHECK(why.empty());
  CHECK(MenuKeyAtStart("Backtick", FakeIsKeyName, nullptr) == "Backtick");
  CHECK(MenuKeyAtStart("RMB", FakeIsKeyName, nullptr) == "Escape");
}

static void key_texts() {
  Group("key_texts");
  CHECK(KeyText("Escape") == "Esc");
  CHECK(KeyText("F7") == "F7");
  CHECK(KeyText("escape") == "escape");
  CHECK(KeyText("") == "");
  CHECK(WithKey("Close", "Escape") == "Close (Esc)");
  CHECK(WithKey("Close", "") == "Close");
  CHECK(WithKey("Show FPS over the game", "F7") == "Show FPS over the game (F7)");
  CHECK(WithKey("Show ping and input delay over the game", "F9") == "Show ping and input delay over the game (F9)");
  CHECK(PhotoNote("F12") == std::string("Press F12 anywhere in the game.") + kPhotoRest);
  CHECK(PhotoNote("Escape") == std::string("Press Esc anywhere in the game.") + kPhotoRest);
  CHECK(PhotoNote("") ==
        std::string("Set a key for \"Take a photo\" in Controls > Hotkeys, then press it anywhere in the game.") +
            kPhotoRest);
}

// A fake of the app's key code (ParseVirtualKey, nothing for kNone) for SameKey: kKeyNames maps "NumpadEnter" and
// "Return" to one key (kReturn, sdk-hk src/ui/keybinds.cpp); the codes are the Windows VK values. Any other name is no key.
std::optional<int> FakeKeyCode(std::string_view name) {
  if (name == "Return" || name == "NumpadEnter") return 0x0D;
  if (name == "F7") return 0x76;
  if (name == "F11") return 0x7A;
  return std::nullopt;
}

// HK19: two names are one key only when both are keys with one code; otherwise only the same text is the same key.
static void same_key_hk19() {
  Group("same_key_hk19");
  CHECK(SameKey("NumpadEnter", "Return", FakeKeyCode));  // one key, two names: NOT string equality
  CHECK(SameKey("F11", "F11", FakeKeyCode));
  CHECK(!SameKey("F11", "F7", FakeKeyCode));
  CHECK(!SameKey("Foo", "Bar", FakeKeyCode));  // two unknown names are two keys: NOT key_code(a) == key_code(b)
  CHECK(SameKey("Foo", "Foo", FakeKeyCode));
  CHECK(!SameKey("Foo", "", FakeKeyCode));
  CHECK(!SameKey("", "F11", FakeKeyCode));
  CHECK(SameKey("", "", FakeKeyCode));
  // Through Assign: a hand-edited unknown name on one row is not swapped by an assignment of another unknown name.
  Tables t = Defaults();
  t.same_key = [](std::string_view a, std::string_view b) { return SameKey(a, b, FakeKeyCode); };
  t.hotkey_keys[kDiag] = "Foo";
  Expect("unknown names", Assign(t, H(kDebug), "Bar"), {{H(kDebug), "Bar"}}, "", {});
}

// HK28: the typing gate swallows an auto-repeat of the fullscreen hotkey's key, and nothing else.
static void fullscreen_repeat_hk28() {
  Group("fullscreen_repeat_hk28");
  const auto event_is = [](std::string_view key) {
    return [key](std::string_view name) { return name == key; };
  };
  CHECK(IsFullscreenRepeat("F11", true, event_is("F11")));    // a repeat of the bound key: swallowed
  CHECK(!IsFullscreenRepeat("F11", false, event_is("F11")));  // the first press: passes (the bind fires once)
  CHECK(!IsFullscreenRepeat("F11", true, event_is("F7")));    // a repeat of another key: passes
  CHECK(IsFullscreenRepeat("F5", true, event_is("F5")));      // a rebind is followed
  CHECK(!IsFullscreenRepeat("F5", true, event_is("F11")));
  // Bind "" = (none): nothing swallowed, even for an event whose key a naive match calls "" (a key the SDK cannot name:
  // ParseVirtualKey("") is kNone, so ParseVirtualKey(bind) == e.virtual_key() holds for an event with no key).
  CHECK(!IsFullscreenRepeat("", true, event_is("")));
  CHECK(!IsFullscreenRepeat("", false, event_is("")));
}

// HK35 (Task 6c): the typing gate's whole decision. 1. text input active, the SDK console open and the event's key the
// console's bound key: passes (the binds close the console); 2. otherwise text input active: swallowed; 3. otherwise
// HK28's fullscreen repeat rule. `sdk_is` fakes the app's matcher (ParseVirtualKey(name) not kNone and equal to the
// event's key): names map to Windows VK codes, any other name and an event the SDK cannot name are kNone.
static void gate_swallows_hk35() {
  Group("gate_swallows_hk35");
  const auto vk = [](std::string_view name) -> std::optional<int> {
    if (name == "Backtick") return 0xC0;
    if (name == "F2") return 0x71;
    if (name == "F7") return 0x76;
    if (name == "F11") return 0x7A;
    if (name == "Escape") return 0x1B;
    if (name == "M") return 0x4D;
    return std::nullopt;
  };
  const auto sdk_is = [vk](std::string_view event) {
    return [vk, event](std::string_view name) {
      const std::optional<int> a = vk(name), b = vk(event);
      return a.has_value() && b.has_value() && *a == *b;
    };
  };
  const auto event_is = [](std::string_view key) {  // the naive match: "" equals an event with no name
    return [key](std::string_view name) { return name == key; };
  };
  CHECK(kConsole == 10 && std::strcmp(kHotkeys[kConsole].cvar, "bind_console") == 0);
  // Rule 1: the console's key, typing in the open console: passes, so the binds (z 0) close it.
  CHECK(!GateSwallows(true, true, "Backtick", "F11", false, sdk_is("Backtick")));
  CHECK(!GateSwallows(true, true, "Backtick", "F11", true, sdk_is("Backtick")));  // a held key: the binds eat repeats
  CHECK(!GateSwallows(true, true, "F2", "F11", false, sdk_is("F2")));             // a rebind is followed
  CHECK(GateSwallows(true, true, "F2", "F11", false, sdk_is("Backtick")));        // and the old key only types
  // Rule 1 needs the console open: a Backtick typed in the Esc menu's field (console closed) only types.
  CHECK(GateSwallows(true, false, "Backtick", "F11", false, sdk_is("Backtick")));
  // Rule 1 is the console's key only: every other key typed in the open console is swallowed, bound or not.
  CHECK(GateSwallows(true, true, "Backtick", "F11", false, sdk_is("M")));       // a letter
  CHECK(GateSwallows(true, true, "Backtick", "F11", false, sdk_is("Escape")));  // the menu's key
  CHECK(GateSwallows(true, true, "Backtick", "F11", false, sdk_is("F11")));     // the fullscreen key
  CHECK(GateSwallows(true, true, "Backtick", "F11", true, sdk_is("F11")));      // and its repeat
  CHECK(GateSwallows(true, true, "Backtick", "F11", false, sdk_is("F7")));      // another hotkey's key
  // A cleared console bind never matches: "" against an event the SDK cannot name (a naive match calls them equal).
  CHECK(GateSwallows(true, true, "", "F11", false, event_is("")));
  CHECK(GateSwallows(true, true, "", "F11", true, event_is("")));
  // An unknown name: refused by the app's matcher (its kNone test), as the fake models; a contract row, no mutant of
  // GateSwallows reaches it.
  CHECK(GateSwallows(true, true, "Foo", "F11", false, sdk_is("Foo")));
  CHECK(GateSwallows(true, true, "Backtick", "F11", false, nullptr));  // no matcher: nothing matches, no throw
  // The rules' order on a hand-edited file giving the console and fullscreen one key: typing in the open console, a
  // repeat of that key passes by rule 1 (rule 3 is not reached while typing). The binds then eat the repeat (6b).
  CHECK(!GateSwallows(true, true, "F11", "F11", true, sdk_is("F11")));
  // No text input: rule 1 is not asked; the console's key passes to the binds, open or closed, as before 6c.
  CHECK(!GateSwallows(false, true, "Backtick", "F11", false, sdk_is("Backtick")));
  CHECK(!GateSwallows(false, false, "Backtick", "F11", false, sdk_is("Backtick")));
  // The console open without a text field (focus clicked away): other keys reach the binds, the open console is no field.
  CHECK(!GateSwallows(false, true, "Backtick", "F11", false, sdk_is("F11")));
  // Rule 3 (HK28) unchanged, console open or closed.
  CHECK(GateSwallows(false, false, "Backtick", "F11", true, sdk_is("F11")));
  CHECK(GateSwallows(false, true, "Backtick", "F11", true, sdk_is("F11")));
  CHECK(!GateSwallows(false, false, "Backtick", "F11", false, sdk_is("F11")));
  CHECK(!GateSwallows(false, false, "Backtick", "F11", true, sdk_is("F7")));
  CHECK(GateSwallows(false, false, "Backtick", "F5", true, event_is("F5")));
  CHECK(!GateSwallows(false, false, "Backtick", "", true, event_is("")));
}

static void menu_needs_key_text() {
  Group("menu_needs_key_text");
  CHECK(MenuNeedsKeyText("Take a photo") == "The menu needs a key: pick another key for Take a photo.");
  CHECK(MenuNeedsKeyText("LT") == "The menu needs a key: pick another key for LT.");
}

// HK31, re-derived for fix 1 (I1): the rows of the old group with a saved Start (the file sets keybind_start), whose
// answers the new rule keeps, plus the same rows unsaved where rule 4 or 2 decides.
static void start_takes_return_hk31() {
  Group("start_takes_return_hk31");
  const std::string saved_escape = "keybind_start = \"Escape\"\n", saved_return = "keybind_start = \"Return\"\n";
  const std::string saved_space = "keybind_start = \"Space\"\n";
  CHECK(StartTakesReturn(saved_escape, "Escape", "Escape"));   // the menu is on Escape: Start moves to Return
  CHECK(!StartTakesReturn(saved_escape, "Return", "Escape"));  // the menu moved to Return (a swap gave Start Escape)
  CHECK(!StartTakesReturn(saved_return, "Escape", "Return"));  // Start is already elsewhere: kept
  CHECK(!StartTakesReturn(saved_escape, "", "Escape"));        // no menu key (impossible by K2), Start saved: kept
  CHECK(StartTakesReturn("", "", "Escape"));                   // ... Start unsaved: rule 4 moves it
  CHECK(!StartTakesReturn(saved_space, "F1", "Space"));
  CHECK(!StartTakesReturn("", "F1", "Space"));  // rule 1 before rule 4: a Start that is not Escape never moves
}

// Fix 1 (I1): the app's flow at start. keybind_start's value is what the SDK applied from the file (its default
// "Escape" when the file does not set it), and the rule gets the file's text: per provenance (absent, saved "Escape",
// saved another key), each with the menu on Escape and on F1, then the menu on Return (L248, K5).
static bool StartMoves(const std::string& toml, std::string_view menu) {
  std::vector<std::string> log;
  const std::vector<SavedValue> v = SavedValues(toml, {"keybind_start"}, &log);
  const std::string start = v.empty() ? "Escape" : v.back().text;
  return StartTakesReturn(toml, menu, start, FakeSameKey);
}

static void start_takes_return_i1() {
  Group("start_takes_return_i1");
  // Start absent from the file: the SDK default Escape is no player's choice; Return whatever the menu key is.
  CHECK(StartMoves("", "Escape"));                           // no file
  CHECK(StartMoves("", "F1"));                               // I1's case: no file, menu moved to F1 (hand edit)
  CHECK(StartMoves("bind_doa4_menu = \"F1\"\n", "F1"));      // I1's case: the menu saved on F1, Start never saved
  CHECK(StartMoves("bind_doa4_menu = \"F1\"\n", "Escape"));  // (the menu fell back to Escape, K2)
  CHECK(StartMoves("keybind_a = \"Space\"\n", "Escape"));    // another keybind_* saved: Start still absent
  CHECK(StartMoves("keybind_a = \"Space\"\n", "F1"));
  CHECK(StartMoves("bind_doa4_menu = \"F1\"\nkeybind_start = \"x\n", "F1"));  // does not parse: nothing set (SDK)
  // Start saved as "Escape".
  CHECK(StartMoves("keybind_start = \"Escape\"\n", "Escape"));  // today's case: the menu holds Escape
  CHECK(!StartMoves("bind_doa4_menu = \"F1\"\nkeybind_start = \"Escape\"\n", "F1"));  // a swap gave Start Escape
  CHECK(!StartMoves("[keybind]\nstart = \"Escape\"\n", "F1"));  // saved inside a table (ApplyTomlTable's keybind_start)
  // Start saved as another key: never moved.
  CHECK(!StartMoves("keybind_start = \"Space\"\n", "Escape"));
  CHECK(!StartMoves("keybind_start = \"Space\"\n", "F1"));
  CHECK(!StartMoves("keybind_start = \"Return\"\n", "F1"));
  CHECK(!StartMoves("keybind_start = \"\"\n", "Escape"));  // (none), as Reset keyboard saves it beside a menu on Return
  CHECK(!StartMoves("keybind_start = \"\"\n", "F1"));
  // The menu on Return (L248): K5, the menu keeps its key; Start keeps Escape, which the menu no longer holds.
  CHECK(!StartMoves("", "Return"));
  CHECK(!StartMoves("bind_doa4_menu = \"Return\"\n", "Return"));
  CHECK(!StartMoves("bind_doa4_menu = \"NumpadEnter\"\n", "NumpadEnter"));  // one key with Return (same_key)
  CHECK(!StartMoves("keybind_start = \"Escape\"\n", "Return"));
  // Without same_key the rule compares text: NumpadEnter is then another key (the app always passes same_key).
  CHECK(StartTakesReturn("", "NumpadEnter", "Escape"));
}

// Fix 1 (M1): a hand-edited menu key that another bind holds falls back to Escape, with one log line naming it.
static void menu_key_at_start_m1() {
  Group("menu_key_at_start_m1");
  std::vector<std::pair<std::string, std::string>> others;
  for (size_t i = 1; i < kHotkeys.size(); ++i) others.emplace_back(kHotkeys[i].cvar, kHotkeys[i].default_key);
  std::string why = "stale";
  CHECK(MenuKeyAtStart("F7", FakeIsKeyName, &why, others, FakeSameKey) == "Escape");  // fps holds F7 (M1's case)
  CHECK(why == "bind_doa4_menu \"F7\" is also bind_doa4_fps's key: the menu keeps Escape");
  CHECK(MenuKeyAtStart("Backtick", FakeIsKeyName, &why, others, FakeSameKey) == "Escape");  // the last row: console
  CHECK(why == "bind_doa4_menu \"Backtick\" is also bind_console's key: the menu keeps Escape");
  CHECK(MenuKeyAtStart("F11", FakeIsKeyName, &why, others, FakeSameKey) == "Escape");  // the second row: fullscreen
  CHECK(why == "bind_doa4_menu \"F11\" is also bind_doa4_fullscreen's key: the menu keeps Escape");
  why = "stale";
  CHECK(MenuKeyAtStart("F13", FakeIsKeyName, &why, others, FakeSameKey) == "F13");  // a free key is kept
  CHECK(why.empty());
  CHECK(MenuKeyAtStart("F2", FakeIsKeyName, &why, others, FakeSameKey) == "Escape");  // frame data holds F2
  CHECK(why == "bind_doa4_menu \"F2\" is also bind_doa4_frame_data's key: the menu keeps Escape");
  // the fps row moved off F7 (its own saved value, applied before the menu's): F7 is free
  std::vector<std::pair<std::string, std::string>> moved = others;
  moved[kFps - 1].second = "F13";
  CHECK(MenuKeyAtStart("F7", FakeIsKeyName, &why, moved, FakeSameKey) == "F7");
  CHECK(why.empty());
  CHECK(MenuKeyAtStart("F13", FakeIsKeyName, &why, moved, FakeSameKey) == "Escape");
  CHECK(why == "bind_doa4_menu \"F13\" is also bind_doa4_fps's key: the menu keeps Escape");
  // one key under two names (same_key): NumpadEnter is Return
  moved[kFps - 1].second = "Return";
  CHECK(MenuKeyAtStart("NumpadEnter", FakeIsKeyName, &why, moved, FakeSameKey) == "Escape");
  CHECK(why == "bind_doa4_menu \"NumpadEnter\" is also bind_doa4_fps's key: the menu keeps Escape");
  // a cleared row ("") holds no key
  moved[kFps - 1].second = "";
  CHECK(MenuKeyAtStart("F7", FakeIsKeyName, &why, moved, FakeSameKey) == "F7");
  // the earlier tests come first: an empty or mouse value keeps its own reason
  CHECK(MenuKeyAtStart("LMB", FakeIsKeyName, &why, {{"bind_doa4_fps", "LMB"}}, FakeSameKey) == "Escape");
  CHECK(why == "bind_doa4_menu \"LMB\" is a mouse button: the menu keeps Escape");
  // no others given: as before
  CHECK(MenuKeyAtStart("F7", FakeIsKeyName, &why) == "F7");
}

// Fix 1 (M4): a multi-change apply whose save fails part way undoes what it applied, so no row holds another's key.
namespace m4 {
struct Store {
  Tables t;      // the rows' keys in force (the cvars), from `before`
  int calls = 0;
  std::vector<int> fail_on;  // 1-based calls whose save fails (the set has already held, as SetAndSave)
  std::vector<std::string> log;
  bool Apply(const Change& c) {
    ++calls;
    (c.row.table == Table::kKeyboard ? t.keyboard_keys[c.row.row] : t.hotkey_keys[c.row.row]) = c.key;
    log.push_back(Spell(c.row) + "=" + c.key);
    return std::find(fail_on.begin(), fail_on.end(), calls) == fail_on.end();
  }
};
// Whether any two rows (both tables) hold one non-empty key.
bool AnyDuplicate(const Tables& t) {
  std::vector<std::string> keys = t.keyboard_keys;
  keys.insert(keys.end(), t.hotkey_keys.begin(), t.hotkey_keys.end());
  for (size_t i = 0; i < keys.size(); ++i) {
    for (size_t j = i + 1; j < keys.size(); ++j) {
      if (!keys[i].empty() && FakeSameKey(keys[i], keys[j])) return true;
    }
  }
  return false;
}
void PrintLog(const Store& s) {
  std::printf("  calls:");
  for (const std::string& l : s.log) std::printf(" %s", l.c_str());
  std::printf("\n");
}
}  // namespace m4

static void apply_all_or_undo_m4() {
  Group("apply_all_or_undo_m4");
  using m4::Store;
  const Tables before = Defaults();
  CHECK(!m4::AnyDuplicate(before));  // precondition: the defaults hold no key twice
  // Take a photo gets F7: Show frames per second gets F12 first, the assigned row last (a swap of two changes).
  const Outcome swap = Assign(before, H(kFps), "F12");
  CHECK(swap.changes == (std::vector<Change>{{H(kPhoto), "F7"}, {H(kFps), "F12"}}));
  {  // all saved: both in force
    Store s{before};
    const ApplyResult r = ApplyAllOrUndo(before, swap.changes, [&](const Change& c) { return s.Apply(c); });
    CHECK(!r.failed && !r.undo_failed);
    CHECK(s.t.hotkey_keys[kPhoto] == "F7" && s.t.hotkey_keys[kFps] == "F12");
    CHECK(s.calls == 2 && !m4::AnyDuplicate(s.t));
  }
  {  // the 2nd save fails: the 2nd (its set held) and the 1st are undone, last first
    Store s{before, 0, {2}};
    const ApplyResult r = ApplyAllOrUndo(before, swap.changes, [&](const Change& c) { return s.Apply(c); });
    CHECK(r.failed == std::optional<size_t>(1) && !r.undo_failed);
    CHECK(s.t.hotkey_keys == before.hotkey_keys && s.t.keyboard_keys == before.keyboard_keys);
    CHECK(!m4::AnyDuplicate(s.t));
    CHECK(s.log == (std::vector<std::string>{"H2=F7", "H3=F12", "H3=F7", "H2=F12"}));
    if (s.log.size() != 4) m4::PrintLog(s);
  }
  {  // the 1st save fails: only it is undone; the 2nd is never applied
    Store s{before, 0, {1}};
    const ApplyResult r = ApplyAllOrUndo(before, swap.changes, [&](const Change& c) { return s.Apply(c); });
    CHECK(r.failed == std::optional<size_t>(0) && !r.undo_failed);
    CHECK(s.log == (std::vector<std::string>{"H2=F7", "H2=F12"}));
    CHECK(!m4::AnyDuplicate(s.t));
  }
  // A reset with three changes: three hotkeys moved off their defaults and back; the 2nd save fails, the 3rd never runs.
  Tables moved = before;
  moved.hotkey_keys[kFullscreen] = "F13";
  moved.hotkey_keys[kPhoto] = "F2";
  moved.hotkey_keys[kFps] = "F5";
  const Outcome reset = ResetHotkeys(moved);
  CHECK(reset.changes == (std::vector<Change>{{H(kFullscreen), "F11"}, {H(kPhoto), "F12"}, {H(kFps), "F7"}}));
  {
    Store s{moved, 0, {2}};
    const ApplyResult r = ApplyAllOrUndo(moved, reset.changes, [&](const Change& c) { return s.Apply(c); });
    CHECK(r.failed == std::optional<size_t>(1) && !r.undo_failed);
    CHECK(s.t.hotkey_keys == moved.hotkey_keys);
    CHECK(s.log == (std::vector<std::string>{"H1=F11", "H2=F12", "H2=F2", "H1=F13"}));
  }
  {  // an undo fails too: reported, and the undo goes on to the first change
    Store s{before, 0, {2, 3}};
    const ApplyResult r = ApplyAllOrUndo(before, swap.changes, [&](const Change& c) { return s.Apply(c); });
    CHECK(r.failed == std::optional<size_t>(1) && r.undo_failed);
    CHECK(s.log == (std::vector<std::string>{"H2=F7", "H3=F12", "H3=F7", "H2=F12"}));
  }
  {  // no changes: nothing applied
    Store s{before};
    const ApplyResult r = ApplyAllOrUndo(before, {}, [&](const Change& c) { return s.Apply(c); });
    CHECK(!r.failed && !r.undo_failed && s.calls == 0);
  }
}

// HK49: `<bind name>@<frame>` items, comma-separated (plan run P2 / amendment S10 press one bind twice).
static void parse_test_hotkey_hk49() {
  Group("parse_test_hotkey_hk49");
  using V = std::vector<HotkeyPress>;
  CHECK(ParseTestHotkey("bind_doa4_fullscreen@1200") == std::optional<V>(V{{"bind_doa4_fullscreen", 1200}}));
  CHECK(ParseTestHotkey("bind_doa4_fullscreen@1200,bind_doa4_fullscreen@1260") ==
        std::optional<V>(V{{"bind_doa4_fullscreen", 1200}, {"bind_doa4_fullscreen", 1260}}));
  CHECK(ParseTestHotkey("bind_doa4_fps@0,bind_doa4_menu@7") ==
        std::optional<V>(V{{"bind_doa4_fps", 0}, {"bind_doa4_menu", 7}}));
  CHECK(ParseTestHotkey("x@2147483647") == std::optional<V>(V{{"x", 2147483647}}));
  // an unknown name parses: the app refuses it by name
  CHECK(ParseTestHotkey("bind_settings@5") == std::optional<V>(V{{"bind_settings", 5}}));
  for (const char* bad : {"", "bind_doa4_fps", "@5", "bind_doa4_fps@", "bind_doa4_fps@-1", "bind_doa4_fps@+1",
                          "bind_doa4_fps@ 1", "bind_doa4_fps @1", "bind_doa4_fps@1 ", "bind_doa4_fps@1.5",
                          "a@b@1", "bind_doa4_fps@1,", ",bind_doa4_fps@1", "bind_doa4_fps@1,,x@2",
                          "bind_doa4_fps@2147483648", "bind_doa4_fps@0x10"}) {
    if (ParseTestHotkey(bad)) std::printf("  accepted: \"%s\"\n", bad);
    CHECK(!ParseTestHotkey(bad));
  }
}

// Amendment B2: the quoted form writes a TOML string and sets the cvar without the quotes.
static void parse_test_menu_save_b2() {
  Group("parse_test_menu_save_b2");
  using M = std::optional<MenuSaveSwitch>;
  CHECK(ParseTestMenuSave("keybind_a=\"F2\"") == M(MenuSaveSwitch{"keybind_a", "F2", "\"F2\""}));
  CHECK(ParseTestMenuSave("keybind_a=F2") == M(MenuSaveSwitch{"keybind_a", "F2", "F2"}));
  CHECK(ParseTestMenuSave("mnk_mode=true") == M(MenuSaveSwitch{"mnk_mode", "true", "true"}));
  CHECK(ParseTestMenuSave("pad_remap_p1=\"\"") == M(MenuSaveSwitch{"pad_remap_p1", "", "\"\""}));
  CHECK(ParseTestMenuSave("x=") == M(MenuSaveSwitch{"x", "", ""}));  // unquoted, as before
  CHECK(ParseTestMenuSave("x=a=b") == M(MenuSaveSwitch{"x", "a=b", "a=b"}));  // split at the first '='
  CHECK(ParseTestMenuSave("x=\"a=b\"") == M(MenuSaveSwitch{"x", "a=b", "\"a=b\""}));
  CHECK(ParseTestMenuSave("x=F2\"") == M(MenuSaveSwitch{"x", "F2\"", "F2\""}));  // not starting with '"': as given
  for (const char* bad : {"", "keybind_a", "=F2", "=\"F2\"", "keybind_a=\"F2", "keybind_a=\"", "keybind_a=\"F2\" "}) {
    if (ParseTestMenuSave(bad)) std::printf("  accepted: \"%s\"\n", bad);
    CHECK(!ParseTestMenuSave(bad));
  }
}

// Issue #56: SDK 0.13 Keyboard defaults include comma-separated pairs (e.g. "Z,Tab", "Semicolon,Space").
// Assigning a key held in another Keyboard row's comma-separated list strips it from that list so no key fires twice.
static void multi_key_list_conflicts_issue56() {
  Group("multi_key_list_conflicts_issue56");
  Tables t = Defaults();
  t.keyboard_keys[kA] = "Semicolon,Space";
  t.keyboard_keys[kBack] = "Z,Tab";

  // Assigning A -> Z strips Z from Back ("Z,Tab" -> "Tab") and gives A "Z".
  Expect("A->Z strips Back", Assign(t, K(kA), "Z"), {{K(kBack), "Tab"}, {K(kA), "Z"}}, "", {});

  // Assigning A -> Space (which A already contains in its pair) replaces A with single "Space".
  Expect("A->Space narrows A", Assign(t, K(kA), "Space"), {{K(kA), "Space"}}, "", {});

  // Assigning A -> F12 (held by Photo hotkey) gives Photo the first usable single key from A's pair ("Semicolon").
  Expect("A->F12 hands hotkey first key", Assign(t, K(kA), "F12"),
         {{H(kPhoto), "Semicolon"}, {K(kA), "F12"}}, "", {});

  // ResetHotkeys strips colliding default hotkey keys out of a multi-key Keyboard row without clearing the rest.
  Tables t2 = Defaults();
  t2.keyboard_keys[kBack] = "F12,Tab";
  t2.hotkey_keys[kPhoto] = "F2";
  Expect("ResetHotkeys strips F12 from Back", ResetHotkeys(t2),
         {{K(kBack), "Tab"}, {H(kPhoto), "F12"}}, "", {});

  // ResetKeyboard spares the menu key inside a multi-key default and clears non-menu hotkeys colliding with either key.
  Tables t3 = Defaults();
  t3.hotkey_keys[kMenu] = "Z";
  t3.hotkey_keys[kPhoto] = "Tab";
  std::vector<std::string> defs = kKeyDefaults;
  defs[kBack] = "Z,Tab";
  t3.keyboard_keys[kBack] = "RShift";
  Expect("ResetKeyboard strips menu key and clears colliding hotkey", ResetKeyboard(t3, defs),
         {{K(kBack), "Tab"}, {H(kPhoto), ""}}, "", {H(kPhoto)});
}

int main(int argc, char** argv) {
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "-v") == 0) g_verbose = true;
  }
  table_order_and_defaults();
  assign_swaps_within_hotkeys();
  assign_swaps_across_tables();
  assign_hotkey_refuses_mouse();
  swap_never_hands_a_hotkey_a_mouse_button();
  menu_never_left_keyless();
  guide_row_and_menu_row_never_share();
  assign_same_key_is_no_change();
  clear_never_swaps();
  reset_hotkeys_clears_keyboard_holders();
  reset_keyboard_spares_the_menu();
  saved_values_flat_and_table();
  saved_values_duplicate_last_wins();
  saved_values_non_string_as_text();
  saved_values_parse_failure();
  toml_sets_key_any_type();
  menu_key_at_start();
  key_texts();
  same_key_hk19();
  fullscreen_repeat_hk28();
  gate_swallows_hk35();
  menu_needs_key_text();
  start_takes_return_hk31();
  start_takes_return_i1();
  menu_key_at_start_m1();
  apply_all_or_undo_m4();
  parse_test_hotkey_hk49();
  parse_test_menu_save_b2();
  multi_key_list_conflicts_issue56();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
