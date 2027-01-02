// Host test for src/render/doa4_native_ucode_hlsl.h/.cpp (Xenos ucode -> HLSL SM5_1 translator).
// Built and run by run_native_ucode_hlsl_test.bat (uses rex::xenos headers from %REXSDK_DIR%).
// Zero game bytes: all Xenos microcode sequences are hand-assembled synthetic instructions.

#include "render/doa4_native_ucode_hlsl.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <span>
#include <string>
#include <vector>

#include <rex/xenos/fetch.h>
#include <rex/xenos/format.h>
#include <rex/xenos/state.h>
#include <rex/xenos/ucode.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using doa4::native_render::ComputeShaderConstSlotMap;
using doa4::native_render::ComputeShaderConstVec4Count;
using doa4::native_render::GuestVertexDeclKey;
using doa4::native_render::GuestVertexElement;
using doa4::native_render::kTexSwizSignedIntFlag;
using doa4::native_render::kTranslatorVersion;
using doa4::native_render::Native3DPsMetaUniforms;
using doa4::native_render::Native3DVsMetaUniforms;
using doa4::native_render::PackUniformConstantsFromRanges;
using doa4::native_render::TranslatedHlslResult;
using doa4::native_render::TranslateXenosUcodeToGlsl;
using doa4::native_render::TranslateXenosUcodeToHlsl;
using doa4::native_render::XenosConstSlotMap;
using doa4::native_render::XenosConstSlotRange;
using doa4::native_render::XenosInterpolatorBinding;
using doa4::native_render::XenosShaderStage;
using doa4::native_render::XenosShaderTranslateInput;
using doa4::native_render::XenosVfetchPatchSlot;
using rex::xenos::FetchOpDimension;
using rex::xenos::SignedRepeatingFractionMode;
using rex::xenos::VertexFormat;
using rex::xenos::ucode::AluScalarOpcode;
using rex::xenos::ucode::AluVectorOpcode;
using rex::xenos::ucode::ControlFlowOpcode;
using rex::xenos::ucode::ExportRegister;
using rex::xenos::ucode::FetchDestinationSwizzle;
using rex::xenos::ucode::FetchOpcode;

struct CompiledShaderCase {
  std::string name;
  XenosShaderStage stage;
  std::string hlsl;
  size_t max_dxbc_bytes = 0u;
  bool use_opt_level_0 = false;
};

std::vector<CompiledShaderCase> g_compiled_shaders;

struct RawCf {
  uint32_t d0 = 0;
  uint32_t d1 = 0;
};

struct RawInstr {
  uint32_t d0 = 0;
  uint32_t d1 = 0;
  uint32_t d2 = 0;
};

bool Contains(const std::string& haystack, const char* needle) {
  return haystack.find(needle) != std::string::npos;
}

void PackCfPair(const RawCf& a, const RawCf& b, uint32_t out[3]) {
  out[0] = a.d0;
  out[1] = (a.d1 & 0xFFFFu) | ((b.d0 & 0xFFFFu) << 16);
  out[2] = ((b.d0 >> 16) & 0xFFFFu) | ((b.d1 & 0xFFFFu) << 16);
}

std::vector<uint32_t> BuildShader(const std::vector<RawCf>& cfs,
                                  const std::vector<RawInstr>& body) {
  std::vector<RawCf> padded = cfs;
  if ((padded.size() & 1u) != 0u) {
    padded.push_back(RawCf{0u, static_cast<uint32_t>(ControlFlowOpcode::kNop) << 12});
  }
  std::vector<uint32_t> out;
  out.reserve((padded.size() / 2u + body.size()) * 3u);
  for (size_t i = 0; i < padded.size(); i += 2u) {
    uint32_t pair[3]{};
    PackCfPair(padded[i], padded[i + 1u], pair);
    out.push_back(pair[0]);
    out.push_back(pair[1]);
    out.push_back(pair[2]);
  }
  for (const RawInstr& ins : body) {
    out.push_back(ins.d0);
    out.push_back(ins.d1);
    out.push_back(ins.d2);
  }
  return out;
}

RawCf MakeCfExec(uint32_t addr, uint32_t count, uint32_t seq, bool is_end, bool pred_clean = true) {
  RawCf cf;
  cf.d0 = (addr & 0xFFFu) | ((count & 0x7u) << 12) | ((seq & 0xFFFu) << 16);
  const ControlFlowOpcode op = is_end ? ControlFlowOpcode::kExecEnd : ControlFlowOpcode::kExec;
  cf.d1 = ((pred_clean ? 1u : 0u) << 9) | (static_cast<uint32_t>(op) << 12);
  return cf;
}

RawCf MakeCfCondExec(uint32_t addr,
                     uint32_t count,
                     uint32_t seq,
                     uint32_t bool_addr,
                     bool cond,
                     bool is_end,
                     bool pred_clean = false) {
  RawCf cf;
  cf.d0 = (addr & 0xFFFu) | ((count & 0x7u) << 12) | ((seq & 0xFFFu) << 16);
  ControlFlowOpcode op = ControlFlowOpcode::kCondExec;
  if (pred_clean) {
    op = is_end ? ControlFlowOpcode::kCondExecPredCleanEnd : ControlFlowOpcode::kCondExecPredClean;
  } else {
    op = is_end ? ControlFlowOpcode::kCondExecEnd : ControlFlowOpcode::kCondExec;
  }
  cf.d1 = ((bool_addr & 0xFFu) << 2) | ((cond ? 1u : 0u) << 10) |
          (static_cast<uint32_t>(op) << 12);
  return cf;
}

RawCf MakeCfCondExecPred(uint32_t addr, uint32_t count, uint32_t seq, bool cond, bool is_end) {
  RawCf cf;
  cf.d0 = (addr & 0xFFFu) | ((count & 0x7u) << 12) | ((seq & 0xFFFu) << 16);
  const ControlFlowOpcode op =
      is_end ? ControlFlowOpcode::kCondExecPredEnd : ControlFlowOpcode::kCondExecPred;
  cf.d1 = ((cond ? 1u : 0u) << 10) | (static_cast<uint32_t>(op) << 12);
  return cf;
}

RawCf MakeCfLoopStart(uint32_t skip_addr, uint32_t loop_id, bool is_repeat = false) {
  RawCf cf;
  cf.d0 = (skip_addr & 0x1FFFu) | ((is_repeat ? 1u : 0u) << 13) | ((loop_id & 0x1Fu) << 16);
  cf.d1 = static_cast<uint32_t>(ControlFlowOpcode::kLoopStart) << 12;
  return cf;
}

RawCf MakeCfLoopEnd(uint32_t body_addr, uint32_t loop_id, bool pred_break = false, bool cond = true) {
  RawCf cf;
  cf.d0 = (body_addr & 0x1FFFu) | ((loop_id & 0x1Fu) << 16) | ((pred_break ? 1u : 0u) << 21);
  cf.d1 = ((cond ? 1u : 0u) << 10) | (static_cast<uint32_t>(ControlFlowOpcode::kLoopEnd) << 12);
  return cf;
}

RawCf MakeCfCondCall(uint32_t target,
                     bool uncond,
                     bool predicated = false,
                     uint32_t bool_addr = 0u,
                     bool cond = true) {
  RawCf cf;
  cf.d0 = (target & 0x1FFFu) | ((uncond ? 1u : 0u) << 13) | ((predicated ? 1u : 0u) << 14);
  cf.d1 = ((bool_addr & 0xFFu) << 2) | ((cond ? 1u : 0u) << 10) |
          (static_cast<uint32_t>(ControlFlowOpcode::kCondCall) << 12);
  return cf;
}

RawCf MakeCfReturn() {
  RawCf cf;
  cf.d1 = static_cast<uint32_t>(ControlFlowOpcode::kReturn) << 12;
  return cf;
}

RawCf MakeCfCondJmp(uint32_t target,
                    bool uncond,
                    bool predicated = false,
                    uint32_t bool_addr = 0u,
                    bool cond = true) {
  RawCf cf;
  cf.d0 = (target & 0x1FFFu) | ((uncond ? 1u : 0u) << 13) | ((predicated ? 1u : 0u) << 14);
  cf.d1 = ((bool_addr & 0xFFu) << 2) | ((cond ? 1u : 0u) << 10) |
          (static_cast<uint32_t>(ControlFlowOpcode::kCondJmp) << 12);
  return cf;
}

// Sequence bits: 2 bits per instruction, bit 0 = fetch (1) / ALU (0), bit 1 = serialize.
uint32_t MakeSeq(std::initializer_list<bool> is_fetch) {
  uint32_t seq = 0u;
  uint32_t shift = 0u;
  for (bool f : is_fetch) {
    if (f) {
      seq |= (1u << shift);
    }
    shift += 2u;
  }
  return seq;
}

uint32_t MakeFetchDstSwiz(FetchDestinationSwizzle x,
                          FetchDestinationSwizzle y,
                          FetchDestinationSwizzle z,
                          FetchDestinationSwizzle w) {
  return static_cast<uint32_t>(x) | (static_cast<uint32_t>(y) << 3) |
         (static_cast<uint32_t>(z) << 6) | (static_cast<uint32_t>(w) << 9);
}

uint32_t MakeTexSrcSwiz(uint32_t x, uint32_t y, uint32_t z) {
  return (x & 3u) | ((y & 3u) << 2) | ((z & 3u) << 4);
}

// Encodes component-relative ALU swizzle from desired absolute components (0=x,1=y,2=z,3=w).
uint32_t MakeRelSwiz(uint32_t x, uint32_t y, uint32_t z, uint32_t w) {
  return ((x - 0u) & 3u) | (((y - 1u) & 3u) << 2) | (((z - 2u) & 3u) << 4) |
         (((w - 3u) & 3u) << 6);
}

// Encodes scalar ALU swizzle where a = component 3 (W) and b = component 0 (X).
uint32_t MakeScaSwiz(uint32_t a, uint32_t b = 0u) {
  return MakeRelSwiz(b, 1u, 2u, a);
}

RawInstr MakeVfetch(bool is_mini,
                    uint32_t vf_slot,
                    uint32_t src_reg,
                    uint32_t src_swiz,
                    uint32_t dst_reg,
                    uint32_t dst_swiz,
                    VertexFormat fmt,
                    bool is_signed,
                    bool is_integer,
                    SignedRepeatingFractionMode rf_mode,
                    bool rounded,
                    uint32_t stride_dwords,
                    int32_t offset_dwords,
                    int32_t exp_adjust = 0) {
  const uint32_t const_index = vf_slot / 3u;
  const uint32_t const_index_sel = vf_slot % 3u;
  RawInstr ins;
  ins.d0 = static_cast<uint32_t>(FetchOpcode::kVertexFetch) | ((src_reg & 0x3Fu) << 5) |
           ((dst_reg & 0x3Fu) << 12) | (1u << 19) | ((const_index & 0x1Fu) << 20) |
           ((const_index_sel & 0x3u) << 25) | ((src_swiz & 0x3u) << 30);
  ins.d1 = (dst_swiz & 0xFFFu) | ((is_signed ? 1u : 0u) << 12) | ((is_integer ? 1u : 0u) << 13) |
           (static_cast<uint32_t>(rf_mode) << 14) | ((rounded ? 1u : 0u) << 15) |
           (static_cast<uint32_t>(fmt) << 16) |
           ((static_cast<uint32_t>(exp_adjust) & 0x3Fu) << 24) | ((is_mini ? 1u : 0u) << 30);
  ins.d2 = (stride_dwords & 0xFFu) | ((static_cast<uint32_t>(offset_dwords) & 0x7FFFFFu) << 8);
  return ins;
}

RawInstr MakeTfetch(FetchOpcode opcode,
                    uint32_t tf_slot,
                    FetchOpDimension dim,
                    uint32_t src_reg,
                    uint32_t src_swiz,
                    uint32_t dst_reg,
                    uint32_t dst_swiz,
                    bool denorm = false,
                    bool use_reg_lod = false,
                    bool use_reg_grad = false,
                    int32_t lod_bias_16ths = 0,
                    int32_t off_x_2 = 0,
                    int32_t off_y_2 = 0,
                    int32_t off_z_2 = 0) {
  RawInstr ins;
  ins.d0 = static_cast<uint32_t>(opcode) | ((src_reg & 0x3Fu) << 5) | ((dst_reg & 0x3Fu) << 12) |
           (1u << 19) | ((tf_slot & 0x1Fu) << 20) | ((denorm ? 1u : 0u) << 25) |
           ((src_swiz & 0x3Fu) << 26);
  // mag/min/mip=kUseFetchConst(3), aniso=kUseFetchConst(7), arb=kUseFetchConst(7), vol=3.
  ins.d1 = (dst_swiz & 0xFFFu) | (3u << 12) | (3u << 14) | (3u << 16) | (7u << 18) | (7u << 21) |
           (3u << 24) | (3u << 26) | ((use_reg_lod ? 1u : 0u) << 29);
  ins.d2 = (use_reg_grad ? 1u : 0u) | ((static_cast<uint32_t>(lod_bias_16ths) & 0x7Fu) << 2) |
           (static_cast<uint32_t>(dim) << 14) | ((static_cast<uint32_t>(off_x_2) & 0x1Fu) << 16) |
           ((static_cast<uint32_t>(off_y_2) & 0x1Fu) << 21) |
           ((static_cast<uint32_t>(off_z_2) & 0x1Fu) << 26);
  return ins;
}

struct AluSpec {
  AluVectorOpcode vec_op = AluVectorOpcode::kMax;
  uint32_t vec_dst = 0u;
  uint32_t vec_mask = 0u;
  bool vec_dst_rel = false;
  bool vec_clamp = false;

  AluScalarOpcode sca_op = AluScalarOpcode::kRetainPrev;
  uint32_t sca_dst = 0u;
  uint32_t sca_mask = 0u;
  bool sca_dst_rel = false;
  bool sca_clamp = false;

  bool is_export = false;
  bool abs_constants = false;
  bool const0_rel = false;
  bool const1_rel = false;
  bool const_addr_a0 = false;
  bool predicated = false;
  bool pred_cond = true;

  bool s1_temp = true;
  uint32_t s1_reg = 0u;
  uint32_t s1_swiz = 0u;
  bool s1_neg = false;

  bool s2_temp = true;
  uint32_t s2_reg = 0u;
  uint32_t s2_swiz = 0u;
  bool s2_neg = false;

  bool s3_temp = true;
  uint32_t s3_reg = 0u;
  uint32_t s3_swiz = 0u;
  bool s3_neg = false;
};

RawInstr MakeAlu(const AluSpec& s) {
  RawInstr ins;
  ins.d0 = (s.vec_dst & 0x3Fu) | ((s.vec_dst_rel ? 1u : 0u) << 6) |
           ((s.abs_constants ? 1u : 0u) << 7) | ((s.sca_dst & 0x3Fu) << 8) |
           ((s.sca_dst_rel ? 1u : 0u) << 14) | ((s.is_export ? 1u : 0u) << 15) |
           ((s.vec_mask & 0xFu) << 16) | ((s.sca_mask & 0xFu) << 20) |
           ((s.vec_clamp ? 1u : 0u) << 24) | ((s.sca_clamp ? 1u : 0u) << 25) |
           (static_cast<uint32_t>(s.sca_op) << 26);
  ins.d1 = (s.s3_swiz & 0xFFu) | ((s.s2_swiz & 0xFFu) << 8) | ((s.s1_swiz & 0xFFu) << 16) |
           ((s.s3_neg ? 1u : 0u) << 24) | ((s.s2_neg ? 1u : 0u) << 25) |
           ((s.s1_neg ? 1u : 0u) << 26) | ((s.pred_cond ? 1u : 0u) << 27) |
           ((s.predicated ? 1u : 0u) << 28) | ((s.const_addr_a0 ? 1u : 0u) << 29) |
           ((s.const1_rel ? 1u : 0u) << 30) | ((s.const0_rel ? 1u : 0u) << 31);
  ins.d2 = (s.s3_reg & 0xFFu) | ((s.s2_reg & 0xFFu) << 8) | ((s.s1_reg & 0xFFu) << 16) |
           (static_cast<uint32_t>(s.vec_op) << 24) | ((s.s3_temp ? 1u : 0u) << 29) |
           ((s.s2_temp ? 1u : 0u) << 30) | ((s.s1_temp ? 1u : 0u) << 31);
  return ins;
}

RawInstr MakeAluMov(uint32_t dst, uint32_t mask, uint32_t src_reg, uint32_t src_swiz = 0u) {
  AluSpec s;
  s.vec_op = AluVectorOpcode::kMax;
  s.vec_dst = dst;
  s.vec_mask = mask;
  s.s1_temp = true;
  s.s1_reg = src_reg;
  s.s1_swiz = src_swiz;
  s.s2_temp = true;
  s.s2_reg = src_reg;
  s.s2_swiz = src_swiz;
  return MakeAlu(s);
}

RawInstr MakeAluExportMov(uint32_t exp_reg, uint32_t mask, uint32_t src_reg) {
  AluSpec s;
  s.is_export = true;
  s.vec_op = AluVectorOpcode::kMax;
  s.vec_dst = exp_reg;
  s.vec_mask = mask;
  s.s1_temp = true;
  s.s1_reg = src_reg;
  s.s2_temp = true;
  s.s2_reg = src_reg;
  return MakeAlu(s);
}

RawInstr MakeAluConstRegScalar(AluScalarOpcode op,
                               uint32_t sca_dst,
                               uint32_t sca_mask,
                               uint32_t const_reg,
                               uint32_t temp_reg,
                               uint32_t const_comp,
                               uint32_t temp_comp) {
  AluSpec s;
  const uint32_t op_val = static_cast<uint32_t>(op);
  // Per AluInstruction::GetScalarConstRegOpSrcTempReg(): bit0 = op&1, bit1 = src3_sel, bits2..5 = src3_swiz[2..5].
  CHECK((op_val & 1u) == (temp_reg & 1u));
  s.sca_op = op;
  s.sca_dst = sca_dst;
  s.sca_mask = sca_mask;
  s.s3_temp = ((temp_reg >> 1) & 1u) != 0u;
  s.s3_reg = const_reg;
  // Low 2 bits of src3_swiz carry temp_comp (rel to X=0); bits 2..5 carry temp_reg[2..5]; bits 6..7 carry const_comp (rel to W=3).
  s.s3_swiz = (temp_comp & 3u) | (temp_reg & 0x3Cu) | (((const_comp - 3u) & 3u) << 6);
  return MakeAlu(s);
}

void RecordCompiled(const char* name,
                    XenosShaderStage stage,
                    const TranslatedHlslResult& res,
                    size_t max_dxbc_bytes = 0u,
                    bool use_opt_level_0 = false) {
  if (res.ok) {
    g_compiled_shaders.push_back(
        CompiledShaderCase{name, stage, res.hlsl, max_dxbc_bytes, use_opt_level_0});
  }
}

void TestMetaUniformAbi() {
  static_assert(sizeof(Native3DVsMetaUniforms) == 256u);
  static_assert(sizeof(Native3DVsMetaUniforms) % 16u == 0u);
  static_assert(sizeof(Native3DPsMetaUniforms) == 608u);
  static_assert(sizeof(Native3DPsMetaUniforms) % 16u == 0u);
  CHECK(kTranslatorVersion >= 1u);

  XenosShaderTranslateInput empty_in;
  const TranslatedHlslResult empty_res = TranslateXenosUcodeToHlsl(empty_in);
  CHECK(!empty_res.ok);
  CHECK(!empty_res.error.empty());
}

