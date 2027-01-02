#version 450

layout(location = 0) in vec4 in_color;
layout(location = 1) in vec2 in_uv0;
layout(location = 2) in vec2 in_uv1;

layout(location = 0) out vec4 out_color;

layout(set = 2, binding = 0) uniform sampler2D texY;
layout(set = 2, binding = 1) uniform sampler2D texU;
layout(set = 2, binding = 2) uniform sampler2D texV;

void main() {
  float y = (texture(texY, in_uv0).r - 16.0 / 255.0) * 1.16438356;
  float u = texture(texU, in_uv0).r - 0.5;
  float v = texture(texV, in_uv0).r - 0.5;
  vec3 rgb = clamp(vec3(
      y + 1.59602678 * v,
      y - 0.39176229 * u - 0.81296765 * v,
      y + 2.01723214 * u), 0.0, 1.0);
  out_color = vec4(rgb, 1.0);
}
