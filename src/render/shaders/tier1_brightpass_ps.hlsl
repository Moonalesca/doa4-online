// Tier 1 post-FX pixel shader: bloom bright-pass threshold and tint.
// Sparse constant layout: c[0] = guest c29 (threshold.rgb), c[1] = guest c30 (scale.rgb).
// Sampler slot 0 bound at t0/s0 space2.

#include "tier1_postfx_common.hlsli"

Texture2D tex_0 : register(t0, space2);
SamplerState smp_0 : register(s0, space2);

struct PSIn {
  float4 sv_pos : SV_Position;
  float4 in_0 : TEXCOORD80;
};

Tier1PsOut main(PSIn input) {
  float3 rgb = GuestSample2D(tex_0, smp_0, input.in_0.xy, 0u).rgb;
  float3 scaled = GuestMul3(rgb, c[1].xyz);
  float3 out_rgb = (rgb >= c[0].xyz) ? scaled : float3(0.0, 0.0, 0.0);
  return GuestFinishPs(float4(out_rgb, 1.0));
}