void TestSimpleVsVfetchAndPosExport() {
  // CF 0: exec addr=1, count=2, fetch0 (vfetch_full vf95 FLOAT3 -> r0.xyz,1), fetch1 (vfetch_mini FLOAT2 -> r0.xy,0,1 overwriting r0!)
  // CF 1: exec addr=3, count=6, alu dp4 c0..c3 -> r1.xyzw, export oPos(62), export o0(0)
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 2u, MakeSeq({true, true}), false),
      MakeCfExec(3u, 6u, MakeSeq({false, false, false, false, false, false}), true),
  };

  std::vector<RawInstr> body;
  // 0: vfetch_full vf95, src r0.x, dst r0.xyz1, FLOAT3 stride=8 offset=0
  body.push_back(MakeVfetch(false, 95u, 0u, 0u, 0u,
                            MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::k1),
                            VertexFormat::k_32_32_32_FLOAT, false, false,
                            SignedRepeatingFractionMode::kZeroClampMinusOne, false, 8u, 0));
  // 1: vfetch_mini dst r0.xy01 (overwrites r0!), FLOAT2 offset=3
  body.push_back(MakeVfetch(true, 0u, 0u, 0u, 0u,
                            MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::k0,
                                             FetchDestinationSwizzle::k1),
                            VertexFormat::k_32_32_FLOAT, false, false,
                            SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 3));
  // 2..5: dp4 r1.{x,y,z,w}, r0, c{0,1,2,3}
  for (uint32_t row = 0; row < 4u; ++row) {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kDp4;
    s.vec_dst = 1u;
    s.vec_mask = 1u << row;
    s.s1_temp = true;
    s.s1_reg = 0u;
    s.s2_temp = false;
    s.s2_reg = row;
    body.push_back(MakeAlu(s));
  }
  // 6: export oPos = r1.xyzw
  body.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u));
  // 7: export o0 = r0.xyzw
  body.push_back(
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSInterpolator0), 0xFu, 0u));

  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 3u;
  in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});
  in.filter_vs_to_ps_semantics = true;
  in.ps_required_semantics = {80u, 81u};

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(res.num_storage_buffers == 1u);
  CHECK(res.num_samplers == 0u);
  CHECK(res.num_uniform_buffers == 2u);
  CHECK(res.vfetch_buffers.size() == 1u);
  CHECK(res.vfetch_buffers[0].vf_slot == 95u);
  CHECK(res.vfetch_buffers[0].host_register == 0u);
  CHECK(Contains(res.hlsl, "ByteAddressBuffer vb_0 : register(t0, space0)"));
  CHECK(Contains(res.hlsl, "cbuffer VsConsts : register(b0, space1)"));
  CHECK(Contains(res.hlsl, "cbuffer VsMeta : register(b1, space1)"));
  CHECK(Contains(res.hlsl, "SV_VertexID"));
  CHECK(Contains(res.hlsl, "SV_Position"));
  CHECK(Contains(res.hlsl, "TEXCOORD80"));
  CHECK(Contains(res.hlsl, "TEXCOORD81"));
  CHECK(Contains(res.hlsl, "vf_byte_addr"));
  CHECK(Contains(res.hlsl, "flags.x & 0x400u"));
  CHECK(Contains(res.hlsl, "flags.x & 0x100u"));
  CHECK(Contains(res.hlsl, "flags.x & 0x200u"));
  CHECK(Contains(res.hlsl, "ndc_scale"));
  CHECK(Contains(res.hlsl, "ndc_offset"));
  CHECK(res.semantic_ids.size() == 2u);
  CHECK(res.semantic_ids[0] == 80u);
  CHECK(res.semantic_ids[1] == 81u);
  RecordCompiled("simple_vs_vfetch_and_pos_export", XenosShaderStage::kVertex, res);
}

void TestAluSimultaneousVecScalarRw() {
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 3u, MakeSeq({false, false, false}), true),
  };
  AluSpec dual;
  dual.vec_op = AluVectorOpcode::kMul;
  dual.vec_dst = 0u;
  dual.vec_mask = 0x7u;  // r0.xyz
  dual.s1_temp = true;
  dual.s1_reg = 0u;
  dual.s2_temp = true;
  dual.s2_reg = 1u;
  dual.sca_op = AluScalarOpcode::kAdds;
  dual.sca_dst = 0u;
  dual.sca_mask = 0x8u;  // r0.w
  dual.s3_temp = true;
  dual.s3_reg = 0u;
  dual.s3_swiz = MakeScaSwiz(0u, 1u);  // r0.x + r0.y

  std::vector<RawInstr> body = {
      MakeAlu(dual),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSInterpolator0), 0xFu, 0u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 3u;
  in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  const size_t pos_vec = res.hlsl.find("float4 vec_res");
  const size_t pos_sca = res.hlsl.find("float sca_res");
  const size_t pos_assign_vec = res.hlsl.find("r_0.xyz = vec_res");
  const size_t pos_assign_sca = res.hlsl.find("r_0.w = sca_res");
  CHECK(pos_vec != std::string::npos);
  CHECK(pos_sca != std::string::npos);
  CHECK(pos_assign_vec != std::string::npos);
  CHECK(pos_assign_sca != std::string::npos);
  CHECK(pos_vec < pos_assign_vec);
  CHECK(pos_sca < pos_assign_vec);
  CHECK(pos_vec < pos_assign_sca);
  CHECK(pos_sca < pos_assign_sca);
  RecordCompiled("alu_simultaneous_vec_scalar_rw", XenosShaderStage::kVertex, res);
}

void TestAluExportRulesAndXeMul() {
  // VS exercising export (1,1)->1.0, (0,0)+rel->0.0, xe_mul, abs+neg, maxa/a0, setp_gt/p0,
  // muls_prev2, retain_prev, rcpc/rcpf/rsqc/rsqf/logc/max4/dst/mulsc0/addsc1/subsc0.
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 7u, MakeSeq({false, false, false, false, false, false}), false),
      MakeCfExec(8u, 6u, MakeSeq({false, false, false, false, false, false}), true),
  };

  std::vector<RawInstr> body;
  // 0: maxa r2, c0, r0 + setp_gt r3.x, c1.w (with abs_constants + negate on s1, rel c[a0+2] in next)
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kMaxA;
    s.vec_dst = 2u;
    s.vec_mask = 0xFu;
    s.abs_constants = true;
    s.s1_temp = false;
    s.s1_reg = 0u;
    s.s1_neg = true;
    s.s2_temp = true;
    s.s2_reg = 0u;
    s.sca_op = AluScalarOpcode::kSetpGt;
    s.sca_dst = 3u;
    s.sca_mask = 0x1u;
    s.s3_temp = false;
    s.s3_reg = 1u;
    s.s3_swiz = MakeScaSwiz(3u, 0u);
    body.push_back(MakeAlu(s));
  }
  // 1: predicated mul r2, r2, c[a0+2] + muls_prev2 r3.x, r2.wx
  {
    AluSpec s;
    s.predicated = true;
    s.pred_cond = true;
    s.vec_op = AluVectorOpcode::kMul;
    s.vec_dst = 2u;
    s.vec_mask = 0xFu;
    s.s1_temp = true;
    s.s1_reg = 2u;
    s.s2_temp = false;
    s.s2_reg = 2u;
    s.const0_rel = true;
    s.const_addr_a0 = true;
    s.sca_op = AluScalarOpcode::kMulsPrev2;
    s.sca_dst = 3u;
    s.sca_mask = 0x1u;
    s.s3_temp = true;
    s.s3_reg = 2u;
    s.s3_swiz = MakeScaSwiz(3u, 0u);
    body.push_back(MakeAlu(s));
  }
  // 2: max4 r4.x, r2 + rcpc r4.y, r2.x
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kMax4;
    s.vec_dst = 4u;
    s.vec_mask = 0x1u;
    s.s1_temp = true;
    s.s1_reg = 2u;
    s.sca_op = AluScalarOpcode::kRcpc;
    s.sca_dst = 4u;
    s.sca_mask = 0x2u;
    s.s3_temp = true;
    s.s3_reg = 2u;
    s.s3_swiz = MakeScaSwiz(0u);
    body.push_back(MakeAlu(s));
  }
  // 3: dst r5, r2, r3 + rcpf r4.z, r2.x
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kDst;
    s.vec_dst = 5u;
    s.vec_mask = 0xFu;
    s.s1_temp = true;
    s.s1_reg = 2u;
    s.s2_temp = true;
    s.s2_reg = 3u;
    s.sca_op = AluScalarOpcode::kRcpf;
    s.sca_dst = 4u;
    s.sca_mask = 0x4u;
    s.s3_temp = true;
    s.s3_reg = 2u;
    s.s3_swiz = MakeScaSwiz(0u);
    body.push_back(MakeAlu(s));
  }
  // 4: add r5, r5, r4 + rsqc r4.w, r2.x
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kAdd;
    s.vec_dst = 5u;
    s.vec_mask = 0xFu;
    s.s1_temp = true;
    s.s1_reg = 5u;
    s.s2_temp = true;
    s.s2_reg = 4u;
    s.sca_op = AluScalarOpcode::kRsqc;
    s.sca_dst = 4u;
    s.sca_mask = 0x8u;
    s.s3_temp = true;
    s.s3_reg = 2u;
    s.s3_swiz = MakeScaSwiz(0u);
    body.push_back(MakeAlu(s));
  }
  // 5: rsqf r5.x, r2.x + vector nop
  {
    AluSpec s;
    s.sca_op = AluScalarOpcode::kRsqf;
    s.sca_dst = 5u;
    s.sca_mask = 0x1u;
    s.s3_temp = true;
    s.s3_reg = 2u;
    s.s3_swiz = MakeScaSwiz(0u);
    body.push_back(MakeAlu(s));
  }
  // 6: logc r5.y, r2.x
  {
    AluSpec s;
    s.sca_op = AluScalarOpcode::kLogc;
    s.sca_dst = 5u;
    s.sca_mask = 0x2u;
    s.s3_temp = true;
    s.s3_reg = 2u;
    s.s3_swiz = MakeScaSwiz(0u);
    body.push_back(MakeAlu(s));
  }
  // 7: mulsc0 r5.z, c4.w, r2.x
  body.push_back(MakeAluConstRegScalar(AluScalarOpcode::kMulsc0, 5u, 0x4u, 4u, 2u, 3u, 0u));
  // 8: addsc1 r5.w, c4.x, r3.y
  body.push_back(MakeAluConstRegScalar(AluScalarOpcode::kAddsc1, 5u, 0x8u, 4u, 3u, 0u, 1u));
  // 9: subsc0 r4.x, c4.y, r2.z
  body.push_back(MakeAluConstRegScalar(AluScalarOpcode::kSubsc0, 4u, 0x1u, 4u, 2u, 1u, 2u));
  // 10: retain_prev r4.y (reads ps)
  {
    AluSpec s;
    s.sca_op = AluScalarOpcode::kRetainPrev;
    s.sca_dst = 4u;
    s.sca_mask = 0x2u;
    body.push_back(MakeAlu(s));
  }
  // 11: export oPos: vec_mask=0b1101 (x,z,w), sca_mask=0b1010 (y,w), sca_dst_rel=1 ->
  //   x: vec_res.x, y: sca_res, z: vec_res.z, w: 1.0
  // Next export o0: vec_mask=0b0001 (x), sca_mask=0b0010 (y), sca_dst_rel=1 ->
  //   x: vec_res.x, y: sca_res, z: 0.0, w: 0.0
  {
    AluSpec s;
    s.is_export = true;
    s.vec_op = AluVectorOpcode::kMax;
    s.vec_dst = static_cast<uint32_t>(ExportRegister::kVSPosition);
    s.vec_mask = 0xDu;
    s.sca_op = AluScalarOpcode::kAdds;
    s.sca_mask = 0xAu;
    s.sca_dst_rel = true;
    s.s1_temp = true;
    s.s1_reg = 5u;
    s.s2_temp = true;
    s.s2_reg = 5u;
    s.s3_temp = true;
    s.s3_reg = 4u;
    s.s3_swiz = MakeScaSwiz(0u, 1u);
    body.push_back(MakeAlu(s));
  }
  {
    AluSpec s;
    s.is_export = true;
    s.vec_op = AluVectorOpcode::kMax;
    s.vec_dst = static_cast<uint32_t>(ExportRegister::kVSInterpolator0);
    s.vec_mask = 0x1u;
    s.sca_op = AluScalarOpcode::kRetainPrev;
    s.sca_mask = 0x2u;
    s.sca_dst_rel = true;
    s.s1_temp = true;
    s.s1_reg = 5u;
    s.s2_temp = true;
    s.s2_reg = 5u;
    body.push_back(MakeAlu(s));
  }

  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 6u;
  in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(Contains(res.hlsl, "xe_mul("));
  CHECK(Contains(res.hlsl, "-(abs(c[0]))"));
  CHECK(Contains(res.hlsl, "a0"));
  CHECK(Contains(res.hlsl, "if (p0)"));
  CHECK(Contains(res.hlsl, "oPos.w = 1.0"));
  CHECK(Contains(res.hlsl, "out_v.o_0.z = 0.0"));
  CHECK(Contains(res.hlsl, "out_v.o_0.w = 0.0"));
  CHECK(Contains(res.hlsl, "xe_rcpc("));
  CHECK(Contains(res.hlsl, "xe_rcpf("));
  CHECK(Contains(res.hlsl, "xe_rsqc("));
  CHECK(Contains(res.hlsl, "xe_rsqf("));
  CHECK(Contains(res.hlsl, "xe_logc("));
  CHECK(Contains(res.hlsl, "xe_muls_prev2("));
  CHECK(Contains(res.hlsl, "ps"));
  RecordCompiled("alu_export_rules_and_xe_mul", XenosShaderStage::kVertex, res);

  // Separate PS checking kill_gt -> uses_discard == true and discard emission.
  std::vector<RawCf> ps_cfs = {
      MakeCfExec(1u, 2u, MakeSeq({false, false}), true),
  };
  AluSpec kill_op;
  kill_op.vec_op = AluVectorOpcode::kKillGt;
  kill_op.s1_temp = true;
  kill_op.s1_reg = 0u;
  kill_op.s2_temp = false;
  kill_op.s2_reg = 0u;
  std::vector<RawInstr> ps_body = {
      MakeAlu(kill_op),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 0u),
  };
  const std::vector<uint32_t> ps_ucode = BuildShader(ps_cfs, ps_body);
  XenosShaderTranslateInput ps_in;
  ps_in.stage = XenosShaderStage::kPixel;
  ps_in.host_ucode_dwords = ps_ucode.data();
  ps_in.ucode_dword_count = static_cast<uint32_t>(ps_ucode.size());
  ps_in.sq_program_cntl = 2u;
  ps_in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});
  const TranslatedHlslResult ps_res = TranslateXenosUcodeToHlsl(ps_in);
  CHECK(ps_res.ok);
  CHECK(ps_res.uses_discard);
  CHECK(Contains(ps_res.hlsl, "bool vec_kill = any("));
  CHECK(Contains(ps_res.hlsl, "discard;"));
  RecordCompiled("alu_ps_kill_gt", XenosShaderStage::kPixel, ps_res);
}

void TestPsTfetch2dCube3dDenseSamplers() {
  // PS sampling guest slots 0 (2D), 14 (2D shadow map), and 7 (Cube after kCube ALU op),
  // plus PsParamGen and oDepth export.
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 6u, MakeSeq({true, true, false, true, false, false}), true),
  };
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawInstr> body;
  // 0: tfetch2D r2, r0.xy, tf0
  body.push_back(MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                            MakeTexSrcSwiz(0u, 1u, 2u), 2u, dst_xyzw));
  // 1: tfetch2D r3, r0.xy, tf14 (shadow map)
  body.push_back(MakeTfetch(FetchOpcode::kTextureFetch, 14u, FetchOpDimension::k2D, 0u,
                            MakeTexSrcSwiz(0u, 1u, 2u), 3u, dst_xyzw));
  // 2: cube r4, r0.zzxy, r0.yxzz
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kCube;
    s.vec_dst = 4u;
    s.vec_mask = 0xFu;
    s.s1_temp = true;
    s.s1_reg = 0u;
    s.s1_swiz = MakeRelSwiz(2u, 2u, 0u, 1u);
    s.s2_temp = true;
    s.s2_reg = 0u;
    s.s2_swiz = MakeRelSwiz(1u, 0u, 2u, 2u);
    body.push_back(MakeAlu(s));
  }
  // 3: tfetchCube r5, r4.yxw, tf7
  body.push_back(MakeTfetch(FetchOpcode::kTextureFetch, 7u, FetchOpDimension::kCube, 4u,
                            MakeTexSrcSwiz(1u, 0u, 3u), 5u, dst_xyzw));
  // 4: add r2, r2, r3
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kAdd;
    s.vec_dst = 2u;
    s.vec_mask = 0xFu;
    s.s1_temp = true;
    s.s1_reg = 2u;
    s.s2_temp = true;
    s.s2_reg = 3u;
    body.push_back(MakeAlu(s));
  }
  // 5: add r2, r2, r5 + export oC0 = r2, and let's add a second exec to export oDepth too
  cfs[0] = MakeCfExec(1u, 7u, MakeSeq({true, true, false, true, false, false, false}), true);
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kAdd;
    s.vec_dst = 2u;
    s.vec_mask = 0xFu;
    s.s1_temp = true;
    s.s1_reg = 2u;
    s.s2_temp = true;
    s.s2_reg = 5u;
    body.push_back(MakeAlu(s));
  }
  // 6: export oC0 = r2 (replace with separate CF or pack two exports)
  cfs.clear();
  cfs.push_back(
      MakeCfExec(1u, 7u, MakeSeq({true, true, false, true, false, false, false}), false));
  cfs.push_back(MakeCfExec(8u, 1u, MakeSeq({false}), true));
  body.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 2u));
  body.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSDepth), 0x1u, 3u));

  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kPixel;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = (6u << 8) | (1u << 18);  // ps_num_reg=6, param_gen=1
  in.sq_context_misc = (1u << 8);               // param_gen_pos=1
  in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(res.num_samplers == 3u);
  CHECK(res.samplers.size() == 3u);
  CHECK(res.samplers[0].guest_slot == 0u && res.samplers[0].host_register == 0u &&
        res.samplers[0].dimension == 1u);
  CHECK(res.samplers[1].guest_slot == 14u && res.samplers[1].host_register == 1u &&
        res.samplers[1].dimension == 1u);
  CHECK(res.samplers[2].guest_slot == 7u && res.samplers[2].host_register == 2u &&
        res.samplers[2].dimension == 3u);
  CHECK(res.writes_depth);
  CHECK(res.uses_param_gen);
  CHECK(res.param_gen_pos == 1u);
  CHECK(Contains(res.hlsl, "Texture2D tex_0 : register(t0, space2)"));
  CHECK(Contains(res.hlsl, "Texture2D tex_1 : register(t1, space2)"));
  CHECK(Contains(res.hlsl, "TextureCube tex_2 : register(t2, space2)"));
  CHECK(Contains(res.hlsl, "SamplerState smp_2 : register(s2, space2)"));
  CHECK(Contains(res.hlsl, "cbuffer PsConsts : register(b0, space3)"));
  CHECK(Contains(res.hlsl, "cbuffer PsMeta : register(b1, space3)"));
  CHECK(Contains(res.hlsl, "xe_cube_dir("));
  CHECK(Contains(res.hlsl, "alpha_test"));
  CHECK(Contains(res.hlsl, "discard;"));
  CHECK(Contains(res.hlsl, "SV_Position"));
  CHECK(Contains(res.hlsl, "SV_IsFrontFace"));
  CHECK(Contains(res.hlsl, "SV_Depth"));
  CHECK(Contains(res.hlsl, "SV_Target0"));
  RecordCompiled("ps_tfetch_2d_cube_dense", XenosShaderStage::kPixel, res);

  // Additional PS covering 3D fetch, unnormalized coords, texel offset, LOD/gradient overrides,
  // getCompTexLOD, getGradients, setTexLOD, setGradientsH/V. (Max 6 fetches per Xenos exec!)
  std::vector<RawCf> cfs3 = {
      MakeCfExec(2u, 4u, MakeSeq({true, true, true, true}), false),
      MakeCfExec(6u, 3u, MakeSeq({true, true, true}), false),
      MakeCfExec(9u, 1u, MakeSeq({false}), true),
  };
  std::vector<RawInstr> body3;
  body3.push_back(MakeTfetch(FetchOpcode::kSetTextureLOD, 0u, FetchOpDimension::k2D, 0u, 0u, 0u,
                             0u));
  body3.push_back(MakeTfetch(FetchOpcode::kSetTextureGradientsHorz, 0u, FetchOpDimension::k2D, 0u,
                             MakeTexSrcSwiz(0u, 1u, 2u), 0u, 0u));
  body3.push_back(MakeTfetch(FetchOpcode::kSetTextureGradientsVert, 0u, FetchOpDimension::k2D, 0u,
                             MakeTexSrcSwiz(0u, 1u, 2u), 0u, 0u));
  body3.push_back(MakeTfetch(FetchOpcode::kTextureFetch, 2u, FetchOpDimension::k3DOrStacked, 0u,
                             MakeTexSrcSwiz(0u, 1u, 2u), 2u, dst_xyzw, true, true, false, 4, 2, -2,
                             1));
  body3.push_back(MakeTfetch(FetchOpcode::kTextureFetch, 5u, FetchOpDimension::k2D, 0u,
                             MakeTexSrcSwiz(0u, 1u, 2u), 3u, dst_xyzw, false, false, true));
  body3.push_back(MakeTfetch(FetchOpcode::kGetTextureComputedLOD, 2u,
                             FetchOpDimension::k3DOrStacked, 0u, MakeTexSrcSwiz(0u, 1u, 2u), 4u,
                             MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                              FetchDestinationSwizzle::kKeep,
                                              FetchDestinationSwizzle::kKeep,
                                              FetchDestinationSwizzle::kKeep)));
  body3.push_back(MakeTfetch(FetchOpcode::kGetTextureGradients, 0u, FetchOpDimension::k2D, 0u,
                             MakeTexSrcSwiz(0u, 1u, 2u), 5u, dst_xyzw));
  body3.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 2u));

  const std::vector<uint32_t> ucode3 = BuildShader(cfs3, body3);
  XenosShaderTranslateInput in3;
  in3.stage = XenosShaderStage::kPixel;
  in3.host_ucode_dwords = ucode3.data();
  in3.ucode_dword_count = static_cast<uint32_t>(ucode3.size());
  in3.sq_program_cntl = (6u << 8);
  in3.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

  const TranslatedHlslResult res3 = TranslateXenosUcodeToHlsl(in3);
  CHECK(res3.ok);
  CHECK(res3.num_samplers == 2u);
  CHECK(Contains(res3.hlsl, "Texture3D tex_0 : register(t0, space2)"));
  CHECK(Contains(res3.hlsl, "SampleLevel("));
  CHECK(Contains(res3.hlsl, "SampleGrad("));
  CHECK(Contains(res3.hlsl, "CalculateLevelOfDetailUnclamped("));
  CHECK(Contains(res3.hlsl, "ddx_coarse("));
  CHECK(Contains(res3.hlsl, "ddy_coarse("));
  CHECK(Contains(res3.hlsl, "tex_dims[0]"));
  RecordCompiled("ps_tfetch_3d_lod_grad", XenosShaderStage::kPixel, res3);
}

