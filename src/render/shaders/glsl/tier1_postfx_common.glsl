// Shared SDL_GPU Vulkan GLSL 450 register ABI helpers for Tier 1 hand-written post-FX fragment
// shaders. Matches Native3DPsMetaUniforms (set=3, binding=1) and PsConsts (set=3, binding=0) 1:1.

layout(set = 3, binding = 0, std140) uniform PsConsts {
  vec4 c[16];
};

layout(set = 3, binding = 1, std140) uniform PsMeta {
  uvec4 bools;
  uvec4 loops[4];
  vec4 alpha_test;
  uvec4 tex_swiz[16];
  vec4 tex_dims[16];
};

layout(location = 0) out vec4 out_color0;

float GuestMul(float a, float b) {
  return (a == 0.0 || b == 0.0) ? 0.0 : (a * b);
}

vec3 GuestMul3(vec3 a, vec3 b) {
  return vec3(GuestMul(a.x, b.x), GuestMul(a.y, b.y), GuestMul(a.z, b.z));
}

vec4 GuestMul4(vec4 a, vec4 b) {
  return vec4(GuestMul(a.x, b.x), GuestMul(a.y, b.y), GuestMul(a.z, b.z), GuestMul(a.w, b.w));
}

vec4 GuestApplyBorder(vec4 value, vec2 uv, uint border_flags) {
  vec4 result = value;
  if ((border_flags & 7u) != 0u) {
    bool oob = (((border_flags & 1u) != 0u) && (uv.x < 0.0 || uv.x > 1.0)) ||
               (((border_flags & 2u) != 0u) && (uv.y < 0.0 || uv.y > 1.0));
    uint border_mode = (border_flags >> 3u) & 3u;
    vec4 border_color = vec4(0.0, 0.0, 0.0, 0.0);
    if (border_mode == 1u) {
      border_color = vec4(1.0, 1.0, 1.0, 1.0);
    } else if (border_mode == 2u) {
      border_color = vec4(0.5, 0.0, 0.5, 0.0);
    } else if (border_mode == 3u) {
      border_color = vec4(0.0, 0.5, 0.5, 0.0);
    }
    if (oob) {
      result = border_color;
    }
  }
  return result;
}

float GuestPwlGammaToLinear(float g) {
  float s = clamp(g, 0.0, 1.0);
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
  if (sign_mode != 0u) {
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

float GuestSelectChannel(vec4 v, uint sel) {
  float result = 0.0;
  if (sel == 0u) result = v.x;
  else if (sel == 1u) result = v.y;
  else if (sel == 2u) result = v.z;
  else if (sel == 3u) result = v.w;
  else if (sel == 5u) result = 1.0;
  return result;
}

vec4 GuestApplyTexSwiz(vec4 v, uvec4 swiz_pack) {
  vec4 r = v;
  uint packed = swiz_pack.x;
  if ((packed & 0x100000u) != 0u) {
    vec4 sw = v;
    if ((packed & 0xFFFu) != 0x688u) {
      sw = vec4(
          GuestSelectChannel(v, (packed >> 0u) & 7u),
          GuestSelectChannel(v, (packed >> 3u) & 7u),
          GuestSelectChannel(v, (packed >> 6u) & 7u),
          GuestSelectChannel(v, (packed >> 9u) & 7u));
    }
    r = sw;
    if ((packed & 0xFF000u) != 0u) {
      bool signed_int = (packed & 0x200000u) != 0u;
      r = vec4(
          GuestApplySign(sw.x, (packed >> 12u) & 3u, signed_int),
          GuestApplySign(sw.y, (packed >> 14u) & 3u, signed_int),
          GuestApplySign(sw.z, (packed >> 16u) & 3u, signed_int),
          GuestApplySign(sw.w, (packed >> 18u) & 3u, signed_int));
    }
  }
  if (swiz_pack.y != 0u) {
    r *= uintBitsToFloat(swiz_pack.y);
  }
  return r;
}

vec4 GuestSample2D(sampler2D tex, vec2 uv, uint slot) {
  vec4 raw = texture(tex, uv, tex_dims[slot].w);
  raw = GuestApplyBorder(raw, uv, tex_swiz[slot].z);
  return GuestApplyTexSwiz(raw, tex_swiz[slot]);
}

void GuestFinishPs(vec4 color) {
  if (alpha_test.x > 0.5) {
    uint func = uint(alpha_test.y + 0.5);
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
  out_color0 = color * exp_scale;
}
