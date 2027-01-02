struct VSOut {
  float4 pos : SV_Position;
  float2 uv : TEXCOORD0;
};

cbuffer ClearRectVs : register(b0, space1) {
  float4 rect_ndc;
  float4 depth_val;
};

VSOut main(uint vid : SV_VertexID) {
  static const uint kCornerIndices[6] = {0u, 1u, 2u, 2u, 1u, 3u};
  uint corner = kCornerIndices[vid % 6u];
  bool is_right = (corner & 1u) != 0u;
  bool is_bottom = (corner & 2u) != 0u;

  float x = is_right ? rect_ndc.z : rect_ndc.x;
  float y = is_bottom ? rect_ndc.w : rect_ndc.y;
  float u = is_right ? 1.0 : 0.0;
  float v = is_bottom ? 1.0 : 0.0;

  VSOut output;
  output.pos = float4(x, y, depth_val.x, 1.0);
  output.uv = float2(u, v);
  return output;
}
