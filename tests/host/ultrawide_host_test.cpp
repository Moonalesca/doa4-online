// Host test for src/doa4_ultrawide.h. Built and run by run_ultrawide_test.bat.

#include "../../src/doa4_ultrawide.h"

#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using namespace doa4::ultrawide;

static void TestAspectParsingAndLabels() {
  CHECK(kAspectCount == 3);
  CHECK(std::strcmp(AspectText(Aspect::k16x9), "16:9") == 0);
  CHECK(std::strcmp(AspectText(Aspect::k21x9), "21:9") == 0);
  CHECK(std::strcmp(AspectText(Aspect::k32x9), "32:9") == 0);

  CHECK(AspectFromText("16:9") == Aspect::k16x9);
  CHECK(AspectFromText("21:9") == Aspect::k21x9);
  CHECK(AspectFromText("32:9") == Aspect::k32x9);
  CHECK(AspectFromText("") == Aspect::k16x9);
  CHECK(AspectFromText("4:3") == Aspect::k16x9);
  CHECK(AspectFromText("21:9 ") == Aspect::k16x9);
}

static void TestLatchValuePolicy() {
  // Lobby honors saved choice; match processes always run 16:9.
  CHECK(LatchValue(true, Aspect::k16x9) == Aspect::k16x9);
  CHECK(LatchValue(true, Aspect::k21x9) == Aspect::k21x9);
  CHECK(LatchValue(true, Aspect::k32x9) == Aspect::k32x9);
  CHECK(LatchValue(false, Aspect::k16x9) == Aspect::k16x9);
  CHECK(LatchValue(false, Aspect::k21x9) == Aspect::k16x9);
  CHECK(LatchValue(false, Aspect::k32x9) == Aspect::k16x9);
}

static void TestConstantsBitPatterns() {
  // Retail 16:9 camera aspect = 9/16 = 0.5625 (0x3F100000).
  CHECK(kCameraAspect == 0x822BD124u);
  CHECK(kCameraAspectRetail == 0x3F100000u);
  CHECK(std::bit_cast<float>(kCameraAspectRetail) == 0.5625f);

  // 21:9 (64:27 / 4:3 widened: scale = 0.75, camera = 27/64 = 0.421875 = 0x3ED80000).
  CHECK(kConstants21x9.camera_aspect == 0x3ED80000u);
  CHECK(std::bit_cast<float>(kConstants21x9.scale) == 0.75f);
  CHECK(std::bit_cast<float>(kConstants21x9.one_minus) == 0.25f);
  CHECK(std::bit_cast<float>(kConstants21x9.offset) == 160.0f);
  CHECK(std::fabs(std::bit_cast<float>(kConstants21x9.scale) *
                  std::bit_cast<float>(kConstants21x9.inverse) - 1.0f) < 1e-6f);

  // 32:9 (scale = 0.5, camera = 9/32 = 0.28125 = 0x3E900000).
  CHECK(kConstants32x9.camera_aspect == 0x3E900000u);
  CHECK(std::bit_cast<float>(kConstants32x9.scale) == 0.5f);
  CHECK(std::bit_cast<float>(kConstants32x9.one_minus) == 0.5f);
  CHECK(std::bit_cast<float>(kConstants32x9.offset) == 320.0f);
  CHECK(std::bit_cast<float>(kConstants32x9.inverse) == 2.0f);
}

static void TestLatchIdempotencyAndFallback() {
  // Initial default before Latch: 16:9, not active, not lobby.
  CHECK(Running() == Aspect::k16x9);
  CHECK(!Active());
  CHECK(!Lobby());

  // First Latch wins and sets both running ratio and lobby flag.
  Latch(Aspect::k32x9, true);
  CHECK(Running() == Aspect::k32x9);
  CHECK(Active());
  CHECK(Lobby());
  CHECK(Values().camera_aspect == kConstants32x9.camera_aspect);

  // Second Latch is ignored (latched once at start-up).
  Latch(Aspect::k21x9, false);
  CHECK(Running() == Aspect::k32x9);
  CHECK(Active());
  CHECK(Lobby());

  // FallBackTo16x9 drops running ratio back to 16:9 while keeping lobby true.
  FallBackTo16x9();
  CHECK(Running() == Aspect::k16x9);
  CHECK(!Active());
  CHECK(Lobby());
}

