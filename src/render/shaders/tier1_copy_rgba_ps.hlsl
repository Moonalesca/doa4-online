// Tier 1 post-FX pixel shader: full-screen RGBA copy/resolve pass.
// Sampler slot 0 bound at t0/s0 space2. No float constant slots read.

#include "tier1_postfx_common.hlsli"

Texture2D tex_0 : register(t0, space2);
SamplerState smp_0 : register(s0, space2);

struct PSIn {
  float4 sv_pos : SV_Position;
  float4 in_0 : TEXCOORD80;
};

Tier1PsOut main(PSIn input) {
  return GuestFinishPs(GuestSample2D(tex_0, smp_0, input.in_0.xy, 0u));
}
