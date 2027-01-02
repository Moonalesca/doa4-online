#version 450
#extension GL_GOOGLE_include_directive : require

// Tier 1 post-FX fragment shader: full-screen RGBA copy/resolve pass.
// Sampler slot 0 bound at set=2 binding=0. No float constant slots read.
// Inter-stage contract (Task 4 GLSL VS): sorted semantic_ids {80} -> location 0.

#include "tier1_postfx_common.glsl"

layout(set = 2, binding = 0) uniform sampler2D tex_0;

layout(location = 0) in vec4 in_0;

void main() {
  GuestFinishPs(GuestSample2D(tex_0, in_0.xy, 0u));
}
