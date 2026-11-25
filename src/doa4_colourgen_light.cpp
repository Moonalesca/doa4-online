#include "doa4_suitconv_fp.h"

#include "doa4_colourgen.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>

#include "doa4_suitconv_num.h"

// The teleport light recolour: the rule the private reference efc_recolour.py applies to DXT1 blocks (build(), format
// 0x12, lines 92-101), with AlphaRecolour565 as its recolour565 (the same colour map, pinned by kAlphaPin). The only
// floating-point work is AlphaRecolour565's, run under the converter's control word.

namespace doa4::colourgen {
namespace {

// efc_recolour.py remap(): the meaning of endpoints 0 and 1 swapped in one index byte (four 2-bit fields). Four-colour
// block: every p ^ 1 (0 <-> 1, 2 <-> 3); three-colour block: p ^ 1 for p < 2 (2, the midpoint, and 3, transparent,
// keep their meaning).
uint8_t Remap(uint8_t v, bool four) {
  unsigned out = 0;
  for (int s = 0; s < 8; s += 2) {
    unsigned p = (v >> s) & 3u;
    if (four)
      p ^= 1u;
    else if (p < 2)
      p ^= 1u;
    out |= p << s;
  }
  return static_cast<uint8_t>(out);
}

struct LightJob {
  std::span<uint8_t> blocks;
  const AlphaRecipe* recipe;
};

void RunLight(void* ctx) {
  LightJob& job = *static_cast<LightJob*>(ctx);
  uint8_t* const b = job.blocks.data();
  const size_t size = job.blocks.size();
  for (size_t o = 0; o + 8 <= size; o += 8) {
    const uint16_t c0 = static_cast<uint16_t>((b[o] << 8) | b[o + 1]);
    const uint16_t c1 = static_cast<uint16_t>((b[o + 2] << 8) | b[o + 3]);
    uint16_t n0 = AlphaRecolour565(c0, *job.recipe);
    uint16_t n1 = AlphaRecolour565(c1, *job.recipe);
    const bool four = c0 > c1;  // the endpoint order selects the block's mode
    if (four && n0 == n1) {
      // nudge the blue field so the block stays four-colour; the two colours end one step apart
      if ((n0 & 31) < 31) n0 = static_cast<uint16_t>(n0 + 1);
      if (n0 == n1) n1 = static_cast<uint16_t>(n1 - 1);
    }
    if ((n0 > n1) != four) {  // the recolour flipped the order: swap back, remap the indices
      std::swap(n0, n1);
      for (size_t i = o + 4; i < o + 8; ++i) b[i] = Remap(b[i], four);
    }
    b[o] = static_cast<uint8_t>(n0 >> 8);
    b[o + 1] = static_cast<uint8_t>(n0 & 0xFF);
    b[o + 2] = static_cast<uint8_t>(n1 >> 8);
    b[o + 3] = static_cast<uint8_t>(n1 & 0xFF);
  }
}

}  // namespace

bool RecolourLightDxt1(std::span<uint8_t> blocks, const AlphaRecipe& r) {
  if (blocks.size() % 8 != 0) return false;
  if (!AlphaRecipeInDomain(r)) return false;
  LightJob job{blocks, &r};
  suitconv::num::RunUnderConvertEnv(&RunLight, &job);
  return true;
}

}  // namespace doa4::colourgen
