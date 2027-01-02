// Shared SDL_GPU SM5_1 register ABI helpers for Tier 1 hand-written post-FX pixel shaders.
// Matches Native3DPsMetaUniforms (cbuffer PsMeta at b1, space3) and PsConsts (b0, space3) 1:1.

cbuffer PsConsts : register(b0, space3) {
  float4 c[16];
};

cbuffer PsMeta : register(b1, space3) {
  uint4 bools;
  uint4 loops[4];
  float4 alpha_test;
  uint4 tex_swiz[16];
  float4 tex_dims[16];
};

struct Tier1PsOut {
  float4 color0 : SV_Target0;
};

float GuestMul(float a, float b) {
  return (a == 0.0 || b == 0.0) ? 0.0 : (a * b);
}

float3 GuestMul3(float3 a, float3 b) {
  return ((a == 0.0) || (b == 0.0)) ? float3(0.0, 0.0, 0.0) : (a * b);
}

float4 GuestMul4(float4 a, float4 b) {
  return ((a == 0.0) || (b == 0.0)) ? float4(0.0, 0.0, 0.0, 0.0) : (a * b);
}

float4 GuestApplyBorder(float4 value, float2 uv, uint border_flags) {
  float4 result = value;
  [branch] if ((border_flags & 7u) != 0u) {
    bool oob = (((border_flags & 1u) != 0u) && (uv.x < 0.0 || uv.x > 1.0)) ||
               (((border_flags & 2u) != 0u) && (uv.y < 0.0 || uv.y > 1.0));
    uint border_mode = (border_flags >> 3u) & 3u;
    float4 border_color = float4(0.0, 0.0, 0.0, 0.0);
    if (border_mode == 1u) {
      border_color = float4(1.0, 1.0, 1.0, 1.0);
    } else if (border_mode == 2u) {
      border_color = float4(0.5, 0.0, 0.5, 0.0);
    } else if (border_mode == 3u) {
      border_color = float4(0.0, 0.5, 0.5, 0.0);
    }
    if (oob) {
      result = border_color;
    }
  }
  return result;
}

float GuestPwlGammaToLinear(float g) {
  float s = saturate(g);
  bool b1 = s >= (64.0 / 255.0);
  bool b2 = s >= (96.0 / 255.0);
  bool b3 = s >= (192.0 / 255.0);
  float scale = b3 ? (8.0 / 1024.0)
                   : (b2 ? (4.0 / 1024.0) : (b1 ? (2.0 / 1024.0) : (1.0 / 1024.0)));
  float bias = b3 ? -1024.0 : (b2 ? -256.0 : (b1 ? -64.0 : 0.0));
  float v = s * (255.0 * 1024.0) * scale + bias;
  v += trunc(v * scale);
  return v * (1.0 / 1023.0);
}

float GuestApplySign(float v, uint sign_mode, bool signed_int) {
  float result = v;
  [branch] if (sign_mode != 0u) {
    if (sign_mode == 2u) {
      result = v * 2.0 - 1.0;
    } else if (sign_mode == 3u) {
      result = GuestPwlGammaToLinear(v);
    } else if (sign_mode == 1u && signed_int) {
      float b = v * 255.0;
      result = (v >= 0.5) ? max((b - 256.0) / 127.0, -1.0) : (b / 127.0);
    }
  }
  return result;
}

float GuestSelectChannel(float4 v, uint sel) {
  float result = 0.0;
  if (sel == 0u) result = v.x;
  else if (sel == 1u) result = v.y;
  else if (sel == 2u) result = v.z;
  else if (sel == 3u) result = v.w;
  else if (sel == 5u) result = 1.0;
  return result;
}

float4 GuestApplyTexSwiz(float4 v, uint4 swiz_pack) {
  float4 r = v;
  uint packed = swiz_pack.x;
  [branch] if ((packed & 0x100000u) != 0u) {
    float4 sw = v;
    [branch] if ((packed & 0xFFFu) != 0x688u) {
      sw = float4(
          GuestSelectChannel(v, (packed >> 0u) & 7u),
          GuestSelectChannel(v, (packed >> 3u) & 7u),
          GuestSelectChannel(v, (packed >> 6u) & 7u),
          GuestSelectChannel(v, (packed >> 9u) & 7u));
    }
    r = sw;
    [branch] if ((packed & 0xFF000u) != 0u) {
      bool signed_int = (packed & 0x200000u) != 0u;
      r = float4(
          GuestApplySign(sw.x, (packed >> 12u) & 3u, signed_int),
          GuestApplySign(sw.y, (packed >> 14u) & 3u, signed_int),
          GuestApplySign(sw.z, (packed >> 16u) & 3u, signed_int),
          GuestApplySign(sw.w, (packed >> 18u) & 3u, signed_int));
    }
  }
  [branch] if (swiz_pack.y != 0u) {
    r *= asfloat(swiz_pack.y);
  }
  return r;
}

float4 GuestSample2D(Texture2D tex, SamplerState smp, float2 uv, uint slot) {
  float4 raw = tex.SampleBias(smp, uv, tex_dims[slot].w);
  raw = GuestApplyBorder(raw, uv, tex_swiz[slot].z);
  return GuestApplyTexSwiz(raw, tex_swiz[slot]);
}

Tier1PsOut GuestFinishPs(float4 color) {
  if (alpha_test.x > 0.5) {
    uint func = (uint)(alpha_test.y + 0.5);
    float a = color.a;
    float ref = alpha_test.z;
    bool alpha_pass = true;
    if (func == 0u) alpha_pass = false;
    else if (func == 1u) alpha_pass = (a < ref);
    else if (func == 2u) alpha_pass = (a == ref);
    else if (func == 3u) alpha_pass = (a <= ref);
    else if (func == 4u) alpha_pass = (a > ref);
    else if (func == 5u) alpha_pass = (a != ref);
    else if (func == 6u) alpha_pass = (a >= ref);
    if (!alpha_pass) {
      discard;
    }
  }
  float exp_scale = (alpha_test.w != 0.0) ? alpha_test.w : 1.0;
  Tier1PsOut out_p;
  out_p.color0 = color * exp_scale;
  return out_p;
}
