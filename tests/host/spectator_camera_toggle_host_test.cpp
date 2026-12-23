// Host unit tests for DOA ONLINE spectator HUD camera icon toggle (src/doa4_spectator_toggle.h).

#include "../../src/doa4_spectator_toggle.h"

#include <cstdint>
#include <cstdio>

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(expr)                                                                             \
  do {                                                                                          \
    ++g_checks;                                                                                 \
    if (!(expr)) {                                                                              \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr);                      \
      ++g_failures;                                                                             \
    }                                                                                           \
  } while (0)

void TestConstants() {
  using namespace doa4::spectator;
  CHECK(kToggleButtonBit == 0x20u);
  CHECK(kStartButtonBit == 0x100u);
}

void TestShouldToggleCameraIcon() {
  using doa4::spectator::ShouldToggleCameraIcon;

  // Xbox B / Kick (0x20u) alone toggles.
  CHECK(ShouldToggleCameraIcon(0x20u, 0x20u, false) == true);

  // Back (0x200u) no longer toggles.
  CHECK(ShouldToggleCameraIcon(0x200u, 0x200u, false) == false);

  // Xbox B while Start (0x100u) is held does not toggle.
  CHECK(ShouldToggleCameraIcon(0x20u, 0x120u, false) == false);

  // Xbox B while online chat input is open does not toggle.
  CHECK(ShouldToggleCameraIcon(0x20u, 0x20u, true) == false);

  // Held without new edge does not toggle; unrelated button edges do not toggle.
  CHECK(ShouldToggleCameraIcon(0x00u, 0x20u, false) == false);
  CHECK(ShouldToggleCameraIcon(0x10u, 0x10u, false) == false);
  CHECK(ShouldToggleCameraIcon(0x30u, 0x30u, false) == true);
}

}  // namespace

int main() {
  TestConstants();
  TestShouldToggleCameraIcon();
  if (g_failures != 0) {
    std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
