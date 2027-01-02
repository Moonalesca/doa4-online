// CMake-only host test for in-process glslang GLSL 450 -> SPIR-V compilation,
// SPIRV-Cross SPIR-V -> MSL 2.2 transpilation targeting SDL3 GPU Metal ABI,
// Tier 1 & Tier 2 Xenos microcode -> GLSL 450 -> SPIR-V / MSL end-to-end pipelines,
// format-isolated D4SC disk caching, and concurrent multi-threaded prewarm compilation.
// Built as target `doa4_spirv_compiler_test` with DOA4_HAS_GLSLANG=1 and DOA4_HAS_SPIRV_CROSS=1.
// Zero game bytes: all Xenos microcode sequences are hand-assembled synthetic instructions.

#include "render/doa4_native_config.h"
#include "render/doa4_native_msl.h"
#include "render/doa4_native_shader_cache.h"
#include "render/doa4_native_shaders.h"
#include "render/doa4_native_tier1_3d.h"
#include "render/doa4_native_ucode_hlsl.h"

#include <atomic>
#include <barrier>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include <rex/xenos/fetch.h>
#include <rex/xenos/format.h>
#include <rex/xenos/state.h>
#include <rex/xenos/ucode.h>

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

using doa4::native_render::CompiledTier2Shader;
using doa4::native_render::ComputeSha256;
using doa4::native_render::GetTier1Blur12Ps;
using doa4::native_render::GetTier1Blur4Ps;
using doa4::native_render::GetTier1BrightpassPs;
using doa4::native_render::GetTier1ClearRectPixelShader;
using doa4::native_render::GetTier1ClearRectVertexShader;
using doa4::native_render::GetTier1CopyRgbaPs;
using doa4::native_render::GetTier1DepthResolvePixelShader;
using doa4::native_render::GetTier1DofCompositePs;
using doa4::native_render::GetTier1DummyDepthPixelShader;
using doa4::native_render::GetTier1FxaaPresentPixelShader;
using doa4::native_render::GetTier1PixelShader;
using doa4::native_render::GetTier1VertexShader;
using doa4::native_render::GuestVertexDeclKey;
using doa4::native_render::GuestVertexElement;
using doa4::native_render::IsValidMslPayload;
using doa4::native_render::kSdlMetalFirstVertexBufferSlot;
using doa4::native_render::kSdlShaderFormatDxbc;
using doa4::native_render::kSdlShaderFormatMetallib;
using doa4::native_render::kSdlShaderFormatMsl;
using doa4::native_render::kSdlShaderFormatSpirv;
using doa4::native_render::kTranslatorVersion;
using doa4::native_render::LookupTier1OverrideShader;
using doa4::native_render::NativeShaderCache;
using doa4::native_render::NativeShaderCacheStats;
using doa4::native_render::NativeShaderKind;
using doa4::native_render::ParsedGuestShader;
using doa4::native_render::ParseGuestShaderContainer;
using doa4::native_render::Sha256Digest;
using doa4::native_render::ShaderBytecode;
using doa4::native_render::ShaderEntrypointName;
using doa4::native_render::ShaderFormatKind;
using doa4::native_render::Tier1OverrideMatchInput;
using doa4::native_render::Tier1OverrideShader;
using doa4::native_render::ToSdlDeviceShaderFormats;
using doa4::native_render::ToSdlShaderFormat;
using doa4::native_render::TranslatedHlslResult;
using doa4::native_render::TranslateXenosUcodeToGlsl;
using doa4::native_render::TranslateXenosUcodeToHlsl;
using doa4::native_render::TranspileSpirvToMsl;
using doa4::native_render::XenosInterpolatorBinding;
using doa4::native_render::XenosShaderStage;
using doa4::native_render::XenosShaderTranslateInput;
using rex::xenos::FetchOpDimension;
using rex::xenos::SignedRepeatingFractionMode;
using rex::xenos::VertexFormat;
using rex::xenos::ucode::AluScalarOpcode;
using rex::xenos::ucode::AluVectorOpcode;
using rex::xenos::ucode::ControlFlowOpcode;
using rex::xenos::ucode::ExportRegister;
using rex::xenos::ucode::FetchDestinationSwizzle;
using rex::xenos::ucode::FetchOpcode;

constexpr uint8_t kSpirvMagic[4] = {0x03u, 0x02u, 0x23u, 0x07u};

bool IsValidSpirv(const std::vector<uint8_t>& spv) {
  return spv.size() >= 20u && (spv.size() % 4u) == 0u &&
         std::memcmp(spv.data(), kSpirvMagic, 4u) == 0;
}

struct RawCf {
  uint32_t d0 = 0;
  uint32_t d1 = 0;
};

struct RawInstr {
  uint32_t d0 = 0;
  uint32_t d1 = 0;
  uint32_t d2 = 0;
};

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

