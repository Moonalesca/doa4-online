#version 450

layout(location = 0) in vec4 in_color;
layout(location = 1) in vec2 in_uv0;
layout(location = 2) in vec2 in_uv1;

layout(location = 0) out vec4 out_color;

layout(set = 3, binding = 0, std140) uniform PsParams {
  uvec4 swizzle0;
  uvec4 swizzle1;
  vec4 alpha_test;
  uvec4 mode_flags;
};

void ApplyAlphaTest(float alpha) {
  if (alpha_test.x <= 0.5) {
    return;
  }
  uint func = uint(max(alpha_test.y + 0.5, 0.0));
  float ref = alpha_test.z;
  bool passed = true;
  if (func == 0u) {
    passed = false;
  } else if (func == 1u) {
    passed = (alpha < ref);
  } else if (func == 2u) {
    passed = (alpha == ref);
  } else if (func == 3u) {
    passed = (alpha <= ref);
  } else if (func == 4u) {
    passed = (alpha > ref);
  } else if (func == 5u) {
    passed = (alpha != ref);
  } else if (func == 6u) {
    passed = (alpha >= ref);
  } else {
    passed = true;
  }
  if (!passed) {
    discard;
  }
}

void main() {
  vec4 c = in_color;
  ApplyAlphaTest(c.a);
  // C9a: Xenos MIN/MAX blending applies SRC_ALPHA before comparing with dst; host APIs ignore it.
  if (mode_flags.z != 0u) {
    c.rgb *= c.a;
  }
  if (mode_flags.w != 0u) {
    c.a *= c.a;
  }
  out_color = c;
}
