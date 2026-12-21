// The Esc menu's Hotkeys table: pure rules (see doa4_hotkeys.h). Host-tested by tests/host/hotkeys_host_test.cpp.
#include "doa4_hotkeys.h"

#include <algorithm>

#include <toml++/toml.hpp>

namespace doa4::hotkeys {

const std::array<Hotkey, 14> kHotkeys = {{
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
}};

bool IsMouseKey(std::string_view key) { return key == "LMB" || key == "RMB" || key == "MMB"; }

namespace {

constexpr const char* kPhotoRest =
    " The photo is the game's own frame at the render scale, without this menu or any other overlay.";

bool Same(const Tables& t, std::string_view a, std::string_view b) {
  return t.same_key ? t.same_key(a, b) : a == b;
}

// The rows a Tables holds: Keyboard rows, then hotkey rows (at most kHotkeys' size), each in table order.
std::vector<RowRef> AllRows(const Tables& t) {
  std::vector<RowRef> rows;
  for (size_t i = 0; i < t.keyboard_keys.size(); ++i) rows.push_back({Table::kKeyboard, i});
  for (size_t i = 0; i < std::min(t.hotkey_keys.size(), kHotkeys.size()); ++i) rows.push_back({Table::kHotkeys, i});
  return rows;
}

bool Valid(const Tables& t, RowRef r) {
  return r.table == Table::kKeyboard ? r.row < t.keyboard_keys.size()
                                     : r.row < std::min(t.hotkey_keys.size(), kHotkeys.size());
}

const std::string& KeyOf(const Tables& t, RowRef r) {
  return r.table == Table::kKeyboard ? t.keyboard_keys[r.row] : t.hotkey_keys[r.row];
}

std::string Label(const Tables& t, RowRef r) {
  if (r.table == Table::kHotkeys) return r.row < kHotkeys.size() ? kHotkeys[r.row].label : "";
  return r.row < t.keyboard_labels.size() ? t.keyboard_labels[r.row] : "";
}

bool IsMenu(RowRef r) { return r.table == Table::kHotkeys && r.row == kMenu; }

std::string MenuRefusal(const Tables& t, RowRef r) { return MenuNeedsKeyText(Label(t, r)); }

// Keyboard rows first, then hotkey rows, each in table order.
bool Before(const RowRef& a, const RowRef& b) {
  if (a.table != b.table) return a.table == Table::kKeyboard;
  return a.row < b.row;
}

void SortChanges(std::vector<Change>* changes) {
  std::stable_sort(changes->begin(), changes->end(), [](const Change& a, const Change& b) { return Before(a.row, b.row); });
}

// The text ApplyTomlTable (sdk src/core/cvar.cpp) hands the cvar's setter; false for a type it skips.
bool SdkText(const toml::node& v, std::string* text) {
  if (v.is_boolean()) {
    *text = v.as_boolean()->get() ? "true" : "false";
  } else if (v.is_integer()) {
    *text = std::to_string(v.as_integer()->get());
  } else if (v.is_floating_point()) {
    *text = std::to_string(v.as_floating_point()->get());
  } else if (v.is_string()) {
    *text = v.as_string()->get();
  } else {
    return false;
  }
  return true;
}

// Calls visit(full_name, node) for every non-table value, in ApplyTomlTable's order and with its names.
template <typename Visit>
void Flatten(const toml::table& table, const std::string& prefix, const Visit& visit) {
  for (const auto& [key, value] : table) {
    const std::string full = prefix.empty() ? std::string(key.str()) : prefix + "_" + std::string(key.str());
    if (value.is_table()) {
      Flatten(*value.as_table(), full, visit);
    } else {
      visit(full, value);
    }
  }
}

std::string_view TrimAscii(std::string_view s) {
  while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\r' || s.front() == '\n')) {
    s.remove_prefix(1);
  }
  while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r' || s.back() == '\n')) {
    s.remove_suffix(1);
  }
  return s;
}

std::vector<std::string_view> SplitKeyList(std::string_view text) {
  std::vector<std::string_view> out;
  size_t pos = 0;
  while (pos <= text.size()) {
    const size_t comma = text.find(',', pos);
    const bool last = comma == std::string_view::npos;
    const std::string_view item = TrimAscii(text.substr(pos, last ? std::string_view::npos : comma - pos));
    pos = last ? text.size() + 1 : comma + 1;
    if (!item.empty()) out.push_back(item);
  }
  return out;
}

std::string JoinKeyList(const std::vector<std::string_view>& items) {
  std::string out;
  for (size_t i = 0; i < items.size(); ++i) {
    if (i) out += ',';
    out.append(items[i]);
  }
  return out;
}

