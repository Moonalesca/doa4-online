// Tier 1 post-FX pixel shader: full-screen Depth-of-Field composite.
// Sparse constant layout: c[0]=g27, c[1]=g29, c[2]=g30, c[3]=g254, c[4]=g255.
// Samplers: t0/s0 depth, t1/s1 sharp scene color, t2/s2 blurred scene color (space2).

#include "tier1_postfx_common.hlsli"

Texture2D tex_0 : register(t0, space2);
SamplerState smp_0 : register(s0, space2);
Texture2D tex_1 : register(t1, space2);
SamplerState smp_1 : register(s1, space2);
Texture2D tex_2 : register(t2, space2);
SamplerState smp_2 : register(s2, space2);

struct PSIn {
  float4 sv_pos : SV_Position;
  float4 in_0 : TEXCOORD80;
};

Tier1PsOut main(PSIn input) {
  float2 uv = input.in_0.xy;

  float4 depth_sample = GuestSample2D(tex_0, smp_0, uv, 0u);
  float enc_b = GuestMul(depth_sample.z, c[3].x);
  float3 depth_vec = float3(depth_sample.x, depth_sample.y, enc_b);
  float depth_scale = -GuestMul(c[0].y, c[3].y);
  float denom = GuestMul(depth_scale, dot(GuestMul3(depth_vec, c[4].xyz), float3(1.0, 1.0, 1.0))) +
                c[1].w;
  float inv_denom = (denom == 1.0) ? 1.0 : (1.0 / denom);
  float view_z = GuestMul(inv_denom, c[0].x);

  float focus_w = (c[4].w < -abs(uv.x)) ? 1.0 : 0.0;
  float lt_near = (view_z < c[2].y) ? 1.0 : 0.0;
  float pred_near = (c[4].w == 0.0 && lt_near == 0.0) ? 0.0 : (c[4].w + 1.0);
  float lt_far =
      (c[4].w == 0.0 && lt_near == 0.0) ? ((view_z < c[2].z) ? 1.0 : 0.0) : depth_sample.z;
  float pred_far = (pred_near == 0.0 && lt_far == 0.0) ? 0.0 : (pred_near + 1.0);

  if (pred_near == 0.0 && lt_far == 0.0) {
    float far_t = GuestMul(GuestMul(view_z - c[2].z, c[1].y), c[0].w);
    focus_w = min(max(far_t, c[4].w), c[1].y);
  }
  if (max(pred_far - 1.0, 0.0) == 1.0) {
    float near_t = GuestMul(GuestMul(c[2].y - view_z, c[1].x), c[0].z);
    focus_w = min(max(near_t, c[4].w), c[1].x);
  }

  float4 sharp = GuestSample2D(tex_1, smp_1, uv, 1u);
  float4 blurred = GuestSample2D(tex_2, smp_2, uv, 2u);
  float blend_w = saturate(focus_w);
  float4 blended = blurred + GuestMul4(sharp - blurred, blend_w.xxxx);

  return GuestFinishPs(blended);
}