void TestCfLoopAndCondExecEnd() {
  // CF layout (6 CFs = 3 pairs, so body starts at addr 3):
  // 0: loop_start skip=3, loop_id=2
  // 1: exec addr=3, count=1 (r1 += c[aL + 0])
  // 2: loop_end body=1, loop_id=2, pred_break=true, cond=true
  // 3: cond_call target=5, uncond=false, bool_addr=3, cond=true
  // 4: exec_end addr=4, count=1 (export oPos = r1)
  // 5: return
  std::vector<RawCf> cfs = {
      MakeCfLoopStart(3u, 2u, false),
      MakeCfExec(3u, 1u, MakeSeq({false}), false),
      MakeCfLoopEnd(1u, 2u, true, true),
      MakeCfCondCall(5u, false, false, 3u, true),
      MakeCfExec(4u, 1u, MakeSeq({false}), true),
      MakeCfReturn(),
  };
  AluSpec acc;
  acc.vec_op = AluVectorOpcode::kAdd;
  acc.vec_dst = 1u;
  acc.vec_mask = 0xFu;
  acc.s1_temp = true;
  acc.s1_reg = 1u;
  acc.s2_temp = false;
  acc.s2_reg = 0u;
  acc.const0_rel = true;
  acc.const_addr_a0 = false;  // aL relative!
  std::vector<RawInstr> body = {
      MakeAlu(acc),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
  };

  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 2u;

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(!res.used_cf_state_machine);
  CHECK(!Contains(res.hlsl, "[branch] if (pc <"));
  CHECK(!Contains(res.hlsl, "switch (pc)"));
  CHECK(!Contains(res.hlsl, "call_stack"));
  CHECK(Contains(res.hlsl, "[loop] for ("));
  CHECK(Contains(res.hlsl, "loops["));
  CHECK(Contains(res.hlsl, "aL"));
  CHECK(Contains(res.hlsl, "bools["));
  RecordCompiled("cf_loop_and_call", XenosShaderStage::kVertex, res);

  // Straight-line shader with kCondExecEnd: must terminate ONLY when bool condition is true!
  std::vector<RawCf> cee_cfs = {
      MakeCfCondExec(1u, 1u, MakeSeq({false}), 4u, true, true, false),
      MakeCfExec(2u, 1u, MakeSeq({false}), true),
  };
  std::vector<RawInstr> cee_body = {
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
  };
  const std::vector<uint32_t> cee_ucode = BuildShader(cee_cfs, cee_body);
  XenosShaderTranslateInput cee_in;
  cee_in.stage = XenosShaderStage::kVertex;
  cee_in.host_ucode_dwords = cee_ucode.data();
  cee_in.ucode_dword_count = static_cast<uint32_t>(cee_ucode.size());
  cee_in.sq_program_cntl = 2u;

  const TranslatedHlslResult cee_res = TranslateXenosUcodeToHlsl(cee_in);
  CHECK(cee_res.ok);
  const size_t if_pos = cee_res.hlsl.find("if (((bools[0]");
  const size_t open_brace = cee_res.hlsl.find('{', if_pos == std::string::npos ? 0u : if_pos);
  size_t close_pos = std::string::npos;
  if (open_brace != std::string::npos) {
    int depth = 1;
    for (size_t i = open_brace + 1u; i < cee_res.hlsl.size(); ++i) {
      if (cee_res.hlsl[i] == '{') ++depth;
      else if (cee_res.hlsl[i] == '}') {
        if (--depth == 0) {
          close_pos = i;
          break;
        }
      }
    }
  }
  const size_t break_pos = cee_res.hlsl.find("break;", if_pos == std::string::npos ? 0u : if_pos);
  CHECK(if_pos != std::string::npos);
  CHECK(break_pos != std::string::npos);
  CHECK(close_pos != std::string::npos);
  CHECK(if_pos < break_pos && break_pos < close_pos);
  // Second exec (reading r_1) must follow the closing brace of the kCondExecEnd if block.
  const size_t second_exec_pos = cee_res.hlsl.find("r_1", close_pos == std::string::npos ? 0u : close_pos);
  CHECK(second_exec_pos != std::string::npos);
  RecordCompiled("cf_cond_exec_end", XenosShaderStage::kVertex, cee_res);

  // PS with a loop and implicit-LOD tfetch2D must compile cleanly under ps_5_1 (no FXC X3570!).
  std::vector<RawCf> ps_loop_cfs = {
      MakeCfLoopStart(3u, 0u, false),
      MakeCfExec(2u, 1u, MakeSeq({true}), false),
      MakeCfLoopEnd(1u, 0u, false, false),
      MakeCfExec(3u, 1u, MakeSeq({false}), true),
  };
  std::vector<RawInstr> ps_loop_body = {
      MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 1u,
                 MakeFetchDstSwiz(FetchDestinationSwizzle::kX, FetchDestinationSwizzle::kY,
                                  FetchDestinationSwizzle::kZ, FetchDestinationSwizzle::kW)),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
  };
  const std::vector<uint32_t> ps_loop_ucode = BuildShader(ps_loop_cfs, ps_loop_body);
  XenosShaderTranslateInput ps_loop_in;
  ps_loop_in.stage = XenosShaderStage::kPixel;
  ps_loop_in.host_ucode_dwords = ps_loop_ucode.data();
  ps_loop_in.ucode_dword_count = static_cast<uint32_t>(ps_loop_ucode.size());
  ps_loop_in.sq_program_cntl = (2u << 8);
  ps_loop_in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});
  const TranslatedHlslResult ps_loop_res = TranslateXenosUcodeToHlsl(ps_loop_in);
  CHECK(ps_loop_res.ok);
  RecordCompiled("cf_ps_loop_tfetch", XenosShaderStage::kPixel, ps_loop_res);
}

void TestVfetchPackedFormatsAndDeclPatching() {
  // 3 CFs (2 pairs, body starts at addr 2): 6 fetches + 1 fetch + export oPos (max 6 per exec).
  std::vector<RawCf> cfs = {
      MakeCfExec(2u, 6u, MakeSeq({true, true, true, true, true, true}), false),
      MakeCfExec(8u, 1u, MakeSeq({true}), false),
      MakeCfExec(9u, 1u, MakeSeq({false}), true),
  };
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawInstr> body;
  // 0: k_2_10_10_10 signed normalized (kZeroClampMinusOne) on vf95 (patched to stream 2 -> vf93!)
  body.push_back(MakeVfetch(false, 95u, 0u, 0u, 1u, dst_xyzw, VertexFormat::k_2_10_10_10, true,
                            false, SignedRepeatingFractionMode::kZeroClampMinusOne, false, 12u, 0));
  // 1: k_10_11_11 unsigned normalized
  body.push_back(MakeVfetch(true, 0u, 0u, 0u, 2u, dst_xyzw, VertexFormat::k_10_11_11, false, false,
                            SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 1));
  // 2: k_11_11_10 signed normalized (kNoZero)
  body.push_back(MakeVfetch(true, 0u, 0u, 0u, 3u, dst_xyzw, VertexFormat::k_11_11_10, true, false,
                            SignedRepeatingFractionMode::kNoZero, false, 0u, 2));
  // 3: k_16_16_FLOAT on vf94 (will be patched with D3DDECLTYPE_FLOAT16_2 = 0x2C235F -> k8in16 swap!)
  body.push_back(MakeVfetch(false, 94u, 0u, 0u, 4u, dst_xyzw, VertexFormat::k_16_16_FLOAT, false,
                            false, SignedRepeatingFractionMode::kZeroClampMinusOne, false, 8u, 0,
                            2));
  // 4: k_16_16_16_16_FLOAT
  body.push_back(MakeVfetch(true, 0u, 0u, 0u, 5u, dst_xyzw, VertexFormat::k_16_16_16_16_FLOAT,
                            false, false, SignedRepeatingFractionMode::kZeroClampMinusOne, false,
                            0u, 1));
  // 5: k_8_8_8_8 unsigned integer
  body.push_back(MakeVfetch(true, 0u, 0u, 0u, 6u, dst_xyzw, VertexFormat::k_8_8_8_8, false, true,
                            SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 3));
  // 6: k_16_16 signed integer
  body.push_back(MakeVfetch(true, 0u, 0u, 0u, 7u, dst_xyzw, VertexFormat::k_16_16, true, true,
                            SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 4));
  // 7: export oPos = r1
  body.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u));

  const std::vector<uint32_t> ucode = BuildShader(cfs, body);

  GuestVertexDeclKey decl;
  decl.element_count = 2u;
  // Element 0: usage=0 (POSITION), usage_index=0, stream=2 -> vf93, offset=16 bytes (4 dwords),
  // DEC3N-like type with k_2_10_10_10 (0x07), k8in32 (0x80), signed (0x100), normalized (0), swiz (X,Y,Z,W).
  decl.elements[0] = GuestVertexElement{
      2u, 16u,
      static_cast<uint32_t>(VertexFormat::k_2_10_10_10) | 0x80u | 0x100u | (0u << 10) | (1u << 13) |
          (2u << 16) | (3u << 19),
      0u, 0u, 0u};
  // Element 1: usage=5 (TEXCOORD), usage_index=0, stream=0 (override stride=6), offset=8 bytes (2 dwords),
  // Xbox 360 D3DDECLTYPE_FLOAT16_2 = 0x2C235F (has (type & 0xC0) == 0x40 -> k8in16 swizzle swap X<->Y!).
  decl.elements[1] = GuestVertexElement{0u, 8u, 0x2C235Fu, 0u, 5u, 0u};
  decl.stream_strides_dwords[0] = 4u;
  decl.stream_strides_dwords[2] = 9u;

  XenosVfetchPatchSlot p0;
  p0.instr_index = 0u;
  p0.usage = 0u;
  p0.usage_index = 0u;
  p0.orig_dwords[0] = body[0].d0;
  p0.orig_dwords[1] = body[0].d1;
  p0.orig_dwords[2] = body[0].d2;

  XenosVfetchPatchSlot p1;
  p1.instr_index = 3u;
  p1.usage = 5u;
  p1.usage_index = 0u;
  p1.orig_dwords[0] = body[3].d0;
  p1.orig_dwords[1] = body[3].d1;
  p1.orig_dwords[2] = body[3].d2;

  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 8u;
  in.vfetch_patches = {p0, p1};
  in.vertex_decl = &decl;
  in.override_stream0_stride_dwords = 6u;

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(res.num_storage_buffers == 2u);
  CHECK(res.vfetch_buffers.size() == 2u);
  CHECK(res.vfetch_buffers[0].vf_slot == 93u);  // 95 - stream 2!
  CHECK(res.vfetch_buffers[1].vf_slot == 95u);  // 95 - stream 0!
  CHECK(Contains(res.hlsl, "f16tof32("));
  CHECK(Contains(res.hlsl, "xe_unpack_2_10_10_10("));
  CHECK(Contains(res.hlsl, "xe_unpack_10_11_11("));
  CHECK(Contains(res.hlsl, "xe_unpack_11_11_10("));
  CHECK(Contains(res.hlsl, "xe_unpack_8_8_8_8("));
  CHECK(Contains(res.hlsl, "xe_unpack_16_16("));
  // Verify stride 9 dwords -> 36 bytes, offset 16 bytes -> +16, override stream0 stride 6 -> 24 bytes, offset 8 -> +8.
  CHECK(Contains(res.hlsl, "* 36"));
  CHECK(Contains(res.hlsl, "+ 16"));
  CHECK(Contains(res.hlsl, "* 24"));
  CHECK(Contains(res.hlsl, "+ 8"));
  // Verify k8in16 swizzle swap on p1 (FLOAT16_2 -> raw.y, raw.x, 0.0, 1.0).
  CHECK(Contains(res.hlsl, "float4(vf_raw.y, vf_raw.x, 0.0, 1.0)"));
  // Verify exp_adjust=2 -> ldexp / 4.0.
  CHECK(Contains(res.hlsl, "ldexp("));
  RecordCompiled("vfetch_packed_formats_and_patch", XenosShaderStage::kVertex, res);
}

void TestVsTfetchVtf() {
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 4u, MakeSeq({true, true, true, false}), true),
  };
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawInstr> body = {
      // 0: tfetch2D slot 16 with unnormalized + offset + lod_bias
      MakeTfetch(FetchOpcode::kTextureFetch, 16u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw, true, false, false, 8, 2, -2, 0),
      // 1: tfetchCube slot 17
      MakeTfetch(FetchOpcode::kTextureFetch, 17u, FetchOpDimension::kCube, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 2u, dst_xyzw),
      // 2: getWeights2D slot 16
      MakeTfetch(FetchOpcode::kGetTextureWeights, 16u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 3u, dst_xyzw),
      // 3: export oPos = r1
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 4u;

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(res.num_samplers == 2u);
  CHECK(!Contains(res.hlsl, "tex_dims"));
  CHECK(!Contains(res.hlsl, "tex_swiz"));
  CHECK(!Contains(res.hlsl, "xe_apply_tex_swiz"));
  CHECK(Contains(res.hlsl, "SampleLevel("));
  RecordCompiled("vs_tfetch_vtf", XenosShaderStage::kVertex, res);
}

void TestVfetchNoMemFullAndPatchedMini() {
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 5u, MakeSeq({true, true, true, true, false}), true),
  };
  const uint32_t dst_0001 = MakeFetchDstSwiz(FetchDestinationSwizzle::k0,
                                             FetchDestinationSwizzle::k0,
                                             FetchDestinationSwizzle::k0,
                                             FetchDestinationSwizzle::k1);
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawInstr> body = {
      // 0: vfetch_full vf95, src r3.y rounded, dst 0001 (!uses_memory!), stride 8 -> must still update vf_byte_addr!
      MakeVfetch(false, 95u, 3u, 1u, 1u, dst_0001, VertexFormat::k_32_32_32_FLOAT, false, false,
                 SignedRepeatingFractionMode::kZeroClampMinusOne, true, 8u, 0),
      // 1: unpatched vfetch_mini reading memory -> must use vf_byte_addr from instr 0 (vb_1 = vf95).
      MakeVfetch(true, 0u, 0u, 0u, 2u, dst_xyzw, VertexFormat::k_32_32_FLOAT, false, false,
                 SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 3),
      // 2: patched vfetch_mini (orig_dwords holds vfetch_mini) switching to stream 2 (vf93, stride 9 -> 36 bytes, offset 16 bytes).
      MakeVfetch(true, 0u, 0u, 0u, 3u, dst_xyzw, VertexFormat::k_32_32_FLOAT, false, false,
                 SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 0),
      // 3: unpatched vfetch_mini reading memory -> still reuses vf_byte_addr from instr 0 (vb_1 = vf95).
      MakeVfetch(true, 0u, 0u, 0u, 4u, dst_xyzw, VertexFormat::k_32_32_FLOAT, false, false,
                 SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 5),
      // 4: export oPos = r2
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 2u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);

  GuestVertexDeclKey decl;
  decl.element_count = 1u;
  // stream=2 -> vf93, offset=16 bytes (4 dwords), k_32_32_FLOAT (37), swiz (X,Y,0,1)
  decl.elements[0] = GuestVertexElement{2u, 16u, 0x2C23A5u, 0u, 5u, 0u};
  decl.stream_strides_dwords[2] = 9u;

  XenosVfetchPatchSlot p_mini;
  p_mini.instr_index = 2u;
  p_mini.usage = 5u;
  p_mini.usage_index = 0u;
  p_mini.orig_dwords[0] = body[2].d0;
  p_mini.orig_dwords[1] = body[2].d1;
  p_mini.orig_dwords[2] = body[2].d2;

  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 5u;
  in.vfetch_patches = {p_mini};
  in.vertex_decl = &decl;

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(res.num_storage_buffers == 2u);
  CHECK(res.vfetch_buffers.size() == 2u);
  CHECK(res.vfetch_buffers[0].vf_slot == 93u);
  CHECK(res.vfetch_buffers[1].vf_slot == 95u);
  // Instr 0 updates vf_byte_addr with vf_info[1].x and stride 32 bytes before writing 0,0,0,1.
  CHECK(Contains(res.hlsl, "vf_byte_addr = (int)vf_info[1].x + vf_idx * 32;"));
  // Patched mini inherits r[3].y + 0.5 from prev_full even though orig_dwords is a vfetch_mini,
  // and computes vf_local_base from vf_info[0].x and stride 36 bytes without overwriting vf_byte_addr.
  CHECK(Contains(res.hlsl, "int vf_idx = (int)floor(r_3.y + 0.5);\n    int vf_local_base = (int)vf_info[0].x + vf_idx * 36;"));
  CHECK(Contains(res.hlsl, "int vf_off = vf_local_base + 16;"));
  // Unpatched minis still reference vf_byte_addr with offsets +12 and +20.
  CHECK(Contains(res.hlsl, "int vf_off = vf_byte_addr + 12;"));
  CHECK(Contains(res.hlsl, "int vf_off = vf_byte_addr + 20;"));
  RecordCompiled("vfetch_nomem_full_and_patched_mini", XenosShaderStage::kVertex, res);
}

void TestCubeUnnormOffsetAndGetWeights3dCube() {
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 4u, MakeSeq({true, true, true, false}), true),
  };
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawInstr> body = {
      // 0: kCube + unnormalized + offsets (+1.0, -1.0)
      MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::kCube, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw, true, false, false, 0, 2, -2, 0),
      // 1: getWeights3D on slot 1
      MakeTfetch(FetchOpcode::kGetTextureWeights, 1u, FetchOpDimension::k3DOrStacked, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 2u, dst_xyzw),
      // 2: getWeightsCube on slot 0
      MakeTfetch(FetchOpcode::kGetTextureWeights, 0u, FetchOpDimension::kCube, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 3u, dst_xyzw),
      // 3: export oC0 = r1
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kPixel;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = (4u << 8);
  in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(Contains(res.hlsl, "tc.xy = (tc.xy + float2(1.0, -1.0)) * tex_dims[0].xy;"));
  CHECK(!Contains(res.hlsl, "tc.x += 1.0 * tex_dims[0].x"));
  CHECK(Contains(res.hlsl, "float3 tw = frac(uv / max(tex_dims[1].xyz, 1e-6) - 0.5);"));
  CHECK(Contains(res.hlsl, "float2 tw = frac(tc.xy / max(tex_dims[0].xy, 1e-6) - 0.5);"));
  RecordCompiled("ps_cube_unnorm_offset_and_weights", XenosShaderStage::kPixel, res);
}