bool ListContainsKey(const Tables& t, std::string_view list, std::string_view key) {
  if (key.empty()) return false;
  for (std::string_view item : SplitKeyList(list)) {
    if (Same(t, item, key)) return true;
  }
  return false;
}

std::string RemoveFromKeyList(const Tables& t, std::string_view list, std::string_view key, bool* removed) {
  std::vector<std::string_view> kept;
  bool hit = false;
  for (std::string_view item : SplitKeyList(list)) {
    if (Same(t, item, key)) {
      hit = true;
    } else {
      kept.push_back(item);
    }
  }
  if (removed) *removed = hit;
  return JoinKeyList(kept);
}

// A hotkey row holds one non-mouse key name. When swapping with a Keyboard row that held a comma-separated list
// (e.g. the SDK's "Semicolon,Space"), pass the first usable single key to the hotkey row.
std::string FirstHotkeyKey(std::string_view previous) {
  const std::vector<std::string_view> items = SplitKeyList(previous);
  if (items.size() <= 1) return std::string(previous);
  for (std::string_view item : items) {
    if (!IsMouseKey(item)) return std::string(item);
  }
  return {};
}

}  // namespace

Outcome Assign(const Tables& t, RowRef target, std::string_view key) {
  Outcome o;
  if (!Valid(t, target)) return o;
  // 1. A hotkey row never takes a mouse button (binds fire on key events only); the listen already cancelled.
  if (target.table == Table::kHotkeys && IsMouseKey(key)) return o;
  // 2. The menu row cannot be cleared.
  if (IsMenu(target) && key.empty()) {
    o.refusal = MenuRefusal(t, target);
    return o;
  }
  const std::string previous = KeyOf(t, target);
  // 3. Nothing to do.
  if (Same(t, previous, key)) return o;
  // 4. A key held elsewhere swaps, across both tables (or is stripped from a multi-key Keyboard list so the
  //    other key(s) in that list stay intact). Clear swaps nothing.
  if (!key.empty()) {
    for (const RowRef& other : AllRows(t)) {
      if (other == target) continue;
      const std::string& held = KeyOf(t, other);
      if (other.table == Table::kKeyboard) {
        const std::vector<std::string_view> items = SplitKeyList(held);
        if (items.size() > 1) {
          bool removed = false;
          std::string remaining = RemoveFromKeyList(t, held, key, &removed);
          if (!removed) continue;
          if (!remaining.empty()) {
            o.changes.push_back({other, std::move(remaining)});
            continue;
          }
          // Every entry in the list matched `key`: fall through to swap with `previous`.
        } else if (!Same(t, held, key)) {
          continue;
        }
        o.changes.push_back({other, previous});
        continue;
      }
      if (!Same(t, held, key)) continue;
      std::string gets = FirstHotkeyKey(previous);
      bool cleared = false;
      if (IsMouseKey(gets)) {
        gets.clear();
        cleared = true;
      }
      if (IsMenu(other) && (gets.empty() || IsMouseKey(gets))) {
        return Outcome{{}, MenuRefusal(t, target), {}};
      }
      o.changes.push_back({other, gets});
      if (cleared) o.cleared.push_back(other);
    }
  }
  // 5. The target last.
  o.changes.push_back({target, std::string(key)});
  return o;
}

Outcome ResetHotkeys(const Tables& t) {
  Outcome o;
  const size_t n = std::min(t.hotkey_keys.size(), kHotkeys.size());
  for (size_t i = 0; i < n; ++i) {
    if (t.hotkey_keys[i] != kHotkeys[i].default_key) o.changes.push_back({{Table::kHotkeys, i}, kHotkeys[i].default_key});
  }
  // A Keyboard row holding a restored key drops that key (or gets (none) if it was the only key).
  for (size_t k = 0; k < t.keyboard_keys.size(); ++k) {
    const std::string& held = t.keyboard_keys[k];
    if (held.empty()) continue;
    std::string remaining = held;
    bool changed = false;
    for (size_t i = 0; i < n; ++i) {
      bool removed = false;
      remaining = RemoveFromKeyList(t, remaining, kHotkeys[i].default_key, &removed);
      if (removed) changed = true;
    }
    if (changed) {
      o.changes.push_back({{Table::kKeyboard, k}, remaining});
      if (remaining.empty()) o.cleared.push_back({Table::kKeyboard, k});
    }
  }
  SortChanges(&o.changes);
  return o;
}

