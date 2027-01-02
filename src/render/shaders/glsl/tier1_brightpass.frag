#version 450
#extension GL_GOOGLE_include_directive : require

// Tier 1 post-FX fragment shader: bloom bright-pass threshold and tint.
// Sparse constant layout: c[0] = guest c29 (threshold.rgb), c[1] = guest c30 (scale.rgb).
// Sampler slot 0 bound at set=2 binding=0.
// Inter-stage contract (Task 4 GLSL VS): sorted semantic_ids {80} -> location 0.

#include "tier1_postfx_common.glsl"

layout(set = 2, binding = 0) uniform sampler2D tex_0;

layout(location = 0) in vec4 in_0;

void main() {
  vec3 rgb = GuestSample2D(tex_0, in_0.xy, 0u).rgb;
  vec3 scaled = GuestMul3(rgb, c[1].xyz);
  vec3 out_rgb = vec3(
      rgb.x >= c[0].x ? scaled.x : 0.0,
      rgb.y >= c[0].y ? scaled.y : 0.0,
      rgb.z >= c[0].z ? scaled.z : 0.0);
  GuestFinishPs(vec4(out_rgb, 1.0));
}