void TestPsStructuredLoopOuterTfetch() {
  // 5 CFs (3 pairs, body starts at addr 3):
  // 0: exec addr=3, count=3 (outer tfetch2D tf0, getCompTexLOD tf0, getGradients)
  // 1: loop_start skip=4, loop_id=0
  // 2: exec addr=6, count=1 (inner tfetch2D tf1)
  // 3: loop_end body=2, loop_id=0
  // 4: exec_end addr=7, count=1 (export oC0 = r1)
  std::vector<RawCf> cfs = {
      MakeCfExec(3u, 3u, MakeSeq({true, true, true}), false),
      MakeCfLoopStart(4u, 0u, false),
      MakeCfExec(6u, 1u, MakeSeq({true}), false),
      MakeCfLoopEnd(2u, 0u, false, false),
      MakeCfExec(7u, 1u, MakeSeq({false}), true),
  };
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawInstr> body = {
      MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
      MakeTfetch(FetchOpcode::kGetTextureComputedLOD, 0u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 2u,
                 MakeFetchDstSwiz(FetchDestinationSwizzle::kX, FetchDestinationSwizzle::kKeep,
                                  FetchDestinationSwizzle::kKeep, FetchDestinationSwizzle::kKeep)),
      MakeTfetch(FetchOpcode::kGetTextureGradients, 0u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 3u, dst_xyzw),
      MakeTfetch(FetchOpcode::kTextureFetch, 1u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 4u, dst_xyzw),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kPixel;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = (5u << 8);
  in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(!Contains(res.hlsl, "if (pc <"));
  CHECK(!Contains(res.hlsl, "switch (pc)"));
  CHECK(Contains(res.hlsl, "[loop] for ("));
  CHECK(Contains(res.hlsl, "tex_0.SampleBias("));
  CHECK(Contains(res.hlsl, "tex_0.CalculateLevelOfDetailUnclamped("));
  CHECK(Contains(res.hlsl, "ddx_coarse("));
  CHECK(Contains(res.hlsl, "tex_1.SampleLevel("));
  RecordCompiled("ps_structured_loop_outer_tfetch", XenosShaderStage::kPixel, res);
}

void TestPsBoolLoopOffsetsAndSortedSignature() {
  // PS using Xenos PS-range bool_addr (128, 255) and loop_id (16, 31) in structured loop path.
  std::vector<RawCf> loop_cfs = {
      MakeCfLoopStart(3u, 16u, false),
      MakeCfCondExec(2u, 1u, MakeSeq({false}), 128u, true, false, false),
      MakeCfLoopEnd(1u, 16u, false, true),
      MakeCfCondExec(2u, 1u, MakeSeq({false}), 255u, true, true, false),
  };
  std::vector<RawInstr> loop_body = {
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 0u),
  };
  const std::vector<uint32_t> loop_ucode = BuildShader(loop_cfs, loop_body);
  XenosShaderTranslateInput ps_in;
  ps_in.stage = XenosShaderStage::kPixel;
  ps_in.host_ucode_dwords = loop_ucode.data();
  ps_in.ucode_dword_count = static_cast<uint32_t>(loop_ucode.size());
  ps_in.sq_program_cntl = 2u << 8u;
  ps_in.interpolators = {
      XenosInterpolatorBinding{1u, 160u, 0xFu},
      XenosInterpolatorBinding{0u, 80u, 0xFu},
  };
  const TranslatedHlslResult ps_res = TranslateXenosUcodeToHlsl(ps_in);
  CHECK(ps_res.ok);
  CHECK(Contains(ps_res.hlsl, "loops[0][0]"));
  CHECK(Contains(ps_res.hlsl, "bools[0] >> 0u"));
  CHECK(Contains(ps_res.hlsl, "bools[3] >> 31u"));
  CHECK(!Contains(ps_res.hlsl, "loops[4]["));
  CHECK(!Contains(ps_res.hlsl, "bools[4]"));
  CHECK(!Contains(ps_res.hlsl, "bools[7]"));
  const size_t ps_svpos = ps_res.hlsl.find("SV_Position");
  const size_t ps_tc80 = ps_res.hlsl.find("TEXCOORD80");
  const size_t ps_tc160 = ps_res.hlsl.find("TEXCOORD160");
  CHECK(ps_svpos != std::string::npos && ps_tc80 != std::string::npos &&
        ps_tc160 != std::string::npos);
  CHECK(ps_svpos < ps_tc80 && ps_tc80 < ps_tc160);
  RecordCompiled("ps_high_bool_loop_structured", XenosShaderStage::kPixel, ps_res);

  // PS using loop_id=31 in switch-fallback path (cond_call/return forces switch(pc)).
  std::vector<RawCf> sw_cfs = {
      MakeCfLoopStart(3u, 31u, false),
      MakeCfCondCall(5u, false, false, 160u, true),
      MakeCfLoopEnd(1u, 31u, false, true),
      MakeCfExec(3u, 1u, MakeSeq({false}), true),
      RawCf{},
      MakeCfReturn(),
  };
  const std::vector<uint32_t> sw_ucode = BuildShader(sw_cfs, loop_body);
  XenosShaderTranslateInput sw_in = ps_in;
  sw_in.host_ucode_dwords = sw_ucode.data();
  sw_in.ucode_dword_count = static_cast<uint32_t>(sw_ucode.size());
  const TranslatedHlslResult sw_res = TranslateXenosUcodeToHlsl(sw_in);
  CHECK(sw_res.ok);
  CHECK(!sw_res.used_cf_state_machine);
  CHECK(!Contains(sw_res.hlsl, "[branch] if (pc <"));
  CHECK(!Contains(sw_res.hlsl, "switch (pc)"));
  CHECK(Contains(sw_res.hlsl, "[loop] for ("));
  CHECK(Contains(sw_res.hlsl, "loops[3][3]"));
  CHECK(Contains(sw_res.hlsl, "bools[1] >> 0u"));
  CHECK(!Contains(sw_res.hlsl, "loops[7]"));
  CHECK(!Contains(sw_res.hlsl, "bools[5]"));
  RecordCompiled("ps_high_bool_loop_structured_call", XenosShaderStage::kPixel, sw_res);

  // VSOut filtered to exact PS semantics (including zero-filled 95) must be sorted by semantic_id.
  std::vector<RawCf> vs_cfs = {
      MakeCfExec(1u, 1u, MakeSeq({false}), true),
  };
  std::vector<RawInstr> vs_body = {
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
  };
  const std::vector<uint32_t> vs_ucode = BuildShader(vs_cfs, vs_body);
  XenosShaderTranslateInput vs_in;
  vs_in.stage = XenosShaderStage::kVertex;
  vs_in.host_ucode_dwords = vs_ucode.data();
  vs_in.ucode_dword_count = static_cast<uint32_t>(vs_ucode.size());
  vs_in.sq_program_cntl = 1u;
  vs_in.interpolators = {
      XenosInterpolatorBinding{1u, 160u, 0xFu},
      XenosInterpolatorBinding{0u, 80u, 0xFu},
  };
  vs_in.filter_vs_to_ps_semantics = true;
  vs_in.ps_required_semantics = {160u, 95u, 80u};
  const TranslatedHlslResult vs_res = TranslateXenosUcodeToHlsl(vs_in);
  CHECK(vs_res.ok);
  const size_t vs_svpos = vs_res.hlsl.find("SV_Position");
  const size_t vs_tc80 = vs_res.hlsl.find("TEXCOORD80");
  const size_t vs_tc95 = vs_res.hlsl.find("TEXCOORD95");
  const size_t vs_tc160 = vs_res.hlsl.find("TEXCOORD160");
  CHECK(vs_svpos < vs_tc80 && vs_tc80 < vs_tc95 && vs_tc95 < vs_tc160);
  RecordCompiled("vs_sorted_extra_zero_sig", XenosShaderStage::kVertex, vs_res);

  // >=64-CF dispatch must compile cleanly under FXC /O3 without X3528 nesting failures.
  std::vector<RawCf> big_cfs;
  big_cfs.reserve(72u);
  const uint32_t body_start = 36u;
  for (uint32_t i = 0u; i < 70u; ++i) {
    big_cfs.push_back(MakeCfCondExec(body_start, 1u, MakeSeq({false}), 128u + (i & 31u), true,
                                     false, false));
  }
  big_cfs.push_back(MakeCfCondCall(71u, true));
  big_cfs.push_back(MakeCfExec(body_start, 1u, MakeSeq({false}), true));
  const std::vector<uint32_t> big_ucode = BuildShader(big_cfs, loop_body);
  XenosShaderTranslateInput big_in = ps_in;
  big_in.host_ucode_dwords = big_ucode.data();
  big_in.ucode_dword_count = static_cast<uint32_t>(big_ucode.size());
  const TranslatedHlslResult big_res = TranslateXenosUcodeToHlsl(big_in);
  CHECK(big_res.ok);
  CHECK(big_res.used_cf_state_machine);
  CHECK(Contains(big_res.hlsl, "[branch] if (pc <"));
  CHECK(!Contains(big_res.hlsl, "switch (pc)"));
  RecordCompiled("ps_large_cf_dispatch_tree", XenosShaderStage::kPixel, big_res, 0u, true);
}

void TestNonPrefixVsPsLinkageAndSignedIntFlag() {
  // VS exports {TEXCOORD0, TEXCOORD1, TEXCOORD2}; PS reads non-prefix {TEXCOORD0, TEXCOORD2, TEXCOORD5}.
  std::vector<RawCf> vs_cfs = {
      MakeCfExec(1u, 4u, MakeSeq({false, false, false, false}), true),
  };
  std::vector<RawInstr> vs_body = {
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSInterpolator0), 0xFu, 0u),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSInterpolator1), 0xFu, 0u),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSInterpolator2), 0xFu, 0u),
  };
  const std::vector<uint32_t> vs_ucode = BuildShader(vs_cfs, vs_body);

  std::vector<RawCf> ps_cfs = {
      MakeCfExec(1u, 2u, MakeSeq({true, false}), true),
  };
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawInstr> ps_body = {
      MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
  };
  const std::vector<uint32_t> ps_ucode = BuildShader(ps_cfs, ps_body);

  XenosShaderTranslateInput ps_in;
  ps_in.stage = XenosShaderStage::kPixel;
  ps_in.host_ucode_dwords = ps_ucode.data();
  ps_in.ucode_dword_count = static_cast<uint32_t>(ps_ucode.size());
  ps_in.sq_program_cntl = 6u << 8u;
  ps_in.interpolators = {
      XenosInterpolatorBinding{0u, 0u, 0xFu},
      XenosInterpolatorBinding{2u, 2u, 0xFu},
      XenosInterpolatorBinding{3u, 5u, 0xFu},
  };
  const TranslatedHlslResult ps_res = TranslateXenosUcodeToHlsl(ps_in);
  CHECK(ps_res.ok);
  CHECK(ps_res.semantic_ids == (std::vector<uint8_t>{0u, 2u, 5u}));
  CHECK(kTexSwizSignedIntFlag == (1u << 21u));
  CHECK(Contains(ps_res.hlsl, "0x200000u"));
  CHECK(Contains(ps_res.hlsl, "signed_int"));
  CHECK(Contains(ps_res.hlsl, "b - 256.0"));
  RecordCompiled("ps_nonprefix_and_signed_int_swiz", XenosShaderStage::kPixel, ps_res);

  XenosShaderTranslateInput vs_in;
  vs_in.stage = XenosShaderStage::kVertex;
  vs_in.host_ucode_dwords = vs_ucode.data();
  vs_in.ucode_dword_count = static_cast<uint32_t>(vs_ucode.size());
  vs_in.sq_program_cntl = 3u;
  vs_in.interpolators = {
      XenosInterpolatorBinding{0u, 0u, 0xFu},
      XenosInterpolatorBinding{1u, 1u, 0xFu},
      XenosInterpolatorBinding{2u, 2u, 0xFu},
  };
  vs_in.filter_vs_to_ps_semantics = true;
  vs_in.ps_required_semantics = ps_res.semantic_ids;
  const TranslatedHlslResult vs_res = TranslateXenosUcodeToHlsl(vs_in);
  CHECK(vs_res.ok);
  CHECK(vs_res.semantic_ids == (std::vector<uint8_t>{0u, 2u, 5u}));
  CHECK(Contains(vs_res.hlsl, "float4 pos : SV_Position;"));
  CHECK(Contains(vs_res.hlsl, "float4 o_0 : TEXCOORD0;"));
  CHECK(!Contains(vs_res.hlsl, "TEXCOORD1"));
  CHECK(!Contains(vs_res.hlsl, "out_v.o_1"));
  CHECK(Contains(vs_res.hlsl, "float4 o_2 : TEXCOORD2;"));
  CHECK(Contains(vs_res.hlsl, "float4 oz_5 : TEXCOORD5;"));
  const size_t p_sv = vs_res.hlsl.find("SV_Position");
  const size_t p_0 = vs_res.hlsl.find("TEXCOORD0");
  const size_t p_2 = vs_res.hlsl.find("TEXCOORD2");
  const size_t p_5 = vs_res.hlsl.find("TEXCOORD5");
  CHECK(p_sv < p_0 && p_0 < p_2 && p_2 < p_5);
  RecordCompiled("vs_nonprefix_filtered_to_ps", XenosShaderStage::kVertex, vs_res);

  // Depth-only pass: VS emits SV_Position only (no TEXCOORD outputs).
  XenosShaderTranslateInput vs_depth = vs_in;
  vs_depth.ps_required_semantics.clear();
  const TranslatedHlslResult depth_res = TranslateXenosUcodeToHlsl(vs_depth);
  CHECK(depth_res.ok);
  CHECK(depth_res.semantic_ids.empty());
  CHECK(Contains(depth_res.hlsl, "SV_Position"));
  CHECK(!Contains(depth_res.hlsl, "TEXCOORD"));
  RecordCompiled("vs_depth_only_pos_only", XenosShaderStage::kVertex, depth_res);
}

void TestPsTexSwizSelectBeforeSignAndExpAdjust() {
  CHECK(kTranslatorVersion == 11u);
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 2u, MakeSeq({true, false}), true),
  };
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawInstr> body = {
      MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kPixel;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 2u << 8u;
  in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  const size_t fn_pos = res.hlsl.find("float4 xe_apply_tex_swiz(float4 v, uint4 swiz_pack)");
  CHECK(fn_pos != std::string::npos);
  const size_t sel_pos = res.hlsl.find("xe_sel_comp(", fn_pos == std::string::npos ? 0u : fn_pos);
  const size_t sgn_pos = res.hlsl.find("xe_apply_sign(", fn_pos == std::string::npos ? 0u : fn_pos);
  const size_t exp_pos =
      res.hlsl.find("asfloat(swiz_pack.y)", fn_pos == std::string::npos ? 0u : fn_pos);
  CHECK(sel_pos != std::string::npos && sgn_pos != std::string::npos &&
        exp_pos != std::string::npos);
  CHECK(sel_pos < sgn_pos);
  CHECK(sgn_pos < exp_pos);
  CHECK(Contains(res.hlsl, "swiz_pack.y != 0u"));
  CHECK(Contains(res.hlsl, ", tex_swiz[0])"));
  CHECK(!Contains(res.hlsl, ", tex_swiz[0].x)"));
  RecordCompiled("ps_tex_swiz_select_before_sign_exp", XenosShaderStage::kPixel, res);
}