Outcome ResetKeyboard(const Tables& t, const std::vector<std::string>& keyboard_defaults) {
  Outcome o;
  const size_t n = std::min(t.keyboard_keys.size(), keyboard_defaults.size());
  const size_t h = std::min(t.hotkey_keys.size(), kHotkeys.size());
  std::vector<bool> hotkey_cleared(h, false);
  for (size_t k = 0; k < n; ++k) {
    const std::string& restored = keyboard_defaults[k];
    std::string gets = restored;
    if (!restored.empty()) {
      // The menu row keeps its key: drop it from this Keyboard row (leaving (none) if it was the only key).
      if (h > kMenu && !t.hotkey_keys[kMenu].empty()) {
        bool removed = false;
        gets = RemoveFromKeyList(t, gets, t.hotkey_keys[kMenu], &removed);
      }
      for (size_t i = 0; i < h; ++i) {
        if (i != kMenu && !t.hotkey_keys[i].empty() && ListContainsKey(t, gets, t.hotkey_keys[i])) {
          hotkey_cleared[i] = true;
        }
      }
    }
    if (t.keyboard_keys[k] != gets) {
      o.changes.push_back({{Table::kKeyboard, k}, gets});
      if (gets.empty() && !restored.empty()) o.cleared.push_back({Table::kKeyboard, k});
    }
  }
  for (size_t i = 0; i < h; ++i) {
    if (!hotkey_cleared[i]) continue;
    o.changes.push_back({{Table::kHotkeys, i}, ""});
    o.cleared.push_back({Table::kHotkeys, i});
  }
  return o;
}

std::string ResetNote(const Tables& t, const std::vector<RowRef>& cleared) {
  if (cleared.empty()) return "";
  std::vector<RowRef> rows = cleared;
  std::stable_sort(rows.begin(), rows.end(), Before);
  std::string note = "Set to (none), its key is used by the reset: ";
  for (size_t i = 0; i < rows.size(); ++i) {
    if (i) note += ", ";
    note += Label(t, rows[i]);
  }
  return note + ".";
}

std::vector<SavedValue> SavedValues(std::string_view toml_text, const std::vector<std::string>& names,
                                    std::vector<std::string>* log) {
  std::vector<SavedValue> out;
  toml::table table;
  try {
    table = toml::parse(toml_text);
  } catch (const toml::parse_error& e) {
    if (log) log->push_back("hotkeys: the settings file does not parse: " + std::string(e.description()));
    return out;
  }
  Flatten(table, "", [&](const std::string& full, const toml::node& value) {
    if (std::find(names.begin(), names.end(), full) == names.end()) return;
    std::string text;
    if (SdkText(value, &text)) {
      out.push_back({full, std::move(text)});
    } else if (log) {
      log->push_back("hotkeys: " + full + " is not a string, number or boolean: skipped");
    }
  });
  return out;
}

bool TomlSetsKey(std::string_view toml_text, std::string_view name) {
  toml::table table;
  try {
    table = toml::parse(toml_text);
  } catch (const toml::parse_error&) {
    return false;
  }
  bool found = false;
  Flatten(table, "", [&](const std::string& full, const toml::node&) { found = found || full == name; });
  return found;
}

std::string MenuKeyAtStart(std::string_view saved, const std::function<bool(std::string_view)>& is_key_name,
                           std::string* why, const std::vector<std::pair<std::string, std::string>>& others,
                           const std::function<bool(std::string_view, std::string_view)>& same_key) {
  std::string reason;
  if (saved.empty()) {
    reason = "bind_doa4_menu is empty: the menu keeps Escape";
  } else if (!is_key_name || !is_key_name(saved)) {
    reason = "bind_doa4_menu \"" + std::string(saved) + "\" is not a key name: the menu keeps Escape";
  } else if (IsMouseKey(saved)) {
    reason = "bind_doa4_menu \"" + std::string(saved) + "\" is a mouse button: the menu keeps Escape";
  } else {
    for (const auto& [name, key] : others) {  // M1: a key another bind holds (an empty row holds none)
      if (key.empty() || !(same_key ? same_key(key, saved) : key == saved)) continue;
      reason = "bind_doa4_menu \"" + std::string(saved) + "\" is also " + name + "'s key: the menu keeps Escape";
      break;
    }
  }
  if (why) *why = reason;
  return reason.empty() ? std::string(saved) : std::string("Escape");
}

bool SameKey(std::string_view a, std::string_view b,
             const std::function<std::optional<int>(std::string_view)>& key_code) {
  if (key_code) {
    const std::optional<int> ka = key_code(a), kb = key_code(b);
    if (ka && kb) return *ka == *kb;
  }
  return a == b;  // either is no key: two unknown names are one key only when they are one text
}

