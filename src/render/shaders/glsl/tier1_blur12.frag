#version 450
#extension GL_GOOGLE_include_directive : require

// Tier 1 post-FX fragment shader: 12-tap symmetric separable blur (6 UV pairs + shared offset).
// Sparse constant layout: c[0] = guest c26 (offset.xy), c[1] = guest c27 (w1,w0,w2,w3),
// c[2] = guest c28 (w4,w5). Sampler slot 0 bound at set=2 binding=0.
// Inter-stage contract (Task 4 GLSL VS): sorted semantic_ids {80,81,82,83,84,85} -> location 0..5.

#include "tier1_postfx_common.glsl"

layout(set = 2, binding = 0) uniform sampler2D tex_0;

layout(location = 0) in vec4 in_0;
layout(location = 1) in vec4 in_1;
layout(location = 2) in vec4 in_2;
layout(location = 3) in vec4 in_3;
layout(location = 4) in vec4 in_4;
layout(location = 5) in vec4 in_5;

void main() {
  vec2 off = c[0].xy;

  vec3 p0 = GuestSample2D(tex_0, in_1.xy, 0u).rgb +
            GuestSample2D(tex_0, in_4.xy + off, 0u).rgb;
  vec3 p1 = GuestSample2D(tex_0, in_0.xy, 0u).rgb +
            GuestSample2D(tex_0, in_5.xy + off, 0u).rgb;
  vec3 p2 = GuestSample2D(tex_0, in_2.xy, 0u).rgb +
            GuestSample2D(tex_0, in_3.xy + off, 0u).rgb;
  vec3 p3 = GuestSample2D(tex_0, in_3.xy, 0u).rgb +
            GuestSample2D(tex_0, in_2.xy + off, 0u).rgb;
  vec3 p4 = GuestSample2D(tex_0, in_4.xy, 0u).rgb +
            GuestSample2D(tex_0, in_1.xy + off, 0u).rgb;
  vec3 p5 = GuestSample2D(tex_0, in_5.xy, 0u).rgb +
            GuestSample2D(tex_0, in_0.xy + off, 0u).rgb;

  vec3 acc = GuestMul3(p0, c[1].yyy);
  acc += GuestMul3(p1, c[1].xxx);
  acc += GuestMul3(p2, c[1].zzz);
  acc += GuestMul3(p3, c[1].www);
  acc += GuestMul3(p4, c[2].xxx);
  acc += GuestMul3(p5, c[2].yyy);

  GuestFinishPs(vec4(acc, 1.0));
}
