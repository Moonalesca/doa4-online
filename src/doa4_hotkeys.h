// The Esc menu's Hotkeys table, apart from the app: which key each hotkey row holds, how an assignment swaps keys
// across the Hotkeys and Keyboard (keyboard-as-controller) tables, the two resets, the saved values the app applies
// again after the SDK's binds load, and the texts that show a hotkey's key. No SDK, no ImGui; host-tested
// (tests/host/hotkeys_host_test.cpp).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace doa4::hotkeys {

struct Hotkey {
  const char* cvar;
  const char* label;
  const char* default_key;
};

// The rows in the menu's order. kMenu, kFullscreen, kPhoto, kFps, kNetStats and kConsole name the rows other code reads.
extern const std::array<Hotkey, 10> kHotkeys;
constexpr size_t kMenu = 0, kFullscreen = 1, kPhoto = 2, kFps = 3, kNetStats = 4, kConsole = 9;

// The mouse names of the SDK's kKeyNames (src/ui/keybinds.cpp): "LMB", "RMB", "MMB". Binds fire on key events only.
bool IsMouseKey(std::string_view key);

enum class Table { kKeyboard, kHotkeys };
struct RowRef {
  Table table;
  size_t row;
  friend bool operator==(const RowRef&, const RowRef&) = default;
};

struct Tables {
  std::vector<std::string> keyboard_keys, keyboard_labels;  // the menu's kKeyRows order
  std::vector<std::string> hotkey_keys;                     // kHotkeys order
  // Whether two key names are one key (the SDK's "NumpadEnter" is "Return"). The app passes ParseVirtualKey(a) ==
  // ParseVirtualKey(b) for non-empty names and string equality otherwise. Empty: string equality.
  std::function<bool(std::string_view, std::string_view)> same_key;
};

struct Change {
  RowRef row;
  std::string key;  // "" = (none)
  friend bool operator==(const Change&, const Change&) = default;
};

// changes: in the order to apply (Keyboard rows first, then hotkey rows, each in table order; an assignment's own row
// last). refusal: the red status line, or "" (a refused mouse button for a hotkey row has no text: the listen already
// cancelled). cleared: the rows set to (none) because of the rules below, in table order, Keyboard rows first.
struct Outcome {
  std::vector<Change> changes;
  std::string refusal;
  std::vector<RowRef> cleared;
};

// Gives `target` the key `key` ("" = Clear). Checked in this order:
// 1. A hotkey row and a mouse key: refused, no changes, no text.
// 2. The menu row and "": refused with the menu text naming the menu row.
// 3. `key` is the target's current key: no changes.
// 4. If `key` is "", no other row changes. Otherwise every other row (either table) holding `key` gets the target's
//    previous key; a hotkey row that would get a mouse key gets "" instead (listed in `cleared`); if the menu row
//    would get "" or a mouse key, the whole assignment is refused with the menu text naming the target row.
// 5. The target gets `key`.
Outcome Assign(const Tables& t, RowRef target, std::string_view key);
// Every hotkey row to its default; each Keyboard row holding a restored key gets "" (cleared).
Outcome ResetHotkeys(const Tables& t);
// Every Keyboard row to its default (`keyboard_defaults` in kKeyRows order, with the app's Start change: Escape is
// already Return); each hotkey row holding a restored key gets "" (cleared), except the menu row: then that Keyboard
// row gets "" instead (cleared).
Outcome ResetKeyboard(const Tables& t, const std::vector<std::string>& keyboard_defaults);
// "Set to (none), its key is used by the reset: <label>, <label>." in table order, Keyboard rows first; "" when none.
std::string ResetNote(const Tables& t, const std::vector<RowRef>& cleared);

struct SavedValue {
  std::string name, text;
};
// The values of `names` in a settings file, flattened like the SDK's ApplyTomlTable (src/core/cvar.cpp: a top-level
// key is its own name, a key inside [table] is table_key) and as the text the SDK would apply: a string as written,
// a boolean "true" / "false", an integer and a float by std::to_string. Returned in the order ApplyTomlTable visits
// them (toml++'s tables are sorted maps: per level by key, a sub-table where its key sorts), so the later of two
// values for one name is the one the SDK kept. A wanted name of another type (array, date, time) is skipped with one
// line in *log; a file that does not parse gives nothing and one line in *log.
std::vector<SavedValue> SavedValues(std::string_view toml_text, const std::vector<std::string>& names,
                                    std::vector<std::string>* log);
