#version 450
#extension GL_GOOGLE_include_directive : require

// Tier 1 post-FX fragment shader: 4-tap dual-axis weighted filter/blur.
// Sparse constant layout: c[0] = offset.xy, c[1] = weights.xy, c[2] = bias/selector.xy.
// Guest sampler slot 10 bound at set=2 binding=0.
// Inter-stage contract (Task 4 GLSL VS): sorted semantic_ids {80..87} -> location 0..7.

#include "tier1_postfx_common.glsl"

layout(set = 2, binding = 0) uniform sampler2D tex_0;

layout(location = 0) in vec4 in_0;
layout(location = 1) in vec4 in_1;
layout(location = 2) in vec4 in_2;
layout(location = 3) in vec4 in_3;
layout(location = 4) in vec4 in_4;
layout(location = 5) in vec4 in_5;
layout(location = 6) in vec4 in_6;
layout(location = 7) in vec4 in_7;

void main() {
  vec2 off = c[0].xy;

  vec4 s_b0 = GuestSample2D(tex_0, in_1.xy, 0u);
  vec4 s_b1 = GuestSample2D(tex_0, in_0.xy + off, 0u);
  vec4 s_a0 = GuestSample2D(tex_0, in_0.xy, 0u);
  vec4 s_a1 = GuestSample2D(tex_0, in_1.xy + off, 0u);

  vec4 sum_a = s_a0 + s_a1;
  vec4 sum_b = s_b0 + s_b1;

  bool zx = (c[2].x == 0.0);
  bool zy = (c[2].y == 0.0);

  vec4 p0 = vec4(
      zx ? sum_a.x : sum_b.w,
      zy ? sum_a.x : sum_b.x,
      zx ? sum_a.w : sum_b.w,
      zy ? sum_a.x : sum_b.w);
  vec4 p1 = vec4(
      zx ? sum_a.y : sum_b.z,
      zy ? sum_a.y : sum_b.y,
      zx ? sum_a.z : sum_b.z,
      zy ? sum_a.y : sum_b.z);

  vec4 w = vec4(
      GuestMul(p0.x, c[1].x) + GuestMul(p0.y, c[1].y) + c[2].x,
      GuestMul(p1.x, c[1].x) + GuestMul(p1.y, c[1].y) + c[2].x,
      GuestMul(p1.z, c[1].x) + GuestMul(p1.w, c[1].y) + c[2].x,
      GuestMul(p0.z, c[1].x) + GuestMul(p0.w, c[1].y) + c[2].x);

  GuestFinishPs(w);
}
