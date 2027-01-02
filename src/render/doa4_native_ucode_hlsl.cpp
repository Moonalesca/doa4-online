// Clean-binding Xenos microcode -> HLSL SM5_1 translator for doa4_native Tier 2 shaders.
// No C++14 digit separators are used in this file (tools/rollback_patch.py compatibility).

#include "render/doa4_native_ucode_hlsl.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "render/doa4_native_ucode_common.h"

namespace doa4::native_render {
namespace {

using namespace doa4::native_render::ucode_detail;

void EmitHelpers(std::ostringstream& ss, const PreScanState& st) {
  if (st.uses_xe_mul) {
    ss << "float xe_mul(float a, float b) {\n"
       << "  return (a == 0.0 || b == 0.0) ? 0.0 : (a * b);\n"
       << "}\n"
       << "float2 xe_mul2(float2 a, float2 b) {\n"
       << "  return ((a == 0.0) || (b == 0.0)) ? 0.0 : (a * b);\n"
       << "}\n"
       << "float3 xe_mul3(float3 a, float3 b) {\n"
       << "  return ((a == 0.0) || (b == 0.0)) ? 0.0 : (a * b);\n"
       << "}\n"
       << "float4 xe_mul4(float4 a, float4 b) {\n"
       << "  return ((a == 0.0) || (b == 0.0)) ? 0.0 : (a * b);\n"
       << "}\n";
  }
  if (st.uses_muls_prev2) {
    ss << "float xe_muls_prev2(float a, float b, float prev) {\n"
       << "  const float fmax = 3.402823466e+38;\n"
       << "  if (prev == -fmax || !isfinite(prev) || !isfinite(b) || b <= 0.0) return -fmax;\n"
       << "  return xe_mul(a, prev);\n"
       << "}\n";
  }
  if (st.uses_rcpc) {
    ss << "float xe_rcpc(float x) {\n"
       << "  float t = (x == 1.0) ? 1.0 : (1.0 / x);\n"
       << "  if (isinf(t)) return (t < 0.0) ? -3.402823466e+38 : 3.402823466e+38;\n"
       << "  return t;\n"
       << "}\n";
  }
  if (st.uses_rcpf) {
    ss << "float xe_rcpf(float x) {\n"
       << "  float t = (x == 1.0) ? 1.0 : (1.0 / x);\n"
       << "  return isinf(t) ? asfloat(asuint(t) & 0x80000000u) : t;\n"
       << "}\n";
  }
  if (st.uses_rsqc) {
    ss << "float xe_rsqc(float x) {\n"
       << "  float t = (x == 1.0) ? 1.0 : (1.0 / sqrt(x));\n"
       << "  if (isinf(t)) return (t < 0.0) ? -3.402823466e+38 : 3.402823466e+38;\n"
       << "  return t;\n"
       << "}\n";
  }
  if (st.uses_rsqf) {
    ss << "float xe_rsqf(float x) {\n"
       << "  float t = (x == 1.0) ? 1.0 : (1.0 / sqrt(x));\n"
       << "  return isinf(t) ? asfloat(asuint(t) & 0x80000000u) : t;\n"
       << "}\n";
  }
  if (st.uses_logc) {
    ss << "float xe_logc(float x) {\n"
       << "  float t = (x == 1.0) ? 0.0 : log2(x);\n"
       << "  return (t == asfloat(0xFF800000u)) ? -3.402823466e+38 : t;\n"
       << "}\n";
  }
  if (st.uses_cube_dir) {
    ss << "float3 xe_cube_dir(float sc, float tc, float face_f) {\n"
       << "  float s = sc * 2.0 - 3.0;\n"
       << "  float t = tc * 2.0 - 3.0;\n"
       << "  uint face = min((uint)max(face_f, 0.0), 5u);\n"
       << "  bool neg = (face & 1u) != 0u;\n"
       << "  uint axis = face >> 1u;\n"
       << "  float3 dir = float3(neg ? -s : s, -t, neg ? -1.0 : 1.0);\n"
       << "  if (axis == 0u) dir = float3(neg ? -1.0 : 1.0, -t, neg ? s : -s);\n"
       << "  else if (axis == 1u) dir = float3(s, neg ? -1.0 : 1.0, neg ? -t : t);\n"
       << "  return dir;\n"
       << "}\n";
  }
  if (st.uses_tex_swiz) {
    ss << "float4 xe_apply_border(float4 v, float3 uvc, uint bflags) {\n"
       << "  [branch] if ((bflags & 7u) == 0u) return v;\n"
       << "  bool oob = (((bflags & 1u) != 0u) && (uvc.x < 0.0 || uvc.x > 1.0)) ||\n"
       << "             (((bflags & 2u) != 0u) && (uvc.y < 0.0 || uvc.y > 1.0)) ||\n"
       << "             (((bflags & 4u) != 0u) && (uvc.z < 0.0 || uvc.z > 1.0));\n"
       << "  uint bc = (bflags >> 3u) & 3u;\n"
       << "  float4 col = (bc == 1u) ? float4(1.0, 1.0, 1.0, 1.0)\n"
       << "             : ((bc == 2u) ? float4(0.5, 0.0, 0.5, 0.0)\n"
       << "             : ((bc == 3u) ? float4(0.0, 0.5, 0.5, 0.0)\n"
       << "                           : float4(0.0, 0.0, 0.0, 0.0)));\n"
       << "  return oob ? col : v;\n"
       << "}\n"
       << "float xe_pwl_gamma_to_linear(float g) {\n"
       << "  float s = saturate(g);\n"
       << "  bool b1 = s >= (64.0 / 255.0);\n"
       << "  bool b2 = s >= (96.0 / 255.0);\n"
       << "  bool b3 = s >= (192.0 / 255.0);\n"
       << "  float sc = b3 ? (8.0 / 1024.0) : (b2 ? (4.0 / 1024.0) : (b1 ? (2.0 / 1024.0) : (1.0 / 1024.0)));\n"
       << "  float bi = b3 ? -1024.0 : (b2 ? -256.0 : (b1 ? -64.0 : 0.0));\n"
       << "  float v = s * (255.0 * 1024.0) * sc + bi;\n"
       << "  v += trunc(v * sc);\n"
       << "  return v * (1.0 / 1023.0);\n"
       << "}\n"
       << "float xe_apply_sign(float v, uint sgn, bool signed_int) {\n"
       << "  float b = v * 255.0;\n"
       << "  float s1 = (v >= 0.5) ? max((b - 256.0) / 127.0, -1.0) : (b / 127.0);\n"
       << "  float s2 = v * 2.0 - 1.0;\n"
       << "  float s3 = xe_pwl_gamma_to_linear(v);\n"
       << "  float r = (sgn == 3u) ? s3 : v;\n"
       << "  r = (sgn == 2u) ? s2 : r;\n"
       << "  r = (sgn == 1u && signed_int) ? s1 : r;\n"
       << "  return r;\n"
       << "}\n"
       << "float xe_sel_comp(float4 v, uint sel) {\n"
       << "  float r = (sel == 5u) ? 1.0 : 0.0;\n"
       << "  r = (sel == 3u) ? v.w : r;\n"
       << "  r = (sel == 2u) ? v.z : r;\n"
       << "  r = (sel == 1u) ? v.y : r;\n"
       << "  r = (sel == 0u) ? v.x : r;\n"
       << "  return r;\n"
       << "}\n"
       << "float4 xe_apply_tex_swiz(float4 v, uint4 swiz_pack) {\n"
       << "  float4 r = v;\n"
       << "  uint packed = swiz_pack.x;\n"
       << "  [branch] if ((packed & 0x100000u) != 0u) {\n"
       << "    float4 c = v;\n"
       << "    [branch] if ((packed & 0xFFFu) != 0x688u) {\n"
       << "      c = float4(\n"
       << "        xe_sel_comp(v, (packed >> 0u) & 7u),\n"
       << "        xe_sel_comp(v, (packed >> 3u) & 7u),\n"
       << "        xe_sel_comp(v, (packed >> 6u) & 7u),\n"
       << "        xe_sel_comp(v, (packed >> 9u) & 7u));\n"
       << "    }\n"
       << "    r = c;\n"
       << "    [branch] if ((packed & 0xFF000u) != 0u) {\n"
       << "      bool signed_int = (packed & 0x200000u) != 0u;\n"
       << "      r = float4(\n"
       << "        xe_apply_sign(c.x, (packed >> 12u) & 3u, signed_int),\n"
       << "        xe_apply_sign(c.y, (packed >> 14u) & 3u, signed_int),\n"
       << "        xe_apply_sign(c.z, (packed >> 16u) & 3u, signed_int),\n"
       << "        xe_apply_sign(c.w, (packed >> 18u) & 3u, signed_int));\n"
       << "    }\n"
       << "  }\n"
       << "  [branch] if (swiz_pack.y != 0u) {\n"
       << "    r *= asfloat(swiz_pack.y);\n"
       << "  }\n"
       << "  return r;\n"
       << "}\n";
  }
  if (st.uses_bswap) {
    ss << "uint xe_bswap32(uint v, uint mode) {\n"
       << "  uint b16 = ((v & 0x00FF00FFu) << 8u) | ((v >> 8u) & 0x00FF00FFu);\n"
       << "  v = (mode == 1u || mode == 2u) ? b16 : v;\n"
       << "  return (mode >= 2u) ? ((v >> 16u) | (v << 16u)) : v;\n"
       << "}\n"
       << "float xe_unpack_bits(uint word, uint off, uint width, bool is_signed, bool is_int, uint rf_mode) {\n"
       << "  uint u = (word >> off) & ((1u << width) - 1u);\n"
       << "  if (is_signed) {\n"
       << "    int s = ((int)(u << (32u - width))) >> (32u - width);\n"
       << "    float f = (float)s;\n"
       << "    if (is_int) return f;\n"
       << "    if (rf_mode == 1u) {\n"
       << "      float z = 1.0 / (float)((1u << width) - 1u);\n"
       << "      return f * (2.0 * z) + z;\n"
       << "    }\n"
       << "    if (width > 2u) f /= (float)((1u << (width - 1u)) - 1u);\n"
       << "    return max(f, -1.0);\n"
       << "  }\n"
       << "  float fu = (float)u;\n"
       << "  if (is_int) return fu;\n"
       << "  return (width > 1u) ? (fu / (float)((1u << width) - 1u)) : fu;\n"
       << "}\n";
  }
  const auto has_fmt = [&](VertexFormat f) { return st.uses_vf_fmt[static_cast<uint32_t>(f)]; };
  if (has_fmt(VertexFormat::k_8_8_8_8)) {
    ss << "float4 xe_unpack_8_8_8_8(uint w, bool s, bool i, uint rf) {\n"
       << "  return float4(xe_unpack_bits(w, 0u, 8u, s, i, rf), xe_unpack_bits(w, 8u, 8u, s, i, rf),\n"
       << "                xe_unpack_bits(w, 16u, 8u, s, i, rf), xe_unpack_bits(w, 24u, 8u, s, i, rf));\n"
       << "}\n";
  }
  if (has_fmt(VertexFormat::k_2_10_10_10)) {
    ss << "float4 xe_unpack_2_10_10_10(uint w, bool s, bool i, uint rf) {\n"
       << "  return float4(xe_unpack_bits(w, 0u, 10u, s, i, rf), xe_unpack_bits(w, 10u, 10u, s, i, rf),\n"
       << "                xe_unpack_bits(w, 20u, 10u, s, i, rf), xe_unpack_bits(w, 30u, 2u, s, i, rf));\n"
       << "}\n";
  }
  if (has_fmt(VertexFormat::k_10_11_11)) {
    ss << "float4 xe_unpack_10_11_11(uint w, bool s, bool i, uint rf) {\n"
       << "  return float4(xe_unpack_bits(w, 0u, 11u, s, i, rf), xe_unpack_bits(w, 11u, 11u, s, i, rf),\n"
       << "                xe_unpack_bits(w, 22u, 10u, s, i, rf), 0.0);\n"
       << "}\n";
  }
  if (has_fmt(VertexFormat::k_11_11_10)) {
    ss << "float4 xe_unpack_11_11_10(uint w, bool s, bool i, uint rf) {\n"
       << "  return float4(xe_unpack_bits(w, 0u, 10u, s, i, rf), xe_unpack_bits(w, 10u, 11u, s, i, rf),\n"
       << "                xe_unpack_bits(w, 21u, 11u, s, i, rf), 0.0);\n"
       << "}\n";
  }
  if (has_fmt(VertexFormat::k_16_16)) {
    ss << "float4 xe_unpack_16_16(uint w, bool s, bool i, uint rf) {\n"
       << "  return float4(xe_unpack_bits(w, 0u, 16u, s, i, rf), xe_unpack_bits(w, 16u, 16u, s, i, rf), 0.0, 0.0);\n"
       << "}\n";
  }
  if (has_fmt(VertexFormat::k_16_16_16_16)) {
    ss << "float4 xe_unpack_16_16_16_16(uint w0, uint w1, bool s, bool i, uint rf) {\n"
       << "  return float4(xe_unpack_bits(w0, 0u, 16u, s, i, rf), xe_unpack_bits(w0, 16u, 16u, s, i, rf),\n"
       << "                xe_unpack_bits(w1, 0u, 16u, s, i, rf), xe_unpack_bits(w1, 16u, 16u, s, i, rf));\n"
       << "}\n";
  }
  if (has_fmt(VertexFormat::k_16_16_FLOAT) || has_fmt(VertexFormat::k_16_16_16_16_FLOAT)) {
    ss << "float xe_f16_to_f32(uint h) {\n"
       << "  uint u = h & 0xFFFFu;\n"
       << "  uint hi = ((u & 0x8000u) << 16u) | ((31u + 112u) << 23u) | ((u & 0x3FFu) << 13u);\n"
       << "  return ((u & 0x7C00u) == 0x7C00u) ? asfloat(hi) : f16tof32(u);\n"
       << "}\n";
  }
  if (has_fmt(VertexFormat::k_16_16_FLOAT)) {
    ss << "float4 xe_unpack_16_16_float(uint w) {\n"
       << "  return float4(xe_f16_to_f32(w & 0xFFFFu), xe_f16_to_f32(w >> 16u), 0.0, 0.0);\n"
       << "}\n";
  }
  if (has_fmt(VertexFormat::k_16_16_16_16_FLOAT)) {
    ss << "float4 xe_unpack_16_16_16_16_float(uint w0, uint w1) {\n"
       << "  return float4(xe_f16_to_f32(w0 & 0xFFFFu), xe_f16_to_f32(w0 >> 16u),\n"
       << "                xe_f16_to_f32(w1 & 0xFFFFu), xe_f16_to_f32(w1 >> 16u));\n"
       << "}\n";
  }
  if (has_fmt(VertexFormat::k_32) || has_fmt(VertexFormat::k_32_32) ||
      has_fmt(VertexFormat::k_32_32_32_32)) {
    ss << "float xe_unpack_32(uint w, bool s, bool i, uint rf) {\n"
       << "  if (s) {\n"
       << "    float f = (float)((int)w);\n"
       << "    if (i) return f;\n"
       << "    if (rf == 1u) return f * (1.0 / 2147483647.5) + (0.5 / 2147483647.5);\n"
       << "    return f * (1.0 / 2147483647.0);\n"
       << "  }\n"
       << "  float fu = (float)w;\n"
       << "  return i ? fu : (fu * (1.0 / 4294967295.0));\n"
       << "}\n";
  }
}

std::string FormatVecExpr(const AluInstruction& op,
                          const PreScanState& st,
                          std::string& kill_pre,
                          std::string& side_eff) {
  const AluVectorOpcode vop = op.GetVectorOpcode();
  const std::string s0 = FormatAluOperand(op, 1, st, false, 0u);
  const std::string s1 = GetVecOpCount(vop) >= 2u ? FormatAluOperand(op, 2, st, false, 0u) : "";
  const std::string s2 = GetVecOpCount(vop) >= 3u ? FormatAluOperand(op, 3, st, false, 0u) : "";

  switch (vop) {
    case AluVectorOpcode::kAdd:
      return "(" + s0 + " + " + s1 + ")";
    case AluVectorOpcode::kMul:
      return "xe_mul4(" + s0 + ", " + s1 + ")";
    case AluVectorOpcode::kMad:
      return "(xe_mul4(" + s0 + ", " + s1 + ") + " + s2 + ")";
    case AluVectorOpcode::kMax:
      return "((" + s0 + " >= " + s1 + ") ? " + s0 + " : " + s1 + ")";
    case AluVectorOpcode::kMin:
      return "((" + s0 + " < " + s1 + ") ? " + s0 + " : " + s1 + ")";
    case AluVectorOpcode::kSeq:
      return "float4(" + s0 + " == " + s1 + ")";
    case AluVectorOpcode::kSgt:
      return "float4(" + s0 + " > " + s1 + ")";
    case AluVectorOpcode::kSge:
      return "float4(" + s0 + " >= " + s1 + ")";
    case AluVectorOpcode::kSne:
      return "float4(" + s0 + " != " + s1 + ")";
    case AluVectorOpcode::kFrc:
      return "frac(" + s0 + ")";
    case AluVectorOpcode::kTrunc:
      return "trunc(" + s0 + ")";
    case AluVectorOpcode::kFloor:
      return "floor(" + s0 + ")";
    case AluVectorOpcode::kCndEq:
      return "((" + s0 + " == 0.0) ? " + s1 + " : " + s2 + ")";
    case AluVectorOpcode::kCndGe:
      return "((" + s0 + " >= 0.0) ? " + s1 + " : " + s2 + ")";
    case AluVectorOpcode::kCndGt:
      return "((" + s0 + " > 0.0) ? " + s1 + " : " + s2 + ")";
    case AluVectorOpcode::kDp4:
      return "(dot(xe_mul4(" + s0 + ", " + s1 + "), float4(1.0, 1.0, 1.0, 1.0)).xxxx)";
    case AluVectorOpcode::kDp3:
      return "(dot(xe_mul3(" + s0 + ".xyz, " + s1 + ".xyz), float3(1.0, 1.0, 1.0)).xxxx)";
    case AluVectorOpcode::kDp2Add:
      return "((dot(xe_mul2(" + s0 + ".xy, " + s1 + ".xy), float2(1.0, 1.0)) + " + s2 +
             ".x).xxxx)";
    case AluVectorOpcode::kCube: {
      // operands[0] carries .zzxy: x=cube_z, z=cube_x, w=cube_y.
      std::ostringstream e;
      e << "(abs(" << s0 << ".x) >= abs(" << s0 << ".z) && abs(" << s0 << ".x) >= abs(" << s0
        << ".w) ? float4(-" << s0 << ".w, (" << s0 << ".x < 0.0 ? -" << s0 << ".z : " << s0
        << ".z), 2.0 * " << s0 << ".x, (" << s0 << ".x < 0.0 ? 5.0 : 4.0)) : (abs(" << s0
        << ".w) >= abs(" << s0 << ".z) ? float4((" << s0 << ".w < 0.0 ? -" << s0 << ".x : " << s0
        << ".x), " << s0 << ".z, 2.0 * " << s0 << ".w, (" << s0 << ".w < 0.0 ? 3.0 : 2.0)) "
        << ": float4(-" << s0 << ".w, (" << s0 << ".z < 0.0 ? " << s0 << ".x : -" << s0
        << ".x), 2.0 * " << s0 << ".z, (" << s0 << ".z < 0.0 ? 1.0 : 0.0))))";
      return e.str();
    }
    case AluVectorOpcode::kMax4:
      return "(max(max(" + s0 + ".x, " + s0 + ".y), max(" + s0 + ".z, " + s0 + ".w)).xxxx)";
    case AluVectorOpcode::kSetpEqPush:
    case AluVectorOpcode::kSetpNePush:
    case AluVectorOpcode::kSetpGtPush:
    case AluVectorOpcode::kSetpGePush: {
      const char* cmp = "==";
      if (vop == AluVectorOpcode::kSetpNePush) cmp = "!=";
      else if (vop == AluVectorOpcode::kSetpGtPush) cmp = ">";
      else if (vop == AluVectorOpcode::kSetpGePush) cmp = ">=";
      side_eff += "next_p0 = ((" + s0 + ".w == 0.0) && (" + s1 + ".w " + cmp + " 0.0)); ";
      side_eff += "has_next_p0 = true; ";
      return "(((" + s0 + ".x == 0.0) && (" + s1 + ".x " + cmp + " 0.0)) ? 0.0 : (" + s0 +
             ".x + 1.0)).xxxx";
    }
    case AluVectorOpcode::kKillEq:
    case AluVectorOpcode::kKillGt:
    case AluVectorOpcode::kKillGe:
    case AluVectorOpcode::kKillNe: {
      const char* cmp = "==";
      if (vop == AluVectorOpcode::kKillGt) cmp = ">";
      else if (vop == AluVectorOpcode::kKillGe) cmp = ">=";
      else if (vop == AluVectorOpcode::kKillNe) cmp = "!=";
      kill_pre += "bool vec_kill = any(" + s0 + " " + cmp + " " + s1 + "); ";
      return "(vec_kill ? 1.0 : 0.0).xxxx";
    }
    case AluVectorOpcode::kDst:
      return "float4(1.0, xe_mul(" + s0 + ".y, " + s1 + ".y), " + s0 + ".z, " + s1 + ".w)";
    case AluVectorOpcode::kMaxA:
      side_eff += "next_a0 = clamp((int)floor(" + s0 + ".w + 0.5), -256, 255); ";
      side_eff += "has_next_a0 = true; ";
      return "((" + s0 + " >= " + s1 + ") ? " + s0 + " : " + s1 + ")";
    default:
      return "float4(0.0, 0.0, 0.0, 0.0)";
  }
}

std::string FormatScaExpr(const AluInstruction& op,
                          const PreScanState& st,
                          std::string& kill_pre,
                          std::string& side_eff) {
  const AluScalarOpcode sop = op.GetScalarOpcode();
  if (sop == AluScalarOpcode::kRetainPrev) {
    return "ps";
  }
  if (sop == AluScalarOpcode::kSetpClr) {
    side_eff += "next_p0 = false; has_next_p0 = true; ";
    return "3.402823466e+38";
  }

  std::string a;
  std::string b;
  if (ScaOpIsConstReg(sop)) {
    const uint32_t swz = op.GetSrcSwizzle(3);
    const bool crel = op.IsSrcConstAddressed(3);
    a = "c[" + FormatConstIndex(op.GetSrcReg(3), crel, op.IsConstAddressRegisterRelative(), st) + "]." +
        kCompChars[AluInstruction::GetSwizzledComponentIndex(swz, 3u)];
    b = FormatTempReg(op.GetScalarConstRegOpSrcTempReg(), false, st) + "." +
        kCompChars[AluInstruction::GetSwizzledComponentIndex(swz, 0u)];
    if (op.HasAbsConstants()) {
      a = "abs(" + a + ")";
      b = "abs(" + b + ")";
    }
    if (op.IsSrcNegated(3)) {
      a = "-(" + a + ")";
      b = "-(" + b + ")";
    }
  } else {
    a = FormatAluOperand(op, 3, st, true, 3u);
    if (ScaOpUsesTwoComps(sop)) {
      b = FormatAluOperand(op, 3, st, true, 0u);
    }
  }

  switch (sop) {
    case AluScalarOpcode::kAdds:
    case AluScalarOpcode::kAddsc0:
    case AluScalarOpcode::kAddsc1:
      return "(" + a + " + " + b + ")";
    case AluScalarOpcode::kAddsPrev:
      return "(" + a + " + ps)";
    case AluScalarOpcode::kMuls:
    case AluScalarOpcode::kMulsc0:
    case AluScalarOpcode::kMulsc1:
      return "xe_mul(" + a + ", " + b + ")";
    case AluScalarOpcode::kMulsPrev:
      return "xe_mul(" + a + ", ps)";
    case AluScalarOpcode::kMulsPrev2:
      return "xe_muls_prev2(" + a + ", " + b + ", ps)";
    case AluScalarOpcode::kMaxs:
      return "((" + a + " >= " + b + ") ? " + a + " : " + b + ")";
    case AluScalarOpcode::kMins:
      return "((" + a + " < " + b + ") ? " + a + " : " + b + ")";
    case AluScalarOpcode::kSeqs:
      return "((" + a + " == 0.0) ? 1.0 : 0.0)";
    case AluScalarOpcode::kSgts:
      return "((" + a + " > 0.0) ? 1.0 : 0.0)";
    case AluScalarOpcode::kSges:
      return "((" + a + " >= 0.0) ? 1.0 : 0.0)";
    case AluScalarOpcode::kSnes:
      return "((" + a + " != 0.0) ? 1.0 : 0.0)";
    case AluScalarOpcode::kFrcs:
      return "frac(" + a + ")";
    case AluScalarOpcode::kTruncs:
      return "trunc(" + a + ")";
    case AluScalarOpcode::kFloors:
      return "floor(" + a + ")";
    case AluScalarOpcode::kExp:
      return "((" + a + " == 0.0) ? 1.0 : exp2(" + a + "))";
    case AluScalarOpcode::kLogc:
      return "xe_logc(" + a + ")";
    case AluScalarOpcode::kLog:
      return "((" + a + " == 1.0) ? 0.0 : log2(" + a + "))";
    case AluScalarOpcode::kRcpc:
      return "xe_rcpc(" + a + ")";
    case AluScalarOpcode::kRcpf:
      return "xe_rcpf(" + a + ")";
    case AluScalarOpcode::kRcp:
      return "((" + a + " == 1.0) ? 1.0 : (1.0 / " + a + "))";
    case AluScalarOpcode::kRsqc:
      return "xe_rsqc(" + a + ")";
    case AluScalarOpcode::kRsqf:
      return "xe_rsqf(" + a + ")";
    case AluScalarOpcode::kRsq:
      return "((" + a + " == 1.0) ? 1.0 : (1.0 / sqrt(" + a + ")))";
    case AluScalarOpcode::kMaxAs:
      side_eff += "next_a0 = clamp((int)floor(" + a + " + 0.5), -256, 255); has_next_a0 = true; ";
      return "((" + a + " >= " + b + ") ? " + a + " : " + b + ")";
    case AluScalarOpcode::kMaxAsf:
      side_eff += "next_a0 = clamp((int)floor(" + a + "), -256, 255); has_next_a0 = true; ";
      return "((" + a + " >= " + b + ") ? " + a + " : " + b + ")";
    case AluScalarOpcode::kSubs:
    case AluScalarOpcode::kSubsc0:
    case AluScalarOpcode::kSubsc1:
      return "(" + a + " - " + b + ")";
    case AluScalarOpcode::kSubsPrev:
      return "(" + a + " - ps)";
    case AluScalarOpcode::kSetpEq:
      side_eff += "next_p0 = (" + a + " == 0.0); has_next_p0 = true; ";
      return "((" + a + " == 0.0) ? 0.0 : 1.0)";
    case AluScalarOpcode::kSetpNe:
      side_eff += "next_p0 = (" + a + " != 0.0); has_next_p0 = true; ";
      return "((" + a + " != 0.0) ? 0.0 : 1.0)";
    case AluScalarOpcode::kSetpGt:
      side_eff += "next_p0 = (" + a + " > 0.0); has_next_p0 = true; ";
      return "((" + a + " > 0.0) ? 0.0 : 1.0)";
    case AluScalarOpcode::kSetpGe:
      side_eff += "next_p0 = (" + a + " >= 0.0); has_next_p0 = true; ";
      return "((" + a + " >= 0.0) ? 0.0 : 1.0)";
    case AluScalarOpcode::kSetpInv:
      side_eff += "next_p0 = (" + a + " == 1.0); has_next_p0 = true; ";
      return "((" + a + " == 1.0) ? 0.0 : ((" + a + " == 0.0) ? 1.0 : " + a + "))";
    case AluScalarOpcode::kSetpPop:
      side_eff += "next_p0 = (" + a + " - 1.0 <= 0.0); has_next_p0 = true; ";
      return "((" + a + " - 1.0 <= 0.0) ? 0.0 : (" + a + " - 1.0))";
    case AluScalarOpcode::kSetpRstr:
      side_eff += "next_p0 = (" + a + " == 0.0); has_next_p0 = true; ";
      return "((" + a + " == 0.0) ? 0.0 : " + a + ")";
    case AluScalarOpcode::kKillsEq:
      kill_pre += "bool sca_kill = (" + a + " == 0.0); ";
      return "(sca_kill ? 1.0 : 0.0)";
    case AluScalarOpcode::kKillsGt:
      kill_pre += "bool sca_kill = (" + a + " > 0.0); ";
      return "(sca_kill ? 1.0 : 0.0)";
    case AluScalarOpcode::kKillsGe:
      kill_pre += "bool sca_kill = (" + a + " >= 0.0); ";
      return "(sca_kill ? 1.0 : 0.0)";
    case AluScalarOpcode::kKillsNe:
      kill_pre += "bool sca_kill = (" + a + " != 0.0); ";
      return "(sca_kill ? 1.0 : 0.0)";
    case AluScalarOpcode::kKillsOne:
      kill_pre += "bool sca_kill = (" + a + " == 1.0); ";
      return "(sca_kill ? 1.0 : 0.0)";
    case AluScalarOpcode::kSqrt:
      return "sqrt(" + a + ")";
    case AluScalarOpcode::kSin:
      return "sin(" + a + ")";
    case AluScalarOpcode::kCos:
      return "cos(" + a + ")";
    default:
      return "0.0";
  }
}

std::string FormatExportTargetName(const PreScanState& st,
                                   bool is_vs,
                                   uint32_t exp_reg,
                                   bool& out_valid) {
  out_valid = true;
  if (is_vs) {
    if (exp_reg == static_cast<uint32_t>(ExportRegister::kVSPosition)) {
      return "oPos";
    }
    if (exp_reg <= 15u) {
      for (const InterpInfo& info : st.vs_outputs) {
        if (info.reg_index == exp_reg) {
          return "out_v.o_" + std::to_string(exp_reg);
        }
      }
    }
  } else {
    if (exp_reg == static_cast<uint32_t>(ExportRegister::kPSColor0)) {
      return "oC0";
    }
    if (exp_reg == static_cast<uint32_t>(ExportRegister::kPSDepth)) {
      return "oDepth";
    }
  }
  out_valid = false;
  return "";
}

void EmitAluInstruction(std::ostringstream& ss,
                        const std::string& indent,
                        const AluInstruction& op,
                        const PreScanState& st,
                        bool is_vs) {
  const AluVectorOpcode vop = op.GetVectorOpcode();
  const AluScalarOpcode sop = op.GetScalarOpcode();
  const uint32_t vmask = op.GetVectorWriteMask();
  const uint32_t smask = op.GetScalarWriteMask();
  const bool is_export = op.IsExport();
  const bool do_vec = (vmask != 0u) || VecOpChangesState(vop);
  const bool do_sca = (smask != 0u) || ScaOpUpdatesPs(sop);
  const bool do_zero_export = is_export && op.IsScalarDestRelative() && ((~(vmask | smask)) & 0xFu) != 0u;
  if (!do_vec && !do_sca && !do_zero_export) {
    return;
  }

  std::string inner = indent;
  if (op.IsPredicated()) {
    ss << indent << "if (" << (op.GetPredicateCondition() ? "p0" : "!p0") << ") {\n";
    inner += "  ";
  } else {
    ss << indent << "{\n";
    inner += "  ";
  }

  std::string kill_pre;
  std::string side_eff;
  const bool vec_kills = VecOpKillsPixel(vop);
  const bool sca_kills = ScaOpKillsPixel(sop);
  if (st.uses_p0) {
    ss << inner << "bool next_p0 = p0; bool has_next_p0 = false;\n";
  }
  if (st.uses_a0) {
    ss << inner << "int next_a0 = a0; bool has_next_a0 = false;\n";
  }

  // Evaluate kill predicates and both vector/scalar operands strictly from pre-write registers (Review Focus #2).
  std::string vec_expr;
  std::string sca_expr;
  if (do_vec) {
    vec_expr = FormatVecExpr(op, st, kill_pre, side_eff);
  }
  if (do_sca) {
    sca_expr = FormatScaExpr(op, st, kill_pre, side_eff);
  }
  if (!kill_pre.empty()) {
    ss << inner << kill_pre << "\n";
  }
  if (do_vec) {
    ss << inner << "float4 vec_res = "
       << (op.IsVectorClamped() ? ("saturate(" + vec_expr + ")") : vec_expr) << ";\n";
  }
  if (do_sca) {
    if (op.IsScalarClamped() && ScaOpUpdatesPs(sop)) {
      ss << inner << "float sca_raw = " << sca_expr << ";\n";
      ss << inner << "float sca_res = saturate(sca_raw);\n";
    } else {
      ss << inner << "float sca_res = "
         << (op.IsScalarClamped() ? ("saturate(" + sca_expr + ")") : sca_expr) << ";\n";
    }
  }
  if (!side_eff.empty()) {
    ss << inner << side_eff << "\n";
  }

  if (is_export) {
    bool valid_exp = false;
    const uint32_t exp_reg = op.GetVectorDest();
    const std::string target = FormatExportTargetName(st, is_vs, exp_reg, valid_exp);
    const bool is_depth = (!is_vs && exp_reg == static_cast<uint32_t>(ExportRegister::kPSDepth));
    if (valid_exp) {
      for (uint32_t c = 0; c < 4u; ++c) {
        if (is_depth && c > 0u) {
          break;
        }
        const bool vb = ((vmask >> c) & 1u) != 0u;
        const bool sb = ((smask >> c) & 1u) != 0u;
        const std::string lhs = is_depth ? target : (target + "." + kCompChars[c]);
        if (vb && sb) {
          ss << inner << lhs << " = 1.0;\n";
        } else if (vb) {
          ss << inner << lhs << " = vec_res." << kCompChars[c] << ";\n";
        } else if (sb) {
          ss << inner << lhs << " = sca_res;\n";
        } else if (op.IsScalarDestRelative()) {
          ss << inner << lhs << " = 0.0;\n";
        }
      }
    }
  } else {
    if (vmask != 0u) {
      const std::string dst = FormatTempReg(op.GetVectorDest(), op.IsVectorDestRelative(), st);
      const std::string ms = FormatMask(vmask);
      ss << inner << dst << "." << ms << " = vec_res." << ms << ";\n";
    }
    if (smask != 0u) {
      const std::string dst = FormatTempReg(op.GetScalarDest(), op.IsScalarDestRelative(), st);
      const std::string ms = FormatMask(smask);
      if (ms.size() == 1u) {
        ss << inner << dst << "." << ms << " = sca_res;\n";
      } else {
        ss << inner << dst << "." << ms << " = float" << ms.size() << "(sca_res";
        for (size_t i = 1; i < ms.size(); ++i) {
          ss << ", sca_res";
        }
        ss << ");\n";
      }
    }
  }

  if (ScaOpUpdatesPs(sop)) {
    ss << inner << "ps = " << (op.IsScalarClamped() ? "sca_raw" : "sca_res") << ";\n";
  }
  if (st.uses_p0) {
    ss << inner << "if (has_next_p0) p0 = next_p0;\n";
  }
  if (st.uses_a0) {
    ss << inner << "if (has_next_a0) a0 = next_a0;\n";
  }
  if (!is_vs && (vec_kills || sca_kills)) {
    if (vec_kills && sca_kills) {
      ss << inner << "if (vec_kill || sca_kill) discard;\n";
    } else if (vec_kills) {
      ss << inner << "if (vec_kill) discard;\n";
    } else {
      ss << inner << "if (sca_kill) discard;\n";
    }
  }
  ss << indent << "}\n";
}

void EmitVfetchInstruction(std::ostringstream& ss,
                           const std::string& indent,
                           const ResolvedVfetch& vf,
                           uint32_t instr_idx,
                           const PreScanState& st) {
  std::string inner = indent;
  if (vf.predicated) {
    ss << indent << "if (" << (vf.pred_cond ? "p0" : "!p0") << ") {\n";
    inner += "  ";
  } else {
    ss << indent << "{\n";
    inner += "  ";
  }

  const auto hit = st.vf_slot_to_host.find(static_cast<uint8_t>(vf.vf_slot));
  const uint32_t host = (hit != st.vf_slot_to_host.end()) ? hit->second : 0u;
  const bool emit_full_addr =
      !vf.is_mini && (vf.uses_memory || st.force_addr_instrs.count(instr_idx) != 0u);
  if (emit_full_addr) {
    if (vf.stride_dwords != 0u) {
      const std::string src_r =
          FormatTempReg(vf.src_reg, vf.src_rel, st) + "." + kCompChars[vf.src_swiz & 3u];
      ss << inner << "int vf_idx = (int)floor(" << src_r
         << (vf.is_index_rounded ? " + 0.5" : "") << ");\n";
      ss << inner << "vf_byte_addr = (int)vf_info[" << host << "].x + vf_idx * "
         << (vf.stride_dwords * 4u) << ";\n";
    } else {
      ss << inner << "vf_byte_addr = (int)vf_info[" << host << "].x;\n";
    }
  }

  if (!vf.uses_memory) {
    const std::string dst = FormatTempReg(vf.dst_reg, vf.dst_rel, st);
    for (uint32_t c = 0; c < 4u; ++c) {
      const FetchDestinationSwizzle sw = GetFetchDestinationComponentSwizzle(vf.dst_swiz, c);
      if (sw == FetchDestinationSwizzle::k0) {
        ss << inner << dst << "." << kCompChars[c] << " = 0.0;\n";
      } else if (sw == FetchDestinationSwizzle::k1) {
        ss << inner << dst << "." << kCompChars[c] << " = 1.0;\n";
      }
    }
    ss << indent << "}\n";
    return;
  }

  std::string base_addr_var = "vf_byte_addr";
  if (vf.is_mini && vf.recompute_local_addr) {
    if (vf.stride_dwords != 0u) {
      const std::string src_r =
          FormatTempReg(vf.src_reg, vf.src_rel, st) + "." + kCompChars[vf.src_swiz & 3u];
      ss << inner << "int vf_idx = (int)floor(" << src_r
         << (vf.is_index_rounded ? " + 0.5" : "") << ");\n";
      ss << inner << "int vf_local_base = (int)vf_info[" << host << "].x + vf_idx * "
         << (vf.stride_dwords * 4u) << ";\n";
    } else {
      ss << inner << "int vf_local_base = (int)vf_info[" << host << "].x;\n";
    }
    base_addr_var = "vf_local_base";
  }

  const int32_t off_bytes = vf.offset_dwords * 4;
  ss << inner << "int vf_off = " << base_addr_var;
  if (off_bytes > 0) {
    ss << " + " << off_bytes;
  } else if (off_bytes < 0) {
    ss << " - " << (-off_bytes);
  }
  ss << ";\n";

  const uint32_t nwords = FormatWordCount(vf.format);
  ss << inner << "uint vf_end = vf_info[" << host << "].x + vf_info[" << host << "].y;\n";
  ss << inner << "uint vf_em = vf_info[" << host << "].z;\n";
  for (uint32_t w = 0; w < nwords; ++w) {
    const uint32_t badd = w * 4u;
    ss << inner << "uint vf_w" << w << " = ((vf_off + " << static_cast<int>(badd)
       << " >= (int)vf_info[" << host << "].x) && ((uint)(vf_off + " << static_cast<int>(badd + 4u)
       << ") <= vf_end)) ? xe_bswap32(vb_" << host << ".Load(((uint)(vf_off + "
       << static_cast<int>(badd) << ")) & ~3u), vf_em) : 0u;\n";
  }

  const char* s_str = vf.is_signed ? "true" : "false";
  const char* i_str = vf.is_integer ? "true" : "false";
  const char* rf_str = (vf.rf_mode == SignedRepeatingFractionMode::kNoZero) ? "1u" : "0u";
  std::string raw_expr = "float4(0.0, 0.0, 0.0, 0.0)";
  switch (vf.format) {
    case VertexFormat::k_8_8_8_8:
      raw_expr = std::string("xe_unpack_8_8_8_8(vf_w0, ") + s_str + ", " + i_str + ", " + rf_str + ")";
      break;
    case VertexFormat::k_2_10_10_10:
      raw_expr = std::string("xe_unpack_2_10_10_10(vf_w0, ") + s_str + ", " + i_str + ", " + rf_str + ")";
      break;
    case VertexFormat::k_10_11_11:
      raw_expr = std::string("xe_unpack_10_11_11(vf_w0, ") + s_str + ", " + i_str + ", " + rf_str + ")";
      break;
    case VertexFormat::k_11_11_10:
      raw_expr = std::string("xe_unpack_11_11_10(vf_w0, ") + s_str + ", " + i_str + ", " + rf_str + ")";
      break;
    case VertexFormat::k_16_16:
      raw_expr = std::string("xe_unpack_16_16(vf_w0, ") + s_str + ", " + i_str + ", " + rf_str + ")";
      break;
    case VertexFormat::k_16_16_16_16:
      raw_expr = std::string("xe_unpack_16_16_16_16(vf_w0, vf_w1, ") + s_str + ", " + i_str + ", " + rf_str + ")";
      break;
    case VertexFormat::k_16_16_FLOAT:
      raw_expr = "xe_unpack_16_16_float(vf_w0)";
      break;
    case VertexFormat::k_16_16_16_16_FLOAT:
      raw_expr = "xe_unpack_16_16_16_16_float(vf_w0, vf_w1)";
      break;
    case VertexFormat::k_32:
      raw_expr = std::string("float4(xe_unpack_32(vf_w0, ") + s_str + ", " + i_str + ", " + rf_str + "), 0.0, 0.0, 0.0)";
      break;
    case VertexFormat::k_32_32:
      raw_expr = std::string("float4(xe_unpack_32(vf_w0, ") + s_str + ", " + i_str + ", " + rf_str + "), xe_unpack_32(vf_w1, " + s_str + ", " + i_str + ", " + rf_str + "), 0.0, 0.0)";
      break;
    case VertexFormat::k_32_32_32_32:
      raw_expr = std::string("float4(xe_unpack_32(vf_w0, ") + s_str + ", " + i_str + ", " + rf_str + "), xe_unpack_32(vf_w1, " + s_str + ", " + i_str + ", " + rf_str + "), xe_unpack_32(vf_w2, " + s_str + ", " + i_str + ", " + rf_str + "), xe_unpack_32(vf_w3, " + s_str + ", " + i_str + ", " + rf_str + "))";
      break;
    case VertexFormat::k_32_FLOAT:
      raw_expr = "float4(asfloat(vf_w0), 0.0, 0.0, 0.0)";
      break;
    case VertexFormat::k_32_32_FLOAT:
      raw_expr = "float4(asfloat(vf_w0), asfloat(vf_w1), 0.0, 0.0)";
      break;
    case VertexFormat::k_32_32_32_FLOAT:
      raw_expr = "float4(asfloat(vf_w0), asfloat(vf_w1), asfloat(vf_w2), 0.0)";
      break;
    case VertexFormat::k_32_32_32_32_FLOAT:
      raw_expr = "float4(asfloat(vf_w0), asfloat(vf_w1), asfloat(vf_w2), asfloat(vf_w3))";
      break;
    default:
      break;
  }
  ss << inner << "float4 vf_raw = " << raw_expr << ";\n";
  if (vf.exp_adjust != 0) {
    ss << inner << "vf_raw *= ldexp(1.0, " << vf.exp_adjust << ");\n";
  }

  // Write dst components simultaneously via float4(...) when full mask, else masked.
  const std::string dst = FormatTempReg(vf.dst_reg, vf.dst_rel, st);
  uint32_t write_mask = 0u;
  std::string comps[4];
  for (uint32_t c = 0; c < 4u; ++c) {
    const FetchDestinationSwizzle sw = GetFetchDestinationComponentSwizzle(vf.dst_swiz, c);
    if (sw == FetchDestinationSwizzle::kKeep) {
      continue;
    }
    write_mask |= (1u << c);
    if (sw == FetchDestinationSwizzle::k0) {
      comps[c] = "0.0";
    } else if (sw == FetchDestinationSwizzle::k1) {
      comps[c] = "1.0";
    } else {
      comps[c] = std::string("vf_raw.") + kCompChars[static_cast<uint32_t>(sw) & 3u];
    }
  }
  if (write_mask == 0xFu) {
    ss << inner << dst << " = float4(" << comps[0] << ", " << comps[1] << ", " << comps[2] << ", "
       << comps[3] << ");\n";
  } else if (write_mask != 0u) {
    std::string lhs_mask = FormatMask(write_mask);
    std::ostringstream vals;
    uint32_t emitted = 0u;
    for (uint32_t c = 0; c < 4u; ++c) {
      if ((write_mask & (1u << c)) == 0u) {
        continue;
      }
      if (emitted++ > 0u) vals << ", ";
      vals << comps[c];
    }
    if (emitted == 1u) {
      ss << inner << dst << "." << lhs_mask << " = " << vals.str() << ";\n";
    } else {
      ss << inner << dst << "." << lhs_mask << " = float" << emitted << "(" << vals.str() << ");\n";
    }
  }
  ss << indent << "}\n";
}

void EmitTfetchInstruction(std::ostringstream& ss,
                           const std::string& indent,
                           const TextureFetchInstruction& top,
                           const PreScanState& st,
                           bool is_vs,
                           bool in_dynamic_loop) {
  std::string inner = indent;
  if (top.IsPredicated()) {
    ss << indent << "if (" << (top.GetPredicateCondition() ? "p0" : "!p0") << ") {\n";
    inner += "  ";
  } else {
    ss << indent << "{\n";
    inner += "  ";
  }

  const FetchOpcode fcode = top.GetOpcode();
  const uint32_t src_swz = top.GetSrcSwizzle();
  const std::string src_reg = FormatTempReg(top.GetSrcReg(), top.IsSrcRelative(), st);
  const std::string sc_x = src_reg + "." + kCompChars[src_swz & 3u];
  const std::string sc_y = src_reg + "." + kCompChars[(src_swz >> 2u) & 3u];
  const std::string sc_z = src_reg + "." + kCompChars[(src_swz >> 4u) & 3u];

  if (fcode == FetchOpcode::kSetTextureLOD) {
    ss << inner << "tex_lod = " << sc_x << ";\n" << indent << "}\n";
    return;
  }
  if (fcode == FetchOpcode::kSetTextureGradientsHorz) {
    ss << inner << "tex_grad_h = float3(" << sc_x << ", " << sc_y << ", " << sc_z << ");\n"
       << indent << "}\n";
    return;
  }
  if (fcode == FetchOpcode::kSetTextureGradientsVert) {
    ss << inner << "tex_grad_v = float3(" << sc_x << ", " << sc_y << ", " << sc_z << ");\n"
       << indent << "}\n";
    return;
  }

  const auto store_dst = [&](const std::string& val_name) {
    const std::string dst = FormatTempReg(top.GetDest(), top.IsDestRelative(), st);
    for (uint32_t c = 0; c < 4u; ++c) {
      const FetchDestinationSwizzle sw = GetFetchDestinationComponentSwizzle(top.GetDestSwizzle(), c);
      if (sw == FetchDestinationSwizzle::kKeep) continue;
      ss << inner << dst << "." << kCompChars[c] << " = ";
      if (sw == FetchDestinationSwizzle::k0) ss << "0.0;\n";
      else if (sw == FetchDestinationSwizzle::k1) ss << "1.0;\n";
      else ss << val_name << "." << kCompChars[static_cast<uint32_t>(sw) & 3u] << ";\n";
    }
  };

  if (fcode == FetchOpcode::kGetTextureGradients) {
    if (is_vs || in_dynamic_loop) {
      ss << inner << "float4 tf_res = float4(0.0, 0.0, 0.0, 0.0);\n";
    } else {
      ss << inner << "float2 gx = ddx_coarse(float2(" << sc_x << ", " << sc_y << "));\n";
      ss << inner << "float2 gy = ddy_coarse(float2(" << sc_x << ", " << sc_y << "));\n";
      ss << inner << "float4 tf_res = float4(gx.x, gy.x, gx.y, gy.y);\n";
    }
    store_dst("tf_res");
    ss << indent << "}\n";
    return;
  }
  if (fcode == FetchOpcode::kGetTextureBorderColorFrac) {
    ss << inner << "float4 tf_res = float4(0.0, 0.0, 0.0, 0.0);\n";
    store_dst("tf_res");
    ss << indent << "}\n";
    return;
  }

  const FetchOpDimension dim = top.GetDimension();
  const uint8_t ndim = NormalizeSamplerDim(dim);
  const uint8_t key = static_cast<uint8_t>((top.GetFetchConstantIndex() << 2u) |
                                           ((ndim == 0u ? 1u : ndim) & 3u));
  const auto sit = st.sampler_key_to_host.find(key);
  const uint32_t host = (sit != st.sampler_key_to_host.end()) ? sit->second : 0u;
  const std::string dims_var = "tex_dims[" + std::to_string(host) + "]";
  const std::string swiz_var = "tex_swiz[" + std::to_string(host) + "]";
  const std::string tex_var = "tex_" + std::to_string(host);
  const std::string smp_var = "smp_" + std::to_string(host);

  ss << inner << "float3 tc = float3(" << sc_x << ", "
     << (dim == FetchOpDimension::k1D ? "0.0" : sc_y) << ", "
     << ((dim == FetchOpDimension::k3DOrStacked || dim == FetchOpDimension::kCube) ? sc_z : "0.0")
     << ");\n";

  const float ox = top.GetOffsetX();
  const float oy = top.GetOffsetY();
  const float oz = top.GetOffsetZ();
  if (dim == FetchOpDimension::kCube) {
    if (!is_vs) {
      if (top.HasUnnormalizedCoordinates()) {
        if (ox != 0.0f || oy != 0.0f) {
          ss << inner << "tc.xy = (tc.xy + float2(" << FormatFloat(ox) << ", " << FormatFloat(oy)
             << ")) * " << dims_var << ".xy;\n";
        } else {
          ss << inner << "tc.xy *= " << dims_var << ".xy;\n";
        }
      } else if (ox != 0.0f || oy != 0.0f) {
        ss << inner << "tc.xy += float2(" << FormatFloat(ox) << ", " << FormatFloat(oy) << ") * "
           << dims_var << ".xy;\n";
      }
    }
    ss << inner << "float3 uv = xe_cube_dir(tc.x, tc.y, tc.z + " << FormatFloat(oz) << ");\n";
  } else if (dim == FetchOpDimension::k3DOrStacked) {
    if (!is_vs) {
      if (top.HasUnnormalizedCoordinates()) {
        ss << inner << "tc.xyz = (tc.xyz + float3(" << FormatFloat(ox) << ", " << FormatFloat(oy)
           << ", " << FormatFloat(oz) << ")) * " << dims_var << ".xyz;\n";
      } else if (ox != 0.0f || oy != 0.0f || oz != 0.0f) {
        ss << inner << "tc.xyz += float3(" << FormatFloat(ox) << ", " << FormatFloat(oy) << ", "
           << FormatFloat(oz) << ") * " << dims_var << ".xyz;\n";
      }
    }
    ss << inner << "float3 uv = tc.xyz;\n";
  } else {
    if (!is_vs) {
      if (top.HasUnnormalizedCoordinates()) {
        ss << inner << "tc.xy = (tc.xy + float2(" << FormatFloat(ox) << ", " << FormatFloat(oy)
           << ")) * " << dims_var << ".xy;\n";
      } else if (ox != 0.0f || oy != 0.0f) {
        ss << inner << "tc.xy += float2(" << FormatFloat(ox) << ", " << FormatFloat(oy) << ") * "
           << dims_var << ".xy;\n";
      }
    }
    ss << inner << "float2 uv = tc.xy;\n";
  }

  if (fcode == FetchOpcode::kGetTextureComputedLOD) {
    if (is_vs || in_dynamic_loop) {
      ss << inner << "float4 tf_res = float4(0.0, 0.0, 0.0, 0.0);\n";
    } else {
      ss << inner << "float tf_l = " << tex_var << ".CalculateLevelOfDetailUnclamped(" << smp_var
         << ", uv);\n";
      ss << inner << "float4 tf_res = float4(tf_l, 0.0, 0.0, 0.0);\n";
    }
    store_dst("tf_res");
    ss << indent << "}\n";
    return;
  }
  if (fcode == FetchOpcode::kGetTextureWeights) {
    if (is_vs) {
      ss << inner << "float4 tf_res = float4(0.0, 0.0, 0.0, 0.0);\n";
    } else if (dim == FetchOpDimension::k3DOrStacked) {
      ss << inner << "float3 tw = frac(uv / max(" << dims_var << ".xyz, 1e-6) - 0.5);\n";
      ss << inner << "float4 tf_res = float4(tw.x, tw.y, tw.z, 0.0);\n";
    } else if (dim == FetchOpDimension::kCube) {
      ss << inner << "float2 tw = frac(tc.xy / max(" << dims_var << ".xy, 1e-6) - 0.5);\n";
      ss << inner << "float4 tf_res = float4(tw.x, tw.y, 0.0, 0.0);\n";
    } else {
      ss << inner << "float2 tw = frac(uv.xy / max(" << dims_var << ".xy, 1e-6) - 0.5);\n";
      ss << inner << "float4 tf_res = float4(tw.x, tw.y, 0.0, 0.0);\n";
    }
    store_dst("tf_res");
    ss << indent << "}\n";
    return;
  }

  const float instr_bias = top.GetLODBias();
  const std::string bias_expr =
      is_vs ? FormatFloat(instr_bias)
            : ((instr_bias != 0.0f) ? ("(" + dims_var + ".w + " + FormatFloat(instr_bias) + ")")
                                    : (dims_var + ".w"));
  const bool is_3c = (dim == FetchOpDimension::k3DOrStacked || dim == FetchOpDimension::kCube);
  std::string sample_expr;
  if (top.HasRegisterGradients()) {
    const char* gsw = is_3c ? ".xyz" : ".xy";
    ss << inner << "float gscale = exp2(" << bias_expr << ");\n";
    sample_expr = tex_var + ".SampleGrad(" + smp_var + ", uv, tex_grad_h" + gsw +
                  " * gscale, tex_grad_v" + gsw + " * gscale)";
  } else if (top.IsRegisterLODUsed()) {
    sample_expr = tex_var + ".SampleLevel(" + smp_var + ", uv, tex_lod + " + bias_expr + ")";
  } else if (is_vs || in_dynamic_loop) {
    // Avoid FXC X3570 (gradient instruction inside varying loop) and VS Sample restrictions.
    sample_expr = tex_var + ".SampleLevel(" + smp_var + ", uv, " + bias_expr + ")";
  } else {
    sample_expr = tex_var + ".SampleBias(" + smp_var + ", uv, " + bias_expr + ")";
  }

  if (is_vs) {
    ss << inner << "float4 tf_res = " << sample_expr << ";\n";
  } else if (dim == FetchOpDimension::kCube) {
    ss << inner << "float4 tf_res = xe_apply_tex_swiz(" << sample_expr << ", " << swiz_var
       << ");\n";
  } else if (dim == FetchOpDimension::k3DOrStacked) {
    ss << inner << "float4 tf_res = xe_apply_tex_swiz(xe_apply_border(" << sample_expr
       << ", uv, " << swiz_var << ".z), " << swiz_var << ");\n";
  } else if (dim == FetchOpDimension::k1D) {
    ss << inner << "float4 tf_res = xe_apply_tex_swiz(xe_apply_border(" << sample_expr
       << ", float3(uv.x, 0.0, 0.0), " << swiz_var << ".z), " << swiz_var << ");\n";
  } else {
    ss << inner << "float4 tf_res = xe_apply_tex_swiz(xe_apply_border(" << sample_expr
       << ", float3(uv.x, uv.y, 0.0), " << swiz_var << ".z), " << swiz_var << ");\n";
  }
  store_dst("tf_res");
  ss << indent << "}\n";
}

void EmitExecBody(std::ostringstream& ss,
                  const std::string& indent,
                  const XenosShaderTranslateInput& input,
                  const std::unordered_map<uint32_t, const XenosVfetchPatchSlot*>& patch_map,
                  const PreScanState& st,
                  uint32_t exec_addr,
                  uint32_t exec_count,
                  uint32_t seq,
                  RawVfetchState& prev_full,
                  bool in_dynamic_loop) {
  const bool is_vs = (input.stage == XenosShaderStage::kVertex);
  for (uint32_t k = 0; k < exec_count; ++k, seq >>= 2u) {
    const uint32_t instr_idx = exec_addr + k;
    const uint32_t* ptr = input.host_ucode_dwords + static_cast<size_t>(instr_idx) * 3u;
    if ((seq & 1u) != 0u) {
      FetchInstruction fop{};
      std::memcpy(&fop, ptr, sizeof(fop));
      if (fop.GetOpcode() == FetchOpcode::kVertexFetch) {
        const uint32_t body_idx = instr_idx >= st.cf_pair_bound ? (instr_idx - st.cf_pair_bound) : 0u;
        const ResolvedVfetch vf =
            ResolveVertexFetch(fop.GetVertexFetch(), instr_idx, body_idx, patch_map,
                               input.vertex_decl, input.override_stream0_stride_dwords, prev_full);
        EmitVfetchInstruction(ss, indent, vf, instr_idx, st);
      } else {
        EmitTfetchInstruction(ss, indent, fop.GetTextureFetch(), st, is_vs, in_dynamic_loop);
      }
    } else {
      AluInstruction aop{};
      std::memcpy(&aop, ptr, sizeof(aop));
      EmitAluInstruction(ss, indent, aop, st, is_vs);
    }
  }
}

struct StructuredCfContext {
  const XenosShaderTranslateInput& input;
  const std::unordered_map<uint32_t, const XenosVfetchPatchSlot*>& patch_map;
  const PreScanState& st;
  const std::vector<ControlFlowInstruction>& cfs;
  uint32_t emitted_nodes = 0u;
  uint32_t next_loop_uid = 0u;
  bool uses_early_exit = false;
  std::vector<uint32_t> call_stack_targets;
};

bool TryEmitStructuredCfRange(StructuredCfContext& ctx,
                              uint32_t start,
                              uint32_t end,
                              const std::string& ind,
                              uint32_t total_loop_depth,
                              uint32_t sub_loop_depth,
                              bool in_varying_branch,
                              uint32_t active_loop_break_target,
                              bool in_subroutine,
                              uint32_t call_depth,
                              uint32_t branch_depth,
                              RawVfetchState& prev_full,
                              bool& out_any_exit,
                              bool& out_pred_exit,
                              std::ostringstream& out) {
  const uint32_t cf_count = static_cast<uint32_t>(ctx.cfs.size());
  if (total_loop_depth > 4u || call_depth > 4u || ctx.emitted_nodes > 512u ||
      start > end || end > cf_count) {
    return false;
  }

  uint32_t pos = start;
  while (pos < end) {
    if (++ctx.emitted_nodes > 512u) {
      return false;
    }
    const bool cur_varying = in_varying_branch || out_pred_exit;
    const ControlFlowInstruction& cf = ctx.cfs[pos];
    const ControlFlowOpcode op = cf.GetOpcode();
    if (IsIgnorableCfOpcode(op)) {
      ++pos;
      continue;
    }

    uint32_t exec_addr = 0u;
    uint32_t exec_count = 0u;
    uint32_t seq = 0u;
    bool is_end = false;
    if (ExtractExecFields(cf, exec_addr, exec_count, seq, is_end)) {
      const bool is_pred = (op == ControlFlowOpcode::kCondExecPred ||
                            op == ControlFlowOpcode::kCondExecPredEnd);
      const bool in_dyn = (total_loop_depth > 0u || cur_varying || is_pred);
      bool has_cond = false;
      const std::string cond = FormatExecCond(cf, has_cond);
      if (is_end) {
        if (in_subroutine || total_loop_depth > 0u) {
          return false;
        }
        if (has_cond) {
          const RawVfetchState saved_prev = prev_full;
          RawVfetchState cond_prev = saved_prev;
          out << ind << "if (" << cond << ") {\n";
          EmitExecBody(out, ind + "  ", ctx.input, ctx.patch_map, ctx.st, exec_addr, exec_count,
                       seq, cond_prev, in_dyn);
          out << ind << "  break;\n";
          out << ind << "}\n";
          prev_full = saved_prev;
          ctx.uses_early_exit = true;
          out_any_exit = true;
          if (is_pred || cur_varying) {
            out_pred_exit = true;
          }
          ++pos;
          continue;
        }
        EmitExecBody(out, ind, ctx.input, ctx.patch_map, ctx.st, exec_addr, exec_count, seq,
                     prev_full, in_dyn);
        if (branch_depth > 0u) {
          out << ind << "break;\n";
          ctx.uses_early_exit = true;
          out_any_exit = true;
          if (cur_varying) {
            out_pred_exit = true;
          }
        }
        pos = end;
        continue;
      }

      if (has_cond) {
        const RawVfetchState saved_prev = prev_full;
        RawVfetchState cond_prev = saved_prev;
        out << ind << "if (" << cond << ") {\n";
        EmitExecBody(out, ind + "  ", ctx.input, ctx.patch_map, ctx.st, exec_addr, exec_count, seq,
                     cond_prev, in_dyn);
        out << ind << "}\n";
        if (!SameRawVfetchState(cond_prev, saved_prev)) {
          prev_full = RawVfetchState{};
        }
      } else {
        EmitExecBody(out, ind, ctx.input, ctx.patch_map, ctx.st, exec_addr, exec_count, seq,
                     prev_full, in_dyn);
      }
      ++pos;
      continue;
    }

    if (op == ControlFlowOpcode::kLoopStart) {
      if (total_loop_depth >= 4u) {
        return false;
      }
      const uint32_t skip = cf.loop_start.GetAddress();
      if (skip == 0u || skip > end) {
        return false;
      }
      const uint32_t le = skip - 1u;
      if (le <= pos || le >= end) {
        return false;
      }
      if (ctx.cfs[le].GetOpcode() != ControlFlowOpcode::kLoopEnd ||
          ctx.cfs[le].loop_end.GetLoopID() != cf.loop_start.GetLoopID()) {
        return false;
      }
      const uint32_t body = ctx.cfs[le].loop_end.GetAddress();
      if (body <= pos || body > le) {
        return false;
      }
      for (uint32_t p = pos + 1u; p < body; ++p) {
        if (!IsIgnorableCfOpcode(ctx.cfs[p].GetOpcode())) {
          return false;
        }
      }

      // Xenos loop constants span 0..15 (VS) and 16..31 (PS); each stage holds 16 (4 uint4).
      const uint32_t lid = cf.loop_start.GetLoopID() & 15u;
      const std::string tag = std::to_string(ctx.next_loop_uid++);
      out << ind << "{\n"
          << ind << "  uint lc_" << tag << " = loops[" << (lid >> 2u) << "][" << (lid & 3u)
          << "];\n"
          << ind << "  uint lcnt_" << tag << " = lc_" << tag << " & 0xFFu;\n"
          << ind << "  int lstep_" << tag << " = ((int)(lc_" << tag << " << 8u)) >> 24;\n"
          << ind << "  int saved_aL_" << tag << " = aL;\n"
          << ind << "  if (lcnt_" << tag << " > 0u) {\n";
      if (!cf.loop_start.IsRepeat()) {
        out << ind << "    aL = (int)((lc_" << tag << " >> 8u) & 0xFFu);\n";
      }
      out << ind << "    [loop] for (uint li_" << tag << " = 0u; li_" << tag << " < lcnt_" << tag
          << "; ++li_" << tag << ") {\n";

      const RawVfetchState saved_prev = prev_full;
      RawVfetchState body_prev = saved_prev;
      bool body_any_exit = false;
      bool body_pred_exit = false;
      if (!TryEmitStructuredCfRange(ctx, body, le, ind + "      ", total_loop_depth + 1u,
                                    sub_loop_depth + 1u, true, skip, in_subroutine, call_depth,
                                    branch_depth, body_prev, body_any_exit, body_pred_exit, out)) {
        return false;
      }
      if (ctx.cfs[le].loop_end.IsPredicatedBreak()) {
        out << ind << "      if (" << (ctx.cfs[le].loop_end.GetCondition() ? "p0" : "!p0")
            << ") break;\n";
      }
      out << ind << "      aL += lstep_" << tag << ";\n"
          << ind << "    }\n"
          << ind << "    aL = saved_aL_" << tag << ";\n"
          << ind << "  }\n"
          << ind << "}\n";
      if (!SameRawVfetchState(body_prev, saved_prev)) {
        prev_full = RawVfetchState{};
      }
      pos = skip;
      continue;
    }

    if (op == ControlFlowOpcode::kCondJmp) {
      const uint32_t target = cf.cond_jmp.GetAddress();
      // Check loop break before `target > end` because active_loop_break_target is `skip = le + 1`.
      if (sub_loop_depth > 0u && target == active_loop_break_target) {
        if (cf.cond_jmp.IsUnconditional()) {
          out << ind << "break;\n";
          pos = end;
        } else {
          out << ind << "if (" << FormatCfBranchCond(cf.cond_jmp) << ") break;\n";
          ++pos;
        }
        continue;
      }
      if (target <= pos || target > end) {
        return false;
      }
      if (cf.cond_jmp.IsUnconditional()) {
        pos = (target == end) ? end : target;
        continue;
      }

      const std::string cond = FormatCfBranchCond(cf.cond_jmp);
      const bool branch_varying = cur_varying || cf.cond_jmp.IsPredicated();
      bool has_else = false;
      uint32_t merge = 0u;
      if (target > pos + 1u &&
          ctx.cfs[target - 1u].GetOpcode() == ControlFlowOpcode::kCondJmp &&
          ctx.cfs[target - 1u].cond_jmp.IsUnconditional()) {
        merge = ctx.cfs[target - 1u].cond_jmp.GetAddress();
        if (merge > target && merge <= end) {
          has_else = true;
        }
      }

      // Xenos `cjmp cond -> target` jumps when `cond` is true, so fallthrough executes on `!(cond)`.
      const RawVfetchState saved_prev = prev_full;
      RawVfetchState then_prev = saved_prev;
      bool then_any_exit = false;
      bool then_pred_exit = false;
      out << ind << "[branch] if (!(" << cond << ")) {\n";
      const uint32_t then_end = has_else ? (target - 1u) : target;
      if (!TryEmitStructuredCfRange(ctx, pos + 1u, then_end, ind + "  ", total_loop_depth,
                                    sub_loop_depth, branch_varying, active_loop_break_target,
                                    in_subroutine, call_depth, branch_depth + 1u, then_prev,
                                    then_any_exit, then_pred_exit, out)) {
        return false;
      }
      if (has_else) {
        RawVfetchState else_prev = saved_prev;
        bool else_any_exit = false;
        bool else_pred_exit = false;
        out << ind << "} else {\n";
        if (!TryEmitStructuredCfRange(ctx, target, merge, ind + "  ", total_loop_depth,
                                      sub_loop_depth, branch_varying, active_loop_break_target,
                                      in_subroutine, call_depth, branch_depth + 1u, else_prev,
                                      else_any_exit, else_pred_exit, out)) {
          return false;
        }
        out << ind << "}\n";
        if (!SameRawVfetchState(then_prev, saved_prev) ||
            !SameRawVfetchState(else_prev, saved_prev)) {
          prev_full = RawVfetchState{};
        }
        out_any_exit = out_any_exit || then_any_exit || else_any_exit;
        out_pred_exit = out_pred_exit || then_pred_exit || else_pred_exit ||
                        (branch_varying && (then_any_exit || else_any_exit));
        pos = merge;
      } else {
        out << ind << "}\n";
        if (!SameRawVfetchState(then_prev, saved_prev)) {
          prev_full = RawVfetchState{};
        }
        out_any_exit = out_any_exit || then_any_exit;
        out_pred_exit = out_pred_exit || then_pred_exit || (branch_varying && then_any_exit);
        pos = target;
      }
      continue;
    }

    if (op == ControlFlowOpcode::kCondCall) {
      const uint32_t callee = cf.cond_call.GetAddress();
      if (callee >= cf_count || call_depth >= 4u) {
        return false;
      }
      if (std::find(ctx.call_stack_targets.begin(), ctx.call_stack_targets.end(), callee) !=
          ctx.call_stack_targets.end()) {
        return false;
      }
      uint32_t sub_end = 0u;
      bool has_early_return = false;
      if (!FindSubroutineEnd(ctx.cfs, callee, sub_end, has_early_return)) {
        return false;
      }

      const bool is_uncond = cf.cond_call.IsUnconditional();
      const bool callee_varying = cur_varying || (total_loop_depth > 0u) ||
                                  (!is_uncond && cf.cond_call.IsPredicated());
      std::string call_ind = ind;
      if (!is_uncond) {
        out << ind << "[branch] if (" << FormatCfBranchCond(cf.cond_call) << ") {\n";
        call_ind += "  ";
      }
      std::string body_ind = call_ind;
      if (has_early_return) {
        out << call_ind << "do {\n";
        body_ind += "  ";
      }
      const RawVfetchState saved_prev = prev_full;
      RawVfetchState call_prev = saved_prev;
      bool sub_any_exit = false;
      bool sub_pred_exit = false;
      ctx.call_stack_targets.push_back(callee);
      const bool sub_ok = TryEmitStructuredCfRange(
          ctx, callee, sub_end, body_ind, total_loop_depth, 0u, callee_varying, 0xFFFFFFFFu, true,
          call_depth + 1u, branch_depth + (is_uncond ? 0u : 1u), call_prev, sub_any_exit,
          sub_pred_exit, out);
      ctx.call_stack_targets.pop_back();
      if (!sub_ok) {
        return false;
      }
      if (has_early_return) {
        out << call_ind << "} while (false);\n";
      }
      if (!is_uncond) {
        out << ind << "}\n";
      }
      if (!SameRawVfetchState(call_prev, saved_prev)) {
        // Early returns can skip post-return vfetch_full updates, so reset prev_full conservatively.
        prev_full = (is_uncond && !has_early_return) ? call_prev : RawVfetchState{};
      }
      ++pos;
      continue;
    }

    if (op == ControlFlowOpcode::kReturn) {
      if (!in_subroutine) {
        // Skipping a return outside a function call is a well-defined no-op on Xenos.
        ++pos;
        continue;
      }
      if (sub_loop_depth == 0u) {
        out << ind << "break;\n";
        out_any_exit = true;
        if (cur_varying) {
          out_pred_exit = true;
        }
        pos = end;
        continue;
      }
      return false;
    }

    return false;
  }
  return true;
}

struct AcyclicDagContext {
  const XenosShaderTranslateInput& input;
  const std::unordered_map<uint32_t, const XenosVfetchPatchSlot*>& patch_map;
  const PreScanState& st;
  const std::vector<ControlFlowInstruction>& cfs;
  const std::vector<uint32_t>& ipdom;
  uint32_t exit_pc = 0u;
  uint32_t emitted_nodes = 0u;
  bool uses_early_exit = false;
};

bool EmitDagRegion(AcyclicDagContext& ctx,
                   uint32_t u,
                   uint32_t stop_pc,
                   const std::string& ind,
                   bool in_varying,
                   uint32_t branch_depth,
                   RawVfetchState& prev_full,
                   bool& out_any_exit,
                   bool& out_pred_exit,
                   std::ostringstream& out) {
  if (branch_depth > 32u || ctx.emitted_nodes > 1024u) {
    return false;
  }

  while (u != stop_pc && u != ctx.exit_pc) {
    if (++ctx.emitted_nodes > 1024u) {
      return false;
    }
    const bool cur_varying = in_varying || out_pred_exit;
    const ControlFlowInstruction& cf = ctx.cfs[u];
    const ControlFlowOpcode op = cf.GetOpcode();
    if (IsIgnorableCfOpcode(op)) {
      u = u + 1u;
      continue;
    }

    uint32_t exec_addr = 0u;
    uint32_t exec_count = 0u;
    uint32_t seq = 0u;
    bool is_end = false;
    if (ExtractExecFields(cf, exec_addr, exec_count, seq, is_end)) {
      const bool is_pred = (op == ControlFlowOpcode::kCondExecPred ||
                            op == ControlFlowOpcode::kCondExecPredEnd);
      const bool in_dyn = cur_varying || is_pred;
      bool has_cond = false;
      const std::string cond = FormatExecCond(cf, has_cond);
      if (is_end) {
        if (has_cond) {
          const RawVfetchState saved_prev = prev_full;
          RawVfetchState cond_prev = saved_prev;
          out << ind << "if (" << cond << ") {\n";
          EmitExecBody(out, ind + "  ", ctx.input, ctx.patch_map, ctx.st, exec_addr, exec_count,
                       seq, cond_prev, in_dyn);
          out << ind << "  break;\n";
          out << ind << "}\n";
          prev_full = saved_prev;
          ctx.uses_early_exit = true;
          out_any_exit = true;
          if (is_pred || cur_varying) {
            out_pred_exit = true;
          }
          u = u + 1u;
          continue;
        }
        EmitExecBody(out, ind, ctx.input, ctx.patch_map, ctx.st, exec_addr, exec_count, seq,
                     prev_full, in_dyn);
        if (branch_depth > 0u) {
          out << ind << "break;\n";
          ctx.uses_early_exit = true;
          out_any_exit = true;
          if (cur_varying) {
            out_pred_exit = true;
          }
        }
        return true;
      }

      if (has_cond) {
        const RawVfetchState saved_prev = prev_full;
        RawVfetchState cond_prev = saved_prev;
        out << ind << "if (" << cond << ") {\n";
        EmitExecBody(out, ind + "  ", ctx.input, ctx.patch_map, ctx.st, exec_addr, exec_count, seq,
                     cond_prev, in_dyn);
        out << ind << "}\n";
        if (!SameRawVfetchState(cond_prev, saved_prev)) {
          prev_full = RawVfetchState{};
        }
      } else {
        EmitExecBody(out, ind, ctx.input, ctx.patch_map, ctx.st, exec_addr, exec_count, seq,
                     prev_full, in_dyn);
      }
      u = u + 1u;
      continue;
    }

    if (op == ControlFlowOpcode::kCondJmp) {
      const uint32_t target = cf.cond_jmp.GetAddress();
      if (cf.cond_jmp.IsUnconditional()) {
        u = target;
        continue;
      }
      const uint32_t ft = u + 1u;
      const uint32_t merge = ctx.ipdom[u];
      const bool branch_varying = cur_varying || cf.cond_jmp.IsPredicated();
      const std::string cond = FormatCfBranchCond(cf.cond_jmp);
      const RawVfetchState saved_prev = prev_full;

      if (target == merge && ft == merge) {
        u = merge;
        continue;
      }
      if (target == merge) {
        RawVfetchState then_prev = saved_prev;
        bool then_any_exit = false;
        bool then_pred_exit = false;
        out << ind << "[branch] if (!(" << cond << ")) {\n";
        if (!EmitDagRegion(ctx, ft, merge, ind + "  ", branch_varying, branch_depth + 1u,
                           then_prev, then_any_exit, then_pred_exit, out)) {
          return false;
        }
        out << ind << "}\n";
        if (!SameRawVfetchState(then_prev, saved_prev)) {
          prev_full = RawVfetchState{};
        }
        out_any_exit = out_any_exit || then_any_exit;
        out_pred_exit = out_pred_exit || then_pred_exit || (branch_varying && then_any_exit);
      } else if (ft == merge) {
        RawVfetchState else_prev = saved_prev;
        bool else_any_exit = false;
        bool else_pred_exit = false;
        out << ind << "[branch] if (" << cond << ") {\n";
        if (!EmitDagRegion(ctx, target, merge, ind + "  ", branch_varying, branch_depth + 1u,
                           else_prev, else_any_exit, else_pred_exit, out)) {
          return false;
        }
        out << ind << "}\n";
        if (!SameRawVfetchState(else_prev, saved_prev)) {
          prev_full = RawVfetchState{};
        }
        out_any_exit = out_any_exit || else_any_exit;
        out_pred_exit = out_pred_exit || else_pred_exit || (branch_varying && else_any_exit);
      } else {
        RawVfetchState then_prev = saved_prev;
        bool then_any_exit = false;
        bool then_pred_exit = false;
        out << ind << "[branch] if (!(" << cond << ")) {\n";
        if (!EmitDagRegion(ctx, ft, merge, ind + "  ", branch_varying, branch_depth + 1u,
                           then_prev, then_any_exit, then_pred_exit, out)) {
          return false;
        }
        RawVfetchState else_prev = saved_prev;
        bool else_any_exit = false;
        bool else_pred_exit = false;
        out << ind << "} else {\n";
        if (!EmitDagRegion(ctx, target, merge, ind + "  ", branch_varying, branch_depth + 1u,
                           else_prev, else_any_exit, else_pred_exit, out)) {
          return false;
        }
        out << ind << "}\n";
        if (!SameRawVfetchState(then_prev, saved_prev) ||
            !SameRawVfetchState(else_prev, saved_prev)) {
          prev_full = SameRawVfetchState(then_prev, else_prev) ? then_prev : RawVfetchState{};
        }
        out_any_exit = out_any_exit || then_any_exit || else_any_exit;
        out_pred_exit = out_pred_exit || then_pred_exit || else_pred_exit ||
                        (branch_varying && (then_any_exit || else_any_exit));
      }
      u = merge;
      continue;
    }

    return false;
  }

  if (u == ctx.exit_pc && stop_pc != ctx.exit_pc) {
    const bool cur_varying = in_varying || out_pred_exit;
    out << ind << "break;\n";
    ctx.uses_early_exit = true;
    out_any_exit = true;
    if (cur_varying) {
      out_pred_exit = true;
    }
  }
  return true;
}

bool TryEmitAcyclicDagCf(
    const XenosShaderTranslateInput& input,
    const std::unordered_map<uint32_t, const XenosVfetchPatchSlot*>& patch_map,
    const PreScanState& st,
    const std::vector<ControlFlowInstruction>& cfs,
    std::ostringstream& dag_out,
    bool& out_uses_early_exit) {
  out_uses_early_exit = false;
  uint32_t kExit = 0u;
  std::vector<uint32_t> ipdom;
  if (!BuildAcyclicDagIpdom(cfs, ipdom, kExit)) {
    return false;
  }

  // Step C: Recursive structured HLSL emission guided by exact post-dominators.
  AcyclicDagContext ctx{input, patch_map, st, cfs, ipdom, kExit, 0u, false};
  RawVfetchState prev_full;
  bool top_any_exit = false;
  bool top_pred_exit = false;
  std::ostringstream body_ss;
  if (!EmitDagRegion(ctx, 0u, kExit, "  ", false, 0u, prev_full, top_any_exit, top_pred_exit,
                     body_ss)) {
    return false;
  }

  out_uses_early_exit = ctx.uses_early_exit;
  if (ctx.uses_early_exit) {
    const std::string raw = body_ss.str();
    size_t pos = 0u;
    while (pos < raw.size()) {
      const size_t nl = raw.find('\n', pos);
      const size_t end_pos = (nl == std::string::npos) ? raw.size() : (nl + 1u);
      dag_out << "  ";
      dag_out.write(raw.data() + pos, static_cast<std::streamsize>(end_pos - pos));
      pos = end_pos;
    }
  } else {
    dag_out << body_ss.str();
  }
  return true;
}

}  // namespace

uint32_t ComputeShaderConstVec4Count(const uint32_t* host_ucode_dwords,
                                     uint32_t ucode_dword_count) noexcept {
  const StaticConstUsage usage = ScanStaticConstUsage(host_ucode_dwords, ucode_dword_count);
  if (!usage.ok) {
    return 256u;
  }
  if (!usage.has_const) {
    return 16u;
  }
  const uint32_t rounded = ((usage.max_reg + 1u) + 15u) & ~15u;
  return std::clamp<uint32_t>(rounded, 16u, 256u);
}

XenosConstSlotMap ComputeShaderConstSlotMap(const uint32_t* host_ucode_dwords,
                                            uint32_t ucode_dword_count) noexcept {
  XenosConstSlotMap map;
  auto init_identity = [&map]() noexcept {
    map.compacted = false;
    map.packed_vec4_count = 256u;
    map.ranges.clear();
    for (uint32_t i = 0u; i < 256u; ++i) {
      map.guest_to_packed[i] = static_cast<uint16_t>(i);
    }
  };
  init_identity();
  try {
    const StaticConstUsage usage = ScanStaticConstUsage(host_ucode_dwords, ucode_dword_count);
    if (!usage.ok) {
      return map;
    }
    map.compacted = true;
    if (!usage.has_const) {
      map.packed_vec4_count = 16u;
      return map;
    }
    uint32_t packed = 0u;
    uint32_t reg = 0u;
    while (reg < 256u) {
      if (!usage.used[reg]) {
        ++reg;
        continue;
      }
      const uint32_t start = reg;
      while (reg < 256u && usage.used[reg]) {
        map.guest_to_packed[reg] = static_cast<uint16_t>(packed++);
        ++reg;
      }
      map.ranges.push_back(
          XenosConstSlotRange{static_cast<uint16_t>(start), static_cast<uint16_t>(reg - start)});
    }
    const uint32_t rounded = (packed + 15u) & ~15u;
    map.packed_vec4_count = std::clamp<uint32_t>(rounded, 16u, 256u);
    return map;
  } catch (...) {
    init_identity();
    return map;
  }
}

void PackUniformConstantsFromRanges(const float* guest_consts,
                                    uint32_t guest_float_count,
                                    std::span<const XenosConstSlotRange> ranges,
                                    float* out_packed,
                                    uint32_t packed_float_count) noexcept {
  if (out_packed == nullptr || packed_float_count == 0u) {
    return;
  }
  uint32_t dst = 0u;
  if (guest_consts != nullptr) {
    for (const XenosConstSlotRange& r : ranges) {
      if (dst >= packed_float_count) {
        break;
      }
      const uint32_t src_start = static_cast<uint32_t>(r.guest_start) * 4u;
      const uint32_t want_floats = static_cast<uint32_t>(r.count) * 4u;
      const uint32_t take = std::min(want_floats, packed_float_count - dst);
      if (src_start < guest_float_count) {
        const uint32_t avail = guest_float_count - src_start;
        const uint32_t copy = std::min(take, avail);
        std::memcpy(out_packed + dst, guest_consts + src_start,
                    static_cast<size_t>(copy) * sizeof(float));
        if (copy < take) {
          std::memset(out_packed + dst + copy, 0,
                      static_cast<size_t>(take - copy) * sizeof(float));
        }
      } else {
        std::memset(out_packed + dst, 0, static_cast<size_t>(take) * sizeof(float));
      }
      dst += take;
    }
  }
  if (dst < packed_float_count) {
    std::memset(out_packed + dst, 0,
                static_cast<size_t>(packed_float_count - dst) * sizeof(float));
  }
}

XenosShaderIoContracts CountXenosShaderIoContracts(const uint32_t* host_ucode_dwords,
                                                   uint32_t ucode_dword_count) noexcept {
  XenosShaderIoContracts out{};
  if (host_ucode_dwords == nullptr || ucode_dword_count < 3u || (ucode_dword_count % 3u) != 0u) {
    return out;
  }
  try {
    const uint32_t total_triples = ucode_dword_count / 3u;
    uint32_t cf_pair_bound = total_triples;
    for (uint32_t i = 0u; i < cf_pair_bound; ++i) {
      ControlFlowInstruction ab[2]{};
      UnpackControlFlowInstructions(host_ucode_dwords + static_cast<size_t>(i) * 3u, ab);
      for (uint32_t j = 0u; j < 2u; ++j) {
        uint32_t exec_addr = 0u;
        uint32_t exec_count = 0u;
        uint32_t seq = 0u;
        bool is_end = false;
        if (ExtractExecFields(ab[j], exec_addr, exec_count, seq, is_end) && exec_count > 0u) {
          cf_pair_bound = std::min(cf_pair_bound, exec_addr);
        }
      }
    }
    if (cf_pair_bound == 0u) {
      return out;
    }

    PreScanState st{};
    st.cf_pair_bound = cf_pair_bound;
    RawVfetchState prev_full{};
    const std::unordered_map<uint32_t, const XenosVfetchPatchSlot*> empty_patches;
    std::set<uint8_t> used_vf_slots;
    std::string reg_error;

    for (uint32_t i = 0u; i < cf_pair_bound; ++i) {
      ControlFlowInstruction ab[2]{};
      UnpackControlFlowInstructions(host_ucode_dwords + static_cast<size_t>(i) * 3u, ab);
      for (uint32_t j = 0u; j < 2u; ++j) {
        uint32_t exec_addr = 0u;
        uint32_t exec_count = 0u;
        uint32_t seq = 0u;
        bool is_end = false;
        if (!ExtractExecFields(ab[j], exec_addr, exec_count, seq, is_end)) {
          continue;
        }
        for (uint32_t k = 0u; k < exec_count; ++k, seq >>= 2u) {
          const uint32_t instr_idx = exec_addr + k;
          if (instr_idx >= total_triples) {
            return XenosShaderIoContracts{};
          }
          if ((seq & 1u) == 0u) {
            continue;
          }
          FetchInstruction fop{};
          std::memcpy(&fop, host_ucode_dwords + static_cast<size_t>(instr_idx) * 3u, sizeof(fop));
          if (fop.GetOpcode() == FetchOpcode::kVertexFetch) {
            const uint32_t body_idx =
                instr_idx >= cf_pair_bound ? (instr_idx - cf_pair_bound) : 0u;
            const ResolvedVfetch vf = ResolveVertexFetch(fop.GetVertexFetch(), instr_idx, body_idx,
                                                         empty_patches, nullptr, 0u, prev_full);
            if (vf.uses_memory) {
              if (vf.is_mini && !vf.recompute_local_addr && prev_full.valid &&
                  !prev_full.has_memory) {
                used_vf_slots.insert(static_cast<uint8_t>(prev_full.vf_slot));
                prev_full.has_memory = true;
              }
              used_vf_slots.insert(static_cast<uint8_t>(vf.vf_slot));
            }
          } else {
            const TextureFetchInstruction& top = fop.GetTextureFetch();
            const FetchOpcode fcode = top.GetOpcode();
            if (fcode == FetchOpcode::kTextureFetch ||
                fcode == FetchOpcode::kGetTextureComputedLOD ||
                fcode == FetchOpcode::kGetTextureWeights) {
              if (RegisterSampler(st, static_cast<uint8_t>(top.GetFetchConstantIndex()),
                                  top.GetDimension(), reg_error) < 0) {
                return XenosShaderIoContracts{};
              }
            }
          }
        }
      }
    }

    if (used_vf_slots.size() > kMaxVfetchBuffers) {
      return XenosShaderIoContracts{};
    }
    out.ok = true;
    out.sampler_count = static_cast<uint32_t>(st.samplers.size());
    out.vfetch_buffer_count = static_cast<uint32_t>(used_vf_slots.size());
    return out;
  } catch (...) {
    return XenosShaderIoContracts{};
  }
}

TranslatedHlslResult TranslateXenosUcodeToHlsl(const XenosShaderTranslateInput& input) {
  TranslatedHlslResult res;
  if (input.host_ucode_dwords == nullptr || input.ucode_dword_count < 3u) {
    res.error = "Empty or null Xenos microcode input";
    return res;
  }

  std::unordered_map<uint32_t, const XenosVfetchPatchSlot*> patch_map;
  for (const XenosVfetchPatchSlot& p : input.vfetch_patches) {
    patch_map[p.instr_index] = &p;
  }

  PreScanState st;
  if (!RunPreScan(input, patch_map, st, res.error)) {
    return res;
  }

  const uint32_t full_vec4_count =
      ComputeShaderConstVec4Count(input.host_ucode_dwords, input.ucode_dword_count);
  XenosConstSlotMap const_map =
      ComputeShaderConstSlotMap(input.host_ucode_dwords, input.ucode_dword_count);
  const bool use_sparse_consts =
      const_map.compacted && (const_map.packed_vec4_count < full_vec4_count);
  const uint32_t const_vec4_count =
      use_sparse_consts ? const_map.packed_vec4_count : full_vec4_count;
  st.remap_consts = use_sparse_consts;
  st.guest_to_packed = const_map.guest_to_packed;
  const bool is_vs = (input.stage == XenosShaderStage::kVertex);
  std::ostringstream ss;

  // Resource declarations matching SDL_GPU_SHADERFORMAT_DXBC exact register spaces.
  if (is_vs) {
    const uint32_t ns = static_cast<uint32_t>(st.samplers.size());
    for (const XenosUsedSamplerBinding& sb : st.samplers) {
      const char* ttype = "Texture2D";
      if (sb.dimension == 2u) ttype = "Texture3D";
      else if (sb.dimension == 3u) ttype = "TextureCube";
      ss << ttype << " tex_" << static_cast<uint32_t>(sb.host_register) << " : register(t"
         << static_cast<uint32_t>(sb.host_register) << ", space0);\n";
      ss << "SamplerState smp_" << static_cast<uint32_t>(sb.host_register) << " : register(s"
         << static_cast<uint32_t>(sb.host_register) << ", space0);\n";
    }
    for (const XenosUsedVfetchBinding& vb : st.vfetch_buffers) {
      ss << "ByteAddressBuffer vb_" << static_cast<uint32_t>(vb.host_register) << " : register(t"
         << (ns + static_cast<uint32_t>(vb.host_register)) << ", space0);\n";
    }
    ss << "cbuffer VsConsts : register(b0, space1) {\n"
       << "  float4 c[" << const_vec4_count << "];\n"
       << "};\n"
       << "cbuffer VsMeta : register(b1, space1) {\n"
       << "  uint4 bools;\n"
       << "  uint4 loops[4];\n"
       << "  uint4 vf_info[8];\n"
       << "  float4 ndc_scale;\n"
       << "  float4 ndc_offset;\n"
       << "  uint4 flags;\n"
       << "};\n";
  } else {
    for (const XenosUsedSamplerBinding& sb : st.samplers) {
      const char* ttype = "Texture2D";
      if (sb.dimension == 2u) ttype = "Texture3D";
      else if (sb.dimension == 3u) ttype = "TextureCube";
      ss << ttype << " tex_" << static_cast<uint32_t>(sb.host_register) << " : register(t"
         << static_cast<uint32_t>(sb.host_register) << ", space2);\n";
      ss << "SamplerState smp_" << static_cast<uint32_t>(sb.host_register) << " : register(s"
         << static_cast<uint32_t>(sb.host_register) << ", space2);\n";
    }
    ss << "cbuffer PsConsts : register(b0, space3) {\n"
       << "  float4 c[" << const_vec4_count << "];\n"
       << "};\n"
       << "cbuffer PsMeta : register(b1, space3) {\n"
       << "  uint4 bools;\n"
       << "  uint4 loops[4];\n"
       << "  float4 alpha_test;\n"
       << "  uint4 tex_swiz[16];\n"
       << "  float4 tex_dims[16];\n"
       << "};\n";
  }
  ss << "\n";
  EmitHelpers(ss, st);
  ss << "\n";

  // Stage I/O structs and entry signature.
  // Keep SV_Position first and sort TEXCOORD fields by semantic_id in both VSOut and PSIn so
  // D3D12 signature register order matches across linked stages.
  if (is_vs) {
    struct VsOutField {
      uint8_t semantic_id = 0u;
      bool is_extra = false;
      uint8_t reg_index = 0u;
    };
    std::vector<VsOutField> fields;
    fields.reserve(st.vs_outputs.size() + st.vs_extra_zeros.size());
    for (const InterpInfo& out : st.vs_outputs) {
      fields.push_back(VsOutField{out.semantic_id, false, out.reg_index});
    }
    for (uint8_t extra : st.vs_extra_zeros) {
      fields.push_back(VsOutField{extra, true, 0u});
    }
    std::sort(fields.begin(), fields.end(), [](const VsOutField& a, const VsOutField& b) {
      return a.semantic_id < b.semantic_id;
    });

    ss << "struct VSOut {\n"
       << "  float4 pos : SV_Position;\n";
    for (const VsOutField& f : fields) {
      if (f.is_extra) {
        ss << "  float4 oz_" << static_cast<uint32_t>(f.semantic_id) << " : TEXCOORD"
           << static_cast<uint32_t>(f.semantic_id) << ";\n";
      } else {
        ss << "  float4 o_" << static_cast<uint32_t>(f.reg_index) << " : TEXCOORD"
           << static_cast<uint32_t>(f.semantic_id) << ";\n";
      }
    }
    ss << "};\n\n"
       << "VSOut main(uint vid : SV_VertexID) {\n"
       << "  VSOut out_v = (VSOut)0;\n"
       << "  float4 oPos = float4(0.0, 0.0, 0.0, 1.0);\n";
  } else {
    std::vector<InterpInfo> sorted_inputs = st.ps_inputs;
    std::sort(sorted_inputs.begin(), sorted_inputs.end(),
              [](const InterpInfo& a, const InterpInfo& b) {
                return a.semantic_id < b.semantic_id;
              });

    ss << "struct PSIn {\n"
       << "  float4 sv_pos : SV_Position;\n";
    for (const InterpInfo& in : sorted_inputs) {
      ss << "  float4 in_" << static_cast<uint32_t>(in.reg_index) << " : TEXCOORD"
         << static_cast<uint32_t>(in.semantic_id) << ";\n";
    }
    if (st.uses_param_gen) {
      ss << "  bool is_front : SV_IsFrontFace;\n";
    }
    ss << "};\n\n"
       << "struct PSOut {\n"
       << "  float4 color0 : SV_Target0;\n";
    if (st.writes_depth) {
      ss << "  float depth : SV_Depth;\n";
    }
    ss << "};\n\n"
       << "PSOut main(PSIn in_p) {\n"
       << "  PSOut out_p = (PSOut)0;\n"
       << "  float4 oC0 = float4(0.0, 0.0, 0.0, 0.0);\n";
    if (st.writes_depth) {
      ss << "  float oDepth = 0.0;\n";
    }
  }

  // GPRs and implicit Xenos machine registers.
  // Use scalar locals (r_0..r_N) whenever no instruction indexes GPRs dynamically so FXC keeps
  // registers in SSA temporaries instead of spilling to dcl_indexableTemp x0[].
  if (st.uses_rel_temp) {
    ss << "  float4 r[" << st.num_regs << "];\n"
       << "  [unroll] for (uint ri = 0u; ri < " << st.num_regs << "u; ++ri) {\n"
       << "    r[ri] = float4(0.0, 0.0, 0.0, 0.0);\n"
       << "  }\n";
  } else {
    for (uint32_t ri = 0u; ri < st.num_regs; ++ri) {
      ss << "  float4 r_" << ri << " = float4(0.0, 0.0, 0.0, 0.0);\n";
    }
  }
  if (is_vs) {
    ss << "  " << FormatTempReg(0u, false, st)
       << " = float4((float)((int)vid + (int)flags.y), 0.0, 0.0, 0.0);\n";
  } else {
    for (const InterpInfo& in : st.ps_inputs) {
      if (in.reg_index < st.num_regs) {
        ss << "  " << FormatTempReg(in.reg_index, false, st) << " = in_p.in_"
           << static_cast<uint32_t>(in.reg_index) << ";\n";
      }
    }
    if (st.uses_param_gen) {
      ss << "  " << FormatTempReg(st.param_gen_pos, false, st)
         << " = float4(in_p.is_front ? floor(in_p.sv_pos.x) : -floor(in_p.sv_pos.x), "
            "floor(in_p.sv_pos.y), 0.0, 0.0);\n";
    }
  }
  if (st.uses_ps) ss << "  float ps = 0.0;\n";
  if (st.uses_p0) ss << "  bool p0 = false;\n";
  if (st.uses_a0) ss << "  int a0 = 0;\n";
  if (st.uses_aL) ss << "  int aL = 0;\n";
  if (st.uses_vfetch) ss << "  int vf_byte_addr = 0;\n";
  if (st.uses_tex_lod_grad) {
    ss << "  float tex_lod = 0.0;\n"
       << "  float3 tex_grad_h = float3(0.0, 0.0, 0.0);\n"
       << "  float3 tex_grad_v = float3(0.0, 0.0, 0.0);\n";
  }

  // Pass 2: emit CF body (straight-line, structured inline loops, or [branch] switch(pc) fallback).
  RawVfetchState prev_full;
  if (!st.has_flow_control || st.use_structured_loops) {
    const bool wrap_do = st.has_cond_exec_end;
    if (wrap_do) {
      ss << "  do {\n";
    }
    std::string ind = wrap_do ? "    " : "  ";
    std::vector<uint32_t> active_loops;
    bool ended = false;
    bool pred_exit = false;
    for (uint32_t i = 0; i < st.cf_pair_bound && !ended; ++i) {
      ControlFlowInstruction ab[2]{};
      UnpackControlFlowInstructions(input.host_ucode_dwords + static_cast<size_t>(i) * 3u, ab);
      for (uint32_t j = 0; j < 2u && !ended; ++j) {
        const uint32_t cf_idx = i * 2u + j;
        const ControlFlowInstruction& cf = ab[j];
        const ControlFlowOpcode cf_op = cf.GetOpcode();
        if (cf_op == ControlFlowOpcode::kLoopStart) {
          // Xenos loop constants span 0..15 (VS) and 16..31 (PS); each stage holds 16 (4 uint4).
          const uint32_t lid = cf.loop_start.GetLoopID() & 15u;
          const std::string tag = std::to_string(cf_idx);
          ss << ind << "{\n"
             << ind << "  uint lc_" << tag << " = loops[" << (lid >> 2u) << "][" << (lid & 3u)
             << "];\n"
             << ind << "  uint lcnt_" << tag << " = lc_" << tag << " & 0xFFu;\n"
             << ind << "  int lstep_" << tag << " = ((int)(lc_" << tag << " << 8u)) >> 24;\n"
             << ind << "  int saved_aL_" << tag << " = aL;\n"
             << ind << "  if (lcnt_" << tag << " > 0u) {\n";
          if (!cf.loop_start.IsRepeat()) {
            ss << ind << "    aL = (int)((lc_" << tag << " >> 8u) & 0xFFu);\n";
          }
          ss << ind << "    [loop] for (uint li_" << tag << " = 0u; li_" << tag << " < lcnt_"
             << tag << "; ++li_" << tag << ") {\n";
          active_loops.push_back(cf_idx);
          ind += "      ";
          continue;
        }
        if (cf_op == ControlFlowOpcode::kLoopEnd && !active_loops.empty()) {
          const std::string tag = std::to_string(active_loops.back());
          active_loops.pop_back();
          if (cf.loop_end.IsPredicatedBreak()) {
            ss << ind << "if (" << (cf.loop_end.GetCondition() ? "p0" : "!p0") << ") break;\n";
          }
          ss << ind << "aL += lstep_" << tag << ";\n";
          ind.resize(ind.size() - 6u);
          ss << ind << "    }\n"
             << ind << "    aL = saved_aL_" << tag << ";\n"
             << ind << "  }\n"
             << ind << "}\n";
          continue;
        }
        uint32_t exec_addr = 0u;
        uint32_t exec_count = 0u;
        uint32_t seq = 0u;
        bool is_end = false;
        if (!ExtractExecFields(cf, exec_addr, exec_count, seq, is_end)) {
          continue;
        }
        const bool is_pred = (cf_op == ControlFlowOpcode::kCondExecPred ||
                              cf_op == ControlFlowOpcode::kCondExecPredEnd);
        const bool in_dyn_loop = !active_loops.empty() || pred_exit || is_pred;
        bool has_cond = false;
        const std::string cond = FormatExecCond(cf, has_cond);
        if (has_cond) {
          ss << ind << "if (" << cond << ") {\n";
          EmitExecBody(ss, ind + "  ", input, patch_map, st, exec_addr, exec_count, seq, prev_full,
                       in_dyn_loop);
          if (is_end) {
            ss << ind << "  break;\n";
            if (is_pred) {
              pred_exit = true;
            }
          }
          ss << ind << "}\n";
        } else {
          EmitExecBody(ss, ind, input, patch_map, st, exec_addr, exec_count, seq, prev_full,
                       in_dyn_loop);
          if (is_end) {
            ended = true;
          }
        }
      }
    }
    if (wrap_do) {
      ss << "  } while (false);\n";
    }
  } else {
    std::vector<ControlFlowInstruction> cfs;
    cfs.reserve(st.cf_count);
    for (uint32_t i = 0; i < st.cf_pair_bound; ++i) {
      ControlFlowInstruction ab[2]{};
      UnpackControlFlowInstructions(input.host_ucode_dwords + static_cast<size_t>(i) * 3u, ab);
      cfs.push_back(ab[0]);
      cfs.push_back(ab[1]);
    }
    StructuredCfContext sctx{input, patch_map, st, cfs};
    RawVfetchState struct_prev_full;
    bool top_any_exit = false;
    bool top_pred_exit = false;
    std::ostringstream struct_ss;
    std::ostringstream dag_ss;
    bool dag_uses_early_exit = false;
    if (TryEmitStructuredCfRange(sctx, 0u, static_cast<uint32_t>(cfs.size()), "  ", 0u, 0u, false,
                                 0xFFFFFFFFu, false, 0u, 0u, struct_prev_full, top_any_exit,
                                 top_pred_exit, struct_ss)) {
      res.used_cf_state_machine = false;
      if (sctx.uses_early_exit) {
        ss << "  do {\n" << struct_ss.str() << "  } while (false);\n";
      } else {
        ss << struct_ss.str();
      }
    } else if (TryEmitAcyclicDagCf(input, patch_map, st, cfs, dag_ss, dag_uses_early_exit)) {
      res.used_cf_state_machine = false;
      if (dag_uses_early_exit) {
        ss << "  do {\n" << dag_ss.str() << "  } while (false);\n";
      } else {
        ss << dag_ss.str();
      }
    } else {
      res.used_cf_state_machine = true;
      ss << "  uint pc = 0u;\n"
       << "  uint call_stack[4] = {0u, 0u, 0u, 0u};\n"
       << "  uint call_sp = 0u;\n"
       << "  int loop_cnt[4] = {0, 0, 0, 0};\n"
       << "  int loop_al[4] = {0, 0, 0, 0};\n"
       << "  uint loop_sp = 0u;\n"
       << "  uint cf_guard = 0u;\n"
       << "  [loop] while (pc != 0xFFFFFFFFu && cf_guard < " << kCfGuardLimit << "u) {\n"
       << "    cf_guard++;\n";

    // Collect CF case bodies and emit a balanced binary-search branch tree instead of a switch
    // so FXC stays well within SM5.1 nesting limits (avoiding X3528 on >=64-CF shaders and the
    // plain/forcecase switch internal compiler error 'l-value expected').
    std::vector<std::string> cf_bodies;
    cf_bodies.reserve(st.cf_count);
    for (uint32_t i = 0; i < st.cf_pair_bound; ++i) {
      ControlFlowInstruction ab[2]{};
      UnpackControlFlowInstructions(input.host_ucode_dwords + static_cast<size_t>(i) * 3u, ab);
      for (uint32_t j = 0; j < 2u; ++j) {
        const uint32_t cf_idx = i * 2u + j;
        const uint32_t next_pc = (cf_idx + 1u < st.cf_count) ? (cf_idx + 1u) : 0xFFFFFFFFu;
        const ControlFlowInstruction& cf = ab[j];
        const ControlFlowOpcode op = cf.GetOpcode();
        std::ostringstream bs;

        uint32_t exec_addr = 0u;
        uint32_t exec_count = 0u;
        uint32_t seq = 0u;
        bool is_end = false;
        if (ExtractExecFields(cf, exec_addr, exec_count, seq, is_end)) {
          bool has_cond = false;
          const std::string cond = FormatExecCond(cf, has_cond);
          if (has_cond) {
            bs << "        if (" << cond << ") {\n";
            EmitExecBody(bs, "          ", input, patch_map, st, exec_addr, exec_count, seq,
                         prev_full, true);
            bs << "          pc = " << (is_end ? "0xFFFFFFFFu" : (std::to_string(next_pc) + "u"))
               << ";\n"
               << "        } else {\n"
               << "          pc = " << next_pc << "u;\n"
               << "        }\n";
          } else {
            EmitExecBody(bs, "        ", input, patch_map, st, exec_addr, exec_count, seq,
                         prev_full, true);
            bs << "        pc = " << (is_end ? "0xFFFFFFFFu" : (std::to_string(next_pc) + "u"))
               << ";\n";
          }
        } else if (op == ControlFlowOpcode::kLoopStart) {
          const uint32_t lid = cf.loop_start.GetLoopID() & 15u;
          const uint32_t skip = cf.loop_start.GetAddress();
          bs << "        uint lc = loops[" << (lid >> 2u) << "][" << (lid & 3u) << "];\n"
             << "        uint lcnt = lc & 0xFFu;\n"
             << "        if (lcnt == 0u) {\n"
             << "          pc = " << skip << "u;\n"
             << "        } else {\n"
             << "          if (loop_sp < 4u) {\n"
             << "            loop_cnt[loop_sp] = (int)lcnt;\n"
             << "            loop_al[loop_sp] = aL;\n"
             << "            loop_sp++;\n"
             << "          }\n";
          if (!cf.loop_start.IsRepeat()) {
            bs << "          aL = (int)((lc >> 8u) & 0xFFu);\n";
          }
          bs << "          pc = " << next_pc << "u;\n"
             << "        }\n";
        } else if (op == ControlFlowOpcode::kLoopEnd) {
          const uint32_t lid = cf.loop_end.GetLoopID() & 15u;
          const uint32_t body_pc = cf.loop_end.GetAddress();
          bs << "        uint lc = loops[" << (lid >> 2u) << "][" << (lid & 3u) << "];\n"
             << "        uint lidx = (loop_sp > 0u) ? (loop_sp - 1u) : 0u;\n"
             << "        int lrem = loop_cnt[lidx] - 1;\n"
             << "        loop_cnt[lidx] = lrem;\n";
          if (cf.loop_end.IsPredicatedBreak()) {
            bs << "        bool do_brk = (lrem <= 0) || "
               << (cf.loop_end.GetCondition() ? "p0" : "!p0") << ";\n";
          } else {
            bs << "        bool do_brk = (lrem <= 0);\n";
          }
          bs << "        if (do_brk) {\n"
             << "          if (loop_sp > 0u) { loop_sp--; aL = loop_al[loop_sp]; }\n"
             << "          pc = " << next_pc << "u;\n"
             << "        } else {\n"
             << "          int lstep = ((int)(lc << 8u)) >> 24;\n"
             << "          aL += lstep;\n"
             << "          pc = " << body_pc << "u;\n"
             << "        }\n";
        } else if (op == ControlFlowOpcode::kCondCall) {
          const uint32_t target = cf.cond_call.GetAddress();
          std::string cond = "true";
          if (!cf.cond_call.IsUnconditional()) {
            cond = cf.cond_call.IsPredicated()
                       ? (cf.cond_call.GetCondition() ? "p0" : "!p0")
                       : FormatBoolCond(cf.cond_call.GetBoolAddress(), cf.cond_call.GetCondition());
          }
          bs << "        if (" << cond << ") {\n"
             << "          if (call_sp < 4u) { call_stack[call_sp] = " << next_pc
             << "u; call_sp++; }\n"
             << "          pc = " << target << "u;\n"
             << "        } else {\n"
             << "          pc = " << next_pc << "u;\n"
             << "        }\n";
        } else if (op == ControlFlowOpcode::kReturn) {
          bs << "        if (call_sp > 0u) { call_sp--; pc = call_stack[call_sp]; }\n"
             << "        else { pc = 0xFFFFFFFFu; }\n";
        } else if (op == ControlFlowOpcode::kCondJmp) {
          const uint32_t target = cf.cond_jmp.GetAddress();
          std::string cond = "true";
          if (!cf.cond_jmp.IsUnconditional()) {
            cond = cf.cond_jmp.IsPredicated()
                       ? (cf.cond_jmp.GetCondition() ? "p0" : "!p0")
                       : FormatBoolCond(cf.cond_jmp.GetBoolAddress(), cf.cond_jmp.GetCondition());
          }
          bs << "        if (" << cond << ") { pc = " << target << "u; }\n"
             << "        else { pc = " << next_pc << "u; }\n";
        } else {
          bs << "        pc = " << next_pc << "u;\n";
        }
        cf_bodies.push_back(bs.str());
      }
    }

    auto emit_tree = [&](auto&& self, size_t lo, size_t hi, const std::string& ind) -> void {
      if (lo >= hi) {
        ss << ind << "pc = 0xFFFFFFFFu;\n";
        return;
      }
      if (hi - lo == 1u) {
        ss << ind << "[branch] if (pc == " << lo << "u) {\n"
           << cf_bodies[lo]
           << ind << "} else {\n"
           << ind << "  pc = 0xFFFFFFFFu;\n"
           << ind << "}\n";
        return;
      }
      const size_t mid = lo + (hi - lo) / 2u;
      ss << ind << "[branch] if (pc < " << mid << "u) {\n";
      self(self, lo, mid, ind + "  ");
      ss << ind << "} else {\n";
      self(self, mid, hi, ind + "  ");
      ss << ind << "}\n";
    };
    emit_tree(emit_tree, 0u, cf_bodies.size(), "    ");
    ss << "  }\n";
    }
  }

  // Stage epilogue.
  if (is_vs) {
    ss << "  if ((flags.x & 0x400u) == 0u && oPos.w != 0.0) {\n"
       << "    oPos.w = 1.0 / oPos.w;\n"
       << "  }\n"
       << "  if ((flags.x & 0x100u) != 0u) {\n"
       << "    oPos.xy *= oPos.w;\n"
       << "  }\n"
       << "  if ((flags.x & 0x200u) != 0u) {\n"
       << "    oPos.z *= oPos.w;\n"
       << "  }\n"
       << "  oPos.xyz = oPos.xyz * ndc_scale.xyz + ndc_offset.xyz * oPos.w;\n"
       << "  out_v.pos = oPos;\n"
       << "  return out_v;\n"
       << "}\n";
  } else {
    if (input.enable_alpha_test) {
      ss << "  if (alpha_test.x > 0.5) {\n"
         << "    uint af = (uint)(alpha_test.y + 0.5);\n"
         << "    float a = oC0.a;\n"
         << "    float rref = alpha_test.z;\n"
         << "    bool alpha_pass = true;\n"
         << "    if (af == 0u) alpha_pass = false;\n"
         << "    else if (af == 1u) alpha_pass = (a < rref);\n"
         << "    else if (af == 2u) alpha_pass = (a == rref);\n"
         << "    else if (af == 3u) alpha_pass = (a <= rref);\n"
         << "    else if (af == 4u) alpha_pass = (a > rref);\n"
         << "    else if (af == 5u) alpha_pass = (a != rref);\n"
         << "    else if (af == 6u) alpha_pass = (a >= rref);\n"
         << "    if (!alpha_pass) discard;\n"
         << "  }\n";
    }
    ss << "  float exp_scale = (alpha_test.w != 0.0) ? alpha_test.w : 1.0;\n"
       << "  out_p.color0 = oC0 * exp_scale;\n";
    if (st.writes_depth) {
      ss << "  out_p.depth = saturate(oDepth);\n";
    }
    ss << "  return out_p;\n"
       << "}\n";
  }

  res.ok = true;
  res.hlsl = ss.str();
  res.num_samplers = static_cast<uint32_t>(st.samplers.size());
  res.num_storage_buffers = static_cast<uint32_t>(st.vfetch_buffers.size());
  res.num_uniform_buffers = 2u;
  res.const_vec4_count = const_vec4_count;
  if (use_sparse_consts) {
    res.const_ranges = std::move(const_map.ranges);
  } else {
    res.const_ranges.clear();
  }
  res.samplers = std::move(st.samplers);
  res.vfetch_buffers = std::move(st.vfetch_buffers);
  res.semantic_ids = std::move(st.semantic_ids);
  res.writes_depth = st.writes_depth;
  res.uses_discard = st.uses_discard;
  res.uses_param_gen = st.uses_param_gen;
  res.param_gen_pos = st.param_gen_pos;
  return res;
}

}  // namespace doa4::native_render