void TestStructuredForwardIfAndIfElse() {
  // 6 CFs (3 pairs, body starts at addr 3):
  // 0: cjmp !b0 -> 3 (L_else)
  // 1: exec(A): r1 = r0 + c0
  // 2: jmp 4 (L_end)
  // 3: exec(B): r1 = r0 + c1
  // 4: exec_end(C): export oPos = r1
  // 5: nop
  std::vector<RawCf> cfs = {
      MakeCfCondJmp(3u, false, false, 0u, false),
      MakeCfExec(3u, 1u, MakeSeq({false}), false),
      MakeCfCondJmp(4u, true),
      MakeCfExec(4u, 1u, MakeSeq({false}), false),
      MakeCfExec(5u, 1u, MakeSeq({false}), true),
  };
  AluSpec add_a;
  add_a.vec_op = AluVectorOpcode::kAdd;
  add_a.vec_dst = 1u;
  add_a.vec_mask = 0xFu;
  add_a.s1_temp = true;
  add_a.s1_reg = 0u;
  add_a.s2_temp = false;
  add_a.s2_reg = 0u;

  AluSpec add_b = add_a;
  add_b.s2_reg = 1u;

  std::vector<RawInstr> body = {
      MakeAlu(add_a),
      MakeAlu(add_b),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 2u;

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(!res.used_cf_state_machine);
  CHECK(Contains(res.hlsl, "[branch] if"));
  CHECK(Contains(res.hlsl, "} else {"));
  CHECK(!Contains(res.hlsl, "while (pc != 0xFFFFFFFFu)"));
  // cjmp !b0 -> L_else means fallthrough (A / c[0]) executes when !(!b0) is true.
  const size_t if_pos = res.hlsl.find("[branch] if");
  const size_t else_pos = res.hlsl.find("} else {");
  const size_t c0_pos = res.hlsl.find("c[0]");
  const size_t c1_pos = res.hlsl.find("c[1]");
  CHECK(if_pos != std::string::npos && else_pos != std::string::npos);
  CHECK(c0_pos != std::string::npos && c1_pos != std::string::npos);
  CHECK(if_pos < c0_pos && c0_pos < else_pos && else_pos < c1_pos);
  RecordCompiled("structured_forward_if_else", XenosShaderStage::kVertex, res, 8192u);
}

void TestStructuredLoopWithBreakAndNopPadding() {
  // 6 CFs (3 pairs, body starts at addr 3):
  // 0: loop_start skip=5, loop_id=0
  // 1: cnop
  // 2: exec(body): r1 = r1 + c[aL+0]
  // 3: cjmp p0 -> 5
  // 4: loop_end body=2, loop_id=0
  // 5: exec_end: export oPos = r1
  std::vector<RawCf> cfs = {
      MakeCfLoopStart(5u, 0u, false),
      RawCf{0u, static_cast<uint32_t>(ControlFlowOpcode::kNop) << 12u},
      MakeCfExec(3u, 1u, MakeSeq({false}), false),
      MakeCfCondJmp(5u, false, true, 0u, true),
      MakeCfLoopEnd(2u, 0u, false, false),
      MakeCfExec(4u, 1u, MakeSeq({false}), true),
  };
  AluSpec acc;
  acc.vec_op = AluVectorOpcode::kAdd;
  acc.vec_dst = 1u;
  acc.vec_mask = 0xFu;
  acc.s1_temp = true;
  acc.s1_reg = 1u;
  acc.s2_temp = false;
  acc.s2_reg = 0u;
  acc.const0_rel = true;
  acc.const_addr_a0 = false;
  std::vector<RawInstr> body = {
      MakeAlu(acc),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 2u;

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(!res.used_cf_state_machine);
  CHECK(Contains(res.hlsl, "[loop] for"));
  CHECK(Contains(res.hlsl, "if (p0) break;"));
  CHECK(!Contains(res.hlsl, "while (pc != 0xFFFFFFFFu)"));
  RecordCompiled("structured_loop_break_nop_pad", XenosShaderStage::kVertex, res);
}

void TestStructuredNonRecursiveCondCallAndReturn() {
  // 4 CFs (2 pairs, body starts at addr 2):
  // 0: ccall b1 -> 2
  // 1: exec_end: export oPos = r1
  // 2: exec(sub_body): r1 = r0 + c0
  // 3: ret
  std::vector<RawCf> cfs = {
      MakeCfCondCall(2u, false, false, 1u, true),
      MakeCfExec(3u, 1u, MakeSeq({false}), true),
      MakeCfExec(2u, 1u, MakeSeq({false}), false),
      MakeCfReturn(),
  };
  AluSpec sub_add;
  sub_add.vec_op = AluVectorOpcode::kAdd;
  sub_add.vec_dst = 1u;
  sub_add.vec_mask = 0xFu;
  sub_add.s1_temp = true;
  sub_add.s1_reg = 0u;
  sub_add.s2_temp = false;
  sub_add.s2_reg = 0u;
  std::vector<RawInstr> body = {
      MakeAlu(sub_add),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 2u;

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(!res.used_cf_state_machine);
  CHECK(Contains(res.hlsl, "[branch] if"));
  CHECK(!Contains(res.hlsl, "call_stack"));
  CHECK(!Contains(res.hlsl, "while (pc != 0xFFFFFFFFu)"));
  RecordCompiled("structured_cond_call_return", XenosShaderStage::kVertex, res);

  // Two sequential calls to a subroutine containing a loop + early return must generate unique
  // loop variable names so FXC compiles cleanly with no redeclaration errors.
  std::vector<RawCf> dup_cfs = {
      MakeCfCondCall(3u, false, false, 1u, true),
      MakeCfCondCall(3u, false, false, 2u, true),
      MakeCfExec(6u, 1u, MakeSeq({false}), true),
      MakeCfCondJmp(5u, false, false, 3u, false),
      MakeCfReturn(),
      MakeCfLoopStart(8u, 0u, false),
      MakeCfExec(5u, 1u, MakeSeq({false}), false),
      MakeCfLoopEnd(6u, 0u, false, false),
      MakeCfReturn(),
  };
  AluSpec acc;
  acc.vec_op = AluVectorOpcode::kAdd;
  acc.vec_dst = 1u;
  acc.vec_mask = 0xFu;
  acc.s1_temp = true;
  acc.s1_reg = 1u;
  acc.s2_temp = false;
  acc.s2_reg = 0u;
  acc.const0_rel = true;
  acc.const_addr_a0 = false;
  std::vector<RawInstr> dup_body = {
      MakeAlu(acc),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
  };
  const std::vector<uint32_t> dup_ucode = BuildShader(dup_cfs, dup_body);
  XenosShaderTranslateInput dup_in = in;
  dup_in.host_ucode_dwords = dup_ucode.data();
  dup_in.ucode_dword_count = static_cast<uint32_t>(dup_ucode.size());
  const TranslatedHlslResult dup_res = TranslateXenosUcodeToHlsl(dup_in);
  CHECK(dup_res.ok);
  CHECK(!dup_res.used_cf_state_machine);
  CHECK(Contains(dup_res.hlsl, "lc_0"));
  CHECK(Contains(dup_res.hlsl, "lc_1"));
  CHECK(Contains(dup_res.hlsl, "do {"));
  CHECK(!Contains(dup_res.hlsl, "call_stack"));
  RecordCompiled("structured_double_call_loop_early_ret", XenosShaderStage::kVertex, dup_res);
}

void TestStructuredPredicatedBranchUsesSampleLevel() {
  // 6 CFs (3 pairs, body starts at addr 3):
  // 0: cjmp !b0 -> 2 (uniform bool branch)
  // 1: exec: tfetch2D r1, r0.xy, tf0
  // 2: cjmp !p0 -> 4 (predicated branch)
  // 3: exec: tfetch2D r2, r0.xy, tf1
  // 4: exec_end: r1 = r1 + r2; export oC0 = r1
  // 5: nop
  std::vector<RawCf> cfs = {
      MakeCfCondJmp(2u, false, false, 128u, false),
      MakeCfExec(3u, 1u, MakeSeq({true}), false),
      MakeCfCondJmp(4u, false, true, 0u, false),
      MakeCfExec(4u, 1u, MakeSeq({true}), false),
      MakeCfExec(5u, 2u, MakeSeq({false, false}), true),
  };
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  AluSpec add_tex;
  add_tex.vec_op = AluVectorOpcode::kAdd;
  add_tex.vec_dst = 1u;
  add_tex.vec_mask = 0xFu;
  add_tex.s1_temp = true;
  add_tex.s1_reg = 1u;
  add_tex.s2_temp = true;
  add_tex.s2_reg = 2u;
  std::vector<RawInstr> body = {
      MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
      MakeTfetch(FetchOpcode::kTextureFetch, 1u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 2u, dst_xyzw),
      MakeAlu(add_tex),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kPixel;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 3u << 8u;
  in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(!res.used_cf_state_machine);
  CHECK(Contains(res.hlsl, "tex_0.SampleBias("));
  CHECK(Contains(res.hlsl, "tex_1.SampleLevel("));
  CHECK(!Contains(res.hlsl, "while (pc != 0xFFFFFFFFu)"));
  RecordCompiled("structured_pred_branch_sample_level", XenosShaderStage::kPixel, res);
}

void TestIrreducibleBackwardJumpFallsBackCleanly() {
  // 4 CFs (2 pairs, body starts at addr 2):
  // 0: exec: r1 = r0 + c0
  // 1: cjmp p0 -> 0 (backward jump -> irreducible CFG fallback)
  // 2: exec_end: export oPos = r1
  // 3: nop
  std::vector<RawCf> cfs = {
      MakeCfExec(2u, 1u, MakeSeq({false}), false),
      MakeCfCondJmp(0u, false, true, 0u, true),
      MakeCfExec(3u, 1u, MakeSeq({false}), true),
  };
  AluSpec add_op;
  add_op.vec_op = AluVectorOpcode::kAdd;
  add_op.vec_dst = 1u;
  add_op.vec_mask = 0xFu;
  add_op.s1_temp = true;
  add_op.s1_reg = 0u;
  add_op.s2_temp = false;
  add_op.s2_reg = 0u;
  std::vector<RawInstr> body = {
      MakeAlu(add_op),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 2u;

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(res.used_cf_state_machine);
  CHECK(Contains(res.hlsl, "while (pc != 0xFFFFFFFFu"));
  RecordCompiled("irreducible_backward_jmp_o0", XenosShaderStage::kVertex, res, 0u, true);
}

void TestUncondCondCallEarlyReturnResetsVfetchState() {
  // 8 CFs (4 pairs, body starts at addr 4):
  // 0: exec: vfetch_full vf93 (host 0), stride 8 -> r1
  // 1: ccall uncond -> 4
  // 2: exec: vfetch_mini offset=3 (+12 bytes) -> r2
  // 3: exec_end: export oPos = r1
  // 4: cjmp !b0 -> 6
  // 5: ret (early return leaving vf_byte_addr at vf93)
  // 6: exec: vfetch_full vf95 (host 1), stride 6 -> r3
  // 7: ret
  std::vector<RawCf> cfs = {
      MakeCfExec(4u, 1u, MakeSeq({true}), false),
      MakeCfCondCall(4u, true),
      MakeCfExec(5u, 1u, MakeSeq({true}), false),
      MakeCfExec(6u, 1u, MakeSeq({false}), true),
      MakeCfCondJmp(6u, false, false, 0u, false),
      MakeCfReturn(),
      MakeCfExec(7u, 1u, MakeSeq({true}), false),
      MakeCfReturn(),
  };
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawInstr> body = {
      MakeVfetch(false, 93u, 0u, 0u, 1u, dst_xyzw, VertexFormat::k_32_32_32_FLOAT, false, false,
                 SignedRepeatingFractionMode::kZeroClampMinusOne, false, 8u, 0),
      MakeVfetch(true, 0u, 0u, 0u, 2u, dst_xyzw, VertexFormat::k_32_32_FLOAT, false, false,
                 SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 3),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
      MakeVfetch(false, 95u, 0u, 0u, 3u, dst_xyzw, VertexFormat::k_32_32_32_FLOAT, false, false,
                 SignedRepeatingFractionMode::kZeroClampMinusOne, false, 6u, 0),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kVertex;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 4u;

  const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
  CHECK(res.ok);
  CHECK(!res.used_cf_state_machine);
  CHECK(res.vfetch_buffers.size() == 2u);
  CHECK(res.vfetch_buffers[0].vf_slot == 93u && res.vfetch_buffers[0].host_register == 0u);
  CHECK(res.vfetch_buffers[1].vf_slot == 95u && res.vfetch_buffers[1].host_register == 1u);
  const size_t mini_pos = res.hlsl.find("int vf_off = vf_byte_addr + 12;");
  CHECK(mini_pos != std::string::npos);
  const size_t mini_end =
      mini_pos == std::string::npos ? std::string::npos : res.hlsl.find('}', mini_pos);
  CHECK(mini_end != std::string::npos);
  if (mini_pos != std::string::npos && mini_end != std::string::npos) {
    const std::string mini_block = res.hlsl.substr(mini_pos, mini_end - mini_pos);
    CHECK(!Contains(mini_block, "vf_info[1]"));
    CHECK(!Contains(mini_block, "vb_1.Load("));
  }
  RecordCompiled("uncond_call_early_ret_resets_vfetch", XenosShaderStage::kVertex, res);
}

void TestPredicatedEarlyExitTaintsSampleLevel() {
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  auto make_ps_input = [](const std::vector<uint32_t>& ucode, uint32_t num_regs) {
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kPixel;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = num_regs << 8u;
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});
    return in;
  };

  // A: Structured uniform cjmp wrapping predicated kCondExecPredEnd -> outer tfetch must use SampleLevel.
  {
    std::vector<RawCf> cfs = {
        MakeCfCondJmp(2u, false, false, 128u, false),
        MakeCfCondExecPred(2u, 1u, MakeSeq({false}), true, true),
        MakeCfExec(3u, 1u, MakeSeq({true}), false),
        MakeCfExec(4u, 1u, MakeSeq({false}), true),
    };
    std::vector<RawInstr> body = {
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 0u),
        MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(make_ps_input(ucode, 2u));
    CHECK(res.ok);
    CHECK(!res.used_cf_state_machine);
    CHECK(Contains(res.hlsl, "tex_0.SampleLevel("));
    CHECK(!Contains(res.hlsl, "tex_0.SampleBias("));
    RecordCompiled("pred_exec_end_in_uniform_if_sample_level", XenosShaderStage::kPixel, res);
  }

  // B: Predicated early kReturn inside subroutine taints post-return tfetch inside callee (SampleLevel)
  // without leaking past the callee's do { } while (false); into caller's uniform tfetch (SampleBias).
  {
    // 8 CFs (4 pairs, body starts at addr 4):
    // 0: ccall b0 -> 3
    // 1: exec: tfetch2D r2, r0.xy, tf2 (caller after reconvergence)
    // 2: exec_end: r1 = r1 + r2; export oC0 = r1
    // 3: cjmp !p0 -> 5 (if (p0) return;)
    // 4: ret
    // 5: exec: tfetch2D r1, r0.xy, tf1 (after divergent return inside callee)
    // 6: ret
    // 7: nop
    std::vector<RawCf> cfs = {
        MakeCfCondCall(3u, false, false, 128u, true),
        MakeCfExec(4u, 1u, MakeSeq({true}), false),
        MakeCfExec(5u, 2u, MakeSeq({false, false}), true),
        MakeCfCondJmp(5u, false, true, 0u, false),
        MakeCfReturn(),
        MakeCfExec(7u, 1u, MakeSeq({true}), false),
        MakeCfReturn(),
    };
    AluSpec add_tex;
    add_tex.vec_op = AluVectorOpcode::kAdd;
    add_tex.vec_dst = 1u;
    add_tex.vec_mask = 0xFu;
    add_tex.s1_temp = true;
    add_tex.s1_reg = 1u;
    add_tex.s2_temp = true;
    add_tex.s2_reg = 2u;
    std::vector<RawInstr> body = {
        MakeTfetch(FetchOpcode::kTextureFetch, 2u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 2u, dst_xyzw),
        MakeAlu(add_tex),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
        MakeTfetch(FetchOpcode::kTextureFetch, 1u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(make_ps_input(ucode, 3u));
    CHECK(res.ok);
    CHECK(!res.used_cf_state_machine);
    CHECK(Contains(res.hlsl, "tex_1.SampleLevel("));
    CHECK(!Contains(res.hlsl, "tex_1.SampleBias("));
    CHECK(Contains(res.hlsl, "tex_0.SampleBias("));
    CHECK(!Contains(res.hlsl, "tex_0.SampleLevel("));
    RecordCompiled("pred_early_ret_in_sub_sample_level", XenosShaderStage::kPixel, res);
  }

  // C: Uniform bool kCondExecEnd inside uniform cjmp does NOT diverge, keeping SampleBias.
  {
    std::vector<RawCf> cfs = {
        MakeCfCondJmp(2u, false, false, 128u, false),
        MakeCfCondExec(2u, 1u, MakeSeq({false}), 129u, true, true, false),
        MakeCfExec(3u, 1u, MakeSeq({true}), false),
        MakeCfExec(4u, 1u, MakeSeq({false}), true),
    };
    std::vector<RawInstr> body = {
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 0u),
        MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(make_ps_input(ucode, 2u));
    CHECK(res.ok);
    CHECK(!res.used_cf_state_machine);
    CHECK(Contains(res.hlsl, "tex_0.SampleBias("));
    CHECK(!Contains(res.hlsl, "tex_0.SampleLevel("));
    RecordCompiled("uniform_exec_end_keeps_sample_bias", XenosShaderStage::kPixel, res);
  }

  // D: Standalone straight-line kCondExecPredEnd taints subsequent tfetch2D to SampleLevel.
  {
    std::vector<RawCf> cfs = {
        MakeCfCondExecPred(2u, 1u, MakeSeq({false}), true, true),
        MakeCfExec(3u, 1u, MakeSeq({true}), false),
        MakeCfExec(4u, 1u, MakeSeq({false}), true),
    };
    std::vector<RawInstr> body = {
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 0u),
        MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(make_ps_input(ucode, 2u));
    CHECK(res.ok);
    CHECK(!res.used_cf_state_machine);
    CHECK(Contains(res.hlsl, "tex_0.SampleLevel("));
    CHECK(!Contains(res.hlsl, "tex_0.SampleBias("));
    RecordCompiled("straightline_pred_exec_end_sample_level", XenosShaderStage::kPixel, res);
  }
}

void TestScalarClampedPsPatchedMiniAndXenosF16() {
  // 1) Bug #3: Clamped scalar ALU writes saturate(sca_raw) to destination, unclamped sca_raw to ps.
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 4u, MakeSeq({false, false, false, false}), true),
    };
    AluSpec clamped_add;
    clamped_add.sca_op = AluScalarOpcode::kAdds;
    clamped_add.sca_dst = 1u;
    clamped_add.sca_mask = 0x1u;  // r1.x
    clamped_add.sca_clamp = true;
    clamped_add.s3_temp = true;
    clamped_add.s3_reg = 0u;
    clamped_add.s3_swiz = MakeScaSwiz(0u, 1u);

    AluSpec retain_ps;
    retain_ps.sca_op = AluScalarOpcode::kRetainPrev;
    retain_ps.sca_dst = 1u;
    retain_ps.sca_mask = 0x2u;  // r1.y = ps (unclamped!)

    AluSpec unclamped_add;
    unclamped_add.sca_op = AluScalarOpcode::kAdds;
    unclamped_add.sca_dst = 1u;
    unclamped_add.sca_mask = 0x4u;  // r1.z
    unclamped_add.sca_clamp = false;
    unclamped_add.s3_temp = true;
    unclamped_add.s3_reg = 0u;
    unclamped_add.s3_swiz = MakeScaSwiz(2u, 3u);

    std::vector<RawInstr> body = {
        MakeAlu(clamped_add),
        MakeAlu(retain_ps),
        MakeAlu(unclamped_add),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 2u;

    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
    CHECK(res.ok);
    CHECK(Contains(res.hlsl, "float sca_raw = (r_0.x + r_0.y);"));
    CHECK(Contains(res.hlsl, "float sca_res = saturate(sca_raw);"));
    CHECK(Contains(res.hlsl, "r_1.x = sca_res;"));
    CHECK(Contains(res.hlsl, "ps = sca_raw;"));
    // Unclamped scalar op still assigns ps = sca_res without sca_raw.
    CHECK(Contains(res.hlsl, "r_1.z = sca_res;"));
    CHECK(Contains(res.hlsl, "ps = sca_res;"));
    RecordCompiled("alu_clamped_scalar_ps_unclamped", XenosShaderStage::kVertex, res);
  }

  // 1b) Bug #3 edge cases:
  //   (a) IsScalarClamped() && smask == 0u && ScaOpUpdatesPs(sop): pure ps update stays unclamped.
  //   (b) IsScalarClamped() && !ScaOpUpdatesPs(sop): clamped kRetainPrev writes saturate(ps) without updating ps.
  //   (c) Clamped scalar export (oC0): exports saturate(sca_raw) to oC0.w and assigns unclamped sca_raw to ps.
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 3u, MakeSeq({false, false, false}), true),
    };
    AluSpec pure_ps_clamped;
    pure_ps_clamped.sca_op = AluScalarOpcode::kAdds;
    pure_ps_clamped.sca_dst = 1u;
    pure_ps_clamped.sca_mask = 0u;  // smask == 0: pure ps update!
    pure_ps_clamped.sca_clamp = true;
    pure_ps_clamped.s3_temp = true;
    pure_ps_clamped.s3_reg = 0u;
    pure_ps_clamped.s3_swiz = MakeScaSwiz(0u, 1u);

    AluSpec clamped_retain;
    clamped_retain.sca_op = AluScalarOpcode::kRetainPrev;
    clamped_retain.sca_dst = 1u;
    clamped_retain.sca_mask = 0x1u;  // r1.x = saturate(ps), must NOT overwrite ps!
    clamped_retain.sca_clamp = true;

    AluSpec clamped_export;
    clamped_export.is_export = true;
    clamped_export.vec_op = AluVectorOpcode::kMax;
    clamped_export.vec_dst = static_cast<uint32_t>(ExportRegister::kPSColor0);
    clamped_export.vec_mask = 0x7u;  // oC0.xyz
    clamped_export.s1_temp = true;
    clamped_export.s1_reg = 1u;
    clamped_export.s2_temp = true;
    clamped_export.s2_reg = 1u;
    clamped_export.sca_op = AluScalarOpcode::kAdds;
    clamped_export.sca_mask = 0x8u;  // oC0.w
    clamped_export.sca_clamp = true;
    clamped_export.s3_temp = true;
    clamped_export.s3_reg = 0u;
    clamped_export.s3_swiz = MakeScaSwiz(2u, 3u);

    std::vector<RawInstr> body = {
        MakeAlu(pure_ps_clamped),
        MakeAlu(clamped_retain),
        MakeAlu(clamped_export),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kPixel;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 2u << 8u;
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
    CHECK(res.ok);
    // (a) pure ps update: sca_raw -> ps, no r_1 write in that block.
    const size_t p_a = res.hlsl.find("float sca_raw = (r_0.x + r_0.y);");
    CHECK(p_a != std::string::npos);
    if (p_a != std::string::npos) {
      const size_t end_a = res.hlsl.find('}', p_a);
      CHECK(end_a != std::string::npos);
      if (end_a != std::string::npos) {
        const std::string blk_a = res.hlsl.substr(p_a, end_a - p_a);
        CHECK(Contains(blk_a, "ps = sca_raw;"));
        CHECK(!Contains(blk_a, "r_1."));
      }
    }
    // (b) clamped kRetainPrev: float sca_res = saturate(ps); r_1.x = sca_res; no ps = assignment.
    const size_t p_b = res.hlsl.find("float sca_res = saturate(ps);");
    CHECK(p_b != std::string::npos);
    if (p_b != std::string::npos) {
      const size_t end_b = res.hlsl.find('}', p_b);
      CHECK(end_b != std::string::npos);
      if (end_b != std::string::npos) {
        const std::string blk_b = res.hlsl.substr(p_b, end_b - p_b);
        CHECK(Contains(blk_b, "r_1.x = sca_res;"));
        CHECK(!Contains(blk_b, "ps ="));
      }
    }
    // (c) clamped scalar export to oC0.w: saturate(sca_raw) -> oC0.w, unclamped sca_raw -> ps.
    const size_t p_c = res.hlsl.find("float sca_raw = (r_0.z + r_0.w);");
    CHECK(p_c != std::string::npos);
    if (p_c != std::string::npos) {
      const size_t end_c = res.hlsl.find('}', p_c);
      CHECK(end_c != std::string::npos);
      if (end_c != std::string::npos) {
        const std::string blk_c = res.hlsl.substr(p_c, end_c - p_c);
        CHECK(Contains(blk_c, "float sca_res = saturate(sca_raw);"));
        CHECK(Contains(blk_c, "oC0.w = sca_res;"));
        CHECK(Contains(blk_c, "ps = sca_raw;"));
      }
    }
    RecordCompiled("alu_clamped_scalar_edge_cases", XenosShaderStage::kPixel, res);
  }

  // 2) Bug #6a: ResolveVertexFetch derives r.is_mini from patch.orig_dwords (not raw_op).
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 4u, MakeSeq({true, true, true, false}), true),
    };
    const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                               FetchDestinationSwizzle::kY,
                                               FetchDestinationSwizzle::kZ,
                                               FetchDestinationSwizzle::kW);
    // Body instr 1 is encoded as vfetch_full in raw ucode, but patch.orig_dwords carries vfetch_mini!
    const RawInstr orig_mini = MakeVfetch(
        true, 0u, 0u, 0u, 2u, dst_xyzw, VertexFormat::k_32_32_FLOAT, false, false,
        SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 0);
    std::vector<RawInstr> body = {
        // 0: vfetch_full vf95, src r0.x, stride 8 -> r1
        MakeVfetch(false, 95u, 0u, 0u, 1u, dst_xyzw, VertexFormat::k_32_32_32_FLOAT, false, false,
                   SignedRepeatingFractionMode::kZeroClampMinusOne, false, 8u, 0),
        // 1: raw ucode has is_mini=false on vf94, patched via orig_dwords carrying is_mini=true!
        MakeVfetch(false, 94u, 3u, 0u, 2u, dst_xyzw, VertexFormat::k_32_32_FLOAT, false, false,
                   SignedRepeatingFractionMode::kZeroClampMinusOne, false, 6u, 0),
        // 2: unpatched vfetch_mini -> must inherit vf_byte_addr from instr 0 (vf95), NOT clobbered by instr 1!
        MakeVfetch(true, 0u, 0u, 0u, 3u, dst_xyzw, VertexFormat::k_32_32_FLOAT, false, false,
                   SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 4),
        // 3: export oPos = r1
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);

    GuestVertexDeclKey decl;
    decl.element_count = 1u;
    // stream 2 -> vf93, offset 16 (4 dwords), k_32_32_FLOAT
    decl.elements[0] = GuestVertexElement{2u, 16u, 0x2C23A5u, 0u, 5u, 0u};
    decl.stream_strides_dwords[2] = 9u;

    XenosVfetchPatchSlot patch;
    patch.instr_index = 1u;
    patch.usage = 5u;
    patch.usage_index = 0u;
    patch.orig_dwords[0] = orig_mini.d0;
    patch.orig_dwords[1] = orig_mini.d1;
    patch.orig_dwords[2] = orig_mini.d2;

    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 4u;
    in.vfetch_patches = {patch};
    in.vertex_decl = &decl;

    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
    CHECK(res.ok);
    CHECK(res.vfetch_buffers.size() == 2u);
    CHECK(res.vfetch_buffers[0].vf_slot == 93u && res.vfetch_buffers[0].host_register == 0u);
    CHECK(res.vfetch_buffers[1].vf_slot == 95u && res.vfetch_buffers[1].host_register == 1u);
    // Instr 1 must treat orig_dwords as mini (compute vf_local_base using r[0].x, NOT overwrite vf_byte_addr).
    CHECK(Contains(res.hlsl, "int vf_local_base = (int)vf_info[0].x + vf_idx * 36;"));
    CHECK(!Contains(res.hlsl, "vf_byte_addr = (int)vf_info[0].x"));
    // Instr 2 (unpatched mini at offset +16) must read from vb_1 (vf95) using vf_byte_addr!
    const size_t mini2_pos = res.hlsl.find("int vf_off = vf_byte_addr + 16;");
    CHECK(mini2_pos != std::string::npos);
    if (mini2_pos != std::string::npos) {
      const size_t mini2_end = res.hlsl.find('}', mini2_pos);
      CHECK(mini2_end != std::string::npos);
      if (mini2_end != std::string::npos) {
        const std::string mini2_blk = res.hlsl.substr(mini2_pos, mini2_end - mini2_pos);
        CHECK(Contains(mini2_blk, "vb_1.Load("));
        CHECK(!Contains(mini2_blk, "vb_0.Load("));
      }
    }
    RecordCompiled("vfetch_patch_orig_is_mini", XenosShaderStage::kVertex, res);
  }

  // 3) Bug #6b: Xenos f16 non-Inf/NaN exponent-31 helper xe_f16_to_f32 for k_16_16_FLOAT & k_16_16_16_16_FLOAT.
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 3u, MakeSeq({true, true, false}), true),
    };
    const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                               FetchDestinationSwizzle::kY,
                                               FetchDestinationSwizzle::kZ,
                                               FetchDestinationSwizzle::kW);
    std::vector<RawInstr> body = {
        MakeVfetch(false, 95u, 0u, 0u, 1u, dst_xyzw, VertexFormat::k_16_16_FLOAT, false, false,
                   SignedRepeatingFractionMode::kZeroClampMinusOne, false, 4u, 0),
        MakeVfetch(true, 0u, 0u, 0u, 2u, dst_xyzw, VertexFormat::k_16_16_16_16_FLOAT, false, false,
                   SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 1),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 3u;

    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
    CHECK(res.ok);
    CHECK(Contains(res.hlsl, "float xe_f16_to_f32(uint h)"));
    CHECK(Contains(res.hlsl, "((31u + 112u) << 23u)"));
    CHECK(Contains(res.hlsl, "((u & 0x7C00u) == 0x7C00u) ? asfloat(hi) : f16tof32(u)"));
    CHECK(Contains(res.hlsl, "xe_f16_to_f32(w & 0xFFFFu)"));
    CHECK(Contains(res.hlsl, "xe_f16_to_f32(w1 >> 16u)"));
    RecordCompiled("vfetch_xenos_f16_non_inf_nan", XenosShaderStage::kVertex, res);
  }
}

