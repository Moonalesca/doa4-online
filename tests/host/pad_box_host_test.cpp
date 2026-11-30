// Host test for src/doa4_pad_box.cpp. Built and run by run_pad_box_test.bat. Opens no file and no socket.

#include "../../src/doa4_pad_box.h"

#include <cstdio>
#include <string_view>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using namespace doa4::pad_box;

// The 11 save-setup titles of the spec (spec 3; the plan's Global Constraints), as UTF-8 bytes written with hex escapes
// (a=C3 A4, e-acute=C3 A9, o-acute=C3 B3), so the expected bytes do not depend on how this file is read.
static void save_setup_titles() {
  std::printf("save_setup_titles\n");
  CHECK(IsSaveSetupTitle("Select a Device"));
  CHECK(IsSaveSetupTitle("Ger\xC3\xA4t ausw\xC3\xA4hlen"));
  CHECK(IsSaveSetupTitle("S\xC3\xA9lectionner un p\xC3\xA9riph\xC3\xA9rique"));
  CHECK(IsSaveSetupTitle("S\xC3\xA9lectionner un p\xC3\xA9riph."));
  CHECK(IsSaveSetupTitle("Seleccionar un dispositivo"));
  CHECK(IsSaveSetupTitle("Seleziona un dispositivo"));
  CHECK(IsSaveSetupTitle("Sign In"));
  CHECK(IsSaveSetupTitle("Anmelden"));
  CHECK(IsSaveSetupTitle("Se connecter"));
  CHECK(IsSaveSetupTitle("Iniciar sesi\xC3\xB3n"));
  CHECK(IsSaveSetupTitle("Accedi"));
  // Other boxes keep the default back rule; a near title is not a save-setup title (exact, case-sensitive, whole).
  CHECK(!IsSaveSetupTitle("Cancel Saving"));
  CHECK(!IsSaveSetupTitle("No Saved Games Found"));
  CHECK(!IsSaveSetupTitle("Device Full"));
  CHECK(!IsSaveSetupTitle("Sign Out"));
  CHECK(!IsSaveSetupTitle("select a device"));   // NOT a case-insensitive compare
  CHECK(!IsSaveSetupTitle("Select a Device "));  // NOT a prefix (starts_with) match
  CHECK(!IsSaveSetupTitle("S\xC3\xA9lectionner un p\xC3\xA9riph"));  // NOT "the title is a prefix of one" either
  CHECK(!IsSaveSetupTitle(""));
}

// Escape / Return stand down only while a box is open and the Esc menu is closed (Review Focus 5: with the menu open over
// a box, Escape still closes the menu).
static void menu_key_stands_down_only_box_open_menu_closed() {
  std::printf("menu_key_stands_down_only_box_open_menu_closed\n");
  CHECK(MenuKeyStandsDown(true, false, true));
  CHECK(!MenuKeyStandsDown(true, true, true));
  CHECK(!MenuKeyStandsDown(false, false, true));
  CHECK(!MenuKeyStandsDown(true, false, false));
}

int main() {
  std::printf("pad_box_host_test: start\n");
  save_setup_titles();
  menu_key_stands_down_only_box_open_menu_closed();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