void PushBeU32(std::vector<uint8_t>& buf, uint32_t v) {
  buf.push_back(static_cast<uint8_t>((v >> 24u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>((v >> 16u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>((v >> 8u) & 0xFFu));
  buf.push_back(static_cast<uint8_t>(v & 0xFFu));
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
                     bool is_end) {
  RawCf cf;
  cf.d0 = (addr & 0xFFFu) | ((count & 0x7u) << 12) | ((seq & 0xFFFu) << 16);
  const ControlFlowOpcode op =
      is_end ? ControlFlowOpcode::kCondExecEnd : ControlFlowOpcode::kCondExec;
  cf.d1 = ((bool_addr & 0xFFu) << 2) | ((cond ? 1u : 0u) << 10) |
          (static_cast<uint32_t>(op) << 12);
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

uint32_t MakeRelSwiz(uint32_t x, uint32_t y, uint32_t z, uint32_t w) {
  return ((x - 0u) & 3u) | (((y - 1u) & 3u) << 2) | (((z - 2u) & 3u) << 4) |
         (((w - 3u) & 3u) << 6);
}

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
  s.sca_op = op;
  s.sca_dst = sca_dst;
  s.sca_mask = sca_mask;
  s.s3_temp = ((temp_reg >> 1) & 1u) != 0u;
  s.s3_reg = const_reg;
  s.s3_swiz = (temp_comp & 3u) | (temp_reg & 0x3Cu) | (((const_comp - 3u) & 3u) << 6);
  return MakeAlu(s);
}

std::string CompileAndCheck(const NativeShaderCache& cache,
                            const char* name,
                            const XenosShaderTranslateInput& in) {
  const TranslatedHlslResult hlsl = TranslateXenosUcodeToHlsl(in);
  const TranslatedHlslResult glsl = TranslateXenosUcodeToGlsl(in);
  CHECK(hlsl.ok);
  CHECK(glsl.ok);
  if (!glsl.ok) {
    std::printf("TRANSLATE FAILED %s: %s\n", name, glsl.error.c_str());
    return {};
  }
  CHECK(glsl.num_samplers == hlsl.num_samplers);
  CHECK(glsl.num_storage_buffers == hlsl.num_storage_buffers);
  CHECK(glsl.const_vec4_count == hlsl.const_vec4_count);
  CHECK(glsl.const_ranges == hlsl.const_ranges);
  CHECK(glsl.semantic_ids == hlsl.semantic_ids);
  CHECK(glsl.writes_depth == hlsl.writes_depth);
  CHECK(glsl.uses_discard == hlsl.uses_discard);
  CHECK(glsl.uses_param_gen == hlsl.uses_param_gen);

  std::vector<uint8_t> spv;
  std::string err;
  const bool ok = cache.CompileGlslToSpirv(glsl.hlsl, in.stage, spv, err);
  if (!ok) {
    std::printf("GLSLANG FAILED %s:\n%s\n--- GLSL ---\n%s\n--- END ---\n", name, err.c_str(),
                glsl.hlsl.c_str());
    std::fflush(stdout);
  }
  CHECK(ok);
  CHECK(IsValidSpirv(spv));

  std::vector<uint8_t> msl;
  std::string msl_err;
  const bool msl_ok = cache.CompileGlslToMsl(glsl.hlsl, in.stage, msl, msl_err,
                                             glsl.num_uniform_buffers, glsl.num_samplers);
  if (!msl_ok) {
    std::printf("MSL TRANSPILE FAILED %s:\n%s\n--- GLSL ---\n%s\n--- END ---\n", name,
                msl_err.c_str(), glsl.hlsl.c_str());
    std::fflush(stdout);
  }
  CHECK(msl_ok);
  CHECK(IsValidMslPayload(msl.data(), msl.size()));
  const std::string msl_str(reinterpret_cast<const char*>(msl.data()), msl.size());
  CHECK(msl_str.find('\0') == std::string::npos);
  return msl_str;
}

void TestAllSyntheticVariantsCompileToSpirv() {
  NativeShaderCache cache;
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);

  // 1) VS covering all vfetch formats, exp_adjust, mini fetch, and VTF sampler before storage buffers.
  {
    const VertexFormat fmts[] = {
        VertexFormat::k_8_8_8_8,
        VertexFormat::k_2_10_10_10,
        VertexFormat::k_10_11_11,
        VertexFormat::k_11_11_10,
        VertexFormat::k_16_16,
        VertexFormat::k_16_16_16_16,
        VertexFormat::k_16_16_FLOAT,
        VertexFormat::k_16_16_16_16_FLOAT,
        VertexFormat::k_32,
        VertexFormat::k_32_32,
        VertexFormat::k_32_32_32_FLOAT,
        VertexFormat::k_32_32_32_32,
        VertexFormat::k_32_FLOAT,
        VertexFormat::k_32_32_FLOAT,
        VertexFormat::k_32_32_32_32_FLOAT,
    };
    std::vector<RawCf> cfs = {
        MakeCfExec(2u, 6u, MakeSeq({true, true, true, true, true, true}), false),
        MakeCfExec(8u, 6u, MakeSeq({true, true, true, true, true, true}), false),
        MakeCfExec(14u, 4u, MakeSeq({true, true, true, true}), false),
        MakeCfExec(18u, 2u, MakeSeq({false, false}), true),
    };
    std::vector<RawInstr> body;
    for (size_t i = 0u; i < 15u; ++i) {
      body.push_back(MakeVfetch(i > 0u, 95u, 0u, 0u, 1u, dst_xyzw, fmts[i], (i & 1u) != 0u,
                                (i & 2u) != 0u,
                                (i & 4u) != 0u ? SignedRepeatingFractionMode::kNoZero
                                               : SignedRepeatingFractionMode::kZeroClampMinusOne,
                                (i & 1u) != 0u, 16u, static_cast<int32_t>(i),
                                i == 0u ? 2 : 0));
    }
    body.push_back(MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 1u,
                              MakeTexSrcSwiz(0u, 1u, 2u), 2u, dst_xyzw));
    body.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 2u));
    body.push_back(
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSInterpolator0), 0xFu, 1u));
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 4u;
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});
    in.filter_vs_to_ps_semantics = true;
    in.ps_required_semantics = {80u, 81u, 82u, 83u, 84u, 85u};  // matches tier1_blur12
    CompileAndCheck(cache, "vs_all_vfetch_fmts_and_vtf", in);
  }

  // 2) VS covering all ALU helpers (xe_mul/muls_prev2/rcpc/rcpf/rsqc/rsqf/logc/maxa/setp/cube/dst/const-reg-scalar/rel-a0/rel-temp).
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(2u, 6u, 0u, false),
        MakeCfExec(8u, 6u, 0u, false),
        MakeCfExec(14u, 3u, 0u, true),
    };
    std::vector<RawInstr> body;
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
    {
      AluSpec s;
      s.predicated = true;
      s.pred_cond = true;
      s.vec_op = AluVectorOpcode::kMad;
      s.vec_dst = 2u;
      s.vec_mask = 0xFu;
      s.s1_temp = true;
      s.s1_reg = 2u;
      s.s2_temp = false;
      s.s2_reg = 2u;
      s.s3_temp = true;
      s.s3_reg = 0u;
      s.const0_rel = true;
      s.const_addr_a0 = true;
      s.sca_op = AluScalarOpcode::kMulsPrev2;
      s.sca_dst = 3u;
      s.sca_mask = 0x1u;
      s.s3_swiz = MakeScaSwiz(3u, 0u);
      body.push_back(MakeAlu(s));
    }
    {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kCube;
      s.vec_dst = 4u;
      s.vec_mask = 0xFu;
      s.s1_temp = true;
      s.s1_reg = 2u;
      s.sca_op = AluScalarOpcode::kRcpc;
      s.sca_dst = 4u;
      s.sca_mask = 0x1u;
      s.s3_temp = true;
      s.s3_reg = 2u;
      s.s3_swiz = MakeScaSwiz(0u);
      body.push_back(MakeAlu(s));
    }
    {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kDp2Add;
      s.vec_dst = 5u;
      s.vec_mask = 0xFu;
      s.s1_temp = true;
      s.s1_reg = 2u;
      s.s2_temp = true;
      s.s2_reg = 3u;
      s.s3_temp = true;
      s.s3_reg = 4u;
      s.sca_op = AluScalarOpcode::kRcpf;
      s.sca_dst = 5u;
      s.sca_mask = 0x2u;
      s.s3_swiz = MakeScaSwiz(0u);
      body.push_back(MakeAlu(s));
    }
    {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kSeq;
      s.vec_dst = 5u;
      s.vec_mask = 0xFu;
      s.s1_temp = true;
      s.s1_reg = 2u;
      s.s2_temp = true;
      s.s2_reg = 3u;
      s.sca_op = AluScalarOpcode::kRsqc;
      s.sca_dst = 5u;
      s.sca_mask = 0x4u;
      s.s3_temp = true;
      s.s3_reg = 2u;
      s.s3_swiz = MakeScaSwiz(0u);
      body.push_back(MakeAlu(s));
    }
    {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kCndGe;
      s.vec_dst = 5u;
      s.vec_mask = 0xFu;
      s.s1_temp = true;
      s.s1_reg = 2u;
      s.s2_temp = true;
      s.s2_reg = 3u;
      s.s3_temp = true;
      s.s3_reg = 4u;
      s.sca_op = AluScalarOpcode::kRsqf;
      s.sca_dst = 5u;
      s.sca_mask = 0x8u;
      s.s3_swiz = MakeScaSwiz(0u);
      body.push_back(MakeAlu(s));
    }
    {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kMin;
      s.vec_dst = 4u;
      s.vec_mask = 0xFu;
      s.s1_temp = true;
      s.s1_reg = 2u;
      s.s2_temp = true;
      s.s2_reg = 5u;
      s.sca_op = AluScalarOpcode::kLogc;
      s.sca_dst = 4u;
      s.sca_mask = 0x1u;
      s.s3_temp = true;
      s.s3_reg = 2u;
      s.s3_swiz = MakeScaSwiz(0u);
      body.push_back(MakeAlu(s));
    }
    {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kDst;
      s.vec_dst = 5u;
      s.vec_mask = 0xFu;
      s.s1_temp = true;
      s.s1_reg = 4u;
      s.s2_temp = true;
      s.s2_reg = 2u;
      s.sca_op = AluScalarOpcode::kMaxAsf;
      s.sca_dst = 4u;
      s.sca_mask = 0x2u;
      s.s3_temp = true;
      s.s3_reg = 2u;
      s.s3_swiz = MakeScaSwiz(0u, 1u);
      body.push_back(MakeAlu(s));
    }
    {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kSetpEqPush;
      s.vec_dst = 5u;
      s.vec_mask = 0xFu;
      s.s1_temp = true;
      s.s1_reg = 4u;
      s.s2_temp = true;
      s.s2_reg = 2u;
      s.sca_op = AluScalarOpcode::kSetpClr;
      s.sca_dst = 4u;
      s.sca_mask = 0x3u;
      body.push_back(MakeAlu(s));
    }
    body.push_back(MakeAluConstRegScalar(AluScalarOpcode::kMulsc0, 5u, 0x4u, 4u, 2u, 3u, 0u));
    body.push_back(MakeAluConstRegScalar(AluScalarOpcode::kAddsc1, 5u, 0x8u, 4u, 3u, 0u, 1u));
    {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kAdd;
      s.vec_dst = 1u;
      s.vec_dst_rel = true;
      s.vec_mask = 0xFu;
      s.s1_temp = true;
      s.s1_reg = 0u | 0x40u;
      s.s2_temp = true;
      s.s2_reg = 5u;
      body.push_back(MakeAlu(s));
    }
    {
      AluSpec s;
      s.vec_op = AluVectorOpcode::kMax4;
      s.vec_dst = 1u;
      s.vec_mask = 0x1u;
      s.vec_clamp = true;
      s.s1_temp = true;
      s.s1_reg = 5u;
      s.sca_op = AluScalarOpcode::kExp;
      s.sca_dst = 1u;
      s.sca_mask = 0x2u;
      s.sca_clamp = true;
      s.s3_temp = true;
      s.s3_reg = 2u;
      s.s3_swiz = MakeScaSwiz(0u);
      body.push_back(MakeAlu(s));
    }
    body.push_back(MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 1u));
    body.push_back(
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSInterpolator0), 0xFu, 5u));
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 6u;
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});
    CompileAndCheck(cache, "vs_all_alu_helpers_and_rel_temp", in);
  }

  // 3) PS covering 2D/3D/Cube, LOD/Grad/Weights/GetGrad, ParamGen, Depth, Discard, sparse inputs.
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 6u, MakeSeq({true, true, true, true, true, true}), false),
        MakeCfExec(7u, 5u, MakeSeq({true, true, false, false, false}), true),
    };
    AluSpec kill_op;
    kill_op.vec_op = AluVectorOpcode::kKillGe;
    kill_op.s1_temp = true;
    kill_op.s1_reg = 2u;
    kill_op.s2_temp = false;
    kill_op.s2_reg = 0u;
    kill_op.sca_op = AluScalarOpcode::kKillsNe;
    kill_op.s3_temp = true;
    kill_op.s3_reg = 2u;
    kill_op.s3_swiz = MakeScaSwiz(3u);
    std::vector<RawInstr> body = {
        MakeTfetch(FetchOpcode::kSetTextureLOD, 0u, FetchOpDimension::k2D, 0u, 0u, 0u, dst_xyzw),
        MakeTfetch(FetchOpcode::kSetTextureGradientsHorz, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 0u, dst_xyzw),
        MakeTfetch(FetchOpcode::kSetTextureGradientsVert, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 0u, dst_xyzw),
        MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 2u, dst_xyzw, true, false, true, 4, 1, -1, 0),
        MakeTfetch(FetchOpcode::kTextureFetch, 1u, FetchOpDimension::kCube, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 3u, dst_xyzw, false, true, false),
        MakeTfetch(FetchOpcode::kTextureFetch, 2u, FetchOpDimension::k3DOrStacked, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 4u, dst_xyzw, true),
        MakeTfetch(FetchOpcode::kGetTextureGradients, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 5u, dst_xyzw),
        MakeTfetch(FetchOpcode::kGetTextureWeights, 2u, FetchOpDimension::k3DOrStacked, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 6u, dst_xyzw),
        MakeAlu(kill_op),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 2u),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSDepth), 0x1u, 3u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kPixel;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = (1u << 18u) | (7u << 8u);
    in.sq_context_misc = (1u << 8u);  // r1 = param_gen
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});
    CompileAndCheck(cache, "ps_full_tfetch_paramgen_depth_discard", in);
  }

  // 4) PS with GetTextureComputedLOD (textureQueryLod).
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(1u, 2u, MakeSeq({true, false}), true),
    };
    std::vector<RawInstr> body = {
        MakeTfetch(FetchOpcode::kGetTextureComputedLOD, 0u, FetchOpDimension::k2D, 0u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kPixel;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = (2u << 8u);
    in.interpolators.push_back(XenosInterpolatorBinding{0u, 80u, 0xFu});
    const TranslatedHlslResult glsl = TranslateXenosUcodeToGlsl(in);
    CHECK(glsl.ok);
    CHECK(glsl.hlsl.find("textureQueryLod(tex_0, uv).y") != std::string::npos);
    CHECK(glsl.hlsl.find("textureQueryLod(tex_0, uv).x") == std::string::npos);
    const std::string msl_lod = CompileAndCheck(cache, "ps_get_computed_lod", in);
    CHECK(msl_lod.find("calculate_unclamped_lod") != std::string::npos);
  }

  // 5) Structured loop + CondCall + Return.
  {
    std::vector<RawCf> cfs = {
        MakeCfCondCall(4u, false, false, 0u, true),
        MakeCfLoopStart(4u, 0u, false),
        MakeCfExec(3u, 1u, MakeSeq({false}), false),
        MakeCfLoopEnd(2u, 0u, true, true),
        MakeCfExec(4u, 1u, MakeSeq({false}), true),
        MakeCfReturn(),
    };
    std::vector<RawInstr> body = {
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 1u;
    CompileAndCheck(cache, "vs_structured_loop_and_call", in);
  }

  // 6) Acyclic DAG CF.
  {
    std::vector<RawCf> cfs = {
        MakeCfCondJmp(2u, false, false, 0u, true),
        MakeCfCondJmp(3u, true),
        MakeCfCondExec(2u, 1u, MakeSeq({false}), 1u, true, true),
        MakeCfExec(2u, 1u, MakeSeq({false}), true),
    };
    std::vector<RawInstr> body = {
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 1u;
    CompileAndCheck(cache, "vs_acyclic_dag", in);
  }

  // 7) Irreducible CF state machine fallback.
  {
    std::vector<RawCf> cfs = {
        MakeCfExec(2u, 1u, MakeSeq({false}), false),
        MakeCfCondJmp(0u, false, true, 0u, true),
        MakeCfExec(2u, 1u, MakeSeq({false}), true),
    };
    std::vector<RawInstr> body = {
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 1u;
    const TranslatedHlslResult glsl = TranslateXenosUcodeToGlsl(in);
    CHECK(glsl.used_cf_state_machine);
    CompileAndCheck(cache, "vs_cf_state_machine", in);
  }
}

ParsedGuestShader MakeSyntheticPs(uint32_t tf_slot) {
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);
  const std::vector<uint32_t> ps_ucode = BuildShader(
      {MakeCfExec(1u, 2u, MakeSeq({true, false}), true)},
      {MakeTfetch(FetchOpcode::kTextureFetch, tf_slot, FetchOpDimension::k2D, 0u,
                  MakeTexSrcSwiz(0u, 1u, 2u), 1u, dst_xyzw),
       MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kPSColor0), 0xFu, 1u)});

  const uint32_t prog_hdr_off = 0x18u;
  const uint32_t header_size = prog_hdr_off + 0x20u + 4u;
  const uint32_t ucode_bytes = static_cast<uint32_t>(ps_ucode.size() * 4u);
  std::vector<uint8_t> blob;
  PushBeU32(blob, 0x102A1100u);
  PushBeU32(blob, header_size);
  PushBeU32(blob, ucode_bytes);
  PushBeU32(blob, 0u);
  PushBeU32(blob, 0u);
  PushBeU32(blob, prog_hdr_off);
  PushBeU32(blob, 0x00000200u);
  PushBeU32(blob, 0u);
  PushBeU32(blob, 0u);
  PushBeU32(blob, 0u);
  PushBeU32(blob, 1u << 5u);
  PushBeU32(blob, 0u);
  PushBeU32(blob, 0u);
  PushBeU32(blob, 0u);
  PushBeU32(blob, 0x50u | (0u << 8u) | (0xFu << 12u));
  for (uint32_t w : ps_ucode) {
    PushBeU32(blob, w);
  }
  ParsedGuestShader parsed;
  CHECK(ParseGuestShaderContainer(blob.data(), blob.size(), &parsed));
  return parsed;
}

