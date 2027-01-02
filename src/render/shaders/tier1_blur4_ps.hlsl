// Tier 1 post-FX pixel shader: 4-tap dual-axis weighted filter/blur.
// Sparse constant layout: c[0] = offset.xy, c[1] = weights.xy, c[2] = bias/selector.xy.
// Guest sampler slot 10 bound at t0/s0 space2. Declares TEXCOORD80..87 to match paired VS layout.

#include "tier1_postfx_common.hlsli"

Texture2D tex_0 : register(t0, space2);
SamplerState smp_0 : register(s0, space2);

struct PSIn {
  float4 sv_pos : SV_Position;
  float4 in_0 : TEXCOORD80;
  float4 in_1 : TEXCOORD81;
  float4 in_2 : TEXCOORD82;
  float4 in_3 : TEXCOORD83;
  float4 in_4 : TEXCOORD84;
  float4 in_5 : TEXCOORD85;
  float4 in_6 : TEXCOORD86;
  float4 in_7 : TEXCOORD87;
};

Tier1PsOut main(PSIn input) {
  float2 off = c[0].xy;

  float4 s_b0 = GuestSample2D(tex_0, smp_0, input.in_1.xy, 0u);
  float4 s_b1 = GuestSample2D(tex_0, smp_0, input.in_0.xy + off, 0u);
  float4 s_a0 = GuestSample2D(tex_0, smp_0, input.in_0.xy, 0u);
  float4 s_a1 = GuestSample2D(tex_0, smp_0, input.in_1.xy + off, 0u);

  float4 sum_a = s_a0 + s_a1;
  float4 sum_b = s_b0 + s_b1;

  bool zx = (c[2].x == 0.0);
  bool zy = (c[2].y == 0.0);

  float4 p0 = float4(
      zx ? sum_a.x : sum_b.w,
      zy ? sum_a.x : sum_b.x,
      zx ? sum_a.w : sum_b.w,
      zy ? sum_a.x : sum_b.w);
  float4 p1 = float4(
      zx ? sum_a.y : sum_b.z,
      zy ? sum_a.y : sum_b.y,
      zx ? sum_a.z : sum_b.z,
      zy ? sum_a.y : sum_b.z);

  float4 w = float4(
      GuestMul(p0.x, c[1].x) + GuestMul(p0.y, c[1].y) + c[2].x,
      GuestMul(p1.x, c[1].x) + GuestMul(p1.y, c[1].y) + c[2].x,
      GuestMul(p1.z, c[1].x) + GuestMul(p1.w, c[1].y) + c[2].x,
      GuestMul(p0.z, c[1].x) + GuestMul(p0.w, c[1].y) + c[2].x);

  return GuestFinishPs(w);
}
