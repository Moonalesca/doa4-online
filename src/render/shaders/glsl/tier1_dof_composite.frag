#version 450
#extension GL_GOOGLE_include_directive : require

// Tier 1 post-FX fragment shader: full-screen Depth-of-Field composite.
// Sparse constant layout: c[0]=g27, c[1]=g29, c[2]=g30, c[3]=g254, c[4]=g255.
// Samplers (set=2): binding=0 depth, binding=1 sharp scene color, binding=2 blurred scene color.
// Inter-stage contract (Task 4 GLSL VS): sorted semantic_ids {80} -> location 0.

#include "tier1_postfx_common.glsl"

layout(set = 2, binding = 0) uniform sampler2D tex_0;
layout(set = 2, binding = 1) uniform sampler2D tex_1;
layout(set = 2, binding = 2) uniform sampler2D tex_2;

layout(location = 0) in vec4 in_0;

void main() {
  vec2 uv = in_0.xy;

  vec4 depth_sample = GuestSample2D(tex_0, uv, 0u);
  float enc_b = GuestMul(depth_sample.z, c[3].x);
  vec3 depth_vec = vec3(depth_sample.x, depth_sample.y, enc_b);
  float depth_scale = -GuestMul(c[0].y, c[3].y);
  float denom = GuestMul(depth_scale, dot(GuestMul3(depth_vec, c[4].xyz), vec3(1.0, 1.0, 1.0))) +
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

  vec4 sharp = GuestSample2D(tex_1, uv, 1u);
  vec4 blurred = GuestSample2D(tex_2, uv, 2u);
  float blend_w = clamp(focus_w, 0.0, 1.0);
  vec4 blended = blurred + GuestMul4(sharp - blurred, vec4(blend_w));

  GuestFinishPs(blended);
}
