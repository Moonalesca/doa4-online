// The game's side of pad, Enter and Esc on the XAM message boxes (the SDK's rex::input::box does the boxes themselves):
// which boxes B / Esc leaves alone, and when the Esc menu's key stands down for an open box. No SDK, no ImGui,
// host-tested (tests/host/pad_box_host_test.cpp). The app (dead_or_alive_4_app.h) calls both.
#pragma once

#include <string_view>

namespace doa4::pad_box {

// True when `title` is one of the save-setup boxes' titles (Select a Device and Sign In, in the game's languages): exact,
// case-sensitive, whole-title match on the UTF-8 text. On those boxes B / Esc does nothing (the player picks a button).
bool IsSaveSetupTitle(std::string_view title);

// True when the Esc menu's bind must not toggle the menu for this key-down: a message box is open, the menu is closed,
// and the key is Escape or Return (the keys the box itself answers to). The caller works out the last argument with the
// SDK's own key-name parse, so this header needs no SDK.
bool MenuKeyStandsDown(bool box_open, bool menu_open, bool key_is_escape_or_return);

}  // namespace doa4::pad_box
