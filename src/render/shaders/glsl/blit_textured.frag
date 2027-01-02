#version 450

layout(location = 0) in vec4 in_color;
layout(location = 1) in vec2 in_uv0;
layout(location = 2) in vec2 in_uv1;

layout(location = 0) out vec4 out_color;

layout(set = 2, binding = 0) uniform sampler2D tex0;
layout(set = 2, binding = 1) uniform sampler2D tex1;

layout(set = 3, binding = 0, std140) uniform PsParams {
  uvec4 swizzle0;
  uvec4 swizzle1;
  vec4 alpha_test;
  uvec4 mode_flags;
};

float SelectChannel(vec4 v, uint sel) {
  float result = 1.0;
  if (sel == 0u) {
    result = v.r;
  } else if (sel == 1u) {
    result = v.g;
  } else if (sel == 2u) {
    result = v.b;
  } else if (sel == 3u) {
    result = v.a;
  } else if (sel == 4u) {
    result = 0.0;
  }
  return result;
}

vec4 ApplySwizzle(vec4 raw, uvec4 sw) {
  return vec4(SelectChannel(raw, sw.x),
              SelectChannel(raw, sw.y),
              SelectChannel(raw, sw.z),
              SelectChannel(raw, sw.w));
}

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
  vec4 s0 = ApplySwizzle(texture(tex0, in_uv0), swizzle0);
  vec4 c;
  if (mode_flags.x != 0u) {
    if (mode_flags.y != 0u) {
      vec4 bg = ApplySwizzle(texture(tex1, in_uv1), swizzle1);
      c = vec4(bg.rgb * in_color.rgb, s0.a * in_color.a);
    } else {
      c = vec4(in_color.rgb, s0.a * in_color.a);
    }
  } else {
    c = s0 * in_color;
  }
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
