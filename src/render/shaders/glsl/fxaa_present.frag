#version 450

layout(location = 0) in vec2 in_uv;

layout(location = 0) out vec4 out_color;

layout(set = 2, binding = 0) uniform sampler2D src_tex;
layout(set = 2, binding = 1) uniform sampler2D gamma_lut_tex;

layout(set = 3, binding = 0, std140) uniform FxaaPresentPs {
  vec4 inv_size_and_mode;
};

vec3 ApplyXboxGammaLut(vec3 rgb) {
  vec3 c = clamp(rgb, 0.0, 1.0);
  float u_r = (c.r * 255.0 + 0.5) / 256.0;
  float u_g = (c.g * 255.0 + 0.5) / 256.0;
  float u_b = (c.b * 255.0 + 0.5) / 256.0;
  float r = textureLod(gamma_lut_tex, vec2(u_r, 0.5), 0.0).r;
  float g = textureLod(gamma_lut_tex, vec2(u_g, 0.5), 0.0).g;
  float b = textureLod(gamma_lut_tex, vec2(u_b, 0.5), 0.0).b;
  return vec3(r, g, b);
}

float ComputeLuma(vec3 rgb) {
  return dot(rgb, vec3(0.299, 0.587, 0.114));
}

float SampleLuma(vec2 uv) {
  return ComputeLuma(textureLod(src_tex, uv, 0.0).rgb);
}

