#pragma once

// Lightweight RAII scope connecting water-stage planar reflection pass hooks (doa4_kyoto_reflection_hooks.cpp
// and doa4_water_reflection_edge_hooks.cpp) to the 512x512 (auto-scaling to 1024x1024 at 2x / 1536x1536 at 3x)
// water reflection render target swap.

#include <array>
#include <cstdint>

namespace doa4::water_reflection_edge {

struct HiResPassScopeToken {
  uint8_t* mirror_pass_fields = nullptr;
  std::array<uint8_t, 16> saved_bytes{};
  bool engaged = false;
};

HiResPassScopeToken BeginHiResWaterReflectionPass(uint8_t* base) noexcept;
void EndHiResWaterReflectionPass(const HiResPassScopeToken& token) noexcept;

class ScopedHiResWaterReflectionPass {
 public:
  explicit ScopedHiResWaterReflectionPass(uint8_t* base) noexcept
      : token_(BeginHiResWaterReflectionPass(base)) {}
  ~ScopedHiResWaterReflectionPass() noexcept { EndHiResWaterReflectionPass(token_); }

  ScopedHiResWaterReflectionPass(const ScopedHiResWaterReflectionPass&) = delete;
  ScopedHiResWaterReflectionPass& operator=(const ScopedHiResWaterReflectionPass&) = delete;

 private:
  HiResPassScopeToken token_;
};

}  // namespace doa4::water_reflection_edge
