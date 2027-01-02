#version 450

layout(location = 0) in vec3 in_pos;
layout(location = 1) in vec4 in_color;
layout(location = 2) in vec2 in_uv0;
layout(location = 3) in vec2 in_uv1;

layout(location = 0) out vec4 out_color;
layout(location = 1) out vec2 out_uv0;
layout(location = 2) out vec2 out_uv1;

layout(set = 1, binding = 0, std140) uniform VsParams {
  vec4 row0;
  vec4 row1;
  vec4 row2;
  vec4 row3;
  vec4 uv_scale;
};

void main() {
  // SDL_GPU Vulkan uses negative viewport height (SDL_gpu_vulkan.c:7505), so do NOT flip Y.
  gl_Position = row0 * in_pos.x + row1 * in_pos.y + row2 * in_pos.z + row3;
  out_color = in_color;
  out_uv0 = in_uv0 * uv_scale.xy;
  out_uv1 = in_uv1;
}