void main() {
  vec2 uv = in_uv;
  vec2 rcp = inv_size_and_mode.xy;
  float fxaa_mode = inv_size_and_mode.z;
  bool gamma_on = inv_size_and_mode.w > 0.5;

  vec3 rgb_m = textureLod(src_tex, uv, 0.0).rgb;
  if (fxaa_mode < 0.5) {
    out_color = vec4(gamma_on ? ApplyXboxGammaLut(rgb_m) : rgb_m, 1.0);
    return;
  }
  bool extreme = fxaa_mode > 1.5;

  float luma_m = ComputeLuma(rgb_m);
  float luma_n = SampleLuma(uv + vec2(0.0, -rcp.y));
  float luma_s = SampleLuma(uv + vec2(0.0,  rcp.y));
  float luma_w = SampleLuma(uv + vec2(-rcp.x, 0.0));
  float luma_e = SampleLuma(uv + vec2( rcp.x, 0.0));

  float luma_max = max(luma_m, max(max(luma_n, luma_s), max(luma_w, luma_e)));
  float luma_min = min(luma_m, min(min(luma_n, luma_s), min(luma_w, luma_e)));
  float luma_range = luma_max - luma_min;

  float edge_threshold = extreme ? 0.063 : 0.166;
  float edge_threshold_min = extreme ? 0.0312 : 0.0833;
  if (luma_range < max(edge_threshold_min, luma_max * edge_threshold)) {
    out_color = vec4(gamma_on ? ApplyXboxGammaLut(rgb_m) : rgb_m, 1.0);
    return;
  }

  float luma_nw = SampleLuma(uv + vec2(-rcp.x, -rcp.y));
  float luma_ne = SampleLuma(uv + vec2( rcp.x, -rcp.y));
  float luma_sw = SampleLuma(uv + vec2(-rcp.x,  rcp.y));
  float luma_se = SampleLuma(uv + vec2( rcp.x,  rcp.y));

  float luma_ns = luma_n + luma_s;
  float luma_we = luma_w + luma_e;
  float luma_n_corners = luma_nw + luma_ne;
  float luma_s_corners = luma_sw + luma_se;
  float luma_w_corners = luma_nw + luma_sw;
  float luma_e_corners = luma_ne + luma_se;

  // Subpixel aliasing factor (FXAA 3.11).
  float subpix_luma_avg =
      (2.0 * (luma_ns + luma_we) + luma_n_corners + luma_s_corners) * (1.0 / 12.0);
  float subpix_range = clamp(abs(subpix_luma_avg - luma_m) / luma_range, 0.0, 1.0);
  float subpix_smooth = (-2.0 * subpix_range + 3.0) * subpix_range * subpix_range;
  float subpix_offset = subpix_smooth * subpix_smooth * 0.75;

  // Choose horizontal vs. vertical edge orientation.
  float edge_horiz = abs(luma_w_corners - 2.0 * luma_w) +
                     2.0 * abs(luma_ns - 2.0 * luma_m) +
                     abs(luma_e_corners - 2.0 * luma_e);
  float edge_vert = abs(luma_n_corners - 2.0 * luma_n) +
                    2.0 * abs(luma_we - 2.0 * luma_m) +
                    abs(luma_s_corners - 2.0 * luma_s);
  bool is_horizontal = edge_horiz >= edge_vert;

  // Choose the steeper perpendicular gradient side.
  float luma_1 = is_horizontal ? luma_n : luma_w;
  float luma_2 = is_horizontal ? luma_s : luma_e;
  float grad_1 = abs(luma_1 - luma_m);
  float grad_2 = abs(luma_2 - luma_m);
  bool is_1_steepest = grad_1 >= grad_2;

  float grad_scaled = 0.25 * max(grad_1, grad_2);
  float step_len = is_horizontal ? rcp.y : rcp.x;
  float luma_local_avg = 0.0;
  if (is_1_steepest) {
    step_len = -step_len;
    luma_local_avg = 0.5 * (luma_1 + luma_m);
  } else {
    luma_local_avg = 0.5 * (luma_2 + luma_m);
  }

  vec2 current_uv = uv;
  if (is_horizontal) {
    current_uv.y += step_len * 0.5;
  } else {
    current_uv.x += step_len * 0.5;
  }

  // Bidirectional edge-endpoint search (FXAA 3.11 Preset 12 = 5 steps, Preset 39 = 12 steps).
  vec2 offset = is_horizontal ? vec2(rcp.x, 0.0) : vec2(0.0, rcp.y);
  vec2 uv_n = current_uv - offset;
  vec2 uv_p = current_uv + offset;
  float luma_end_n = SampleLuma(uv_n) - luma_local_avg;
  float luma_end_p = SampleLuma(uv_p) - luma_local_avg;
  bool done_n = abs(luma_end_n) >= grad_scaled;
  bool done_p = abs(luma_end_p) >= grad_scaled;

  if (!extreme) {
    const float kStepsFast[4] = float[4](1.5, 2.0, 4.0, 12.0);
    for (int i = 0; i < 4; ++i) {
      if (done_n && done_p) {
        break;
      }
      float step_mult = kStepsFast[i];
      if (!done_n) {
        uv_n -= offset * step_mult;
        luma_end_n = SampleLuma(uv_n) - luma_local_avg;
        done_n = abs(luma_end_n) >= grad_scaled;
      }
      if (!done_p) {
        uv_p += offset * step_mult;
        luma_end_p = SampleLuma(uv_p) - luma_local_avg;
        done_p = abs(luma_end_p) >= grad_scaled;
      }
    }
  } else {
    const float kStepsExtreme[11] = float[11](
        1.0, 1.0, 1.0, 1.0, 1.5, 2.0, 2.0, 2.0, 2.0, 4.0, 8.0);
    for (int i = 0; i < 11; ++i) {
      if (done_n && done_p) {
        break;
      }
      float step_mult = kStepsExtreme[i];
      if (!done_n) {
        uv_n -= offset * step_mult;
        luma_end_n = SampleLuma(uv_n) - luma_local_avg;
        done_n = abs(luma_end_n) >= grad_scaled;
      }
      if (!done_p) {
        uv_p += offset * step_mult;
        luma_end_p = SampleLuma(uv_p) - luma_local_avg;
        done_p = abs(luma_end_p) >= grad_scaled;
      }
    }
  }

  float dist_n = is_horizontal ? (uv.x - uv_n.x) : (uv.y - uv_n.y);
  float dist_p = is_horizontal ? (uv_p.x - uv.x) : (uv_p.y - uv.y);

  bool is_dir_n = dist_n < dist_p;
  float dist_final = min(dist_n, dist_p);
  float edge_span = max(dist_n + dist_p, 1e-6);
  float pixel_offset = -dist_final / edge_span + 0.5;

  bool is_luma_m_smaller = luma_m < luma_local_avg;
  float luma_end_near = is_dir_n ? luma_end_n : luma_end_p;
  bool correct_variation = (luma_end_near < 0.0) != is_luma_m_smaller;

  float edge_offset = correct_variation ? pixel_offset : 0.0;
  float final_offset = max(edge_offset, subpix_offset);

  vec2 final_uv = uv;
  if (is_horizontal) {
    final_uv.y += final_offset * step_len;
  } else {
    final_uv.x += final_offset * step_len;
  }

  vec3 rgb_final = textureLod(src_tex, final_uv, 0.0).rgb;
  out_color = vec4(gamma_on ? ApplyXboxGammaLut(rgb_final) : rgb_final, 1.0);
}
