struct PsIn {
  float4 pos : SV_Position;
  float4 color : TEXCOORD0;
  float2 uv0 : TEXCOORD1;
  float2 uv1 : TEXCOORD2;
};

cbuffer PsParams : register(b0, space3) {
  uint4 swizzle0;
  uint4 swizzle1;
  float4 alpha_test;
  uint4 mode_flags;
};

void ApplyAlphaTest(float alpha) {
  if (alpha_test.x <= 0.5) {
    return;
  }
  uint func = (uint)max(alpha_test.y + 0.5, 0.0);
  float ref = alpha_test.z;
  bool passed = true;
  if (func == 0u) {
    passed = false;
  } else if (func == 1u) {
    passed = (alpha < ref);
  } else if (func == 2u) {
    passed = (alpha == ref);
  } else if (func == 3u) {
    passed = (alpha <= ref);
  } else if (func == 4u) {
    passed = (alpha > ref);
  } else if (func == 5u) {
    passed = (alpha != ref);
  } else if (func == 6u) {
    passed = (alpha >= ref);
  } else {
    passed = true;
  }
  if (!passed) {
    clip(-1.0);
  }
}

float4 main(PsIn input) : SV_Target {
  float4 c = input.color;
  ApplyAlphaTest(c.a);
  // C9a: Xenos MIN/MAX blending applies SRC_ALPHA before comparing with dst; D3D12 ignores it.
  if (mode_flags.z != 0u) {
    c.rgb *= c.a;
  }
  if (mode_flags.w != 0u) {
    c.a *= c.a;
  }
  return c;
}
