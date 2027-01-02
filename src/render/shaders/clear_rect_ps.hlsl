struct PSIn {
  float4 pos : SV_Position;
  float2 uv : TEXCOORD0;
};

cbuffer ClearRectPs : register(b0, space3) {
  float4 clear_color;
};

float4 main(PSIn input) : SV_Target0 {
  return clear_color;
}