void TestPsClampToBorderEmulation() {
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);

  // 1) PS sampling 1D (slot 0), 2D (slot 1), 3D (slot 2), and Cube (slot 3):
  //    1D/2D/3D wrap sample in xe_apply_border before xe_apply_tex_swiz; Cube skips border check.
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 5u, MakeSeq({true, true, true, true, false}), true),
    };
    std::vector<RawInstr> body = {
        MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k1D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
        MakeTfetch(FetchOpcode::kTextureFetch, 1u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 2u, dst_xyzw),
        MakeTfetch(FetchOpcode::kTextureFetch, 2u, FetchOpDimension::k3DOrStacked, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 3u, dst_xyzw),
        MakeTfetch(FetchOpcode::kTextureFetch, 3u, FetchOpDimension::kCube, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 4u, dst_xyzw),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 2u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kPixel;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 5u << 8u;
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
    CHECK(res.ok);
    CHECK(res.num_samplers == 4u);
    CHECK(Contains(res.hlsl, "float4 xe_apply_border(float4 v, float3 uvc, uint bflags)"));
    CHECK(Contains(res.hlsl, "[branch] if ((bflags & 7u) == 0u) return v;"));
    CHECK(Contains(res.hlsl, "xe_apply_tex_swiz(xe_apply_border(tex_0.SampleBias(smp_0, uv, tex_dims[0].w), float3(uv.x, 0.0, 0.0), tex_swiz[0].z), tex_swiz[0])"));
    CHECK(Contains(res.hlsl, "xe_apply_tex_swiz(xe_apply_border(tex_1.SampleBias(smp_1, uv, tex_dims[1].w), float3(uv.x, uv.y, 0.0), tex_swiz[1].z), tex_swiz[1])"));
    CHECK(Contains(res.hlsl, "xe_apply_tex_swiz(xe_apply_border(tex_2.SampleBias(smp_2, uv, tex_dims[2].w), uv, tex_swiz[2].z), tex_swiz[2])"));
    CHECK(Contains(res.hlsl, "xe_apply_tex_swiz(tex_3.SampleBias(smp_3, uv, tex_dims[3].w), tex_swiz[3])"));
    CHECK(!Contains(res.hlsl, "xe_apply_border(tex_3."));
    RecordCompiled("ps_clamp_to_border_1d_2d_3d_cube", XenosShaderStage::kPixel, res);
  }

  // 2) Cube-only PS shader never invokes xe_apply_border in main().
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 2u, MakeSeq({true, false}), true),
    };
    std::vector<RawInstr> body = {
        MakeTfetch(FetchOpcode::kTextureFetch, 7u, FetchOpDimension::kCube, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kPixel;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 2u << 8u;
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
    CHECK(res.ok);
    const size_t main_pos = res.hlsl.find("main(");
    CHECK(main_pos != std::string::npos);
    if (main_pos != std::string::npos) {
      const std::string main_body = res.hlsl.substr(main_pos);
      CHECK(!Contains(main_body, "xe_apply_border("));
      CHECK(Contains(main_body, "xe_apply_tex_swiz(tex_0.SampleBias(smp_0, uv, tex_dims[0].w), tex_swiz[0])"));
    }
    RecordCompiled("ps_cube_only_no_border", XenosShaderStage::kPixel, res);
  }
}

