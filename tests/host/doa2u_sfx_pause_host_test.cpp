// Host test for src/doa4_doa2u_sfx_pause.h: the DOA2U stages' own sounds stop with the pause menu, play on from the same
// spot after it, and are forgotten when the match is left from the menu.
#include "../../src/doa4_doa2u_sfx_pause.h"

#include <cstdio>

using doa4::doa2u_stages::SfxPause;
using Act = SfxPause::Act;

namespace {

int checks = 0;
int failures = 0;

#define CHECK(expr)                                               \
  do {                                                            \
    ++checks;                                                     \
    if (!(expr)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); \
      ++failures;                                                 \
    }                                                             \
  } while (0)

void HoldsForAsLongAsThePauseLasts() {
  SfxPause p;
  int64_t t = 1000;
  CHECK(p.Next(t) == Act::kPlay);
  p.Set(false, t);
  CHECK(p.Next(t) == Act::kPlay);
  for (int f = 0; f < 60 * 60; ++f, t += 16) {  // a minute in the menu
    p.Set(true, t);
    CHECK(p.Next(t + 8) == Act::kHold);
  }
  p.Set(false, t);
  CHECK(p.Next(t) == Act::kPlay);  // plays on: never a drop
  CHECK(p.Next(t + 100000) == Act::kPlay);
}

void LeavingTheMatchForgetsHeldSounds() {
  SfxPause p;
  p.Set(true, 1000);
  CHECK(p.Next(1000) == Act::kHold);
  for (int f = 0; f < 5; ++f) p.Leave();  // the game's countdown runs for five frames
  CHECK(p.Next(1010) == Act::kDrop);
  CHECK(p.Next(1020) == Act::kPlay);  // once
}

void LeavingUnpausedCutsNothing() {
  SfxPause p;
  p.Leave();
  CHECK(p.Next(1000) == Act::kPlay);
  p.Set(false, 1000);
  p.Leave();
  CHECK(p.Next(1000) == Act::kPlay);
}

void AStageNoLongerDrawnDoesNotHoldForever() {
  SfxPause p;
  p.Set(true, 1000);
  CHECK(p.Next(1000 + SfxPause::kStaleMs) == Act::kHold);
  CHECK(p.Next(1001 + SfxPause::kStaleMs) == Act::kDrop);
  CHECK(p.Next(1002 + SfxPause::kStaleMs) == Act::kPlay);
  p.Set(true, 5000);  // a slow frame inside the pause: silent again
  CHECK(p.Next(5001) == Act::kHold);
}

void ADropIsNotLostToTheNextFrame() {
  SfxPause p;
  p.Set(true, 1000);
  p.Leave();
  p.Set(false, 1016);
  CHECK(p.Next(1020) == Act::kDrop);
  p.Set(true, 2000);
  p.Leave();
  p.Set(true, 2016);
  CHECK(p.Next(2020) == Act::kDrop);
  CHECK(p.Next(2021) == Act::kHold);
}

}  // namespace

int main() {
  HoldsForAsLongAsThePauseLasts();
  LeavingTheMatchForgetsHeldSounds();
  LeavingUnpausedCutsNothing();
  AStageNoLongerDrawnDoesNotHoldForever();
  ADropIsNotLostToTheNextFrame();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
