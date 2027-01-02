struct PSIn {
  float4 pos : SV_Position;
  float2 uv : TEXCOORD0;
};

Texture2D<float> depth_tex : register(t0, space2);
SamplerState depth_smp : register(s0, space2);

float4 main(PSIn input) : SV_Target0 {
  float d = depth_tex.Sample(depth_smp, input.uv);
  return float4(d, d, d, 1.0);
}