// Whether the file sets `name` (any type, the same flattening). False for a file that does not parse.
bool TomlSetsKey(std::string_view toml_text, std::string_view name);

// The menu's key at start: `saved` if it is non-empty, a key name and not a mouse button; else "Escape" and *why
// says which test failed (*why is "" when `saved` is kept).
std::string MenuKeyAtStart(std::string_view saved, const std::function<bool(std::string_view)>& is_key_name,
                           std::string* why);

// HK19, the app's Tables::same_key: `key_code(name)` is a key name's key (the app: ParseVirtualKey), or nothing for a
// name that is no key (unknown, or ""). Two names are one key when both are keys with one code; when either is no key,
// only when they are the same text, so two different unknown names from a hand-edited file are two keys.
bool SameKey(std::string_view a, std::string_view b,
             const std::function<std::optional<int>(std::string_view)>& key_code);

// HK28, the typing gate's second rule: whether a key-down is an auto-repeat (`repeat`: the event's prev_state) of the
// key bind_doa4_fullscreen holds (`fullscreen_key`, read at each event so a rebind is followed; "" = no key: nothing is
// swallowed). `is_event_key(name)` answers whether the event's key is the key `name` names.
bool IsFullscreenRepeat(std::string_view fullscreen_key, bool repeat,
                        const std::function<bool(std::string_view)>& is_event_key);

// HK35, the typing gate's whole decision for a key-down: whether it is marked handled. In order:
// 1. `text_input_active` (an ImGui text field has the keyboard) and `console_open` (the SDK console) and the event's
//    key is `console_key` (bind_console's key, read at each event; "" = no key never matches): false, so the binds
//    close the console even while its command field has the keyboard.
// 2. Otherwise `text_input_active`: true (keys only type).
// 3. Otherwise IsFullscreenRepeat(fullscreen_key, repeat, is_event_key).
// `is_event_key(name)` answers whether the event's key is the key `name` names (the app: the SDK's own match, so an
// unknown name is no key); empty: nothing matches.
bool GateSwallows(bool text_input_active, bool console_open, std::string_view console_key,
                  std::string_view fullscreen_key, bool repeat,
                  const std::function<bool(std::string_view)>& is_event_key);

// HK31, the app's start-up Start change: whether keybind_start (`start_key`, as saved) is set to "Return" in memory.
// Only when it is "Escape" and the menu's key, as resolved after the saved hotkeys are applied (`menu_key`), is
// "Escape" too; otherwise Start stays as saved (a swap may have given Start the menu's old Escape).
bool StartTakesReturn(std::string_view menu_key, std::string_view start_key);

// The test switch DOA4_TEST_HOTKEY (HK13, HK49): a comma-separated list of `<bind name>@<session frame>` items, each a
// non-empty name without '@' or ',' and a frame of decimal digits within int32_t. Anything else (an empty text or item,
// no '@', two '@', a sign, a space) is nullopt. Whether a name is a bind the switch may press is the app's question.
struct HotkeyPress {
  std::string name;
  int32_t frame = 0;
  friend bool operator==(const HotkeyPress&, const HotkeyPress&) = default;
};
std::optional<std::vector<HotkeyPress>> ParseTestHotkey(std::string_view text);

// The test switch DOA4_NP_TEST_MENU_SAVE=<name>=<value> (amendment B2): split at the first '='. A value starting with
// '"' is a TOML string: it must end with a second '"' (at least two characters), goes to the toml as given and to the
// cvar without the two quotes. Any other value goes to both as given (the unquoted form, unchanged for its callers).
// No '=', an empty name, or a '"' value without its closing '"' is nullopt.
struct MenuSaveSwitch {
  std::string name, flag_value, toml_value;
  friend bool operator==(const MenuSaveSwitch&, const MenuSaveSwitch&) = default;
};
std::optional<MenuSaveSwitch> ParseTestMenuSave(std::string_view text);

// K1, Assign's refusal: "The menu needs a key: pick another key for <label>."
std::string MenuNeedsKeyText(std::string_view label);

std::string KeyText(std::string_view key);                         // "Escape" -> "Esc", else key
std::string WithKey(std::string_view base, std::string_view key);  // "base (Esc)", or "base" when key is ""
std::string PhotoNote(std::string_view key);                       // the Photo tab's first sentence and the rest

}  // namespace doa4::hotkeys
