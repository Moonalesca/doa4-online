#version 450

layout(location = 0) out vec2 out_uv;

layout(set = 1, binding = 0, std140) uniform ClearRectVs {
  vec4 rect_ndc;
  vec4 depth_val;
};

void main() {
  const uint kCornerIndices[6] = uint[6](0u, 1u, 2u, 2u, 1u, 3u);
  uint corner = kCornerIndices[uint(gl_VertexIndex) % 6u];
  bool is_right = (corner & 1u) != 0u;
  bool is_bottom = (corner & 2u) != 0u;

  float x = is_right ? rect_ndc.z : rect_ndc.x;
  float y = is_bottom ? rect_ndc.w : rect_ndc.y;
  float u = is_right ? 1.0 : 0.0;
  float v = is_bottom ? 1.0 : 0.0;

  // SDL_GPU Vulkan uses negative viewport height (SDL_gpu_vulkan.c:7505), so do NOT flip Y.
  gl_Position = vec4(x, y, depth_val.x, 1.0);
  out_uv = vec2(u, v);
}
