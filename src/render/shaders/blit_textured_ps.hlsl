struct PsIn {
  float4 pos : SV_Position;
  float4 color : TEXCOORD0;
  float2 uv0 : TEXCOORD1;
  float2 uv1 : TEXCOORD2;
};

Texture2D tex0 : register(t0, space2);
SamplerState samp0 : register(s0, space2);
Texture2D tex1 : register(t1, space2);
SamplerState samp1 : register(s1, space2);

cbuffer PsParams : register(b0, space3) {
  uint4 swizzle0;
  uint4 swizzle1;
  float4 alpha_test;
  uint4 mode_flags;
};

float SelectChannel(float4 v, uint sel) {
  float result = 1.0;
  if (sel == 0u) {
    result = v.r;
  } else if (sel == 1u) {
    result = v.g;
  } else if (sel == 2u) {
    result = v.b;
  } else if (sel == 3u) {
    result = v.a;
  } else if (sel == 4u) {
    result = 0.0;
  }
  return result;
}

float4 ApplySwizzle(float4 raw, uint4 sw) {
  return float4(SelectChannel(raw, sw.x),
                SelectChannel(raw, sw.y),
                SelectChannel(raw, sw.z),
                SelectChannel(raw, sw.w));
}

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
  float4 s0 = ApplySwizzle(tex0.Sample(samp0, input.uv0), swizzle0);
  float4 c;
  if (mode_flags.x != 0u) {
    if (mode_flags.y != 0u) {
      float4 bg = ApplySwizzle(tex1.Sample(samp1, input.uv1), swizzle1);
      c = float4(bg.rgb * input.color.rgb, s0.a * input.color.a);
    } else {
      c = float4(input.color.rgb, s0.a * input.color.a);
    }
  } else {
    c = s0 * input.color;
  }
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
