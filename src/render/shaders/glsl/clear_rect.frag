#version 450

layout(location = 0) in vec2 in_uv;

layout(location = 0) out vec4 out_color;

layout(set = 3, binding = 0, std140) uniform ClearRectPs {
  vec4 clear_color;
};

void main() {
  out_color = clear_color;
}