void TestAcyclicDagCfAndBranchlessTexSwiz() {
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  auto make_ps_in = [](const std::vector<uint32_t>& ucode, uint32_t num_regs) {
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kPixel;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = num_regs << 8u;
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});
    return in;
  };

  auto make_add_c = [](uint32_t dst_reg, uint32_t src_reg, uint32_t const_reg) {
    AluSpec op;
    op.vec_op = AluVectorOpcode::kAdd;
    op.vec_dst = dst_reg;
    op.vec_mask = 0xFu;
    op.s1_temp = true;
    op.s1_reg = src_reg;
    op.s2_temp = false;
    op.s2_reg = const_reg;
    return MakeAlu(op);
  };

  // 1a) Xbox 360 fxc outlined cold-branch DAG (two-way if/else with backward jmp to shared exece):
  //   0: cjmp !b0 -> 3 (cold)
  //   1: exec: tfetch2D r1, r0.xy, tf0 (hot)
  //   2: exec_end: export oC0 = r1 (shared join!)
  //   3: exec: tfetch2D r1, r0.xy, tf1 (cold)
  //   4: jmp 2 (backward jump to shared join)
  //   5: nop
  {
    std::vector<RawCf> cfs = {
        MakeCfCondJmp(3u, false, false, 128u, false),
        MakeCfExec(3u, 1u, MakeSeq({true}), false),
        MakeCfExec(4u, 1u, MakeSeq({false}), true),
        MakeCfExec(5u, 1u, MakeSeq({true}), false),
        MakeCfCondJmp(2u, true),
    };
    std::vector<RawInstr> body = {
        MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
        MakeTfetch(FetchOpcode::kTextureFetch, 1u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(make_ps_in(ucode, 2u));
    CHECK(res.ok);
    CHECK(!res.used_cf_state_machine);
    CHECK(!Contains(res.hlsl, "while (pc"));
    CHECK(Contains(res.hlsl, "[branch] if"));
    CHECK(Contains(res.hlsl, "} else {"));
    CHECK(Contains(res.hlsl, "tex_0.SampleBias("));
    CHECK(Contains(res.hlsl, "tex_1.SampleBias("));
    CHECK(!Contains(res.hlsl, "SampleLevel("));
    // Shared join epilogue must be emitted once, not duplicated.
    const size_t first_oc0 = res.hlsl.find("oC0.x =");
    CHECK(first_oc0 != std::string::npos);
    if (first_oc0 != std::string::npos) {
      CHECK(res.hlsl.find("oC0.x =", first_oc0 + 1u) == std::string::npos);
    }
    RecordCompiled("dag_outlined_cold_branch_uniform_sample_bias", XenosShaderStage::kPixel, res);

    // 5) Branchless xe_apply_tex_swiz family check on this same PS HLSL.
    const size_t pwl_pos = res.hlsl.find("float xe_pwl_gamma_to_linear(float g)");
    const size_t sgn_pos = res.hlsl.find("float xe_apply_sign(float v, uint sgn, bool signed_int)");
    const size_t sel_pos = res.hlsl.find("float xe_sel_comp(float4 v, uint sel)");
    const size_t swz_pos = res.hlsl.find("float4 xe_apply_tex_swiz(float4 v, uint4 swiz_pack)");
    CHECK(pwl_pos != std::string::npos && sgn_pos != std::string::npos &&
          sel_pos != std::string::npos && swz_pos != std::string::npos);
    if (pwl_pos < sgn_pos && sgn_pos < sel_pos && sel_pos < swz_pos) {
      const std::string pwl_fn = res.hlsl.substr(pwl_pos, sgn_pos - pwl_pos);
      const std::string sgn_fn = res.hlsl.substr(sgn_pos, sel_pos - sgn_pos);
      const std::string sel_fn = res.hlsl.substr(sel_pos, swz_pos - sel_pos);
      const size_t swz_end = res.hlsl.find("struct PSIn", swz_pos);
      const std::string swz_fn =
          res.hlsl.substr(swz_pos, swz_end == std::string::npos ? std::string::npos : (swz_end - swz_pos));
      CHECK(!Contains(pwl_fn, "if ("));
      CHECK(Contains(pwl_fn, "bool b1 = s >= (64.0 / 255.0);"));
      CHECK(!Contains(sgn_fn, "if ("));
      CHECK(Contains(sgn_fn, "(sgn == 1u && signed_int) ? s1 : r"));
      CHECK(!Contains(sel_fn, "else if (sel =="));
      CHECK(!Contains(sel_fn, "if (sel =="));
      CHECK(Contains(sel_fn, "(sel == 5u) ? 1.0 : 0.0"));
      CHECK(Contains(swz_fn, "[branch] if ((packed & 0x100000u) != 0u)"));
      CHECK(Contains(swz_fn, "[branch] if ((packed & 0xFF000u) != 0u)"));
      CHECK(Contains(swz_fn, "[branch] if (swiz_pack.y != 0u)"));
    }
  }

  // 1b) Outlined one-way cold branch (ft == merge): cjmp b0 -> cold; join; exece; cold: exec; jmp join.
  {
    std::vector<RawCf> cfs = {
        MakeCfCondJmp(3u, false, false, 128u, true),
        MakeCfExec(3u, 1u, MakeSeq({true}), false),
        MakeCfExec(4u, 1u, MakeSeq({false}), true),
        MakeCfExec(5u, 1u, MakeSeq({true}), false),
        MakeCfCondJmp(1u, true),
    };
    std::vector<RawInstr> body = {
        MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
        MakeTfetch(FetchOpcode::kTextureFetch, 1u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 0u, dst_xyzw),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(make_ps_in(ucode, 2u));
    CHECK(res.ok);
    CHECK(!res.used_cf_state_machine);
    CHECK(!Contains(res.hlsl, "while (pc"));
    CHECK(Contains(res.hlsl, "tex_0.SampleBias("));
    CHECK(Contains(res.hlsl, "tex_1.SampleBias("));
    CHECK(!Contains(res.hlsl, "SampleLevel("));
    const size_t t1_pos = res.hlsl.find("tex_1.SampleBias(");
    const size_t t0_pos = res.hlsl.find("tex_0.SampleBias(");
    CHECK(t1_pos != std::string::npos && t0_pos != std::string::npos && t1_pos < t0_pos);
    RecordCompiled("dag_outlined_ft_eq_merge", XenosShaderStage::kPixel, res);
  }

  // 2) Nested outlined if / else if / else chain with chained unconditional backward jumps
  //    (mirroring 4006F350_ps):
  //   0: cjmp !b0 -> 5
  //   1: cjmp !b1 -> 10
  //   2: exec: r1 = r0 + c0
  //   3: exec: r1 = r1 + c3  (inner join for b1)
  //   4: exec_end: export oC0 = r1  (outer join for b0)
  //   5: cjmp !b2 -> 8
  //   6: exec: r1 = r0 + c1
  //   7: jmp 4
  //   8: exec: r1 = r0 + c2
  //   9: jmp 4
  //  10: exec: r1 = r0 + c4
  //  11: jmp 3
  {
    std::vector<RawCf> cfs = {
        MakeCfCondJmp(5u, false, false, 128u, false),
        MakeCfCondJmp(10u, false, false, 129u, false),
        MakeCfExec(6u, 1u, MakeSeq({false}), false),
        MakeCfExec(7u, 1u, MakeSeq({false}), false),
        MakeCfExec(8u, 1u, MakeSeq({false}), true),
        MakeCfCondJmp(8u, false, false, 130u, false),
        MakeCfExec(9u, 1u, MakeSeq({false}), false),
        MakeCfCondJmp(4u, true),
        MakeCfExec(10u, 1u, MakeSeq({false}), false),
        MakeCfCondJmp(4u, true),
        MakeCfExec(11u, 1u, MakeSeq({false}), false),
        MakeCfCondJmp(3u, true),
    };
    std::vector<RawInstr> body = {
        make_add_c(1u, 0u, 0u),
        make_add_c(1u, 1u, 3u),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
        make_add_c(1u, 0u, 1u),
        make_add_c(1u, 0u, 2u),
        make_add_c(1u, 0u, 4u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(make_ps_in(ucode, 2u));
    CHECK(res.ok);
    CHECK(!res.used_cf_state_machine);
    CHECK(!Contains(res.hlsl, "while (pc"));
    CHECK(Contains(res.hlsl, "c[0]"));
    CHECK(Contains(res.hlsl, "c[1]"));
    CHECK(Contains(res.hlsl, "c[2]"));
    CHECK(Contains(res.hlsl, "c[3]"));
    CHECK(Contains(res.hlsl, "c[4]"));
    RecordCompiled("dag_nested_outlined_if_elseif_else", XenosShaderStage::kPixel, res);
  }

  // 3) Predicated (p0) DAG branch with tfetch2D inside the cold outlined block -> SampleLevel inside
  //    predicated arms (preventing FXC X3570), SampleBias after reconvergence at the join!
  //   0: cjmp !p0 -> 3 (predicated)
  //   1: exec: tfetch2D r1, r0.xy, tf0 (hot predicated arm -> SampleLevel)
  //   2: exec_end: tfetch2D r2, r0.xy, tf2 (join -> SampleBias); r1 = r1 + r2; export oC0 = r1
  //   3: exec: tfetch2D r1, r0.xy, tf1 (cold outlined predicated arm -> SampleLevel)
  //   4: jmp 2
  //   5: nop
  {
    std::vector<RawCf> cfs = {
        MakeCfCondJmp(3u, false, true, 0u, false),
        MakeCfExec(3u, 1u, MakeSeq({true}), false),
        MakeCfExec(4u, 3u, MakeSeq({true, false, false}), true),
        MakeCfExec(7u, 1u, MakeSeq({true}), false),
        MakeCfCondJmp(2u, true),
    };
    AluSpec add_r1_r2;
    add_r1_r2.vec_op = AluVectorOpcode::kAdd;
    add_r1_r2.vec_dst = 1u;
    add_r1_r2.vec_mask = 0xFu;
    add_r1_r2.s1_temp = true;
    add_r1_r2.s1_reg = 1u;
    add_r1_r2.s2_temp = true;
    add_r1_r2.s2_reg = 2u;
    std::vector<RawInstr> body = {
        MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
        MakeTfetch(FetchOpcode::kTextureFetch, 2u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 2u, dst_xyzw),
        MakeAlu(add_r1_r2),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
        MakeTfetch(FetchOpcode::kTextureFetch, 1u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(make_ps_in(ucode, 3u));
    CHECK(res.ok);
    CHECK(!res.used_cf_state_machine);
    CHECK(!Contains(res.hlsl, "while (pc"));
    // Sampler registration order in PreScan linear CF order: slot 0 -> tex_0, slot 2 -> tex_1, slot 1 -> tex_2.
    CHECK(Contains(res.hlsl, "tex_0.SampleLevel("));
    CHECK(!Contains(res.hlsl, "tex_0.SampleBias("));
    CHECK(Contains(res.hlsl, "tex_1.SampleBias("));
    CHECK(!Contains(res.hlsl, "tex_1.SampleLevel("));
    CHECK(Contains(res.hlsl, "tex_2.SampleLevel("));
    CHECK(!Contains(res.hlsl, "tex_2.SampleBias("));
    RecordCompiled("dag_predicated_cold_branch_sample_level", XenosShaderStage::kPixel, res);
  }

  // 4) True non-loop cycle (cjmp jumping back to an ancestor) safely falls back to while(pc).
  //   0: cjmp !b0 -> 2
  //   1: jmp 0 (back-edge to gray ancestor 0 -> true cycle!)
  //   2: exec_end: export oC0 = r0
  //   3: nop
  {
    std::vector<RawCf> cfs = {
        MakeCfCondJmp(2u, false, false, 128u, false),
        MakeCfCondJmp(0u, true),
        MakeCfExec(2u, 1u, MakeSeq({false}), true),
    };
    std::vector<RawInstr> body = {
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 0u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(make_ps_in(ucode, 1u));
    CHECK(res.ok);
    CHECK(res.used_cf_state_machine);
    CHECK(Contains(res.hlsl, "while (pc != 0xFFFFFFFFu"));
    RecordCompiled("dag_true_cycle_falls_back_o0", XenosShaderStage::kPixel, res, 0u, true);
  }
}

void TestComputeShaderConstVec4Count() {
  CHECK(ComputeShaderConstVec4Count(nullptr, 0u) == 256u);
  const uint32_t short_buf[2] = {0u, 0u};
  CHECK(ComputeShaderConstVec4Count(short_buf, 2u) == 256u);

  auto run_vs = [](const std::vector<RawInstr>& body) -> TranslatedHlslResult {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, static_cast<uint32_t>(body.size()), MakeSeq({false, false, false, false}),
                   true),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 3u;
    const XenosConstSlotMap slot_map =
        ComputeShaderConstSlotMap(ucode.data(), static_cast<uint32_t>(ucode.size()));
    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
    CHECK(res.ok);
    CHECK(res.const_vec4_count == slot_map.packed_vec4_count);
    return res;
  };

  auto run_ps = [](const std::vector<RawInstr>& body) -> TranslatedHlslResult {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, static_cast<uint32_t>(body.size()), MakeSeq({false, false, false, false}),
                   true),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kPixel;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 3u << 8u;
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});
    const XenosConstSlotMap slot_map =
        ComputeShaderConstSlotMap(ucode.data(), static_cast<uint32_t>(ucode.size()));
    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
    CHECK(res.ok);
    CHECK(res.const_vec4_count == slot_map.packed_vec4_count);
    return res;
  };

  // 1) Zero constant reads -> minimum 16 vec4s.
  {
    const TranslatedHlslResult res = run_vs({
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    CHECK(res.const_vec4_count == 16u);
    CHECK(Contains(res.hlsl, "float4 c[16];"));
    CHECK(!Contains(res.hlsl, "float4 c[256];"));
    RecordCompiled("const_range_zero_reads_16", XenosShaderStage::kVertex, res);
  }

  // 2) Direct constant reads c0..c5 -> 16 vec4s (both VS and PS).
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kAdd;
    s.vec_dst = 0u;
    s.vec_mask = 0xFu;
    s.s1_temp = false;
    s.s1_reg = 0u;
    s.s2_temp = false;
    s.s2_reg = 5u;
    const TranslatedHlslResult vs_res = run_vs({
        MakeAlu(s),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    CHECK(vs_res.const_vec4_count == 16u);
    CHECK(Contains(vs_res.hlsl, "float4 c[16];"));
    RecordCompiled("const_range_vs_c0_c5_16", XenosShaderStage::kVertex, vs_res);

    const TranslatedHlslResult ps_res = run_ps({
        MakeAlu(s),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 0u),
    });
    CHECK(ps_res.const_vec4_count == 16u);
    CHECK(Contains(ps_res.hlsl, "float4 c[16];"));
    RecordCompiled("const_range_ps_c0_c5_16", XenosShaderStage::kPixel, ps_res);
  }

  // 3) Direct constant reads c0 and c17: contiguous high-water count is 32,
  //    while sparse compaction trims HLSL cbuffer to 16.
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kAdd;
    s.vec_dst = 0u;
    s.vec_mask = 0xFu;
    s.s1_temp = false;
    s.s1_reg = 0u;
    s.s2_temp = false;
    s.s2_reg = 17u;
    const std::vector<RawCf> vs_cfs = {MakeCfExec(1u, 2u, MakeSeq({false, false}), true)};
    const std::vector<uint32_t> ucode = BuildShader(vs_cfs, {
        MakeAlu(s),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    CHECK(ComputeShaderConstVec4Count(ucode.data(),
                                      static_cast<uint32_t>(ucode.size())) == 32u);
    const TranslatedHlslResult res = run_vs({
        MakeAlu(s),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    CHECK(res.const_vec4_count == 16u);
    CHECK(Contains(res.hlsl, "float4 c[16];"));
    CHECK(res.const_ranges == (std::vector<XenosConstSlotRange>{{0u, 1u}, {17u, 1u}}));
    RecordCompiled("const_range_c0_c17_16_sparse", XenosShaderStage::kVertex, res);
  }

  // 4) Direct constant read c200 (vector operand and scalar const-reg mulsc0 with temp_reg=2):
  //    contiguous high-water count is 208, while sparse compaction trims HLSL cbuffer to 16.
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kMul;
    s.vec_dst = 0u;
    s.vec_mask = 0xFu;
    s.s1_temp = true;
    s.s1_reg = 0u;
    s.s2_temp = false;
    s.s2_reg = 200u;
    const std::vector<RawCf> vs_cfs = {MakeCfExec(1u, 2u, MakeSeq({false, false}), true)};
    const std::vector<uint32_t> vec_ucode = BuildShader(vs_cfs, {
        MakeAlu(s),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    CHECK(ComputeShaderConstVec4Count(vec_ucode.data(),
                                      static_cast<uint32_t>(vec_ucode.size())) == 208u);
    const TranslatedHlslResult vec_res = run_vs({
        MakeAlu(s),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    CHECK(vec_res.const_vec4_count == 16u);
    CHECK(Contains(vec_res.hlsl, "float4 c[16];"));
    CHECK(Contains(vec_res.hlsl, "c[0]"));
    CHECK(!Contains(vec_res.hlsl, "c[200]"));
    CHECK(vec_res.const_ranges == (std::vector<XenosConstSlotRange>{{200u, 1u}}));
    RecordCompiled("const_range_vec_c200_16_sparse", XenosShaderStage::kVertex, vec_res);

    const std::vector<uint32_t> sca_ucode = BuildShader(vs_cfs, {
        MakeAluConstRegScalar(AluScalarOpcode::kMulsc0, 0u, 0x1u, 200u, 2u, 0u, 0u),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 0u),
    });
    CHECK(ComputeShaderConstVec4Count(sca_ucode.data(),
                                      static_cast<uint32_t>(sca_ucode.size())) == 208u);
    const TranslatedHlslResult sca_res = run_ps({
        MakeAluConstRegScalar(AluScalarOpcode::kMulsc0, 0u, 0x1u, 200u, 2u, 0u, 0u),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 0u),
    });
    CHECK(sca_res.const_vec4_count == 16u);
    CHECK(Contains(sca_res.hlsl, "float4 c[16];"));
    CHECK(Contains(sca_res.hlsl, "c[0]"));
    CHECK(!Contains(sca_res.hlsl, "c[200]"));
    CHECK(sca_res.const_ranges == (std::vector<XenosConstSlotRange>{{200u, 1u}}));
    RecordCompiled("const_range_mulsc0_c200_16_sparse", XenosShaderStage::kPixel, sca_res);
  }

  // 5) Relative constant addressing via IsConst0Addressed -> 256 vec4s.
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kMul;
    s.vec_dst = 0u;
    s.vec_mask = 0xFu;
    s.s1_temp = true;
    s.s1_reg = 0u;
    s.s2_temp = false;
    s.s2_reg = 2u;
    s.const0_rel = true;
    s.const_addr_a0 = true;
    const TranslatedHlslResult res = run_vs({
        MakeAlu(s),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    CHECK(res.const_vec4_count == 256u);
    CHECK(Contains(res.hlsl, "float4 c[256];"));
    RecordCompiled("const_range_rel_const0_256", XenosShaderStage::kVertex, res);
  }

  // 6) Relative constant addressing via IsConst1Addressed -> 256 vec4s.
  {
    AluSpec s;
    s.vec_op = AluVectorOpcode::kAdd;
    s.vec_dst = 0u;
    s.vec_mask = 0xFu;
    s.s1_temp = false;
    s.s1_reg = 0u;
    s.s2_temp = false;
    s.s2_reg = 4u;
    s.const1_rel = true;
    s.const_addr_a0 = false;
    const TranslatedHlslResult res = run_vs({
        MakeAlu(s),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    CHECK(res.const_vec4_count == 256u);
    CHECK(Contains(res.hlsl, "float4 c[256];"));
    RecordCompiled("const_range_rel_const1_256", XenosShaderStage::kVertex, res);
  }
}

void TestFastCodegenScalarGprsBranchlessBswapAndVecMul() {
  // 1) Non-relative VS with vfetch + dp4/dp3/dp2add/mul: scalar GPRs (no float4 r[...]),
  //    branchless xe_bswap32 (zero if-branches), and vectorized xe_mul4/xe_mul3/xe_mul2.
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 5u, MakeSeq({true, false, false, false, false}), true),
    };
    AluSpec dp4;
    dp4.vec_op = AluVectorOpcode::kDp4;
    dp4.vec_dst = 2u;
    dp4.vec_mask = 0xFu;
    dp4.s1_temp = true;
    dp4.s1_reg = 1u;
    dp4.s2_temp = false;
    dp4.s2_reg = 0u;

    AluSpec dp3;
    dp3.vec_op = AluVectorOpcode::kDp3;
    dp3.vec_dst = 3u;
    dp3.vec_mask = 0xFu;
    dp3.s1_temp = true;
    dp3.s1_reg = 1u;
    dp3.s2_temp = false;
    dp3.s2_reg = 1u;

    AluSpec dp2a;
    dp2a.vec_op = AluVectorOpcode::kDp2Add;
    dp2a.vec_dst = 4u;
    dp2a.vec_mask = 0xFu;
    dp2a.s1_temp = true;
    dp2a.s1_reg = 2u;
    dp2a.s2_temp = true;
    dp2a.s2_reg = 3u;
    dp2a.s3_temp = false;
    dp2a.s3_reg = 2u;

    std::vector<RawInstr> body = {
        MakeVfetch(false, 95u, 0u, 0u, 1u,
                   MakeFetchDstSwiz(FetchDestinationSwizzle::kX, FetchDestinationSwizzle::kY,
                                    FetchDestinationSwizzle::kZ, FetchDestinationSwizzle::kW),
                   VertexFormat::k_32_32_32_32_FLOAT, false, false,
                   SignedRepeatingFractionMode::kZeroClampMinusOne, false, 4u, 0),
        MakeAlu(dp4),
        MakeAlu(dp3),
        MakeAlu(dp2a),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 4u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 5u;

    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
    CHECK(res.ok);
    // Scalar GPRs emitted; no array declaration that would trigger FXC x0[] spilling.
    CHECK(Contains(res.hlsl, "float4 r_0 = float4(0.0, 0.0, 0.0, 0.0);"));
    CHECK(!Contains(res.hlsl, "float4 r["));
    // Branchless xe_bswap32 (no if-statements inside xe_bswap32).
    const size_t bs_pos = res.hlsl.find("uint xe_bswap32(");
    CHECK(bs_pos != std::string::npos);
    if (bs_pos != std::string::npos) {
      const size_t bs_end = res.hlsl.find('}', bs_pos);
      CHECK(bs_end != std::string::npos);
      if (bs_end != std::string::npos) {
        const std::string bs_body = res.hlsl.substr(bs_pos, bs_end - bs_pos);
        CHECK(!Contains(bs_body, "if ("));
        CHECK(Contains(bs_body, "mode == 1u || mode == 2u"));
        CHECK(Contains(bs_body, "mode >= 2u"));
      }
    }
    // Vectorized xe_mul4/3/2 and dot()-based dp4/dp3/dp2add.
    CHECK(Contains(res.hlsl, "((a == 0.0) || (b == 0.0)) ? 0.0 : (a * b)"));
    CHECK(Contains(res.hlsl, "dot(xe_mul4("));
    CHECK(Contains(res.hlsl, "dot(xe_mul3("));
    CHECK(Contains(res.hlsl, "dot(xe_mul2("));
    RecordCompiled("fast_codegen_scalar_gprs_branchless_bswap_vecmul", XenosShaderStage::kVertex,
                   res);
  }

  // 2) Relative temp register indexing (s1_rel) must still emit array `float4 r[N];`.
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 2u, MakeSeq({false, false}), true),
    };
    AluSpec rel_alu;
    rel_alu.vec_op = AluVectorOpcode::kAdd;
    rel_alu.vec_dst = 1u;
    rel_alu.vec_dst_rel = true;
    rel_alu.vec_mask = 0xFu;
    rel_alu.s1_temp = true;
    rel_alu.s1_reg = 0u | 0x40u;  // bit 6 = relative temp (r[0 + aL])
    rel_alu.s2_temp = false;
    rel_alu.s2_reg = 0u;

    std::vector<RawInstr> body = {
        MakeAlu(rel_alu),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 4u;

    const TranslatedHlslResult res = TranslateXenosUcodeToHlsl(in);
    CHECK(res.ok);
    CHECK(Contains(res.hlsl, "float4 r["));
    CHECK(Contains(res.hlsl, "r[clamp(0 + aL,"));
    RecordCompiled("fast_codegen_rel_temp_keeps_array", XenosShaderStage::kVertex, res);
  }
}

void TestSparseConstSlotCompactionAndRelativeBypass() {
  CHECK(kTranslatorVersion == 11u);

  auto run_vs_ucode = [](const std::vector<uint32_t>& ucode) {
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 4u;
    return TranslateXenosUcodeToHlsl(in);
  };

  // Invalid inputs fail closed to uncompacted identity 0..255.
  {
    const XenosConstSlotMap null_map = ComputeShaderConstSlotMap(nullptr, 0u);
    CHECK(!null_map.compacted);
    CHECK(null_map.ranges.empty());
    CHECK(null_map.packed_vec4_count == 256u);
    CHECK(null_map.guest_to_packed[0] == 0u);
    CHECK(null_map.guest_to_packed[200] == 200u);
  }

  // 1) Sparse ucode reading only c[0..3] and c[200].
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 6u, MakeSeq({false, false, false, false, false, false}), true),
    };
    std::vector<RawInstr> body;
    for (uint32_t row = 0u; row < 4u; ++row) {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kDp4;
      s.vec_dst = 1u;
      s.vec_mask = 1u << row;
      s.s1_temp = true;
      s.s1_reg = 0u;
      s.s2_temp = false;
      s.s2_reg = row;
      body.push_back(MakeAlu(s));
    }
    AluSpec add200;
    add200.vec_op = AluVectorOpcode::kAdd;
    add200.vec_dst = 1u;
    add200.vec_mask = 0xFu;
    add200.s1_temp = true;
    add200.s1_reg = 1u;
    add200.s2_temp = false;
    add200.s2_reg = 200u;
    body.push_back(MakeAlu(add200));
    body.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u));

    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    const XenosConstSlotMap map =
        ComputeShaderConstSlotMap(ucode.data(), static_cast<uint32_t>(ucode.size()));
    const std::vector<XenosConstSlotRange> expected_ranges = {{0u, 4u}, {200u, 1u}};
    CHECK(map.compacted);
    CHECK(map.ranges == expected_ranges);
    CHECK(map.packed_vec4_count == 16u);
    CHECK(map.guest_to_packed[0] == 0u);
    CHECK(map.guest_to_packed[3] == 3u);
    CHECK(map.guest_to_packed[200] == 4u);

    const TranslatedHlslResult res = run_vs_ucode(ucode);
    CHECK(res.ok);
    CHECK(res.const_vec4_count == 16u);
    CHECK(res.const_ranges == expected_ranges);
    CHECK(Contains(res.hlsl, "float4 c[16];"));
    CHECK(Contains(res.hlsl, "c[4]"));
    CHECK(!Contains(res.hlsl, "c[200]"));
    RecordCompiled("sparse_const_c0_3_and_c200", XenosShaderStage::kVertex, res);
  }

  // 2) Contiguous shader fitting in c[0..15] keeps identity and empty const_ranges.
  {
    std::vector<RawCf> cfs = {MakeCfExec(1u, 2u, MakeSeq({false, false}), true)};
    AluSpec s;
    s.vec_op = AluVectorOpcode::kAdd;
    s.vec_dst = 0u;
    s.vec_mask = 0xFu;
    s.s1_temp = false;
    s.s1_reg = 0u;
    s.s2_temp = false;
    s.s2_reg = 3u;
    const std::vector<uint32_t> ucode = BuildShader(cfs, {
        MakeAlu(s),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    const TranslatedHlslResult res = run_vs_ucode(ucode);
    CHECK(res.ok);
    CHECK(res.const_vec4_count == 16u);
    CHECK(res.const_ranges.empty());
    CHECK(Contains(res.hlsl, "float4 c[16];"));
    CHECK(Contains(res.hlsl, "c[3]"));
  }

  // 3) Zero-const shader emits float4 c[16] (never c[0]) with empty const_ranges.
  {
    std::vector<RawCf> cfs = {MakeCfExec(1u, 1u, MakeSeq({false}), true)};
    const std::vector<uint32_t> ucode = BuildShader(cfs, {
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    const TranslatedHlslResult res = run_vs_ucode(ucode);
    CHECK(res.ok);
    CHECK(res.const_vec4_count == 16u);
    CHECK(res.const_ranges.empty());
    CHECK(Contains(res.hlsl, "float4 c[16];"));
    CHECK(!Contains(res.hlsl, "float4 c[0];"));
  }

  // 4) 17 scattered constant registers align packed_vec4_count to 32.
  {
    // 3 CF entries pad to 4 (2 triples), so body starts at instruction index 2.
    std::vector<RawCf> cfs = {
        MakeCfExec(2u, 6u, 0u, false),
        MakeCfExec(8u, 6u, 0u, false),
        MakeCfExec(14u, 6u, 0u, true),
    };
    std::vector<RawInstr> body;
    for (uint32_t i = 0u; i < 17u; ++i) {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kAdd;
      s.vec_dst = 0u;
      s.vec_mask = 0xFu;
      s.s1_temp = true;
      s.s1_reg = 0u;
      s.s2_temp = false;
      s.s2_reg = i * 10u;
      body.push_back(MakeAlu(s));
    }
    body.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u));
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    const XenosConstSlotMap map =
        ComputeShaderConstSlotMap(ucode.data(), static_cast<uint32_t>(ucode.size()));
    CHECK(map.compacted);
    CHECK(map.ranges.size() == 17u);
    CHECK(map.packed_vec4_count == 32u);
    CHECK(map.guest_to_packed[160] == 16u);

    const TranslatedHlslResult res = run_vs_ucode(ucode);
    CHECK(res.ok);
    CHECK(res.const_vec4_count == 32u);
    CHECK(res.const_ranges.size() == 17u);
    CHECK(Contains(res.hlsl, "float4 c[32];"));
    CHECK(Contains(res.hlsl, "c[16]"));
    CHECK(!Contains(res.hlsl, "c[160]"));
    RecordCompiled("sparse_const_17_scattered_32", XenosShaderStage::kVertex, res);
  }

  // 5) RF-1: Relative constant addressing (a0 via const0_rel and aL via const1_rel) must bypass
  //    compaction completely and preserve identity c[...] indices.
  {
    std::vector<RawCf> cfs = {MakeCfExec(1u, 2u, MakeSeq({false, false}), true)};
    AluSpec rel_a0;
    rel_a0.vec_op = AluVectorOpcode::kMul;
    rel_a0.vec_dst = 0u;
    rel_a0.vec_mask = 0xFu;
    rel_a0.s1_temp = true;
    rel_a0.s1_reg = 0u;
    rel_a0.s2_temp = false;
    rel_a0.s2_reg = 2u;
    rel_a0.const0_rel = true;
    rel_a0.const_addr_a0 = true;
    const std::vector<uint32_t> ucode_a0 = BuildShader(cfs, {
        MakeAlu(rel_a0),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    const XenosConstSlotMap map_a0 =
        ComputeShaderConstSlotMap(ucode_a0.data(), static_cast<uint32_t>(ucode_a0.size()));
    CHECK(!map_a0.compacted);
    CHECK(map_a0.ranges.empty());
    CHECK(map_a0.packed_vec4_count == 256u);
    const TranslatedHlslResult res_a0 = run_vs_ucode(ucode_a0);
    CHECK(res_a0.ok);
    CHECK(res_a0.const_vec4_count == 256u);
    CHECK(res_a0.const_ranges.empty());
    CHECK(Contains(res_a0.hlsl, "float4 c[256];"));
    CHECK(Contains(res_a0.hlsl, "c[clamp(2 + a0, 0, 255)]"));

    AluSpec rel_al;
    rel_al.vec_op = AluVectorOpcode::kAdd;
    rel_al.vec_dst = 0u;
    rel_al.vec_mask = 0xFu;
    rel_al.s1_temp = false;
    rel_al.s1_reg = 10u;
    rel_al.s2_temp = false;
    rel_al.s2_reg = 4u;
    rel_al.const1_rel = true;
    rel_al.const_addr_a0 = false;
    const std::vector<uint32_t> ucode_al = BuildShader(cfs, {
        MakeAlu(rel_al),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    });
    const XenosConstSlotMap map_al =
        ComputeShaderConstSlotMap(ucode_al.data(), static_cast<uint32_t>(ucode_al.size()));
    CHECK(!map_al.compacted);
    CHECK(map_al.ranges.empty());
    CHECK(map_al.packed_vec4_count == 256u);
    const TranslatedHlslResult res_al = run_vs_ucode(ucode_al);
    CHECK(res_al.ok);
    CHECK(res_al.const_vec4_count == 256u);
    CHECK(res_al.const_ranges.empty());
    CHECK(Contains(res_al.hlsl, "float4 c[256];"));
    CHECK(Contains(res_al.hlsl, "c[10]"));
    CHECK(Contains(res_al.hlsl, "c[clamp(4 + aL, 0, 255)]"));
  }

  // 6) PackUniformConstantsFromRanges exact copy, padding zero-fill, and truncation bounds.
  {
    std::vector<float> guest(256u * 4u, -7.0f);
    for (uint32_t i = 0u; i < 16u; ++i) {
      guest[i] = static_cast<float>(i + 1u);
    }
    guest[200u * 4u + 0u] = 101.5f;
    guest[200u * 4u + 1u] = 102.5f;
    guest[200u * 4u + 2u] = 103.5f;
    guest[200u * 4u + 3u] = 104.5f;
    const std::vector<XenosConstSlotRange> ranges = {{0u, 4u}, {200u, 1u}};

    float packed[64]{};
    for (float& f : packed) f = -999.0f;
    PackUniformConstantsFromRanges(guest.data(), static_cast<uint32_t>(guest.size()), ranges,
                                   packed, 64u);
    for (uint32_t i = 0u; i < 16u; ++i) {
      CHECK(packed[i] == static_cast<float>(i + 1u));
    }
    CHECK(packed[16] == 101.5f);
    CHECK(packed[17] == 102.5f);
    CHECK(packed[18] == 103.5f);
    CHECK(packed[19] == 104.5f);
    for (uint32_t i = 20u; i < 64u; ++i) {
      CHECK(packed[i] == 0.0f);
    }

    // Truncated guest buffer mid-range (ends after c[200].xy).
    for (float& f : packed) f = -999.0f;
    PackUniformConstantsFromRanges(guest.data(), 200u * 4u + 2u, ranges, packed, 64u);
    for (uint32_t i = 0u; i < 16u; ++i) {
      CHECK(packed[i] == static_cast<float>(i + 1u));
    }
    CHECK(packed[16] == 101.5f);
    CHECK(packed[17] == 102.5f);
    for (uint32_t i = 18u; i < 64u; ++i) {
      CHECK(packed[i] == 0.0f);
    }

    // Guest buffer ends before second range.
    for (float& f : packed) f = -999.0f;
    PackUniformConstantsFromRanges(guest.data(), 16u, ranges, packed, 64u);
    for (uint32_t i = 0u; i < 16u; ++i) {
      CHECK(packed[i] == static_cast<float>(i + 1u));
    }
    for (uint32_t i = 16u; i < 64u; ++i) {
      CHECK(packed[i] == 0.0f);
    }

    // Null guest buffer zero-fills completely.
    for (float& f : packed) f = -999.0f;
    PackUniformConstantsFromRanges(nullptr, 0u, ranges, packed, 64u);
    for (uint32_t i = 0u; i < 64u; ++i) {
      CHECK(packed[i] == 0.0f);
    }
  }
}

#ifdef _WIN32
struct FakeBlobVtbl;
struct FakeBlob {
  FakeBlobVtbl* vtbl;
};
struct FakeBlobVtbl {
  HRESULT(STDMETHODCALLTYPE* QueryInterface)(FakeBlob*, const GUID*, void**);
  ULONG(STDMETHODCALLTYPE* AddRef)(FakeBlob*);
  ULONG(STDMETHODCALLTYPE* Release)(FakeBlob*);
  void*(STDMETHODCALLTYPE* GetBufferPointer)(FakeBlob*);
  SIZE_T(STDMETHODCALLTYPE* GetBufferSize)(FakeBlob*);
};
using PFN_D3DCompile = HRESULT(WINAPI*)(LPCVOID src_data,
                                        SIZE_T src_data_size,
                                        LPCSTR source_name,
                                        const void* defines,
                                        void* include,
                                        LPCSTR entrypoint,
                                        LPCSTR target,
                                        UINT flags1,
                                        UINT flags2,
                                        FakeBlob** code,
                                        FakeBlob** error_msgs);

void TestUcodeToGlsl450AndSpirvContracts() {
  // 1) Empty input fails cleanly.
  {
    XenosShaderTranslateInput empty_in;
    const TranslatedHlslResult empty_res = TranslateXenosUcodeToGlsl(empty_in);
    CHECK(!empty_res.ok);
    CHECK(!empty_res.error.empty());
  }

  // 2) VS with vfetch_full + vfetch_mini + sparse consts c[0..3], c[200] + filtered VS->PS semantics.
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 2u, MakeSeq({true, true}), false),
        MakeCfExec(3u, 7u, MakeSeq({false, false, false, false, false, false, false}), true),
    };
    std::vector<RawInstr> body;
    body.push_back(MakeVfetch(false, 95u, 0u, 0u, 0u,
                              MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                               FetchDestinationSwizzle::kY,
                                               FetchDestinationSwizzle::kZ,
                                               FetchDestinationSwizzle::k1),
                              VertexFormat::k_32_32_32_FLOAT, false, false,
                              SignedRepeatingFractionMode::kZeroClampMinusOne, false, 8u, 0));
    body.push_back(MakeVfetch(true, 0u, 0u, 0u, 0u,
                              MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                               FetchDestinationSwizzle::kY,
                                               FetchDestinationSwizzle::k0,
                                               FetchDestinationSwizzle::k1),
                              VertexFormat::k_32_32_FLOAT, false, false,
                              SignedRepeatingFractionMode::kZeroClampMinusOne, false, 0u, 3));
    for (uint32_t row = 0u; row < 4u; ++row) {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kDp4;
      s.vec_dst = 1u;
      s.vec_mask = 1u << row;
      s.s1_temp = true;
      s.s1_reg = 0u;
      s.s2_temp = false;
      s.s2_reg = row;
      body.push_back(MakeAlu(s));
    }
    {
      AluSpec add200;
      add200.vec_op = AluVectorOpcode::kAdd;
      add200.vec_dst = 1u;
      add200.vec_mask = 0xFu;
      add200.s1_temp = true;
      add200.s1_reg = 1u;
      add200.s2_temp = false;
      add200.s2_reg = 200u;
      body.push_back(MakeAlu(add200));
    }
    body.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u));
    body.push_back(
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSInterpolator0), 0xFu, 0u));

    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 3u;
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});
    in.filter_vs_to_ps_semantics = true;
    in.ps_required_semantics = {85u, 80u, 82u};

    const TranslatedHlslResult hlsl_res = TranslateXenosUcodeToHlsl(in);
    const TranslatedHlslResult glsl_res = TranslateXenosUcodeToGlsl(in);
    CHECK(hlsl_res.ok);
    CHECK(glsl_res.ok);
    CHECK(glsl_res.num_samplers == hlsl_res.num_samplers);
    CHECK(glsl_res.num_storage_buffers == hlsl_res.num_storage_buffers);
    CHECK(glsl_res.num_uniform_buffers == hlsl_res.num_uniform_buffers);
    CHECK(glsl_res.const_vec4_count == hlsl_res.const_vec4_count);
    CHECK(glsl_res.const_ranges == hlsl_res.const_ranges);
    CHECK(glsl_res.semantic_ids == hlsl_res.semantic_ids);
    CHECK(glsl_res.samplers.size() == hlsl_res.samplers.size());
    CHECK(glsl_res.vfetch_buffers.size() == hlsl_res.vfetch_buffers.size());

    CHECK(Contains(glsl_res.hlsl, "#version 450"));
    CHECK(Contains(glsl_res.hlsl, "layout(set = 0, binding = 0, std430) readonly buffer Vb_0"));
    CHECK(Contains(glsl_res.hlsl, "layout(set = 1, binding = 0, std140) uniform VsConsts"));
    CHECK(Contains(glsl_res.hlsl, "vec4 c[16];"));
    CHECK(Contains(glsl_res.hlsl, "c[4]"));
    CHECK(!Contains(glsl_res.hlsl, "c[200]"));
    CHECK(Contains(glsl_res.hlsl, "layout(set = 1, binding = 1, std140) uniform VsMeta"));
    CHECK(Contains(glsl_res.hlsl, "layout(location = 0) out vec4 o_0;"));
    CHECK(Contains(glsl_res.hlsl, "layout(location = 1) out vec4 oz_82;"));
    CHECK(Contains(glsl_res.hlsl, "layout(location = 2) out vec4 oz_85;"));
    CHECK(Contains(glsl_res.hlsl, "gl_VertexIndex"));
    CHECK(Contains(glsl_res.hlsl, "gl_Position = oPos;"));
    CHECK(!Contains(glsl_res.hlsl, "oPos.y = -"));
    CHECK(!Contains(glsl_res.hlsl, "SV_"));
    CHECK(!Contains(glsl_res.hlsl, "register("));
    CHECK(!Contains(glsl_res.hlsl, "[branch]"));
    CHECK(!Contains(glsl_res.hlsl, "[loop]"));
    CHECK(!Contains(glsl_res.hlsl, "[unroll]"));
    CHECK(!Contains(glsl_res.hlsl, "float4"));
    CHECK(!Contains(glsl_res.hlsl, "uint4"));
    CHECK(!Contains(glsl_res.hlsl, "saturate("));
    CHECK(!Contains(glsl_res.hlsl, "frac("));
    CHECK(!Contains(glsl_res.hlsl, "asfloat("));
  }

  // 3) VS with sampler + vfetch verifies set=0 binding order (samplers first, then storage buffers).
  {
    const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                               FetchDestinationSwizzle::kY,
                                               FetchDestinationSwizzle::kZ,
                                               FetchDestinationSwizzle::kW);
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 3u, MakeSeq({true, true, false}), true),
    };
    std::vector<RawInstr> body = {
        MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
        MakeVfetch(false, 95u, 0u, 0u, 2u, dst_xyzw, VertexFormat::k_32_32_32_FLOAT, false, false,
                   SignedRepeatingFractionMode::kZeroClampMinusOne, false, 8u, 0),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 2u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 4u;

    const TranslatedHlslResult glsl_res = TranslateXenosUcodeToGlsl(in);
    CHECK(glsl_res.ok);
    CHECK(glsl_res.num_samplers == 1u);
    CHECK(glsl_res.num_storage_buffers == 1u);
    CHECK(Contains(glsl_res.hlsl, "layout(set = 0, binding = 0) uniform sampler2D tex_0;"));
    CHECK(Contains(glsl_res.hlsl, "layout(set = 0, binding = 1, std430) readonly buffer Vb_0"));
  }

  // 4) PS with 2D + Cube + 3D samplers, ParamGen, depth export, discard, sparse sorted inputs.
  {
    const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                               FetchDestinationSwizzle::kY,
                                               FetchDestinationSwizzle::kZ,
                                               FetchDestinationSwizzle::kW);
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 6u, MakeSeq({true, true, true, false, false, false}), true),
    };
    AluSpec kill_op;
    kill_op.vec_op = AluVectorOpcode::kKillGt;
    kill_op.s1_temp = true;
    kill_op.s1_reg = 2u;
    kill_op.s2_temp = false;
    kill_op.s2_reg = 0u;
    std::vector<RawInstr> body = {
        MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 2u, dst_xyzw),
        MakeTfetch(FetchOpcode::kTextureFetch, 7u, FetchOpDimension::kCube, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 3u, dst_xyzw),
        MakeTfetch(FetchOpcode::kTextureFetch, 2u, FetchOpDimension::k3DOrStacked, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 4u, dst_xyzw),
        MakeAlu(kill_op),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 2u),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSDepth), 0x1u, 3u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kPixel;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = (1u << 18u) | (5u << 8u);
    in.sq_context_misc = (1u << 8u);  // param_gen_pos = r1
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 85u, 0xFu});
    in.interpolators.push_back(XenosInterpolatorBinding{2u, 80u, 0xFu});
    in.interpolators.push_back(XenosInterpolatorBinding{3u, 82u, 0xFu});

    const TranslatedHlslResult hlsl_res = TranslateXenosUcodeToHlsl(in);
    const TranslatedHlslResult glsl_res = TranslateXenosUcodeToGlsl(in);
    CHECK(hlsl_res.ok);
    CHECK(glsl_res.ok);
    CHECK(glsl_res.num_samplers == 3u);
    CHECK(glsl_res.writes_depth == hlsl_res.writes_depth);
    CHECK(glsl_res.uses_discard == hlsl_res.uses_discard);
    CHECK(glsl_res.uses_param_gen == hlsl_res.uses_param_gen);
    CHECK(glsl_res.semantic_ids == hlsl_res.semantic_ids);
    CHECK(Contains(glsl_res.hlsl, "layout(set = 2, binding = 0) uniform sampler2D tex_0;"));
    CHECK(Contains(glsl_res.hlsl, "layout(set = 2, binding = 1) uniform samplerCube tex_1;"));
    CHECK(Contains(glsl_res.hlsl, "layout(set = 2, binding = 2) uniform sampler3D tex_2;"));
    CHECK(Contains(glsl_res.hlsl, "layout(set = 3, binding = 0, std140) uniform PsConsts"));
    CHECK(Contains(glsl_res.hlsl, "layout(set = 3, binding = 1, std140) uniform PsMeta"));
    CHECK(Contains(glsl_res.hlsl, "layout(location = 0) in vec4 in_2;"));
    CHECK(Contains(glsl_res.hlsl, "layout(location = 1) in vec4 in_3;"));
    CHECK(Contains(glsl_res.hlsl, "layout(location = 2) in vec4 in_0;"));
    CHECK(Contains(glsl_res.hlsl, "layout(location = 0) out vec4 out_color0;"));
    CHECK(Contains(glsl_res.hlsl, "gl_FrontFacing"));
    CHECK(Contains(glsl_res.hlsl, "gl_FragCoord.x"));
    CHECK(Contains(glsl_res.hlsl, "gl_FragCoord.y"));
    CHECK(Contains(glsl_res.hlsl, "gl_FragDepth = clamp(oDepth, 0.0, 1.0);"));
    CHECK(Contains(glsl_res.hlsl, "xe_pwl_gamma_to_linear"));
    CHECK(Contains(glsl_res.hlsl, "xe_apply_border"));
    CHECK(Contains(glsl_res.hlsl, "xe_apply_tex_swiz"));
    CHECK(Contains(glsl_res.hlsl, "discard;"));
    CHECK(Contains(glsl_res.hlsl, "alpha_test.x > 0.5"));
  }
}

