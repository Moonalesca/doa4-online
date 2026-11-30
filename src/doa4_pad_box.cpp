// The game's side of the message boxes' pad, Enter and Esc: see doa4_pad_box.h. Host-tested
// (tests/host/pad_box_host_test.cpp).
#include "doa4_pad_box.h"

#include <array>

namespace doa4::pad_box {

namespace {

// The save-setup boxes' titles (the game's own UI text, UTF-8), exact.
constexpr std::array<std::string_view, 11> kSaveSetupTitles = {
    "Select a Device",
    "Gerät auswählen",
    "Sélectionner un périphérique",
    "Sélectionner un périph.",
    "Seleccionar un dispositivo",
    "Seleziona un dispositivo",
    "Sign In",
    "Anmelden",
    "Se connecter",
    "Iniciar sesión",
    "Accedi",
};

}  // namespace

bool IsSaveSetupTitle(std::string_view title) {
  for (std::string_view t : kSaveSetupTitles) {
    if (title == t) return true;
  }
  return false;
}

bool MenuKeyStandsDown(bool box_open, bool menu_open, bool key_is_escape_or_return) {
  return box_open && !menu_open && key_is_escape_or_return;
}

}  // namespace doa4::pad_box