static void TestWidenBackdropQuad() {
  const float inv21 = std::bit_cast<float>(kConstants21x9.inverse);
  const float inv32 = std::bit_cast<float>(kConstants32x9.inverse);

  // Training top HUD vertical gradient (op 0x13, 0..1280 x 0..230, horizontally uniform) -> widens to full 21:9 & 32:9.
  const BackdropQuad top_grad{0x13, 0.0f, 0.0f, 1280.0f, 230.0f, 0xC0000000u, 0xC0000000u, 0x00000000u, 0x00000000u};
  {
    const auto w21 = WidenBackdropQuad(top_grad, 640.0f, 720.0f, inv21);
    CHECK(w21.has_value());
    if (w21) {
      CHECK(std::fabs(w21->delta_x - (-213.3333f)) < 0.05f);
      CHECK(std::fabs(w21->new_width - 1706.6667f) < 0.05f);
    }
    const auto w32 = WidenBackdropQuad(top_grad, 640.0f, 720.0f, inv32);
    CHECK(w32.has_value());
    if (w32) {
      CHECK(std::fabs(w32->delta_x - (-640.0f)) < 0.05f);
      CHECK(std::fabs(w32->new_width - 2560.0f) < 0.05f);
    }
  }

  // Training bottom input-history gradient (op 0x13, 0..1280 x 567..720) -> widens.
  const BackdropQuad bot_grad{0x13, 0.0f, 567.0f, 1280.0f, 153.0f, 0x00000000u, 0x00000000u, 0xD0000000u, 0xD0000000u};
  CHECK(WidenBackdropQuad(bot_grad, 640.0f, 720.0f, inv21).has_value());

  // Command list header bar (op 0x13, x=90, w=1100 < 1280) -> stays centered 16:9.
  const BackdropQuad cmd_bar{0x13, 90.0f, 160.0f, 1100.0f, 30.0f, 0xFFFFFFFFu, 0xFFFFFFFFu, 0x80FFFFFFu, 0x80FFFFFFu};
  CHECK(!WidenBackdropQuad(cmd_bar, 640.0f, 720.0f, inv21).has_value());

  // Horizontally varying gradient (c_tl != c_tr) -> stays centered 16:9.
  const BackdropQuad horiz_grad{0x13, 0.0f, 0.0f, 1280.0f, 230.0f, 0xFF000000u, 0x00000000u, 0xFF000000u, 0x00000000u};
  CHECK(!WidenBackdropQuad(horiz_grad, 640.0f, 720.0f, inv21).has_value());

  // Full-screen 1-color dim/fade (op 0x12, 0..1280 x 0..720) -> widens.
  const BackdropQuad full_dim{0x12, 0.0f, 0.0f, 1280.0f, 720.0f, 0x80000000u, 0u, 0u, 0u};
  CHECK(WidenBackdropQuad(full_dim, 640.0f, 720.0f, inv21).has_value());

  // Partial-height 1-color bar (op 0x12, e.g. Photo mode crop bar h=110 < 720) -> stays centered 16:9.
  const BackdropQuad crop_bar{0x12, 0.0f, 0.0f, 1280.0f, 110.0f, 0xFF000000u, 0u, 0u, 0u};
  CHECK(!WidenBackdropQuad(crop_bar, 640.0f, 720.0f, inv21).has_value());

  // Degenerate screen size or 16:9 inverse (<= 1.0) -> nullopt.
  CHECK(!WidenBackdropQuad(top_grad, 0.0f, 720.0f, inv21).has_value());
  CHECK(!WidenBackdropQuad(top_grad, 640.0f, 720.0f, 1.0f).has_value());
}

int main() {
  TestAspectParsingAndLabels();
  TestLatchValuePolicy();
  TestConstantsBitPatterns();
  TestLatchIdempotencyAndFallback();
  TestWidenBackdropQuad();
  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures ? 1 : 0;
}
