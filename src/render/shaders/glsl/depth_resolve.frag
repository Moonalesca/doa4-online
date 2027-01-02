#version 450

layout(location = 0) in vec2 in_uv;

layout(location = 0) out vec4 out_color;

layout(set = 2, binding = 0) uniform sampler2D depth_tex;

void main() {
  float d = texture(depth_tex, in_uv).r;
  out_color = vec4(d, d, d, 1.0);
}