bool IsFullscreenRepeat(std::string_view fullscreen_key, bool repeat,
                        const std::function<bool(std::string_view)>& is_event_key) {
  return repeat && !fullscreen_key.empty() && is_event_key && is_event_key(fullscreen_key);
}

bool GateSwallows(bool text_input_active, bool console_open, std::string_view console_key,
                  std::string_view fullscreen_key, bool repeat,
                  const std::function<bool(std::string_view)>& is_event_key) {
  if (text_input_active) {
    // 1. The console's own key closes the console even while its command field has the keyboard (HK35).
    if (console_open && !console_key.empty() && is_event_key && is_event_key(console_key)) return false;
    return true;  // 2. keys only type
  }
  return IsFullscreenRepeat(fullscreen_key, repeat, is_event_key);  // 3. HK28
}

bool StartTakesReturn(std::string_view toml_text, std::string_view menu_key, std::string_view start_key,
                      const std::function<bool(std::string_view, std::string_view)>& same_key) {
  const auto same = [&](std::string_view a, std::string_view b) { return same_key ? same_key(a, b) : a == b; };
  if (!same(start_key, "Escape")) return false;  // 1. nothing to move; a saved key stays
  if (same(menu_key, "Return")) return false;    // 2. K5: Return is the menu's
  if (same(menu_key, "Escape")) return true;     // 3. Start cannot share the menu's key
  return !TomlSetsKey(toml_text, "keybind_start");  // 4. only the unsaved SDK default moves
}

ApplyResult ApplyAllOrUndo(const Tables& before, const std::vector<Change>& changes,
                           const std::function<bool(const Change&)>& apply) {
  ApplyResult r;
  if (!apply) return r;
  for (size_t i = 0; i < changes.size(); ++i) {
    if (apply(changes[i])) continue;
    r.failed = i;
    // Undo from the failed change back to the first, with each row's key from before anything changed.
    for (size_t j = i + 1; j-- > 0;) {
      const RowRef row = changes[j].row;
      if (!Valid(before, row)) continue;
      if (!apply(Change{row, KeyOf(before, row)})) r.undo_failed = true;
    }
    break;
  }
  return r;
}

std::optional<std::vector<HotkeyPress>> ParseTestHotkey(std::string_view text) {
  std::vector<HotkeyPress> out;
  while (true) {
    const size_t comma = text.find(',');
    const std::string_view item = text.substr(0, comma);
    const size_t at = item.find('@');
    if (at == std::string_view::npos || at == 0 || item.find('@', at + 1) != std::string_view::npos) return std::nullopt;
    const std::string_view digits = item.substr(at + 1);
    if (digits.empty()) return std::nullopt;
    int64_t frame = 0;
    for (const char c : digits) {
      if (c < '0' || c > '9') return std::nullopt;
      frame = frame * 10 + (c - '0');
      if (frame > INT32_MAX) return std::nullopt;
    }
    for (const char c : item.substr(0, at)) {
      if (c == ' ') return std::nullopt;
    }
    out.push_back(HotkeyPress{std::string(item.substr(0, at)), static_cast<int32_t>(frame)});
    if (comma == std::string_view::npos) return out;
    text = text.substr(comma + 1);
  }
}

std::optional<MenuSaveSwitch> ParseTestMenuSave(std::string_view text) {
  const size_t eq = text.find('=');
  if (eq == std::string_view::npos || eq == 0) return std::nullopt;
  const std::string name(text.substr(0, eq));
  const std::string_view value = text.substr(eq + 1);
  if (!value.empty() && value.front() == '"') {
    if (value.size() < 2 || value.back() != '"') return std::nullopt;  // a TOML string without its closing quote
    return MenuSaveSwitch{name, std::string(value.substr(1, value.size() - 2)), std::string(value)};
  }
  return MenuSaveSwitch{name, std::string(value), std::string(value)};
}

std::string MenuNeedsKeyText(std::string_view label) {
  return "The menu needs a key: pick another key for " + std::string(label) + ".";
}

std::string KeyText(std::string_view key) { return key == "Escape" ? std::string("Esc") : std::string(key); }

std::string WithKey(std::string_view base, std::string_view key) {
  if (key.empty()) return std::string(base);
  return std::string(base) + " (" + KeyText(key) + ")";
}

std::string PhotoNote(std::string_view key) {
  if (key.empty()) {
    return std::string("Set a key for \"Take a photo\" in Controls > Hotkeys, then press it anywhere in the game.") +
           kPhotoRest;
  }
  return "Press " + KeyText(key) + " anywhere in the game." + kPhotoRest;
}

}  // namespace doa4::hotkeys