std::filesystem::path MakeUniqueTempDir() {
  static std::atomic<uint64_t> seq{0};
  const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
  return std::filesystem::temp_directory_path() /
         ("doa4_spirv_compiler_test_" + std::to_string(now) + "_" +
          std::to_string(seq.fetch_add(1u)));
}

void TestSpirvDiskCacheAndConcurrency() {
  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);

  const std::filesystem::path spv_dir =
      tmp_root / "doa4_native_shaders" / ("v" + std::to_string(kTranslatorVersion) + "_spv");

  const ParsedGuestShader ps0 = MakeSyntheticPs(0u);

  // 1) Cold compile & persist to v9_spv/.
  NativeShaderCache cache1;
  cache1.SetCacheDirectory(tmp_root);
  cache1.WarmupSpirvCompiler();
  CHECK(cache1.GetCompileCount() == 0u);
  const NativeShaderCacheStats warm_init = cache1.GetStats();
  CHECK(warm_init.cache_misses == 0u && warm_init.cache_hits == 0u);
  const CompiledTier2Shader r1 =
      cache1.GetOrCompile(ps0, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
  CHECK(r1.ok);
  CHECK(!r1.from_disk_cache);
  CHECK(r1.format == ShaderFormatKind::kSpirv);
  CHECK(IsValidSpirv(r1.dxbc));
  CHECK(cache1.GetCompileCount() == 1u);

  // 2) Fresh cache hits v9_spv/ disk cache with zero compiles.
  NativeShaderCache cache2;
  cache2.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader r2 =
      cache2.GetOrCompile(ps0, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
  CHECK(r2.ok);
  CHECK(r2.from_disk_cache);
  CHECK(r2.format == ShaderFormatKind::kSpirv);
  CHECK(r2.dxbc == r1.dxbc);
  CHECK(cache2.GetCompileCount() == 0u);

  // 3) Corrupt .spv -> clean recompile & repair.
  std::filesystem::path spv_file;
  for (const auto& entry : std::filesystem::directory_iterator(spv_dir, ec)) {
    if (entry.path().extension() == ".spv") {
      spv_file = entry.path();
      break;
    }
  }
  CHECK(!spv_file.empty());
  {
    std::fstream fs(spv_file, std::ios::in | std::ios::out | std::ios::binary);
    CHECK(fs.is_open());
    fs.seekp(0, std::ios::end);
    const std::streamoff sz = fs.tellp();
    CHECK(sz > 20);
    fs.seekg(sz - 4);
    char b = 0;
    fs.read(&b, 1);
    b = static_cast<char>(b ^ 0xA5u);
    fs.seekp(sz - 4);
    fs.write(&b, 1);
  }
  NativeShaderCache cache3;
  cache3.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader r3 =
      cache3.GetOrCompile(ps0, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
  CHECK(r3.ok);
  CHECK(!r3.from_disk_cache);
  CHECK(r3.dxbc == r1.dxbc);

  // 4) Same shader across 4 concurrent threads deduplicates to 1 compile.
  {
    const ParsedGuestShader shared = MakeSyntheticPs(1u);
    NativeShaderCache conc;
    conc.SetCacheDirectory(tmp_root);
    constexpr size_t kThreads = 4u;
    std::barrier gate(static_cast<std::ptrdiff_t>(kThreads));
    std::vector<CompiledTier2Shader> out(kThreads);
    std::vector<std::thread> threads;
    for (size_t i = 0u; i < kThreads; ++i) {
      threads.emplace_back([&, i]() {
        gate.arrive_and_wait();
        out[i] = conc.GetOrCompile(shared, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
      });
    }
    for (std::thread& t : threads) t.join();
    CHECK(conc.GetCompileCount() == 1u);
    for (size_t i = 0u; i < kThreads; ++i) {
      CHECK(out[i].ok);
      CHECK(IsValidSpirv(out[i].dxbc));
      CHECK(out[i].dxbc == out[0].dxbc);
    }
  }

  // 5) 4 distinct shaders across 4 concurrent threads compile safely in parallel.
  {
    constexpr size_t kThreads = 4u;
    std::vector<ParsedGuestShader> shaders;
    for (uint32_t i = 0u; i < kThreads; ++i) {
      shaders.push_back(MakeSyntheticPs(2u + i));
    }
    NativeShaderCache conc;
    conc.SetCacheDirectory(tmp_root);
    std::barrier gate(static_cast<std::ptrdiff_t>(kThreads));
    std::vector<CompiledTier2Shader> out(kThreads);
    std::vector<std::thread> threads;
    for (size_t i = 0u; i < kThreads; ++i) {
      threads.emplace_back([&, i]() {
        gate.arrive_and_wait();
        out[i] = conc.GetOrCompile(shaders[i], nullptr, 0u, false, false, {},
                                   ShaderFormatKind::kSpirv);
      });
    }
    for (std::thread& t : threads) t.join();
    CHECK(conc.GetCompileCount() == kThreads);
    for (size_t i = 0u; i < kThreads; ++i) {
      CHECK(out[i].ok);
      CHECK(IsValidSpirv(out[i].dxbc));
      CHECK(out[i].samplers.size() == 1u &&
            out[i].samplers[0].guest_slot == static_cast<uint8_t>(2u + i));
    }
    size_t tmp_files = 0u;
    for (const auto& entry : std::filesystem::directory_iterator(spv_dir, ec)) {
      if (entry.path().filename().string().find(".tmp.") != std::string::npos) {
        ++tmp_files;
      }
    }
    CHECK(tmp_files == 0u);
  }

  // 6) Invalid GLSL returns clean error.
  {
    NativeShaderCache mem;
    std::vector<uint8_t> spv_out;
    std::string err;
    CHECK(!mem.CompileGlslToSpirv("#version 450\nnot valid glsl\n", XenosShaderStage::kPixel,
                                  spv_out, err));
    CHECK(!err.empty());
    CHECK(spv_out.empty());
  }

  std::filesystem::remove_all(tmp_root, ec);
}

void TestSpirvStatsAndSdlFormatHelpers() {
  CHECK(ToSdlShaderFormat(ShaderFormatKind::kDxbc) == kSdlShaderFormatDxbc);
  CHECK(ToSdlShaderFormat(ShaderFormatKind::kSpirv) == kSdlShaderFormatSpirv);
  CHECK(ToSdlShaderFormat(ShaderFormatKind::kMsl) == kSdlShaderFormatMsl);
  CHECK(ToSdlDeviceShaderFormats(ShaderFormatKind::kDxbc) == kSdlShaderFormatDxbc);
  CHECK(ToSdlDeviceShaderFormats(ShaderFormatKind::kSpirv) == kSdlShaderFormatSpirv);
  CHECK(ToSdlDeviceShaderFormats(ShaderFormatKind::kMsl) ==
        (kSdlShaderFormatMsl | kSdlShaderFormatMetallib));
  CHECK(ToSdlDeviceShaderFormats(ShaderFormatKind::kMsl) !=
        ToSdlShaderFormat(ShaderFormatKind::kMsl));
  CHECK(std::strcmp(ShaderEntrypointName(ShaderFormatKind::kDxbc), "main") == 0);
  CHECK(std::strcmp(ShaderEntrypointName(ShaderFormatKind::kSpirv), "main") == 0);
  CHECK(std::strcmp(ShaderEntrypointName(ShaderFormatKind::kMsl), "main0") == 0);

  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);

  const ParsedGuestShader ps = MakeSyntheticPs(6u);
  NativeShaderCache cache1;
  cache1.SetCacheDirectory(tmp_root);
  cache1.WarmupSpirvCompiler();
  CHECK(cache1.GetCompileCount() == 0u);
  const NativeShaderCacheStats warm_init = cache1.GetStats();
  CHECK(warm_init.cache_misses == 0u && warm_init.cache_hits == 0u);
  const CompiledTier2Shader r1 =
      cache1.GetOrCompile(ps, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
  CHECK(r1.ok);
  CHECK(!r1.from_disk_cache);
  const NativeShaderCacheStats cold = cache1.GetStats();
  CHECK(cold.cache_misses == 1u);
  CHECK(cold.cache_hits == 0u);
  CHECK(cold.compile_us > 0u);

  const CompiledTier2Shader r2 =
      cache1.GetOrCompile(ps, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
  CHECK(r2.ok);
  const NativeShaderCacheStats hit = cache1.GetStats();
  CHECK(hit.cache_misses == 1u);
  CHECK(hit.cache_hits == 1u);
  CHECK(hit.compile_us == cold.compile_us);
  CHECK(hit.translate_us == cold.translate_us);

  cache1.ResetStats();
  const NativeShaderCacheStats cleared = cache1.GetStats();
  CHECK(cleared.translate_us == 0u);
  CHECK(cleared.compile_us == 0u);
  CHECK(cleared.disk_read_us == 0u);
  CHECK(cleared.cache_hits == 0u);
  CHECK(cleared.cache_misses == 0u);

  NativeShaderCache cache2;
  cache2.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader r3 =
      cache2.GetOrCompile(ps, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
  CHECK(r3.ok);
  CHECK(r3.from_disk_cache);
  const NativeShaderCacheStats disk = cache2.GetStats();
  CHECK(disk.cache_hits == 1u);
  CHECK(disk.cache_misses == 0u);
  CHECK(disk.compile_us == 0u);
  CHECK(disk.translate_us == 0u);

  // 4 concurrent threads requesting the same uncached shader yield 1 miss + 3 coalesced hits.
  {
    const ParsedGuestShader shared = MakeSyntheticPs(7u);
    NativeShaderCache conc;
    conc.SetCacheDirectory(tmp_root);
    constexpr size_t kThreads = 4u;
    std::barrier gate(static_cast<std::ptrdiff_t>(kThreads));
    std::vector<CompiledTier2Shader> out(kThreads);
    std::vector<std::thread> threads;
    for (size_t i = 0u; i < kThreads; ++i) {
      threads.emplace_back([&, i]() {
        gate.arrive_and_wait();
        out[i] = conc.GetOrCompile(shared, nullptr, 0u, false, false, {}, ShaderFormatKind::kSpirv);
      });
    }
    for (std::thread& t : threads) t.join();
    const NativeShaderCacheStats cs = conc.GetStats();
    CHECK(cs.cache_misses == 1u);
    CHECK(cs.cache_hits == kThreads - 1u);
    CHECK(cs.compile_us > 0u);
    for (const CompiledTier2Shader& r : out) {
      CHECK(r.ok && IsValidSpirv(r.dxbc));
    }
  }

  std::filesystem::remove_all(tmp_root, ec);
}

Sha256Digest ParseHexDigest32(std::string_view hex) {
  Sha256Digest d{};
  if (hex.size() != 64u) {
    return d;
  }
  auto nib = [](char c) -> uint8_t {
    if (c >= '0' && c <= '9') return static_cast<uint8_t>(c - '0');
    if (c >= 'a' && c <= 'f') return static_cast<uint8_t>(c - 'a' + 10);
    if (c >= 'A' && c <= 'F') return static_cast<uint8_t>(c - 'A' + 10);
    return 0u;
  };
  for (size_t i = 0u; i < 32u; ++i) {
    d.bytes[i] = static_cast<uint8_t>((nib(hex[i * 2u]) << 4u) | nib(hex[i * 2u + 1u]));
  }
  return d;
}

std::string ExtractMain0ParamList(std::string_view msl_src) {
  const size_t pos = msl_src.find("main0(");
  if (pos == std::string_view::npos) {
    return {};
  }
  const size_t open = pos + 5u;
  int depth = 0;
  for (size_t i = open; i < msl_src.size(); ++i) {
    if (msl_src[i] == '(') {
      ++depth;
    } else if (msl_src[i] == ')') {
      --depth;
      if (depth == 0) {
        return std::string(msl_src.substr(open + 1u, i - open - 1u));
      }
    }
  }
  return {};
}

size_t CountOccurrences(std::string_view hay, std::string_view needle) {
  size_t count = 0u;
  size_t pos = 0u;
  while ((pos = hay.find(needle, pos)) != std::string_view::npos) {
    ++count;
    pos += needle.size();
  }
  return count;
}

bool ParamDeclHasBinding(std::string_view params,
                         std::string_view type_or_name,
                         std::string_view attr) {
  size_t pos = params.find(type_or_name);
  while (pos != std::string_view::npos) {
    const size_t comma = params.find(',', pos);
    const std::string_view seg =
        (comma == std::string_view::npos) ? params.substr(pos) : params.substr(pos, comma - pos);
    if (seg.find(attr) != std::string_view::npos) {
      return true;
    }
    pos = params.find(type_or_name, pos + type_or_name.size());
  }
  return false;
}

void TestAll15Tier1MslShaders() {
  auto check_tier1 = [](const char* label,
                        ShaderBytecode msl_bc,
                        ShaderBytecode spv_bc,
                        std::initializer_list<const char*> required_tokens) {
    CHECK(msl_bc.data != nullptr);
    CHECK(msl_bc.size > 0u);
    CHECK(spv_bc.data != nullptr);
    CHECK(spv_bc.size >= 20u);
    CHECK(msl_bc.num_samplers == spv_bc.num_samplers);
    CHECK(msl_bc.num_uniform_buffers == spv_bc.num_uniform_buffers);
    CHECK(IsValidMslPayload(msl_bc.data, msl_bc.size));
    if (msl_bc.data == nullptr || msl_bc.size == 0u) {
      return;
    }
    const std::string_view src(reinterpret_cast<const char*>(msl_bc.data), msl_bc.size);
    CHECK(src.find('\0') == std::string_view::npos);
    for (const char* tok : required_tokens) {
      const bool found = (src.find(tok) != std::string_view::npos);
      if (!found) {
        std::printf("MISSING MSL TOKEN in %s: %s\n", label, tok);
        std::fflush(stdout);
      }
      CHECK(found);
    }
  };

  check_tier1("blit_2d.vert",
              GetTier1VertexShader(ShaderFormatKind::kMsl),
              GetTier1VertexShader(ShaderFormatKind::kSpirv),
              {"[[attribute(0)]]", "[[attribute(1)]]", "[[attribute(2)]]", "[[attribute(3)]]",
               "[[buffer(0)]]", "[[position]]", "main0"});
  check_tier1("blit_untextured.frag",
              GetTier1PixelShader(NativeShaderKind::kBlitUntextured, ShaderFormatKind::kMsl),
              GetTier1PixelShader(NativeShaderKind::kBlitUntextured, ShaderFormatKind::kSpirv),
              {"[[buffer(0)]]", "main0"});
  check_tier1("blit_textured.frag",
              GetTier1PixelShader(NativeShaderKind::kBlitTextured, ShaderFormatKind::kMsl),
              GetTier1PixelShader(NativeShaderKind::kBlitTextured, ShaderFormatKind::kSpirv),
              {"[[texture(0)]]", "[[sampler(0)]]", "[[texture(1)]]", "[[sampler(1)]]",
               "[[buffer(0)]]", "main0"});
  check_tier1("blit_paletted.frag",
              GetTier1PixelShader(NativeShaderKind::kBlitPaletted, ShaderFormatKind::kMsl),
              GetTier1PixelShader(NativeShaderKind::kBlitPaletted, ShaderFormatKind::kSpirv),
              {"[[texture(0)]]", "[[sampler(0)]]", "[[texture(1)]]", "[[sampler(1)]]",
               "[[buffer(0)]]", "main0"});
  check_tier1("yuv_video.frag",
              GetTier1PixelShader(NativeShaderKind::kYuvVideo, ShaderFormatKind::kMsl),
              GetTier1PixelShader(NativeShaderKind::kYuvVideo, ShaderFormatKind::kSpirv),
              {"[[texture(0)]]", "[[texture(1)]]", "[[texture(2)]]", "[[sampler(0)]]",
               "[[sampler(1)]]", "[[sampler(2)]]", "main0"});
  check_tier1("dummy_depth.frag",
              GetTier1DummyDepthPixelShader(ShaderFormatKind::kMsl),
              GetTier1DummyDepthPixelShader(ShaderFormatKind::kSpirv),
              {"main0"});
  check_tier1("depth_resolve.frag",
              GetTier1DepthResolvePixelShader(ShaderFormatKind::kMsl),
              GetTier1DepthResolvePixelShader(ShaderFormatKind::kSpirv),
              {"[[texture(0)]]", "[[sampler(0)]]", "main0"});
  check_tier1("clear_rect.vert",
              GetTier1ClearRectVertexShader(ShaderFormatKind::kMsl),
              GetTier1ClearRectVertexShader(ShaderFormatKind::kSpirv),
              {"[[vertex_id]]", "[[buffer(0)]]", "[[position]]", "main0"});
  check_tier1("clear_rect.frag",
              GetTier1ClearRectPixelShader(ShaderFormatKind::kMsl),
              GetTier1ClearRectPixelShader(ShaderFormatKind::kSpirv),
              {"[[buffer(0)]]", "main0"});
  check_tier1("fxaa_present.frag",
              GetTier1FxaaPresentPixelShader(ShaderFormatKind::kMsl),
              GetTier1FxaaPresentPixelShader(ShaderFormatKind::kSpirv),
              {"[[texture(0)]]", "[[texture(1)]]", "[[sampler(0)]]", "[[sampler(1)]]",
               "[[buffer(0)]]", "main0"});
  check_tier1("tier1_blur12.frag",
              GetTier1Blur12Ps(ShaderFormatKind::kMsl),
              GetTier1Blur12Ps(ShaderFormatKind::kSpirv),
              {"[[texture(0)]]", "[[sampler(0)]]", "[[buffer(0)]]", "[[buffer(1)]]", "main0"});
  check_tier1("tier1_blur4.frag",
              GetTier1Blur4Ps(ShaderFormatKind::kMsl),
              GetTier1Blur4Ps(ShaderFormatKind::kSpirv),
              {"[[texture(0)]]", "[[sampler(0)]]", "[[buffer(0)]]", "[[buffer(1)]]", "main0"});
  check_tier1("tier1_dof_composite.frag",
              GetTier1DofCompositePs(ShaderFormatKind::kMsl),
              GetTier1DofCompositePs(ShaderFormatKind::kSpirv),
              {"[[texture(0)]]", "[[texture(1)]]", "[[texture(2)]]", "[[sampler(0)]]",
               "[[sampler(1)]]", "[[sampler(2)]]", "[[buffer(0)]]", "[[buffer(1)]]", "main0"});
  // tier1_copy_rgba.frag reads no float constants (dead PsConsts UBO at set=3 b=0); SPIRV-Cross
  // omits the unused [[buffer(0)]] parameter while pinning active PsMeta strictly at [[buffer(1)]].
  const ShaderBytecode copy_rgba_msl = GetTier1CopyRgbaPs(ShaderFormatKind::kMsl);
  check_tier1("tier1_copy_rgba.frag",
              copy_rgba_msl,
              GetTier1CopyRgbaPs(ShaderFormatKind::kSpirv),
              {"[[texture(0)]]", "[[sampler(0)]]", "[[buffer(1)]]", "main0"});
  if (copy_rgba_msl.data != nullptr && copy_rgba_msl.size > 0u) {
    const std::string_view copy_src(reinterpret_cast<const char*>(copy_rgba_msl.data),
                                    copy_rgba_msl.size);
    const std::string copy_params = ExtractMain0ParamList(copy_src);
    CHECK(ParamDeclHasBinding(copy_params, "PsMeta", "[[buffer(1)]]"));
    CHECK(copy_params.find("[[buffer(0)]]") == std::string::npos);
  }
  check_tier1("tier1_brightpass.frag",
              GetTier1BrightpassPs(ShaderFormatKind::kMsl),
              GetTier1BrightpassPs(ShaderFormatKind::kSpirv),
              {"[[texture(0)]]", "[[sampler(0)]]", "[[buffer(0)]]", "[[buffer(1)]]", "main0"});

  // Verify all 6 Tier 1 3D post-FX overrides match via LookupTier1OverrideShader for kMsl.
  struct Tier1OverrideCase {
    const char* hex;
    uint32_t samplers;
    std::vector<uint8_t> semantic_ids;
  };
  const std::vector<Tier1OverrideCase> kOverrides = {
      {"0e9e3ededed39615458d428409e39af210f1abd6501217fde5539a602817f524",
       1u,
       {80u, 81u, 82u, 83u, 84u, 85u}},
      {"05be24e372742bf5785cbcb90533cece54c204c4e2a8c55c8325f0b2ae73abf3",
       1u,
       {80u, 81u, 82u, 83u, 84u, 85u, 86u, 87u}},
      {"6810b0708ffe6543127e4704057fd473e9ba9040fafdb00bc26636b068fb93e2",
       1u,
       {80u, 81u, 82u, 83u, 84u, 85u, 86u, 87u}},
      {"28249c6ee96e51d5ec806edaf6b10c4a557b6d812b82c980734fcc7f8dd9fc8e", 3u, {80u}},
      {"62c3ae9df9ddcf8b8fae7f5ef3d051d70c61fcba83616c8fc3c3f585039897a6", 1u, {80u}},
      {"71029c6b0f18d403c95a26b08f51d1e821ed6cb2eeb02bd075192870b5564c10", 1u, {80u}},
  };
  for (const Tier1OverrideCase& tc : kOverrides) {
    Tier1OverrideMatchInput spv_in{};
    spv_in.stage = XenosShaderStage::kPixel;
    spv_in.format = ShaderFormatKind::kSpirv;
    spv_in.ucode_hash = ParseHexDigest32(tc.hex);
    spv_in.expected_samplers = tc.samplers;
    spv_in.expected_semantic_ids = tc.semantic_ids;
    Tier1OverrideShader spv_out{};
    CHECK(LookupTier1OverrideShader(spv_in, &spv_out));

    Tier1OverrideMatchInput msl_in = spv_in;
    msl_in.format = ShaderFormatKind::kMsl;
    Tier1OverrideShader msl_out{};
    CHECK(LookupTier1OverrideShader(msl_in, &msl_out));
    CHECK(msl_out.name != nullptr && spv_out.name != nullptr &&
          std::strcmp(msl_out.name, spv_out.name) == 0);
    CHECK(msl_out.bytecode.data != nullptr);
    CHECK(msl_out.bytecode.size > 0u);
    CHECK(IsValidMslPayload(msl_out.bytecode.data, msl_out.bytecode.size));
    CHECK(msl_out.bytecode.num_samplers == spv_out.bytecode.num_samplers);
    CHECK(msl_out.bytecode.num_uniform_buffers == spv_out.bytecode.num_uniform_buffers);
    CHECK(msl_out.const_ranges == spv_out.const_ranges);
    CHECK(msl_out.semantic_ids == spv_out.semantic_ids);
  }
}

void TestMslDeadUboAndMultiResourceBindings() {
  NativeShaderCache cache;
  const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                             FetchDestinationSwizzle::kY,
                                             FetchDestinationSwizzle::kZ,
                                             FetchDestinationSwizzle::kW);

  // Case A (Dead VsConsts UBO): reads NO shader constants c[i], reads 1 vfetch buffer Vb_0 (vf95)
  // via gl_VertexIndex + flags.y (VsMeta at set=1 b=1), and exports oPos = r0.
  {
    const std::vector<RawCf> cfs = {
        MakeCfExec(1u, 2u, MakeSeq({true, false}), true),
    };
    const std::vector<RawInstr> body = {
        MakeVfetch(false, 95u, 0u, 0u, 0u, dst_xyzw, VertexFormat::k_32_32_32_FLOAT, false, false,
                   SignedRepeatingFractionMode::kZeroClampMinusOne, false, 8u, 0),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 1u;

    const TranslatedHlslResult glsl = TranslateXenosUcodeToGlsl(in);
    CHECK(glsl.ok);
    CHECK(glsl.num_uniform_buffers == 2u);
    CHECK(glsl.num_samplers == 0u);
    CHECK(glsl.num_storage_buffers == 1u);

    std::vector<uint8_t> msl;
    std::string err;
    CHECK(cache.CompileGlslToMsl(glsl.hlsl, in.stage, msl, err, glsl.num_uniform_buffers,
                                 glsl.num_samplers));
    CHECK(IsValidMslPayload(msl.data(), msl.size()));

    const std::string_view msl_sv(reinterpret_cast<const char*>(msl.data()), msl.size());
    const std::string params = ExtractMain0ParamList(msl_sv);
    CHECK(!params.empty());
    // VsConsts (buffer(0)) is dead/omitted; VsMeta must stay at [[buffer(1)]] and Vb_0 at [[buffer(2)]].
    CHECK(params.find("[[buffer(0)]]") == std::string::npos);
    CHECK(ParamDeclHasBinding(params, "VsMeta", "[[buffer(1)]]"));
    CHECK(ParamDeclHasBinding(params, "Vb_0", "[[buffer(2)]]"));
    CHECK(!ParamDeclHasBinding(params, "Vb_0", "[[buffer(1)]]"));
    CHECK(CountOccurrences(params, "[[buffer(1)]]") == 1u);
    CHECK(CountOccurrences(params, "[[buffer(2)]]") == 1u);
  }

  // Case B (Multi-sampler + Multi-vfetch VS): 2 samplers (tf0, tf1), 2 vfetch buffers (vf95, vf94),
  // and reads vertex constant c[0] so BOTH VsConsts and VsMeta are active.
  {
    AluSpec add_tex;
    add_tex.vec_op = AluVectorOpcode::kAdd;
    add_tex.vec_dst = 5u;
    add_tex.vec_mask = 0xFu;
    add_tex.s1_temp = true;
    add_tex.s1_reg = 3u;
    add_tex.s2_temp = true;
    add_tex.s2_reg = 4u;

    AluSpec add_const;
    add_const.vec_op = AluVectorOpcode::kAdd;
    add_const.vec_dst = 5u;
    add_const.vec_mask = 0xFu;
    add_const.s1_temp = true;
    add_const.s1_reg = 5u;
    add_const.s2_temp = false;
    add_const.s2_reg = 0u;  // c[0]

    const std::vector<RawCf> cfs = {
        MakeCfExec(1u, 4u, MakeSeq({true, true, true, true}), false),
        MakeCfExec(5u, 3u, MakeSeq({false, false, false}), true),
    };
    const std::vector<RawInstr> body = {
        MakeVfetch(false, 95u, 0u, 0u, 1u, dst_xyzw, VertexFormat::k_32_32_32_FLOAT, false, false,
                   SignedRepeatingFractionMode::kZeroClampMinusOne, false, 8u, 0),
        MakeVfetch(false, 94u, 0u, 0u, 2u, dst_xyzw, VertexFormat::k_32_32_32_FLOAT, false, false,
                   SignedRepeatingFractionMode::kZeroClampMinusOne, false, 8u, 0),
        MakeTfetch(FetchOpcode::kTextureFetch, 0u, FetchOpDimension::k2D, 1u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 3u, dst_xyzw),
        MakeTfetch(FetchOpcode::kTextureFetch, 1u, FetchOpDimension::k2D, 2u,
                   MakeTexSrcSwiz(0u, 1u, 2u), 4u, dst_xyzw),
        MakeAlu(add_tex),
        MakeAlu(add_const),
        MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 5u),
    };
    const std::vector<uint32_t> ucode = BuildShader(cfs, body);
    XenosShaderTranslateInput in;
    in.stage = XenosShaderStage::kVertex;
    in.host_ucode_dwords = ucode.data();
    in.ucode_dword_count = static_cast<uint32_t>(ucode.size());
    in.sq_program_cntl = 6u;

    const TranslatedHlslResult glsl = TranslateXenosUcodeToGlsl(in);
    CHECK(glsl.ok);
    CHECK(glsl.num_uniform_buffers == 2u);
    CHECK(glsl.num_samplers == 2u);
    CHECK(glsl.num_storage_buffers == 2u);

    std::vector<uint8_t> msl;
    std::string err;
    CHECK(cache.CompileGlslToMsl(glsl.hlsl, in.stage, msl, err, glsl.num_uniform_buffers,
                                 glsl.num_samplers));
    CHECK(IsValidMslPayload(msl.data(), msl.size()));

    const std::string_view msl_sv(reinterpret_cast<const char*>(msl.data()), msl.size());
    const std::string params = ExtractMain0ParamList(msl_sv);
    CHECK(!params.empty());
    CHECK(ParamDeclHasBinding(params, "VsConsts", "[[buffer(0)]]"));
    CHECK(ParamDeclHasBinding(params, "VsMeta", "[[buffer(1)]]"));
    CHECK(ParamDeclHasBinding(params, "Vb_0", "[[buffer(2)]]"));
    CHECK(ParamDeclHasBinding(params, "Vb_1", "[[buffer(3)]]"));
    CHECK(params.find("[[texture(0)]]") != std::string::npos);
    CHECK(params.find("[[sampler(0)]]") != std::string::npos);
    CHECK(params.find("[[texture(1)]]") != std::string::npos);
    CHECK(params.find("[[sampler(1)]]") != std::string::npos);
    CHECK(params.find("[[buffer(0)]]") != std::string::npos);
    CHECK(params.find("[[buffer(1)]]") != std::string::npos);
    CHECK(params.find("[[buffer(2)]]") != std::string::npos);
    CHECK(params.find("[[buffer(3)]]") != std::string::npos);
  }
}

void TestMslEndToEndCacheConcurrencyAndNegativeCases() {
  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);

  const std::filesystem::path msl_dir =
      tmp_root / "doa4_native_shaders" / ("v" + std::to_string(kTranslatorVersion) + "_msl");

  const ParsedGuestShader ps0 = MakeSyntheticPs(0u);

  // 1) Disk cache round-trip & corruption recovery.
  NativeShaderCache cache1;
  cache1.SetCacheDirectory(tmp_root);
  CHECK(cache1.GetMslCacheDirectory() == msl_dir);
  const CompiledTier2Shader r1 =
      cache1.GetOrCompile(ps0, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl);
  CHECK(r1.ok);
  CHECK(!r1.from_disk_cache);
  CHECK(r1.format == ShaderFormatKind::kMsl);
  CHECK(IsValidMslPayload(r1.dxbc.data(), r1.dxbc.size()));
  CHECK(cache1.GetCompileCount() == 1u);

  std::filesystem::path msl_file;
  for (const auto& entry : std::filesystem::directory_iterator(msl_dir, ec)) {
    if (entry.path().extension() == ".msl") {
      msl_file = entry.path();
      break;
    }
  }
  CHECK(!msl_file.empty());

  NativeShaderCache cache2;
  cache2.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader r2 =
      cache2.GetOrCompile(ps0, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl);
  CHECK(r2.ok);
  CHECK(r2.from_disk_cache);
  CHECK(r2.format == ShaderFormatKind::kMsl);
  CHECK(r2.dxbc == r1.dxbc);
  CHECK(cache2.GetCompileCount() == 0u);

  // Flip one byte inside the .msl cache file -> fresh cache detects CRC/payload corruption and recompiles.
  {
    std::fstream fs(msl_file, std::ios::in | std::ios::out | std::ios::binary);
    CHECK(fs.is_open());
    fs.seekp(0, std::ios::end);
    const std::streamoff sz = fs.tellp();
    CHECK(sz > 20);
    fs.seekg(sz - 4);
    char b = 0;
    fs.read(&b, 1);
    b = static_cast<char>(b ^ 0xA5u);
    fs.seekp(sz - 4);
    fs.write(&b, 1);
  }
  NativeShaderCache cache3;
  cache3.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader r3 =
      cache3.GetOrCompile(ps0, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl);
  CHECK(r3.ok);
  CHECK(!r3.from_disk_cache);
  CHECK(r3.format == ShaderFormatKind::kMsl);
  CHECK(r3.dxbc == r1.dxbc);
  CHECK(cache3.GetCompileCount() == 1u);

  NativeShaderCache cache4;
  cache4.SetCacheDirectory(tmp_root);
  const CompiledTier2Shader r4 =
      cache4.GetOrCompile(ps0, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl);
  CHECK(r4.ok);
  CHECK(r4.from_disk_cache);
  CHECK(r4.dxbc == r1.dxbc);
  CHECK(cache4.GetCompileCount() == 0u);

  // 2) Concurrent 4-thread deduplication on the same uncached MSL shader.
  {
    const ParsedGuestShader shared = MakeSyntheticPs(8u);
    NativeShaderCache conc;
    conc.SetCacheDirectory(tmp_root);
    constexpr size_t kThreads = 4u;
    std::barrier gate(static_cast<std::ptrdiff_t>(kThreads));
    std::vector<CompiledTier2Shader> out(kThreads);
    std::vector<std::thread> threads;
    threads.reserve(kThreads);
    for (size_t i = 0u; i < kThreads; ++i) {
      threads.emplace_back([&, i]() {
        gate.arrive_and_wait();
        out[i] = conc.GetOrCompile(shared, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl);
      });
    }
    for (std::thread& t : threads) {
      t.join();
    }
    CHECK(conc.GetCompileCount() == 1u);
    for (size_t i = 0u; i < kThreads; ++i) {
      CHECK(out[i].ok);
      CHECK(out[i].format == ShaderFormatKind::kMsl);
      CHECK(IsValidMslPayload(out[i].dxbc.data(), out[i].dxbc.size()));
      CHECK(out[i].dxbc == out[0].dxbc);
    }
    size_t tmp_files = 0u;
    for (const auto& entry : std::filesystem::directory_iterator(msl_dir, ec)) {
      if (entry.path().filename().string().find(".tmp.") != std::string::npos) {
        ++tmp_files;
      }
    }
    CHECK(tmp_files == 0u);
  }

  // 3) Alpha-test variant isolation: enable_alpha_test=false vs true produce distinct valid MSL
  //    and cache independently on disk & memory.
  {
    const ParsedGuestShader ps_at = MakeSyntheticPs(9u);
    NativeShaderCache at_cache;
    at_cache.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader opaque =
        at_cache.GetOrCompile(ps_at, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl, false);
    const CompiledTier2Shader tested =
        at_cache.GetOrCompile(ps_at, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl, true);
    CHECK(opaque.ok && tested.ok);
    CHECK(!opaque.from_disk_cache && !tested.from_disk_cache);
    CHECK(opaque.format == ShaderFormatKind::kMsl && tested.format == ShaderFormatKind::kMsl);
    CHECK(IsValidMslPayload(opaque.dxbc.data(), opaque.dxbc.size()));
    CHECK(IsValidMslPayload(tested.dxbc.data(), tested.dxbc.size()));
    CHECK(opaque.dxbc != tested.dxbc);
    const std::string_view opaque_sv(reinterpret_cast<const char*>(opaque.dxbc.data()),
                                     opaque.dxbc.size());
    const std::string_view tested_sv(reinterpret_cast<const char*>(tested.dxbc.data()),
                                     tested.dxbc.size());
    CHECK(opaque_sv.find("discard_fragment") == std::string_view::npos);
    CHECK(tested_sv.find("discard_fragment") != std::string_view::npos);

    NativeShaderCache at_fresh;
    at_fresh.SetCacheDirectory(tmp_root);
    const CompiledTier2Shader opaque_disk =
        at_fresh.GetOrCompile(ps_at, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl, false);
    const CompiledTier2Shader tested_disk =
        at_fresh.GetOrCompile(ps_at, nullptr, 0u, false, false, {}, ShaderFormatKind::kMsl, true);
    CHECK(opaque_disk.ok && opaque_disk.from_disk_cache && opaque_disk.dxbc == opaque.dxbc);
    CHECK(tested_disk.ok && tested_disk.from_disk_cache && tested_disk.dxbc == tested.dxbc);
    CHECK(at_fresh.GetCompileCount() == 0u);
  }

  // 4) Negative tests: TranspileSpirvToMsl, CompileGlslToMsl, and IsValidMslPayload.
  {
    std::vector<uint8_t> out_msl;
    std::string err;

    // Null, truncated (<20 bytes), unaligned (22 bytes), bad-magic SPIR-V.
    CHECK(!TranspileSpirvToMsl(nullptr, 0u, XenosShaderStage::kVertex, out_msl, err));
    CHECK(!err.empty() && out_msl.empty());
    CHECK(!TranspileSpirvToMsl(nullptr, 20u, XenosShaderStage::kVertex, out_msl, err));
    CHECK(!err.empty() && out_msl.empty());

    const uint8_t truncated_spv[16] = {0x03u, 0x02u, 0x23u, 0x07u};
    CHECK(!TranspileSpirvToMsl(truncated_spv, sizeof(truncated_spv), XenosShaderStage::kVertex,
                               out_msl, err));
    CHECK(!err.empty() && out_msl.empty());

    const uint8_t unaligned_spv[22] = {0x03u, 0x02u, 0x23u, 0x07u};
    CHECK(!TranspileSpirvToMsl(unaligned_spv, sizeof(unaligned_spv), XenosShaderStage::kVertex,
                               out_msl, err));
    CHECK(!err.empty() && out_msl.empty());

    const uint8_t bad_magic_spv[20] = {'D', 'X', 'B', 'C'};
    CHECK(!TranspileSpirvToMsl(bad_magic_spv, sizeof(bad_magic_spv), XenosShaderStage::kVertex,
                               out_msl, err));
    CHECK(!err.empty() && out_msl.empty());

    // Build a valid VS SPIR-V with 1 vfetch buffer for stage-mismatch and slot-14 collision checks.
    const uint32_t dst_xyzw = MakeFetchDstSwiz(FetchDestinationSwizzle::kX,
                                               FetchDestinationSwizzle::kY,
                                               FetchDestinationSwizzle::kZ,
                                               FetchDestinationSwizzle::kW);
    const std::vector<uint32_t> vs_ucode = BuildShader(
        {MakeCfExec(1u, 2u, MakeSeq({true, false}), true)},
        {MakeVfetch(false, 95u, 0u, 0u, 0u, dst_xyzw, VertexFormat::k_32_32_32_FLOAT, false, false,
                    SignedRepeatingFractionMode::kZeroClampMinusOne, false, 8u, 0),
         MakeAluExportMov(static_cast<uint32_t>(ExportRegister::kVSPosition), 0xFu, 0u)});
    XenosShaderTranslateInput vs_in;
    vs_in.stage = XenosShaderStage::kVertex;
    vs_in.host_ucode_dwords = vs_ucode.data();
    vs_in.ucode_dword_count = static_cast<uint32_t>(vs_ucode.size());
    vs_in.sq_program_cntl = 1u;
    const TranslatedHlslResult vs_glsl = TranslateXenosUcodeToGlsl(vs_in);
    CHECK(vs_glsl.ok);

    NativeShaderCache mem;
    std::vector<uint8_t> vs_spv;
    CHECK(mem.CompileGlslToSpirv(vs_glsl.hlsl, XenosShaderStage::kVertex, vs_spv, err));
    CHECK(IsValidSpirv(vs_spv));

    // Stage mismatch: valid VS SPIR-V passed with kPixel.
    CHECK(!TranspileSpirvToMsl(vs_spv.data(), vs_spv.size(), XenosShaderStage::kPixel, out_msl,
                               err));
    CHECK(!err.empty() && out_msl.empty());

    // Vertex storage buffer colliding with kSdlMetalFirstVertexBufferSlot (14).
    CHECK(kSdlMetalFirstVertexBufferSlot == 14u);
    CHECK(!TranspileSpirvToMsl(vs_spv.data(), vs_spv.size(), XenosShaderStage::kVertex, out_msl,
                               err, kSdlMetalFirstVertexBufferSlot, 0u));
    CHECK(!err.empty() && out_msl.empty());

    // CompileGlslToMsl rejects invalid GLSL cleanly.
    CHECK(!mem.CompileGlslToMsl("#version 450\nnot valid glsl\n", XenosShaderStage::kPixel,
                                out_msl, err));
    CHECK(!err.empty() && out_msl.empty());

    // IsValidMslPayload edge cases.
    CHECK(!IsValidMslPayload(nullptr, 0u));
    CHECK(!IsValidMslPayload(nullptr, 64u));
    const char empty_s[] = "";
    CHECK(!IsValidMslPayload(reinterpret_cast<const uint8_t*>(empty_s), 0u));
    const char short_s[] = "#include <metal";
    CHECK(!IsValidMslPayload(reinterpret_cast<const uint8_t*>(short_s), 15u));
    const char embedded_nul[] = "#include <metal_stdlib>\0fragment void main0() {}\n";
    CHECK(!IsValidMslPayload(reinterpret_cast<const uint8_t*>(embedded_nul),
                             sizeof(embedded_nul) - 1u));
    const char trailing_nul[] = "#include <metal_stdlib>\nfragment void main0() {}\n";
    CHECK(!IsValidMslPayload(reinterpret_cast<const uint8_t*>(trailing_nul),
                             sizeof(trailing_nul)));  // includes trailing NUL
    CHECK(IsValidMslPayload(reinterpret_cast<const uint8_t*>(trailing_nul),
                            sizeof(trailing_nul) - 1u));  // valid without trailing NUL
    const char missing_inc[] = "using namespace metal;\nfragment void main0() {}\n";
    CHECK(!IsValidMslPayload(reinterpret_cast<const uint8_t*>(missing_inc),
                             sizeof(missing_inc) - 1u));
    const char missing_main0[] = "#include <metal_stdlib>\nusing namespace metal;\nvoid entry(){}\n";
    CHECK(!IsValidMslPayload(reinterpret_cast<const uint8_t*>(missing_main0),
                             sizeof(missing_main0) - 1u));
  }

  std::filesystem::remove_all(tmp_root, ec);
}

}  // namespace

int main() {
  TestAllSyntheticVariantsCompileToSpirv();
  TestSpirvDiskCacheAndConcurrency();
  TestSpirvStatsAndSdlFormatHelpers();
  TestAll15Tier1MslShaders();
  TestMslDeadUboAndMultiResourceBindings();
  TestMslEndToEndCacheConcurrencyAndNegativeCases();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
