struct VsIn {
  float3 pos : TEXCOORD0;
  float4 color : TEXCOORD1;
  float2 uv0 : TEXCOORD2;
  float2 uv1 : TEXCOORD3;
};

struct VsOut {
  float4 pos : SV_Position;
  float4 color : TEXCOORD0;
  float2 uv0 : TEXCOORD1;
  float2 uv1 : TEXCOORD2;
};

cbuffer VsParams : register(b0, space1) {
  float4 row0;
  float4 row1;
  float4 row2;
  float4 row3;
  float4 uv_scale;
};

VsOut main(VsIn input) {
  VsOut output;
  output.pos = row0 * input.pos.x + row1 * input.pos.y + row2 * input.pos.z + row3;
  output.color = input.color;
  output.uv0 = input.uv0 * uv_scale.xy;
  output.uv1 = input.uv1;
  return output;
}
