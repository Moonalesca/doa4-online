// Tier 1 post-FX pixel shader: 12-tap symmetric separable blur (6 UV pairs + shared offset).
// Sparse constant layout: c[0] = guest c26 (offset.xy), c[1] = guest c27 (w1,w0,w2,w3),
// c[2] = guest c28 (w4,w5). Sampler slot 0 bound at t0/s0 space2.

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
};

Tier1PsOut main(PSIn input) {
  float2 off = c[0].xy;

  float3 p0 = GuestSample2D(tex_0, smp_0, input.in_1.xy, 0u).rgb +
              GuestSample2D(tex_0, smp_0, input.in_4.xy + off, 0u).rgb;
  float3 p1 = GuestSample2D(tex_0, smp_0, input.in_0.xy, 0u).rgb +
              GuestSample2D(tex_0, smp_0, input.in_5.xy + off, 0u).rgb;
  float3 p2 = GuestSample2D(tex_0, smp_0, input.in_2.xy, 0u).rgb +
              GuestSample2D(tex_0, smp_0, input.in_3.xy + off, 0u).rgb;
  float3 p3 = GuestSample2D(tex_0, smp_0, input.in_3.xy, 0u).rgb +
              GuestSample2D(tex_0, smp_0, input.in_2.xy + off, 0u).rgb;
  float3 p4 = GuestSample2D(tex_0, smp_0, input.in_4.xy, 0u).rgb +
              GuestSample2D(tex_0, smp_0, input.in_1.xy + off, 0u).rgb;
  float3 p5 = GuestSample2D(tex_0, smp_0, input.in_5.xy, 0u).rgb +
              GuestSample2D(tex_0, smp_0, input.in_0.xy + off, 0u).rgb;

  float3 acc = GuestMul3(p0, c[1].yyy);
  acc += GuestMul3(p1, c[1].xxx);
  acc += GuestMul3(p2, c[1].zzz);
  acc += GuestMul3(p3, c[1].www);
  acc += GuestMul3(p4, c[2].xxx);
  acc += GuestMul3(p5, c[2].yyy);

  return GuestFinishPs(float4(acc, 1.0));
}