void TestPsEarlyZAlphaTestOmissionAndSwizzleFastPath() {
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  std::vector<RawCf> cfs = {
      MakeCfExec(1u, 2u, MakeSeq({true, false}), true),
  };
  std::vector<RawInstr> body = {
      MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                 MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
      MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
  };
  const std::vector<uint32_t> ucode = BuildShader(cfs, body);
  XenosShaderTranslateInput in;
  in.stage = XenosShaderStage::kPixel;
  in.host_ucode_dwords = ucode.data();
  in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
  in.sq_program_cntl = 2u << 8u;
  in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});

  // Default (enable_alpha_test == true): emits runtime alpha-test discard epilogue.
  in.enable_alpha_test = true;
  const TranslatedHlslResult hlsl_at = TranslateXenosUcodeToHlsl(in);
  const TranslatedHlslResult glsl_at = TranslateXenosUcodeToGlsl(in);
  CHECK(hlsl_at.ok && glsl_at.ok);
  CHECK(Contains(hlsl_at.hlsl, "if (!alpha_pass) discard;"));
  CHECK(Contains(glsl_at.hlsl, "if (!alpha_pass) discard;"));
  CHECK(Contains(hlsl_at.hlsl, "(packed & 0xFFFu) != 0x688u"));
  CHECK(Contains(glsl_at.hlsl, "(packed & 0xFFFu) != 0x688u"));

  // Opaque (enable_alpha_test == false): omits discard epilogue completely for hardware Early-Z.
  in.enable_alpha_test = false;
  const TranslatedHlslResult hlsl_opaque = TranslateXenosUcodeToHlsl(in);
  const TranslatedHlslResult glsl_opaque = TranslateXenosUcodeToGlsl(in);
  CHECK(hlsl_opaque.ok && glsl_opaque.ok);
  CHECK(!Contains(hlsl_opaque.hlsl, "discard"));
  CHECK(!Contains(glsl_opaque.hlsl, "discard"));
  CHECK(!hlsl_opaque.uses_discard && !glsl_opaque.uses_discard);
  RecordCompiled("ps_opaque_early_z_no_discard", XenosShaderStage::kPixel, hlsl_opaque);
}

void TestWindowsD3dcompileSmoke() {
  HMODULE dll = LoadLibraryA("d3dcompiler_47.dll");
  CHECK(dll != nullptr);
  if (!dll) {
    return;
  }
  auto d3d_compile = reinterpret_cast<PFN_D3DCompile>(GetProcAddress(dll, "D3DCompile"));
  CHECK(d3d_compile != nullptr);
  if (!d3d_compile) {
    FreeLibrary(dll);
    return;
  }

  CHECK(g_compiled_shaders.size() >= 24u);
  for (const CompiledShaderCase& sc : g_compiled_shaders) {
    FakeBlob* code = nullptr;
    FakeBlob* errors = nullptr;
    const char* target = (sc.stage == XenosShaderStage::kVertex) ? "vs_5_1" : "ps_5_1";
    const UINT flags1 = sc.use_opt_level_0 ? (1u << 14u) : 0u;
    const HRESULT hr = d3d_compile(sc.hlsl.data(), sc.hlsl.size(), sc.name.c_str(), nullptr,
                                   nullptr, "main", target, flags1, 0u, &code, &errors);
    if (FAILED(hr)) {
      std::printf("D3DCompile FAILED for %s (%s) hr=0x%08lX\n", sc.name.c_str(), target,
                  static_cast<unsigned long>(hr));
      if (errors && errors->vtbl && errors->vtbl->GetBufferPointer) {
        const char* msg = static_cast<const char*>(errors->vtbl->GetBufferPointer(errors));
        const SIZE_T len = errors->vtbl->GetBufferSize(errors);
        std::printf("%.*s\n", static_cast<int>(len), msg);
      }
      std::printf("--- HLSL (%s) ---\n%s\n--- END ---\n", sc.name.c_str(), sc.hlsl.c_str());
      std::fflush(stdout);
    }
    CHECK(SUCCEEDED(hr));
    CHECK(code != nullptr);
    if (code && code->vtbl) {
      const auto* bytes = static_cast<const uint8_t*>(code->vtbl->GetBufferPointer(code));
      const SIZE_T len = code->vtbl->GetBufferSize(code);
      CHECK(len >= 4u && std::memcmp(bytes, "DXBC", 4u) == 0);
      if (sc.max_dxbc_bytes > 0u) {
        CHECK(len < sc.max_dxbc_bytes);
      }
      code->vtbl->Release(code);
    }
    if (errors && errors->vtbl) {
      errors->vtbl->Release(errors);
    }
  }
  FreeLibrary(dll);
}
#endif

}  // namespace

int main() {
  TestMetaUniformAbi();
  TestSimpleVsVfetchAndPosExport();
  TestAluSimultaneousVecScalarRw();
  TestAluExportRulesAndXeMul();
  TestPsTfetch2dCube3dDenseSamplers();
  TestCfLoopAndCondExecEnd();
  TestVfetchPackedFormatsAndDeclPatching();
  TestVsTfetchVtf();
  TestVfetchNoMemFullAndPatchedMini();
  TestCubeUnnormOffsetAndGetWeights3dCube();
  TestPsStructuredLoopOuterTfetch();
  TestPsBoolLoopOffsetsAndSortedSignature();
  TestNonPrefixVsPsLinkageAndSignedIntFlag();
  TestPsTexSwizSelectBeforeSignAndExpAdjust();
  TestStructuredForwardIfAndIfElse();
  TestStructuredLoopWithBreakAndNopPadding();
  TestStructuredNonRecursiveCondCallAndReturn();
  TestStructuredPredicatedBranchUsesSampleLevel();
  TestIrreducibleBackwardJumpFallsBackCleanly();
  TestUncondCondCallEarlyReturnResetsVfetchState();
  TestPredicatedEarlyExitTaintsSampleLevel();
  TestScalarClampedPsPatchedMiniAndXenosF16();
  TestPsClampToBorderEmulation();
  TestAcyclicDagCfAndBranchlessTexSwiz();
  TestComputeShaderConstVec4Count();
  TestSparseConstSlotCompactionAndRelativeBypass();
  TestFastCodegenScalarGprsBranchlessBswapAndVecMul();
  TestUcodeToGlsl450AndSpirvContracts();
  TestPsEarlyZAlphaTestOmissionAndSwizzleFastPath();
#ifdef _WIN32
  TestWindowsD3dcompileSmoke();
#endif
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
