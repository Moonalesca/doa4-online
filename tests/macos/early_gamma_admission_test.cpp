#include "../../out/sdk-source/rexglue-sdk/include/rex/graphics/metal/metal_early_gamma_admission.h"
#include <cassert>
using namespace rex::graphics::metal;
int main() {
  EarlyGammaSnapshot good{10, 0x08E62000, 2, 2, 0, 3840, 2160, 0xA0A, true, true};
  assert(EarlyGammaEligible(good));
  assert(EarlyGammaMayExpose(good, good, true, true));
  assert(!EarlyGammaMayExpose(good, good, false, true));
  assert(!EarlyGammaMayExpose(good, good, true, false));
  auto wrong = good;
  wrong.texture = 0;
  assert(!EarlyGammaEligible(wrong));
  wrong = good; wrong.texture++;
  assert(!EarlyGammaMayExpose(good, wrong, true, true));
  wrong = good; wrong.generation++;
  assert(!EarlyGammaEligible(wrong));
  wrong.layout_generation++;
  assert(!EarlyGammaMayExpose(good, wrong, true, true));
  wrong = good; wrong.base = 0x1F90F000;
  assert(!EarlyGammaEligible(wrong));
  wrong = good; wrong.swizzle = 0x688;
  assert(!EarlyGammaEligible(wrong));
  wrong = good; wrong.width /= 2;
  assert(!EarlyGammaEligible(wrong));
  wrong = good; wrong.swap_rb = false;
  assert(!EarlyGammaEligible(wrong));
  wrong = good; wrong.exact_rgba8_array = false;
  assert(!EarlyGammaEligible(wrong));
  wrong = good; wrong.endian++;
  assert(!EarlyGammaMayExpose(good, wrong, true, true));
}
