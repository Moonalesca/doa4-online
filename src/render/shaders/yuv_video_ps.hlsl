struct PsIn {
  float4 pos : SV_Position;
  float4 color : TEXCOORD0;
  float2 uv0 : TEXCOORD1;
  float2 uv1 : TEXCOORD2;
};

Texture2D texY : register(t0, space2);
SamplerState sampY : register(s0, space2);
Texture2D texU : register(t1, space2);
SamplerState sampU : register(s1, space2);
Texture2D texV : register(t2, space2);
SamplerState sampV : register(s2, space2);

float4 main(PsIn input) : SV_Target {
  float y = (texY.Sample(sampY, input.uv0).r - 16.0 / 255.0) * 1.16438356;
  float u = texU.Sample(sampU, input.uv0).r - 0.5;
  float v = texV.Sample(sampV, input.uv0).r - 0.5;
  float3 rgb = saturate(float3(
      y + 1.59602678 * v,
      y - 0.39176229 * u - 0.81296765 * v,
      y + 2.01723214 * u));
  return float4(rgb, 1.0);
}
